// script / g_script, agent 1 round 90: gibs, plane guns, respawners, group animations and the levels' set up
// Drafted by tools/decomp/draft.py and reviewed against the game's listing (each line keeps the instruction it comes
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

// BroScr_CheckpointFade (00125D30): (the checkpoint's name, the lines of text) the black screen at a checkpoint or a level's start: a black hud element faded in or shown, up to four lines of text put up one after another on their own hud elements (another way for tunisia), and all of them faded out and cleared, with notifies at each step
void BroScr_CheckpointFade(X86Context& c) {
    bool f_125DBA = false, f_125E6A = false;
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00125D30 push 0xFFFFFFFF
    Push(c, 0x36B53Eu);  // 00125D32 push 0x36B53E
    c.eax = R32(c.fs_base);  // 00125D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00125D3D push eax
    W32(c.fs_base, c.esp);  // 00125D3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00125D45 sub esp, 0x08
    Push(c, c.ebx);  // 00125D48 push ebx
    c.eax = c.esp + 0x4u;  // 00125D49 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00125D4D push eax
    W32(c.esp + 0x18u, 0x3u);  // 00125D4E mov dword ptr [esp+0x18], 0x03
    CallAt(c, R32(0x92248Cu), 0x00125D5C);  // 00125D56 call [0x0092248C]
    c.eax = R32(c.eax);  // 00125D5C mov eax, [eax]
    c.ecx = R32(0x922EE0u);  // 00125D5E mov ecx, [0x00922EE0]
    W32(c.ecx + 0x2E0u, c.eax);  // 00125D64 mov [ecx+0x2E0], eax
    c.edx = R32(0x922EE0u);  // 00125D6A mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x2E0u);  // 00125D70 mov eax, [edx+0x2E0]
    Push(c, 0x0u);  // 00125D76 push 0x00
    Push(c, c.eax);  // 00125D78 push eax
    CallAt(c, R32(0x922A48u), 0x00125D7F);  // 00125D79 call [0x00922A48]
    c.ecx = R32(0x922EE0u);  // 00125D7F mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x2E0u);  // 00125D85 mov edx, [ecx+0x2E0]
    Push(c, 0x0u);  // 00125D8B push 0x00
    Push(c, c.edx);  // 00125D8D push edx
    CallAt(c, R32(0x922A50u), 0x00125D94);  // 00125D8E call [0x00922A50]
    c.eax = c.esp + 0x18u;  // 00125D94 lea eax, [esp+0x18]
    Push(c, 0x8353B8u);  // 00125D98 push 0x8353B8
    Push(c, c.eax);  // 00125D9D push eax
    CallAt(c, 0x0011A6B0, 0x00125DA3);  // 00125D9E call 0x0011A6B0
    Push(c, 0x82E098u);  // 00125DA3 push 0x82E098
    Push(c, c.eax);  // 00125DA8 push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 00125DA9 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D7C0, 0x00125DB3);  // 00125DAE call 0x0011D7C0
    c.esp = c.esp + 0x24u;  // 00125DB3 add esp, 0x24
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00125DB6 mov bl, al
    f_125DBA = (c.ebx & 0xFF) != 0;  // 00125DB8 neg bl (the flags 00125DBA uses)
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00125DB8 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_125DBA) ? 1u : 0u));  // 00125DBA sbb bl, bl
    c.ecx = c.esp + 0x4u;  // 00125DBC lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00125DC0 inc bl
    W8(c.esp + 0x14u, uint8_t(0x3u));  // 00125DC2 mov byte ptr [esp+0x14], 0x03
    CallAt(c, 0x0011D640, 0x00125DCC);  // 00125DC7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00125DCE jz 0x00125DEB
        c.ecx = R32(0x922EE0u);  // 00125DD0 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x2E0u);  // 00125DD6 mov edx, [ecx+0x2E0]
        Push(c, 0xC4424000u);  // 00125DDC push 0xC4424000
        Push(c, c.edx);  // 00125DE1 push edx
        CallAt(c, R32(0x922A68u), 0x00125DE8);  // 00125DE2 call [0x00922A68]
        c.esp = c.esp + 0x8u;  // 00125DE8 add esp, 0x08
    }
    Push(c, 0x7F51F8u);  // 00125DEB push 0x7F51F8
    c.ecx = c.esp + 0x8u;  // 00125DF0 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00125DF9);  // 00125DF4 call 0x0011EB50
    c.eax = R32(0x922EE0u);  // 00125DF9 mov eax, [0x00922EE0]
    Push(c, 0x1E0u);  // 00125DFE push 0x1E0
    Push(c, 0x280u);  // 00125E03 push 0x280
    c.ecx = c.esp + 0xCu;  // 00125E08 lea ecx, [esp+0x0C]
    c.eax = c.eax + 0x2E0u;  // 00125E0C add eax, 0x2E0
    Push(c, c.ecx);  // 00125E11 push ecx
    Push(c, c.eax);  // 00125E12 push eax
    W8(c.esp + 0x24u, uint8_t(0x5u));  // 00125E13 mov byte ptr [esp+0x24], 0x05
    CallAt(c, R32(0x9228ECu), 0x00125E1E);  // 00125E18 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 00125E1E add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00125E21 lea ecx, [esp+0x04]
    W8(c.esp + 0x14u, uint8_t(0x3u));  // 00125E25 mov byte ptr [esp+0x14], 0x03
    CallAt(c, 0x0011D640, 0x00125E2F);  // 00125E2A call 0x0011D640
    c.edx = R32(0x922EE0u);  // 00125E2F mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 00125E35 mov eax, [edx+0x7F8]
    Push(c, 0x1u);  // 00125E3B push 0x01
    Push(c, c.eax);  // 00125E3D push eax
    CallAt(c, R32(0x922844u), 0x00125E44);  // 00125E3E call [0x00922844]
    c.eax = c.esp + 0xCu;  // 00125E44 lea eax, [esp+0x0C]
    Push(c, 0x8353B8u);  // 00125E48 push 0x8353B8
    Push(c, c.eax);  // 00125E4D push eax
    CallAt(c, 0x0011A6B0, 0x00125E53);  // 00125E4E call 0x0011A6B0
    Push(c, 0x82E098u);  // 00125E53 push 0x82E098
    Push(c, c.eax);  // 00125E58 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 00125E59 mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x00125E63);  // 00125E5E call 0x0011D7C0
    c.esp = c.esp + 0x18u;  // 00125E63 add esp, 0x18
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00125E66 mov bl, al
    f_125E6A = (c.ebx & 0xFF) != 0;  // 00125E68 neg bl (the flags 00125E6A uses)
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00125E68 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_125E6A) ? 1u : 0u));  // 00125E6A sbb bl, bl
    c.ecx = c.esp + 0x4u;  // 00125E6C lea ecx, [esp+0x04]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00125E70 inc bl
    W8(c.esp + 0x14u, uint8_t(0x3u));  // 00125E72 mov byte ptr [esp+0x14], 0x03
    CallAt(c, 0x0011D640, 0x00125E7C);  // 00125E77 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebx = Pop(c);  // 00125E7E pop ebx
    if (ua == 0) goto loc_00125FA5;  // 00125E7F jz 0x00125FA5
    Push(c, 0x40000000u);  // 00125E85 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00125E8F);  // 00125E8A call 0x0011E4F0
    c.ecx = R32(0x922EE0u);  // 00125E8F mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x2E0u);  // 00125E95 mov edx, [ecx+0x2E0]
    Push(c, 0x0u);  // 00125E9B push 0x00
    Push(c, c.edx);  // 00125E9D push edx
    CallAt(c, R32(0x922A68u), 0x00125EA4);  // 00125E9E call [0x00922A68]
    c.eax = R32(0x922EE0u);  // 00125EA4 mov eax, [0x00922EE0]
    c.esp = c.esp + 0xCu;  // 00125EA9 add esp, 0x0C
    if (c.eax != 0) {  // 00125EAE jz 0x00125EB5
        c.eax = c.eax + 0x4u;  // 00125EB0 add eax, 0x04
        goto loc_00125EB7;  // 00125EB3 jmp 0x00125EB7
    }
    c.eax = 0u;  // 00125EB5 xor eax, eax
loc_00125EB7:
    c.eax = R32(c.eax);  // 00125EB7 mov eax, [eax]
    Push(c, 0xCC232F0Fu);  // 00125EB9 push 0xCC232F0F
    Push(c, c.eax);  // 00125EBE push eax
    CallAt(c, R32(0x9221A4u), 0x00125EC5);  // 00125EBF call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 00125EC5 mov eax, [0x00922EE0]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x260u)));  // 00125ECA mov cl, byte ptr [eax+0x260]
    c.esp = c.esp + 0x8u;  // 00125ED0 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00125EFC;  // 00125ED5 jz 0x00125EFC
    goto loc_00125EE0;  // 00125ED7 jmp 0x00125EE0
loc_00125EE0:
    Push(c, 0x3DCCCCCDu);  // 00125EE0 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00125EEA);  // 00125EE5 call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 00125EEA mov eax, [0x00922EE0]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x260u)));  // 00125EEF mov cl, byte ptr [eax+0x260]
    c.esp = c.esp + 0x4u;  // 00125EF5 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_00125EE0;  // 00125EFA jnz 0x00125EE0
loc_00125EFC:
    c.eax = c.eax + 0x2E0u;  // 00125EFC add eax, 0x2E0
    Push(c, 0x3FC00000u);  // 00125F01 push 0x3FC00000
    Push(c, c.eax);  // 00125F06 push eax
    CallAt(c, R32(0x92290Cu), 0x00125F0D);  // 00125F07 call [0x0092290C]
    c.eax = R32(0x922EE0u);  // 00125F0D mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x2E0u);  // 00125F12 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 00125F18 push 0x00
    Push(c, c.ecx);  // 00125F1A push ecx
    CallAt(c, R32(0x922A78u), 0x00125F21);  // 00125F1B call [0x00922A78]
    c.eax = R32(0x922EE0u);  // 00125F21 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 00125F26 add esp, 0x10
    if (c.eax != 0) {  // 00125F2B jz 0x00125F32
        c.eax = c.eax + 0x4u;  // 00125F2D add eax, 0x04
        goto loc_00125F34;  // 00125F30 jmp 0x00125F34
    }
    c.eax = 0u;  // 00125F32 xor eax, eax
loc_00125F34:
    c.eax = R32(c.eax);  // 00125F34 mov eax, [eax]
    Push(c, 0x5DA71CC2u);  // 00125F36 push 0x5DA71CC2
    Push(c, c.eax);  // 00125F3B push eax
    CallAt(c, R32(0x9221A4u), 0x00125F42);  // 00125F3C call [0x009221A4]
    Push(c, 0x3F000000u);  // 00125F42 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00125F4C);  // 00125F47 call 0x0011E4F0
    c.edx = R32(0x922EE0u);  // 00125F4C mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 00125F52 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 00125F58 push 0x00
    Push(c, c.eax);  // 00125F5A push eax
    CallAt(c, R32(0x922844u), 0x00125F61);  // 00125F5B call [0x00922844]
    c.eax = R32(0x922EE0u);  // 00125F61 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x14u;  // 00125F66 add esp, 0x14
    if (c.eax != 0) {  // 00125F6B jz 0x00125F72
        c.eax = c.eax + 0x4u;  // 00125F6D add eax, 0x04
        goto loc_00125F74;  // 00125F70 jmp 0x00125F74
    }
    c.eax = 0u;  // 00125F72 xor eax, eax
loc_00125F74:
    c.eax = R32(c.eax);  // 00125F74 mov eax, [eax]
    Push(c, 0xD06E3679u);  // 00125F76 push 0xD06E3679
    Push(c, c.eax);  // 00125F7B push eax
    CallAt(c, R32(0x9221A4u), 0x00125F82);  // 00125F7C call [0x009221A4]
    Push(c, 0x40000000u);  // 00125F82 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00125F8C);  // 00125F87 call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 00125F8C mov eax, [0x00922EE0]
    c.eax = c.eax + 0x2E0u;  // 00125F91 add eax, 0x2E0
    Push(c, c.eax);  // 00125F96 push eax
    CallAt(c, R32(0x92291Cu), 0x00125F9D);  // 00125F97 call [0x0092291C]
    c.esp = c.esp + 0x10u;  // 00125F9D add esp, 0x10
    goto loc_0012669C;  // 00125FA0 jmp 0x0012669C
loc_00125FA5:
    c.eax = R32(0x922EE0u);  // 00125FA5 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 00125FAA add eax, 0x1C4
    Push(c, 0x82BC58u);  // 00125FAF push 0x82BC58
    Push(c, c.eax);  // 00125FB4 push eax
    CallAt(c, 0x0011D7C0, 0x00125FBA);  // 00125FB5 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00125FBA add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00125FBF jz 0x00125FC8
        Push(c, 0x40000000u);  // 00125FC1 push 0x40000000
        goto loc_00125FCD;  // 00125FC6 jmp 0x00125FCD
    }
    Push(c, 0x3DCCCCCDu);  // 00125FC8 push 0x3DCCCCCD
loc_00125FCD:
    CallAt(c, 0x0011E4F0, 0x00125FD2);  // 00125FCD call 0x0011E4F0
    c.eax = R32(c.esp + 0x28u);  // 00125FD2 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00125FD6 add esp, 0x04
    if (c.eax != 0) {  // 00125FDB jz 0x001260E0
        c.ecx = c.esp;  // 00125FE1 lea ecx, [esp]
        Push(c, c.ecx);  // 00125FE4 push ecx
        CallAt(c, R32(0x92248Cu), 0x00125FEB);  // 00125FE5 call [0x0092248C]
        c.eax = R32(c.eax);  // 00125FEB mov eax, [eax]
        c.edx = R32(0x922EE0u);  // 00125FED mov edx, [0x00922EE0]
        W32(c.edx + 0x384u, c.eax);  // 00125FF3 mov [edx+0x384], eax
        c.eax = R32(0x922EE0u);  // 00125FF9 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x384u);  // 00125FFE mov ecx, [eax+0x384]
        Push(c, 0x140u);  // 00126004 push 0x140
        Push(c, c.ecx);  // 00126009 push ecx
        CallAt(c, R32(0x922A48u), 0x00126010);  // 0012600A call [0x00922A48]
        c.edx = R32(0x922EE0u);  // 00126010 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x384u);  // 00126016 mov eax, [edx+0x384]
        Push(c, 0xC8u);  // 0012601C push 0xC8
        Push(c, c.eax);  // 00126021 push eax
        CallAt(c, R32(0x922A50u), 0x00126028);  // 00126022 call [0x00922A50]
        c.ecx = R32(0x922EE0u);  // 00126028 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x384u);  // 0012602E mov edx, [ecx+0x384]
        Push(c, 0x1u);  // 00126034 push 0x01
        Push(c, c.edx);  // 00126036 push edx
        CallAt(c, R32(0x922A58u), 0x0012603D);  // 00126037 call [0x00922A58]
        c.eax = R32(0x922EE0u);  // 0012603D mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x384u);  // 00126042 mov ecx, [eax+0x384]
        Push(c, 0x1u);  // 00126048 push 0x01
        Push(c, c.ecx);  // 0012604A push ecx
        CallAt(c, R32(0x922A60u), 0x00126051);  // 0012604B call [0x00922A60]
        c.edx = R32(0x922EE0u);  // 00126051 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x384u);  // 00126057 mov eax, [edx+0x384]
        Push(c, 0x3F800000u);  // 0012605D push 0x3F800000
        Push(c, c.eax);  // 00126062 push eax
        CallAt(c, R32(0x922A68u), 0x00126069);  // 00126063 call [0x00922A68]
        c.ecx = R32(0x922EE0u);  // 00126069 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x384u);  // 0012606F mov edx, [ecx+0x384]
        Push(c, 0x40000000u);  // 00126075 push 0x40000000
        Push(c, c.edx);  // 0012607A push edx
        CallAt(c, R32(0x922A70u), 0x00126081);  // 0012607B call [0x00922A70]
        c.eax = R32(0x922EE0u);  // 00126081 mov eax, [0x00922EE0]
        c.ecx = c.esp + 0x58u;  // 00126086 lea ecx, [esp+0x58]
        c.eax = c.eax + 0x384u;  // 0012608A add eax, 0x384
        Push(c, c.ecx);  // 0012608F push ecx
        Push(c, c.eax);  // 00126090 push eax
        CallAt(c, R32(0x9228E8u), 0x00126097);  // 00126091 call [0x009228E8]
        c.edx = R32(0x922EE0u);  // 00126097 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x384u);  // 0012609D mov eax, [edx+0x384]
        Push(c, 0x0u);  // 001260A3 push 0x00
        Push(c, c.eax);  // 001260A5 push eax
        CallAt(c, R32(0x922A78u), 0x001260AC);  // 001260A6 call [0x00922A78]
        c.eax = R32(0x922EE0u);  // 001260AC mov eax, [0x00922EE0]
        c.esp = c.esp + 0x44u;  // 001260B1 add esp, 0x44
        c.eax = c.eax + 0x384u;  // 001260B4 add eax, 0x384
        Push(c, 0x3F99999Au);  // 001260B9 push 0x3F99999A
        Push(c, c.eax);  // 001260BE push eax
        CallAt(c, R32(0x92290Cu), 0x001260C5);  // 001260BF call [0x0092290C]
        c.ecx = R32(0x922EE0u);  // 001260C5 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x384u);  // 001260CB mov edx, [ecx+0x384]
        Push(c, 0xC8u);  // 001260D1 push 0xC8
        Push(c, c.edx);  // 001260D6 push edx
        CallAt(c, R32(0x922A78u), 0x001260DD);  // 001260D7 call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 001260DD add esp, 0x10
    }
    Push(c, 0x3FC00000u);  // 001260E0 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x001260EA);  // 001260E5 call 0x0011E4F0
    c.eax = R32(c.esp + 0x1Cu);  // 001260EA mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001260EE add esp, 0x04
    if (c.eax != 0) {  // 001260F3 jz 0x001261F7
        c.eax = c.esp;  // 001260F9 lea eax, [esp]
        Push(c, c.eax);  // 001260FC push eax
        CallAt(c, R32(0x92248Cu), 0x00126103);  // 001260FD call [0x0092248C]
        c.eax = R32(c.eax);  // 00126103 mov eax, [eax]
        c.ecx = R32(0x922EE0u);  // 00126105 mov ecx, [0x00922EE0]
        W32(c.ecx + 0x31Cu, c.eax);  // 0012610B mov [ecx+0x31C], eax
        c.edx = R32(0x922EE0u);  // 00126111 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x31Cu);  // 00126117 mov eax, [edx+0x31C]
        Push(c, 0x140u);  // 0012611D push 0x140
        Push(c, c.eax);  // 00126122 push eax
        CallAt(c, R32(0x922A48u), 0x00126129);  // 00126123 call [0x00922A48]
        c.ecx = R32(0x922EE0u);  // 00126129 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x31Cu);  // 0012612F mov edx, [ecx+0x31C]
        Push(c, 0x104u);  // 00126135 push 0x104
        Push(c, c.edx);  // 0012613A push edx
        CallAt(c, R32(0x922A50u), 0x00126141);  // 0012613B call [0x00922A50]
        c.eax = R32(0x922EE0u);  // 00126141 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x31Cu);  // 00126146 mov ecx, [eax+0x31C]
        Push(c, 0x1u);  // 0012614C push 0x01
        Push(c, c.ecx);  // 0012614E push ecx
        CallAt(c, R32(0x922A58u), 0x00126155);  // 0012614F call [0x00922A58]
        c.edx = R32(0x922EE0u);  // 00126155 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x31Cu);  // 0012615B mov eax, [edx+0x31C]
        Push(c, 0x1u);  // 00126161 push 0x01
        Push(c, c.eax);  // 00126163 push eax
        CallAt(c, R32(0x922A60u), 0x0012616A);  // 00126164 call [0x00922A60]
        c.ecx = R32(0x922EE0u);  // 0012616A mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x31Cu);  // 00126170 mov edx, [ecx+0x31C]
        Push(c, 0x3F800000u);  // 00126176 push 0x3F800000
        Push(c, c.edx);  // 0012617B push edx
        CallAt(c, R32(0x922A68u), 0x00126182);  // 0012617C call [0x00922A68]
        c.eax = R32(0x922EE0u);  // 00126182 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x31Cu);  // 00126187 mov ecx, [eax+0x31C]
        Push(c, 0x3FC00000u);  // 0012618D push 0x3FC00000
        Push(c, c.ecx);  // 00126192 push ecx
        CallAt(c, R32(0x922A70u), 0x00126199);  // 00126193 call [0x00922A70]
        c.eax = R32(0x922EE0u);  // 00126199 mov eax, [0x00922EE0]
        c.edx = c.esp + 0x4Cu;  // 0012619E lea edx, [esp+0x4C]
        c.eax = c.eax + 0x31Cu;  // 001261A2 add eax, 0x31C
        Push(c, c.edx);  // 001261A7 push edx
        Push(c, c.eax);  // 001261A8 push eax
        CallAt(c, R32(0x9228E8u), 0x001261AF);  // 001261A9 call [0x009228E8]
        c.eax = R32(0x922EE0u);  // 001261AF mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x31Cu);  // 001261B4 mov ecx, [eax+0x31C]
        Push(c, 0x0u);  // 001261BA push 0x00
        Push(c, c.ecx);  // 001261BC push ecx
        CallAt(c, R32(0x922A78u), 0x001261C3);  // 001261BD call [0x00922A78]
        c.eax = R32(0x922EE0u);  // 001261C3 mov eax, [0x00922EE0]
        c.esp = c.esp + 0x44u;  // 001261C8 add esp, 0x44
        c.eax = c.eax + 0x31Cu;  // 001261CB add eax, 0x31C
        Push(c, 0x3F99999Au);  // 001261D0 push 0x3F99999A
        Push(c, c.eax);  // 001261D5 push eax
        CallAt(c, R32(0x92290Cu), 0x001261DC);  // 001261D6 call [0x0092290C]
        c.edx = R32(0x922EE0u);  // 001261DC mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x31Cu);  // 001261E2 mov eax, [edx+0x31C]
        Push(c, 0xC8u);  // 001261E8 push 0xC8
        Push(c, c.eax);  // 001261ED push eax
        CallAt(c, R32(0x922A78u), 0x001261F4);  // 001261EE call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 001261F4 add esp, 0x10
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001261F7 mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 001261FD jz 0x00126302
        c.ecx = c.esp;  // 00126203 lea ecx, [esp]
        Push(c, c.ecx);  // 00126206 push ecx
        CallAt(c, R32(0x92248Cu), 0x0012620D);  // 00126207 call [0x0092248C]
        c.eax = R32(c.eax);  // 0012620D mov eax, [eax]
        c.edx = R32(0x922EE0u);  // 0012620F mov edx, [0x00922EE0]
        W32(c.edx + 0x320u, c.eax);  // 00126215 mov [edx+0x320], eax
        c.eax = R32(0x922EE0u);  // 0012621B mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x320u);  // 00126220 mov ecx, [eax+0x320]
        Push(c, 0x140u);  // 00126226 push 0x140
        Push(c, c.ecx);  // 0012622B push ecx
        CallAt(c, R32(0x922A48u), 0x00126232);  // 0012622C call [0x00922A48]
        c.edx = R32(0x922EE0u);  // 00126232 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x320u);  // 00126238 mov eax, [edx+0x320]
        Push(c, 0x122u);  // 0012623E push 0x122
        Push(c, c.eax);  // 00126243 push eax
        CallAt(c, R32(0x922A50u), 0x0012624A);  // 00126244 call [0x00922A50]
        c.ecx = R32(0x922EE0u);  // 0012624A mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x320u);  // 00126250 mov edx, [ecx+0x320]
        Push(c, 0x1u);  // 00126256 push 0x01
        Push(c, c.edx);  // 00126258 push edx
        CallAt(c, R32(0x922A58u), 0x0012625F);  // 00126259 call [0x00922A58]
        c.eax = R32(0x922EE0u);  // 0012625F mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x320u);  // 00126264 mov ecx, [eax+0x320]
        Push(c, 0x1u);  // 0012626A push 0x01
        Push(c, c.ecx);  // 0012626C push ecx
        CallAt(c, R32(0x922A60u), 0x00126273);  // 0012626D call [0x00922A60]
        c.edx = R32(0x922EE0u);  // 00126273 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x320u);  // 00126279 mov eax, [edx+0x320]
        Push(c, 0x3F800000u);  // 0012627F push 0x3F800000
        Push(c, c.eax);  // 00126284 push eax
        CallAt(c, R32(0x922A68u), 0x0012628B);  // 00126285 call [0x00922A68]
        c.ecx = R32(0x922EE0u);  // 0012628B mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x320u);  // 00126291 mov edx, [ecx+0x320]
        Push(c, 0x3FC00000u);  // 00126297 push 0x3FC00000
        Push(c, c.edx);  // 0012629C push edx
        CallAt(c, R32(0x922A70u), 0x001262A3);  // 0012629D call [0x00922A70]
        c.eax = R32(0x922EE0u);  // 001262A3 mov eax, [0x00922EE0]
        c.ecx = c.esp + 0x50u;  // 001262A8 lea ecx, [esp+0x50]
        c.eax = c.eax + 0x320u;  // 001262AC add eax, 0x320
        Push(c, c.ecx);  // 001262B1 push ecx
        Push(c, c.eax);  // 001262B2 push eax
        CallAt(c, R32(0x9228E8u), 0x001262B9);  // 001262B3 call [0x009228E8]
        c.edx = R32(0x922EE0u);  // 001262B9 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x320u);  // 001262BF mov eax, [edx+0x320]
        Push(c, 0x0u);  // 001262C5 push 0x00
        Push(c, c.eax);  // 001262C7 push eax
        CallAt(c, R32(0x922A78u), 0x001262CE);  // 001262C8 call [0x00922A78]
        c.eax = R32(0x922EE0u);  // 001262CE mov eax, [0x00922EE0]
        c.esp = c.esp + 0x44u;  // 001262D3 add esp, 0x44
        c.eax = c.eax + 0x320u;  // 001262D6 add eax, 0x320
        Push(c, 0x3F99999Au);  // 001262DB push 0x3F99999A
        Push(c, c.eax);  // 001262E0 push eax
        CallAt(c, R32(0x92290Cu), 0x001262E7);  // 001262E1 call [0x0092290C]
        c.ecx = R32(0x922EE0u);  // 001262E7 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x320u);  // 001262ED mov edx, [ecx+0x320]
        Push(c, 0xC8u);  // 001262F3 push 0xC8
        Push(c, c.edx);  // 001262F8 push edx
        CallAt(c, R32(0x922A78u), 0x001262FF);  // 001262F9 call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 001262FF add esp, 0x10
    }
    c.eax = R32(c.esp + 0x20u);  // 00126302 mov eax, [esp+0x20]
    if (c.eax != 0) {  // 00126308 jz 0x0012640D
        c.eax = c.esp + 0x4u;  // 0012630E lea eax, [esp+0x04]
        Push(c, c.eax);  // 00126312 push eax
        CallAt(c, R32(0x92248Cu), 0x00126319);  // 00126313 call [0x0092248C]
        c.eax = R32(c.eax);  // 00126319 mov eax, [eax]
        c.ecx = R32(0x922EE0u);  // 0012631B mov ecx, [0x00922EE0]
        W32(c.ecx + 0x5D8u, c.eax);  // 00126321 mov [ecx+0x5D8], eax
        c.edx = R32(0x922EE0u);  // 00126327 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x5D8u);  // 0012632D mov eax, [edx+0x5D8]
        Push(c, 0x140u);  // 00126333 push 0x140
        Push(c, c.eax);  // 00126338 push eax
        CallAt(c, R32(0x922A48u), 0x0012633F);  // 00126339 call [0x00922A48]
        c.ecx = R32(0x922EE0u);  // 0012633F mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x5D8u);  // 00126345 mov edx, [ecx+0x5D8]
        Push(c, 0x140u);  // 0012634B push 0x140
        Push(c, c.edx);  // 00126350 push edx
        CallAt(c, R32(0x922A50u), 0x00126357);  // 00126351 call [0x00922A50]
        c.eax = R32(0x922EE0u);  // 00126357 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x5D8u);  // 0012635C mov ecx, [eax+0x5D8]
        Push(c, 0x1u);  // 00126362 push 0x01
        Push(c, c.ecx);  // 00126364 push ecx
        CallAt(c, R32(0x922A58u), 0x0012636B);  // 00126365 call [0x00922A58]
        c.edx = R32(0x922EE0u);  // 0012636B mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x5D8u);  // 00126371 mov eax, [edx+0x5D8]
        Push(c, 0x1u);  // 00126377 push 0x01
        Push(c, c.eax);  // 00126379 push eax
        CallAt(c, R32(0x922A60u), 0x00126380);  // 0012637A call [0x00922A60]
        c.ecx = R32(0x922EE0u);  // 00126380 mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x5D8u);  // 00126386 mov edx, [ecx+0x5D8]
        Push(c, 0x3F800000u);  // 0012638C push 0x3F800000
        Push(c, c.edx);  // 00126391 push edx
        CallAt(c, R32(0x922A68u), 0x00126398);  // 00126392 call [0x00922A68]
        c.eax = R32(0x922EE0u);  // 00126398 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x5D8u);  // 0012639D mov ecx, [eax+0x5D8]
        Push(c, 0x3FC00000u);  // 001263A3 push 0x3FC00000
        Push(c, c.ecx);  // 001263A8 push ecx
        CallAt(c, R32(0x922A70u), 0x001263AF);  // 001263A9 call [0x00922A70]
        c.eax = R32(0x922EE0u);  // 001263AF mov eax, [0x00922EE0]
        c.edx = c.esp + 0x54u;  // 001263B4 lea edx, [esp+0x54]
        c.eax = c.eax + 0x5D8u;  // 001263B8 add eax, 0x5D8
        Push(c, c.edx);  // 001263BD push edx
        Push(c, c.eax);  // 001263BE push eax
        CallAt(c, R32(0x9228E8u), 0x001263C5);  // 001263BF call [0x009228E8]
        c.eax = R32(0x922EE0u);  // 001263C5 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x5D8u);  // 001263CA mov ecx, [eax+0x5D8]
        Push(c, 0x0u);  // 001263D0 push 0x00
        Push(c, c.ecx);  // 001263D2 push ecx
        CallAt(c, R32(0x922A78u), 0x001263D9);  // 001263D3 call [0x00922A78]
        c.eax = R32(0x922EE0u);  // 001263D9 mov eax, [0x00922EE0]
        c.esp = c.esp + 0x44u;  // 001263DE add esp, 0x44
        c.eax = c.eax + 0x5D8u;  // 001263E1 add eax, 0x5D8
        Push(c, 0x3F99999Au);  // 001263E6 push 0x3F99999A
        Push(c, c.eax);  // 001263EB push eax
        CallAt(c, R32(0x92290Cu), 0x001263F2);  // 001263EC call [0x0092290C]
        c.edx = R32(0x922EE0u);  // 001263F2 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x5D8u);  // 001263F8 mov eax, [edx+0x5D8]
        Push(c, 0xC8u);  // 001263FE push 0xC8
        Push(c, c.eax);  // 00126403 push eax
        CallAt(c, R32(0x922A78u), 0x0012640A);  // 00126404 call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 0012640A add esp, 0x10
    }
    Push(c, 0x400CCCCDu);  // 0012640D push 0x400CCCCD
    CallAt(c, 0x0011E4F0, 0x00126417);  // 00126412 call 0x0011E4F0
    c.edx = R32(0x922EE0u);  // 00126417 mov edx, [0x00922EE0]
    c.ecx = R32(c.edx + 0x5ACu);  // 0012641D mov ecx, [edx+0x5AC]
    c.esp = c.esp + 0x4u;  // 00126423 add esp, 0x04
    W32(c.esp, c.ecx);  // 00126426 mov [esp], ecx
    LoadSS(c, 0, R32(c.esp));  // 00126429 movss xmm0, dword ptr [esp]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00126435 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012647C;  // 00126439 jnp 0x0012647C
    c.xmm[1] = X86Xmm{};  // 0012643B xorps xmm1, xmm1
    W32(c.esp, c.ecx);  // 0012643E mov [esp], ecx
    LoadSS(c, 0, R32(c.esp));  // 00126441 movss xmm0, dword ptr [esp]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 00126449 jbe 0x00126452
        c.eax = 0x1u;  // 0012644B mov eax, 0x01
        goto loc_00126454;  // 00126450 jmp 0x00126454
    }
    c.eax = 0u;  // 00126452 xor eax, eax
loc_00126454:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00126454 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0012645B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012647C;  // 0012645F jnp 0x0012647C
    c.ecx = R32(c.edx + 0x5ACu);  // 00126461 mov ecx, [edx+0x5AC]
    c.edx = c.ecx;  // 00126467 mov edx, ecx
    Push(c, c.edx);  // 00126469 push edx
    W32(c.esp + 0x4u, c.ecx);  // 0012646A mov [esp+0x04], ecx
    CallAt(c, 0x0011E4F0, 0x00126473);  // 0012646E call 0x0011E4F0
    c.edx = R32(0x922EE0u);  // 00126473 mov edx, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 00126479 add esp, 0x04
loc_0012647C:
    if (c.edx != 0) {  // 0012647E jz 0x00126485
        c.eax = c.edx + 0x4u;  // 00126480 lea eax, [edx+0x04]
        goto loc_00126487;  // 00126483 jmp 0x00126487
    }
    c.eax = 0u;  // 00126485 xor eax, eax
loc_00126487:
    c.eax = R32(c.eax);  // 00126487 mov eax, [eax]
    Push(c, 0xCC232F0Fu);  // 00126489 push 0xCC232F0F
    Push(c, c.eax);  // 0012648E push eax
    CallAt(c, R32(0x9221A4u), 0x00126495);  // 0012648F call [0x009221A4]
    Push(c, 0x3F800000u);  // 00126495 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0012649F);  // 0012649A call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 0012649F mov eax, [0x00922EE0]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x260u)));  // 001264A4 mov cl, byte ptr [eax+0x260]
    c.esp = c.esp + 0xCu;  // 001264AA add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_001264CD;  // 001264AF jz 0x001264CD
loc_001264B1:
    Push(c, 0x3DCCCCCDu);  // 001264B1 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x001264BB);  // 001264B6 call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 001264BB mov eax, [0x00922EE0]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x260u)));  // 001264C0 mov cl, byte ptr [eax+0x260]
    c.esp = c.esp + 0x4u;  // 001264C6 add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_001264B1;  // 001264CB jnz 0x001264B1
loc_001264CD:
    c.eax = c.eax + 0x2E0u;  // 001264CD add eax, 0x2E0
    Push(c, 0x3FC00000u);  // 001264D2 push 0x3FC00000
    Push(c, c.eax);  // 001264D7 push eax
    CallAt(c, R32(0x92290Cu), 0x001264DE);  // 001264D8 call [0x0092290C]
    c.eax = R32(0x922EE0u);  // 001264DE mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x2E0u);  // 001264E3 mov ecx, [eax+0x2E0]
    Push(c, 0x0u);  // 001264E9 push 0x00
    Push(c, c.ecx);  // 001264EB push ecx
    CallAt(c, R32(0x922A78u), 0x001264F2);  // 001264EC call [0x00922A78]
    c.eax = R32(0x922EE0u);  // 001264F2 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 001264F7 add esp, 0x10
    if (c.eax != 0) {  // 001264FC jz 0x00126503
        c.eax = c.eax + 0x4u;  // 001264FE add eax, 0x04
        goto loc_00126505;  // 00126501 jmp 0x00126505
    }
    c.eax = 0u;  // 00126503 xor eax, eax
loc_00126505:
    c.eax = R32(c.eax);  // 00126505 mov eax, [eax]
    Push(c, 0x5DA71CC2u);  // 00126507 push 0x5DA71CC2
    Push(c, c.eax);  // 0012650C push eax
    CallAt(c, R32(0x9221A4u), 0x00126513);  // 0012650D call [0x009221A4]
    Push(c, 0x3F000000u);  // 00126513 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0012651D);  // 00126518 call 0x0011E4F0
    c.edx = R32(0x922EE0u);  // 0012651D mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 00126523 mov eax, [edx+0x7F8]
    Push(c, 0x0u);  // 00126529 push 0x00
    Push(c, c.eax);  // 0012652B push eax
    CallAt(c, R32(0x922844u), 0x00126532);  // 0012652C call [0x00922844]
    c.eax = R32(0x922EE0u);  // 00126532 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x14u;  // 00126537 add esp, 0x14
    if (c.eax != 0) {  // 0012653C jz 0x00126543
        c.eax = c.eax + 0x4u;  // 0012653E add eax, 0x04
        goto loc_00126545;  // 00126541 jmp 0x00126545
    }
    c.eax = 0u;  // 00126543 xor eax, eax
loc_00126545:
    c.eax = R32(c.eax);  // 00126545 mov eax, [eax]
    Push(c, 0xD06E3679u);  // 00126547 push 0xD06E3679
    Push(c, c.eax);  // 0012654C push eax
    CallAt(c, R32(0x9221A4u), 0x00126553);  // 0012654D call [0x009221A4]
    c.eax = R32(c.esp + 0x2Cu);  // 00126553 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x8u;  // 00126557 add esp, 0x08
    if (c.eax != 0) {  // 0012655C jz 0x0012658B
        c.eax = R32(0x922EE0u);  // 0012655E mov eax, [0x00922EE0]
        c.eax = c.eax + 0x384u;  // 00126563 add eax, 0x384
        Push(c, 0x3F99999Au);  // 00126568 push 0x3F99999A
        Push(c, c.eax);  // 0012656D push eax
        CallAt(c, R32(0x92290Cu), 0x00126574);  // 0012656E call [0x0092290C]
        c.eax = R32(0x922EE0u);  // 00126574 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x384u);  // 00126579 mov ecx, [eax+0x384]
        Push(c, 0x0u);  // 0012657F push 0x00
        Push(c, c.ecx);  // 00126581 push ecx
        CallAt(c, R32(0x922A78u), 0x00126588);  // 00126582 call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 00126588 add esp, 0x10
    }
    c.eax = R32(c.esp + 0x18u);  // 0012658B mov eax, [esp+0x18]
    if (c.eax != 0) {  // 00126591 jz 0x001265C1
        c.eax = R32(0x922EE0u);  // 00126593 mov eax, [0x00922EE0]
        c.eax = c.eax + 0x31Cu;  // 00126598 add eax, 0x31C
        Push(c, 0x3FC00000u);  // 0012659D push 0x3FC00000
        Push(c, c.eax);  // 001265A2 push eax
        CallAt(c, R32(0x92290Cu), 0x001265A9);  // 001265A3 call [0x0092290C]
        c.edx = R32(0x922EE0u);  // 001265A9 mov edx, [0x00922EE0]
        c.eax = R32(c.edx + 0x31Cu);  // 001265AF mov eax, [edx+0x31C]
        Push(c, 0x0u);  // 001265B5 push 0x00
        Push(c, c.eax);  // 001265B7 push eax
        CallAt(c, R32(0x922A78u), 0x001265BE);  // 001265B8 call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 001265BE add esp, 0x10
    }
    c.eax = R32(c.esp + 0x1Cu);  // 001265C1 mov eax, [esp+0x1C]
    if (c.eax != 0) {  // 001265C7 jz 0x001265F7
        c.eax = R32(0x922EE0u);  // 001265C9 mov eax, [0x00922EE0]
        c.eax = c.eax + 0x320u;  // 001265CE add eax, 0x320
        Push(c, 0x3FC00000u);  // 001265D3 push 0x3FC00000
        Push(c, c.eax);  // 001265D8 push eax
        CallAt(c, R32(0x92290Cu), 0x001265DF);  // 001265D9 call [0x0092290C]
        c.ecx = R32(0x922EE0u);  // 001265DF mov ecx, [0x00922EE0]
        c.edx = R32(c.ecx + 0x320u);  // 001265E5 mov edx, [ecx+0x320]
        Push(c, 0x0u);  // 001265EB push 0x00
        Push(c, c.edx);  // 001265ED push edx
        CallAt(c, R32(0x922A78u), 0x001265F4);  // 001265EE call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 001265F4 add esp, 0x10
    }
    c.eax = R32(c.esp + 0x20u);  // 001265F7 mov eax, [esp+0x20]
    if (c.eax != 0) {  // 001265FD jz 0x0012662C
        c.eax = R32(0x922EE0u);  // 001265FF mov eax, [0x00922EE0]
        c.eax = c.eax + 0x5D8u;  // 00126604 add eax, 0x5D8
        Push(c, 0x3FC00000u);  // 00126609 push 0x3FC00000
        Push(c, c.eax);  // 0012660E push eax
        CallAt(c, R32(0x92290Cu), 0x00126615);  // 0012660F call [0x0092290C]
        c.eax = R32(0x922EE0u);  // 00126615 mov eax, [0x00922EE0]
        c.ecx = R32(c.eax + 0x5D8u);  // 0012661A mov ecx, [eax+0x5D8]
        Push(c, 0x0u);  // 00126620 push 0x00
        Push(c, c.ecx);  // 00126622 push ecx
        CallAt(c, R32(0x922A78u), 0x00126629);  // 00126623 call [0x00922A78]
        c.esp = c.esp + 0x10u;  // 00126629 add esp, 0x10
    }
    Push(c, 0x3FCCCCCDu);  // 0012662C push 0x3FCCCCCD
    CallAt(c, 0x0011E4F0, 0x00126636);  // 00126631 call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 00126636 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x2E0u;  // 0012663B add eax, 0x2E0
    Push(c, c.eax);  // 00126640 push eax
    CallAt(c, R32(0x92291Cu), 0x00126647);  // 00126641 call [0x0092291C]
    c.eax = R32(0x922EE0u);  // 00126647 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x31Cu;  // 0012664C add eax, 0x31C
    Push(c, c.eax);  // 00126651 push eax
    CallAt(c, R32(0x92291Cu), 0x00126658);  // 00126652 call [0x0092291C]
    c.eax = R32(0x922EE0u);  // 00126658 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x320u;  // 0012665D add eax, 0x320
    Push(c, c.eax);  // 00126662 push eax
    CallAt(c, R32(0x92291Cu), 0x00126669);  // 00126663 call [0x0092291C]
    c.eax = R32(0x922EE0u);  // 00126669 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x5D8u;  // 0012666E add eax, 0x5D8
    Push(c, c.eax);  // 00126673 push eax
    CallAt(c, R32(0x92291Cu), 0x0012667A);  // 00126674 call [0x0092291C]
    c.eax = R32(0x922EE0u);  // 0012667A mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x384u);  // 0012667F mov ecx, [eax+0x384]
    c.eax = c.eax + 0x384u;  // 00126685 add eax, 0x384
    c.esp = c.esp + 0x14u;  // 0012668A add esp, 0x14
    if (c.ecx == 0xFFFFFFFFu) goto loc_0012669C;  // 00126690 jz 0x0012669C
    Push(c, c.eax);  // 00126692 push eax
    CallAt(c, R32(0x92291Cu), 0x00126699);  // 00126693 call [0x0092291C]
    c.esp = c.esp + 0x4u;  // 00126699 add esp, 0x04
loc_0012669C:
    c.ecx = c.esp + 0x18u;  // 0012669C lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x2u));  // 001266A0 mov byte ptr [esp+0x10], 0x02
    CallAt(c, 0x0011D640, 0x001266AA);  // 001266A5 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 001266AA lea ecx, [esp+0x1C]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 001266AE mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x001266B8);  // 001266B3 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 001266B8 lea ecx, [esp+0x20]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 001266BC mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x001266C6);  // 001266C1 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 001266C6 lea ecx, [esp+0x24]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 001266CA mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001266D7);  // 001266D2 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 001266D7 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 001266DB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 001266E2 add esp, 0x14
    return Ret(c);  // 001266E5 ret
}

// BroScr_SetupLevelInfo (00126A30): (the map's name, the player) the level's own settings by its map's name (prologue to credits; testmap for others): the level name pictures of the dead and victory screens, the level's variables and team, the player's health and the weapons with their ammunition, one of them in the hand
void BroScr_SetupLevelInfo(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00126A30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00126A36 push 0xFFFFFFFF
    Push(c, 0x36B6C2u);  // 00126A38 push 0x36B6C2
    Push(c, c.eax);  // 00126A3D push eax
    W32(c.fs_base, c.esp);  // 00126A3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00126A45 sub esp, 0x08
    Push(c, c.esi);  // 00126A48 push esi
    Push(c, 0x80DA58u);  // 00126A49 push 0x80DA58
    Push(c, 0x824544u);  // 00126A4E push 0x824544
    CallAt(c, R32(0x9222E4u), 0x00126A59);  // 00126A53 call [0x009222E4]
    c.eax = R32(0x922EE0u);  // 00126A59 mov eax, [0x00922EE0]
    W8(c.eax + 0x7F4u, uint8_t(0x0u));  // 00126A5E mov byte ptr [eax+0x7F4], 0x00
    c.ecx = R32(0x922EE0u);  // 00126A65 mov ecx, [0x00922EE0]
    c.eax = R32(c.ecx + 0x64u);  // 00126A6B mov eax, [ecx+0x64]
    c.ecx = c.ecx + 0x64u;  // 00126A6E add ecx, 0x64
    c.esp = c.esp + 0x8u;  // 00126A71 add esp, 0x08
    if (c.eax == 0) {  // 00126A76 jnz 0x00126A82
        Push(c, 0x8236B8u);  // 00126A78 push 0x8236B8
        CallAt(c, 0x0011DD20, 0x00126A82);  // 00126A7D call 0x0011DD20
    }
    c.ecx = R32(0x922EE0u);  // 00126A82 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00126A88 add ecx, 0x1C4
    Push(c, 0x82453Cu);  // 00126A8E push 0x82453C
    Push(c, c.ecx);  // 00126A93 push ecx
    CallAt(c, 0x0011D7C0, 0x00126A99);  // 00126A94 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126A99 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00126A9E jz 0x00126B0E
        Push(c, 0x82450Cu);  // 00126AA0 push 0x82450C
        Push(c, 0x838E50u);  // 00126AA5 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00126AB0);  // 00126AAA call [0x009222E4]
        Push(c, 0x82450Cu);  // 00126AB0 push 0x82450C
        Push(c, 0x838E18u);  // 00126AB5 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00126AC0);  // 00126ABA call [0x009222E4]
        c.edx = R32(c.esp + 0x2Cu);  // 00126AC0 mov edx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00126AC4 add esp, 0x0C
        c.eax = c.esp;  // 00126AC7 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00126AC9 mov [esp+0x08], esp
        W32(c.eax, c.edx);  // 00126ACD mov [eax], edx
        CallAt(c, 0x00121270, 0x00126AD4);  // 00126ACF call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00126AD4 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00126ADA add esp, 0x04
        Push(c, 0x8236B8u);  // 00126ADD push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00126AE2 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00126AEA);  // 00126AE5 call 0x0011DD20
        c.eax = R32(0x922EECu);  // 00126AEA mov eax, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00126AEF push 0x3F800000
        Push(c, c.eax);  // 00126AF4 push eax
        CallAt(c, R32(0x922554u), 0x00126AFB);  // 00126AF5 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00126AFB add esp, 0x08
        c.ecx = R32(c.esp + 0xCu);  // 00126AFE mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00126B02 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00126B09 pop esi
        c.esp = c.esp + 0x14u;  // 00126B0A add esp, 0x14
        return Ret(c);  // 00126B0D ret
    }
    c.ecx = R32(0x922EE0u);  // 00126B0E mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00126B14 add ecx, 0x1C4
    Push(c, 0x8325D0u);  // 00126B1A push 0x8325D0
    Push(c, c.ecx);  // 00126B1F push ecx
    CallAt(c, 0x0011D7C0, 0x00126B25);  // 00126B20 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126B25 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00126B2A jz 0x00126C8C
        Push(c, 0x82450Cu);  // 00126B30 push 0x82450C
        Push(c, 0x838E50u);  // 00126B35 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00126B40);  // 00126B3A call [0x009222E4]
        Push(c, 0x82450Cu);  // 00126B40 push 0x82450C
        Push(c, 0x838E18u);  // 00126B45 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00126B50);  // 00126B4A call [0x009222E4]
        c.edx = R32(c.esp + 0x2Cu);  // 00126B50 mov edx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00126B54 add esp, 0x0C
        c.eax = c.esp;  // 00126B57 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00126B59 mov [esp+0x08], esp
        W32(c.eax, c.edx);  // 00126B5D mov [eax], edx
        CallAt(c, 0x00121270, 0x00126B64);  // 00126B5F call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00126B64 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00126B6A add esp, 0x04
        Push(c, 0x8236B8u);  // 00126B6D push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00126B72 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00126B7A);  // 00126B75 call 0x0011DD20
        c.eax = R32(0x922EECu);  // 00126B7A mov eax, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00126B7F push 0x3F800000
        Push(c, c.eax);  // 00126B84 push eax
        CallAt(c, R32(0x922554u), 0x00126B8B);  // 00126B85 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00126B8B add esp, 0x08
        Push(c, 0x7F88CCu);  // 00126B8E push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 00126B93 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126B9C);  // 00126B97 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00126B9C mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00126BA2 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00126BA6 push ecx
        Push(c, c.edx);  // 00126BA7 push edx
        W32(c.esp + 0x1Cu, 0x0u);  // 00126BA8 mov dword ptr [esp+0x1C], 0x00
        CallAt(c, R32(0x9227C4u), 0x00126BB6);  // 00126BB0 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00126BB6 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00126BB9 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126BBC lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126BC0 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126BC9);  // 00126BC4 call 0x0011D640
        Push(c, 0x7F88C0u);  // 00126BC9 push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00126BCE lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126BD7);  // 00126BD2 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00126BD7 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00126BDD lea eax, [esp+0x04]
        Push(c, c.eax);  // 00126BE1 push eax
        Push(c, c.ecx);  // 00126BE2 push ecx
        W32(c.esp + 0x1Cu, 0x1u);  // 00126BE3 mov dword ptr [esp+0x1C], 0x01
        CallAt(c, R32(0x9227C4u), 0x00126BF1);  // 00126BEB call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00126BF1 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126BF4 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126BF8 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126C01);  // 00126BFC call 0x0011D640
        Push(c, 0x839978u);  // 00126C01 push 0x839978
        c.ecx = c.esp + 0x8u;  // 00126C06 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126C0F);  // 00126C0A call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00126C0F mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 00126C14 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00126C18 push edx
        Push(c, c.eax);  // 00126C19 push eax
        W32(c.esp + 0x1Cu, 0x2u);  // 00126C1A mov dword ptr [esp+0x1C], 0x02
        CallAt(c, R32(0x9227C4u), 0x00126C28);  // 00126C22 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00126C28 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126C2B lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126C2F mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126C38);  // 00126C33 call 0x0011D640
        Push(c, 0x7F88CCu);  // 00126C38 push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 00126C3D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126C46);  // 00126C41 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00126C46 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00126C4C lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00126C50 push ecx
        Push(c, c.edx);  // 00126C51 push edx
        W32(c.esp + 0x1Cu, 0x3u);  // 00126C52 mov dword ptr [esp+0x1C], 0x03
        CallAt(c, R32(0x9227E0u), 0x00126C60);  // 00126C5A call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00126C60 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126C63 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126C67 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126C70);  // 00126C6B call 0x0011D640
        c.eax = R32(0x922EE0u);  // 00126C70 mov eax, [0x00922EE0]
        W8(c.eax + 0x7F4u, uint8_t(0x1u));  // 00126C75 mov byte ptr [eax+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00126C7C mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00126C80 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00126C87 pop esi
        c.esp = c.esp + 0x14u;  // 00126C88 add esp, 0x14
        return Ret(c);  // 00126C8B ret
    }
    c.ecx = R32(0x922EE0u);  // 00126C8C mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00126C92 add ecx, 0x1C4
    Push(c, 0x82BC60u);  // 00126C98 push 0x82BC60
    Push(c, c.ecx);  // 00126C9D push ecx
    CallAt(c, 0x0011D7C0, 0x00126CA3);  // 00126C9E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126CA3 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0012745E;  // 00126CA8 jnz 0x0012745E
    c.edx = R32(0x922EE0u);  // 00126CAE mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 00126CB4 add edx, 0x1C4
    Push(c, 0x82BC58u);  // 00126CBA push 0x82BC58
    Push(c, c.edx);  // 00126CBF push edx
    CallAt(c, 0x0011D7C0, 0x00126CC5);  // 00126CC0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126CC5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00126CCA jz 0x00126D47
        Push(c, 0x82450Cu);  // 00126CCC push 0x82450C
        Push(c, 0x838E50u);  // 00126CD1 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00126CDC);  // 00126CD6 call [0x009222E4]
        Push(c, 0x82450Cu);  // 00126CDC push 0x82450C
        Push(c, 0x838E18u);  // 00126CE1 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00126CEC);  // 00126CE6 call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 00126CEC mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00126CF0 add esp, 0x0C
        c.eax = c.esp;  // 00126CF3 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00126CF5 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00126CF9 mov [eax], ecx
        CallAt(c, 0x00121270, 0x00126D00);  // 00126CFB call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00126D00 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00126D06 add esp, 0x04
        Push(c, 0x8236B8u);  // 00126D09 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00126D0E add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00126D16);  // 00126D11 call 0x0011DD20
        c.edx = R32(0x922EECu);  // 00126D16 mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00126D1C push 0x3F800000
        Push(c, c.edx);  // 00126D21 push edx
        CallAt(c, R32(0x922554u), 0x00126D28);  // 00126D22 call [0x00922554]
        c.eax = R32(0x922EE0u);  // 00126D28 mov eax, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00126D2D add esp, 0x08
        W8(c.eax + 0x7F4u, uint8_t(0x1u));  // 00126D30 mov byte ptr [eax+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00126D37 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00126D3B mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00126D42 pop esi
        c.esp = c.esp + 0x14u;  // 00126D43 add esp, 0x14
        return Ret(c);  // 00126D46 ret
    }
    c.ecx = R32(0x922EE0u);  // 00126D47 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00126D4D add ecx, 0x1C4
    Push(c, 0x82BC48u);  // 00126D53 push 0x82BC48
    Push(c, c.ecx);  // 00126D58 push ecx
    CallAt(c, 0x0011D7C0, 0x00126D5E);  // 00126D59 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126D5E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00126D63 jz 0x00126E8E
        Push(c, 0x82450Cu);  // 00126D69 push 0x82450C
        Push(c, 0x838E50u);  // 00126D6E push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00126D79);  // 00126D73 call [0x009222E4]
        Push(c, 0x82450Cu);  // 00126D79 push 0x82450C
        Push(c, 0x838E18u);  // 00126D7E push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00126D89);  // 00126D83 call [0x009222E4]
        c.edx = R32(c.esp + 0x2Cu);  // 00126D89 mov edx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00126D8D add esp, 0x0C
        c.eax = c.esp;  // 00126D90 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00126D92 mov [esp+0x08], esp
        W32(c.eax, c.edx);  // 00126D96 mov [eax], edx
        CallAt(c, 0x00121270, 0x00126D9D);  // 00126D98 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00126D9D mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00126DA3 add esp, 0x04
        Push(c, 0x8236B8u);  // 00126DA6 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00126DAB add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00126DB3);  // 00126DAE call 0x0011DD20
        c.eax = R32(0x922EECu);  // 00126DB3 mov eax, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00126DB8 push 0x3F800000
        Push(c, c.eax);  // 00126DBD push eax
        CallAt(c, R32(0x922554u), 0x00126DC4);  // 00126DBE call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00126DC4 add esp, 0x08
        Push(c, 0x7F88C0u);  // 00126DC7 push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00126DCC lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126DD5);  // 00126DD0 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00126DD5 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00126DDB lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00126DDF push ecx
        Push(c, c.edx);  // 00126DE0 push edx
        W32(c.esp + 0x1Cu, 0x4u);  // 00126DE1 mov dword ptr [esp+0x1C], 0x04
        CallAt(c, R32(0x9227C4u), 0x00126DEF);  // 00126DE9 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00126DEF or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00126DF2 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126DF5 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126DF9 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126E02);  // 00126DFD call 0x0011D640
        Push(c, 0x839978u);  // 00126E02 push 0x839978
        c.ecx = c.esp + 0x8u;  // 00126E07 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126E10);  // 00126E0B call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00126E10 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00126E16 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00126E1A push eax
        Push(c, c.ecx);  // 00126E1B push ecx
        W32(c.esp + 0x1Cu, 0x5u);  // 00126E1C mov dword ptr [esp+0x1C], 0x05
        CallAt(c, R32(0x9227C4u), 0x00126E2A);  // 00126E24 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00126E2A add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126E2D lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126E31 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126E3A);  // 00126E35 call 0x0011D640
        Push(c, 0x7F88C0u);  // 00126E3A push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00126E3F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126E48);  // 00126E43 call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00126E48 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 00126E4D lea edx, [esp+0x04]
        Push(c, c.edx);  // 00126E51 push edx
        Push(c, c.eax);  // 00126E52 push eax
        W32(c.esp + 0x1Cu, 0x6u);  // 00126E53 mov dword ptr [esp+0x1C], 0x06
        CallAt(c, R32(0x9227E0u), 0x00126E61);  // 00126E5B call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00126E61 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126E64 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126E68 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126E71);  // 00126E6C call 0x0011D640
        c.ecx = R32(0x922EE0u);  // 00126E71 mov ecx, [0x00922EE0]
        W8(c.ecx + 0x7F4u, uint8_t(0x1u));  // 00126E77 mov byte ptr [ecx+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00126E7E mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00126E82 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00126E89 pop esi
        c.esp = c.esp + 0x14u;  // 00126E8A add esp, 0x14
        return Ret(c);  // 00126E8D ret
    }
    c.edx = R32(0x922EE0u);  // 00126E8E mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 00126E94 add edx, 0x1C4
    Push(c, 0x82BC3Cu);  // 00126E9A push 0x82BC3C
    Push(c, c.edx);  // 00126E9F push edx
    CallAt(c, 0x0011D7C0, 0x00126EA5);  // 00126EA0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126EA5 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00126EAA jz 0x00126FD5
        Push(c, 0x82450Cu);  // 00126EB0 push 0x82450C
        Push(c, 0x838E50u);  // 00126EB5 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00126EC0);  // 00126EBA call [0x009222E4]
        Push(c, 0x82450Cu);  // 00126EC0 push 0x82450C
        Push(c, 0x838E18u);  // 00126EC5 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00126ED0);  // 00126ECA call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 00126ED0 mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00126ED4 add esp, 0x0C
        c.eax = c.esp;  // 00126ED7 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00126ED9 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00126EDD mov [eax], ecx
        CallAt(c, 0x00121270, 0x00126EE4);  // 00126EDF call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00126EE4 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00126EEA add esp, 0x04
        Push(c, 0x8236B8u);  // 00126EED push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00126EF2 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00126EFA);  // 00126EF5 call 0x0011DD20
        c.edx = R32(0x922EECu);  // 00126EFA mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00126F00 push 0x3F800000
        Push(c, c.edx);  // 00126F05 push edx
        CallAt(c, R32(0x922554u), 0x00126F0C);  // 00126F06 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00126F0C add esp, 0x08
        Push(c, 0x7F88C0u);  // 00126F0F push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00126F14 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126F1D);  // 00126F18 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00126F1D mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00126F23 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00126F27 push eax
        Push(c, c.ecx);  // 00126F28 push ecx
        W32(c.esp + 0x1Cu, 0x7u);  // 00126F29 mov dword ptr [esp+0x1C], 0x07
        CallAt(c, R32(0x9227C4u), 0x00126F37);  // 00126F31 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00126F37 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00126F3A add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126F3D lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126F41 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126F4A);  // 00126F45 call 0x0011D640
        Push(c, 0x839978u);  // 00126F4A push 0x839978
        c.ecx = c.esp + 0x8u;  // 00126F4F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126F58);  // 00126F53 call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00126F58 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 00126F5D lea edx, [esp+0x04]
        Push(c, c.edx);  // 00126F61 push edx
        Push(c, c.eax);  // 00126F62 push eax
        W32(c.esp + 0x1Cu, 0x8u);  // 00126F63 mov dword ptr [esp+0x1C], 0x08
        CallAt(c, R32(0x9227C4u), 0x00126F71);  // 00126F6B call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00126F71 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126F74 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126F78 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126F81);  // 00126F7C call 0x0011D640
        Push(c, 0x7F88C0u);  // 00126F81 push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00126F86 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00126F8F);  // 00126F8A call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00126F8F mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00126F95 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00126F99 push ecx
        Push(c, c.edx);  // 00126F9A push edx
        W32(c.esp + 0x1Cu, 0x9u);  // 00126F9B mov dword ptr [esp+0x1C], 0x09
        CallAt(c, R32(0x9227E0u), 0x00126FA9);  // 00126FA3 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00126FA9 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00126FAC lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00126FB0 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00126FB9);  // 00126FB4 call 0x0011D640
        c.eax = R32(0x922EE0u);  // 00126FB9 mov eax, [0x00922EE0]
        W8(c.eax + 0x7F4u, uint8_t(0x1u));  // 00126FBE mov byte ptr [eax+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00126FC5 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00126FC9 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00126FD0 pop esi
        c.esp = c.esp + 0x14u;  // 00126FD1 add esp, 0x14
        return Ret(c);  // 00126FD4 ret
    }
    c.ecx = R32(0x922EE0u);  // 00126FD5 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00126FDB add ecx, 0x1C4
    Push(c, 0x82CC0Cu);  // 00126FE1 push 0x82CC0C
    Push(c, c.ecx);  // 00126FE6 push ecx
    CallAt(c, 0x0011D7C0, 0x00126FEC);  // 00126FE7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00126FEC add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0012745E;  // 00126FF1 jnz 0x0012745E
    c.edx = R32(0x922EE0u);  // 00126FF7 mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 00126FFD add edx, 0x1C4
    Push(c, 0x82BC34u);  // 00127003 push 0x82BC34
    Push(c, c.edx);  // 00127008 push edx
    CallAt(c, 0x0011D7C0, 0x0012700E);  // 00127009 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0012700E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00127013 jz 0x0012717D
        Push(c, 0x82450Cu);  // 00127019 push 0x82450C
        Push(c, 0x838E50u);  // 0012701E push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00127029);  // 00127023 call [0x009222E4]
        Push(c, 0x82450Cu);  // 00127029 push 0x82450C
        Push(c, 0x838E18u);  // 0012702E push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00127039);  // 00127033 call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 00127039 mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 0012703D add esp, 0x0C
        c.eax = c.esp;  // 00127040 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00127042 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00127046 mov [eax], ecx
        CallAt(c, 0x00121270, 0x0012704D);  // 00127048 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 0012704D mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00127053 add esp, 0x04
        Push(c, 0x8236B8u);  // 00127056 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 0012705B add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00127063);  // 0012705E call 0x0011DD20
        c.edx = R32(0x922EECu);  // 00127063 mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00127069 push 0x3F800000
        Push(c, c.edx);  // 0012706E push edx
        CallAt(c, R32(0x922554u), 0x00127075);  // 0012706F call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00127075 add esp, 0x08
        Push(c, 0x7F88C0u);  // 00127078 push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 0012707D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127086);  // 00127081 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127086 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 0012708C lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127090 push eax
        Push(c, c.ecx);  // 00127091 push ecx
        W32(c.esp + 0x1Cu, 0xAu);  // 00127092 mov dword ptr [esp+0x1C], 0x0A
        CallAt(c, R32(0x9227C4u), 0x001270A0);  // 0012709A call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 001270A0 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 001270A3 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001270A6 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001270AA mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001270B3);  // 001270AE call 0x0011D640
        Push(c, 0x839978u);  // 001270B3 push 0x839978
        c.ecx = c.esp + 0x8u;  // 001270B8 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001270C1);  // 001270BC call 0x0011EB50
        c.eax = R32(0x922EECu);  // 001270C1 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 001270C6 lea edx, [esp+0x04]
        Push(c, c.edx);  // 001270CA push edx
        Push(c, c.eax);  // 001270CB push eax
        W32(c.esp + 0x1Cu, 0xBu);  // 001270CC mov dword ptr [esp+0x1C], 0x0B
        CallAt(c, R32(0x9227C4u), 0x001270DA);  // 001270D4 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001270DA add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001270DD lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001270E1 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001270EA);  // 001270E5 call 0x0011D640
        Push(c, 0x80D0D4u);  // 001270EA push 0x80D0D4
        c.ecx = c.esp + 0x8u;  // 001270EF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001270F8);  // 001270F3 call 0x0011EB50
        c.ecx = R32(0x922EE0u);  // 001270F8 mov ecx, [0x00922EE0]
        c.eax = R32(c.ecx + 0x7F8u);  // 001270FE mov eax, [ecx+0x7F8]
        c.edx = c.esp + 0x4u;  // 00127104 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00127108 push edx
        Push(c, c.eax);  // 00127109 push eax
        W32(c.esp + 0x1Cu, 0xCu);  // 0012710A mov dword ptr [esp+0x1C], 0x0C
        CallAt(c, R32(0x9227C4u), 0x00127118);  // 00127112 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00127118 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 0012711B lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012711F mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127128);  // 00127123 call 0x0011D640
        Push(c, 0x80D0D4u);  // 00127128 push 0x80D0D4
        c.ecx = c.esp + 0x8u;  // 0012712D lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127136);  // 00127131 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127136 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 0012713C lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127140 push eax
        Push(c, c.ecx);  // 00127141 push ecx
        W32(c.esp + 0x1Cu, 0xDu);  // 00127142 mov dword ptr [esp+0x1C], 0x0D
        CallAt(c, R32(0x9227E0u), 0x00127150);  // 0012714A call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00127150 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127153 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127157 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127160);  // 0012715B call 0x0011D640
        c.edx = R32(0x922EE0u);  // 00127160 mov edx, [0x00922EE0]
        W8(c.edx + 0x7F4u, uint8_t(0x1u));  // 00127166 mov byte ptr [edx+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 0012716D mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00127171 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00127178 pop esi
        c.esp = c.esp + 0x14u;  // 00127179 add esp, 0x14
        return Ret(c);  // 0012717C ret
    }
    c.eax = R32(0x922EE0u);  // 0012717D mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 00127182 add eax, 0x1C4
    Push(c, 0x82BC28u);  // 00127187 push 0x82BC28
    Push(c, c.eax);  // 0012718C push eax
    CallAt(c, 0x0011D7C0, 0x00127192);  // 0012718D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00127192 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00127197 jz 0x001272C2
        Push(c, 0x82450Cu);  // 0012719D push 0x82450C
        Push(c, 0x838E50u);  // 001271A2 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x001271AD);  // 001271A7 call [0x009222E4]
        Push(c, 0x82450Cu);  // 001271AD push 0x82450C
        Push(c, 0x838E18u);  // 001271B2 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x001271BD);  // 001271B7 call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 001271BD mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 001271C1 add esp, 0x0C
        c.eax = c.esp;  // 001271C4 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 001271C6 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 001271CA mov [eax], ecx
        CallAt(c, 0x00121270, 0x001271D1);  // 001271CC call 0x00121270
        c.ecx = R32(0x922EE0u);  // 001271D1 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 001271D7 add esp, 0x04
        Push(c, 0x8236B8u);  // 001271DA push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 001271DF add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x001271E7);  // 001271E2 call 0x0011DD20
        c.edx = R32(0x922EECu);  // 001271E7 mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 001271ED push 0x3F800000
        Push(c, c.edx);  // 001271F2 push edx
        CallAt(c, R32(0x922554u), 0x001271F9);  // 001271F3 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 001271F9 add esp, 0x08
        Push(c, 0x81F5B0u);  // 001271FC push 0x81F5B0
        c.ecx = c.esp + 0x8u;  // 00127201 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0012720A);  // 00127205 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 0012720A mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127210 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127214 push eax
        Push(c, c.ecx);  // 00127215 push ecx
        W32(c.esp + 0x1Cu, 0xEu);  // 00127216 mov dword ptr [esp+0x1C], 0x0E
        CallAt(c, R32(0x9227C4u), 0x00127224);  // 0012721E call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00127224 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00127227 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 0012722A lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012722E mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127237);  // 00127232 call 0x0011D640
        Push(c, 0x839978u);  // 00127237 push 0x839978
        c.ecx = c.esp + 0x8u;  // 0012723C lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127245);  // 00127240 call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00127245 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 0012724A lea edx, [esp+0x04]
        Push(c, c.edx);  // 0012724E push edx
        Push(c, c.eax);  // 0012724F push eax
        W32(c.esp + 0x1Cu, 0xFu);  // 00127250 mov dword ptr [esp+0x1C], 0x0F
        CallAt(c, R32(0x9227C4u), 0x0012725E);  // 00127258 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 0012725E add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127261 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127265 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0012726E);  // 00127269 call 0x0011D640
        Push(c, 0x81F5B0u);  // 0012726E push 0x81F5B0
        c.ecx = c.esp + 0x8u;  // 00127273 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0012727C);  // 00127277 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 0012727C mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00127282 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00127286 push ecx
        Push(c, c.edx);  // 00127287 push edx
        W32(c.esp + 0x1Cu, 0x10u);  // 00127288 mov dword ptr [esp+0x1C], 0x10
        CallAt(c, R32(0x9227E0u), 0x00127296);  // 00127290 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00127296 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127299 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012729D mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001272A6);  // 001272A1 call 0x0011D640
        c.eax = R32(0x922EE0u);  // 001272A6 mov eax, [0x00922EE0]
        W8(c.eax + 0x7F4u, uint8_t(0x1u));  // 001272AB mov byte ptr [eax+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 001272B2 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 001272B6 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 001272BD pop esi
        c.esp = c.esp + 0x14u;  // 001272BE add esp, 0x14
        return Ret(c);  // 001272C1 ret
    }
    c.ecx = R32(0x922EE0u);  // 001272C2 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 001272C8 add ecx, 0x1C4
    Push(c, 0x82BC20u);  // 001272CE push 0x82BC20
    Push(c, c.ecx);  // 001272D3 push ecx
    CallAt(c, 0x0011D7C0, 0x001272D9);  // 001272D4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001272D9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001272DE jz 0x00127440
        Push(c, 0x82450Cu);  // 001272E4 push 0x82450C
        Push(c, 0x838E50u);  // 001272E9 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x001272F4);  // 001272EE call [0x009222E4]
        Push(c, 0x82450Cu);  // 001272F4 push 0x82450C
        Push(c, 0x838E18u);  // 001272F9 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00127304);  // 001272FE call [0x009222E4]
        c.edx = R32(c.esp + 0x2Cu);  // 00127304 mov edx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00127308 add esp, 0x0C
        c.eax = c.esp;  // 0012730B mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0012730D mov [esp+0x08], esp
        W32(c.eax, c.edx);  // 00127311 mov [eax], edx
        CallAt(c, 0x00121270, 0x00127318);  // 00127313 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00127318 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 0012731E add esp, 0x04
        Push(c, 0x8236B8u);  // 00127321 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00127326 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x0012732E);  // 00127329 call 0x0011DD20
        c.eax = R32(0x922EECu);  // 0012732E mov eax, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00127333 push 0x3F800000
        Push(c, c.eax);  // 00127338 push eax
        CallAt(c, R32(0x922554u), 0x0012733F);  // 00127339 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 0012733F add esp, 0x08
        Push(c, 0x7F88CCu);  // 00127342 push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 00127347 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127350);  // 0012734B call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00127350 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00127356 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 0012735A push ecx
        Push(c, c.edx);  // 0012735B push edx
        W32(c.esp + 0x1Cu, 0x11u);  // 0012735C mov dword ptr [esp+0x1C], 0x11
        CallAt(c, R32(0x9227C4u), 0x0012736A);  // 00127364 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0012736A or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 0012736D add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127370 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127374 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0012737D);  // 00127378 call 0x0011D640
        Push(c, 0x7F88C0u);  // 0012737D push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00127382 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0012738B);  // 00127386 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 0012738B mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127391 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127395 push eax
        Push(c, c.ecx);  // 00127396 push ecx
        W32(c.esp + 0x1Cu, 0x12u);  // 00127397 mov dword ptr [esp+0x1C], 0x12
        CallAt(c, R32(0x9227C4u), 0x001273A5);  // 0012739F call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001273A5 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001273A8 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001273AC mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001273B5);  // 001273B0 call 0x0011D640
        Push(c, 0x839978u);  // 001273B5 push 0x839978
        c.ecx = c.esp + 0x8u;  // 001273BA lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001273C3);  // 001273BE call 0x0011EB50
        c.eax = R32(0x922EECu);  // 001273C3 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 001273C8 lea edx, [esp+0x04]
        Push(c, c.edx);  // 001273CC push edx
        Push(c, c.eax);  // 001273CD push eax
        W32(c.esp + 0x1Cu, 0x13u);  // 001273CE mov dword ptr [esp+0x1C], 0x13
        CallAt(c, R32(0x9227C4u), 0x001273DC);  // 001273D6 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001273DC add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001273DF lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001273E3 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001273EC);  // 001273E7 call 0x0011D640
        Push(c, 0x7F88CCu);  // 001273EC push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 001273F1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001273FA);  // 001273F5 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 001273FA mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00127400 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00127404 push ecx
        Push(c, c.edx);  // 00127405 push edx
        W32(c.esp + 0x1Cu, 0x14u);  // 00127406 mov dword ptr [esp+0x1C], 0x14
        CallAt(c, R32(0x9227E0u), 0x00127414);  // 0012740E call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00127414 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127417 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012741B mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127424);  // 0012741F call 0x0011D640
        c.eax = R32(0x922EE0u);  // 00127424 mov eax, [0x00922EE0]
        W8(c.eax + 0x7F4u, uint8_t(0x1u));  // 00127429 mov byte ptr [eax+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00127430 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00127434 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 0012743B pop esi
        c.esp = c.esp + 0x14u;  // 0012743C add esp, 0x14
        return Ret(c);  // 0012743F ret
    }
    c.ecx = R32(0x922EE0u);  // 00127440 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x1C4u;  // 00127446 add ecx, 0x1C4
    Push(c, 0x82BCC0u);  // 0012744C push 0x82BCC0
    Push(c, c.ecx);  // 00127451 push ecx
    CallAt(c, 0x0011D7C0, 0x00127457);  // 00127452 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00127457 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001274D9;  // 0012745C jz 0x001274D9
loc_0012745E:
    Push(c, 0x82450Cu);  // 0012745E push 0x82450C
    Push(c, 0x838E50u);  // 00127463 push 0x838E50
    CallAt(c, R32(0x9222E4u), 0x0012746E);  // 00127468 call [0x009222E4]
    Push(c, 0x82450Cu);  // 0012746E push 0x82450C
    Push(c, 0x838E18u);  // 00127473 push 0x838E18
    CallAt(c, R32(0x9222E4u), 0x0012747E);  // 00127478 call [0x009222E4]
    c.edx = R32(c.esp + 0x2Cu);  // 0012747E mov edx, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 00127482 add esp, 0x0C
    c.eax = c.esp;  // 00127485 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00127487 mov [esp+0x08], esp
    W32(c.eax, c.edx);  // 0012748B mov [eax], edx
    CallAt(c, 0x00121270, 0x00127492);  // 0012748D call 0x00121270
    c.ecx = R32(0x922EE0u);  // 00127492 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 00127498 add esp, 0x04
    Push(c, 0x8236B8u);  // 0012749B push 0x8236B8
    c.ecx = c.ecx + 0x64u;  // 001274A0 add ecx, 0x64
    CallAt(c, 0x0011DD20, 0x001274A8);  // 001274A3 call 0x0011DD20
    c.eax = R32(0x922EECu);  // 001274A8 mov eax, [0x00922EEC]
    Push(c, 0x3F800000u);  // 001274AD push 0x3F800000
    Push(c, c.eax);  // 001274B2 push eax
    CallAt(c, R32(0x922554u), 0x001274B9);  // 001274B3 call [0x00922554]
    c.ecx = R32(0x922EE0u);  // 001274B9 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 001274BF add esp, 0x08
    W8(c.ecx + 0x7F4u, uint8_t(0x1u));  // 001274C2 mov byte ptr [ecx+0x7F4], 0x01
    c.ecx = R32(c.esp + 0xCu);  // 001274C9 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 001274CD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 001274D4 pop esi
    c.esp = c.esp + 0x14u;  // 001274D5 add esp, 0x14
    return Ret(c);  // 001274D8 ret
loc_001274D9:
    c.edx = R32(0x922EE0u);  // 001274D9 mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 001274DF add edx, 0x1C4
    Push(c, 0x82BCB8u);  // 001274E5 push 0x82BCB8
    Push(c, c.edx);  // 001274EA push edx
    CallAt(c, 0x0011D7C0, 0x001274F0);  // 001274EB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001274F0 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001274F5 jz 0x00127659
        Push(c, 0x82450Cu);  // 001274FB push 0x82450C
        Push(c, 0x838E50u);  // 00127500 push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x0012750B);  // 00127505 call [0x009222E4]
        Push(c, 0x82450Cu);  // 0012750B push 0x82450C
        Push(c, 0x838E18u);  // 00127510 push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x0012751B);  // 00127515 call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 0012751B mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 0012751F add esp, 0x0C
        c.eax = c.esp;  // 00127522 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00127524 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00127528 mov [eax], ecx
        CallAt(c, 0x00121270, 0x0012752F);  // 0012752A call 0x00121270
        c.ecx = R32(0x922EE0u);  // 0012752F mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00127535 add esp, 0x04
        Push(c, 0x8236B8u);  // 00127538 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 0012753D add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00127545);  // 00127540 call 0x0011DD20
        c.edx = R32(0x922EECu);  // 00127545 mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 0012754B push 0x3F800000
        Push(c, c.edx);  // 00127550 push edx
        CallAt(c, R32(0x922554u), 0x00127557);  // 00127551 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00127557 add esp, 0x08
        Push(c, 0x7F88C0u);  // 0012755A push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 0012755F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127568);  // 00127563 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127568 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 0012756E lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127572 push eax
        Push(c, c.ecx);  // 00127573 push ecx
        W32(c.esp + 0x1Cu, 0x15u);  // 00127574 mov dword ptr [esp+0x1C], 0x15
        CallAt(c, R32(0x9227C4u), 0x00127582);  // 0012757C call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00127582 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00127585 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127588 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012758C mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127595);  // 00127590 call 0x0011D640
        Push(c, 0x839978u);  // 00127595 push 0x839978
        c.ecx = c.esp + 0x8u;  // 0012759A lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001275A3);  // 0012759E call 0x0011EB50
        c.eax = R32(0x922EECu);  // 001275A3 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 001275A8 lea edx, [esp+0x04]
        Push(c, c.edx);  // 001275AC push edx
        Push(c, c.eax);  // 001275AD push eax
        W32(c.esp + 0x1Cu, 0x16u);  // 001275AE mov dword ptr [esp+0x1C], 0x16
        CallAt(c, R32(0x9227C4u), 0x001275BC);  // 001275B6 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001275BC add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001275BF lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001275C3 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001275CC);  // 001275C7 call 0x0011D640
        Push(c, 0x7F88CCu);  // 001275CC push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 001275D1 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001275DA);  // 001275D5 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 001275DA mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 001275E0 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 001275E4 push ecx
        Push(c, c.edx);  // 001275E5 push edx
        W32(c.esp + 0x1Cu, 0x17u);  // 001275E6 mov dword ptr [esp+0x1C], 0x17
        CallAt(c, R32(0x9227C4u), 0x001275F4);  // 001275EE call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001275F4 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001275F7 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001275FB mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127604);  // 001275FF call 0x0011D640
        Push(c, 0x7F88C0u);  // 00127604 push 0x7F88C0
        c.ecx = c.esp + 0x8u;  // 00127609 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127612);  // 0012760D call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127612 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127618 lea eax, [esp+0x04]
        Push(c, c.eax);  // 0012761C push eax
        Push(c, c.ecx);  // 0012761D push ecx
        W32(c.esp + 0x1Cu, 0x18u);  // 0012761E mov dword ptr [esp+0x1C], 0x18
        CallAt(c, R32(0x9227E0u), 0x0012762C);  // 00127626 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 0012762C add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 0012762F lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127633 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0012763C);  // 00127637 call 0x0011D640
        c.edx = R32(0x922EE0u);  // 0012763C mov edx, [0x00922EE0]
        W8(c.edx + 0x7F4u, uint8_t(0x1u));  // 00127642 mov byte ptr [edx+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00127649 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 0012764D mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00127654 pop esi
        c.esp = c.esp + 0x14u;  // 00127655 add esp, 0x14
        return Ret(c);  // 00127658 ret
    }
    c.eax = R32(0x922EE0u);  // 00127659 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 0012765E add eax, 0x1C4
    Push(c, 0x82BCACu);  // 00127663 push 0x82BCAC
    Push(c, c.eax);  // 00127668 push eax
    CallAt(c, 0x0011D7C0, 0x0012766E);  // 00127669 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0012766E add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00127673 jz 0x001277D7
        Push(c, 0x82450Cu);  // 00127679 push 0x82450C
        Push(c, 0x838E50u);  // 0012767E push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00127689);  // 00127683 call [0x009222E4]
        Push(c, 0x82450Cu);  // 00127689 push 0x82450C
        Push(c, 0x838E18u);  // 0012768E push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00127699);  // 00127693 call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 00127699 mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 0012769D add esp, 0x0C
        c.eax = c.esp;  // 001276A0 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 001276A2 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 001276A6 mov [eax], ecx
        CallAt(c, 0x00121270, 0x001276AD);  // 001276A8 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 001276AD mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 001276B3 add esp, 0x04
        Push(c, 0x8236B8u);  // 001276B6 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 001276BB add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x001276C3);  // 001276BE call 0x0011DD20
        c.edx = R32(0x922EECu);  // 001276C3 mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 001276C9 push 0x3F800000
        Push(c, c.edx);  // 001276CE push edx
        CallAt(c, R32(0x922554u), 0x001276D5);  // 001276CF call [0x00922554]
        c.esp = c.esp + 0x8u;  // 001276D5 add esp, 0x08
        Push(c, 0x81F5BCu);  // 001276D8 push 0x81F5BC
        c.ecx = c.esp + 0x8u;  // 001276DD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001276E6);  // 001276E1 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 001276E6 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 001276EC lea eax, [esp+0x04]
        Push(c, c.eax);  // 001276F0 push eax
        Push(c, c.ecx);  // 001276F1 push ecx
        W32(c.esp + 0x1Cu, 0x19u);  // 001276F2 mov dword ptr [esp+0x1C], 0x19
        CallAt(c, R32(0x9227C4u), 0x00127700);  // 001276FA call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00127700 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00127703 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127706 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012770A mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127713);  // 0012770E call 0x0011D640
        Push(c, 0x839978u);  // 00127713 push 0x839978
        c.ecx = c.esp + 0x8u;  // 00127718 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127721);  // 0012771C call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00127721 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 00127726 lea edx, [esp+0x04]
        Push(c, c.edx);  // 0012772A push edx
        Push(c, c.eax);  // 0012772B push eax
        W32(c.esp + 0x1Cu, 0x1Au);  // 0012772C mov dword ptr [esp+0x1C], 0x1A
        CallAt(c, R32(0x9227C4u), 0x0012773A);  // 00127734 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 0012773A add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 0012773D lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127741 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x0012774A);  // 00127745 call 0x0011D640
        Push(c, 0x81F5B0u);  // 0012774A push 0x81F5B0
        c.ecx = c.esp + 0x8u;  // 0012774F lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127758);  // 00127753 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00127758 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 0012775E lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00127762 push ecx
        Push(c, c.edx);  // 00127763 push edx
        W32(c.esp + 0x1Cu, 0x1Bu);  // 00127764 mov dword ptr [esp+0x1C], 0x1B
        CallAt(c, R32(0x9227C4u), 0x00127772);  // 0012776C call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00127772 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127775 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127779 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127782);  // 0012777D call 0x0011D640
        Push(c, 0x81F5BCu);  // 00127782 push 0x81F5BC
        c.ecx = c.esp + 0x8u;  // 00127787 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127790);  // 0012778B call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127790 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127796 lea eax, [esp+0x04]
        Push(c, c.eax);  // 0012779A push eax
        Push(c, c.ecx);  // 0012779B push ecx
        W32(c.esp + 0x1Cu, 0x1Cu);  // 0012779C mov dword ptr [esp+0x1C], 0x1C
        CallAt(c, R32(0x9227E0u), 0x001277AA);  // 001277A4 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 001277AA add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001277AD lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001277B1 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001277BA);  // 001277B5 call 0x0011D640
        c.edx = R32(0x922EE0u);  // 001277BA mov edx, [0x00922EE0]
        W8(c.edx + 0x7F4u, uint8_t(0x1u));  // 001277C0 mov byte ptr [edx+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 001277C7 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 001277CB mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 001277D2 pop esi
        c.esp = c.esp + 0x14u;  // 001277D3 add esp, 0x14
        return Ret(c);  // 001277D6 ret
    }
    c.eax = R32(0x922EE0u);  // 001277D7 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 001277DC add eax, 0x1C4
    Push(c, 0x82BCA0u);  // 001277E1 push 0x82BCA0
    Push(c, c.eax);  // 001277E6 push eax
    CallAt(c, 0x0011D7C0, 0x001277EC);  // 001277E7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001277EC add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001277F1 jz 0x00127955
        Push(c, 0x82450Cu);  // 001277F7 push 0x82450C
        Push(c, 0x838E50u);  // 001277FC push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00127807);  // 00127801 call [0x009222E4]
        Push(c, 0x82450Cu);  // 00127807 push 0x82450C
        Push(c, 0x838E18u);  // 0012780C push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00127817);  // 00127811 call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 00127817 mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 0012781B add esp, 0x0C
        c.eax = c.esp;  // 0012781E mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00127820 mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00127824 mov [eax], ecx
        CallAt(c, 0x00121270, 0x0012782B);  // 00127826 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 0012782B mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00127831 add esp, 0x04
        Push(c, 0x8236B8u);  // 00127834 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00127839 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00127841);  // 0012783C call 0x0011DD20
        c.edx = R32(0x922EECu);  // 00127841 mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00127847 push 0x3F800000
        Push(c, c.edx);  // 0012784C push edx
        CallAt(c, R32(0x922554u), 0x00127853);  // 0012784D call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00127853 add esp, 0x08
        Push(c, 0x7F88CCu);  // 00127856 push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 0012785B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127864);  // 0012785F call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127864 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 0012786A lea eax, [esp+0x04]
        Push(c, c.eax);  // 0012786E push eax
        Push(c, c.ecx);  // 0012786F push ecx
        W32(c.esp + 0x1Cu, 0x1Du);  // 00127870 mov dword ptr [esp+0x1C], 0x1D
        CallAt(c, R32(0x9227C4u), 0x0012787E);  // 00127878 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 0012787E or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00127881 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127884 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127888 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127891);  // 0012788C call 0x0011D640
        Push(c, 0x839978u);  // 00127891 push 0x839978
        c.ecx = c.esp + 0x8u;  // 00127896 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0012789F);  // 0012789A call 0x0011EB50
        c.eax = R32(0x922EECu);  // 0012789F mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 001278A4 lea edx, [esp+0x04]
        Push(c, c.edx);  // 001278A8 push edx
        Push(c, c.eax);  // 001278A9 push eax
        W32(c.esp + 0x1Cu, 0x1Eu);  // 001278AA mov dword ptr [esp+0x1C], 0x1E
        CallAt(c, R32(0x9227C4u), 0x001278B8);  // 001278B2 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001278B8 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001278BB lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001278BF mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x001278C8);  // 001278C3 call 0x0011D640
        Push(c, 0x81F5B0u);  // 001278C8 push 0x81F5B0
        c.ecx = c.esp + 0x8u;  // 001278CD lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001278D6);  // 001278D1 call 0x0011EB50
        c.edx = R32(0x922EECu);  // 001278D6 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 001278DC lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 001278E0 push ecx
        Push(c, c.edx);  // 001278E1 push edx
        W32(c.esp + 0x1Cu, 0x1Fu);  // 001278E2 mov dword ptr [esp+0x1C], 0x1F
        CallAt(c, R32(0x9227C4u), 0x001278F0);  // 001278EA call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 001278F0 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 001278F3 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 001278F7 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127900);  // 001278FB call 0x0011D640
        Push(c, 0x7F88CCu);  // 00127900 push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 00127905 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x0012790E);  // 00127909 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 0012790E mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127914 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127918 push eax
        Push(c, c.ecx);  // 00127919 push ecx
        W32(c.esp + 0x1Cu, 0x20u);  // 0012791A mov dword ptr [esp+0x1C], 0x20
        CallAt(c, R32(0x9227E0u), 0x00127928);  // 00127922 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00127928 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 0012792B lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 0012792F mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127938);  // 00127933 call 0x0011D640
        c.edx = R32(0x922EE0u);  // 00127938 mov edx, [0x00922EE0]
        W8(c.edx + 0x7F4u, uint8_t(0x1u));  // 0012793E mov byte ptr [edx+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00127945 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00127949 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00127950 pop esi
        c.esp = c.esp + 0x14u;  // 00127951 add esp, 0x14
        return Ret(c);  // 00127954 ret
    }
    c.eax = R32(0x922EE0u);  // 00127955 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 0012795A add eax, 0x1C4
    Push(c, 0x82BC90u);  // 0012795F push 0x82BC90
    Push(c, c.eax);  // 00127964 push eax
    CallAt(c, 0x0011D7C0, 0x0012796A);  // 00127965 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0012796A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0012796F jz 0x00127AD3
        Push(c, 0x82450Cu);  // 00127975 push 0x82450C
        Push(c, 0x838E50u);  // 0012797A push 0x838E50
        CallAt(c, R32(0x9222E4u), 0x00127985);  // 0012797F call [0x009222E4]
        Push(c, 0x82450Cu);  // 00127985 push 0x82450C
        Push(c, 0x838E18u);  // 0012798A push 0x838E18
        CallAt(c, R32(0x9222E4u), 0x00127995);  // 0012798F call [0x009222E4]
        c.ecx = R32(c.esp + 0x2Cu);  // 00127995 mov ecx, [esp+0x2C]
        c.esp = c.esp + 0xCu;  // 00127999 add esp, 0x0C
        c.eax = c.esp;  // 0012799C mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0012799E mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 001279A2 mov [eax], ecx
        CallAt(c, 0x00121270, 0x001279A9);  // 001279A4 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 001279A9 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 001279AF add esp, 0x04
        Push(c, 0x8236B8u);  // 001279B2 push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 001279B7 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x001279BF);  // 001279BA call 0x0011DD20
        c.edx = R32(0x922EECu);  // 001279BF mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 001279C5 push 0x3F800000
        Push(c, c.edx);  // 001279CA push edx
        CallAt(c, R32(0x922554u), 0x001279D1);  // 001279CB call [0x00922554]
        c.esp = c.esp + 0x8u;  // 001279D1 add esp, 0x08
        Push(c, 0x7F88CCu);  // 001279D4 push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 001279D9 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x001279E2);  // 001279DD call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 001279E2 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 001279E8 lea eax, [esp+0x04]
        Push(c, c.eax);  // 001279EC push eax
        Push(c, c.ecx);  // 001279ED push ecx
        W32(c.esp + 0x1Cu, 0x21u);  // 001279EE mov dword ptr [esp+0x1C], 0x21
        CallAt(c, R32(0x9227C4u), 0x001279FC);  // 001279F6 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 001279FC or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 001279FF add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127A02 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127A06 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127A0F);  // 00127A0A call 0x0011D640
        Push(c, 0x839978u);  // 00127A0F push 0x839978
        c.ecx = c.esp + 0x8u;  // 00127A14 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127A1D);  // 00127A18 call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00127A1D mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 00127A22 lea edx, [esp+0x04]
        Push(c, c.edx);  // 00127A26 push edx
        Push(c, c.eax);  // 00127A27 push eax
        W32(c.esp + 0x1Cu, 0x22u);  // 00127A28 mov dword ptr [esp+0x1C], 0x22
        CallAt(c, R32(0x9227C4u), 0x00127A36);  // 00127A30 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00127A36 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127A39 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127A3D mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127A46);  // 00127A41 call 0x0011D640
        Push(c, 0x81F5B0u);  // 00127A46 push 0x81F5B0
        c.ecx = c.esp + 0x8u;  // 00127A4B lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127A54);  // 00127A4F call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00127A54 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00127A5A lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00127A5E push ecx
        Push(c, c.edx);  // 00127A5F push edx
        W32(c.esp + 0x1Cu, 0x23u);  // 00127A60 mov dword ptr [esp+0x1C], 0x23
        CallAt(c, R32(0x9227C4u), 0x00127A6E);  // 00127A68 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00127A6E add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127A71 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127A75 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127A7E);  // 00127A79 call 0x0011D640
        Push(c, 0x7F88CCu);  // 00127A7E push 0x7F88CC
        c.ecx = c.esp + 0x8u;  // 00127A83 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127A8C);  // 00127A87 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127A8C mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127A92 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127A96 push eax
        Push(c, c.ecx);  // 00127A97 push ecx
        W32(c.esp + 0x1Cu, 0x24u);  // 00127A98 mov dword ptr [esp+0x1C], 0x24
        CallAt(c, R32(0x9227E0u), 0x00127AA6);  // 00127AA0 call [0x009227E0]
        c.esp = c.esp + 0x8u;  // 00127AA6 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127AA9 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127AAD mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127AB6);  // 00127AB1 call 0x0011D640
        c.edx = R32(0x922EE0u);  // 00127AB6 mov edx, [0x00922EE0]
        W8(c.edx + 0x7F4u, uint8_t(0x1u));  // 00127ABC mov byte ptr [edx+0x7F4], 0x01
        c.ecx = R32(c.esp + 0xCu);  // 00127AC3 mov ecx, [esp+0x0C]
        W32(c.fs_base, c.ecx);  // 00127AC7 mov fs:[0x00000000], ecx
        c.esi = Pop(c);  // 00127ACE pop esi
        c.esp = c.esp + 0x14u;  // 00127ACF add esp, 0x14
        return Ret(c);  // 00127AD2 ret
    }
    c.eax = R32(0x922EE0u);  // 00127AD3 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x1C4u;  // 00127AD8 add eax, 0x1C4
    Push(c, 0x824504u);  // 00127ADD push 0x824504
    Push(c, c.eax);  // 00127AE2 push eax
    CallAt(c, 0x0011D7C0, 0x00127AE8);  // 00127AE3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00127AE8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00127AED jz 0x00127C0B
        Push(c, c.ecx);  // 00127AF3 push ecx
        c.ecx = R32(c.esp + 0x20u);  // 00127AF4 mov ecx, [esp+0x20]
        c.eax = c.esp;  // 00127AF8 mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 00127AFA mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 00127AFE mov [eax], ecx
        CallAt(c, 0x00121270, 0x00127B05);  // 00127B00 call 0x00121270
        c.ecx = R32(0x922EE0u);  // 00127B05 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x4u;  // 00127B0B add esp, 0x04
        Push(c, 0x8236B8u);  // 00127B0E push 0x8236B8
        c.ecx = c.ecx + 0x64u;  // 00127B13 add ecx, 0x64
        CallAt(c, 0x0011DD20, 0x00127B1B);  // 00127B16 call 0x0011DD20
        c.edx = R32(0x922EECu);  // 00127B1B mov edx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00127B21 push 0x3F800000
        Push(c, c.edx);  // 00127B26 push edx
        CallAt(c, R32(0x922554u), 0x00127B2D);  // 00127B27 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00127B2D add esp, 0x08
        Push(c, 0x8244F4u);  // 00127B30 push 0x8244F4
        c.ecx = c.esp + 0x8u;  // 00127B35 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127B3E);  // 00127B39 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127B3E mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127B44 lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127B48 push eax
        Push(c, c.ecx);  // 00127B49 push ecx
        W32(c.esp + 0x1Cu, 0x25u);  // 00127B4A mov dword ptr [esp+0x1C], 0x25
        CallAt(c, R32(0x9227C4u), 0x00127B58);  // 00127B52 call [0x009227C4]
        c.esi = c.esi | 0xFFFFFFFFu;  // 00127B58 or esi, 0xFFFFFFFF
        c.esp = c.esp + 0x8u;  // 00127B5B add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127B5E lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127B62 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127B6B);  // 00127B66 call 0x0011D640
        Push(c, 0x81A91Cu);  // 00127B6B push 0x81A91C
        c.ecx = c.esp + 0x8u;  // 00127B70 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127B79);  // 00127B74 call 0x0011EB50
        c.eax = R32(0x922EECu);  // 00127B79 mov eax, [0x00922EEC]
        c.edx = c.esp + 0x4u;  // 00127B7E lea edx, [esp+0x04]
        Push(c, c.edx);  // 00127B82 push edx
        Push(c, c.eax);  // 00127B83 push eax
        W32(c.esp + 0x1Cu, 0x26u);  // 00127B84 mov dword ptr [esp+0x1C], 0x26
        CallAt(c, R32(0x9227C4u), 0x00127B92);  // 00127B8C call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00127B92 add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127B95 lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127B99 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127BA2);  // 00127B9D call 0x0011D640
        Push(c, 0x839978u);  // 00127BA2 push 0x839978
        c.ecx = c.esp + 0x8u;  // 00127BA7 lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127BB0);  // 00127BAB call 0x0011EB50
        c.edx = R32(0x922EECu);  // 00127BB0 mov edx, [0x00922EEC]
        c.ecx = c.esp + 0x4u;  // 00127BB6 lea ecx, [esp+0x04]
        Push(c, c.ecx);  // 00127BBA push ecx
        Push(c, c.edx);  // 00127BBB push edx
        W32(c.esp + 0x1Cu, 0x27u);  // 00127BBC mov dword ptr [esp+0x1C], 0x27
        CallAt(c, R32(0x9227C4u), 0x00127BCA);  // 00127BC4 call [0x009227C4]
        c.esp = c.esp + 0x8u;  // 00127BCA add esp, 0x08
        c.ecx = c.esp + 0x4u;  // 00127BCD lea ecx, [esp+0x04]
        W32(c.esp + 0x14u, c.esi);  // 00127BD1 mov [esp+0x14], esi
        CallAt(c, 0x0011D640, 0x00127BDA);  // 00127BD5 call 0x0011D640
        Push(c, 0x8244F4u);  // 00127BDA push 0x8244F4
        c.ecx = c.esp + 0x8u;  // 00127BDF lea ecx, [esp+0x08]
        CallAt(c, 0x0011EB50, 0x00127BE8);  // 00127BE3 call 0x0011EB50
        c.ecx = R32(0x922EECu);  // 00127BE8 mov ecx, [0x00922EEC]
        c.eax = c.esp + 0x4u;  // 00127BEE lea eax, [esp+0x04]
        Push(c, c.eax);  // 00127BF2 push eax
        Push(c, c.ecx);  // 00127BF3 push ecx
        W32(c.esp + 0x1Cu, 0x28u);  // 00127BF4 mov dword ptr [esp+0x1C], 0x28
        CallAt(c, R32(0x9227E0u), 0x00127C02);  // 00127BFC call [0x009227E0]
        c.ecx = c.esp + 0xCu;  // 00127C02 lea ecx, [esp+0x0C]
        goto loc_00127D08;  // 00127C06 jmp 0x00127D08
    }
    c.edx = R32(0x922EE0u);  // 00127C0B mov edx, [0x00922EE0]
    c.edx = c.edx + 0x1C4u;  // 00127C11 add edx, 0x1C4
    Push(c, 0x82C528u);  // 00127C17 push 0x82C528
    Push(c, c.edx);  // 00127C1C push edx
    CallAt(c, 0x0011D7C0, 0x00127C22);  // 00127C1D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00127C22 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00127D14;  // 00127C27 jnz 0x00127D14
    Push(c, c.ecx);  // 00127C2D push ecx
    c.ecx = R32(c.esp + 0x20u);  // 00127C2E mov ecx, [esp+0x20]
    c.eax = c.esp;  // 00127C32 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00127C34 mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 00127C38 mov [eax], ecx
    CallAt(c, 0x00121270, 0x00127C3F);  // 00127C3A call 0x00121270
    c.ecx = R32(0x922EE0u);  // 00127C3F mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 00127C45 add esp, 0x04
    Push(c, 0x8236B8u);  // 00127C48 push 0x8236B8
    c.ecx = c.ecx + 0x64u;  // 00127C4D add ecx, 0x64
    CallAt(c, 0x0011DD20, 0x00127C55);  // 00127C50 call 0x0011DD20
    c.edx = R32(0x922EECu);  // 00127C55 mov edx, [0x00922EEC]
    Push(c, 0x3F800000u);  // 00127C5B push 0x3F800000
    Push(c, c.edx);  // 00127C60 push edx
    CallAt(c, R32(0x922554u), 0x00127C67);  // 00127C61 call [0x00922554]
    c.esp = c.esp + 0x8u;  // 00127C67 add esp, 0x08
    Push(c, 0x7F88C0u);  // 00127C6A push 0x7F88C0
    c.ecx = c.esp + 0x8u;  // 00127C6F lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00127C78);  // 00127C73 call 0x0011EB50
    c.ecx = R32(0x922EECu);  // 00127C78 mov ecx, [0x00922EEC]
    c.eax = c.esp + 0x4u;  // 00127C7E lea eax, [esp+0x04]
    Push(c, c.eax);  // 00127C82 push eax
    Push(c, c.ecx);  // 00127C83 push ecx
    W32(c.esp + 0x1Cu, 0x29u);  // 00127C84 mov dword ptr [esp+0x1C], 0x29
    CallAt(c, R32(0x9227C4u), 0x00127C92);  // 00127C8C call [0x009227C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00127C92 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00127C95 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00127C98 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00127C9C mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00127CA5);  // 00127CA0 call 0x0011D640
    Push(c, 0x839978u);  // 00127CA5 push 0x839978
    c.ecx = c.esp + 0x8u;  // 00127CAA lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00127CB3);  // 00127CAE call 0x0011EB50
    c.eax = R32(0x922EECu);  // 00127CB3 mov eax, [0x00922EEC]
    c.edx = c.esp + 0x4u;  // 00127CB8 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00127CBC push edx
    Push(c, c.eax);  // 00127CBD push eax
    W32(c.esp + 0x1Cu, 0x2Au);  // 00127CBE mov dword ptr [esp+0x1C], 0x2A
    CallAt(c, R32(0x9227C4u), 0x00127CCC);  // 00127CC6 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00127CCC add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00127CCF lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00127CD3 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00127CDC);  // 00127CD7 call 0x0011D640
    Push(c, 0x7F88C0u);  // 00127CDC push 0x7F88C0
    c.ecx = c.esp + 0xCu;  // 00127CE1 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00127CEA);  // 00127CE5 call 0x0011EB50
    c.edx = R32(0x922EECu);  // 00127CEA mov edx, [0x00922EEC]
    c.ecx = c.esp + 0x8u;  // 00127CF0 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00127CF4 push ecx
    Push(c, c.edx);  // 00127CF5 push edx
    W32(c.esp + 0x1Cu, 0x2Bu);  // 00127CF6 mov dword ptr [esp+0x1C], 0x2B
    CallAt(c, R32(0x9227E0u), 0x00127D04);  // 00127CFE call [0x009227E0]
    c.ecx = c.esp + 0x10u;  // 00127D04 lea ecx, [esp+0x10]
loc_00127D08:
    c.esp = c.esp + 0x8u;  // 00127D08 add esp, 0x08
    W32(c.esp + 0x14u, c.esi);  // 00127D0B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00127D14);  // 00127D0F call 0x0011D640
loc_00127D14:
    c.ecx = R32(c.esp + 0xCu);  // 00127D14 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00127D18 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00127D1F pop esi
    c.esp = c.esp + 0x14u;  // 00127D20 add esp, 0x14
    return Ret(c);  // 00127D23 ret
}

// BroScr_RespawnerApplyAttribs (00132F40): (an AI, the respawner's settings by value) a respawner's settings put on a new AI: some 40 optional numbers, flags and texts, each set by its own function only when it is given, and a thread that shows them when debug_attrib is on
void BroScr_RespawnerApplyAttribs(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00132F40 push 0xFFFFFFFF
    Push(c, 0x36BA0Cu);  // 00132F42 push 0x36BA0C
    c.eax = R32(c.fs_base);  // 00132F47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00132F4D push eax
    W32(c.fs_base, c.esp);  // 00132F4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00132F55 push ecx
    Push(c, c.ebx);  // 00132F56 push ebx
    Push(c, c.esi);  // 00132F57 push esi
    Push(c, 0x0u);  // 00132F58 push 0x00
    W32(c.esp + 0x18u, 0x0u);  // 00132F5A mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011E540, 0x00132F67);  // 00132F62 call 0x0011E540
    c.eax = R32(c.esp + 0xF4u);  // 00132F67 mov eax, [esp+0xF4]
    c.ecx = R32(0x922EC0u);  // 00132F6E mov ecx, [0x00922EC0]
    c.esi = R32(c.esp + 0x20u);  // 00132F74 mov esi, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 00132F78 add esp, 0x04
    if (c.eax != c.ecx) {  // 00132F7D jz 0x00132F8A
        Push(c, c.eax);  // 00132F7F push eax
        Push(c, c.esi);  // 00132F80 push esi
        CallAt(c, R32(0x922B94u), 0x00132F87);  // 00132F81 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 00132F87 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x20u);  // 00132F8A mov ecx, [esp+0x20]
    W32(c.esp + 0x8u, c.ecx);  // 00132F8E mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00132F92 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00132F9F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00132FA3 jnp 0x00132FB0
        Push(c, c.ecx);  // 00132FA5 push ecx
        Push(c, c.esi);  // 00132FA6 push esi
        CallAt(c, R32(0x922C5Cu), 0x00132FAD);  // 00132FA7 call [0x00922C5C]
        c.esp = c.esp + 0x8u;  // 00132FAD add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x24u);  // 00132FB0 mov ecx, [esp+0x24]
    W32(c.esp + 0x8u, c.ecx);  // 00132FB4 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00132FB8 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00132FC5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00132FC9 jnp 0x00132FD6
        Push(c, c.ecx);  // 00132FCB push ecx
        Push(c, c.esi);  // 00132FCC push esi
        CallAt(c, R32(0x922C64u), 0x00132FD3);  // 00132FCD call [0x00922C64]
        c.esp = c.esp + 0x8u;  // 00132FD3 add esp, 0x08
    }
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 00132FD6 movss xmm1, dword ptr [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 00132FDC movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00132FE7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0013300B;  // 00132FEB jp 0x0013300B
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00132FED movss xmm1, dword ptr [esp+0x2C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00132FF6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0013300B;  // 00132FFA jp 0x0013300B
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00132FFC movss xmm1, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00133005 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0013302E;  // 00133009 jnp 0x0013302E
loc_0013300B:
    c.ecx = R32(c.esp + 0x28u);  // 0013300B mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 0013300F mov edx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 00133013 sub esp, 0x0C
    c.eax = c.esp;  // 00133016 mov eax, esp
    W32(c.eax, c.ecx);  // 00133018 mov [eax], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 0013301A mov ecx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0013301E mov [eax+0x04], edx
    Push(c, c.esi);  // 00133021 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00133022 mov [eax+0x08], ecx
    CallAt(c, R32(0x922C6Cu), 0x0013302B);  // 00133025 call [0x00922C6C]
    c.esp = c.esp + 0x10u;  // 0013302B add esp, 0x10
loc_0013302E:
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0013302E movss xmm1, dword ptr [esp+0x34]
    LoadSS(c, 0, R32(0x922EB8u));  // 00133034 movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013303F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133063;  // 00133043 jp 0x00133063
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00133045 movss xmm1, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013304E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133063;  // 00133052 jp 0x00133063
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00133054 movss xmm1, dword ptr [esp+0x3C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013305D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133086;  // 00133061 jnp 0x00133086
loc_00133063:
    c.eax = R32(c.esp + 0x34u);  // 00133063 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 00133067 mov ecx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 0013306B sub esp, 0x0C
    c.edx = c.esp;  // 0013306E mov edx, esp
    W32(c.edx, c.eax);  // 00133070 mov [edx], eax
    c.eax = R32(c.esp + 0x48u);  // 00133072 mov eax, [esp+0x48]
    W32(c.edx + 0x4u, c.ecx);  // 00133076 mov [edx+0x04], ecx
    Push(c, c.esi);  // 00133079 push esi
    W32(c.edx + 0x8u, c.eax);  // 0013307A mov [edx+0x08], eax
    CallAt(c, R32(0x922C74u), 0x00133083);  // 0013307D call [0x00922C74]
    c.esp = c.esp + 0x10u;  // 00133083 add esp, 0x10
loc_00133086:
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 00133086 movss xmm1, dword ptr [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 0013308C movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00133097 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001330BB;  // 0013309B jp 0x001330BB
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0013309D movss xmm1, dword ptr [esp+0x44]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001330A6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001330BB;  // 001330AA jp 0x001330BB
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 001330AC movss xmm1, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001330B5 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001330DE;  // 001330B9 jnp 0x001330DE
loc_001330BB:
    c.edx = R32(c.esp + 0x40u);  // 001330BB mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 001330BF mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 001330C3 sub esp, 0x0C
    c.ecx = c.esp;  // 001330C6 mov ecx, esp
    W32(c.ecx, c.edx);  // 001330C8 mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 001330CA mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 001330CE mov [ecx+0x04], eax
    Push(c, c.esi);  // 001330D1 push esi
    W32(c.ecx + 0x8u, c.edx);  // 001330D2 mov [ecx+0x08], edx
    CallAt(c, R32(0x922C7Cu), 0x001330DB);  // 001330D5 call [0x00922C7C]
    c.esp = c.esp + 0x10u;  // 001330DB add esp, 0x10
loc_001330DE:
    c.ecx = R32(c.esp + 0x4Cu);  // 001330DE mov ecx, [esp+0x4C]
    W32(c.esp + 0x8u, c.ecx);  // 001330E2 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 001330E6 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001330F3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001330F7 jnp 0x00133104
        Push(c, c.ecx);  // 001330F9 push ecx
        Push(c, c.esi);  // 001330FA push esi
        CallAt(c, R32(0x922C84u), 0x00133101);  // 001330FB call [0x00922C84]
        c.esp = c.esp + 0x8u;  // 00133101 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x50u);  // 00133104 mov ecx, [esp+0x50]
    W32(c.esp + 0x8u, c.ecx);  // 00133108 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0013310C movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00133119 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0013311D jnp 0x0013312A
        Push(c, c.ecx);  // 0013311F push ecx
        Push(c, c.esi);  // 00133120 push esi
        CallAt(c, R32(0x922C8Cu), 0x00133127);  // 00133121 call [0x00922C8C]
        c.esp = c.esp + 0x8u;  // 00133127 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x54u);  // 0013312A mov ecx, [esp+0x54]
    W32(c.esp + 0x8u, c.ecx);  // 0013312E mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00133132 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0013313F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00133143 jnp 0x00133150
        Push(c, c.ecx);  // 00133145 push ecx
        Push(c, c.esi);  // 00133146 push esi
        CallAt(c, R32(0x922C94u), 0x0013314D);  // 00133147 call [0x00922C94]
        c.esp = c.esp + 0x8u;  // 0013314D add esp, 0x08
    }
    c.eax = R32(c.esp + 0x58u);  // 00133150 mov eax, [esp+0x58]
    if (c.eax != R32(0x922EC0u)) {  // 0013315A jz 0x00133167
        Push(c, c.eax);  // 0013315C push eax
        Push(c, c.esi);  // 0013315D push esi
        CallAt(c, R32(0x922C9Cu), 0x00133164);  // 0013315E call [0x00922C9C]
        c.esp = c.esp + 0x8u;  // 00133164 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x5Cu);  // 00133167 mov eax, [esp+0x5C]
    if (c.eax != R32(0x922EC0u)) {  // 00133171 jz 0x0013317E
        Push(c, c.eax);  // 00133173 push eax
        Push(c, c.esi);  // 00133174 push esi
        CallAt(c, R32(0x922CA4u), 0x0013317B);  // 00133175 call [0x00922CA4]
        c.esp = c.esp + 0x8u;  // 0013317B add esp, 0x08
    }
    c.eax = R32(c.esp + 0x60u);  // 0013317E mov eax, [esp+0x60]
    if (c.eax != R32(0x922EC0u)) {  // 00133188 jz 0x00133195
        Push(c, c.eax);  // 0013318A push eax
        Push(c, c.esi);  // 0013318B push esi
        CallAt(c, R32(0x922CACu), 0x00133192);  // 0013318C call [0x00922CAC]
        c.esp = c.esp + 0x8u;  // 00133192 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x64u);  // 00133195 mov eax, [esp+0x64]
    if (c.eax != R32(0x922EC0u)) {  // 0013319F jz 0x001331AC
        Push(c, c.eax);  // 001331A1 push eax
        Push(c, c.esi);  // 001331A2 push esi
        CallAt(c, R32(0x922CB4u), 0x001331A9);  // 001331A3 call [0x00922CB4]
        c.esp = c.esp + 0x8u;  // 001331A9 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x68u);  // 001331AC mov ecx, [esp+0x68]
    W32(c.esp + 0x8u, c.ecx);  // 001331B0 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 001331B4 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001331C1 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001331C5 jnp 0x001331D2
        Push(c, c.ecx);  // 001331C7 push ecx
        Push(c, c.esi);  // 001331C8 push esi
        CallAt(c, R32(0x922CBCu), 0x001331CF);  // 001331C9 call [0x00922CBC]
        c.esp = c.esp + 0x8u;  // 001331CF add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 001331D2 mov ecx, [esp+0x6C]
    W32(c.esp + 0x8u, c.ecx);  // 001331D6 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 001331DA movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001331E7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001331EB jnp 0x001331F8
        Push(c, c.ecx);  // 001331ED push ecx
        Push(c, c.esi);  // 001331EE push esi
        CallAt(c, R32(0x922CC4u), 0x001331F5);  // 001331EF call [0x00922CC4]
        c.esp = c.esp + 0x8u;  // 001331F5 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xF4u);  // 001331F8 mov eax, [esp+0xF4]
    if (c.eax != R32(0x922EC0u)) {  // 00133205 jz 0x00133212
        Push(c, c.eax);  // 00133207 push eax
        Push(c, c.esi);  // 00133208 push esi
        CallAt(c, R32(0x922CCCu), 0x0013320F);  // 00133209 call [0x00922CCC]
        c.esp = c.esp + 0x8u;  // 0013320F add esp, 0x08
    }
    c.eax = R32(c.esp + 0x70u);  // 00133212 mov eax, [esp+0x70]
    if (c.eax != R32(0x922EC0u)) {  // 0013321C jz 0x00133229
        Push(c, c.eax);  // 0013321E push eax
        Push(c, c.esi);  // 0013321F push esi
        CallAt(c, R32(0x922CD4u), 0x00133226);  // 00133220 call [0x00922CD4]
        c.esp = c.esp + 0x8u;  // 00133226 add esp, 0x08
    }
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 00133229 movss xmm1, dword ptr [esp+0x74]
    LoadSS(c, 0, R32(0x922EB8u));  // 0013322F movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013323A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0013325E;  // 0013323E jp 0x0013325E
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 00133240 movss xmm1, dword ptr [esp+0x78]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00133249 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0013325E;  // 0013324D jp 0x0013325E
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0013324F movss xmm1, dword ptr [esp+0x7C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00133258 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133284;  // 0013325C jnp 0x00133284
loc_0013325E:
    c.ecx = R32(c.esp + 0x74u);  // 0013325E mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x78u);  // 00133262 mov edx, [esp+0x78]
    c.esp = c.esp - 0xCu;  // 00133266 sub esp, 0x0C
    c.eax = c.esp;  // 00133269 mov eax, esp
    W32(c.eax, c.ecx);  // 0013326B mov [eax], ecx
    c.ecx = R32(c.esp + 0x88u);  // 0013326D mov ecx, [esp+0x88]
    W32(c.eax + 0x4u, c.edx);  // 00133274 mov [eax+0x04], edx
    Push(c, c.esi);  // 00133277 push esi
    W32(c.eax + 0x8u, c.ecx);  // 00133278 mov [eax+0x08], ecx
    CallAt(c, R32(0x922CDCu), 0x00133281);  // 0013327B call [0x00922CDC]
    c.esp = c.esp + 0x10u;  // 00133281 add esp, 0x10
loc_00133284:
    c.eax = R32(c.esp + 0x80u);  // 00133284 mov eax, [esp+0x80]
    if (c.eax != R32(0x922EC0u)) {  // 00133291 jz 0x0013329E
        Push(c, c.eax);  // 00133293 push eax
        Push(c, c.esi);  // 00133294 push esi
        CallAt(c, R32(0x922CE4u), 0x0013329B);  // 00133295 call [0x00922CE4]
        c.esp = c.esp + 0x8u;  // 0013329B add esp, 0x08
    }
    c.eax = R32(c.esp + 0x84u);  // 0013329E mov eax, [esp+0x84]
    if (c.eax != R32(0x922EB4u)) {  // 001332AB jz 0x001332B8
        Push(c, c.eax);  // 001332AD push eax
        Push(c, c.esi);  // 001332AE push esi
        CallAt(c, R32(0x922CECu), 0x001332B5);  // 001332AF call [0x00922CEC]
        c.esp = c.esp + 0x8u;  // 001332B5 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x88u);  // 001332B8 mov eax, [esp+0x88]
    if (c.eax != R32(0x922EC0u)) {  // 001332C5 jz 0x001332D2
        Push(c, c.eax);  // 001332C7 push eax
        Push(c, c.esi);  // 001332C8 push esi
        CallAt(c, R32(0x922CF4u), 0x001332CF);  // 001332C9 call [0x00922CF4]
        c.esp = c.esp + 0x8u;  // 001332CF add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x8Cu);  // 001332D2 mov ecx, [esp+0x8C]
    W32(c.esp + 0x8u, c.ecx);  // 001332D9 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 001332DD movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001332EA lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001332EE jnp 0x001332FB
        Push(c, c.ecx);  // 001332F0 push ecx
        Push(c, c.esi);  // 001332F1 push esi
        CallAt(c, R32(0x922CFCu), 0x001332F8);  // 001332F2 call [0x00922CFC]
        c.esp = c.esp + 0x8u;  // 001332F8 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x90u);  // 001332FB mov ecx, [esp+0x90]
    W32(c.esp + 0x8u, c.ecx);  // 00133302 mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00133306 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00133313 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00133317 jnp 0x00133324
        Push(c, c.ecx);  // 00133319 push ecx
        Push(c, c.esi);  // 0013331A push esi
        CallAt(c, R32(0x922D04u), 0x00133321);  // 0013331B call [0x00922D04]
        c.esp = c.esp + 0x8u;  // 00133321 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0x94u);  // 00133324 mov ecx, [esp+0x94]
    W32(c.esp + 0x8u, c.ecx);  // 0013332B mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0013332F movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0013333C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00133340 jnp 0x0013334D
        Push(c, c.ecx);  // 00133342 push ecx
        Push(c, c.esi);  // 00133343 push esi
        CallAt(c, R32(0x922D0Cu), 0x0013334A);  // 00133344 call [0x00922D0C]
        c.esp = c.esp + 0x8u;  // 0013334A add esp, 0x08
    }
    c.eax = R32(c.esp + 0x98u);  // 0013334D mov eax, [esp+0x98]
    if (c.eax != R32(0x922EC0u)) {  // 0013335A jz 0x00133367
        Push(c, c.eax);  // 0013335C push eax
        Push(c, c.esi);  // 0013335D push esi
        CallAt(c, R32(0x922D14u), 0x00133364);  // 0013335E call [0x00922D14]
        c.esp = c.esp + 0x8u;  // 00133364 add esp, 0x08
    }
    c.eax = R32(c.esp + 0x9Cu);  // 00133367 mov eax, [esp+0x9C]
    if (c.eax != R32(0x922EC0u)) {  // 00133374 jz 0x00133381
        Push(c, c.eax);  // 00133376 push eax
        Push(c, c.esi);  // 00133377 push esi
        CallAt(c, R32(0x922D1Cu), 0x0013337E);  // 00133378 call [0x00922D1C]
        c.esp = c.esp + 0x8u;  // 0013337E add esp, 0x08
    }
    c.eax = R32(c.esp + 0xA0u);  // 00133381 mov eax, [esp+0xA0]
    if (c.eax != R32(0x922EC0u)) {  // 0013338E jz 0x0013339B
        Push(c, c.eax);  // 00133390 push eax
        Push(c, c.esi);  // 00133391 push esi
        CallAt(c, R32(0x922D24u), 0x00133398);  // 00133392 call [0x00922D24]
        c.esp = c.esp + 0x8u;  // 00133398 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xA4u);  // 0013339B mov eax, [esp+0xA4]
    if (c.eax != 0) {  // 001333A4 jz 0x001333C4
        Push(c, c.ecx);  // 001333A6 push ecx
        c.edx = c.esp + 0xA8u;  // 001333A7 lea edx, [esp+0xA8]
        c.ecx = c.esp;  // 001333AE mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 001333B0 mov [esp+0x0C], esp
        Push(c, c.edx);  // 001333B4 push edx
        CallAt(c, 0x0011D5E0, 0x001333BA);  // 001333B5 call 0x0011D5E0
        Push(c, c.esi);  // 001333BA push esi
        CallAt(c, R32(0x922D2Cu), 0x001333C1);  // 001333BB call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 001333C1 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xA8u);  // 001333C4 mov eax, [esp+0xA8]
    if (c.eax != R32(0x922EB4u)) {  // 001333D1 jz 0x001333DE
        Push(c, c.eax);  // 001333D3 push eax
        Push(c, c.esi);  // 001333D4 push esi
        CallAt(c, R32(0x922D34u), 0x001333DB);  // 001333D5 call [0x00922D34]
        c.esp = c.esp + 0x8u;  // 001333DB add esp, 0x08
    }
    c.eax = R32(c.esp + 0xACu);  // 001333DE mov eax, [esp+0xAC]
    if (c.eax != R32(0x922EC0u)) {  // 001333EB jz 0x001333F8
        Push(c, c.eax);  // 001333ED push eax
        Push(c, c.esi);  // 001333EE push esi
        CallAt(c, R32(0x922D4Cu), 0x001333F5);  // 001333EF call [0x00922D4C]
        c.esp = c.esp + 0x8u;  // 001333F5 add esp, 0x08
    }
    c.ecx = R32(c.esp + 0xB0u);  // 001333F8 mov ecx, [esp+0xB0]
    W32(c.esp + 0x8u, c.ecx);  // 001333FF mov [esp+0x08], ecx
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00133403 movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00133410 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00133414 jnp 0x00133421
        Push(c, c.ecx);  // 00133416 push ecx
        Push(c, c.esi);  // 00133417 push esi
        CallAt(c, R32(0x922D54u), 0x0013341E);  // 00133418 call [0x00922D54]
        c.esp = c.esp + 0x8u;  // 0013341E add esp, 0x08
    }
    c.eax = R32(c.esp + 0xB4u);  // 00133421 mov eax, [esp+0xB4]
    Push(c, c.eax);  // 00133428 push eax
    CallAt(c, R32(0x922214u), 0x0013342F);  // 00133429 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013342F add esp, 0x04
    if (c.eax != 0) {  // 00133434 jz 0x0013344C
        Push(c, c.ecx);  // 00133436 push ecx
        c.ecx = R32(c.esp + 0xB8u);  // 00133437 mov ecx, [esp+0xB8]
        c.eax = c.esp;  // 0013343E mov eax, esp
        Push(c, c.esi);  // 00133440 push esi
        W32(c.eax, c.ecx);  // 00133441 mov [eax], ecx
        CallAt(c, R32(0x922D5Cu), 0x00133449);  // 00133443 call [0x00922D5C]
        c.esp = c.esp + 0x8u;  // 00133449 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xB8u);  // 0013344C mov eax, [esp+0xB8]
    if (c.eax != R32(0x922EC0u)) {  // 00133459 jz 0x00133466
        Push(c, c.eax);  // 0013345B push eax
        Push(c, c.esi);  // 0013345C push esi
        CallAt(c, R32(0x922D64u), 0x00133463);  // 0013345D call [0x00922D64]
        c.esp = c.esp + 0x8u;  // 00133463 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xBCu);  // 00133466 mov eax, [esp+0xBC]
    if (c.eax != R32(0x922EC0u)) {  // 00133473 jz 0x00133480
        Push(c, c.eax);  // 00133475 push eax
        Push(c, c.esi);  // 00133476 push esi
        CallAt(c, R32(0x922D6Cu), 0x0013347D);  // 00133477 call [0x00922D6C]
        c.esp = c.esp + 0x8u;  // 0013347D add esp, 0x08
    }
    c.edx = R32(c.esp + 0xC0u);  // 00133480 mov edx, [esp+0xC0]
    Push(c, c.edx);  // 00133487 push edx
    CallAt(c, R32(0x922214u), 0x0013348E);  // 00133488 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013348E add esp, 0x04
    if (c.eax != 0) {  // 00133493 jz 0x001334AB
        Push(c, c.ecx);  // 00133495 push ecx
        c.ecx = R32(c.esp + 0xC4u);  // 00133496 mov ecx, [esp+0xC4]
        c.eax = c.esp;  // 0013349D mov eax, esp
        Push(c, c.esi);  // 0013349F push esi
        W32(c.eax, c.ecx);  // 001334A0 mov [eax], ecx
        CallAt(c, R32(0x922D74u), 0x001334A8);  // 001334A2 call [0x00922D74]
        c.esp = c.esp + 0x8u;  // 001334A8 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xC4u);  // 001334AB mov eax, [esp+0xC4]
    if (c.eax != R32(0x922EC0u)) {  // 001334B8 jz 0x001334C5
        Push(c, c.eax);  // 001334BA push eax
        Push(c, c.esi);  // 001334BB push esi
        CallAt(c, R32(0x922D7Cu), 0x001334C2);  // 001334BC call [0x00922D7C]
        c.esp = c.esp + 0x8u;  // 001334C2 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xC8u);  // 001334C5 mov eax, [esp+0xC8]
    if (c.eax != R32(0x922EC0u)) {  // 001334D2 jz 0x001334DF
        Push(c, c.eax);  // 001334D4 push eax
        Push(c, c.esi);  // 001334D5 push esi
        CallAt(c, R32(0x922D84u), 0x001334DC);  // 001334D6 call [0x00922D84]
        c.esp = c.esp + 0x8u;  // 001334DC add esp, 0x08
    }
    c.eax = R32(c.esp + 0xCCu);  // 001334DF mov eax, [esp+0xCC]
    if (c.eax != R32(0x922EC0u)) {  // 001334EC jz 0x001334F9
        Push(c, c.eax);  // 001334EE push eax
        Push(c, c.esi);  // 001334EF push esi
        CallAt(c, R32(0x922D8Cu), 0x001334F6);  // 001334F0 call [0x00922D8C]
        c.esp = c.esp + 0x8u;  // 001334F6 add esp, 0x08
    }
    c.edx = R32(0x922EC0u);  // 001334F9 mov edx, [0x00922EC0]
    if (R32(c.esp + 0xD0u) != c.edx) {  // 00133506 jz 0x00133522
        { uint32_t ea = (uint32_t)(c.esp + 0xD0u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00133508 fild [esp+0xD0]
        FstpF(c, c.esp + 0x8u);  // 0013350F fstp [esp+0x08]
        c.eax = R32(c.esp + 0x8u);  // 00133513 mov eax, [esp+0x08]
        Push(c, c.eax);  // 00133517 push eax
        Push(c, c.esi);  // 00133518 push esi
        CallAt(c, R32(0x922DF4u), 0x0013351F);  // 00133519 call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0013351F add esp, 0x08
    }
    c.eax = R32(c.esp + 0xD4u);  // 00133522 mov eax, [esp+0xD4]
    if (c.eax != R32(0x922EC0u)) {  // 0013352F jz 0x0013353C
        Push(c, c.eax);  // 00133531 push eax
        Push(c, c.esi);  // 00133532 push esi
        CallAt(c, R32(0x922D94u), 0x00133539);  // 00133533 call [0x00922D94]
        c.esp = c.esp + 0x8u;  // 00133539 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xD8u);  // 0013353C mov eax, [esp+0xD8]
    if (c.eax != R32(0x922EC0u)) {  // 00133549 jz 0x00133556
        Push(c, c.eax);  // 0013354B push eax
        Push(c, c.esi);  // 0013354C push esi
        CallAt(c, R32(0x922D9Cu), 0x00133553);  // 0013354D call [0x00922D9C]
        c.esp = c.esp + 0x8u;  // 00133553 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xDCu);  // 00133556 mov eax, [esp+0xDC]
    if (c.eax != 0) {  // 0013355F jz 0x0013357F
        Push(c, c.ecx);  // 00133561 push ecx
        c.edx = c.esp + 0xE0u;  // 00133562 lea edx, [esp+0xE0]
        c.ecx = c.esp;  // 00133569 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 0013356B mov [esp+0x0C], esp
        Push(c, c.edx);  // 0013356F push edx
        CallAt(c, 0x0011D5E0, 0x00133575);  // 00133570 call 0x0011D5E0
        Push(c, c.esi);  // 00133575 push esi
        CallAt(c, R32(0x922DA4u), 0x0013357C);  // 00133576 call [0x00922DA4]
        c.esp = c.esp + 0x8u;  // 0013357C add esp, 0x08
    }
    c.eax = R32(c.esp + 0xE0u);  // 0013357F mov eax, [esp+0xE0]
    if (c.eax != 0) {  // 00133588 jz 0x001335A8
        Push(c, c.ecx);  // 0013358A push ecx
        c.eax = c.esp + 0xE4u;  // 0013358B lea eax, [esp+0xE4]
        c.ecx = c.esp;  // 00133592 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 00133594 mov [esp+0x0C], esp
        Push(c, c.eax);  // 00133598 push eax
        CallAt(c, 0x0011D5E0, 0x0013359E);  // 00133599 call 0x0011D5E0
        Push(c, c.esi);  // 0013359E push esi
        CallAt(c, R32(0x922DACu), 0x001335A5);  // 0013359F call [0x00922DAC]
        c.esp = c.esp + 0x8u;  // 001335A5 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xE4u);  // 001335A8 mov eax, [esp+0xE4]
    if (c.eax != 0) {  // 001335B1 jz 0x001335D1
        Push(c, c.ecx);  // 001335B3 push ecx
        c.edx = c.esp + 0xE8u;  // 001335B4 lea edx, [esp+0xE8]
        c.ecx = c.esp;  // 001335BB mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 001335BD mov [esp+0x0C], esp
        Push(c, c.edx);  // 001335C1 push edx
        CallAt(c, 0x0011D5E0, 0x001335C7);  // 001335C2 call 0x0011D5E0
        Push(c, c.esi);  // 001335C7 push esi
        CallAt(c, R32(0x922DB4u), 0x001335CE);  // 001335C8 call [0x00922DB4]
        c.esp = c.esp + 0x8u;  // 001335CE add esp, 0x08
    }
    c.eax = R32(c.esp + 0xE8u);  // 001335D1 mov eax, [esp+0xE8]
    if (c.eax != 0) {  // 001335DA jz 0x001335FA
        Push(c, c.ecx);  // 001335DC push ecx
        c.eax = c.esp + 0xECu;  // 001335DD lea eax, [esp+0xEC]
        c.ecx = c.esp;  // 001335E4 mov ecx, esp
        W32(c.esp + 0xCu, c.esp);  // 001335E6 mov [esp+0x0C], esp
        Push(c, c.eax);  // 001335EA push eax
        CallAt(c, 0x0011D5E0, 0x001335F0);  // 001335EB call 0x0011D5E0
        Push(c, c.esi);  // 001335F0 push esi
        CallAt(c, R32(0x922DBCu), 0x001335F7);  // 001335F1 call [0x00922DBC]
        c.esp = c.esp + 0x8u;  // 001335F7 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xECu);  // 001335FA mov eax, [esp+0xEC]
    if (c.eax != R32(0x922EB4u)) {  // 00133607 jz 0x00133614
        Push(c, c.eax);  // 00133609 push eax
        Push(c, c.esi);  // 0013360A push esi
        CallAt(c, R32(0x922DC4u), 0x00133611);  // 0013360B call [0x00922DC4]
        c.esp = c.esp + 0x8u;  // 00133611 add esp, 0x08
    }
    c.eax = R32(c.esp + 0xF8u);  // 00133614 mov eax, [esp+0xF8]
    if (c.eax != R32(0x922EC0u)) {  // 00133621 jz 0x0013362E
        Push(c, c.eax);  // 00133623 push eax
        Push(c, c.esi);  // 00133624 push esi
        CallAt(c, R32(0x922E0Cu), 0x0013362B);  // 00133625 call [0x00922E0C]
        c.esp = c.esp + 0x8u;  // 0013362B add esp, 0x08
    }
    c.eax = R32(c.esp + 0xFCu);  // 0013362E mov eax, [esp+0xFC]
    if (c.eax != R32(0x922EC0u)) {  // 0013363B jz 0x00133648
        Push(c, c.eax);  // 0013363D push eax
        Push(c, c.esi);  // 0013363E push esi
        CallAt(c, R32(0x922DD4u), 0x00133645);  // 0013363F call [0x00922DD4]
        c.esp = c.esp + 0x8u;  // 00133645 add esp, 0x08
    }
    c.ecx = c.esp + 0x8u;  // 00133648 lea ecx, [esp+0x08]
    Push(c, 0x8245F4u);  // 0013364C push 0x8245F4
    Push(c, c.ecx);  // 00133651 push ecx
    CallAt(c, 0x0011A6B0, 0x00133657);  // 00133652 call 0x0011A6B0
    Push(c, 0x1u);  // 00133657 push 0x01
    Push(c, c.eax);  // 00133659 push eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0013365A mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00119A20, 0x00133664);  // 0013365F call 0x00119A20
    c.esp = c.esp + 0x10u;  // 00133664 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 00133667 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0013366B mov bl, al
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0013366D mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x00133677);  // 00133672 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001336B1;  // 00133679 jz 0x001336B1
    Push(c, 0xCu);  // 0013367B push 0x0C
    CallAt(c, R32(0x922928u), 0x00133683);  // 0013367D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00133683 add esp, 0x04
    if (c.eax != 0) {  // 00133688 jz 0x0013369C
        W32(c.eax, 0x7F5BA0u);  // 0013368A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x122230u);  // 00133690 mov dword ptr [eax+0x04], 0x122230
        W32(c.eax + 0x8u, c.esi);  // 00133697 mov [eax+0x08], esi
        goto loc_0013369E;  // 0013369A jmp 0x0013369E
    }
    c.eax = 0u;  // 0013369C xor eax, eax
loc_0013369E:
    Push(c, 0x0u);  // 0013369E push 0x00
    Push(c, c.eax);  // 001336A0 push eax
    Push(c, c.esi);  // 001336A1 push esi
    Push(c, 0x0u);  // 001336A2 push 0x00
    Push(c, 0x0u);  // 001336A4 push 0x00
    Push(c, 0x0u);  // 001336A6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001336AE);  // 001336A8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001336AE add esp, 0x18
loc_001336B1:
    c.ecx = c.esp + 0x20u;  // 001336B1 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 001336B5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x001336C2);  // 001336BD call 0x0052B970
    c.ecx = R32(c.esp + 0xCu);  // 001336C2 mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 001336C6 pop esi
    W32(c.fs_base, c.ecx);  // 001336C7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001336CE pop ebx
    c.esp = c.esp + 0x10u;  // 001336CF add esp, 0x10
    return Ret(c);  // 001336D2 ret
}

// BroScr_SetupPlayerWeapons (00137780): (the player, a notify) the player's weapons taken away and given back: the weapon and ammunition of each slot (grenade, pistol, primaryb, primary) kept, all taken (Ent_ClearWeapons), the notify waited for, then each given back with its ammunition and clip
void BroScr_SetupPlayerWeapons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00137780 push 0xFFFFFFFF
    Push(c, 0x36BD1Cu);  // 00137782 push 0x36BD1C
    c.eax = R32(c.fs_base);  // 00137787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013778D push eax
    W32(c.fs_base, c.esp);  // 0013778E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00137795 sub esp, 0x3C
    Push(c, c.ebx);  // 00137798 push ebx
    Push(c, c.ebp);  // 00137799 push ebp
    Push(c, c.esi);  // 0013779A push esi
    Push(c, c.edi);  // 0013779B push edi
    c.edi = 0u;  // 0013779C xor edi, edi
    Push(c, 0x82466Cu);  // 0013779E push 0x82466C
    c.ecx = c.esp + 0x18u;  // 001377A3 lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.edi);  // 001377A7 mov [esp+0x14], edi
    CallAt(c, 0x0011EB50, 0x001377B0);  // 001377AB call 0x0011EB50
    c.edx = R32(0x922EECu);  // 001377B0 mov edx, [0x00922EEC]
    c.eax = c.esp + 0x10u;  // 001377B6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001377BA push eax
    c.ecx = c.esp + 0x18u;  // 001377BB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001377BF push ecx
    Push(c, c.edx);  // 001377C0 push edx
    W32(c.esp + 0x60u, c.edi);  // 001377C1 mov [esp+0x60], edi
    CallAt(c, R32(0x9227DCu), 0x001377CB);  // 001377C5 call [0x009227DC]
    c.esp = c.esp + 0xCu;  // 001377CB add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 001377CE lea ecx, [esp+0x14]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 001377D2 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001377DF);  // 001377DA call 0x0011D640
    W32(c.esp + 0x1Cu, c.edi);  // 001377DF mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 001377E3 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 001377E7 mov [esp+0x24], edi
    Push(c, 0x7u);  // 001377EB push 0x07
    c.esi = 0x1u;  // 001377ED mov esi, 0x01
    Push(c, 0x4u);  // 001377F2 push 0x04
    c.ecx = c.esp + 0x24u;  // 001377F4 lea ecx, [esp+0x24]
    W32(c.esp + 0x5Cu, c.esi);  // 001377F8 mov [esp+0x5C], esi
    CallAt(c, 0x0045C2E0, 0x00137801);  // 001377FC call 0x0045C2E0
    c.ebx = R32(c.esp + 0x1Cu);  // 00137801 mov ebx, [esp+0x1C]
    c.ecx = c.ebx + 0xCu;  // 00137805 lea ecx, [ebx+0x0C]
    Push(c, 0x82B690u);  // 00137808 push 0x82B690
    CallAt(c, 0x0011DD20, 0x00137812);  // 0013780D call 0x0011DD20
    if (R32(c.esp + 0x24u) > 0x2u) {  // 00137817 jbe 0x0013781E
        c.ecx = c.ebx + 0x8u;  // 00137819 lea ecx, [ebx+0x08]
        goto loc_00137832;  // 0013781C jmp 0x00137832
    }
    Push(c, 0x6u);  // 0013781E push 0x06
    Push(c, 0x3u);  // 00137820 push 0x03
    c.ecx = c.esp + 0x24u;  // 00137822 lea ecx, [esp+0x24]
    CallAt(c, 0x0045C2E0, 0x0013782B);  // 00137826 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x1Cu);  // 0013782B mov ecx, [esp+0x1C]
    c.ecx = c.ecx + 0x8u;  // 0013782F add ecx, 0x08
loc_00137832:
    Push(c, 0x82B698u);  // 00137832 push 0x82B698
    CallAt(c, 0x0011DD20, 0x0013783C);  // 00137837 call 0x0011DD20
    if (R32(c.esp + 0x24u) <= c.esi) {  // 00137840 jnbe 0x0013784F
        Push(c, 0x5u);  // 00137842 push 0x05
        Push(c, 0x2u);  // 00137844 push 0x02
        c.ecx = c.esp + 0x24u;  // 00137846 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0013784F);  // 0013784A call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 0013784F mov ecx, [esp+0x1C]
    c.ecx = c.ecx + 0x4u;  // 00137853 add ecx, 0x04
    Push(c, 0x836824u);  // 00137856 push 0x836824
    CallAt(c, 0x0011DD20, 0x00137860);  // 0013785B call 0x0011DD20
    if (R32(c.esp + 0x24u) <= c.edi) {  // 00137864 jnbe 0x00137872
        Push(c, 0x4u);  // 00137866 push 0x04
        Push(c, c.esi);  // 00137868 push esi
        c.ecx = c.esp + 0x24u;  // 00137869 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x00137872);  // 0013786D call 0x0045C2E0
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 00137872 mov ecx, [esp+0x1C]
    Push(c, 0x836830u);  // 00137876 push 0x836830
    CallAt(c, 0x0011DD20, 0x00137880);  // 0013787B call 0x0011DD20
    W32(c.esp + 0x28u, c.edi);  // 00137880 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00137884 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00137888 mov [esp+0x30], edi
    W32(c.esp + 0x40u, c.edi);  // 0013788C mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 00137890 mov [esp+0x44], edi
    W32(c.esp + 0x48u, c.edi);  // 00137894 mov [esp+0x48], edi
    W32(c.esp + 0x34u, c.edi);  // 00137898 mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 0013789C mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 001378A0 mov [esp+0x3C], edi
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 001378A4 mov byte ptr [esp+0x54], 0x04
    // 001378A9 lea esp, [esp] (filler)
loc_001378B0:
    c.eax = R32(c.esp + 0x30u);  // 001378B0 mov eax, [esp+0x30]
    c.ebp = c.esi - 0x1u;  // 001378B4 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 001378B9 jnb 0x001378C4
        c.eax = R32(c.esp + 0x28u);  // 001378BB mov eax, [esp+0x28]
        c.ebx = c.edi + c.eax * 1;  // 001378BF lea ebx, [edi+eax*1]
        goto loc_001378D9;  // 001378C2 jmp 0x001378D9
    }
    c.ecx = c.esi + 0x3u;  // 001378C4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001378C7 push ecx
    Push(c, c.esi);  // 001378C8 push esi
    c.ecx = c.esp + 0x30u;  // 001378C9 lea ecx, [esp+0x30]
    CallAt(c, 0x0045C2E0, 0x001378D2);  // 001378CD call 0x0045C2E0
    c.edx = R32(c.esp + 0x28u);  // 001378D2 mov edx, [esp+0x28]
    c.ebx = c.edi + c.edx * 1;  // 001378D6 lea ebx, [edi+edx*1]
loc_001378D9:
    if (c.ebp < R32(c.esp + 0x24u)) {  // 001378DD jnb 0x001378E8
        c.eax = R32(c.esp + 0x1Cu);  // 001378DF mov eax, [esp+0x1C]
        c.ebp = c.edi + c.eax * 1;  // 001378E3 lea ebp, [edi+eax*1]
        goto loc_001378FD;  // 001378E6 jmp 0x001378FD
    }
    c.ecx = c.esi + 0x3u;  // 001378E8 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001378EB push ecx
    Push(c, c.esi);  // 001378EC push esi
    c.ecx = c.esp + 0x24u;  // 001378ED lea ecx, [esp+0x24]
    CallAt(c, 0x0045C2E0, 0x001378F6);  // 001378F1 call 0x0045C2E0
    c.edx = R32(c.esp + 0x1Cu);  // 001378F6 mov edx, [esp+0x1C]
    c.ebp = c.edi + c.edx * 1;  // 001378FA lea ebp, [edi+edx*1]
loc_001378FD:
    c.eax = c.ebp;  // 001378FD mov eax, ebp
    Push(c, c.ebx);  // 001378FF push ebx
    Push(c, c.eax);  // 00137900 push eax
    c.eax = R32(0x922EECu);  // 00137901 mov eax, [0x00922EEC]
    Push(c, c.eax);  // 00137906 push eax
    CallAt(c, R32(0x922860u), 0x0013790D);  // 00137907 call [0x00922860]
    c.eax = R32(c.esp + 0x30u);  // 0013790D mov eax, [esp+0x30]
    c.ebx = c.esi - 0x1u;  // 00137911 lea ebx, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 00137914 add esp, 0x0C
    if (c.ebx >= c.eax) {  // 00137919 jb 0x00137930
        c.ecx = c.esi + 0x3u;  // 0013791B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0013791E push ecx
        Push(c, c.esi);  // 0013791F push esi
        c.ecx = c.esp + 0x24u;  // 00137920 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x00137929);  // 00137924 call 0x0045C2E0
        c.edx = R32(c.esp + 0x1Cu);  // 00137929 mov edx, [esp+0x1C]
        c.ebp = c.edi + c.edx * 1;  // 0013792D lea ebp, [edi+edx*1]
    }
    if (c.ebx < R32(c.esp + 0x48u)) {  // 00137934 jnb 0x0013793F
        c.eax = R32(c.esp + 0x40u);  // 00137936 mov eax, [esp+0x40]
        c.ebx = c.edi + c.eax * 1;  // 0013793A lea ebx, [edi+eax*1]
        goto loc_00137954;  // 0013793D jmp 0x00137954
    }
    c.ecx = c.esi + 0x3u;  // 0013793F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00137942 push ecx
    Push(c, c.esi);  // 00137943 push esi
    c.ecx = c.esp + 0x48u;  // 00137944 lea ecx, [esp+0x48]
    CallAt(c, 0x0045CAD0, 0x0013794D);  // 00137948 call 0x0045CAD0
    c.edx = R32(c.esp + 0x40u);  // 0013794D mov edx, [esp+0x40]
    c.ebx = c.edi + c.edx * 1;  // 00137951 lea ebx, [edi+edx*1]
loc_00137954:
    c.eax = R32(0x922EECu);  // 00137954 mov eax, [0x00922EEC]
    Push(c, c.ebp);  // 00137959 push ebp
    Push(c, c.eax);  // 0013795A push eax
    CallAt(c, R32(0x922868u), 0x00137961);  // 0013795B call [0x00922868]
    W32(c.ebx, c.eax);  // 00137961 mov [ebx], eax
    c.eax = R32(c.esp + 0x2Cu);  // 00137963 mov eax, [esp+0x2C]
    c.ebx = c.esi - 0x1u;  // 00137967 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0013796A add esp, 0x08
    if (c.ebx >= c.eax) {  // 0013796F jb 0x00137986
        c.ecx = c.esi + 0x3u;  // 00137971 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00137974 push ecx
        Push(c, c.esi);  // 00137975 push esi
        c.ecx = c.esp + 0x24u;  // 00137976 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x0013797F);  // 0013797A call 0x0045C2E0
        c.edx = R32(c.esp + 0x1Cu);  // 0013797F mov edx, [esp+0x1C]
        c.ebp = c.edi + c.edx * 1;  // 00137983 lea ebp, [edi+edx*1]
    }
    if (c.ebx < R32(c.esp + 0x3Cu)) {  // 0013798A jnb 0x00137995
        c.eax = R32(c.esp + 0x34u);  // 0013798C mov eax, [esp+0x34]
        c.ebx = c.edi + c.eax * 1;  // 00137990 lea ebx, [edi+eax*1]
        goto loc_001379AA;  // 00137993 jmp 0x001379AA
    }
    c.ecx = c.esi + 0x3u;  // 00137995 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00137998 push ecx
    Push(c, c.esi);  // 00137999 push esi
    c.ecx = c.esp + 0x3Cu;  // 0013799A lea ecx, [esp+0x3C]
    CallAt(c, 0x0045CAD0, 0x001379A3);  // 0013799E call 0x0045CAD0
    c.edx = R32(c.esp + 0x34u);  // 001379A3 mov edx, [esp+0x34]
    c.ebx = c.edi + c.edx * 1;  // 001379A7 lea ebx, [edi+edx*1]
loc_001379AA:
    c.eax = R32(0x922EECu);  // 001379AA mov eax, [0x00922EEC]
    Push(c, c.ebp);  // 001379AF push ebp
    Push(c, c.eax);  // 001379B0 push eax
    CallAt(c, R32(0x922870u), 0x001379B7);  // 001379B1 call [0x00922870]
    c.esp = c.esp + 0x8u;  // 001379B7 add esp, 0x08
    c.esi = c.esi + 1u;  // 001379BA inc esi
    W32(c.ebx, c.eax);  // 001379BB mov [ebx], eax
    c.eax = 0u;  // 001379BD xor eax, eax
    c.edi = c.edi + 0x4u;  // 001379BF add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 001379C2 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x4u)) ? 1u : 0u);  // 001379C8 setl al
    if (c.eax != 0) goto loc_001378B0;  // 001379CD jnz 0x001378B0
    c.edx = R32(0x922EECu);  // 001379D3 mov edx, [0x00922EEC]
    Push(c, c.edx);  // 001379D9 push edx
    CallAt(c, R32(0x9227D0u), 0x001379E0);  // 001379DA call [0x009227D0]
    c.eax = R32(0x922EE0u);  // 001379E0 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 001379E5 add esp, 0x04
    if (c.eax != 0) {  // 001379EA jz 0x001379F1
        c.ecx = c.eax + 0x4u;  // 001379EC lea ecx, [eax+0x04]
        goto loc_001379F3;  // 001379EF jmp 0x001379F3
    }
    c.ecx = 0u;  // 001379F1 xor ecx, ecx
loc_001379F3:
    c.eax = 0x54965009u;  // 001379F3 mov eax, 0x54965009
    Push(c, c.eax);  // 001379F8 push eax
    Push(c, c.ecx);  // 001379F9 push ecx
    c.ecx = R32(c.ecx);  // 001379FA mov ecx, [ecx]
    c.eax = c.esp;  // 001379FC mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001379FE mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00137A02 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00137A09);  // 00137A04 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00137A09 add esp, 0x08
    c.edi = 0u;  // 00137A0C xor edi, edi
    c.esi = 0x1u;  // 00137A0E mov esi, 0x01
loc_00137A13:
    c.eax = R32(c.esp + 0x30u);  // 00137A13 mov eax, [esp+0x30]
    c.ebp = c.esi - 0x1u;  // 00137A17 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00137A1C jnb 0x00137A27
        c.edx = R32(c.esp + 0x28u);  // 00137A1E mov edx, [esp+0x28]
        c.ebx = c.edi + c.edx * 1;  // 00137A22 lea ebx, [edi+edx*1]
        goto loc_00137A3C;  // 00137A25 jmp 0x00137A3C
    }
    c.eax = c.esi + 0x3u;  // 00137A27 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00137A2A push eax
    Push(c, c.esi);  // 00137A2B push esi
    c.ecx = c.esp + 0x30u;  // 00137A2C lea ecx, [esp+0x30]
    CallAt(c, 0x0045C2E0, 0x00137A35);  // 00137A30 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x28u);  // 00137A35 mov ecx, [esp+0x28]
    c.ebx = c.edi + c.ecx * 1;  // 00137A39 lea ebx, [edi+ecx*1]
loc_00137A3C:
    if (c.ebp < R32(c.esp + 0x24u)) {  // 00137A40 jnb 0x00137A4B
        c.edx = R32(c.esp + 0x1Cu);  // 00137A42 mov edx, [esp+0x1C]
        c.ebp = c.edi + c.edx * 1;  // 00137A46 lea ebp, [edi+edx*1]
        goto loc_00137A60;  // 00137A49 jmp 0x00137A60
    }
    c.eax = c.esi + 0x3u;  // 00137A4B lea eax, [esi+0x03]
    Push(c, c.eax);  // 00137A4E push eax
    Push(c, c.esi);  // 00137A4F push esi
    c.ecx = c.esp + 0x24u;  // 00137A50 lea ecx, [esp+0x24]
    CallAt(c, 0x0045C2E0, 0x00137A59);  // 00137A54 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x1Cu);  // 00137A59 mov ecx, [esp+0x1C]
    c.ebp = c.edi + c.ecx * 1;  // 00137A5D lea ebp, [edi+ecx*1]
loc_00137A60:
    c.edx = R32(0x922EECu);  // 00137A60 mov edx, [0x00922EEC]
    c.eax = c.ebp;  // 00137A66 mov eax, ebp
    Push(c, c.ebx);  // 00137A68 push ebx
    Push(c, c.eax);  // 00137A69 push eax
    Push(c, c.edx);  // 00137A6A push edx
    CallAt(c, R32(0x922864u), 0x00137A71);  // 00137A6B call [0x00922864]
    c.eax = R32(c.esp + 0x54u);  // 00137A71 mov eax, [esp+0x54]
    c.ebx = c.esi - 0x1u;  // 00137A75 lea ebx, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 00137A78 add esp, 0x0C
    if (c.ebx >= c.eax) {  // 00137A7D jb 0x00137A8D
        c.edx = c.esi + 0x3u;  // 00137A7F lea edx, [esi+0x03]
        Push(c, c.edx);  // 00137A82 push edx
        Push(c, c.esi);  // 00137A83 push esi
        c.ecx = c.esp + 0x48u;  // 00137A84 lea ecx, [esp+0x48]
        CallAt(c, 0x0045CAD0, 0x00137A8D);  // 00137A88 call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x40u);  // 00137A8D mov eax, [esp+0x40]
    c.ecx = c.edi + c.eax * 1;  // 00137A91 lea ecx, [edi+eax*1]
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x14u, c.ecx);  // 00137A98 mov [esp+0x14], ecx
    if (ua >= ub) {  // 00137A9C jb 0x00137AB3
        c.edx = c.esi + 0x3u;  // 00137A9E lea edx, [esi+0x03]
        Push(c, c.edx);  // 00137AA1 push edx
        Push(c, c.esi);  // 00137AA2 push esi
        c.ecx = c.esp + 0x24u;  // 00137AA3 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x00137AAC);  // 00137AA7 call 0x0045C2E0
        c.eax = R32(c.esp + 0x1Cu);  // 00137AAC mov eax, [esp+0x1C]
        c.ebp = c.edi + c.eax * 1;  // 00137AB0 lea ebp, [edi+eax*1]
    }
    c.ecx = R32(c.esp + 0x14u);  // 00137AB3 mov ecx, [esp+0x14]
    c.ecx = R32(c.ecx);  // 00137AB7 mov ecx, [ecx]
    c.edx = R32(0x922EECu);  // 00137AB9 mov edx, [0x00922EEC]
    Push(c, c.ecx);  // 00137ABF push ecx
    c.eax = c.ebp;  // 00137AC0 mov eax, ebp
    Push(c, c.eax);  // 00137AC2 push eax
    Push(c, c.edx);  // 00137AC3 push edx
    CallAt(c, R32(0x92286Cu), 0x00137ACA);  // 00137AC4 call [0x0092286C]
    c.eax = R32(c.esp + 0x48u);  // 00137ACA mov eax, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 00137ACE add esp, 0x0C
    if (c.ebx >= c.eax) {  // 00137AD3 jb 0x00137AE3
        c.edx = c.esi + 0x3u;  // 00137AD5 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00137AD8 push edx
        Push(c, c.esi);  // 00137AD9 push esi
        c.ecx = c.esp + 0x3Cu;  // 00137ADA lea ecx, [esp+0x3C]
        CallAt(c, 0x0045CAD0, 0x00137AE3);  // 00137ADE call 0x0045CAD0
    }
    c.eax = R32(c.esp + 0x34u);  // 00137AE3 mov eax, [esp+0x34]
    c.ecx = c.edi + c.eax * 1;  // 00137AE7 lea ecx, [edi+eax*1]
    ua = c.ebx; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x14u, c.ecx);  // 00137AEE mov [esp+0x14], ecx
    if (ua >= ub) {  // 00137AF2 jb 0x00137B09
        c.edx = c.esi + 0x3u;  // 00137AF4 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00137AF7 push edx
        Push(c, c.esi);  // 00137AF8 push esi
        c.ecx = c.esp + 0x24u;  // 00137AF9 lea ecx, [esp+0x24]
        CallAt(c, 0x0045C2E0, 0x00137B02);  // 00137AFD call 0x0045C2E0
        c.eax = R32(c.esp + 0x1Cu);  // 00137B02 mov eax, [esp+0x1C]
        c.ebp = c.edi + c.eax * 1;  // 00137B06 lea ebp, [edi+eax*1]
    }
    c.ecx = R32(c.esp + 0x14u);  // 00137B09 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx);  // 00137B0D mov eax, [ecx]
    c.edx = R32(0x922EECu);  // 00137B0F mov edx, [0x00922EEC]
    Push(c, c.eax);  // 00137B15 push eax
    Push(c, c.ebp);  // 00137B16 push ebp
    Push(c, c.edx);  // 00137B17 push edx
    CallAt(c, R32(0x922874u), 0x00137B1E);  // 00137B18 call [0x00922874]
    c.esp = c.esp + 0xCu;  // 00137B1E add esp, 0x0C
    c.esi = c.esi + 1u;  // 00137B21 inc esi
    c.ecx = 0u;  // 00137B22 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00137B24 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00137B27 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 00137B2D setl cl
    c.eax = c.ecx;  // 00137B30 mov eax, ecx
    if (c.eax != 0) goto loc_00137A13;  // 00137B34 jnz 0x00137A13
    c.eax = R32(c.esp + 0x10u);  // 00137B3A mov eax, [esp+0x10]
    if (int32_t(c.eax) > 0) {  // 00137B40 jle 0x00137B7D
        Push(c, 0x82466Cu);  // 00137B42 push 0x82466C
        c.ecx = c.esp + 0x1Cu;  // 00137B47 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00137B50);  // 00137B4B call 0x0011EB50
        c.edx = R32(c.esp + 0x10u);  // 00137B50 mov edx, [esp+0x10]
        c.ecx = R32(0x922EECu);  // 00137B54 mov ecx, [0x00922EEC]
        Push(c, c.edx);  // 00137B5A push edx
        c.eax = c.esp + 0x1Cu;  // 00137B5B lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00137B5F push eax
        Push(c, c.ecx);  // 00137B60 push ecx
        W8(c.esp + 0x60u, uint8_t(0x5u));  // 00137B61 mov byte ptr [esp+0x60], 0x05
        CallAt(c, R32(0x9227C8u), 0x00137B6C);  // 00137B66 call [0x009227C8]
        c.esp = c.esp + 0xCu;  // 00137B6C add esp, 0x0C
        c.ecx = c.esp + 0x18u;  // 00137B6F lea ecx, [esp+0x18]
        W8(c.esp + 0x54u, uint8_t(0x4u));  // 00137B73 mov byte ptr [esp+0x54], 0x04
        CallAt(c, 0x0011D640, 0x00137B7D);  // 00137B78 call 0x0011D640
    }
    c.eax = R32(0x922EE0u);  // 00137B7D mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00137B84 jz 0x00137B8B
        c.eax = c.eax + 0x4u;  // 00137B86 add eax, 0x04
        goto loc_00137B8D;  // 00137B89 jmp 0x00137B8D
    }
    c.eax = 0u;  // 00137B8B xor eax, eax
loc_00137B8D:
    c.eax = R32(c.eax);  // 00137B8D mov eax, [eax]
    Push(c, 0x88C7E941u);  // 00137B8F push 0x88C7E941
    Push(c, c.eax);  // 00137B94 push eax
    CallAt(c, R32(0x9221A4u), 0x00137B9B);  // 00137B95 call [0x009221A4]
    c.eax = R32(c.esp + 0x3Cu);  // 00137B9B mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00137B9F add esp, 0x08
    ua = c.eax;
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 00137BA4 mov byte ptr [esp+0x54], 0x03
    if (ua != 0) {  // 00137BA9 jz 0x00137BB4
        Push(c, c.eax);  // 00137BAB push eax
        CallAt(c, 0x002F5E10, 0x00137BB1);  // 00137BAC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00137BB1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x40u);  // 00137BB4 mov eax, [esp+0x40]
    ua = c.eax;
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00137BBA mov byte ptr [esp+0x54], 0x02
    if (ua != 0) {  // 00137BBF jz 0x00137BCA
        Push(c, c.eax);  // 00137BC1 push eax
        CallAt(c, 0x002F5E10, 0x00137BC7);  // 00137BC2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00137BC7 add esp, 0x04
    }
    c.ebx = R32(c.esp + 0x28u);  // 00137BCA mov ebx, [esp+0x28]
    ua = c.ebx;
    W8(c.esp + 0x54u, uint8_t(0x1u));  // 00137BD0 mov byte ptr [esp+0x54], 0x01
    if (ua == 0) goto loc_00137BFB;  // 00137BD5 jz 0x00137BFB
    c.edx = R32(c.esp + 0x30u);  // 00137BD7 mov edx, [esp+0x30]
    c.edi = c.ebx + c.edx * 4;  // 00137BDB lea edi, [ebx+edx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00137BE0 mov esi, ebx
    if (ua == ub) goto loc_00137BF2;  // 00137BE2 jz 0x00137BF2
loc_00137BE4:
    c.ecx = c.esi;  // 00137BE4 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00137BEB);  // 00137BE6 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00137BEB add esi, 0x04
    if (c.esi != c.edi) goto loc_00137BE4;  // 00137BF0 jnz 0x00137BE4
loc_00137BF2:
    Push(c, c.ebx);  // 00137BF2 push ebx
    CallAt(c, 0x002F5E10, 0x00137BF8);  // 00137BF3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00137BF8 add esp, 0x04
loc_00137BFB:
    c.ebx = R32(c.esp + 0x1Cu);  // 00137BFB mov ebx, [esp+0x1C]
    ua = c.ebx;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00137C01 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (ua == 0) goto loc_00137C2F;  // 00137C09 jz 0x00137C2F
    c.eax = R32(c.esp + 0x24u);  // 00137C0B mov eax, [esp+0x24]
    c.edi = c.ebx + c.eax * 4;  // 00137C0F lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00137C14 mov esi, ebx
    if (ua == ub) goto loc_00137C26;  // 00137C16 jz 0x00137C26
loc_00137C18:
    c.ecx = c.esi;  // 00137C18 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00137C1F);  // 00137C1A call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00137C1F add esi, 0x04
    if (c.esi != c.edi) goto loc_00137C18;  // 00137C24 jnz 0x00137C18
loc_00137C26:
    Push(c, c.ebx);  // 00137C26 push ebx
    CallAt(c, 0x002F5E10, 0x00137C2C);  // 00137C27 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00137C2C add esp, 0x04
loc_00137C2F:
    c.ecx = R32(c.esp + 0x4Cu);  // 00137C2F mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00137C33 pop edi
    c.esi = Pop(c);  // 00137C34 pop esi
    c.ebp = Pop(c);  // 00137C35 pop ebp
    W32(c.fs_base, c.ecx);  // 00137C36 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00137C3D pop ebx
    c.esp = c.esp + 0x48u;  // 00137C3E add esp, 0x48
    return Ret(c);  // 00137C41 ret
}

// BroScr_InitWeaponNames (001398E0): the player's ammunition filled up: a list of the 24 weapons' names (m1carbine to stielhandgranate) walked, and each one that the player has given its full ammunition (Client_HasWeapon, Player_GiveMaxAmmo)
void BroScr_InitWeaponNames(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001398E0 push 0xFFFFFFFF
    Push(c, 0x36BF9Au);  // 001398E2 push 0x36BF9A
    c.eax = R32(c.fs_base);  // 001398E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001398ED push eax
    W32(c.fs_base, c.esp);  // 001398EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 001398F5 sub esp, 0x10
    Push(c, c.ebx);  // 001398F8 push ebx
    c.ebx = 0u;  // 001398F9 xor ebx, ebx
    Push(c, c.esi);  // 001398FB push esi
    Push(c, c.edi);  // 001398FC push edi
    W32(c.esp + 0x10u, c.ebx);  // 001398FD mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00139901 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00139905 mov [esp+0x18], ebx
    Push(c, 0x4u);  // 00139909 push 0x04
    Push(c, 0x1u);  // 0013990B push 0x01
    c.ecx = c.esp + 0x18u;  // 0013990D lea ecx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ebx);  // 00139911 mov [esp+0x2C], ebx
    CallAt(c, 0x0045C2E0, 0x0013991A);  // 00139915 call 0x0045C2E0
    c.esi = R32(c.esp + 0x10u);  // 0013991A mov esi, [esp+0x10]
    Push(c, 0x81F5B0u);  // 0013991E push 0x81F5B0
    c.ecx = c.esi;  // 00139923 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x0013992A);  // 00139925 call 0x0011DD20
    c.edi = R32(c.esp + 0x18u);  // 0013992A mov edi, [esp+0x18]
    if (c.edi <= 0x1u) {  // 00139931 jnbe 0x00139948
        Push(c, 0x5u);  // 00139933 push 0x05
        Push(c, 0x2u);  // 00139935 push 0x02
        c.ecx = c.esp + 0x18u;  // 00139937 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139940);  // 0013993B call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139940 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139944 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x4u;  // 00139948 lea ecx, [esi+0x04]
    Push(c, 0x7F88C0u);  // 0013994B push 0x7F88C0
    CallAt(c, 0x0011DD20, 0x00139955);  // 00139950 call 0x0011DD20
    if (c.edi <= 0x2u) {  // 00139958 jnbe 0x0013996F
        Push(c, 0x6u);  // 0013995A push 0x06
        Push(c, 0x3u);  // 0013995C push 0x03
        c.ecx = c.esp + 0x18u;  // 0013995E lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139967);  // 00139962 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139967 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 0013996B mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x8u;  // 0013996F lea ecx, [esi+0x08]
    Push(c, 0x7F88CCu);  // 00139972 push 0x7F88CC
    CallAt(c, 0x0011DD20, 0x0013997C);  // 00139977 call 0x0011DD20
    if (c.edi <= 0x3u) {  // 0013997F jnbe 0x00139996
        Push(c, 0x7u);  // 00139981 push 0x07
        Push(c, 0x4u);  // 00139983 push 0x04
        c.ecx = c.esp + 0x18u;  // 00139985 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x0013998E);  // 00139989 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 0013998E mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139992 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0xCu;  // 00139996 lea ecx, [esi+0x0C]
    Push(c, 0x81F5BCu);  // 00139999 push 0x81F5BC
    CallAt(c, 0x0011DD20, 0x001399A3);  // 0013999E call 0x0011DD20
    if (c.edi <= 0x4u) {  // 001399A6 jnbe 0x001399BD
        Push(c, 0x8u);  // 001399A8 push 0x08
        Push(c, 0x5u);  // 001399AA push 0x05
        c.ecx = c.esp + 0x18u;  // 001399AC lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x001399B5);  // 001399B0 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 001399B5 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 001399B9 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x10u;  // 001399BD lea ecx, [esi+0x10]
    Push(c, 0x80D0D4u);  // 001399C0 push 0x80D0D4
    CallAt(c, 0x0011DD20, 0x001399CA);  // 001399C5 call 0x0011DD20
    if (c.edi <= 0x5u) {  // 001399CD jnbe 0x001399E4
        Push(c, 0x9u);  // 001399CF push 0x09
        Push(c, 0x6u);  // 001399D1 push 0x06
        c.ecx = c.esp + 0x18u;  // 001399D3 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x001399DC);  // 001399D7 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 001399DC mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 001399E0 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x14u;  // 001399E4 lea ecx, [esi+0x14]
    Push(c, 0x824818u);  // 001399E7 push 0x824818
    CallAt(c, 0x0011DD20, 0x001399F1);  // 001399EC call 0x0011DD20
    if (c.edi <= 0x6u) {  // 001399F4 jnbe 0x00139A0B
        Push(c, 0xAu);  // 001399F6 push 0x0A
        Push(c, 0x7u);  // 001399F8 push 0x07
        c.ecx = c.esp + 0x18u;  // 001399FA lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139A03);  // 001399FE call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139A03 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139A07 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x18u;  // 00139A0B lea ecx, [esi+0x18]
    Push(c, 0x824810u);  // 00139A0E push 0x824810
    CallAt(c, 0x0011DD20, 0x00139A18);  // 00139A13 call 0x0011DD20
    if (c.edi <= 0x7u) {  // 00139A1B jnbe 0x00139A32
        Push(c, 0xBu);  // 00139A1D push 0x0B
        Push(c, 0x8u);  // 00139A1F push 0x08
        c.ecx = c.esp + 0x18u;  // 00139A21 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139A2A);  // 00139A25 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139A2A mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139A2E mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x1Cu;  // 00139A32 lea ecx, [esi+0x1C]
    Push(c, 0x824808u);  // 00139A35 push 0x824808
    CallAt(c, 0x0011DD20, 0x00139A3F);  // 00139A3A call 0x0011DD20
    if (c.edi <= 0x8u) {  // 00139A42 jnbe 0x00139A59
        Push(c, 0xCu);  // 00139A44 push 0x0C
        Push(c, 0x9u);  // 00139A46 push 0x09
        c.ecx = c.esp + 0x18u;  // 00139A48 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139A51);  // 00139A4C call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139A51 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139A55 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x20u;  // 00139A59 lea ecx, [esi+0x20]
    Push(c, 0x8247FCu);  // 00139A5C push 0x8247FC
    CallAt(c, 0x0011DD20, 0x00139A66);  // 00139A61 call 0x0011DD20
    if (c.edi <= 0x9u) {  // 00139A69 jnbe 0x00139A80
        Push(c, 0xDu);  // 00139A6B push 0x0D
        Push(c, 0xAu);  // 00139A6D push 0x0A
        c.ecx = c.esp + 0x18u;  // 00139A6F lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139A78);  // 00139A73 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139A78 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139A7C mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x24u;  // 00139A80 lea ecx, [esi+0x24]
    Push(c, 0x8247F4u);  // 00139A83 push 0x8247F4
    CallAt(c, 0x0011DD20, 0x00139A8D);  // 00139A88 call 0x0011DD20
    if (c.edi <= 0xAu) {  // 00139A90 jnbe 0x00139AA7
        Push(c, 0xEu);  // 00139A92 push 0x0E
        Push(c, 0xBu);  // 00139A94 push 0x0B
        c.ecx = c.esp + 0x18u;  // 00139A96 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139A9F);  // 00139A9A call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139A9F mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139AA3 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x28u;  // 00139AA7 lea ecx, [esi+0x28]
    Push(c, 0x8247ECu);  // 00139AAA push 0x8247EC
    CallAt(c, 0x0011DD20, 0x00139AB4);  // 00139AAF call 0x0011DD20
    if (c.edi <= 0xBu) {  // 00139AB7 jnbe 0x00139ACE
        Push(c, 0xFu);  // 00139AB9 push 0x0F
        Push(c, 0xCu);  // 00139ABB push 0x0C
        c.ecx = c.esp + 0x18u;  // 00139ABD lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139AC6);  // 00139AC1 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139AC6 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139ACA mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x2Cu;  // 00139ACE lea ecx, [esi+0x2C]
    Push(c, 0x8247E4u);  // 00139AD1 push 0x8247E4
    CallAt(c, 0x0011DD20, 0x00139ADB);  // 00139AD6 call 0x0011DD20
    if (c.edi <= 0xCu) {  // 00139ADE jnbe 0x00139AF5
        Push(c, 0x10u);  // 00139AE0 push 0x10
        Push(c, 0xDu);  // 00139AE2 push 0x0D
        c.ecx = c.esp + 0x18u;  // 00139AE4 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139AED);  // 00139AE8 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139AED mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139AF1 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x30u;  // 00139AF5 lea ecx, [esi+0x30]
    Push(c, 0x8244F4u);  // 00139AF8 push 0x8244F4
    CallAt(c, 0x0011DD20, 0x00139B02);  // 00139AFD call 0x0011DD20
    if (c.edi <= 0xDu) {  // 00139B05 jnbe 0x00139B1C
        Push(c, 0x11u);  // 00139B07 push 0x11
        Push(c, 0xEu);  // 00139B09 push 0x0E
        c.ecx = c.esp + 0x18u;  // 00139B0B lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139B14);  // 00139B0F call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139B14 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139B18 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x34u;  // 00139B1C lea ecx, [esi+0x34]
    Push(c, 0x800B00u);  // 00139B1F push 0x800B00
    CallAt(c, 0x0011DD20, 0x00139B29);  // 00139B24 call 0x0011DD20
    if (c.edi <= 0xEu) {  // 00139B2C jnbe 0x00139B43
        Push(c, 0x12u);  // 00139B2E push 0x12
        Push(c, 0xFu);  // 00139B30 push 0x0F
        c.ecx = c.esp + 0x18u;  // 00139B32 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139B3B);  // 00139B36 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139B3B mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139B3F mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x38u;  // 00139B43 lea ecx, [esi+0x38]
    Push(c, 0x8247D8u);  // 00139B46 push 0x8247D8
    CallAt(c, 0x0011DD20, 0x00139B50);  // 00139B4B call 0x0011DD20
    if (c.edi <= 0xFu) {  // 00139B53 jnbe 0x00139B6A
        Push(c, 0x13u);  // 00139B55 push 0x13
        Push(c, 0x10u);  // 00139B57 push 0x10
        c.ecx = c.esp + 0x18u;  // 00139B59 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139B62);  // 00139B5D call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139B62 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139B66 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x3Cu;  // 00139B6A lea ecx, [esi+0x3C]
    Push(c, 0x8247CCu);  // 00139B6D push 0x8247CC
    CallAt(c, 0x0011DD20, 0x00139B77);  // 00139B72 call 0x0011DD20
    if (c.edi <= 0x10u) {  // 00139B7A jnbe 0x00139B91
        Push(c, 0x14u);  // 00139B7C push 0x14
        Push(c, 0x11u);  // 00139B7E push 0x11
        c.ecx = c.esp + 0x18u;  // 00139B80 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139B89);  // 00139B84 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139B89 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139B8D mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x40u;  // 00139B91 lea ecx, [esi+0x40]
    Push(c, 0x8247C0u);  // 00139B94 push 0x8247C0
    CallAt(c, 0x0011DD20, 0x00139B9E);  // 00139B99 call 0x0011DD20
    if (c.edi <= 0x11u) {  // 00139BA1 jnbe 0x00139BB8
        Push(c, 0x15u);  // 00139BA3 push 0x15
        Push(c, 0x12u);  // 00139BA5 push 0x12
        c.ecx = c.esp + 0x18u;  // 00139BA7 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139BB0);  // 00139BAB call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139BB0 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139BB4 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x44u;  // 00139BB8 lea ecx, [esi+0x44]
    Push(c, 0x8247B8u);  // 00139BBB push 0x8247B8
    CallAt(c, 0x0011DD20, 0x00139BC5);  // 00139BC0 call 0x0011DD20
    if (c.edi <= 0x12u) {  // 00139BC8 jnbe 0x00139BDF
        Push(c, 0x16u);  // 00139BCA push 0x16
        Push(c, 0x13u);  // 00139BCC push 0x13
        c.ecx = c.esp + 0x18u;  // 00139BCE lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139BD7);  // 00139BD2 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139BD7 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139BDB mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x48u;  // 00139BDF lea ecx, [esi+0x48]
    Push(c, 0x8247B0u);  // 00139BE2 push 0x8247B0
    CallAt(c, 0x0011DD20, 0x00139BEC);  // 00139BE7 call 0x0011DD20
    if (c.edi <= 0x13u) {  // 00139BEF jnbe 0x00139C06
        Push(c, 0x17u);  // 00139BF1 push 0x17
        Push(c, 0x14u);  // 00139BF3 push 0x14
        c.ecx = c.esp + 0x18u;  // 00139BF5 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139BFE);  // 00139BF9 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139BFE mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139C02 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x4Cu;  // 00139C06 lea ecx, [esi+0x4C]
    Push(c, 0x8247A8u);  // 00139C09 push 0x8247A8
    CallAt(c, 0x0011DD20, 0x00139C13);  // 00139C0E call 0x0011DD20
    if (c.edi <= 0x14u) {  // 00139C16 jnbe 0x00139C2D
        Push(c, 0x18u);  // 00139C18 push 0x18
        Push(c, 0x15u);  // 00139C1A push 0x15
        c.ecx = c.esp + 0x18u;  // 00139C1C lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139C25);  // 00139C20 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139C25 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139C29 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x50u;  // 00139C2D lea ecx, [esi+0x50]
    Push(c, 0x8247A0u);  // 00139C30 push 0x8247A0
    CallAt(c, 0x0011DD20, 0x00139C3A);  // 00139C35 call 0x0011DD20
    if (c.edi <= 0x15u) {  // 00139C3D jnbe 0x00139C54
        Push(c, 0x19u);  // 00139C3F push 0x19
        Push(c, 0x16u);  // 00139C41 push 0x16
        c.ecx = c.esp + 0x18u;  // 00139C43 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139C4C);  // 00139C47 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139C4C mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139C50 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x54u;  // 00139C54 lea ecx, [esi+0x54]
    Push(c, 0x824790u);  // 00139C57 push 0x824790
    CallAt(c, 0x0011DD20, 0x00139C61);  // 00139C5C call 0x0011DD20
    if (c.edi <= 0x16u) {  // 00139C64 jnbe 0x00139C7B
        Push(c, 0x1Au);  // 00139C66 push 0x1A
        Push(c, 0x17u);  // 00139C68 push 0x17
        c.ecx = c.esp + 0x18u;  // 00139C6A lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139C73);  // 00139C6E call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139C73 mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139C77 mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x58u;  // 00139C7B lea ecx, [esi+0x58]
    Push(c, 0x839978u);  // 00139C7E push 0x839978
    CallAt(c, 0x0011DD20, 0x00139C88);  // 00139C83 call 0x0011DD20
    if (c.edi <= 0x17u) {  // 00139C8B jnbe 0x00139CA2
        Push(c, 0x1Bu);  // 00139C8D push 0x1B
        Push(c, 0x18u);  // 00139C8F push 0x18
        c.ecx = c.esp + 0x18u;  // 00139C91 lea ecx, [esp+0x18]
        CallAt(c, 0x0045C2E0, 0x00139C9A);  // 00139C95 call 0x0045C2E0
        c.esi = R32(c.esp + 0x10u);  // 00139C9A mov esi, [esp+0x10]
        c.edi = R32(c.esp + 0x18u);  // 00139C9E mov edi, [esp+0x18]
    }
    c.ecx = c.esi + 0x5Cu;  // 00139CA2 lea ecx, [esi+0x5C]
    Push(c, 0x82466Cu);  // 00139CA5 push 0x82466C
    CallAt(c, 0x0011DD20, 0x00139CAF);  // 00139CAA call 0x0011DD20
    c.eax = 0u;  // 00139CAF xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 00139CB3 setnle al
    if (c.eax == c.ebx) goto loc_00139D5E;  // 00139CB8 jz 0x00139D5E
    W32(c.esp + 0xCu, c.ebx);  // 00139CBE mov [esp+0x0C], ebx
    c.ebx = 0x1u;  // 00139CC2 mov ebx, 0x01
    Push(c, c.ebp);  // 00139CC7 push ebp
loc_00139CC8:
    c.eax = c.ebx - 0x1u;  // 00139CC8 lea eax, [ebx-0x01]
    if (c.eax < c.edi) {  // 00139CCD jnb 0x00139CD8
        c.eax = R32(c.esp + 0x10u);  // 00139CCF mov eax, [esp+0x10]
        c.ebp = c.eax + c.esi * 1;  // 00139CD3 lea ebp, [eax+esi*1]
        goto loc_00139CF5;  // 00139CD6 jmp 0x00139CF5
    }
    c.ecx = c.ebx + 0x3u;  // 00139CD8 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 00139CDB push ecx
    Push(c, c.ebx);  // 00139CDC push ebx
    c.ecx = c.esp + 0x1Cu;  // 00139CDD lea ecx, [esp+0x1C]
    CallAt(c, 0x0045C2E0, 0x00139CE6);  // 00139CE1 call 0x0045C2E0
    c.esi = R32(c.esp + 0x14u);  // 00139CE6 mov esi, [esp+0x14]
    c.edx = R32(c.esp + 0x10u);  // 00139CEA mov edx, [esp+0x10]
    c.edi = R32(c.esp + 0x1Cu);  // 00139CEE mov edi, [esp+0x1C]
    c.ebp = c.edx + c.esi * 1;  // 00139CF2 lea ebp, [edx+esi*1]
loc_00139CF5:
    c.eax = R32(0x922EECu);  // 00139CF5 mov eax, [0x00922EEC]
    Push(c, c.ebp);  // 00139CFA push ebp
    Push(c, c.eax);  // 00139CFB push eax
    CallAt(c, R32(0x9227D8u), 0x00139D02);  // 00139CFC call [0x009227D8]
    c.esp = c.esp + 0x8u;  // 00139D02 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00139D07 jz 0x00139D3D
        c.eax = c.ebx - 0x1u;  // 00139D09 lea eax, [ebx-0x01]
        if (c.eax >= c.edi) {  // 00139D0E jb 0x00139D2D
            c.ecx = c.ebx + 0x3u;  // 00139D10 lea ecx, [ebx+0x03]
            Push(c, c.ecx);  // 00139D13 push ecx
            Push(c, c.ebx);  // 00139D14 push ebx
            c.ecx = c.esp + 0x1Cu;  // 00139D15 lea ecx, [esp+0x1C]
            CallAt(c, 0x0045C2E0, 0x00139D1E);  // 00139D19 call 0x0045C2E0
            c.esi = R32(c.esp + 0x14u);  // 00139D1E mov esi, [esp+0x14]
            c.edx = R32(c.esp + 0x10u);  // 00139D22 mov edx, [esp+0x10]
            c.edi = R32(c.esp + 0x1Cu);  // 00139D26 mov edi, [esp+0x1C]
            c.ebp = c.edx + c.esi * 1;  // 00139D2A lea ebp, [edx+esi*1]
        }
        c.eax = R32(0x922EECu);  // 00139D2D mov eax, [0x00922EEC]
        Push(c, c.ebp);  // 00139D32 push ebp
        Push(c, c.eax);  // 00139D33 push eax
        CallAt(c, R32(0x9227E8u), 0x00139D3A);  // 00139D34 call [0x009227E8]
        c.esp = c.esp + 0x8u;  // 00139D3A add esp, 0x08
    }
    c.ebp = R32(c.esp + 0x10u);  // 00139D3D mov ebp, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 00139D41 inc ebx
    c.ebp = c.ebp + 0x4u;  // 00139D42 add ebp, 0x04
    c.eax = 0u;  // 00139D45 xor eax, eax
    c.ecx = c.ebx - 0x1u;  // 00139D47 lea ecx, [ebx-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 00139D4C setl al
    W32(c.esp + 0x10u, c.ebp);  // 00139D4F mov [esp+0x10], ebp
    if (c.eax != 0) goto loc_00139CC8;  // 00139D55 jnz 0x00139CC8
    c.ebx = 0u;  // 00139D5B xor ebx, ebx
    c.ebp = Pop(c);  // 00139D5D pop ebp
loc_00139D5E:
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00139D60 mov dword ptr [esp+0x24], 0xFFFFFFFF
    if (ua == ub) goto loc_00139D8A;  // 00139D68 jz 0x00139D8A
    c.edi = c.esi + c.edi * 4;  // 00139D6A lea edi, [esi+edi*4]
    ua = c.esi; ub = c.edi;
    c.ebx = c.esi;  // 00139D6F mov ebx, esi
    if (ua == ub) goto loc_00139D81;  // 00139D71 jz 0x00139D81
loc_00139D73:
    c.ecx = c.ebx;  // 00139D73 mov ecx, ebx
    CallAt(c, 0x0011D640, 0x00139D7A);  // 00139D75 call 0x0011D640
    c.ebx = c.ebx + 0x4u;  // 00139D7A add ebx, 0x04
    if (c.ebx != c.edi) goto loc_00139D73;  // 00139D7F jnz 0x00139D73
loc_00139D81:
    Push(c, c.esi);  // 00139D81 push esi
    CallAt(c, 0x002F5E10, 0x00139D87);  // 00139D82 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00139D87 add esp, 0x04
loc_00139D8A:
    c.ecx = R32(c.esp + 0x1Cu);  // 00139D8A mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 00139D8E pop edi
    c.esi = Pop(c);  // 00139D8F pop esi
    c.ebx = Pop(c);  // 00139D90 pop ebx
    W32(c.fs_base, c.ecx);  // 00139D91 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00139D98 add esp, 0x1C
    return Ret(c);  // 00139D9B ret
}

// BroScr_SpawnConcreteGibs (0013E180): (a place, a direction, a count) concrete pieces thrown from a place: a script_model for each (xmodel/m_gib_concrete_a, _b) with a random turn, thrown along the direction with a random speed, faded and, six seconds later, deleted
void BroScr_SpawnConcreteGibs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0013E180 push 0xFFFFFFFF
    Push(c, 0x36C3C4u);  // 0013E182 push 0x36C3C4
    c.eax = R32(c.fs_base);  // 0013E187 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013E18D push eax
    W32(c.fs_base, c.esp);  // 0013E18E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB4u;  // 0013E195 sub esp, 0xB4
    Push(c, c.ebx);  // 0013E19B push ebx
    Push(c, c.ebp);  // 0013E19C push ebp
    Push(c, c.esi);  // 0013E19D push esi
    Push(c, c.edi);  // 0013E19E push edi
    c.edi = 0u;  // 0013E19F xor edi, edi
    c.ebx = 0u;  // 0013E1A1 xor ebx, ebx
    W32(c.esp + 0x10u, c.edi);  // 0013E1A3 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 0013E1A7 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.ebx);  // 0013E1AB mov [esp+0x18], ebx
    Push(c, 0x3u);  // 0013E1AF push 0x03
    W32(c.esp + 0xD0u, c.edi);  // 0013E1B1 mov [esp+0xD0], edi
    CallAt(c, R32(0x92222Cu), 0x0013E1BE);  // 0013E1B8 call [0x0092222C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0013E1BE movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 0013E1C6 add esp, 0x04
    c.eax = c.eax + 1u;  // 0013E1C9 inc eax
    c.ecx = 0u;  // 0013E1CA xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0013E1CE setnle cl
    W32(c.esp + 0x6Cu, c.eax);  // 0013E1D1 mov [esp+0x6C], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0013E1D5 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0013E1DB movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0013E1E1 movss [esp+0x28], xmm0
    c.eax = c.ecx;  // 0013E1E7 mov eax, ecx
    if (c.eax == c.edi) goto loc_0013E6DC;  // 0013E1EB jz 0x0013E6DC
    c.ebp = 0u;  // 0013E1F1 xor ebp, ebp
    c.esi = 0x1u;  // 0013E1F3 mov esi, 0x01
    goto loc_0013E200;  // 0013E1F8 jmp 0x0013E200
loc_0013E200:
    Push(c, 0x83AB98u);  // 0013E200 push 0x83AB98
    c.ecx = c.esp + 0x38u;  // 0013E205 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0013E20E);  // 0013E209 call 0x0011EB50
    c.edx = R32(c.esp + 0xD4u);  // 0013E20E mov edx, [esp+0xD4]
    Push(c, c.edx);  // 0013E215 push edx
    c.eax = c.esp + 0xA4u;  // 0013E216 lea eax, [esp+0xA4]
    Push(c, c.eax);  // 0013E21D push eax
    W8(c.esp + 0xD4u, uint8_t(0x1u));  // 0013E21E mov byte ptr [esp+0xD4], 0x01
    CallAt(c, R32(0x922B20u), 0x0013E22C);  // 0013E226 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013E22C mov ecx, [eax]
    W32(c.esp + 0x84u, c.ecx);  // 0013E22E mov [esp+0x84], ecx
    c.edx = R32(c.eax + 0x4u);  // 0013E235 mov edx, [eax+0x04]
    W32(c.esp + 0x88u, c.edx);  // 0013E238 mov [esp+0x88], edx
    c.eax = R32(c.eax + 0x8u);  // 0013E23F mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0013E242 push 0x00
    c.ecx = c.esp + 0x88u;  // 0013E244 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0013E24B push ecx
    c.edx = c.esp + 0x44u;  // 0013E24C lea edx, [esp+0x44]
    Push(c, c.edx);  // 0013E250 push edx
    W32(c.esp + 0x98u, c.eax);  // 0013E251 mov [esp+0x98], eax
    CallAt(c, R32(0x9222F0u), 0x0013E25E);  // 0013E258 call [0x009222F0]
    W32(c.esp + 0x40u, c.eax);  // 0013E25E mov [esp+0x40], eax
    c.eax = c.esi - 0x1u;  // 0013E262 lea eax, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 0013E265 add esp, 0x14
    if (c.eax < c.ebx) {  // 0013E26A jnb 0x0013E270
        c.edi = c.edi + c.ebp;  // 0013E26C add edi, ebp
        goto loc_0013E289;  // 0013E26E jmp 0x0013E289
    }
    c.eax = c.esi + 0x3u;  // 0013E270 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0013E273 push eax
    Push(c, c.esi);  // 0013E274 push esi
    c.ecx = c.esp + 0x18u;  // 0013E275 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0013E27E);  // 0013E279 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0013E27E mov ecx, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 0013E282 mov ebx, [esp+0x18]
    c.edi = c.ecx + c.ebp * 1;  // 0013E286 lea edi, [ecx+ebp*1]
loc_0013E289:
    c.edx = R32(c.esp + 0x2Cu);  // 0013E289 mov edx, [esp+0x2C]
    c.eax = c.edi;  // 0013E28D mov eax, edi
    c.ecx = c.esp + 0x34u;  // 0013E28F lea ecx, [esp+0x34]
    W32(c.eax, c.edx);  // 0013E293 mov [eax], edx
    W8(c.esp + 0xCCu, uint8_t(0x0u));  // 0013E295 mov byte ptr [esp+0xCC], 0x00
    CallAt(c, 0x0011D640, 0x0013E2A2);  // 0013E29D call 0x0011D640
    Push(c, 0x41200000u);  // 0013E2A2 push 0x41200000
    CallAt(c, R32(0x922230u), 0x0013E2AD);  // 0013E2A7 call [0x00922230]
    FstpF(c, c.esp + 0x30u);  // 0013E2AD fstp [esp+0x30]
    Push(c, 0x41F00000u);  // 0013E2B1 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x0013E2BC);  // 0013E2B6 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013E2BC fsub [0x0083EF10]
    c.eax = c.esi - 0x1u;  // 0013E2C2 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0013E2C5 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    FstpF(c, c.esp + 0x1Cu);  // 0013E2CA fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0013E2CE fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013E2D2 fsub [0x0083ECE8]
    FstpF(c, c.esp + 0x94u);  // 0013E2D8 fstp [esp+0x94]
    if (ua >= ub) {  // 0013E2DF jb 0x0013E2FA
        c.eax = c.esi + 0x3u;  // 0013E2E1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0013E2E4 push eax
        Push(c, c.esi);  // 0013E2E5 push esi
        c.ecx = c.esp + 0x18u;  // 0013E2E6 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013E2EF);  // 0013E2EA call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 0013E2EF mov ecx, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 0013E2F3 mov ebx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 0013E2F7 lea edi, [ecx+ebp*1]
    }
    c.edx = R32(c.edi);  // 0013E2FA mov edx, [edi]
    Push(c, c.edx);  // 0013E2FC push edx
    c.eax = c.esp + 0xB0u;  // 0013E2FD lea eax, [esp+0xB0]
    Push(c, c.eax);  // 0013E304 push eax
    CallAt(c, R32(0x922B20u), 0x0013E30B);  // 0013E305 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013E30B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0013E30D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0013E310 mov eax, [eax+0x08]
    W32(c.esp + 0x58u, c.eax);  // 0013E313 mov [esp+0x58], eax
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0013E317 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 0013E31D addss xmm0, [esp+0x24]
    W32(c.esp + 0x50u, c.ecx);  // 0013E323 mov [esp+0x50], ecx
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0013E327 movss xmm2, dword ptr [esp+0x50]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x9Cu));  // 0013E32D addss xmm2, [esp+0x9C]
    c.eax = c.esi - 0x1u;  // 0013E336 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0013E339 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, c.edx);  // 0013E33E mov [esp+0x4C], edx
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0013E342 movss xmm1, dword ptr [esp+0x4C]
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 0013E348 movss [esp+0x54], xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0013E34E movss [esp+0x58], xmm1
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0013E354 movss [esp+0x5C], xmm0
    if (ua >= ub) {  // 0013E35A jb 0x0013E375
        c.ecx = c.esi + 0x3u;  // 0013E35C lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0013E35F push ecx
        Push(c, c.esi);  // 0013E360 push esi
        c.ecx = c.esp + 0x18u;  // 0013E361 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013E36A);  // 0013E365 call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 0013E36A mov edx, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 0013E36E mov ebx, [esp+0x18]
        c.edi = c.edx + c.ebp * 1;  // 0013E372 lea edi, [edx+ebp*1]
    }
    c.ecx = R32(c.esp + 0x54u);  // 0013E375 mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 0013E379 mov edx, [esp+0x58]
    c.esp = c.esp - 0xCu;  // 0013E37D sub esp, 0x0C
    c.eax = c.esp;  // 0013E380 mov eax, esp
    W32(c.eax, c.ecx);  // 0013E382 mov [eax], ecx
    c.ecx = R32(c.esp + 0x68u);  // 0013E384 mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.edx);  // 0013E388 mov [eax+0x04], edx
    c.edx = R32(c.edi);  // 0013E38B mov edx, [edi]
    Push(c, c.edx);  // 0013E38D push edx
    W32(c.eax + 0x8u, c.ecx);  // 0013E38E mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0013E397);  // 0013E391 call [0x00922B24]
    Push(c, 0x64u);  // 0013E397 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0013E39F);  // 0013E399 call [0x0092222C]
    c.esp = c.esp + 0x14u;  // 0013E39F add esp, 0x14
    if (int32_t(c.eax) > int32_t(0x32u)) {  // 0013E3A5 jle 0x0013E3EF
        Push(c, 0x8248ACu);  // 0013E3A7 push 0x8248AC
        c.ecx = c.esp + 0x3Cu;  // 0013E3AC lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0013E3B5);  // 0013E3B0 call 0x0011EB50
        c.eax = c.esi - 0x1u;  // 0013E3B5 lea eax, [esi-0x01]
        ua = c.eax; ub = c.ebx;
        W8(c.esp + 0xCCu, uint8_t(0x2u));  // 0013E3BA mov byte ptr [esp+0xCC], 0x02
        if (ua >= ub) {  // 0013E3C2 jb 0x0013E3D9
            c.eax = c.esi + 0x3u;  // 0013E3C4 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0013E3C7 push eax
            Push(c, c.esi);  // 0013E3C8 push esi
            c.ecx = c.esp + 0x18u;  // 0013E3C9 lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x0013E3D2);  // 0013E3CD call 0x00015A90
            c.ecx = R32(c.esp + 0x10u);  // 0013E3D2 mov ecx, [esp+0x10]
            c.edi = c.ecx + c.ebp * 1;  // 0013E3D6 lea edi, [ecx+ebp*1]
        }
        c.eax = R32(c.edi);  // 0013E3D9 mov eax, [edi]
        Push(c, 0x0u);  // 0013E3DB push 0x00
        c.edx = c.esp + 0x3Cu;  // 0013E3DD lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0013E3E1 push edx
        Push(c, c.eax);  // 0013E3E2 push eax
        CallAt(c, R32(0x922548u), 0x0013E3E9);  // 0013E3E3 call [0x00922548]
        c.ecx = c.esp + 0x44u;  // 0013E3E9 lea ecx, [esp+0x44]
        goto loc_0013E435;  // 0013E3ED jmp 0x0013E435
    }
    Push(c, 0x824894u);  // 0013E3EF push 0x824894
    c.ecx = c.esp + 0x34u;  // 0013E3F4 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x0013E3FD);  // 0013E3F8 call 0x0011EB50
    c.eax = c.esi - 0x1u;  // 0013E3FD lea eax, [esi-0x01]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0xCCu, uint8_t(0x3u));  // 0013E402 mov byte ptr [esp+0xCC], 0x03
    if (ua >= ub) {  // 0013E40A jb 0x0013E421
        c.eax = c.esi + 0x3u;  // 0013E40C lea eax, [esi+0x03]
        Push(c, c.eax);  // 0013E40F push eax
        Push(c, c.esi);  // 0013E410 push esi
        c.ecx = c.esp + 0x18u;  // 0013E411 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013E41A);  // 0013E415 call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 0013E41A mov ecx, [esp+0x10]
        c.edi = c.ecx + c.ebp * 1;  // 0013E41E lea edi, [ecx+ebp*1]
    }
    c.eax = R32(c.edi);  // 0013E421 mov eax, [edi]
    Push(c, 0x0u);  // 0013E423 push 0x00
    c.edx = c.esp + 0x34u;  // 0013E425 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0013E429 push edx
    Push(c, c.eax);  // 0013E42A push eax
    CallAt(c, R32(0x922548u), 0x0013E431);  // 0013E42B call [0x00922548]
    c.ecx = c.esp + 0x3Cu;  // 0013E431 lea ecx, [esp+0x3C]
loc_0013E435:
    c.esp = c.esp + 0xCu;  // 0013E435 add esp, 0x0C
    W8(c.esp + 0xCCu, uint8_t(0x0u));  // 0013E438 mov byte ptr [esp+0xCC], 0x00
    CallAt(c, 0x0011D640, 0x0013E445);  // 0013E440 call 0x0011D640
    Push(c, 0x64u);  // 0013E445 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0013E44D);  // 0013E447 call [0x0092222C]
    Push(c, 0x64u);  // 0013E44D push 0x64
    c.ebx = c.eax;  // 0013E44F mov ebx, eax
    CallAt(c, R32(0x92222Cu), 0x0013E457);  // 0013E451 call [0x0092222C]
    LoadSS(c, 0, R32(c.esp + 0xE4u));  // 0013E457 movss xmm0, dword ptr [esp+0xE4]
    LoadSS(c, 3, R32(c.esp + 0xE8u));  // 0013E460 movss xmm3, dword ptr [esp+0xE8]
    c.ecx = 0x32u;  // 0013E469 mov ecx, 0x32
    c.ecx = c.ecx - c.eax;  // 0013E46E sub ecx, eax
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0013E470 cvtsi2ss xmm1, ecx
    c.edx = 0x32u;  // 0013E474 mov edx, 0x32
    c.edx = c.edx - c.ebx;  // 0013E479 sub edx, ebx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0013E47B addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0xE0u));  // 0013E47F movss xmm1, dword ptr [esp+0xE0]
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 0013E488 cvtsi2ss xmm2, edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0013E48C addss xmm1, xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0013E490 movss [esp+0x68], xmm1
    c.eax = R32(c.esp + 0x68u);  // 0013E496 mov eax, [esp+0x68]
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0013E49A movss [esp+0x6C], xmm0
    c.ecx = R32(c.esp + 0x6Cu);  // 0013E4A0 mov ecx, [esp+0x6C]
    W32(c.esp + 0xE0u, c.eax);  // 0013E4A4 mov [esp+0xE0], eax
    c.eax = R32(c.esp + 0xDCu);  // 0013E4AB mov eax, [esp+0xDC]
    W32(c.esp + 0xE4u, c.ecx);  // 0013E4B2 mov [esp+0xE4], ecx
    W32(c.esp + 0x70u, c.xmm[3].u[0]);  // 0013E4B9 movss [esp+0x70], xmm3
    c.edx = R32(c.esp + 0x70u);  // 0013E4BF mov edx, [esp+0x70]
    Push(c, c.eax);  // 0013E4C3 push eax
    c.ecx = c.esp + 0xC4u;  // 0013E4C4 lea ecx, [esp+0xC4]
    Push(c, c.ecx);  // 0013E4CB push ecx
    W32(c.esp + 0xF0u, c.edx);  // 0013E4CC mov [esp+0xF0], edx
    CallAt(c, R32(0x922B20u), 0x0013E4D9);  // 0013E4D3 call [0x00922B20]
    c.edx = R32(c.eax);  // 0013E4D9 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0013E4DB mov ecx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 0013E4DE mov [esp+0x80], edx
    c.edx = R32(c.eax + 0x8u);  // 0013E4E5 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 0013E4E8 movss xmm2, dword ptr [esp+0x80]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xE8u);  // 0013E4F1 subss xmm2, [esp+0xE8]
    W32(c.esp + 0x84u, c.ecx);  // 0013E4FA mov [esp+0x84], ecx
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 0013E501 movss xmm1, dword ptr [esp+0x84]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xECu);  // 0013E50A subss xmm1, [esp+0xEC]
    W32(c.esp + 0x88u, c.edx);  // 0013E513 mov [esp+0x88], edx
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0013E51A movss xmm0, dword ptr [esp+0x88]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xF0u);  // 0013E523 subss xmm0, [esp+0xF0]
    c.eax = c.esp + 0x98u;  // 0013E52C lea eax, [esp+0x98]
    Push(c, c.eax);  // 0013E533 push eax
    c.ecx = c.esp + 0x50u;  // 0013E534 lea ecx, [esp+0x50]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 0013E538 movss [esp+0xA4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0013E541 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0013E549 push ecx
    W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0013E54A movss [esp+0xA0], xmm2
    W32(c.esp + 0xA4u, c.xmm[1].u[0]);  // 0013E553 movss [esp+0xA4], xmm1
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0013E55C movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0013E562 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0013E568 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922280u), 0x0013E574);  // 0013E56E call [0x00922280]
    c.edx = R32(c.esp + 0x54u);  // 0013E574 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 0013E578 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 0013E57C mov ecx, [esp+0x5C]
    Push(c, 0x96u);  // 0013E580 push 0x96
    W32(c.esp + 0x3Cu, c.edx);  // 0013E585 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0013E589 mov [esp+0x40], eax
    W32(c.esp + 0x44u, c.ecx);  // 0013E58D mov [esp+0x44], ecx
    CallAt(c, R32(0x92222Cu), 0x0013E597);  // 0013E591 call [0x0092222C]
    c.eax = c.eax + 0x12Cu;  // 0013E597 add eax, 0x12C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013E59C cvtsi2ss xmm0, eax
    c.xmm[1] = c.xmm[0];  // 0013E5A0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x3Cu));  // 0013E5A3 mulss xmm1, [esp+0x3C]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0013E5A9 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0013E5AF movss xmm1, dword ptr [esp+0x40]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0013E5B5 mulss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0013E5B9 mulss xmm0, [esp+0x44]
    Push(c, 0x43480000u);  // 0013E5BF push 0x43480000
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0013E5C4 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0013E5CA movss [esp+0x48], xmm0
    CallAt(c, R32(0x922230u), 0x0013E5D6);  // 0013E5D0 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013E5D6 fadd [0x0083EB68]
    c.esp = c.esp + 0x20u;  // 0013E5DC add esp, 0x20
    FstpF(c, c.esp + 0x28u);  // 0013E5DF fstp [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0013E5E3 movss xmm1, dword ptr [esp+0x20]
    c.xmm[0] = X86Xmm{};  // 0013E5E9 xorps xmm0, xmm0
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0013E5EF jbe 0x0013E5F8
        c.eax = 0x1u;  // 0013E5F1 mov eax, 0x01
        goto loc_0013E5FA;  // 0013E5F6 jmp 0x0013E5FA
    }
    c.eax = 0u;  // 0013E5F8 xor eax, eax
loc_0013E5FA:
    c.ecx = R32(c.esp + 0x18u);  // 0013E5FA mov ecx, [esp+0x18]
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0013E5FE cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013E605 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esi - 0x1u;  // 0013E609 lea eax, [esi-0x01]
    if (EvenParity(ua & ub)) {  // 0013E60C jnp 0x0013E63C
        if (c.eax >= c.ecx) {  // 0013E610 jb 0x0013E627
            c.edx = c.esi + 0x3u;  // 0013E612 lea edx, [esi+0x03]
            Push(c, c.edx);  // 0013E615 push edx
            Push(c, c.esi);  // 0013E616 push esi
            c.ecx = c.esp + 0x18u;  // 0013E617 lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x0013E620);  // 0013E61B call 0x00015A90
            c.eax = R32(c.esp + 0x10u);  // 0013E620 mov eax, [esp+0x10]
            c.edi = c.eax + c.ebp * 1;  // 0013E624 lea edi, [eax+ebp*1]
        }
        Push(c, 0x451C4000u);  // 0013E627 push 0x451C4000
        CallAt(c, R32(0x922230u), 0x0013E632);  // 0013E62C call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EDB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013E632 fadd [0x0083EDB0]
        { ST(c, 0) = -ST(c, 0); }  // 0013E638 fchs
        goto loc_0013E666;  // 0013E63A jmp 0x0013E666
    }
    if (c.eax >= c.ecx) {  // 0013E63E jb 0x0013E655
        c.edx = c.esi + 0x3u;  // 0013E640 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0013E643 push edx
        Push(c, c.esi);  // 0013E644 push esi
        c.ecx = c.esp + 0x18u;  // 0013E645 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013E64E);  // 0013E649 call 0x00015A90
        c.eax = R32(c.esp + 0x10u);  // 0013E64E mov eax, [esp+0x10]
        c.edi = c.eax + c.ebp * 1;  // 0013E652 lea edi, [eax+ebp*1]
    }
    Push(c, 0x451C4000u);  // 0013E655 push 0x451C4000
    CallAt(c, R32(0x922230u), 0x0013E660);  // 0013E65A call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013E660 fadd [0x0083EDB0]
loc_0013E666:
    c.eax = R32(c.edi);  // 0013E666 mov eax, [edi]
    FstpF(c, c.esp + 0x20u);  // 0013E668 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 0013E66C mov ecx, [esp+0x20]
    Push(c, 0x0u);  // 0013E670 push 0x00
    Push(c, 0x0u);  // 0013E672 push 0x00
    Push(c, 0x40A00000u);  // 0013E674 push 0x40A00000
    Push(c, c.ecx);  // 0013E679 push ecx
    Push(c, c.eax);  // 0013E67A push eax
    CallAt(c, R32(0x9227B4u), 0x0013E681);  // 0013E67B call [0x009227B4]
    c.ecx = R32(c.esp + 0x30u);  // 0013E681 mov ecx, [esp+0x30]
    c.eax = c.esi - 0x1u;  // 0013E685 lea eax, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 0013E688 add esp, 0x18
    if (c.eax >= c.ecx) {  // 0013E68D jb 0x0013E6A4
        c.edx = c.esi + 0x3u;  // 0013E68F lea edx, [esi+0x03]
        Push(c, c.edx);  // 0013E692 push edx
        Push(c, c.esi);  // 0013E693 push esi
        c.ecx = c.esp + 0x18u;  // 0013E694 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013E69D);  // 0013E698 call 0x00015A90
        c.eax = R32(c.esp + 0x10u);  // 0013E69D mov eax, [esp+0x10]
        c.edi = c.eax + c.ebp * 1;  // 0013E6A1 lea edi, [eax+ebp*1]
    }
    c.eax = R32(c.edi);  // 0013E6A4 mov eax, [edi]
    Push(c, 0x41400000u);  // 0013E6A6 push 0x41400000
    c.ecx = c.esp + 0x24u;  // 0013E6AB lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0013E6AF push ecx
    Push(c, c.eax);  // 0013E6B0 push eax
    CallAt(c, R32(0x9227A4u), 0x0013E6B7);  // 0013E6B1 call [0x009227A4]
    c.edi = R32(c.esp + 0x78u);  // 0013E6B7 mov edi, [esp+0x78]
    c.ebx = R32(c.esp + 0x24u);  // 0013E6BB mov ebx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 0013E6BF add esp, 0x0C
    c.esi = c.esi + 1u;  // 0013E6C2 inc esi
    c.eax = 0u;  // 0013E6C3 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 0013E6C5 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 0013E6C8 lea edx, [esi-0x01]
    ua = c.edx; ub = c.edi;
    c.edi = R32(c.esp + 0x10u);  // 0013E6CD mov edi, [esp+0x10]
    SetLow8(c.eax, (int32_t(ua) < int32_t(ub)) ? 1u : 0u);  // 0013E6D1 setl al
    if (c.eax != 0) goto loc_0013E200;  // 0013E6D6 jnz 0x0013E200
loc_0013E6DC:
    Push(c, 0x40C00000u);  // 0013E6DC push 0x40C00000
    CallAt(c, 0x0011E4F0, 0x0013E6E6);  // 0013E6E1 call 0x0011E4F0
    c.eax = 0u;  // 0013E6E6 xor eax, eax
    c.esp = c.esp + 0x4u;  // 0013E6E8 add esp, 0x04
    c.esi = 0u;  // 0013E6EB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0013E6EF setnle al
    if (c.eax == 0) goto loc_0013E735;  // 0013E6F4 jz 0x0013E735
loc_0013E6F6:
    if (c.esi < c.ebx) {  // 0013E6F8 jnb 0x0013E6FF
        c.eax = c.edi + c.esi * 4;  // 0013E6FA lea eax, [edi+esi*4]
        goto loc_0013E71D;  // 0013E6FD jmp 0x0013E71D
    }
    c.eax = c.esi + 0x1u;  // 0013E6FF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0013E702 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0013E705 push ecx
    Push(c, c.eax);  // 0013E706 push eax
    c.ecx = c.esp + 0x18u;  // 0013E707 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0013E710);  // 0013E70B call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0013E710 mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 0013E714 mov ebx, [esp+0x18]
    c.eax = c.edx + c.esi * 4;  // 0013E718 lea eax, [edx+esi*4]
    c.edi = c.edx;  // 0013E71B mov edi, edx
loc_0013E71D:
    c.eax = R32(c.eax);  // 0013E71D mov eax, [eax]
    Push(c, c.eax);  // 0013E71F push eax
    CallAt(c, R32(0x922540u), 0x0013E726);  // 0013E720 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0013E726 add esp, 0x04
    c.esi = c.esi + 1u;  // 0013E729 inc esi
    c.eax = 0u;  // 0013E72A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0013E72E setl al
    if (c.eax != 0) goto loc_0013E6F6;  // 0013E733 jnz 0x0013E6F6
loc_0013E735:
    ua = c.edi;
    W32(c.esp + 0xCCu, 0xFFFFFFFFu);  // 0013E737 mov dword ptr [esp+0xCC], 0xFFFFFFFF
    if (ua != 0) {  // 0013E742 jz 0x0013E74D
        Push(c, c.edi);  // 0013E744 push edi
        CallAt(c, 0x002F5E10, 0x0013E74A);  // 0013E745 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013E74A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xC4u);  // 0013E74D mov ecx, [esp+0xC4]
    c.edi = Pop(c);  // 0013E754 pop edi
    c.esi = Pop(c);  // 0013E755 pop esi
    c.ebp = Pop(c);  // 0013E756 pop ebp
    W32(c.fs_base, c.ecx);  // 0013E757 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013E75E pop ebx
    c.esp = c.esp + 0xC0u;  // 0013E75F add esp, 0xC0
    return Ret(c);  // 0013E765 ret
}

// BroScr_SpawnWoodGibsSmall (0013F990): (an entity, a direction, the counts) small wood pieces thrown from an entity: a script_model for each (wood_gib_a_small to c) with a random turn, thrown along the direction with a random speed, faded and, three seconds later, deleted, and then the entity
void BroScr_SpawnWoodGibsSmall(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0013F990 push 0xFFFFFFFF
    Push(c, 0x36C487u);  // 0013F992 push 0x36C487
    c.eax = R32(c.fs_base);  // 0013F997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013F99D push eax
    W32(c.fs_base, c.esp);  // 0013F99E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xBCu;  // 0013F9A5 sub esp, 0xBC
    Push(c, c.ebx);  // 0013F9AB push ebx
    Push(c, c.ebp);  // 0013F9AC push ebp
    Push(c, c.esi);  // 0013F9AD push esi
    Push(c, c.edi);  // 0013F9AE push edi
    c.esi = 0u;  // 0013F9AF xor esi, esi
    c.edi = 0u;  // 0013F9B1 xor edi, edi
    c.ebx = 0u;  // 0013F9B3 xor ebx, ebx
    W32(c.esp + 0x10u, c.edi);  // 0013F9B5 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.esi);  // 0013F9B9 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.ebx);  // 0013F9BD mov [esp+0x18], ebx
    Push(c, 0x3u);  // 0013F9C1 push 0x03
    Push(c, 0x1u);  // 0013F9C3 push 0x01
    W32(c.esp + 0xDCu, c.esi);  // 0013F9C5 mov [esp+0xDC], esi
    CallAt(c, R32(0x922234u), 0x0013F9D2);  // 0013F9CC call [0x00922234]
    LoadSS(c, 0, R32(0x922EB8u));  // 0013F9D2 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = c.eax;  // 0013F9DA mov ebp, eax
    c.eax = 0u;  // 0013F9DC xor eax, eax
    c.esp = c.esp + 0x8u;  // 0013F9DE add esp, 0x08
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.esi)) ? 1u : 0u);  // 0013F9E3 setnle al
    W32(c.esp + 0x80u, c.ebp);  // 0013F9E6 mov [esp+0x80], ebp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0013F9ED movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0013F9F3 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0013F9F9 movss [esp+0x2C], xmm0
    if (c.eax == c.esi) goto loc_0013FFC8;  // 0013FA01 jz 0x0013FFC8
    W32(c.esp + 0x1Cu, c.esi);  // 0013FA07 mov [esp+0x1C], esi
    c.edi = 0x1u;  // 0013FA0B mov edi, 0x01
loc_0013FA10:
    c.eax = R32(0x922EE0u);  // 0013FA10 mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x314u);  // 0013FA15 mov eax, [eax+0x314]
    c.edx = R32(0x8CD190u);  // 0013FA1B mov edx, [0x008CD190]
    c.ecx = 0u;  // 0013FA21 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edx)) ? 1u : 0u);  // 0013FA25 setnle cl
    c.eax = c.ecx;  // 0013FA28 mov eax, ecx
    if (c.eax != 0) goto loc_0013FFA8;  // 0013FA2C jnz 0x0013FFA8
    Push(c, 0x83AB98u);  // 0013FA32 push 0x83AB98
    c.ecx = c.esp + 0x38u;  // 0013FA37 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x0013FA40);  // 0013FA3B call 0x0011EB50
    c.ebp = R32(c.esp + 0xDCu);  // 0013FA40 mov ebp, [esp+0xDC]
    c.edx = c.esp + 0xA8u;  // 0013FA47 lea edx, [esp+0xA8]
    Push(c, c.ebp);  // 0013FA4E push ebp
    Push(c, c.edx);  // 0013FA4F push edx
    W8(c.esp + 0xDCu, uint8_t(0x1u));  // 0013FA50 mov byte ptr [esp+0xDC], 0x01
    CallAt(c, R32(0x922B20u), 0x0013FA5E);  // 0013FA58 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013FA5E mov ecx, [eax]
    W32(c.esp + 0x8Cu, c.ecx);  // 0013FA60 mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0013FA67 mov edx, [eax+0x04]
    W32(c.esp + 0x90u, c.edx);  // 0013FA6A mov [esp+0x90], edx
    c.eax = R32(c.eax + 0x8u);  // 0013FA71 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0013FA74 push ebp
    W32(c.esp + 0x98u, c.eax);  // 0013FA75 mov [esp+0x98], eax
    CallAt(c, R32(0x922498u), 0x0013FA82);  // 0013FA7C call [0x00922498]
    Push(c, c.eax);  // 0013FA82 push eax
    c.ecx = c.esp + 0x94u;  // 0013FA83 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0013FA8A push ecx
    c.edx = c.esp + 0x48u;  // 0013FA8B lea edx, [esp+0x48]
    Push(c, c.edx);  // 0013FA8F push edx
    CallAt(c, R32(0x9222F0u), 0x0013FA96);  // 0013FA90 call [0x009222F0]
    c.ebp = c.eax;  // 0013FA96 mov ebp, eax
    c.eax = c.edi - 0x1u;  // 0013FA98 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 0013FA9B add esp, 0x18
    if (c.eax < c.ebx) {  // 0013FAA0 jnb 0x0013FAAA
        c.eax = R32(c.esp + 0x10u);  // 0013FAA2 mov eax, [esp+0x10]
        c.esi = c.esi + c.eax;  // 0013FAA6 add esi, eax
        goto loc_0013FAC2;  // 0013FAA8 jmp 0x0013FAC2
    }
    c.ecx = c.edi + 0x3u;  // 0013FAAA lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0013FAAD push ecx
    Push(c, c.edi);  // 0013FAAE push edi
    c.ecx = c.esp + 0x18u;  // 0013FAAF lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0013FAB8);  // 0013FAB3 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0013FAB8 mov edx, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 0013FABC mov ebx, [esp+0x18]
    c.esi = c.esi + c.edx;  // 0013FAC0 add esi, edx
loc_0013FAC2:
    c.eax = c.esi;  // 0013FAC2 mov eax, esi
    c.ecx = c.esp + 0x34u;  // 0013FAC4 lea ecx, [esp+0x34]
    W32(c.eax, c.ebp);  // 0013FAC8 mov [eax], ebp
    W8(c.esp + 0xD4u, uint8_t(0x0u));  // 0013FACA mov byte ptr [esp+0xD4], 0x00
    CallAt(c, 0x0011D640, 0x0013FAD7);  // 0013FAD2 call 0x0011D640
    c.eax = R32(0x922EE0u);  // 0013FAD7 mov eax, [0x00922EE0]
    c.edx = R32(c.eax + 0x314u);  // 0013FADC mov edx, [eax+0x314]
    c.edx = c.edx + 1u;  // 0013FAE2 inc edx
    Push(c, 0x41200000u);  // 0013FAE3 push 0x41200000
    W32(c.eax + 0x314u, c.edx);  // 0013FAE8 mov [eax+0x314], edx
    CallAt(c, R32(0x922230u), 0x0013FAF4);  // 0013FAEE call [0x00922230]
    FstpF(c, c.esp + 0x68u);  // 0013FAF4 fstp [esp+0x68]
    Push(c, 0x41F00000u);  // 0013FAF8 push 0x41F00000
    CallAt(c, R32(0x922230u), 0x0013FB03);  // 0013FAFD call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EF10u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013FB03 fsub [0x0083EF10]
    c.eax = c.edi - 0x1u;  // 0013FB09 lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 0013FB0C add esp, 0x08
    ua = c.eax; ub = c.ebx;
    FstpF(c, c.esp + 0x20u);  // 0013FB11 fstp [esp+0x20]
    x87_push(c, double(F(c.esp + 0x64u)));  // 0013FB15 fld [esp+0x64]
    { uint32_t ea = (uint32_t)(0x83ECE8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013FB19 fsub [0x0083ECE8]
    FstpF(c, c.esp + 0x9Cu);  // 0013FB1F fstp [esp+0x9C]
    if (ua < ub) {  // 0013FB26 jnb 0x0013FB2E
        c.ebp = R32(c.esp + 0x1Cu);  // 0013FB28 mov ebp, [esp+0x1C]
        goto loc_0013FB4B;  // 0013FB2C jmp 0x0013FB4B
    }
    c.eax = c.edi + 0x3u;  // 0013FB2E lea eax, [edi+0x03]
    Push(c, c.eax);  // 0013FB31 push eax
    Push(c, c.edi);  // 0013FB32 push edi
    c.ecx = c.esp + 0x18u;  // 0013FB33 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0013FB3C);  // 0013FB37 call 0x00015A90
    c.ebp = R32(c.esp + 0x1Cu);  // 0013FB3C mov ebp, [esp+0x1C]
    c.ecx = R32(c.esp + 0x10u);  // 0013FB40 mov ecx, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 0013FB44 mov ebx, [esp+0x18]
    c.esi = c.ecx + c.ebp * 1;  // 0013FB48 lea esi, [ecx+ebp*1]
loc_0013FB4B:
    c.eax = c.esi;  // 0013FB4B mov eax, esi
    c.edx = R32(c.eax);  // 0013FB4D mov edx, [eax]
    Push(c, c.edx);  // 0013FB4F push edx
    c.eax = c.esp + 0xB8u;  // 0013FB50 lea eax, [esp+0xB8]
    Push(c, c.eax);  // 0013FB57 push eax
    CallAt(c, R32(0x922B20u), 0x0013FB5E);  // 0013FB58 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013FB5E mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0013FB60 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0013FB63 mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.eax);  // 0013FB66 mov [esp+0x84], eax
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0013FB6D movss xmm0, dword ptr [esp+0x84]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0013FB76 addss xmm0, [esp+0x28]
    W32(c.esp + 0x7Cu, c.ecx);  // 0013FB7C mov [esp+0x7C], ecx
    LoadSS(c, 2, R32(c.esp + 0x7Cu));  // 0013FB80 movss xmm2, dword ptr [esp+0x7C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0xA4u));  // 0013FB86 addss xmm2, [esp+0xA4]
    c.eax = c.edi - 0x1u;  // 0013FB8F lea eax, [edi-0x01]
    c.esp = c.esp + 0x8u;  // 0013FB92 add esp, 0x08
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x78u, c.edx);  // 0013FB97 mov [esp+0x78], edx
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0013FB9B movss xmm1, dword ptr [esp+0x78]
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 0013FBA1 movss [esp+0x58], xmm2
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0013FBA7 movss [esp+0x5C], xmm1
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0013FBAD movss [esp+0x60], xmm0
    if (ua >= ub) {  // 0013FBB3 jb 0x0013FBCE
        c.ecx = c.edi + 0x3u;  // 0013FBB5 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0013FBB8 push ecx
        Push(c, c.edi);  // 0013FBB9 push edi
        c.ecx = c.esp + 0x18u;  // 0013FBBA lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013FBC3);  // 0013FBBE call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 0013FBC3 mov edx, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 0013FBC7 mov ebx, [esp+0x18]
        c.esi = c.edx + c.ebp * 1;  // 0013FBCB lea esi, [edx+ebp*1]
    }
    c.edx = R32(c.esp + 0x58u);  // 0013FBCE mov edx, [esp+0x58]
    c.esp = c.esp - 0xCu;  // 0013FBD2 sub esp, 0x0C
    c.ecx = c.esp;  // 0013FBD5 mov ecx, esp
    W32(c.ecx, c.edx);  // 0013FBD7 mov [ecx], edx
    c.edx = R32(c.esp + 0x68u);  // 0013FBD9 mov edx, [esp+0x68]
    c.eax = c.esi;  // 0013FBDD mov eax, esi
    c.eax = R32(c.eax);  // 0013FBDF mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 0013FBE1 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x6Cu);  // 0013FBE4 mov edx, [esp+0x6C]
    Push(c, c.eax);  // 0013FBE8 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0013FBE9 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0013FBF2);  // 0013FBEC call [0x00922B24]
    Push(c, 0x64u);  // 0013FBF2 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0013FBFA);  // 0013FBF4 call [0x0092222C]
    c.ecx = 0u;  // 0013FBFA xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 0013FBFC add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x42u)) ? 1u : 0u);  // 0013FC02 setnle cl
    if (c.ecx != 0) {  // 0013FC07 jz 0x0013FC5A
        Push(c, 0x824934u);  // 0013FC09 push 0x824934
        c.ecx = c.esp + 0x3Cu;  // 0013FC0E lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0013FC17);  // 0013FC12 call 0x0011EB50
        c.eax = c.edi - 0x1u;  // 0013FC17 lea eax, [edi-0x01]
        ua = c.eax; ub = c.ebx;
        W8(c.esp + 0xD4u, uint8_t(0x2u));  // 0013FC1C mov byte ptr [esp+0xD4], 0x02
        if (ua >= ub) {  // 0013FC24 jb 0x0013FC3F
            c.ecx = c.edi + 0x3u;  // 0013FC26 lea ecx, [edi+0x03]
            Push(c, c.ecx);  // 0013FC29 push ecx
            Push(c, c.edi);  // 0013FC2A push edi
            c.ecx = c.esp + 0x18u;  // 0013FC2B lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x0013FC34);  // 0013FC2F call 0x00015A90
            c.edx = R32(c.esp + 0x10u);  // 0013FC34 mov edx, [esp+0x10]
            c.ebx = R32(c.esp + 0x18u);  // 0013FC38 mov ebx, [esp+0x18]
            c.esi = c.edx + c.ebp * 1;  // 0013FC3C lea esi, [edx+ebp*1]
        }
        Push(c, 0x0u);  // 0013FC3F push 0x00
        c.ecx = c.esp + 0x3Cu;  // 0013FC41 lea ecx, [esp+0x3C]
        c.eax = c.esi;  // 0013FC45 mov eax, esi
        c.eax = R32(c.eax);  // 0013FC47 mov eax, [eax]
        Push(c, c.ecx);  // 0013FC49 push ecx
        Push(c, c.eax);  // 0013FC4A push eax
        CallAt(c, R32(0x922548u), 0x0013FC51);  // 0013FC4B call [0x00922548]
        c.ecx = c.esp + 0x44u;  // 0013FC51 lea ecx, [esp+0x44]
        goto loc_0013FD02;  // 0013FC55 jmp 0x0013FD02
    }
    c.edx = 0u;  // 0013FC5A xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x21u)) ? 1u : 0u);  // 0013FC5F setnle dl
    c.eax = c.edx;  // 0013FC62 mov eax, edx
    if (c.eax != 0) {  // 0013FC66 jz 0x0013FCB6
        Push(c, 0x824920u);  // 0013FC68 push 0x824920
        c.ecx = c.esp + 0x34u;  // 0013FC6D lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0013FC76);  // 0013FC71 call 0x0011EB50
        c.eax = c.edi - 0x1u;  // 0013FC76 lea eax, [edi-0x01]
        ua = c.eax; ub = c.ebx;
        W8(c.esp + 0xD4u, uint8_t(0x3u));  // 0013FC7B mov byte ptr [esp+0xD4], 0x03
        if (ua >= ub) {  // 0013FC83 jb 0x0013FC9E
            c.eax = c.edi + 0x3u;  // 0013FC85 lea eax, [edi+0x03]
            Push(c, c.eax);  // 0013FC88 push eax
            Push(c, c.edi);  // 0013FC89 push edi
            c.ecx = c.esp + 0x18u;  // 0013FC8A lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x0013FC93);  // 0013FC8E call 0x00015A90
            c.ecx = R32(c.esp + 0x10u);  // 0013FC93 mov ecx, [esp+0x10]
            c.ebx = R32(c.esp + 0x18u);  // 0013FC97 mov ebx, [esp+0x18]
            c.esi = c.ecx + c.ebp * 1;  // 0013FC9B lea esi, [ecx+ebp*1]
        }
        Push(c, 0x0u);  // 0013FC9E push 0x00
        c.edx = c.esp + 0x34u;  // 0013FCA0 lea edx, [esp+0x34]
        c.eax = c.esi;  // 0013FCA4 mov eax, esi
        c.eax = R32(c.eax);  // 0013FCA6 mov eax, [eax]
        Push(c, c.edx);  // 0013FCA8 push edx
        Push(c, c.eax);  // 0013FCA9 push eax
        CallAt(c, R32(0x922548u), 0x0013FCB0);  // 0013FCAA call [0x00922548]
        c.ecx = c.esp + 0x3Cu;  // 0013FCB0 lea ecx, [esp+0x3C]
        goto loc_0013FD02;  // 0013FCB4 jmp 0x0013FD02
    }
    Push(c, 0x82490Cu);  // 0013FCB6 push 0x82490C
    c.ecx = c.esp + 0x40u;  // 0013FCBB lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0013FCC4);  // 0013FCBF call 0x0011EB50
    c.eax = c.edi - 0x1u;  // 0013FCC4 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0xD4u, uint8_t(0x4u));  // 0013FCC9 mov byte ptr [esp+0xD4], 0x04
    if (ua >= ub) {  // 0013FCD1 jb 0x0013FCEC
        c.eax = c.edi + 0x3u;  // 0013FCD3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0013FCD6 push eax
        Push(c, c.edi);  // 0013FCD7 push edi
        c.ecx = c.esp + 0x18u;  // 0013FCD8 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013FCE1);  // 0013FCDC call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 0013FCE1 mov ecx, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 0013FCE5 mov ebx, [esp+0x18]
        c.esi = c.ecx + c.ebp * 1;  // 0013FCE9 lea esi, [ecx+ebp*1]
    }
    Push(c, 0x0u);  // 0013FCEC push 0x00
    c.edx = c.esp + 0x40u;  // 0013FCEE lea edx, [esp+0x40]
    c.eax = c.esi;  // 0013FCF2 mov eax, esi
    c.eax = R32(c.eax);  // 0013FCF4 mov eax, [eax]
    Push(c, c.edx);  // 0013FCF6 push edx
    Push(c, c.eax);  // 0013FCF7 push eax
    CallAt(c, R32(0x922548u), 0x0013FCFE);  // 0013FCF8 call [0x00922548]
    c.ecx = c.esp + 0x48u;  // 0013FCFE lea ecx, [esp+0x48]
loc_0013FD02:
    c.esp = c.esp + 0xCu;  // 0013FD02 add esp, 0x0C
    W8(c.esp + 0xD4u, uint8_t(0x0u));  // 0013FD05 mov byte ptr [esp+0xD4], 0x00
    CallAt(c, 0x0011D640, 0x0013FD12);  // 0013FD0D call 0x0011D640
    Push(c, 0x64u);  // 0013FD12 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0013FD1A);  // 0013FD14 call [0x0092222C]
    Push(c, 0x64u);  // 0013FD1A push 0x64
    c.ebp = c.eax;  // 0013FD1C mov ebp, eax
    CallAt(c, R32(0x92222Cu), 0x0013FD24);  // 0013FD1E call [0x0092222C]
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 0013FD24 movss xmm0, dword ptr [esp+0xEC]
    LoadSS(c, 3, R32(c.esp + 0xF0u));  // 0013FD2D movss xmm3, dword ptr [esp+0xF0]
    c.ecx = 0x32u;  // 0013FD36 mov ecx, 0x32
    c.ecx = c.ecx - c.eax;  // 0013FD3B sub ecx, eax
    c.xmm[1].f[0] = float(int32_t(c.ecx));  // 0013FD3D cvtsi2ss xmm1, ecx
    c.edx = 0x32u;  // 0013FD41 mov edx, 0x32
    c.edx = c.edx - c.ebp;  // 0013FD46 sub edx, ebp
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0013FD48 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0xE8u));  // 0013FD4C movss xmm1, dword ptr [esp+0xE8]
    c.xmm[2].f[0] = float(int32_t(c.edx));  // 0013FD55 cvtsi2ss xmm2, edx
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0013FD59 addss xmm1, xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0013FD5D movss [esp+0x70], xmm1
    c.eax = R32(c.esp + 0x70u);  // 0013FD63 mov eax, [esp+0x70]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0013FD67 movss [esp+0x74], xmm0
    c.ecx = R32(c.esp + 0x74u);  // 0013FD6D mov ecx, [esp+0x74]
    W32(c.esp + 0xE8u, c.eax);  // 0013FD71 mov [esp+0xE8], eax
    c.eax = R32(c.esp + 0xE4u);  // 0013FD78 mov eax, [esp+0xE4]
    W32(c.esp + 0xECu, c.ecx);  // 0013FD7F mov [esp+0xEC], ecx
    W32(c.esp + 0x78u, c.xmm[3].u[0]);  // 0013FD86 movss [esp+0x78], xmm3
    c.edx = R32(c.esp + 0x78u);  // 0013FD8C mov edx, [esp+0x78]
    Push(c, c.eax);  // 0013FD90 push eax
    c.ecx = c.esp + 0xCCu;  // 0013FD91 lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 0013FD98 push ecx
    W32(c.esp + 0xF8u, c.edx);  // 0013FD99 mov [esp+0xF8], edx
    CallAt(c, R32(0x922B20u), 0x0013FDA6);  // 0013FDA0 call [0x00922B20]
    c.edx = R32(c.eax);  // 0013FDA6 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0013FDA8 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0013FDAB mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x8u);  // 0013FDAF mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 0013FDB2 movss xmm2, dword ptr [esp+0x5C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0xF0u);  // 0013FDB8 subss xmm2, [esp+0xF0]
    W32(c.esp + 0x60u, c.ecx);  // 0013FDC1 mov [esp+0x60], ecx
    LoadSS(c, 1, R32(c.esp + 0x60u));  // 0013FDC5 movss xmm1, dword ptr [esp+0x60]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0xF4u);  // 0013FDCB subss xmm1, [esp+0xF4]
    W32(c.esp + 0x64u, c.edx);  // 0013FDD4 mov [esp+0x64], edx
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0013FDD8 movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xF8u);  // 0013FDDE subss xmm0, [esp+0xF8]
    c.eax = c.esp + 0xA0u;  // 0013FDE7 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 0013FDEE push eax
    c.ecx = c.esp + 0x54u;  // 0013FDEF lea ecx, [esp+0x54]
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0013FDF3 movss [esp+0xAC], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0013FDFC movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0013FE04 push ecx
    W32(c.esp + 0xA8u, c.xmm[2].u[0]);  // 0013FE05 movss [esp+0xA8], xmm2
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 0013FE0E movss [esp+0xAC], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0013FE17 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0013FE1D movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0013FE23 movss [esp+0x60], xmm0
    CallAt(c, R32(0x922280u), 0x0013FE2F);  // 0013FE29 call [0x00922280]
    c.edx = R32(c.esp + 0x58u);  // 0013FE2F mov edx, [esp+0x58]
    c.eax = R32(c.esp + 0x5Cu);  // 0013FE33 mov eax, [esp+0x5C]
    c.ecx = R32(c.esp + 0x60u);  // 0013FE37 mov ecx, [esp+0x60]
    Push(c, 0x96u);  // 0013FE3B push 0x96
    W32(c.esp + 0x40u, c.edx);  // 0013FE40 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0013FE44 mov [esp+0x44], eax
    W32(c.esp + 0x48u, c.ecx);  // 0013FE48 mov [esp+0x48], ecx
    CallAt(c, R32(0x92222Cu), 0x0013FE52);  // 0013FE4C call [0x0092222C]
    c.eax = c.eax + 0x12Cu;  // 0013FE52 add eax, 0x12C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013FE57 cvtsi2ss xmm0, eax
    c.xmm[1] = c.xmm[0];  // 0013FE5B movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x40u));  // 0013FE5E mulss xmm1, [esp+0x40]
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0013FE64 movss [esp+0x40], xmm1
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0013FE6A movss xmm1, dword ptr [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0013FE70 mulss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x48u));  // 0013FE74 mulss xmm0, [esp+0x48]
    Push(c, 0x43480000u);  // 0013FE7A push 0x43480000
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0013FE7F movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0013FE85 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922230u), 0x0013FE91);  // 0013FE8B call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB68u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013FE91 fadd [0x0083EB68]
    c.esp = c.esp + 0x20u;  // 0013FE97 add esp, 0x20
    FstpF(c, c.esp + 0x2Cu);  // 0013FE9A fstp [esp+0x2C]
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0013FE9E movss xmm1, dword ptr [esp+0x24]
    c.xmm[0] = X86Xmm{};  // 0013FEA4 xorps xmm0, xmm0
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0013FEAA jbe 0x0013FEB3
        c.eax = 0x1u;  // 0013FEAC mov eax, 0x01
        goto loc_0013FEB5;  // 0013FEB1 jmp 0x0013FEB5
    }
    c.eax = 0u;  // 0013FEB3 xor eax, eax
loc_0013FEB5:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0013FEB5 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0013FEBC lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.edi - 0x1u;  // 0013FEC0 lea eax, [edi-0x01]
    if (EvenParity(ua & ub)) {  // 0013FEC3 jnp 0x0013FF10
        if (c.eax >= c.ebx) {  // 0013FEC7 jb 0x0013FEE6
            c.edx = c.edi + 0x3u;  // 0013FEC9 lea edx, [edi+0x03]
            Push(c, c.edx);  // 0013FECC push edx
            Push(c, c.edi);  // 0013FECD push edi
            c.ecx = c.esp + 0x18u;  // 0013FECE lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x0013FED7);  // 0013FED2 call 0x00015A90
            c.eax = R32(c.esp + 0x10u);  // 0013FED7 mov eax, [esp+0x10]
            c.ecx = R32(c.esp + 0x1Cu);  // 0013FEDB mov ecx, [esp+0x1C]
            c.ebx = R32(c.esp + 0x18u);  // 0013FEDF mov ebx, [esp+0x18]
            c.esi = c.ecx + c.eax * 1;  // 0013FEE3 lea esi, [ecx+eax*1]
        }
        Push(c, 0x451C4000u);  // 0013FEE6 push 0x451C4000
        CallAt(c, R32(0x922230u), 0x0013FEF1);  // 0013FEEB call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EDB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013FEF1 fadd [0x0083EDB0]
        Push(c, 0x40E00000u);  // 0013FEF7 push 0x40E00000
        Push(c, 0x0u);  // 0013FEFC push 0x00
        { ST(c, 0) = -ST(c, 0); }  // 0013FEFE fchs
        FstpF(c, c.esp + 0x2Cu);  // 0013FF00 fstp [esp+0x2C]
        Push(c, 0x41200000u);  // 0013FF04 push 0x41200000
        c.edx = R32(c.esp + 0x30u);  // 0013FF09 mov edx, [esp+0x30]
        Push(c, c.edx);  // 0013FF0D push edx
        goto loc_0013FF57;  // 0013FF0E jmp 0x0013FF57
    }
    if (c.eax >= c.ebx) {  // 0013FF12 jb 0x0013FF31
        c.eax = c.edi + 0x3u;  // 0013FF14 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0013FF17 push eax
        Push(c, c.edi);  // 0013FF18 push edi
        c.ecx = c.esp + 0x18u;  // 0013FF19 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013FF22);  // 0013FF1D call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 0013FF22 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x10u);  // 0013FF26 mov edx, [esp+0x10]
        c.ebx = R32(c.esp + 0x18u);  // 0013FF2A mov ebx, [esp+0x18]
        c.esi = c.ecx + c.edx * 1;  // 0013FF2E lea esi, [ecx+edx*1]
    }
    Push(c, 0x451C4000u);  // 0013FF31 push 0x451C4000
    CallAt(c, R32(0x922230u), 0x0013FF3C);  // 0013FF36 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EDB0u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013FF3C fadd [0x0083EDB0]
    Push(c, 0x40E00000u);  // 0013FF42 push 0x40E00000
    Push(c, 0x0u);  // 0013FF47 push 0x00
    FstpF(c, c.esp + 0x2Cu);  // 0013FF49 fstp [esp+0x2C]
    c.ecx = R32(c.esp + 0x2Cu);  // 0013FF4D mov ecx, [esp+0x2C]
    Push(c, 0x41200000u);  // 0013FF51 push 0x41200000
    Push(c, c.ecx);  // 0013FF56 push ecx
loc_0013FF57:
    c.eax = R32(c.esi);  // 0013FF57 mov eax, [esi]
    Push(c, c.eax);  // 0013FF59 push eax
    CallAt(c, R32(0x9227B4u), 0x0013FF60);  // 0013FF5A call [0x009227B4]
    c.eax = c.edi - 0x1u;  // 0013FF60 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 0013FF63 add esp, 0x18
    if (c.eax >= c.ebx) {  // 0013FF68 jb 0x0013FF87
        c.edx = c.edi + 0x3u;  // 0013FF6A lea edx, [edi+0x03]
        Push(c, c.edx);  // 0013FF6D push edx
        Push(c, c.edi);  // 0013FF6E push edi
        c.ecx = c.esp + 0x18u;  // 0013FF6F lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x0013FF78);  // 0013FF73 call 0x00015A90
        c.eax = R32(c.esp + 0x10u);  // 0013FF78 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x1Cu);  // 0013FF7C mov ecx, [esp+0x1C]
        c.ebx = R32(c.esp + 0x18u);  // 0013FF80 mov ebx, [esp+0x18]
        c.esi = c.ecx + c.eax * 1;  // 0013FF84 lea esi, [ecx+eax*1]
    }
    c.esi = R32(c.esi);  // 0013FF87 mov esi, [esi]
    Push(c, 0x41400000u);  // 0013FF89 push 0x41400000
    c.edx = c.esp + 0x28u;  // 0013FF8E lea edx, [esp+0x28]
    Push(c, c.edx);  // 0013FF92 push edx
    Push(c, c.esi);  // 0013FF93 push esi
    CallAt(c, R32(0x9227A4u), 0x0013FF9A);  // 0013FF94 call [0x009227A4]
    c.esi = R32(c.esp + 0x28u);  // 0013FF9A mov esi, [esp+0x28]
    c.ebp = R32(c.esp + 0x8Cu);  // 0013FF9E mov ebp, [esp+0x8C]
    c.esp = c.esp + 0xCu;  // 0013FFA5 add esp, 0x0C
loc_0013FFA8:
    c.edi = c.edi + 1u;  // 0013FFA8 inc edi
    c.ecx = 0u;  // 0013FFA9 xor ecx, ecx
    c.esi = c.esi + 0x4u;  // 0013FFAB add esi, 0x04
    c.eax = c.edi - 0x1u;  // 0013FFAE lea eax, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 0013FFB3 setl cl
    W32(c.esp + 0x1Cu, c.esi);  // 0013FFB6 mov [esp+0x1C], esi
    c.eax = c.ecx;  // 0013FFBA mov eax, ecx
    if (c.eax != 0) goto loc_0013FA10;  // 0013FFBE jnz 0x0013FA10
    c.edi = R32(c.esp + 0x10u);  // 0013FFC4 mov edi, [esp+0x10]
loc_0013FFC8:
    Push(c, 0x40400000u);  // 0013FFC8 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0013FFD2);  // 0013FFCD call 0x0011E4F0
    c.eax = 0u;  // 0013FFD2 xor eax, eax
    c.esp = c.esp + 0x4u;  // 0013FFD4 add esp, 0x04
    c.esi = 0u;  // 0013FFD7 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0013FFDB setnle al
    if (c.eax == 0) goto loc_00140035;  // 0013FFE0 jz 0x00140035
loc_0013FFE2:
    if (c.esi < c.ebx) {  // 0013FFE4 jnb 0x0013FFEB
        c.eax = c.edi + c.esi * 4;  // 0013FFE6 lea eax, [edi+esi*4]
        goto loc_0014000B;  // 0013FFE9 jmp 0x0014000B
    }
    c.eax = c.esi + 0x1u;  // 0013FFEB lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0013FFEE lea edx, [eax+0x03]
    Push(c, c.edx);  // 0013FFF1 push edx
    Push(c, c.eax);  // 0013FFF2 push eax
    c.ecx = c.esp + 0x18u;  // 0013FFF3 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0013FFFC);  // 0013FFF7 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 0013FFFC mov eax, [esp+0x10]
    c.ebx = R32(c.esp + 0x18u);  // 00140000 mov ebx, [esp+0x18]
    c.edi = R32(c.esp + 0x10u);  // 00140004 mov edi, [esp+0x10]
    c.eax = c.eax + c.esi * 4;  // 00140008 lea eax, [eax+esi*4]
loc_0014000B:
    c.eax = R32(c.eax);  // 0014000B mov eax, [eax]
    Push(c, c.eax);  // 0014000D push eax
    CallAt(c, R32(0x922540u), 0x00140014);  // 0014000E call [0x00922540]
    c.eax = R32(0x922EE0u);  // 00140014 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x314u);  // 00140019 mov ecx, [eax+0x314]
    c.esp = c.esp + 0x4u;  // 0014001F add esp, 0x04
    c.ecx = c.ecx - 1u;  // 00140022 dec ecx
    W32(c.eax + 0x314u, c.ecx);  // 00140023 mov [eax+0x314], ecx
    c.esi = c.esi + 1u;  // 00140029 inc esi
    c.eax = 0u;  // 0014002A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0014002E setl al
    if (c.eax != 0) goto loc_0013FFE2;  // 00140033 jnz 0x0013FFE2
loc_00140035:
    c.ecx = R32(c.esp + 0xDCu);  // 00140035 mov ecx, [esp+0xDC]
    Push(c, c.ecx);  // 0014003C push ecx
    CallAt(c, R32(0x922540u), 0x00140043);  // 0014003D call [0x00922540]
    c.eax = R32(0x922EE0u);  // 00140043 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x314u);  // 00140048 mov ecx, [eax+0x314]
    c.esp = c.esp + 0x4u;  // 0014004E add esp, 0x04
    c.ecx = c.ecx - 1u;  // 00140051 dec ecx
    ua = c.edi;
    W32(c.eax + 0x314u, c.ecx);  // 00140054 mov [eax+0x314], ecx
    W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 0014005A mov dword ptr [esp+0xD4], 0xFFFFFFFF
    if (ua != 0) {  // 00140065 jz 0x00140070
        Push(c, c.edi);  // 00140067 push edi
        CallAt(c, 0x002F5E10, 0x0014006D);  // 00140068 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014006D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCCu);  // 00140070 mov ecx, [esp+0xCC]
    c.edi = Pop(c);  // 00140077 pop edi
    c.esi = Pop(c);  // 00140078 pop esi
    c.ebp = Pop(c);  // 00140079 pop ebp
    W32(c.fs_base, c.ecx);  // 0014007A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00140081 pop ebx
    c.esp = c.esp + 0xC8u;  // 00140082 add esp, 0xC8
    return Ret(c);  // 00140088 ret
}

// BroScr_SpawnStoneGibs (001455E0): (a place, a direction, a count) stone pieces thrown from a place: a script_model for each with one of the models xmodel/gib_stone1 and xmodel/gib_brick, a random turn, and the threads of its flight and its end
void BroScr_SpawnStoneGibs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001455E0 push 0xFFFFFFFF
    Push(c, 0x36C8C6u);  // 001455E2 push 0x36C8C6
    c.eax = R32(c.fs_base);  // 001455E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001455ED push eax
    W32(c.fs_base, c.esp);  // 001455EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 001455F5 sub esp, 0x88
    Push(c, c.ebx);  // 001455FB push ebx
    Push(c, c.ebp);  // 001455FC push ebp
    Push(c, c.esi);  // 001455FD push esi
    c.esi = 0u;  // 001455FE xor esi, esi
    Push(c, c.edi);  // 00145600 push edi
    W32(c.esp + 0x10u, c.esi);  // 00145601 mov [esp+0x10], esi
    W32(c.esp + 0x14u, c.esi);  // 00145605 mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.esi);  // 00145609 mov [esp+0x18], esi
    Push(c, 0x1u);  // 0014560D push 0x01
    W32(c.esp + 0xA4u, c.esi);  // 0014560F mov [esp+0xA4], esi
    CallAt(c, R32(0x92222Cu), 0x0014561C);  // 00145616 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0014561C add esp, 0x04
    c.eax = c.eax + 1u;  // 0014561F inc eax
    c.ecx = 0u;  // 00145620 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00145624 setnle cl
    W32(c.esp + 0x3Cu, c.eax);  // 00145627 mov [esp+0x3C], eax
    c.eax = c.ecx;  // 0014562B mov eax, ecx
    if (c.eax == c.esi) goto loc_00145A72;  // 0014562F jz 0x00145A72
    c.ebx = 0u;  // 00145635 xor ebx, ebx
    c.edi = 0x1u;  // 00145637 mov edi, 0x01
    // 0014563C lea esp, [esp] (filler)
loc_00145640:
    Push(c, 0x83AB98u);  // 00145640 push 0x83AB98
    c.ecx = c.esp + 0x2Cu;  // 00145645 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0014564E);  // 00145649 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0014564E xorps xmm0, xmm0
    Push(c, 0x0u);  // 00145651 push 0x00
    c.edx = c.esp + 0x6Cu;  // 00145653 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00145657 push edx
    c.eax = c.esp + 0x30u;  // 00145658 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0014565C push eax
    W8(c.esp + 0xACu, uint8_t(0x1u));  // 0014565D mov byte ptr [esp+0xAC], 0x01
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00145665 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0014566B movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00145671 movss [esp+0x7C], xmm0
    CallAt(c, R32(0x9222F0u), 0x0014567D);  // 00145677 call [0x009222F0]
    c.ecx = R32(c.esp + 0x24u);  // 0014567D mov ecx, [esp+0x24]
    c.ebp = c.eax;  // 00145681 mov ebp, eax
    c.eax = c.edi - 0x1u;  // 00145683 lea eax, [edi-0x01]
    c.esp = c.esp + 0xCu;  // 00145686 add esp, 0x0C
    if (c.eax < c.ecx) {  // 0014568B jnb 0x00145691
        c.esi = c.esi + c.ebx;  // 0014568D add esi, ebx
        goto loc_001456A6;  // 0014568F jmp 0x001456A6
    }
    c.ecx = c.edi + 0x3u;  // 00145691 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00145694 push ecx
    Push(c, c.edi);  // 00145695 push edi
    c.ecx = c.esp + 0x18u;  // 00145696 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0014569F);  // 0014569A call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 0014569F mov edx, [esp+0x10]
    c.esi = c.ebx + c.edx * 1;  // 001456A3 lea esi, [ebx+edx*1]
loc_001456A6:
    c.eax = c.esi;  // 001456A6 mov eax, esi
    c.ecx = c.esp + 0x28u;  // 001456A8 lea ecx, [esp+0x28]
    W32(c.eax, c.ebp);  // 001456AC mov [eax], ebp
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 001456AE mov byte ptr [esp+0xA0], 0x00
    CallAt(c, 0x0011D640, 0x001456BB);  // 001456B6 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB8u)));  // 001456BB mov al, byte ptr [esp+0xB8]
    if ((c.eax & 0xFF) != 0) {  // 001456C4 jz 0x00145717
        Push(c, 0x824B74u);  // 001456C6 push 0x824B74
        c.ecx = c.esp + 0x28u;  // 001456CB lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x001456D4);  // 001456CF call 0x0011EB50
        c.ecx = R32(c.esp + 0x18u);  // 001456D4 mov ecx, [esp+0x18]
        c.eax = c.edi - 0x1u;  // 001456D8 lea eax, [edi-0x01]
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0xA0u, uint8_t(0x2u));  // 001456DD mov byte ptr [esp+0xA0], 0x02
        if (ua >= ub) {  // 001456E5 jb 0x001456FC
            c.eax = c.edi + 0x3u;  // 001456E7 lea eax, [edi+0x03]
            Push(c, c.eax);  // 001456EA push eax
            Push(c, c.edi);  // 001456EB push edi
            c.ecx = c.esp + 0x18u;  // 001456EC lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x001456F5);  // 001456F0 call 0x00015A90
            c.ecx = R32(c.esp + 0x10u);  // 001456F5 mov ecx, [esp+0x10]
            c.esi = c.ebx + c.ecx * 1;  // 001456F9 lea esi, [ebx+ecx*1]
        }
        Push(c, 0x0u);  // 001456FC push 0x00
        c.edx = c.esp + 0x28u;  // 001456FE lea edx, [esp+0x28]
        c.eax = c.esi;  // 00145702 mov eax, esi
        c.eax = R32(c.eax);  // 00145704 mov eax, [eax]
        Push(c, c.edx);  // 00145706 push edx
        Push(c, c.eax);  // 00145707 push eax
        CallAt(c, R32(0x922548u), 0x0014570E);  // 00145708 call [0x00922548]
        c.ecx = c.esp + 0x30u;  // 0014570E lea ecx, [esp+0x30]
        goto loc_001457C1;  // 00145712 jmp 0x001457C1
    }
    Push(c, 0x64u);  // 00145717 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0014571F);  // 00145719 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0014571F add esp, 0x04
    if (int32_t(c.eax) > int32_t(0x32u)) {  // 00145725 jle 0x00145775
        Push(c, 0x824B60u);  // 00145727 push 0x824B60
        c.ecx = c.esp + 0x20u;  // 0014572C lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00145735);  // 00145730 call 0x0011EB50
        c.ecx = R32(c.esp + 0x18u);  // 00145735 mov ecx, [esp+0x18]
        c.eax = c.edi - 0x1u;  // 00145739 lea eax, [edi-0x01]
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0xA0u, uint8_t(0x3u));  // 0014573E mov byte ptr [esp+0xA0], 0x03
        if (ua >= ub) {  // 00145746 jb 0x0014575D
            c.eax = c.edi + 0x3u;  // 00145748 lea eax, [edi+0x03]
            Push(c, c.eax);  // 0014574B push eax
            Push(c, c.edi);  // 0014574C push edi
            c.ecx = c.esp + 0x18u;  // 0014574D lea ecx, [esp+0x18]
            CallAt(c, 0x00015A90, 0x00145756);  // 00145751 call 0x00015A90
            c.ecx = R32(c.esp + 0x10u);  // 00145756 mov ecx, [esp+0x10]
            c.esi = c.ebx + c.ecx * 1;  // 0014575A lea esi, [ebx+ecx*1]
        }
        Push(c, 0x0u);  // 0014575D push 0x00
        c.edx = c.esp + 0x20u;  // 0014575F lea edx, [esp+0x20]
        c.eax = c.esi;  // 00145763 mov eax, esi
        c.eax = R32(c.eax);  // 00145765 mov eax, [eax]
        Push(c, c.edx);  // 00145767 push edx
        Push(c, c.eax);  // 00145768 push eax
        CallAt(c, R32(0x922548u), 0x0014576F);  // 00145769 call [0x00922548]
        c.ecx = c.esp + 0x28u;  // 0014576F lea ecx, [esp+0x28]
        goto loc_001457C1;  // 00145773 jmp 0x001457C1
    }
    Push(c, 0x824B74u);  // 00145775 push 0x824B74
    c.ecx = c.esp + 0x24u;  // 0014577A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00145783);  // 0014577E call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 00145783 mov ecx, [esp+0x18]
    c.eax = c.edi - 0x1u;  // 00145787 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0xA0u, uint8_t(0x4u));  // 0014578C mov byte ptr [esp+0xA0], 0x04
    if (ua >= ub) {  // 00145794 jb 0x001457AB
        c.eax = c.edi + 0x3u;  // 00145796 lea eax, [edi+0x03]
        Push(c, c.eax);  // 00145799 push eax
        Push(c, c.edi);  // 0014579A push edi
        c.ecx = c.esp + 0x18u;  // 0014579B lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x001457A4);  // 0014579F call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 001457A4 mov ecx, [esp+0x10]
        c.esi = c.ebx + c.ecx * 1;  // 001457A8 lea esi, [ebx+ecx*1]
    }
    Push(c, 0x0u);  // 001457AB push 0x00
    c.edx = c.esp + 0x24u;  // 001457AD lea edx, [esp+0x24]
    c.eax = c.esi;  // 001457B1 mov eax, esi
    c.eax = R32(c.eax);  // 001457B3 mov eax, [eax]
    Push(c, c.edx);  // 001457B5 push edx
    Push(c, c.eax);  // 001457B6 push eax
    CallAt(c, R32(0x922548u), 0x001457BD);  // 001457B7 call [0x00922548]
    c.ecx = c.esp + 0x2Cu;  // 001457BD lea ecx, [esp+0x2C]
loc_001457C1:
    c.esp = c.esp + 0xCu;  // 001457C1 add esp, 0x0C
    W8(c.esp + 0xA0u, uint8_t(0x0u));  // 001457C4 mov byte ptr [esp+0xA0], 0x00
    CallAt(c, 0x0011D640, 0x001457D1);  // 001457CC call 0x0011D640
    c.ebp = R32(c.esp + 0xA8u);  // 001457D1 mov ebp, [esp+0xA8]
    c.eax = c.esp + 0x74u;  // 001457D8 lea eax, [esp+0x74]
    Push(c, c.ebp);  // 001457DC push ebp
    Push(c, c.eax);  // 001457DD push eax
    CallAt(c, R32(0x922B20u), 0x001457E4);  // 001457DE call [0x00922B20]
    c.ecx = R32(c.eax);  // 001457E4 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001457E6 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001457E9 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 001457EC mov [esp+0x4C], ecx
    c.ecx = c.esp + 0x88u;  // 001457F0 lea ecx, [esp+0x88]
    Push(c, c.ebp);  // 001457F7 push ebp
    Push(c, c.ecx);  // 001457F8 push ecx
    W32(c.esp + 0x58u, c.edx);  // 001457F9 mov [esp+0x58], edx
    W32(c.esp + 0x5Cu, c.eax);  // 001457FD mov [esp+0x5C], eax
    CallAt(c, R32(0x922B20u), 0x00145807);  // 00145801 call [0x00922B20]
    c.edx = R32(c.eax);  // 00145807 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00145809 mov ecx, [eax+0x04]
    W32(c.esp + 0x60u, c.edx);  // 0014580C mov [esp+0x60], edx
    c.edx = R32(c.eax + 0x8u);  // 00145810 mov edx, [eax+0x08]
    Push(c, 0x3F800000u);  // 00145813 push 0x3F800000
    W32(c.esp + 0x68u, c.ecx);  // 00145818 mov [esp+0x68], ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0014581C mov [esp+0x6C], edx
    CallAt(c, R32(0x922230u), 0x00145826);  // 00145820 call [0x00922230]
    c.eax = c.esp + 0xA0u;  // 00145826 lea eax, [esp+0xA0]
    Push(c, c.ebp);  // 0014582D push ebp
    FstpF(c, c.esp + 0x58u);  // 0014582E fstp [esp+0x58]
    Push(c, c.eax);  // 00145832 push eax
    CallAt(c, R32(0x922B20u), 0x00145839);  // 00145833 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00145839 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014583B mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014583E mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 00145841 push 0x3F800000
    W32(c.esp + 0x7Cu, c.ecx);  // 00145846 mov [esp+0x7C], ecx
    W32(c.esp + 0x80u, c.edx);  // 0014584A mov [esp+0x80], edx
    W32(c.esp + 0x84u, c.eax);  // 00145851 mov [esp+0x84], eax
    CallAt(c, R32(0x922230u), 0x0014585E);  // 00145858 call [0x00922230]
    FstpF(c, c.esp + 0x58u);  // 0014585E fstp [esp+0x58]
    Push(c, 0x3F800000u);  // 00145862 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0014586D);  // 00145867 call [0x00922230]
    c.eax = R32(c.esp + 0x3Cu);  // 0014586D mov eax, [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00145871 fadd [esp+0x70]
    c.ebp = c.edi - 0x1u;  // 00145875 lea ebp, [edi-0x01]
    c.esp = c.esp + 0x24u;  // 00145878 add esp, 0x24
    ua = c.ebp; ub = c.eax;
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0014587D fsub [0x0083EB24]
    x87_push(c, double(F(c.esp + 0x5Cu)));  // 00145883 fld [esp+0x5C]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00145887 fadd [esp+0x38]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0014588B fsub [0x0083EB24]
    FstpF(c, c.esp + 0x2Cu);  // 00145891 fstp [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x54u)));  // 00145895 fld [esp+0x54]
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00145899 fadd [esp+0x40]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0014589D fsub [0x0083EB24]
    FstpF(c, c.esp + 0x30u);  // 001458A3 fstp [esp+0x30]
    FstpF(c, c.esp + 0x34u);  // 001458A7 fstp [esp+0x34]
    if (ua >= ub) {  // 001458AB jb 0x001458C2
        c.ecx = c.edi + 0x3u;  // 001458AD lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001458B0 push ecx
        Push(c, c.edi);  // 001458B1 push edi
        c.ecx = c.esp + 0x18u;  // 001458B2 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x001458BB);  // 001458B6 call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 001458BB mov edx, [esp+0x10]
        c.esi = c.ebx + c.edx * 1;  // 001458BF lea esi, [ebx+edx*1]
    }
    c.edx = R32(c.esp + 0x2Cu);  // 001458C2 mov edx, [esp+0x2C]
    c.esp = c.esp - 0xCu;  // 001458C6 sub esp, 0x0C
    c.ecx = c.esp;  // 001458C9 mov ecx, esp
    W32(c.ecx, c.edx);  // 001458CB mov [ecx], edx
    c.edx = R32(c.esp + 0x3Cu);  // 001458CD mov edx, [esp+0x3C]
    c.eax = c.esi;  // 001458D1 mov eax, esi
    c.eax = R32(c.eax);  // 001458D3 mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 001458D5 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x40u);  // 001458D8 mov edx, [esp+0x40]
    Push(c, c.eax);  // 001458DC push eax
    W32(c.ecx + 0x8u, c.edx);  // 001458DD mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001458E6);  // 001458E0 call [0x00922B24]
    c.eax = R32(c.esp + 0x28u);  // 001458E6 mov eax, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 001458EA add esp, 0x10
    if (c.ebp >= c.eax) {  // 001458EF jb 0x00145906
        c.ecx = c.edi + 0x3u;  // 001458F1 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001458F4 push ecx
        Push(c, c.edi);  // 001458F5 push edi
        c.ecx = c.esp + 0x18u;  // 001458F6 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x001458FF);  // 001458FA call 0x00015A90
        c.edx = R32(c.esp + 0x10u);  // 001458FF mov edx, [esp+0x10]
        c.esi = c.ebx + c.edx * 1;  // 00145903 lea esi, [ebx+edx*1]
    }
    c.eax = c.esi;  // 00145906 mov eax, esi
    c.ebp = R32(c.eax);  // 00145908 mov ebp, [eax]
    Push(c, 0x18u);  // 0014590A push 0x18
    CallAt(c, R32(0x922928u), 0x00145912);  // 0014590C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00145912 add esp, 0x04
    if (c.eax != 0) {  // 00145917 jz 0x0014594B
        c.edx = R32(c.esp + 0xACu);  // 00145919 mov edx, [esp+0xAC]
        c.ecx = c.eax + 0xCu;  // 00145920 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00145923 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x122B50u);  // 00145929 mov dword ptr [eax+0x04], 0x122B50
        W32(c.eax + 0x8u, c.ebp);  // 00145930 mov [eax+0x08], ebp
        W32(c.ecx, c.edx);  // 00145933 mov [ecx], edx
        c.edx = R32(c.esp + 0xB0u);  // 00145935 mov edx, [esp+0xB0]
        W32(c.ecx + 0x4u, c.edx);  // 0014593C mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xB4u);  // 0014593F mov edx, [esp+0xB4]
        W32(c.ecx + 0x8u, c.edx);  // 00145946 mov [ecx+0x08], edx
        goto loc_0014594D;  // 00145949 jmp 0x0014594D
    }
    c.eax = 0u;  // 0014594B xor eax, eax
loc_0014594D:
    Push(c, 0x0u);  // 0014594D push 0x00
    Push(c, c.eax);  // 0014594F push eax
    Push(c, c.ebp);  // 00145950 push ebp
    Push(c, 0x0u);  // 00145951 push 0x00
    Push(c, 0x0u);  // 00145953 push 0x00
    Push(c, 0x0u);  // 00145955 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014595D);  // 00145957 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 0014595D mov ecx, [esp+0x30]
    c.eax = c.edi - 0x1u;  // 00145961 lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 00145964 add esp, 0x18
    if (c.eax >= c.ecx) {  // 00145969 jb 0x00145980
        c.eax = c.edi + 0x3u;  // 0014596B lea eax, [edi+0x03]
        Push(c, c.eax);  // 0014596E push eax
        Push(c, c.edi);  // 0014596F push edi
        c.ecx = c.esp + 0x18u;  // 00145970 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00145979);  // 00145974 call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 00145979 mov ecx, [esp+0x10]
        c.esi = c.ebx + c.ecx * 1;  // 0014597D lea esi, [ebx+ecx*1]
    }
    c.eax = c.esi;  // 00145980 mov eax, esi
    c.ebp = R32(c.eax);  // 00145982 mov ebp, [eax]
    Push(c, 0x18u);  // 00145984 push 0x18
    CallAt(c, R32(0x922928u), 0x0014598C);  // 00145986 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0014598C add esp, 0x04
    if (c.eax != 0) {  // 00145991 jz 0x001459C5
        c.ecx = R32(c.esp + 0xACu);  // 00145993 mov ecx, [esp+0xAC]
        c.edx = c.eax + 0xCu;  // 0014599A lea edx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0014599D mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x13E180u);  // 001459A3 mov dword ptr [eax+0x04], 0x13E180
        W32(c.eax + 0x8u, c.ebp);  // 001459AA mov [eax+0x08], ebp
        W32(c.edx, c.ecx);  // 001459AD mov [edx], ecx
        c.ecx = R32(c.esp + 0xB0u);  // 001459AF mov ecx, [esp+0xB0]
        W32(c.edx + 0x4u, c.ecx);  // 001459B6 mov [edx+0x04], ecx
        c.ecx = R32(c.esp + 0xB4u);  // 001459B9 mov ecx, [esp+0xB4]
        W32(c.edx + 0x8u, c.ecx);  // 001459C0 mov [edx+0x08], ecx
        goto loc_001459C7;  // 001459C3 jmp 0x001459C7
    }
    c.eax = 0u;  // 001459C5 xor eax, eax
loc_001459C7:
    Push(c, 0x0u);  // 001459C7 push 0x00
    Push(c, c.eax);  // 001459C9 push eax
    Push(c, c.ebp);  // 001459CA push ebp
    Push(c, 0x0u);  // 001459CB push 0x00
    Push(c, 0x0u);  // 001459CD push 0x00
    Push(c, 0x0u);  // 001459CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x001459D7);  // 001459D1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x30u);  // 001459D7 mov ecx, [esp+0x30]
    c.eax = c.edi - 0x1u;  // 001459DB lea eax, [edi-0x01]
    c.esp = c.esp + 0x18u;  // 001459DE add esp, 0x18
    if (c.eax >= c.ecx) {  // 001459E3 jb 0x001459FA
        c.edx = c.edi + 0x3u;  // 001459E5 lea edx, [edi+0x03]
        Push(c, c.edx);  // 001459E8 push edx
        Push(c, c.edi);  // 001459E9 push edi
        c.ecx = c.esp + 0x18u;  // 001459EA lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x001459F3);  // 001459EE call 0x00015A90
        c.eax = R32(c.esp + 0x10u);  // 001459F3 mov eax, [esp+0x10]
        c.esi = c.ebx + c.eax * 1;  // 001459F7 lea esi, [ebx+eax*1]
    }
    c.esi = R32(c.esi);  // 001459FA mov esi, [esi]
    Push(c, 0x18u);  // 001459FC push 0x18
    CallAt(c, R32(0x922928u), 0x00145A04);  // 001459FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00145A04 add esp, 0x04
    if (c.eax != 0) {  // 00145A09 jz 0x00145A3D
        c.edx = R32(c.esp + 0xACu);  // 00145A0B mov edx, [esp+0xAC]
        c.ecx = c.eax + 0xCu;  // 00145A12 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00145A15 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x13E180u);  // 00145A1B mov dword ptr [eax+0x04], 0x13E180
        W32(c.eax + 0x8u, c.esi);  // 00145A22 mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 00145A25 mov [ecx], edx
        c.edx = R32(c.esp + 0xB0u);  // 00145A27 mov edx, [esp+0xB0]
        W32(c.ecx + 0x4u, c.edx);  // 00145A2E mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xB4u);  // 00145A31 mov edx, [esp+0xB4]
        W32(c.ecx + 0x8u, c.edx);  // 00145A38 mov [ecx+0x08], edx
        goto loc_00145A3F;  // 00145A3B jmp 0x00145A3F
    }
    c.eax = 0u;  // 00145A3D xor eax, eax
loc_00145A3F:
    Push(c, 0x0u);  // 00145A3F push 0x00
    Push(c, c.eax);  // 00145A41 push eax
    Push(c, c.esi);  // 00145A42 push esi
    Push(c, 0x0u);  // 00145A43 push 0x00
    Push(c, 0x0u);  // 00145A45 push 0x00
    Push(c, 0x0u);  // 00145A47 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00145A4F);  // 00145A49 call [0x0092216C]
    c.edx = R32(c.esp + 0x54u);  // 00145A4F mov edx, [esp+0x54]
    c.esi = R32(c.esp + 0x28u);  // 00145A53 mov esi, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00145A57 add esp, 0x18
    c.edi = c.edi + 1u;  // 00145A5A inc edi
    c.ecx = 0u;  // 00145A5B xor ecx, ecx
    c.eax = c.edi - 0x1u;  // 00145A5D lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00145A60 add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00145A65 setl cl
    c.eax = c.ecx;  // 00145A68 mov eax, ecx
    if (c.eax != 0) goto loc_00145640;  // 00145A6C jnz 0x00145640
loc_00145A72:
    c.edx = R32(c.esp + 0xA8u);  // 00145A72 mov edx, [esp+0xA8]
    Push(c, c.edx);  // 00145A79 push edx
    CallAt(c, R32(0x922540u), 0x00145A80);  // 00145A7A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00145A80 add esp, 0x04
    ua = c.esi;
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 00145A85 mov dword ptr [esp+0xA0], 0xFFFFFFFF
    if (ua != 0) {  // 00145A90 jz 0x00145A9B
        Push(c, c.esi);  // 00145A92 push esi
        CallAt(c, 0x002F5E10, 0x00145A98);  // 00145A93 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00145A98 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x98u);  // 00145A9B mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 00145AA2 pop edi
    c.esi = Pop(c);  // 00145AA3 pop esi
    c.ebp = Pop(c);  // 00145AA4 pop ebp
    W32(c.fs_base, c.ecx);  // 00145AA5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00145AAC pop ebx
    c.esp = c.esp + 0x94u;  // 00145AAD add esp, 0x94
    return Ret(c);  // 00145AB3 ret
}

// BroScr_SpawnWoodGibs (00145E80): (the entity, the counts) wood pieces thrown from an entity when it breaks: a script_model for each (wood_gib_a to c) with a random turn and the thread of its flight, then the entity's target's effect started, and the entity deleted
void BroScr_SpawnWoodGibs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00145E80 push 0xFFFFFFFF
    Push(c, 0x36C957u);  // 00145E82 push 0x36C957
    c.eax = R32(c.fs_base);  // 00145E87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00145E8D push eax
    W32(c.fs_base, c.esp);  // 00145E8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8Cu;  // 00145E95 sub esp, 0x8C
    Push(c, c.ebx);  // 00145E9B push ebx
    Push(c, c.ebp);  // 00145E9C push ebp
    c.ebp = R32(c.esp + 0xA4u);  // 00145E9D mov ebp, [esp+0xA4]
    Push(c, c.esi);  // 00145EA4 push esi
    Push(c, c.edi);  // 00145EA5 push edi
    Push(c, 0x6730AE8u);  // 00145EA6 push 0x6730AE8
    Push(c, c.ebp);  // 00145EAB push ebp
    CallAt(c, R32(0x9221A4u), 0x00145EB2);  // 00145EAC call [0x009221A4]
    c.esi = 0u;  // 00145EB2 xor esi, esi
    c.ebx = 0u;  // 00145EB4 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00145EB6 mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.esi);  // 00145EBA mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 00145EBE mov [esp+0x24], esi
    Push(c, 0x4u);  // 00145EC2 push 0x04
    Push(c, 0x3u);  // 00145EC4 push 0x03
    W32(c.esp + 0xB4u, c.esi);  // 00145EC6 mov [esp+0xB4], esi
    CallAt(c, R32(0x922234u), 0x00145ED3);  // 00145ECD call [0x00922234]
    c.ecx = c.eax;  // 00145ED3 mov ecx, eax
    c.eax = 0u;  // 00145ED5 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00145ED7 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00145EDC setnle al
    W32(c.esp + 0x20u, c.ecx);  // 00145EDF mov [esp+0x20], ecx
    if (c.eax == c.esi) goto loc_0014630E;  // 00145EE5 jz 0x0014630E
    W32(c.esp + 0x10u, c.esi);  // 00145EEB mov [esp+0x10], esi
    c.edi = 0x1u;  // 00145EEF mov edi, 0x01
loc_00145EF4:
    c.eax = R32(0x922EE0u);  // 00145EF4 mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x314u);  // 00145EF9 mov eax, [eax+0x314]
    c.ebx = R32(0x8CD190u);  // 00145EFF mov ebx, [0x008CD190]
    c.edx = 0u;  // 00145F05 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00145F09 setnle dl
    c.eax = c.edx;  // 00145F0C mov eax, edx
    if (c.eax != 0) goto loc_001462EE;  // 00145F10 jnz 0x001462EE
    Push(c, 0x83AB98u);  // 00145F16 push 0x83AB98
    c.ecx = c.esp + 0x34u;  // 00145F1B lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00145F24);  // 00145F1F call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00145F24 xorps xmm0, xmm0
    Push(c, c.ebp);  // 00145F27 push ebp
    W8(c.esp + 0xA8u, uint8_t(0x1u));  // 00145F28 mov byte ptr [esp+0xA8], 0x01
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00145F30 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00145F36 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00145F3C movss [esp+0x60], xmm0
    CallAt(c, R32(0x922498u), 0x00145F48);  // 00145F42 call [0x00922498]
    Push(c, c.eax);  // 00145F48 push eax
    c.eax = c.esp + 0x5Cu;  // 00145F49 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00145F4D push eax
    c.ecx = c.esp + 0x3Cu;  // 00145F4E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00145F52 push ecx
    CallAt(c, R32(0x9222F0u), 0x00145F59);  // 00145F53 call [0x009222F0]
    c.ebp = c.eax;  // 00145F59 mov ebp, eax
    c.eax = R32(c.esp + 0x2Cu);  // 00145F5B mov eax, [esp+0x2C]
    c.ebx = c.edi - 0x1u;  // 00145F5F lea ebx, [edi-0x01]
    c.esp = c.esp + 0x10u;  // 00145F62 add esp, 0x10
    if (c.ebx < c.eax) {  // 00145F67 jnb 0x00145F71
        c.edx = R32(c.esp + 0x14u);  // 00145F69 mov edx, [esp+0x14]
        c.esi = c.esi + c.edx;  // 00145F6D add esi, edx
        goto loc_00145F85;  // 00145F6F jmp 0x00145F85
    }
    c.eax = c.edi + 0x3u;  // 00145F71 lea eax, [edi+0x03]
    Push(c, c.eax);  // 00145F74 push eax
    Push(c, c.edi);  // 00145F75 push edi
    c.ecx = c.esp + 0x1Cu;  // 00145F76 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x00145F7F);  // 00145F7A call 0x00015A90
    c.ecx = R32(c.esp + 0x14u);  // 00145F7F mov ecx, [esp+0x14]
    c.esi = c.esi + c.ecx;  // 00145F83 add esi, ecx
loc_00145F85:
    c.eax = c.esi;  // 00145F85 mov eax, esi
    c.ecx = c.esp + 0x30u;  // 00145F87 lea ecx, [esp+0x30]
    W32(c.eax, c.ebp);  // 00145F8B mov [eax], ebp
    W8(c.esp + 0xA4u, uint8_t(0x0u));  // 00145F8D mov byte ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011D640, 0x00145F9A);  // 00145F95 call 0x0011D640
    c.eax = R32(0x922EE0u);  // 00145F9A mov eax, [0x00922EE0]
    c.ebp = R32(c.eax + 0x314u);  // 00145F9F mov ebp, [eax+0x314]
    c.ebp = c.ebp + 1u;  // 00145FA5 inc ebp
    Push(c, 0x64u);  // 00145FA6 push 0x64
    W32(c.eax + 0x314u, c.ebp);  // 00145FA8 mov [eax+0x314], ebp
    CallAt(c, R32(0x92222Cu), 0x00145FB4);  // 00145FAE call [0x0092222C]
    c.ecx = 0u;  // 00145FB4 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 00145FB6 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x42u)) ? 1u : 0u);  // 00145FBC setnle cl
    if (c.ecx != 0) {  // 00145FC1 jz 0x00146013
        Push(c, 0x824BA0u);  // 00145FC3 push 0x824BA0
        c.ecx = c.esp + 0x38u;  // 00145FC8 lea ecx, [esp+0x38]
        CallAt(c, 0x0011EB50, 0x00145FD1);  // 00145FCC call 0x0011EB50
        ua = c.ebx; ub = R32(c.esp + 0x1Cu);
        W8(c.esp + 0xA4u, uint8_t(0x2u));  // 00145FD5 mov byte ptr [esp+0xA4], 0x02
        if (ua >= ub) {  // 00145FDD jb 0x00145FF8
            c.edx = c.edi + 0x3u;  // 00145FDF lea edx, [edi+0x03]
            Push(c, c.edx);  // 00145FE2 push edx
            Push(c, c.edi);  // 00145FE3 push edi
            c.ecx = c.esp + 0x1Cu;  // 00145FE4 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x00145FED);  // 00145FE8 call 0x00015A90
            c.eax = R32(c.esp + 0x14u);  // 00145FED mov eax, [esp+0x14]
            c.ecx = R32(c.esp + 0x10u);  // 00145FF1 mov ecx, [esp+0x10]
            c.esi = c.ecx + c.eax * 1;  // 00145FF5 lea esi, [ecx+eax*1]
        }
        Push(c, 0x0u);  // 00145FF8 push 0x00
        c.edx = c.esp + 0x38u;  // 00145FFA lea edx, [esp+0x38]
        c.eax = c.esi;  // 00145FFE mov eax, esi
        c.eax = R32(c.eax);  // 00146000 mov eax, [eax]
        Push(c, c.edx);  // 00146002 push edx
        Push(c, c.eax);  // 00146003 push eax
        CallAt(c, R32(0x922548u), 0x0014600A);  // 00146004 call [0x00922548]
        c.ecx = c.esp + 0x40u;  // 0014600A lea ecx, [esp+0x40]
        goto loc_001460B9;  // 0014600E jmp 0x001460B9
    }
    c.ecx = 0u;  // 00146013 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x21u)) ? 1u : 0u);  // 00146018 setnle cl
    c.eax = c.ecx;  // 0014601B mov eax, ecx
    if (c.eax != 0) {  // 0014601F jz 0x0014606E
        Push(c, 0x824B94u);  // 00146021 push 0x824B94
        c.ecx = c.esp + 0x2Cu;  // 00146026 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x0014602F);  // 0014602A call 0x0011EB50
        ua = c.ebx; ub = R32(c.esp + 0x1Cu);
        W8(c.esp + 0xA4u, uint8_t(0x3u));  // 00146033 mov byte ptr [esp+0xA4], 0x03
        if (ua >= ub) {  // 0014603B jb 0x00146056
            c.edx = c.edi + 0x3u;  // 0014603D lea edx, [edi+0x03]
            Push(c, c.edx);  // 00146040 push edx
            Push(c, c.edi);  // 00146041 push edi
            c.ecx = c.esp + 0x1Cu;  // 00146042 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x0014604B);  // 00146046 call 0x00015A90
            c.eax = R32(c.esp + 0x10u);  // 0014604B mov eax, [esp+0x10]
            c.ecx = R32(c.esp + 0x14u);  // 0014604F mov ecx, [esp+0x14]
            c.esi = c.eax + c.ecx * 1;  // 00146053 lea esi, [eax+ecx*1]
        }
        Push(c, 0x0u);  // 00146056 push 0x00
        c.edx = c.esp + 0x2Cu;  // 00146058 lea edx, [esp+0x2C]
        c.eax = c.esi;  // 0014605C mov eax, esi
        c.eax = R32(c.eax);  // 0014605E mov eax, [eax]
        Push(c, c.edx);  // 00146060 push edx
        Push(c, c.eax);  // 00146061 push eax
        CallAt(c, R32(0x922548u), 0x00146068);  // 00146062 call [0x00922548]
        c.ecx = c.esp + 0x34u;  // 00146068 lea ecx, [esp+0x34]
        goto loc_001460B9;  // 0014606C jmp 0x001460B9
    }
    Push(c, 0x824B88u);  // 0014606E push 0x824B88
    c.ecx = c.esp + 0x30u;  // 00146073 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0014607C);  // 00146077 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0xA4u, uint8_t(0x4u));  // 00146080 mov byte ptr [esp+0xA4], 0x04
    if (ua >= ub) {  // 00146088 jb 0x001460A3
        c.eax = c.edi + 0x3u;  // 0014608A lea eax, [edi+0x03]
        Push(c, c.eax);  // 0014608D push eax
        Push(c, c.edi);  // 0014608E push edi
        c.ecx = c.esp + 0x1Cu;  // 0014608F lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00146098);  // 00146093 call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 00146098 mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 0014609C mov edx, [esp+0x14]
        c.esi = c.ecx + c.edx * 1;  // 001460A0 lea esi, [ecx+edx*1]
    }
    Push(c, 0x0u);  // 001460A3 push 0x00
    c.ecx = c.esp + 0x30u;  // 001460A5 lea ecx, [esp+0x30]
    c.eax = c.esi;  // 001460A9 mov eax, esi
    c.eax = R32(c.eax);  // 001460AB mov eax, [eax]
    Push(c, c.ecx);  // 001460AD push ecx
    Push(c, c.eax);  // 001460AE push eax
    CallAt(c, R32(0x922548u), 0x001460B5);  // 001460AF call [0x00922548]
    c.ecx = c.esp + 0x38u;  // 001460B5 lea ecx, [esp+0x38]
loc_001460B9:
    c.esp = c.esp + 0xCu;  // 001460B9 add esp, 0x0C
    W8(c.esp + 0xA4u, uint8_t(0x0u));  // 001460BC mov byte ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011D640, 0x001460C9);  // 001460C4 call 0x0011D640
    c.ebp = R32(c.esp + 0xACu);  // 001460C9 mov ebp, [esp+0xAC]
    c.edx = c.esp + 0x84u;  // 001460D0 lea edx, [esp+0x84]
    Push(c, c.ebp);  // 001460D7 push ebp
    Push(c, c.edx);  // 001460D8 push edx
    CallAt(c, R32(0x922B20u), 0x001460DF);  // 001460D9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001460DF mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001460E1 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001460E4 mov eax, [eax+0x08]
    W32(c.esp + 0x68u, c.ecx);  // 001460E7 mov [esp+0x68], ecx
    c.ecx = c.esp + 0x98u;  // 001460EB lea ecx, [esp+0x98]
    Push(c, c.ebp);  // 001460F2 push ebp
    Push(c, c.ecx);  // 001460F3 push ecx
    W32(c.esp + 0x74u, c.edx);  // 001460F4 mov [esp+0x74], edx
    W32(c.esp + 0x78u, c.eax);  // 001460F8 mov [esp+0x78], eax
    CallAt(c, R32(0x922B20u), 0x00146102);  // 001460FC call [0x00922B20]
    c.edx = R32(c.eax);  // 00146102 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00146104 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00146107 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 0014610B mov edx, [eax+0x08]
    Push(c, 0x3F800000u);  // 0014610E push 0x3F800000
    W32(c.esp + 0x50u, c.ecx);  // 00146113 mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 00146117 mov [esp+0x54], edx
    CallAt(c, R32(0x922230u), 0x00146121);  // 0014611B call [0x00922230]
    c.eax = c.esp + 0x8Cu;  // 00146121 lea eax, [esp+0x8C]
    Push(c, c.ebp);  // 00146128 push ebp
    FstpF(c, c.esp + 0x3Cu);  // 00146129 fstp [esp+0x3C]
    Push(c, c.eax);  // 0014612D push eax
    CallAt(c, R32(0x922B20u), 0x00146134);  // 0014612E call [0x00922B20]
    c.ecx = R32(c.eax);  // 00146134 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00146136 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00146139 mov eax, [eax+0x08]
    Push(c, 0x3F800000u);  // 0014613C push 0x3F800000
    W32(c.esp + 0x8Cu, c.ecx);  // 00146141 mov [esp+0x8C], ecx
    W32(c.esp + 0x90u, c.edx);  // 00146148 mov [esp+0x90], edx
    W32(c.esp + 0x94u, c.eax);  // 0014614F mov [esp+0x94], eax
    CallAt(c, R32(0x922230u), 0x0014615C);  // 00146156 call [0x00922230]
    FstpF(c, c.esp + 0x70u);  // 0014615C fstp [esp+0x70]
    Push(c, 0x3F800000u);  // 00146160 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0014616B);  // 00146165 call [0x00922230]
    c.eax = R32(c.esp + 0x40u);  // 0014616B mov eax, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0x8Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0014616F fadd [esp+0x8C]
    c.esp = c.esp + 0x24u;  // 00146176 add esp, 0x24
    ua = c.ebx; ub = c.eax;
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0014617B fsub [0x0083EB24]
    x87_push(c, double(F(c.esp + 0x6Cu)));  // 00146181 fld [esp+0x6C]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00146185 fadd [esp+0x50]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00146189 fsub [0x0083EB24]
    FstpF(c, c.esp + 0x44u);  // 0014618F fstp [esp+0x44]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 00146193 fld [esp+0x3C]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00146197 fadd [esp+0x24]
    { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0014619B fsub [0x0083EB24]
    FstpF(c, c.esp + 0x48u);  // 001461A1 fstp [esp+0x48]
    FstpF(c, c.esp + 0x4Cu);  // 001461A5 fstp [esp+0x4C]
    if (ua >= ub) {  // 001461A9 jb 0x001461C4
        c.ecx = c.edi + 0x3u;  // 001461AB lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001461AE push ecx
        Push(c, c.edi);  // 001461AF push edi
        c.ecx = c.esp + 0x1Cu;  // 001461B0 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x001461B9);  // 001461B4 call 0x00015A90
        c.edx = R32(c.esp + 0x14u);  // 001461B9 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x10u);  // 001461BD mov eax, [esp+0x10]
        c.esi = c.eax + c.edx * 1;  // 001461C1 lea esi, [eax+edx*1]
    }
    c.edx = R32(c.esp + 0x44u);  // 001461C4 mov edx, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 001461C8 sub esp, 0x0C
    c.ecx = c.esp;  // 001461CB mov ecx, esp
    W32(c.ecx, c.edx);  // 001461CD mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 001461CF mov edx, [esp+0x54]
    c.eax = c.esi;  // 001461D3 mov eax, esi
    c.eax = R32(c.eax);  // 001461D5 mov eax, [eax]
    W32(c.ecx + 0x4u, c.edx);  // 001461D7 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x58u);  // 001461DA mov edx, [esp+0x58]
    Push(c, c.eax);  // 001461DE push eax
    W32(c.ecx + 0x8u, c.edx);  // 001461DF mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x001461E8);  // 001461E2 call [0x00922B24]
    c.eax = R32(c.esp + 0x2Cu);  // 001461E8 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 001461EC add esp, 0x10
    if (c.ebx >= c.eax) {  // 001461F1 jb 0x0014620C
        c.ecx = c.edi + 0x3u;  // 001461F3 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001461F6 push ecx
        Push(c, c.edi);  // 001461F7 push edi
        c.ecx = c.esp + 0x1Cu;  // 001461F8 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x00146201);  // 001461FC call 0x00015A90
        c.edx = R32(c.esp + 0x14u);  // 00146201 mov edx, [esp+0x14]
        c.eax = R32(c.esp + 0x10u);  // 00146205 mov eax, [esp+0x10]
        c.esi = c.eax + c.edx * 1;  // 00146209 lea esi, [eax+edx*1]
    }
    c.eax = c.esi;  // 0014620C mov eax, esi
    c.ebp = R32(c.eax);  // 0014620E mov ebp, [eax]
    Push(c, 0x18u);  // 00146210 push 0x18
    CallAt(c, R32(0x922928u), 0x00146218);  // 00146212 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00146218 add esp, 0x04
    if (c.eax != 0) {  // 0014621D jz 0x00146251
        c.edx = R32(c.esp + 0xB0u);  // 0014621F mov edx, [esp+0xB0]
        c.ecx = c.eax + 0xCu;  // 00146226 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 00146229 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x123D70u);  // 0014622F mov dword ptr [eax+0x04], 0x123D70
        W32(c.eax + 0x8u, c.ebp);  // 00146236 mov [eax+0x08], ebp
        W32(c.ecx, c.edx);  // 00146239 mov [ecx], edx
        c.edx = R32(c.esp + 0xB4u);  // 0014623B mov edx, [esp+0xB4]
        W32(c.ecx + 0x4u, c.edx);  // 00146242 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xB8u);  // 00146245 mov edx, [esp+0xB8]
        W32(c.ecx + 0x8u, c.edx);  // 0014624C mov [ecx+0x08], edx
        goto loc_00146253;  // 0014624F jmp 0x00146253
    }
    c.eax = 0u;  // 00146251 xor eax, eax
loc_00146253:
    Push(c, 0x0u);  // 00146253 push 0x00
    Push(c, c.eax);  // 00146255 push eax
    Push(c, c.ebp);  // 00146256 push ebp
    Push(c, 0x0u);  // 00146257 push 0x00
    Push(c, 0x0u);  // 00146259 push 0x00
    Push(c, 0x0u);  // 0014625B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00146263);  // 0014625D call [0x0092216C]
    c.eax = R32(c.esp + 0x34u);  // 00146263 mov eax, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00146267 add esp, 0x18
    if (c.ebx >= c.eax) {  // 0014626C jb 0x00146287
        c.eax = c.edi + 0x3u;  // 0014626E lea eax, [edi+0x03]
        Push(c, c.eax);  // 00146271 push eax
        Push(c, c.edi);  // 00146272 push edi
        c.ecx = c.esp + 0x1Cu;  // 00146273 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0014627C);  // 00146277 call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 0014627C mov ecx, [esp+0x10]
        c.edx = R32(c.esp + 0x14u);  // 00146280 mov edx, [esp+0x14]
        c.esi = c.ecx + c.edx * 1;  // 00146284 lea esi, [ecx+edx*1]
    }
    c.esi = R32(c.esi);  // 00146287 mov esi, [esi]
    Push(c, 0x18u);  // 00146289 push 0x18
    CallAt(c, R32(0x922928u), 0x00146291);  // 0014628B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00146291 add esp, 0x04
    if (c.eax != 0) {  // 00146296 jz 0x001462CA
        c.edx = R32(c.esp + 0xB0u);  // 00146298 mov edx, [esp+0xB0]
        c.ecx = c.eax + 0xCu;  // 0014629F lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 001462A2 mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x13F990u);  // 001462A8 mov dword ptr [eax+0x04], 0x13F990
        W32(c.eax + 0x8u, c.esi);  // 001462AF mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 001462B2 mov [ecx], edx
        c.edx = R32(c.esp + 0xB4u);  // 001462B4 mov edx, [esp+0xB4]
        W32(c.ecx + 0x4u, c.edx);  // 001462BB mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xB8u);  // 001462BE mov edx, [esp+0xB8]
        W32(c.ecx + 0x8u, c.edx);  // 001462C5 mov [ecx+0x08], edx
        goto loc_001462CC;  // 001462C8 jmp 0x001462CC
    }
    c.eax = 0u;  // 001462CA xor eax, eax
loc_001462CC:
    Push(c, 0x0u);  // 001462CC push 0x00
    Push(c, c.eax);  // 001462CE push eax
    Push(c, c.esi);  // 001462CF push esi
    Push(c, 0x0u);  // 001462D0 push 0x00
    Push(c, 0x0u);  // 001462D2 push 0x00
    Push(c, 0x0u);  // 001462D4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001462DC);  // 001462D6 call [0x0092216C]
    c.ebp = R32(c.esp + 0xC4u);  // 001462DC mov ebp, [esp+0xC4]
    c.ecx = R32(c.esp + 0x38u);  // 001462E3 mov ecx, [esp+0x38]
    c.esi = R32(c.esp + 0x28u);  // 001462E7 mov esi, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 001462EB add esp, 0x18
loc_001462EE:
    c.edi = c.edi + 1u;  // 001462EE inc edi
    c.edx = 0u;  // 001462EF xor edx, edx
    c.esi = c.esi + 0x4u;  // 001462F1 add esi, 0x04
    c.eax = c.edi - 0x1u;  // 001462F4 lea eax, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 001462F9 setl dl
    W32(c.esp + 0x10u, c.esi);  // 001462FC mov [esp+0x10], esi
    c.eax = c.edx;  // 00146300 mov eax, edx
    if (c.eax != 0) goto loc_00145EF4;  // 00146304 jnz 0x00145EF4
    c.ebx = R32(c.esp + 0x14u);  // 0014630A mov ebx, [esp+0x14]
loc_0014630E:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xBCu)));  // 0014630E mov al, byte ptr [esp+0xBC]
    if ((c.eax & 0xFF) == 0) goto loc_001463DF;  // 00146317 jz 0x001463DF
    c.eax = c.esp + 0x20u;  // 0014631D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00146321 push eax
    c.ecx = c.esp + 0xB0u;  // 00146322 lea ecx, [esp+0xB0]
    CallAt(c, 0x00119E50, 0x0014632E);  // 00146329 call 0x00119E50
    Push(c, 0x0u);  // 0014632E push 0x00
    Push(c, 0x0u);  // 00146330 push 0x00
    Push(c, 0x0u);  // 00146332 push 0x00
    Push(c, 0xD786B4Cu);  // 00146334 push 0xD786B4C
    Push(c, c.eax);  // 00146339 push eax
    W8(c.esp + 0xB8u, uint8_t(0x5u));  // 0014633A mov byte ptr [esp+0xB8], 0x05
    CallAt(c, R32(0x9221C4u), 0x00146348);  // 00146342 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00146348 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0014634B lea ecx, [esp+0x20]
    c.edi = c.eax;  // 0014634F mov edi, eax
    W8(c.esp + 0xA4u, uint8_t(0x0u));  // 00146351 mov byte ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011D640, 0x0014635E);  // 00146359 call 0x0011D640
    Push(c, c.edi);  // 0014635E push edi
    CallAt(c, R32(0x922214u), 0x00146365);  // 0014635F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00146365 add esp, 0x04
    if (c.eax == 0) goto loc_001463DF;  // 0014636A jz 0x001463DF
    c.ecx = c.esp + 0x20u;  // 0014636C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00146370 push ecx
    c.ecx = c.esp + 0xB0u;  // 00146371 lea ecx, [esp+0xB0]
    CallAt(c, 0x00119EF0, 0x0014637D);  // 00146378 call 0x00119EF0
    c.esi = c.eax;  // 0014637D mov esi, eax
    c.edx = c.esp + 0x78u;  // 0014637F lea edx, [esp+0x78]
    Push(c, c.ebp);  // 00146383 push ebp
    Push(c, c.edx);  // 00146384 push edx
    W8(c.esp + 0xACu, uint8_t(0x6u));  // 00146385 mov byte ptr [esp+0xAC], 0x06
    CallAt(c, R32(0x922B20u), 0x00146393);  // 0014638D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00146393 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00146395 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00146398 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0014639B add esp, 0x08
    Push(c, c.esi);  // 0014639E push esi
    W32(c.esp + 0x3Cu, c.ecx);  // 0014639F mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x3Cu;  // 001463A3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001463A7 push ecx
    Push(c, c.ecx);  // 001463A8 push ecx
    W32(c.esp + 0x30u, c.esp);  // 001463A9 mov [esp+0x30], esp
    W32(c.esp + 0x4Cu, c.eax);  // 001463AD mov [esp+0x4C], eax
    c.eax = c.esp;  // 001463B1 mov eax, esp
    Push(c, 0x123F00u);  // 001463B3 push 0x123F00
    Push(c, 0x0u);  // 001463B8 push 0x00
    Push(c, 0x0u);  // 001463BA push 0x00
    Push(c, 0x0u);  // 001463BC push 0x00
    Push(c, 0x0u);  // 001463BE push 0x00
    W32(c.esp + 0x5Cu, c.edx);  // 001463C0 mov [esp+0x5C], edx
    W32(c.eax, c.edi);  // 001463C4 mov [eax], edi
    CallAt(c, 0x0045B780, 0x001463CB);  // 001463C6 call 0x0045B780
    c.esp = c.esp + 0x20u;  // 001463CB add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 001463CE lea ecx, [esp+0x20]
    W8(c.esp + 0xA4u, uint8_t(0x0u));  // 001463D2 mov byte ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011D640, 0x001463DF);  // 001463DA call 0x0011D640
loc_001463DF:
    Push(c, c.ebp);  // 001463DF push ebp
    CallAt(c, R32(0x922540u), 0x001463E6);  // 001463E0 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 001463E6 add esp, 0x04
    ua = c.ebx;
    W32(c.esp + 0xA4u, 0xFFFFFFFFu);  // 001463EB mov dword ptr [esp+0xA4], 0xFFFFFFFF
    if (ua != 0) {  // 001463F6 jz 0x00146401
        Push(c, c.ebx);  // 001463F8 push ebx
        CallAt(c, 0x002F5E10, 0x001463FE);  // 001463F9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001463FE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x9Cu);  // 00146401 mov ecx, [esp+0x9C]
    c.edi = Pop(c);  // 00146408 pop edi
    c.esi = Pop(c);  // 00146409 pop esi
    c.ebp = Pop(c);  // 0014640A pop ebp
    W32(c.fs_base, c.ecx);  // 0014640B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00146412 pop ebx
    c.esp = c.esp + 0x98u;  // 00146413 add esp, 0x98
    return Ret(c);  // 00146419 ret
}

// Bro__load_gmi__main (00148D10): the common part of every level's load: the globals registered, the map's own settings (BroScr_SetupLevelInfo by mapname), the sound aliases, the common threads started, the player's health by g_gameskill, the friendly chain triggers (trigger_friendlychain) gathered, and the player's state reset
void Bro__load_gmi__main(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00148D10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00148D16 push 0xFFFFFFFF
    Push(c, 0x36CADEu);  // 00148D18 push 0x36CADE
    Push(c, c.eax);  // 00148D1D push eax
    W32(c.fs_base, c.esp);  // 00148D1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00148D25 sub esp, 0x48
    Push(c, c.ebx);  // 00148D28 push ebx
    Push(c, c.esi);  // 00148D29 push esi
    Push(c, c.edi);  // 00148D2A push edi
    CallAt(c, 0x00120B80, 0x00148D30);  // 00148D2B call 0x00120B80
    c.eax = R32(0x922EE0u);  // 00148D30 mov eax, [0x00922EE0]
    c.ecx = R32(0x922EECu);  // 00148D35 mov ecx, [0x00922EEC]
    W32(c.eax + 0x7F8u, c.ecx);  // 00148D3B mov [eax+0x7F8], ecx
    c.edx = R32(0x922EE0u);  // 00148D41 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 00148D47 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00148D4D push eax
    CallAt(c, 0x0011DB20, 0x00148D53);  // 00148D4E call 0x0011DB20
    c.esi = c.eax;  // 00148D53 mov esi, eax
    c.ebx = 0u;  // 00148D55 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00148D57 add esp, 0x04
    if (c.esi == c.ebx) {  // 00148D5C jnz 0x00148D63
        c.esi = 0x922E94u;  // 00148D5E mov esi, 0x922E94
    }
    Push(c, 0x2EECEFB8u);  // 00148D63 push 0x2EECEFB8
    c.ecx = c.esi;  // 00148D68 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00148D6F);  // 00148D6A call 0x0011DB70
    if (c.eax == c.ebx) {  // 00148D71 jnz 0x00148D8D
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00148D73 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00148D78 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 00148D7C mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00148D80 push ecx
        Push(c, 0x2EECEFB8u);  // 00148D81 push 0x2EECEFB8
        c.ecx = c.esi;  // 00148D86 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00148D8D);  // 00148D88 call 0x0011EA10
    }
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 00148D8D mov byte ptr [eax], bl
    c.esi = R32(0x922EECu);  // 00148D8F mov esi, [0x00922EEC]
    Push(c, 0xCu);  // 00148D95 push 0x0C
    CallAt(c, R32(0x922928u), 0x00148D9D);  // 00148D97 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00148D9D add esp, 0x04
    if (c.eax != c.ebx) {  // 00148DA2 jz 0x00148DB6
        W32(c.eax, 0x7F5BA0u);  // 00148DA4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x137C50u);  // 00148DAA mov dword ptr [eax+0x04], 0x137C50
        W32(c.eax + 0x8u, c.esi);  // 00148DB1 mov [eax+0x08], esi
        goto loc_00148DB8;  // 00148DB4 jmp 0x00148DB8
    }
    c.eax = 0u;  // 00148DB6 xor eax, eax
loc_00148DB8:
    Push(c, c.ebx);  // 00148DB8 push ebx
    Push(c, c.eax);  // 00148DB9 push eax
    Push(c, c.esi);  // 00148DBA push esi
    Push(c, c.ebx);  // 00148DBB push ebx
    Push(c, c.ebx);  // 00148DBC push ebx
    Push(c, c.ebx);  // 00148DBD push ebx
    CallAt(c, R32(0x92216Cu), 0x00148DC4);  // 00148DBE call [0x0092216C]
    c.edx = R32(0x922EE0u);  // 00148DC4 mov edx, [0x00922EE0]
    c.esp = c.esp + 0x18u;  // 00148DCA add esp, 0x18
    Push(c, c.ebx);  // 00148DCD push ebx
    c.ecx = c.esp + 0x14u;  // 00148DCE lea ecx, [esp+0x14]
    W8(c.edx + 0x354u, uint8_t(0x1u));  // 00148DD2 mov byte ptr [edx+0x354], 0x01
    CallAt(c, 0x0011D5D0, 0x00148DDE);  // 00148DD9 call 0x0011D5D0
    c.eax = c.esp + 0x10u;  // 00148DDE lea eax, [esp+0x10]
    Push(c, c.eax);  // 00148DE2 push eax
    W32(c.esp + 0x60u, c.ebx);  // 00148DE3 mov [esp+0x60], ebx
    CallAt(c, R32(0x9223CCu), 0x00148DED);  // 00148DE7 call [0x009223CC]
    c.ecx = c.esp + 0x14u;  // 00148DED lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00148DF1 push ecx
    c.edx = c.esp + 0x1Cu;  // 00148DF2 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00148DF6 push edx
    CallAt(c, 0x0011D8B0, 0x00148DFC);  // 00148DF7 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00148DFC mov eax, [eax]
    c.ecx = R32(0x922EE0u);  // 00148DFE mov ecx, [0x00922EE0]
    W32(c.ecx + 0x84u, c.eax);  // 00148E04 mov [ecx+0x84], eax
    c.eax = R32(0x922EE0u);  // 00148E0A mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x1C4u);  // 00148E0F mov ecx, [eax+0x1C4]
    c.esp = c.esp + 0xCu;  // 00148E15 add esp, 0x0C
    if (c.ecx == c.ebx) {  // 00148E1A jnz 0x00148E57
        c.edx = c.esp + 0x14u;  // 00148E1C lea edx, [esp+0x14]
        Push(c, 0x835230u);  // 00148E20 push 0x835230
        Push(c, c.edx);  // 00148E25 push edx
        CallAt(c, 0x0011A6B0, 0x00148E2B);  // 00148E26 call 0x0011A6B0
        c.esp = c.esp + 0x8u;  // 00148E2B add esp, 0x08
        c.ecx = R32(0x922EE0u);  // 00148E2E mov ecx, [0x00922EE0]
        Push(c, c.eax);  // 00148E34 push eax
        c.ecx = c.ecx + 0x1C4u;  // 00148E35 add ecx, 0x1C4
        W8(c.esp + 0x60u, uint8_t(0x1u));  // 00148E3B mov byte ptr [esp+0x60], 0x01
        CallAt(c, 0x0011D600, 0x00148E45);  // 00148E40 call 0x0011D600
        c.ecx = c.esp + 0x14u;  // 00148E45 lea ecx, [esp+0x14]
        W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00148E49 mov byte ptr [esp+0x5C], bl
        CallAt(c, 0x0011D640, 0x00148E52);  // 00148E4D call 0x0011D640
        c.eax = R32(0x922EE0u);  // 00148E52 mov eax, [0x00922EE0]
    }
    if (c.eax != c.ebx) {  // 00148E59 jz 0x00148E60
        c.ecx = c.eax + 0x4u;  // 00148E5B lea ecx, [eax+0x04]
        goto loc_00148E62;  // 00148E5E jmp 0x00148E62
    }
    c.ecx = 0u;  // 00148E60 xor ecx, ecx
loc_00148E62:
    Push(c, c.ecx);  // 00148E62 push ecx
    c.ecx = R32(c.ecx);  // 00148E63 mov ecx, [ecx]
    c.eax = c.esp;  // 00148E65 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00148E67 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00148E6B mov [eax], ecx
    CallAt(c, 0x00126A30, 0x00148E72);  // 00148E6D call 0x00126A30
    c.eax = R32(0x922EE0u);  // 00148E72 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 00148E77 add esp, 0x04
    if (c.eax != c.ebx) {  // 00148E7C jz 0x00148E83
        c.eax = c.eax + 0x4u;  // 00148E7E add eax, 0x04
        goto loc_00148E85;  // 00148E81 jmp 0x00148E85
    }
    c.eax = 0u;  // 00148E83 xor eax, eax
loc_00148E85:
    c.esi = R32(c.eax);  // 00148E85 mov esi, [eax]
    Push(c, 0xCu);  // 00148E87 push 0x0C
    CallAt(c, R32(0x922928u), 0x00148E8F);  // 00148E89 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00148E8F add esp, 0x04
    if (c.eax != c.ebx) {  // 00148E94 jz 0x00148EA8
        W32(c.eax, 0x7F5BA0u);  // 00148E96 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x122040u);  // 00148E9C mov dword ptr [eax+0x04], 0x122040
        W32(c.eax + 0x8u, c.esi);  // 00148EA3 mov [eax+0x08], esi
        goto loc_00148EAA;  // 00148EA6 jmp 0x00148EAA
    }
    c.eax = 0u;  // 00148EA8 xor eax, eax
loc_00148EAA:
    Push(c, c.ebx);  // 00148EAA push ebx
    Push(c, c.eax);  // 00148EAB push eax
    Push(c, c.esi);  // 00148EAC push esi
    Push(c, c.ebx);  // 00148EAD push ebx
    Push(c, c.ebx);  // 00148EAE push ebx
    Push(c, c.ebx);  // 00148EAF push ebx
    CallAt(c, R32(0x92216Cu), 0x00148EB6);  // 00148EB0 call [0x0092216C]
    c.eax = R32(0x922EE0u);  // 00148EB6 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x18u;  // 00148EBB add esp, 0x18
    if (c.eax != c.ebx) {  // 00148EC0 jz 0x00148EC7
        c.ecx = c.eax + 0x4u;  // 00148EC2 lea ecx, [eax+0x04]
        goto loc_00148EC9;  // 00148EC5 jmp 0x00148EC9
    }
    c.ecx = 0u;  // 00148EC7 xor ecx, ecx
loc_00148EC9:
    c.edx = R32(c.ecx);  // 00148EC9 mov edx, [ecx]
    Push(c, c.ecx);  // 00148ECB push ecx
    c.eax = c.esp;  // 00148ECC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00148ECE mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00148ED2 mov [eax], edx
    CallAt(c, 0x00121ED0, 0x00148ED9);  // 00148ED4 call 0x00121ED0
    c.eax = R32(0x922EE0u);  // 00148ED9 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 00148EDE add esp, 0x04
    if (c.eax != c.ebx) {  // 00148EE3 jz 0x00148EEA
        c.eax = c.eax + 0x4u;  // 00148EE5 add eax, 0x04
        goto loc_00148EEC;  // 00148EE8 jmp 0x00148EEC
    }
    c.eax = 0u;  // 00148EEA xor eax, eax
loc_00148EEC:
    c.esi = R32(c.eax);  // 00148EEC mov esi, [eax]
    Push(c, 0xCu);  // 00148EEE push 0x0C
    CallAt(c, R32(0x922928u), 0x00148EF6);  // 00148EF0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00148EF6 add esp, 0x04
    if (c.eax != c.ebx) {  // 00148EFB jz 0x00148F0F
        W32(c.eax, 0x7F5BA0u);  // 00148EFD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1373B0u);  // 00148F03 mov dword ptr [eax+0x04], 0x1373B0
        W32(c.eax + 0x8u, c.esi);  // 00148F0A mov [eax+0x08], esi
        goto loc_00148F11;  // 00148F0D jmp 0x00148F11
    }
    c.eax = 0u;  // 00148F0F xor eax, eax
loc_00148F11:
    Push(c, c.ebx);  // 00148F11 push ebx
    Push(c, c.eax);  // 00148F12 push eax
    Push(c, c.esi);  // 00148F13 push esi
    Push(c, c.ebx);  // 00148F14 push ebx
    Push(c, c.ebx);  // 00148F15 push ebx
    Push(c, c.ebx);  // 00148F16 push ebx
    CallAt(c, R32(0x922168u), 0x00148F1D);  // 00148F17 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 00148F1D add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x00148F26);  // 00148F20 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 00148F28 jz 0x00148F33
        Push(c, c.ebx);  // 00148F2A push ebx
        CallAt(c, 0x0011E540, 0x00148F30);  // 00148F2B call 0x0011E540
        c.esp = c.esp + 0x4u;  // 00148F30 add esp, 0x04
    }
    c.eax = c.esp + 0x14u;  // 00148F33 lea eax, [esp+0x14]
    Push(c, 0x832FECu);  // 00148F37 push 0x832FEC
    Push(c, c.eax);  // 00148F3C push eax
    CallAt(c, 0x0011A6B0, 0x00148F42);  // 00148F3D call 0x0011A6B0
    Push(c, 0x8398E0u);  // 00148F42 push 0x8398E0
    Push(c, c.eax);  // 00148F47 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00148F48 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011D7C0, 0x00148F52);  // 00148F4D call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00148F52 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00148F55 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 00148F59 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00148F5D mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00148F66);  // 00148F61 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) != (c.ebx & 0xFF)) {  // 00148F6A jz 0x00148F81
        c.ecx = R32(0x922EECu);  // 00148F6C mov ecx, [0x00922EEC]
        Push(c, 0x3F800000u);  // 00148F72 push 0x3F800000
        Push(c, c.ecx);  // 00148F77 push ecx
        CallAt(c, R32(0x922554u), 0x00148F7E);  // 00148F78 call [0x00922554]
        c.esp = c.esp + 0x8u;  // 00148F7E add esp, 0x08
    }
    c.eax = R32(0x922EE0u);  // 00148F81 mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 00148F88 jz 0x00148F8F
        c.eax = c.eax + 0x4u;  // 00148F8A add eax, 0x04
        goto loc_00148F91;  // 00148F8D jmp 0x00148F91
    }
    c.eax = 0u;  // 00148F8F xor eax, eax
loc_00148F91:
    c.esi = R32(c.eax);  // 00148F91 mov esi, [eax]
    Push(c, 0xCu);  // 00148F93 push 0x0C
    CallAt(c, R32(0x922928u), 0x00148F9B);  // 00148F95 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00148F9B add esp, 0x04
    if (c.eax != c.ebx) {  // 00148FA0 jz 0x00148FB4
        W32(c.eax, 0x7F5BA0u);  // 00148FA2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x142800u);  // 00148FA8 mov dword ptr [eax+0x04], 0x142800
        W32(c.eax + 0x8u, c.esi);  // 00148FAF mov [eax+0x08], esi
        goto loc_00148FB6;  // 00148FB2 jmp 0x00148FB6
    }
    c.eax = 0u;  // 00148FB4 xor eax, eax
loc_00148FB6:
    Push(c, c.ebx);  // 00148FB6 push ebx
    Push(c, c.eax);  // 00148FB7 push eax
    Push(c, c.esi);  // 00148FB8 push esi
    Push(c, c.ebx);  // 00148FB9 push ebx
    Push(c, c.ebx);  // 00148FBA push ebx
    Push(c, c.ebx);  // 00148FBB push ebx
    CallAt(c, R32(0x92216Cu), 0x00148FC2);  // 00148FBC call [0x0092216C]
    W32(c.esp + 0x30u, c.ebx);  // 00148FC2 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00148FC6 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 00148FCA mov [esp+0x38], ebx
    c.edx = c.esp + 0x30u;  // 00148FCE lea edx, [esp+0x30]
    Push(c, c.edx);  // 00148FD2 push edx
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00148FD3 mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x9223D4u), 0x00148FDE);  // 00148FD8 call [0x009223D4]
    c.ecx = R32(c.esp + 0x3Cu);  // 00148FDE mov ecx, [esp+0x3C]
    c.eax = 0u;  // 00148FE2 xor eax, eax
    c.esp = c.esp + 0x1Cu;  // 00148FE4 add esp, 0x1C
    c.esi = 0u;  // 00148FE7 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 00148FEB setnle al
    if (c.eax == c.ebx) goto loc_0014904A;  // 00148FF0 jz 0x0014904A
loc_00148FF2:
    if (c.esi < c.ecx) {  // 00148FF4 jnb 0x00148FFF
        c.eax = R32(c.esp + 0x18u);  // 00148FF6 mov eax, [esp+0x18]
        c.edi = c.eax + c.esi * 4;  // 00148FFA lea edi, [eax+esi*4]
        goto loc_00149017;  // 00148FFD jmp 0x00149017
    }
    c.eax = c.esi + 0x1u;  // 00148FFF lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00149002 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00149005 push ecx
    Push(c, c.eax);  // 00149006 push eax
    c.ecx = c.esp + 0x20u;  // 00149007 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00149010);  // 0014900B call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00149010 mov edx, [esp+0x18]
    c.edi = c.edx + c.esi * 4;  // 00149014 lea edi, [edx+esi*4]
loc_00149017:
    c.eax = c.esp + 0x14u;  // 00149017 lea eax, [esp+0x14]
    Push(c, 0x7FF4E0u);  // 0014901B push 0x7FF4E0
    Push(c, c.eax);  // 00149020 push eax
    CallAt(c, 0x0011D890, 0x00149026);  // 00149021 call 0x0011D890
    c.eax = R32(c.eax);  // 00149026 mov eax, [eax]
    c.ecx = R32(c.edi);  // 00149028 mov ecx, [edi]
    Push(c, c.eax);  // 0014902A push eax
    Push(c, 0xCE270885u);  // 0014902B push 0xCE270885
    Push(c, c.ecx);  // 00149030 push ecx
    CallAt(c, R32(0x9221BCu), 0x00149037);  // 00149031 call [0x009221BC]
    c.ecx = R32(c.esp + 0x34u);  // 00149037 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 0014903B add esp, 0x14
    c.esi = c.esi + 1u;  // 0014903E inc esi
    c.eax = 0u;  // 0014903F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 00149043 setl al
    if (c.eax != c.ebx) goto loc_00148FF2;  // 00149048 jnz 0x00148FF2
loc_0014904A:
    W32(c.esp + 0x24u, c.ebx);  // 0014904A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0014904E mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 00149052 mov [esp+0x2C], ebx
    Push(c, 0x839E3Cu);  // 00149056 push 0x839E3C
    c.ecx = c.esp + 0x18u;  // 0014905B lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0014905F mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011EB50, 0x00149069);  // 00149064 call 0x0011EB50
    Push(c, c.ebx);  // 00149069 push ebx
    c.ecx = c.esp + 0x28u;  // 0014906A lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0014906E push ecx
    c.eax = 0xA106E9BDu;  // 0014906F mov eax, 0xA106E9BD
    Push(c, c.eax);  // 00149074 push eax
    c.edx = c.esp + 0x20u;  // 00149075 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00149079 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0014907A mov byte ptr [esp+0x6C], 0x05
    CallAt(c, 0x0011F5D0, 0x00149084);  // 0014907F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00149084 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00149087 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0014908B mov byte ptr [esp+0x5C], 0x04
    CallAt(c, 0x0011D640, 0x00149095);  // 00149090 call 0x0011D640
    W32(c.esp + 0x30u, c.ebx);  // 00149095 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00149099 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 0014909D mov [esp+0x38], ebx
    W32(c.esp + 0x3Cu, c.ebx);  // 001490A1 mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 001490A5 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 001490A9 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 001490AD mov [esp+0x48], ebx
    W32(c.esp + 0x4Cu, c.ebx);  // 001490B1 mov [esp+0x4C], ebx
    W32(c.esp + 0x50u, c.ebx);  // 001490B5 mov [esp+0x50], ebx
    c.eax = R32(0x922EE0u);  // 001490B9 mov eax, [0x00922EE0]
    W32(c.eax + 0x194u, c.ebx);  // 001490BE mov [eax+0x194], ebx
    c.eax = R32(0x922EE0u);  // 001490C4 mov eax, [0x00922EE0]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 001490CB mov byte ptr [esp+0x5C], 0x08
    if (ua != ub) {  // 001490D0 jz 0x001490D7
        c.ecx = c.eax + 0x4u;  // 001490D2 lea ecx, [eax+0x04]
        goto loc_001490D9;  // 001490D5 jmp 0x001490D9
    }
    c.ecx = 0u;  // 001490D7 xor ecx, ecx
loc_001490D9:
    Push(c, c.ecx);  // 001490D9 push ecx
    c.ecx = R32(c.ecx);  // 001490DA mov ecx, [ecx]
    c.eax = c.esp;  // 001490DC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 001490DE mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 001490E2 mov [eax], ecx
    CallAt(c, 0x00181B10, 0x001490E9);  // 001490E4 call 0x00181B10
    c.edx = c.esp + 0x18u;  // 001490E9 lea edx, [esp+0x18]
    Push(c, 0x82355Cu);  // 001490ED push 0x82355C
    Push(c, c.edx);  // 001490F2 push edx
    CallAt(c, 0x0011A6B0, 0x001490F8);  // 001490F3 call 0x0011A6B0
    Push(c, 0x82E058u);  // 001490F8 push 0x82E058
    Push(c, c.eax);  // 001490FD push eax
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 001490FE mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D7C0, 0x00149108);  // 00149103 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00149108 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0014910B lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 0014910F mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x5Cu, uint8_t(0x8u));  // 00149113 mov byte ptr [esp+0x5C], 0x08
    CallAt(c, 0x0011D640, 0x0014911D);  // 00149118 call 0x0011D640
    if (uint32_t(R8(c.esp + 0xFu)) == (c.ebx & 0xFF)) goto loc_00149167;  // 00149121 jz 0x00149167
    c.eax = R32(0x922EE0u);  // 00149123 mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 0014912A jz 0x00149131
        c.eax = c.eax + 0x4u;  // 0014912C add eax, 0x04
        goto loc_00149133;  // 0014912F jmp 0x00149133
    }
    c.eax = 0u;  // 00149131 xor eax, eax
loc_00149133:
    c.esi = R32(c.eax);  // 00149133 mov esi, [eax]
    Push(c, 0xCu);  // 00149135 push 0x0C
    CallAt(c, R32(0x922928u), 0x0014913D);  // 00149137 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0014913D add esp, 0x04
    if (c.eax != c.ebx) {  // 00149142 jz 0x00149156
        W32(c.eax, 0x7F5BA0u);  // 00149144 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x138230u);  // 0014914A mov dword ptr [eax+0x04], 0x138230
        W32(c.eax + 0x8u, c.esi);  // 00149151 mov [eax+0x08], esi
        goto loc_00149158;  // 00149154 jmp 0x00149158
    }
    c.eax = 0u;  // 00149156 xor eax, eax
loc_00149158:
    Push(c, c.ebx);  // 00149158 push ebx
    Push(c, c.eax);  // 00149159 push eax
    Push(c, c.esi);  // 0014915A push esi
    Push(c, c.ebx);  // 0014915B push ebx
    Push(c, c.ebx);  // 0014915C push ebx
    Push(c, c.ebx);  // 0014915D push ebx
    CallAt(c, R32(0x92216Cu), 0x00149164);  // 0014915E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00149164 add esp, 0x18
loc_00149167:
    c.eax = R32(0x922EE0u);  // 00149167 mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 0014916E jz 0x00149175
        c.eax = c.eax + 0x4u;  // 00149170 add eax, 0x04
        goto loc_00149177;  // 00149173 jmp 0x00149177
    }
    c.eax = 0u;  // 00149175 xor eax, eax
loc_00149177:
    c.esi = R32(c.eax);  // 00149177 mov esi, [eax]
    Push(c, 0xCu);  // 00149179 push 0x0C
    CallAt(c, R32(0x922928u), 0x00149181);  // 0014917B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00149181 add esp, 0x04
    if (c.eax != c.ebx) {  // 00149186 jz 0x0014919A
        W32(c.eax, 0x7F5BA0u);  // 00149188 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B60C0u);  // 0014918E mov dword ptr [eax+0x04], 0x1B60C0
        W32(c.eax + 0x8u, c.esi);  // 00149195 mov [eax+0x08], esi
        goto loc_0014919C;  // 00149198 jmp 0x0014919C
    }
    c.eax = 0u;  // 0014919A xor eax, eax
loc_0014919C:
    Push(c, c.ebx);  // 0014919C push ebx
    Push(c, c.eax);  // 0014919D push eax
    Push(c, c.esi);  // 0014919E push esi
    Push(c, c.ebx);  // 0014919F push ebx
    Push(c, c.ebx);  // 001491A0 push ebx
    Push(c, c.ebx);  // 001491A1 push ebx
    CallAt(c, R32(0x92216Cu), 0x001491A8);  // 001491A2 call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 001491A8 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 001491AC add esp, 0x18
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 001491B1 mov byte ptr [esp+0x5C], 0x03
    if (ua != ub) {  // 001491B6 jz 0x001491C1
        Push(c, c.eax);  // 001491B8 push eax
        CallAt(c, 0x002F5E10, 0x001491BE);  // 001491B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001491BE add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 001491C1 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 001491C7 mov byte ptr [esp+0x5C], bl
    if (ua != ub) {  // 001491CB jz 0x001491D6
        Push(c, c.eax);  // 001491CD push eax
        CallAt(c, 0x002F5E10, 0x001491D3);  // 001491CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001491D3 add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 001491D6 lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 001491DA mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001491E7);  // 001491E2 call 0x0011D640
    c.ecx = R32(c.esp + 0x54u);  // 001491E7 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 001491EB pop edi
    c.esi = Pop(c);  // 001491EC pop esi
    W32(c.fs_base, c.ecx);  // 001491ED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001491F4 pop ebx
    c.esp = c.esp + 0x54u;  // 001491F5 add esp, 0x54
    return Ret(c);  // 001491F8 ret
}

// BroScr_PlaneSpawnWingTurrets (001529C0): (a plane) a plane's two wing guns made unless it is noturrets: two misc_turret entities (stuka_wing_turret or, for the others, me109_wing_turret_nosound; the model v_p47_guns on some levels) put at tag_gunLeft and tag_gunRight and linked to them, kept on the plane under two keys, and the threads that use them started
void BroScr_PlaneSpawnWingTurrets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001529C0 push 0xFFFFFFFF
    Push(c, 0x36D295u);  // 001529C2 push 0x36D295
    c.eax = R32(c.fs_base);  // 001529C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001529CD push eax
    W32(c.fs_base, c.esp);  // 001529CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 001529D5 sub esp, 0x34
    Push(c, c.ebx);  // 001529D8 push ebx
    Push(c, c.ebp);  // 001529D9 push ebp
    c.ebp = 0u;  // 001529DA xor ebp, ebp
    W32(c.esp + 0x8u, c.ebp);  // 001529DC mov [esp+0x08], ebp
    c.eax = R32(c.esp + 0x54u);  // 001529E0 mov eax, [esp+0x54]
    ua = c.eax; ub = R32(0x922EC0u);
    Push(c, c.esi);  // 001529EA push esi
    c.esi = R32(c.esp + 0x50u);  // 001529EB mov esi, [esp+0x50]
    Push(c, c.edi);  // 001529EF push edi
    if (ua != ub) {  // 001529F0 jz 0x001529FF
        Push(c, c.eax);  // 001529F2 push eax
        Push(c, c.esi);  // 001529F3 push esi
        CallAt(c, R32(0x922B94u), 0x001529FA);  // 001529F4 call [0x00922B94]
        c.esp = c.esp + 0x8u;  // 001529FA add esp, 0x08
        goto loc_00152A3D;  // 001529FD jmp 0x00152A3D
    }
    Push(c, 0x12Cu);  // 001529FF push 0x12C
    Push(c, c.esi);  // 00152A04 push esi
    CallAt(c, R32(0x922B94u), 0x00152A0B);  // 00152A05 call [0x00922B94]
    Push(c, 0xCu);  // 00152A0B push 0x0C
    CallAt(c, R32(0x922928u), 0x00152A13);  // 00152A0D call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00152A13 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00152A18 jz 0x00152A2C
        W32(c.eax, 0x7F5BA0u);  // 00152A1A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13EB00u);  // 00152A20 mov dword ptr [eax+0x04], 0x13EB00
        W32(c.eax + 0x8u, c.esi);  // 00152A27 mov [eax+0x08], esi
        goto loc_00152A2E;  // 00152A2A jmp 0x00152A2E
    }
    c.eax = 0u;  // 00152A2C xor eax, eax
loc_00152A2E:
    Push(c, c.ebp);  // 00152A2E push ebp
    Push(c, c.eax);  // 00152A2F push eax
    Push(c, c.esi);  // 00152A30 push esi
    Push(c, c.ebp);  // 00152A31 push ebp
    Push(c, c.ebp);  // 00152A32 push ebp
    Push(c, c.ebp);  // 00152A33 push ebp
    CallAt(c, R32(0x92216Cu), 0x00152A3A);  // 00152A34 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00152A3A add esp, 0x18
loc_00152A3D:
    Push(c, 0xCu);  // 00152A3D push 0x0C
    CallAt(c, R32(0x922928u), 0x00152A45);  // 00152A3F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00152A45 add esp, 0x04
    if (c.eax != c.ebp) {  // 00152A4A jz 0x00152A5E
        W32(c.eax, 0x7F5BA0u);  // 00152A4C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14CA20u);  // 00152A52 mov dword ptr [eax+0x04], 0x14CA20
        W32(c.eax + 0x8u, c.esi);  // 00152A59 mov [eax+0x08], esi
        goto loc_00152A60;  // 00152A5C jmp 0x00152A60
    }
    c.eax = 0u;  // 00152A5E xor eax, eax
loc_00152A60:
    Push(c, c.ebp);  // 00152A60 push ebp
    Push(c, c.eax);  // 00152A61 push eax
    Push(c, c.esi);  // 00152A62 push esi
    Push(c, c.ebp);  // 00152A63 push ebp
    Push(c, c.ebp);  // 00152A64 push ebp
    Push(c, c.ebp);  // 00152A65 push ebp
    CallAt(c, R32(0x92216Cu), 0x00152A6C);  // 00152A66 call [0x0092216C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x78u)));  // 00152A6C mov al, byte ptr [esp+0x78]
    c.esp = c.esp + 0x18u;  // 00152A70 add esp, 0x18
    if ((c.eax & 0xFF) == 0) goto loc_00152AAE;  // 00152A75 jz 0x00152AAE
    Push(c, 0xCu);  // 00152A77 push 0x0C
    CallAt(c, R32(0x922928u), 0x00152A7F);  // 00152A79 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00152A7F add esp, 0x04
    if (c.eax != c.ebp) {  // 00152A84 jz 0x00152A98
        W32(c.eax, 0x7F5BA0u);  // 00152A86 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x14CBF0u);  // 00152A8C mov dword ptr [eax+0x04], 0x14CBF0
        W32(c.eax + 0x8u, c.esi);  // 00152A93 mov [eax+0x08], esi
        goto loc_00152A9A;  // 00152A96 jmp 0x00152A9A
    }
    c.eax = 0u;  // 00152A98 xor eax, eax
loc_00152A9A:
    Push(c, c.eax);  // 00152A9A push eax
    Push(c, 0x485DE552u);  // 00152A9B push 0x485DE552
    Push(c, c.esi);  // 00152AA0 push esi
    Push(c, c.esi);  // 00152AA1 push esi
    Push(c, c.ebp);  // 00152AA2 push ebp
    Push(c, c.ebp);  // 00152AA3 push ebp
    Push(c, c.ebp);  // 00152AA4 push ebp
    CallAt(c, R32(0x922170u), 0x00152AAB);  // 00152AA5 call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 00152AAB add esp, 0x1C
loc_00152AAE:
    Push(c, c.esi);  // 00152AAE push esi
    CallAt(c, 0x0011DB20, 0x00152AB4);  // 00152AAF call 0x0011DB20
    c.edi = c.eax;  // 00152AB4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00152AB6 add esp, 0x04
    if (c.edi == c.ebp) {  // 00152ABB jnz 0x00152AC2
        c.edi = 0x922E94u;  // 00152ABD mov edi, 0x922E94
    }
    Push(c, 0x4AF51227u);  // 00152AC2 push 0x4AF51227
    c.ecx = c.edi;  // 00152AC7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152ACE);  // 00152AC9 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00152AD0 jnz 0x00152AE4
        c.eax = R32(0x922EC0u);  // 00152AD2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00152AD7 push eax
        Push(c, 0x4AF51227u);  // 00152AD8 push 0x4AF51227
        c.ecx = c.edi;  // 00152ADD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152AE4);  // 00152ADF call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x58u);  // 00152AE4 mov edi, [esp+0x58]
    W32(c.eax, c.ebp);  // 00152AE8 mov [eax], ebp
    if (c.edi == R32(0x922EC0u)) goto loc_00152B27;  // 00152AF0 jz 0x00152B27
    Push(c, 0x10u);  // 00152AF2 push 0x10
    CallAt(c, R32(0x922928u), 0x00152AFA);  // 00152AF4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00152AFA add esp, 0x04
    if (c.eax != c.ebp) {  // 00152AFF jz 0x00152B16
        W32(c.eax, 0x7F4A1Cu);  // 00152B01 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1522E0u);  // 00152B07 mov dword ptr [eax+0x04], 0x1522E0
        W32(c.eax + 0x8u, c.esi);  // 00152B0E mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00152B11 mov [eax+0x0C], edi
        goto loc_00152B18;  // 00152B14 jmp 0x00152B18
    }
    c.eax = 0u;  // 00152B16 xor eax, eax
loc_00152B18:
    Push(c, c.ebp);  // 00152B18 push ebp
    Push(c, c.eax);  // 00152B19 push eax
    Push(c, c.esi);  // 00152B1A push esi
    Push(c, c.ebp);  // 00152B1B push ebp
    Push(c, c.ebp);  // 00152B1C push ebp
    Push(c, c.ebp);  // 00152B1D push ebp
    CallAt(c, R32(0x92216Cu), 0x00152B24);  // 00152B1E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00152B24 add esp, 0x18
loc_00152B27:
    c.eax = c.esp + 0x58u;  // 00152B27 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00152B2B push eax
    c.ecx = c.esp + 0x58u;  // 00152B2C lea ecx, [esp+0x58]
    CallAt(c, 0x0011A0D0, 0x00152B35);  // 00152B30 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ebx = 0x1u;  // 00152B37 mov ebx, 0x01
    W32(c.esp + 0x4Cu, c.ebp);  // 00152B3C mov [esp+0x4C], ebp
    W32(c.esp + 0x10u, c.ebx);  // 00152B40 mov [esp+0x10], ebx
    if (ua != ub) {  // 00152B44 jz 0x00152B78
        c.ecx = c.esp + 0x5Cu;  // 00152B46 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00152B4A push ecx
        c.ecx = c.esp + 0x58u;  // 00152B4B lea ecx, [esp+0x58]
        CallAt(c, 0x0011A0D0, 0x00152B54);  // 00152B4F call 0x0011A0D0
        W32(c.esp + 0x4Cu, c.ebx);  // 00152B54 mov [esp+0x4C], ebx
        Push(c, 0x7F60B4u);  // 00152B58 push 0x7F60B4
        c.ebx = 0x3u;  // 00152B5D mov ebx, 0x03
        Push(c, c.eax);  // 00152B62 push eax
        W32(c.esp + 0x18u, c.ebx);  // 00152B63 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x00152B6C);  // 00152B67 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00152B6C add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x54u, uint8_t(0x1u));  // 00152B71 mov byte ptr [esp+0x54], 0x01
        if (ua != 0) goto loc_00152B7D;  // 00152B76 jnz 0x00152B7D
    }
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 00152B78 mov byte ptr [esp+0x54], 0x00
loc_00152B7D:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x4Cu, c.ebp);  // 00152B80 mov [esp+0x4C], ebp
    if ((ua & ub) != 0) {  // 00152B84 jz 0x00152B96
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00152B86 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x5Cu;  // 00152B89 lea ecx, [esp+0x5C]
        W32(c.esp + 0x10u, c.ebx);  // 00152B8D mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x00152B96);  // 00152B91 call 0x0011D640
    }
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00152B96 or ebp, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x4Cu, c.ebp);  // 00152B9C mov [esp+0x4C], ebp
    if ((ua & ub) != 0) {  // 00152BA0 jz 0x00152BAB
        c.ecx = c.esp + 0x58u;  // 00152BA2 lea ecx, [esp+0x58]
        CallAt(c, 0x0011D640, 0x00152BAB);  // 00152BA6 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x54u)));  // 00152BAB mov al, byte ptr [esp+0x54]
    if ((c.eax & 0xFF) != 0) goto loc_001531FB;  // 00152BB1 jnz 0x001531FB
    Push(c, 0x824D84u);  // 00152BB7 push 0x824D84
    c.ecx = c.esp + 0x60u;  // 00152BBC lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x00152BC5);  // 00152BC0 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 00152BC5 push 0x839E8C
    c.ecx = c.esp + 0x58u;  // 00152BCA lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, 0x2u);  // 00152BCE mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x00152BDB);  // 00152BD6 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00152BDB xorps xmm0, xmm0
    Push(c, 0x0u);  // 00152BDE push 0x00
    c.edx = c.esp + 0x60u;  // 00152BE0 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00152BE4 push edx
    c.eax = c.esp + 0x1Cu;  // 00152BE5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00152BE9 push eax
    c.ecx = c.esp + 0x60u;  // 00152BEA lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00152BEE push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00152BEF mov byte ptr [esp+0x5C], 0x03
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00152BF4 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00152BFA movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00152C00 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922300u), 0x00152C0C);  // 00152C06 call [0x00922300]
    Push(c, c.esi);  // 00152C0C push esi
    c.ebx = c.eax;  // 00152C0D mov ebx, eax
    CallAt(c, 0x0011DB20, 0x00152C14);  // 00152C0F call 0x0011DB20
    c.edi = c.eax;  // 00152C14 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00152C16 add esp, 0x14
    if (c.edi == 0) {  // 00152C1B jnz 0x00152C22
        c.edi = 0x922E94u;  // 00152C1D mov edi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 00152C22 push 0xEF6522F9
    c.ecx = c.edi;  // 00152C27 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152C2E);  // 00152C29 call 0x0011DB70
    if (c.eax == 0) {  // 00152C30 jnz 0x00152C3F
        Push(c, c.eax);  // 00152C32 push eax
        Push(c, 0xEF6522F9u);  // 00152C33 push 0xEF6522F9
        c.ecx = c.edi;  // 00152C38 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152C3F);  // 00152C3A call 0x0011EA10
    }
    c.ecx = c.esp + 0x54u;  // 00152C3F lea ecx, [esp+0x54]
    W32(c.eax, c.ebx);  // 00152C43 mov [eax], ebx
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 00152C45 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x00152C4F);  // 00152C4A call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 00152C4F lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.ebp);  // 00152C53 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00152C5C);  // 00152C57 call 0x0011D640
    Push(c, 0x8057F0u);  // 00152C5C push 0x8057F0
    c.ecx = c.esp + 0x60u;  // 00152C61 lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x00152C6A);  // 00152C65 call 0x0011EB50
    Push(c, 0x839E8Cu);  // 00152C6A push 0x839E8C
    c.ecx = c.esp + 0x58u;  // 00152C6F lea ecx, [esp+0x58]
    W32(c.esp + 0x50u, 0x4u);  // 00152C73 mov dword ptr [esp+0x50], 0x04
    CallAt(c, 0x0011EB50, 0x00152C80);  // 00152C7B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00152C80 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00152C83 push 0x00
    c.edx = c.esp + 0x60u;  // 00152C85 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00152C89 push edx
    c.eax = c.esp + 0x1Cu;  // 00152C8A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00152C8E push eax
    c.ecx = c.esp + 0x60u;  // 00152C8F lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00152C93 push ecx
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00152C94 mov byte ptr [esp+0x5C], 0x05
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00152C99 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00152C9F movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00152CA5 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922300u), 0x00152CB1);  // 00152CAB call [0x00922300]
    Push(c, c.esi);  // 00152CB1 push esi
    c.ebx = c.eax;  // 00152CB2 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x00152CB9);  // 00152CB4 call 0x0011DB20
    c.edi = c.eax;  // 00152CB9 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00152CBB add esp, 0x14
    if (c.edi == 0) {  // 00152CC0 jnz 0x00152CC7
        c.edi = 0x922E94u;  // 00152CC2 mov edi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 00152CC7 push 0xEEAD8089
    c.ecx = c.edi;  // 00152CCC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152CD3);  // 00152CCE call 0x0011DB70
    if (c.eax == 0) {  // 00152CD5 jnz 0x00152CE4
        Push(c, c.eax);  // 00152CD7 push eax
        Push(c, 0xEEAD8089u);  // 00152CD8 push 0xEEAD8089
        c.ecx = c.edi;  // 00152CDD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152CE4);  // 00152CDF call 0x0011EA10
    }
    c.ecx = c.esp + 0x54u;  // 00152CE4 lea ecx, [esp+0x54]
    W32(c.eax, c.ebx);  // 00152CE8 mov [eax], ebx
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 00152CEA mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011D640, 0x00152CF4);  // 00152CEF call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 00152CF4 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, c.ebp);  // 00152CF8 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00152D01);  // 00152CFC call 0x0011D640
    Push(c, c.esi);  // 00152D01 push esi
    CallAt(c, 0x0011DB20, 0x00152D07);  // 00152D02 call 0x0011DB20
    c.edi = c.eax;  // 00152D07 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00152D09 add esp, 0x04
    if (c.edi == 0) {  // 00152D0E jnz 0x00152D15
        c.edi = 0x922E94u;  // 00152D10 mov edi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 00152D15 push 0xEF6522F9
    c.ecx = c.edi;  // 00152D1A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152D21);  // 00152D1C call 0x0011DB70
    if (c.eax == 0) {  // 00152D23 jnz 0x00152D32
        Push(c, c.eax);  // 00152D25 push eax
        Push(c, 0xEF6522F9u);  // 00152D26 push 0xEF6522F9
        c.ecx = c.edi;  // 00152D2B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152D32);  // 00152D2D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00152D32 mov eax, [eax]
    Push(c, 0xDC26D84Cu);  // 00152D34 push 0xDC26D84C
    Push(c, c.eax);  // 00152D39 push eax
    CallAt(c, R32(0x922584u), 0x00152D40);  // 00152D3A call [0x00922584]
    Push(c, c.esi);  // 00152D40 push esi
    CallAt(c, 0x0011DB20, 0x00152D46);  // 00152D41 call 0x0011DB20
    c.edi = c.eax;  // 00152D46 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00152D48 add esp, 0x0C
    if (c.edi == 0) {  // 00152D4D jnz 0x00152D54
        c.edi = 0x922E94u;  // 00152D4F mov edi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 00152D54 push 0xEEAD8089
    c.ecx = c.edi;  // 00152D59 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152D60);  // 00152D5B call 0x0011DB70
    if (c.eax == 0) {  // 00152D62 jnz 0x00152D71
        Push(c, c.eax);  // 00152D64 push eax
        Push(c, 0xEEAD8089u);  // 00152D65 push 0xEEAD8089
        c.ecx = c.edi;  // 00152D6A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152D71);  // 00152D6C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00152D71 mov eax, [eax]
    Push(c, 0xDC26D84Cu);  // 00152D73 push 0xDC26D84C
    Push(c, c.eax);  // 00152D78 push eax
    CallAt(c, R32(0x922584u), 0x00152D7F);  // 00152D79 call [0x00922584]
    c.eax = R32(0x922EE0u);  // 00152D7F mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x4B0u);  // 00152D84 mov ecx, [eax+0x4B0]
    c.eax = c.eax + 0x4B0u;  // 00152D8A add eax, 0x4B0
    c.esp = c.esp + 0x8u;  // 00152D8F add esp, 0x08
    c.edi = 0u;  // 00152D92 xor edi, edi
    if (c.ecx != 0) {  // 00152D96 jz 0x00152DA4
        Push(c, c.eax);  // 00152D98 push eax
        CallAt(c, R32(0x922494u), 0x00152D9F);  // 00152D99 call [0x00922494]
        c.esp = c.esp + 0x4u;  // 00152D9F add esp, 0x04
        c.edi = c.eax;  // 00152DA2 mov edi, eax
    }
    c.edx = R32(0x922EE0u);  // 00152DA4 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x4B0u);  // 00152DAA mov eax, [edx+0x4B0]
    ua = c.eax;
    c.ecx = c.esp + 0x54u;  // 00152DB2 lea ecx, [esp+0x54]
    Push(c, 0x824D78u);  // 00152DB6 push 0x824D78
    if (ua != 0) {  // 00152DBB jz 0x00152E1E
        CallAt(c, 0x0011EB50, 0x00152DC2);  // 00152DBD call 0x0011EB50
        Push(c, c.ecx);  // 00152DC2 push ecx
        c.eax = c.esp;  // 00152DC3 mov eax, esp
        W32(c.esp + 0x50u, 0x6u);  // 00152DC5 mov dword ptr [esp+0x50], 0x06
        W32(c.esp + 0x60u, c.esp);  // 00152DCD mov [esp+0x60], esp
        W32(c.eax, c.esi);  // 00152DD1 mov [eax], esi
        CallAt(c, 0x0012E160, 0x00152DD8);  // 00152DD3 call 0x0012E160
        c.eax = R32(c.eax);  // 00152DD8 mov eax, [eax]
        Push(c, c.edi);  // 00152DDA push edi
        c.ecx = c.esp + 0x5Cu;  // 00152DDB lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00152DDF push ecx
        Push(c, c.eax);  // 00152DE0 push eax
        CallAt(c, R32(0x922548u), 0x00152DE7);  // 00152DE1 call [0x00922548]
        c.esp = c.esp + 0x10u;  // 00152DE7 add esp, 0x10
        c.ecx = c.esp + 0x54u;  // 00152DEA lea ecx, [esp+0x54]
        W32(c.esp + 0x4Cu, c.ebp);  // 00152DEE mov [esp+0x4C], ebp
        CallAt(c, 0x0011D640, 0x00152DF7);  // 00152DF2 call 0x0011D640
        Push(c, 0x824D78u);  // 00152DF7 push 0x824D78
        c.ecx = c.esp + 0x58u;  // 00152DFC lea ecx, [esp+0x58]
        CallAt(c, 0x0011EB50, 0x00152E05);  // 00152E00 call 0x0011EB50
        Push(c, c.ecx);  // 00152E05 push ecx
        c.eax = c.esp;  // 00152E06 mov eax, esp
        W32(c.esp + 0x50u, 0x7u);  // 00152E08 mov dword ptr [esp+0x50], 0x07
        W32(c.esp + 0x60u, c.esp);  // 00152E10 mov [esp+0x60], esp
        W32(c.eax, c.esi);  // 00152E14 mov [eax], esi
        CallAt(c, 0x0012ED10, 0x00152E1B);  // 00152E16 call 0x0012ED10
        Push(c, c.edi);  // 00152E1B push edi
        goto loc_00152E7F;  // 00152E1C jmp 0x00152E7F
    }
    CallAt(c, 0x0011EB50, 0x00152E23);  // 00152E1E call 0x0011EB50
    Push(c, c.ecx);  // 00152E23 push ecx
    c.eax = c.esp;  // 00152E24 mov eax, esp
    W32(c.esp + 0x50u, 0x8u);  // 00152E26 mov dword ptr [esp+0x50], 0x08
    W32(c.esp + 0x60u, c.esp);  // 00152E2E mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 00152E32 mov [eax], esi
    CallAt(c, 0x0012E160, 0x00152E39);  // 00152E34 call 0x0012E160
    c.eax = R32(c.eax);  // 00152E39 mov eax, [eax]
    Push(c, 0x0u);  // 00152E3B push 0x00
    c.ecx = c.esp + 0x5Cu;  // 00152E3D lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00152E41 push ecx
    Push(c, c.eax);  // 00152E42 push eax
    CallAt(c, R32(0x922548u), 0x00152E49);  // 00152E43 call [0x00922548]
    c.esp = c.esp + 0x10u;  // 00152E49 add esp, 0x10
    c.ecx = c.esp + 0x54u;  // 00152E4C lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.ebp);  // 00152E50 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00152E59);  // 00152E54 call 0x0011D640
    Push(c, 0x824D78u);  // 00152E59 push 0x824D78
    c.ecx = c.esp + 0x58u;  // 00152E5E lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x00152E67);  // 00152E62 call 0x0011EB50
    Push(c, c.ecx);  // 00152E67 push ecx
    c.eax = c.esp;  // 00152E68 mov eax, esp
    W32(c.esp + 0x50u, 0x9u);  // 00152E6A mov dword ptr [esp+0x50], 0x09
    W32(c.esp + 0x60u, c.esp);  // 00152E72 mov [esp+0x60], esp
    W32(c.eax, c.esi);  // 00152E76 mov [eax], esi
    CallAt(c, 0x0012ED10, 0x00152E7D);  // 00152E78 call 0x0012ED10
    Push(c, 0x0u);  // 00152E7D push 0x00
loc_00152E7F:
    c.eax = R32(c.eax);  // 00152E7F mov eax, [eax]
    c.edx = c.esp + 0x5Cu;  // 00152E81 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00152E85 push edx
    Push(c, c.eax);  // 00152E86 push eax
    CallAt(c, R32(0x922548u), 0x00152E8D);  // 00152E87 call [0x00922548]
    c.ecx = c.esp + 0x64u;  // 00152E8D lea ecx, [esp+0x64]
    c.esp = c.esp + 0x10u;  // 00152E91 add esp, 0x10
    W32(c.esp + 0x4Cu, c.ebp);  // 00152E94 mov [esp+0x4C], ebp
    CallAt(c, 0x0011D640, 0x00152E9D);  // 00152E98 call 0x0011D640
    Push(c, 0x8057D4u);  // 00152E9D push 0x8057D4
    c.ecx = c.esp + 0x58u;  // 00152EA2 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x00152EAB);  // 00152EA6 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00152EAB movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x54u;  // 00152EB3 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00152EB7 push eax
    c.ecx = c.esp + 0x18u;  // 00152EB8 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00152EBC push ecx
    Push(c, c.esi);  // 00152EBD push esi
    W32(c.esp + 0x58u, 0xAu);  // 00152EBE mov dword ptr [esp+0x58], 0x0A
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00152EC6 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00152ECC movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00152ED2 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x00152EDE);  // 00152ED8 call [0x0092261C]
    c.edx = R32(c.esp + 0x28u);  // 00152EDE mov edx, [esp+0x28]
    c.ebx = R32(c.esp + 0x20u);  // 00152EE2 mov ebx, [esp+0x20]
    c.ebp = R32(c.esp + 0x24u);  // 00152EE6 mov ebp, [esp+0x24]
    Push(c, c.esi);  // 00152EEA push esi
    W32(c.esp + 0x50u, c.edx);  // 00152EEB mov [esp+0x50], edx
    CallAt(c, 0x0011DB20, 0x00152EF4);  // 00152EEF call 0x0011DB20
    c.edi = c.eax;  // 00152EF4 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00152EF6 add esp, 0x10
    if (c.edi == 0) {  // 00152EFB jnz 0x00152F02
        c.edi = 0x922E94u;  // 00152EFD mov edi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 00152F02 push 0xEF6522F9
    c.ecx = c.edi;  // 00152F07 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152F0E);  // 00152F09 call 0x0011DB70
    if (c.eax == 0) {  // 00152F10 jnz 0x00152F1F
        Push(c, c.eax);  // 00152F12 push eax
        Push(c, 0xEF6522F9u);  // 00152F13 push 0xEF6522F9
        c.ecx = c.edi;  // 00152F18 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152F1F);  // 00152F1A call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00152F1F mov eax, [eax]
    c.edx = R32(c.esp + 0x40u);  // 00152F21 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 00152F25 sub esp, 0x0C
    c.ecx = c.esp;  // 00152F28 mov ecx, esp
    W32(c.ecx, c.ebx);  // 00152F2A mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebp);  // 00152F2C mov [ecx+0x04], ebp
    Push(c, c.eax);  // 00152F2F push eax
    W32(c.ecx + 0x8u, c.edx);  // 00152F30 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00152F39);  // 00152F33 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00152F39 add esp, 0x10
    c.ecx = c.esp + 0x54u;  // 00152F3C lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00152F40 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00152F4D);  // 00152F48 call 0x0011D640
    Push(c, 0x8057C4u);  // 00152F4D push 0x8057C4
    c.ecx = c.esp + 0x58u;  // 00152F52 lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x00152F5B);  // 00152F56 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00152F5B movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x54u;  // 00152F63 lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00152F67 push ecx
    c.edx = c.esp + 0x18u;  // 00152F68 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00152F6C push edx
    Push(c, c.esi);  // 00152F6D push esi
    W32(c.esp + 0x58u, 0xBu);  // 00152F6E mov dword ptr [esp+0x58], 0x0B
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00152F76 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00152F7C movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00152F82 movss [esp+0x28], xmm0
    CallAt(c, R32(0x92261Cu), 0x00152F8E);  // 00152F88 call [0x0092261C]
    c.eax = R32(c.esp + 0x28u);  // 00152F8E mov eax, [esp+0x28]
    c.ebp = R32(c.esp + 0x20u);  // 00152F92 mov ebp, [esp+0x20]
    c.ebx = R32(c.esp + 0x24u);  // 00152F96 mov ebx, [esp+0x24]
    Push(c, c.esi);  // 00152F9A push esi
    W32(c.esp + 0x50u, c.eax);  // 00152F9B mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x00152FA4);  // 00152F9F call 0x0011DB20
    c.edi = c.eax;  // 00152FA4 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00152FA6 add esp, 0x10
    if (c.edi == 0) {  // 00152FAB jnz 0x00152FB2
        c.edi = 0x922E94u;  // 00152FAD mov edi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 00152FB2 push 0xEEAD8089
    c.ecx = c.edi;  // 00152FB7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152FBE);  // 00152FB9 call 0x0011DB70
    if (c.eax == 0) {  // 00152FC0 jnz 0x00152FCF
        Push(c, c.eax);  // 00152FC2 push eax
        Push(c, 0xEEAD8089u);  // 00152FC3 push 0xEEAD8089
        c.ecx = c.edi;  // 00152FC8 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152FCF);  // 00152FCA call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00152FCF mov eax, [eax]
    c.edx = R32(c.esp + 0x40u);  // 00152FD1 mov edx, [esp+0x40]
    c.esp = c.esp - 0xCu;  // 00152FD5 sub esp, 0x0C
    c.ecx = c.esp;  // 00152FD8 mov ecx, esp
    W32(c.ecx, c.ebp);  // 00152FDA mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebx);  // 00152FDC mov [ecx+0x04], ebx
    Push(c, c.eax);  // 00152FDF push eax
    W32(c.ecx + 0x8u, c.edx);  // 00152FE0 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x00152FE9);  // 00152FE3 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 00152FE9 add esp, 0x10
    c.ecx = c.esp + 0x54u;  // 00152FEC lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00152FF0 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00152FFD);  // 00152FF8 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00152FFD lea ecx, [esp+0x14]
    Push(c, c.esi);  // 00153001 push esi
    Push(c, c.ecx);  // 00153002 push ecx
    CallAt(c, R32(0x922BA0u), 0x00153009);  // 00153003 call [0x00922BA0]
    c.edx = R32(c.eax + 0x8u);  // 00153009 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 0015300C mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 0015300E mov ebp, [eax+0x04]
    Push(c, c.esi);  // 00153011 push esi
    W32(c.esp + 0x34u, c.edx);  // 00153012 mov [esp+0x34], edx
    CallAt(c, 0x0011DB20, 0x0015301B);  // 00153016 call 0x0011DB20
    c.edi = c.eax;  // 0015301B mov edi, eax
    c.esp = c.esp + 0xCu;  // 0015301D add esp, 0x0C
    if (c.edi == 0) {  // 00153022 jnz 0x00153029
        c.edi = 0x922E94u;  // 00153024 mov edi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 00153029 push 0xEF6522F9
    c.ecx = c.edi;  // 0015302E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00153035);  // 00153030 call 0x0011DB70
    if (c.eax == 0) {  // 00153037 jnz 0x00153046
        Push(c, c.eax);  // 00153039 push eax
        Push(c, 0xEF6522F9u);  // 0015303A push 0xEF6522F9
        c.ecx = c.edi;  // 0015303F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00153046);  // 00153041 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00153046 mov eax, [eax]
    c.edx = R32(c.esp + 0x28u);  // 00153048 mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 0015304C sub esp, 0x0C
    c.ecx = c.esp;  // 0015304F mov ecx, esp
    W32(c.ecx, c.ebx);  // 00153051 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebp);  // 00153053 mov [ecx+0x04], ebp
    Push(c, c.eax);  // 00153056 push eax
    W32(c.ecx + 0x8u, c.edx);  // 00153057 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x00153060);  // 0015305A call [0x00922BA4]
    c.ecx = c.esp + 0x24u;  // 00153060 lea ecx, [esp+0x24]
    Push(c, c.esi);  // 00153064 push esi
    Push(c, c.ecx);  // 00153065 push ecx
    CallAt(c, R32(0x922BA0u), 0x0015306C);  // 00153066 call [0x00922BA0]
    c.edx = R32(c.eax + 0x8u);  // 0015306C mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 0015306F mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 00153071 mov ebp, [eax+0x04]
    Push(c, c.esi);  // 00153074 push esi
    W32(c.esp + 0x44u, c.edx);  // 00153075 mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x0015307E);  // 00153079 call 0x0011DB20
    c.edi = c.eax;  // 0015307E mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00153080 add esp, 0x1C
    if (c.edi == 0) {  // 00153085 jnz 0x0015308C
        c.edi = 0x922E94u;  // 00153087 mov edi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 0015308C push 0xEEAD8089
    c.ecx = c.edi;  // 00153091 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00153098);  // 00153093 call 0x0011DB70
    if (c.eax == 0) {  // 0015309A jnz 0x001530A9
        Push(c, c.eax);  // 0015309C push eax
        Push(c, 0xEEAD8089u);  // 0015309D push 0xEEAD8089
        c.ecx = c.edi;  // 001530A2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001530A9);  // 001530A4 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001530A9 mov eax, [eax]
    c.edx = R32(c.esp + 0x28u);  // 001530AB mov edx, [esp+0x28]
    c.esp = c.esp - 0xCu;  // 001530AF sub esp, 0x0C
    c.ecx = c.esp;  // 001530B2 mov ecx, esp
    W32(c.ecx, c.ebx);  // 001530B4 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebp);  // 001530B6 mov [ecx+0x04], ebp
    Push(c, c.eax);  // 001530B9 push eax
    W32(c.ecx + 0x8u, c.edx);  // 001530BA mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x001530C3);  // 001530BD call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 001530C3 add esp, 0x10
    Push(c, 0x8057D4u);  // 001530C6 push 0x8057D4
    c.ecx = c.esp + 0x58u;  // 001530CB lea ecx, [esp+0x58]
    CallAt(c, 0x0011EB50, 0x001530D4);  // 001530CF call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 001530D4 xorps xmm0, xmm0
    Push(c, c.esi);  // 001530D7 push esi
    W32(c.esp + 0x50u, 0xCu);  // 001530D8 mov dword ptr [esp+0x50], 0x0C
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001530E0 movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001530E6 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001530EC movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001530F2 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001530F8 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001530FE movss [esp+0x2C], xmm0
    CallAt(c, 0x0011DB20, 0x00153109);  // 00153104 call 0x0011DB20
    c.edi = c.eax;  // 00153109 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015310B add esp, 0x04
    if (c.edi == 0) {  // 00153110 jnz 0x00153117
        c.edi = 0x922E94u;  // 00153112 mov edi, 0x922E94
    }
    Push(c, 0xEF6522F9u);  // 00153117 push 0xEF6522F9
    c.ecx = c.edi;  // 0015311C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00153123);  // 0015311E call 0x0011DB70
    if (c.eax == 0) {  // 00153125 jnz 0x00153134
        Push(c, c.eax);  // 00153127 push eax
        Push(c, 0xEF6522F9u);  // 00153128 push 0xEF6522F9
        c.ecx = c.edi;  // 0015312D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00153134);  // 0015312F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00153134 mov eax, [eax]
    Push(c, 0x0u);  // 00153136 push 0x00
    c.ecx = c.esp + 0x18u;  // 00153138 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0015313C push ecx
    c.edx = c.esp + 0x28u;  // 0015313D lea edx, [esp+0x28]
    Push(c, c.edx);  // 00153141 push edx
    c.ecx = c.esp + 0x60u;  // 00153142 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00153146 push ecx
    Push(c, c.esi);  // 00153147 push esi
    Push(c, c.eax);  // 00153148 push eax
    CallAt(c, R32(0x9224F4u), 0x0015314F);  // 00153149 call [0x009224F4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0015314F or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 00153152 add esp, 0x18
    c.ecx = c.esp + 0x54u;  // 00153155 lea ecx, [esp+0x54]
    W32(c.esp + 0x4Cu, c.ebx);  // 00153159 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x00153162);  // 0015315D call 0x0011D640
    Push(c, 0x8057C4u);  // 00153162 push 0x8057C4
    c.ecx = c.esp + 0x64u;  // 00153167 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x00153170);  // 0015316B call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00153170 xorps xmm0, xmm0
    Push(c, c.esi);  // 00153173 push esi
    W32(c.esp + 0x50u, 0xDu);  // 00153174 mov dword ptr [esp+0x50], 0x0D
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0015317C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00153182 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00153188 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0015318E movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00153194 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0015319A movss [esp+0x44], xmm0
    CallAt(c, 0x0011DB20, 0x001531A5);  // 001531A0 call 0x0011DB20
    c.edi = c.eax;  // 001531A5 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001531A7 add esp, 0x04
    if (c.edi == 0) {  // 001531AC jnz 0x001531B3
        c.edi = 0x922E94u;  // 001531AE mov edi, 0x922E94
    }
    Push(c, 0xEEAD8089u);  // 001531B3 push 0xEEAD8089
    c.ecx = c.edi;  // 001531B8 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001531BF);  // 001531BA call 0x0011DB70
    if (c.eax == 0) {  // 001531C1 jnz 0x001531D0
        Push(c, c.eax);  // 001531C3 push eax
        Push(c, 0xEEAD8089u);  // 001531C4 push 0xEEAD8089
        c.ecx = c.edi;  // 001531C9 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001531D0);  // 001531CB call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001531D0 mov eax, [eax]
    Push(c, 0x0u);  // 001531D2 push 0x00
    c.edx = c.esp + 0x30u;  // 001531D4 lea edx, [esp+0x30]
    Push(c, c.edx);  // 001531D8 push edx
    c.ecx = c.esp + 0x40u;  // 001531D9 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 001531DD push ecx
    c.edx = c.esp + 0x6Cu;  // 001531DE lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001531E2 push edx
    Push(c, c.esi);  // 001531E3 push esi
    Push(c, c.eax);  // 001531E4 push eax
    CallAt(c, R32(0x9224F4u), 0x001531EB);  // 001531E5 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 001531EB add esp, 0x18
    c.ecx = c.esp + 0x60u;  // 001531EE lea ecx, [esp+0x60]
    W32(c.esp + 0x4Cu, c.ebx);  // 001531F2 mov [esp+0x4C], ebx
    CallAt(c, 0x0011D640, 0x001531FB);  // 001531F6 call 0x0011D640
loc_001531FB:
    c.ecx = R32(c.esp + 0x44u);  // 001531FB mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 001531FF pop edi
    c.esi = Pop(c);  // 00153200 pop esi
    c.ebp = Pop(c);  // 00153201 pop ebp
    W32(c.fs_base, c.ecx);  // 00153202 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00153209 pop ebx
    c.esp = c.esp + 0x40u;  // 0015320A add esp, 0x40
    return Ret(c);  // 0015320D ret
}

// BroScr_SetupSpawnerTriggers (00154990): the level's triggers looked through once: for each trigger the threads of the keys it has (script_fallback, script_killspawner, script_hint, script_exploder and the rest) and of its targetname (friendly_wave, flood_spawner, grenade_spawner, friendly_chat, axis_touching, axis_dead, friendly_mg42 and the rest) started, and the walls to hop over set up
void BroScr_SetupSpawnerTriggers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00154990 push 0xFFFFFFFF
    Push(c, 0x36D403u);  // 00154992 push 0x36D403
    c.eax = R32(c.fs_base);  // 00154997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015499D push eax
    W32(c.fs_base, c.esp);  // 0015499E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 001549A5 sub esp, 0x20
    Push(c, c.ebx);  // 001549A8 push ebx
    Push(c, c.ebp);  // 001549A9 push ebp
    Push(c, c.esi);  // 001549AA push esi
    Push(c, c.edi);  // 001549AB push edi
    c.eax = c.esp + 0x1Cu;  // 001549AC lea eax, [esp+0x1C]
    c.esi = 0u;  // 001549B0 xor esi, esi
    Push(c, c.eax);  // 001549B2 push eax
    c.ecx = c.esp + 0x44u;  // 001549B3 lea ecx, [esp+0x44]
    W32(c.esp + 0x18u, c.esi);  // 001549B7 mov [esp+0x18], esi
    CallAt(c, 0x00119EF0, 0x001549C0);  // 001549BB call 0x00119EF0
    ua = R32(c.eax); ub = c.esi;
    c.ebx = 0x1u;  // 001549C2 mov ebx, 0x01
    W32(c.esp + 0x38u, c.esi);  // 001549C7 mov [esp+0x38], esi
    W32(c.esp + 0x14u, c.ebx);  // 001549CB mov [esp+0x14], ebx
    if (ua != ub) {  // 001549CF jz 0x00154A03
        c.ecx = c.esp + 0x18u;  // 001549D1 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 001549D5 push ecx
        c.ecx = c.esp + 0x44u;  // 001549D6 lea ecx, [esp+0x44]
        CallAt(c, 0x00119EF0, 0x001549DF);  // 001549DA call 0x00119EF0
        W32(c.esp + 0x38u, c.ebx);  // 001549DF mov [esp+0x38], ebx
        Push(c, 0x81351Cu);  // 001549E3 push 0x81351C
        c.ebx = 0x3u;  // 001549E8 mov ebx, 0x03
        Push(c, c.eax);  // 001549ED push eax
        W32(c.esp + 0x1Cu, c.ebx);  // 001549EE mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x001549F7);  // 001549F2 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001549F7 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x0u));  // 001549FC mov byte ptr [esp+0x13], 0x00
        if (ua != 0) goto loc_00154A08;  // 00154A01 jnz 0x00154A08
    }
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00154A03 mov byte ptr [esp+0x13], 0x01
loc_00154A08:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x38u, c.esi);  // 00154A0B mov [esp+0x38], esi
    if ((ua & ub) != 0) {  // 00154A0F jz 0x00154A21
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00154A11 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 00154A14 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ebx);  // 00154A18 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x00154A21);  // 00154A1C call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00154A24 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00154A2C jz 0x00154A37
        c.ecx = c.esp + 0x1Cu;  // 00154A2E lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x00154A37);  // 00154A32 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00154A37 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.esi = R32(c.esp + 0x40u);  // 00154A3D mov esi, [esp+0x40]
    if (ua == 0) goto loc_00154B88;  // 00154A41 jz 0x00154B88
    c.edx = c.esp + 0x1Cu;  // 00154A47 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00154A4B push edx
    c.ecx = c.esp + 0x44u;  // 00154A4C lea ecx, [esp+0x44]
    CallAt(c, 0x00119E50, 0x00154A55);  // 00154A50 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 00154A58 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00154A5C setnz bl
    CallAt(c, 0x0011D640, 0x00154A64);  // 00154A5F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00154B88;  // 00154A66 jz 0x00154B88
    c.edi = 0u;  // 00154A6C xor edi, edi
    W32(c.esp + 0x24u, c.edi);  // 00154A6E mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00154A72 mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00154A76 mov [esp+0x2C], edi
    c.eax = c.esp + 0x1Cu;  // 00154A7A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00154A7E push eax
    c.ecx = c.esp + 0x44u;  // 00154A7F lea ecx, [esp+0x44]
    W32(c.esp + 0x3Cu, 0x2u);  // 00154A83 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, 0x00119E50, 0x00154A90);  // 00154A8B call 0x00119E50
    Push(c, c.edi);  // 00154A90 push edi
    c.edx = c.esp + 0x28u;  // 00154A91 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00154A95 push edx
    c.ecx = 0xD786B4Cu;  // 00154A96 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00154A9B push ecx
    Push(c, c.eax);  // 00154A9C push eax
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00154A9D mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00154AA7);  // 00154AA2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00154AA7 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00154AAA lea ecx, [esp+0x1C]
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 00154AAE mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D640, 0x00154AB8);  // 00154AB3 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00154AB8 mov ecx, [esp+0x2C]
    c.eax = 0u;  // 00154ABC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00154AC0 setnle al
    if (c.eax == c.edi) goto loc_00154B6F;  // 00154AC5 jz 0x00154B6F
    c.ebp = 0u;  // 00154ACB xor ebp, ebp
    c.edi = 0x1u;  // 00154ACD mov edi, 0x01
loc_00154AD2:
    c.ebx = c.edi - 0x1u;  // 00154AD2 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 00154AD7 jnb 0x00154AE1
        c.eax = R32(c.esp + 0x24u);  // 00154AD9 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00154ADD add eax, ebp
        goto loc_00154AF6;  // 00154ADF jmp 0x00154AF6
    }
    c.ecx = c.edi + 0x3u;  // 00154AE1 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00154AE4 push ecx
    Push(c, c.edi);  // 00154AE5 push edi
    c.ecx = c.esp + 0x2Cu;  // 00154AE6 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00154AEF);  // 00154AEA call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00154AEF mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00154AF3 lea eax, [edx+ebp*1]
loc_00154AF6:
    c.eax = R32(c.eax);  // 00154AF6 mov eax, [eax]
    Push(c, c.eax);  // 00154AF8 push eax
    CallAt(c, R32(0x922B30u), 0x00154AFF);  // 00154AF9 call [0x00922B30]
    c.esp = c.esp + 0x4u;  // 00154AFF add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_00154B55;  // 00154B04 jz 0x00154B55
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00154B0A jnb 0x00154B15
        c.ecx = R32(c.esp + 0x24u);  // 00154B0C mov ecx, [esp+0x24]
        c.eax = c.ecx + c.ebp * 1;  // 00154B10 lea eax, [ecx+ebp*1]
        goto loc_00154B29;  // 00154B13 jmp 0x00154B29
    }
    c.edx = c.edi + 0x3u;  // 00154B15 lea edx, [edi+0x03]
    Push(c, c.edx);  // 00154B18 push edx
    Push(c, c.edi);  // 00154B19 push edi
    c.ecx = c.esp + 0x2Cu;  // 00154B1A lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00154B23);  // 00154B1E call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00154B23 mov eax, [esp+0x24]
    c.eax = c.eax + c.ebp;  // 00154B27 add eax, ebp
loc_00154B29:
    Push(c, c.eax);  // 00154B29 push eax
    Push(c, c.ecx);  // 00154B2A push ecx
    c.eax = c.esp;  // 00154B2B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00154B2D mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00154B31 mov [eax], esi
    Push(c, 0x130C80u);  // 00154B33 push 0x130C80
    c.eax = 0xE2A210CFu;  // 00154B38 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00154B3D push eax
    Push(c, c.ecx);  // 00154B3E push ecx
    c.eax = c.esp;  // 00154B3F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00154B41 mov [esp+0x34], esp
    Push(c, 0x0u);  // 00154B45 push 0x00
    Push(c, 0x0u);  // 00154B47 push 0x00
    Push(c, 0x0u);  // 00154B49 push 0x00
    W32(c.eax, c.esi);  // 00154B4B mov [eax], esi
    CallAt(c, 0x0078A980, 0x00154B52);  // 00154B4D call 0x0078A980
    c.esp = c.esp + 0x20u;  // 00154B52 add esp, 0x20
loc_00154B55:
    c.ecx = R32(c.esp + 0x2Cu);  // 00154B55 mov ecx, [esp+0x2C]
    c.edi = c.edi + 1u;  // 00154B59 inc edi
    c.eax = 0u;  // 00154B5A xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00154B5C add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 00154B5F lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00154B64 setl al
    if (c.eax != 0) goto loc_00154AD2;  // 00154B69 jnz 0x00154AD2
loc_00154B6F:
    c.eax = R32(c.esp + 0x24u);  // 00154B6F mov eax, [esp+0x24]
    ua = c.eax;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00154B75 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua == 0) goto loc_00154B88;  // 00154B7D jz 0x00154B88
    Push(c, c.eax);  // 00154B7F push eax
    CallAt(c, 0x002F5E10, 0x00154B85);  // 00154B80 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00154B85 add esp, 0x04
loc_00154B88:
    Push(c, c.ecx);  // 00154B88 push ecx
    c.eax = c.esp;  // 00154B89 mov eax, esp
    W32(c.eax, c.esi);  // 00154B8B mov [eax], esi
    c.eax = c.esp + 0x17u;  // 00154B8D lea eax, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154B91 mov [esp+0x20], esp
    Push(c, c.eax);  // 00154B95 push eax
    CallAt(c, 0x0018E360, 0x00154B9B);  // 00154B96 call 0x0018E360
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00154B9B mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154B9D add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00154BDA;  // 00154BA2 jz 0x00154BDA
    Push(c, 0xCu);  // 00154BA4 push 0x0C
    CallAt(c, R32(0x922928u), 0x00154BAC);  // 00154BA6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154BAC add esp, 0x04
    if (c.eax != 0) {  // 00154BB1 jz 0x00154BC5
        W32(c.eax, 0x7F5BA0u);  // 00154BB3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5940u);  // 00154BB9 mov dword ptr [eax+0x04], 0x1A5940
        W32(c.eax + 0x8u, c.esi);  // 00154BC0 mov [eax+0x08], esi
        goto loc_00154BC7;  // 00154BC3 jmp 0x00154BC7
    }
    c.eax = 0u;  // 00154BC5 xor eax, eax
loc_00154BC7:
    Push(c, 0x0u);  // 00154BC7 push 0x00
    Push(c, c.eax);  // 00154BC9 push eax
    Push(c, c.esi);  // 00154BCA push esi
    Push(c, 0x0u);  // 00154BCB push 0x00
    Push(c, 0x0u);  // 00154BCD push 0x00
    Push(c, 0x0u);  // 00154BCF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154BD7);  // 00154BD1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154BD7 add esp, 0x18
loc_00154BDA:
    Push(c, c.ecx);  // 00154BDA push ecx
    c.eax = c.esp;  // 00154BDB mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00154BDD lea ecx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154BE1 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00154BE5 push ecx
    W32(c.eax, c.esi);  // 00154BE6 mov [eax], esi
    CallAt(c, 0x0018FE00, 0x00154BED);  // 00154BE8 call 0x0018FE00
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154BED mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154BEF add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154C2C;  // 00154BF4 jz 0x00154C2C
    Push(c, 0xCu);  // 00154BF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x00154BFE);  // 00154BF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154BFE add esp, 0x04
    if (c.eax != 0) {  // 00154C03 jz 0x00154C17
        W32(c.eax, 0x7F5BA0u);  // 00154C05 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1D46C0u);  // 00154C0B mov dword ptr [eax+0x04], 0x1D46C0
        W32(c.eax + 0x8u, c.esi);  // 00154C12 mov [eax+0x08], esi
        goto loc_00154C19;  // 00154C15 jmp 0x00154C19
    }
    c.eax = 0u;  // 00154C17 xor eax, eax
loc_00154C19:
    Push(c, 0x0u);  // 00154C19 push 0x00
    Push(c, c.eax);  // 00154C1B push eax
    Push(c, c.esi);  // 00154C1C push esi
    Push(c, 0x0u);  // 00154C1D push 0x00
    Push(c, 0x0u);  // 00154C1F push 0x00
    Push(c, 0x0u);  // 00154C21 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154C29);  // 00154C23 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154C29 add esp, 0x18
loc_00154C2C:
    Push(c, c.ecx);  // 00154C2C push ecx
    c.eax = c.esp;  // 00154C2D mov eax, esp
    c.edx = c.esp + 0x17u;  // 00154C2F lea edx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154C33 mov [esp+0x20], esp
    Push(c, c.edx);  // 00154C37 push edx
    W32(c.eax, c.esi);  // 00154C38 mov [eax], esi
    CallAt(c, 0x00192C90, 0x00154C3F);  // 00154C3A call 0x00192C90
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154C3F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154C41 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154C7E;  // 00154C46 jz 0x00154C7E
    Push(c, 0xCu);  // 00154C48 push 0x0C
    CallAt(c, R32(0x922928u), 0x00154C50);  // 00154C4A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154C50 add esp, 0x04
    if (c.eax != 0) {  // 00154C55 jz 0x00154C69
        W32(c.eax, 0x7F5BA0u);  // 00154C57 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A4910u);  // 00154C5D mov dword ptr [eax+0x04], 0x1A4910
        W32(c.eax + 0x8u, c.esi);  // 00154C64 mov [eax+0x08], esi
        goto loc_00154C6B;  // 00154C67 jmp 0x00154C6B
    }
    c.eax = 0u;  // 00154C69 xor eax, eax
loc_00154C6B:
    Push(c, 0x0u);  // 00154C6B push 0x00
    Push(c, c.eax);  // 00154C6D push eax
    Push(c, c.esi);  // 00154C6E push esi
    Push(c, 0x0u);  // 00154C6F push 0x00
    Push(c, 0x0u);  // 00154C71 push 0x00
    Push(c, 0x0u);  // 00154C73 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154C7B);  // 00154C75 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154C7B add esp, 0x18
loc_00154C7E:
    Push(c, c.ecx);  // 00154C7E push ecx
    c.eax = c.esp;  // 00154C7F mov eax, esp
    W32(c.eax, c.esi);  // 00154C81 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 00154C83 lea eax, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154C87 mov [esp+0x20], esp
    Push(c, c.eax);  // 00154C8B push eax
    CallAt(c, 0x00190A40, 0x00154C91);  // 00154C8C call 0x00190A40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154C91 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154C93 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154CD0;  // 00154C98 jz 0x00154CD0
    Push(c, 0xCu);  // 00154C9A push 0x0C
    CallAt(c, R32(0x922928u), 0x00154CA2);  // 00154C9C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154CA2 add esp, 0x04
    if (c.eax != 0) {  // 00154CA7 jz 0x00154CBB
        W32(c.eax, 0x7F5BA0u);  // 00154CA9 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1A5F10u);  // 00154CAF mov dword ptr [eax+0x04], 0x1A5F10
        W32(c.eax + 0x8u, c.esi);  // 00154CB6 mov [eax+0x08], esi
        goto loc_00154CBD;  // 00154CB9 jmp 0x00154CBD
    }
    c.eax = 0u;  // 00154CBB xor eax, eax
loc_00154CBD:
    Push(c, 0x0u);  // 00154CBD push 0x00
    Push(c, c.eax);  // 00154CBF push eax
    Push(c, c.esi);  // 00154CC0 push esi
    Push(c, 0x0u);  // 00154CC1 push 0x00
    Push(c, 0x0u);  // 00154CC3 push 0x00
    Push(c, 0x0u);  // 00154CC5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154CCD);  // 00154CC7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154CCD add esp, 0x18
loc_00154CD0:
    Push(c, c.ecx);  // 00154CD0 push ecx
    c.eax = c.esp;  // 00154CD1 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00154CD3 lea ecx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154CD7 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00154CDB push ecx
    W32(c.eax, c.esi);  // 00154CDC mov [eax], esi
    CallAt(c, 0x00192B50, 0x00154CE3);  // 00154CDE call 0x00192B50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154CE3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154CE5 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154D22;  // 00154CEA jz 0x00154D22
    Push(c, 0xCu);  // 00154CEC push 0x0C
    CallAt(c, R32(0x922928u), 0x00154CF4);  // 00154CEE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154CF4 add esp, 0x04
    if (c.eax != 0) {  // 00154CF9 jz 0x00154D0D
        W32(c.eax, 0x7F5BA0u);  // 00154CFB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x120FB0u);  // 00154D01 mov dword ptr [eax+0x04], 0x120FB0
        W32(c.eax + 0x8u, c.esi);  // 00154D08 mov [eax+0x08], esi
        goto loc_00154D0F;  // 00154D0B jmp 0x00154D0F
    }
    c.eax = 0u;  // 00154D0D xor eax, eax
loc_00154D0F:
    Push(c, 0x0u);  // 00154D0F push 0x00
    Push(c, c.eax);  // 00154D11 push eax
    Push(c, c.esi);  // 00154D12 push esi
    Push(c, 0x0u);  // 00154D13 push 0x00
    Push(c, 0x0u);  // 00154D15 push 0x00
    Push(c, 0x0u);  // 00154D17 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154D1F);  // 00154D19 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154D1F add esp, 0x18
loc_00154D22:
    Push(c, c.ecx);  // 00154D22 push ecx
    c.eax = c.esp;  // 00154D23 mov eax, esp
    c.edx = c.esp + 0x17u;  // 00154D25 lea edx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154D29 mov [esp+0x20], esp
    Push(c, c.edx);  // 00154D2D push edx
    W32(c.eax, c.esi);  // 00154D2E mov [eax], esi
    CallAt(c, 0x001958B0, 0x00154D35);  // 00154D30 call 0x001958B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154D35 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154D37 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154D74;  // 00154D3C jz 0x00154D74
    Push(c, 0xCu);  // 00154D3E push 0x0C
    CallAt(c, R32(0x922928u), 0x00154D46);  // 00154D40 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154D46 add esp, 0x04
    if (c.eax != 0) {  // 00154D4B jz 0x00154D5F
        W32(c.eax, 0x7F5BA0u);  // 00154D4D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x120FF0u);  // 00154D53 mov dword ptr [eax+0x04], 0x120FF0
        W32(c.eax + 0x8u, c.esi);  // 00154D5A mov [eax+0x08], esi
        goto loc_00154D61;  // 00154D5D jmp 0x00154D61
    }
    c.eax = 0u;  // 00154D5F xor eax, eax
loc_00154D61:
    Push(c, 0x0u);  // 00154D61 push 0x00
    Push(c, c.eax);  // 00154D63 push eax
    Push(c, c.esi);  // 00154D64 push esi
    Push(c, 0x0u);  // 00154D65 push 0x00
    Push(c, 0x0u);  // 00154D67 push 0x00
    Push(c, 0x0u);  // 00154D69 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154D71);  // 00154D6B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154D71 add esp, 0x18
loc_00154D74:
    Push(c, c.ecx);  // 00154D74 push ecx
    c.eax = c.esp;  // 00154D75 mov eax, esp
    W32(c.eax, c.esi);  // 00154D77 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 00154D79 lea eax, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154D7D mov [esp+0x20], esp
    Push(c, c.eax);  // 00154D81 push eax
    CallAt(c, 0x0018F450, 0x00154D87);  // 00154D82 call 0x0018F450
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154D87 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154D89 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154DC6;  // 00154D8E jz 0x00154DC6
    Push(c, 0xCu);  // 00154D90 push 0x0C
    CallAt(c, R32(0x922928u), 0x00154D98);  // 00154D92 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154D98 add esp, 0x04
    if (c.eax != 0) {  // 00154D9D jz 0x00154DB1
        W32(c.eax, 0x7F5BA0u);  // 00154D9F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x121010u);  // 00154DA5 mov dword ptr [eax+0x04], 0x121010
        W32(c.eax + 0x8u, c.esi);  // 00154DAC mov [eax+0x08], esi
        goto loc_00154DB3;  // 00154DAF jmp 0x00154DB3
    }
    c.eax = 0u;  // 00154DB1 xor eax, eax
loc_00154DB3:
    Push(c, 0x0u);  // 00154DB3 push 0x00
    Push(c, c.eax);  // 00154DB5 push eax
    Push(c, c.esi);  // 00154DB6 push esi
    Push(c, 0x0u);  // 00154DB7 push 0x00
    Push(c, 0x0u);  // 00154DB9 push 0x00
    Push(c, 0x0u);  // 00154DBB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154DC3);  // 00154DBD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154DC3 add esp, 0x18
loc_00154DC6:
    Push(c, c.ecx);  // 00154DC6 push ecx
    c.eax = c.esp;  // 00154DC7 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00154DC9 lea ecx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154DCD mov [esp+0x20], esp
    Push(c, c.ecx);  // 00154DD1 push ecx
    W32(c.eax, c.esi);  // 00154DD2 mov [eax], esi
    CallAt(c, 0x00191A30, 0x00154DD9);  // 00154DD4 call 0x00191A30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154DD9 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154DDB add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154E18;  // 00154DE0 jz 0x00154E18
    Push(c, 0xCu);  // 00154DE2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00154DEA);  // 00154DE4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154DEA add esp, 0x04
    if (c.eax != 0) {  // 00154DEF jz 0x00154E03
        W32(c.eax, 0x7F5BA0u);  // 00154DF1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x120E60u);  // 00154DF7 mov dword ptr [eax+0x04], 0x120E60
        W32(c.eax + 0x8u, c.esi);  // 00154DFE mov [eax+0x08], esi
        goto loc_00154E05;  // 00154E01 jmp 0x00154E05
    }
    c.eax = 0u;  // 00154E03 xor eax, eax
loc_00154E05:
    Push(c, 0x0u);  // 00154E05 push 0x00
    Push(c, c.eax);  // 00154E07 push eax
    Push(c, c.esi);  // 00154E08 push esi
    Push(c, 0x0u);  // 00154E09 push 0x00
    Push(c, 0x0u);  // 00154E0B push 0x00
    Push(c, 0x0u);  // 00154E0D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154E15);  // 00154E0F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154E15 add esp, 0x18
loc_00154E18:
    Push(c, c.ecx);  // 00154E18 push ecx
    c.eax = c.esp;  // 00154E19 mov eax, esp
    c.edx = c.esp + 0x17u;  // 00154E1B lea edx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154E1F mov [esp+0x20], esp
    Push(c, c.edx);  // 00154E23 push edx
    W32(c.eax, c.esi);  // 00154E24 mov [eax], esi
    CallAt(c, 0x00191F20, 0x00154E2B);  // 00154E26 call 0x00191F20
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 00154E2B mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154E2D add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00154E7F;  // 00154E32 jz 0x00154E7F
    c.eax = R32(0x922EE0u);  // 00154E34 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00154E3B jz 0x00154E42
        c.eax = c.eax + 0x4u;  // 00154E3D add eax, 0x04
        goto loc_00154E44;  // 00154E40 jmp 0x00154E44
    }
    c.eax = 0u;  // 00154E42 xor eax, eax
loc_00154E44:
    c.edi = R32(c.eax);  // 00154E44 mov edi, [eax]
    Push(c, 0x10u);  // 00154E46 push 0x10
    CallAt(c, R32(0x922928u), 0x00154E4E);  // 00154E48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154E4E add esp, 0x04
    if (c.eax != 0) {  // 00154E53 jz 0x00154E6A
        W32(c.eax, 0x7F4A28u);  // 00154E55 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x120E70u);  // 00154E5B mov dword ptr [eax+0x04], 0x120E70
        W32(c.eax + 0x8u, c.edi);  // 00154E62 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00154E65 mov [eax+0x0C], esi
        goto loc_00154E6C;  // 00154E68 jmp 0x00154E6C
    }
    c.eax = 0u;  // 00154E6A xor eax, eax
loc_00154E6C:
    Push(c, 0x0u);  // 00154E6C push 0x00
    Push(c, c.eax);  // 00154E6E push eax
    Push(c, c.edi);  // 00154E6F push edi
    Push(c, 0x0u);  // 00154E70 push 0x00
    Push(c, 0x0u);  // 00154E72 push 0x00
    Push(c, 0x0u);  // 00154E74 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154E7C);  // 00154E76 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154E7C add esp, 0x18
loc_00154E7F:
    Push(c, c.ecx);  // 00154E7F push ecx
    c.eax = c.esp;  // 00154E80 mov eax, esp
    W32(c.eax, c.esi);  // 00154E82 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 00154E84 lea eax, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 00154E88 mov [esp+0x20], esp
    Push(c, c.eax);  // 00154E8C push eax
    CallAt(c, 0x0018FF80, 0x00154E92);  // 00154E8D call 0x0018FF80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00154E92 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00154E94 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00154EE6;  // 00154E99 jz 0x00154EE6
    c.eax = R32(0x922EE0u);  // 00154E9B mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00154EA2 jz 0x00154EA9
        c.eax = c.eax + 0x4u;  // 00154EA4 add eax, 0x04
        goto loc_00154EAB;  // 00154EA7 jmp 0x00154EAB
    }
    c.eax = 0u;  // 00154EA9 xor eax, eax
loc_00154EAB:
    c.edi = R32(c.eax);  // 00154EAB mov edi, [eax]
    Push(c, 0x10u);  // 00154EAD push 0x10
    CallAt(c, R32(0x922928u), 0x00154EB5);  // 00154EAF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154EB5 add esp, 0x04
    if (c.eax != 0) {  // 00154EBA jz 0x00154ED1
        W32(c.eax, 0x7F4A28u);  // 00154EBC mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x120F10u);  // 00154EC2 mov dword ptr [eax+0x04], 0x120F10
        W32(c.eax + 0x8u, c.edi);  // 00154EC9 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 00154ECC mov [eax+0x0C], esi
        goto loc_00154ED3;  // 00154ECF jmp 0x00154ED3
    }
    c.eax = 0u;  // 00154ED1 xor eax, eax
loc_00154ED3:
    Push(c, 0x0u);  // 00154ED3 push 0x00
    Push(c, c.eax);  // 00154ED5 push eax
    Push(c, c.edi);  // 00154ED6 push edi
    Push(c, 0x0u);  // 00154ED7 push 0x00
    Push(c, 0x0u);  // 00154ED9 push 0x00
    Push(c, 0x0u);  // 00154EDB push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154EE3);  // 00154EDD call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154EE3 add esp, 0x18
loc_00154EE6:
    c.ecx = c.esp + 0x1Cu;  // 00154EE6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00154EEA push ecx
    c.ecx = c.esp + 0x44u;  // 00154EEB lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x00154EF4);  // 00154EEF call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 00154EF7 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00154EFB setnz bl
    CallAt(c, 0x0011D640, 0x00154F03);  // 00154EFE call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001552B7;  // 00154F05 jz 0x001552B7
    c.edx = c.esp + 0x1Cu;  // 00154F0B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00154F0F push edx
    c.ecx = c.esp + 0x44u;  // 00154F10 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x00154F19);  // 00154F14 call 0x00119EF0
    Push(c, 0x824E54u);  // 00154F19 push 0x824E54
    Push(c, c.eax);  // 00154F1E push eax
    W32(c.esp + 0x40u, 0x4u);  // 00154F1F mov dword ptr [esp+0x40], 0x04
    CallAt(c, 0x0011D7C0, 0x00154F2C);  // 00154F27 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00154F2C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00154F2F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00154F32 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00154F36 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00154F38 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00154F41);  // 00154F3C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00154F8E;  // 00154F43 jz 0x00154F8E
    Push(c, 0xCu);  // 00154F45 push 0x0C
    CallAt(c, R32(0x922928u), 0x00154F4D);  // 00154F47 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00154F4D add esp, 0x04
    if (c.eax == 0) goto loc_00154F66;  // 00154F52 jz 0x00154F66
    W32(c.eax, 0x7F5BA0u);  // 00154F54 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x1B4E40u);  // 00154F5A mov dword ptr [eax+0x04], 0x1B4E40
    W32(c.eax + 0x8u, c.esi);  // 00154F61 mov [eax+0x08], esi
    goto loc_00154F68;  // 00154F64 jmp 0x00154F68
loc_00154F66:
    c.eax = 0u;  // 00154F66 xor eax, eax
loc_00154F68:
    Push(c, 0x0u);  // 00154F68 push 0x00
    Push(c, c.eax);  // 00154F6A push eax
    Push(c, c.esi);  // 00154F6B push esi
    Push(c, 0x0u);  // 00154F6C push 0x00
    Push(c, 0x0u);  // 00154F6E push 0x00
    Push(c, 0x0u);  // 00154F70 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00154F78);  // 00154F72 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00154F78 add esp, 0x18
    c.ecx = R32(c.esp + 0x30u);  // 00154F7B mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 00154F7F mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00154F86 pop edi
    c.esi = Pop(c);  // 00154F87 pop esi
    c.ebp = Pop(c);  // 00154F88 pop ebp
    c.ebx = Pop(c);  // 00154F89 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00154F8A add esp, 0x2C
    return Ret(c);  // 00154F8D ret
loc_00154F8E:
    c.eax = c.esp + 0x1Cu;  // 00154F8E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00154F92 push eax
    c.ecx = c.esp + 0x44u;  // 00154F93 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x00154F9C);  // 00154F97 call 0x00119EF0
    Push(c, 0x824E44u);  // 00154F9C push 0x824E44
    Push(c, c.eax);  // 00154FA1 push eax
    W32(c.esp + 0x40u, 0x5u);  // 00154FA2 mov dword ptr [esp+0x40], 0x05
    CallAt(c, 0x0011D7C0, 0x00154FAF);  // 00154FAA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00154FAF add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00154FB2 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00154FB6 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00154FB8 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00154FC1);  // 00154FBC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00154FC3 jz 0x00154FE6
        Push(c, 0xCu);  // 00154FC5 push 0x0C
        CallAt(c, R32(0x922928u), 0x00154FCD);  // 00154FC7 call [0x00922928]
        c.esp = c.esp + 0x4u;  // 00154FCD add esp, 0x04
        if (c.eax == 0) goto loc_00154F66;  // 00154FD2 jz 0x00154F66
        W32(c.eax, 0x7F5BA0u);  // 00154FD4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1C51A0u);  // 00154FDA mov dword ptr [eax+0x04], 0x1C51A0
        W32(c.eax + 0x8u, c.esi);  // 00154FE1 mov [eax+0x08], esi
        goto loc_00154F68;  // 00154FE4 jmp 0x00154F68
    }
    c.ecx = c.esp + 0x1Cu;  // 00154FE6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00154FEA push ecx
    c.ecx = c.esp + 0x44u;  // 00154FEB lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x00154FF4);  // 00154FEF call 0x00119EF0
    Push(c, 0x824E2Cu);  // 00154FF4 push 0x824E2C
    Push(c, c.eax);  // 00154FF9 push eax
    W32(c.esp + 0x40u, 0x6u);  // 00154FFA mov dword ptr [esp+0x40], 0x06
    CallAt(c, 0x0011D7C0, 0x00155007);  // 00155002 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00155007 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0015500A lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0015500E mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00155010 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00155019);  // 00155014 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0015504E;  // 0015501B jz 0x0015504E
    Push(c, c.ecx);  // 0015501D push ecx
    W32(c.esp + 0x44u, c.esp);  // 0015501E mov [esp+0x44], esp
    c.eax = c.esp;  // 00155022 mov eax, esp
    Push(c, 0x1C5790u);  // 00155024 push 0x1C5790
loc_00155029:
    Push(c, 0x0u);  // 00155029 push 0x00
    Push(c, 0x0u);  // 0015502B push 0x00
    Push(c, 0x0u);  // 0015502D push 0x00
    Push(c, 0x0u);  // 0015502F push 0x00
    W32(c.eax, c.esi);  // 00155031 mov [eax], esi
    CallAt(c, 0x0011A910, 0x00155038);  // 00155033 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00155038 add esp, 0x18
    c.ecx = R32(c.esp + 0x30u);  // 0015503B mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 0015503F mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00155046 pop edi
    c.esi = Pop(c);  // 00155047 pop esi
    c.ebp = Pop(c);  // 00155048 pop ebp
    c.ebx = Pop(c);  // 00155049 pop ebx
    c.esp = c.esp + 0x2Cu;  // 0015504A add esp, 0x2C
    return Ret(c);  // 0015504D ret
loc_0015504E:
    c.edx = c.esp + 0x1Cu;  // 0015504E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00155052 push edx
    c.ecx = c.esp + 0x44u;  // 00155053 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0015505C);  // 00155057 call 0x00119EF0
    Push(c, 0x81351Cu);  // 0015505C push 0x81351C
    Push(c, c.eax);  // 00155061 push eax
    W32(c.esp + 0x40u, 0x7u);  // 00155062 mov dword ptr [esp+0x40], 0x07
    CallAt(c, 0x0011D7C0, 0x0015506F);  // 0015506A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015506F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00155072 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00155076 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00155078 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00155081);  // 0015507C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001550CD;  // 00155083 jz 0x001550CD
loc_00155085:
    c.eax = R32(0x922EE0u);  // 00155085 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0015508C jz 0x00155093
        c.eax = c.eax + 0x4u;  // 0015508E add eax, 0x04
        goto loc_00155095;  // 00155091 jmp 0x00155095
    }
    c.eax = 0u;  // 00155093 xor eax, eax
loc_00155095:
    c.edx = R32(c.eax);  // 00155095 mov edx, [eax]
    c.ecx = c.esp + 0x40u;  // 00155097 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0015509B push ecx
    Push(c, c.ecx);  // 0015509C push ecx
    c.ecx = c.esp;  // 0015509D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0015509F mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 001550A3 mov [ecx], edx
    Push(c, 0x1B5880u);  // 001550A5 push 0x1B5880
loc_001550AA:
    Push(c, 0x0u);  // 001550AA push 0x00
    Push(c, 0x0u);  // 001550AC push 0x00
    Push(c, 0x0u);  // 001550AE push 0x00
    Push(c, 0x0u);  // 001550B0 push 0x00
    CallAt(c, 0x0045A6D0, 0x001550B7);  // 001550B2 call 0x0045A6D0
    c.esp = c.esp + 0x1Cu;  // 001550B7 add esp, 0x1C
    c.ecx = R32(c.esp + 0x30u);  // 001550BA mov ecx, [esp+0x30]
    W32(c.fs_base, c.ecx);  // 001550BE mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 001550C5 pop edi
    c.esi = Pop(c);  // 001550C6 pop esi
    c.ebp = Pop(c);  // 001550C7 pop ebp
    c.ebx = Pop(c);  // 001550C8 pop ebx
    c.esp = c.esp + 0x2Cu;  // 001550C9 add esp, 0x2C
    return Ret(c);  // 001550CC ret
loc_001550CD:
    c.eax = c.esp + 0x1Cu;  // 001550CD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001550D1 push eax
    c.ecx = c.esp + 0x44u;  // 001550D2 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x001550DB);  // 001550D6 call 0x00119EF0
    Push(c, 0x824E18u);  // 001550DB push 0x824E18
    Push(c, c.eax);  // 001550E0 push eax
    W32(c.esp + 0x40u, 0x8u);  // 001550E1 mov dword ptr [esp+0x40], 0x08
    CallAt(c, 0x0011D7C0, 0x001550EE);  // 001550E9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001550EE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 001550F1 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001550F5 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 001550F7 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00155100);  // 001550FB call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00155085;  // 00155102 jnz 0x00155085
    c.eax = c.esp + 0x1Cu;  // 00155104 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00155108 push eax
    c.ecx = c.esp + 0x44u;  // 00155109 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x00155112);  // 0015510D call 0x00119EF0
    Push(c, 0x824724u);  // 00155112 push 0x824724
    Push(c, c.eax);  // 00155117 push eax
    W32(c.esp + 0x40u, 0x9u);  // 00155118 mov dword ptr [esp+0x40], 0x09
    CallAt(c, 0x0011D7C0, 0x00155125);  // 00155120 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00155125 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00155128 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0015512C mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 0015512E mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00155137);  // 00155132 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00155139 jz 0x0015514C
        Push(c, c.ecx);  // 0015513B push ecx
        W32(c.esp + 0x44u, c.esp);  // 0015513C mov [esp+0x44], esp
        c.eax = c.esp;  // 00155140 mov eax, esp
        Push(c, 0x149200u);  // 00155142 push 0x149200
        goto loc_00155029;  // 00155147 jmp 0x00155029
    }
    c.ecx = c.esp + 0x1Cu;  // 0015514C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00155150 push ecx
    c.ecx = c.esp + 0x44u;  // 00155151 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0015515A);  // 00155155 call 0x00119EF0
    Push(c, 0x824E08u);  // 0015515A push 0x824E08
    Push(c, c.eax);  // 0015515F push eax
    W32(c.esp + 0x40u, 0xAu);  // 00155160 mov dword ptr [esp+0x40], 0x0A
    CallAt(c, 0x0011D7C0, 0x0015516D);  // 00155168 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015516D add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00155170 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00155174 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00155176 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0015517F);  // 0015517A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001551AD;  // 00155181 jz 0x001551AD
    c.eax = R32(0x922EE0u);  // 00155183 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0015518A jz 0x00155191
        c.eax = c.eax + 0x4u;  // 0015518C add eax, 0x04
        goto loc_00155193;  // 0015518F jmp 0x00155193
    }
    c.eax = 0u;  // 00155191 xor eax, eax
loc_00155193:
    c.eax = R32(c.eax);  // 00155193 mov eax, [eax]
    c.edx = c.esp + 0x40u;  // 00155195 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00155199 push edx
    Push(c, c.ecx);  // 0015519A push ecx
    c.ecx = c.esp;  // 0015519B mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0015519D mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 001551A1 mov [ecx], eax
    Push(c, 0x141C00u);  // 001551A3 push 0x141C00
    goto loc_001550AA;  // 001551A8 jmp 0x001550AA
loc_001551AD:
    c.ecx = c.esp + 0x1Cu;  // 001551AD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001551B1 push ecx
    c.ecx = c.esp + 0x44u;  // 001551B2 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x001551BB);  // 001551B6 call 0x00119EF0
    Push(c, 0x824DFCu);  // 001551BB push 0x824DFC
    Push(c, c.eax);  // 001551C0 push eax
    W32(c.esp + 0x40u, 0xBu);  // 001551C1 mov dword ptr [esp+0x40], 0x0B
    CallAt(c, 0x0011D7C0, 0x001551CE);  // 001551C9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001551CE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 001551D1 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001551D5 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 001551D7 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x001551E0);  // 001551DB call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0015520E;  // 001551E2 jz 0x0015520E
    c.eax = R32(0x922EE0u);  // 001551E4 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 001551EB jz 0x001551F2
        c.eax = c.eax + 0x4u;  // 001551ED add eax, 0x04
        goto loc_001551F4;  // 001551F0 jmp 0x001551F4
    }
    c.eax = 0u;  // 001551F2 xor eax, eax
loc_001551F4:
    c.eax = R32(c.eax);  // 001551F4 mov eax, [eax]
    c.edx = c.esp + 0x40u;  // 001551F6 lea edx, [esp+0x40]
    Push(c, c.edx);  // 001551FA push edx
    Push(c, c.ecx);  // 001551FB push ecx
    c.ecx = c.esp;  // 001551FC mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 001551FE mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 00155202 mov [ecx], eax
    Push(c, 0x142070u);  // 00155204 push 0x142070
    goto loc_001550AA;  // 00155209 jmp 0x001550AA
loc_0015520E:
    c.ecx = c.esp + 0x1Cu;  // 0015520E lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00155212 push ecx
    c.ecx = c.esp + 0x44u;  // 00155213 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0015521C);  // 00155217 call 0x00119EF0
    Push(c, 0x824DECu);  // 0015521C push 0x824DEC
    Push(c, c.eax);  // 00155221 push eax
    W32(c.esp + 0x40u, 0xCu);  // 00155222 mov dword ptr [esp+0x40], 0x0C
    CallAt(c, 0x0011D7C0, 0x0015522F);  // 0015522A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015522F add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00155232 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00155236 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00155238 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x00155241);  // 0015523C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0015526F;  // 00155243 jz 0x0015526F
    c.eax = R32(0x922EE0u);  // 00155245 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0015524C jz 0x00155253
        c.eax = c.eax + 0x4u;  // 0015524E add eax, 0x04
        goto loc_00155255;  // 00155251 jmp 0x00155255
    }
    c.eax = 0u;  // 00155253 xor eax, eax
loc_00155255:
    c.eax = R32(c.eax);  // 00155255 mov eax, [eax]
    c.edx = c.esp + 0x40u;  // 00155257 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0015525B push edx
    Push(c, c.ecx);  // 0015525C push ecx
    c.ecx = c.esp;  // 0015525D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0015525F mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 00155263 mov [ecx], eax
    Push(c, 0x1BF200u);  // 00155265 push 0x1BF200
    goto loc_001550AA;  // 0015526A jmp 0x001550AA
loc_0015526F:
    c.ecx = c.esp + 0x20u;  // 0015526F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00155273 push ecx
    c.ecx = c.esp + 0x44u;  // 00155274 lea ecx, [esp+0x44]
    CallAt(c, 0x00119EF0, 0x0015527D);  // 00155278 call 0x00119EF0
    Push(c, 0x824DE4u);  // 0015527D push 0x824DE4
    Push(c, c.eax);  // 00155282 push eax
    W32(c.esp + 0x40u, 0xDu);  // 00155283 mov dword ptr [esp+0x40], 0x0D
    CallAt(c, 0x0011D7C0, 0x00155290);  // 0015528B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00155290 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00155293 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00155297 mov bl, al
    W32(c.esp + 0x38u, c.edi);  // 00155299 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x001552A2);  // 0015529D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001552B7;  // 001552A4 jz 0x001552B7
    Push(c, c.ecx);  // 001552A6 push ecx
    c.eax = c.esp;  // 001552A7 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 001552A9 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 001552AD mov [eax], esi
    CallAt(c, 0x00154100, 0x001552B4);  // 001552AF call 0x00154100
    c.esp = c.esp + 0x4u;  // 001552B4 add esp, 0x04
loc_001552B7:
    c.ecx = R32(c.esp + 0x30u);  // 001552B7 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 001552BB pop edi
    c.esi = Pop(c);  // 001552BC pop esi
    c.ebp = Pop(c);  // 001552BD pop ebp
    W32(c.fs_base, c.ecx);  // 001552BE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001552C5 pop ebx
    c.esp = c.esp + 0x2Cu;  // 001552C6 add esp, 0x2C
    return Ret(c);  // 001552C9 ret
}

// BroScr_PlaneSpawnWingTurrets_50cal (00155610): (a plane) a plane's two wing guns made unless it is noturrets: two misc_turret entities of the weapon mg50cal_air_single and the model w_50cal put at tag_gunLeft and tag_gunRight and linked to them, kept on the plane under two keys, and the threads that use them started
void BroScr_PlaneSpawnWingTurrets_50cal(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00155610 push 0xFFFFFFFF
    Push(c, 0x36D4C5u);  // 00155612 push 0x36D4C5
    c.eax = R32(c.fs_base);  // 00155617 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015561D push eax
    W32(c.fs_base, c.esp);  // 0015561E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00155625 sub esp, 0x3C
    Push(c, c.ebx);  // 00155628 push ebx
    Push(c, c.ebp);  // 00155629 push ebp
    Push(c, c.esi);  // 0015562A push esi
    Push(c, c.edi);  // 0015562B push edi
    c.ebp = 0u;  // 0015562C xor ebp, ebp
    W32(c.esp + 0x10u, c.ebp);  // 0015562E mov [esp+0x10], ebp
    c.esi = R32(c.esp + 0x5Cu);  // 00155632 mov esi, [esp+0x5C]
    Push(c, 0x12Cu);  // 00155636 push 0x12C
    Push(c, c.esi);  // 0015563B push esi
    CallAt(c, R32(0x922B94u), 0x00155642);  // 0015563C call [0x00922B94]
    Push(c, 0xCu);  // 00155642 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015564A);  // 00155644 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0015564A add esp, 0x0C
    if (c.eax != c.ebp) {  // 0015564F jz 0x00155663
        W32(c.eax, 0x7F5BA0u);  // 00155651 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13A830u);  // 00155657 mov dword ptr [eax+0x04], 0x13A830
        W32(c.eax + 0x8u, c.esi);  // 0015565E mov [eax+0x08], esi
        goto loc_00155665;  // 00155661 jmp 0x00155665
    }
    c.eax = 0u;  // 00155663 xor eax, eax
loc_00155665:
    Push(c, c.ebp);  // 00155665 push ebp
    Push(c, c.eax);  // 00155666 push eax
    Push(c, c.esi);  // 00155667 push esi
    Push(c, c.ebp);  // 00155668 push ebp
    Push(c, c.ebp);  // 00155669 push ebp
    Push(c, c.ebp);  // 0015566A push ebp
    CallAt(c, R32(0x92216Cu), 0x00155671);  // 0015566B call [0x0092216C]
    Push(c, 0xCu);  // 00155671 push 0x0C
    CallAt(c, R32(0x922928u), 0x00155679);  // 00155673 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00155679 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0015567E jz 0x00155692
        W32(c.eax, 0x7F5BA0u);  // 00155680 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x143020u);  // 00155686 mov dword ptr [eax+0x04], 0x143020
        W32(c.eax + 0x8u, c.esi);  // 0015568D mov [eax+0x08], esi
        goto loc_00155694;  // 00155690 jmp 0x00155694
    }
    c.eax = 0u;  // 00155692 xor eax, eax
loc_00155694:
    Push(c, c.ebp);  // 00155694 push ebp
    Push(c, c.eax);  // 00155695 push eax
    Push(c, c.esi);  // 00155696 push esi
    Push(c, c.ebp);  // 00155697 push ebp
    Push(c, c.ebp);  // 00155698 push ebp
    Push(c, c.ebp);  // 00155699 push ebp
    CallAt(c, R32(0x92216Cu), 0x001556A0);  // 0015569A call [0x0092216C]
    Push(c, 0xCu);  // 001556A0 push 0x0C
    CallAt(c, R32(0x922928u), 0x001556A8);  // 001556A2 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 001556A8 add esp, 0x1C
    if (c.eax != c.ebp) {  // 001556AD jz 0x001556C1
        W32(c.eax, 0x7F5BA0u);  // 001556AF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x150CA0u);  // 001556B5 mov dword ptr [eax+0x04], 0x150CA0
        W32(c.eax + 0x8u, c.esi);  // 001556BC mov [eax+0x08], esi
        goto loc_001556C3;  // 001556BF jmp 0x001556C3
    }
    c.eax = 0u;  // 001556C1 xor eax, eax
loc_001556C3:
    Push(c, c.ebp);  // 001556C3 push ebp
    Push(c, c.eax);  // 001556C4 push eax
    Push(c, c.esi);  // 001556C5 push esi
    Push(c, c.ebp);  // 001556C6 push ebp
    Push(c, c.ebp);  // 001556C7 push ebp
    Push(c, c.ebp);  // 001556C8 push ebp
    CallAt(c, R32(0x92216Cu), 0x001556CF);  // 001556C9 call [0x0092216C]
    Push(c, 0xCu);  // 001556CF push 0x0C
    CallAt(c, R32(0x922928u), 0x001556D7);  // 001556D1 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 001556D7 add esp, 0x1C
    if (c.eax != c.ebp) {  // 001556DC jz 0x001556F0
        W32(c.eax, 0x7F5BA0u);  // 001556DE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1216D0u);  // 001556E4 mov dword ptr [eax+0x04], 0x1216D0
        W32(c.eax + 0x8u, c.esi);  // 001556EB mov [eax+0x08], esi
        goto loc_001556F2;  // 001556EE jmp 0x001556F2
    }
    c.eax = 0u;  // 001556F0 xor eax, eax
loc_001556F2:
    Push(c, c.ebp);  // 001556F2 push ebp
    Push(c, c.eax);  // 001556F3 push eax
    Push(c, c.esi);  // 001556F4 push esi
    Push(c, c.ebp);  // 001556F5 push ebp
    Push(c, c.ebp);  // 001556F6 push ebp
    Push(c, c.ebp);  // 001556F7 push ebp
    CallAt(c, R32(0x92216Cu), 0x001556FE);  // 001556F8 call [0x0092216C]
    Push(c, 0xCu);  // 001556FE push 0x0C
    CallAt(c, R32(0x922928u), 0x00155706);  // 00155700 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00155706 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0015570B jz 0x0015571F
        W32(c.eax, 0x7F5BA0u);  // 0015570D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x121790u);  // 00155713 mov dword ptr [eax+0x04], 0x121790
        W32(c.eax + 0x8u, c.esi);  // 0015571A mov [eax+0x08], esi
        goto loc_00155721;  // 0015571D jmp 0x00155721
    }
    c.eax = 0u;  // 0015571F xor eax, eax
loc_00155721:
    Push(c, c.ebp);  // 00155721 push ebp
    Push(c, c.eax);  // 00155722 push eax
    Push(c, c.esi);  // 00155723 push esi
    Push(c, c.ebp);  // 00155724 push ebp
    Push(c, c.ebp);  // 00155725 push ebp
    Push(c, c.ebp);  // 00155726 push ebp
    CallAt(c, R32(0x92216Cu), 0x0015572D);  // 00155727 call [0x0092216C]
    Push(c, c.esi);  // 0015572D push esi
    CallAt(c, 0x0011DB20, 0x00155733);  // 0015572E call 0x0011DB20
    c.edi = c.eax;  // 00155733 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00155735 add esp, 0x1C
    if (c.edi == c.ebp) {  // 0015573A jnz 0x00155741
        c.edi = 0x922E94u;  // 0015573C mov edi, 0x922E94
    }
    Push(c, 0x4AF51227u);  // 00155741 push 0x4AF51227
    c.ecx = c.edi;  // 00155746 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015574D);  // 00155748 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015574F jnz 0x00155763
        c.eax = R32(0x922EC0u);  // 00155751 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00155756 push eax
        Push(c, 0x4AF51227u);  // 00155757 push 0x4AF51227
        c.ecx = c.edi;  // 0015575C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00155763);  // 0015575E call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x60u);  // 00155763 mov edi, [esp+0x60]
    W32(c.eax, c.ebp);  // 00155767 mov [eax], ebp
    if (c.edi == R32(0x922EC0u)) goto loc_001557A6;  // 0015576F jz 0x001557A6
    Push(c, 0x10u);  // 00155771 push 0x10
    CallAt(c, R32(0x922928u), 0x00155779);  // 00155773 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00155779 add esp, 0x04
    if (c.eax != c.ebp) {  // 0015577E jz 0x00155795
        W32(c.eax, 0x7F4A1Cu);  // 00155780 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1522E0u);  // 00155786 mov dword ptr [eax+0x04], 0x1522E0
        W32(c.eax + 0x8u, c.esi);  // 0015578D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00155790 mov [eax+0x0C], edi
        goto loc_00155797;  // 00155793 jmp 0x00155797
    }
    c.eax = 0u;  // 00155795 xor eax, eax
loc_00155797:
    Push(c, c.ebp);  // 00155797 push ebp
    Push(c, c.eax);  // 00155798 push eax
    Push(c, c.esi);  // 00155799 push esi
    Push(c, c.ebp);  // 0015579A push ebp
    Push(c, c.ebp);  // 0015579B push ebp
    Push(c, c.ebp);  // 0015579C push ebp
    CallAt(c, R32(0x92216Cu), 0x001557A3);  // 0015579D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001557A3 add esp, 0x18
loc_001557A6:
    c.eax = c.esp + 0x18u;  // 001557A6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001557AA push eax
    c.ecx = c.esp + 0x60u;  // 001557AB lea ecx, [esp+0x60]
    CallAt(c, 0x0011A0D0, 0x001557B4);  // 001557AF call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ebx = 0x1u;  // 001557B6 mov ebx, 0x01
    W32(c.esp + 0x54u, c.ebp);  // 001557BB mov [esp+0x54], ebp
    W32(c.esp + 0x10u, c.ebx);  // 001557BF mov [esp+0x10], ebx
    if (ua != ub) {  // 001557C3 jz 0x001557F7
        c.ecx = c.esp + 0x60u;  // 001557C5 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 001557C9 push ecx
        c.ecx = c.esp + 0x60u;  // 001557CA lea ecx, [esp+0x60]
        CallAt(c, 0x0011A0D0, 0x001557D3);  // 001557CE call 0x0011A0D0
        W32(c.esp + 0x54u, c.ebx);  // 001557D3 mov [esp+0x54], ebx
        Push(c, 0x7F60B4u);  // 001557D7 push 0x7F60B4
        c.ebx = 0x3u;  // 001557DC mov ebx, 0x03
        Push(c, c.eax);  // 001557E1 push eax
        W32(c.esp + 0x18u, c.ebx);  // 001557E2 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x001557EB);  // 001557E6 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001557EB add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 001557F0 mov byte ptr [esp+0x5C], 0x01
        if (ua != 0) goto loc_001557FC;  // 001557F5 jnz 0x001557FC
    }
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 001557F7 mov byte ptr [esp+0x5C], 0x00
loc_001557FC:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x54u, c.ebp);  // 001557FF mov [esp+0x54], ebp
    if ((ua & ub) != 0) {  // 00155803 jz 0x00155815
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00155805 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x60u;  // 00155808 lea ecx, [esp+0x60]
        W32(c.esp + 0x10u, c.ebx);  // 0015580C mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x00155815);  // 00155810 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00155818 mov dword ptr [esp+0x54], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00155820 jz 0x0015582B
        c.ecx = c.esp + 0x18u;  // 00155822 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x0015582B);  // 00155826 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 0015582B mov al, byte ptr [esp+0x5C]
    if ((c.eax & 0xFF) == 0) {  // 00155831 jnz 0x00155E34
        Push(c, 0x824E6Cu);  // 00155837 push 0x824E6C
        c.ecx = c.esp + 0x64u;  // 0015583C lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x00155845);  // 00155840 call 0x0011EB50
        Push(c, 0x839E8Cu);  // 00155845 push 0x839E8C
        c.ecx = c.esp + 0x60u;  // 0015584A lea ecx, [esp+0x60]
        W32(c.esp + 0x58u, 0x2u);  // 0015584E mov dword ptr [esp+0x58], 0x02
        CallAt(c, 0x0011EB50, 0x0015585B);  // 00155856 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0015585B xorps xmm0, xmm0
        Push(c, c.ebp);  // 0015585E push ebp
        c.edx = c.esp + 0x64u;  // 0015585F lea edx, [esp+0x64]
        Push(c, c.edx);  // 00155863 push edx
        c.eax = c.esp + 0x24u;  // 00155864 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00155868 push eax
        c.ecx = c.esp + 0x68u;  // 00155869 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 0015586D push ecx
        W8(c.esp + 0x64u, uint8_t(0x3u));  // 0015586E mov byte ptr [esp+0x64], 0x03
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00155873 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00155879 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0015587F movss [esp+0x34], xmm0
        CallAt(c, R32(0x922300u), 0x0015588B);  // 00155885 call [0x00922300]
        Push(c, c.esi);  // 0015588B push esi
        c.ebp = c.eax;  // 0015588C mov ebp, eax
        CallAt(c, 0x0011DB20, 0x00155893);  // 0015588E call 0x0011DB20
        c.edi = c.eax;  // 00155893 mov edi, eax
        c.esp = c.esp + 0x14u;  // 00155895 add esp, 0x14
        if (c.edi == 0) {  // 0015589A jnz 0x001558A1
            c.edi = 0x922E94u;  // 0015589C mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 001558A1 push 0xEF6522F9
        c.ecx = c.edi;  // 001558A6 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001558AD);  // 001558A8 call 0x0011DB70
        if (c.eax == 0) {  // 001558AF jnz 0x001558BE
            Push(c, c.eax);  // 001558B1 push eax
            Push(c, 0xEF6522F9u);  // 001558B2 push 0xEF6522F9
            c.ecx = c.edi;  // 001558B7 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001558BE);  // 001558B9 call 0x0011EA10
        }
        c.ecx = c.esp + 0x5Cu;  // 001558BE lea ecx, [esp+0x5C]
        W32(c.eax, c.ebp);  // 001558C2 mov [eax], ebp
        W8(c.esp + 0x54u, uint8_t(0x2u));  // 001558C4 mov byte ptr [esp+0x54], 0x02
        CallAt(c, 0x0011D640, 0x001558CE);  // 001558C9 call 0x0011D640
        c.ecx = c.esp + 0x60u;  // 001558CE lea ecx, [esp+0x60]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 001558D2 mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001558DF);  // 001558DA call 0x0011D640
        Push(c, 0x824E6Cu);  // 001558DF push 0x824E6C
        c.ecx = c.esp + 0x64u;  // 001558E4 lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x001558ED);  // 001558E8 call 0x0011EB50
        c.ebx = 0x4u;  // 001558ED mov ebx, 0x04
        Push(c, 0x839E8Cu);  // 001558F2 push 0x839E8C
        c.ecx = c.esp + 0x60u;  // 001558F7 lea ecx, [esp+0x60]
        W32(c.esp + 0x58u, c.ebx);  // 001558FB mov [esp+0x58], ebx
        CallAt(c, 0x0011EB50, 0x00155904);  // 001558FF call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00155904 xorps xmm0, xmm0
        Push(c, 0x0u);  // 00155907 push 0x00
        c.edx = c.esp + 0x64u;  // 00155909 lea edx, [esp+0x64]
        Push(c, c.edx);  // 0015590D push edx
        c.eax = c.esp + 0x24u;  // 0015590E lea eax, [esp+0x24]
        Push(c, c.eax);  // 00155912 push eax
        c.ecx = c.esp + 0x68u;  // 00155913 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00155917 push ecx
        W8(c.esp + 0x64u, uint8_t(0x5u));  // 00155918 mov byte ptr [esp+0x64], 0x05
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0015591D movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00155923 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00155929 movss [esp+0x34], xmm0
        CallAt(c, R32(0x922300u), 0x00155935);  // 0015592F call [0x00922300]
        Push(c, c.esi);  // 00155935 push esi
        c.ebp = c.eax;  // 00155936 mov ebp, eax
        CallAt(c, 0x0011DB20, 0x0015593D);  // 00155938 call 0x0011DB20
        c.edi = c.eax;  // 0015593D mov edi, eax
        c.esp = c.esp + 0x14u;  // 0015593F add esp, 0x14
        if (c.edi == 0) {  // 00155944 jnz 0x0015594B
            c.edi = 0x922E94u;  // 00155946 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 0015594B push 0xEEAD8089
        c.ecx = c.edi;  // 00155950 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155957);  // 00155952 call 0x0011DB70
        if (c.eax == 0) {  // 00155959 jnz 0x00155968
            Push(c, c.eax);  // 0015595B push eax
            Push(c, 0xEEAD8089u);  // 0015595C push 0xEEAD8089
            c.ecx = c.edi;  // 00155961 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155968);  // 00155963 call 0x0011EA10
        }
        c.ecx = c.esp + 0x5Cu;  // 00155968 lea ecx, [esp+0x5C]
        W32(c.eax, c.ebp);  // 0015596C mov [eax], ebp
        W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 0015596E mov byte ptr [esp+0x54], bl
        CallAt(c, 0x0011D640, 0x00155977);  // 00155972 call 0x0011D640
        c.ebx = c.ebx | 0xFFFFFFFFu;  // 00155977 or ebx, 0xFFFFFFFF
        c.ecx = c.esp + 0x60u;  // 0015597A lea ecx, [esp+0x60]
        W32(c.esp + 0x54u, c.ebx);  // 0015597E mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00155987);  // 00155982 call 0x0011D640
        Push(c, c.esi);  // 00155987 push esi
        CallAt(c, 0x0011DB20, 0x0015598D);  // 00155988 call 0x0011DB20
        c.edi = c.eax;  // 0015598D mov edi, eax
        c.esp = c.esp + 0x4u;  // 0015598F add esp, 0x04
        if (c.edi == 0) {  // 00155994 jnz 0x0015599B
            c.edi = 0x922E94u;  // 00155996 mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 0015599B push 0xEF6522F9
        c.ecx = c.edi;  // 001559A0 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001559A7);  // 001559A2 call 0x0011DB70
        if (c.eax == 0) {  // 001559A9 jnz 0x001559B8
            Push(c, c.eax);  // 001559AB push eax
            Push(c, 0xEF6522F9u);  // 001559AC push 0xEF6522F9
            c.ecx = c.edi;  // 001559B1 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001559B8);  // 001559B3 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001559B8 mov eax, [eax]
        Push(c, 0xDC26D84Cu);  // 001559BA push 0xDC26D84C
        Push(c, c.eax);  // 001559BF push eax
        CallAt(c, R32(0x922584u), 0x001559C6);  // 001559C0 call [0x00922584]
        Push(c, c.esi);  // 001559C6 push esi
        CallAt(c, 0x0011DB20, 0x001559CC);  // 001559C7 call 0x0011DB20
        c.edi = c.eax;  // 001559CC mov edi, eax
        c.esp = c.esp + 0xCu;  // 001559CE add esp, 0x0C
        if (c.edi == 0) {  // 001559D3 jnz 0x001559DA
            c.edi = 0x922E94u;  // 001559D5 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 001559DA push 0xEEAD8089
        c.ecx = c.edi;  // 001559DF mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001559E6);  // 001559E1 call 0x0011DB70
        if (c.eax == 0) {  // 001559E8 jnz 0x001559F7
            Push(c, c.eax);  // 001559EA push eax
            Push(c, 0xEEAD8089u);  // 001559EB push 0xEEAD8089
            c.ecx = c.edi;  // 001559F0 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001559F7);  // 001559F2 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001559F7 mov eax, [eax]
        Push(c, 0xDC26D84Cu);  // 001559F9 push 0xDC26D84C
        Push(c, c.eax);  // 001559FE push eax
        CallAt(c, R32(0x922584u), 0x00155A05);  // 001559FF call [0x00922584]
        c.esp = c.esp + 0x8u;  // 00155A05 add esp, 0x08
        Push(c, 0x824E64u);  // 00155A08 push 0x824E64
        c.ecx = c.esp + 0x60u;  // 00155A0D lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00155A16);  // 00155A11 call 0x0011EB50
        Push(c, c.esi);  // 00155A16 push esi
        W32(c.esp + 0x58u, 0x6u);  // 00155A17 mov dword ptr [esp+0x58], 0x06
        CallAt(c, 0x0011DB20, 0x00155A24);  // 00155A1F call 0x0011DB20
        c.edi = c.eax;  // 00155A24 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00155A26 add esp, 0x04
        if (c.edi == 0) {  // 00155A2B jnz 0x00155A32
            c.edi = 0x922E94u;  // 00155A2D mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 00155A32 push 0xEF6522F9
        c.ecx = c.edi;  // 00155A37 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155A3E);  // 00155A39 call 0x0011DB70
        if (c.eax == 0) {  // 00155A40 jnz 0x00155A4F
            Push(c, c.eax);  // 00155A42 push eax
            Push(c, 0xEF6522F9u);  // 00155A43 push 0xEF6522F9
            c.ecx = c.edi;  // 00155A48 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155A4F);  // 00155A4A call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155A4F mov eax, [eax]
        Push(c, 0x0u);  // 00155A51 push 0x00
        c.edx = c.esp + 0x60u;  // 00155A53 lea edx, [esp+0x60]
        Push(c, c.edx);  // 00155A57 push edx
        Push(c, c.eax);  // 00155A58 push eax
        CallAt(c, R32(0x922548u), 0x00155A5F);  // 00155A59 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00155A5F add esp, 0x0C
        c.ecx = c.esp + 0x5Cu;  // 00155A62 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, c.ebx);  // 00155A66 mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00155A6F);  // 00155A6A call 0x0011D640
        Push(c, 0x824E64u);  // 00155A6F push 0x824E64
        c.ecx = c.esp + 0x60u;  // 00155A74 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00155A7D);  // 00155A78 call 0x0011EB50
        Push(c, c.esi);  // 00155A7D push esi
        W32(c.esp + 0x58u, 0x7u);  // 00155A7E mov dword ptr [esp+0x58], 0x07
        CallAt(c, 0x0011DB20, 0x00155A8B);  // 00155A86 call 0x0011DB20
        c.edi = c.eax;  // 00155A8B mov edi, eax
        c.esp = c.esp + 0x4u;  // 00155A8D add esp, 0x04
        if (c.edi == 0) {  // 00155A92 jnz 0x00155A99
            c.edi = 0x922E94u;  // 00155A94 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00155A99 push 0xEEAD8089
        c.ecx = c.edi;  // 00155A9E mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155AA5);  // 00155AA0 call 0x0011DB70
        if (c.eax == 0) {  // 00155AA7 jnz 0x00155AB6
            Push(c, c.eax);  // 00155AA9 push eax
            Push(c, 0xEEAD8089u);  // 00155AAA push 0xEEAD8089
            c.ecx = c.edi;  // 00155AAF mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155AB6);  // 00155AB1 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155AB6 mov eax, [eax]
        Push(c, 0x0u);  // 00155AB8 push 0x00
        c.ecx = c.esp + 0x60u;  // 00155ABA lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 00155ABE push ecx
        Push(c, c.eax);  // 00155ABF push eax
        CallAt(c, R32(0x922548u), 0x00155AC6);  // 00155AC0 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00155AC6 add esp, 0x0C
        c.ecx = c.esp + 0x5Cu;  // 00155AC9 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, c.ebx);  // 00155ACD mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00155AD6);  // 00155AD1 call 0x0011D640
        Push(c, 0x8057D4u);  // 00155AD6 push 0x8057D4
        c.ecx = c.esp + 0x60u;  // 00155ADB lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00155AE4);  // 00155ADF call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 00155AE4 movss xmm0, dword ptr [0x00922EB8]
        c.edx = c.esp + 0x5Cu;  // 00155AEC lea edx, [esp+0x5C]
        Push(c, c.edx);  // 00155AF0 push edx
        c.eax = c.esp + 0x20u;  // 00155AF1 lea eax, [esp+0x20]
        Push(c, c.eax);  // 00155AF5 push eax
        Push(c, c.esi);  // 00155AF6 push esi
        W32(c.esp + 0x60u, 0x8u);  // 00155AF7 mov dword ptr [esp+0x60], 0x08
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00155AFF movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00155B05 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00155B0B movss [esp+0x30], xmm0
        CallAt(c, R32(0x92261Cu), 0x00155B17);  // 00155B11 call [0x0092261C]
        c.ecx = R32(c.esp + 0x30u);  // 00155B17 mov ecx, [esp+0x30]
        c.ebx = R32(c.esp + 0x28u);  // 00155B1B mov ebx, [esp+0x28]
        c.ebp = R32(c.esp + 0x2Cu);  // 00155B1F mov ebp, [esp+0x2C]
        Push(c, c.esi);  // 00155B23 push esi
        W32(c.esp + 0x58u, c.ecx);  // 00155B24 mov [esp+0x58], ecx
        CallAt(c, 0x0011DB20, 0x00155B2D);  // 00155B28 call 0x0011DB20
        c.edi = c.eax;  // 00155B2D mov edi, eax
        c.esp = c.esp + 0x10u;  // 00155B2F add esp, 0x10
        if (c.edi == 0) {  // 00155B34 jnz 0x00155B3B
            c.edi = 0x922E94u;  // 00155B36 mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 00155B3B push 0xEF6522F9
        c.ecx = c.edi;  // 00155B40 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155B47);  // 00155B42 call 0x0011DB70
        if (c.eax == 0) {  // 00155B49 jnz 0x00155B58
            Push(c, c.eax);  // 00155B4B push eax
            Push(c, 0xEF6522F9u);  // 00155B4C push 0xEF6522F9
            c.ecx = c.edi;  // 00155B51 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155B58);  // 00155B53 call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x48u);  // 00155B58 mov ecx, [esp+0x48]
        c.esp = c.esp - 0xCu;  // 00155B5C sub esp, 0x0C
        c.edx = c.esp;  // 00155B5F mov edx, esp
        W32(c.edx, c.ebx);  // 00155B61 mov [edx], ebx
        W32(c.edx + 0x4u, c.ebp);  // 00155B63 mov [edx+0x04], ebp
        W32(c.edx + 0x8u, c.ecx);  // 00155B66 mov [edx+0x08], ecx
        c.edx = R32(c.eax);  // 00155B69 mov edx, [eax]
        Push(c, c.edx);  // 00155B6B push edx
        CallAt(c, R32(0x922B24u), 0x00155B72);  // 00155B6C call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 00155B72 add esp, 0x10
        c.ecx = c.esp + 0x5Cu;  // 00155B75 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00155B79 mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00155B86);  // 00155B81 call 0x0011D640
        Push(c, 0x8057C4u);  // 00155B86 push 0x8057C4
        c.ecx = c.esp + 0x60u;  // 00155B8B lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00155B94);  // 00155B8F call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 00155B94 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x5Cu;  // 00155B9C lea eax, [esp+0x5C]
        Push(c, c.eax);  // 00155BA0 push eax
        c.ecx = c.esp + 0x20u;  // 00155BA1 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00155BA5 push ecx
        Push(c, c.esi);  // 00155BA6 push esi
        W32(c.esp + 0x60u, 0x9u);  // 00155BA7 mov dword ptr [esp+0x60], 0x09
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00155BAF movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00155BB5 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00155BBB movss [esp+0x30], xmm0
        CallAt(c, R32(0x92261Cu), 0x00155BC7);  // 00155BC1 call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 00155BC7 mov edx, [esp+0x30]
        c.ebp = R32(c.esp + 0x28u);  // 00155BCB mov ebp, [esp+0x28]
        c.ebx = R32(c.esp + 0x2Cu);  // 00155BCF mov ebx, [esp+0x2C]
        Push(c, c.esi);  // 00155BD3 push esi
        W32(c.esp + 0x58u, c.edx);  // 00155BD4 mov [esp+0x58], edx
        CallAt(c, 0x0011DB20, 0x00155BDD);  // 00155BD8 call 0x0011DB20
        c.edi = c.eax;  // 00155BDD mov edi, eax
        c.esp = c.esp + 0x10u;  // 00155BDF add esp, 0x10
        if (c.edi == 0) {  // 00155BE4 jnz 0x00155BEB
            c.edi = 0x922E94u;  // 00155BE6 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00155BEB push 0xEEAD8089
        c.ecx = c.edi;  // 00155BF0 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155BF7);  // 00155BF2 call 0x0011DB70
        if (c.eax == 0) {  // 00155BF9 jnz 0x00155C08
            Push(c, c.eax);  // 00155BFB push eax
            Push(c, 0xEEAD8089u);  // 00155BFC push 0xEEAD8089
            c.ecx = c.edi;  // 00155C01 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155C08);  // 00155C03 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155C08 mov eax, [eax]
        c.edx = R32(c.esp + 0x48u);  // 00155C0A mov edx, [esp+0x48]
        c.esp = c.esp - 0xCu;  // 00155C0E sub esp, 0x0C
        c.ecx = c.esp;  // 00155C11 mov ecx, esp
        W32(c.ecx, c.ebp);  // 00155C13 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 00155C15 mov [ecx+0x04], ebx
        Push(c, c.eax);  // 00155C18 push eax
        W32(c.ecx + 0x8u, c.edx);  // 00155C19 mov [ecx+0x08], edx
        CallAt(c, R32(0x922B24u), 0x00155C22);  // 00155C1C call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 00155C22 add esp, 0x10
        c.ecx = c.esp + 0x5Cu;  // 00155C25 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00155C29 mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00155C36);  // 00155C31 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 00155C36 lea ecx, [esp+0x1C]
        Push(c, c.esi);  // 00155C3A push esi
        Push(c, c.ecx);  // 00155C3B push ecx
        CallAt(c, R32(0x922BA0u), 0x00155C42);  // 00155C3C call [0x00922BA0]
        c.edx = R32(c.eax + 0x8u);  // 00155C42 mov edx, [eax+0x08]
        c.ebx = R32(c.eax);  // 00155C45 mov ebx, [eax]
        c.ebp = R32(c.eax + 0x4u);  // 00155C47 mov ebp, [eax+0x04]
        Push(c, c.esi);  // 00155C4A push esi
        W32(c.esp + 0x3Cu, c.edx);  // 00155C4B mov [esp+0x3C], edx
        CallAt(c, 0x0011DB20, 0x00155C54);  // 00155C4F call 0x0011DB20
        c.edi = c.eax;  // 00155C54 mov edi, eax
        c.esp = c.esp + 0xCu;  // 00155C56 add esp, 0x0C
        if (c.edi == 0) {  // 00155C5B jnz 0x00155C62
            c.edi = 0x922E94u;  // 00155C5D mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 00155C62 push 0xEF6522F9
        c.ecx = c.edi;  // 00155C67 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155C6E);  // 00155C69 call 0x0011DB70
        if (c.eax == 0) {  // 00155C70 jnz 0x00155C7F
            Push(c, c.eax);  // 00155C72 push eax
            Push(c, 0xEF6522F9u);  // 00155C73 push 0xEF6522F9
            c.ecx = c.edi;  // 00155C78 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155C7F);  // 00155C7A call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155C7F mov eax, [eax]
        c.edx = R32(c.esp + 0x30u);  // 00155C81 mov edx, [esp+0x30]
        c.esp = c.esp - 0xCu;  // 00155C85 sub esp, 0x0C
        c.ecx = c.esp;  // 00155C88 mov ecx, esp
        W32(c.ecx, c.ebx);  // 00155C8A mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 00155C8C mov [ecx+0x04], ebp
        Push(c, c.eax);  // 00155C8F push eax
        W32(c.ecx + 0x8u, c.edx);  // 00155C90 mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x00155C99);  // 00155C93 call [0x00922BA4]
        c.ecx = c.esp + 0x2Cu;  // 00155C99 lea ecx, [esp+0x2C]
        Push(c, c.esi);  // 00155C9D push esi
        Push(c, c.ecx);  // 00155C9E push ecx
        CallAt(c, R32(0x922BA0u), 0x00155CA5);  // 00155C9F call [0x00922BA0]
        c.edx = R32(c.eax + 0x8u);  // 00155CA5 mov edx, [eax+0x08]
        c.ebx = R32(c.eax);  // 00155CA8 mov ebx, [eax]
        c.ebp = R32(c.eax + 0x4u);  // 00155CAA mov ebp, [eax+0x04]
        Push(c, c.esi);  // 00155CAD push esi
        W32(c.esp + 0x4Cu, c.edx);  // 00155CAE mov [esp+0x4C], edx
        CallAt(c, 0x0011DB20, 0x00155CB7);  // 00155CB2 call 0x0011DB20
        c.edi = c.eax;  // 00155CB7 mov edi, eax
        c.esp = c.esp + 0x1Cu;  // 00155CB9 add esp, 0x1C
        if (c.edi == 0) {  // 00155CBE jnz 0x00155CC5
            c.edi = 0x922E94u;  // 00155CC0 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00155CC5 push 0xEEAD8089
        c.ecx = c.edi;  // 00155CCA mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155CD1);  // 00155CCC call 0x0011DB70
        if (c.eax == 0) {  // 00155CD3 jnz 0x00155CE2
            Push(c, c.eax);  // 00155CD5 push eax
            Push(c, 0xEEAD8089u);  // 00155CD6 push 0xEEAD8089
            c.ecx = c.edi;  // 00155CDB mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155CE2);  // 00155CDD call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155CE2 mov eax, [eax]
        c.edx = R32(c.esp + 0x30u);  // 00155CE4 mov edx, [esp+0x30]
        c.esp = c.esp - 0xCu;  // 00155CE8 sub esp, 0x0C
        c.ecx = c.esp;  // 00155CEB mov ecx, esp
        W32(c.ecx, c.ebx);  // 00155CED mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 00155CEF mov [ecx+0x04], ebp
        Push(c, c.eax);  // 00155CF2 push eax
        W32(c.ecx + 0x8u, c.edx);  // 00155CF3 mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x00155CFC);  // 00155CF6 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 00155CFC add esp, 0x10
        Push(c, 0x8057D4u);  // 00155CFF push 0x8057D4
        c.ecx = c.esp + 0x60u;  // 00155D04 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00155D0D);  // 00155D08 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00155D0D xorps xmm0, xmm0
        Push(c, c.esi);  // 00155D10 push esi
        W32(c.esp + 0x58u, 0xAu);  // 00155D11 mov dword ptr [esp+0x58], 0x0A
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00155D19 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00155D1F movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00155D25 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00155D2B movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00155D31 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00155D37 movss [esp+0x34], xmm0
        CallAt(c, 0x0011DB20, 0x00155D42);  // 00155D3D call 0x0011DB20
        c.edi = c.eax;  // 00155D42 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00155D44 add esp, 0x04
        if (c.edi == 0) {  // 00155D49 jnz 0x00155D50
            c.edi = 0x922E94u;  // 00155D4B mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 00155D50 push 0xEF6522F9
        c.ecx = c.edi;  // 00155D55 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155D5C);  // 00155D57 call 0x0011DB70
        if (c.eax == 0) {  // 00155D5E jnz 0x00155D6D
            Push(c, c.eax);  // 00155D60 push eax
            Push(c, 0xEF6522F9u);  // 00155D61 push 0xEF6522F9
            c.ecx = c.edi;  // 00155D66 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155D6D);  // 00155D68 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155D6D mov eax, [eax]
        Push(c, 0x0u);  // 00155D6F push 0x00
        c.ecx = c.esp + 0x20u;  // 00155D71 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00155D75 push ecx
        c.edx = c.esp + 0x30u;  // 00155D76 lea edx, [esp+0x30]
        Push(c, c.edx);  // 00155D7A push edx
        c.ecx = c.esp + 0x68u;  // 00155D7B lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 00155D7F push ecx
        Push(c, c.esi);  // 00155D80 push esi
        Push(c, c.eax);  // 00155D81 push eax
        CallAt(c, R32(0x9224F4u), 0x00155D88);  // 00155D82 call [0x009224F4]
        c.ebx = c.ebx | 0xFFFFFFFFu;  // 00155D88 or ebx, 0xFFFFFFFF
        c.esp = c.esp + 0x18u;  // 00155D8B add esp, 0x18
        c.ecx = c.esp + 0x5Cu;  // 00155D8E lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, c.ebx);  // 00155D92 mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00155D9B);  // 00155D96 call 0x0011D640
        Push(c, 0x8057C4u);  // 00155D9B push 0x8057C4
        c.ecx = c.esp + 0x18u;  // 00155DA0 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00155DA9);  // 00155DA4 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00155DA9 xorps xmm0, xmm0
        Push(c, c.esi);  // 00155DAC push esi
        W32(c.esp + 0x58u, 0xBu);  // 00155DAD mov dword ptr [esp+0x58], 0x0B
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00155DB5 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00155DBB movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00155DC1 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00155DC7 movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00155DCD movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00155DD3 movss [esp+0x4C], xmm0
        CallAt(c, 0x0011DB20, 0x00155DDE);  // 00155DD9 call 0x0011DB20
        c.edi = c.eax;  // 00155DDE mov edi, eax
        c.esp = c.esp + 0x4u;  // 00155DE0 add esp, 0x04
        if (c.edi == 0) {  // 00155DE5 jnz 0x00155DEC
            c.edi = 0x922E94u;  // 00155DE7 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00155DEC push 0xEEAD8089
        c.ecx = c.edi;  // 00155DF1 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00155DF8);  // 00155DF3 call 0x0011DB70
        if (c.eax == 0) {  // 00155DFA jnz 0x00155E09
            Push(c, c.eax);  // 00155DFC push eax
            Push(c, 0xEEAD8089u);  // 00155DFD push 0xEEAD8089
            c.ecx = c.edi;  // 00155E02 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00155E09);  // 00155E04 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00155E09 mov eax, [eax]
        Push(c, 0x0u);  // 00155E0B push 0x00
        c.edx = c.esp + 0x38u;  // 00155E0D lea edx, [esp+0x38]
        Push(c, c.edx);  // 00155E11 push edx
        c.ecx = c.esp + 0x48u;  // 00155E12 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00155E16 push ecx
        c.edx = c.esp + 0x20u;  // 00155E17 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00155E1B push edx
        Push(c, c.esi);  // 00155E1C push esi
        Push(c, c.eax);  // 00155E1D push eax
        CallAt(c, R32(0x9224F4u), 0x00155E24);  // 00155E1E call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 00155E24 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 00155E27 lea ecx, [esp+0x14]
        W32(c.esp + 0x54u, c.ebx);  // 00155E2B mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00155E34);  // 00155E2F call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00155E34 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00155E38 pop edi
    c.esi = Pop(c);  // 00155E39 pop esi
    c.ebp = Pop(c);  // 00155E3A pop ebp
    W32(c.fs_base, c.ecx);  // 00155E3B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00155E42 pop ebx
    c.esp = c.esp + 0x48u;  // 00155E43 add esp, 0x48
    return Ret(c);  // 00155E46 ret
}

// BroScr_PlaneSpawnWingTurrets_P47 (00155E50): (a plane) a P-47's two wing guns made unless it is noturrets: two misc_turret entities of the weapon P47_WING_TURRET and the model v_p47_guns put at tag_gunLeft and tag_gunRight and linked to them, kept on the plane under two keys, and the threads that use them started
void BroScr_PlaneSpawnWingTurrets_P47(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00155E50 push 0xFFFFFFFF
    Push(c, 0x36D551u);  // 00155E52 push 0x36D551
    c.eax = R32(c.fs_base);  // 00155E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00155E5D push eax
    W32(c.fs_base, c.esp);  // 00155E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 00155E65 sub esp, 0x3C
    Push(c, c.ebx);  // 00155E68 push ebx
    Push(c, c.ebp);  // 00155E69 push ebp
    c.ebp = 0u;  // 00155E6A xor ebp, ebp
    W32(c.esp + 0x8u, c.ebp);  // 00155E6C mov [esp+0x08], ebp
    c.eax = R32(0x922EE0u);  // 00155E70 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x480u);  // 00155E75 mov ecx, [eax+0x480]
    c.eax = c.eax + 0x480u;  // 00155E7B add eax, 0x480
    ua = c.ecx; ub = c.ebp;
    Push(c, c.esi);  // 00155E82 push esi
    Push(c, c.edi);  // 00155E83 push edi
    W32(c.esp + 0x14u, c.ebp);  // 00155E84 mov [esp+0x14], ebp
    if (ua != ub) {  // 00155E88 jz 0x00155E98
        Push(c, c.eax);  // 00155E8A push eax
        CallAt(c, R32(0x922494u), 0x00155E91);  // 00155E8B call [0x00922494]
        c.esp = c.esp + 0x4u;  // 00155E91 add esp, 0x04
        W32(c.esp + 0x14u, c.eax);  // 00155E94 mov [esp+0x14], eax
    }
    c.esi = R32(c.esp + 0x5Cu);  // 00155E98 mov esi, [esp+0x5C]
    Push(c, 0x12Cu);  // 00155E9C push 0x12C
    Push(c, c.esi);  // 00155EA1 push esi
    CallAt(c, R32(0x922B94u), 0x00155EA8);  // 00155EA2 call [0x00922B94]
    Push(c, 0xCu);  // 00155EA8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00155EB0);  // 00155EAA call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00155EB0 add esp, 0x0C
    if (c.eax != c.ebp) {  // 00155EB5 jz 0x00155EC9
        W32(c.eax, 0x7F5BA0u);  // 00155EB7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x13AAA0u);  // 00155EBD mov dword ptr [eax+0x04], 0x13AAA0
        W32(c.eax + 0x8u, c.esi);  // 00155EC4 mov [eax+0x08], esi
        goto loc_00155ECB;  // 00155EC7 jmp 0x00155ECB
    }
    c.eax = 0u;  // 00155EC9 xor eax, eax
loc_00155ECB:
    Push(c, c.ebp);  // 00155ECB push ebp
    Push(c, c.eax);  // 00155ECC push eax
    Push(c, c.esi);  // 00155ECD push esi
    Push(c, c.ebp);  // 00155ECE push ebp
    Push(c, c.ebp);  // 00155ECF push ebp
    Push(c, c.ebp);  // 00155ED0 push ebp
    CallAt(c, R32(0x92216Cu), 0x00155ED7);  // 00155ED1 call [0x0092216C]
    Push(c, 0xCu);  // 00155ED7 push 0x0C
    CallAt(c, R32(0x922928u), 0x00155EDF);  // 00155ED9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00155EDF add esp, 0x1C
    if (c.eax != c.ebp) {  // 00155EE4 jz 0x00155EF8
        W32(c.eax, 0x7F5BA0u);  // 00155EE6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x143460u);  // 00155EEC mov dword ptr [eax+0x04], 0x143460
        W32(c.eax + 0x8u, c.esi);  // 00155EF3 mov [eax+0x08], esi
        goto loc_00155EFA;  // 00155EF6 jmp 0x00155EFA
    }
    c.eax = 0u;  // 00155EF8 xor eax, eax
loc_00155EFA:
    Push(c, c.ebp);  // 00155EFA push ebp
    Push(c, c.eax);  // 00155EFB push eax
    Push(c, c.esi);  // 00155EFC push esi
    Push(c, c.ebp);  // 00155EFD push ebp
    Push(c, c.ebp);  // 00155EFE push ebp
    Push(c, c.ebp);  // 00155EFF push ebp
    CallAt(c, R32(0x92216Cu), 0x00155F06);  // 00155F00 call [0x0092216C]
    Push(c, 0xCu);  // 00155F06 push 0x0C
    CallAt(c, R32(0x922928u), 0x00155F0E);  // 00155F08 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00155F0E add esp, 0x1C
    if (c.eax != c.ebp) {  // 00155F13 jz 0x00155F27
        W32(c.eax, 0x7F5BA0u);  // 00155F15 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x150F50u);  // 00155F1B mov dword ptr [eax+0x04], 0x150F50
        W32(c.eax + 0x8u, c.esi);  // 00155F22 mov [eax+0x08], esi
        goto loc_00155F29;  // 00155F25 jmp 0x00155F29
    }
    c.eax = 0u;  // 00155F27 xor eax, eax
loc_00155F29:
    Push(c, c.ebp);  // 00155F29 push ebp
    Push(c, c.eax);  // 00155F2A push eax
    Push(c, c.esi);  // 00155F2B push esi
    Push(c, c.ebp);  // 00155F2C push ebp
    Push(c, c.ebp);  // 00155F2D push ebp
    Push(c, c.ebp);  // 00155F2E push ebp
    CallAt(c, R32(0x92216Cu), 0x00155F35);  // 00155F2F call [0x0092216C]
    Push(c, 0xCu);  // 00155F35 push 0x0C
    CallAt(c, R32(0x922928u), 0x00155F3D);  // 00155F37 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00155F3D add esp, 0x1C
    if (c.eax != c.ebp) {  // 00155F42 jz 0x00155F56
        W32(c.eax, 0x7F5BA0u);  // 00155F44 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x121940u);  // 00155F4A mov dword ptr [eax+0x04], 0x121940
        W32(c.eax + 0x8u, c.esi);  // 00155F51 mov [eax+0x08], esi
        goto loc_00155F58;  // 00155F54 jmp 0x00155F58
    }
    c.eax = 0u;  // 00155F56 xor eax, eax
loc_00155F58:
    Push(c, c.ebp);  // 00155F58 push ebp
    Push(c, c.eax);  // 00155F59 push eax
    Push(c, c.esi);  // 00155F5A push esi
    Push(c, c.ebp);  // 00155F5B push ebp
    Push(c, c.ebp);  // 00155F5C push ebp
    Push(c, c.ebp);  // 00155F5D push ebp
    CallAt(c, R32(0x92216Cu), 0x00155F64);  // 00155F5E call [0x0092216C]
    Push(c, 0xCu);  // 00155F64 push 0x0C
    CallAt(c, R32(0x922928u), 0x00155F6C);  // 00155F66 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00155F6C add esp, 0x1C
    if (c.eax != c.ebp) {  // 00155F71 jz 0x00155F85
        W32(c.eax, 0x7F5BA0u);  // 00155F73 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x121950u);  // 00155F79 mov dword ptr [eax+0x04], 0x121950
        W32(c.eax + 0x8u, c.esi);  // 00155F80 mov [eax+0x08], esi
        goto loc_00155F87;  // 00155F83 jmp 0x00155F87
    }
    c.eax = 0u;  // 00155F85 xor eax, eax
loc_00155F87:
    Push(c, c.ebp);  // 00155F87 push ebp
    Push(c, c.eax);  // 00155F88 push eax
    Push(c, c.esi);  // 00155F89 push esi
    Push(c, c.ebp);  // 00155F8A push ebp
    Push(c, c.ebp);  // 00155F8B push ebp
    Push(c, c.ebp);  // 00155F8C push ebp
    CallAt(c, R32(0x92216Cu), 0x00155F93);  // 00155F8D call [0x0092216C]
    Push(c, c.esi);  // 00155F93 push esi
    CallAt(c, 0x0011DB20, 0x00155F99);  // 00155F94 call 0x0011DB20
    c.edi = c.eax;  // 00155F99 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00155F9B add esp, 0x1C
    if (c.edi == c.ebp) {  // 00155FA0 jnz 0x00155FA7
        c.edi = 0x922E94u;  // 00155FA2 mov edi, 0x922E94
    }
    Push(c, 0x4AF51227u);  // 00155FA7 push 0x4AF51227
    c.ecx = c.edi;  // 00155FAC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00155FB3);  // 00155FAE call 0x0011DB70
    if (c.eax == c.ebp) {  // 00155FB5 jnz 0x00155FC9
        c.eax = R32(0x922EC0u);  // 00155FB7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00155FBC push eax
        Push(c, 0x4AF51227u);  // 00155FBD push 0x4AF51227
        c.ecx = c.edi;  // 00155FC2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00155FC9);  // 00155FC4 call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x60u);  // 00155FC9 mov edi, [esp+0x60]
    W32(c.eax, c.ebp);  // 00155FCD mov [eax], ebp
    if (c.edi == R32(0x922EC0u)) goto loc_0015600C;  // 00155FD5 jz 0x0015600C
    Push(c, 0x10u);  // 00155FD7 push 0x10
    CallAt(c, R32(0x922928u), 0x00155FDF);  // 00155FD9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00155FDF add esp, 0x04
    if (c.eax != c.ebp) {  // 00155FE4 jz 0x00155FFB
        W32(c.eax, 0x7F4A1Cu);  // 00155FE6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x1522E0u);  // 00155FEC mov dword ptr [eax+0x04], 0x1522E0
        W32(c.eax + 0x8u, c.esi);  // 00155FF3 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00155FF6 mov [eax+0x0C], edi
        goto loc_00155FFD;  // 00155FF9 jmp 0x00155FFD
    }
    c.eax = 0u;  // 00155FFB xor eax, eax
loc_00155FFD:
    Push(c, c.ebp);  // 00155FFD push ebp
    Push(c, c.eax);  // 00155FFE push eax
    Push(c, c.esi);  // 00155FFF push esi
    Push(c, c.ebp);  // 00156000 push ebp
    Push(c, c.ebp);  // 00156001 push ebp
    Push(c, c.ebp);  // 00156002 push ebp
    CallAt(c, R32(0x92216Cu), 0x00156009);  // 00156003 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00156009 add esp, 0x18
loc_0015600C:
    c.eax = c.esp + 0x18u;  // 0015600C lea eax, [esp+0x18]
    Push(c, c.eax);  // 00156010 push eax
    c.ecx = c.esp + 0x60u;  // 00156011 lea ecx, [esp+0x60]
    CallAt(c, 0x0011A0D0, 0x0015601A);  // 00156015 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ebx = 0x1u;  // 0015601C mov ebx, 0x01
    W32(c.esp + 0x54u, c.ebp);  // 00156021 mov [esp+0x54], ebp
    W32(c.esp + 0x10u, c.ebx);  // 00156025 mov [esp+0x10], ebx
    if (ua != ub) {  // 00156029 jz 0x0015605D
        c.ecx = c.esp + 0x60u;  // 0015602B lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 0015602F push ecx
        c.ecx = c.esp + 0x60u;  // 00156030 lea ecx, [esp+0x60]
        CallAt(c, 0x0011A0D0, 0x00156039);  // 00156034 call 0x0011A0D0
        W32(c.esp + 0x54u, c.ebx);  // 00156039 mov [esp+0x54], ebx
        Push(c, 0x7F60B4u);  // 0015603D push 0x7F60B4
        c.ebx = 0x3u;  // 00156042 mov ebx, 0x03
        Push(c, c.eax);  // 00156047 push eax
        W32(c.esp + 0x18u, c.ebx);  // 00156048 mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x00156051);  // 0015604C call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00156051 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00156056 mov byte ptr [esp+0x5C], 0x01
        if (ua != 0) goto loc_00156062;  // 0015605B jnz 0x00156062
    }
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 0015605D mov byte ptr [esp+0x5C], 0x00
loc_00156062:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x54u, c.ebp);  // 00156065 mov [esp+0x54], ebp
    if ((ua & ub) != 0) {  // 00156069 jz 0x0015607B
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0015606B and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x60u;  // 0015606E lea ecx, [esp+0x60]
        W32(c.esp + 0x10u, c.ebx);  // 00156072 mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x0015607B);  // 00156076 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0015607E mov dword ptr [esp+0x54], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 00156086 jz 0x00156091
        c.ecx = c.esp + 0x18u;  // 00156088 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x00156091);  // 0015608C call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x5Cu)));  // 00156091 mov al, byte ptr [esp+0x5C]
    if ((c.eax & 0xFF) == 0) {  // 00156097 jnz 0x001566A1
        Push(c, 0x824E80u);  // 0015609D push 0x824E80
        c.ecx = c.esp + 0x64u;  // 001560A2 lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x001560AB);  // 001560A6 call 0x0011EB50
        Push(c, 0x839E8Cu);  // 001560AB push 0x839E8C
        c.ecx = c.esp + 0x60u;  // 001560B0 lea ecx, [esp+0x60]
        W32(c.esp + 0x58u, 0x2u);  // 001560B4 mov dword ptr [esp+0x58], 0x02
        CallAt(c, 0x0011EB50, 0x001560C1);  // 001560BC call 0x0011EB50
        c.edx = R32(c.esp + 0x14u);  // 001560C1 mov edx, [esp+0x14]
        c.xmm[0] = X86Xmm{};  // 001560C5 xorps xmm0, xmm0
        Push(c, c.edx);  // 001560C8 push edx
        c.eax = c.esp + 0x64u;  // 001560C9 lea eax, [esp+0x64]
        Push(c, c.eax);  // 001560CD push eax
        c.ecx = c.esp + 0x24u;  // 001560CE lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 001560D2 push ecx
        c.edx = c.esp + 0x68u;  // 001560D3 lea edx, [esp+0x68]
        Push(c, c.edx);  // 001560D7 push edx
        W8(c.esp + 0x64u, uint8_t(0x3u));  // 001560D8 mov byte ptr [esp+0x64], 0x03
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001560DD movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001560E3 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001560E9 movss [esp+0x34], xmm0
        CallAt(c, R32(0x922300u), 0x001560F5);  // 001560EF call [0x00922300]
        Push(c, c.esi);  // 001560F5 push esi
        c.ebp = c.eax;  // 001560F6 mov ebp, eax
        CallAt(c, 0x0011DB20, 0x001560FD);  // 001560F8 call 0x0011DB20
        c.edi = c.eax;  // 001560FD mov edi, eax
        c.esp = c.esp + 0x14u;  // 001560FF add esp, 0x14
        if (c.edi == 0) {  // 00156104 jnz 0x0015610B
            c.edi = 0x922E94u;  // 00156106 mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 0015610B push 0xEF6522F9
        c.ecx = c.edi;  // 00156110 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156117);  // 00156112 call 0x0011DB70
        if (c.eax == 0) {  // 00156119 jnz 0x00156128
            Push(c, c.eax);  // 0015611B push eax
            Push(c, 0xEF6522F9u);  // 0015611C push 0xEF6522F9
            c.ecx = c.edi;  // 00156121 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156128);  // 00156123 call 0x0011EA10
        }
        c.ecx = c.esp + 0x5Cu;  // 00156128 lea ecx, [esp+0x5C]
        W32(c.eax, c.ebp);  // 0015612C mov [eax], ebp
        W8(c.esp + 0x54u, uint8_t(0x2u));  // 0015612E mov byte ptr [esp+0x54], 0x02
        CallAt(c, 0x0011D640, 0x00156138);  // 00156133 call 0x0011D640
        c.ecx = c.esp + 0x60u;  // 00156138 lea ecx, [esp+0x60]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0015613C mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00156149);  // 00156144 call 0x0011D640
        Push(c, 0x824E80u);  // 00156149 push 0x824E80
        c.ecx = c.esp + 0x64u;  // 0015614E lea ecx, [esp+0x64]
        CallAt(c, 0x0011EB50, 0x00156157);  // 00156152 call 0x0011EB50
        c.ebx = 0x4u;  // 00156157 mov ebx, 0x04
        Push(c, 0x839E8Cu);  // 0015615C push 0x839E8C
        c.ecx = c.esp + 0x60u;  // 00156161 lea ecx, [esp+0x60]
        W32(c.esp + 0x58u, c.ebx);  // 00156165 mov [esp+0x58], ebx
        CallAt(c, 0x0011EB50, 0x0015616E);  // 00156169 call 0x0011EB50
        c.eax = R32(c.esp + 0x14u);  // 0015616E mov eax, [esp+0x14]
        c.xmm[0] = X86Xmm{};  // 00156172 xorps xmm0, xmm0
        Push(c, c.eax);  // 00156175 push eax
        c.ecx = c.esp + 0x64u;  // 00156176 lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0015617A push ecx
        c.edx = c.esp + 0x24u;  // 0015617B lea edx, [esp+0x24]
        Push(c, c.edx);  // 0015617F push edx
        c.eax = c.esp + 0x68u;  // 00156180 lea eax, [esp+0x68]
        Push(c, c.eax);  // 00156184 push eax
        W8(c.esp + 0x64u, uint8_t(0x5u));  // 00156185 mov byte ptr [esp+0x64], 0x05
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0015618A movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00156190 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00156196 movss [esp+0x34], xmm0
        CallAt(c, R32(0x922300u), 0x001561A2);  // 0015619C call [0x00922300]
        Push(c, c.esi);  // 001561A2 push esi
        c.ebp = c.eax;  // 001561A3 mov ebp, eax
        CallAt(c, 0x0011DB20, 0x001561AA);  // 001561A5 call 0x0011DB20
        c.edi = c.eax;  // 001561AA mov edi, eax
        c.esp = c.esp + 0x14u;  // 001561AC add esp, 0x14
        if (c.edi == 0) {  // 001561B1 jnz 0x001561B8
            c.edi = 0x922E94u;  // 001561B3 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 001561B8 push 0xEEAD8089
        c.ecx = c.edi;  // 001561BD mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001561C4);  // 001561BF call 0x0011DB70
        if (c.eax == 0) {  // 001561C6 jnz 0x001561D5
            Push(c, c.eax);  // 001561C8 push eax
            Push(c, 0xEEAD8089u);  // 001561C9 push 0xEEAD8089
            c.ecx = c.edi;  // 001561CE mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001561D5);  // 001561D0 call 0x0011EA10
        }
        c.ecx = c.esp + 0x5Cu;  // 001561D5 lea ecx, [esp+0x5C]
        W32(c.eax, c.ebp);  // 001561D9 mov [eax], ebp
        W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 001561DB mov byte ptr [esp+0x54], bl
        CallAt(c, 0x0011D640, 0x001561E4);  // 001561DF call 0x0011D640
        c.ebx = c.ebx | 0xFFFFFFFFu;  // 001561E4 or ebx, 0xFFFFFFFF
        c.ecx = c.esp + 0x60u;  // 001561E7 lea ecx, [esp+0x60]
        W32(c.esp + 0x54u, c.ebx);  // 001561EB mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x001561F4);  // 001561EF call 0x0011D640
        Push(c, c.esi);  // 001561F4 push esi
        CallAt(c, 0x0011DB20, 0x001561FA);  // 001561F5 call 0x0011DB20
        c.edi = c.eax;  // 001561FA mov edi, eax
        c.esp = c.esp + 0x4u;  // 001561FC add esp, 0x04
        if (c.edi == 0) {  // 00156201 jnz 0x00156208
            c.edi = 0x922E94u;  // 00156203 mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 00156208 push 0xEF6522F9
        c.ecx = c.edi;  // 0015620D mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156214);  // 0015620F call 0x0011DB70
        if (c.eax == 0) {  // 00156216 jnz 0x00156225
            Push(c, c.eax);  // 00156218 push eax
            Push(c, 0xEF6522F9u);  // 00156219 push 0xEF6522F9
            c.ecx = c.edi;  // 0015621E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156225);  // 00156220 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00156225 mov eax, [eax]
        Push(c, 0xDC26D84Cu);  // 00156227 push 0xDC26D84C
        Push(c, c.eax);  // 0015622C push eax
        CallAt(c, R32(0x922584u), 0x00156233);  // 0015622D call [0x00922584]
        Push(c, c.esi);  // 00156233 push esi
        CallAt(c, 0x0011DB20, 0x00156239);  // 00156234 call 0x0011DB20
        c.edi = c.eax;  // 00156239 mov edi, eax
        c.esp = c.esp + 0xCu;  // 0015623B add esp, 0x0C
        if (c.edi == 0) {  // 00156240 jnz 0x00156247
            c.edi = 0x922E94u;  // 00156242 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00156247 push 0xEEAD8089
        c.ecx = c.edi;  // 0015624C mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156253);  // 0015624E call 0x0011DB70
        if (c.eax == 0) {  // 00156255 jnz 0x00156264
            Push(c, c.eax);  // 00156257 push eax
            Push(c, 0xEEAD8089u);  // 00156258 push 0xEEAD8089
            c.ecx = c.edi;  // 0015625D mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156264);  // 0015625F call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00156264 mov eax, [eax]
        Push(c, 0xDC26D84Cu);  // 00156266 push 0xDC26D84C
        Push(c, c.eax);  // 0015626B push eax
        CallAt(c, R32(0x922584u), 0x00156272);  // 0015626C call [0x00922584]
        c.esp = c.esp + 0x8u;  // 00156272 add esp, 0x08
        Push(c, 0x824D78u);  // 00156275 push 0x824D78
        c.ecx = c.esp + 0x60u;  // 0015627A lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00156283);  // 0015627E call 0x0011EB50
        Push(c, c.esi);  // 00156283 push esi
        W32(c.esp + 0x58u, 0x6u);  // 00156284 mov dword ptr [esp+0x58], 0x06
        CallAt(c, 0x0011DB20, 0x00156291);  // 0015628C call 0x0011DB20
        c.edi = c.eax;  // 00156291 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00156293 add esp, 0x04
        if (c.edi == 0) {  // 00156298 jnz 0x0015629F
            c.edi = 0x922E94u;  // 0015629A mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 0015629F push 0xEF6522F9
        c.ecx = c.edi;  // 001562A4 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001562AB);  // 001562A6 call 0x0011DB70
        if (c.eax == 0) {  // 001562AD jnz 0x001562BC
            Push(c, c.eax);  // 001562AF push eax
            Push(c, 0xEF6522F9u);  // 001562B0 push 0xEF6522F9
            c.ecx = c.edi;  // 001562B5 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001562BC);  // 001562B7 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001562BC mov eax, [eax]
        Push(c, 0x0u);  // 001562BE push 0x00
        c.ecx = c.esp + 0x60u;  // 001562C0 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 001562C4 push ecx
        Push(c, c.eax);  // 001562C5 push eax
        CallAt(c, R32(0x922548u), 0x001562CC);  // 001562C6 call [0x00922548]
        c.esp = c.esp + 0xCu;  // 001562CC add esp, 0x0C
        c.ecx = c.esp + 0x5Cu;  // 001562CF lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, c.ebx);  // 001562D3 mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x001562DC);  // 001562D7 call 0x0011D640
        Push(c, 0x824D78u);  // 001562DC push 0x824D78
        c.ecx = c.esp + 0x60u;  // 001562E1 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x001562EA);  // 001562E5 call 0x0011EB50
        Push(c, c.esi);  // 001562EA push esi
        W32(c.esp + 0x58u, 0x7u);  // 001562EB mov dword ptr [esp+0x58], 0x07
        CallAt(c, 0x0011DB20, 0x001562F8);  // 001562F3 call 0x0011DB20
        c.edi = c.eax;  // 001562F8 mov edi, eax
        c.esp = c.esp + 0x4u;  // 001562FA add esp, 0x04
        if (c.edi == 0) {  // 001562FF jnz 0x00156306
            c.edi = 0x922E94u;  // 00156301 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00156306 push 0xEEAD8089
        c.ecx = c.edi;  // 0015630B mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156312);  // 0015630D call 0x0011DB70
        if (c.eax == 0) {  // 00156314 jnz 0x00156323
            Push(c, c.eax);  // 00156316 push eax
            Push(c, 0xEEAD8089u);  // 00156317 push 0xEEAD8089
            c.ecx = c.edi;  // 0015631C mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156323);  // 0015631E call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00156323 mov eax, [eax]
        Push(c, 0x0u);  // 00156325 push 0x00
        c.edx = c.esp + 0x60u;  // 00156327 lea edx, [esp+0x60]
        Push(c, c.edx);  // 0015632B push edx
        Push(c, c.eax);  // 0015632C push eax
        CallAt(c, R32(0x922548u), 0x00156333);  // 0015632D call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00156333 add esp, 0x0C
        c.ecx = c.esp + 0x5Cu;  // 00156336 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, c.ebx);  // 0015633A mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00156343);  // 0015633E call 0x0011D640
        Push(c, 0x8057D4u);  // 00156343 push 0x8057D4
        c.ecx = c.esp + 0x60u;  // 00156348 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00156351);  // 0015634C call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 00156351 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x5Cu;  // 00156359 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 0015635D push eax
        c.ecx = c.esp + 0x20u;  // 0015635E lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00156362 push ecx
        Push(c, c.esi);  // 00156363 push esi
        W32(c.esp + 0x60u, 0x8u);  // 00156364 mov dword ptr [esp+0x60], 0x08
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0015636C movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00156372 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00156378 movss [esp+0x30], xmm0
        CallAt(c, R32(0x92261Cu), 0x00156384);  // 0015637E call [0x0092261C]
        c.edx = R32(c.esp + 0x30u);  // 00156384 mov edx, [esp+0x30]
        c.ebx = R32(c.esp + 0x28u);  // 00156388 mov ebx, [esp+0x28]
        c.ebp = R32(c.esp + 0x2Cu);  // 0015638C mov ebp, [esp+0x2C]
        Push(c, c.esi);  // 00156390 push esi
        W32(c.esp + 0x58u, c.edx);  // 00156391 mov [esp+0x58], edx
        CallAt(c, 0x0011DB20, 0x0015639A);  // 00156395 call 0x0011DB20
        c.edi = c.eax;  // 0015639A mov edi, eax
        c.esp = c.esp + 0x10u;  // 0015639C add esp, 0x10
        if (c.edi == 0) {  // 001563A1 jnz 0x001563A8
            c.edi = 0x922E94u;  // 001563A3 mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 001563A8 push 0xEF6522F9
        c.ecx = c.edi;  // 001563AD mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001563B4);  // 001563AF call 0x0011DB70
        if (c.eax == 0) {  // 001563B6 jnz 0x001563C5
            Push(c, c.eax);  // 001563B8 push eax
            Push(c, 0xEF6522F9u);  // 001563B9 push 0xEF6522F9
            c.ecx = c.edi;  // 001563BE mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001563C5);  // 001563C0 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001563C5 mov eax, [eax]
        c.edx = R32(c.esp + 0x48u);  // 001563C7 mov edx, [esp+0x48]
        c.esp = c.esp - 0xCu;  // 001563CB sub esp, 0x0C
        c.ecx = c.esp;  // 001563CE mov ecx, esp
        W32(c.ecx, c.ebx);  // 001563D0 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 001563D2 mov [ecx+0x04], ebp
        Push(c, c.eax);  // 001563D5 push eax
        W32(c.ecx + 0x8u, c.edx);  // 001563D6 mov [ecx+0x08], edx
        CallAt(c, R32(0x922B24u), 0x001563DF);  // 001563D9 call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 001563DF add esp, 0x10
        c.ecx = c.esp + 0x5Cu;  // 001563E2 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 001563E6 mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001563F3);  // 001563EE call 0x0011D640
        Push(c, 0x8057C4u);  // 001563F3 push 0x8057C4
        c.ecx = c.esp + 0x60u;  // 001563F8 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x00156401);  // 001563FC call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 00156401 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x5Cu;  // 00156409 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0015640D push ecx
        c.edx = c.esp + 0x20u;  // 0015640E lea edx, [esp+0x20]
        Push(c, c.edx);  // 00156412 push edx
        Push(c, c.esi);  // 00156413 push esi
        W32(c.esp + 0x60u, 0x9u);  // 00156414 mov dword ptr [esp+0x60], 0x09
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0015641C movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00156422 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00156428 movss [esp+0x30], xmm0
        CallAt(c, R32(0x92261Cu), 0x00156434);  // 0015642E call [0x0092261C]
        c.eax = R32(c.esp + 0x30u);  // 00156434 mov eax, [esp+0x30]
        c.ebp = R32(c.esp + 0x28u);  // 00156438 mov ebp, [esp+0x28]
        c.ebx = R32(c.esp + 0x2Cu);  // 0015643C mov ebx, [esp+0x2C]
        Push(c, c.esi);  // 00156440 push esi
        W32(c.esp + 0x58u, c.eax);  // 00156441 mov [esp+0x58], eax
        CallAt(c, 0x0011DB20, 0x0015644A);  // 00156445 call 0x0011DB20
        c.edi = c.eax;  // 0015644A mov edi, eax
        c.esp = c.esp + 0x10u;  // 0015644C add esp, 0x10
        if (c.edi == 0) {  // 00156451 jnz 0x00156458
            c.edi = 0x922E94u;  // 00156453 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00156458 push 0xEEAD8089
        c.ecx = c.edi;  // 0015645D mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156464);  // 0015645F call 0x0011DB70
        if (c.eax == 0) {  // 00156466 jnz 0x00156475
            Push(c, c.eax);  // 00156468 push eax
            Push(c, 0xEEAD8089u);  // 00156469 push 0xEEAD8089
            c.ecx = c.edi;  // 0015646E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156475);  // 00156470 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00156475 mov eax, [eax]
        c.edx = R32(c.esp + 0x48u);  // 00156477 mov edx, [esp+0x48]
        c.esp = c.esp - 0xCu;  // 0015647B sub esp, 0x0C
        c.ecx = c.esp;  // 0015647E mov ecx, esp
        W32(c.ecx, c.ebp);  // 00156480 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 00156482 mov [ecx+0x04], ebx
        Push(c, c.eax);  // 00156485 push eax
        W32(c.ecx + 0x8u, c.edx);  // 00156486 mov [ecx+0x08], edx
        CallAt(c, R32(0x922B24u), 0x0015648F);  // 00156489 call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 0015648F add esp, 0x10
        c.ecx = c.esp + 0x5Cu;  // 00156492 lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00156496 mov dword ptr [esp+0x54], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001564A3);  // 0015649E call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 001564A3 lea ecx, [esp+0x1C]
        Push(c, c.esi);  // 001564A7 push esi
        Push(c, c.ecx);  // 001564A8 push ecx
        CallAt(c, R32(0x922BA0u), 0x001564AF);  // 001564A9 call [0x00922BA0]
        c.edx = R32(c.eax + 0x8u);  // 001564AF mov edx, [eax+0x08]
        c.ebx = R32(c.eax);  // 001564B2 mov ebx, [eax]
        c.ebp = R32(c.eax + 0x4u);  // 001564B4 mov ebp, [eax+0x04]
        Push(c, c.esi);  // 001564B7 push esi
        W32(c.esp + 0x3Cu, c.edx);  // 001564B8 mov [esp+0x3C], edx
        CallAt(c, 0x0011DB20, 0x001564C1);  // 001564BC call 0x0011DB20
        c.edi = c.eax;  // 001564C1 mov edi, eax
        c.esp = c.esp + 0xCu;  // 001564C3 add esp, 0x0C
        if (c.edi == 0) {  // 001564C8 jnz 0x001564CF
            c.edi = 0x922E94u;  // 001564CA mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 001564CF push 0xEF6522F9
        c.ecx = c.edi;  // 001564D4 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001564DB);  // 001564D6 call 0x0011DB70
        if (c.eax == 0) {  // 001564DD jnz 0x001564EC
            Push(c, c.eax);  // 001564DF push eax
            Push(c, 0xEF6522F9u);  // 001564E0 push 0xEF6522F9
            c.ecx = c.edi;  // 001564E5 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001564EC);  // 001564E7 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001564EC mov eax, [eax]
        c.edx = R32(c.esp + 0x30u);  // 001564EE mov edx, [esp+0x30]
        c.esp = c.esp - 0xCu;  // 001564F2 sub esp, 0x0C
        c.ecx = c.esp;  // 001564F5 mov ecx, esp
        W32(c.ecx, c.ebx);  // 001564F7 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 001564F9 mov [ecx+0x04], ebp
        Push(c, c.eax);  // 001564FC push eax
        W32(c.ecx + 0x8u, c.edx);  // 001564FD mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x00156506);  // 00156500 call [0x00922BA4]
        c.ecx = c.esp + 0x2Cu;  // 00156506 lea ecx, [esp+0x2C]
        Push(c, c.esi);  // 0015650A push esi
        Push(c, c.ecx);  // 0015650B push ecx
        CallAt(c, R32(0x922BA0u), 0x00156512);  // 0015650C call [0x00922BA0]
        c.edx = R32(c.eax + 0x8u);  // 00156512 mov edx, [eax+0x08]
        c.ebx = R32(c.eax);  // 00156515 mov ebx, [eax]
        c.ebp = R32(c.eax + 0x4u);  // 00156517 mov ebp, [eax+0x04]
        Push(c, c.esi);  // 0015651A push esi
        W32(c.esp + 0x4Cu, c.edx);  // 0015651B mov [esp+0x4C], edx
        CallAt(c, 0x0011DB20, 0x00156524);  // 0015651F call 0x0011DB20
        c.edi = c.eax;  // 00156524 mov edi, eax
        c.esp = c.esp + 0x1Cu;  // 00156526 add esp, 0x1C
        if (c.edi == 0) {  // 0015652B jnz 0x00156532
            c.edi = 0x922E94u;  // 0015652D mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00156532 push 0xEEAD8089
        c.ecx = c.edi;  // 00156537 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015653E);  // 00156539 call 0x0011DB70
        if (c.eax == 0) {  // 00156540 jnz 0x0015654F
            Push(c, c.eax);  // 00156542 push eax
            Push(c, 0xEEAD8089u);  // 00156543 push 0xEEAD8089
            c.ecx = c.edi;  // 00156548 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015654F);  // 0015654A call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0015654F mov eax, [eax]
        c.edx = R32(c.esp + 0x30u);  // 00156551 mov edx, [esp+0x30]
        c.esp = c.esp - 0xCu;  // 00156555 sub esp, 0x0C
        c.ecx = c.esp;  // 00156558 mov ecx, esp
        W32(c.ecx, c.ebx);  // 0015655A mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 0015655C mov [ecx+0x04], ebp
        Push(c, c.eax);  // 0015655F push eax
        W32(c.ecx + 0x8u, c.edx);  // 00156560 mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x00156569);  // 00156563 call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 00156569 add esp, 0x10
        Push(c, 0x8057D4u);  // 0015656C push 0x8057D4
        c.ecx = c.esp + 0x60u;  // 00156571 lea ecx, [esp+0x60]
        CallAt(c, 0x0011EB50, 0x0015657A);  // 00156575 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 0015657A xorps xmm0, xmm0
        Push(c, c.esi);  // 0015657D push esi
        W32(c.esp + 0x58u, 0xAu);  // 0015657E mov dword ptr [esp+0x58], 0x0A
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00156586 movss [esp+0x20], xmm0
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0015658C movss [esp+0x24], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00156592 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00156598 movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0015659E movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001565A4 movss [esp+0x34], xmm0
        CallAt(c, 0x0011DB20, 0x001565AF);  // 001565AA call 0x0011DB20
        c.edi = c.eax;  // 001565AF mov edi, eax
        c.esp = c.esp + 0x4u;  // 001565B1 add esp, 0x04
        if (c.edi == 0) {  // 001565B6 jnz 0x001565BD
            c.edi = 0x922E94u;  // 001565B8 mov edi, 0x922E94
        }
        Push(c, 0xEF6522F9u);  // 001565BD push 0xEF6522F9
        c.ecx = c.edi;  // 001565C2 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001565C9);  // 001565C4 call 0x0011DB70
        if (c.eax == 0) {  // 001565CB jnz 0x001565DA
            Push(c, c.eax);  // 001565CD push eax
            Push(c, 0xEF6522F9u);  // 001565CE push 0xEF6522F9
            c.ecx = c.edi;  // 001565D3 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001565DA);  // 001565D5 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 001565DA mov eax, [eax]
        Push(c, 0x0u);  // 001565DC push 0x00
        c.ecx = c.esp + 0x20u;  // 001565DE lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 001565E2 push ecx
        c.edx = c.esp + 0x30u;  // 001565E3 lea edx, [esp+0x30]
        Push(c, c.edx);  // 001565E7 push edx
        c.ecx = c.esp + 0x68u;  // 001565E8 lea ecx, [esp+0x68]
        Push(c, c.ecx);  // 001565EC push ecx
        Push(c, c.esi);  // 001565ED push esi
        Push(c, c.eax);  // 001565EE push eax
        CallAt(c, R32(0x9224F4u), 0x001565F5);  // 001565EF call [0x009224F4]
        c.ebx = c.ebx | 0xFFFFFFFFu;  // 001565F5 or ebx, 0xFFFFFFFF
        c.esp = c.esp + 0x18u;  // 001565F8 add esp, 0x18
        c.ecx = c.esp + 0x5Cu;  // 001565FB lea ecx, [esp+0x5C]
        W32(c.esp + 0x54u, c.ebx);  // 001565FF mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x00156608);  // 00156603 call 0x0011D640
        Push(c, 0x8057C4u);  // 00156608 push 0x8057C4
        c.ecx = c.esp + 0x18u;  // 0015660D lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00156616);  // 00156611 call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00156616 xorps xmm0, xmm0
        Push(c, c.esi);  // 00156619 push esi
        W32(c.esp + 0x58u, 0xBu);  // 0015661A mov dword ptr [esp+0x58], 0x0B
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00156622 movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00156628 movss [esp+0x3C], xmm0
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0015662E movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00156634 movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0015663A movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00156640 movss [esp+0x4C], xmm0
        CallAt(c, 0x0011DB20, 0x0015664B);  // 00156646 call 0x0011DB20
        c.edi = c.eax;  // 0015664B mov edi, eax
        c.esp = c.esp + 0x4u;  // 0015664D add esp, 0x04
        if (c.edi == 0) {  // 00156652 jnz 0x00156659
            c.edi = 0x922E94u;  // 00156654 mov edi, 0x922E94
        }
        Push(c, 0xEEAD8089u);  // 00156659 push 0xEEAD8089
        c.ecx = c.edi;  // 0015665E mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156665);  // 00156660 call 0x0011DB70
        if (c.eax == 0) {  // 00156667 jnz 0x00156676
            Push(c, c.eax);  // 00156669 push eax
            Push(c, 0xEEAD8089u);  // 0015666A push 0xEEAD8089
            c.ecx = c.edi;  // 0015666F mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156676);  // 00156671 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00156676 mov eax, [eax]
        Push(c, 0x0u);  // 00156678 push 0x00
        c.edx = c.esp + 0x38u;  // 0015667A lea edx, [esp+0x38]
        Push(c, c.edx);  // 0015667E push edx
        c.ecx = c.esp + 0x48u;  // 0015667F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00156683 push ecx
        c.edx = c.esp + 0x20u;  // 00156684 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00156688 push edx
        Push(c, c.esi);  // 00156689 push esi
        Push(c, c.eax);  // 0015668A push eax
        CallAt(c, R32(0x9224F4u), 0x00156691);  // 0015668B call [0x009224F4]
        c.esp = c.esp + 0x18u;  // 00156691 add esp, 0x18
        c.ecx = c.esp + 0x14u;  // 00156694 lea ecx, [esp+0x14]
        W32(c.esp + 0x54u, c.ebx);  // 00156698 mov [esp+0x54], ebx
        CallAt(c, 0x0011D640, 0x001566A1);  // 0015669C call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 001566A1 mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 001566A5 pop edi
    c.esi = Pop(c);  // 001566A6 pop esi
    c.ebp = Pop(c);  // 001566A7 pop ebp
    W32(c.fs_base, c.ecx);  // 001566A8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001566AF pop ebx
    c.esp = c.esp + 0x48u;  // 001566B0 add esp, 0x48
    return Ret(c);  // 001566B3 ret
}

// BroScr_RespawnerThink (00156E70): (a spawner, the settings by value, a count, a name) a respawner's thread: until its count is used up, its delay waited (script_delay, or a random one between script_delay_min and script_delay_max), a free place in its group's count waited for, the AI spawned, named (_ai), given the settings (Scr_StartThread_ent_RespawnerAttributes) and its threads started; "finished spawning" notified after the last
void BroScr_RespawnerThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00156E70 push 0xFFFFFFFF
    Push(c, 0x36D5FCu);  // 00156E72 push 0x36D5FC
    c.eax = R32(c.fs_base);  // 00156E77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00156E7D push eax
    W32(c.fs_base, c.esp);  // 00156E7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00156E85 sub esp, 0x5C
    Push(c, c.ebx);  // 00156E88 push ebx
    Push(c, c.ebp);  // 00156E89 push ebp
    Push(c, c.esi);  // 00156E8A push esi
    Push(c, c.edi);  // 00156E8B push edi
    c.esi = R32(c.esp + 0x7Cu);  // 00156E8C mov esi, [esp+0x7C]
    Push(c, c.esi);  // 00156E90 push esi
    W32(c.esp + 0x78u, 0x1u);  // 00156E91 mov dword ptr [esp+0x78], 0x01
    CallAt(c, 0x0011DB20, 0x00156E9E);  // 00156E99 call 0x0011DB20
    c.edi = c.eax;  // 00156E9E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00156EA0 add esp, 0x04
    if (c.edi == 0) {  // 00156EA5 jnz 0x00156EAC
        c.edi = 0x922E94u;  // 00156EA7 mov edi, 0x922E94
    }
    Push(c, 0xAA3CDDDEu);  // 00156EAC push 0xAA3CDDDE
    c.ecx = c.edi;  // 00156EB1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00156EB8);  // 00156EB3 call 0x0011DB70
    if (c.eax == 0) {  // 00156EBA jnz 0x00156ED6
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00156EBC mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 00156EC1 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 00156EC5 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00156EC9 push ecx
        Push(c, 0xAA3CDDDEu);  // 00156ECA push 0xAA3CDDDE
        c.ecx = c.edi;  // 00156ECF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00156ED6);  // 00156ED1 call 0x0011EA10
    }
    Push(c, c.esi);  // 00156ED6 push esi
    W8(c.eax, uint8_t(0x1u));  // 00156ED7 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x00156EDF);  // 00156EDA call 0x0011DB20
    c.edi = c.eax;  // 00156EDF mov edi, eax
    c.esp = c.esp + 0x4u;  // 00156EE1 add esp, 0x04
    if (c.edi == 0) {  // 00156EE6 jnz 0x00156EED
        c.edi = 0x922E94u;  // 00156EE8 mov edi, 0x922E94
    }
    Push(c, 0x18B0887Bu);  // 00156EED push 0x18B0887B
    c.ecx = c.edi;  // 00156EF2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00156EF9);  // 00156EF4 call 0x0011DB70
    if (c.eax == 0) {  // 00156EFB jnz 0x00156F18
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00156EFD mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 00156F03 mov byte ptr [esp+0x1C], dl
        c.eax = R32(c.esp + 0x1Cu);  // 00156F07 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 00156F0B push eax
        Push(c, 0x18B0887Bu);  // 00156F0C push 0x18B0887B
        c.ecx = c.edi;  // 00156F11 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00156F18);  // 00156F13 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00156F18 mov byte ptr [eax], 0x00
    c.ecx = R32(0x922EE0u);  // 00156F1B mov ecx, [0x00922EE0]
    c.eax = R32(c.ecx + 0x188u);  // 00156F21 mov eax, [ecx+0x188]
    if (c.eax == R32(0x922EC0u)) goto loc_00156F59;  // 00156F2D jz 0x00156F59
    if (c.eax == 0) goto loc_00156F59;  // 00156F31 jz 0x00156F59
    c.edx = c.esp + 0x60u;  // 00156F33 lea edx, [esp+0x60]
    Push(c, c.esi);  // 00156F37 push esi
    Push(c, c.edx);  // 00156F38 push edx
    CallAt(c, R32(0x922B20u), 0x00156F3F);  // 00156F39 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00156F3F mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00156F41 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00156F44 mov eax, [eax+0x08]
    Push(c, c.eax);  // 00156F47 push eax
    Push(c, c.edx);  // 00156F48 push edx
    Push(c, c.ecx);  // 00156F49 push ecx
    CallAt(c, R32(0x92249Cu), 0x00156F50);  // 00156F4A call [0x0092249C]
    c.esp = c.esp + 0x14u;  // 00156F50 add esp, 0x14
    W32(c.esp + 0x18u, c.eax);  // 00156F53 mov [esp+0x18], eax
    goto loc_00156F61;  // 00156F57 jmp 0x00156F61
loc_00156F59:
    W32(c.esp + 0x18u, 0x0u);  // 00156F59 mov dword ptr [esp+0x18], 0x00
loc_00156F61:
    c.ebx = R32(c.esp + 0x80u);  // 00156F61 mov ebx, [esp+0x80]
    Push(c, c.ebx);  // 00156F68 push ebx
    CallAt(c, R32(0x922214u), 0x00156F6F);  // 00156F69 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00156F6F add esp, 0x04
    if (c.eax != 0) {  // 00156F74 jz 0x00156FFE
        Push(c, 0xC34930Du);  // 00156F7A push 0xC34930D
        Push(c, c.ebx);  // 00156F7F push ebx
        CallAt(c, R32(0x922188u), 0x00156F86);  // 00156F80 call [0x00922188]
        Push(c, c.ebx);  // 00156F86 push ebx
        CallAt(c, 0x0011DB20, 0x00156F8C);  // 00156F87 call 0x0011DB20
        c.edi = c.eax;  // 00156F8C mov edi, eax
        c.esp = c.esp + 0xCu;  // 00156F8E add esp, 0x0C
        if (c.edi == 0) {  // 00156F93 jnz 0x00156F9A
            c.edi = 0x922E94u;  // 00156F95 mov edi, 0x922E94
        }
        Push(c, 0x846E35F4u);  // 00156F9A push 0x846E35F4
        c.ecx = c.edi;  // 00156F9F mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156FA6);  // 00156FA1 call 0x0011DB70
        if (c.eax == 0) {  // 00156FA8 jnz 0x00156FBC
            c.eax = R32(0x922EC0u);  // 00156FAA mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00156FAF push eax
            Push(c, 0x846E35F4u);  // 00156FB0 push 0x846E35F4
            c.ecx = c.edi;  // 00156FB5 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156FBC);  // 00156FB7 call 0x0011EA10
        }
        Push(c, c.ebx);  // 00156FBC push ebx
        W32(c.eax, 0x0u);  // 00156FBD mov dword ptr [eax], 0x00
        CallAt(c, 0x0011DB20, 0x00156FC8);  // 00156FC3 call 0x0011DB20
        c.edi = c.eax;  // 00156FC8 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00156FCA add esp, 0x04
        if (c.edi == 0) {  // 00156FCF jnz 0x00156FD6
            c.edi = 0x922E94u;  // 00156FD1 mov edi, 0x922E94
        }
        Push(c, 0xAA7E54B7u);  // 00156FD6 push 0xAA7E54B7
        c.ecx = c.edi;  // 00156FDB mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00156FE2);  // 00156FDD call 0x0011DB70
        if (c.eax == 0) {  // 00156FE4 jnz 0x00156FF8
            c.eax = R32(0x922EC0u);  // 00156FE6 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00156FEB push eax
            Push(c, 0xAA7E54B7u);  // 00156FEC push 0xAA7E54B7
            c.ecx = c.edi;  // 00156FF1 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00156FF8);  // 00156FF3 call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 00156FF8 mov dword ptr [eax], 0x00
    }
    Push(c, 0xC34930Du);  // 00156FFE push 0xC34930D
    Push(c, c.esi);  // 00157003 push esi
    CallAt(c, R32(0x922188u), 0x0015700A);  // 00157004 call [0x00922188]
    Push(c, c.esi);  // 0015700A push esi
    CallAt(c, 0x0011DB20, 0x00157010);  // 0015700B call 0x0011DB20
    c.edi = c.eax;  // 00157010 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00157012 add esp, 0x0C
    if (c.edi == 0) {  // 00157017 jnz 0x0015701E
        c.edi = 0x922E94u;  // 00157019 mov edi, 0x922E94
    }
    Push(c, 0x788065EBu);  // 0015701E push 0x788065EB
    c.ecx = c.edi;  // 00157023 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015702A);  // 00157025 call 0x0011DB70
    if (c.eax == 0) {  // 0015702C jnz 0x00157048
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015702E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 00157033 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 00157037 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0015703B push ecx
        Push(c, 0x788065EBu);  // 0015703C push 0x788065EB
        c.ecx = c.edi;  // 00157041 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00157048);  // 00157043 call 0x0011EA10
    }
    Push(c, c.ebx);  // 00157048 push ebx
    W8(c.eax, uint8_t(0x1u));  // 00157049 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922214u), 0x00157052);  // 0015704C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00157052 add esp, 0x04
    ua = c.eax;
    c.eax = R32(0x922EC0u);  // 00157057 mov eax, [0x00922EC0]
    if (ua != 0) {  // 0015705C jz 0x0015709A
        c.edi = R32(c.esp + 0x164u);  // 0015705E mov edi, [esp+0x164]
        if (c.edi == c.eax) goto loc_001570DD;  // 00157067 jz 0x001570DD
        Push(c, c.ecx);  // 00157069 push ecx
        c.eax = c.esp;  // 0015706A mov eax, esp
        c.edx = c.esp + 0x16u;  // 0015706C lea edx, [esp+0x16]
        W32(c.esp + 0x60u, c.esp);  // 00157070 mov [esp+0x60], esp
        Push(c, c.edx);  // 00157074 push edx
        W32(c.eax, c.ebx);  // 00157075 mov [eax], ebx
        CallAt(c, 0x0012B730, 0x0015707C);  // 00157077 call 0x0012B730
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015707C mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0015707E add esp, 0x08
        if ((c.ecx & 0xFF) != 0) goto loc_001570DD;  // 00157083 jnz 0x001570DD
        Push(c, c.ecx);  // 00157085 push ecx
        c.eax = c.esp;  // 00157086 mov eax, esp
        W32(c.esp + 0x60u, c.esp);  // 00157088 mov [esp+0x60], esp
        W32(c.eax, c.ebx);  // 0015708C mov [eax], ebx
        CallAt(c, 0x0012B6F0, 0x00157093);  // 0015708E call 0x0012B6F0
        c.esp = c.esp + 0x4u;  // 00157093 add esp, 0x04
        W32(c.eax, c.edi);  // 00157096 mov [eax], edi
        goto loc_001570DD;  // 00157098 jmp 0x001570DD
    }
    c.ebp = R32(c.esp + 0x164u);  // 0015709A mov ebp, [esp+0x164]
    if (c.ebp == c.eax) goto loc_001570DD;  // 001570A3 jz 0x001570DD
    Push(c, c.esi);  // 001570A5 push esi
    CallAt(c, 0x0011DB20, 0x001570AB);  // 001570A6 call 0x0011DB20
    c.edi = c.eax;  // 001570AB mov edi, eax
    c.esp = c.esp + 0x4u;  // 001570AD add esp, 0x04
    if (c.edi == 0) {  // 001570B2 jnz 0x001570B9
        c.edi = 0x922E94u;  // 001570B4 mov edi, 0x922E94
    }
    Push(c, 0x5F01D656u);  // 001570B9 push 0x5F01D656
    c.ecx = c.edi;  // 001570BE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001570C5);  // 001570C0 call 0x0011DB70
    if (c.eax == 0) {  // 001570C7 jnz 0x001570DB
        c.eax = R32(0x922EC0u);  // 001570C9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001570CE push eax
        Push(c, 0x5F01D656u);  // 001570CF push 0x5F01D656
        c.ecx = c.edi;  // 001570D4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001570DB);  // 001570D6 call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 001570DB mov [eax], ebp
loc_001570DD:
    Push(c, c.esi);  // 001570DD push esi
    CallAt(c, R32(0x922B88u), 0x001570E4);  // 001570DE call [0x00922B88]
    c.ecx = R32(0x922EC0u);  // 001570E4 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 001570EA add esp, 0x04
    if (c.eax != c.ecx) goto loc_00157100;  // 001570EF jnz 0x00157100
    Push(c, 0x1u);  // 001570F1 push 0x01
    Push(c, c.esi);  // 001570F3 push esi
    CallAt(c, R32(0x922B8Cu), 0x001570FA);  // 001570F4 call [0x00922B8C]
    c.esp = c.esp + 0x8u;  // 001570FA add esp, 0x08
    // 001570FD lea ecx, [ecx] (filler)
loc_00157100:
    Push(c, c.esi);  // 00157100 push esi
    CallAt(c, R32(0x922214u), 0x00157107);  // 00157101 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00157107 add esp, 0x04
    if (c.eax == 0) goto loc_001571D6;  // 0015710C jz 0x001571D6
    Push(c, c.esi);  // 00157112 push esi
    CallAt(c, 0x0011DB20, 0x00157118);  // 00157113 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00157118 add esp, 0x04
    if (c.eax == 0) goto loc_001571D6;  // 0015711D jz 0x001571D6
    Push(c, 0x78063481u);  // 00157123 push 0x78063481
    c.ecx = c.eax;  // 00157128 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0015712F);  // 0015712A call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00157131 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 00157137 jz 0x0015713D
        c.eax = R32(c.eax);  // 00157139 mov eax, [eax]
        goto loc_0015713F;  // 0015713B jmp 0x0015713F
    }
    c.eax = c.ecx;  // 0015713D mov eax, ecx
loc_0015713F:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00157141 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_001571D6;  // 00157146 jz 0x001571D6
    Push(c, c.esi);  // 0015714C push esi
    CallAt(c, 0x0011DB20, 0x00157152);  // 0015714D call 0x0011DB20
    c.edi = c.eax;  // 00157152 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00157154 add esp, 0x04
    if (c.edi == 0) {  // 00157159 jnz 0x00157160
        c.edi = 0x922E94u;  // 0015715B mov edi, 0x922E94
    }
    Push(c, 0x78063481u);  // 00157160 push 0x78063481
    c.ecx = c.edi;  // 00157165 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015716C);  // 00157167 call 0x0011DB70
    if (c.eax == 0) {  // 0015716E jnz 0x00157182
        c.eax = R32(0x922EC0u);  // 00157170 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00157175 push eax
        Push(c, 0x78063481u);  // 00157176 push 0x78063481
        c.ecx = c.edi;  // 0015717B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00157182);  // 0015717D call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00157182 mov eax, [eax]
    Push(c, c.eax);  // 00157184 push eax
    Push(c, c.esi);  // 00157185 push esi
    CallAt(c, R32(0x922B8Cu), 0x0015718C);  // 00157186 call [0x00922B8C]
    Push(c, 0x9767CF68u);  // 0015718C push 0x9767CF68
    Push(c, c.esi);  // 00157191 push esi
    CallAt(c, R32(0x9221A4u), 0x00157198);  // 00157192 call [0x009221A4]
    Push(c, c.esi);  // 00157198 push esi
    CallAt(c, 0x0011DB20, 0x0015719E);  // 00157199 call 0x0011DB20
    c.edi = c.eax;  // 0015719E mov edi, eax
    c.esp = c.esp + 0x14u;  // 001571A0 add esp, 0x14
    if (c.edi == 0) {  // 001571A5 jnz 0x001571AC
        c.edi = 0x922E94u;  // 001571A7 mov edi, 0x922E94
    }
    Push(c, 0x78063481u);  // 001571AC push 0x78063481
    c.ecx = c.edi;  // 001571B1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001571B8);  // 001571B3 call 0x0011DB70
    if (c.eax == 0) {  // 001571BA jnz 0x001571CE
        c.eax = R32(0x922EC0u);  // 001571BC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001571C1 push eax
        Push(c, 0x78063481u);  // 001571C2 push 0x78063481
        c.ecx = c.edi;  // 001571C7 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001571CE);  // 001571C9 call 0x0011EA10
    }
    c.ecx = R32(0x922EBCu);  // 001571CE mov ecx, [0x00922EBC]
    W32(c.eax, c.ecx);  // 001571D4 mov [eax], ecx
loc_001571D6:
    Push(c, c.esi);  // 001571D6 push esi
    CallAt(c, R32(0x922B88u), 0x001571DD);  // 001571D7 call [0x00922B88]
    c.edx = 0u;  // 001571DD xor edx, edx
    c.esp = c.esp + 0x4u;  // 001571DF add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x1u)) ? 1u : 0u);  // 001571E5 setl dl
    c.eax = c.edx;  // 001571E8 mov eax, edx
    if (c.eax != 0) {  // 001571EC jz 0x00157200
        Push(c, 0x3F800000u);  // 001571EE push 0x3F800000
        CallAt(c, 0x0011E4F0, 0x001571F8);  // 001571F3 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 001571F8 add esp, 0x04
        goto loc_00157100;  // 001571FB jmp 0x00157100
    }
    Push(c, c.ecx);  // 00157200 push ecx
    c.eax = c.esp;  // 00157201 mov eax, esp
    W32(c.eax, c.esi);  // 00157203 mov [eax], esi
    c.eax = c.esp + 0x16u;  // 00157205 lea eax, [esp+0x16]
    W32(c.esp + 0x34u, c.esp);  // 00157209 mov [esp+0x34], esp
    Push(c, c.eax);  // 0015720D push eax
    CallAt(c, 0x00193280, 0x00157213);  // 0015720E call 0x00193280
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00157213 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00157215 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0015721A jz 0x00157264
        Push(c, c.ecx);  // 0015721C push ecx
        c.eax = c.esp;  // 0015721D mov eax, esp
        W32(c.esp + 0x34u, c.esp);  // 0015721F mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 00157223 mov [eax], esi
        CallAt(c, 0x00193230, 0x0015722A);  // 00157225 call 0x00193230
        c.ecx = R32(c.eax);  // 0015722A mov ecx, [eax]
        c.edx = c.ecx;  // 0015722C mov edx, ecx
        Push(c, c.edx);  // 0015722E push edx
        W32(c.esp + 0x28u, c.ecx);  // 0015722F mov [esp+0x28], ecx
        CallAt(c, 0x0011E4F0, 0x00157238);  // 00157233 call 0x0011E4F0
        LoadSS(c, 0, R32(0x922EACu));  // 00157238 movss xmm0, dword ptr [0x00922EAC]
        c.esp = c.esp + 0x4u;  // 00157240 add esp, 0x04
        c.eax = c.esp;  // 00157243 mov eax, esp
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00157245 movss [esp+0x28], xmm0
        W32(c.esp + 0x34u, c.esp);  // 0015724B mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 0015724F mov [eax], esi
        CallAt(c, 0x00193230, 0x00157256);  // 00157251 call 0x00193230
        c.ecx = R32(c.esp + 0x28u);  // 00157256 mov ecx, [esp+0x28]
        c.esp = c.esp + 0x4u;  // 0015725A add esp, 0x04
        W32(c.eax, c.ecx);  // 0015725D mov [eax], ecx
        goto loc_001573C1;  // 0015725F jmp 0x001573C1
    }
    Push(c, c.esi);  // 00157264 push esi
    CallAt(c, 0x0011DB20, 0x0015726A);  // 00157265 call 0x0011DB20
    c.edi = c.eax;  // 0015726A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015726C add esp, 0x04
    if (c.edi == 0) {  // 00157271 jnz 0x00157278
        c.edi = 0x922E94u;  // 00157273 mov edi, 0x922E94
    }
    Push(c, 0xAA3CDDDEu);  // 00157278 push 0xAA3CDDDE
    c.ecx = c.edi;  // 0015727D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00157284);  // 0015727F call 0x0011DB70
    if (c.eax == 0) {  // 00157286 jnz 0x001572A3
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00157288 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 0015728E mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 00157292 mov eax, [esp+0x28]
        Push(c, c.eax);  // 00157296 push eax
        Push(c, 0xAA3CDDDEu);  // 00157297 push 0xAA3CDDDE
        c.ecx = c.edi;  // 0015729C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001572A3);  // 0015729E call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_001573C1;  // 001572A6 jnz 0x001573C1
    Push(c, c.ecx);  // 001572AC push ecx
    c.eax = c.esp;  // 001572AD mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001572AF lea ecx, [esp+0x17]
    W32(c.esp + 0x34u, c.esp);  // 001572B3 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001572B7 push ecx
    W32(c.eax, c.esi);  // 001572B8 mov [eax], esi
    CallAt(c, 0x00190EC0, 0x001572BF);  // 001572BA call 0x00190EC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001572BF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001572C1 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 001572C6 push ecx
    c.eax = c.esp;  // 001572C7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001572C9 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 001572CD mov [eax], esi
    if (ua != 0) {  // 001572CF jz 0x0015731A
        CallAt(c, 0x00190E70, 0x001572D6);  // 001572D1 call 0x00190E70
        c.edx = R32(c.eax);  // 001572D6 mov edx, [eax]
        c.eax = c.esp;  // 001572D8 mov eax, esp
        W32(c.esp + 0x30u, c.edx);  // 001572DA mov [esp+0x30], edx
        W32(c.esp + 0x34u, c.esp);  // 001572DE mov [esp+0x34], esp
        W32(c.eax, c.esi);  // 001572E2 mov [eax], esi
        CallAt(c, 0x00190E70, 0x001572E9);  // 001572E4 call 0x00190E70
        c.edi = c.eax;  // 001572E9 mov edi, eax
        c.eax = R32(c.esp + 0x30u);  // 001572EB mov eax, [esp+0x30]
        Push(c, c.eax);  // 001572EF push eax
        CallAt(c, R32(0x922230u), 0x001572F6);  // 001572F0 call [0x00922230]
        c.ecx = R32(c.edi);  // 001572F6 mov ecx, [edi]
        W32(c.esp + 0x38u, c.ecx);  // 001572F8 mov [esp+0x38], ecx
        x87_push(c, double(F(c.esp + 0x38u)));  // 001572FC fld [esp+0x38]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 00157300 fadd st0, st1
        FstpF(c, c.esp + 0x3Cu);  // 00157302 fstp [esp+0x3C]
        c.edx = R32(c.esp + 0x3Cu);  // 00157306 mov edx, [esp+0x3C]
        Push(c, c.edx);  // 0015730A push edx
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0015730B fstp st0
        CallAt(c, 0x0011E4F0, 0x00157312);  // 0015730D call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 00157312 add esp, 0x0C
        goto loc_001573C1;  // 00157315 jmp 0x001573C1
    }
    c.eax = c.esp + 0x18u;  // 0015731A lea eax, [esp+0x18]
    Push(c, c.eax);  // 0015731E push eax
    CallAt(c, 0x00190540, 0x00157324);  // 0015731F call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00157324 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00157326 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001573C1;  // 0015732B jz 0x001573C1
    Push(c, c.ecx);  // 00157331 push ecx
    c.eax = c.esp;  // 00157332 mov eax, esp
    c.ecx = c.esp + 0x19u;  // 00157334 lea ecx, [esp+0x19]
    W32(c.esp + 0x34u, c.esp);  // 00157338 mov [esp+0x34], esp
    Push(c, c.ecx);  // 0015733C push ecx
    W32(c.eax, c.esi);  // 0015733D mov [eax], esi
    CallAt(c, 0x0018FB60, 0x00157344);  // 0015733F call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00157344 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00157346 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001573C1;  // 0015734B jz 0x001573C1
    Push(c, c.ecx);  // 0015734D push ecx
    c.eax = c.esp;  // 0015734E mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00157350 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00157354 mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0015735B);  // 00157356 call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 0015735B movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0015735F mov eax, esp
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00157361 movss [esp+0x3C], xmm0
    W32(c.esp + 0x34u, c.esp);  // 00157367 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0015736B mov [eax], esi
    CallAt(c, 0x001904F0, 0x00157372);  // 0015736D call 0x001904F0
    LoadSS(c, 0, R32(c.eax));  // 00157372 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 00157376 mov eax, esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00157378 movss [esp+0x40], xmm0
    W32(c.esp + 0x34u, c.esp);  // 0015737E mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00157382 mov [eax], esi
    CallAt(c, 0x001904F0, 0x00157389);  // 00157384 call 0x001904F0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00157389 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x40u);  // 0015738F subss xmm0, [esp+0x40]
    c.edi = c.eax;  // 00157395 mov edi, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00157397 movss [esp], xmm0
    CallAt(c, R32(0x922230u), 0x001573A2);  // 0015739C call [0x00922230]
    c.edx = R32(c.edi);  // 001573A2 mov edx, [edi]
    W32(c.esp + 0x34u, c.edx);  // 001573A4 mov [esp+0x34], edx
    x87_push(c, double(F(c.esp + 0x34u)));  // 001573A8 fld [esp+0x34]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 001573AC fadd st0, st1
    FstpF(c, c.esp + 0x44u);  // 001573AE fstp [esp+0x44]
    c.eax = R32(c.esp + 0x44u);  // 001573B2 mov eax, [esp+0x44]
    Push(c, c.eax);  // 001573B6 push eax
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 001573B7 fstp st0
    CallAt(c, 0x0011E4F0, 0x001573BE);  // 001573B9 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 001573BE add esp, 0x08
loc_001573C1:
    Push(c, c.ecx);  // 001573C1 push ecx
    c.eax = c.esp;  // 001573C2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001573C4 mov [esp+0x34], esp
    Push(c, c.ecx);  // 001573C8 push ecx
    W32(c.eax, c.ebx);  // 001573C9 mov [eax], ebx
    c.eax = c.esp;  // 001573CB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001573CD mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 001573D1 mov [eax], esi
    CallAt(c, 0x0013B5F0, 0x001573D8);  // 001573D3 call 0x0013B5F0
    Push(c, c.esi);  // 001573D8 push esi
    CallAt(c, 0x0011DB20, 0x001573DE);  // 001573D9 call 0x0011DB20
    c.edi = c.eax;  // 001573DE mov edi, eax
    c.esp = c.esp + 0xCu;  // 001573E0 add esp, 0x0C
    if (c.edi == 0) {  // 001573E5 jnz 0x001573EC
        c.edi = 0x922E94u;  // 001573E7 mov edi, 0x922E94
    }
    Push(c, 0x788065EBu);  // 001573EC push 0x788065EB
    c.ecx = c.edi;  // 001573F1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001573F8);  // 001573F3 call 0x0011DB70
    if (c.eax == 0) {  // 001573FA jnz 0x00157417
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001573FC mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x44u, uint8_t((c.ecx & 0xFF)));  // 00157402 mov byte ptr [esp+0x44], cl
        c.edx = R32(c.esp + 0x44u);  // 00157406 mov edx, [esp+0x44]
        Push(c, c.edx);  // 0015740A push edx
        Push(c, 0x788065EBu);  // 0015740B push 0x788065EB
        c.ecx = c.edi;  // 00157410 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00157417);  // 00157412 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00157794;  // 0015741A jz 0x00157794
    Push(c, c.ecx);  // 00157420 push ecx
    c.eax = c.esp;  // 00157421 mov eax, esp
    W32(c.eax, c.esi);  // 00157423 mov [eax], esi
    c.eax = c.esp + 0x1Au;  // 00157425 lea eax, [esp+0x1A]
    W32(c.esp + 0x34u, c.esp);  // 00157429 mov [esp+0x34], esp
    Push(c, c.eax);  // 0015742D push eax
    CallAt(c, 0x00191380, 0x00157433);  // 0015742E call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00157433 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00157435 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00157461;  // 0015743A jz 0x00157461
    Push(c, c.ecx);  // 0015743C push ecx
    c.eax = c.esp;  // 0015743D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0015743F mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 00157443 mov [eax], esi
    CallAt(c, 0x00191340, 0x0015744A);  // 00157445 call 0x00191340
    c.ecx = R32(c.eax);  // 0015744A mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0015744C add esp, 0x04
    if (c.ecx == 0) goto loc_00157461;  // 00157451 jz 0x00157461
    c.ecx = R32(c.esp + 0x18u);  // 00157453 mov ecx, [esp+0x18]
    Push(c, c.ecx);  // 00157457 push ecx
    Push(c, c.esi);  // 00157458 push esi
    CallAt(c, R32(0x922520u), 0x0015745F);  // 00157459 call [0x00922520]
    goto loc_0015746D;  // 0015745F jmp 0x0015746D
loc_00157461:
    c.edx = R32(c.esp + 0x18u);  // 00157461 mov edx, [esp+0x18]
    Push(c, c.edx);  // 00157465 push edx
    Push(c, c.esi);  // 00157466 push esi
    CallAt(c, R32(0x922518u), 0x0015746D);  // 00157467 call [0x00922518]
loc_0015746D:
    c.edi = c.eax;  // 0015746D mov edi, eax
    c.esp = c.esp + 0x8u;  // 0015746F add esp, 0x08
    Push(c, c.edi);  // 00157472 push edi
    CallAt(c, R32(0x922214u), 0x00157479);  // 00157473 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00157479 add esp, 0x04
    if (c.eax == 0) goto loc_00157782;  // 0015747E jz 0x00157782
    Push(c, c.ecx);  // 00157484 push ecx
    c.eax = c.esp;  // 00157485 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00157487 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 0015748B mov [eax], edi
    CallAt(c, 0x00197470, 0x00157492);  // 0015748D call 0x00197470
    Push(c, c.esi);  // 00157492 push esi
    W8(c.eax, uint8_t(0x1u));  // 00157493 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011DB20, 0x0015749B);  // 00157496 call 0x0011DB20
    c.ebp = c.eax;  // 0015749B mov ebp, eax
    c.esp = c.esp + 0x8u;  // 0015749D add esp, 0x08
    if (c.ebp == 0) {  // 001574A2 jnz 0x001574A9
        c.ebp = 0x922E94u;  // 001574A4 mov ebp, 0x922E94
    }
    Push(c, 0xAA3CDDDEu);  // 001574A9 push 0xAA3CDDDE
    c.ecx = c.ebp;  // 001574AE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x001574B5);  // 001574B0 call 0x0011DB70
    if (c.eax == 0) {  // 001574B7 jnz 0x001574D3
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001574B9 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x48u, uint8_t((c.eax & 0xFF)));  // 001574BE mov byte ptr [esp+0x48], al
        c.ecx = R32(c.esp + 0x48u);  // 001574C2 mov ecx, [esp+0x48]
        Push(c, c.ecx);  // 001574C6 push ecx
        Push(c, 0xAA3CDDDEu);  // 001574C7 push 0xAA3CDDDE
        c.ecx = c.ebp;  // 001574CC mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x001574D3);  // 001574CE call 0x0011EA10
    }
    Push(c, 0x7F6000u);  // 001574D3 push 0x7F6000
    Push(c, c.ecx);  // 001574D8 push ecx
    W8(c.eax, uint8_t(0x0u));  // 001574D9 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 001574DC mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001574DE mov [esp+0x38], esp
    W32(c.eax, c.edi);  // 001574E2 mov [eax], edi
    CallAt(c, 0x0011E750, 0x001574E9);  // 001574E4 call 0x0011E750
    Push(c, c.ebx);  // 001574E9 push ebx
    CallAt(c, R32(0x922214u), 0x001574F0);  // 001574EA call [0x00922214]
    c.esp = c.esp + 0xCu;  // 001574F0 add esp, 0x0C
    if (c.eax != 0) {  // 001574F5 jz 0x0015752F
        Push(c, c.ebx);  // 001574F7 push ebx
        CallAt(c, 0x0011DB20, 0x001574FD);  // 001574F8 call 0x0011DB20
        c.ebp = c.eax;  // 001574FD mov ebp, eax
        c.esp = c.esp + 0x4u;  // 001574FF add esp, 0x04
        if (c.ebp == 0) {  // 00157504 jnz 0x0015750B
            c.ebp = 0x922E94u;  // 00157506 mov ebp, 0x922E94
        }
        Push(c, 0xAA7E54B7u);  // 0015750B push 0xAA7E54B7
        c.ecx = c.ebp;  // 00157510 mov ecx, ebp
        CallAt(c, 0x0011DB70, 0x00157517);  // 00157512 call 0x0011DB70
        if (c.eax == 0) {  // 00157519 jnz 0x0015752D
            c.eax = R32(0x922EC0u);  // 0015751B mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00157520 push eax
            Push(c, 0xAA7E54B7u);  // 00157521 push 0xAA7E54B7
            c.ecx = c.ebp;  // 00157526 mov ecx, ebp
            CallAt(c, 0x0011EA10, 0x0015752D);  // 00157528 call 0x0011EA10
        }
        W32(c.eax, R32(c.eax) + 1u);  // 0015752D inc [eax]
    }
    Push(c, c.ecx);  // 0015752F push ecx
    c.eax = c.esp;  // 00157530 mov eax, esp
    c.edx = c.esp + 0x1Bu;  // 00157532 lea edx, [esp+0x1B]
    W32(c.esp + 0x34u, c.esp);  // 00157536 mov [esp+0x34], esp
    Push(c, c.edx);  // 0015753A push edx
    W32(c.eax, c.edi);  // 0015753B mov [eax], edi
    CallAt(c, 0x00190AD0, 0x00157542);  // 0015753D call 0x00190AD0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00157542 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00157544 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 00157549 jnz 0x001575B0
        c.eax = c.esp + 0x50u;  // 0015754B lea eax, [esp+0x50]
        Push(c, c.eax);  // 0015754F push eax
        c.ecx = c.esp + 0x80u;  // 00157550 lea ecx, [esp+0x80]
        CallAt(c, 0x0011A030, 0x0015755C);  // 00157557 call 0x0011A030
        Push(c, 0x824EA4u);  // 0015755C push 0x824EA4
        Push(c, c.eax);  // 00157561 push eax
        c.ecx = c.esp + 0x54u;  // 00157562 lea ecx, [esp+0x54]
        Push(c, c.ecx);  // 00157566 push ecx
        W8(c.esp + 0x80u, uint8_t(0x2u));  // 00157567 mov byte ptr [esp+0x80], 0x02
        CallAt(c, 0x0011EEC0, 0x00157574);  // 0015756F call 0x0011EEC0
        c.esp = c.esp + 0x8u;  // 00157574 add esp, 0x08
        c.ecx = c.esp;  // 00157577 mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 00157579 mov [esp+0x34], esp
        Push(c, c.eax);  // 0015757D push eax
        W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 0015757E mov byte ptr [esp+0x7C], 0x03
        CallAt(c, 0x0011D5E0, 0x00157588);  // 00157583 call 0x0011D5E0
        Push(c, c.edi);  // 00157588 push edi
        CallAt(c, R32(0x922B54u), 0x0015758F);  // 00157589 call [0x00922B54]
        c.esp = c.esp + 0x8u;  // 0015758F add esp, 0x08
        c.ecx = c.esp + 0x4Cu;  // 00157592 lea ecx, [esp+0x4C]
        W8(c.esp + 0x74u, uint8_t(0x2u));  // 00157596 mov byte ptr [esp+0x74], 0x02
        CallAt(c, 0x0011D640, 0x001575A0);  // 0015759B call 0x0011D640
        c.ecx = c.esp + 0x50u;  // 001575A0 lea ecx, [esp+0x50]
        W8(c.esp + 0x74u, uint8_t(0x1u));  // 001575A4 mov byte ptr [esp+0x74], 0x01
        CallAt(c, 0x0011D640, 0x001575AE);  // 001575A9 call 0x0011D640
        goto loc_001575D4;  // 001575AE jmp 0x001575D4
    }
    Push(c, c.ecx);  // 001575B0 push ecx
    c.eax = c.esp;  // 001575B1 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001575B3 mov [esp+0x34], esp
    W32(c.eax, c.edi);  // 001575B7 mov [eax], edi
    CallAt(c, 0x00190AA0, 0x001575BE);  // 001575B9 call 0x00190AA0
    c.ecx = c.esp;  // 001575BE mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 001575C0 mov [esp+0x34], esp
    Push(c, c.eax);  // 001575C4 push eax
    CallAt(c, 0x0011D5E0, 0x001575CA);  // 001575C5 call 0x0011D5E0
    Push(c, c.edi);  // 001575CA push edi
    CallAt(c, R32(0x922B54u), 0x001575D1);  // 001575CB call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 001575D1 add esp, 0x08
loc_001575D4:
    c.edx = c.esp + 0x84u;  // 001575D4 lea edx, [esp+0x84]
    Push(c, c.edx);  // 001575DB push edx
    Push(c, c.ecx);  // 001575DC push ecx
    c.eax = c.esp;  // 001575DD mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001575DF mov [esp+0x38], esp
    Push(c, 0x132F40u);  // 001575E3 push 0x132F40
    c.ebp = 0u;  // 001575E8 xor ebp, ebp
    Push(c, c.ebp);  // 001575EA push ebp
    Push(c, c.ebp);  // 001575EB push ebp
    Push(c, c.ebp);  // 001575EC push ebp
    Push(c, c.ebp);  // 001575ED push ebp
    W32(c.eax, c.edi);  // 001575EE mov [eax], edi
    CallAt(c, 0x0017B410, 0x001575F5);  // 001575F0 call 0x0017B410
    c.esp = c.esp + 0x1Cu;  // 001575F5 add esp, 0x1C
    c.eax = c.esp + 0x54u;  // 001575F8 lea eax, [esp+0x54]
    Push(c, c.eax);  // 001575FC push eax
    c.ecx = c.esp + 0x80u;  // 001575FD lea ecx, [esp+0x80]
    CallAt(c, 0x00119E50, 0x00157609);  // 00157604 call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x54u;  // 0015760B lea ecx, [esp+0x54]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0015760F setnz bl
    CallAt(c, 0x0011D640, 0x00157617);  // 00157612 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001576FE;  // 00157619 jz 0x001576FE
    W32(c.esp + 0x60u, c.ebp);  // 0015761F mov [esp+0x60], ebp
    W32(c.esp + 0x64u, c.ebp);  // 00157623 mov [esp+0x64], ebp
    W32(c.esp + 0x68u, c.ebp);  // 00157627 mov [esp+0x68], ebp
    Push(c, 0x82DDA8u);  // 0015762B push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00157630 lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 00157634 mov byte ptr [esp+0x78], 0x06
    CallAt(c, 0x0011EB50, 0x0015763E);  // 00157639 call 0x0011EB50
    c.ecx = c.esp + 0x58u;  // 0015763E lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00157642 push ecx
    c.ecx = c.esp + 0x80u;  // 00157643 lea ecx, [esp+0x80]
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 0015764A mov byte ptr [esp+0x78], 0x07
    CallAt(c, 0x00119E50, 0x00157654);  // 0015764F call 0x00119E50
    c.edx = c.esp + 0x60u;  // 00157654 lea edx, [esp+0x60]
    Push(c, c.edx);  // 00157658 push edx
    c.ecx = c.esp + 0x20u;  // 00157659 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0015765D push ecx
    Push(c, c.eax);  // 0015765E push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 0015765F mov byte ptr [esp+0x80], 0x08
    CallAt(c, 0x0011F1B0, 0x0015766C);  // 00157667 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0015766C add esp, 0x0C
    c.ecx = c.esp + 0x58u;  // 0015766F lea ecx, [esp+0x58]
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 00157673 mov byte ptr [esp+0x74], 0x07
    CallAt(c, 0x0011D640, 0x0015767D);  // 00157678 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0015767D lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 00157681 mov byte ptr [esp+0x74], 0x06
    CallAt(c, 0x0011D640, 0x0015768B);  // 00157686 call 0x0011D640
    c.eax = R32(c.esp + 0x68u);  // 0015768B mov eax, [esp+0x68]
    if (int32_t(c.eax) > int32_t(c.ebp)) {  // 00157691 jle 0x001576E8
        Push(c, c.eax);  // 00157693 push eax
        CallAt(c, R32(0x92222Cu), 0x0015769A);  // 00157694 call [0x0092222C]
        c.ebp = c.eax;  // 0015769A mov ebp, eax
        c.eax = R32(c.esp + 0x6Cu);  // 0015769C mov eax, [esp+0x6C]
        c.esp = c.esp + 0x4u;  // 001576A0 add esp, 0x04
        if (c.ebp >= c.eax) {  // 001576A5 jb 0x001576B8
            c.eax = c.ebp + 0x4u;  // 001576A7 lea eax, [ebp+0x04]
            Push(c, c.eax);  // 001576AA push eax
            c.ecx = c.ebp + 0x1u;  // 001576AB lea ecx, [ebp+0x01]
            Push(c, c.ecx);  // 001576AE push ecx
            c.ecx = c.esp + 0x68u;  // 001576AF lea ecx, [esp+0x68]
            CallAt(c, 0x0045D480, 0x001576B8);  // 001576B3 call 0x0045D480
        }
        c.edx = R32(c.esp + 0x60u);  // 001576B8 mov edx, [esp+0x60]
        c.ecx = c.esp + 0x168u;  // 001576BC lea ecx, [esp+0x168]
        Push(c, c.ecx);  // 001576C3 push ecx
        c.eax = c.edx + c.ebp * 4;  // 001576C4 lea eax, [edx+ebp*4]
        Push(c, c.eax);  // 001576C7 push eax
        Push(c, c.ecx);  // 001576C8 push ecx
        c.eax = c.esp;  // 001576C9 mov eax, esp
        W32(c.esp + 0x3Cu, c.esp);  // 001576CB mov [esp+0x3C], esp
        Push(c, 0x13B880u);  // 001576CF push 0x13B880
        Push(c, 0x0u);  // 001576D4 push 0x00
        Push(c, 0x0u);  // 001576D6 push 0x00
        Push(c, 0x0u);  // 001576D8 push 0x00
        Push(c, 0x0u);  // 001576DA push 0x00
        W32(c.eax, c.edi);  // 001576DC mov [eax], edi
        CallAt(c, 0x004B0AE0, 0x001576E3);  // 001576DE call 0x004B0AE0
        c.esp = c.esp + 0x20u;  // 001576E3 add esp, 0x20
        c.ebp = 0u;  // 001576E6 xor ebp, ebp
    }
    c.eax = R32(c.esp + 0x60u);  // 001576E8 mov eax, [esp+0x60]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 001576EE mov byte ptr [esp+0x74], 0x01
    if (ua == ub) goto loc_001576FE;  // 001576F3 jz 0x001576FE
    Push(c, c.eax);  // 001576F5 push eax
    CallAt(c, 0x002F5E10, 0x001576FB);  // 001576F6 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001576FB add esp, 0x04
loc_001576FE:
    Push(c, 0x14u);  // 001576FE push 0x14
    CallAt(c, R32(0x922928u), 0x00157706);  // 00157700 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00157706 add esp, 0x04
    if (c.eax != c.ebp) {  // 0015770B jz 0x0015772C
        c.edx = R32(c.esp + 0x80u);  // 0015770D mov edx, [esp+0x80]
        W32(c.eax, 0x7F4A10u);  // 00157714 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x152310u);  // 0015771A mov dword ptr [eax+0x04], 0x152310
        W32(c.eax + 0x8u, c.esi);  // 00157721 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edx);  // 00157724 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.edi);  // 00157727 mov [eax+0x10], edi
        goto loc_0015772E;  // 0015772A jmp 0x0015772E
    }
    c.eax = 0u;  // 0015772C xor eax, eax
loc_0015772E:
    Push(c, c.ebp);  // 0015772E push ebp
    Push(c, c.eax);  // 0015772F push eax
    Push(c, c.esi);  // 00157730 push esi
    Push(c, c.ebp);  // 00157731 push ebp
    Push(c, c.ebp);  // 00157732 push ebp
    Push(c, c.ebp);  // 00157733 push ebp
    CallAt(c, R32(0x92216Cu), 0x0015773A);  // 00157734 call [0x0092216C]
    Push(c, c.esi);  // 0015773A push esi
    CallAt(c, 0x0011DB20, 0x00157740);  // 0015773B call 0x0011DB20
    c.edi = c.eax;  // 00157740 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 00157742 add esp, 0x1C
    if (c.edi == c.ebp) {  // 00157747 jnz 0x0015774E
        c.edi = 0x922E94u;  // 00157749 mov edi, 0x922E94
    }
    Push(c, 0x18B0887Bu);  // 0015774E push 0x18B0887B
    c.ecx = c.edi;  // 00157753 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015775A);  // 00157755 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015775C jnz 0x00157778
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015775E mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x5Cu, uint8_t((c.eax & 0xFF)));  // 00157763 mov byte ptr [esp+0x5C], al
        c.ecx = R32(c.esp + 0x5Cu);  // 00157767 mov ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0015776B push ecx
        Push(c, 0x18B0887Bu);  // 0015776C push 0x18B0887B
        c.ecx = c.edi;  // 00157771 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00157778);  // 00157773 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x80u);  // 00157778 mov ebx, [esp+0x80]
    W8(c.eax, uint8_t(0x0u));  // 0015777F mov byte ptr [eax], 0x00
loc_00157782:
    Push(c, 0x3F000000u);  // 00157782 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0015778C);  // 00157787 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015778C add esp, 0x04
    goto loc_00157100;  // 0015778F jmp 0x00157100
loc_00157794:
    c.ecx = c.esp + 0x84u;  // 00157794 lea ecx, [esp+0x84]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0015779B mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0052B970, 0x001577A5);  // 001577A0 call 0x0052B970
    c.ecx = c.esp + 0x168u;  // 001577A5 lea ecx, [esp+0x168]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 001577AC mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001577B9);  // 001577B4 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 001577B9 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 001577BD pop edi
    c.esi = Pop(c);  // 001577BE pop esi
    c.ebp = Pop(c);  // 001577BF pop ebp
    W32(c.fs_base, c.ecx);  // 001577C0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001577C7 pop ebx
    c.esp = c.esp + 0x68u;  // 001577C8 add esp, 0x68
    return Ret(c);  // 001577CB ret
}

// BroScr_SpawnerGroupManager (00158D40): (the group's name, the settings by value) the manager of a spawner group: the spawners with the name picked out of the level's list, a script_origin as its handle (the name with _manager), its counts set, and a respawner's thread started for each spawner (Scr_StartThread_ent_ent_RespawnerAttributes_i_str)
void BroScr_SpawnerGroupManager(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00158D40 push 0xFFFFFFFF
    Push(c, 0x36D77Fu);  // 00158D42 push 0x36D77F
    c.eax = R32(c.fs_base);  // 00158D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00158D4D push eax
    W32(c.fs_base, c.esp);  // 00158D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00158D55 sub esp, 0x38
    Push(c, c.ebx);  // 00158D58 push ebx
    Push(c, c.ebp);  // 00158D59 push ebp
    Push(c, c.esi);  // 00158D5A push esi
    c.ebx = 0u;  // 00158D5B xor ebx, ebx
    Push(c, c.edi);  // 00158D5D push edi
    c.edi = 0u;  // 00158D5E xor edi, edi
    W32(c.esp + 0x14u, c.ebx);  // 00158D60 mov [esp+0x14], ebx
    W32(c.esp + 0x50u, c.edi);  // 00158D64 mov [esp+0x50], edi
    W32(c.esp + 0x24u, c.edi);  // 00158D68 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00158D6C mov [esp+0x28], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00158D70 mov [esp+0x2C], edi
    c.eax = c.esp + 0x24u;  // 00158D74 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00158D78 push eax
    W8(c.esp + 0x54u, uint8_t(0x5u));  // 00158D79 mov byte ptr [esp+0x54], 0x05
    CallAt(c, R32(0x9223D8u), 0x00158D84);  // 00158D7E call [0x009223D8]
    c.esp = c.esp + 0x4u;  // 00158D84 add esp, 0x04
    W32(c.esp + 0x30u, c.edi);  // 00158D87 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00158D8B mov [esp+0x34], edi
    W32(c.esp + 0x38u, c.edi);  // 00158D8F mov [esp+0x38], edi
    c.eax = R32(c.esp + 0x2Cu);  // 00158D93 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 00158D97 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 00158D9B setnle cl
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00158D9E mov byte ptr [esp+0x50], 0x06
    if (c.ecx == c.edi) goto loc_00158ED1;  // 00158DA5 jz 0x00158ED1
    c.esi = 0x1u;  // 00158DAB mov esi, 0x01
loc_00158DB0:
    c.ebp = c.esi - 0x1u;  // 00158DB0 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00158DB5 jnb 0x00158DBF
        c.ecx = R32(c.esp + 0x24u);  // 00158DB7 mov ecx, [esp+0x24]
        c.ecx = c.ecx + c.edi;  // 00158DBB add ecx, edi
        goto loc_00158DD4;  // 00158DBD jmp 0x00158DD4
    }
    c.edx = c.esi + 0x3u;  // 00158DBF lea edx, [esi+0x03]
    Push(c, c.edx);  // 00158DC2 push edx
    Push(c, c.esi);  // 00158DC3 push esi
    c.ecx = c.esp + 0x2Cu;  // 00158DC4 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00158DCD);  // 00158DC8 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00158DCD mov eax, [esp+0x24]
    c.ecx = c.edi + c.eax * 1;  // 00158DD1 lea ecx, [edi+eax*1]
loc_00158DD4:
    c.edx = c.esp + 0x1Cu;  // 00158DD4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00158DD8 push edx
    CallAt(c, 0x0011A030, 0x00158DDE);  // 00158DD9 call 0x0011A030
    c.ecx = R32(c.eax);  // 00158DDE mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 00158DE0 or ebx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00158DE5 mov byte ptr [esp+0x50], 0x07
    W32(c.esp + 0x14u, c.ebx);  // 00158DEA mov [esp+0x14], ebx
    if (ua == 0) goto loc_00158E44;  // 00158DEE jz 0x00158E44
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00158DF4 jnb 0x00158DFF
        c.eax = R32(c.esp + 0x24u);  // 00158DF6 mov eax, [esp+0x24]
        c.ecx = c.edi + c.eax * 1;  // 00158DFA lea ecx, [edi+eax*1]
        goto loc_00158E14;  // 00158DFD jmp 0x00158E14
    }
    c.ecx = c.esi + 0x3u;  // 00158DFF lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00158E02 push ecx
    Push(c, c.esi);  // 00158E03 push esi
    c.ecx = c.esp + 0x2Cu;  // 00158E04 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00158E0D);  // 00158E08 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00158E0D mov edx, [esp+0x24]
    c.ecx = c.edi + c.edx * 1;  // 00158E11 lea ecx, [edi+edx*1]
loc_00158E14:
    c.eax = c.esp + 0x18u;  // 00158E14 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00158E18 push eax
    CallAt(c, 0x0011A030, 0x00158E1E);  // 00158E19 call 0x0011A030
    c.ecx = c.esp + 0x5Cu;  // 00158E1E lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00158E22 push ecx
    c.ebx = c.ebx | 0x2u;  // 00158E23 or ebx, 0x02
    Push(c, c.eax);  // 00158E26 push eax
    W32(c.esp + 0x58u, 0x8u);  // 00158E27 mov dword ptr [esp+0x58], 0x08
    W32(c.esp + 0x1Cu, c.ebx);  // 00158E2F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D820, 0x00158E38);  // 00158E33 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00158E38 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00158E3D mov byte ptr [esp+0x13], 0x01
    if (ua != 0) goto loc_00158E49;  // 00158E42 jnz 0x00158E49
loc_00158E44:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 00158E44 mov byte ptr [esp+0x13], 0x00
loc_00158E49:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x50u, 0x7u);  // 00158E4C mov dword ptr [esp+0x50], 0x07
    if ((ua & ub) != 0) {  // 00158E54 jz 0x00158E66
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00158E56 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x18u;  // 00158E59 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ebx);  // 00158E5D mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x00158E66);  // 00158E61 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x50u, 0x6u);  // 00158E69 mov dword ptr [esp+0x50], 0x06
    if ((ua & ub) != 0) {  // 00158E71 jz 0x00158E7F
        c.ecx = c.esp + 0x1Cu;  // 00158E73 lea ecx, [esp+0x1C]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 00158E77 and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x00158E7F);  // 00158E7A call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00158E7F mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00158EB5;  // 00158E85 jz 0x00158EB5
    if (c.ebp < R32(c.esp + 0x2Cu)) {  // 00158E8B jnb 0x00158E96
        c.edx = R32(c.esp + 0x24u);  // 00158E8D mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 00158E91 lea eax, [edi+edx*1]
        goto loc_00158EAB;  // 00158E94 jmp 0x00158EAB
    }
    c.eax = c.esi + 0x3u;  // 00158E96 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00158E99 push eax
    Push(c, c.esi);  // 00158E9A push esi
    c.ecx = c.esp + 0x2Cu;  // 00158E9B lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00158EA4);  // 00158E9F call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 00158EA4 mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 00158EA8 lea eax, [edi+ecx*1]
loc_00158EAB:
    Push(c, c.eax);  // 00158EAB push eax
    c.ecx = c.esp + 0x34u;  // 00158EAC lea ecx, [esp+0x34]
    CallAt(c, 0x00015B50, 0x00158EB5);  // 00158EB0 call 0x00015B50
loc_00158EB5:
    c.eax = R32(c.esp + 0x2Cu);  // 00158EB5 mov eax, [esp+0x2C]
    c.esi = c.esi + 1u;  // 00158EB9 inc esi
    c.ecx = 0u;  // 00158EBA xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00158EBC add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00158EBF lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 00158EC4 setl cl
    if (c.ecx != 0) goto loc_00158DB0;  // 00158EC9 jnz 0x00158DB0
    c.edi = 0u;  // 00158ECF xor edi, edi
loc_00158ED1:
    if (R32(c.esp + 0x148u) == c.edi) goto loc_00158F15;  // 00158ED8 jz 0x00158F15
    c.eax = R32(0x922EE0u);  // 00158EDA mov eax, [0x00922EE0]
    if (c.eax != c.edi) {  // 00158EE1 jz 0x00158EE8
        c.esi = c.eax + 0x4u;  // 00158EE3 lea esi, [eax+0x04]
        goto loc_00158EEA;  // 00158EE6 jmp 0x00158EEA
    }
    c.esi = 0u;  // 00158EE8 xor esi, esi
loc_00158EEA:
    c.eax = c.esp + 0x148u;  // 00158EEA lea eax, [esp+0x148]
    Push(c, c.eax);  // 00158EF1 push eax
    c.ecx = c.esp + 0x20u;  // 00158EF2 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00158EF6 push ecx
    CallAt(c, 0x0011D8B0, 0x00158EFC);  // 00158EF7 call 0x0011D8B0
    c.edx = R32(c.eax);  // 00158EFC mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00158EFE add esp, 0x08
    Push(c, c.edx);  // 00158F01 push edx
    Push(c, c.ecx);  // 00158F02 push ecx
    c.ecx = R32(c.esi);  // 00158F03 mov ecx, [esi]
    c.eax = c.esp;  // 00158F05 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00158F07 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00158F0B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00158F12);  // 00158F0D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00158F12 add esp, 0x08
loc_00158F15:
    ua = R32(c.esp + 0x60u); ub = c.edi;
    W32(c.esp + 0x18u, c.edi);  // 00158F19 mov [esp+0x18], edi
    if (ua == ub) goto loc_001591B7;  // 00158F1D jz 0x001591B7
    Push(c, 0x83AB88u);  // 00158F23 push 0x83AB88
    c.ecx = c.esp + 0x18u;  // 00158F28 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00158F31);  // 00158F2C call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00158F31 xorps xmm0, xmm0
    Push(c, c.edi);  // 00158F34 push edi
    c.edx = c.esp + 0x40u;  // 00158F35 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00158F39 push edx
    c.eax = c.esp + 0x1Cu;  // 00158F3A lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00158F3E push eax
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 00158F3F mov byte ptr [esp+0x5C], 0x09
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00158F44 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00158F4A movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00158F50 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9222F0u), 0x00158F5C);  // 00158F56 call [0x009222F0]
    c.ebp = c.eax;  // 00158F5C mov ebp, eax
    c.esp = c.esp + 0xCu;  // 00158F5E add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 00158F61 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.ebp);  // 00158F65 mov [esp+0x18], ebp
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00158F69 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D640, 0x00158F73);  // 00158F6E call 0x0011D640
    Push(c, 0x824304u);  // 00158F73 push 0x824304
    c.ecx = c.esp + 0x60u;  // 00158F78 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00158F7C push ecx
    c.edx = c.esp + 0x24u;  // 00158F7D lea edx, [esp+0x24]
    Push(c, c.edx);  // 00158F81 push edx
    CallAt(c, 0x0011EEC0, 0x00158F87);  // 00158F82 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 00158F87 add esp, 0x08
    c.ecx = c.esp;  // 00158F8A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00158F8C mov [esp+0x18], esp
    Push(c, c.eax);  // 00158F90 push eax
    W8(c.esp + 0x58u, uint8_t(0xAu));  // 00158F91 mov byte ptr [esp+0x58], 0x0A
    CallAt(c, 0x0011D5E0, 0x00158F9B);  // 00158F96 call 0x0011D5E0
    Push(c, c.ebp);  // 00158F9B push ebp
    CallAt(c, R32(0x922C1Cu), 0x00158FA2);  // 00158F9C call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00158FA2 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00158FA5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00158FA9 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011D640, 0x00158FB3);  // 00158FAE call 0x0011D640
    c.eax = c.esp + 0x5Cu;  // 00158FB3 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00158FB7 push eax
    Push(c, c.ebp);  // 00158FB8 push ebp
    CallAt(c, 0x0011DB20, 0x00158FBE);  // 00158FB9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00158FBE add esp, 0x04
    if (c.eax == 0) {  // 00158FC3 jnz 0x00158FCA
        c.eax = 0x922E94u;  // 00158FC5 mov eax, 0x922E94
    }
    Push(c, 0xDFE2186Cu);  // 00158FCA push 0xDFE2186C
    c.ecx = c.eax;  // 00158FCF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00158FD6);  // 00158FD1 call 0x00458DA0
    c.ecx = c.eax;  // 00158FD6 mov ecx, eax
    CallAt(c, 0x0011D600, 0x00158FDD);  // 00158FD8 call 0x0011D600
    Push(c, c.ebp);  // 00158FDD push ebp
    CallAt(c, 0x0011DB20, 0x00158FE3);  // 00158FDE call 0x0011DB20
    c.esi = c.eax;  // 00158FE3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00158FE5 add esp, 0x04
    if (c.esi == 0) {  // 00158FEA jnz 0x00158FF1
        c.esi = 0x922E94u;  // 00158FEC mov esi, 0x922E94
    }
    Push(c, 0x18B0887Bu);  // 00158FF1 push 0x18B0887B
    c.ecx = c.esi;  // 00158FF6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00158FFD);  // 00158FF8 call 0x0011DB70
    if (c.eax == 0) {  // 00158FFF jnz 0x0015901C
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00159001 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 00159007 mov byte ptr [esp+0x1C], cl
        c.edx = R32(c.esp + 0x1Cu);  // 0015900B mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0015900F push edx
        Push(c, 0x18B0887Bu);  // 00159010 push 0x18B0887B
        c.ecx = c.esi;  // 00159015 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0015901C);  // 00159017 call 0x0011EA10
    }
    Push(c, 0xC34930Du);  // 0015901C push 0xC34930D
    Push(c, c.ebp);  // 00159021 push ebp
    W8(c.eax, uint8_t(0x0u));  // 00159022 mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922188u), 0x0015902B);  // 00159025 call [0x00922188]
    Push(c, c.ebp);  // 0015902B push ebp
    CallAt(c, 0x0011DB20, 0x00159031);  // 0015902C call 0x0011DB20
    c.esi = c.eax;  // 00159031 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00159033 add esp, 0x0C
    if (c.esi == 0) {  // 00159038 jnz 0x0015903F
        c.esi = 0x922E94u;  // 0015903A mov esi, 0x922E94
    }
    Push(c, 0xA8CE4655u);  // 0015903F push 0xA8CE4655
    c.ecx = c.esi;  // 00159044 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0015904B);  // 00159046 call 0x0011DB70
    if (c.eax == 0) {  // 0015904D jnz 0x00159061
        c.eax = R32(0x922EC0u);  // 0015904F mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00159054 push eax
        Push(c, 0xA8CE4655u);  // 00159055 push 0xA8CE4655
        c.ecx = c.esi;  // 0015905A mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00159061);  // 0015905C call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x38u);  // 00159061 mov ecx, [esp+0x38]
    W32(c.eax, c.ecx);  // 00159065 mov [eax], ecx
    c.edi = 0u;  // 00159067 xor edi, edi
    // 00159069 lea esp, [esp] (filler)
loc_00159070:
    Push(c, c.ebp);  // 00159070 push ebp
    CallAt(c, 0x0011DB20, 0x00159076);  // 00159071 call 0x0011DB20
    c.esi = c.eax;  // 00159076 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00159078 add esp, 0x04
    if (c.esi == 0) {  // 0015907D jnz 0x00159084
        c.esi = 0x922E94u;  // 0015907F mov esi, 0x922E94
    }
    Push(c, 0xA8CE4655u);  // 00159084 push 0xA8CE4655
    c.ecx = c.esi;  // 00159089 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00159090);  // 0015908B call 0x0011DB70
    if (c.eax == 0) {  // 00159092 jnz 0x001590A6
        c.eax = R32(0x922EC0u);  // 00159094 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00159099 push eax
        Push(c, 0xA8CE4655u);  // 0015909A push 0xA8CE4655
        c.ecx = c.esi;  // 0015909F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001590A6);  // 001590A1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001590A6 mov eax, [eax]
    c.edx = 0u;  // 001590A8 xor edx, edx
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001590AC setl dl
    c.eax = c.edx;  // 001590AF mov eax, edx
    if (c.eax == 0) goto loc_0015913E;  // 001590B3 jz 0x0015913E
    if (c.edi < R32(c.esp + 0x38u)) {  // 001590BD jnb 0x001590C8
        c.eax = R32(c.esp + 0x30u);  // 001590BF mov eax, [esp+0x30]
        c.ebx = c.eax + c.edi * 4;  // 001590C3 lea ebx, [eax+edi*4]
        goto loc_001590E0;  // 001590C6 jmp 0x001590E0
    }
    c.eax = c.edi + 0x1u;  // 001590C8 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 001590CB lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001590CE push ecx
    Push(c, c.eax);  // 001590CF push eax
    c.ecx = c.esp + 0x38u;  // 001590D0 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x001590D9);  // 001590D4 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 001590D9 mov edx, [esp+0x30]
    c.ebx = c.edx + c.edi * 4;  // 001590DD lea ebx, [edx+edi*4]
loc_001590E0:
    Push(c, c.ebp);  // 001590E0 push ebp
    CallAt(c, 0x0011DB20, 0x001590E6);  // 001590E1 call 0x0011DB20
    c.esi = c.eax;  // 001590E6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001590E8 add esp, 0x04
    if (c.esi == 0) {  // 001590ED jnz 0x001590F4
        c.esi = 0x922E94u;  // 001590EF mov esi, 0x922E94
    }
    Push(c, 0xC548BCB7u);  // 001590F4 push 0xC548BCB7
    c.ecx = c.esi;  // 001590F9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00159100);  // 001590FB call 0x0011DB70
    c.ecx = 0u;  // 00159100 xor ecx, ecx
    if (c.eax == c.ecx) {  // 00159104 jnz 0x00159130
        W32(c.esp + 0x3Cu, c.ecx);  // 00159106 mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.ecx);  // 0015910A mov [esp+0x40], ecx
        W32(c.esp + 0x44u, c.ecx);  // 0015910E mov [esp+0x44], ecx
        c.eax = c.esp + 0x3Cu;  // 00159112 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00159116 push eax
        Push(c, 0xC548BCB7u);  // 00159117 push 0xC548BCB7
        c.ecx = c.esi;  // 0015911C mov ecx, esi
        W8(c.esp + 0x58u, uint8_t(0xBu));  // 0015911E mov byte ptr [esp+0x58], 0x0B
        CallAt(c, 0x0045CC80, 0x00159128);  // 00159123 call 0x0045CC80
        W8(c.esp + 0x50u, uint8_t(0x6u));  // 00159128 mov byte ptr [esp+0x50], 0x06
        // 0015912D lea ecx, [ecx] (filler)
    }
    c.ecx = R32(c.eax);  // 00159130 mov ecx, [eax]
    Push(c, c.ebx);  // 00159132 push ebx
    CallAt(c, 0x00015B50, 0x00159138);  // 00159133 call 0x00015B50
    c.edi = c.edi + 1u;  // 00159138 inc edi
    goto loc_00159070;  // 00159139 jmp 0x00159070
loc_0015913E:
    c.ecx = c.esp + 0x60u;  // 0015913E lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00159142 push ecx
    Push(c, c.ebp);  // 00159143 push ebp
    CallAt(c, 0x0011DB20, 0x00159149);  // 00159144 call 0x0011DB20
    c.esi = c.eax;  // 00159149 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0015914B add esp, 0x04
    if (c.esi == 0) {  // 00159150 jnz 0x00159157
        c.esi = 0x922E94u;  // 00159152 mov esi, 0x922E94
    }
    Push(c, 0x22CB4CDDu);  // 00159157 push 0x22CB4CDD
    c.ecx = c.esi;  // 0015915C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00159163);  // 0015915E call 0x0011DB70
    c.edi = c.eax;  // 00159163 mov edi, eax
    if (c.edi == 0) {  // 00159167 jnz 0x001591AE
        Push(c, c.eax);  // 00159169 push eax
        c.ecx = c.esp + 0x24u;  // 0015916A lea ecx, [esp+0x24]
        CallAt(c, 0x0011D5D0, 0x00159173);  // 0015916E call 0x0011D5D0
        c.edx = c.esp + 0x18u;  // 00159173 lea edx, [esp+0x18]
        W32(c.esp + 0x24u, c.edx);  // 00159177 mov [esp+0x24], edx
        Push(c, c.eax);  // 0015917B push eax
        c.ecx = c.edx;  // 0015917C mov ecx, edx
        W8(c.esp + 0x58u, uint8_t(0xDu));  // 0015917E mov byte ptr [esp+0x58], 0x0D
        CallAt(c, 0x0011D5E0, 0x00159188);  // 00159183 call 0x0011D5E0
        c.eax = R32(c.esp + 0x18u);  // 00159188 mov eax, [esp+0x18]
        Push(c, c.eax);  // 0015918C push eax
        Push(c, 0x22CB4CDDu);  // 0015918D push 0x22CB4CDD
        c.ecx = c.esi;  // 00159192 mov ecx, esi
        W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 00159194 mov byte ptr [esp+0x5C], 0x0C
        CallAt(c, 0x0011EA10, 0x0015919E);  // 00159199 call 0x0011EA10
        c.ecx = c.esp + 0x20u;  // 0015919E lea ecx, [esp+0x20]
        c.edi = c.eax;  // 001591A2 mov edi, eax
        W8(c.esp + 0x54u, uint8_t(0x6u));  // 001591A4 mov byte ptr [esp+0x54], 0x06
        CallAt(c, 0x0011D640, 0x001591AE);  // 001591A9 call 0x0011D640
    }
    c.ecx = c.edi;  // 001591AE mov ecx, edi
    CallAt(c, 0x0011D600, 0x001591B5);  // 001591B0 call 0x0011D600
    c.edi = 0u;  // 001591B5 xor edi, edi
loc_001591B7:
    c.edx = R32(c.esp + 0x38u);  // 001591B7 mov edx, [esp+0x38]
    c.eax = 0u;  // 001591BB xor eax, eax
    c.esi = 0u;  // 001591BD xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.edi)) ? 1u : 0u);  // 001591C1 setnle al
    if (c.eax == c.edi) goto loc_00159235;  // 001591C6 jz 0x00159235
loc_001591C8:
    if (c.esi < R32(c.esp + 0x38u)) {  // 001591CC jnb 0x001591D7
        c.ecx = R32(c.esp + 0x30u);  // 001591CE mov ecx, [esp+0x30]
        c.ecx = c.ecx + c.esi * 4;  // 001591D2 lea ecx, [ecx+esi*4]
        goto loc_001591EF;  // 001591D5 jmp 0x001591EF
    }
    c.eax = c.esi + 0x1u;  // 001591D7 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 001591DA lea edx, [eax+0x03]
    Push(c, c.edx);  // 001591DD push edx
    Push(c, c.eax);  // 001591DE push eax
    c.ecx = c.esp + 0x38u;  // 001591DF lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x001591E8);  // 001591E3 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 001591E8 mov eax, [esp+0x30]
    c.ecx = c.eax + c.esi * 4;  // 001591EC lea ecx, [eax+esi*4]
loc_001591EF:
    c.edx = c.esp + 0x14Cu;  // 001591EF lea edx, [esp+0x14C]
    Push(c, c.edx);  // 001591F6 push edx
    c.eax = c.esp + 0x148u;  // 001591F7 lea eax, [esp+0x148]
    Push(c, c.eax);  // 001591FE push eax
    c.edx = c.esp + 0x6Cu;  // 001591FF lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00159203 push edx
    c.eax = c.esp + 0x24u;  // 00159204 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00159208 push eax
    Push(c, c.ecx);  // 00159209 push ecx
    c.ecx = R32(c.ecx);  // 0015920A mov ecx, [ecx]
    c.eax = c.esp;  // 0015920C mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0015920E mov [esp+0x34], esp
    Push(c, 0x156E70u);  // 00159212 push 0x156E70
    Push(c, c.edi);  // 00159217 push edi
    Push(c, c.edi);  // 00159218 push edi
    Push(c, c.edi);  // 00159219 push edi
    Push(c, c.edi);  // 0015921A push edi
    W32(c.eax, c.ecx);  // 0015921B mov [eax], ecx
    CallAt(c, 0x0017B370, 0x00159222);  // 0015921D call 0x0017B370
    c.edx = R32(c.esp + 0x60u);  // 00159222 mov edx, [esp+0x60]
    c.esp = c.esp + 0x28u;  // 00159226 add esp, 0x28
    c.esi = c.esi + 1u;  // 00159229 inc esi
    c.eax = 0u;  // 0015922A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0015922E setl al
    if (c.eax != c.edi) goto loc_001591C8;  // 00159233 jnz 0x001591C8
loc_00159235:
    c.eax = R32(c.esp + 0x30u);  // 00159235 mov eax, [esp+0x30]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 0015923B mov byte ptr [esp+0x50], 0x05
    if (ua != ub) {  // 00159240 jz 0x0015924B
        Push(c, c.eax);  // 00159242 push eax
        CallAt(c, 0x002F5E10, 0x00159248);  // 00159243 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00159248 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 0015924B mov eax, [esp+0x24]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 00159251 mov byte ptr [esp+0x50], 0x04
    if (ua != ub) {  // 00159256 jz 0x00159261
        Push(c, c.eax);  // 00159258 push eax
        CallAt(c, 0x002F5E10, 0x0015925E);  // 00159259 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0015925E add esp, 0x04
    }
    c.ecx = c.esp + 0x5Cu;  // 00159261 lea ecx, [esp+0x5C]
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00159265 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011D640, 0x0015926F);  // 0015926A call 0x0011D640
    c.ecx = c.esp + 0x60u;  // 0015926F lea ecx, [esp+0x60]
    W8(c.esp + 0x50u, uint8_t(0x2u));  // 00159273 mov byte ptr [esp+0x50], 0x02
    CallAt(c, 0x0011D640, 0x0015927D);  // 00159278 call 0x0011D640
    c.ecx = c.esp + 0x64u;  // 0015927D lea ecx, [esp+0x64]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00159281 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0052B970, 0x0015928B);  // 00159286 call 0x0052B970
    c.ecx = c.esp + 0x148u;  // 0015928B lea ecx, [esp+0x148]
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00159292 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D640, 0x0015929C);  // 00159297 call 0x0011D640
    c.ecx = c.esp + 0x14Cu;  // 0015929C lea ecx, [esp+0x14C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 001592A3 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001592B0);  // 001592AB call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 001592B0 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 001592B4 pop edi
    c.esi = Pop(c);  // 001592B5 pop esi
    c.ebp = Pop(c);  // 001592B6 pop ebp
    W32(c.fs_base, c.ecx);  // 001592B7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001592BE pop ebx
    c.esp = c.esp + 0x44u;  // 001592BF add esp, 0x44
    return Ret(c);  // 001592C2 ret
}

// BroScr_RunSpawnerGroupsByGroupname (001597A0): (the groups' names, the settings by value) the spawner groups run one after another: for each name the manager started (BroScr_SpawnerGroupManager), and when none of the level's spawners has it a wait and a notify of its end
void BroScr_RunSpawnerGroupsByGroupname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001597A0 push 0xFFFFFFFF
    Push(c, 0x36D930u);  // 001597A2 push 0x36D930
    c.eax = R32(c.fs_base);  // 001597A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001597AD push eax
    W32(c.fs_base, c.esp);  // 001597AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 001597B5 sub esp, 0x40
    Push(c, c.ebx);  // 001597B8 push ebx
    Push(c, c.ebp);  // 001597B9 push ebp
    Push(c, c.esi);  // 001597BA push esi
    Push(c, c.edi);  // 001597BB push edi
    c.edi = 0u;  // 001597BC xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 001597BE mov [esp+0x10], edi
    ua = R32(c.esp + 0x64u); ub = c.edi;
    W32(c.esp + 0x58u, 0x2u);  // 001597C6 mov dword ptr [esp+0x58], 0x02
    if (ua != ub) goto loc_00159805;  // 001597CE jnz 0x00159805
    c.ebx = R32(c.esp + 0x60u);  // 001597D0 mov ebx, [esp+0x60]
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 001597D6 mov byte ptr [esp+0x58], 0x01
    if (ua == ub) goto loc_00159C8E;  // 001597DB jz 0x00159C8E
    c.eax = R32(c.esp + 0x68u);  // 001597E1 mov eax, [esp+0x68]
    c.edi = c.ebx + c.eax * 4;  // 001597E5 lea edi, [ebx+eax*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 001597EA mov esi, ebx
    if (ua == ub) goto loc_00159C85;  // 001597EC jz 0x00159C85
loc_001597F2:
    c.ecx = c.esi;  // 001597F2 mov ecx, esi
    CallAt(c, 0x0011D640, 0x001597F9);  // 001597F4 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 001597F9 add esi, 0x04
    if (c.esi != c.edi) goto loc_001597F2;  // 001597FE jnz 0x001597F2
    goto loc_00159C85;  // 00159800 jmp 0x00159C85
loc_00159805:
    c.ecx = R32(c.esp + 0x6Cu);  // 00159805 mov ecx, [esp+0x6C]
    W32(c.esp + 0x18u, c.ecx);  // 00159809 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0015980D movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0015981A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00159839;  // 0015981E jp 0x00159839
    if (R32(c.esp + 0x70u) != c.edi) goto loc_00159839;  // 00159824 jnz 0x00159839
    c.ecx = c.esp + 0x60u;  // 00159826 lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 0015982A mov byte ptr [esp+0x58], 0x01
    CallAt(c, 0x0045C9C0, 0x00159834);  // 0015982F call 0x0045C9C0
    goto loc_00159C8E;  // 00159834 jmp 0x00159C8E
loc_00159839:
    c.ecx = R32(c.esp + 0x68u);  // 00159839 mov ecx, [esp+0x68]
    c.eax = 0u;  // 0015983D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00159841 setnle al
    if (c.eax == c.edi) goto loc_00159C61;  // 00159846 jz 0x00159C61
    c.ebx = 0u;  // 0015984C xor ebx, ebx
    c.esi = 0x1u;  // 0015984E mov esi, 0x01
    W32(c.esp + 0x18u, c.ebx);  // 00159853 mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.esi);  // 00159857 mov [esp+0x14], esi
    goto loc_00159860;  // 0015985B jmp 0x00159860
loc_00159860:
    c.eax = c.esi - 0x1u;  // 00159860 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00159865 jnb 0x00159870
        c.edx = R32(c.esp + 0x60u);  // 00159867 mov edx, [esp+0x60]
        c.eax = c.ebx + c.edx * 1;  // 0015986B lea eax, [ebx+edx*1]
        goto loc_00159885;  // 0015986E jmp 0x00159885
    }
    c.eax = c.esi + 0x3u;  // 00159870 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00159873 push eax
    Push(c, c.esi);  // 00159874 push esi
    c.ecx = c.esp + 0x68u;  // 00159875 lea ecx, [esp+0x68]
    CallAt(c, 0x0045C2E0, 0x0015987E);  // 00159879 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x60u);  // 0015987E mov ecx, [esp+0x60]
    c.eax = c.ebx + c.ecx * 1;  // 00159882 lea eax, [ebx+ecx*1]
loc_00159885:
    if (R32(c.eax) == c.edi) {  // 00159887 jnz 0x0015989B
        Push(c, 0x3D4CCCCDu);  // 00159889 push 0x3D4CCCCD
        CallAt(c, 0x0011E4F0, 0x00159893);  // 0015988E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00159893 add esp, 0x04
        goto loc_00159C39;  // 00159896 jmp 0x00159C39
    }
    W32(c.esp + 0x38u, c.edi);  // 0015989B mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 0015989F mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 001598A3 mov [esp+0x40], edi
    c.edx = c.esp + 0x38u;  // 001598A7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001598AB push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 001598AC mov byte ptr [esp+0x5C], 0x03
    CallAt(c, R32(0x9223D8u), 0x001598B7);  // 001598B1 call [0x009223D8]
    c.ecx = 0u;  // 001598B7 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 001598B9 add esp, 0x04
    W32(c.esp + 0x44u, c.ecx);  // 001598BC mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edi);  // 001598C0 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 001598C4 mov [esp+0x4C], edi
    c.ebx = R32(c.esp + 0x40u);  // 001598C8 mov ebx, [esp+0x40]
    c.eax = 0u;  // 001598CC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.edi)) ? 1u : 0u);  // 001598D0 setnle al
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 001598D3 mov byte ptr [esp+0x58], 0x04
    if (c.eax == c.edi) goto loc_00159A7F;  // 001598DA jz 0x00159A7F
    c.esi = 0x1u;  // 001598E0 mov esi, 0x01
loc_001598E5:
    c.eax = R32(c.esp + 0x68u);  // 001598E5 mov eax, [esp+0x68]
    c.ebx = c.esi - 0x1u;  // 001598E9 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 001598EE jnb 0x001598F9
        c.eax = R32(c.esp + 0x60u);  // 001598F0 mov eax, [esp+0x60]
        c.ebp = c.edi + c.eax * 1;  // 001598F4 lea ebp, [edi+eax*1]
        goto loc_0015990E;  // 001598F7 jmp 0x0015990E
    }
    c.ecx = c.esi + 0x3u;  // 001598F9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001598FC push ecx
    Push(c, c.esi);  // 001598FD push esi
    c.ecx = c.esp + 0x68u;  // 001598FE lea ecx, [esp+0x68]
    CallAt(c, 0x0045C2E0, 0x00159907);  // 00159902 call 0x0045C2E0
    c.edx = R32(c.esp + 0x60u);  // 00159907 mov edx, [esp+0x60]
    c.ebp = c.edi + c.edx * 1;  // 0015990B lea ebp, [edi+edx*1]
loc_0015990E:
    c.eax = c.ebp;  // 0015990E mov eax, ebp
    if (R32(c.eax) == 0x0u) goto loc_00159A54;  // 00159913 jz 0x00159A54
    if (c.ebx < R32(c.esp + 0x40u)) {  // 0015991D jnb 0x00159928
        c.eax = R32(c.esp + 0x38u);  // 0015991F mov eax, [esp+0x38]
        c.ecx = c.edi + c.eax * 1;  // 00159923 lea ecx, [edi+eax*1]
        goto loc_0015993D;  // 00159926 jmp 0x0015993D
    }
    c.ecx = c.esi + 0x3u;  // 00159928 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0015992B push ecx
    Push(c, c.esi);  // 0015992C push esi
    c.ecx = c.esp + 0x40u;  // 0015992D lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00159936);  // 00159931 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00159936 mov edx, [esp+0x38]
    c.ecx = c.edi + c.edx * 1;  // 0015993A lea ecx, [edi+edx*1]
loc_0015993D:
    c.eax = c.esp + 0x20u;  // 0015993D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00159941 push eax
    CallAt(c, 0x0011A030, 0x00159947);  // 00159942 call 0x0011A030
    c.edx = R32(c.esp + 0x10u);  // 00159947 mov edx, [esp+0x10]
    c.ecx = R32(c.eax);  // 0015994B mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 0015994D or edx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 00159952 mov byte ptr [esp+0x58], 0x05
    W32(c.esp + 0x10u, c.edx);  // 00159957 mov [esp+0x10], edx
    if (ua == 0) goto loc_001599D5;  // 0015995B jz 0x001599D5
    if (c.ebx < R32(c.esp + 0x40u)) {  // 00159961 jnb 0x0015996B
        c.ecx = R32(c.esp + 0x38u);  // 00159963 mov ecx, [esp+0x38]
        c.ecx = c.ecx + c.edi;  // 00159967 add ecx, edi
        goto loc_00159980;  // 00159969 jmp 0x00159980
    }
    c.edx = c.esi + 0x3u;  // 0015996B lea edx, [esi+0x03]
    Push(c, c.edx);  // 0015996E push edx
    Push(c, c.esi);  // 0015996F push esi
    c.ecx = c.esp + 0x40u;  // 00159970 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00159979);  // 00159974 call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 00159979 mov eax, [esp+0x38]
    c.ecx = c.edi + c.eax * 1;  // 0015997D lea ecx, [edi+eax*1]
loc_00159980:
    c.edx = c.esp + 0x1Cu;  // 00159980 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00159984 push edx
    CallAt(c, 0x0011A030, 0x0015998A);  // 00159985 call 0x0011A030
    c.ebx = c.eax;  // 0015998A mov ebx, eax
    c.edx = R32(c.esp + 0x10u);  // 0015998C mov edx, [esp+0x10]
    c.ecx = R32(c.esp + 0x68u);  // 00159990 mov ecx, [esp+0x68]
    c.edx = c.edx | 0x2u;  // 00159994 or edx, 0x02
    c.eax = c.esi - 0x1u;  // 00159997 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x58u, 0x6u);  // 0015999C mov dword ptr [esp+0x58], 0x06
    W32(c.esp + 0x10u, c.edx);  // 001599A4 mov [esp+0x10], edx
    if (ua < ub) {  // 001599A8 jnb 0x001599AE
        c.eax = c.ebp;  // 001599AA mov eax, ebp
        goto loc_001599C3;  // 001599AC jmp 0x001599C3
    }
    c.eax = c.esi + 0x3u;  // 001599AE lea eax, [esi+0x03]
    Push(c, c.eax);  // 001599B1 push eax
    Push(c, c.esi);  // 001599B2 push esi
    c.ecx = c.esp + 0x68u;  // 001599B3 lea ecx, [esp+0x68]
    CallAt(c, 0x0045C2E0, 0x001599BC);  // 001599B7 call 0x0045C2E0
    c.ecx = R32(c.esp + 0x60u);  // 001599BC mov ecx, [esp+0x60]
    c.eax = c.edi + c.ecx * 1;  // 001599C0 lea eax, [edi+ecx*1]
loc_001599C3:
    Push(c, c.eax);  // 001599C3 push eax
    Push(c, c.ebx);  // 001599C4 push ebx
    CallAt(c, 0x0011D820, 0x001599CA);  // 001599C5 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 001599CA add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001599D5;  // 001599CF jz 0x001599D5
    SetLow8(c.ebx, 0x1u);  // 001599D1 mov bl, 0x01
    goto loc_001599D7;  // 001599D3 jmp 0x001599D7
loc_001599D5:
    SetLow8(c.ebx, 0u);  // 001599D5 xor bl, bl
loc_001599D7:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x58u, 0x5u);  // 001599DC mov dword ptr [esp+0x58], 0x05
    if ((ua & ub) != 0) {  // 001599E4 jz 0x001599FA
        c.eax = R32(c.esp + 0x10u);  // 001599E6 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFDu;  // 001599EA and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 001599ED lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, c.eax);  // 001599F1 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x001599FA);  // 001599F5 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x58u, 0x4u);  // 001599FF mov dword ptr [esp+0x58], 0x04
    if ((ua & ub) != 0) {  // 00159A07 jz 0x00159A1D
        c.eax = R32(c.esp + 0x10u);  // 00159A09 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 00159A0D and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 00159A10 lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 00159A14 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x00159A1D);  // 00159A18 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_00159A54;  // 00159A1F jz 0x00159A54
    c.ecx = R32(c.esp + 0x40u);  // 00159A21 mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 00159A25 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00159A2A jnb 0x00159A35
        c.edx = R32(c.esp + 0x38u);  // 00159A2C mov edx, [esp+0x38]
        c.eax = c.edi + c.edx * 1;  // 00159A30 lea eax, [edi+edx*1]
        goto loc_00159A4A;  // 00159A33 jmp 0x00159A4A
    }
    c.eax = c.esi + 0x3u;  // 00159A35 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00159A38 push eax
    Push(c, c.esi);  // 00159A39 push esi
    c.ecx = c.esp + 0x40u;  // 00159A3A lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00159A43);  // 00159A3E call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 00159A43 mov ecx, [esp+0x38]
    c.eax = c.edi + c.ecx * 1;  // 00159A47 lea eax, [edi+ecx*1]
loc_00159A4A:
    Push(c, c.eax);  // 00159A4A push eax
    c.ecx = c.esp + 0x48u;  // 00159A4B lea ecx, [esp+0x48]
    CallAt(c, 0x00015B50, 0x00159A54);  // 00159A4F call 0x00015B50
loc_00159A54:
    c.ebx = R32(c.esp + 0x40u);  // 00159A54 mov ebx, [esp+0x40]
    c.esi = c.esi + 1u;  // 00159A58 inc esi
    c.eax = 0u;  // 00159A59 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00159A5B add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00159A5E lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 00159A63 setl al
    if (c.eax != 0) goto loc_001598E5;  // 00159A68 jnz 0x001598E5
    if (int32_t(R32(c.esp + 0x4Cu)) >= int32_t(0x1u)) goto loc_00159AB0;  // 00159A73 jnl 0x00159AB0
    c.ecx = R32(c.esp + 0x44u);  // 00159A75 mov ecx, [esp+0x44]
    c.esi = R32(c.esp + 0x14u);  // 00159A79 mov esi, [esp+0x14]
    c.edi = 0u;  // 00159A7D xor edi, edi
loc_00159A7F:
    ua = c.ecx; ub = c.edi;
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00159A81 mov byte ptr [esp+0x58], 0x03
    if (ua != ub) {  // 00159A86 jz 0x00159A91
        Push(c, c.ecx);  // 00159A88 push ecx
        CallAt(c, 0x002F5E10, 0x00159A8E);  // 00159A89 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00159A8E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 00159A91 mov eax, [esp+0x38]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00159A97 mov byte ptr [esp+0x58], 0x02
    if (ua == ub) goto loc_00159C39;  // 00159A9C jz 0x00159C39
    Push(c, c.eax);  // 00159AA2 push eax
    CallAt(c, 0x002F5E10, 0x00159AA8);  // 00159AA3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00159AA8 add esp, 0x04
    goto loc_00159C39;  // 00159AAB jmp 0x00159C39
loc_00159AB0:
    c.eax = R32(0x922EE0u);  // 00159AB0 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00159AB7 jz 0x00159ABE
        c.esi = c.eax + 0x4u;  // 00159AB9 lea esi, [eax+0x04]
        goto loc_00159AC0;  // 00159ABC jmp 0x00159AC0
    }
    c.esi = 0u;  // 00159ABE xor esi, esi
loc_00159AC0:
    Push(c, c.ecx);  // 00159AC0 push ecx
    c.ecx = c.esp;  // 00159AC1 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00159AC3 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 00159AC7 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00159AD1);  // 00159ACC call 0x0011D5E0
    Push(c, c.ecx);  // 00159AD1 push ecx
    c.ecx = c.esp;  // 00159AD2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00159AD4 mov [esp+0x30], esp
    Push(c, 0x922E90u);  // 00159AD8 push 0x922E90
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 00159ADD mov byte ptr [esp+0x64], 0x07
    CallAt(c, 0x0011D5E0, 0x00159AE7);  // 00159AE2 call 0x0011D5E0
    c.eax = R32(c.esp + 0x15Cu);  // 00159AE7 mov eax, [esp+0x15C]
    Push(c, c.eax);  // 00159AEE push eax
    c.esp = c.esp - 0xE0u;  // 00159AEF sub esp, 0xE0
    c.edx = c.esp + 0x160u;  // 00159AF5 lea edx, [esp+0x160]
    c.ecx = c.esp;  // 00159AFC mov ecx, esp
    W32(c.esp + 0x118u, c.esp);  // 00159AFE mov [esp+0x118], esp
    Push(c, c.edx);  // 00159B05 push edx
    W8(c.esp + 0x148u, uint8_t(0x8u));  // 00159B06 mov byte ptr [esp+0x148], 0x08
    CallAt(c, 0x0052BA50, 0x00159B13);  // 00159B0E call 0x0052BA50
    Push(c, c.ecx);  // 00159B13 push ecx
    c.ecx = c.esp;  // 00159B14 mov ecx, esp
    W32(c.esp + 0x120u, c.esp);  // 00159B16 mov [esp+0x120], esp
    Push(c, 0x922E90u);  // 00159B1D push 0x922E90
    W8(c.esp + 0x14Cu, uint8_t(0x9u));  // 00159B22 mov byte ptr [esp+0x14C], 0x09
    CallAt(c, 0x0011D5E0, 0x00159B2F);  // 00159B2A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x104u);  // 00159B2F mov ecx, [esp+0x104]
    c.edx = R32(c.esp + 0x158u);  // 00159B36 mov edx, [esp+0x158]
    c.eax = c.ecx - 0x1u;  // 00159B3D lea eax, [ecx-0x01]
    ua = c.eax; ub = c.edx;
    W8(c.esp + 0x148u, uint8_t(0xAu));  // 00159B42 mov byte ptr [esp+0x148], 0x0A
    if (ua < ub) {  // 00159B4A jnb 0x00159B5C
        c.eax = R32(c.esp + 0x108u);  // 00159B4C mov eax, [esp+0x108]
        c.ecx = R32(c.esp + 0x150u);  // 00159B53 mov ecx, [esp+0x150]
        goto loc_00159B7B;  // 00159B5A jmp 0x00159B7B
    }
    c.edx = c.ecx + 0x3u;  // 00159B5C lea edx, [ecx+0x03]
    Push(c, c.edx);  // 00159B5F push edx
    Push(c, c.ecx);  // 00159B60 push ecx
    c.ecx = c.esp + 0x158u;  // 00159B61 lea ecx, [esp+0x158]
    CallAt(c, 0x0045C2E0, 0x00159B6D);  // 00159B68 call 0x0045C2E0
    c.eax = R32(c.esp + 0x150u);  // 00159B6D mov eax, [esp+0x150]
    c.ecx = R32(c.esp + 0x108u);  // 00159B74 mov ecx, [esp+0x108]
loc_00159B7B:
    Push(c, c.ecx);  // 00159B7B push ecx
    c.eax = c.eax + c.ecx;  // 00159B7C add eax, ecx
    c.ecx = c.esp;  // 00159B7E mov ecx, esp
    W32(c.esp + 0x128u, c.esp);  // 00159B80 mov [esp+0x128], esp
    Push(c, c.eax);  // 00159B87 push eax
    CallAt(c, 0x0011D5E0, 0x00159B8D);  // 00159B88 call 0x0011D5E0
    c.edx = R32(c.esi);  // 00159B8D mov edx, [esi]
    Push(c, c.ecx);  // 00159B8F push ecx
    c.eax = c.esp;  // 00159B90 mov eax, esp
    W32(c.esp + 0x12Cu, c.esp);  // 00159B92 mov [esp+0x12C], esp
    W32(c.eax, c.edx);  // 00159B99 mov [eax], edx
    W8(c.esp + 0x150u, uint8_t(0x4u));  // 00159B9B mov byte ptr [esp+0x150], 0x04
    CallAt(c, 0x00158D40, 0x00159BA8);  // 00159BA3 call 0x00158D40
    c.ecx = R32(c.esp + 0x164u);  // 00159BA8 mov ecx, [esp+0x164]
    c.esp = c.esp + 0xF8u;  // 00159BAF add esp, 0xF8
    W32(c.esp + 0x24u, c.ecx);  // 00159BB5 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00159BB9 movss xmm0, dword ptr [esp+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00159BC6 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00159BCA jnp 0x00159BD7
        Push(c, c.ecx);  // 00159BCC push ecx
        CallAt(c, 0x0011E4F0, 0x00159BD2);  // 00159BCD call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00159BD2 add esp, 0x04
        goto loc_00159C07;  // 00159BD5 jmp 0x00159C07
    }
    c.eax = R32(c.esp + 0x70u);  // 00159BD7 mov eax, [esp+0x70]
    if (c.eax == 0) goto loc_00159C07;  // 00159BDD jz 0x00159C07
    c.eax = R32(0x922EE0u);  // 00159BDF mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00159BE6 jz 0x00159BED
        c.eax = c.eax + 0x4u;  // 00159BE8 add eax, 0x04
        goto loc_00159BEF;  // 00159BEB jmp 0x00159BEF
    }
    c.eax = 0u;  // 00159BED xor eax, eax
loc_00159BEF:
    c.edx = R32(c.eax);  // 00159BEF mov edx, [eax]
    c.ecx = c.esp + 0x70u;  // 00159BF1 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00159BF5 push ecx
    Push(c, c.ecx);  // 00159BF6 push ecx
    c.ecx = c.esp;  // 00159BF7 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00159BF9 mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 00159BFD mov [ecx], edx
    CallAt(c, 0x0011B830, 0x00159C04);  // 00159BFF call 0x0011B830
    c.esp = c.esp + 0x8u;  // 00159C04 add esp, 0x08
loc_00159C07:
    c.eax = R32(c.esp + 0x44u);  // 00159C07 mov eax, [esp+0x44]
    ua = c.eax;
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00159C0D mov byte ptr [esp+0x58], 0x03
    if (ua != 0) {  // 00159C12 jz 0x00159C1D
        Push(c, c.eax);  // 00159C14 push eax
        CallAt(c, 0x002F5E10, 0x00159C1A);  // 00159C15 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00159C1A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 00159C1D mov eax, [esp+0x38]
    ua = c.eax;
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00159C23 mov byte ptr [esp+0x58], 0x02
    if (ua != 0) {  // 00159C28 jz 0x00159C33
        Push(c, c.eax);  // 00159C2A push eax
        CallAt(c, 0x002F5E10, 0x00159C30);  // 00159C2B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00159C30 add esp, 0x04
    }
    c.esi = R32(c.esp + 0x14u);  // 00159C33 mov esi, [esp+0x14]
    c.edi = 0u;  // 00159C37 xor edi, edi
loc_00159C39:
    c.ebx = R32(c.esp + 0x18u);  // 00159C39 mov ebx, [esp+0x18]
    c.ecx = R32(c.esp + 0x68u);  // 00159C3D mov ecx, [esp+0x68]
    c.esi = c.esi + 1u;  // 00159C41 inc esi
    c.edx = 0u;  // 00159C42 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00159C44 add ebx, 0x04
    c.eax = c.esi - 0x1u;  // 00159C47 lea eax, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00159C4C setl dl
    W32(c.esp + 0x14u, c.esi);  // 00159C4F mov [esp+0x14], esi
    W32(c.esp + 0x18u, c.ebx);  // 00159C53 mov [esp+0x18], ebx
    c.eax = c.edx;  // 00159C57 mov eax, edx
    if (c.eax != c.edi) goto loc_00159860;  // 00159C5B jnz 0x00159860
loc_00159C61:
    c.ebx = R32(c.esp + 0x60u);  // 00159C61 mov ebx, [esp+0x60]
    ua = c.ebx; ub = c.edi;
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00159C67 mov byte ptr [esp+0x58], 0x01
    if (ua == ub) goto loc_00159C8E;  // 00159C6C jz 0x00159C8E
    c.edi = c.ebx + c.ecx * 4;  // 00159C6E lea edi, [ebx+ecx*4]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00159C73 mov esi, ebx
    if (ua == ub) goto loc_00159C85;  // 00159C75 jz 0x00159C85
loc_00159C77:
    c.ecx = c.esi;  // 00159C77 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00159C7E);  // 00159C79 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00159C7E add esi, 0x04
    if (c.esi != c.edi) goto loc_00159C77;  // 00159C83 jnz 0x00159C77
loc_00159C85:
    Push(c, c.ebx);  // 00159C85 push ebx
    CallAt(c, 0x002F5E10, 0x00159C8B);  // 00159C86 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00159C8B add esp, 0x04
loc_00159C8E:
    c.ecx = c.esp + 0x70u;  // 00159C8E lea ecx, [esp+0x70]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00159C92 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00159C9C);  // 00159C97 call 0x0011D640
    c.ecx = c.esp + 0x74u;  // 00159C9C lea ecx, [esp+0x74]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00159CA0 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0052B970, 0x00159CAD);  // 00159CA8 call 0x0052B970
    c.ecx = R32(c.esp + 0x50u);  // 00159CAD mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00159CB1 pop edi
    c.esi = Pop(c);  // 00159CB2 pop esi
    c.ebp = Pop(c);  // 00159CB3 pop ebp
    W32(c.fs_base, c.ecx);  // 00159CB4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00159CBB pop ebx
    c.esp = c.esp + 0x4Cu;  // 00159CBC add esp, 0x4C
    return Ret(c);  // 00159CBF ret
}

// BroScr_RespawnerThink_2 (0015C510): (a spawner, the settings by value) one AI of a respawner, another form: its delay waited (script_delay, or a random one between script_delay_min and script_delay_max), a place in its group's count taken, the AI spawned, named (_ai), given the settings (Scr_StartThread_ent_RespawnerAttributes), its targetname's list joined and its threads started
void BroScr_RespawnerThink_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0015C510 push 0xFFFFFFFF
    Push(c, 0x36DB19u);  // 0015C512 push 0x36DB19
    c.eax = R32(c.fs_base);  // 0015C517 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015C51D push eax
    W32(c.fs_base, c.esp);  // 0015C51E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 0015C525 sub esp, 0x24
    Push(c, c.ebx);  // 0015C528 push ebx
    Push(c, c.ebp);  // 0015C529 push ebp
    Push(c, c.esi);  // 0015C52A push esi
    Push(c, c.edi);  // 0015C52B push edi
    c.eax = R32(0x922EE0u);  // 0015C52C mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x188u);  // 0015C531 mov eax, [eax+0x188]
    ua = c.eax; ub = R32(0x922EC0u);
    c.esi = R32(c.esp + 0x44u);  // 0015C53D mov esi, [esp+0x44]
    W32(c.esp + 0x3Cu, 0x1u);  // 0015C541 mov dword ptr [esp+0x3C], 0x01
    if (ua == ub) goto loc_0015C575;  // 0015C549 jz 0x0015C575
    if (c.eax == 0) goto loc_0015C575;  // 0015C54D jz 0x0015C575
    c.ecx = c.esp + 0x28u;  // 0015C54F lea ecx, [esp+0x28]
    Push(c, c.esi);  // 0015C553 push esi
    Push(c, c.ecx);  // 0015C554 push ecx
    CallAt(c, R32(0x922B20u), 0x0015C55B);  // 0015C555 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015C55B mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0015C55D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0015C560 mov eax, [eax+0x08]
    Push(c, c.eax);  // 0015C563 push eax
    Push(c, c.edx);  // 0015C564 push edx
    Push(c, c.ecx);  // 0015C565 push ecx
    CallAt(c, R32(0x92249Cu), 0x0015C56C);  // 0015C566 call [0x0092249C]
    c.esp = c.esp + 0x14u;  // 0015C56C add esp, 0x14
    W32(c.esp + 0x14u, c.eax);  // 0015C56F mov [esp+0x14], eax
    goto loc_0015C57D;  // 0015C573 jmp 0x0015C57D
loc_0015C575:
    W32(c.esp + 0x14u, 0x0u);  // 0015C575 mov dword ptr [esp+0x14], 0x00
loc_0015C57D:
    Push(c, c.ecx);  // 0015C57D push ecx
    c.eax = c.esp;  // 0015C57E mov eax, esp
    c.edx = c.esp + 0x17u;  // 0015C580 lea edx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 0015C584 mov [esp+0x24], esp
    Push(c, c.edx);  // 0015C588 push edx
    W32(c.eax, c.esi);  // 0015C589 mov [eax], esi
    CallAt(c, 0x0012C360, 0x0015C590);  // 0015C58B call 0x0012C360
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C590 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015C592 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0015C597 jnz 0x0015C5AD
        Push(c, c.ecx);  // 0015C599 push ecx
        c.eax = c.esp;  // 0015C59A mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0015C59C mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 0015C5A0 mov [eax], esi
        CallAt(c, 0x0012C310, 0x0015C5A7);  // 0015C5A2 call 0x0012C310
        c.esp = c.esp + 0x4u;  // 0015C5A7 add esp, 0x04
        W8(c.eax, uint8_t(0x1u));  // 0015C5AA mov byte ptr [eax], 0x01
    }
    Push(c, c.esi);  // 0015C5AD push esi
    CallAt(c, 0x0011DB20, 0x0015C5B3);  // 0015C5AE call 0x0011DB20
    c.edi = c.eax;  // 0015C5B3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015C5B5 add esp, 0x04
    if (c.edi == 0) {  // 0015C5BA jnz 0x0015C5C1
        c.edi = 0x922E94u;  // 0015C5BC mov edi, 0x922E94
    }
    Push(c, 0x18B0887Bu);  // 0015C5C1 push 0x18B0887B
    c.ecx = c.edi;  // 0015C5C6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015C5CD);  // 0015C5C8 call 0x0011DB70
    if (c.eax == 0) {  // 0015C5CF jnz 0x0015C5EB
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015C5D1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 0015C5D6 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 0015C5DA mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 0015C5DE push ecx
        Push(c, 0x18B0887Bu);  // 0015C5DF push 0x18B0887B
        c.ecx = c.edi;  // 0015C5E4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015C5EB);  // 0015C5E6 call 0x0011EA10
    }
    c.edx = c.esp + 0x20u;  // 0015C5EB lea edx, [esp+0x20]
    Push(c, c.edx);  // 0015C5EF push edx
    c.ecx = c.esp + 0x48u;  // 0015C5F0 lea ecx, [esp+0x48]
    W8(c.eax, uint8_t(0x0u));  // 0015C5F4 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011A030, 0x0015C5FC);  // 0015C5F7 call 0x0011A030
    Push(c, c.eax);  // 0015C5FC push eax
    c.eax = c.esp + 0x28u;  // 0015C5FD lea eax, [esp+0x28]
    Push(c, c.eax);  // 0015C601 push eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0015C602 mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D8B0, 0x0015C60C);  // 0015C607 call 0x0011D8B0
    c.edi = R32(0x922EE0u);  // 0015C60C mov edi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015C612 add esp, 0x08
    c.ebp = c.eax;  // 0015C615 mov ebp, eax
    Push(c, c.ebp);  // 0015C617 push ebp
    c.ecx = c.esp + 0x1Cu;  // 0015C618 lea ecx, [esp+0x1C]
    c.edi = c.edi + 0x4B4u;  // 0015C61C add edi, 0x4B4
    Push(c, c.ecx);  // 0015C622 push ecx
    c.ecx = c.edi;  // 0015C623 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0015C62A);  // 0015C625 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0015C62A mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x18u);  // 0015C62D mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 0015C633 jnz 0x0015C658
        c.edx = R32(c.ebp);  // 0015C635 mov edx, [ebp]
        c.eax = R32(0x922EC0u);  // 0015C638 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x18u;  // 0015C63D lea ecx, [esp+0x18]
        W32(c.esp + 0x18u, c.edx);  // 0015C641 mov [esp+0x18], edx
        Push(c, c.ecx);  // 0015C645 push ecx
        c.edx = c.esp + 0x2Cu;  // 0015C646 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0015C64A push edx
        c.ecx = c.edi;  // 0015C64B mov ecx, edi
        W32(c.esp + 0x24u, c.eax);  // 0015C64D mov [esp+0x24], eax
        CallAt(c, 0x004608A0, 0x0015C656);  // 0015C651 call 0x004608A0
        c.eax = R32(c.eax);  // 0015C656 mov eax, [eax]
    }
    c.ebx = R32(c.eax + 0xCu);  // 0015C658 mov ebx, [eax+0x0C]
    c.ebx = c.ebx + 1u;  // 0015C65B inc ebx
    c.ecx = c.esp + 0x20u;  // 0015C65C lea ecx, [esp+0x20]
    W32(c.eax + 0xCu, c.ebx);  // 0015C660 mov [eax+0x0C], ebx
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0015C663 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0015C66D);  // 0015C668 call 0x0011D640
    c.ebx = R32(c.esp + 0x48u);  // 0015C66D mov ebx, [esp+0x48]
    Push(c, c.ebx);  // 0015C671 push ebx
    CallAt(c, R32(0x922214u), 0x0015C678);  // 0015C672 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015C678 add esp, 0x04
    if (c.eax != 0) {  // 0015C67D jz 0x0015C707
        Push(c, 0xC34930Du);  // 0015C683 push 0xC34930D
        Push(c, c.ebx);  // 0015C688 push ebx
        CallAt(c, R32(0x922188u), 0x0015C68F);  // 0015C689 call [0x00922188]
        Push(c, c.ebx);  // 0015C68F push ebx
        CallAt(c, 0x0011DB20, 0x0015C695);  // 0015C690 call 0x0011DB20
        c.edi = c.eax;  // 0015C695 mov edi, eax
        c.esp = c.esp + 0xCu;  // 0015C697 add esp, 0x0C
        if (c.edi == 0) {  // 0015C69C jnz 0x0015C6A3
            c.edi = 0x922E94u;  // 0015C69E mov edi, 0x922E94
        }
        Push(c, 0x846E35F4u);  // 0015C6A3 push 0x846E35F4
        c.ecx = c.edi;  // 0015C6A8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015C6AF);  // 0015C6AA call 0x0011DB70
        if (c.eax == 0) {  // 0015C6B1 jnz 0x0015C6C5
            c.eax = R32(0x922EC0u);  // 0015C6B3 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0015C6B8 push eax
            Push(c, 0x846E35F4u);  // 0015C6B9 push 0x846E35F4
            c.ecx = c.edi;  // 0015C6BE mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015C6C5);  // 0015C6C0 call 0x0011EA10
        }
        Push(c, c.ebx);  // 0015C6C5 push ebx
        W32(c.eax, 0x0u);  // 0015C6C6 mov dword ptr [eax], 0x00
        CallAt(c, 0x0011DB20, 0x0015C6D1);  // 0015C6CC call 0x0011DB20
        c.edi = c.eax;  // 0015C6D1 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0015C6D3 add esp, 0x04
        if (c.edi == 0) {  // 0015C6D8 jnz 0x0015C6DF
            c.edi = 0x922E94u;  // 0015C6DA mov edi, 0x922E94
        }
        Push(c, 0xAA7E54B7u);  // 0015C6DF push 0xAA7E54B7
        c.ecx = c.edi;  // 0015C6E4 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015C6EB);  // 0015C6E6 call 0x0011DB70
        if (c.eax == 0) {  // 0015C6ED jnz 0x0015C701
            c.eax = R32(0x922EC0u);  // 0015C6EF mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0015C6F4 push eax
            Push(c, 0xAA7E54B7u);  // 0015C6F5 push 0xAA7E54B7
            c.ecx = c.edi;  // 0015C6FA mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015C701);  // 0015C6FC call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 0015C701 mov dword ptr [eax], 0x00
    }
    Push(c, 0xC34930Du);  // 0015C707 push 0xC34930D
    Push(c, c.esi);  // 0015C70C push esi
    CallAt(c, R32(0x922188u), 0x0015C713);  // 0015C70D call [0x00922188]
    Push(c, c.esi);  // 0015C713 push esi
    CallAt(c, 0x0011DB20, 0x0015C719);  // 0015C714 call 0x0011DB20
    c.edi = c.eax;  // 0015C719 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0015C71B add esp, 0x0C
    if (c.edi == 0) {  // 0015C720 jnz 0x0015C727
        c.edi = 0x922E94u;  // 0015C722 mov edi, 0x922E94
    }
    Push(c, 0x788065EBu);  // 0015C727 push 0x788065EB
    c.ecx = c.edi;  // 0015C72C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015C733);  // 0015C72E call 0x0011DB70
    if (c.eax == 0) {  // 0015C735 jnz 0x0015C751
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015C737 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 0015C73C mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 0015C740 mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 0015C744 push ecx
        Push(c, 0x788065EBu);  // 0015C745 push 0x788065EB
        c.ecx = c.edi;  // 0015C74A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015C751);  // 0015C74C call 0x0011EA10
    }
    Push(c, c.ebx);  // 0015C751 push ebx
    W8(c.eax, uint8_t(0x1u));  // 0015C752 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922214u), 0x0015C75B);  // 0015C755 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015C75B add esp, 0x04
    ua = c.eax;
    c.eax = R32(0x922EC0u);  // 0015C760 mov eax, [0x00922EC0]
    if (ua != 0) {  // 0015C765 jz 0x0015C7A3
        c.edi = R32(c.esp + 0x12Cu);  // 0015C767 mov edi, [esp+0x12C]
        if (c.edi == c.eax) goto loc_0015C7E6;  // 0015C770 jz 0x0015C7E6
        Push(c, c.ecx);  // 0015C772 push ecx
        c.eax = c.esp;  // 0015C773 mov eax, esp
        c.edx = c.esp + 0x17u;  // 0015C775 lea edx, [esp+0x17]
        W32(c.esp + 0x28u, c.esp);  // 0015C779 mov [esp+0x28], esp
        Push(c, c.edx);  // 0015C77D push edx
        W32(c.eax, c.ebx);  // 0015C77E mov [eax], ebx
        CallAt(c, 0x0012B730, 0x0015C785);  // 0015C780 call 0x0012B730
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C785 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 0015C787 add esp, 0x08
        if ((c.ecx & 0xFF) != 0) goto loc_0015C7E6;  // 0015C78C jnz 0x0015C7E6
        Push(c, c.ecx);  // 0015C78E push ecx
        c.eax = c.esp;  // 0015C78F mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0015C791 mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 0015C795 mov [eax], ebx
        CallAt(c, 0x0012B6F0, 0x0015C79C);  // 0015C797 call 0x0012B6F0
        c.esp = c.esp + 0x4u;  // 0015C79C add esp, 0x04
        W32(c.eax, c.edi);  // 0015C79F mov [eax], edi
        goto loc_0015C7E6;  // 0015C7A1 jmp 0x0015C7E6
    }
    c.ebp = R32(c.esp + 0x12Cu);  // 0015C7A3 mov ebp, [esp+0x12C]
    if (c.ebp == c.eax) goto loc_0015C7E6;  // 0015C7AC jz 0x0015C7E6
    Push(c, c.esi);  // 0015C7AE push esi
    CallAt(c, 0x0011DB20, 0x0015C7B4);  // 0015C7AF call 0x0011DB20
    c.edi = c.eax;  // 0015C7B4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015C7B6 add esp, 0x04
    if (c.edi == 0) {  // 0015C7BB jnz 0x0015C7C2
        c.edi = 0x922E94u;  // 0015C7BD mov edi, 0x922E94
    }
    Push(c, 0x5F01D656u);  // 0015C7C2 push 0x5F01D656
    c.ecx = c.edi;  // 0015C7C7 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015C7CE);  // 0015C7C9 call 0x0011DB70
    if (c.eax == 0) {  // 0015C7D0 jnz 0x0015C7E4
        c.eax = R32(0x922EC0u);  // 0015C7D2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015C7D7 push eax
        Push(c, 0x5F01D656u);  // 0015C7D8 push 0x5F01D656
        c.ecx = c.edi;  // 0015C7DD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015C7E4);  // 0015C7DF call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 0015C7E4 mov [eax], ebp
loc_0015C7E6:
    Push(c, c.esi);  // 0015C7E6 push esi
    CallAt(c, R32(0x922B88u), 0x0015C7ED);  // 0015C7E7 call [0x00922B88]
    c.ecx = R32(0x922EC0u);  // 0015C7ED mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 0015C7F3 add esp, 0x04
    if (c.eax == c.ecx) {  // 0015C7F8 jnz 0x0015C806
        Push(c, 0x1u);  // 0015C7FA push 0x01
        Push(c, c.esi);  // 0015C7FC push esi
        CallAt(c, R32(0x922B8Cu), 0x0015C803);  // 0015C7FD call [0x00922B8C]
        c.esp = c.esp + 0x8u;  // 0015C803 add esp, 0x08
    }
    Push(c, c.ecx);  // 0015C806 push ecx
    c.eax = c.esp;  // 0015C807 mov eax, esp
    W32(c.eax, c.esi);  // 0015C809 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0015C80B lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015C80F mov [esp+0x28], esp
    Push(c, c.eax);  // 0015C813 push eax
    CallAt(c, 0x0012A140, 0x0015C819);  // 0015C814 call 0x0012A140
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C819 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015C81B add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0015C820 jz 0x0015C8B0
        Push(c, c.esi);  // 0015C826 push esi
        CallAt(c, 0x0011DB20, 0x0015C82C);  // 0015C827 call 0x0011DB20
        c.edi = c.eax;  // 0015C82C mov edi, eax
        c.esp = c.esp + 0x4u;  // 0015C82E add esp, 0x04
        if (c.edi == 0) {  // 0015C833 jnz 0x0015C83A
            c.edi = 0x922E94u;  // 0015C835 mov edi, 0x922E94
        }
        Push(c, 0x78063481u);  // 0015C83A push 0x78063481
        c.ecx = c.edi;  // 0015C83F mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015C846);  // 0015C841 call 0x0011DB70
        if (c.eax == 0) {  // 0015C848 jnz 0x0015C85C
            c.eax = R32(0x922EC0u);  // 0015C84A mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0015C84F push eax
            Push(c, 0x78063481u);  // 0015C850 push 0x78063481
            c.ecx = c.edi;  // 0015C855 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015C85C);  // 0015C857 call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 0015C85C mov eax, [eax]
        Push(c, c.eax);  // 0015C85E push eax
        Push(c, c.esi);  // 0015C85F push esi
        CallAt(c, R32(0x922B8Cu), 0x0015C866);  // 0015C860 call [0x00922B8C]
        Push(c, 0x9767CF68u);  // 0015C866 push 0x9767CF68
        Push(c, c.esi);  // 0015C86B push esi
        CallAt(c, R32(0x9221A4u), 0x0015C872);  // 0015C86C call [0x009221A4]
        Push(c, c.esi);  // 0015C872 push esi
        CallAt(c, 0x0011DB20, 0x0015C878);  // 0015C873 call 0x0011DB20
        c.edi = c.eax;  // 0015C878 mov edi, eax
        c.esp = c.esp + 0x14u;  // 0015C87A add esp, 0x14
        if (c.edi == 0) {  // 0015C87F jnz 0x0015C886
            c.edi = 0x922E94u;  // 0015C881 mov edi, 0x922E94
        }
        Push(c, 0x78063481u);  // 0015C886 push 0x78063481
        c.ecx = c.edi;  // 0015C88B mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015C892);  // 0015C88D call 0x0011DB70
        if (c.eax == 0) {  // 0015C894 jnz 0x0015C8A8
            c.eax = R32(0x922EC0u);  // 0015C896 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0015C89B push eax
            Push(c, 0x78063481u);  // 0015C89C push 0x78063481
            c.ecx = c.edi;  // 0015C8A1 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015C8A8);  // 0015C8A3 call 0x0011EA10
        }
        c.ecx = R32(0x922EBCu);  // 0015C8A8 mov ecx, [0x00922EBC]
        W32(c.eax, c.ecx);  // 0015C8AE mov [eax], ecx
    }
    Push(c, c.ecx);  // 0015C8B0 push ecx
    c.eax = c.esp;  // 0015C8B1 mov eax, esp
    c.edx = c.esp + 0x17u;  // 0015C8B3 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015C8B7 mov [esp+0x28], esp
    Push(c, c.edx);  // 0015C8BB push edx
    W32(c.eax, c.esi);  // 0015C8BC mov [eax], esi
    CallAt(c, 0x00193280, 0x0015C8C3);  // 0015C8BE call 0x00193280
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C8C3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015C8C5 add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 0015C8CA push ecx
    c.eax = c.esp;  // 0015C8CB mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015C8CD mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015C8D1 mov [eax], esi
    if (ua != 0) {  // 0015C8D3 jz 0x0015C908
        CallAt(c, 0x00193230, 0x0015C8DA);  // 0015C8D5 call 0x00193230
        c.eax = R32(c.eax);  // 0015C8DA mov eax, [eax]
        c.ecx = c.eax;  // 0015C8DC mov ecx, eax
        Push(c, c.ecx);  // 0015C8DE push ecx
        W32(c.esp + 0x28u, c.eax);  // 0015C8DF mov [esp+0x28], eax
        CallAt(c, 0x0011E4F0, 0x0015C8E8);  // 0015C8E3 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0015C8E8 add esp, 0x04
        c.eax = c.esp;  // 0015C8EB mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0015C8ED mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 0015C8F1 mov [eax], esi
        CallAt(c, 0x00193230, 0x0015C8F8);  // 0015C8F3 call 0x00193230
        c.edx = R32(0x922EA4u);  // 0015C8F8 mov edx, [0x00922EA4]
        c.esp = c.esp + 0x4u;  // 0015C8FE add esp, 0x04
        W32(c.eax, c.edx);  // 0015C901 mov [eax], edx
        goto loc_0015CA2F;  // 0015C903 jmp 0x0015CA2F
    }
    CallAt(c, 0x0012C310, 0x0015C90D);  // 0015C908 call 0x0012C310
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C90D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0015C90F add esp, 0x04
    if ((c.ecx & 0xFF) != 0) goto loc_0015CA2F;  // 0015C914 jnz 0x0015CA2F
    Push(c, c.ecx);  // 0015C91A push ecx
    c.eax = c.esp;  // 0015C91B mov eax, esp
    W32(c.eax, c.esi);  // 0015C91D mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0015C91F lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015C923 mov [esp+0x28], esp
    Push(c, c.eax);  // 0015C927 push eax
    CallAt(c, 0x00190EC0, 0x0015C92D);  // 0015C928 call 0x00190EC0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C92D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015C92F add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.ecx);  // 0015C934 push ecx
    c.eax = c.esp;  // 0015C935 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015C937 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015C93B mov [eax], esi
    if (ua != 0) {  // 0015C93D jz 0x0015C988
        CallAt(c, 0x00190E70, 0x0015C944);  // 0015C93F call 0x00190E70
        c.ecx = R32(c.eax);  // 0015C944 mov ecx, [eax]
        c.eax = c.esp;  // 0015C946 mov eax, esp
        W32(c.esp + 0x24u, c.ecx);  // 0015C948 mov [esp+0x24], ecx
        W32(c.esp + 0x28u, c.esp);  // 0015C94C mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 0015C950 mov [eax], esi
        CallAt(c, 0x00190E70, 0x0015C957);  // 0015C952 call 0x00190E70
        c.edx = R32(c.esp + 0x24u);  // 0015C957 mov edx, [esp+0x24]
        Push(c, c.edx);  // 0015C95B push edx
        c.edi = c.eax;  // 0015C95C mov edi, eax
        CallAt(c, R32(0x922230u), 0x0015C964);  // 0015C95E call [0x00922230]
        c.eax = R32(c.edi);  // 0015C964 mov eax, [edi]
        W32(c.esp + 0x28u, c.eax);  // 0015C966 mov [esp+0x28], eax
        x87_push(c, double(F(c.esp + 0x28u)));  // 0015C96A fld [esp+0x28]
        { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0015C96E fadd st0, st1
        FstpF(c, c.esp + 0x28u);  // 0015C970 fstp [esp+0x28]
        c.ecx = R32(c.esp + 0x28u);  // 0015C974 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 0015C978 push ecx
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0015C979 fstp st0
        CallAt(c, 0x0011E4F0, 0x0015C980);  // 0015C97B call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 0015C980 add esp, 0x0C
        goto loc_0015CA2F;  // 0015C983 jmp 0x0015CA2F
    }
    c.edx = c.esp + 0x17u;  // 0015C988 lea edx, [esp+0x17]
    Push(c, c.edx);  // 0015C98C push edx
    CallAt(c, 0x00190540, 0x0015C992);  // 0015C98D call 0x00190540
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C992 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015C994 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0015CA2F;  // 0015C999 jz 0x0015CA2F
    Push(c, c.ecx);  // 0015C99F push ecx
    c.eax = c.esp;  // 0015C9A0 mov eax, esp
    W32(c.eax, c.esi);  // 0015C9A2 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0015C9A4 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015C9A8 mov [esp+0x28], esp
    Push(c, c.eax);  // 0015C9AC push eax
    CallAt(c, 0x0018FB60, 0x0015C9B2);  // 0015C9AD call 0x0018FB60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015C9B2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015C9B4 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0015CA2F;  // 0015C9B9 jz 0x0015CA2F
    Push(c, c.ecx);  // 0015C9BB push ecx
    c.eax = c.esp;  // 0015C9BC mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015C9BE mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015C9C2 mov [eax], esi
    CallAt(c, 0x0018FB10, 0x0015C9C9);  // 0015C9C4 call 0x0018FB10
    LoadSS(c, 0, R32(c.eax));  // 0015C9C9 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0015C9CD mov eax, esp
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0015C9CF movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.esp);  // 0015C9D5 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015C9D9 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0015C9E0);  // 0015C9DB call 0x001904F0
    LoadSS(c, 0, R32(c.eax));  // 0015C9E0 movss xmm0, dword ptr [eax]
    c.eax = c.esp;  // 0015C9E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0015C9E6 movss [esp+0x1C], xmm0
    W32(c.esp + 0x28u, c.esp);  // 0015C9EC mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015C9F0 mov [eax], esi
    CallAt(c, 0x001904F0, 0x0015C9F7);  // 0015C9F2 call 0x001904F0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0015C9F7 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 0015C9FD subss xmm0, [esp+0x1C]
    c.edi = c.eax;  // 0015CA03 mov edi, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0015CA05 movss [esp], xmm0
    CallAt(c, R32(0x922230u), 0x0015CA10);  // 0015CA0A call [0x00922230]
    c.ecx = R32(c.edi);  // 0015CA10 mov ecx, [edi]
    W32(c.esp + 0x24u, c.ecx);  // 0015CA12 mov [esp+0x24], ecx
    x87_push(c, double(F(c.esp + 0x24u)));  // 0015CA16 fld [esp+0x24]
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s)); }  // 0015CA1A fadd st0, st1
    FstpF(c, c.esp + 0x24u);  // 0015CA1C fstp [esp+0x24]
    c.edx = R32(c.esp + 0x24u);  // 0015CA20 mov edx, [esp+0x24]
    Push(c, c.edx);  // 0015CA24 push edx
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0015CA25 fstp st0
    CallAt(c, 0x0011E4F0, 0x0015CA2C);  // 0015CA27 call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0015CA2C add esp, 0x08
loc_0015CA2F:
    Push(c, c.ecx);  // 0015CA2F push ecx
    c.eax = c.esp;  // 0015CA30 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015CA32 mov [esp+0x28], esp
    Push(c, c.ecx);  // 0015CA36 push ecx
    W32(c.eax, c.ebx);  // 0015CA37 mov [eax], ebx
    c.eax = c.esp;  // 0015CA39 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015CA3B mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0015CA3F mov [eax], esi
    CallAt(c, 0x0013B5F0, 0x0015CA46);  // 0015CA41 call 0x0013B5F0
    Push(c, c.esi);  // 0015CA46 push esi
    CallAt(c, 0x0011DB20, 0x0015CA4C);  // 0015CA47 call 0x0011DB20
    c.edi = c.eax;  // 0015CA4C mov edi, eax
    c.esp = c.esp + 0xCu;  // 0015CA4E add esp, 0x0C
    if (c.edi == 0) {  // 0015CA53 jnz 0x0015CA5A
        c.edi = 0x922E94u;  // 0015CA55 mov edi, 0x922E94
    }
    Push(c, 0x788065EBu);  // 0015CA5A push 0x788065EB
    c.ecx = c.edi;  // 0015CA5F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015CA66);  // 0015CA61 call 0x0011DB70
    if (c.eax == 0) {  // 0015CA68 jnz 0x0015CA84
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015CA6A mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 0015CA6F mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 0015CA73 mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 0015CA77 push ecx
        Push(c, 0x788065EBu);  // 0015CA78 push 0x788065EB
        c.ecx = c.edi;  // 0015CA7D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015CA84);  // 0015CA7F call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0015CDC7;  // 0015CA87 jz 0x0015CDC7
    Push(c, c.ecx);  // 0015CA8D push ecx
    c.eax = c.esp;  // 0015CA8E mov eax, esp
    c.edx = c.esp + 0x17u;  // 0015CA90 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015CA94 mov [esp+0x28], esp
    Push(c, c.edx);  // 0015CA98 push edx
    W32(c.eax, c.esi);  // 0015CA99 mov [eax], esi
    CallAt(c, 0x00191380, 0x0015CAA0);  // 0015CA9B call 0x00191380
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015CAA0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015CAA2 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0015CACE;  // 0015CAA7 jz 0x0015CACE
    Push(c, c.ecx);  // 0015CAA9 push ecx
    c.eax = c.esp;  // 0015CAAA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015CAAC mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015CAB0 mov [eax], esi
    CallAt(c, 0x00191340, 0x0015CAB7);  // 0015CAB2 call 0x00191340
    c.ecx = R32(c.eax);  // 0015CAB7 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0015CAB9 add esp, 0x04
    if (c.ecx == 0) goto loc_0015CACE;  // 0015CABE jz 0x0015CACE
    c.eax = R32(c.esp + 0x14u);  // 0015CAC0 mov eax, [esp+0x14]
    Push(c, c.eax);  // 0015CAC4 push eax
    Push(c, c.esi);  // 0015CAC5 push esi
    CallAt(c, R32(0x922520u), 0x0015CACC);  // 0015CAC6 call [0x00922520]
    goto loc_0015CADA;  // 0015CACC jmp 0x0015CADA
loc_0015CACE:
    c.ecx = R32(c.esp + 0x14u);  // 0015CACE mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 0015CAD2 push ecx
    Push(c, c.esi);  // 0015CAD3 push esi
    CallAt(c, R32(0x922518u), 0x0015CADA);  // 0015CAD4 call [0x00922518]
loc_0015CADA:
    c.edi = c.eax;  // 0015CADA mov edi, eax
    c.esp = c.esp + 0x8u;  // 0015CADC add esp, 0x08
    Push(c, c.edi);  // 0015CADF push edi
    W32(c.esp + 0x1Cu, c.edi);  // 0015CAE0 mov [esp+0x1C], edi
    CallAt(c, R32(0x922214u), 0x0015CAEA);  // 0015CAE4 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015CAEA add esp, 0x04
    if (c.eax == 0) goto loc_0015CD84;  // 0015CAEF jz 0x0015CD84
    Push(c, c.ecx);  // 0015CAF5 push ecx
    c.eax = c.esp;  // 0015CAF6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015CAF8 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 0015CAFC mov [eax], edi
    CallAt(c, 0x00197470, 0x0015CB03);  // 0015CAFE call 0x00197470
    W8(c.eax, uint8_t(0x1u));  // 0015CB03 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0015CB06 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015CB08 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015CB0C mov [eax], esi
    CallAt(c, 0x0012C310, 0x0015CB13);  // 0015CB0E call 0x0012C310
    W8(c.eax, uint8_t(0x0u));  // 0015CB13 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 0015CB16 mov eax, esp
    c.edx = c.esp + 0x17u;  // 0015CB18 lea edx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015CB1C mov [esp+0x28], esp
    Push(c, c.edx);  // 0015CB20 push edx
    W32(c.eax, c.esi);  // 0015CB21 mov [eax], esi
    CallAt(c, 0x0012A980, 0x0015CB28);  // 0015CB23 call 0x0012A980
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015CB28 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015CB2A add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0015CB2F jnz 0x0015CB48
        Push(c, c.ecx);  // 0015CB31 push ecx
        c.eax = c.esp;  // 0015CB32 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0015CB34 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 0015CB38 mov [eax], esi
        CallAt(c, 0x0012A940, 0x0015CB3F);  // 0015CB3A call 0x0012A940
        c.esp = c.esp + 0x4u;  // 0015CB3F add esp, 0x04
        W32(c.eax, 0x0u);  // 0015CB42 mov dword ptr [eax], 0x00
    }
    Push(c, c.ecx);  // 0015CB48 push ecx
    c.eax = c.esp;  // 0015CB49 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0015CB4B mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0015CB4F mov [eax], esi
    CallAt(c, 0x0012A940, 0x0015CB56);  // 0015CB51 call 0x0012A940
    c.ebp = R32(c.eax);  // 0015CB56 mov ebp, [eax]
    c.esp = c.esp + 0x4u;  // 0015CB58 add esp, 0x04
    c.ebp = c.ebp + 1u;  // 0015CB5B inc ebp
    W32(c.eax, c.ebp);  // 0015CB5C mov [eax], ebp
    c.eax = 0xC0BB2676u;  // 0015CB5E mov eax, 0xC0BB2676
    Push(c, c.eax);  // 0015CB63 push eax
    Push(c, c.ecx);  // 0015CB64 push ecx
    c.eax = c.esp;  // 0015CB65 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015CB67 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0015CB6B mov [eax], edi
    CallAt(c, 0x0011E570, 0x0015CB72);  // 0015CB6D call 0x0011E570
    Push(c, c.ebx);  // 0015CB72 push ebx
    CallAt(c, R32(0x922214u), 0x0015CB79);  // 0015CB73 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0015CB79 add esp, 0x0C
    if (c.eax != 0) {  // 0015CB7E jz 0x0015CB96
        Push(c, c.ecx);  // 0015CB80 push ecx
        c.eax = c.esp;  // 0015CB81 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0015CB83 mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 0015CB87 mov [eax], ebx
        CallAt(c, 0x001299D0, 0x0015CB8E);  // 0015CB89 call 0x001299D0
        c.ecx = R32(c.eax);  // 0015CB8E mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 0015CB90 add esp, 0x04
        c.ecx = c.ecx + 1u;  // 0015CB93 inc ecx
        W32(c.eax, c.ecx);  // 0015CB94 mov [eax], ecx
    }
    c.eax = c.esp + 0x14u;  // 0015CB96 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0015CB9A push eax
    c.ecx = c.esp + 0x48u;  // 0015CB9B lea ecx, [esp+0x48]
    CallAt(c, 0x0011A030, 0x0015CBA4);  // 0015CB9F call 0x0011A030
    Push(c, 0x824EA4u);  // 0015CBA4 push 0x824EA4
    Push(c, c.eax);  // 0015CBA9 push eax
    c.ecx = c.esp + 0x28u;  // 0015CBAA lea ecx, [esp+0x28]
    SetLow8(c.ebx, 0x3u);  // 0015CBAE mov bl, 0x03
    Push(c, c.ecx);  // 0015CBB0 push ecx
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0015CBB1 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011EEC0, 0x0015CBBA);  // 0015CBB5 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 0015CBBA add esp, 0x08
    c.ecx = c.esp;  // 0015CBBD mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0015CBBF mov [esp+0x28], esp
    Push(c, c.eax);  // 0015CBC3 push eax
    W8(c.esp + 0x44u, uint8_t(0x4u));  // 0015CBC4 mov byte ptr [esp+0x44], 0x04
    CallAt(c, 0x0011D5E0, 0x0015CBCE);  // 0015CBC9 call 0x0011D5E0
    Push(c, c.edi);  // 0015CBCE push edi
    CallAt(c, R32(0x922B54u), 0x0015CBD5);  // 0015CBCF call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0015CBD5 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0015CBD8 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0015CBDC mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0015CBE5);  // 0015CBE0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0015CBE5 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0015CBE9 mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0015CBF3);  // 0015CBEE call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 0015CBF3 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0015CBF7 push edx
    Push(c, c.ecx);  // 0015CBF8 push ecx
    c.eax = c.esp;  // 0015CBF9 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015CBFB mov [esp+0x2C], esp
    Push(c, 0x132F40u);  // 0015CBFF push 0x132F40
    Push(c, 0x0u);  // 0015CC04 push 0x00
    Push(c, 0x0u);  // 0015CC06 push 0x00
    Push(c, 0x0u);  // 0015CC08 push 0x00
    Push(c, 0x0u);  // 0015CC0A push 0x00
    W32(c.eax, c.edi);  // 0015CC0C mov [eax], edi
    CallAt(c, 0x0017B410, 0x0015CC13);  // 0015CC0E call 0x0017B410
    c.esp = c.esp + 0x1Cu;  // 0015CC13 add esp, 0x1C
    c.eax = c.esp + 0x20u;  // 0015CC16 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0015CC1A push eax
    c.ecx = c.esp + 0x48u;  // 0015CC1B lea ecx, [esp+0x48]
    CallAt(c, 0x00119E50, 0x0015CC24);  // 0015CC1F call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 0015CC27 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0015CC2B setnz bl
    CallAt(c, 0x0011D640, 0x0015CC33);  // 0015CC2E call 0x0011D640
    c.ebp = 0u;  // 0015CC33 xor ebp, ebp
    if ((c.ebx & 0xFF) == 0) goto loc_0015CD06;  // 0015CC37 jz 0x0015CD06
    W32(c.esp + 0x28u, c.ebp);  // 0015CC3D mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0015CC41 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0015CC45 mov [esp+0x30], ebp
    Push(c, 0x82DDA8u);  // 0015CC49 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0015CC4E lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0015CC52 mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011EB50, 0x0015CC5C);  // 0015CC57 call 0x0011EB50
    c.ecx = c.esp + 0x20u;  // 0015CC5C lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0015CC60 push ecx
    SetLow8(c.ebx, 0x6u);  // 0015CC61 mov bl, 0x06
    c.ecx = c.esp + 0x48u;  // 0015CC63 lea ecx, [esp+0x48]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0015CC67 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x00119E50, 0x0015CC70);  // 0015CC6B call 0x00119E50
    c.edx = c.esp + 0x28u;  // 0015CC70 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0015CC74 push edx
    c.ecx = c.esp + 0x18u;  // 0015CC75 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0015CC79 push ecx
    Push(c, c.eax);  // 0015CC7A push eax
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0015CC7B mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011F1B0, 0x0015CC85);  // 0015CC80 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0015CC85 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0015CC88 lea ecx, [esp+0x20]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0015CC8C mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x0015CC95);  // 0015CC90 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0015CC95 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 0015CC99 mov byte ptr [esp+0x3C], 0x05
    CallAt(c, 0x0011D640, 0x0015CCA3);  // 0015CC9E call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 0015CCA3 mov eax, [esp+0x30]
    if (int32_t(c.eax) > int32_t(c.ebp)) {  // 0015CCA9 jle 0x0015CCF0
        Push(c, c.eax);  // 0015CCAB push eax
        CallAt(c, R32(0x92222Cu), 0x0015CCB2);  // 0015CCAC call [0x0092222C]
        Push(c, 0x42000000u);  // 0015CCB2 push 0x42000000
        Push(c, c.edi);  // 0015CCB7 push edi
        c.ebx = c.eax;  // 0015CCB8 mov ebx, eax
        CallAt(c, R32(0x922DF4u), 0x0015CCC0);  // 0015CCBA call [0x00922DF4]
        c.esp = c.esp + 0xCu;  // 0015CCC0 add esp, 0x0C
        c.edx = c.esp + 0x130u;  // 0015CCC3 lea edx, [esp+0x130]
        Push(c, c.edx);  // 0015CCCA push edx
        Push(c, c.ebx);  // 0015CCCB push ebx
        c.ecx = c.esp + 0x30u;  // 0015CCCC lea ecx, [esp+0x30]
        CallAt(c, 0x0045CEB0, 0x0015CCD5);  // 0015CCD0 call 0x0045CEB0
        Push(c, c.eax);  // 0015CCD5 push eax
        Push(c, c.ecx);  // 0015CCD6 push ecx
        c.eax = c.esp;  // 0015CCD7 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 0015CCD9 mov [esp+0x30], esp
        Push(c, 0x13B880u);  // 0015CCDD push 0x13B880
        Push(c, c.ebp);  // 0015CCE2 push ebp
        Push(c, c.ebp);  // 0015CCE3 push ebp
        Push(c, c.ebp);  // 0015CCE4 push ebp
        Push(c, c.ebp);  // 0015CCE5 push ebp
        W32(c.eax, c.edi);  // 0015CCE6 mov [eax], edi
        CallAt(c, 0x004B0AE0, 0x0015CCED);  // 0015CCE8 call 0x004B0AE0
        c.esp = c.esp + 0x20u;  // 0015CCED add esp, 0x20
    }
    c.eax = R32(c.esp + 0x28u);  // 0015CCF0 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0015CCF6 mov byte ptr [esp+0x3C], 0x01
    if (ua == ub) goto loc_0015CD06;  // 0015CCFB jz 0x0015CD06
    Push(c, c.eax);  // 0015CCFD push eax
    CallAt(c, 0x002F5E10, 0x0015CD03);  // 0015CCFE call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0015CD03 add esp, 0x04
loc_0015CD06:
    c.eax = c.esp + 0x18u;  // 0015CD06 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0015CD0A push eax
    c.ecx = c.esp + 0x4Cu;  // 0015CD0B lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0015CD0F push ecx
    Push(c, c.ecx);  // 0015CD10 push ecx
    c.eax = c.esp;  // 0015CD11 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0015CD13 mov [esp+0x30], esp
    Push(c, 0x152310u);  // 0015CD17 push 0x152310
    Push(c, c.ebp);  // 0015CD1C push ebp
    Push(c, c.ebp);  // 0015CD1D push ebp
    Push(c, c.ebp);  // 0015CD1E push ebp
    Push(c, c.ebp);  // 0015CD1F push ebp
    W32(c.eax, c.esi);  // 0015CD20 mov [eax], esi
    CallAt(c, 0x0045A620, 0x0015CD27);  // 0015CD22 call 0x0045A620
    c.esp = c.esp + 0x1Cu;  // 0015CD27 add esp, 0x1C
    c.eax = c.esp;  // 0015CD2A mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0015CD2C mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 0015CD30 mov [eax], esi
    CallAt(c, 0x0012E380, 0x0015CD37);  // 0015CD32 call 0x0012E380
    W8(c.eax, uint8_t(0x0u));  // 0015CD37 mov byte ptr [eax], 0x00
    c.esp = c.esp + 0x4u;  // 0015CD3A add esp, 0x04
    c.eax = 0x6730AE8u;  // 0015CD3D mov eax, 0x6730AE8
    Push(c, c.eax);  // 0015CD42 push eax
    Push(c, c.ecx);  // 0015CD43 push ecx
    c.eax = c.esp;  // 0015CD44 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0015CD46 mov [esp+0x50], esp
    W32(c.eax, c.edi);  // 0015CD4A mov [eax], edi
    CallAt(c, 0x0011E570, 0x0015CD51);  // 0015CD4C call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0015CD51 add esp, 0x04
    c.eax = c.esp;  // 0015CD54 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0015CD56 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 0015CD5A mov [eax], esi
    CallAt(c, 0x0012A940, 0x0015CD61);  // 0015CD5C call 0x0012A940
    c.ecx = R32(c.eax);  // 0015CD61 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0015CD63 add esp, 0x04
    c.ecx = c.ecx - 1u;  // 0015CD66 dec ecx
    c.edx = c.esp + 0x48u;  // 0015CD67 lea edx, [esp+0x48]
    W32(c.eax, c.ecx);  // 0015CD6B mov [eax], ecx
    Push(c, c.edx);  // 0015CD6D push edx
    c.ecx = c.esp + 0x48u;  // 0015CD6E lea ecx, [esp+0x48]
    CallAt(c, 0x0011A030, 0x0015CD77);  // 0015CD72 call 0x0011A030
    Push(c, c.eax);  // 0015CD77 push eax
    c.eax = c.esp + 0x28u;  // 0015CD78 lea eax, [esp+0x28]
    W8(c.esp + 0x40u, uint8_t(0x8u));  // 0015CD7C mov byte ptr [esp+0x40], 0x08
    Push(c, c.eax);  // 0015CD81 push eax
    goto loc_0015CD9D;  // 0015CD82 jmp 0x0015CD9D
loc_0015CD84:
    c.ecx = c.esp + 0x48u;  // 0015CD84 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0015CD88 push ecx
    c.ecx = c.esp + 0x48u;  // 0015CD89 lea ecx, [esp+0x48]
    CallAt(c, 0x0011A030, 0x0015CD92);  // 0015CD8D call 0x0011A030
    Push(c, c.eax);  // 0015CD92 push eax
    c.edx = c.esp + 0x28u;  // 0015CD93 lea edx, [esp+0x28]
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 0015CD97 mov byte ptr [esp+0x40], 0x09
    Push(c, c.edx);  // 0015CD9C push edx
loc_0015CD9D:
    CallAt(c, 0x0011D8B0, 0x0015CDA2);  // 0015CD9D call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0015CDA2 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015CDA8 add esp, 0x08
    c.ecx = c.ecx + 0x4B4u;  // 0015CDAB add ecx, 0x4B4
    Push(c, c.eax);  // 0015CDB1 push eax
    CallAt(c, 0x00460F80, 0x0015CDB7);  // 0015CDB2 call 0x00460F80
    W32(c.eax, R32(c.eax) - 1u);  // 0015CDB7 dec [eax]
    c.ecx = c.esp + 0x48u;  // 0015CDB9 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 0015CDBD mov byte ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011D640, 0x0015CDC7);  // 0015CDC2 call 0x0011D640
loc_0015CDC7:
    c.ecx = c.esp + 0x4Cu;  // 0015CDC7 lea ecx, [esp+0x4C]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 0015CDCB mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0052B970, 0x0015CDD5);  // 0015CDD0 call 0x0052B970
    c.ecx = c.esp + 0x130u;  // 0015CDD5 lea ecx, [esp+0x130]
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 0015CDDC mov dword ptr [esp+0x3C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015CDE9);  // 0015CDE4 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0015CDE9 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 0015CDED pop edi
    c.esi = Pop(c);  // 0015CDEE pop esi
    c.ebp = Pop(c);  // 0015CDEF pop ebp
    W32(c.fs_base, c.ecx);  // 0015CDF0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0015CDF7 pop ebx
    c.esp = c.esp + 0x30u;  // 0015CDF8 add esp, 0x30
    return Ret(c);  // 0015CDFB ret
}

// BroScr_SpawnerGroupManager_2 (00160110): (the group's name, the settings by value) another form of a spawner group's manager: the spawners with the name picked out of the level's list, a script_origin as its handle (the name with _manager), and for as long as the group lives a random one of its spawners started (Scr_StartThread_ent_ent_RespawnerAttributes_i_str) whenever a place is free
void BroScr_SpawnerGroupManager_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00160110 push 0xFFFFFFFF
    Push(c, 0x36DEEBu);  // 00160112 push 0x36DEEB
    c.eax = R32(c.fs_base);  // 00160117 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016011D push eax
    W32(c.fs_base, c.esp);  // 0016011E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xA4u;  // 00160125 sub esp, 0xA4
    Push(c, c.ebx);  // 0016012B push ebx
    Push(c, c.ebp);  // 0016012C push ebp
    Push(c, c.esi);  // 0016012D push esi
    c.ebx = 0u;  // 0016012E xor ebx, ebx
    Push(c, c.edi);  // 00160130 push edi
    c.esi = 0u;  // 00160131 xor esi, esi
    W32(c.esp + 0x18u, c.ebx);  // 00160133 mov [esp+0x18], ebx
    W32(c.esp + 0xBCu, c.esi);  // 00160137 mov [esp+0xBC], esi
    W32(c.esp + 0x2Cu, c.esi);  // 0016013E mov [esp+0x2C], esi
    W32(c.esp + 0x30u, c.esi);  // 00160142 mov [esp+0x30], esi
    W32(c.esp + 0x34u, c.esi);  // 00160146 mov [esp+0x34], esi
    c.eax = c.esp + 0x2Cu;  // 0016014A lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0016014E push eax
    W8(c.esp + 0xC0u, uint8_t(0x4u));  // 0016014F mov byte ptr [esp+0xC0], 0x04
    CallAt(c, R32(0x9223D8u), 0x0016015D);  // 00160157 call [0x009223D8]
    c.esp = c.esp + 0x4u;  // 0016015D add esp, 0x04
    W32(c.esp + 0x20u, c.esi);  // 00160160 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 00160164 mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 00160168 mov [esp+0x28], esi
    c.ecx = R32(c.esp + 0x34u);  // 0016016C mov ecx, [esp+0x34]
    c.eax = 0u;  // 00160170 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00160174 setnle al
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 00160177 mov byte ptr [esp+0xBC], 0x05
    if (c.eax == c.esi) goto loc_001602BE;  // 00160181 jz 0x001602BE
    c.edi = 0u;  // 00160187 xor edi, edi
    c.esi = 0x1u;  // 00160189 mov esi, 0x01
    // 0016018E mov edi, edi (filler)
loc_00160190:
    c.ebp = c.esi - 0x1u;  // 00160190 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00160195 jnb 0x0016019F
        c.ecx = R32(c.esp + 0x2Cu);  // 00160197 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 0016019B add ecx, edi
        goto loc_001601B4;  // 0016019D jmp 0x001601B4
    }
    c.edx = c.esi + 0x3u;  // 0016019F lea edx, [esi+0x03]
    Push(c, c.edx);  // 001601A2 push edx
    Push(c, c.esi);  // 001601A3 push esi
    c.ecx = c.esp + 0x34u;  // 001601A4 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001601AD);  // 001601A8 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 001601AD mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 001601B1 lea ecx, [edi+eax*1]
loc_001601B4:
    c.edx = c.esp + 0x1Cu;  // 001601B4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001601B8 push edx
    CallAt(c, 0x0011A030, 0x001601BE);  // 001601B9 call 0x0011A030
    c.ecx = R32(c.eax);  // 001601BE mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 001601C0 or ebx, 0x01
    ua = c.ecx;
    W8(c.esp + 0xBCu, uint8_t(0x6u));  // 001601C5 mov byte ptr [esp+0xBC], 0x06
    W32(c.esp + 0x18u, c.ebx);  // 001601CD mov [esp+0x18], ebx
    if (ua == 0) goto loc_0016022D;  // 001601D1 jz 0x0016022D
    if (c.ebp < R32(c.esp + 0x34u)) {  // 001601D7 jnb 0x001601E2
        c.eax = R32(c.esp + 0x2Cu);  // 001601D9 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 001601DD lea ecx, [edi+eax*1]
        goto loc_001601F7;  // 001601E0 jmp 0x001601F7
    }
    c.ecx = c.esi + 0x3u;  // 001601E2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001601E5 push ecx
    Push(c, c.esi);  // 001601E6 push esi
    c.ecx = c.esp + 0x34u;  // 001601E7 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001601F0);  // 001601EB call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 001601F0 mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 001601F4 lea ecx, [edi+edx*1]
loc_001601F7:
    c.eax = c.esp + 0x10u;  // 001601F7 lea eax, [esp+0x10]
    Push(c, c.eax);  // 001601FB push eax
    CallAt(c, 0x0011A030, 0x00160201);  // 001601FC call 0x0011A030
    c.ecx = c.esp + 0xC8u;  // 00160201 lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 00160208 push ecx
    c.ebx = c.ebx | 0x2u;  // 00160209 or ebx, 0x02
    Push(c, c.eax);  // 0016020C push eax
    W32(c.esp + 0xC4u, 0x7u);  // 0016020D mov dword ptr [esp+0xC4], 0x07
    W32(c.esp + 0x20u, c.ebx);  // 00160218 mov [esp+0x20], ebx
    CallAt(c, 0x0011D820, 0x00160221);  // 0016021C call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00160221 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x17u, uint8_t(0x1u));  // 00160226 mov byte ptr [esp+0x17], 0x01
    if (ua != 0) goto loc_00160232;  // 0016022B jnz 0x00160232
loc_0016022D:
    W8(c.esp + 0x17u, uint8_t(0x0u));  // 0016022D mov byte ptr [esp+0x17], 0x00
loc_00160232:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0xBCu, 0x6u);  // 00160235 mov dword ptr [esp+0xBC], 0x06
    if ((ua & ub) != 0) {  // 00160240 jz 0x00160252
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 00160242 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 00160245 lea ecx, [esp+0x10]
        W32(c.esp + 0x18u, c.ebx);  // 00160249 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x00160252);  // 0016024D call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0xBCu, 0x5u);  // 00160255 mov dword ptr [esp+0xBC], 0x05
    if ((ua & ub) != 0) {  // 00160260 jz 0x0016026E
        c.ecx = c.esp + 0x1Cu;  // 00160262 lea ecx, [esp+0x1C]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 00160266 and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x0016026E);  // 00160269 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x17u)));  // 0016026E mov al, byte ptr [esp+0x17]
    if ((c.eax & 0xFF) == 0) goto loc_001602A4;  // 00160274 jz 0x001602A4
    if (c.ebp < R32(c.esp + 0x34u)) {  // 0016027A jnb 0x00160285
        c.edx = R32(c.esp + 0x2Cu);  // 0016027C mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 00160280 lea eax, [edi+edx*1]
        goto loc_0016029A;  // 00160283 jmp 0x0016029A
    }
    c.eax = c.esi + 0x3u;  // 00160285 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00160288 push eax
    Push(c, c.esi);  // 00160289 push esi
    c.ecx = c.esp + 0x34u;  // 0016028A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00160293);  // 0016028E call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00160293 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 00160297 lea eax, [edi+ecx*1]
loc_0016029A:
    Push(c, c.eax);  // 0016029A push eax
    c.ecx = c.esp + 0x24u;  // 0016029B lea ecx, [esp+0x24]
    CallAt(c, 0x00015B50, 0x001602A4);  // 0016029F call 0x00015B50
loc_001602A4:
    c.ecx = R32(c.esp + 0x34u);  // 001602A4 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 001602A8 inc esi
    c.eax = 0u;  // 001602A9 xor eax, eax
    c.edi = c.edi + 0x4u;  // 001602AB add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001602AE lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 001602B3 setl al
    if (c.eax != 0) goto loc_00160190;  // 001602B8 jnz 0x00160190
loc_001602BE:
    c.ecx = R32(c.esp + 0x1B4u);  // 001602BE mov ecx, [esp+0x1B4]
    W32(c.esp + 0x10u, c.ecx);  // 001602C5 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 001602C9 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 001602D6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016032C;  // 001602DA jnp 0x0016032C
    c.eax = R32(0x922EE0u);  // 001602DC mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 001602E3 jz 0x001602EA
        c.esi = c.eax + 0x4u;  // 001602E5 lea esi, [eax+0x04]
        goto loc_001602EC;  // 001602E8 jmp 0x001602EC
    }
    c.esi = 0u;  // 001602EA xor esi, esi
loc_001602EC:
    Push(c, c.ecx);  // 001602EC push ecx
    c.ecx = c.esp + 0x14u;  // 001602ED lea ecx, [esp+0x14]
    CallAt(c, 0x0011DFF0, 0x001602F6);  // 001602F1 call 0x0011DFF0
    c.eax = R32(c.eax);  // 001602F6 mov eax, [eax]
    ua = c.eax;
    c.esi = R32(c.esi);  // 001602FA mov esi, [esi]
    W8(c.esp + 0xBCu, uint8_t(0x8u));  // 001602FC mov byte ptr [esp+0xBC], 0x08
    if (ua != 0) {  // 00160304 jz 0x0016030B
        c.eax = c.eax + 0x6u;  // 00160306 add eax, 0x06
        goto loc_0016030D;  // 00160309 jmp 0x0016030D
    }
    c.eax = 0u;  // 0016030B xor eax, eax
loc_0016030D:
    Push(c, c.eax);  // 0016030D push eax
    Push(c, c.ecx);  // 0016030E push ecx
    c.eax = c.esp;  // 0016030F mov eax, esp
    W32(c.eax, c.esi);  // 00160311 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00160318);  // 00160313 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00160318 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0016031B lea ecx, [esp+0x10]
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 0016031F mov byte ptr [esp+0xBC], 0x05
    CallAt(c, 0x0011D640, 0x0016032C);  // 00160327 call 0x0011D640
loc_0016032C:
    c.eax = R32(c.esp + 0xCCu);  // 0016032C mov eax, [esp+0xCC]
    ua = c.eax;
    W32(c.esp + 0x44u, 0x0u);  // 00160335 mov dword ptr [esp+0x44], 0x00
    if (ua != 0) {  // 0016033D jz 0x001604F4
        Push(c, 0x83AB88u);  // 00160343 push 0x83AB88
        c.ecx = c.esp + 0x1Cu;  // 00160348 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00160351);  // 0016034C call 0x0011EB50
        c.xmm[0] = X86Xmm{};  // 00160351 xorps xmm0, xmm0
        Push(c, 0x0u);  // 00160354 push 0x00
        c.eax = c.esp + 0x58u;  // 00160356 lea eax, [esp+0x58]
        Push(c, c.eax);  // 0016035A push eax
        c.ecx = c.esp + 0x20u;  // 0016035B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0016035F push ecx
        W8(c.esp + 0xC8u, uint8_t(0x9u));  // 00160360 mov byte ptr [esp+0xC8], 0x09
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00160368 movss [esp+0x60], xmm0
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0016036E movss [esp+0x64], xmm0
        W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00160374 movss [esp+0x68], xmm0
        CallAt(c, R32(0x9222F0u), 0x00160380);  // 0016037A call [0x009222F0]
        c.esi = c.eax;  // 00160380 mov esi, eax
        c.esp = c.esp + 0xCu;  // 00160382 add esp, 0x0C
        c.ecx = c.esp + 0x18u;  // 00160385 lea ecx, [esp+0x18]
        W32(c.esp + 0x44u, c.esi);  // 00160389 mov [esp+0x44], esi
        W8(c.esp + 0xBCu, uint8_t(0x5u));  // 0016038D mov byte ptr [esp+0xBC], 0x05
        CallAt(c, 0x0011D640, 0x0016039A);  // 00160395 call 0x0011D640
        Push(c, 0x824304u);  // 0016039A push 0x824304
        c.edx = c.esp + 0xCCu;  // 0016039F lea edx, [esp+0xCC]
        Push(c, c.edx);  // 001603A6 push edx
        c.eax = c.esp + 0x18u;  // 001603A7 lea eax, [esp+0x18]
        Push(c, c.eax);  // 001603AB push eax
        CallAt(c, 0x0011EEC0, 0x001603B1);  // 001603AC call 0x0011EEC0
        c.esp = c.esp + 0x8u;  // 001603B1 add esp, 0x08
        c.ecx = c.esp;  // 001603B4 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 001603B6 mov [esp+0x20], esp
        Push(c, c.eax);  // 001603BA push eax
        W8(c.esp + 0xC4u, uint8_t(0xAu));  // 001603BB mov byte ptr [esp+0xC4], 0x0A
        CallAt(c, 0x0011D5E0, 0x001603C8);  // 001603C3 call 0x0011D5E0
        Push(c, c.esi);  // 001603C8 push esi
        CallAt(c, R32(0x922C1Cu), 0x001603CF);  // 001603C9 call [0x00922C1C]
        c.esp = c.esp + 0x8u;  // 001603CF add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 001603D2 lea ecx, [esp+0x10]
        W8(c.esp + 0xBCu, uint8_t(0x5u));  // 001603D6 mov byte ptr [esp+0xBC], 0x05
        CallAt(c, 0x0011D640, 0x001603E3);  // 001603DE call 0x0011D640
        c.ecx = c.esp + 0xC8u;  // 001603E3 lea ecx, [esp+0xC8]
        Push(c, c.ecx);  // 001603EA push ecx
        Push(c, c.esi);  // 001603EB push esi
        CallAt(c, 0x0011DB20, 0x001603F1);  // 001603EC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001603F1 add esp, 0x04
        if (c.eax == 0) {  // 001603F6 jnz 0x001603FD
            c.eax = 0x922E94u;  // 001603F8 mov eax, 0x922E94
        }
        Push(c, 0xDFE2186Cu);  // 001603FD push 0xDFE2186C
        c.ecx = c.eax;  // 00160402 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00160409);  // 00160404 call 0x00458DA0
        c.ecx = c.eax;  // 00160409 mov ecx, eax
        CallAt(c, 0x0011D600, 0x00160410);  // 0016040B call 0x0011D600
        Push(c, c.esi);  // 00160410 push esi
        CallAt(c, 0x0011DB20, 0x00160416);  // 00160411 call 0x0011DB20
        c.edi = c.eax;  // 00160416 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00160418 add esp, 0x04
        if (c.edi == 0) {  // 0016041D jnz 0x00160424
            c.edi = 0x922E94u;  // 0016041F mov edi, 0x922E94
        }
        Push(c, 0x18B0887Bu);  // 00160424 push 0x18B0887B
        c.ecx = c.edi;  // 00160429 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00160430);  // 0016042B call 0x0011DB70
        if (c.eax == 0) {  // 00160432 jnz 0x0016044F
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00160434 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 0016043A mov byte ptr [esp+0x10], dl
            c.eax = R32(c.esp + 0x10u);  // 0016043E mov eax, [esp+0x10]
            Push(c, c.eax);  // 00160442 push eax
            Push(c, 0x18B0887Bu);  // 00160443 push 0x18B0887B
            c.ecx = c.edi;  // 00160448 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0016044F);  // 0016044A call 0x0011EA10
        }
        Push(c, 0xC34930Du);  // 0016044F push 0xC34930D
        Push(c, c.esi);  // 00160454 push esi
        W8(c.eax, uint8_t(0x0u));  // 00160455 mov byte ptr [eax], 0x00
        CallAt(c, R32(0x922188u), 0x0016045E);  // 00160458 call [0x00922188]
        c.esp = c.esp + 0x8u;  // 0016045E add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 00160461 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00160465 push ecx
        Push(c, c.esi);  // 00160466 push esi
        CallAt(c, 0x0011DB20, 0x0016046C);  // 00160467 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0016046C add esp, 0x04
        if (c.eax == 0) {  // 00160471 jnz 0x00160478
            c.eax = 0x922E94u;  // 00160473 mov eax, 0x922E94
        }
        Push(c, 0xC548BCB7u);  // 00160478 push 0xC548BCB7
        c.ecx = c.eax;  // 0016047D mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00160484);  // 0016047F call 0x0045CD50
        c.ecx = c.eax;  // 00160484 mov ecx, eax
        CallAt(c, 0x0045C270, 0x0016048B);  // 00160486 call 0x0045C270
        c.edx = c.esp + 0xCCu;  // 0016048B lea edx, [esp+0xCC]
        Push(c, c.edx);  // 00160492 push edx
        Push(c, c.esi);  // 00160493 push esi
        CallAt(c, 0x0011DB20, 0x00160499);  // 00160494 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00160499 add esp, 0x04
        if (c.eax == 0) {  // 0016049E jnz 0x001604A5
            c.eax = 0x922E94u;  // 001604A0 mov eax, 0x922E94
        }
        Push(c, 0x22CB4CDDu);  // 001604A5 push 0x22CB4CDD
        c.ecx = c.eax;  // 001604AA mov ecx, eax
        CallAt(c, 0x00458DA0, 0x001604B1);  // 001604AC call 0x00458DA0
        c.ecx = c.eax;  // 001604B1 mov ecx, eax
        CallAt(c, 0x0011D600, 0x001604B8);  // 001604B3 call 0x0011D600
        Push(c, c.esi);  // 001604B8 push esi
        CallAt(c, 0x0011DB20, 0x001604BE);  // 001604B9 call 0x0011DB20
        c.esi = c.eax;  // 001604BE mov esi, eax
        c.esp = c.esp + 0x4u;  // 001604C0 add esp, 0x04
        if (c.esi == 0) {  // 001604C5 jnz 0x001604CC
            c.esi = 0x922E94u;  // 001604C7 mov esi, 0x922E94
        }
        Push(c, 0xA8CE4655u);  // 001604CC push 0xA8CE4655
        c.ecx = c.esi;  // 001604D1 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001604D8);  // 001604D3 call 0x0011DB70
        if (c.eax == 0) {  // 001604DA jnz 0x001604EE
            c.eax = R32(0x922EC0u);  // 001604DC mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001604E1 push eax
            Push(c, 0xA8CE4655u);  // 001604E2 push 0xA8CE4655
            c.ecx = c.esi;  // 001604E7 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x001604EE);  // 001604E9 call 0x0011EA10
        }
        c.ecx = R32(c.esp + 0x28u);  // 001604EE mov ecx, [esp+0x28]
        W32(c.eax, c.ecx);  // 001604F2 mov [eax], ecx
    }
    c.edx = R32(c.esp + 0x28u);  // 001604F4 mov edx, [esp+0x28]
    c.eax = 0u;  // 001604F8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 001604FC setnle al
    if (c.eax == 0) goto loc_001605C7;  // 00160501 jz 0x001605C7
    c.ebp = 0u;  // 00160507 xor ebp, ebp
    c.esi = 0x1u;  // 00160509 mov esi, 0x01
    // 0016050E mov edi, edi (filler)
loc_00160510:
    c.ecx = R32(c.esp + 0x28u);  // 00160510 mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 00160514 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00160519 jnb 0x00160524
        c.edx = R32(c.esp + 0x20u);  // 0016051B mov edx, [esp+0x20]
        c.ebx = c.edx + c.ebp * 1;  // 0016051F lea ebx, [edx+ebp*1]
        goto loc_00160539;  // 00160522 jmp 0x00160539
    }
    c.eax = c.esi + 0x3u;  // 00160524 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00160527 push eax
    Push(c, c.esi);  // 00160528 push esi
    c.ecx = c.esp + 0x28u;  // 00160529 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00160532);  // 0016052D call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 00160532 mov ecx, [esp+0x20]
    c.ebx = c.ecx + c.ebp * 1;  // 00160536 lea ebx, [ecx+ebp*1]
loc_00160539:
    c.eax = c.ebx;  // 00160539 mov eax, ebx
    c.eax = R32(c.eax);  // 0016053B mov eax, [eax]
    Push(c, c.eax);  // 0016053D push eax
    CallAt(c, 0x0011DB20, 0x00160543);  // 0016053E call 0x0011DB20
    c.edi = c.eax;  // 00160543 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00160545 add esp, 0x04
    if (c.edi == 0) {  // 0016054A jnz 0x00160551
        c.edi = 0x922E94u;  // 0016054C mov edi, 0x922E94
    }
    Push(c, 0xD553F35Au);  // 00160551 push 0xD553F35A
    c.ecx = c.edi;  // 00160556 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016055D);  // 00160558 call 0x0011DB70
    if (c.eax == 0) {  // 0016055F jnz 0x00160573
        c.eax = R32(0x922EC0u);  // 00160561 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00160566 push eax
        Push(c, 0xD553F35Au);  // 00160567 push 0xD553F35A
        c.ecx = c.edi;  // 0016056C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00160573);  // 0016056E call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x28u);  // 00160573 mov ecx, [esp+0x28]
    W32(c.eax, 0x0u);  // 00160577 mov dword ptr [eax], 0x00
    c.eax = c.esi - 0x1u;  // 0016057D lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00160582 jnb 0x00160588
        c.eax = c.ebx;  // 00160584 mov eax, ebx
        goto loc_0016059C;  // 00160586 jmp 0x0016059C
    }
    c.edx = c.esi + 0x3u;  // 00160588 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0016058B push edx
    Push(c, c.esi);  // 0016058C push esi
    c.ecx = c.esp + 0x28u;  // 0016058D lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00160596);  // 00160591 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00160596 mov eax, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 0016059A add eax, ebp
loc_0016059C:
    c.eax = R32(c.eax);  // 0016059C mov eax, [eax]
    Push(c, 0xC34930Du);  // 0016059E push 0xC34930D
    Push(c, c.eax);  // 001605A3 push eax
    CallAt(c, R32(0x922188u), 0x001605AA);  // 001605A4 call [0x00922188]
    c.edx = R32(c.esp + 0x30u);  // 001605AA mov edx, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 001605AE add esp, 0x08
    c.esi = c.esi + 1u;  // 001605B1 inc esi
    c.eax = 0u;  // 001605B2 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 001605B4 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 001605B7 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 001605BC setl al
    if (c.eax != 0) goto loc_00160510;  // 001605C1 jnz 0x00160510
loc_001605C7:
    c.edx = c.esp + 0xC8u;  // 001605C7 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 001605CE push edx
    c.eax = c.esp + 0x20u;  // 001605CF lea eax, [esp+0x20]
    Push(c, c.eax);  // 001605D3 push eax
    CallAt(c, 0x0011D8B0, 0x001605D9);  // 001605D4 call 0x0011D8B0
    c.esi = R32(0x922EE0u);  // 001605D9 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 001605DF add esp, 0x08
    c.edi = c.eax;  // 001605E2 mov edi, eax
    Push(c, c.edi);  // 001605E4 push edi
    c.ecx = c.esp + 0x14u;  // 001605E5 lea ecx, [esp+0x14]
    c.esi = c.esi + 0x4B4u;  // 001605E9 add esi, 0x4B4
    Push(c, c.ecx);  // 001605EF push ecx
    c.ecx = c.esi;  // 001605F0 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x001605F7);  // 001605F2 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 001605F7 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 001605FA mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00160600 jnz 0x00160624
        c.edx = R32(c.edi);  // 00160602 mov edx, [edi]
        c.eax = R32(0x922EC0u);  // 00160604 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x38u;  // 00160609 lea ecx, [esp+0x38]
        W32(c.esp + 0x38u, c.edx);  // 0016060D mov [esp+0x38], edx
        Push(c, c.ecx);  // 00160611 push ecx
        c.edx = c.esp + 0x50u;  // 00160612 lea edx, [esp+0x50]
        Push(c, c.edx);  // 00160616 push edx
        c.ecx = c.esi;  // 00160617 mov ecx, esi
        W32(c.esp + 0x44u, c.eax);  // 00160619 mov [esp+0x44], eax
        CallAt(c, 0x004608A0, 0x00160622);  // 0016061D call 0x004608A0
        c.eax = R32(c.eax);  // 00160622 mov eax, [eax]
    }
    W32(c.eax + 0xCu, 0x0u);  // 00160624 mov dword ptr [eax+0x0C], 0x00
    c.eax = c.esp + 0xC8u;  // 0016062B lea eax, [esp+0xC8]
    Push(c, c.eax);  // 00160632 push eax
    c.ecx = c.esp + 0x20u;  // 00160633 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00160637 push ecx
    CallAt(c, 0x0011D8B0, 0x0016063D);  // 00160638 call 0x0011D8B0
    c.esi = R32(0x922EE0u);  // 0016063D mov esi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00160643 add esp, 0x08
    c.edi = c.eax;  // 00160646 mov edi, eax
    Push(c, c.edi);  // 00160648 push edi
    c.edx = c.esp + 0x14u;  // 00160649 lea edx, [esp+0x14]
    c.esi = c.esi + 0x35Cu;  // 0016064D add esi, 0x35C
    Push(c, c.edx);  // 00160653 push edx
    c.ecx = c.esi;  // 00160654 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0016065B);  // 00160656 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0016065B mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x10u);  // 0016065E mov ecx, [esp+0x10]
    if (c.ecx == c.eax) {  // 00160664 jnz 0x00160689
        c.eax = R32(c.edi);  // 00160666 mov eax, [edi]
        c.ecx = R32(0x922EC0u);  // 00160668 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x38u;  // 0016066E lea edx, [esp+0x38]
        W32(c.esp + 0x38u, c.eax);  // 00160672 mov [esp+0x38], eax
        Push(c, c.edx);  // 00160676 push edx
        c.eax = c.esp + 0x50u;  // 00160677 lea eax, [esp+0x50]
        W32(c.esp + 0x40u, c.ecx);  // 0016067B mov [esp+0x40], ecx
        Push(c, c.eax);  // 0016067F push eax
        c.ecx = c.esi;  // 00160680 mov ecx, esi
        CallAt(c, 0x004608A0, 0x00160687);  // 00160682 call 0x004608A0
        c.ecx = R32(c.eax);  // 00160687 mov ecx, [eax]
    }
    c.ebx = R32(c.esp + 0x1BCu);  // 00160689 mov ebx, [esp+0x1BC]
    W32(c.ecx + 0xCu, c.ebx);  // 00160690 mov [ecx+0x0C], ebx
loc_00160693:
    c.ebp = R32(c.esp + 0x20u);  // 00160693 mov ebp, [esp+0x20]
    goto loc_001606A0;  // 00160697 jmp 0x001606A0
loc_001606A0:
    c.ecx = c.esp + 0xC8u;  // 001606A0 lea ecx, [esp+0xC8]
    Push(c, c.ecx);  // 001606A7 push ecx
    c.edx = c.esp + 0x90u;  // 001606A8 lea edx, [esp+0x90]
    Push(c, c.edx);  // 001606AF push edx
    CallAt(c, 0x0011D8B0, 0x001606B5);  // 001606B0 call 0x0011D8B0
    c.esi = R32(0x922EE0u);  // 001606B5 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 001606BB add esp, 0x08
    c.edi = c.eax;  // 001606BE mov edi, eax
    Push(c, c.edi);  // 001606C0 push edi
    c.eax = c.esp + 0x1Cu;  // 001606C1 lea eax, [esp+0x1C]
    c.esi = c.esi + 0x4B4u;  // 001606C5 add esi, 0x4B4
    Push(c, c.eax);  // 001606CB push eax
    c.ecx = c.esi;  // 001606CC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x001606D3);  // 001606CE call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 001606D3 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x18u);  // 001606D6 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 001606DC jnz 0x00160708
        c.ecx = R32(c.edi);  // 001606DE mov ecx, [edi]
        c.edx = R32(0x922EC0u);  // 001606E0 mov edx, [0x00922EC0]
        W32(c.esp + 0x70u, c.ecx);  // 001606E6 mov [esp+0x70], ecx
        c.eax = c.esp + 0x70u;  // 001606EA lea eax, [esp+0x70]
        Push(c, c.eax);  // 001606EE push eax
        c.ecx = c.esp + 0x98u;  // 001606EF lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 001606F6 push ecx
        c.ecx = c.esi;  // 001606F7 mov ecx, esi
        W32(c.esp + 0x7Cu, c.edx);  // 001606F9 mov [esp+0x7C], edx
        CallAt(c, 0x004608A0, 0x00160702);  // 001606FD call 0x004608A0
        c.eax = R32(c.eax);  // 00160702 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 00160704 mov [esp+0x18], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00160708 mov eax, [eax+0x0C]
    c.edx = 0u;  // 0016070B xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebx)) ? 1u : 0u);  // 0016070F setl dl
    c.eax = c.edx;  // 00160712 mov eax, edx
    if (c.eax == 0) goto loc_00160907;  // 00160716 jz 0x00160907
    c.ebx = R32(0x922EBCu);  // 0016071C mov ebx, [0x00922EBC]
    if (c.ebx != R32(0x922EC0u)) goto loc_001607AF;  // 00160728 jnz 0x001607AF
    // 0016072E mov edi, edi (filler)
loc_00160730:
    c.esi = R32(c.esp + 0x28u);  // 00160730 mov esi, [esp+0x28]
    Push(c, c.esi);  // 00160734 push esi
    CallAt(c, R32(0x92222Cu), 0x0016073B);  // 00160735 call [0x0092222C]
    c.edi = c.eax;  // 0016073B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0016073D add esp, 0x04
    if (c.edi >= c.esi) {  // 00160742 jb 0x00160759
        c.eax = c.edi + 0x4u;  // 00160744 lea eax, [edi+0x04]
        Push(c, c.eax);  // 00160747 push eax
        c.ecx = c.edi + 0x1u;  // 00160748 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0016074B push ecx
        c.ecx = c.esp + 0x28u;  // 0016074C lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x00160755);  // 00160750 call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 00160755 mov ebp, [esp+0x20]
    }
    c.edx = R32(c.ebp + c.edi * 4);  // 00160759 mov edx, [ebp+edi*4]
    Push(c, c.edx);  // 0016075D push edx
    CallAt(c, 0x0011DB20, 0x00160763);  // 0016075E call 0x0011DB20
    c.esi = c.eax;  // 00160763 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00160765 add esp, 0x04
    if (c.esi == 0) {  // 0016076A jnz 0x00160771
        c.esi = 0x922E94u;  // 0016076C mov esi, 0x922E94
    }
    Push(c, 0xD553F35Au);  // 00160771 push 0xD553F35A
    c.ecx = c.esi;  // 00160776 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016077D);  // 00160778 call 0x0011DB70
    if (c.eax == 0) {  // 0016077F jnz 0x00160793
        c.eax = R32(0x922EC0u);  // 00160781 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00160786 push eax
        Push(c, 0xD553F35Au);  // 00160787 push 0xD553F35A
        c.ecx = c.esi;  // 0016078C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00160793);  // 0016078E call 0x0011EA10
    }
    ua = R32(c.eax); ub = 0x0u;
    Push(c, 0x3D4CCCCDu);  // 00160796 push 0x3D4CCCCD
    if (ua == ub) c.ebx = c.edi;  // 0016079B cmovz ebx, edi
    CallAt(c, 0x0011E4F0, 0x001607A3);  // 0016079E call 0x0011E4F0
    c.eax = R32(0x922EC0u);  // 001607A3 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 001607A8 add esp, 0x04
    if (c.ebx == c.eax) goto loc_00160730;  // 001607AD jz 0x00160730
loc_001607AF:
    if (c.ebx >= R32(c.esp + 0x28u)) {  // 001607B3 jb 0x001607CA
        c.eax = c.ebx + 0x4u;  // 001607B5 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 001607B8 push eax
        c.ecx = c.ebx + 0x1u;  // 001607B9 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 001607BC push ecx
        c.ecx = c.esp + 0x28u;  // 001607BD lea ecx, [esp+0x28]
        CallAt(c, 0x00015A90, 0x001607C6);  // 001607C1 call 0x00015A90
        c.ebp = R32(c.esp + 0x20u);  // 001607C6 mov ebp, [esp+0x20]
    }
    c.edx = c.esp + 0x1B8u;  // 001607CA lea edx, [esp+0x1B8]
    Push(c, c.edx);  // 001607D1 push edx
    c.eax = c.esp + 0x1B4u;  // 001607D2 lea eax, [esp+0x1B4]
    Push(c, c.eax);  // 001607D9 push eax
    c.edx = c.esp + 0xD8u;  // 001607DA lea edx, [esp+0xD8]
    Push(c, c.edx);  // 001607E1 push edx
    c.eax = c.esp + 0x50u;  // 001607E2 lea eax, [esp+0x50]
    Push(c, c.eax);  // 001607E6 push eax
    c.ecx = c.ebp + c.ebx * 4;  // 001607E7 lea ecx, [ebp+ebx*4]
    Push(c, c.ecx);  // 001607EB push ecx
    c.ecx = R32(c.ecx);  // 001607EC mov ecx, [ecx]
    c.eax = c.esp;  // 001607EE mov eax, esp
    W32(c.esp + 0x98u, c.esp);  // 001607F0 mov [esp+0x98], esp
    Push(c, 0x15C510u);  // 001607F7 push 0x15C510
    Push(c, 0x0u);  // 001607FC push 0x00
    Push(c, 0x0u);  // 001607FE push 0x00
    Push(c, 0x0u);  // 00160800 push 0x00
    Push(c, 0x0u);  // 00160802 push 0x00
    W32(c.eax, c.ecx);  // 00160804 mov [eax], ecx
    CallAt(c, 0x0017B370, 0x0016080B);  // 00160806 call 0x0017B370
    c.edx = c.esp + 0xF0u;  // 0016080B lea edx, [esp+0xF0]
    Push(c, c.edx);  // 00160812 push edx
    c.eax = c.esp + 0xACu;  // 00160813 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0016081A push eax
    CallAt(c, 0x0011D8B0, 0x00160820);  // 0016081B call 0x0011D8B0
    c.esi = R32(0x922EE0u);  // 00160820 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x30u;  // 00160826 add esp, 0x30
    c.edi = c.eax;  // 00160829 mov edi, eax
    Push(c, c.edi);  // 0016082B push edi
    c.ecx = c.esp + 0x4Cu;  // 0016082C lea ecx, [esp+0x4C]
    c.esi = c.esi + 0x35Cu;  // 00160830 add esi, 0x35C
    Push(c, c.ecx);  // 00160836 push ecx
    c.ecx = c.esi;  // 00160837 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0016083E);  // 00160839 call 0x0045E6D0
    c.eax = R32(c.esp + 0x48u);  // 0016083E mov eax, [esp+0x48]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00160845 jnz 0x00160873
        c.edx = R32(c.edi);  // 00160847 mov edx, [edi]
        c.eax = R32(0x922EC0u);  // 00160849 mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x78u;  // 0016084E lea ecx, [esp+0x78]
        W32(c.esp + 0x78u, c.edx);  // 00160852 mov [esp+0x78], edx
        Push(c, c.ecx);  // 00160856 push ecx
        c.edx = c.esp + 0xA8u;  // 00160857 lea edx, [esp+0xA8]
        Push(c, c.edx);  // 0016085E push edx
        c.ecx = c.esi;  // 0016085F mov ecx, esi
        W32(c.esp + 0x84u, c.eax);  // 00160861 mov [esp+0x84], eax
        CallAt(c, 0x004608A0, 0x0016086D);  // 00160868 call 0x004608A0
        c.eax = R32(c.eax);  // 0016086D mov eax, [eax]
        W32(c.esp + 0x48u, c.eax);  // 0016086F mov [esp+0x48], eax
    }
    c.ecx = R32(c.esp + 0x1BCu);  // 00160873 mov ecx, [esp+0x1BC]
    if (R32(c.eax + 0xCu) != c.ecx) {  // 0016087D jz 0x001608EE
        c.edx = c.esp + 0xC8u;  // 0016087F lea edx, [esp+0xC8]
        Push(c, c.edx);  // 00160886 push edx
        c.eax = c.esp + 0x8Cu;  // 00160887 lea eax, [esp+0x8C]
        Push(c, c.eax);  // 0016088E push eax
        CallAt(c, 0x0011D8B0, 0x00160894);  // 0016088F call 0x0011D8B0
        c.esi = R32(0x922EE0u);  // 00160894 mov esi, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016089A add esp, 0x08
        c.edi = c.eax;  // 0016089D mov edi, eax
        Push(c, c.edi);  // 0016089F push edi
        c.ecx = c.esp + 0x44u;  // 001608A0 lea ecx, [esp+0x44]
        c.esi = c.esi + 0x35Cu;  // 001608A4 add esi, 0x35C
        Push(c, c.ecx);  // 001608AA push ecx
        c.ecx = c.esi;  // 001608AB mov ecx, esi
        CallAt(c, 0x0045E6D0, 0x001608B2);  // 001608AD call 0x0045E6D0
        c.eax = R32(c.esp + 0x40u);  // 001608B2 mov eax, [esp+0x40]
        if (c.eax == R32(c.esi + 0x8u)) {  // 001608B9 jnz 0x001608E4
            c.edx = R32(c.edi);  // 001608BB mov edx, [edi]
            c.eax = R32(0x922EC0u);  // 001608BD mov eax, [0x00922EC0]
            c.ecx = c.esp + 0x60u;  // 001608C2 lea ecx, [esp+0x60]
            W32(c.esp + 0x60u, c.edx);  // 001608C6 mov [esp+0x60], edx
            Push(c, c.ecx);  // 001608CA push ecx
            c.edx = c.esp + 0xA0u;  // 001608CB lea edx, [esp+0xA0]
            Push(c, c.edx);  // 001608D2 push edx
            c.ecx = c.esi;  // 001608D3 mov ecx, esi
            W32(c.esp + 0x6Cu, c.eax);  // 001608D5 mov [esp+0x6C], eax
            CallAt(c, 0x004608A0, 0x001608DE);  // 001608D9 call 0x004608A0
            c.eax = R32(c.eax);  // 001608DE mov eax, [eax]
            W32(c.esp + 0x40u, c.eax);  // 001608E0 mov [esp+0x40], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 001608E4 mov eax, [eax+0x0C]
        W32(c.esp + 0x1BCu, c.eax);  // 001608E7 mov [esp+0x1BC], eax
    }
    Push(c, 0x3F000000u);  // 001608EE push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x001608F8);  // 001608F3 call 0x0011E4F0
    c.ebx = R32(c.esp + 0x1C0u);  // 001608F8 mov ebx, [esp+0x1C0]
    c.esp = c.esp + 0x4u;  // 001608FF add esp, 0x04
    goto loc_001606A0;  // 00160902 jmp 0x001606A0
loc_00160907:
    Push(c, 0x3F800000u);  // 00160907 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00160911);  // 0016090C call 0x0011E4F0
    c.ecx = c.esp + 0xCCu;  // 00160911 lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 00160918 push ecx
    c.edx = c.esp + 0x98u;  // 00160919 lea edx, [esp+0x98]
    Push(c, c.edx);  // 00160920 push edx
    CallAt(c, 0x0011D8B0, 0x00160926);  // 00160921 call 0x0011D8B0
    c.esi = R32(0x922EE0u);  // 00160926 mov esi, [0x00922EE0]
    c.esp = c.esp + 0xCu;  // 0016092C add esp, 0x0C
    c.edi = c.eax;  // 0016092F mov edi, eax
    Push(c, c.edi);  // 00160931 push edi
    c.eax = c.esp + 0x20u;  // 00160932 lea eax, [esp+0x20]
    c.esi = c.esi + 0x35Cu;  // 00160936 add esi, 0x35C
    Push(c, c.eax);  // 0016093C push eax
    c.ecx = c.esi;  // 0016093D mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00160944);  // 0016093F call 0x0045E6D0
    c.eax = R32(c.esp + 0x1Cu);  // 00160944 mov eax, [esp+0x1C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0016094B jnz 0x00160977
        c.ecx = R32(c.edi);  // 0016094D mov ecx, [edi]
        c.edx = R32(0x922EC0u);  // 0016094F mov edx, [0x00922EC0]
        W32(c.esp + 0x68u, c.ecx);  // 00160955 mov [esp+0x68], ecx
        c.eax = c.esp + 0x68u;  // 00160959 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0016095D push eax
        c.ecx = c.esp + 0xB0u;  // 0016095E lea ecx, [esp+0xB0]
        Push(c, c.ecx);  // 00160965 push ecx
        c.ecx = c.esi;  // 00160966 mov ecx, esi
        W32(c.esp + 0x74u, c.edx);  // 00160968 mov [esp+0x74], edx
        CallAt(c, 0x004608A0, 0x00160971);  // 0016096C call 0x004608A0
        c.eax = R32(c.eax);  // 00160971 mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 00160973 mov [esp+0x1C], eax
    }
    if (R32(c.eax + 0xCu) == c.ebx) goto loc_00160693;  // 0016097A jz 0x00160693
    c.edx = c.esp + 0xC8u;  // 00160980 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 00160987 push edx
    c.eax = c.esp + 0x3Cu;  // 00160988 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0016098C push eax
    CallAt(c, 0x0011D8B0, 0x00160992);  // 0016098D call 0x0011D8B0
    c.esi = R32(0x922EE0u);  // 00160992 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00160998 add esp, 0x08
    c.edi = c.eax;  // 0016099B mov edi, eax
    Push(c, c.edi);  // 0016099D push edi
    c.ecx = c.esp + 0x14u;  // 0016099E lea ecx, [esp+0x14]
    c.esi = c.esi + 0x35Cu;  // 001609A2 add esi, 0x35C
    Push(c, c.ecx);  // 001609A8 push ecx
    c.ecx = c.esi;  // 001609A9 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x001609B0);  // 001609AB call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 001609B0 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 001609B7 jnz 0x001609DF
        c.edx = R32(c.edi);  // 001609B9 mov edx, [edi]
        c.eax = R32(0x922EC0u);  // 001609BB mov eax, [0x00922EC0]
        c.ecx = c.esp + 0x4Cu;  // 001609C0 lea ecx, [esp+0x4C]
        W32(c.esp + 0x4Cu, c.edx);  // 001609C4 mov [esp+0x4C], edx
        Push(c, c.ecx);  // 001609C8 push ecx
        c.edx = c.esp + 0x58u;  // 001609C9 lea edx, [esp+0x58]
        Push(c, c.edx);  // 001609CD push edx
        c.ecx = c.esi;  // 001609CE mov ecx, esi
        W32(c.esp + 0x58u, c.eax);  // 001609D0 mov [esp+0x58], eax
        CallAt(c, 0x004608A0, 0x001609D9);  // 001609D4 call 0x004608A0
        c.eax = R32(c.eax);  // 001609D9 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 001609DB mov [esp+0x10], eax
    }
    c.ebx = R32(c.eax + 0xCu);  // 001609DF mov ebx, [eax+0x0C]
    W32(c.esp + 0x1BCu, c.ebx);  // 001609E2 mov [esp+0x1BC], ebx
    goto loc_00160693;  // 001609E9 jmp 0x00160693
}

// BroScr_AnimReachCore (00168910): (the actors, the animation's name, a tag, a node, the entity) actors walked to the start places of their animation: the reference place taken, a script_origin made there, each one's goal set to its start place (Anim_GetStartOrigin, GScr_SetActorGoalPos), the thread of its arrival started, and all of them waited for, then their goal radius put back
void BroScr_AnimReachCore(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00168910 push 0xFFFFFFFF
    Push(c, 0x36E60Eu);  // 00168912 push 0x36E60E
    c.eax = R32(c.fs_base);  // 00168917 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016891D push eax
    W32(c.fs_base, c.esp);  // 0016891E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00168925 sub esp, 0x38
    Push(c, c.ebx);  // 00168928 push ebx
    Push(c, c.ebp);  // 00168929 push ebp
    Push(c, c.esi);  // 0016892A push esi
    Push(c, c.edi);  // 0016892B push edi
    c.eax = R32(c.esp + 0x6Cu);  // 0016892C mov eax, [esp+0x6C]
    c.ebx = 0u;  // 00168930 xor ebx, ebx
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x50u, 0x1u);  // 00168934 mov dword ptr [esp+0x50], 0x01
    if (ua == ub) goto loc_00168A6D;  // 0016893C jz 0x00168A6D
    c.esi = R32(c.esp + 0x7Cu);  // 00168942 mov esi, [esp+0x7C]
    Push(c, c.esi);  // 00168946 push esi
    CallAt(c, R32(0x922214u), 0x0016894D);  // 00168947 call [0x00922214]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016894D movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 00168955 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0016895A movss [esp+0x38], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00168960 movss [esp+0x34], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00168966 movss [esp+0x30], xmm0
    if (ua != 0) {  // 0016896C jz 0x001689EB
        c.eax = c.esp + 0x6Cu;  // 0016896E lea eax, [esp+0x6C]
        Push(c, c.eax);  // 00168972 push eax
        c.ecx = c.esp + 0x34u;  // 00168973 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 00168977 push ecx
        Push(c, c.esi);  // 00168978 push esi
        CallAt(c, R32(0x92261Cu), 0x0016897F);  // 00168979 call [0x0092261C]
        c.edx = R32(c.esp + 0x3Cu);  // 0016897F mov edx, [esp+0x3C]
        c.eax = R32(c.esp + 0x40u);  // 00168983 mov eax, [esp+0x40]
        c.ecx = R32(c.esp + 0x44u);  // 00168987 mov ecx, [esp+0x44]
        LoadSS(c, 0, R32(0x922EB8u));  // 0016898B movss xmm0, dword ptr [0x00922EB8]
        W32(c.esp + 0x7Cu, c.edx);  // 00168993 mov [esp+0x7C], edx
        c.edx = c.esp + 0x78u;  // 00168997 lea edx, [esp+0x78]
        W32(c.esp + 0x80u, c.eax);  // 0016899B mov [esp+0x80], eax
        Push(c, c.edx);  // 001689A2 push edx
        c.eax = c.esp + 0x40u;  // 001689A3 lea eax, [esp+0x40]
        Push(c, c.eax);  // 001689A7 push eax
        Push(c, c.esi);  // 001689A8 push esi
        W32(c.esp + 0x90u, c.ecx);  // 001689A9 mov [esp+0x90], ecx
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001689B0 movss [esp+0x48], xmm0
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001689B6 movss [esp+0x4C], xmm0
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001689BC movss [esp+0x50], xmm0
        CallAt(c, R32(0x922620u), 0x001689C8);  // 001689C2 call [0x00922620]
        c.ecx = R32(c.esp + 0x48u);  // 001689C8 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x4Cu);  // 001689CC mov edx, [esp+0x4C]
        c.eax = R32(c.esp + 0x50u);  // 001689D0 mov eax, [esp+0x50]
        W32(c.esp + 0x98u, c.ecx);  // 001689D4 mov [esp+0x98], ecx
        W32(c.esp + 0x9Cu, c.edx);  // 001689DB mov [esp+0x9C], edx
        W32(c.esp + 0xA0u, c.eax);  // 001689E2 mov [esp+0xA0], eax
        goto loc_00168A6A;  // 001689E9 jmp 0x00168A6A
    }
    c.esi = R32(c.esp + 0x58u);  // 001689EB mov esi, [esp+0x58]
    c.ecx = c.esp + 0x6Cu;  // 001689EF lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 001689F3 push ecx
    c.edx = c.esp + 0x34u;  // 001689F4 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001689F8 push edx
    Push(c, c.esi);  // 001689F9 push esi
    CallAt(c, R32(0x92261Cu), 0x00168A00);  // 001689FA call [0x0092261C]
    c.eax = R32(c.esp + 0x3Cu);  // 00168A00 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00168A04 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00168A08 mov edx, [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 00168A0C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x7Cu, c.eax);  // 00168A14 mov [esp+0x7C], eax
    c.eax = c.esp + 0x78u;  // 00168A18 lea eax, [esp+0x78]
    W32(c.esp + 0x80u, c.ecx);  // 00168A1C mov [esp+0x80], ecx
    Push(c, c.eax);  // 00168A23 push eax
    c.ecx = c.esp + 0x40u;  // 00168A24 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00168A28 push ecx
    Push(c, c.esi);  // 00168A29 push esi
    W32(c.esp + 0x90u, c.edx);  // 00168A2A mov [esp+0x90], edx
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00168A31 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00168A37 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00168A3D movss [esp+0x50], xmm0
    CallAt(c, R32(0x922620u), 0x00168A49);  // 00168A43 call [0x00922620]
    c.edx = R32(c.esp + 0x48u);  // 00168A49 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 00168A4D mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 00168A51 mov ecx, [esp+0x50]
    W32(c.esp + 0x98u, c.edx);  // 00168A55 mov [esp+0x98], edx
    W32(c.esp + 0x9Cu, c.eax);  // 00168A5C mov [esp+0x9C], eax
    W32(c.esp + 0xA0u, c.ecx);  // 00168A63 mov [esp+0xA0], ecx
loc_00168A6A:
    c.esp = c.esp + 0x18u;  // 00168A6A add esp, 0x18
loc_00168A6D:
    Push(c, 0x83AB88u);  // 00168A6D push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00168A72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00168A7B);  // 00168A76 call 0x0011EB50
    c.edx = R32(0x922EE0u);  // 00168A7B mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 00168A81 mov eax, [edx+0x7F8]
    Push(c, c.eax);  // 00168A87 push eax
    c.ecx = c.esp + 0x28u;  // 00168A88 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00168A8C push ecx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 00168A8D mov byte ptr [esp+0x58], 0x02
    CallAt(c, R32(0x922B20u), 0x00168A98);  // 00168A92 call [0x00922B20]
    c.edx = R32(c.eax);  // 00168A98 mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00168A9A mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00168A9E mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00168AA1 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00168AA5 mov edx, [eax+0x08]
    Push(c, c.ebx);  // 00168AA8 push ebx
    c.eax = c.esp + 0x3Cu;  // 00168AA9 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00168AAD push eax
    c.ecx = c.esp + 0x20u;  // 00168AAE lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00168AB2 push ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00168AB3 mov [esp+0x4C], edx
    CallAt(c, R32(0x9222F0u), 0x00168ABD);  // 00168AB7 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00168ABD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00168AC0 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00168AC4 mov [esp+0x14], eax
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00168AC8 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00168AD2);  // 00168ACD call 0x0011D640
    c.edx = R32(c.esp + 0x64u);  // 00168AD2 mov edx, [esp+0x64]
    LoadSS(c, 0, R32(0x922EB8u));  // 00168AD6 movss xmm0, dword ptr [0x00922EB8]
    c.eax = 0u;  // 00168ADE xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00168AE2 setnle al
    W32(c.esp + 0x10u, c.ebx);  // 00168AE5 mov [esp+0x10], ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00168AE9 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00168AEF movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00168AF5 movss [esp+0x44], xmm0
    if (c.eax == c.ebx) goto loc_00168CB9;  // 00168AFD jz 0x00168CB9
    c.esi = 0x1u;  // 00168B03 mov esi, 0x01
    goto loc_00168B10;  // 00168B08 jmp 0x00168B10
loc_00168B10:
    c.ecx = R32(c.esp + 0x64u);  // 00168B10 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 00168B14 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00168B19 jnb 0x00168B24
        c.edx = R32(c.esp + 0x5Cu);  // 00168B1B mov edx, [esp+0x5C]
        c.ebp = c.ebx + c.edx * 1;  // 00168B1F lea ebp, [ebx+edx*1]
        goto loc_00168B39;  // 00168B22 jmp 0x00168B39
    }
    c.eax = c.esi + 0x3u;  // 00168B24 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00168B27 push eax
    Push(c, c.esi);  // 00168B28 push esi
    c.ecx = c.esp + 0x64u;  // 00168B29 lea ecx, [esp+0x64]
    CallAt(c, 0x00015A90, 0x00168B32);  // 00168B2D call 0x00015A90
    c.ecx = R32(c.esp + 0x5Cu);  // 00168B32 mov ecx, [esp+0x5C]
    c.ebp = c.ebx + c.ecx * 1;  // 00168B36 lea ebp, [ebx+ecx*1]
loc_00168B39:
    c.edx = c.esp + 0x1Cu;  // 00168B39 lea edx, [esp+0x1C]
    c.ecx = c.ebp;  // 00168B3D mov ecx, ebp
    Push(c, c.edx);  // 00168B3F push edx
    CallAt(c, 0x0011A170, 0x00168B45);  // 00168B40 call 0x0011A170
    Push(c, c.eax);  // 00168B45 push eax
    c.eax = c.esp + 0x24u;  // 00168B46 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00168B4A push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 00168B4B mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011D8B0, 0x00168B55);  // 00168B50 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00168B55 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00168B5B add esp, 0x08
    Push(c, c.eax);  // 00168B5E push eax
    c.ecx = c.ecx + 0x19Cu;  // 00168B5F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00168B6A);  // 00168B65 call 0x004641E0
    c.ecx = c.esp + 0x68u;  // 00168B6A lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00168B6E push ecx
    c.edi = c.eax;  // 00168B6F mov edi, eax
    c.edx = c.esp + 0x1Cu;  // 00168B71 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00168B75 push edx
    c.ecx = c.edi;  // 00168B76 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00168B7D);  // 00168B78 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00168B7D mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x18u);  // 00168B80 mov eax, [esp+0x18]
    if (c.eax == c.ecx) {  // 00168B86 jnz 0x00168BAF
        c.eax = R32(c.esp + 0x68u);  // 00168B88 mov eax, [esp+0x68]
        c.ecx = c.esp + 0x24u;  // 00168B8C lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00168B90 push ecx
        c.edx = c.esp + 0x34u;  // 00168B91 lea edx, [esp+0x34]
        Push(c, c.edx);  // 00168B95 push edx
        c.ecx = c.edi;  // 00168B96 mov ecx, edi
        W32(c.esp + 0x2Cu, c.eax);  // 00168B98 mov [esp+0x2C], eax
        W32(c.esp + 0x30u, 0x0u);  // 00168B9C mov dword ptr [esp+0x30], 0x00
        CallAt(c, 0x004608A0, 0x00168BA9);  // 00168BA4 call 0x004608A0
        c.eax = R32(c.eax);  // 00168BA9 mov eax, [eax]
        W32(c.esp + 0x18u, c.eax);  // 00168BAB mov [esp+0x18], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00168BAF mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00168BB2 push eax
    c.eax = c.esp + 0x84u;  // 00168BB3 lea eax, [esp+0x84]
    Push(c, c.eax);  // 00168BBA push eax
    c.ecx = c.esp + 0x78u;  // 00168BBB lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00168BBF push ecx
    c.edx = c.esp + 0x48u;  // 00168BC0 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00168BC4 push edx
    CallAt(c, R32(0x9223FCu), 0x00168BCB);  // 00168BC5 call [0x009223FC]
    c.esp = c.esp + 0x10u;  // 00168BCB add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00168BCE lea ecx, [esp+0x1C]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00168BD2 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011D640, 0x00168BDC);  // 00168BD7 call 0x0011D640
    c.eax = R32(c.esp + 0x64u);  // 00168BDC mov eax, [esp+0x64]
    c.edi = c.esi - 0x1u;  // 00168BE0 lea edi, [esi-0x01]
    if (c.edi >= c.eax) {  // 00168BE5 jb 0x00168BFC
        c.eax = c.esi + 0x3u;  // 00168BE7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00168BEA push eax
        Push(c, c.esi);  // 00168BEB push esi
        c.ecx = c.esp + 0x64u;  // 00168BEC lea ecx, [esp+0x64]
        CallAt(c, 0x00015A90, 0x00168BF5);  // 00168BF0 call 0x00015A90
        c.ecx = R32(c.esp + 0x5Cu);  // 00168BF5 mov ecx, [esp+0x5C]
        c.ebp = c.ebx + c.ecx * 1;  // 00168BF9 lea ebp, [ebx+ecx*1]
    }
    c.eax = R32(c.ebp);  // 00168BFC mov eax, [ebp]
    c.edx = c.esp + 0x3Cu;  // 00168BFF lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00168C03 push edx
    Push(c, c.eax);  // 00168C04 push eax
    CallAt(c, R32(0x922684u), 0x00168C0B);  // 00168C05 call [0x00922684]
    c.ecx = R32(c.esp + 0x18u);  // 00168C0B mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x6Cu);  // 00168C0F mov eax, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 00168C13 add esp, 0x08
    c.ecx = c.ecx + 1u;  // 00168C16 inc ecx
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x10u, c.ecx);  // 00168C19 mov [esp+0x10], ecx
    if (ua >= ub) {  // 00168C1D jb 0x00168C34
        c.eax = c.esi + 0x3u;  // 00168C1F lea eax, [esi+0x03]
        Push(c, c.eax);  // 00168C22 push eax
        Push(c, c.esi);  // 00168C23 push esi
        c.ecx = c.esp + 0x64u;  // 00168C24 lea ecx, [esp+0x64]
        CallAt(c, 0x00015A90, 0x00168C2D);  // 00168C28 call 0x00015A90
        c.ecx = R32(c.esp + 0x5Cu);  // 00168C2D mov ecx, [esp+0x5C]
        c.ebp = c.ebx + c.ecx * 1;  // 00168C31 lea ebp, [ebx+ecx*1]
    }
    c.edi = R32(c.ebp);  // 00168C34 mov edi, [ebp]
    Push(c, 0x10u);  // 00168C37 push 0x10
    CallAt(c, R32(0x922928u), 0x00168C3F);  // 00168C39 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00168C3F add esp, 0x04
    if (c.eax != 0) {  // 00168C44 jz 0x00168C5F
        c.edx = R32(c.esp + 0x14u);  // 00168C46 mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A28u);  // 00168C4A mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x12F2E0u);  // 00168C50 mov dword ptr [eax+0x04], 0x12F2E0
        W32(c.eax + 0x8u, c.edi);  // 00168C57 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 00168C5A mov [eax+0x0C], edx
        goto loc_00168C61;  // 00168C5D jmp 0x00168C61
    }
    c.eax = 0u;  // 00168C5F xor eax, eax
loc_00168C61:
    Push(c, 0x0u);  // 00168C61 push 0x00
    Push(c, c.eax);  // 00168C63 push eax
    Push(c, c.edi);  // 00168C64 push edi
    Push(c, 0x0u);  // 00168C65 push 0x00
    Push(c, 0x0u);  // 00168C67 push 0x00
    Push(c, 0x0u);  // 00168C69 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00168C71);  // 00168C6B call [0x0092216C]
    c.edx = R32(c.esp + 0x7Cu);  // 00168C71 mov edx, [esp+0x7C]
    c.esp = c.esp + 0x18u;  // 00168C75 add esp, 0x18
    c.esi = c.esi + 1u;  // 00168C78 inc esi
    c.ecx = 0u;  // 00168C79 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00168C7B lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00168C7E add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00168C83 setl cl
    c.eax = c.ecx;  // 00168C86 mov eax, ecx
    if (c.eax != 0) goto loc_00168B10;  // 00168C8A jnz 0x00168B10
    c.esi = R32(c.esp + 0x10u);  // 00168C90 mov esi, [esp+0x10]
    if (c.esi == 0) goto loc_00168CB9;  // 00168C96 jz 0x00168CB9
    c.edi = 0x2253E8EEu;  // 00168C98 mov edi, 0x2253E8EE
    // 00168C9D lea ecx, [ecx] (filler)
loc_00168CA0:
    c.edx = R32(c.esp + 0x14u);  // 00168CA0 mov edx, [esp+0x14]
    Push(c, c.edi);  // 00168CA4 push edi
    Push(c, c.ecx);  // 00168CA5 push ecx
    c.eax = c.esp;  // 00168CA6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00168CA8 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00168CAC mov [eax], edx
    CallAt(c, 0x0011E570, 0x00168CB3);  // 00168CAE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00168CB3 add esp, 0x08
    c.esi = c.esi - 1u;  // 00168CB6 dec esi
    if (c.esi != 0) goto loc_00168CA0;  // 00168CB7 jnz 0x00168CA0
loc_00168CB9:
    c.edx = R32(c.esp + 0x64u);  // 00168CB9 mov edx, [esp+0x64]
    c.eax = 0u;  // 00168CBD xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00168CC1 setnle al
    if (c.eax == 0) goto loc_00168D9E;  // 00168CC6 jz 0x00168D9E
    c.ebx = 0u;  // 00168CCC xor ebx, ebx
    c.esi = 0x1u;  // 00168CCE mov esi, 0x01
loc_00168CD3:
    c.ecx = R32(c.esp + 0x64u);  // 00168CD3 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 00168CD7 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00168CDC jnb 0x00168CE7
        c.eax = R32(c.esp + 0x5Cu);  // 00168CDE mov eax, [esp+0x5C]
        c.ebp = c.ebx + c.eax * 1;  // 00168CE2 lea ebp, [ebx+eax*1]
        goto loc_00168CFC;  // 00168CE5 jmp 0x00168CFC
    }
    c.ecx = c.esi + 0x3u;  // 00168CE7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00168CEA push ecx
    Push(c, c.esi);  // 00168CEB push esi
    c.ecx = c.esp + 0x64u;  // 00168CEC lea ecx, [esp+0x64]
    CallAt(c, 0x00015A90, 0x00168CF5);  // 00168CF0 call 0x00015A90
    c.edx = R32(c.esp + 0x5Cu);  // 00168CF5 mov edx, [esp+0x5C]
    c.ebp = c.ebx + c.edx * 1;  // 00168CF9 lea ebp, [ebx+edx*1]
loc_00168CFC:
    c.eax = c.ebp;  // 00168CFC mov eax, ebp
    c.eax = R32(c.eax);  // 00168CFE mov eax, [eax]
    Push(c, c.eax);  // 00168D00 push eax
    CallAt(c, 0x0011DB20, 0x00168D06);  // 00168D01 call 0x0011DB20
    c.edi = c.eax;  // 00168D06 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00168D08 add esp, 0x04
    if (c.edi == 0) {  // 00168D0D jnz 0x00168D14
        c.edi = 0x922E94u;  // 00168D0F mov edi, 0x922E94
    }
    Push(c, 0x25BF26C6u);  // 00168D14 push 0x25BF26C6
    c.ecx = c.edi;  // 00168D19 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00168D20);  // 00168D1B call 0x0011DB70
    if (c.eax == 0) {  // 00168D22 jnz 0x00168D43
        LoadSS(c, 0, R32(0x922EACu));  // 00168D24 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00168D2C movss [esp+0x1C], xmm0
        c.eax = R32(c.esp + 0x1Cu);  // 00168D32 mov eax, [esp+0x1C]
        Push(c, c.eax);  // 00168D36 push eax
        Push(c, 0x25BF26C6u);  // 00168D37 push 0x25BF26C6
        c.ecx = c.edi;  // 00168D3C mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00168D43);  // 00168D3E call 0x0011EA10
    }
    LoadSS(c, 0, R32(c.eax));  // 00168D43 movss xmm0, dword ptr [eax]
    c.ecx = R32(c.esp + 0x64u);  // 00168D47 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 00168D4B lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00168D50 movss [esp+0x18], xmm0
    if (ua < ub) {  // 00168D56 jnb 0x00168D5C
        c.eax = c.ebp;  // 00168D58 mov eax, ebp
        goto loc_00168D71;  // 00168D5A jmp 0x00168D71
    }
    c.ecx = c.esi + 0x3u;  // 00168D5C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00168D5F push ecx
    Push(c, c.esi);  // 00168D60 push esi
    c.ecx = c.esp + 0x64u;  // 00168D61 lea ecx, [esp+0x64]
    CallAt(c, 0x00015A90, 0x00168D6A);  // 00168D65 call 0x00015A90
    c.edx = R32(c.esp + 0x5Cu);  // 00168D6A mov edx, [esp+0x5C]
    c.eax = c.ebx + c.edx * 1;  // 00168D6E lea eax, [ebx+edx*1]
loc_00168D71:
    c.ecx = R32(c.esp + 0x18u);  // 00168D71 mov ecx, [esp+0x18]
    c.edx = R32(c.eax);  // 00168D75 mov edx, [eax]
    Push(c, c.ecx);  // 00168D77 push ecx
    Push(c, c.edx);  // 00168D78 push edx
    CallAt(c, R32(0x922DF4u), 0x00168D7F);  // 00168D79 call [0x00922DF4]
    c.edx = R32(c.esp + 0x6Cu);  // 00168D7F mov edx, [esp+0x6C]
    c.esp = c.esp + 0x8u;  // 00168D83 add esp, 0x08
    c.esi = c.esi + 1u;  // 00168D86 inc esi
    c.ecx = 0u;  // 00168D87 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00168D89 lea eax, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 00168D8C add ebx, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00168D91 setl cl
    c.eax = c.ecx;  // 00168D94 mov eax, ecx
    if (c.eax != 0) goto loc_00168CD3;  // 00168D98 jnz 0x00168CD3
loc_00168D9E:
    c.edx = R32(c.esp + 0x14u);  // 00168D9E mov edx, [esp+0x14]
    Push(c, c.edx);  // 00168DA2 push edx
    CallAt(c, R32(0x922540u), 0x00168DA9);  // 00168DA3 call [0x00922540]
    c.eax = R32(c.esp + 0x60u);  // 00168DA9 mov eax, [esp+0x60]
    c.esp = c.esp + 0x4u;  // 00168DAD add esp, 0x04
    ua = c.eax;
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00168DB2 mov byte ptr [esp+0x50], 0x00
    if (ua != 0) {  // 00168DB7 jz 0x00168DC2
        Push(c, c.eax);  // 00168DB9 push eax
        CallAt(c, 0x002F5E10, 0x00168DBF);  // 00168DBA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00168DBF add esp, 0x04
    }
    c.ecx = c.esp + 0x6Cu;  // 00168DC2 lea ecx, [esp+0x6C]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00168DC6 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00168DD3);  // 00168DCE call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 00168DD3 mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00168DD7 pop edi
    c.esi = Pop(c);  // 00168DD8 pop esi
    c.ebp = Pop(c);  // 00168DD9 pop ebp
    W32(c.fs_base, c.ecx);  // 00168DDA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00168DE1 pop ebx
    c.esp = c.esp + 0x44u;  // 00168DE2 add esp, 0x44
    return Ret(c);  // 00168DE5 ret
}

// BroScr_AnimTeleportToStart (00168DF0): (the actors, the animation's name, a tag, a node, the entity) the actors of an animation put at its start: the reference place taken from the tag, the node or the entity, and each one moved to its start place (Anim_GetStartOrigin), by teleport for one with physics (GScr_ActorTryTeleport)
void BroScr_AnimTeleportToStart(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00168DF0 push 0xFFFFFFFF
    Push(c, 0x36E638u);  // 00168DF2 push 0x36E638
    c.eax = R32(c.fs_base);  // 00168DF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00168DFD push eax
    W32(c.fs_base, c.esp);  // 00168DFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00168E05 sub esp, 0x48
    Push(c, c.ebx);  // 00168E08 push ebx
    Push(c, c.ebp);  // 00168E09 push ebp
    Push(c, c.esi);  // 00168E0A push esi
    Push(c, c.edi);  // 00168E0B push edi
    LoadSS(c, 0, R32(0x922EB8u));  // 00168E0C movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x7Cu);  // 00168E14 mov eax, [esp+0x7C]
    ua = c.eax;
    W32(c.esp + 0x60u, 0x1u);  // 00168E1A mov dword ptr [esp+0x60], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00168E22 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00168E28 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00168E2E movss [esp+0x48], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00168E34 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00168E3A movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00168E40 movss [esp+0x3C], xmm0
    if (ua != 0) {  // 00168E46 jz 0x00168F6D
        c.esi = R32(c.esp + 0x84u);  // 00168E4C mov esi, [esp+0x84]
        Push(c, c.esi);  // 00168E53 push esi
        CallAt(c, R32(0x922214u), 0x00168E5A);  // 00168E54 call [0x00922214]
        LoadSS(c, 0, R32(0x922EB8u));  // 00168E5A movss xmm0, dword ptr [0x00922EB8]
        c.esp = c.esp + 0x4u;  // 00168E62 add esp, 0x04
        ua = c.eax;
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00168E67 movss [esp+0x30], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00168E6D movss [esp+0x2C], xmm0
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00168E73 movss [esp+0x28], xmm0
        if (ua != 0) {  // 00168E79 jz 0x00168EF2
            c.eax = c.esp + 0x7Cu;  // 00168E7B lea eax, [esp+0x7C]
            Push(c, c.eax);  // 00168E7F push eax
            c.ecx = c.esp + 0x2Cu;  // 00168E80 lea ecx, [esp+0x2C]
            Push(c, c.ecx);  // 00168E84 push ecx
            Push(c, c.esi);  // 00168E85 push esi
            CallAt(c, R32(0x92261Cu), 0x00168E8C);  // 00168E86 call [0x0092261C]
            c.edx = R32(c.esp + 0x34u);  // 00168E8C mov edx, [esp+0x34]
            c.eax = R32(c.esp + 0x38u);  // 00168E90 mov eax, [esp+0x38]
            c.ecx = R32(c.esp + 0x3Cu);  // 00168E94 mov ecx, [esp+0x3C]
            LoadSS(c, 0, R32(0x922EB8u));  // 00168E98 movss xmm0, dword ptr [0x00922EB8]
            W32(c.esp + 0x4Cu, c.edx);  // 00168EA0 mov [esp+0x4C], edx
            c.edx = c.esp + 0x88u;  // 00168EA4 lea edx, [esp+0x88]
            W32(c.esp + 0x50u, c.eax);  // 00168EAB mov [esp+0x50], eax
            Push(c, c.edx);  // 00168EAF push edx
            c.eax = c.esp + 0x38u;  // 00168EB0 lea eax, [esp+0x38]
            Push(c, c.eax);  // 00168EB4 push eax
            Push(c, c.esi);  // 00168EB5 push esi
            W32(c.esp + 0x60u, c.ecx);  // 00168EB6 mov [esp+0x60], ecx
            W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00168EBA movss [esp+0x40], xmm0
            W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00168EC0 movss [esp+0x44], xmm0
            W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00168EC6 movss [esp+0x48], xmm0
            CallAt(c, R32(0x922620u), 0x00168ED2);  // 00168ECC call [0x00922620]
            c.ecx = R32(c.esp + 0x40u);  // 00168ED2 mov ecx, [esp+0x40]
            c.edx = R32(c.esp + 0x44u);  // 00168ED6 mov edx, [esp+0x44]
            c.eax = R32(c.esp + 0x48u);  // 00168EDA mov eax, [esp+0x48]
            c.esp = c.esp + 0x18u;  // 00168EDE add esp, 0x18
            W32(c.esp + 0x34u, c.ecx);  // 00168EE1 mov [esp+0x34], ecx
            W32(c.esp + 0x38u, c.edx);  // 00168EE5 mov [esp+0x38], edx
            W32(c.esp + 0x3Cu, c.eax);  // 00168EE9 mov [esp+0x3C], eax
            goto loc_00168FF2;  // 00168EED jmp 0x00168FF2
        }
        c.esi = R32(c.esp + 0x68u);  // 00168EF2 mov esi, [esp+0x68]
        c.ecx = c.esp + 0x7Cu;  // 00168EF6 lea ecx, [esp+0x7C]
        Push(c, c.ecx);  // 00168EFA push ecx
        c.edx = c.esp + 0x2Cu;  // 00168EFB lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00168EFF push edx
        Push(c, c.esi);  // 00168F00 push esi
        CallAt(c, R32(0x92261Cu), 0x00168F07);  // 00168F01 call [0x0092261C]
        c.eax = R32(c.esp + 0x34u);  // 00168F07 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 00168F0B mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00168F0F mov edx, [esp+0x3C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00168F13 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esp + 0x4Cu, c.eax);  // 00168F1B mov [esp+0x4C], eax
        c.eax = c.esp + 0x88u;  // 00168F1F lea eax, [esp+0x88]
        W32(c.esp + 0x50u, c.ecx);  // 00168F26 mov [esp+0x50], ecx
        Push(c, c.eax);  // 00168F2A push eax
        c.ecx = c.esp + 0x38u;  // 00168F2B lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00168F2F push ecx
        Push(c, c.esi);  // 00168F30 push esi
        W32(c.esp + 0x60u, c.edx);  // 00168F31 mov [esp+0x60], edx
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00168F35 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00168F3B movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00168F41 movss [esp+0x48], xmm0
        CallAt(c, R32(0x922620u), 0x00168F4D);  // 00168F47 call [0x00922620]
        c.edx = R32(c.esp + 0x40u);  // 00168F4D mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 00168F51 mov eax, [esp+0x44]
        c.ecx = R32(c.esp + 0x48u);  // 00168F55 mov ecx, [esp+0x48]
        c.esp = c.esp + 0x18u;  // 00168F59 add esp, 0x18
        W32(c.esp + 0x34u, c.edx);  // 00168F5C mov [esp+0x34], edx
        W32(c.esp + 0x38u, c.eax);  // 00168F60 mov [esp+0x38], eax
        W32(c.esp + 0x3Cu, c.ecx);  // 00168F64 mov [esp+0x3C], ecx
        goto loc_00168FF2;  // 00168F68 jmp 0x00168FF2
    }
    c.esi = R32(c.esp + 0x80u);  // 00168F6D mov esi, [esp+0x80]
    if (c.esi == 0) goto loc_00168FAB;  // 00168F76 jz 0x00168FAB
    if (c.esi == 0xFFFFFFFFu) goto loc_00168FAB;  // 00168F7B jz 0x00168FAB
    c.edx = c.esp + 0x28u;  // 00168F7D lea edx, [esp+0x28]
    Push(c, c.esi);  // 00168F81 push esi
    Push(c, c.edx);  // 00168F82 push edx
    CallAt(c, R32(0x922AB8u), 0x00168F89);  // 00168F83 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 00168F89 mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00168F8B mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00168F8F mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00168F92 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00168F96 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00168F99 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 00168F9D push esi
    Push(c, c.ecx);  // 00168F9E push ecx
    W32(c.esp + 0x58u, c.eax);  // 00168F9F mov [esp+0x58], eax
    CallAt(c, R32(0x922AC0u), 0x00168FA9);  // 00168FA3 call [0x00922AC0]
    goto loc_00168FDB;  // 00168FA9 jmp 0x00168FDB
loc_00168FAB:
    c.esi = R32(c.esp + 0x68u);  // 00168FAB mov esi, [esp+0x68]
    c.eax = c.esp + 0x28u;  // 00168FAF lea eax, [esp+0x28]
    Push(c, c.esi);  // 00168FB3 push esi
    Push(c, c.eax);  // 00168FB4 push eax
    CallAt(c, R32(0x922B20u), 0x00168FBB);  // 00168FB5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00168FBB mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 00168FBD mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 00168FC1 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00168FC4 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 00168FC8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x30u;  // 00168FCB lea ecx, [esp+0x30]
    Push(c, c.esi);  // 00168FCF push esi
    Push(c, c.ecx);  // 00168FD0 push ecx
    W32(c.esp + 0x58u, c.eax);  // 00168FD1 mov [esp+0x58], eax
    CallAt(c, R32(0x922BA0u), 0x00168FDB);  // 00168FD5 call [0x00922BA0]
loc_00168FDB:
    c.edx = R32(c.eax);  // 00168FDB mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00168FDD mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00168FE1 mov ecx, [eax+0x04]
    W32(c.esp + 0x48u, c.ecx);  // 00168FE4 mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00168FE8 mov edx, [eax+0x08]
    c.esp = c.esp + 0x10u;  // 00168FEB add esp, 0x10
    W32(c.esp + 0x3Cu, c.edx);  // 00168FEE mov [esp+0x3C], edx
loc_00168FF2:
    Push(c, 0x83AB88u);  // 00168FF2 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00168FF7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00169000);  // 00168FFB call 0x0011EB50
    c.eax = R32(0x922EE0u);  // 00169000 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x7F8u);  // 00169005 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 0016900B push ecx
    c.edx = c.esp + 0x20u;  // 0016900C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00169010 push edx
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00169011 mov byte ptr [esp+0x68], 0x02
    CallAt(c, R32(0x922B20u), 0x0016901C);  // 00169016 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016901C mov ecx, [eax]
    W32(c.esp + 0x30u, c.ecx);  // 0016901E mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x4u);  // 00169022 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 00169025 mov [esp+0x34], edx
    c.eax = R32(c.eax + 0x8u);  // 00169029 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0016902C push 0x00
    c.ecx = c.esp + 0x34u;  // 0016902E lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00169032 push ecx
    c.edx = c.esp + 0x20u;  // 00169033 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00169037 push edx
    W32(c.esp + 0x44u, c.eax);  // 00169038 mov [esp+0x44], eax
    CallAt(c, R32(0x9222F0u), 0x00169042);  // 0016903C call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00169042 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00169045 lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00169049 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x00169053);  // 0016904E call 0x0011D640
    c.edx = R32(c.esp + 0x74u);  // 00169053 mov edx, [esp+0x74]
    LoadSS(c, 0, R32(0x922EB8u));  // 00169057 movss xmm0, dword ptr [0x00922EB8]
    c.eax = 0u;  // 0016905F xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00169063 setnle al
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00169066 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0016906C movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00169072 movss [esp+0x54], xmm0
    if (c.eax == 0) goto loc_0016920C;  // 0016907A jz 0x0016920C
    c.ebx = 0u;  // 00169080 xor ebx, ebx
    c.esi = 0x1u;  // 00169082 mov esi, 0x01
loc_00169087:
    c.ecx = R32(c.esp + 0x74u);  // 00169087 mov ecx, [esp+0x74]
    c.eax = c.esi - 0x1u;  // 0016908B lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00169090 jnb 0x0016909B
        c.eax = R32(c.esp + 0x6Cu);  // 00169092 mov eax, [esp+0x6C]
        c.edi = c.ebx + c.eax * 1;  // 00169096 lea edi, [ebx+eax*1]
        goto loc_001690B0;  // 00169099 jmp 0x001690B0
    }
    c.ecx = c.esi + 0x3u;  // 0016909B lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0016909E push ecx
    Push(c, c.esi);  // 0016909F push esi
    c.ecx = c.esp + 0x74u;  // 001690A0 lea ecx, [esp+0x74]
    CallAt(c, 0x00015A90, 0x001690A9);  // 001690A4 call 0x00015A90
    c.edx = R32(c.esp + 0x6Cu);  // 001690A9 mov edx, [esp+0x6C]
    c.edi = c.ebx + c.edx * 1;  // 001690AD lea edi, [ebx+edx*1]
loc_001690B0:
    c.eax = c.esp + 0x14u;  // 001690B0 lea eax, [esp+0x14]
    c.ecx = c.edi;  // 001690B4 mov ecx, edi
    Push(c, c.eax);  // 001690B6 push eax
    CallAt(c, 0x0011A170, 0x001690BC);  // 001690B7 call 0x0011A170
    Push(c, c.eax);  // 001690BC push eax
    c.ecx = c.esp + 0x1Cu;  // 001690BD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001690C1 push ecx
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 001690C2 mov byte ptr [esp+0x68], 0x03
    CallAt(c, 0x0011D8B0, 0x001690CC);  // 001690C7 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 001690CC mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 001690D2 add esp, 0x08
    Push(c, c.eax);  // 001690D5 push eax
    c.ecx = c.ecx + 0x19Cu;  // 001690D6 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x001690E1);  // 001690DC call 0x004641E0
    c.ebp = c.eax;  // 001690E1 mov ebp, eax
    c.edx = c.esp + 0x78u;  // 001690E3 lea edx, [esp+0x78]
    Push(c, c.edx);  // 001690E7 push edx
    c.eax = c.esp + 0x14u;  // 001690E8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001690EC push eax
    c.ecx = c.ebp;  // 001690ED mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x001690F4);  // 001690EF call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 001690F4 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x10u);  // 001690F7 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 001690FD jnz 0x00169126
        c.ecx = R32(c.esp + 0x78u);  // 001690FF mov ecx, [esp+0x78]
        c.edx = c.esp + 0x1Cu;  // 00169103 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00169107 push edx
        c.eax = c.esp + 0x2Cu;  // 00169108 lea eax, [esp+0x2C]
        W32(c.esp + 0x20u, c.ecx);  // 0016910C mov [esp+0x20], ecx
        Push(c, c.eax);  // 00169110 push eax
        c.ecx = c.ebp;  // 00169111 mov ecx, ebp
        W32(c.esp + 0x28u, 0x0u);  // 00169113 mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x00169120);  // 0016911B call 0x004608A0
        c.eax = R32(c.eax);  // 00169120 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00169122 mov [esp+0x10], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00169126 mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00169129 push eax
    c.ecx = c.esp + 0x38u;  // 0016912A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0016912E push ecx
    c.edx = c.esp + 0x48u;  // 0016912F lea edx, [esp+0x48]
    Push(c, c.edx);  // 00169133 push edx
    c.eax = c.esp + 0x58u;  // 00169134 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00169138 push eax
    CallAt(c, R32(0x9223FCu), 0x0016913F);  // 00169139 call [0x009223FC]
    c.esp = c.esp + 0x10u;  // 0016913F add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00169142 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 00169146 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x0011D640, 0x00169150);  // 0016914B call 0x0011D640
    c.eax = R32(c.esp + 0x74u);  // 00169150 mov eax, [esp+0x74]
    c.ebp = c.esi - 0x1u;  // 00169154 lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 00169159 jb 0x00169170
        c.ecx = c.esi + 0x3u;  // 0016915B lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0016915E push ecx
        Push(c, c.esi);  // 0016915F push esi
        c.ecx = c.esp + 0x74u;  // 00169160 lea ecx, [esp+0x74]
        CallAt(c, 0x00015A90, 0x00169169);  // 00169164 call 0x00015A90
        c.edx = R32(c.esp + 0x6Cu);  // 00169169 mov edx, [esp+0x6C]
        c.edi = c.ebx + c.edx * 1;  // 0016916D lea edi, [ebx+edx*1]
    }
    c.eax = R32(c.edi);  // 00169170 mov eax, [edi]
    Push(c, c.eax);  // 00169172 push eax
    CallAt(c, R32(0x922220u), 0x00169179);  // 00169173 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 00169179 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x74u);  // 0016917E mov eax, [esp+0x74]
    if (ua != 0) {  // 00169182 jz 0x001691B1
        if (c.ebp >= c.eax) {  // 00169186 jb 0x0016919D
            c.eax = c.esi + 0x3u;  // 00169188 lea eax, [esi+0x03]
            Push(c, c.eax);  // 0016918B push eax
            Push(c, c.esi);  // 0016918C push esi
            c.ecx = c.esp + 0x74u;  // 0016918D lea ecx, [esp+0x74]
            CallAt(c, 0x00015A90, 0x00169196);  // 00169191 call 0x00015A90
            c.ecx = R32(c.esp + 0x6Cu);  // 00169196 mov ecx, [esp+0x6C]
            c.edi = c.ebx + c.ecx * 1;  // 0016919A lea edi, [ebx+ecx*1]
        }
        c.edi = R32(c.edi);  // 0016919D mov edi, [edi]
        Push(c, 0x0u);  // 0016919F push 0x00
        Push(c, 0x0u);  // 001691A1 push 0x00
        c.edx = c.esp + 0x54u;  // 001691A3 lea edx, [esp+0x54]
        Push(c, c.edx);  // 001691A7 push edx
        Push(c, c.edi);  // 001691A8 push edi
        CallAt(c, R32(0x9226F8u), 0x001691AF);  // 001691A9 call [0x009226F8]
        goto loc_001691EC;  // 001691AF jmp 0x001691EC
    }
    if (c.ebp >= c.eax) {  // 001691B3 jb 0x001691CA
        c.eax = c.esi + 0x3u;  // 001691B5 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001691B8 push eax
        Push(c, c.esi);  // 001691B9 push esi
        c.ecx = c.esp + 0x74u;  // 001691BA lea ecx, [esp+0x74]
        CallAt(c, 0x00015A90, 0x001691C3);  // 001691BE call 0x00015A90
        c.ecx = R32(c.esp + 0x6Cu);  // 001691C3 mov ecx, [esp+0x6C]
        c.edi = c.ebx + c.ecx * 1;  // 001691C7 lea edi, [ebx+ecx*1]
    }
    c.eax = R32(c.esp + 0x4Cu);  // 001691CA mov eax, [esp+0x4C]
    c.ecx = R32(c.esp + 0x50u);  // 001691CE mov ecx, [esp+0x50]
    c.esp = c.esp - 0xCu;  // 001691D2 sub esp, 0x0C
    c.edx = c.esp;  // 001691D5 mov edx, esp
    W32(c.edx, c.eax);  // 001691D7 mov [edx], eax
    c.eax = R32(c.esp + 0x60u);  // 001691D9 mov eax, [esp+0x60]
    W32(c.edx + 0x4u, c.ecx);  // 001691DD mov [edx+0x04], ecx
    c.ecx = R32(c.edi);  // 001691E0 mov ecx, [edi]
    Push(c, c.ecx);  // 001691E2 push ecx
    W32(c.edx + 0x8u, c.eax);  // 001691E3 mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x001691EC);  // 001691E6 call [0x00922B24]
loc_001691EC:
    c.edi = R32(c.esp + 0x84u);  // 001691EC mov edi, [esp+0x84]
    c.esp = c.esp + 0x10u;  // 001691F3 add esp, 0x10
    c.esi = c.esi + 1u;  // 001691F6 inc esi
    c.eax = 0u;  // 001691F7 xor eax, eax
    c.ebx = c.ebx + 0x4u;  // 001691F9 add ebx, 0x04
    c.edx = c.esi - 0x1u;  // 001691FC lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 00169201 setl al
    if (c.eax != 0) goto loc_00169087;  // 00169206 jnz 0x00169087
loc_0016920C:
    c.eax = R32(c.esp + 0x6Cu);  // 0016920C mov eax, [esp+0x6C]
    ua = c.eax;
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 00169212 mov byte ptr [esp+0x60], 0x00
    if (ua != 0) {  // 00169217 jz 0x00169222
        Push(c, c.eax);  // 00169219 push eax
        CallAt(c, 0x002F5E10, 0x0016921F);  // 0016921A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0016921F add esp, 0x04
    }
    c.ecx = c.esp + 0x7Cu;  // 00169222 lea ecx, [esp+0x7C]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 00169226 mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00169233);  // 0016922E call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 00169233 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 00169237 pop edi
    c.esi = Pop(c);  // 00169238 pop esi
    c.ebp = Pop(c);  // 00169239 pop ebp
    W32(c.fs_base, c.ecx);  // 0016923A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00169241 pop ebx
    c.esp = c.esp + 0x54u;  // 00169242 add esp, 0x54
    return Ret(c);  // 00169245 ret
}

// BroScr_AnimNotetrackCommands (001757F0): (an actor, the animation's name, a notify) an animation's notes obeyed: each note that comes until the end held against the level's table of commands for the actor's animname (attach and detach gun, swap from, attach and detach model, sound, dialogue, create and delete model, anim_gunhand, lookat) and the ones that match carried out
void BroScr_AnimNotetrackCommands(X86Context& c) {
    c.eax = R32(c.fs_base);  // 001757F0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 001757F6 push 0xFFFFFFFF
    Push(c, 0x36F008u);  // 001757F8 push 0x36F008
    Push(c, c.eax);  // 001757FD push eax
    W32(c.fs_base, c.esp);  // 001757FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 00175805 sub esp, 0x9C
    Push(c, c.ebx);  // 0017580B push ebx
    Push(c, c.ebp);  // 0017580C push ebp
    c.ebp = R32(c.esp + 0xB8u);  // 0017580D mov ebp, [esp+0xB8]
    Push(c, c.esi);  // 00175814 push esi
    Push(c, c.edi);  // 00175815 push edi
    Push(c, 0x3621F548u);  // 00175816 push 0x3621F548
    Push(c, c.ebp);  // 0017581B push ebp
    CallAt(c, R32(0x9221A4u), 0x00175822);  // 0017581C call [0x009221A4]
    Push(c, c.ebp);  // 00175822 push ebp
    CallAt(c, 0x0011DB20, 0x00175828);  // 00175823 call 0x0011DB20
    c.esi = c.eax;  // 00175828 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0017582A add esp, 0x0C
    if (c.esi == 0) {  // 0017582F jnz 0x00175836
        c.esi = 0x922E94u;  // 00175831 mov esi, 0x922E94
    }
    Push(c, 0xD850F89Eu);  // 00175836 push 0xD850F89E
    c.ecx = c.esi;  // 0017583B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00175842);  // 0017583D call 0x0011DB70
    if (c.eax == 0) {  // 00175844 jnz 0x00175853
        Push(c, c.eax);  // 00175846 push eax
        Push(c, 0xD850F89Eu);  // 00175847 push 0xD850F89E
        c.ecx = c.esi;  // 0017584C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00175853);  // 0017584E call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00175853 mov eax, [eax]
    Push(c, c.eax);  // 00175855 push eax
    CallAt(c, R32(0x9221A0u), 0x0017585C);  // 00175856 call [0x009221A0]
    Push(c, c.ebp);  // 0017585C push ebp
    CallAt(c, 0x0011DB20, 0x00175862);  // 0017585D call 0x0011DB20
    c.esi = c.eax;  // 00175862 mov esi, eax
    c.esp = c.esp + 0x8u;  // 00175864 add esp, 0x08
    if (c.esi == 0) {  // 00175869 jnz 0x00175870
        c.esi = 0x922E94u;  // 0017586B mov esi, 0x922E94
    }
    Push(c, 0xD850F89Eu);  // 00175870 push 0xD850F89E
    c.ecx = c.esi;  // 00175875 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0017587C);  // 00175877 call 0x0011DB70
    c.edi = c.eax;  // 0017587C mov edi, eax
    if (c.edi == 0) {  // 00175880 jnz 0x00175891
        Push(c, c.eax);  // 00175882 push eax
        Push(c, 0xD850F89Eu);  // 00175883 push 0xD850F89E
        c.ecx = c.esi;  // 00175888 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0017588F);  // 0017588A call 0x0011EA10
        c.edi = c.eax;  // 0017588F mov edi, eax
    }
    CallAt(c, R32(0x92219Cu), 0x00175897);  // 00175891 call [0x0092219C]
    c.esi = R32(c.esp + 0xC8u);  // 00175897 mov esi, [esp+0xC8]
    Push(c, c.esi);  // 0017589E push esi
    W32(c.edi, c.eax);  // 0017589F mov [edi], eax
    CallAt(c, R32(0x922214u), 0x001758A7);  // 001758A1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001758A7 add esp, 0x04
    if (c.eax != 0) {  // 001758AC jz 0x001758B4
        W32(c.esp + 0x24u, c.esi);  // 001758AE mov [esp+0x24], esi
        goto loc_001758BF;  // 001758B2 jmp 0x001758BF
    }
    c.eax = R32(c.esp + 0xBCu);  // 001758B4 mov eax, [esp+0xBC]
    W32(c.esp + 0x24u, c.eax);  // 001758BB mov [esp+0x24], eax
loc_001758BF:
    Push(c, 0x0u);  // 001758BF push 0x00
    c.ecx = c.esp + 0x20u;  // 001758C1 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D5D0, 0x001758CA);  // 001758C5 call 0x0011D5D0
    W32(c.esp + 0xB4u, 0x0u);  // 001758CA mov dword ptr [esp+0xB4], 0x00
    goto loc_001758E0;  // 001758D5 jmp 0x001758E0
loc_001758E0:
    c.edx = R32(c.esp + 0xC4u);  // 001758E0 mov edx, [esp+0xC4]
    c.ecx = c.esp + 0x1Cu;  // 001758E7 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001758EB push ecx
    Push(c, c.edx);  // 001758EC push edx
    Push(c, c.ecx);  // 001758ED push ecx
    c.eax = c.esp;  // 001758EE mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001758F0 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 001758F4 mov [eax], ebp
    CallAt(c, 0x004B14F0, 0x001758FB);  // 001758F6 call 0x004B14F0
    c.eax = c.esp + 0x28u;  // 001758FB lea eax, [esp+0x28]
    Push(c, c.eax);  // 001758FF push eax
    c.ecx = c.esp + 0x28u;  // 00175900 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00175904 push ecx
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00175905 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D8B0, 0x0017590F);  // 0017590A call 0x0011D8B0
    c.eax = R32(c.esp + 0x2Cu);  // 0017590F mov eax, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 00175913 add esp, 0x14
    if (c.eax == 0x199A4u) goto loc_001766EF;  // 0017591B jz 0x001766EF
    c.edx = c.esp + 0x30u;  // 00175921 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00175925 push edx
    c.ecx = c.esp + 0xC4u;  // 00175926 lea ecx, [esp+0xC4]
    CallAt(c, 0x0011A170, 0x00175932);  // 0017592D call 0x0011A170
    Push(c, c.eax);  // 00175932 push eax
    c.eax = c.esp + 0x14u;  // 00175933 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00175937 push eax
    W8(c.esp + 0xBCu, uint8_t(0x2u));  // 00175938 mov byte ptr [esp+0xBC], 0x02
    CallAt(c, 0x0011D8B0, 0x00175945);  // 00175940 call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 00175945 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 00175948 lea ecx, [esp+0x30]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 0017594C mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x00175959);  // 00175954 call 0x0011D640
    c.ecx = c.esp + 0xCCu;  // 00175959 lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 00175960 push ecx
    c.ecx = R32(0x922EE0u);  // 00175961 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x14u;  // 00175967 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0017596B push edx
    c.ecx = c.ecx + 0x160u;  // 0017596C add ecx, 0x160
    c.esi = 0u;  // 00175972 xor esi, esi
    CallAt(c, 0x00180FD0, 0x00175979);  // 00175974 call 0x00180FD0
    c.ecx = c.eax;  // 00175979 mov ecx, eax
    CallAt(c, 0x00180890, 0x00175980);  // 0017597B call 0x00180890
    c.eax = R32(c.eax + 0x8u);  // 00175980 mov eax, [eax+0x08]
    c.ecx = 0u;  // 00175983 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00175987 setnle cl
    c.eax = c.ecx;  // 0017598A mov eax, ecx
    if (c.eax == 0) goto loc_001758E0;  // 0017598E jz 0x001758E0
    c.ebx = 0u;  // 00175994 xor ebx, ebx
    goto loc_001759A0;  // 00175996 jmp 0x001759A0
loc_001759A0:
    c.ecx = R32(0x922EE0u);  // 001759A0 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0xCCu;  // 001759A6 lea edx, [esp+0xCC]
    Push(c, c.edx);  // 001759AD push edx
    c.eax = c.esp + 0x14u;  // 001759AE lea eax, [esp+0x14]
    Push(c, c.eax);  // 001759B2 push eax
    c.ecx = c.ecx + 0x160u;  // 001759B3 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x001759BE);  // 001759B9 call 0x00180FD0
    c.ecx = c.eax;  // 001759BE mov ecx, eax
    CallAt(c, 0x00180890, 0x001759C5);  // 001759C0 call 0x00180890
    c.edi = c.eax;  // 001759C5 mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 001759CA jb 0x001759DB
        c.eax = c.esi + 0x1u;  // 001759CC lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001759CF lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001759D2 push ecx
        Push(c, c.eax);  // 001759D3 push eax
        c.ecx = c.edi;  // 001759D4 mov ecx, edi
        CallAt(c, 0x0017EEC0, 0x001759DB);  // 001759D6 call 0x0017EEC0
    }
    c.edi = R32(c.edi);  // 001759DB mov edi, [edi]
    c.edx = c.esp + 0x84u;  // 001759DD lea edx, [esp+0x84]
    Push(c, 0x82555Cu);  // 001759E4 push 0x82555C
    Push(c, c.edx);  // 001759E9 push edx
    c.edi = c.edi + c.ebx;  // 001759EA add edi, ebx
    CallAt(c, 0x0011D890, 0x001759F1);  // 001759EC call 0x0011D890
    c.esp = c.esp + 0x8u;  // 001759F1 add esp, 0x08
    Push(c, c.eax);  // 001759F4 push eax
    c.ecx = c.edi;  // 001759F5 mov ecx, edi
    CallAt(c, 0x00461120, 0x001759FC);  // 001759F7 call 0x00461120
    Push(c, c.eax);  // 001759FC push eax
    c.eax = c.esp + 0x20u;  // 001759FD lea eax, [esp+0x20]
    Push(c, c.eax);  // 00175A01 push eax
    CallAt(c, 0x0011D820, 0x00175A07);  // 00175A02 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00175A07 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001765D8;  // 00175A0C jz 0x001765D8
    c.ecx = c.esp + 0xCCu;  // 00175A12 lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 00175A19 push ecx
    c.ecx = R32(0x922EE0u);  // 00175A1A mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x14u;  // 00175A20 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00175A24 push edx
    c.ecx = c.ecx + 0x160u;  // 00175A25 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00175A30);  // 00175A2B call 0x00180FD0
    c.ecx = c.eax;  // 00175A30 mov ecx, eax
    CallAt(c, 0x00180890, 0x00175A37);  // 00175A32 call 0x00180890
    c.edi = c.eax;  // 00175A37 mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00175A3C jb 0x00175A4D
        c.eax = c.esi + 0x1u;  // 00175A3E lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00175A41 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00175A44 push ecx
        Push(c, c.eax);  // 00175A45 push eax
        c.ecx = c.edi;  // 00175A46 mov ecx, edi
        CallAt(c, 0x0017EEC0, 0x00175A4D);  // 00175A48 call 0x0017EEC0
    }
    c.edi = R32(c.edi);  // 00175A4D mov edi, [edi]
    c.edx = c.esp + 0x3Cu;  // 00175A4F lea edx, [esp+0x3C]
    Push(c, 0x825554u);  // 00175A53 push 0x825554
    Push(c, c.edx);  // 00175A58 push edx
    c.edi = c.edi + c.ebx;  // 00175A59 add edi, ebx
    CallAt(c, 0x0011D890, 0x00175A60);  // 00175A5B call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00175A60 add esp, 0x08
    Push(c, c.eax);  // 00175A63 push eax
    c.ecx = c.edi;  // 00175A64 mov ecx, edi
    CallAt(c, 0x00461120, 0x00175A6B);  // 00175A66 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00175A6E jz 0x00175AE8
        c.eax = c.esp + 0xCCu;  // 00175A70 lea eax, [esp+0xCC]
        Push(c, c.eax);  // 00175A77 push eax
        c.ecx = c.esp + 0x14u;  // 00175A78 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00175A7C push ecx
        c.ecx = R32(0x922EE0u);  // 00175A7D mov ecx, [0x00922EE0]
        c.ecx = c.ecx + 0x160u;  // 00175A83 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175A8E);  // 00175A89 call 0x00180FD0
        c.ecx = c.eax;  // 00175A8E mov ecx, eax
        CallAt(c, 0x00180890, 0x00175A95);  // 00175A90 call 0x00180890
        c.edi = c.eax;  // 00175A95 mov edi, eax
        if (c.esi >= R32(c.edi + 0x8u)) {  // 00175A9A jb 0x00175AAB
            c.eax = c.esi + 0x1u;  // 00175A9C lea eax, [esi+0x01]
            c.edx = c.eax + 0x3u;  // 00175A9F lea edx, [eax+0x03]
            Push(c, c.edx);  // 00175AA2 push edx
            Push(c, c.eax);  // 00175AA3 push eax
            c.ecx = c.edi;  // 00175AA4 mov ecx, edi
            CallAt(c, 0x0017EEC0, 0x00175AAB);  // 00175AA6 call 0x0017EEC0
        }
        c.edi = R32(c.edi);  // 00175AAB mov edi, [edi]
        c.eax = c.esp + 0x74u;  // 00175AAD lea eax, [esp+0x74]
        Push(c, 0x825554u);  // 00175AB1 push 0x825554
        Push(c, c.eax);  // 00175AB6 push eax
        c.edi = c.edi + c.ebx;  // 00175AB7 add edi, ebx
        CallAt(c, 0x0011D890, 0x00175ABE);  // 00175AB9 call 0x0011D890
        c.esp = c.esp + 0x8u;  // 00175ABE add esp, 0x08
        Push(c, c.eax);  // 00175AC1 push eax
        c.ecx = c.edi;  // 00175AC2 mov ecx, edi
        CallAt(c, 0x00461120, 0x00175AC9);  // 00175AC4 call 0x00461120
        Push(c, c.eax);  // 00175AC9 push eax
        c.ecx = c.esp + 0x48u;  // 00175ACA lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00175ACE push ecx
        CallAt(c, 0x0011D8B0, 0x00175AD4);  // 00175ACF call 0x0011D8B0
        c.edx = R32(c.esp + 0xD4u);  // 00175AD4 mov edx, [esp+0xD4]
        c.ecx = R32(c.eax);  // 00175ADB mov ecx, [eax]
        c.esp = c.esp + 0x8u;  // 00175ADD add esp, 0x08
        if (c.ecx != c.edx) goto loc_001766B8;  // 00175AE2 jnz 0x001766B8
    }
    c.eax = c.esp + 0xCCu;  // 00175AE8 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 00175AEF push eax
    c.ecx = c.esp + 0x14u;  // 00175AF0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00175AF4 push ecx
    c.ecx = R32(0x922EE0u);  // 00175AF5 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 00175AFB add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00175B06);  // 00175B01 call 0x00180FD0
    c.ecx = c.eax;  // 00175B06 mov ecx, eax
    CallAt(c, 0x00180890, 0x00175B0D);  // 00175B08 call 0x00180890
    c.edi = c.eax;  // 00175B0D mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00175B12 jb 0x00175B23
        c.eax = c.esi + 0x1u;  // 00175B14 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 00175B17 lea edx, [eax+0x03]
        Push(c, c.edx);  // 00175B1A push edx
        Push(c, c.eax);  // 00175B1B push eax
        c.ecx = c.edi;  // 00175B1C mov ecx, edi
        CallAt(c, 0x0017EEC0, 0x00175B23);  // 00175B1E call 0x0017EEC0
    }
    c.edi = R32(c.edi);  // 00175B23 mov edi, [edi]
    c.eax = c.esp + 0x9Cu;  // 00175B25 lea eax, [esp+0x9C]
    Push(c, 0x825544u);  // 00175B2C push 0x825544
    Push(c, c.eax);  // 00175B31 push eax
    c.edi = c.edi + c.ebx;  // 00175B32 add edi, ebx
    CallAt(c, 0x0011D890, 0x00175B39);  // 00175B34 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00175B39 add esp, 0x08
    Push(c, c.eax);  // 00175B3C push eax
    c.ecx = c.edi;  // 00175B3D mov ecx, edi
    CallAt(c, 0x00461120, 0x00175B44);  // 00175B3F call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00175B47 jz 0x00175B5F
        Push(c, c.ecx);  // 00175B49 push ecx
        c.eax = c.esp;  // 00175B4A mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00175B4C mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 00175B50 mov [eax], ebp
        CallAt(c, 0x0012F1C0, 0x00175B57);  // 00175B52 call 0x0012F1C0
        c.esp = c.esp + 0x4u;  // 00175B57 add esp, 0x04
        goto loc_001766B8;  // 00175B5A jmp 0x001766B8
    }
    c.ecx = c.esp + 0xCCu;  // 00175B5F lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 00175B66 push ecx
    c.ecx = R32(0x922EE0u);  // 00175B67 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x14u;  // 00175B6D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00175B71 push edx
    c.ecx = c.ecx + 0x160u;  // 00175B72 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00175B7D);  // 00175B78 call 0x00180FD0
    c.ecx = c.eax;  // 00175B7D mov ecx, eax
    CallAt(c, 0x00180890, 0x00175B84);  // 00175B7F call 0x00180890
    c.edi = c.eax;  // 00175B84 mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00175B89 jb 0x00175B9A
        c.eax = c.esi + 0x1u;  // 00175B8B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00175B8E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00175B91 push ecx
        Push(c, c.eax);  // 00175B92 push eax
        c.ecx = c.edi;  // 00175B93 mov ecx, edi
        CallAt(c, 0x0017EEC0, 0x00175B9A);  // 00175B95 call 0x0017EEC0
    }
    c.edi = R32(c.edi);  // 00175B9A mov edi, [edi]
    c.edx = c.esp + 0x4Cu;  // 00175B9C lea edx, [esp+0x4C]
    Push(c, 0x825530u);  // 00175BA0 push 0x825530
    Push(c, c.edx);  // 00175BA5 push edx
    c.edi = c.edi + c.ebx;  // 00175BA6 add edi, ebx
    CallAt(c, 0x0011D890, 0x00175BAD);  // 00175BA8 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00175BAD add esp, 0x08
    Push(c, c.eax);  // 00175BB0 push eax
    c.ecx = c.edi;  // 00175BB1 mov ecx, edi
    CallAt(c, 0x00461120, 0x00175BB8);  // 00175BB3 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00175BBB jz 0x00175BD3
        Push(c, c.ecx);  // 00175BBD push ecx
        c.eax = c.esp;  // 00175BBE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00175BC0 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 00175BC4 mov [eax], ebp
        CallAt(c, 0x0012F250, 0x00175BCB);  // 00175BC6 call 0x0012F250
        c.esp = c.esp + 0x4u;  // 00175BCB add esp, 0x04
        goto loc_001766B8;  // 00175BCE jmp 0x001766B8
    }
    c.eax = c.esp + 0xCCu;  // 00175BD3 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 00175BDA push eax
    c.ecx = c.esp + 0x14u;  // 00175BDB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00175BDF push ecx
    c.ecx = R32(0x922EE0u);  // 00175BE0 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 00175BE6 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00175BF1);  // 00175BEC call 0x00180FD0
    c.ecx = c.eax;  // 00175BF1 mov ecx, eax
    CallAt(c, 0x00180890, 0x00175BF8);  // 00175BF3 call 0x00180890
    c.edi = c.eax;  // 00175BF8 mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00175BFD jb 0x00175C0E
        c.eax = c.esi + 0x1u;  // 00175BFF lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 00175C02 lea edx, [eax+0x03]
        Push(c, c.edx);  // 00175C05 push edx
        Push(c, c.eax);  // 00175C06 push eax
        c.ecx = c.edi;  // 00175C07 mov ecx, edi
        CallAt(c, 0x0017EEC0, 0x00175C0E);  // 00175C09 call 0x0017EEC0
    }
    c.edi = R32(c.edi);  // 00175C0E mov edi, [edi]
    c.eax = c.esp + 0x7Cu;  // 00175C10 lea eax, [esp+0x7C]
    Push(c, 0x825524u);  // 00175C14 push 0x825524
    Push(c, c.eax);  // 00175C19 push eax
    c.edi = c.edi + c.ebx;  // 00175C1A add edi, ebx
    CallAt(c, 0x0011D890, 0x00175C21);  // 00175C1C call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00175C21 add esp, 0x08
    Push(c, c.eax);  // 00175C24 push eax
    c.ecx = c.edi;  // 00175C25 mov ecx, edi
    CallAt(c, 0x00461120, 0x00175C2C);  // 00175C27 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00175C2F jz 0x00175C94
        c.ecx = c.esp + 0xCCu;  // 00175C31 lea ecx, [esp+0xCC]
        Push(c, c.ecx);  // 00175C38 push ecx
        c.ecx = R32(0x922EE0u);  // 00175C39 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x14u;  // 00175C3F lea edx, [esp+0x14]
        Push(c, c.edx);  // 00175C43 push edx
        c.ecx = c.ecx + 0x160u;  // 00175C44 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175C4F);  // 00175C4A call 0x00180FD0
        c.ecx = c.eax;  // 00175C4F mov ecx, eax
        CallAt(c, 0x00180890, 0x00175C56);  // 00175C51 call 0x00180890
        c.edi = c.eax;  // 00175C56 mov edi, eax
        if (c.esi >= R32(c.edi + 0x8u)) {  // 00175C5B jb 0x00175C6C
            c.eax = c.esi + 0x1u;  // 00175C5D lea eax, [esi+0x01]
            c.ecx = c.eax + 0x3u;  // 00175C60 lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 00175C63 push ecx
            Push(c, c.eax);  // 00175C64 push eax
            c.ecx = c.edi;  // 00175C65 mov ecx, edi
            CallAt(c, 0x0017EEC0, 0x00175C6C);  // 00175C67 call 0x0017EEC0
        }
        c.eax = R32(c.edi);  // 00175C6C mov eax, [edi]
        c.edx = R32(c.esp + 0xBCu);  // 00175C6E mov edx, [esp+0xBC]
        c.eax = c.eax + c.ebx;  // 00175C75 add eax, ebx
        Push(c, c.eax);  // 00175C77 push eax
        Push(c, c.ecx);  // 00175C78 push ecx
        c.eax = c.esp;  // 00175C79 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00175C7B mov [esp+0x1C], esp
        Push(c, c.ecx);  // 00175C7F push ecx
        W32(c.eax, c.ebp);  // 00175C80 mov [eax], ebp
        c.eax = c.esp;  // 00175C82 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00175C84 mov [esp+0x20], esp
        W32(c.eax, c.edx);  // 00175C88 mov [eax], edx
        CallAt(c, 0x0015B3B0, 0x00175C8F);  // 00175C8A call 0x0015B3B0
        goto loc_001766B5;  // 00175C8F jmp 0x001766B5
    }
    c.eax = c.esp + 0xCCu;  // 00175C94 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 00175C9B push eax
    c.ecx = c.esp + 0x14u;  // 00175C9C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00175CA0 push ecx
    c.ecx = R32(0x922EE0u);  // 00175CA1 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 00175CA7 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00175CB2);  // 00175CAD call 0x00180FD0
    c.ecx = c.eax;  // 00175CB2 mov ecx, eax
    CallAt(c, 0x00180890, 0x00175CB9);  // 00175CB4 call 0x00180890
    c.edi = c.eax;  // 00175CB9 mov edi, eax
    if (c.esi >= R32(c.edi + 0x8u)) {  // 00175CBE jb 0x00175CCF
        c.eax = c.esi + 0x1u;  // 00175CC0 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 00175CC3 lea edx, [eax+0x03]
        Push(c, c.edx);  // 00175CC6 push edx
        Push(c, c.eax);  // 00175CC7 push eax
        c.ecx = c.edi;  // 00175CC8 mov ecx, edi
        CallAt(c, 0x0017EEC0, 0x00175CCF);  // 00175CCA call 0x0017EEC0
    }
    c.edi = R32(c.edi);  // 00175CCF mov edi, [edi]
    c.eax = c.esp + 0x54u;  // 00175CD1 lea eax, [esp+0x54]
    Push(c, 0x825518u);  // 00175CD5 push 0x825518
    Push(c, c.eax);  // 00175CDA push eax
    c.edi = c.edi + c.ebx;  // 00175CDB add edi, ebx
    CallAt(c, 0x0011D890, 0x00175CE2);  // 00175CDD call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00175CE2 add esp, 0x08
    Push(c, c.eax);  // 00175CE5 push eax
    c.ecx = c.edi;  // 00175CE6 mov ecx, edi
    CallAt(c, 0x00461120, 0x00175CED);  // 00175CE8 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00175CF0 jz 0x00175DE3
        Push(c, c.ebp);  // 00175CF6 push ebp
        CallAt(c, 0x0011DB20, 0x00175CFC);  // 00175CF7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00175CFC add esp, 0x04
        if (c.eax == 0) {  // 00175D01 jnz 0x00175D08
            c.eax = 0x922E94u;  // 00175D03 mov eax, 0x922E94
        }
        Push(c, 0xE86F599Au);  // 00175D08 push 0xE86F599A
        c.ecx = c.eax;  // 00175D0D mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00175D14);  // 00175D0F call 0x00458DA0
        c.ecx = c.esp + 0x94u;  // 00175D14 lea ecx, [esp+0x94]
        Push(c, 0x825518u);  // 00175D1B push 0x825518
        Push(c, c.ecx);  // 00175D20 push ecx
        c.edi = c.eax;  // 00175D21 mov edi, eax
        CallAt(c, 0x0011D890, 0x00175D28);  // 00175D23 call 0x0011D890
        c.ecx = R32(0x922EE0u);  // 00175D28 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00175D2E add esp, 0x08
        Push(c, c.eax);  // 00175D31 push eax
        Push(c, c.esi);  // 00175D32 push esi
        c.edx = c.esp + 0xD4u;  // 00175D33 lea edx, [esp+0xD4]
        Push(c, c.edx);  // 00175D3A push edx
        c.eax = c.esp + 0x1Cu;  // 00175D3B lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00175D3F push eax
        c.ecx = c.ecx + 0x160u;  // 00175D40 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175D4B);  // 00175D46 call 0x00180FD0
        c.ecx = c.eax;  // 00175D4B mov ecx, eax
        CallAt(c, 0x00180890, 0x00175D52);  // 00175D4D call 0x00180890
        c.ecx = c.eax;  // 00175D52 mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00175D59);  // 00175D54 call 0x0017F2E0
        c.ecx = c.eax;  // 00175D59 mov ecx, eax
        CallAt(c, 0x00461120, 0x00175D60);  // 00175D5B call 0x00461120
        Push(c, c.eax);  // 00175D60 push eax
        Push(c, c.edi);  // 00175D61 push edi
        Push(c, c.ebp);  // 00175D62 push ebp
        CallAt(c, R32(0x9224D8u), 0x00175D69);  // 00175D63 call [0x009224D8]
        Push(c, c.ebp);  // 00175D69 push ebp
        CallAt(c, 0x0011DB20, 0x00175D6F);  // 00175D6A call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 00175D6F add esp, 0x10
        if (c.eax == 0) {  // 00175D74 jnz 0x00175D7B
            c.eax = 0x922E94u;  // 00175D76 mov eax, 0x922E94
        }
        Push(c, 0xE86F599Au);  // 00175D7B push 0xE86F599A
        c.ecx = c.eax;  // 00175D80 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00175D87);  // 00175D82 call 0x00458DA0
        c.ecx = c.esp + 0x5Cu;  // 00175D87 lea ecx, [esp+0x5C]
        Push(c, 0x82550Cu);  // 00175D8B push 0x82550C
        Push(c, c.ecx);  // 00175D90 push ecx
        c.edi = c.eax;  // 00175D91 mov edi, eax
        CallAt(c, 0x0011D890, 0x00175D98);  // 00175D93 call 0x0011D890
        c.ecx = R32(0x922EE0u);  // 00175D98 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00175D9E add esp, 0x08
        Push(c, c.eax);  // 00175DA1 push eax
        Push(c, c.esi);  // 00175DA2 push esi
        c.edx = c.esp + 0xD4u;  // 00175DA3 lea edx, [esp+0xD4]
        Push(c, c.edx);  // 00175DAA push edx
        c.eax = c.esp + 0x1Cu;  // 00175DAB lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00175DAF push eax
        c.ecx = c.ecx + 0x160u;  // 00175DB0 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175DBB);  // 00175DB6 call 0x00180FD0
        c.ecx = c.eax;  // 00175DBB mov ecx, eax
        CallAt(c, 0x00180890, 0x00175DC2);  // 00175DBD call 0x00180890
        c.ecx = c.eax;  // 00175DC2 mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00175DC9);  // 00175DC4 call 0x0017F2E0
        c.ecx = c.eax;  // 00175DC9 mov ecx, eax
        CallAt(c, 0x00461120, 0x00175DD0);  // 00175DCB call 0x00461120
        Push(c, 0x0u);  // 00175DD0 push 0x00
        Push(c, c.eax);  // 00175DD2 push eax
        Push(c, c.edi);  // 00175DD3 push edi
        Push(c, c.ebp);  // 00175DD4 push ebp
        CallAt(c, R32(0x9224D0u), 0x00175DDB);  // 00175DD5 call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 00175DDB add esp, 0x10
        goto loc_001766B8;  // 00175DDE jmp 0x001766B8
    }
    c.ecx = c.esp + 0x34u;  // 00175DE3 lea ecx, [esp+0x34]
    Push(c, 0x8254FCu);  // 00175DE7 push 0x8254FC
    Push(c, c.ecx);  // 00175DEC push ecx
    CallAt(c, 0x0011D890, 0x00175DF2);  // 00175DED call 0x0011D890
    c.ecx = R32(0x922EE0u);  // 00175DF2 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00175DF8 add esp, 0x08
    Push(c, c.eax);  // 00175DFB push eax
    Push(c, c.esi);  // 00175DFC push esi
    c.edx = c.esp + 0xD4u;  // 00175DFD lea edx, [esp+0xD4]
    Push(c, c.edx);  // 00175E04 push edx
    c.eax = c.esp + 0x1Cu;  // 00175E05 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00175E09 push eax
    c.ecx = c.ecx + 0x160u;  // 00175E0A add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00175E15);  // 00175E10 call 0x00180FD0
    c.ecx = c.eax;  // 00175E15 mov ecx, eax
    CallAt(c, 0x00180890, 0x00175E1C);  // 00175E17 call 0x00180890
    c.ecx = c.eax;  // 00175E1C mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00175E23);  // 00175E1E call 0x0017F2E0
    c.ecx = c.eax;  // 00175E23 mov ecx, eax
    CallAt(c, 0x00461120, 0x00175E2A);  // 00175E25 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00175E2D jz 0x00175FD3
        c.ecx = c.esp + 0x64u;  // 00175E33 lea ecx, [esp+0x64]
        Push(c, 0x8254F4u);  // 00175E37 push 0x8254F4
        Push(c, c.ecx);  // 00175E3C push ecx
        CallAt(c, 0x0011D890, 0x00175E42);  // 00175E3D call 0x0011D890
        c.ecx = R32(0x922EE0u);  // 00175E42 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00175E48 add esp, 0x08
        Push(c, c.eax);  // 00175E4B push eax
        Push(c, c.esi);  // 00175E4C push esi
        c.edx = c.esp + 0xD4u;  // 00175E4D lea edx, [esp+0xD4]
        Push(c, c.edx);  // 00175E54 push edx
        c.eax = c.esp + 0x1Cu;  // 00175E55 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00175E59 push eax
        c.ecx = c.ecx + 0x160u;  // 00175E5A add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175E65);  // 00175E60 call 0x00180FD0
        c.ecx = c.eax;  // 00175E65 mov ecx, eax
        CallAt(c, 0x00180890, 0x00175E6C);  // 00175E67 call 0x00180890
        c.ecx = c.eax;  // 00175E6C mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00175E73);  // 00175E6E call 0x0017F2E0
        c.ecx = c.eax;  // 00175E73 mov ecx, eax
        CallAt(c, 0x00461120, 0x00175E7A);  // 00175E75 call 0x00461120
        if (R32(c.eax) != 0x0u) {  // 00175E7D jz 0x00175F29
            c.ecx = c.esp + 0xA4u;  // 00175E83 lea ecx, [esp+0xA4]
            Push(c, 0x8254F4u);  // 00175E8A push 0x8254F4
            Push(c, c.ecx);  // 00175E8F push ecx
            CallAt(c, 0x0011D890, 0x00175E95);  // 00175E90 call 0x0011D890
            c.ecx = R32(0x922EE0u);  // 00175E95 mov ecx, [0x00922EE0]
            c.esp = c.esp + 0x8u;  // 00175E9B add esp, 0x08
            Push(c, c.eax);  // 00175E9E push eax
            Push(c, c.esi);  // 00175E9F push esi
            c.edx = c.esp + 0xD4u;  // 00175EA0 lea edx, [esp+0xD4]
            Push(c, c.edx);  // 00175EA7 push edx
            c.eax = c.esp + 0x1Cu;  // 00175EA8 lea eax, [esp+0x1C]
            Push(c, c.eax);  // 00175EAC push eax
            c.ecx = c.ecx + 0x160u;  // 00175EAD add ecx, 0x160
            CallAt(c, 0x00180FD0, 0x00175EB8);  // 00175EB3 call 0x00180FD0
            c.ecx = c.eax;  // 00175EB8 mov ecx, eax
            CallAt(c, 0x00180890, 0x00175EBF);  // 00175EBA call 0x00180890
            c.ecx = c.eax;  // 00175EBF mov ecx, eax
            CallAt(c, 0x0017F2E0, 0x00175EC6);  // 00175EC1 call 0x0017F2E0
            c.ecx = c.eax;  // 00175EC6 mov ecx, eax
            CallAt(c, 0x00461120, 0x00175ECD);  // 00175EC8 call 0x00461120
            c.ecx = c.esp + 0x6Cu;  // 00175ECD lea ecx, [esp+0x6C]
            Push(c, 0x8254FCu);  // 00175ED1 push 0x8254FC
            Push(c, c.ecx);  // 00175ED6 push ecx
            c.edi = c.eax;  // 00175ED7 mov edi, eax
            CallAt(c, 0x0011D890, 0x00175EDE);  // 00175ED9 call 0x0011D890
            c.ecx = R32(0x922EE0u);  // 00175EDE mov ecx, [0x00922EE0]
            c.esp = c.esp + 0x8u;  // 00175EE4 add esp, 0x08
            Push(c, c.eax);  // 00175EE7 push eax
            Push(c, c.esi);  // 00175EE8 push esi
            c.edx = c.esp + 0xD4u;  // 00175EE9 lea edx, [esp+0xD4]
            Push(c, c.edx);  // 00175EF0 push edx
            c.eax = c.esp + 0x1Cu;  // 00175EF1 lea eax, [esp+0x1C]
            Push(c, c.eax);  // 00175EF5 push eax
            c.ecx = c.ecx + 0x160u;  // 00175EF6 add ecx, 0x160
            CallAt(c, 0x00180FD0, 0x00175F01);  // 00175EFC call 0x00180FD0
            c.ecx = c.eax;  // 00175F01 mov ecx, eax
            CallAt(c, 0x00180890, 0x00175F08);  // 00175F03 call 0x00180890
            c.ecx = c.eax;  // 00175F08 mov ecx, eax
            CallAt(c, 0x0017F2E0, 0x00175F0F);  // 00175F0A call 0x0017F2E0
            c.ecx = c.eax;  // 00175F0F mov ecx, eax
            CallAt(c, 0x00461120, 0x00175F16);  // 00175F11 call 0x00461120
            Push(c, 0x0u);  // 00175F16 push 0x00
            Push(c, c.edi);  // 00175F18 push edi
            Push(c, c.eax);  // 00175F19 push eax
            Push(c, c.ebp);  // 00175F1A push ebp
            CallAt(c, R32(0x9224D0u), 0x00175F21);  // 00175F1B call [0x009224D0]
            c.esp = c.esp + 0x10u;  // 00175F21 add esp, 0x10
            goto loc_001766B8;  // 00175F24 jmp 0x001766B8
        }
        c.ecx = c.esp + 0x8Cu;  // 00175F29 lea ecx, [esp+0x8C]
        Push(c, 0x8254F0u);  // 00175F30 push 0x8254F0
        Push(c, c.ecx);  // 00175F35 push ecx
        CallAt(c, 0x0011D890, 0x00175F3B);  // 00175F36 call 0x0011D890
        c.ecx = R32(0x922EE0u);  // 00175F3B mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00175F41 add esp, 0x08
        Push(c, c.eax);  // 00175F44 push eax
        Push(c, c.esi);  // 00175F45 push esi
        c.edx = c.esp + 0xD4u;  // 00175F46 lea edx, [esp+0xD4]
        Push(c, c.edx);  // 00175F4D push edx
        c.eax = c.esp + 0x1Cu;  // 00175F4E lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00175F52 push eax
        c.ecx = c.ecx + 0x160u;  // 00175F53 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175F5E);  // 00175F59 call 0x00180FD0
        c.ecx = c.eax;  // 00175F5E mov ecx, eax
        CallAt(c, 0x00180890, 0x00175F65);  // 00175F60 call 0x00180890
        c.ecx = c.eax;  // 00175F65 mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00175F6C);  // 00175F67 call 0x0017F2E0
        c.ecx = c.eax;  // 00175F6C mov ecx, eax
        CallAt(c, 0x00461120, 0x00175F73);  // 00175F6E call 0x00461120
        c.ecx = c.esp + 0x38u;  // 00175F73 lea ecx, [esp+0x38]
        Push(c, 0x8254FCu);  // 00175F77 push 0x8254FC
        Push(c, c.ecx);  // 00175F7C push ecx
        c.edi = c.eax;  // 00175F7D mov edi, eax
        CallAt(c, 0x0011D890, 0x00175F84);  // 00175F7F call 0x0011D890
        c.ecx = R32(0x922EE0u);  // 00175F84 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00175F8A add esp, 0x08
        Push(c, c.eax);  // 00175F8D push eax
        Push(c, c.esi);  // 00175F8E push esi
        c.edx = c.esp + 0xD4u;  // 00175F8F lea edx, [esp+0xD4]
        Push(c, c.edx);  // 00175F96 push edx
        c.eax = c.esp + 0x1Cu;  // 00175F97 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00175F9B push eax
        c.ecx = c.ecx + 0x160u;  // 00175F9C add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00175FA7);  // 00175FA2 call 0x00180FD0
        c.ecx = c.eax;  // 00175FA7 mov ecx, eax
        CallAt(c, 0x00180890, 0x00175FAE);  // 00175FA9 call 0x00180890
        c.ecx = c.eax;  // 00175FAE mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00175FB5);  // 00175FB0 call 0x0017F2E0
        c.ecx = c.eax;  // 00175FB5 mov ecx, eax
        CallAt(c, 0x00461120, 0x00175FBC);  // 00175FB7 call 0x00461120
        c.ecx = R32(c.esp + 0x24u);  // 00175FBC mov ecx, [esp+0x24]
        Push(c, 0x0u);  // 00175FC0 push 0x00
        Push(c, c.edi);  // 00175FC2 push edi
        Push(c, c.eax);  // 00175FC3 push eax
        Push(c, c.ecx);  // 00175FC4 push ecx
        CallAt(c, R32(0x9224D0u), 0x00175FCB);  // 00175FC5 call [0x009224D0]
        c.esp = c.esp + 0x10u;  // 00175FCB add esp, 0x10
        goto loc_001766B8;  // 00175FCE jmp 0x001766B8
    }
    c.edx = c.esp + 0x40u;  // 00175FD3 lea edx, [esp+0x40]
    Push(c, 0x8254E0u);  // 00175FD7 push 0x8254E0
    Push(c, c.edx);  // 00175FDC push edx
    CallAt(c, 0x0011D890, 0x00175FE2);  // 00175FDD call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00175FE2 add esp, 0x08
    Push(c, c.eax);  // 00175FE5 push eax
    Push(c, c.esi);  // 00175FE6 push esi
    c.eax = c.esp + 0xD4u;  // 00175FE7 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 00175FEE push eax
    c.ecx = c.esp + 0x1Cu;  // 00175FEF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00175FF3 push ecx
    c.ecx = R32(0x922EE0u);  // 00175FF4 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 00175FFA add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00176005);  // 00176000 call 0x00180FD0
    c.ecx = c.eax;  // 00176005 mov ecx, eax
    CallAt(c, 0x00180890, 0x0017600C);  // 00176007 call 0x00180890
    c.ecx = c.eax;  // 0017600C mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176013);  // 0017600E call 0x0017F2E0
    c.ecx = c.eax;  // 00176013 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017601A);  // 00176015 call 0x00461120
    if (R32(c.eax) == 0x0u) goto loc_001761AB;  // 0017601D jz 0x001761AB
    c.edx = c.esp + 0x48u;  // 00176023 lea edx, [esp+0x48]
    Push(c, 0x8254F4u);  // 00176027 push 0x8254F4
    Push(c, c.edx);  // 0017602C push edx
    CallAt(c, 0x0011D890, 0x00176032);  // 0017602D call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00176032 add esp, 0x08
    Push(c, c.eax);  // 00176035 push eax
    Push(c, c.esi);  // 00176036 push esi
    c.eax = c.esp + 0xD4u;  // 00176037 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 0017603E push eax
    c.ecx = c.esp + 0x1Cu;  // 0017603F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00176043 push ecx
    c.ecx = R32(0x922EE0u);  // 00176044 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 0017604A add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00176055);  // 00176050 call 0x00180FD0
    c.ecx = c.eax;  // 00176055 mov ecx, eax
    CallAt(c, 0x00180890, 0x0017605C);  // 00176057 call 0x00180890
    c.ecx = c.eax;  // 0017605C mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176063);  // 0017605E call 0x0017F2E0
    c.ecx = c.eax;  // 00176063 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017606A);  // 00176065 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 0017606D jz 0x0017610B
        c.edx = c.esp + 0x50u;  // 00176073 lea edx, [esp+0x50]
        Push(c, 0x8254F4u);  // 00176077 push 0x8254F4
        Push(c, c.edx);  // 0017607C push edx
        CallAt(c, 0x0011D890, 0x00176082);  // 0017607D call 0x0011D890
        c.esp = c.esp + 0x8u;  // 00176082 add esp, 0x08
        Push(c, c.eax);  // 00176085 push eax
        Push(c, c.esi);  // 00176086 push esi
        c.eax = c.esp + 0xD4u;  // 00176087 lea eax, [esp+0xD4]
        Push(c, c.eax);  // 0017608E push eax
        c.ecx = c.esp + 0x1Cu;  // 0017608F lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00176093 push ecx
        c.ecx = R32(0x922EE0u);  // 00176094 mov ecx, [0x00922EE0]
        c.ecx = c.ecx + 0x160u;  // 0017609A add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x001760A5);  // 001760A0 call 0x00180FD0
        c.ecx = c.eax;  // 001760A5 mov ecx, eax
        CallAt(c, 0x00180890, 0x001760AC);  // 001760A7 call 0x00180890
        c.ecx = c.eax;  // 001760AC mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x001760B3);  // 001760AE call 0x0017F2E0
        c.ecx = c.eax;  // 001760B3 mov ecx, eax
        CallAt(c, 0x00461120, 0x001760BA);  // 001760B5 call 0x00461120
        c.edx = c.esp + 0x58u;  // 001760BA lea edx, [esp+0x58]
        Push(c, 0x8254E0u);  // 001760BE push 0x8254E0
        Push(c, c.edx);  // 001760C3 push edx
        c.edi = c.eax;  // 001760C4 mov edi, eax
        CallAt(c, 0x0011D890, 0x001760CB);  // 001760C6 call 0x0011D890
        c.esp = c.esp + 0x8u;  // 001760CB add esp, 0x08
        Push(c, c.eax);  // 001760CE push eax
        Push(c, c.esi);  // 001760CF push esi
        c.eax = c.esp + 0xD4u;  // 001760D0 lea eax, [esp+0xD4]
        Push(c, c.eax);  // 001760D7 push eax
        c.ecx = c.esp + 0x1Cu;  // 001760D8 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 001760DC push ecx
        c.ecx = R32(0x922EE0u);  // 001760DD mov ecx, [0x00922EE0]
        c.ecx = c.ecx + 0x160u;  // 001760E3 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x001760EE);  // 001760E9 call 0x00180FD0
        c.ecx = c.eax;  // 001760EE mov ecx, eax
        CallAt(c, 0x00180890, 0x001760F5);  // 001760F0 call 0x00180890
        c.ecx = c.eax;  // 001760F5 mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x001760FC);  // 001760F7 call 0x0017F2E0
        c.ecx = c.eax;  // 001760FC mov ecx, eax
        CallAt(c, 0x00461120, 0x00176103);  // 001760FE call 0x00461120
        Push(c, c.edi);  // 00176103 push edi
        Push(c, c.eax);  // 00176104 push eax
        Push(c, c.ebp);  // 00176105 push ebp
        goto loc_001761A2;  // 00176106 jmp 0x001761A2
    }
    c.edx = c.esp + 0x60u;  // 0017610B lea edx, [esp+0x60]
    Push(c, 0x8254F0u);  // 0017610F push 0x8254F0
    Push(c, c.edx);  // 00176114 push edx
    CallAt(c, 0x0011D890, 0x0017611A);  // 00176115 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 0017611A add esp, 0x08
    Push(c, c.eax);  // 0017611D push eax
    Push(c, c.esi);  // 0017611E push esi
    c.eax = c.esp + 0xD4u;  // 0017611F lea eax, [esp+0xD4]
    Push(c, c.eax);  // 00176126 push eax
    c.ecx = c.esp + 0x1Cu;  // 00176127 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0017612B push ecx
    c.ecx = R32(0x922EE0u);  // 0017612C mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 00176132 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x0017613D);  // 00176138 call 0x00180FD0
    c.ecx = c.eax;  // 0017613D mov ecx, eax
    CallAt(c, 0x00180890, 0x00176144);  // 0017613F call 0x00180890
    c.ecx = c.eax;  // 00176144 mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x0017614B);  // 00176146 call 0x0017F2E0
    c.ecx = c.eax;  // 0017614B mov ecx, eax
    CallAt(c, 0x00461120, 0x00176152);  // 0017614D call 0x00461120
    c.edx = c.esp + 0x68u;  // 00176152 lea edx, [esp+0x68]
    Push(c, 0x8254E0u);  // 00176156 push 0x8254E0
    Push(c, c.edx);  // 0017615B push edx
    c.edi = c.eax;  // 0017615C mov edi, eax
    CallAt(c, 0x0011D890, 0x00176163);  // 0017615E call 0x0011D890
    c.esp = c.esp + 0x8u;  // 00176163 add esp, 0x08
    Push(c, c.eax);  // 00176166 push eax
    Push(c, c.esi);  // 00176167 push esi
    c.eax = c.esp + 0xD4u;  // 00176168 lea eax, [esp+0xD4]
    Push(c, c.eax);  // 0017616F push eax
    c.ecx = c.esp + 0x1Cu;  // 00176170 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00176174 push ecx
    c.ecx = R32(0x922EE0u);  // 00176175 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 0017617B add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00176186);  // 00176181 call 0x00180FD0
    c.ecx = c.eax;  // 00176186 mov ecx, eax
    CallAt(c, 0x00180890, 0x0017618D);  // 00176188 call 0x00180890
    c.ecx = c.eax;  // 0017618D mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176194);  // 0017618F call 0x0017F2E0
    c.ecx = c.eax;  // 00176194 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017619B);  // 00176196 call 0x00461120
    c.edx = R32(c.esp + 0x24u);  // 0017619B mov edx, [esp+0x24]
    Push(c, c.edi);  // 0017619F push edi
    Push(c, c.eax);  // 001761A0 push eax
    Push(c, c.edx);  // 001761A1 push edx
loc_001761A2:
    CallAt(c, R32(0x9224D8u), 0x001761A8);  // 001761A2 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 001761A8 add esp, 0x0C
loc_001761AB:
    c.eax = c.esp + 0x70u;  // 001761AB lea eax, [esp+0x70]
    Push(c, 0x8254D8u);  // 001761AF push 0x8254D8
    Push(c, c.eax);  // 001761B4 push eax
    CallAt(c, 0x0011D890, 0x001761BA);  // 001761B5 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 001761BA add esp, 0x08
    Push(c, c.eax);  // 001761BD push eax
    Push(c, c.esi);  // 001761BE push esi
    c.ecx = c.esp + 0xD4u;  // 001761BF lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 001761C6 push ecx
    c.ecx = R32(0x922EE0u);  // 001761C7 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x1Cu;  // 001761CD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001761D1 push edx
    c.ecx = c.ecx + 0x160u;  // 001761D2 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x001761DD);  // 001761D8 call 0x00180FD0
    c.ecx = c.eax;  // 001761DD mov ecx, eax
    CallAt(c, 0x00180890, 0x001761E4);  // 001761DF call 0x00180890
    c.ecx = c.eax;  // 001761E4 mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x001761EB);  // 001761E6 call 0x0017F2E0
    c.ecx = c.eax;  // 001761EB mov ecx, eax
    CallAt(c, 0x00461120, 0x001761F2);  // 001761ED call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 001761F5 jz 0x001762BF
        Push(c, 0x0u);  // 001761FB push 0x00
        c.ecx = c.esp + 0x2Cu;  // 001761FD lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D5D0, 0x00176206);  // 00176201 call 0x0011D5D0
        c.eax = c.esp + 0x2Cu;  // 00176206 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0017620A push eax
        c.ecx = c.esp + 0xC4u;  // 0017620B lea ecx, [esp+0xC4]
        W8(c.esp + 0xB8u, uint8_t(0x3u));  // 00176212 mov byte ptr [esp+0xB8], 0x03
        CallAt(c, 0x0011A170, 0x0017621F);  // 0017621A call 0x0011A170
        c.ecx = c.esp + 0x28u;  // 0017621F lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 00176223 push ecx
        c.edx = c.esp + 0x18u;  // 00176224 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00176228 push edx
        Push(c, c.esi);  // 00176229 push esi
        c.eax = c.esp + 0xD8u;  // 0017622A lea eax, [esp+0xD8]
        Push(c, c.eax);  // 00176231 push eax
        c.ecx = c.esp + 0x3Cu;  // 00176232 lea ecx, [esp+0x3C]
        Push(c, c.ecx);  // 00176236 push ecx
        c.edx = c.esp + 0x8Cu;  // 00176237 lea edx, [esp+0x8C]
        Push(c, c.edx);  // 0017623E push edx
        W8(c.esp + 0xCCu, uint8_t(0x4u));  // 0017623F mov byte ptr [esp+0xCC], 0x04
        W32(c.esp + 0x2Cu, 0x70659A4u);  // 00176247 mov dword ptr [esp+0x2C], 0x70659A4
        CallAt(c, 0x0011D8B0, 0x00176254);  // 0017624F call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 00176254 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0017625A add esp, 0x08
        Push(c, c.eax);  // 0017625D push eax
        c.ecx = c.ecx + 0x160u;  // 0017625E add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00176269);  // 00176264 call 0x00180FD0
        c.ecx = c.eax;  // 00176269 mov ecx, eax
        CallAt(c, 0x00180890, 0x00176270);  // 0017626B call 0x00180890
        c.ecx = c.eax;  // 00176270 mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00176277);  // 00176272 call 0x0017F2E0
        c.ecx = c.eax;  // 00176277 mov ecx, eax
        CallAt(c, 0x00461120, 0x0017627E);  // 00176279 call 0x00461120
        Push(c, c.eax);  // 0017627E push eax
        Push(c, c.ecx);  // 0017627F push ecx
        c.eax = c.esp;  // 00176280 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00176282 mov [esp+0x20], esp
        Push(c, 0x19CA70u);  // 00176286 push 0x19CA70
        Push(c, 0x0u);  // 0017628B push 0x00
        Push(c, 0x0u);  // 0017628D push 0x00
        Push(c, 0x0u);  // 0017628F push 0x00
        Push(c, 0x0u);  // 00176291 push 0x00
        W32(c.eax, c.ebp);  // 00176293 mov [eax], ebp
        CallAt(c, 0x0045AFF0, 0x0017629A);  // 00176295 call 0x0045AFF0
        c.esp = c.esp + 0x20u;  // 0017629A add esp, 0x20
        c.ecx = c.esp + 0x2Cu;  // 0017629D lea ecx, [esp+0x2C]
        W8(c.esp + 0xB4u, uint8_t(0x3u));  // 001762A1 mov byte ptr [esp+0xB4], 0x03
        CallAt(c, 0x0011D640, 0x001762AE);  // 001762A9 call 0x0011D640
        c.ecx = c.esp + 0x28u;  // 001762AE lea ecx, [esp+0x28]
        W8(c.esp + 0xB4u, uint8_t(0x0u));  // 001762B2 mov byte ptr [esp+0xB4], 0x00
        CallAt(c, 0x0011D640, 0x001762BF);  // 001762BA call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 001762BF mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) != 0) goto loc_001763A3;  // 001762C5 jnz 0x001763A3
    c.eax = c.esp + 0x14u;  // 001762CB lea eax, [esp+0x14]
    Push(c, c.eax);  // 001762CF push eax
    Push(c, c.esi);  // 001762D0 push esi
    c.ecx = c.esp + 0xD4u;  // 001762D1 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 001762D8 push ecx
    c.ecx = R32(0x922EE0u);  // 001762D9 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x1Cu;  // 001762DF lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001762E3 push edx
    c.ecx = c.ecx + 0x160u;  // 001762E4 add ecx, 0x160
    W32(c.esp + 0x24u, 0x84F611FFu);  // 001762EA mov dword ptr [esp+0x24], 0x84F611FF
    CallAt(c, 0x00180FD0, 0x001762F7);  // 001762F2 call 0x00180FD0
    c.ecx = c.eax;  // 001762F7 mov ecx, eax
    CallAt(c, 0x00180890, 0x001762FE);  // 001762F9 call 0x00180890
    c.ecx = c.eax;  // 001762FE mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176305);  // 00176300 call 0x0017F2E0
    c.ecx = c.eax;  // 00176305 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017630C);  // 00176307 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 0017630F jz 0x0017632D
        Push(c, c.ecx);  // 00176311 push ecx
        c.ecx = c.esp;  // 00176312 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 00176314 mov [esp+0x18], esp
        Push(c, 0x81093Cu);  // 00176318 push 0x81093C
        CallAt(c, 0x0011EB50, 0x00176322);  // 0017631D call 0x0011EB50
        c.eax = R32(c.esp + 0xD0u);  // 00176322 mov eax, [esp+0xD0]
        Push(c, c.esi);  // 00176329 push esi
        Push(c, c.eax);  // 0017632A push eax
        goto loc_0017638D;  // 0017632B jmp 0x0017638D
    }
    c.ecx = c.esp + 0x14u;  // 0017632D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00176331 push ecx
    c.ecx = R32(0x922EE0u);  // 00176332 mov ecx, [0x00922EE0]
    Push(c, c.esi);  // 00176338 push esi
    c.edx = c.esp + 0xD4u;  // 00176339 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 00176340 push edx
    c.eax = c.esp + 0x1Cu;  // 00176341 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00176345 push eax
    c.ecx = c.ecx + 0x160u;  // 00176346 add ecx, 0x160
    W32(c.esp + 0x24u, 0xCEA13D87u);  // 0017634C mov dword ptr [esp+0x24], 0xCEA13D87
    CallAt(c, 0x00180FD0, 0x00176359);  // 00176354 call 0x00180FD0
    c.ecx = c.eax;  // 00176359 mov ecx, eax
    CallAt(c, 0x00180890, 0x00176360);  // 0017635B call 0x00180890
    c.ecx = c.eax;  // 00176360 mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176367);  // 00176362 call 0x0017F2E0
    c.ecx = c.eax;  // 00176367 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017636E);  // 00176369 call 0x00461120
    if (R32(c.eax) == 0x0u) goto loc_001763A3;  // 00176371 jz 0x001763A3
    Push(c, c.ecx);  // 00176373 push ecx
    c.ecx = c.esp;  // 00176374 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00176376 mov [esp+0x18], esp
    Push(c, 0x8254D0u);  // 0017637A push 0x8254D0
    CallAt(c, 0x0011EB50, 0x00176384);  // 0017637F call 0x0011EB50
    c.ecx = R32(c.esp + 0xD0u);  // 00176384 mov ecx, [esp+0xD0]
    Push(c, c.esi);  // 0017638B push esi
    Push(c, c.ecx);  // 0017638C push ecx
loc_0017638D:
    Push(c, c.ecx);  // 0017638D push ecx
    c.eax = c.esp;  // 0017638E mov eax, esp
    W32(c.eax, c.ebp);  // 00176390 mov [eax], ebp
    W32(c.esp + 0x24u, c.esp);  // 00176392 mov [esp+0x24], esp
    CallAt(c, 0x001754B0, 0x0017639B);  // 00176396 call 0x001754B0
    c.esp = c.esp + 0x10u;  // 0017639B add esp, 0x10
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0017639E mov byte ptr [esp+0x20], 0x01
loc_001763A3:
    c.edx = c.esp + 0x80u;  // 001763A3 lea edx, [esp+0x80]
    Push(c, 0x824EBCu);  // 001763AA push 0x824EBC
    Push(c, c.edx);  // 001763AF push edx
    CallAt(c, 0x0011D890, 0x001763B5);  // 001763B0 call 0x0011D890
    c.esp = c.esp + 0x8u;  // 001763B5 add esp, 0x08
    Push(c, c.eax);  // 001763B8 push eax
    Push(c, c.esi);  // 001763B9 push esi
    c.eax = c.esp + 0xD4u;  // 001763BA lea eax, [esp+0xD4]
    Push(c, c.eax);  // 001763C1 push eax
    c.ecx = c.esp + 0x1Cu;  // 001763C2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001763C6 push ecx
    c.ecx = R32(0x922EE0u);  // 001763C7 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 001763CD add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x001763D8);  // 001763D3 call 0x00180FD0
    c.ecx = c.eax;  // 001763D8 mov ecx, eax
    CallAt(c, 0x00180890, 0x001763DF);  // 001763DA call 0x00180890
    c.ecx = c.eax;  // 001763DF mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x001763E6);  // 001763E1 call 0x0017F2E0
    c.ecx = c.eax;  // 001763E6 mov ecx, eax
    CallAt(c, 0x00461120, 0x001763ED);  // 001763E8 call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 001763F0 jz 0x00176433
        c.ecx = R32(0x922EE0u);  // 001763F2 mov ecx, [0x00922EE0]
        Push(c, c.esi);  // 001763F8 push esi
        c.edx = c.esp + 0xD0u;  // 001763F9 lea edx, [esp+0xD0]
        Push(c, c.edx);  // 00176400 push edx
        c.eax = c.esp + 0x18u;  // 00176401 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00176405 push eax
        c.ecx = c.ecx + 0x160u;  // 00176406 add ecx, 0x160
        CallAt(c, 0x00180FD0, 0x00176411);  // 0017640C call 0x00180FD0
        c.ecx = c.eax;  // 00176411 mov ecx, eax
        CallAt(c, 0x00180890, 0x00176418);  // 00176413 call 0x00180890
        c.ecx = c.eax;  // 00176418 mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x0017641F);  // 0017641A call 0x0017F2E0
        Push(c, c.eax);  // 0017641F push eax
        Push(c, c.ecx);  // 00176420 push ecx
        c.eax = c.esp;  // 00176421 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00176423 mov [esp+0x1C], esp
        W32(c.eax, c.ebp);  // 00176427 mov [eax], ebp
        CallAt(c, 0x0015AD70, 0x0017642E);  // 00176429 call 0x0015AD70
        goto loc_001764BE;  // 0017642E jmp 0x001764BE
    }
    c.ecx = c.esp + 0x88u;  // 00176433 lea ecx, [esp+0x88]
    Push(c, 0x8254C0u);  // 0017643A push 0x8254C0
    Push(c, c.ecx);  // 0017643F push ecx
    CallAt(c, 0x0011D890, 0x00176445);  // 00176440 call 0x0011D890
    c.ecx = R32(0x922EE0u);  // 00176445 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0017644B add esp, 0x08
    Push(c, c.eax);  // 0017644E push eax
    Push(c, c.esi);  // 0017644F push esi
    c.edx = c.esp + 0xD4u;  // 00176450 lea edx, [esp+0xD4]
    Push(c, c.edx);  // 00176457 push edx
    c.eax = c.esp + 0x1Cu;  // 00176458 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0017645C push eax
    c.ecx = c.ecx + 0x160u;  // 0017645D add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00176468);  // 00176463 call 0x00180FD0
    c.ecx = c.eax;  // 00176468 mov ecx, eax
    CallAt(c, 0x00180890, 0x0017646F);  // 0017646A call 0x00180890
    c.ecx = c.eax;  // 0017646F mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176476);  // 00176471 call 0x0017F2E0
    c.ecx = c.eax;  // 00176476 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017647D);  // 00176478 call 0x00461120
    if (R32(c.eax) == 0x0u) goto loc_001764C1;  // 00176480 jz 0x001764C1
    Push(c, c.esi);  // 00176482 push esi
    c.ecx = c.esp + 0xD0u;  // 00176483 lea ecx, [esp+0xD0]
    Push(c, c.ecx);  // 0017648A push ecx
    c.ecx = R32(0x922EE0u);  // 0017648B mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x18u;  // 00176491 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00176495 push edx
    c.ecx = c.ecx + 0x160u;  // 00176496 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x001764A1);  // 0017649C call 0x00180FD0
    c.ecx = c.eax;  // 001764A1 mov ecx, eax
    CallAt(c, 0x00180890, 0x001764A8);  // 001764A3 call 0x00180890
    c.ecx = c.eax;  // 001764A8 mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x001764AF);  // 001764AA call 0x0017F2E0
    Push(c, c.eax);  // 001764AF push eax
    Push(c, c.ecx);  // 001764B0 push ecx
    c.eax = c.esp;  // 001764B1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001764B3 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 001764B7 mov [eax], ebp
    CallAt(c, 0x0015AFE0, 0x001764BE);  // 001764B9 call 0x0015AFE0
loc_001764BE:
    c.esp = c.esp + 0x8u;  // 001764BE add esp, 0x08
loc_001764C1:
    c.eax = c.esp + 0x14u;  // 001764C1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001764C5 push eax
    Push(c, c.esi);  // 001764C6 push esi
    c.ecx = c.esp + 0xD4u;  // 001764C7 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 001764CE push ecx
    c.ecx = R32(0x922EE0u);  // 001764CF mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x1Cu;  // 001764D5 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001764D9 push edx
    c.ecx = c.ecx + 0x160u;  // 001764DA add ecx, 0x160
    W32(c.esp + 0x24u, 0xCF2DC5Bu);  // 001764E0 mov dword ptr [esp+0x24], 0xCF2DC5B
    CallAt(c, 0x00180FD0, 0x001764ED);  // 001764E8 call 0x00180FD0
    c.ecx = c.eax;  // 001764ED mov ecx, eax
    CallAt(c, 0x00180890, 0x001764F4);  // 001764EF call 0x00180890
    c.ecx = c.eax;  // 001764F4 mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x001764FB);  // 001764F6 call 0x0017F2E0
    c.ecx = c.eax;  // 001764FB mov ecx, eax
    CallAt(c, 0x00461120, 0x00176502);  // 001764FD call 0x00461120
    if (R32(c.eax) != 0x0u) {  // 00176505 jz 0x00176548
        c.eax = c.esp + 0x14u;  // 00176507 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0017650B push eax
        Push(c, c.esi);  // 0017650C push esi
        c.ecx = c.esp + 0xD4u;  // 0017650D lea ecx, [esp+0xD4]
        Push(c, c.ecx);  // 00176514 push ecx
        c.ecx = R32(0x922EE0u);  // 00176515 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x1Cu;  // 0017651B lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0017651F push edx
        c.ecx = c.ecx + 0x160u;  // 00176520 add ecx, 0x160
        W32(c.esp + 0x24u, 0xCC529814u);  // 00176526 mov dword ptr [esp+0x24], 0xCC529814
        CallAt(c, 0x00180FD0, 0x00176533);  // 0017652E call 0x00180FD0
        c.ecx = c.eax;  // 00176533 mov ecx, eax
        CallAt(c, 0x00180890, 0x0017653A);  // 00176535 call 0x00180890
        c.ecx = c.eax;  // 0017653A mov ecx, eax
        CallAt(c, 0x0017F2E0, 0x00176541);  // 0017653C call 0x0017F2E0
        c.ecx = c.eax;  // 00176541 mov ecx, eax
        CallAt(c, 0x00461120, 0x00176548);  // 00176543 call 0x00461120
    }
    c.eax = c.esp + 0x14u;  // 00176548 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0017654C push eax
    Push(c, c.esi);  // 0017654D push esi
    c.ecx = c.esp + 0xD4u;  // 0017654E lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 00176555 push ecx
    c.ecx = R32(0x922EE0u);  // 00176556 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x1Cu;  // 0017655C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00176560 push edx
    c.ecx = c.ecx + 0x160u;  // 00176561 add ecx, 0x160
    W32(c.esp + 0x24u, 0x1DC47u);  // 00176567 mov dword ptr [esp+0x24], 0x1DC47
    CallAt(c, 0x00180FD0, 0x00176574);  // 0017656F call 0x00180FD0
    c.ecx = c.eax;  // 00176574 mov ecx, eax
    CallAt(c, 0x00180890, 0x0017657B);  // 00176576 call 0x00180890
    c.ecx = c.eax;  // 0017657B mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x00176582);  // 0017657D call 0x0017F2E0
    c.ecx = c.eax;  // 00176582 mov ecx, eax
    CallAt(c, 0x00461120, 0x00176589);  // 00176584 call 0x00461120
    if (R32(c.eax) == 0x0u) goto loc_001766B8;  // 0017658C jz 0x001766B8
    c.eax = c.esp + 0x14u;  // 00176592 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00176596 push eax
    Push(c, c.esi);  // 00176597 push esi
    c.ecx = c.esp + 0xD4u;  // 00176598 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 0017659F push ecx
    c.ecx = R32(0x922EE0u);  // 001765A0 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x1Cu;  // 001765A6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001765AA push edx
    c.ecx = c.ecx + 0x160u;  // 001765AB add ecx, 0x160
    W32(c.esp + 0x24u, 0xCC529814u);  // 001765B1 mov dword ptr [esp+0x24], 0xCC529814
    CallAt(c, 0x00180FD0, 0x001765BE);  // 001765B9 call 0x00180FD0
    c.ecx = c.eax;  // 001765BE mov ecx, eax
    CallAt(c, 0x00180890, 0x001765C5);  // 001765C0 call 0x00180890
    c.ecx = c.eax;  // 001765C5 mov ecx, eax
    CallAt(c, 0x0017F2E0, 0x001765CC);  // 001765C7 call 0x0017F2E0
    c.ecx = c.eax;  // 001765CC mov ecx, eax
    CallAt(c, 0x00461120, 0x001765D3);  // 001765CE call 0x00461120
    goto loc_001766B8;  // 001765D3 jmp 0x001766B8
loc_001765D8:
    c.eax = c.esp + 0x90u;  // 001765D8 lea eax, [esp+0x90]
    Push(c, 0x8254ACu);  // 001765DF push 0x8254AC
    Push(c, c.eax);  // 001765E4 push eax
    CallAt(c, 0x0011D890, 0x001765EA);  // 001765E5 call 0x0011D890
    c.eax = R32(c.eax);  // 001765EA mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 001765EC mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 001765F0 add esp, 0x08
    if (c.ecx != c.eax) goto loc_00176613;  // 001765F5 jnz 0x00176613
    c.eax = 0x3798B4u;  // 001765F7 mov eax, 0x3798B4
loc_001765FC:
    Push(c, c.eax);  // 001765FC push eax
    Push(c, c.ecx);  // 001765FD push ecx
    c.eax = c.esp;  // 001765FE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00176600 mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 00176604 mov [eax], ebp
    CallAt(c, 0x001AD3F0, 0x0017660B);  // 00176606 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0017660B add esp, 0x08
    goto loc_001766B8;  // 0017660E jmp 0x001766B8
loc_00176613:
    c.ecx = c.esp + 0x98u;  // 00176613 lea ecx, [esp+0x98]
    Push(c, 0x825494u);  // 0017661A push 0x825494
    Push(c, c.ecx);  // 0017661F push ecx
    CallAt(c, 0x0011D890, 0x00176625);  // 00176620 call 0x0011D890
    c.eax = R32(c.eax);  // 00176625 mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 00176627 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0017662B add esp, 0x08
    if (c.ecx == c.eax) {  // 00176630 jnz 0x00176639
        c.eax = 0x7151174u;  // 00176632 mov eax, 0x7151174
        goto loc_001765FC;  // 00176637 jmp 0x001765FC
    }
    c.edx = c.esp + 0xA0u;  // 00176639 lea edx, [esp+0xA0]
    Push(c, 0x825488u);  // 00176640 push 0x825488
    Push(c, c.edx);  // 00176645 push edx
    CallAt(c, 0x0011D890, 0x0017664B);  // 00176646 call 0x0011D890
    c.eax = R32(c.eax);  // 0017664B mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 0017664D mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00176651 add esp, 0x08
    if (c.ecx == c.eax) {  // 00176656 jnz 0x00176672
        Push(c, c.ecx);  // 00176658 push ecx
        c.eax = c.esp;  // 00176659 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0017665B mov [esp+0x18], esp
        W32(c.eax, 0x2710u);  // 0017665F mov dword ptr [eax], 0x2710
        Push(c, c.ecx);  // 00176665 push ecx
        c.ecx = R32(0x922EECu);  // 00176666 mov ecx, [0x00922EEC]
        c.eax = c.esp;  // 0017666C mov eax, esp
        W32(c.eax, c.ecx);  // 0017666E mov [eax], ecx
        goto loc_001766A3;  // 00176670 jmp 0x001766A3
    }
    c.edx = c.esp + 0xA8u;  // 00176672 lea edx, [esp+0xA8]
    Push(c, 0x825478u);  // 00176679 push 0x825478
    Push(c, c.edx);  // 0017667E push edx
    CallAt(c, 0x0011D890, 0x00176684);  // 0017667F call 0x0011D890
    c.eax = R32(c.eax);  // 00176684 mov eax, [eax]
    c.ecx = R32(c.esp + 0x20u);  // 00176686 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0017668A add esp, 0x08
    if (c.ecx != c.eax) goto loc_001766B8;  // 0017668F jnz 0x001766B8
    Push(c, c.ecx);  // 00176691 push ecx
    c.eax = c.esp;  // 00176692 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00176694 mov [esp+0x18], esp
    W32(c.eax, 0x0u);  // 00176698 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 0017669E push ecx
    c.eax = c.esp;  // 0017669F mov eax, esp
    W32(c.eax, c.ebp);  // 001766A1 mov [eax], ebp
loc_001766A3:
    W32(c.esp + 0x1Cu, c.esp);  // 001766A3 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 001766A7 push ecx
    c.eax = c.esp;  // 001766A8 mov eax, esp
    W32(c.eax, c.ebp);  // 001766AA mov [eax], ebp
    W32(c.esp + 0x20u, c.esp);  // 001766AC mov [esp+0x20], esp
    CallAt(c, 0x00124CF0, 0x001766B5);  // 001766B0 call 0x00124CF0
loc_001766B5:
    c.esp = c.esp + 0xCu;  // 001766B5 add esp, 0x0C
loc_001766B8:
    c.eax = c.esp + 0xCCu;  // 001766B8 lea eax, [esp+0xCC]
    Push(c, c.eax);  // 001766BF push eax
    c.ecx = c.esp + 0x14u;  // 001766C0 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001766C4 push ecx
    c.ecx = R32(0x922EE0u);  // 001766C5 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x160u;  // 001766CB add ecx, 0x160
    c.esi = c.esi + 1u;  // 001766D1 inc esi
    c.ebx = c.ebx + 0x28u;  // 001766D2 add ebx, 0x28
    CallAt(c, 0x00180FD0, 0x001766DA);  // 001766D5 call 0x00180FD0
    c.ecx = c.eax;  // 001766DA mov ecx, eax
    CallAt(c, 0x00180890, 0x001766E1);  // 001766DC call 0x00180890
    if (int32_t(c.esi) < int32_t(R32(c.eax + 0x8u))) goto loc_001759A0;  // 001766E4 jl 0x001759A0
    goto loc_001758E0;  // 001766EA jmp 0x001758E0
loc_001766EF:
    c.ecx = c.esp + 0x1Cu;  // 001766EF lea ecx, [esp+0x1C]
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 001766F3 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00176703);  // 001766FE call 0x0011D640
    c.ecx = R32(c.esp + 0xACu);  // 00176703 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 0017670A pop edi
    c.esi = Pop(c);  // 0017670B pop esi
    c.ebp = Pop(c);  // 0017670C pop ebp
    W32(c.fs_base, c.ecx);  // 0017670D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00176714 pop ebx
    c.esp = c.esp + 0xA8u;  // 00176715 add esp, 0xA8
    return Ret(c);  // 0017671B ret
}

// BroScr_AnimLoopGuys (00176720): (the actors, the animation's name, a tag, the ending notify, a node, the entity) an animation looped by a group of actors: the reference place taken, and in a loop one of the animations picked at random (BroScr_PickRandomAnimByAnimname), started on each actor with its notes and face (BroScr_StartAnimFaceWait), and its end waited for, until the notify comes
void BroScr_AnimLoopGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00176720 push 0xFFFFFFFF
    Push(c, 0x36F0AEu);  // 00176722 push 0x36F0AE
    c.eax = R32(c.fs_base);  // 00176727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017672D push eax
    W32(c.fs_base, c.esp);  // 0017672E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xE8u;  // 00176735 sub esp, 0xE8
    Push(c, c.ebx);  // 0017673B push ebx
    Push(c, c.ebp);  // 0017673C push ebp
    Push(c, c.esi);  // 0017673D push esi
    Push(c, c.edi);  // 0017673E push edi
    c.esi = R32(c.esp + 0x10Cu);  // 0017673F mov esi, [esp+0x10C]
    c.eax = R32(c.esi + 0x8u);  // 00176746 mov eax, [esi+0x08]
    ua = c.eax;
    W32(c.esp + 0x100u, 0x0u);  // 0017674B mov dword ptr [esp+0x100], 0x00
    if (int32_t(ua) == 0) {  // 00176756 jnbe 0x00176763
        Push(c, 0x4u);  // 00176758 push 0x04
        Push(c, 0x1u);  // 0017675A push 0x01
        c.ecx = c.esi;  // 0017675C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176763);  // 0017675E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00176763 mov eax, [esi]
    c.eax = R32(c.eax);  // 00176765 mov eax, [eax]
    Push(c, c.ecx);  // 00176767 push ecx
    c.ecx = c.esp;  // 00176768 mov ecx, esp
    W32(c.ecx, c.eax);  // 0017676A mov [ecx], eax
    c.ecx = c.esp + 0x17u;  // 0017676C lea ecx, [esp+0x17]
    W32(c.esp + 0x44u, c.esp);  // 00176770 mov [esp+0x44], esp
    Push(c, c.ecx);  // 00176774 push ecx
    CallAt(c, 0x0012E100, 0x0017677A);  // 00176775 call 0x0012E100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0017677A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0017677C add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 00176781 jnz 0x001767D5
        c.eax = R32(c.esi + 0x8u);  // 00176783 mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 00176788 jnbe 0x00176795
            Push(c, 0x4u);  // 0017678A push 0x04
            Push(c, 0x1u);  // 0017678C push 0x01
            c.ecx = c.esi;  // 0017678E mov ecx, esi
            CallAt(c, 0x00015A90, 0x00176795);  // 00176790 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00176795 mov eax, [esi]
        c.eax = R32(c.eax);  // 00176797 mov eax, [eax]
        Push(c, c.eax);  // 00176799 push eax
        CallAt(c, 0x0011DB20, 0x0017679F);  // 0017679A call 0x0011DB20
        c.edi = c.eax;  // 0017679F mov edi, eax
        c.esp = c.esp + 0x4u;  // 001767A1 add esp, 0x04
        if (c.edi == 0) {  // 001767A6 jnz 0x001767AD
            c.edi = 0x922E94u;  // 001767A8 mov edi, 0x922E94
        }
        Push(c, 0x6F63273u);  // 001767AD push 0x6F63273
        c.ecx = c.edi;  // 001767B2 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001767B9);  // 001767B4 call 0x0011DB70
        if (c.eax == 0) {  // 001767BB jnz 0x001767CF
            c.eax = R32(0x922EC0u);  // 001767BD mov eax, [0x00922EC0]
            Push(c, c.eax);  // 001767C2 push eax
            Push(c, 0x6F63273u);  // 001767C3 push 0x6F63273
            c.ecx = c.edi;  // 001767C8 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x001767CF);  // 001767CA call 0x0011EA10
        }
        W32(c.eax, 0x0u);  // 001767CF mov dword ptr [eax], 0x00
    }
    c.eax = R32(c.esi + 0x8u);  // 001767D5 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 001767DA jnbe 0x001767E7
        Push(c, 0x4u);  // 001767DC push 0x04
        Push(c, 0x1u);  // 001767DE push 0x01
        c.ecx = c.esi;  // 001767E0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001767E7);  // 001767E2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001767E7 mov eax, [esi]
    c.edi = R32(c.eax);  // 001767E9 mov edi, [eax]
    Push(c, 0x10u);  // 001767EB push 0x10
    CallAt(c, R32(0x922928u), 0x001767F3);  // 001767ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001767F3 add esp, 0x04
    if (c.eax != 0) {  // 001767F8 jz 0x00176816
        c.edx = R32(c.esp + 0x110u);  // 001767FA mov edx, [esp+0x110]
        W32(c.eax, 0x7F4B00u);  // 00176801 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x12F3B0u);  // 00176807 mov dword ptr [eax+0x04], 0x12F3B0
        W32(c.eax + 0x8u, c.edi);  // 0017680E mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.edx);  // 00176811 mov [eax+0x0C], edx
        goto loc_00176818;  // 00176814 jmp 0x00176818
    }
    c.eax = 0u;  // 00176816 xor eax, eax
loc_00176818:
    Push(c, 0x0u);  // 00176818 push 0x00
    Push(c, c.eax);  // 0017681A push eax
    Push(c, c.edi);  // 0017681B push edi
    Push(c, 0x0u);  // 0017681C push 0x00
    Push(c, 0x0u);  // 0017681E push 0x00
    Push(c, 0x0u);  // 00176820 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00176828);  // 00176822 call [0x0092216C]
    c.ebx = R32(c.esp + 0x130u);  // 00176828 mov ebx, [esp+0x130]
    c.eax = R32(0x922EB4u);  // 0017682F mov eax, [0x00922EB4]
    c.edi = R32(c.esp + 0x120u);  // 00176834 mov edi, [esp+0x120]
    c.esp = c.esp + 0x18u;  // 0017683B add esp, 0x18
    if (c.ebx == c.eax) goto loc_001768A4;  // 00176840 jz 0x001768A4
    c.eax = R32(c.edi);  // 00176842 mov eax, [edi]
    Push(c, c.ebx);  // 00176844 push ebx
    Push(c, c.eax);  // 00176845 push eax
    CallAt(c, R32(0x922188u), 0x0017684C);  // 00176846 call [0x00922188]
    c.eax = R32(c.esi + 0x8u);  // 0017684C mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 0017684F add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 00176854 jnbe 0x00176861
        Push(c, 0x4u);  // 00176856 push 0x04
        Push(c, 0x1u);  // 00176858 push 0x01
        c.ecx = c.esi;  // 0017685A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176861);  // 0017685C call 0x00015A90
    }
    c.ebp = R32(c.esi);  // 00176861 mov ebp, [esi]
    c.edi = R32(c.edi);  // 00176863 mov edi, [edi]
    Push(c, 0x14u);  // 00176865 push 0x14
    CallAt(c, R32(0x922928u), 0x0017686D);  // 00176867 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017686D add esp, 0x04
    if (c.eax != 0) {  // 00176872 jz 0x0017688F
        W32(c.eax, 0x7F4A88u);  // 00176874 mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x12F460u);  // 0017687A mov dword ptr [eax+0x04], 0x12F460
        W32(c.eax + 0x8u, c.edi);  // 00176881 mov [eax+0x08], edi
        c.ecx = R32(c.ebp);  // 00176884 mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 00176887 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebx);  // 0017688A mov [eax+0x10], ebx
        goto loc_00176891;  // 0017688D jmp 0x00176891
    }
    c.eax = 0u;  // 0017688F xor eax, eax
loc_00176891:
    Push(c, 0x0u);  // 00176891 push 0x00
    Push(c, c.eax);  // 00176893 push eax
    Push(c, c.edi);  // 00176894 push edi
    Push(c, 0x0u);  // 00176895 push 0x00
    Push(c, 0x0u);  // 00176897 push 0x00
    Push(c, 0x0u);  // 00176899 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001768A1);  // 0017689B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001768A1 add esp, 0x18
loc_001768A4:
    c.eax = R32(c.esp + 0x114u);  // 001768A4 mov eax, [esp+0x114]
    ua = c.eax;
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 001768AD mov byte ptr [esp+0x34], 0x00
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 001768B2 mov byte ptr [esp+0x38], 0x00
    if (ua == 0) goto loc_001768D8;  // 001768B7 jz 0x001768D8
    c.edx = R32(c.esp + 0x128u);  // 001768B9 mov edx, [esp+0x128]
    Push(c, c.edx);  // 001768C0 push edx
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001768C1 mov byte ptr [esp+0x38], 0x01
    CallAt(c, R32(0x922214u), 0x001768CC);  // 001768C6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001768CC add esp, 0x04
    if (c.eax == 0) goto loc_001768D8;  // 001768D1 jz 0x001768D8
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 001768D3 mov byte ptr [esp+0x38], 0x01
loc_001768D8:
    W32(c.esp + 0x30u, 0x0u);  // 001768D8 mov dword ptr [esp+0x30], 0x00
loc_001768E0:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x34u)));  // 001768E0 mov al, byte ptr [esp+0x34]
    if ((c.eax & 0xFF) == 0) goto loc_00176A5E;  // 001768E6 jz 0x00176A5E
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 001768EC mov al, byte ptr [esp+0x38]
    ua = (c.eax & 0xFF);
    LoadSS(c, 0, R32(0x922EB8u));  // 001768F2 movss xmm0, dword ptr [0x00922EB8]
    if (ua != 0) {  // 001768FA jz 0x001769A2
        c.edi = R32(c.esp + 0x128u);  // 00176900 mov edi, [esp+0x128]
        c.eax = c.esp + 0x114u;  // 00176907 lea eax, [esp+0x114]
        Push(c, c.eax);  // 0017690E push eax
        c.ecx = c.esp + 0x50u;  // 0017690F lea ecx, [esp+0x50]
        Push(c, c.ecx);  // 00176913 push ecx
        Push(c, c.edi);  // 00176914 push edi
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00176915 movss [esp+0x58], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0017691B movss [esp+0x5C], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00176921 movss [esp+0x60], xmm0
        CallAt(c, R32(0x92261Cu), 0x0017692D);  // 00176927 call [0x0092261C]
        c.edx = R32(c.esp + 0x58u);  // 0017692D mov edx, [esp+0x58]
        c.eax = R32(c.esp + 0x5Cu);  // 00176931 mov eax, [esp+0x5C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00176935 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x60u);  // 0017693D mov ecx, [esp+0x60]
        W32(c.esp + 0x128u, c.edx);  // 00176941 mov [esp+0x128], edx
        c.edx = c.esp + 0x120u;  // 00176948 lea edx, [esp+0x120]
        W32(c.esp + 0x12Cu, c.eax);  // 0017694F mov [esp+0x12C], eax
        Push(c, c.edx);  // 00176956 push edx
        c.eax = c.esp + 0x68u;  // 00176957 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0017695B push eax
        Push(c, c.edi);  // 0017695C push edi
        W32(c.esp + 0x13Cu, c.ecx);  // 0017695D mov [esp+0x13C], ecx
        W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00176964 movss [esp+0x70], xmm0
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0017696A movss [esp+0x74], xmm0
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00176970 movss [esp+0x78], xmm0
        CallAt(c, R32(0x922620u), 0x0017697C);  // 00176976 call [0x00922620]
        c.ecx = R32(c.esp + 0x70u);  // 0017697C mov ecx, [esp+0x70]
        c.edx = R32(c.esp + 0x74u);  // 00176980 mov edx, [esp+0x74]
        c.eax = R32(c.esp + 0x78u);  // 00176984 mov eax, [esp+0x78]
        W32(c.esp + 0x148u, c.ecx);  // 00176988 mov [esp+0x148], ecx
        W32(c.esp + 0x14Cu, c.edx);  // 0017698F mov [esp+0x14C], edx
        W32(c.esp + 0x150u, c.eax);  // 00176996 mov [esp+0x150], eax
        goto loc_00176A5B;  // 0017699D jmp 0x00176A5B
    }
    c.edi = R32(c.esp + 0x108u);  // 001769A2 mov edi, [esp+0x108]
    c.eax = R32(c.edi);  // 001769A9 mov eax, [edi]
    c.ecx = c.esp + 0x114u;  // 001769AB lea ecx, [esp+0x114]
    Push(c, c.ecx);  // 001769B2 push ecx
    c.edx = c.esp + 0x74u;  // 001769B3 lea edx, [esp+0x74]
    Push(c, c.edx);  // 001769B7 push edx
    Push(c, c.eax);  // 001769B8 push eax
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001769B9 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 001769BF movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 001769C8 movss [esp+0x84], xmm0
    CallAt(c, R32(0x92261Cu), 0x001769D7);  // 001769D1 call [0x0092261C]
    c.ecx = R32(c.esp + 0x80u);  // 001769D7 mov ecx, [esp+0x80]
    c.edx = R32(c.esp + 0x84u);  // 001769DE mov edx, [esp+0x84]
    c.eax = R32(c.esp + 0x7Cu);  // 001769E5 mov eax, [esp+0x7C]
    LoadSS(c, 0, R32(0x922EB8u));  // 001769E9 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x12Cu, c.ecx);  // 001769F1 mov [esp+0x12C], ecx
    c.ecx = c.esp + 0x120u;  // 001769F8 lea ecx, [esp+0x120]
    W32(c.esp + 0x130u, c.edx);  // 001769FF mov [esp+0x130], edx
    Push(c, c.ecx);  // 00176A06 push ecx
    c.edx = c.esp + 0x74u;  // 00176A07 lea edx, [esp+0x74]
    W32(c.esp + 0x12Cu, c.eax);  // 00176A0B mov [esp+0x12C], eax
    c.eax = R32(c.edi);  // 00176A12 mov eax, [edi]
    Push(c, c.edx);  // 00176A14 push edx
    Push(c, c.eax);  // 00176A15 push eax
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00176A16 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00176A1C movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00176A25 movss [esp+0x84], xmm0
    CallAt(c, R32(0x922620u), 0x00176A34);  // 00176A2E call [0x00922620]
    c.eax = R32(c.esp + 0x7Cu);  // 00176A34 mov eax, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 00176A38 mov ecx, [esp+0x80]
    c.edx = R32(c.esp + 0x84u);  // 00176A3F mov edx, [esp+0x84]
    W32(c.esp + 0x148u, c.eax);  // 00176A46 mov [esp+0x148], eax
    W32(c.esp + 0x14Cu, c.ecx);  // 00176A4D mov [esp+0x14C], ecx
    W32(c.esp + 0x150u, c.edx);  // 00176A54 mov [esp+0x150], edx
loc_00176A5B:
    c.esp = c.esp + 0x18u;  // 00176A5B add esp, 0x18
loc_00176A5E:
    c.ebp = R32(c.esp + 0x110u);  // 00176A5E mov ebp, [esp+0x110]
    Push(c, c.ebp);  // 00176A65 push ebp
    c.esp = c.esp - 0xCu;  // 00176A66 sub esp, 0x0C
    c.ecx = c.esp;  // 00176A69 mov ecx, esp
    c.ebx = 0u;  // 00176A6B xor ebx, ebx
    W32(c.esp + 0x30u, c.esp);  // 00176A6D mov [esp+0x30], esp
    Push(c, c.esi);  // 00176A71 push esi
    W32(c.ecx, c.ebx);  // 00176A72 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00176A74 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00176A77 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00176A7F);  // 00176A7A call 0x0045C270
    c.eax = c.esp + 0xB4u;  // 00176A7F lea eax, [esp+0xB4]
    Push(c, c.eax);  // 00176A86 push eax
    CallAt(c, 0x00168590, 0x00176A8C);  // 00176A87 call 0x00168590
    c.eax = R32(c.eax);  // 00176A8C mov eax, [eax]
    c.edi = R32(c.esp + 0x44u);  // 00176A8E mov edi, [esp+0x44]
    c.esp = c.esp + 0x14u;  // 00176A92 add esp, 0x14
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 00176A97 mov [esp+0x14], eax
    if (ua != ub) goto loc_00176AD6;  // 00176A9B jnz 0x00176AD6
    // 00176A9D lea ecx, [ecx] (filler)
loc_00176AA0:
    if (c.eax != c.ebx) {  // 00176AA2 jz 0x00176AD2
        Push(c, c.ebp);  // 00176AA4 push ebp
        c.esp = c.esp - 0xCu;  // 00176AA5 sub esp, 0x0C
        c.ecx = c.esp;  // 00176AA8 mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 00176AAA mov [esp+0x30], esp
        Push(c, c.esi);  // 00176AAE push esi
        W32(c.ecx, c.ebx);  // 00176AAF mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 00176AB1 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 00176AB4 mov [ecx+0x08], ebx
        CallAt(c, 0x0045C270, 0x00176ABC);  // 00176AB7 call 0x0045C270
        c.ecx = c.esp + 0xBCu;  // 00176ABC lea ecx, [esp+0xBC]
        Push(c, c.ecx);  // 00176AC3 push ecx
        CallAt(c, 0x00168590, 0x00176AC9);  // 00176AC4 call 0x00168590
        c.eax = R32(c.eax);  // 00176AC9 mov eax, [eax]
        c.esp = c.esp + 0x14u;  // 00176ACB add esp, 0x14
        if (c.eax == c.edi) goto loc_00176AA0;  // 00176AD0 jz 0x00176AA0
    }
    W32(c.esp + 0x14u, c.eax);  // 00176AD2 mov [esp+0x14], eax
loc_00176AD6:
    W32(c.esp + 0x30u, c.eax);  // 00176AD6 mov [esp+0x30], eax
    c.eax = c.eax | 0xFFFFFFFFu;  // 00176ADA or eax, 0xFFFFFFFF
    W32(c.esp + 0x20u, c.eax);  // 00176ADD mov [esp+0x20], eax
    W32(c.esp + 0x24u, c.eax);  // 00176AE1 mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x8u);  // 00176AE5 mov eax, [esi+0x08]
    c.edx = 0u;  // 00176AE8 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00176AEC setnle dl
    c.eax = c.edx;  // 00176AEF mov eax, edx
    if (c.eax == c.ebx) goto loc_001768E0;  // 00176AF3 jz 0x001768E0
    W32(c.esp + 0x1Cu, c.ebx);  // 00176AF9 mov [esp+0x1C], ebx
    c.ebp = 0x1u;  // 00176AFD mov ebp, 0x01
loc_00176B02:
    Push(c, 0x0u);  // 00176B02 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 00176B04 lea ecx, [esp+0x2C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00176B08 mov byte ptr [esp+0x40], 0x00
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00176B0D mov byte ptr [esp+0x4C], 0x00
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00176B12 mov byte ptr [esp+0x48], 0x00
    W32(c.esp + 0x30u, 0x0u);  // 00176B17 mov dword ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D5D0, 0x00176B24);  // 00176B1F call 0x0011D5D0
    c.eax = R32(c.esi + 0x8u);  // 00176B24 mov eax, [esi+0x08]
    c.edi = c.ebp - 0x1u;  // 00176B27 lea edi, [ebp-0x01]
    ua = c.edi; ub = c.eax;
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00176B2C mov byte ptr [esp+0x100], 0x01
    if (ua >= ub) {  // 00176B34 jb 0x00176B42
        c.eax = c.ebp + 0x3u;  // 00176B36 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00176B39 push eax
        Push(c, c.ebp);  // 00176B3A push ebp
        c.ecx = c.esi;  // 00176B3B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176B42);  // 00176B3D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00176B42 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00176B44 add eax, ebx
    c.eax = R32(c.eax);  // 00176B46 mov eax, [eax]
    Push(c, c.eax);  // 00176B48 push eax
    CallAt(c, R32(0x92221Cu), 0x00176B4F);  // 00176B49 call [0x0092221C]
    c.esp = c.esp + 0x4u;  // 00176B4F add esp, 0x04
    if (c.eax != 0) {  // 00176B54 jz 0x00176B7F
        if (c.edi >= R32(c.esi + 0x8u)) {  // 00176B59 jb 0x00176B67
            c.ecx = c.ebp + 0x3u;  // 00176B5B lea ecx, [ebp+0x03]
            Push(c, c.ecx);  // 00176B5E push ecx
            Push(c, c.ebp);  // 00176B5F push ebp
            c.ecx = c.esi;  // 00176B60 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00176B67);  // 00176B62 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 00176B67 mov eax, [esi]
        c.eax = c.eax + c.ebx;  // 00176B69 add eax, ebx
        c.eax = R32(c.eax);  // 00176B6B mov eax, [eax]
        Push(c, c.eax);  // 00176B6D push eax
        CallAt(c, R32(0x922210u), 0x00176B74);  // 00176B6E call [0x00922210]
        c.esp = c.esp + 0x4u;  // 00176B74 add esp, 0x04
        if (c.eax == 0) goto loc_00177408;  // 00176B79 jz 0x00177408
    }
    if (c.edi >= R32(c.esi + 0x8u)) {  // 00176B82 jb 0x00176B90
        c.edx = c.ebp + 0x3u;  // 00176B84 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00176B87 push edx
        Push(c, c.ebp);  // 00176B88 push ebp
        c.ecx = c.esi;  // 00176B89 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176B90);  // 00176B8B call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00176B90 mov ecx, [esi]
    c.eax = c.esp + 0x90u;  // 00176B92 lea eax, [esp+0x90]
    c.ecx = c.ecx + c.ebx;  // 00176B99 add ecx, ebx
    Push(c, c.eax);  // 00176B9B push eax
    CallAt(c, 0x0011A170, 0x00176BA1);  // 00176B9C call 0x0011A170
    c.ecx = c.esp + 0x110u;  // 00176BA1 lea ecx, [esp+0x110]
    Push(c, c.ecx);  // 00176BA8 push ecx
    Push(c, c.eax);  // 00176BA9 push eax
    c.edx = c.esp + 0xA0u;  // 00176BAA lea edx, [esp+0xA0]
    Push(c, c.edx);  // 00176BB1 push edx
    W8(c.esp + 0x10Cu, uint8_t(0x2u));  // 00176BB2 mov byte ptr [esp+0x10C], 0x02
    CallAt(c, 0x0011D8B0, 0x00176BBF);  // 00176BBA call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00176BBF mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00176BC5 add esp, 0x08
    Push(c, c.eax);  // 00176BC8 push eax
    c.ecx = c.ecx + 0x5B0u;  // 00176BC9 add ecx, 0x5B0
    CallAt(c, 0x00464380, 0x00176BD4);  // 00176BCF call 0x00464380
    c.ecx = c.eax;  // 00176BD4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00176BDB);  // 00176BD6 call 0x004612F0
    c.edi = c.eax;  // 00176BDB mov edi, eax
    c.eax = R32(c.esp + 0x14u);  // 00176BDD mov eax, [esp+0x14]
    if (c.eax >= R32(c.edi + 0x8u)) {  // 00176BE4 jb 0x00176BF3
        c.ecx = c.eax + 0x4u;  // 00176BE6 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00176BE9 push ecx
        c.eax = c.eax + 1u;  // 00176BEA inc eax
        Push(c, c.eax);  // 00176BEB push eax
        c.ecx = c.edi;  // 00176BEC mov ecx, edi
        CallAt(c, 0x0045D480, 0x00176BF3);  // 00176BEE call 0x0045D480
    }
    c.ecx = R32(c.esp + 0x14u);  // 00176BF3 mov ecx, [esp+0x14]
    c.eax = R32(c.edi);  // 00176BF7 mov eax, [edi]
    c.ecx = c.ecx << 2u;  // 00176BF9 shl ecx, 0x02
    c.eax = c.eax + c.ecx;  // 00176BFC add eax, ecx
    W32(c.esp + 0x18u, c.ecx);  // 00176BFE mov [esp+0x18], ecx
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x90u;  // 00176C05 lea ecx, [esp+0x90]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00176C0C setnz byte ptr [esp+0x13]
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00176C11 mov byte ptr [esp+0x100], 0x01
    CallAt(c, 0x0011D640, 0x00176C1E);  // 00176C19 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00176C1E mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00176C24 jz 0x00176CCB
        c.ecx = R32(c.esi + 0x8u);  // 00176C2A mov ecx, [esi+0x08]
        c.eax = c.ebp - 0x1u;  // 00176C2D lea eax, [ebp-0x01]
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00176C32 mov byte ptr [esp+0x3C], 0x01
        if (ua >= ub) {  // 00176C37 jb 0x00176C45
            c.edx = c.ebp + 0x3u;  // 00176C39 lea edx, [ebp+0x03]
            Push(c, c.edx);  // 00176C3C push edx
            Push(c, c.ebp);  // 00176C3D push ebp
            c.ecx = c.esi;  // 00176C3E mov ecx, esi
            CallAt(c, 0x00015A90, 0x00176C45);  // 00176C40 call 0x00015A90
        }
        c.ecx = R32(c.esi);  // 00176C45 mov ecx, [esi]
        c.eax = c.esp + 0x8Cu;  // 00176C47 lea eax, [esp+0x8C]
        c.ecx = c.ecx + c.ebx;  // 00176C4E add ecx, ebx
        Push(c, c.eax);  // 00176C50 push eax
        CallAt(c, 0x0011A170, 0x00176C56);  // 00176C51 call 0x0011A170
        c.ecx = c.esp + 0x110u;  // 00176C56 lea ecx, [esp+0x110]
        Push(c, c.ecx);  // 00176C5D push ecx
        Push(c, c.eax);  // 00176C5E push eax
        c.edx = c.esp + 0xA8u;  // 00176C5F lea edx, [esp+0xA8]
        Push(c, c.edx);  // 00176C66 push edx
        W8(c.esp + 0x10Cu, uint8_t(0x3u));  // 00176C67 mov byte ptr [esp+0x10C], 0x03
        CallAt(c, 0x0011D8B0, 0x00176C74);  // 00176C6F call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 00176C74 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00176C7A add esp, 0x08
        Push(c, c.eax);  // 00176C7D push eax
        c.ecx = c.ecx + 0x5B0u;  // 00176C7E add ecx, 0x5B0
        CallAt(c, 0x00464380, 0x00176C89);  // 00176C84 call 0x00464380
        c.ecx = c.eax;  // 00176C89 mov ecx, eax
        CallAt(c, 0x004612F0, 0x00176C90);  // 00176C8B call 0x004612F0
        c.edi = c.eax;  // 00176C90 mov edi, eax
        c.eax = R32(c.esp + 0x14u);  // 00176C92 mov eax, [esp+0x14]
        if (c.eax >= R32(c.edi + 0x8u)) {  // 00176C99 jb 0x00176CA8
            c.ecx = c.eax + 0x4u;  // 00176C9B lea ecx, [eax+0x04]
            Push(c, c.ecx);  // 00176C9E push ecx
            c.eax = c.eax + 1u;  // 00176C9F inc eax
            Push(c, c.eax);  // 00176CA0 push eax
            c.ecx = c.edi;  // 00176CA1 mov ecx, edi
            CallAt(c, 0x0045D480, 0x00176CA8);  // 00176CA3 call 0x0045D480
        }
        c.eax = R32(c.edi);  // 00176CA8 mov eax, [edi]
        c.ecx = R32(c.esp + 0x18u);  // 00176CAA mov ecx, [esp+0x18]
        c.edx = R32(c.eax + c.ecx * 1);  // 00176CAE mov edx, [eax+ecx*1]
        c.eax = c.eax + c.ecx;  // 00176CB1 add eax, ecx
        c.ecx = c.esp + 0x8Cu;  // 00176CB3 lea ecx, [esp+0x8C]
        W32(c.esp + 0x2Cu, c.edx);  // 00176CBA mov [esp+0x2C], edx
        W8(c.esp + 0x100u, uint8_t(0x1u));  // 00176CBE mov byte ptr [esp+0x100], 0x01
        CallAt(c, 0x0011D640, 0x00176CCB);  // 00176CC6 call 0x0011D640
    }
    c.ecx = R32(c.esi + 0x8u);  // 00176CCB mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00176CCE lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00176CD3 jb 0x00176CE1
        c.eax = c.ebp + 0x3u;  // 00176CD5 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00176CD8 push eax
        Push(c, c.ebp);  // 00176CD9 push ebp
        c.ecx = c.esi;  // 00176CDA mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176CE1);  // 00176CDC call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00176CE1 mov ecx, [esi]
    c.edx = c.esp + 0x80u;  // 00176CE3 lea edx, [esp+0x80]
    c.ecx = c.ecx + c.ebx;  // 00176CEA add ecx, ebx
    Push(c, c.edx);  // 00176CEC push edx
    CallAt(c, 0x0011A170, 0x00176CF2);  // 00176CED call 0x0011A170
    c.ecx = c.esp + 0x110u;  // 00176CF2 lea ecx, [esp+0x110]
    Push(c, c.ecx);  // 00176CF9 push ecx
    Push(c, c.eax);  // 00176CFA push eax
    c.edx = c.esp + 0xB0u;  // 00176CFB lea edx, [esp+0xB0]
    Push(c, c.edx);  // 00176D02 push edx
    W8(c.esp + 0x10Cu, uint8_t(0x4u));  // 00176D03 mov byte ptr [esp+0x10C], 0x04
    CallAt(c, 0x0011D8B0, 0x00176D10);  // 00176D0B call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00176D10 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00176D16 add esp, 0x08
    Push(c, c.eax);  // 00176D19 push eax
    c.ecx = c.ecx + 0x634u;  // 00176D1A add ecx, 0x634
    CallAt(c, 0x0078E280, 0x00176D25);  // 00176D20 call 0x0078E280
    c.ecx = c.eax;  // 00176D25 mov ecx, eax
    CallAt(c, 0x0078D350, 0x00176D2C);  // 00176D27 call 0x0078D350
    c.edi = c.eax;  // 00176D2C mov edi, eax
    c.eax = R32(c.esp + 0x14u);  // 00176D2E mov eax, [esp+0x14]
    if (c.eax >= R32(c.edi + 0x8u)) {  // 00176D35 jb 0x00176D44
        c.ecx = c.eax + 0x4u;  // 00176D37 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00176D3A push ecx
        c.eax = c.eax + 1u;  // 00176D3B inc eax
        Push(c, c.eax);  // 00176D3C push eax
        c.ecx = c.edi;  // 00176D3D mov ecx, edi
        CallAt(c, 0x0045C2E0, 0x00176D44);  // 00176D3F call 0x0045C2E0
    }
    c.eax = R32(c.edi);  // 00176D44 mov eax, [edi]
    c.eax = c.eax + R32(c.esp + 0x18u);  // 00176D46 add eax, [esp+0x18]
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x80u;  // 00176D4D lea ecx, [esp+0x80]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00176D54 setnz byte ptr [esp+0x13]
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00176D59 mov byte ptr [esp+0x100], 0x01
    CallAt(c, 0x0011D640, 0x00176D66);  // 00176D61 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00176D66 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00176D6C jz 0x00176E14
        c.ecx = R32(c.esi + 0x8u);  // 00176D72 mov ecx, [esi+0x08]
        c.eax = c.ebp - 0x1u;  // 00176D75 lea eax, [ebp-0x01]
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0x48u, uint8_t(0x1u));  // 00176D7A mov byte ptr [esp+0x48], 0x01
        if (ua >= ub) {  // 00176D7F jb 0x00176D8D
            c.edx = c.ebp + 0x3u;  // 00176D81 lea edx, [ebp+0x03]
            Push(c, c.edx);  // 00176D84 push edx
            Push(c, c.ebp);  // 00176D85 push ebp
            c.ecx = c.esi;  // 00176D86 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00176D8D);  // 00176D88 call 0x00015A90
        }
        c.ecx = R32(c.esi);  // 00176D8D mov ecx, [esi]
        c.eax = c.esp + 0x88u;  // 00176D8F lea eax, [esp+0x88]
        c.ecx = c.ecx + c.ebx;  // 00176D96 add ecx, ebx
        Push(c, c.eax);  // 00176D98 push eax
        CallAt(c, 0x0011A170, 0x00176D9E);  // 00176D99 call 0x0011A170
        c.ecx = c.esp + 0x110u;  // 00176D9E lea ecx, [esp+0x110]
        Push(c, c.ecx);  // 00176DA5 push ecx
        Push(c, c.eax);  // 00176DA6 push eax
        c.edx = c.esp + 0xA4u;  // 00176DA7 lea edx, [esp+0xA4]
        Push(c, c.edx);  // 00176DAE push edx
        W8(c.esp + 0x10Cu, uint8_t(0x5u));  // 00176DAF mov byte ptr [esp+0x10C], 0x05
        CallAt(c, 0x0011D8B0, 0x00176DBC);  // 00176DB7 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 00176DBC mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00176DC2 add esp, 0x08
        Push(c, c.eax);  // 00176DC5 push eax
        c.ecx = c.ecx + 0x634u;  // 00176DC6 add ecx, 0x634
        CallAt(c, 0x0078E280, 0x00176DD1);  // 00176DCC call 0x0078E280
        c.ecx = c.eax;  // 00176DD1 mov ecx, eax
        CallAt(c, 0x0078D350, 0x00176DD8);  // 00176DD3 call 0x0078D350
        c.edi = c.eax;  // 00176DD8 mov edi, eax
        c.eax = R32(c.esp + 0x14u);  // 00176DDA mov eax, [esp+0x14]
        if (c.eax >= R32(c.edi + 0x8u)) {  // 00176DE1 jb 0x00176DF0
            c.ecx = c.eax + 0x4u;  // 00176DE3 lea ecx, [eax+0x04]
            Push(c, c.ecx);  // 00176DE6 push ecx
            c.eax = c.eax + 1u;  // 00176DE7 inc eax
            Push(c, c.eax);  // 00176DE8 push eax
            c.ecx = c.edi;  // 00176DE9 mov ecx, edi
            CallAt(c, 0x0045C2E0, 0x00176DF0);  // 00176DEB call 0x0045C2E0
        }
        c.eax = R32(c.edi);  // 00176DF0 mov eax, [edi]
        c.eax = c.eax + R32(c.esp + 0x18u);  // 00176DF2 add eax, [esp+0x18]
        Push(c, c.eax);  // 00176DF6 push eax
        c.ecx = c.esp + 0x2Cu;  // 00176DF7 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011D600, 0x00176E00);  // 00176DFB call 0x0011D600
        c.ecx = c.esp + 0x88u;  // 00176E00 lea ecx, [esp+0x88]
        W8(c.esp + 0x100u, uint8_t(0x1u));  // 00176E07 mov byte ptr [esp+0x100], 0x01
        CallAt(c, 0x0011D640, 0x00176E14);  // 00176E0F call 0x0011D640
    }
    c.ecx = R32(c.esi + 0x8u);  // 00176E14 mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00176E17 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00176E1C jb 0x00176E2A
        c.edx = c.ebp + 0x3u;  // 00176E1E lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00176E21 push edx
        Push(c, c.ebp);  // 00176E22 push ebp
        c.ecx = c.esi;  // 00176E23 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176E2A);  // 00176E25 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00176E2A mov ecx, [esi]
    c.eax = c.esp + 0x7Cu;  // 00176E2C lea eax, [esp+0x7C]
    c.ecx = c.ecx + c.ebx;  // 00176E30 add ecx, ebx
    Push(c, c.eax);  // 00176E32 push eax
    CallAt(c, 0x0011A170, 0x00176E38);  // 00176E33 call 0x0011A170
    c.ecx = c.esp + 0x110u;  // 00176E38 lea ecx, [esp+0x110]
    Push(c, c.ecx);  // 00176E3F push ecx
    Push(c, c.eax);  // 00176E40 push eax
    c.edx = c.esp + 0xB8u;  // 00176E41 lea edx, [esp+0xB8]
    Push(c, c.edx);  // 00176E48 push edx
    W8(c.esp + 0x10Cu, uint8_t(0x6u));  // 00176E49 mov byte ptr [esp+0x10C], 0x06
    CallAt(c, 0x0011D8B0, 0x00176E56);  // 00176E51 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00176E56 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00176E5C add esp, 0x08
    Push(c, c.eax);  // 00176E5F push eax
    c.ecx = c.ecx + 0x744u;  // 00176E60 add ecx, 0x744
    CallAt(c, 0x00464380, 0x00176E6B);  // 00176E66 call 0x00464380
    c.ecx = c.eax;  // 00176E6B mov ecx, eax
    CallAt(c, 0x004612F0, 0x00176E72);  // 00176E6D call 0x004612F0
    c.edi = c.eax;  // 00176E72 mov edi, eax
    c.eax = R32(c.esp + 0x14u);  // 00176E74 mov eax, [esp+0x14]
    if (c.eax >= R32(c.edi + 0x8u)) {  // 00176E7B jb 0x00176E8A
        c.ecx = c.eax + 0x4u;  // 00176E7D lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00176E80 push ecx
        c.eax = c.eax + 1u;  // 00176E81 inc eax
        Push(c, c.eax);  // 00176E82 push eax
        c.ecx = c.edi;  // 00176E83 mov ecx, edi
        CallAt(c, 0x0045D480, 0x00176E8A);  // 00176E85 call 0x0045D480
    }
    c.eax = R32(c.edi);  // 00176E8A mov eax, [edi]
    c.eax = c.eax + R32(c.esp + 0x18u);  // 00176E8C add eax, [esp+0x18]
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x7Cu;  // 00176E93 lea ecx, [esp+0x7C]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00176E97 setnz byte ptr [esp+0x13]
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00176E9C mov byte ptr [esp+0x100], 0x01
    CallAt(c, 0x0011D640, 0x00176EA9);  // 00176EA4 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00176EA9 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_001771EC;  // 00176EAF jz 0x001771EC
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12Cu)));  // 00176EB5 mov al, byte ptr [esp+0x12C]
    ua = (c.eax & 0xFF); ub = uint32_t(R8(0x922ED0u));
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 00176EC2 mov byte ptr [esp+0x44], 0x01
    if (ua == ub) goto loc_00176F69;  // 00176EC7 jz 0x00176F69
    if ((c.eax & 0xFF) == 0) goto loc_00176F69;  // 00176ECF jz 0x00176F69
    c.eax = R32(c.esi + 0x8u);  // 00176ED5 mov eax, [esi+0x08]
    c.edi = c.ebp - 0x1u;  // 00176ED8 lea edi, [ebp-0x01]
    if (c.edi >= c.eax) {  // 00176EDD jb 0x00176EEB
        c.edx = c.ebp + 0x3u;  // 00176EDF lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00176EE2 push edx
        Push(c, c.ebp);  // 00176EE3 push ebp
        c.ecx = c.esi;  // 00176EE4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176EEB);  // 00176EE6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00176EEB mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00176EED add eax, ebx
    c.eax = R32(c.eax);  // 00176EEF mov eax, [eax]
    Push(c, c.eax);  // 00176EF1 push eax
    c.ecx = c.esp + 0xE4u;  // 00176EF2 lea ecx, [esp+0xE4]
    Push(c, c.ecx);  // 00176EF9 push ecx
    CallAt(c, R32(0x922B20u), 0x00176F00);  // 00176EFA call [0x00922B20]
    c.edx = R32(c.eax);  // 00176F00 mov edx, [eax]
    W32(c.esp + 0x124u, c.edx);  // 00176F02 mov [esp+0x124], edx
    c.ecx = R32(c.eax + 0x4u);  // 00176F09 mov ecx, [eax+0x04]
    W32(c.esp + 0x128u, c.ecx);  // 00176F0C mov [esp+0x128], ecx
    c.edx = R32(c.eax + 0x8u);  // 00176F13 mov edx, [eax+0x08]
    c.eax = R32(c.esi + 0x8u);  // 00176F16 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 00176F19 add esp, 0x08
    ua = c.edi; ub = c.eax;
    W32(c.esp + 0x124u, c.edx);  // 00176F1E mov [esp+0x124], edx
    if (ua >= ub) {  // 00176F25 jb 0x00176F33
        c.eax = c.ebp + 0x3u;  // 00176F27 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00176F2A push eax
        Push(c, c.ebp);  // 00176F2B push ebp
        c.ecx = c.esi;  // 00176F2C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176F33);  // 00176F2E call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00176F33 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00176F35 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00176F38 add eax, ebx
    Push(c, c.ecx);  // 00176F3A push ecx
    c.edx = c.esp + 0xF0u;  // 00176F3B lea edx, [esp+0xF0]
    Push(c, c.edx);  // 00176F42 push edx
    CallAt(c, R32(0x922BA0u), 0x00176F49);  // 00176F43 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00176F49 mov ecx, [eax]
    W32(c.esp + 0x138u, c.ecx);  // 00176F4B mov [esp+0x138], ecx
    c.edx = R32(c.eax + 0x4u);  // 00176F52 mov edx, [eax+0x04]
    W32(c.esp + 0x13Cu, c.edx);  // 00176F55 mov [esp+0x13C], edx
    c.eax = R32(c.eax + 0x8u);  // 00176F5C mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00176F5F add esp, 0x08
    W32(c.esp + 0x138u, c.eax);  // 00176F62 mov [esp+0x138], eax
loc_00176F69:
    c.ecx = R32(c.esi + 0x8u);  // 00176F69 mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00176F6C lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00176F71 jb 0x00176F7F
        c.ecx = c.ebp + 0x3u;  // 00176F73 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 00176F76 push ecx
        Push(c, c.ebp);  // 00176F77 push ebp
        c.ecx = c.esi;  // 00176F78 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00176F7F);  // 00176F7A call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00176F7F mov ecx, [esi]
    c.edx = c.esp + 0x84u;  // 00176F81 lea edx, [esp+0x84]
    c.ecx = c.ecx + c.ebx;  // 00176F88 add ecx, ebx
    Push(c, c.edx);  // 00176F8A push edx
    CallAt(c, 0x0011A170, 0x00176F90);  // 00176F8B call 0x0011A170
    c.ecx = c.esp + 0x110u;  // 00176F90 lea ecx, [esp+0x110]
    Push(c, c.ecx);  // 00176F97 push ecx
    Push(c, c.eax);  // 00176F98 push eax
    c.edx = c.esp + 0x9Cu;  // 00176F99 lea edx, [esp+0x9C]
    Push(c, c.edx);  // 00176FA0 push edx
    W8(c.esp + 0x10Cu, uint8_t(0x8u));  // 00176FA1 mov byte ptr [esp+0x10C], 0x08
    CallAt(c, 0x0011D8B0, 0x00176FAE);  // 00176FA9 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00176FAE mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00176FB4 add esp, 0x08
    Push(c, c.eax);  // 00176FB7 push eax
    c.ecx = c.ecx + 0x744u;  // 00176FB8 add ecx, 0x744
    CallAt(c, 0x00464380, 0x00176FC3);  // 00176FBE call 0x00464380
    c.ecx = c.eax;  // 00176FC3 mov ecx, eax
    CallAt(c, 0x004612F0, 0x00176FCA);  // 00176FC5 call 0x004612F0
    c.edi = c.eax;  // 00176FCA mov edi, eax
    c.eax = R32(c.esp + 0x14u);  // 00176FCC mov eax, [esp+0x14]
    if (c.eax >= R32(c.edi + 0x8u)) {  // 00176FD3 jb 0x00176FE2
        c.ecx = c.eax + 0x4u;  // 00176FD5 lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00176FD8 push ecx
        c.eax = c.eax + 1u;  // 00176FD9 inc eax
        Push(c, c.eax);  // 00176FDA push eax
        c.ecx = c.edi;  // 00176FDB mov ecx, edi
        CallAt(c, 0x0045D480, 0x00176FE2);  // 00176FDD call 0x0045D480
    }
    c.eax = R32(c.edi);  // 00176FE2 mov eax, [edi]
    c.ecx = R32(c.esp + 0x18u);  // 00176FE4 mov ecx, [esp+0x18]
    c.edi = R32(c.eax + c.ecx * 1);  // 00176FE8 mov edi, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 00176FEB add eax, ecx
    c.ecx = R32(c.esi + 0x8u);  // 00176FED mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00176FF0 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00176FF5 jb 0x00177003
        c.edx = c.ebp + 0x3u;  // 00176FF7 lea edx, [ebp+0x03]
        Push(c, c.edx);  // 00176FFA push edx
        Push(c, c.ebp);  // 00176FFB push ebp
        c.ecx = c.esi;  // 00176FFC mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177003);  // 00176FFE call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00177003 mov eax, [esi]
    Push(c, c.edi);  // 00177005 push edi
    c.ecx = c.esp + 0x134u;  // 00177006 lea ecx, [esp+0x134]
    Push(c, c.ecx);  // 0017700D push ecx
    c.edx = c.esp + 0x124u;  // 0017700E lea edx, [esp+0x124]
    Push(c, c.edx);  // 00177015 push edx
    c.eax = c.eax + c.ebx;  // 00177016 add eax, ebx
    c.eax = R32(c.eax);  // 00177018 mov eax, [eax]
    Push(c, 0x7C70A61Eu);  // 0017701A push 0x7C70A61E
    Push(c, c.eax);  // 0017701F push eax
    CallAt(c, R32(0x9224C0u), 0x00177026);  // 00177020 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00177026 add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 00177029 lea ecx, [esp+0x84]
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00177030 mov byte ptr [esp+0x100], 0x01
    CallAt(c, 0x0011D640, 0x0017703D);  // 00177038 call 0x0011D640
    c.ecx = R32(c.esi + 0x8u);  // 0017703D mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00177040 lea eax, [ebp-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x20u, c.eax);  // 00177045 mov [esp+0x20], eax
    if (ua >= ub) {  // 00177049 jb 0x00177057
        c.eax = c.ebp + 0x3u;  // 0017704B lea eax, [ebp+0x03]
        Push(c, c.eax);  // 0017704E push eax
        Push(c, c.ebp);  // 0017704F push ebp
        c.ecx = c.esi;  // 00177050 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177057);  // 00177052 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00177057 mov ecx, [esi]
    c.edx = c.esp + 0x40u;  // 00177059 lea edx, [esp+0x40]
    c.ecx = c.ecx + c.ebx;  // 0017705D add ecx, ebx
    Push(c, c.edx);  // 0017705F push edx
    CallAt(c, 0x0011A170, 0x00177065);  // 00177060 call 0x0011A170
    Push(c, c.eax);  // 00177065 push eax
    c.eax = c.esp + 0xE0u;  // 00177066 lea eax, [esp+0xE0]
    Push(c, c.eax);  // 0017706D push eax
    W8(c.esp + 0x108u, uint8_t(0x9u));  // 0017706E mov byte ptr [esp+0x108], 0x09
    CallAt(c, 0x0011D8B0, 0x0017707B);  // 00177076 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0017707B mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00177081 add esp, 0x08
    Push(c, c.eax);  // 00177084 push eax
    c.ecx = c.ecx + 0x160u;  // 00177085 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00177090);  // 0017708B call 0x00180FD0
    c.edi = c.eax;  // 00177090 mov edi, eax
    SetLow8(c.edx, uint32_t(R8(c.edi)));  // 00177092 mov dl, byte ptr [edi]
    c.ecx = c.esp + 0xB4u;  // 00177094 lea ecx, [esp+0xB4]
    W32(c.esp + 0x18u, c.ecx);  // 0017709B mov [esp+0x18], ecx
    c.ecx = c.esp + 0xB8u;  // 0017709F lea ecx, [esp+0xB8]
    W8(c.esp + 0xB4u, uint8_t((c.edx & 0xFF)));  // 001770A6 mov byte ptr [esp+0xB4], dl
    CallAt(c, 0x0017BC80, 0x001770B2);  // 001770AD call 0x0017BC80
    W32(c.esp + 0xBCu, c.eax);  // 001770B2 mov [esp+0xBC], eax
    c.eax = 0u;  // 001770B9 xor eax, eax
    W32(c.esp + 0xC0u, c.eax);  // 001770BB mov [esp+0xC0], eax
    W32(c.esp + 0xC8u, c.eax);  // 001770C2 mov [esp+0xC8], eax
    W32(c.esp + 0xCCu, c.eax);  // 001770C9 mov [esp+0xCC], eax
    W32(c.esp + 0xD0u, c.eax);  // 001770D0 mov [esp+0xD0], eax
    Push(c, c.edi);  // 001770D7 push edi
    c.ecx = c.esp + 0xB8u;  // 001770D8 lea ecx, [esp+0xB8]
    W8(c.esp + 0x104u, uint8_t(0xBu));  // 001770DF mov byte ptr [esp+0x104], 0x0B
    CallAt(c, 0x001800F0, 0x001770EC);  // 001770E7 call 0x001800F0
    c.ecx = c.esp + 0xB4u;  // 001770EC lea ecx, [esp+0xB4]
    W8(c.esp + 0x100u, uint8_t(0x9u));  // 001770F3 mov byte ptr [esp+0x100], 0x09
    CallAt(c, 0x00463C70, 0x00177100);  // 001770FB call 0x00463C70
    c.ecx = c.esp + 0x40u;  // 00177100 lea ecx, [esp+0x40]
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00177104 mov byte ptr [esp+0x100], 0x01
    CallAt(c, 0x0011D640, 0x00177111);  // 0017710C call 0x0011D640
    c.ecx = R32(c.esi + 0x8u);  // 00177111 mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 00177114 lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00177119 jb 0x00177127
        c.eax = c.ebp + 0x3u;  // 0017711B lea eax, [ebp+0x03]
        Push(c, c.eax);  // 0017711E push eax
        Push(c, c.ebp);  // 0017711F push ebp
        c.ecx = c.esi;  // 00177120 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177127);  // 00177122 call 0x00015A90
    }
    c.edi = R32(c.esi);  // 00177127 mov edi, [esi]
    c.ecx = R32(c.esp + 0x108u);  // 00177129 mov ecx, [esp+0x108]
    c.edi = c.edi + c.ebx;  // 00177130 add edi, ebx
    c.ebx = R32(c.ecx);  // 00177132 mov ebx, [ecx]
    Push(c, 0x1Cu);  // 00177134 push 0x1C
    CallAt(c, R32(0x922928u), 0x0017713C);  // 00177136 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0017713C add esp, 0x04
    if (c.eax != 0) {  // 00177141 jz 0x00177175
        c.ecx = R32(c.esp + 0x128u);  // 00177143 mov ecx, [esp+0x128]
        W32(c.eax, 0x824428u);  // 0017714A mov dword ptr [eax], 0x824428
        W32(c.eax + 0x4u, 0x1757F0u);  // 00177150 mov dword ptr [eax+0x04], 0x1757F0
        W32(c.eax + 0x8u, c.ebx);  // 00177157 mov [eax+0x08], ebx
        c.edx = R32(c.edi);  // 0017715A mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 0017715C mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x110u);  // 0017715F mov edx, [esp+0x110]
        W32(c.eax + 0x10u, 0x7C70A61Eu);  // 00177166 mov dword ptr [eax+0x10], 0x7C70A61E
        W32(c.eax + 0x14u, c.ecx);  // 0017716D mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edx);  // 00177170 mov [eax+0x18], edx
        goto loc_00177177;  // 00177173 jmp 0x00177177
    }
    c.eax = 0u;  // 00177175 xor eax, eax
loc_00177177:
    Push(c, 0x0u);  // 00177177 push 0x00
    Push(c, c.eax);  // 00177179 push eax
    Push(c, c.ebx);  // 0017717A push ebx
    Push(c, 0x0u);  // 0017717B push 0x00
    Push(c, 0x0u);  // 0017717D push 0x00
    Push(c, 0x0u);  // 0017717F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00177187);  // 00177181 call [0x0092216C]
    c.ecx = R32(c.esi + 0x8u);  // 00177187 mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x1u;  // 0017718A lea eax, [ebp-0x01]
    c.esp = c.esp + 0x18u;  // 0017718D add esp, 0x18
    if (c.eax >= c.ecx) {  // 00177192 jb 0x001771A0
        c.eax = c.ebp + 0x3u;  // 00177194 lea eax, [ebp+0x03]
        Push(c, c.eax);  // 00177197 push eax
        Push(c, c.ebp);  // 00177198 push ebp
        c.ecx = c.esi;  // 00177199 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001771A0);  // 0017719B call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001771A0 mov eax, [esi]
    c.ecx = R32(c.esp + 0x1Cu);  // 001771A2 mov ecx, [esp+0x1C]
    c.edi = R32(c.eax + c.ecx * 1);  // 001771A6 mov edi, [eax+ecx*1]
    c.eax = c.eax + c.ecx;  // 001771A9 add eax, ecx
    Push(c, 0x10u);  // 001771AB push 0x10
    CallAt(c, R32(0x922928u), 0x001771B3);  // 001771AD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001771B3 add esp, 0x04
    if (c.eax != 0) {  // 001771B8 jz 0x001771D3
        W32(c.eax, 0x7F4B00u);  // 001771BA mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x11FB90u);  // 001771C0 mov dword ptr [eax+0x04], 0x11FB90
        W32(c.eax + 0x8u, c.edi);  // 001771C7 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0x7C70A61Eu);  // 001771CA mov dword ptr [eax+0x0C], 0x7C70A61E
        goto loc_001771D5;  // 001771D1 jmp 0x001771D5
    }
    c.eax = 0u;  // 001771D3 xor eax, eax
loc_001771D5:
    Push(c, 0x0u);  // 001771D5 push 0x00
    Push(c, c.eax);  // 001771D7 push eax
    Push(c, c.edi);  // 001771D8 push edi
    Push(c, 0x0u);  // 001771D9 push 0x00
    Push(c, 0x0u);  // 001771DB push 0x00
    Push(c, 0x0u);  // 001771DD push 0x00
    CallAt(c, R32(0x92216Cu), 0x001771E5);  // 001771DF call [0x0092216C]
    c.ebx = R32(c.esp + 0x34u);  // 001771E5 mov ebx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 001771E9 add esp, 0x18
loc_001771EC:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 001771EC mov al, byte ptr [esp+0x3C]
    if ((c.eax & 0xFF) == 0) {  // 001771F2 jnz 0x00177200
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x48u)));  // 001771F4 mov al, byte ptr [esp+0x48]
        if ((c.eax & 0xFF) == 0) goto loc_00177301;  // 001771FA jz 0x00177301
    }
    c.ecx = R32(0x922EA4u);  // 00177200 mov ecx, [0x00922EA4]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 00177206 mov al, byte ptr [esp+0x44]
    ua = (c.eax & 0xFF);
    Push(c, c.ecx);  // 0017720C push ecx
    Push(c, c.ecx);  // 0017720D push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 0017720E mov [esp+0x2C], esp
    c.ecx = c.esp;  // 00177212 mov ecx, esp
    Push(c, 0x922E90u);  // 00177214 push 0x922E90
    if (ua != 0) {  // 00177219 jz 0x00177283
        CallAt(c, 0x0011D5E0, 0x00177220);  // 0017721B call 0x0011D5E0
        c.edx = R32(0x922EE8u);  // 00177220 mov edx, [0x00922EE8]
        LoadSS(c, 0, R32(0x83EB20u));  // 00177226 movss xmm0, dword ptr [0x0083EB20]
        Push(c, c.edx);  // 0017722E push edx
        Push(c, c.ecx);  // 0017722F push ecx
        c.eax = c.esp;  // 00177230 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00177232 mov [esp+0x2C], esp
        Push(c, c.ecx);  // 00177236 push ecx
        W32(c.eax, c.xmm[0].u[0]);  // 00177237 movss [eax], xmm0
        c.eax = c.esp + 0x3Cu;  // 0017723B lea eax, [esp+0x3C]
        c.ecx = c.esp;  // 0017723F mov ecx, esp
        W32(c.esp + 0x30u, c.esp);  // 00177241 mov [esp+0x30], esp
        Push(c, c.eax);  // 00177245 push eax
        W8(c.esp + 0x118u, uint8_t(0xCu));  // 00177246 mov byte ptr [esp+0x118], 0x0C
        CallAt(c, 0x0011D5E0, 0x00177253);  // 0017724E call 0x0011D5E0
        c.eax = R32(c.esi + 0x8u);  // 00177253 mov eax, [esi+0x08]
        c.edi = c.ebp - 0x1u;  // 00177256 lea edi, [ebp-0x01]
        ua = c.edi; ub = c.eax;
        W8(c.esp + 0x114u, uint8_t(0xDu));  // 0017725B mov byte ptr [esp+0x114], 0x0D
        if (ua >= ub) {  // 00177263 jb 0x00177271
            c.ecx = c.ebp + 0x3u;  // 00177265 lea ecx, [ebp+0x03]
            Push(c, c.ecx);  // 00177268 push ecx
            Push(c, c.ebp);  // 00177269 push ebp
            c.ecx = c.esi;  // 0017726A mov ecx, esi
            CallAt(c, 0x00015A90, 0x00177271);  // 0017726C call 0x00015A90
        }
        c.edx = R32(c.esp + 0x40u);  // 00177271 mov edx, [esp+0x40]
        c.eax = R32(c.esi);  // 00177275 mov eax, [esi]
        Push(c, c.edx);  // 00177277 push edx
        c.eax = c.eax + c.ebx;  // 00177278 add eax, ebx
        c.eax = R32(c.eax);  // 0017727A mov eax, [eax]
        Push(c, c.ecx);  // 0017727C push ecx
        c.ecx = c.esp;  // 0017727D mov ecx, esp
        W32(c.ecx, c.eax);  // 0017727F mov [ecx], eax
        goto loc_001772E9;  // 00177281 jmp 0x001772E9
    }
    CallAt(c, 0x0011D5E0, 0x00177288);  // 00177283 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 00177288 movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0x7C70A61Eu;  // 00177290 mov eax, 0x7C70A61E
    Push(c, c.eax);  // 00177295 push eax
    Push(c, c.ecx);  // 00177296 push ecx
    W32(c.esp + 0x2Cu, c.esp);  // 00177297 mov [esp+0x2C], esp
    c.eax = c.esp;  // 0017729B mov eax, esp
    Push(c, c.ecx);  // 0017729D push ecx
    c.edx = c.esp + 0x3Cu;  // 0017729E lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 001772A2 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001772A4 mov [esp+0x30], esp
    Push(c, c.edx);  // 001772A8 push edx
    W8(c.esp + 0x118u, uint8_t(0xEu));  // 001772A9 mov byte ptr [esp+0x118], 0x0E
    W32(c.eax, c.xmm[0].u[0]);  // 001772B1 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x001772BA);  // 001772B5 call 0x0011D5E0
    c.eax = R32(c.esi + 0x8u);  // 001772BA mov eax, [esi+0x08]
    c.edi = c.ebp - 0x1u;  // 001772BD lea edi, [ebp-0x01]
    ua = c.edi; ub = c.eax;
    W8(c.esp + 0x114u, uint8_t(0xFu));  // 001772C2 mov byte ptr [esp+0x114], 0x0F
    if (ua >= ub) {  // 001772CA jb 0x001772D8
        c.eax = c.ebp + 0x3u;  // 001772CC lea eax, [ebp+0x03]
        Push(c, c.eax);  // 001772CF push eax
        Push(c, c.ebp);  // 001772D0 push ebp
        c.ecx = c.esi;  // 001772D1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001772D8);  // 001772D3 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 001772D8 mov ecx, [esp+0x40]
    c.eax = R32(c.esi);  // 001772DC mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001772DE mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 001772E1 push ecx
    c.eax = c.eax + c.ebx;  // 001772E2 add eax, ebx
    Push(c, c.ecx);  // 001772E4 push ecx
    c.ecx = c.esp;  // 001772E5 mov ecx, esp
    W32(c.ecx, c.edx);  // 001772E7 mov [ecx], edx
loc_001772E9:
    W8(c.esp + 0x11Cu, uint8_t(0x1u));  // 001772E9 mov byte ptr [esp+0x11C], 0x01
    W32(c.esp + 0x40u, c.esp);  // 001772F1 mov [esp+0x40], esp
    CallAt(c, 0x001C7600, 0x001772FA);  // 001772F5 call 0x001C7600
    c.esp = c.esp + 0x1Cu;  // 001772FA add esp, 0x1C
    W32(c.esp + 0x24u, c.edi);  // 001772FD mov [esp+0x24], edi
loc_00177301:
    c.eax = R32(c.esp + 0x110u);  // 00177301 mov eax, [esp+0x110]
    c.ecx = R32(c.esi + 0x8u);  // 00177308 mov ecx, [esi+0x08]
    Push(c, c.eax);  // 0017730B push eax
    c.eax = c.ebp - 0x1u;  // 0017730C lea eax, [ebp-0x01]
    if (c.eax >= c.ecx) {  // 00177311 jb 0x0017731F
        c.ecx = c.ebp + 0x3u;  // 00177313 lea ecx, [ebp+0x03]
        Push(c, c.ecx);  // 00177316 push ecx
        Push(c, c.ebp);  // 00177317 push ebp
        c.ecx = c.esi;  // 00177318 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0017731F);  // 0017731A call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 0017731F mov ecx, [esi]
    c.ecx = c.ecx + c.ebx;  // 00177321 add ecx, ebx
    Push(c, c.ecx);  // 00177323 push ecx
    c.edx = c.esp;  // 00177324 mov edx, esp
    W32(c.esp + 0x34u, c.esp);  // 00177326 mov [esp+0x34], esp
    Push(c, c.edx);  // 0017732A push edx
    CallAt(c, 0x0011A170, 0x00177330);  // 0017732B call 0x0011A170
    CallAt(c, 0x00169650, 0x00177335);  // 00177330 call 0x00169650
    c.esp = c.esp + 0x8u;  // 00177335 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00177338 lea ecx, [esp+0x28]
    W8(c.esp + 0x100u, uint8_t(0x0u));  // 0017733C mov byte ptr [esp+0x100], 0x00
    CallAt(c, 0x0011D640, 0x00177349);  // 00177344 call 0x0011D640
    c.eax = R32(c.esi + 0x8u);  // 00177349 mov eax, [esi+0x08]
    c.ebp = c.ebp + 1u;  // 0017734C inc ebp
    c.edx = 0u;  // 0017734D xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 0017734F add ebx, 0x04
    c.ecx = c.ebp - 0x1u;  // 00177352 lea ecx, [ebp-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00177357 setl dl
    W32(c.esp + 0x1Cu, c.ebx);  // 0017735A mov [esp+0x1C], ebx
    c.eax = c.edx;  // 0017735E mov eax, edx
    if (c.eax != 0) goto loc_00176B02;  // 00177362 jnz 0x00176B02
    c.edi = R32(c.esp + 0x20u);  // 00177368 mov edi, [esp+0x20]
    if (c.edi != 0xFFFFFFFFu) {  // 0017736F jz 0x001773C1
        Push(c, c.ecx);  // 00177371 push ecx
        c.eax = c.esp;  // 00177372 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 00177374 mov [esp+0x24], esp
        W32(c.eax, c.edx);  // 00177378 mov [eax], edx
        Push(c, c.ecx);  // 0017737A push ecx
        c.eax = c.esp;  // 0017737B mov eax, esp
        W32(c.eax, c.edx);  // 0017737D mov [eax], edx
        ua = c.edi; ub = R32(c.esi + 0x8u);
        W32(c.esp + 0x28u, c.esp);  // 00177382 mov [esp+0x28], esp
        c.ebx = 0x199A4u;  // 00177386 mov ebx, 0x199A4
        c.ebp = 0x7C70A61Eu;  // 0017738B mov ebp, 0x7C70A61E
        if (ua >= ub) {  // 00177390 jb 0x001773A1
            c.ecx = c.edi + 0x4u;  // 00177392 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 00177395 push ecx
            c.edx = c.edi + 0x1u;  // 00177396 lea edx, [edi+0x01]
            Push(c, c.edx);  // 00177399 push edx
            c.ecx = c.esi;  // 0017739A mov ecx, esi
            CallAt(c, 0x00015A90, 0x001773A1);  // 0017739C call 0x00015A90
        }
        c.eax = R32(c.esi);  // 001773A1 mov eax, [esi]
        c.edx = R32(c.eax + c.edi * 4);  // 001773A3 mov edx, [eax+edi*4]
        Push(c, c.ebx);  // 001773A6 push ebx
        Push(c, c.ebp);  // 001773A7 push ebp
        Push(c, c.ecx);  // 001773A8 push ecx
        c.eax = c.eax + c.edi * 4;  // 001773A9 lea eax, [eax+edi*4]
        c.ecx = c.esp;  // 001773AC mov ecx, esp
        W32(c.esp + 0x34u, c.esp);  // 001773AE mov [esp+0x34], esp
        W32(c.ecx, c.edx);  // 001773B2 mov [ecx], edx
        CallAt(c, 0x0011E650, 0x001773B9);  // 001773B4 call 0x0011E650
        c.esp = c.esp + 0x14u;  // 001773B9 add esp, 0x14
        goto loc_001768E0;  // 001773BC jmp 0x001768E0
    }
    c.eax = R32(c.esp + 0x24u);  // 001773C1 mov eax, [esp+0x24]
    if (c.eax == 0xFFFFFFFFu) goto loc_001768E0;  // 001773C8 jz 0x001768E0
    c.edi = c.eax;  // 001773CE mov edi, eax
    ua = c.edi; ub = R32(c.esi + 0x8u);
    c.ebx = 0x7C70A61Eu;  // 001773D3 mov ebx, 0x7C70A61E
    if (ua >= ub) {  // 001773D8 jb 0x001773E9
        c.ecx = c.edi + 0x4u;  // 001773DA lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001773DD push ecx
        c.edx = c.edi + 0x1u;  // 001773DE lea edx, [edi+0x01]
        Push(c, c.edx);  // 001773E1 push edx
        c.ecx = c.esi;  // 001773E2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001773E9);  // 001773E4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001773E9 mov eax, [esi]
    c.edx = R32(c.eax + c.edi * 4);  // 001773EB mov edx, [eax+edi*4]
    Push(c, c.ebx);  // 001773EE push ebx
    Push(c, c.ecx);  // 001773EF push ecx
    c.eax = c.eax + c.edi * 4;  // 001773F0 lea eax, [eax+edi*4]
    c.ecx = c.esp;  // 001773F3 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001773F5 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 001773F9 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00177400);  // 001773FB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00177400 add esp, 0x08
    goto loc_001768E0;  // 00177403 jmp 0x001768E0
loc_00177408:
    c.ecx = c.esp + 0x28u;  // 00177408 lea ecx, [esp+0x28]
    W8(c.esp + 0x100u, uint8_t(0x0u));  // 0017740C mov byte ptr [esp+0x100], 0x00
    CallAt(c, 0x0011D640, 0x00177419);  // 00177414 call 0x0011D640
    c.ecx = c.esp + 0x114u;  // 00177419 lea ecx, [esp+0x114]
    W32(c.esp + 0x100u, 0xFFFFFFFFu);  // 00177420 mov dword ptr [esp+0x100], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00177430);  // 0017742B call 0x0011D640
    c.ecx = R32(c.esp + 0xF8u);  // 00177430 mov ecx, [esp+0xF8]
    c.edi = Pop(c);  // 00177437 pop edi
    c.esi = Pop(c);  // 00177438 pop esi
    c.ebp = Pop(c);  // 00177439 pop ebp
    W32(c.fs_base, c.ecx);  // 0017743A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00177441 pop ebx
    c.esp = c.esp + 0xF4u;  // 00177442 add esp, 0xF4
    return Ret(c);  // 00177448 ret
}

// BroScr_AnimSingleGuys (00177450): (the actors, the animation's name, a tag, a node, the entity) one animation played by a group of actors: the reference place taken from the tag, the node or the entity, each one's animation started there (Scr_CallWithAnimSlot) with the threads of its notes, its face (BroScr_StartAnimFaceWait) and its end, and the ends waited for, then the animation's name notified
void BroScr_AnimSingleGuys(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00177450 push 0xFFFFFFFF
    Push(c, 0x36F15Au);  // 00177452 push 0x36F15A
    c.eax = R32(c.fs_base);  // 00177457 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017745D push eax
    W32(c.fs_base, c.esp);  // 0017745E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xF4u;  // 00177465 sub esp, 0xF4
    Push(c, c.ebx);  // 0017746B push ebx
    Push(c, c.ebp);  // 0017746C push ebp
    Push(c, c.esi);  // 0017746D push esi
    Push(c, c.edi);  // 0017746E push edi
    c.eax = R32(c.esp + 0x120u);  // 0017746F mov eax, [esp+0x120]
    ua = c.eax;
    c.edi = R32(c.esp + 0x114u);  // 00177478 mov edi, [esp+0x114]
    W32(c.esp + 0x10Cu, 0x0u);  // 0017747F mov dword ptr [esp+0x10C], 0x00
    if (ua == 0) goto loc_001775D3;  // 0017748A jz 0x001775D3
    c.esi = R32(c.esp + 0x130u);  // 00177490 mov esi, [esp+0x130]
    Push(c, c.esi);  // 00177497 push esi
    CallAt(c, R32(0x922214u), 0x0017749E);  // 00177498 call [0x00922214]
    LoadSS(c, 0, R32(0x922EB8u));  // 0017749E movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0x4u;  // 001774A6 add esp, 0x04
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001774AB movss [esp+0x1C], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 001774B1 movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 001774B7 movss [esp+0x14], xmm0
    if (ua != 0) {  // 001774BD jz 0x0017754C
        c.eax = c.esp + 0x120u;  // 001774C3 lea eax, [esp+0x120]
        Push(c, c.eax);  // 001774CA push eax
        c.ecx = c.esp + 0x18u;  // 001774CB lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 001774CF push ecx
        Push(c, c.esi);  // 001774D0 push esi
        CallAt(c, R32(0x92261Cu), 0x001774D7);  // 001774D1 call [0x0092261C]
        c.edx = R32(c.esp + 0x20u);  // 001774D7 mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 001774DB mov eax, [esp+0x24]
        c.ecx = R32(c.esp + 0x28u);  // 001774DF mov ecx, [esp+0x28]
        LoadSS(c, 0, R32(0x922EB8u));  // 001774E3 movss xmm0, dword ptr [0x00922EB8]
        W32(c.esp + 0x130u, c.edx);  // 001774EB mov [esp+0x130], edx
        c.edx = c.esp + 0x12Cu;  // 001774F2 lea edx, [esp+0x12C]
        W32(c.esp + 0x134u, c.eax);  // 001774F9 mov [esp+0x134], eax
        Push(c, c.edx);  // 00177500 push edx
        c.eax = c.esp + 0x24u;  // 00177501 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00177505 push eax
        Push(c, c.esi);  // 00177506 push esi
        W32(c.esp + 0x144u, c.ecx);  // 00177507 mov [esp+0x144], ecx
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0017750E movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00177514 movss [esp+0x30], xmm0
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0017751A movss [esp+0x34], xmm0
        CallAt(c, R32(0x922620u), 0x00177526);  // 00177520 call [0x00922620]
        c.ecx = R32(c.esp + 0x2Cu);  // 00177526 mov ecx, [esp+0x2C]
        c.edx = R32(c.esp + 0x30u);  // 0017752A mov edx, [esp+0x30]
        c.eax = R32(c.esp + 0x34u);  // 0017752E mov eax, [esp+0x34]
        W32(c.esp + 0x150u, c.ecx);  // 00177532 mov [esp+0x150], ecx
        W32(c.esp + 0x154u, c.edx);  // 00177539 mov [esp+0x154], edx
        W32(c.esp + 0x158u, c.eax);  // 00177540 mov [esp+0x158], eax
        goto loc_001775D0;  // 00177547 jmp 0x001775D0
    }
    c.ecx = c.esp + 0x120u;  // 0017754C lea ecx, [esp+0x120]
    Push(c, c.ecx);  // 00177553 push ecx
    c.edx = c.esp + 0x18u;  // 00177554 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00177558 push edx
    Push(c, c.edi);  // 00177559 push edi
    CallAt(c, R32(0x92261Cu), 0x00177560);  // 0017755A call [0x0092261C]
    c.eax = R32(c.esp + 0x20u);  // 00177560 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 00177564 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 00177568 mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x922EB8u));  // 0017756C movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x130u, c.eax);  // 00177574 mov [esp+0x130], eax
    c.eax = c.esp + 0x12Cu;  // 0017757B lea eax, [esp+0x12C]
    W32(c.esp + 0x134u, c.ecx);  // 00177582 mov [esp+0x134], ecx
    Push(c, c.eax);  // 00177589 push eax
    c.ecx = c.esp + 0x24u;  // 0017758A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0017758E push ecx
    Push(c, c.edi);  // 0017758F push edi
    W32(c.esp + 0x144u, c.edx);  // 00177590 mov [esp+0x144], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00177597 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0017759D movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001775A3 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922620u), 0x001775AF);  // 001775A9 call [0x00922620]
    c.edx = R32(c.esp + 0x2Cu);  // 001775AF mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 001775B3 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 001775B7 mov ecx, [esp+0x34]
    W32(c.esp + 0x150u, c.edx);  // 001775BB mov [esp+0x150], edx
    W32(c.esp + 0x154u, c.eax);  // 001775C2 mov [esp+0x154], eax
    W32(c.esp + 0x158u, c.ecx);  // 001775C9 mov [esp+0x158], ecx
loc_001775D0:
    c.esp = c.esp + 0x18u;  // 001775D0 add esp, 0x18
loc_001775D3:
    c.esi = R32(c.esp + 0x118u);  // 001775D3 mov esi, [esp+0x118]
    c.eax = c.eax | 0xFFFFFFFFu;  // 001775DA or eax, 0xFFFFFFFF
    W32(c.esp + 0x24u, c.eax);  // 001775DD mov [esp+0x24], eax
    W32(c.esp + 0x30u, c.eax);  // 001775E1 mov [esp+0x30], eax
    c.eax = R32(c.esi + 0x8u);  // 001775E5 mov eax, [esi+0x08]
    c.edx = 0u;  // 001775E8 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 001775EC setnle dl
    c.eax = c.edx;  // 001775EF mov eax, edx
    if (c.eax == 0) goto loc_00177D96;  // 001775F3 jz 0x00177D96
    c.ebx = 0u;  // 001775F9 xor ebx, ebx
    c.edi = 0x1u;  // 001775FB mov edi, 0x01
loc_00177600:
    Push(c, 0x0u);  // 00177600 push 0x00
    c.ecx = c.esp + 0x38u;  // 00177602 lea ecx, [esp+0x38]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00177606 mov byte ptr [esp+0x3C], 0x00
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0017760B mov byte ptr [esp+0x40], 0x00
    W8(c.esp + 0x50u, uint8_t(0x0u));  // 00177610 mov byte ptr [esp+0x50], 0x00
    CallAt(c, 0x0011D5D0, 0x0017761A);  // 00177615 call 0x0011D5D0
    c.ecx = R32(c.esi + 0x8u);  // 0017761A mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0017761D lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 00177622 mov byte ptr [esp+0x10C], 0x01
    W32(c.esp + 0x20u, 0x0u);  // 0017762A mov dword ptr [esp+0x20], 0x00
    if (ua >= ub) {  // 00177632 jb 0x00177640
        c.eax = c.edi + 0x3u;  // 00177634 lea eax, [edi+0x03]
        Push(c, c.eax);  // 00177637 push eax
        Push(c, c.edi);  // 00177638 push edi
        c.ecx = c.esi;  // 00177639 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177640);  // 0017763B call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00177640 mov ecx, [esi]
    c.edx = c.esp + 0x5Cu;  // 00177642 lea edx, [esp+0x5C]
    c.ecx = c.ecx + c.ebx;  // 00177646 add ecx, ebx
    Push(c, c.edx);  // 00177648 push edx
    CallAt(c, 0x0011A170, 0x0017764E);  // 00177649 call 0x0011A170
    Push(c, c.eax);  // 0017764E push eax
    c.eax = c.esp + 0xB4u;  // 0017764F lea eax, [esp+0xB4]
    Push(c, c.eax);  // 00177656 push eax
    W8(c.esp + 0x114u, uint8_t(0x2u));  // 00177657 mov byte ptr [esp+0x114], 0x02
    CallAt(c, 0x0011D8B0, 0x00177664);  // 0017765F call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00177664 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0017766A add esp, 0x08
    Push(c, c.eax);  // 0017766D push eax
    c.ecx = c.ecx + 0x1D8u;  // 0017766E add ecx, 0x1D8
    CallAt(c, 0x004641E0, 0x00177679);  // 00177674 call 0x004641E0
    c.ecx = c.esp + 0x11Cu;  // 00177679 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 00177680 push ecx
    c.ebp = c.eax;  // 00177681 mov ebp, eax
    c.edx = c.esp + 0x4Cu;  // 00177683 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00177687 push edx
    c.ecx = c.ebp;  // 00177688 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0017768F);  // 0017768A call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0017768F mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x48u);  // 00177692 mov eax, [esp+0x48]
    if (c.eax == c.ecx) {  // 00177698 jnz 0x001776C7
        c.eax = R32(c.esp + 0x11Cu);  // 0017769A mov eax, [esp+0x11C]
        c.ecx = c.esp + 0x70u;  // 001776A1 lea ecx, [esp+0x70]
        Push(c, c.ecx);  // 001776A5 push ecx
        c.edx = c.esp + 0xBCu;  // 001776A6 lea edx, [esp+0xBC]
        Push(c, c.edx);  // 001776AD push edx
        c.ecx = c.ebp;  // 001776AE mov ecx, ebp
        W32(c.esp + 0x78u, c.eax);  // 001776B0 mov [esp+0x78], eax
        W32(c.esp + 0x7Cu, 0x0u);  // 001776B4 mov dword ptr [esp+0x7C], 0x00
        CallAt(c, 0x004608A0, 0x001776C1);  // 001776BC call 0x004608A0
        c.eax = R32(c.eax);  // 001776C1 mov eax, [eax]
        W32(c.esp + 0x48u, c.eax);  // 001776C3 mov [esp+0x48], eax
    }
    c.ecx = R32(c.eax + 0xCu);  // 001776C7 mov ecx, [eax+0x0C]
    ua = c.ecx;
    c.ecx = c.esp + 0x5Cu;  // 001776CC lea ecx, [esp+0x5C]
    W8(c.esp + 0x13u, uint8_t((ua != 0) ? 1u : 0u));  // 001776D0 setnz byte ptr [esp+0x13]
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 001776D5 mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x001776E2);  // 001776DD call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 001776E2 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 001776E8 jz 0x001777B1
        c.ecx = R32(c.esi + 0x8u);  // 001776EE mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 001776F1 lea eax, [edi-0x01]
        ua = c.eax; ub = c.ecx;
        W8(c.esp + 0x38u, uint8_t(0x1u));  // 001776F6 mov byte ptr [esp+0x38], 0x01
        if (ua >= ub) {  // 001776FB jb 0x00177709
            c.eax = c.edi + 0x3u;  // 001776FD lea eax, [edi+0x03]
            Push(c, c.eax);  // 00177700 push eax
            Push(c, c.edi);  // 00177701 push edi
            c.ecx = c.esi;  // 00177702 mov ecx, esi
            CallAt(c, 0x00015A90, 0x00177709);  // 00177704 call 0x00015A90
        }
        c.ecx = R32(c.esi);  // 00177709 mov ecx, [esi]
        c.edx = c.esp + 0x68u;  // 0017770B lea edx, [esp+0x68]
        c.ecx = c.ecx + c.ebx;  // 0017770F add ecx, ebx
        Push(c, c.edx);  // 00177711 push edx
        CallAt(c, 0x0011A170, 0x00177717);  // 00177712 call 0x0011A170
        Push(c, c.eax);  // 00177717 push eax
        c.eax = c.esp + 0xB0u;  // 00177718 lea eax, [esp+0xB0]
        Push(c, c.eax);  // 0017771F push eax
        W8(c.esp + 0x114u, uint8_t(0x3u));  // 00177720 mov byte ptr [esp+0x114], 0x03
        CallAt(c, 0x0011D8B0, 0x0017772D);  // 00177728 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0017772D mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00177733 add esp, 0x08
        Push(c, c.eax);  // 00177736 push eax
        c.ecx = c.ecx + 0x1D8u;  // 00177737 add ecx, 0x1D8
        CallAt(c, 0x004641E0, 0x00177742);  // 0017773D call 0x004641E0
        c.ecx = c.esp + 0x11Cu;  // 00177742 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 00177749 push ecx
        c.ebp = c.eax;  // 0017774A mov ebp, eax
        c.edx = c.esp + 0x48u;  // 0017774C lea edx, [esp+0x48]
        Push(c, c.edx);  // 00177750 push edx
        c.ecx = c.ebp;  // 00177751 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x00177758);  // 00177753 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 00177758 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x44u);  // 0017775B mov eax, [esp+0x44]
        if (c.eax == c.ecx) {  // 00177761 jnz 0x00177799
            c.eax = R32(c.esp + 0x11Cu);  // 00177763 mov eax, [esp+0x11C]
            c.ecx = c.esp + 0x80u;  // 0017776A lea ecx, [esp+0x80]
            Push(c, c.ecx);  // 00177771 push ecx
            c.edx = c.esp + 0xCCu;  // 00177772 lea edx, [esp+0xCC]
            Push(c, c.edx);  // 00177779 push edx
            c.ecx = c.ebp;  // 0017777A mov ecx, ebp
            W32(c.esp + 0x88u, c.eax);  // 0017777C mov [esp+0x88], eax
            W32(c.esp + 0x8Cu, 0x0u);  // 00177783 mov dword ptr [esp+0x8C], 0x00
            CallAt(c, 0x004608A0, 0x00177793);  // 0017778E call 0x004608A0
            c.eax = R32(c.eax);  // 00177793 mov eax, [eax]
            W32(c.esp + 0x44u, c.eax);  // 00177795 mov [esp+0x44], eax
        }
        c.eax = R32(c.eax + 0xCu);  // 00177799 mov eax, [eax+0x0C]
        c.ecx = c.esp + 0x68u;  // 0017779C lea ecx, [esp+0x68]
        W32(c.esp + 0x20u, c.eax);  // 001777A0 mov [esp+0x20], eax
        W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 001777A4 mov byte ptr [esp+0x10C], 0x01
        CallAt(c, 0x0011D640, 0x001777B1);  // 001777AC call 0x0011D640
    }
    c.eax = R32(c.esi + 0x8u);  // 001777B1 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 001777B4 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 001777B9 jb 0x001777C7
        c.ecx = c.edi + 0x3u;  // 001777BB lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001777BE push ecx
        Push(c, c.edi);  // 001777BF push edi
        c.ecx = c.esi;  // 001777C0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001777C7);  // 001777C2 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 001777C7 mov ecx, [esi]
    c.edx = c.esp + 0x58u;  // 001777C9 lea edx, [esp+0x58]
    c.ecx = c.ecx + c.ebx;  // 001777CD add ecx, ebx
    Push(c, c.edx);  // 001777CF push edx
    CallAt(c, 0x0011A170, 0x001777D5);  // 001777D0 call 0x0011A170
    c.ecx = c.esp + 0x11Cu;  // 001777D5 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 001777DC push ecx
    Push(c, c.eax);  // 001777DD push eax
    c.edx = c.esp + 0x98u;  // 001777DE lea edx, [esp+0x98]
    Push(c, c.edx);  // 001777E5 push edx
    W8(c.esp + 0x118u, uint8_t(0x4u));  // 001777E6 mov byte ptr [esp+0x118], 0x04
    CallAt(c, 0x0011D8B0, 0x001777F3);  // 001777EE call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 001777F3 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 001777F9 add esp, 0x08
    Push(c, c.eax);  // 001777FC push eax
    c.ecx = c.ecx + 0x124u;  // 001777FD add ecx, 0x124
    CallAt(c, 0x00464110, 0x00177808);  // 00177803 call 0x00464110
    c.ecx = c.eax;  // 00177808 mov ecx, eax
    CallAt(c, 0x00461120, 0x0017780F);  // 0017780A call 0x00461120
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x58u;  // 00177812 lea ecx, [esp+0x58]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00177816 setnz byte ptr [esp+0x13]
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 0017781B mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x00177828);  // 00177823 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00177828 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 0017782E jz 0x001778A9
        ua = c.ebp; ub = R32(c.esi + 0x8u);
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00177833 mov byte ptr [esp+0x3C], 0x01
        if (ua >= ub) {  // 00177838 jb 0x00177846
            c.eax = c.edi + 0x3u;  // 0017783A lea eax, [edi+0x03]
            Push(c, c.eax);  // 0017783D push eax
            Push(c, c.edi);  // 0017783E push edi
            c.ecx = c.esi;  // 0017783F mov ecx, esi
            CallAt(c, 0x00015A90, 0x00177846);  // 00177841 call 0x00015A90
        }
        c.ecx = R32(c.esi);  // 00177846 mov ecx, [esi]
        c.edx = c.esp + 0x54u;  // 00177848 lea edx, [esp+0x54]
        c.ecx = c.ecx + c.ebx;  // 0017784C add ecx, ebx
        Push(c, c.edx);  // 0017784E push edx
        CallAt(c, 0x0011A170, 0x00177854);  // 0017784F call 0x0011A170
        c.ecx = c.esp + 0x11Cu;  // 00177854 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 0017785B push ecx
        Push(c, c.eax);  // 0017785C push eax
        c.edx = c.esp + 0xB0u;  // 0017785D lea edx, [esp+0xB0]
        Push(c, c.edx);  // 00177864 push edx
        W8(c.esp + 0x118u, uint8_t(0x5u));  // 00177865 mov byte ptr [esp+0x118], 0x05
        CallAt(c, 0x0011D8B0, 0x00177872);  // 0017786D call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 00177872 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 00177878 add esp, 0x08
        Push(c, c.eax);  // 0017787B push eax
        c.ecx = c.ecx + 0x124u;  // 0017787C add ecx, 0x124
        CallAt(c, 0x00464110, 0x00177887);  // 00177882 call 0x00464110
        c.ecx = c.eax;  // 00177887 mov ecx, eax
        CallAt(c, 0x00461120, 0x0017788E);  // 00177889 call 0x00461120
        Push(c, c.eax);  // 0017788E push eax
        c.ecx = c.esp + 0x38u;  // 0017788F lea ecx, [esp+0x38]
        CallAt(c, 0x0011D600, 0x00177898);  // 00177893 call 0x0011D600
        c.ecx = c.esp + 0x54u;  // 00177898 lea ecx, [esp+0x54]
        W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 0017789C mov byte ptr [esp+0x10C], 0x01
        CallAt(c, 0x0011D640, 0x001778A9);  // 001778A4 call 0x0011D640
    }
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001778AC jb 0x001778BA
        c.eax = c.edi + 0x3u;  // 001778AE lea eax, [edi+0x03]
        Push(c, c.eax);  // 001778B1 push eax
        Push(c, c.edi);  // 001778B2 push edi
        c.ecx = c.esi;  // 001778B3 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001778BA);  // 001778B5 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 001778BA mov ecx, [esi]
    c.edx = c.esp + 0x64u;  // 001778BC lea edx, [esp+0x64]
    c.ecx = c.ecx + c.ebx;  // 001778C0 add ecx, ebx
    Push(c, c.edx);  // 001778C2 push edx
    CallAt(c, 0x0011A170, 0x001778C8);  // 001778C3 call 0x0011A170
    Push(c, c.eax);  // 001778C8 push eax
    c.eax = c.esp + 0x98u;  // 001778C9 lea eax, [esp+0x98]
    Push(c, c.eax);  // 001778D0 push eax
    W8(c.esp + 0x114u, uint8_t(0x6u));  // 001778D1 mov byte ptr [esp+0x114], 0x06
    CallAt(c, 0x0011D8B0, 0x001778DE);  // 001778D9 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 001778DE mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 001778E4 add esp, 0x08
    Push(c, c.eax);  // 001778E7 push eax
    c.ecx = c.ecx + 0x19Cu;  // 001778E8 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x001778F3);  // 001778EE call 0x004641E0
    c.ecx = c.esp + 0x11Cu;  // 001778F3 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 001778FA push ecx
    c.ebp = c.eax;  // 001778FB mov ebp, eax
    c.edx = c.esp + 0x44u;  // 001778FD lea edx, [esp+0x44]
    Push(c, c.edx);  // 00177901 push edx
    c.ecx = c.ebp;  // 00177902 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00177909);  // 00177904 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00177909 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x40u);  // 0017790C mov eax, [esp+0x40]
    if (c.eax == c.ecx) {  // 00177912 jnz 0x00177947
        c.eax = R32(c.esp + 0x11Cu);  // 00177914 mov eax, [esp+0x11C]
        c.ecx = c.esp + 0x78u;  // 0017791B lea ecx, [esp+0x78]
        Push(c, c.ecx);  // 0017791F push ecx
        c.edx = c.esp + 0xC4u;  // 00177920 lea edx, [esp+0xC4]
        Push(c, c.edx);  // 00177927 push edx
        c.ecx = c.ebp;  // 00177928 mov ecx, ebp
        W32(c.esp + 0x80u, c.eax);  // 0017792A mov [esp+0x80], eax
        W32(c.esp + 0x84u, 0x0u);  // 00177931 mov dword ptr [esp+0x84], 0x00
        CallAt(c, 0x004608A0, 0x00177941);  // 0017793C call 0x004608A0
        c.eax = R32(c.eax);  // 00177941 mov eax, [eax]
        W32(c.esp + 0x40u, c.eax);  // 00177943 mov [esp+0x40], eax
    }
    c.ecx = R32(c.eax + 0xCu);  // 00177947 mov ecx, [eax+0x0C]
    ua = c.ecx;
    c.ecx = c.esp + 0x64u;  // 0017794C lea ecx, [esp+0x64]
    W8(c.esp + 0x13u, uint8_t((ua != 0) ? 1u : 0u));  // 00177950 setnz byte ptr [esp+0x13]
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 00177955 mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x00177962);  // 0017795D call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00177962 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00177C45;  // 00177968 jz 0x00177C45
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x134u)));  // 0017796E mov al, byte ptr [esp+0x134]
    ua = (c.eax & 0xFF); ub = uint32_t(R8(0x922ED0u));
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0017797B mov byte ptr [esp+0x4C], 0x01
    if (ua == ub) goto loc_00177A23;  // 00177980 jz 0x00177A23
    if ((c.eax & 0xFF) == 0) goto loc_00177A23;  // 00177988 jz 0x00177A23
    c.eax = R32(c.esi + 0x8u);  // 0017798E mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 00177991 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 00177996 jb 0x001779A4
        c.eax = c.edi + 0x3u;  // 00177998 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0017799B push eax
        Push(c, c.edi);  // 0017799C push edi
        c.ecx = c.esi;  // 0017799D mov ecx, esi
        CallAt(c, 0x00015A90, 0x001779A4);  // 0017799F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001779A4 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 001779A6 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001779A9 add eax, ebx
    Push(c, c.ecx);  // 001779AB push ecx
    c.edx = c.esp + 0xD4u;  // 001779AC lea edx, [esp+0xD4]
    Push(c, c.edx);  // 001779B3 push edx
    CallAt(c, R32(0x922B20u), 0x001779BA);  // 001779B4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001779BA mov ecx, [eax]
    W32(c.esp + 0x12Cu, c.ecx);  // 001779BC mov [esp+0x12C], ecx
    c.edx = R32(c.eax + 0x4u);  // 001779C3 mov edx, [eax+0x04]
    W32(c.esp + 0x130u, c.edx);  // 001779C6 mov [esp+0x130], edx
    c.eax = R32(c.eax + 0x8u);  // 001779CD mov eax, [eax+0x08]
    W32(c.esp + 0x134u, c.eax);  // 001779D0 mov [esp+0x134], eax
    c.eax = R32(c.esi + 0x8u);  // 001779D7 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 001779DA add esp, 0x08
    if (c.ebp >= c.eax) {  // 001779DF jb 0x001779ED
        c.ecx = c.edi + 0x3u;  // 001779E1 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001779E4 push ecx
        Push(c, c.edi);  // 001779E5 push edi
        c.ecx = c.esi;  // 001779E6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001779ED);  // 001779E8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001779ED mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001779EF mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001779F2 add eax, ebx
    Push(c, c.edx);  // 001779F4 push edx
    c.eax = c.esp + 0x9Cu;  // 001779F5 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 001779FC push eax
    CallAt(c, R32(0x922BA0u), 0x00177A03);  // 001779FD call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00177A03 mov ecx, [eax]
    W32(c.esp + 0x140u, c.ecx);  // 00177A05 mov [esp+0x140], ecx
    c.edx = R32(c.eax + 0x4u);  // 00177A0C mov edx, [eax+0x04]
    W32(c.esp + 0x144u, c.edx);  // 00177A0F mov [esp+0x144], edx
    c.eax = R32(c.eax + 0x8u);  // 00177A16 mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00177A19 add esp, 0x08
    W32(c.esp + 0x140u, c.eax);  // 00177A1C mov [esp+0x140], eax
loc_00177A23:
    c.ecx = R32(c.esi + 0x8u);  // 00177A23 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 00177A26 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00177A2B jb 0x00177A39
        c.ecx = c.edi + 0x3u;  // 00177A2D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00177A30 push ecx
        Push(c, c.edi);  // 00177A31 push edi
        c.ecx = c.esi;  // 00177A32 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177A39);  // 00177A34 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00177A39 mov ecx, [esi]
    c.edx = c.esp + 0x60u;  // 00177A3B lea edx, [esp+0x60]
    c.ecx = c.ecx + c.ebx;  // 00177A3F add ecx, ebx
    Push(c, c.edx);  // 00177A41 push edx
    CallAt(c, 0x0011A170, 0x00177A47);  // 00177A42 call 0x0011A170
    Push(c, c.eax);  // 00177A47 push eax
    c.eax = c.esp + 0xA8u;  // 00177A48 lea eax, [esp+0xA8]
    Push(c, c.eax);  // 00177A4F push eax
    W8(c.esp + 0x114u, uint8_t(0x7u));  // 00177A50 mov byte ptr [esp+0x114], 0x07
    CallAt(c, 0x0011D8B0, 0x00177A5D);  // 00177A58 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00177A5D mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00177A63 add esp, 0x08
    Push(c, c.eax);  // 00177A66 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00177A67 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00177A72);  // 00177A6D call 0x004641E0
    c.ecx = c.esp + 0x11Cu;  // 00177A72 lea ecx, [esp+0x11C]
    Push(c, c.ecx);  // 00177A79 push ecx
    c.ebp = c.eax;  // 00177A7A mov ebp, eax
    c.edx = c.esp + 0x54u;  // 00177A7C lea edx, [esp+0x54]
    Push(c, c.edx);  // 00177A80 push edx
    c.ecx = c.ebp;  // 00177A81 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x00177A88);  // 00177A83 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 00177A88 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x50u);  // 00177A8B mov eax, [esp+0x50]
    if (c.eax == c.ecx) {  // 00177A91 jnz 0x00177AC6
        c.eax = R32(c.esp + 0x11Cu);  // 00177A93 mov eax, [esp+0x11C]
        c.ecx = c.esp + 0x88u;  // 00177A9A lea ecx, [esp+0x88]
        Push(c, c.ecx);  // 00177AA1 push ecx
        c.edx = c.esp + 0x18u;  // 00177AA2 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00177AA6 push edx
        c.ecx = c.ebp;  // 00177AA7 mov ecx, ebp
        W32(c.esp + 0x90u, c.eax);  // 00177AA9 mov [esp+0x90], eax
        W32(c.esp + 0x94u, 0x0u);  // 00177AB0 mov dword ptr [esp+0x94], 0x00
        CallAt(c, 0x004608A0, 0x00177AC0);  // 00177ABB call 0x004608A0
        c.eax = R32(c.eax);  // 00177AC0 mov eax, [eax]
        W32(c.esp + 0x50u, c.eax);  // 00177AC2 mov [esp+0x50], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00177AC6 mov eax, [eax+0x0C]
    W32(c.esp + 0x24u, c.eax);  // 00177AC9 mov [esp+0x24], eax
    c.eax = R32(c.esi + 0x8u);  // 00177ACD mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 00177AD0 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 00177AD5 jb 0x00177AE3
        c.ecx = c.edi + 0x3u;  // 00177AD7 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00177ADA push ecx
        Push(c, c.edi);  // 00177ADB push edi
        c.ecx = c.esi;  // 00177ADC mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177AE3);  // 00177ADE call 0x00015A90
    }
    c.edx = R32(c.esp + 0x24u);  // 00177AE3 mov edx, [esp+0x24]
    c.eax = R32(c.esi);  // 00177AE7 mov eax, [esi]
    Push(c, c.edx);  // 00177AE9 push edx
    c.ecx = c.esp + 0x13Cu;  // 00177AEA lea ecx, [esp+0x13C]
    Push(c, c.ecx);  // 00177AF1 push ecx
    c.edx = c.esp + 0x12Cu;  // 00177AF2 lea edx, [esp+0x12C]
    Push(c, c.edx);  // 00177AF9 push edx
    c.eax = c.eax + c.ebx;  // 00177AFA add eax, ebx
    c.eax = R32(c.eax);  // 00177AFC mov eax, [eax]
    Push(c, 0xCE00786Eu);  // 00177AFE push 0xCE00786E
    Push(c, c.eax);  // 00177B03 push eax
    CallAt(c, R32(0x9224C0u), 0x00177B0A);  // 00177B04 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00177B0A add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 00177B0D lea ecx, [esp+0x60]
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 00177B11 mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x00177B1E);  // 00177B19 call 0x0011D640
    ua = c.ebp; ub = R32(c.esi + 0x8u);
    W32(c.esp + 0x24u, c.ebp);  // 00177B21 mov [esp+0x24], ebp
    if (ua >= ub) {  // 00177B25 jb 0x00177B33
        c.eax = c.edi + 0x3u;  // 00177B27 lea eax, [edi+0x03]
        Push(c, c.eax);  // 00177B2A push eax
        Push(c, c.edi);  // 00177B2B push edi
        c.ecx = c.esi;  // 00177B2C mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177B33);  // 00177B2E call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00177B33 mov ecx, [esi]
    c.edx = c.esp + 0x6Cu;  // 00177B35 lea edx, [esp+0x6C]
    c.ecx = c.ecx + c.ebx;  // 00177B39 add ecx, ebx
    Push(c, c.edx);  // 00177B3B push edx
    CallAt(c, 0x0011A170, 0x00177B41);  // 00177B3C call 0x0011A170
    Push(c, c.eax);  // 00177B41 push eax
    c.eax = c.esp + 0xB8u;  // 00177B42 lea eax, [esp+0xB8]
    Push(c, c.eax);  // 00177B49 push eax
    W8(c.esp + 0x114u, uint8_t(0x8u));  // 00177B4A mov byte ptr [esp+0x114], 0x08
    CallAt(c, 0x0011D8B0, 0x00177B57);  // 00177B52 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 00177B57 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00177B5D add esp, 0x08
    Push(c, c.eax);  // 00177B60 push eax
    c.ecx = c.ecx + 0x160u;  // 00177B61 add ecx, 0x160
    CallAt(c, 0x00180FD0, 0x00177B6C);  // 00177B67 call 0x00180FD0
    Push(c, c.eax);  // 00177B6C push eax
    c.ecx = c.esp + 0xE0u;  // 00177B6D lea ecx, [esp+0xE0]
    CallAt(c, 0x00180310, 0x00177B79);  // 00177B74 call 0x00180310
    c.ecx = c.esp + 0xDCu;  // 00177B79 lea ecx, [esp+0xDC]
    CallAt(c, 0x00463C70, 0x00177B85);  // 00177B80 call 0x00463C70
    c.ecx = c.esp + 0x6Cu;  // 00177B85 lea ecx, [esp+0x6C]
    W8(c.esp + 0x10Cu, uint8_t(0x1u));  // 00177B89 mov byte ptr [esp+0x10C], 0x01
    CallAt(c, 0x0011D640, 0x00177B96);  // 00177B91 call 0x0011D640
    ua = c.ebp; ub = R32(c.esi + 0x8u);
    W32(c.esp + 0x2Cu, 0xCE00786Eu);  // 00177B99 mov dword ptr [esp+0x2C], 0xCE00786E
    if (ua >= ub) {  // 00177BA1 jb 0x00177BAF
        c.ecx = c.edi + 0x3u;  // 00177BA3 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00177BA6 push ecx
        Push(c, c.edi);  // 00177BA7 push edi
        c.ecx = c.esi;  // 00177BA8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177BAF);  // 00177BAA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00177BAF mov eax, [esi]
    c.edx = c.esp + 0x11Cu;  // 00177BB1 lea edx, [esp+0x11C]
    Push(c, c.edx);  // 00177BB8 push edx
    c.ecx = c.esp + 0x134u;  // 00177BB9 lea ecx, [esp+0x134]
    Push(c, c.ecx);  // 00177BC0 push ecx
    c.edx = c.esp + 0x34u;  // 00177BC1 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00177BC5 push edx
    c.eax = c.eax + c.ebx;  // 00177BC6 add eax, ebx
    Push(c, c.eax);  // 00177BC8 push eax
    Push(c, c.ecx);  // 00177BC9 push ecx
    c.ecx = R32(c.esp + 0x128u);  // 00177BCA mov ecx, [esp+0x128]
    c.eax = c.esp;  // 00177BD1 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00177BD3 mov [esp+0x3C], esp
    Push(c, 0x1757F0u);  // 00177BD7 push 0x1757F0
    Push(c, 0x0u);  // 00177BDC push 0x00
    Push(c, 0x0u);  // 00177BDE push 0x00
    Push(c, 0x0u);  // 00177BE0 push 0x00
    Push(c, 0x0u);  // 00177BE2 push 0x00
    W32(c.eax, c.ecx);  // 00177BE4 mov [eax], ecx
    CallAt(c, 0x0017ADA0, 0x00177BEB);  // 00177BE6 call 0x0017ADA0
    c.eax = R32(c.esi + 0x8u);  // 00177BEB mov eax, [esi+0x08]
    c.esp = c.esp + 0x28u;  // 00177BEE add esp, 0x28
    if (c.ebp >= c.eax) {  // 00177BF3 jb 0x00177C01
        c.edx = c.edi + 0x3u;  // 00177BF5 lea edx, [edi+0x03]
        Push(c, c.edx);  // 00177BF8 push edx
        Push(c, c.edi);  // 00177BF9 push edi
        c.ecx = c.esi;  // 00177BFA mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177C01);  // 00177BFC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00177C01 mov eax, [esi]
    c.ebp = R32(c.eax + c.ebx * 1);  // 00177C03 mov ebp, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00177C06 add eax, ebx
    Push(c, 0x10u);  // 00177C08 push 0x10
    CallAt(c, R32(0x922928u), 0x00177C10);  // 00177C0A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00177C10 add esp, 0x04
    if (c.eax != 0) {  // 00177C15 jz 0x00177C30
        W32(c.eax, 0x7F4B00u);  // 00177C17 mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x11FB90u);  // 00177C1D mov dword ptr [eax+0x04], 0x11FB90
        W32(c.eax + 0x8u, c.ebp);  // 00177C24 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, 0xCE00786Eu);  // 00177C27 mov dword ptr [eax+0x0C], 0xCE00786E
        goto loc_00177C32;  // 00177C2E jmp 0x00177C32
    }
    c.eax = 0u;  // 00177C30 xor eax, eax
loc_00177C32:
    Push(c, 0x0u);  // 00177C32 push 0x00
    Push(c, c.eax);  // 00177C34 push eax
    Push(c, c.ebp);  // 00177C35 push ebp
    Push(c, 0x0u);  // 00177C36 push 0x00
    Push(c, 0x0u);  // 00177C38 push 0x00
    Push(c, 0x0u);  // 00177C3A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00177C42);  // 00177C3C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00177C42 add esp, 0x18
loc_00177C45:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x38u)));  // 00177C45 mov al, byte ptr [esp+0x38]
    if ((c.eax & 0xFF) == 0) {  // 00177C4B jnz 0x00177C59
        SetLow8(c.eax, uint32_t(R8(c.esp + 0x3Cu)));  // 00177C4D mov al, byte ptr [esp+0x3C]
        if ((c.eax & 0xFF) == 0) goto loc_00177D33;  // 00177C53 jz 0x00177D33
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x4Cu)));  // 00177C59 mov al, byte ptr [esp+0x4C]
    ua = (c.eax & 0xFF);
    c.eax = R32(0x922EA4u);  // 00177C5F mov eax, [0x00922EA4]
    Push(c, c.eax);  // 00177C64 push eax
    Push(c, c.ecx);  // 00177C65 push ecx
    W32(c.esp + 0x30u, c.esp);  // 00177C66 mov [esp+0x30], esp
    c.ecx = c.esp;  // 00177C6A mov ecx, esp
    Push(c, 0x922E90u);  // 00177C6C push 0x922E90
    if (ua != 0) {  // 00177C71 jz 0x00177CB5
        CallAt(c, 0x0011D5E0, 0x00177C78);  // 00177C73 call 0x0011D5E0
        c.ecx = R32(0x922EE8u);  // 00177C78 mov ecx, [0x00922EE8]
        LoadSS(c, 0, R32(0x83EB20u));  // 00177C7E movss xmm0, dword ptr [0x0083EB20]
        Push(c, c.ecx);  // 00177C86 push ecx
        Push(c, c.ecx);  // 00177C87 push ecx
        W32(c.esp + 0x3Cu, c.esp);  // 00177C88 mov [esp+0x3C], esp
        c.eax = c.esp;  // 00177C8C mov eax, esp
        Push(c, c.ecx);  // 00177C8E push ecx
        c.edx = c.esp + 0x48u;  // 00177C8F lea edx, [esp+0x48]
        c.ecx = c.esp;  // 00177C93 mov ecx, esp
        W32(c.esp + 0x40u, c.esp);  // 00177C95 mov [esp+0x40], esp
        Push(c, c.edx);  // 00177C99 push edx
        W8(c.esp + 0x124u, uint8_t(0x9u));  // 00177C9A mov byte ptr [esp+0x124], 0x09
        W32(c.eax, c.xmm[0].u[0]);  // 00177CA2 movss [eax], xmm0
        CallAt(c, 0x0011D5E0, 0x00177CAB);  // 00177CA6 call 0x0011D5E0
        W8(c.esp + 0x120u, uint8_t(0xAu));  // 00177CAB mov byte ptr [esp+0x120], 0x0A
        goto loc_00177CF4;  // 00177CB3 jmp 0x00177CF4
    }
    CallAt(c, 0x0011D5E0, 0x00177CBA);  // 00177CB5 call 0x0011D5E0
    LoadSS(c, 0, R32(0x83EB20u));  // 00177CBA movss xmm0, dword ptr [0x0083EB20]
    c.eax = 0x56CAF2EBu;  // 00177CC2 mov eax, 0x56CAF2EB
    Push(c, c.eax);  // 00177CC7 push eax
    Push(c, c.ecx);  // 00177CC8 push ecx
    W32(c.esp + 0x3Cu, c.esp);  // 00177CC9 mov [esp+0x3C], esp
    c.eax = c.esp;  // 00177CCD mov eax, esp
    Push(c, c.ecx);  // 00177CCF push ecx
    c.edx = c.esp + 0x48u;  // 00177CD0 lea edx, [esp+0x48]
    c.ecx = c.esp;  // 00177CD4 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 00177CD6 mov [esp+0x40], esp
    Push(c, c.edx);  // 00177CDA push edx
    W8(c.esp + 0x124u, uint8_t(0xBu));  // 00177CDB mov byte ptr [esp+0x124], 0x0B
    W32(c.eax, c.xmm[0].u[0]);  // 00177CE3 movss [eax], xmm0
    CallAt(c, 0x0011D5E0, 0x00177CEC);  // 00177CE7 call 0x0011D5E0
    W8(c.esp + 0x120u, uint8_t(0xCu));  // 00177CEC mov byte ptr [esp+0x120], 0x0C
loc_00177CF4:
    c.eax = R32(c.esi + 0x8u);  // 00177CF4 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 00177CF7 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 00177CFC jb 0x00177D0A
        c.eax = c.edi + 0x3u;  // 00177CFE lea eax, [edi+0x03]
        Push(c, c.eax);  // 00177D01 push eax
        c.ecx = c.esi;  // 00177D02 mov ecx, esi
        Push(c, c.edi);  // 00177D04 push edi
        CallAt(c, 0x00015A90, 0x00177D0A);  // 00177D05 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x34u);  // 00177D0A mov ecx, [esp+0x34]
    c.eax = R32(c.esi);  // 00177D0E mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00177D10 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 00177D13 push ecx
    Push(c, c.ecx);  // 00177D14 push ecx
    c.eax = c.eax + c.ebx;  // 00177D15 add eax, ebx
    c.ecx = c.esp;  // 00177D17 mov ecx, esp
    W8(c.esp + 0x128u, uint8_t(0x1u));  // 00177D19 mov byte ptr [esp+0x128], 0x01
    W32(c.ecx, c.edx);  // 00177D21 mov [ecx], edx
    W32(c.esp + 0x44u, c.esp);  // 00177D23 mov [esp+0x44], esp
    CallAt(c, 0x001C7600, 0x00177D2C);  // 00177D27 call 0x001C7600
    c.esp = c.esp + 0x1Cu;  // 00177D2C add esp, 0x1C
    W32(c.esp + 0x30u, c.ebp);  // 00177D2F mov [esp+0x30], ebp
loc_00177D33:
    c.eax = R32(c.esp + 0x11Cu);  // 00177D33 mov eax, [esp+0x11C]
    c.ecx = R32(c.esi + 0x8u);  // 00177D3A mov ecx, [esi+0x08]
    Push(c, c.eax);  // 00177D3D push eax
    c.eax = c.edi - 0x1u;  // 00177D3E lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00177D43 jb 0x00177D51
        c.ecx = c.edi + 0x3u;  // 00177D45 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00177D48 push ecx
        Push(c, c.edi);  // 00177D49 push edi
        c.ecx = c.esi;  // 00177D4A mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177D51);  // 00177D4C call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00177D51 mov ecx, [esi]
    c.ecx = c.ecx + c.ebx;  // 00177D53 add ecx, ebx
    Push(c, c.ecx);  // 00177D55 push ecx
    c.edx = c.esp;  // 00177D56 mov edx, esp
    W32(c.esp + 0x30u, c.esp);  // 00177D58 mov [esp+0x30], esp
    Push(c, c.edx);  // 00177D5C push edx
    CallAt(c, 0x0011A170, 0x00177D62);  // 00177D5D call 0x0011A170
    CallAt(c, 0x00169650, 0x00177D67);  // 00177D62 call 0x00169650
    c.esp = c.esp + 0x8u;  // 00177D67 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 00177D6A lea ecx, [esp+0x34]
    W8(c.esp + 0x10Cu, uint8_t(0x0u));  // 00177D6E mov byte ptr [esp+0x10C], 0x00
    CallAt(c, 0x0011D640, 0x00177D7B);  // 00177D76 call 0x0011D640
    c.eax = R32(c.esi + 0x8u);  // 00177D7B mov eax, [esi+0x08]
    c.edi = c.edi + 1u;  // 00177D7E inc edi
    c.edx = 0u;  // 00177D7F xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 00177D81 add ebx, 0x04
    c.ecx = c.edi - 0x1u;  // 00177D84 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00177D89 setl dl
    c.eax = c.edx;  // 00177D8C mov eax, edx
    if (c.eax != 0) goto loc_00177600;  // 00177D90 jnz 0x00177600
loc_00177D96:
    c.ebx = R32(c.esp + 0x24u);  // 00177D96 mov ebx, [esp+0x24]
    c.edi = 0u;  // 00177D9A xor edi, edi
    if (c.ebx == 0xFFFFFFFFu) goto loc_00177EC6;  // 00177D9F jz 0x00177EC6
    Push(c, 0x83AB88u);  // 00177DA5 push 0x83AB88
    c.ecx = c.esp + 0x28u;  // 00177DAA lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x00177DB3);  // 00177DAE call 0x0011EB50
    c.eax = R32(0x922EECu);  // 00177DB3 mov eax, [0x00922EEC]
    Push(c, c.eax);  // 00177DB8 push eax
    c.ecx = c.esp + 0x9Cu;  // 00177DB9 lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 00177DC0 push ecx
    W8(c.esp + 0x114u, uint8_t(0xDu));  // 00177DC1 mov byte ptr [esp+0x114], 0x0D
    CallAt(c, R32(0x922B20u), 0x00177DCF);  // 00177DC9 call [0x00922B20]
    c.edx = R32(c.eax);  // 00177DCF mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 00177DD1 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00177DD5 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 00177DD8 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 00177DDC mov edx, [eax+0x08]
    Push(c, c.edi);  // 00177DDF push edi
    c.eax = c.esp + 0x20u;  // 00177DE0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00177DE4 push eax
    c.ecx = c.esp + 0x34u;  // 00177DE5 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00177DE9 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00177DEA mov [esp+0x30], edx
    CallAt(c, R32(0x9222F0u), 0x00177DF4);  // 00177DEE call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00177DF4 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00177DF7 lea ecx, [esp+0x24]
    c.edi = c.eax;  // 00177DFB mov edi, eax
    W8(c.esp + 0x10Cu, uint8_t(0x0u));  // 00177DFD mov byte ptr [esp+0x10C], 0x00
    CallAt(c, 0x0011D640, 0x00177E0A);  // 00177E05 call 0x0011D640
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 00177E0D jb 0x00177E1E
        c.edx = c.ebx + 0x4u;  // 00177E0F lea edx, [ebx+0x04]
        Push(c, c.edx);  // 00177E12 push edx
        c.eax = c.ebx + 0x1u;  // 00177E13 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 00177E16 push eax
        c.ecx = c.esi;  // 00177E17 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177E1E);  // 00177E19 call 0x00015A90
    }
    c.ebp = R32(c.esi);  // 00177E1E mov ebp, [esi]
    c.eax = c.ebx * 4;  // 00177E20 lea eax, [ebx*4]
    Push(c, 0x14u);  // 00177E27 push 0x14
    W32(c.esp + 0x24u, c.eax);  // 00177E29 mov [esp+0x24], eax
    c.ebp = c.ebp + c.eax;  // 00177E2D add ebp, eax
    CallAt(c, R32(0x922928u), 0x00177E35);  // 00177E2F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00177E35 add esp, 0x04
    if (c.eax != 0) {  // 00177E3A jz 0x00177E5E
        W32(c.eax, 0x7F4A88u);  // 00177E3C mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x11FAC0u);  // 00177E42 mov dword ptr [eax+0x04], 0x11FAC0
        W32(c.eax + 0x8u, c.edi);  // 00177E49 mov [eax+0x08], edi
        c.ecx = R32(c.ebp);  // 00177E4C mov ecx, [ebp]
        c.ebp = R32(c.esp + 0x11Cu);  // 00177E4F mov ebp, [esp+0x11C]
        W32(c.eax + 0xCu, c.ecx);  // 00177E56 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.ebp);  // 00177E59 mov [eax+0x10], ebp
        goto loc_00177E67;  // 00177E5C jmp 0x00177E67
    }
    c.ebp = R32(c.esp + 0x11Cu);  // 00177E5E mov ebp, [esp+0x11C]
    c.eax = 0u;  // 00177E65 xor eax, eax
loc_00177E67:
    Push(c, 0x0u);  // 00177E67 push 0x00
    Push(c, c.eax);  // 00177E69 push eax
    Push(c, c.edi);  // 00177E6A push edi
    Push(c, 0x0u);  // 00177E6B push 0x00
    Push(c, 0x0u);  // 00177E6D push 0x00
    Push(c, 0x0u);  // 00177E6F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00177E77);  // 00177E71 call [0x0092216C]
    c.eax = R32(c.esi + 0x8u);  // 00177E77 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 00177E7A add esp, 0x18
    if (c.ebx >= c.eax) {  // 00177E7F jb 0x00177E8E
        c.edx = c.ebx + 0x4u;  // 00177E81 lea edx, [ebx+0x04]
        Push(c, c.edx);  // 00177E84 push edx
        c.ebx = c.ebx + 1u;  // 00177E85 inc ebx
        Push(c, c.ebx);  // 00177E86 push ebx
        c.ecx = c.esi;  // 00177E87 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177E8E);  // 00177E89 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00177E8E mov esi, [esi]
    c.eax = R32(c.esp + 0x20u);  // 00177E90 mov eax, [esp+0x20]
    Push(c, 0x14u);  // 00177E94 push 0x14
    c.esi = c.esi + c.eax;  // 00177E96 add esi, eax
    CallAt(c, R32(0x922928u), 0x00177E9E);  // 00177E98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00177E9E add esp, 0x04
    if (c.eax == 0) goto loc_00177FEF;  // 00177EA3 jz 0x00177FEF
    W32(c.eax, 0x7F4A88u);  // 00177EA9 mov dword ptr [eax], 0x7F4A88
    W32(c.eax + 0x4u, 0x11FB40u);  // 00177EAF mov dword ptr [eax+0x04], 0x11FB40
    W32(c.eax + 0x8u, c.edi);  // 00177EB6 mov [eax+0x08], edi
    c.ecx = R32(c.esi);  // 00177EB9 mov ecx, [esi]
    W32(c.eax + 0xCu, c.ecx);  // 00177EBB mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ebp);  // 00177EBE mov [eax+0x10], ebp
    goto loc_00177FF1;  // 00177EC1 jmp 0x00177FF1
loc_00177EC6:
    c.ebx = R32(c.esp + 0x30u);  // 00177EC6 mov ebx, [esp+0x30]
    if (c.ebx == 0xFFFFFFFFu) goto loc_00178018;  // 00177ECD jz 0x00178018
    Push(c, 0x83AB88u);  // 00177ED3 push 0x83AB88
    c.ecx = c.esp + 0x34u;  // 00177ED8 lea ecx, [esp+0x34]
    CallAt(c, 0x0011EB50, 0x00177EE1);  // 00177EDC call 0x0011EB50
    c.edx = R32(0x922EECu);  // 00177EE1 mov edx, [0x00922EEC]
    Push(c, c.edx);  // 00177EE7 push edx
    c.eax = c.esp + 0x9Cu;  // 00177EE8 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 00177EEF push eax
    W8(c.esp + 0x114u, uint8_t(0xEu));  // 00177EF0 mov byte ptr [esp+0x114], 0x0E
    CallAt(c, R32(0x922B20u), 0x00177EFE);  // 00177EF8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00177EFE mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 00177F00 mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00177F04 mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00177F07 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00177F0B mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00177F0E push 0x00
    c.ecx = c.esp + 0x20u;  // 00177F10 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00177F14 push ecx
    c.edx = c.esp + 0x40u;  // 00177F15 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00177F19 push edx
    W32(c.esp + 0x30u, c.eax);  // 00177F1A mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x00177F24);  // 00177F1E call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00177F24 add esp, 0x14
    c.ecx = c.esp + 0x30u;  // 00177F27 lea ecx, [esp+0x30]
    c.edi = c.eax;  // 00177F2B mov edi, eax
    W8(c.esp + 0x10Cu, uint8_t(0x0u));  // 00177F2D mov byte ptr [esp+0x10C], 0x00
    CallAt(c, 0x0011D640, 0x00177F3A);  // 00177F35 call 0x0011D640
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 00177F3D jb 0x00177F4E
        c.eax = c.ebx + 0x4u;  // 00177F3F lea eax, [ebx+0x04]
        Push(c, c.eax);  // 00177F42 push eax
        c.ecx = c.ebx + 0x1u;  // 00177F43 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 00177F46 push ecx
        c.ecx = c.esi;  // 00177F47 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177F4E);  // 00177F49 call 0x00015A90
    }
    c.ebp = R32(c.esi);  // 00177F4E mov ebp, [esi]
    c.eax = c.ebx * 4;  // 00177F50 lea eax, [ebx*4]
    Push(c, 0x14u);  // 00177F57 push 0x14
    W32(c.esp + 0x24u, c.eax);  // 00177F59 mov [esp+0x24], eax
    c.ebp = c.ebp + c.eax;  // 00177F5D add ebp, eax
    CallAt(c, R32(0x922928u), 0x00177F65);  // 00177F5F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00177F65 add esp, 0x04
    if (c.eax != 0) {  // 00177F6A jz 0x00177F8E
        W32(c.eax, 0x7F4A88u);  // 00177F6C mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x4u, 0x11FAC0u);  // 00177F72 mov dword ptr [eax+0x04], 0x11FAC0
        W32(c.eax + 0x8u, c.edi);  // 00177F79 mov [eax+0x08], edi
        c.edx = R32(c.ebp);  // 00177F7C mov edx, [ebp]
        c.ebp = R32(c.esp + 0x11Cu);  // 00177F7F mov ebp, [esp+0x11C]
        W32(c.eax + 0xCu, c.edx);  // 00177F86 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebp);  // 00177F89 mov [eax+0x10], ebp
        goto loc_00177F97;  // 00177F8C jmp 0x00177F97
    }
    c.ebp = R32(c.esp + 0x11Cu);  // 00177F8E mov ebp, [esp+0x11C]
    c.eax = 0u;  // 00177F95 xor eax, eax
loc_00177F97:
    Push(c, 0x0u);  // 00177F97 push 0x00
    Push(c, c.eax);  // 00177F99 push eax
    Push(c, c.edi);  // 00177F9A push edi
    Push(c, 0x0u);  // 00177F9B push 0x00
    Push(c, 0x0u);  // 00177F9D push 0x00
    Push(c, 0x0u);  // 00177F9F push 0x00
    CallAt(c, R32(0x92216Cu), 0x00177FA7);  // 00177FA1 call [0x0092216C]
    c.eax = R32(c.esi + 0x8u);  // 00177FA7 mov eax, [esi+0x08]
    c.esp = c.esp + 0x18u;  // 00177FAA add esp, 0x18
    if (c.ebx >= c.eax) {  // 00177FAF jb 0x00177FBE
        c.eax = c.ebx + 0x4u;  // 00177FB1 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 00177FB4 push eax
        c.ebx = c.ebx + 1u;  // 00177FB5 inc ebx
        Push(c, c.ebx);  // 00177FB6 push ebx
        c.ecx = c.esi;  // 00177FB7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00177FBE);  // 00177FB9 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00177FBE mov esi, [esi]
    c.eax = R32(c.esp + 0x20u);  // 00177FC0 mov eax, [esp+0x20]
    Push(c, 0x14u);  // 00177FC4 push 0x14
    c.esi = c.esi + c.eax;  // 00177FC6 add esi, eax
    CallAt(c, R32(0x922928u), 0x00177FCE);  // 00177FC8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00177FCE add esp, 0x04
    if (c.eax == 0) goto loc_00177FEF;  // 00177FD3 jz 0x00177FEF
    W32(c.eax, 0x7F4A88u);  // 00177FD5 mov dword ptr [eax], 0x7F4A88
    W32(c.eax + 0x4u, 0x11FB00u);  // 00177FDB mov dword ptr [eax+0x04], 0x11FB00
    W32(c.eax + 0x8u, c.edi);  // 00177FE2 mov [eax+0x08], edi
    c.ecx = R32(c.esi);  // 00177FE5 mov ecx, [esi]
    W32(c.eax + 0xCu, c.ecx);  // 00177FE7 mov [eax+0x0C], ecx
    W32(c.eax + 0x10u, c.ebp);  // 00177FEA mov [eax+0x10], ebp
    goto loc_00177FF1;  // 00177FED jmp 0x00177FF1
loc_00177FEF:
    c.eax = 0u;  // 00177FEF xor eax, eax
loc_00177FF1:
    Push(c, 0x0u);  // 00177FF1 push 0x00
    Push(c, c.eax);  // 00177FF3 push eax
    Push(c, c.edi);  // 00177FF4 push edi
    Push(c, 0x0u);  // 00177FF5 push 0x00
    Push(c, 0x0u);  // 00177FF7 push 0x00
    Push(c, 0x0u);  // 00177FF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00178001);  // 00177FFB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00178001 add esp, 0x18
    Push(c, c.ebp);  // 00178004 push ebp
    Push(c, c.ecx);  // 00178005 push ecx
    c.eax = c.esp;  // 00178006 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00178008 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 0017800C mov [eax], edi
    CallAt(c, 0x0011E570, 0x00178013);  // 0017800E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00178013 add esp, 0x08
    goto loc_0017801F;  // 00178016 jmp 0x0017801F
loc_00178018:
    c.ebp = R32(c.esp + 0x11Cu);  // 00178018 mov ebp, [esp+0x11C]
loc_0017801F:
    c.edx = R32(c.esp + 0x114u);  // 0017801F mov edx, [esp+0x114]
    Push(c, c.ebp);  // 00178026 push ebp
    Push(c, c.edx);  // 00178027 push edx
    CallAt(c, R32(0x9221A4u), 0x0017802E);  // 00178028 call [0x009221A4]
    Push(c, c.edi);  // 0017802E push edi
    CallAt(c, R32(0x922214u), 0x00178035);  // 0017802F call [0x00922214]
    c.esp = c.esp + 0xCu;  // 00178035 add esp, 0x0C
    if (c.eax != 0) {  // 0017803A jz 0x00178046
        Push(c, c.edi);  // 0017803C push edi
        CallAt(c, R32(0x922540u), 0x00178043);  // 0017803D call [0x00922540]
        c.esp = c.esp + 0x4u;  // 00178043 add esp, 0x04
    }
    c.ecx = c.esp + 0x120u;  // 00178046 lea ecx, [esp+0x120]
    W32(c.esp + 0x10Cu, 0xFFFFFFFFu);  // 0017804D mov dword ptr [esp+0x10C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0017805D);  // 00178058 call 0x0011D640
    c.ecx = R32(c.esp + 0x104u);  // 0017805D mov ecx, [esp+0x104]
    c.edi = Pop(c);  // 00178064 pop edi
    c.esi = Pop(c);  // 00178065 pop esi
    c.ebp = Pop(c);  // 00178066 pop ebp
    W32(c.fs_base, c.ecx);  // 00178067 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0017806E pop ebx
    c.esp = c.esp + 0x100u;  // 0017806F add esp, 0x100
    return Ret(c);  // 00178075 ret
}

}  // namespace
}  // namespace decomp

namespace decomp::exact {
using regs::R32, regs::W32, regs::R16, regs::W16, regs::R8, regs::W8, regs::F, regs::Push, regs::Pop, regs::CallAt, regs::Jump, regs::Ret,
    regs::LoadSS, regs::SetLow8, regs::SetHigh8, regs::SetLow16;
// BroScr_AnimHandles_generic_human (001240A0): (eax the animation's key, ecx where to read the handle to or 0, edx the new handle) the generic_human animation tree's handles: a search tree of compares over the keys' hashes, one leaf for each; the handle read with ecx, else set to edx; 0 for a key it does not have
static void BroScr_AnimHandles_generic_human(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    if (c.eax <= 0x802B7918u) {  // 001240A5 jnbe 0x001243F0
        if (c.eax != 0x802B7918u) {  // 001240AB jz 0x001243D6
            if (c.eax <= 0x5280AA6Du) {  // 001240B6 jnbe 0x0012426B
                if (c.eax != 0x5280AA6Du) {  // 001240BC jz 0x00124250
                    if (c.eax <= 0xF81E615u) {  // 001240C7 jnbe 0x0012419F
                        if (c.eax != 0xF81E615u) {  // 001240CD jz 0x00124184
                            if (c.eax <= 0x3517AAFu) {  // 001240D8 jnbe 0x0012413D
                                if (c.eax != 0x3517AAFu) {  // 001240DA jz 0x00124123
                                    if (c.eax != 0x321E817u) {  // 001240E1 jz 0x00124108
                                        if (c.eax != 0x3265FD7u) goto loc_001246F5;  // 001240E8 jnz 0x001246F5
                                        if (c.ecx != 0) {  // 001240F0 jz 0x001240FF
                                            c.eax = R32(0x8CD35Cu);  // 001240F2 mov eax, [0x008CD35C]
                                            W32(c.ecx, c.eax);  // 001240F7 mov [ecx], eax
                                            c.eax = R32(0x8CD35Cu);  // 001240F9 mov eax, [0x008CD35C]
                                            return Ret(c);  // 001240FE ret
                                        }
                                        W32(0x8CD35Cu, c.edx);  // 001240FF mov [0x008CD35C], edx
                                        c.eax = c.edx;  // 00124105 mov eax, edx
                                        return Ret(c);  // 00124107 ret
                                    }
                                    if (c.ecx != 0) {  // 0012410A jz 0x0012411A
                                        c.edx = R32(0x8CD350u);  // 0012410C mov edx, [0x008CD350]
                                        W32(c.ecx, c.edx);  // 00124112 mov [ecx], edx
                                        c.eax = R32(0x8CD350u);  // 00124114 mov eax, [0x008CD350]
                                        return Ret(c);  // 00124119 ret
                                    }
                                    W32(0x8CD350u, c.edx);  // 0012411A mov [0x008CD350], edx
                                    c.eax = c.edx;  // 00124120 mov eax, edx
                                    return Ret(c);  // 00124122 ret
                                }
                                if (c.ecx != 0) {  // 00124125 jz 0x00124134
                                    c.eax = R32(0x8CD29Cu);  // 00124127 mov eax, [0x008CD29C]
                                    W32(c.ecx, c.eax);  // 0012412C mov [ecx], eax
                                    c.eax = R32(0x8CD29Cu);  // 0012412E mov eax, [0x008CD29C]
                                    return Ret(c);  // 00124133 ret
                                }
                                W32(0x8CD29Cu, c.edx);  // 00124134 mov [0x008CD29C], edx
                                c.eax = c.edx;  // 0012413A mov eax, edx
                                return Ret(c);  // 0012413C ret
                            }
                            if (c.eax != 0x356CD6Fu) {  // 00124142 jz 0x0012416A
                                if (c.eax != 0xF81E60Bu) goto loc_001246F5;  // 00124149 jnz 0x001246F5
                                if (c.ecx != 0) {  // 00124151 jz 0x00124161
                                    c.edx = R32(0x8CD224u);  // 00124153 mov edx, [0x008CD224]
                                    W32(c.ecx, c.edx);  // 00124159 mov [ecx], edx
                                    c.eax = R32(0x8CD224u);  // 0012415B mov eax, [0x008CD224]
                                    return Ret(c);  // 00124160 ret
                                }
                                W32(0x8CD224u, c.edx);  // 00124161 mov [0x008CD224], edx
                                c.eax = c.edx;  // 00124167 mov eax, edx
                                return Ret(c);  // 00124169 ret
                            }
                            if (c.ecx != 0) {  // 0012416C jz 0x0012417B
                                c.eax = R32(0x8CD2A8u);  // 0012416E mov eax, [0x008CD2A8]
                                W32(c.ecx, c.eax);  // 00124173 mov [ecx], eax
                                c.eax = R32(0x8CD2A8u);  // 00124175 mov eax, [0x008CD2A8]
                                return Ret(c);  // 0012417A ret
                            }
                            W32(0x8CD2A8u, c.edx);  // 0012417B mov [0x008CD2A8], edx
                            c.eax = c.edx;  // 00124181 mov eax, edx
                            return Ret(c);  // 00124183 ret
                        }
                        if (c.ecx != 0) {  // 00124186 jz 0x00124196
                            c.edx = R32(0x8CD218u);  // 00124188 mov edx, [0x008CD218]
                            W32(c.ecx, c.edx);  // 0012418E mov [ecx], edx
                            c.eax = R32(0x8CD218u);  // 00124190 mov eax, [0x008CD218]
                            return Ret(c);  // 00124195 ret
                        }
                        W32(0x8CD218u, c.edx);  // 00124196 mov [0x008CD218], edx
                        c.eax = c.edx;  // 0012419C mov eax, edx
                        return Ret(c);  // 0012419E ret
                    }
                    if (c.eax <= 0x3B0C455Bu) {  // 001241A4 jnbe 0x00124209
                        if (c.eax != 0x3B0C455Bu) {  // 001241A6 jz 0x001241EF
                            if (c.eax != 0x1FCECB58u) {  // 001241AD jz 0x001241D4
                                if (c.eax != 0x2C80A44Cu) goto loc_001246F5;  // 001241B4 jnz 0x001246F5
                                if (c.ecx != 0) {  // 001241BC jz 0x001241CB
                                    c.eax = R32(0x8CD3D4u);  // 001241BE mov eax, [0x008CD3D4]
                                    W32(c.ecx, c.eax);  // 001241C3 mov [ecx], eax
                                    c.eax = R32(0x8CD3D4u);  // 001241C5 mov eax, [0x008CD3D4]
                                    return Ret(c);  // 001241CA ret
                                }
                                W32(0x8CD3D4u, c.edx);  // 001241CB mov [0x008CD3D4], edx
                                c.eax = c.edx;  // 001241D1 mov eax, edx
                                return Ret(c);  // 001241D3 ret
                            }
                            if (c.ecx != 0) {  // 001241D6 jz 0x001241E6
                                c.edx = R32(0x8CD254u);  // 001241D8 mov edx, [0x008CD254]
                                W32(c.ecx, c.edx);  // 001241DE mov [ecx], edx
                                c.eax = R32(0x8CD254u);  // 001241E0 mov eax, [0x008CD254]
                                return Ret(c);  // 001241E5 ret
                            }
                            W32(0x8CD254u, c.edx);  // 001241E6 mov [0x008CD254], edx
                            c.eax = c.edx;  // 001241EC mov eax, edx
                            return Ret(c);  // 001241EE ret
                        }
                        if (c.ecx != 0) {  // 001241F1 jz 0x00124200
                            c.eax = R32(0x8CD3E0u);  // 001241F3 mov eax, [0x008CD3E0]
                            W32(c.ecx, c.eax);  // 001241F8 mov [ecx], eax
                            c.eax = R32(0x8CD3E0u);  // 001241FA mov eax, [0x008CD3E0]
                            return Ret(c);  // 001241FF ret
                        }
                        W32(0x8CD3E0u, c.edx);  // 00124200 mov [0x008CD3E0], edx
                        c.eax = c.edx;  // 00124206 mov eax, edx
                        return Ret(c);  // 00124208 ret
                    }
                    if (c.eax != 0x47FF55D3u) {  // 0012420E jz 0x00124236
                        if (c.eax != 0x4BF2C2C8u) goto loc_001246F5;  // 00124215 jnz 0x001246F5
                        if (c.ecx != 0) {  // 0012421D jz 0x0012422D
                            c.edx = R32(0x8CD368u);  // 0012421F mov edx, [0x008CD368]
                            W32(c.ecx, c.edx);  // 00124225 mov [ecx], edx
                            c.eax = R32(0x8CD368u);  // 00124227 mov eax, [0x008CD368]
                            return Ret(c);  // 0012422C ret
                        }
                        W32(0x8CD368u, c.edx);  // 0012422D mov [0x008CD368], edx
                        c.eax = c.edx;  // 00124233 mov eax, edx
                        return Ret(c);  // 00124235 ret
                    }
                    if (c.ecx != 0) {  // 00124238 jz 0x00124247
                        c.eax = R32(0x8CD32Cu);  // 0012423A mov eax, [0x008CD32C]
                        W32(c.ecx, c.eax);  // 0012423F mov [ecx], eax
                        c.eax = R32(0x8CD32Cu);  // 00124241 mov eax, [0x008CD32C]
                        return Ret(c);  // 00124246 ret
                    }
                    W32(0x8CD32Cu, c.edx);  // 00124247 mov [0x008CD32C], edx
                    c.eax = c.edx;  // 0012424D mov eax, edx
                    return Ret(c);  // 0012424F ret
                }
                if (c.ecx != 0) {  // 00124252 jz 0x00124262
                    c.edx = R32(0x8CD3BCu);  // 00124254 mov edx, [0x008CD3BC]
                    W32(c.ecx, c.edx);  // 0012425A mov [ecx], edx
                    c.eax = R32(0x8CD3BCu);  // 0012425C mov eax, [0x008CD3BC]
                    return Ret(c);  // 00124261 ret
                }
                W32(0x8CD3BCu, c.edx);  // 00124262 mov [0x008CD3BC], edx
                c.eax = c.edx;  // 00124268 mov eax, edx
                return Ret(c);  // 0012426A ret
            }
            if (c.eax <= 0x74B7B803u) {  // 00124270 jnbe 0x00124346
                if (c.eax != 0x74B7B803u) {  // 00124276 jz 0x0012432B
                    if (c.eax <= 0x6FFF55D3u) {  // 00124281 jnbe 0x001242E6
                        if (c.eax != 0x6FFF55D3u) {  // 00124283 jz 0x001242CC
                            if (c.eax != 0x60077405u) {  // 0012428A jz 0x001242B1
                                if (c.eax != 0x69FE35D2u) goto loc_001246F5;  // 00124291 jnz 0x001246F5
                                if (c.ecx != 0) {  // 00124299 jz 0x001242A8
                                    c.eax = R32(0x8CD2F0u);  // 0012429B mov eax, [0x008CD2F0]
                                    W32(c.ecx, c.eax);  // 001242A0 mov [ecx], eax
                                    c.eax = R32(0x8CD2F0u);  // 001242A2 mov eax, [0x008CD2F0]
                                    return Ret(c);  // 001242A7 ret
                                }
                                W32(0x8CD2F0u, c.edx);  // 001242A8 mov [0x008CD2F0], edx
                                c.eax = c.edx;  // 001242AE mov eax, edx
                                return Ret(c);  // 001242B0 ret
                            }
                            if (c.ecx != 0) {  // 001242B3 jz 0x001242C3
                                c.edx = R32(0x8CD2D8u);  // 001242B5 mov edx, [0x008CD2D8]
                                W32(c.ecx, c.edx);  // 001242BB mov [ecx], edx
                                c.eax = R32(0x8CD2D8u);  // 001242BD mov eax, [0x008CD2D8]
                                return Ret(c);  // 001242C2 ret
                            }
                            W32(0x8CD2D8u, c.edx);  // 001242C3 mov [0x008CD2D8], edx
                            c.eax = c.edx;  // 001242C9 mov eax, edx
                            return Ret(c);  // 001242CB ret
                        }
                        if (c.ecx != 0) {  // 001242CE jz 0x001242DD
                            c.eax = R32(0x8CD2CCu);  // 001242D0 mov eax, [0x008CD2CC]
                            W32(c.ecx, c.eax);  // 001242D5 mov [ecx], eax
                            c.eax = R32(0x8CD2CCu);  // 001242D7 mov eax, [0x008CD2CC]
                            return Ret(c);  // 001242DC ret
                        }
                        W32(0x8CD2CCu, c.edx);  // 001242DD mov [0x008CD2CC], edx
                        c.eax = c.edx;  // 001242E3 mov eax, edx
                        return Ret(c);  // 001242E5 ret
                    }
                    ua = c.eax; ub = 0x73519BAAu;
                    c.eax = c.eax - 0x73519BAAu;  // 001242E6 sub eax, 0x73519BAA
                    if (ua != ub) {  // 001242EB jz 0x00124311
                        ua = c.eax; ub = 0xAu;
                        c.eax = c.eax - 0xAu;  // 001242ED sub eax, 0x0A
                        if (ua != ub) goto loc_001246F5;  // 001242F0 jnz 0x001246F5
                        if (c.ecx != 0) {  // 001242F8 jz 0x00124308
                            c.edx = R32(0x8CD1E8u);  // 001242FA mov edx, [0x008CD1E8]
                            W32(c.ecx, c.edx);  // 00124300 mov [ecx], edx
                            c.eax = R32(0x8CD1E8u);  // 00124302 mov eax, [0x008CD1E8]
                            return Ret(c);  // 00124307 ret
                        }
                        W32(0x8CD1E8u, c.edx);  // 00124308 mov [0x008CD1E8], edx
                        c.eax = c.edx;  // 0012430E mov eax, edx
                        return Ret(c);  // 00124310 ret
                    }
                    if (c.ecx != 0) {  // 00124313 jz 0x00124322
                        c.eax = R32(0x8CD1DCu);  // 00124315 mov eax, [0x008CD1DC]
                        W32(c.ecx, c.eax);  // 0012431A mov [ecx], eax
                        c.eax = R32(0x8CD1DCu);  // 0012431C mov eax, [0x008CD1DC]
                        return Ret(c);  // 00124321 ret
                    }
                    W32(0x8CD1DCu, c.edx);  // 00124322 mov [0x008CD1DC], edx
                    c.eax = c.edx;  // 00124328 mov eax, edx
                    return Ret(c);  // 0012432A ret
                }
                if (c.ecx != 0) {  // 0012432D jz 0x0012433D
                    c.edx = R32(0x8CD20Cu);  // 0012432F mov edx, [0x008CD20C]
                    W32(c.ecx, c.edx);  // 00124335 mov [ecx], edx
                    c.eax = R32(0x8CD20Cu);  // 00124337 mov eax, [0x008CD20C]
                    return Ret(c);  // 0012433C ret
                }
                W32(0x8CD20Cu, c.edx);  // 0012433D mov [0x008CD20C], edx
                c.eax = c.edx;  // 00124343 mov eax, edx
                return Ret(c);  // 00124345 ret
            }
            if (c.eax <= 0x79D75215u) {  // 0012434B jnbe 0x001243B0
                if (c.eax != 0x79D75215u) {  // 0012434D jz 0x00124396
                    if (c.eax != 0x74B7B81Du) {  // 00124354 jz 0x0012437B
                        if (c.eax != 0x79D042AAu) goto loc_001246F5;  // 0012435B jnz 0x001246F5
                        if (c.ecx != 0) {  // 00124363 jz 0x00124372
                            c.eax = R32(0x8CD3B0u);  // 00124365 mov eax, [0x008CD3B0]
                            W32(c.ecx, c.eax);  // 0012436A mov [ecx], eax
                            c.eax = R32(0x8CD3B0u);  // 0012436C mov eax, [0x008CD3B0]
                            return Ret(c);  // 00124371 ret
                        }
                        W32(0x8CD3B0u, c.edx);  // 00124372 mov [0x008CD3B0], edx
                        c.eax = c.edx;  // 00124378 mov eax, edx
                        return Ret(c);  // 0012437A ret
                    }
                    if (c.ecx != 0) {  // 0012437D jz 0x0012438D
                        c.edx = R32(0x8CD200u);  // 0012437F mov edx, [0x008CD200]
                        W32(c.ecx, c.edx);  // 00124385 mov [ecx], edx
                        c.eax = R32(0x8CD200u);  // 00124387 mov eax, [0x008CD200]
                        return Ret(c);  // 0012438C ret
                    }
                    W32(0x8CD200u, c.edx);  // 0012438D mov [0x008CD200], edx
                    c.eax = c.edx;  // 00124393 mov eax, edx
                    return Ret(c);  // 00124395 ret
                }
                if (c.ecx != 0) {  // 00124398 jz 0x001243A7
                    c.eax = R32(0x8CD3C8u);  // 0012439A mov eax, [0x008CD3C8]
                    W32(c.ecx, c.eax);  // 0012439F mov [ecx], eax
                    c.eax = R32(0x8CD3C8u);  // 001243A1 mov eax, [0x008CD3C8]
                    return Ret(c);  // 001243A6 ret
                }
                W32(0x8CD3C8u, c.edx);  // 001243A7 mov [0x008CD3C8], edx
                c.eax = c.edx;  // 001243AD mov eax, edx
                return Ret(c);  // 001243AF ret
            }
            if (c.eax != 0x7DA855DDu) goto loc_001246F5;  // 001243B5 jnz 0x001246F5
            if (c.ecx != 0) {  // 001243BD jz 0x001243CD
                c.edx = R32(0x8CD374u);  // 001243BF mov edx, [0x008CD374]
                W32(c.ecx, c.edx);  // 001243C5 mov [ecx], edx
                c.eax = R32(0x8CD374u);  // 001243C7 mov eax, [0x008CD374]
                return Ret(c);  // 001243CC ret
            }
            W32(0x8CD374u, c.edx);  // 001243CD mov [0x008CD374], edx
            c.eax = c.edx;  // 001243D3 mov eax, edx
            return Ret(c);  // 001243D5 ret
        }
        if (c.ecx != 0) {  // 001243D8 jz 0x001243E7
            c.eax = R32(0x8CD344u);  // 001243DA mov eax, [0x008CD344]
            W32(c.ecx, c.eax);  // 001243DF mov [ecx], eax
            c.eax = R32(0x8CD344u);  // 001243E1 mov eax, [0x008CD344]
            return Ret(c);  // 001243E6 ret
        }
        W32(0x8CD344u, c.edx);  // 001243E7 mov [0x008CD344], edx
        c.eax = c.edx;  // 001243ED mov eax, edx
        return Ret(c);  // 001243EF ret
    }
    if (c.eax <= 0xB0051262u) {  // 001243F5 jnbe 0x001245AA
        if (c.eax != 0xB0051262u) {  // 001243FB jz 0x00124590
            if (c.eax <= 0x9D9F7E09u) {  // 00124406 jnbe 0x001244DE
                if (c.eax != 0x9D9F7E09u) {  // 0012440C jz 0x001244C4
                    if (c.eax <= 0x98FE2345u) {  // 00124417 jnbe 0x0012447D
                        if (c.eax != 0x98FE2345u) {  // 00124419 jz 0x00124462
                            if (c.eax != 0x851EDF87u) {  // 00124420 jz 0x00124448
                                if (c.eax != 0x9639E845u) goto loc_001246F5;  // 00124427 jnz 0x001246F5
                                if (c.ecx != 0) {  // 0012442F jz 0x0012443F
                                    c.edx = R32(0x8CD26Cu);  // 00124431 mov edx, [0x008CD26C]
                                    W32(c.ecx, c.edx);  // 00124437 mov [ecx], edx
                                    c.eax = R32(0x8CD26Cu);  // 00124439 mov eax, [0x008CD26C]
                                    return Ret(c);  // 0012443E ret
                                }
                                W32(0x8CD26Cu, c.edx);  // 0012443F mov [0x008CD26C], edx
                                c.eax = c.edx;  // 00124445 mov eax, edx
                                return Ret(c);  // 00124447 ret
                            }
                            if (c.ecx != 0) {  // 0012444A jz 0x00124459
                                c.eax = R32(0x8CD284u);  // 0012444C mov eax, [0x008CD284]
                                W32(c.ecx, c.eax);  // 00124451 mov [ecx], eax
                                c.eax = R32(0x8CD284u);  // 00124453 mov eax, [0x008CD284]
                                return Ret(c);  // 00124458 ret
                            }
                            W32(0x8CD284u, c.edx);  // 00124459 mov [0x008CD284], edx
                            c.eax = c.edx;  // 0012445F mov eax, edx
                            return Ret(c);  // 00124461 ret
                        }
                        if (c.ecx != 0) {  // 00124464 jz 0x00124474
                            c.edx = R32(0x8CD248u);  // 00124466 mov edx, [0x008CD248]
                            W32(c.ecx, c.edx);  // 0012446C mov [ecx], edx
                            c.eax = R32(0x8CD248u);  // 0012446E mov eax, [0x008CD248]
                            return Ret(c);  // 00124473 ret
                        }
                        W32(0x8CD248u, c.edx);  // 00124474 mov [0x008CD248], edx
                        c.eax = c.edx;  // 0012447A mov eax, edx
                        return Ret(c);  // 0012447C ret
                    }
                    if (c.eax != 0x994AC2B9u) {  // 00124482 jz 0x001244A9
                        if (c.eax != 0x9C010ED7u) goto loc_001246F5;  // 00124489 jnz 0x001246F5
                        if (c.ecx != 0) {  // 00124491 jz 0x001244A0
                            c.eax = R32(0x8CD338u);  // 00124493 mov eax, [0x008CD338]
                            W32(c.ecx, c.eax);  // 00124498 mov [ecx], eax
                            c.eax = R32(0x8CD338u);  // 0012449A mov eax, [0x008CD338]
                            return Ret(c);  // 0012449F ret
                        }
                        W32(0x8CD338u, c.edx);  // 001244A0 mov [0x008CD338], edx
                        c.eax = c.edx;  // 001244A6 mov eax, edx
                        return Ret(c);  // 001244A8 ret
                    }
                    if (c.ecx != 0) {  // 001244AB jz 0x001244BB
                        c.edx = R32(0x8CD314u);  // 001244AD mov edx, [0x008CD314]
                        W32(c.ecx, c.edx);  // 001244B3 mov [ecx], edx
                        c.eax = R32(0x8CD314u);  // 001244B5 mov eax, [0x008CD314]
                        return Ret(c);  // 001244BA ret
                    }
                    W32(0x8CD314u, c.edx);  // 001244BB mov [0x008CD314], edx
                    c.eax = c.edx;  // 001244C1 mov eax, edx
                    return Ret(c);  // 001244C3 ret
                }
                if (c.ecx != 0) {  // 001244C6 jz 0x001244D5
                    c.eax = R32(0x8CD3A4u);  // 001244C8 mov eax, [0x008CD3A4]
                    W32(c.ecx, c.eax);  // 001244CD mov [ecx], eax
                    c.eax = R32(0x8CD3A4u);  // 001244CF mov eax, [0x008CD3A4]
                    return Ret(c);  // 001244D4 ret
                }
                W32(0x8CD3A4u, c.edx);  // 001244D5 mov [0x008CD3A4], edx
                c.eax = c.edx;  // 001244DB mov eax, edx
                return Ret(c);  // 001244DD ret
            }
            if (c.eax <= 0x9F49E345u) {  // 001244E3 jnbe 0x00124549
                if (c.eax != 0x9F49E345u) {  // 001244E5 jz 0x0012452E
                    if (c.eax != 0x9F0635D2u) {  // 001244EC jz 0x00124514
                        if (c.eax != 0x9F0D36EDu) goto loc_001246F5;  // 001244F3 jnz 0x001246F5
                        if (c.ecx != 0) {  // 001244FB jz 0x0012450B
                            c.edx = R32(0x8CD260u);  // 001244FD mov edx, [0x008CD260]
                            W32(c.ecx, c.edx);  // 00124503 mov [ecx], edx
                            c.eax = R32(0x8CD260u);  // 00124505 mov eax, [0x008CD260]
                            return Ret(c);  // 0012450A ret
                        }
                        W32(0x8CD260u, c.edx);  // 0012450B mov [0x008CD260], edx
                        c.eax = c.edx;  // 00124511 mov eax, edx
                        return Ret(c);  // 00124513 ret
                    }
                    if (c.ecx != 0) {  // 00124516 jz 0x00124525
                        c.eax = R32(0x8CD308u);  // 00124518 mov eax, [0x008CD308]
                        W32(c.ecx, c.eax);  // 0012451D mov [ecx], eax
                        c.eax = R32(0x8CD308u);  // 0012451F mov eax, [0x008CD308]
                        return Ret(c);  // 00124524 ret
                    }
                    W32(0x8CD308u, c.edx);  // 00124525 mov [0x008CD308], edx
                    c.eax = c.edx;  // 0012452B mov eax, edx
                    return Ret(c);  // 0012452D ret
                }
                if (c.ecx != 0) {  // 00124530 jz 0x00124540
                    c.edx = R32(0x8CD230u);  // 00124532 mov edx, [0x008CD230]
                    W32(c.ecx, c.edx);  // 00124538 mov [ecx], edx
                    c.eax = R32(0x8CD230u);  // 0012453A mov eax, [0x008CD230]
                    return Ret(c);  // 0012453F ret
                }
                W32(0x8CD230u, c.edx);  // 00124540 mov [0x008CD230], edx
                c.eax = c.edx;  // 00124546 mov eax, edx
                return Ret(c);  // 00124548 ret
            }
            if (c.eax != 0xA24D9404u) {  // 0012454E jz 0x00124575
                if (c.eax != 0xA3D1531Bu) goto loc_001246F5;  // 00124555 jnz 0x001246F5
                if (c.ecx != 0) {  // 0012455D jz 0x0012456C
                    c.eax = R32(0x8CD290u);  // 0012455F mov eax, [0x008CD290]
                    W32(c.ecx, c.eax);  // 00124564 mov [ecx], eax
                    c.eax = R32(0x8CD290u);  // 00124566 mov eax, [0x008CD290]
                    return Ret(c);  // 0012456B ret
                }
                W32(0x8CD290u, c.edx);  // 0012456C mov [0x008CD290], edx
                c.eax = c.edx;  // 00124572 mov eax, edx
                return Ret(c);  // 00124574 ret
            }
            if (c.ecx != 0) {  // 00124577 jz 0x00124587
                c.edx = R32(0x8CD380u);  // 00124579 mov edx, [0x008CD380]
                W32(c.ecx, c.edx);  // 0012457F mov [ecx], edx
                c.eax = R32(0x8CD380u);  // 00124581 mov eax, [0x008CD380]
                return Ret(c);  // 00124586 ret
            }
            W32(0x8CD380u, c.edx);  // 00124587 mov [0x008CD380], edx
            c.eax = c.edx;  // 0012458D mov eax, edx
            return Ret(c);  // 0012458F ret
        }
        if (c.ecx != 0) {  // 00124592 jz 0x001245A1
            c.eax = R32(0x8CD3ECu);  // 00124594 mov eax, [0x008CD3EC]
            W32(c.ecx, c.eax);  // 00124599 mov [ecx], eax
            c.eax = R32(0x8CD3ECu);  // 0012459B mov eax, [0x008CD3EC]
            return Ret(c);  // 001245A0 ret
        }
        W32(0x8CD3ECu, c.edx);  // 001245A1 mov [0x008CD3EC], edx
        c.eax = c.edx;  // 001245A7 mov eax, edx
        return Ret(c);  // 001245A9 ret
    }
    if (c.eax <= 0xCB4FA4B1u) {  // 001245AF jnbe 0x00124687
        if (c.eax != 0xCB4FA4B1u) {  // 001245B5 jz 0x0012466D
            if (c.eax <= 0xC737AB59u) {  // 001245C0 jnbe 0x00124626
                if (c.eax != 0xC737AB59u) {  // 001245C2 jz 0x0012460B
                    if (c.eax != 0xC23FAFB1u) {  // 001245C9 jz 0x001245F1
                        if (c.eax != 0xC37FAFB1u) goto loc_001246F5;  // 001245D0 jnz 0x001246F5
                        if (c.ecx != 0) {  // 001245D8 jz 0x001245E8
                            c.edx = R32(0x8CD2C0u);  // 001245DA mov edx, [0x008CD2C0]
                            W32(c.ecx, c.edx);  // 001245E0 mov [ecx], edx
                            c.eax = R32(0x8CD2C0u);  // 001245E2 mov eax, [0x008CD2C0]
                            return Ret(c);  // 001245E7 ret
                        }
                        W32(0x8CD2C0u, c.edx);  // 001245E8 mov [0x008CD2C0], edx
                        c.eax = c.edx;  // 001245EE mov eax, edx
                        return Ret(c);  // 001245F0 ret
                    }
                    if (c.ecx != 0) {  // 001245F3 jz 0x00124602
                        c.eax = R32(0x8CD320u);  // 001245F5 mov eax, [0x008CD320]
                        W32(c.ecx, c.eax);  // 001245FA mov [ecx], eax
                        c.eax = R32(0x8CD320u);  // 001245FC mov eax, [0x008CD320]
                        return Ret(c);  // 00124601 ret
                    }
                    W32(0x8CD320u, c.edx);  // 00124602 mov [0x008CD320], edx
                    c.eax = c.edx;  // 00124608 mov eax, edx
                    return Ret(c);  // 0012460A ret
                }
                if (c.ecx != 0) {  // 0012460D jz 0x0012461D
                    c.edx = R32(0x8CD278u);  // 0012460F mov edx, [0x008CD278]
                    W32(c.ecx, c.edx);  // 00124615 mov [ecx], edx
                    c.eax = R32(0x8CD278u);  // 00124617 mov eax, [0x008CD278]
                    return Ret(c);  // 0012461C ret
                }
                W32(0x8CD278u, c.edx);  // 0012461D mov [0x008CD278], edx
                c.eax = c.edx;  // 00124623 mov eax, edx
                return Ret(c);  // 00124625 ret
            }
            if (c.eax != 0xC8534063u) {  // 0012462B jz 0x00124652
                if (c.eax != 0xCB0FC9B7u) goto loc_001246F5;  // 00124632 jnz 0x001246F5
                if (c.ecx != 0) {  // 0012463A jz 0x00124649
                    c.eax = R32(0x8CD38Cu);  // 0012463C mov eax, [0x008CD38C]
                    W32(c.ecx, c.eax);  // 00124641 mov [ecx], eax
                    c.eax = R32(0x8CD38Cu);  // 00124643 mov eax, [0x008CD38C]
                    return Ret(c);  // 00124648 ret
                }
                W32(0x8CD38Cu, c.edx);  // 00124649 mov [0x008CD38C], edx
                c.eax = c.edx;  // 0012464F mov eax, edx
                return Ret(c);  // 00124651 ret
            }
            if (c.ecx != 0) {  // 00124654 jz 0x00124664
                c.edx = R32(0x8CD1F4u);  // 00124656 mov edx, [0x008CD1F4]
                W32(c.ecx, c.edx);  // 0012465C mov [ecx], edx
                c.eax = R32(0x8CD1F4u);  // 0012465E mov eax, [0x008CD1F4]
                return Ret(c);  // 00124663 ret
            }
            W32(0x8CD1F4u, c.edx);  // 00124664 mov [0x008CD1F4], edx
            c.eax = c.edx;  // 0012466A mov eax, edx
            return Ret(c);  // 0012466C ret
        }
        if (c.ecx != 0) {  // 0012466F jz 0x0012467E
            c.eax = R32(0x8CD2E4u);  // 00124671 mov eax, [0x008CD2E4]
            W32(c.ecx, c.eax);  // 00124676 mov [ecx], eax
            c.eax = R32(0x8CD2E4u);  // 00124678 mov eax, [0x008CD2E4]
            return Ret(c);  // 0012467D ret
        }
        W32(0x8CD2E4u, c.edx);  // 0012467E mov [0x008CD2E4], edx
        c.eax = c.edx;  // 00124684 mov eax, edx
        return Ret(c);  // 00124686 ret
    }
    if (c.eax <= 0xE936CB58u) {  // 0012468C jnbe 0x001246EE
        if (c.eax != 0xE936CB58u) {  // 0012468E jz 0x001246D3
            if (c.eax != 0xCCF864B1u) {  // 00124695 jz 0x001246B9
                if (c.eax != 0xD94AC2B8u) goto loc_001246F5;  // 0012469C jnz 0x001246F5
                if (c.ecx != 0) {  // 001246A0 jz 0x001246B0
                    c.edx = R32(0x8CD2B4u);  // 001246A2 mov edx, [0x008CD2B4]
                    W32(c.ecx, c.edx);  // 001246A8 mov [ecx], edx
                    c.eax = R32(0x8CD2B4u);  // 001246AA mov eax, [0x008CD2B4]
                    return Ret(c);  // 001246AF ret
                }
                W32(0x8CD2B4u, c.edx);  // 001246B0 mov [0x008CD2B4], edx
                c.eax = c.edx;  // 001246B6 mov eax, edx
                return Ret(c);  // 001246B8 ret
            }
            if (c.ecx != 0) {  // 001246BB jz 0x001246CA
                c.eax = R32(0x8CD2FCu);  // 001246BD mov eax, [0x008CD2FC]
                W32(c.ecx, c.eax);  // 001246C2 mov [ecx], eax
                c.eax = R32(0x8CD2FCu);  // 001246C4 mov eax, [0x008CD2FC]
                return Ret(c);  // 001246C9 ret
            }
            W32(0x8CD2FCu, c.edx);  // 001246CA mov [0x008CD2FC], edx
            c.eax = c.edx;  // 001246D0 mov eax, edx
            return Ret(c);  // 001246D2 ret
        }
        if (c.ecx != 0) {  // 001246D5 jz 0x001246E5
            c.edx = R32(0x8CD23Cu);  // 001246D7 mov edx, [0x008CD23C]
            W32(c.ecx, c.edx);  // 001246DD mov [ecx], edx
            c.eax = R32(0x8CD23Cu);  // 001246DF mov eax, [0x008CD23C]
            return Ret(c);  // 001246E4 ret
        }
        W32(0x8CD23Cu, c.edx);  // 001246E5 mov [0x008CD23C], edx
        c.eax = c.edx;  // 001246EB mov eax, edx
        return Ret(c);  // 001246ED ret
    }
    if (c.eax == 0xF7B7E144u) goto loc_001246F8;  // 001246F3 jz 0x001246F8
loc_001246F5:
    c.eax = 0u;  // 001246F5 xor eax, eax
    return Ret(c);  // 001246F7 ret
loc_001246F8:
    if (c.ecx != 0) {  // 001246FA jz 0x00124709
        c.eax = R32(0x8CD398u);  // 001246FC mov eax, [0x008CD398]
        W32(c.ecx, c.eax);  // 00124701 mov [ecx], eax
        c.eax = R32(0x8CD398u);  // 00124703 mov eax, [0x008CD398]
        return Ret(c);  // 00124708 ret
    }
    W32(0x8CD398u, c.edx);  // 00124709 mov [0x008CD398], edx
    c.eax = c.edx;  // 0012470F mov eax, edx
    return Ret(c);  // 00124711 ret
}
}  // namespace decomp::exact
DECOMP_FUNC(001240A0) { decomp::exact::BroScr_AnimHandles_generic_human(ctx); }
DECOMP_FUNC(00125D30) { decomp::BroScr_CheckpointFade(ctx); }
DECOMP_FUNC(00126A30) { decomp::BroScr_SetupLevelInfo(ctx); }
DECOMP_FUNC(00132F40) { decomp::BroScr_RespawnerApplyAttribs(ctx); }
DECOMP_FUNC(00137780) { decomp::BroScr_SetupPlayerWeapons(ctx); }
DECOMP_FUNC(001398E0) { decomp::BroScr_InitWeaponNames(ctx); }
DECOMP_FUNC(0013E180) { decomp::BroScr_SpawnConcreteGibs(ctx); }
DECOMP_FUNC(0013F990) { decomp::BroScr_SpawnWoodGibsSmall(ctx); }
DECOMP_FUNC(001455E0) { decomp::BroScr_SpawnStoneGibs(ctx); }
DECOMP_FUNC(00145E80) { decomp::BroScr_SpawnWoodGibs(ctx); }
DECOMP_FUNC(00148D10) { decomp::Bro__load_gmi__main(ctx); }
DECOMP_FUNC(001529C0) { decomp::BroScr_PlaneSpawnWingTurrets(ctx); }
DECOMP_FUNC(00154990) { decomp::BroScr_SetupSpawnerTriggers(ctx); }
DECOMP_FUNC(00155610) { decomp::BroScr_PlaneSpawnWingTurrets_50cal(ctx); }
DECOMP_FUNC(00155E50) { decomp::BroScr_PlaneSpawnWingTurrets_P47(ctx); }
DECOMP_FUNC(00156E70) { decomp::BroScr_RespawnerThink(ctx); }
DECOMP_FUNC(00158D40) { decomp::BroScr_SpawnerGroupManager(ctx); }
DECOMP_FUNC(001597A0) { decomp::BroScr_RunSpawnerGroupsByGroupname(ctx); }
DECOMP_FUNC(0015C510) { decomp::BroScr_RespawnerThink_2(ctx); }
DECOMP_FUNC(00160110) { decomp::BroScr_SpawnerGroupManager_2(ctx); }
DECOMP_FUNC(00168910) { decomp::BroScr_AnimReachCore(ctx); }
DECOMP_FUNC(00168DF0) { decomp::BroScr_AnimTeleportToStart(ctx); }
DECOMP_FUNC(001757F0) { decomp::BroScr_AnimNotetrackCommands(ctx); }
DECOMP_FUNC(00176720) { decomp::BroScr_AnimLoopGuys(ctx); }
DECOMP_FUNC(00177450) { decomp::BroScr_AnimSingleGuys(ctx); }
