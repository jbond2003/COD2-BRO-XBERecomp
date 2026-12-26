// script / PROLOGUE mission section, agent 1 round 79: prologue level script functions (one per code shape; the functions of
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

// BroLvl_prologue_InitMusic_WaitFrames_41BC10 (0041BC10): the texts BG_PROLOGUE_BRIEFING, PRO_E01_MXBG_IntoTown, BG_PROLOGUE_POST_BRIEFING, BG_PROLOGUE_POST_WALL, PRO_E04_MXBG_Tiger; calls Scr_WaitFrames, Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221A4, 0x922188, 0x92230C, 0x922308; an SEH frame
void BroLvl_prologue_InitMusic_WaitFrames_41BC10(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0041BC10 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041BC16 push 0xFFFFFFFF
    Push(c, 0x33B0F4u);  // 0041BC18 push 0x33B0F4
    Push(c, c.eax);  // 0041BC1D push eax
    c.eax = R32(0x921CBCu);  // 0041BC1E mov eax, [0x00921CBC]
    ua = c.eax;
    W32(c.fs_base, c.esp);  // 0041BC25 mov fs:[0x00000000], esp
    if (ua != 0) {  // 0041BC2C jz 0x0041BC33
        c.eax = c.eax + 0x4u;  // 0041BC2E add eax, 0x04
        goto loc_0041BC35;  // 0041BC31 jmp 0x0041BC35
    }
    c.eax = 0u;  // 0041BC33 xor eax, eax
loc_0041BC35:
    c.eax = R32(c.eax);  // 0041BC35 mov eax, [eax]
    Push(c, 0xCE4339FDu);  // 0041BC37 push 0xCE4339FD
    Push(c, c.eax);  // 0041BC3C push eax
    CallAt(c, R32(0x9221A4u), 0x0041BC43);  // 0041BC3D call [0x009221A4]
    Push(c, 0x2u);  // 0041BC43 push 0x02
    CallAt(c, 0x0011E540, 0x0041BC4A);  // 0041BC45 call 0x0011E540
    c.eax = R32(0x921CBCu);  // 0041BC4A mov eax, [0x00921CBC]
    c.esp = c.esp + 0xCu;  // 0041BC4F add esp, 0x0C
    if (c.eax != 0) {  // 0041BC54 jz 0x0041BC5B
        c.eax = c.eax + 0x4u;  // 0041BC56 add eax, 0x04
        goto loc_0041BC5D;  // 0041BC59 jmp 0x0041BC5D
    }
    c.eax = 0u;  // 0041BC5B xor eax, eax
loc_0041BC5D:
    c.eax = R32(c.eax);  // 0041BC5D mov eax, [eax]
    Push(c, 0xCE4339FDu);  // 0041BC5F push 0xCE4339FD
    Push(c, c.eax);  // 0041BC64 push eax
    CallAt(c, R32(0x922188u), 0x0041BC6B);  // 0041BC65 call [0x00922188]
    c.ecx = R32(c.esp + 0x20u);  // 0041BC6B mov ecx, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0041BC6F add esp, 0x08
    W32(c.esp + 0x18u, c.ecx);  // 0041BC72 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0041BC76 movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0041BC83 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0041BC87 jnp 0x0041BC92
        Push(c, c.ecx);  // 0041BC89 push ecx
        CallAt(c, 0x0011E4F0, 0x0041BC8F);  // 0041BC8A call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0041BC8F add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 0041BC92 mov eax, [esp+0x14]
    if (c.eax == 0x1u) {  // 0041BC99 jnz 0x0041BCDA
        Push(c, 0x0u);  // 0041BC9B push 0x00
        CallAt(c, R32(0x92230Cu), 0x0041BCA3);  // 0041BC9D call [0x0092230C]
        Push(c, 0x3DCCCCCDu);  // 0041BCA3 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0041BCAD);  // 0041BCA8 call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 0041BCAD add esp, 0x08
        Push(c, 0x7F4D34u);  // 0041BCB0 push 0x7F4D34
        c.ecx = c.esp + 0x1Cu;  // 0041BCB5 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0041BCBE);  // 0041BCB9 call 0x0011EB50
        c.eax = c.esp + 0x18u;  // 0041BCBE lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041BCC2 push eax
        W32(c.esp + 0xCu, 0x0u);  // 0041BCC3 mov dword ptr [esp+0x0C], 0x00
        CallAt(c, R32(0x922308u), 0x0041BCD1);  // 0041BCCB call [0x00922308]
        c.ecx = c.esp + 0x1Cu;  // 0041BCD1 lea ecx, [esp+0x1C]
        goto loc_0041BE61;  // 0041BCD5 jmp 0x0041BE61
    }
    if (c.eax == 0x2u) {  // 0041BCDD jnz 0x0041BD83
        Push(c, 0x40400000u);  // 0041BCE3 push 0x40400000
        CallAt(c, 0x0011E4F0, 0x0041BCED);  // 0041BCE8 call 0x0011E4F0
        Push(c, 0x0u);  // 0041BCED push 0x00
        CallAt(c, R32(0x92230Cu), 0x0041BCF5);  // 0041BCEF call [0x0092230C]
        Push(c, 0x3DCCCCCDu);  // 0041BCF5 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0041BCFF);  // 0041BCFA call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 0041BCFF add esp, 0x0C
        Push(c, 0x7F4D1Cu);  // 0041BD02 push 0x7F4D1C
        c.ecx = c.esp + 0x1Cu;  // 0041BD07 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0041BD10);  // 0041BD0B call 0x0011EB50
        c.ecx = c.esp + 0x18u;  // 0041BD10 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0041BD14 push ecx
        W32(c.esp + 0xCu, 0x1u);  // 0041BD15 mov dword ptr [esp+0x0C], 0x01
        CallAt(c, R32(0x922308u), 0x0041BD23);  // 0041BD1D call [0x00922308]
        c.esp = c.esp + 0x4u;  // 0041BD23 add esp, 0x04
        c.ecx = c.esp + 0x18u;  // 0041BD26 lea ecx, [esp+0x18]
        W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0041BD2A mov dword ptr [esp+0x08], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0041BD37);  // 0041BD32 call 0x0011D640
        Push(c, 0x41F00000u);  // 0041BD37 push 0x41F00000
        CallAt(c, 0x0011E4F0, 0x0041BD41);  // 0041BD3C call 0x0011E4F0
        Push(c, 0x3E4CCCCDu);  // 0041BD41 push 0x3E4CCCCD
        CallAt(c, R32(0x92230Cu), 0x0041BD4C);  // 0041BD46 call [0x0092230C]
        Push(c, 0x3E800000u);  // 0041BD4C push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0041BD56);  // 0041BD51 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 0041BD56 add esp, 0x0C
        Push(c, 0x7F4D00u);  // 0041BD59 push 0x7F4D00
        c.ecx = c.esp + 0x1Cu;  // 0041BD5E lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0041BD67);  // 0041BD62 call 0x0011EB50
        c.edx = c.esp + 0x18u;  // 0041BD67 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0041BD6B push edx
        W32(c.esp + 0xCu, 0x2u);  // 0041BD6C mov dword ptr [esp+0x0C], 0x02
        CallAt(c, R32(0x922308u), 0x0041BD7A);  // 0041BD74 call [0x00922308]
        c.ecx = c.esp + 0x1Cu;  // 0041BD7A lea ecx, [esp+0x1C]
        goto loc_0041BE61;  // 0041BD7E jmp 0x0041BE61
    }
    if (c.eax == 0x3u) {  // 0041BD86 jnz 0x0041BDC7
        Push(c, 0x0u);  // 0041BD88 push 0x00
        CallAt(c, R32(0x92230Cu), 0x0041BD90);  // 0041BD8A call [0x0092230C]
        Push(c, 0x3DCCCCCDu);  // 0041BD90 push 0x3DCCCCCD
        CallAt(c, 0x0011E4F0, 0x0041BD9A);  // 0041BD95 call 0x0011E4F0
        c.esp = c.esp + 0x8u;  // 0041BD9A add esp, 0x08
        Push(c, 0x7F4CE8u);  // 0041BD9D push 0x7F4CE8
        c.ecx = c.esp + 0x1Cu;  // 0041BDA2 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0041BDAB);  // 0041BDA6 call 0x0011EB50
        c.eax = c.esp + 0x18u;  // 0041BDAB lea eax, [esp+0x18]
        Push(c, c.eax);  // 0041BDAF push eax
        W32(c.esp + 0xCu, 0x3u);  // 0041BDB0 mov dword ptr [esp+0x0C], 0x03
        CallAt(c, R32(0x922308u), 0x0041BDBE);  // 0041BDB8 call [0x00922308]
        c.ecx = c.esp + 0x1Cu;  // 0041BDBE lea ecx, [esp+0x1C]
        goto loc_0041BE61;  // 0041BDC2 jmp 0x0041BE61
    }
    if (c.eax != 0x4u) goto loc_0041BE71;  // 0041BDCA jnz 0x0041BE71
    Push(c, 0x0u);  // 0041BDD0 push 0x00
    CallAt(c, R32(0x92230Cu), 0x0041BDD8);  // 0041BDD2 call [0x0092230C]
    Push(c, 0x3DCCCCCDu);  // 0041BDD8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0041BDE2);  // 0041BDDD call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0041BDE2 add esp, 0x08
    Push(c, 0x7F4CD4u);  // 0041BDE5 push 0x7F4CD4
    c.ecx = c.esp + 0x1Cu;  // 0041BDEA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0041BDF3);  // 0041BDEE call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 0041BDF3 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0041BDF7 push ecx
    W32(c.esp + 0xCu, 0x4u);  // 0041BDF8 mov dword ptr [esp+0x0C], 0x04
    CallAt(c, R32(0x922308u), 0x0041BE06);  // 0041BE00 call [0x00922308]
    c.esp = c.esp + 0x4u;  // 0041BE06 add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0041BE09 lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0041BE0D mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041BE1A);  // 0041BE15 call 0x0011D640
    Push(c, 0x42820000u);  // 0041BE1A push 0x42820000
    CallAt(c, 0x0011E4F0, 0x0041BE24);  // 0041BE1F call 0x0011E4F0
    Push(c, 0x3E4CCCCDu);  // 0041BE24 push 0x3E4CCCCD
    CallAt(c, R32(0x92230Cu), 0x0041BE2F);  // 0041BE29 call [0x0092230C]
    Push(c, 0x3E800000u);  // 0041BE2F push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0041BE39);  // 0041BE34 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0041BE39 add esp, 0x0C
    Push(c, 0x7F4CE8u);  // 0041BE3C push 0x7F4CE8
    c.ecx = c.esp + 0x18u;  // 0041BE41 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0041BE4A);  // 0041BE45 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0041BE4A lea edx, [esp+0x14]
    Push(c, c.edx);  // 0041BE4E push edx
    W32(c.esp + 0xCu, 0x5u);  // 0041BE4F mov dword ptr [esp+0x0C], 0x05
    CallAt(c, R32(0x922308u), 0x0041BE5D);  // 0041BE57 call [0x00922308]
    c.ecx = c.esp + 0x18u;  // 0041BE5D lea ecx, [esp+0x18]
loc_0041BE61:
    c.esp = c.esp + 0x4u;  // 0041BE61 add esp, 0x04
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0041BE64 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041BE71);  // 0041BE6C call 0x0011D640
loc_0041BE71:
    c.ecx = R32(c.esp);  // 0041BE71 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0041BE74 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0041BE7B add esp, 0x0C
    return Ret(c);  // 0041BE7E ret
}

// BroLvl_prologue_WaitTillLoop_420E10 (00420E10): calls Scr_WaitTill; the script interface's 0x922B20, 0x922284, 0x9224C0, 0x92222C; a loop
void BroLvl_prologue_WaitTillLoop_420E10(X86Context& c) {
    c.esp = c.esp - 0x40u;  // 00420E10 sub esp, 0x40
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 00420E13 movss xmm0, dword ptr [esp+0x48]
    c.eax = R32(0x8C58D8u);  // 00420E19 mov eax, [0x008C58D8]
    Push(c, c.ebx);  // 00420E1E push ebx
    Push(c, c.ebp);  // 00420E1F push ebp
    c.ebp = R32(0x8C58CCu);  // 00420E20 mov ebp, [0x008C58CC]
    Push(c, c.esi);  // 00420E26 push esi
    c.esi = R32(c.esp + 0x50u);  // 00420E27 mov esi, [esp+0x50]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00420E2B movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 00420E31 movss xmm0, dword ptr [esp+0x58]
    c.ecx = R32(c.esp + 0x10u);  // 00420E37 mov ecx, [esp+0x10]
    Push(c, c.edi);  // 00420E3B push edi
    c.edi = R32(0x8C58E4u);  // 00420E3C mov edi, [0x008C58E4]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00420E42 movss [esp+0x18], xmm0
    c.xmm[0] = X86Xmm{};  // 00420E48 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x18u);  // 00420E4B mov edx, [esp+0x18]
    W32(c.esp + 0x58u, c.ecx);  // 00420E4F mov [esp+0x58], ecx
    W32(c.esp + 0x10u, c.eax);  // 00420E53 mov [esp+0x10], eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00420E57 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 00420E5D mov eax, [esp+0x1C]
    c.ecx = c.esp + 0x38u;  // 00420E61 lea ecx, [esp+0x38]
    Push(c, c.esi);  // 00420E65 push esi
    Push(c, c.ecx);  // 00420E66 push ecx
    W32(c.esp + 0x64u, c.edx);  // 00420E67 mov [esp+0x64], edx
    W32(c.esp + 0x68u, c.eax);  // 00420E6B mov [esp+0x68], eax
    CallAt(c, R32(0x922B20u), 0x00420E75);  // 00420E6F call [0x00922B20]
    c.edx = R32(c.eax);  // 00420E75 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00420E77 mov ecx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00420E7A mov [esp+0x28], edx
    c.edx = R32(c.eax + 0x8u);  // 00420E7E mov edx, [eax+0x08]
    c.eax = c.esp + 0x4Cu;  // 00420E81 lea eax, [esp+0x4C]
    Push(c, c.esi);  // 00420E85 push esi
    Push(c, c.eax);  // 00420E86 push eax
    W32(c.esp + 0x34u, c.ecx);  // 00420E87 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 00420E8B mov [esp+0x38], edx
    CallAt(c, R32(0x922B20u), 0x00420E95);  // 00420E8F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00420E95 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00420E97 mov edx, [eax+0x04]
    c.xmm[0] = X86Xmm{};  // 00420E9A xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x70u);  // 00420E9D subss xmm0, [esp+0x70]
    c.eax = R32(c.eax + 0x8u);  // 00420EA3 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 00420EA6 mov [esp+0x3C], ecx
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00420EAA movss xmm2, dword ptr [esp+0x3C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x68u);  // 00420EB0 subss xmm2, [esp+0x68]
    c.xmm[1] = c.xmm[0];  // 00420EB6 movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00420EB9 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x6Cu);  // 00420EBF subss xmm0, [esp+0x6C]
    W32(c.esp + 0x40u, c.edx);  // 00420EC5 mov [esp+0x40], edx
    c.ecx = c.esp + 0x3Cu;  // 00420EC9 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00420ECD push ecx
    c.edx = c.esp + 0x6Cu;  // 00420ECE lea edx, [esp+0x6C]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00420ED2 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00420ED8 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.eax);  // 00420EE0 mov [esp+0x48], eax
    Push(c, c.edx);  // 00420EE4 push edx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 00420EE5 movss [esp+0x44], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00420EEB movss [esp+0x4C], xmm1
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00420EF1 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00420EF7 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00420EFD movss [esp+0x78], xmm0
    CallAt(c, R32(0x922284u), 0x00420F09);  // 00420F03 call [0x00922284]
    c.eax = R32(c.esp + 0x70u);  // 00420F09 mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 00420F0D mov ecx, [esp+0x74]
    c.edx = R32(c.esp + 0x78u);  // 00420F11 mov edx, [esp+0x78]
    W32(c.esp + 0x2Cu, c.eax);  // 00420F15 mov [esp+0x2C], eax
    c.eax = c.esp + 0x5Cu;  // 00420F19 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 00420F1D push esi
    Push(c, c.eax);  // 00420F1E push eax
    W32(c.esp + 0x38u, c.ecx);  // 00420F1F mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00420F23 mov [esp+0x3C], edx
    CallAt(c, R32(0x922B20u), 0x00420F2D);  // 00420F27 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00420F2D mov ecx, [eax]
    W32(c.esp + 0x78u, c.ecx);  // 00420F2F mov [esp+0x78], ecx
    c.edx = R32(c.eax + 0x4u);  // 00420F33 mov edx, [eax+0x04]
    Push(c, c.edi);  // 00420F36 push edi
    W32(c.esp + 0x80u, c.edx);  // 00420F37 mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 00420F3E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x38u;  // 00420F41 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00420F45 push ecx
    c.edx = c.esp + 0x80u;  // 00420F46 lea edx, [esp+0x80]
    W32(c.esp + 0x88u, c.eax);  // 00420F4D mov [esp+0x88], eax
    Push(c, c.edx);  // 00420F54 push edx
    Push(c, 0x4FC3D6F0u);  // 00420F55 push 0x4FC3D6F0
    Push(c, c.esi);  // 00420F5A push esi
    CallAt(c, R32(0x9224C0u), 0x00420F61);  // 00420F5B call [0x009224C0]
    c.esp = c.esp + 0x34u;  // 00420F61 add esp, 0x34
    c.eax = 0x4FC3D6F0u;  // 00420F64 mov eax, 0x4FC3D6F0
    Push(c, c.eax);  // 00420F69 push eax
    Push(c, c.ecx);  // 00420F6A push ecx
    c.eax = c.esp;  // 00420F6B mov eax, esp
    W32(c.eax, c.esi);  // 00420F6D mov [eax], esi
    CallAt(c, 0x0011E570, 0x00420F74);  // 00420F6F call 0x0011E570
    Push(c, 0x3u);  // 00420F74 push 0x03
    CallAt(c, R32(0x92222Cu), 0x00420F7C);  // 00420F76 call [0x0092222C]
    c.ebx = c.eax;  // 00420F7C mov ebx, eax
    c.eax = 0u;  // 00420F7E xor eax, eax
    c.esp = c.esp + 0xCu;  // 00420F80 add esp, 0x0C
    c.edi = 0u;  // 00420F83 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 00420F87 setnle al
    if (c.eax == 0) goto loc_00420FE9;  // 00420F8C jz 0x00420FE9
    c.edi = c.edi;  // 00420F8E mov edi, edi
loc_00420F90:
    c.eax = c.esp + 0x44u;  // 00420F90 lea eax, [esp+0x44]
    Push(c, c.esi);  // 00420F94 push esi
    Push(c, c.eax);  // 00420F95 push eax
    CallAt(c, R32(0x922B20u), 0x00420F9C);  // 00420F96 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00420F9C mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00420F9E mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00420FA2 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 00420FA5 push ebp
    W32(c.esp + 0x68u, c.edx);  // 00420FA6 mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 00420FAA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x20u;  // 00420FAD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00420FB1 push ecx
    c.edx = c.esp + 0x68u;  // 00420FB2 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00420FB6 push edx
    Push(c, 0x4FC3D6F0u);  // 00420FB7 push 0x4FC3D6F0
    Push(c, c.esi);  // 00420FBC push esi
    W32(c.esp + 0x7Cu, c.eax);  // 00420FBD mov [esp+0x7C], eax
    CallAt(c, R32(0x9224C0u), 0x00420FC7);  // 00420FC1 call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 00420FC7 add esp, 0x1C
    c.eax = 0x4FC3D6F0u;  // 00420FCA mov eax, 0x4FC3D6F0
    Push(c, c.eax);  // 00420FCF push eax
    Push(c, c.ecx);  // 00420FD0 push ecx
    c.eax = c.esp;  // 00420FD1 mov eax, esp
    W32(c.eax, c.esi);  // 00420FD3 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00420FDA);  // 00420FD5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00420FDA add esp, 0x08
    c.edi = c.edi + 1u;  // 00420FDD inc edi
    c.eax = 0u;  // 00420FDE xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00420FE2 setl al
    if (c.eax != 0) goto loc_00420F90;  // 00420FE7 jnz 0x00420F90
loc_00420FE9:
    c.eax = c.esp + 0x44u;  // 00420FE9 lea eax, [esp+0x44]
    Push(c, c.esi);  // 00420FED push esi
    Push(c, c.eax);  // 00420FEE push eax
    CallAt(c, R32(0x922B20u), 0x00420FF5);  // 00420FEF call [0x00922B20]
    c.ecx = R32(c.eax);  // 00420FF5 mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00420FF7 mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00420FFB mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 00420FFE mov ecx, [esp+0x18]
    W32(c.esp + 0x64u, c.edx);  // 00421002 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 00421006 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00421009 push ecx
    c.edx = c.esp + 0x20u;  // 0042100A lea edx, [esp+0x20]
    Push(c, c.edx);  // 0042100E push edx
    W32(c.esp + 0x70u, c.eax);  // 0042100F mov [esp+0x70], eax
    c.eax = c.esp + 0x68u;  // 00421013 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00421017 push eax
    Push(c, 0x4FC3D6F0u);  // 00421018 push 0x4FC3D6F0
    Push(c, c.esi);  // 0042101D push esi
    CallAt(c, R32(0x9224C0u), 0x00421024);  // 0042101E call [0x009224C0]
    c.esp = c.esp + 0x1Cu;  // 00421024 add esp, 0x1C
    c.eax = 0x4FC3D6F0u;  // 00421027 mov eax, 0x4FC3D6F0
    Push(c, c.eax);  // 0042102C push eax
    Push(c, c.ecx);  // 0042102D push ecx
    c.eax = c.esp;  // 0042102E mov eax, esp
    W32(c.eax, c.esi);  // 00421030 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00421037);  // 00421032 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00421037 add esp, 0x08
    c.edi = Pop(c);  // 0042103A pop edi
    c.esi = Pop(c);  // 0042103B pop esi
    c.ebp = Pop(c);  // 0042103C pop ebp
    c.ebx = Pop(c);  // 0042103D pop ebx
    c.esp = c.esp + 0x40u;  // 0042103E add esp, 0x40
    return Ret(c);  // 00421041 ret
}

// BroLvl_prologue_WaitLoop_42AD50 (0042AD50): the texts targetname; calls Scr_Wait, Scr_GetArgStrings, DynArray_Resize, ScriptString_FromText, ScrHandle_GetString2B48, ScriptString_Release, Scr_StartThread_ent_pathnode_vec_hash_PROLOGUE, Scr_Free; the script interface's 0x922520, 0x922214, 0x9221CC; a loop; an SEH frame
void BroLvl_prologue_WaitLoop_42AD50(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042AD50 push 0xFFFFFFFF
    Push(c, 0x33BBDAu);  // 0042AD52 push 0x33BBDA
    c.eax = R32(c.fs_base);  // 0042AD57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042AD5D push eax
    W32(c.fs_base, c.esp);  // 0042AD5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0042AD65 sub esp, 0x28
    Push(c, c.ebx);  // 0042AD68 push ebx
    Push(c, c.ebp);  // 0042AD69 push ebp
    Push(c, c.esi);  // 0042AD6A push esi
    Push(c, c.edi);  // 0042AD6B push edi
    c.ecx = R32(c.esp + 0x50u);  // 0042AD6C mov ecx, [esp+0x50]
    c.edi = 0u;  // 0042AD70 xor edi, edi
    W32(c.esp + 0x50u, c.ecx);  // 0042AD72 mov [esp+0x50], ecx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 0042AD76 movss xmm0, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0042AD83 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x40u, c.edi);  // 0042AD87 mov [esp+0x40], edi
    if (EvenParity(ua & ub)) {  // 0042AD8B jnp 0x0042AD96
        Push(c, c.ecx);  // 0042AD8D push ecx
        CallAt(c, 0x0011E4F0, 0x0042AD93);  // 0042AD8E call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0042AD93 add esp, 0x04
    }
    W32(c.esp + 0x20u, c.edi);  // 0042AD96 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0042AD9A mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0042AD9E mov [esp+0x28], edi
    Push(c, c.edi);  // 0042ADA2 push edi
    c.ecx = c.esp + 0x24u;  // 0042ADA3 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0042ADA7 push ecx
    c.eax = 0xD786B4Cu;  // 0042ADA8 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0042ADAD push eax
    c.edx = c.esp + 0x58u;  // 0042ADAE lea edx, [esp+0x58]
    Push(c, c.edx);  // 0042ADB2 push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 0042ADB3 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x0042ADBD);  // 0042ADB8 call 0x0011F5D0
    c.ecx = R32(c.esp + 0x38u);  // 0042ADBD mov ecx, [esp+0x38]
    c.eax = 0u;  // 0042ADC1 xor eax, eax
    c.esp = c.esp + 0x10u;  // 0042ADC3 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0042ADC8 setnle al
    if (c.eax == c.edi) goto loc_0042AF04;  // 0042ADCD jz 0x0042AF04
    c.esi = 0x1u;  // 0042ADD3 mov esi, 0x01
loc_0042ADD8:
    c.ebx = c.esi - 0x1u;  // 0042ADD8 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0042ADDD jnb 0x0042ADE7
        c.eax = R32(c.esp + 0x20u);  // 0042ADDF mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 0042ADE3 add eax, edi
        goto loc_0042ADFC;  // 0042ADE5 jmp 0x0042ADFC
    }
    c.ecx = c.esi + 0x3u;  // 0042ADE7 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042ADEA push ecx
    Push(c, c.esi);  // 0042ADEB push esi
    c.ecx = c.esp + 0x28u;  // 0042ADEC lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042ADF5);  // 0042ADF0 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0042ADF5 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 0042ADF9 lea eax, [edi+edx*1]
loc_0042ADFC:
    c.eax = R32(c.eax);  // 0042ADFC mov eax, [eax]
    Push(c, 0x0u);  // 0042ADFE push 0x00
    Push(c, c.eax);  // 0042AE00 push eax
    CallAt(c, R32(0x922520u), 0x0042AE07);  // 0042AE01 call [0x00922520]
    c.ebp = c.eax;  // 0042AE07 mov ebp, eax
    Push(c, c.ebp);  // 0042AE09 push ebp
    CallAt(c, R32(0x922214u), 0x0042AE10);  // 0042AE0A call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0042AE10 add esp, 0x0C
    if (c.eax == 0) goto loc_0042AEEA;  // 0042AE15 jz 0x0042AEEA
    Push(c, 0x82DDA8u);  // 0042AE1B push 0x82DDA8
    c.ecx = c.esp + 0x54u;  // 0042AE20 lea ecx, [esp+0x54]
    CallAt(c, 0x0011EB50, 0x0042AE29);  // 0042AE24 call 0x0011EB50
    ua = c.ebx; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0042AE2D mov byte ptr [esp+0x40], 0x02
    if (ua < ub) {  // 0042AE32 jnb 0x0042AE3D
        c.eax = R32(c.esp + 0x20u);  // 0042AE34 mov eax, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 0042AE38 lea ecx, [edi+eax*1]
        goto loc_0042AE52;  // 0042AE3B jmp 0x0042AE52
    }
    c.ecx = c.esi + 0x3u;  // 0042AE3D lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0042AE40 push ecx
    Push(c, c.esi);  // 0042AE41 push esi
    c.ecx = c.esp + 0x28u;  // 0042AE42 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x0042AE4B);  // 0042AE46 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 0042AE4B mov edx, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 0042AE4F lea ecx, [edi+edx*1]
loc_0042AE52:
    c.eax = c.esp + 0x10u;  // 0042AE52 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0042AE56 push eax
    CallAt(c, 0x00119E50, 0x0042AE5C);  // 0042AE57 call 0x00119E50
    Push(c, 0x0u);  // 0042AE5C push 0x00
    Push(c, 0x0u);  // 0042AE5E push 0x00
    c.ecx = c.esp + 0x58u;  // 0042AE60 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0042AE64 push ecx
    Push(c, c.eax);  // 0042AE65 push eax
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 0042AE66 mov byte ptr [esp+0x50], 0x03
    CallAt(c, R32(0x9221CCu), 0x0042AE71);  // 0042AE6B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042AE71 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0042AE77 jnz 0x0042AE7B
        c.eax = 0u;  // 0042AE79 xor eax, eax
    }
    c.ecx = c.esp + 0x10u;  // 0042AE7B lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 0042AE7F mov [esp+0x18], eax
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0042AE83 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x0042AE8D);  // 0042AE88 call 0x0011D640
    c.ecx = c.esp + 0x50u;  // 0042AE8D lea ecx, [esp+0x50]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0042AE91 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x0042AE9B);  // 0042AE96 call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0042AE9B movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x14u;  // 0042AEA3 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0042AEA7 push edx
    c.eax = c.esp + 0x30u;  // 0042AEA8 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0042AEAC push eax
    c.ecx = c.esp + 0x20u;  // 0042AEAD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0042AEB1 push ecx
    Push(c, c.ecx);  // 0042AEB2 push ecx
    c.eax = c.esp;  // 0042AEB3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0042AEB5 mov [esp+0x2C], esp
    Push(c, 0x420270u);  // 0042AEB9 push 0x420270
    Push(c, 0x0u);  // 0042AEBE push 0x00
    Push(c, 0x0u);  // 0042AEC0 push 0x00
    Push(c, 0x0u);  // 0042AEC2 push 0x00
    Push(c, 0x0u);  // 0042AEC4 push 0x00
    W32(c.esp + 0x38u, 0x19D45u);  // 0042AEC6 mov dword ptr [esp+0x38], 0x19D45
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0042AECE movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0042AED4 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0042AEDA movss [esp+0x58], xmm0
    W32(c.eax, c.ebp);  // 0042AEE0 mov [eax], ebp
    CallAt(c, 0x0045AED0, 0x0042AEE7);  // 0042AEE2 call 0x0045AED0
    c.esp = c.esp + 0x24u;  // 0042AEE7 add esp, 0x24
loc_0042AEEA:
    c.ecx = R32(c.esp + 0x28u);  // 0042AEEA mov ecx, [esp+0x28]
    c.esi = c.esi + 1u;  // 0042AEEE inc esi
    c.eax = 0u;  // 0042AEEF xor eax, eax
    c.edi = c.edi + 0x4u;  // 0042AEF1 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0042AEF4 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0042AEF9 setl al
    if (c.eax != 0) goto loc_0042ADD8;  // 0042AEFE jnz 0x0042ADD8
loc_0042AF04:
    c.eax = R32(c.esp + 0x20u);  // 0042AF04 mov eax, [esp+0x20]
    ua = c.eax;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0042AF0A mov byte ptr [esp+0x40], 0x00
    if (ua != 0) {  // 0042AF0F jz 0x0042AF1A
        Push(c, c.eax);  // 0042AF11 push eax
        CallAt(c, 0x002F5E10, 0x0042AF17);  // 0042AF12 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0042AF17 add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 0042AF1A lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0042AF1E mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042AF2B);  // 0042AF26 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0042AF2B mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0042AF2F pop edi
    c.esi = Pop(c);  // 0042AF30 pop esi
    c.ebp = Pop(c);  // 0042AF31 pop ebp
    W32(c.fs_base, c.ecx);  // 0042AF32 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0042AF39 pop ebx
    c.esp = c.esp + 0x34u;  // 0042AF3A add esp, 0x34
    return Ret(c);  // 0042AF3D ret
}

// BroLvl_prologue_Event6AllenMedic_WaitTill_42EE20 (0042EE20): the texts targetname, event6_allen_spot2, PRO_E06L01b_KEL_ALLENGETD, stop magic bullet shield, PRO_E06L02_KEL_AllenMedic; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, Scr_HashName, Scr_Wait; the script interface's 0x9221CC, 0x922688, 0x9221A4, 0x922B20, 0x922B90, 0x922558; an SEH frame
void BroLvl_prologue_Event6AllenMedic_WaitTill_42EE20(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0042EE20 push 0xFFFFFFFF
    Push(c, 0x33BF4Cu);  // 0042EE22 push 0x33BF4C
    c.eax = R32(c.fs_base);  // 0042EE27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042EE2D push eax
    W32(c.fs_base, c.esp);  // 0042EE2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0042EE35 sub esp, 0x28
    Push(c, c.esi);  // 0042EE38 push esi
    Push(c, 0x82DDA8u);  // 0042EE39 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0042EE3E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0042EE47);  // 0042EE42 call 0x0011EB50
    Push(c, 0x7F652Cu);  // 0042EE47 push 0x7F652C
    c.ecx = c.esp + 0x8u;  // 0042EE4C lea ecx, [esp+0x08]
    W32(c.esp + 0x38u, 0x0u);  // 0042EE50 mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011EB50, 0x0042EE5D);  // 0042EE58 call 0x0011EB50
    Push(c, 0x0u);  // 0042EE5D push 0x00
    Push(c, 0x0u);  // 0042EE5F push 0x00
    c.eax = c.esp + 0x10u;  // 0042EE61 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0042EE65 push eax
    c.ecx = c.esp + 0x10u;  // 0042EE66 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0042EE6A push ecx
    W8(c.esp + 0x44u, uint8_t(0x1u));  // 0042EE6B mov byte ptr [esp+0x44], 0x01
    CallAt(c, R32(0x9221CCu), 0x0042EE76);  // 0042EE70 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0042EE76 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0xCu, c.eax);  // 0042EE7C mov [esp+0x0C], eax
    if (ua == ub) {  // 0042EE80 jnz 0x0042EE8A
        W32(c.esp + 0xCu, 0x0u);  // 0042EE82 mov dword ptr [esp+0x0C], 0x00
    }
    c.ecx = c.esp + 0x4u;  // 0042EE8A lea ecx, [esp+0x04]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 0042EE8E mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x0042EE98);  // 0042EE93 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 0042EE98 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0042EE9C mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042EEA9);  // 0042EEA4 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 0042EEA9 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x85Cu);  // 0042EEAF mov eax, [edx+0x85C]
    c.ecx = c.esp + 0xCu;  // 0042EEB5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0042EEB9 push ecx
    Push(c, c.eax);  // 0042EEBA push eax
    CallAt(c, R32(0x922688u), 0x0042EEC1);  // 0042EEBB call [0x00922688]
    c.edx = R32(0x921CBCu);  // 0042EEC1 mov edx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0042EEC7 add esp, 0x08
    c.eax = 0x32304Cu;  // 0042EECA mov eax, 0x32304C
    Push(c, c.eax);  // 0042EECF push eax
    Push(c, c.ecx);  // 0042EED0 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0042EED1 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0042EED7 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042EED9 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0042EEDD mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0042EEE4);  // 0042EEDF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0042EEE4 add esp, 0x08
    Push(c, 0x7F6510u);  // 0042EEE7 push 0x7F6510
    c.ecx = c.esp + 0xCu;  // 0042EEEC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0042EEF5);  // 0042EEF0 call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 0042EEF5 mov edx, [0x00921CBC]
    Push(c, c.eax);  // 0042EEFB push eax
    Push(c, c.ecx);  // 0042EEFC push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042EEFD mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042EF03 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0042EF05 mov [esp+0x0C], esp
    Push(c, 0x425640u);  // 0042EF09 push 0x425640
    Push(c, 0x0u);  // 0042EF0E push 0x00
    Push(c, 0x0u);  // 0042EF10 push 0x00
    Push(c, 0x0u);  // 0042EF12 push 0x00
    Push(c, 0x0u);  // 0042EF14 push 0x00
    W32(c.esp + 0x50u, 0x2u);  // 0042EF16 mov dword ptr [esp+0x50], 0x02
    W32(c.eax, c.ecx);  // 0042EF1E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0042EF25);  // 0042EF20 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042EF25 add esp, 0x1C
    c.ecx = c.esp + 0x8u;  // 0042EF28 lea ecx, [esp+0x08]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0042EF2C mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042EF39);  // 0042EF34 call 0x0011D640
    c.edx = R32(0x921CBCu);  // 0042EF39 mov edx, [0x00921CBC]
    c.eax = 0xFACA5D86u;  // 0042EF3F mov eax, 0xFACA5D86
    Push(c, c.eax);  // 0042EF44 push eax
    Push(c, c.ecx);  // 0042EF45 push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0042EF46 mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0042EF4C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042EF4E mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0042EF52 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0042EF59);  // 0042EF54 call 0x0011E570
    c.esi = R32(0x921CBCu);  // 0042EF59 mov esi, [0x00921CBC]
    c.edx = c.esp + 0x10u;  // 0042EF5F lea edx, [esp+0x10]
    Push(c, 0x7F64F4u);  // 0042EF63 push 0x7F64F4
    Push(c, c.edx);  // 0042EF68 push edx
    c.esi = c.esi + 0x85Cu;  // 0042EF69 add esi, 0x85C
    CallAt(c, 0x0011D890, 0x0042EF74);  // 0042EF6F call 0x0011D890
    c.eax = R32(c.eax);  // 0042EF74 mov eax, [eax]
    c.esi = R32(c.esi);  // 0042EF76 mov esi, [esi]
    Push(c, c.eax);  // 0042EF78 push eax
    Push(c, c.esi);  // 0042EF79 push esi
    CallAt(c, R32(0x9221A4u), 0x0042EF80);  // 0042EF7A call [0x009221A4]
    Push(c, 0x3DCCCCCDu);  // 0042EF80 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0042EF8A);  // 0042EF85 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0042EF8A mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x85Cu);  // 0042EF8F mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0042EF95 push ecx
    c.edx = c.esp + 0x40u;  // 0042EF96 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0042EF9A push edx
    CallAt(c, R32(0x922B20u), 0x0042EFA1);  // 0042EF9B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0042EFA1 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0042EFA3 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0042EFA7 mov edx, [eax+0x04]
    c.ecx = R32(0x921CBCu);  // 0042EFAA mov ecx, [0x00921CBC]
    W32(c.esp + 0x3Cu, c.edx);  // 0042EFB0 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0042EFB4 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 0042EFB7 mov [esp+0x40], eax
    c.edx = R32(c.ecx + 0x85Cu);  // 0042EFBB mov edx, [ecx+0x85C]
    Push(c, c.edx);  // 0042EFC1 push edx
    CallAt(c, R32(0x922B90u), 0x0042EFC8);  // 0042EFC2 call [0x00922B90]
    c.eax = c.eax + 0x32u;  // 0042EFC8 add eax, 0x32
    W32(c.esp + 0x30u, c.eax);  // 0042EFCB mov [esp+0x30], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0042EFCF fild [esp+0x30]
    c.eax = R32(0x921CBCu);  // 0042EFD3 mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x85Cu);  // 0042EFD8 mov eax, [eax+0x85C]
    c.ecx = c.esp + 0x3Cu;  // 0042EFDE lea ecx, [esp+0x3C]
    FstpF(c, c.esp + 0x30u);  // 0042EFE2 fstp [esp+0x30]
    c.edx = R32(c.esp + 0x30u);  // 0042EFE6 mov edx, [esp+0x30]
    Push(c, c.ecx);  // 0042EFEA push ecx
    Push(c, c.edx);  // 0042EFEB push edx
    Push(c, c.eax);  // 0042EFEC push eax
    CallAt(c, R32(0x922558u), 0x0042EFF3);  // 0042EFED call [0x00922558]
    c.eax = R32(0x921CBCu);  // 0042EFF3 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x34u;  // 0042EFF8 add esp, 0x34
    if (c.eax != 0) {  // 0042EFFD jz 0x0042F004
        c.eax = c.eax + 0x4u;  // 0042EFFF add eax, 0x04
        goto loc_0042F006;  // 0042F002 jmp 0x0042F006
    }
    c.eax = 0u;  // 0042F004 xor eax, eax
loc_0042F006:
    c.eax = R32(c.eax);  // 0042F006 mov eax, [eax]
    Push(c, 0x71189E6u);  // 0042F008 push 0x71189E6
    Push(c, c.eax);  // 0042F00D push eax
    CallAt(c, R32(0x9221A4u), 0x0042F014);  // 0042F00E call [0x009221A4]
    Push(c, 0x3F000000u);  // 0042F014 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0042F01E);  // 0042F019 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0042F01E add esp, 0x0C
    Push(c, 0x7F64D8u);  // 0042F021 push 0x7F64D8
    c.ecx = c.esp + 0x14u;  // 0042F026 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0042F02F);  // 0042F02A call 0x0011EB50
    Push(c, c.eax);  // 0042F02F push eax
    Push(c, c.ecx);  // 0042F030 push ecx
    c.ecx = R32(0x921CBCu);  // 0042F031 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0042F037 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0042F03D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042F03F mov [esp+0x10], esp
    Push(c, 0x425640u);  // 0042F043 push 0x425640
    Push(c, 0x0u);  // 0042F048 push 0x00
    Push(c, 0x0u);  // 0042F04A push 0x00
    Push(c, 0x0u);  // 0042F04C push 0x00
    Push(c, 0x0u);  // 0042F04E push 0x00
    W32(c.esp + 0x50u, 0x3u);  // 0042F050 mov dword ptr [esp+0x50], 0x03
    W32(c.eax, c.edx);  // 0042F058 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0042F05F);  // 0042F05A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042F05F add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 0042F062 lea ecx, [esp+0x10]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0042F066 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042F073);  // 0042F06E call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 0042F073 mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 0042F077 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042F07E pop esi
    c.esp = c.esp + 0x34u;  // 0042F07F add esp, 0x34
    return Ret(c);  // 0042F082 ret
}

// BroLvl_prologue_WaitFramesLoop_432A80 (00432A80): calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, Scr_WaitFrames, Scr_Wait, Scr_StartThread_ent_ent_f_f_f_PROLOGUE, Scr_WaitTill; the script interface's 0x9221A4, 0x9223C4; a loop
void BroLvl_prologue_WaitFramesLoop_432A80(X86Context& c) {
    Push(c, c.ebx);  // 00432A80 push ebx
    Push(c, c.esi);  // 00432A81 push esi
    c.esi = R32(c.esp + 0xCu);  // 00432A82 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00432A86 push edi
    Push(c, 0x24F76131u);  // 00432A87 push 0x24F76131
    Push(c, c.esi);  // 00432A8C push esi
    CallAt(c, R32(0x9221A4u), 0x00432A93);  // 00432A8D call [0x009221A4]
    Push(c, c.esi);  // 00432A93 push esi
    CallAt(c, 0x0011DB20, 0x00432A99);  // 00432A94 call 0x0011DB20
    c.edi = c.eax;  // 00432A99 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00432A9B add esp, 0x0C
    if (c.edi == 0) {  // 00432AA0 jnz 0x00432AA7
        c.edi = 0x922E94u;  // 00432AA2 mov edi, 0x922E94
    }
    Push(c, 0xB74E4E8u);  // 00432AA7 push 0xB74E4E8
    c.ecx = c.edi;  // 00432AAC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00432AB3);  // 00432AAE call 0x0011DB70
    if (c.eax == 0) {  // 00432AB5 jnz 0x00432AC9
        c.eax = R32(0x922EC0u);  // 00432AB7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00432ABC push eax
        Push(c, 0xB74E4E8u);  // 00432ABD push 0xB74E4E8
        c.ecx = c.edi;  // 00432AC2 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00432AC9);  // 00432AC4 call 0x0011EA10
    }
    Push(c, 0x2u);  // 00432AC9 push 0x02
    W32(c.eax, 0x0u);  // 00432ACB mov dword ptr [eax], 0x00
    CallAt(c, 0x0011E540, 0x00432AD6);  // 00432AD1 call 0x0011E540
    Push(c, c.esi);  // 00432AD6 push esi
    CallAt(c, 0x0011DB20, 0x00432ADC);  // 00432AD7 call 0x0011DB20
    c.edi = c.eax;  // 00432ADC mov edi, eax
    c.esp = c.esp + 0x8u;  // 00432ADE add esp, 0x08
    if (c.edi == 0) {  // 00432AE3 jnz 0x00432AEA
        c.edi = 0x922E94u;  // 00432AE5 mov edi, 0x922E94
    }
    Push(c, 0xB6525DFu);  // 00432AEA push 0xB6525DF
    c.ecx = c.edi;  // 00432AEF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00432AF6);  // 00432AF1 call 0x0011DB70
    if (c.eax == 0) {  // 00432AF8 jnz 0x00432B0C
        c.eax = R32(0x922EC0u);  // 00432AFA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00432AFF push eax
        Push(c, 0xB6525DFu);  // 00432B00 push 0xB6525DF
        c.ecx = c.edi;  // 00432B05 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00432B0C);  // 00432B07 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00432B0C mov eax, [eax]
    c.edi = c.eax + 0xBB8u;  // 00432B0E lea edi, [eax+0xBB8]
    CallAt(c, R32(0x9223C4u), 0x00432B1A);  // 00432B14 call [0x009223C4]
    c.edi = c.edi - c.eax;  // 00432B1A sub edi, eax
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00432B1C cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 00432B20 mulss xmm0, [0x0083EB4C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00432B28 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00432B2E mov ecx, [esp+0x10]
    W32(c.esp + 0x10u, c.ecx);  // 00432B32 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00432B36 movss xmm0, dword ptr [esp+0x10]
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 00432B43 jbe 0x00432B4C
        c.eax = 0x1u;  // 00432B45 mov eax, 0x01
        goto loc_00432B4E;  // 00432B4A jmp 0x00432B4E
    }
    c.eax = 0u;  // 00432B4C xor eax, eax
loc_00432B4E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00432B4E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00432B59 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00432B5D jnp 0x00432B68
        Push(c, c.ecx);  // 00432B5F push ecx
        CallAt(c, 0x0011E4F0, 0x00432B65);  // 00432B60 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00432B65 add esp, 0x04
    }
    c.edi = R32(c.esp + 0x1Cu);  // 00432B68 mov edi, [esp+0x1C]
    if (c.edi == R32(0x922EC0u)) goto loc_00432BE5;  // 00432B72 jz 0x00432BE5
    c.eax = 0u;  // 00432B74 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00432B78 setnle al
    if (c.eax == 0) goto loc_00432C3A;  // 00432B7D jz 0x00432C3A
    LoadSS(c, 0, R32(0x83ECE8u));  // 00432B83 movss xmm0, dword ptr [0x0083ECE8]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00432B8B movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00432B91 movss xmm0, dword ptr [0x0083EC9C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00432B99 movss [esp+0x1C], xmm0
    c.ebx = 0xF931A702u;  // 00432B9F mov ebx, 0xF931A702
loc_00432BA4:
    c.eax = c.esp + 0x20u;  // 00432BA4 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00432BA8 push eax
    c.ecx = c.esp + 0x14u;  // 00432BA9 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00432BAD push ecx
    c.edx = c.esp + 0x24u;  // 00432BAE lea edx, [esp+0x24]
    Push(c, c.edx);  // 00432BB2 push edx
    c.eax = c.esp + 0x20u;  // 00432BB3 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00432BB7 push eax
    Push(c, c.ecx);  // 00432BB8 push ecx
    c.eax = c.esp;  // 00432BB9 mov eax, esp
    Push(c, 0x427D50u);  // 00432BBB push 0x427D50
    Push(c, 0x0u);  // 00432BC0 push 0x00
    Push(c, 0x0u);  // 00432BC2 push 0x00
    Push(c, 0x0u);  // 00432BC4 push 0x00
    Push(c, 0x0u);  // 00432BC6 push 0x00
    W32(c.eax, c.esi);  // 00432BC8 mov [eax], esi
    CallAt(c, 0x0045BB40, 0x00432BCF);  // 00432BCA call 0x0045BB40
    c.esp = c.esp + 0x28u;  // 00432BCF add esp, 0x28
    Push(c, c.ebx);  // 00432BD2 push ebx
    Push(c, c.ecx);  // 00432BD3 push ecx
    c.eax = c.esp;  // 00432BD4 mov eax, esp
    W32(c.eax, c.esi);  // 00432BD6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00432BDD);  // 00432BD8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00432BDD add esp, 0x08
    c.edi = c.edi - 1u;  // 00432BE0 dec edi
    if (c.edi != 0) goto loc_00432BA4;  // 00432BE1 jnz 0x00432BA4
    goto loc_00432C3A;  // 00432BE3 jmp 0x00432C3A
loc_00432BE5:
    LoadSS(c, 0, R32(0x922EACu));  // 00432BE5 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = c.esp + 0x20u;  // 00432BED lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00432BF1 push ecx
    c.edx = c.esp + 0x14u;  // 00432BF2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00432BF6 push edx
    c.eax = c.esp + 0x24u;  // 00432BF7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00432BFB push eax
    c.ecx = c.esp + 0x20u;  // 00432BFC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00432C00 push ecx
    Push(c, c.ecx);  // 00432C01 push ecx
    c.eax = c.esp;  // 00432C02 mov eax, esp
    Push(c, 0x427D50u);  // 00432C04 push 0x427D50
    Push(c, 0x0u);  // 00432C09 push 0x00
    Push(c, 0x0u);  // 00432C0B push 0x00
    Push(c, 0x0u);  // 00432C0D push 0x00
    Push(c, 0x0u);  // 00432C0F push 0x00
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00432C11 movss [esp+0x38], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00432C17 movss [esp+0x44], xmm0
    W32(c.eax, c.esi);  // 00432C1D mov [eax], esi
    CallAt(c, 0x0045BB40, 0x00432C24);  // 00432C1F call 0x0045BB40
    c.esp = c.esp + 0x28u;  // 00432C24 add esp, 0x28
    c.eax = 0xF931A702u;  // 00432C27 mov eax, 0xF931A702
    Push(c, c.eax);  // 00432C2C push eax
    Push(c, c.ecx);  // 00432C2D push ecx
    c.eax = c.esp;  // 00432C2E mov eax, esp
    W32(c.eax, c.esi);  // 00432C30 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00432C37);  // 00432C32 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00432C37 add esp, 0x08
loc_00432C3A:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 00432C3A mov al, byte ptr [esp+0x18]
    Push(c, c.esi);  // 00432C3E push esi
    CallAt(c, 0x0011DB20, 0x00432C44);  // 00432C3F call 0x0011DB20
    c.edi = c.eax;  // 00432C44 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00432C46 add esp, 0x04
    if (c.edi == 0) {  // 00432C4B jnz 0x00432C52
        c.edi = 0x922E94u;  // 00432C4D mov edi, 0x922E94
    }
    c.ecx = c.edi;  // 00432C52 mov ecx, edi
    Push(c, 0xB74E4E8u);  // 00432C54 push 0xB74E4E8
    CallAt(c, 0x0011DB70, 0x00432C5E);  // 00432C59 call 0x0011DB70
    if (c.eax == 0) {  // 00432C60 jnz 0x00432C74
        c.eax = R32(0x922EC0u);  // 00432C62 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00432C67 push eax
        c.ecx = c.edi;  // 00432C68 mov ecx, edi
        Push(c, 0xB74E4E8u);  // 00432C6A push 0xB74E4E8
        CallAt(c, 0x0011EA10, 0x00432C74);  // 00432C6F call 0x0011EA10
    }
    Push(c, 0x219A5AEEu);  // 00432C74 push 0x219A5AEE
    Push(c, c.esi);  // 00432C79 push esi
    W32(c.eax, 0x1u);  // 00432C7A mov dword ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x00432C86);  // 00432C80 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00432C86 add esp, 0x08
    c.edi = Pop(c);  // 00432C89 pop edi
    c.esi = Pop(c);  // 00432C8A pop esi
    c.ebx = Pop(c);  // 00432C8B pop ebx
    return Ret(c);  // 00432C8C ret
}

// BroLvl_prologue_StukaDeath_WaitTill_432EC0 (00432EC0): the texts script_origin, Stuka_Death_Start, plane_explode_a, plane_explode_ground_a; calls ScriptString_FromText, ScriptString_Release, ScrIface_Jump9E8, BroLvl_prologue_KeyTable_GetArrayOrAdd, DynArray_Resize4_PROLOGUE, Scr_WaitTill; the script interface's 0x9222F0, 0x9221E4; an SEH frame
void BroLvl_prologue_StukaDeath_WaitTill_432EC0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00432EC0 push 0xFFFFFFFF
    Push(c, 0x33C318u);  // 00432EC2 push 0x33C318
    c.eax = R32(c.fs_base);  // 00432EC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00432ECD push eax
    W32(c.fs_base, c.esp);  // 00432ECE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00432ED5 sub esp, 0x14
    Push(c, c.ebx);  // 00432ED8 push ebx
    Push(c, c.esi);  // 00432ED9 push esi
    Push(c, c.edi);  // 00432EDA push edi
    Push(c, 0x83AB88u);  // 00432EDB push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00432EE0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00432EE9);  // 00432EE4 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00432EE9 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00432EEC push 0x00
    c.eax = c.esp + 0x18u;  // 00432EEE lea eax, [esp+0x18]
    Push(c, c.eax);  // 00432EF2 push eax
    c.ecx = c.esp + 0x14u;  // 00432EF3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00432EF7 push ecx
    W32(c.esp + 0x34u, 0x0u);  // 00432EF8 mov dword ptr [esp+0x34], 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00432F00 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00432F06 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00432F0C movss [esp+0x28], xmm0
    CallAt(c, R32(0x9222F0u), 0x00432F18);  // 00432F12 call [0x009222F0]
    c.edx = R32(0x921CBCu);  // 00432F18 mov edx, [0x00921CBC]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00432F1E or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00432F21 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00432F24 lea ecx, [esp+0x0C]
    W32(c.edx + 0x850u, c.eax);  // 00432F28 mov [edx+0x850], eax
    W32(c.esp + 0x28u, c.ebx);  // 00432F2E mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00432F37);  // 00432F32 call 0x0011D640
    Push(c, 0x7F6664u);  // 00432F37 push 0x7F6664
    c.ecx = c.esp + 0x10u;  // 00432F3C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00432F45);  // 00432F40 call 0x0011EB50
    c.eax = R32(0x921CBCu);  // 00432F45 mov eax, [0x00921CBC]
    c.edi = R32(c.eax + 0x850u);  // 00432F4A mov edi, [eax+0x850]
    c.eax = c.edi;  // 00432F50 mov eax, edi
    Push(c, c.eax);  // 00432F52 push eax
    W32(c.esp + 0x2Cu, 0x1u);  // 00432F53 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011DB20, 0x00432F60);  // 00432F5B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00432F60 add esp, 0x04
    if (c.eax == 0) {  // 00432F65 jnz 0x00432F6C
        c.eax = 0x922E94u;  // 00432F67 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 00432F6C push 0x78250ED9
    c.ecx = c.eax;  // 00432F71 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00432F78);  // 00432F73 call 0x0045CC20
    c.esi = c.eax;  // 00432F78 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00432F7A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00432F7F jnbe 0x00432F8C
        Push(c, 0x4u);  // 00432F81 push 0x04
        Push(c, 0x1u);  // 00432F83 push 0x01
        c.ecx = c.esi;  // 00432F85 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x00432F8C);  // 00432F87 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 00432F8C mov esi, [esi]
    Push(c, 0x0u);  // 00432F8E push 0x00
    Push(c, 0x0u);  // 00432F90 push 0x00
    Push(c, 0x25635B90u);  // 00432F92 push 0x25635B90
    c.eax = c.esp + 0x18u;  // 00432F97 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00432F9B push eax
    Push(c, c.edi);  // 00432F9C push edi
    CallAt(c, R32(0x9221E4u), 0x00432FA3);  // 00432F9D call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00432FA3 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00432FA6 lea ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 00432FAA mov [esi], eax
    W32(c.esp + 0x28u, c.ebx);  // 00432FAC mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00432FB5);  // 00432FB0 call 0x0011D640
    c.eax = 0x25635B90u;  // 00432FB5 mov eax, 0x25635B90
    Push(c, c.eax);  // 00432FBA push eax
    Push(c, c.ecx);  // 00432FBB push ecx
    c.ecx = R32(0x921CBCu);  // 00432FBC mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x850u);  // 00432FC2 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 00432FC8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00432FCA mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00432FCE mov [eax], edx
    CallAt(c, 0x0011E570, 0x00432FD5);  // 00432FD0 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00432FD5 add esp, 0x08
    Push(c, 0x7F5E28u);  // 00432FD8 push 0x7F5E28
    c.ecx = c.esp + 0x10u;  // 00432FDD lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00432FE6);  // 00432FE1 call 0x0011EB50
    c.eax = R32(0x921CBCu);  // 00432FE6 mov eax, [0x00921CBC]
    c.edi = R32(c.eax + 0x850u);  // 00432FEB mov edi, [eax+0x850]
    c.eax = c.edi;  // 00432FF1 mov eax, edi
    Push(c, c.eax);  // 00432FF3 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 00432FF4 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, 0x0011DB20, 0x00433001);  // 00432FFC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00433001 add esp, 0x04
    if (c.eax == 0) {  // 00433006 jnz 0x0043300D
        c.eax = 0x922E94u;  // 00433008 mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 0043300D push 0x78250ED9
    c.ecx = c.eax;  // 00433012 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x00433019);  // 00433014 call 0x0045CC20
    c.esi = c.eax;  // 00433019 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 0043301F jnbe 0x0043302C
        Push(c, 0x5u);  // 00433021 push 0x05
        Push(c, 0x2u);  // 00433023 push 0x02
        c.ecx = c.esi;  // 00433025 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x0043302C);  // 00433027 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 0043302C mov esi, [esi]
    Push(c, 0x0u);  // 0043302E push 0x00
    Push(c, 0x0u);  // 00433030 push 0x00
    Push(c, 0x25635B90u);  // 00433032 push 0x25635B90
    c.eax = c.esp + 0x18u;  // 00433037 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0043303B push eax
    Push(c, c.edi);  // 0043303C push edi
    c.esi = c.esi + 0x4u;  // 0043303D add esi, 0x04
    CallAt(c, R32(0x9221E4u), 0x00433046);  // 00433040 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00433046 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00433049 lea ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 0043304D mov [esi], eax
    W32(c.esp + 0x28u, c.ebx);  // 0043304F mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x00433058);  // 00433053 call 0x0011D640
    c.eax = 0x25635B90u;  // 00433058 mov eax, 0x25635B90
    Push(c, c.eax);  // 0043305D push eax
    Push(c, c.ecx);  // 0043305E push ecx
    c.ecx = R32(0x921CBCu);  // 0043305F mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x850u);  // 00433065 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 0043306B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0043306D mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00433071 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00433078);  // 00433073 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00433078 add esp, 0x08
    Push(c, 0x7F5DF4u);  // 0043307B push 0x7F5DF4
    c.ecx = c.esp + 0x14u;  // 00433080 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00433089);  // 00433084 call 0x0011EB50
    c.eax = R32(0x921CBCu);  // 00433089 mov eax, [0x00921CBC]
    c.edi = R32(c.eax + 0x850u);  // 0043308E mov edi, [eax+0x850]
    c.eax = c.edi;  // 00433094 mov eax, edi
    Push(c, c.eax);  // 00433096 push eax
    W32(c.esp + 0x2Cu, 0x3u);  // 00433097 mov dword ptr [esp+0x2C], 0x03
    CallAt(c, 0x0011DB20, 0x004330A4);  // 0043309F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 004330A4 add esp, 0x04
    if (c.eax == 0) {  // 004330A9 jnz 0x004330B0
        c.eax = 0x922E94u;  // 004330AB mov eax, 0x922E94
    }
    Push(c, 0x78250ED9u);  // 004330B0 push 0x78250ED9
    c.ecx = c.eax;  // 004330B5 mov ecx, eax
    CallAt(c, 0x0045CC20, 0x004330BC);  // 004330B7 call 0x0045CC20
    c.esi = c.eax;  // 004330BC mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 004330C2 jnbe 0x004330CF
        Push(c, 0x6u);  // 004330C4 push 0x06
        Push(c, 0x3u);  // 004330C6 push 0x03
        c.ecx = c.esi;  // 004330C8 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x004330CF);  // 004330CA call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 004330CF mov esi, [esi]
    Push(c, 0x0u);  // 004330D1 push 0x00
    Push(c, 0x0u);  // 004330D3 push 0x00
    Push(c, 0x25635B90u);  // 004330D5 push 0x25635B90
    c.eax = c.esp + 0x1Cu;  // 004330DA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004330DE push eax
    Push(c, c.edi);  // 004330DF push edi
    c.esi = c.esi + 0x8u;  // 004330E0 add esi, 0x08
    CallAt(c, R32(0x9221E4u), 0x004330E9);  // 004330E3 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 004330E9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004330EC lea ecx, [esp+0x10]
    W32(c.esi, c.eax);  // 004330F0 mov [esi], eax
    W32(c.esp + 0x28u, c.ebx);  // 004330F2 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x004330FB);  // 004330F6 call 0x0011D640
    c.eax = 0x25635B90u;  // 004330FB mov eax, 0x25635B90
    Push(c, c.eax);  // 00433100 push eax
    Push(c, c.ecx);  // 00433101 push ecx
    c.ecx = R32(0x921CBCu);  // 00433102 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x850u);  // 00433108 mov edx, [ecx+0x850]
    c.eax = c.esp;  // 0043310E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00433110 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00433114 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0043311B);  // 00433116 call 0x0011E570
    c.ecx = R32(c.esp + 0x28u);  // 0043311B mov ecx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0043311F add esp, 0x08
    c.edi = Pop(c);  // 00433122 pop edi
    c.esi = Pop(c);  // 00433123 pop esi
    W32(c.fs_base, c.ecx);  // 00433124 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0043312B pop ebx
    c.esp = c.esp + 0x20u;  // 0043312C add esp, 0x20
    return Ret(c);  // 0043312F ret
}

// BroLvl_prologue_Wait_4340F0 (004340F0): the texts event3_panzer1, Pro_E03L07_KEL_NOW; calls ScriptString_FromText, ScriptString_Release, Scr_Wait, FUN_00421180, Scr_StartThread_ent_str_PROLOGUE, Scr_StartThread_ent_arrent_i_PROLOGUE; the script interface's 0x922188, 0x9221C4, 0x9221A4, 0x922928, 0x92216C, 0x922E0C, 0x922D1C, 0x922D14, 0x922D24, 0x92268C; an SEH frame
void BroLvl_prologue_Wait_4340F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004340F0 push 0xFFFFFFFF
    Push(c, 0x33C43Au);  // 004340F2 push 0x33C43A
    c.eax = R32(c.fs_base);  // 004340F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004340FD push eax
    W32(c.fs_base, c.esp);  // 004340FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00434105 push ecx
    c.eax = R32(c.esp + 0x18u);  // 00434106 mov eax, [esp+0x18]
    Push(c, c.esi);  // 0043410A push esi
    Push(c, 0xE2A210CFu);  // 0043410B push 0xE2A210CF
    Push(c, c.eax);  // 00434110 push eax
    CallAt(c, R32(0x922188u), 0x00434117);  // 00434111 call [0x00922188]
    c.ecx = R32(0x921CBCu);  // 00434117 mov ecx, [0x00921CBC]
    c.esp = c.esp + 0x8u;  // 0043411D add esp, 0x08
    W8(c.ecx + 0x868u, uint8_t(0x0u));  // 00434120 mov byte ptr [ecx+0x868], 0x00
    Push(c, 0x7F4EA8u);  // 00434127 push 0x7F4EA8
    c.ecx = c.esp + 0x20u;  // 0043412C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00434135);  // 00434130 call 0x0011EB50
    Push(c, 0x0u);  // 00434135 push 0x00
    Push(c, 0x0u);  // 00434137 push 0x00
    Push(c, 0x0u);  // 00434139 push 0x00
    c.edx = c.esp + 0x28u;  // 0043413B lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0043413F push 0xD786B4C
    Push(c, c.edx);  // 00434144 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00434145 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00434153);  // 0043414D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00434153 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00434156 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0043415A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00434167);  // 00434162 call 0x0011D640
    c.eax = R32(0x921CBCu);  // 00434167 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0043416E jz 0x00434175
        c.eax = c.eax + 0x4u;  // 00434170 add eax, 0x04
        goto loc_00434177;  // 00434173 jmp 0x00434177
    }
    c.eax = 0u;  // 00434175 xor eax, eax
loc_00434177:
    c.eax = R32(c.eax);  // 00434177 mov eax, [eax]
    Push(c, 0x3E5C07E6u);  // 00434179 push 0x3E5C07E6
    Push(c, c.eax);  // 0043417E push eax
    CallAt(c, R32(0x9221A4u), 0x00434185);  // 0043417F call [0x009221A4]
    Push(c, 0x3F800000u);  // 00434185 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0043418F);  // 0043418A call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0043418F mov eax, [0x00921CBC]
    c.eax = R32(c.eax + 0x848u);  // 00434194 mov eax, [eax+0x848]
    c.ecx = 0u;  // 0043419A xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0043419C mov cl, byte ptr [0x00922ED0]
    c.esp = c.esp + 0xCu;  // 004341A2 add esp, 0x0C
    Push(c, c.ecx);  // 004341A5 push ecx
    Push(c, 0x4273D0u);  // 004341A6 push 0x4273D0
    Push(c, c.ecx);  // 004341AB push ecx
    c.ecx = c.esp;  // 004341AC mov ecx, esp
    W32(c.ecx, c.eax);  // 004341AE mov [ecx], eax
    CallAt(c, 0x00421180, 0x004341B5);  // 004341B0 call 0x00421180
    Push(c, 0x40000000u);  // 004341B5 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x004341BF);  // 004341BA call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 004341BF mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 004341C5 mov eax, [edx+0x848]
    c.ecx = 0u;  // 004341CB xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004341CD mov cl, byte ptr [0x00922ED0]
    c.esp = c.esp + 0x10u;  // 004341D3 add esp, 0x10
    Push(c, c.ecx);  // 004341D6 push ecx
    Push(c, 0x4275F0u);  // 004341D7 push 0x4275F0
    Push(c, c.ecx);  // 004341DC push ecx
    c.ecx = c.esp;  // 004341DD mov ecx, esp
    W32(c.ecx, c.eax);  // 004341DF mov [ecx], eax
    CallAt(c, 0x00421180, 0x004341E6);  // 004341E1 call 0x00421180
    Push(c, 0x40800000u);  // 004341E6 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x004341F0);  // 004341EB call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 004341F0 mov eax, [0x00921CBC]
    c.esp = c.esp + 0x10u;  // 004341F5 add esp, 0x10
    if (c.eax != 0) {  // 004341FA jz 0x00434201
        c.eax = c.eax + 0x4u;  // 004341FC add eax, 0x04
        goto loc_00434203;  // 004341FF jmp 0x00434203
    }
    c.eax = 0u;  // 00434201 xor eax, eax
loc_00434203:
    c.esi = R32(c.eax);  // 00434203 mov esi, [eax]
    Push(c, 0xCu);  // 00434205 push 0x0C
    CallAt(c, R32(0x922928u), 0x0043420D);  // 00434207 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0043420D add esp, 0x04
    if (c.eax != 0) {  // 00434212 jz 0x00434226
        W32(c.eax, 0x7F5BA0u);  // 00434214 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41D6B0u);  // 0043421A mov dword ptr [eax+0x04], 0x41D6B0
        W32(c.eax + 0x8u, c.esi);  // 00434221 mov [eax+0x08], esi
        goto loc_00434228;  // 00434224 jmp 0x00434228
    }
    c.eax = 0u;  // 00434226 xor eax, eax
loc_00434228:
    Push(c, 0x0u);  // 00434228 push 0x00
    Push(c, c.eax);  // 0043422A push eax
    Push(c, c.esi);  // 0043422B push esi
    Push(c, 0x0u);  // 0043422C push 0x00
    Push(c, 0x0u);  // 0043422E push 0x00
    Push(c, 0x0u);  // 00434230 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00434238);  // 00434232 call [0x0092216C]
    Push(c, 0x3F800000u);  // 00434238 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00434242);  // 0043423D call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00434242 add esp, 0x1C
    Push(c, 0x7F6750u);  // 00434245 push 0x7F6750
    c.ecx = c.esp + 0x20u;  // 0043424A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00434253);  // 0043424E call 0x0011EB50
    c.edx = R32(0x921CBCu);  // 00434253 mov edx, [0x00921CBC]
    Push(c, c.eax);  // 00434259 push eax
    Push(c, c.ecx);  // 0043425A push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0043425B mov ecx, [edx+0x840]
    c.eax = c.esp;  // 00434261 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00434263 mov [esp+0x0C], esp
    Push(c, 0x425640u);  // 00434267 push 0x425640
    Push(c, 0x0u);  // 0043426C push 0x00
    Push(c, 0x0u);  // 0043426E push 0x00
    Push(c, 0x0u);  // 00434270 push 0x00
    Push(c, 0x0u);  // 00434272 push 0x00
    W32(c.esp + 0x2Cu, 0x1u);  // 00434274 mov dword ptr [esp+0x2C], 0x01
    W32(c.eax, c.ecx);  // 0043427C mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x00434283);  // 0043427E call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 00434283 add esp, 0x1C
    c.ecx = c.esp + 0x1Cu;  // 00434286 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0043428A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00434297);  // 00434292 call 0x0011D640
    Push(c, 0x3E800000u);  // 00434297 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x004342A1);  // 0043429C call 0x0011E4F0
    c.edx = R32(0x921CBCu);  // 004342A1 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 004342A7 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 004342AD push 0x00
    Push(c, c.eax);  // 004342AF push eax
    CallAt(c, R32(0x922E0Cu), 0x004342B6);  // 004342B0 call [0x00922E0C]
    c.ecx = R32(0x921CBCu);  // 004342B6 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 004342BC mov edx, [ecx+0x848]
    Push(c, 0x0u);  // 004342C2 push 0x00
    Push(c, c.edx);  // 004342C4 push edx
    CallAt(c, R32(0x922D1Cu), 0x004342CB);  // 004342C5 call [0x00922D1C]
    c.eax = R32(0x921CBCu);  // 004342CB mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 004342D0 mov ecx, [eax+0x848]
    Push(c, 0x0u);  // 004342D6 push 0x00
    Push(c, c.ecx);  // 004342D8 push ecx
    CallAt(c, R32(0x922D14u), 0x004342DF);  // 004342D9 call [0x00922D14]
    c.edx = R32(0x921CBCu);  // 004342DF mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 004342E5 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 004342EB push 0x00
    Push(c, c.eax);  // 004342ED push eax
    CallAt(c, R32(0x922D24u), 0x004342F4);  // 004342EE call [0x00922D24]
    c.ecx = R32(0x921CBCu);  // 004342F4 mov ecx, [0x00921CBC]
    c.edx = R32(0x921CD0u);  // 004342FA mov edx, [0x00921CD0]
    c.eax = R32(c.ecx + 0x848u);  // 00434300 mov eax, [ecx+0x848]
    Push(c, c.edx);  // 00434306 push edx
    Push(c, c.eax);  // 00434307 push eax
    CallAt(c, R32(0x92268Cu), 0x0043430E);  // 00434308 call [0x0092268C]
    c.eax = R32(0x921CBCu);  // 0043430E mov eax, [0x00921CBC]
    c.esp = c.esp + 0x2Cu;  // 00434313 add esp, 0x2C
    if (c.eax != 0) {  // 00434318 jz 0x0043431F
        c.ecx = c.eax + 0x4u;  // 0043431A lea ecx, [eax+0x04]
        goto loc_00434321;  // 0043431D jmp 0x00434321
    }
    c.ecx = 0u;  // 0043431F xor ecx, ecx
loc_00434321:
    c.edx = c.esp + 0x1Cu;  // 00434321 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00434325 push edx
    c.eax = c.eax + 0x880u;  // 00434326 add eax, 0x880
    Push(c, c.eax);  // 0043432B push eax
    Push(c, c.ecx);  // 0043432C push ecx
    c.ecx = R32(c.ecx);  // 0043432D mov ecx, [ecx]
    c.eax = c.esp;  // 0043432F mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00434331 mov [esp+0x10], esp
    Push(c, 0x42C6D0u);  // 00434335 push 0x42C6D0
    Push(c, 0x0u);  // 0043433A push 0x00
    Push(c, 0x0u);  // 0043433C push 0x00
    Push(c, 0x0u);  // 0043433E push 0x00
    Push(c, 0x0u);  // 00434340 push 0x00
    W32(c.esp + 0x3Cu, 0x1u);  // 00434342 mov dword ptr [esp+0x3C], 0x01
    W32(c.eax, c.ecx);  // 0043434A mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x00434351);  // 0043434C call 0x0045E0C0
    c.edx = R32(0x921CBCu);  // 00434351 mov edx, [0x00921CBC]
    c.ecx = R32(c.esp + 0x28u);  // 00434357 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x20u;  // 0043435B add esp, 0x20
    W8(c.edx + 0x868u, uint8_t(0x1u));  // 0043435E mov byte ptr [edx+0x868], 0x01
    W32(c.fs_base, c.ecx);  // 00434365 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0043436C pop esi
    c.esp = c.esp + 0x10u;  // 0043436D add esp, 0x10
    return Ret(c);  // 00434370 ret
}

// BroLvl_prologue_WaitExactLoop_444050 (00444050): calls Scr_StartThread_ent_i_f_i_PROLOGUE, Scr_WaitExact, Scr_WaitFrames; the script interface's 0x922188, 0x922B20, 0x922268, 0x922230, 0x922794, 0x9221A4, 0x922540; a loop
void BroLvl_prologue_WaitExactLoop_444050(X86Context& c) {
    c.esp = c.esp - 0x44u;  // 00444050 sub esp, 0x44
    Push(c, c.ebx);  // 00444053 push ebx
    Push(c, c.ebp);  // 00444054 push ebp
    Push(c, c.esi);  // 00444055 push esi
    c.esi = R32(c.esp + 0x54u);  // 00444056 mov esi, [esp+0x54]
    Push(c, c.edi);  // 0044405A push edi
    Push(c, 0x976FE5A7u);  // 0044405B push 0x976FE5A7
    Push(c, c.esi);  // 00444060 push esi
    CallAt(c, R32(0x922188u), 0x00444067);  // 00444061 call [0x00922188]
    c.eax = c.esp + 0x44u;  // 00444067 lea eax, [esp+0x44]
    Push(c, c.esi);  // 0044406B push esi
    Push(c, c.eax);  // 0044406C push eax
    CallAt(c, R32(0x922B20u), 0x00444073);  // 0044406D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00444073 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00444075 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00444078 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.ecx);  // 0044407B mov [esp+0x34], ecx
    c.ecx = c.esp + 0x58u;  // 0044407F lea ecx, [esp+0x58]
    Push(c, c.esi);  // 00444083 push esi
    Push(c, c.ecx);  // 00444084 push ecx
    W32(c.esp + 0x40u, c.edx);  // 00444085 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 00444089 mov [esp+0x44], eax
    CallAt(c, R32(0x922B20u), 0x00444093);  // 0044408D call [0x00922B20]
    c.edx = R32(c.eax);  // 00444093 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00444095 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x83F010u));  // 00444098 movss xmm0, dword ptr [0x0083F010]
    W32(c.esp + 0x48u, c.edx);  // 004440A0 mov [esp+0x48], edx
    c.edx = R32(c.eax + 0x8u);  // 004440A4 mov edx, [eax+0x08]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 004440A7 movss [esp+0x30], xmm0
    W32(c.esp + 0x4Cu, c.ecx);  // 004440AD mov [esp+0x4C], ecx
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 004440B1 movss xmm0, dword ptr [esp+0x4C]
    c.eax = c.esp + 0x60u;  // 004440B7 lea eax, [esp+0x60]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 004440BB movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 004440C1 movss xmm0, dword ptr [esp+0x44]
    Push(c, c.esi);  // 004440C7 push esi
    Push(c, c.eax);  // 004440C8 push eax
    W32(c.esp + 0x58u, c.edx);  // 004440C9 mov [esp+0x58], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004440CD movss [esp+0x40], xmm0
    CallAt(c, R32(0x922B20u), 0x004440D9);  // 004440D3 call [0x00922B20]
    c.ecx = c.esp + 0x68u;  // 004440D9 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 004440DD push esi
    Push(c, c.ecx);  // 004440DE push ecx
    CallAt(c, R32(0x922B20u), 0x004440E5);  // 004440DF call [0x00922B20]
    c.edx = R32(c.eax);  // 004440E5 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 004440E7 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 004440EB mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 004440EE mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004440F2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x40u;  // 004440F5 lea eax, [esp+0x40]
    Push(c, c.eax);  // 004440F9 push eax
    c.ecx = c.esp + 0x5Cu;  // 004440FA lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 004440FE push ecx
    W32(c.esp + 0x68u, c.edx);  // 004440FF mov [esp+0x68], edx
    CallAt(c, R32(0x922268u), 0x00444109);  // 00444103 call [0x00922268]
    c.esp = c.esp + 0x30u;  // 00444109 add esp, 0x30
    c.edx = c.esp + 0x5Cu;  // 0044410C lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00444110 push edx
    c.eax = c.esp + 0x5Cu;  // 00444111 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00444115 push eax
    c.ecx = c.esp + 0x1Cu;  // 00444116 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0044411A push ecx
    Push(c, c.ecx);  // 0044411B push ecx
    c.eax = c.esp;  // 0044411C mov eax, esp
    Push(c, 0x43F090u);  // 0044411E push 0x43F090
    Push(c, 0x0u);  // 00444123 push 0x00
    Push(c, 0x0u);  // 00444125 push 0x00
    FstpF(c, c.esp + 0x74u);  // 00444127 fstp [esp+0x74]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 0044412B movss xmm0, dword ptr [esp+0x74]
    c.xmm[1] = c.xmm[0];  // 00444131 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F0CCu));  // 00444134 mulss xmm1, [0x0083F0CC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EDC8u));  // 0044413C mulss xmm0, [0x0083EDC8]
    Push(c, 0x0u);  // 00444144 push 0x00
    Push(c, 0x0u);  // 00444146 push 0x00
    W32(c.esp + 0x7Cu, c.xmm[1].u[0]);  // 00444148 movss [esp+0x7C], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0044414E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, 0x6u);  // 00444154 mov dword ptr [esp+0x38], 0x06
    W32(c.eax, c.esi);  // 0044415C mov [eax], esi
    CallAt(c, 0x0045B4C0, 0x00444163);  // 0044415E call 0x0045B4C0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00444163 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x7Cu);  // 00444169 divss xmm0, [esp+0x7C]
    c.esp = c.esp + 0x24u;  // 0044416F add esp, 0x24
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00444172 movss [esp+0x58], xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EDC8u);  // 00444178 subss xmm0, [0x0083EDC8]
    c.ebx = R32(c.esp + 0x58u);  // 00444180 mov ebx, [esp+0x58]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00444184 movss [esp+0x14], xmm0
    c.ebp = R32(c.esp + 0x14u);  // 0044418A mov ebp, [esp+0x14]
    c.edi = 0u;  // 0044418E xor edi, edi
loc_00444190:
    Push(c, 0x43480000u);  // 00444190 push 0x43480000
    CallAt(c, R32(0x922230u), 0x0044419B);  // 00444195 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EF08u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0044419B fsubr [0x0083EF08]
    c.edx = c.esp + 0x4Cu;  // 004441A1 lea edx, [esp+0x4C]
    Push(c, c.esi);  // 004441A5 push esi
    Push(c, c.edx);  // 004441A6 push edx
    FstpF(c, c.esp + 0x50u);  // 004441A7 fstp [esp+0x50]
    CallAt(c, R32(0x922B20u), 0x004441B1);  // 004441AB call [0x00922B20]
    c.ecx = R32(c.eax);  // 004441B1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 004441B3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004441B6 mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.ecx);  // 004441B9 mov [esp+0x30], ecx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 004441BD movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 004441C3 addss xmm0, [esp+0x1C]
    W32(c.esp + 0x38u, c.eax);  // 004441C9 mov [esp+0x38], eax
    x87_push(c, double(F(c.esp + 0x38u)));  // 004441CD fld [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 004441D1 fadd [esp+0x50]
    Push(c, 0x0u);  // 004441D5 push 0x00
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 004441D7 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 004441DD mov ecx, [esp+0x40]
    Push(c, 0x0u);  // 004441E1 push 0x00
    FstpF(c, c.esp + 0x4Cu);  // 004441E3 fstp [esp+0x4C]
    c.eax = R32(c.esp + 0x4Cu);  // 004441E7 mov eax, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.edx);  // 004441EB mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 004441EF movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x2Cu, c.ecx);  // 004441F5 mov [esp+0x2C], ecx
    Push(c, c.ebx);  // 004441F9 push ebx
    c.ecx = c.esp + 0x30u;  // 004441FA lea ecx, [esp+0x30]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 004441FE movss [esp+0x4C], xmm0
    c.edx = R32(c.esp + 0x4Cu);  // 00444204 mov edx, [esp+0x4C]
    Push(c, c.ecx);  // 00444208 push ecx
    Push(c, c.esi);  // 00444209 push esi
    W32(c.esp + 0x3Cu, c.edx);  // 0044420A mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0044420E mov [esp+0x40], eax
    CallAt(c, R32(0x922794u), 0x00444218);  // 00444212 call [0x00922794]
    Push(c, c.ebp);  // 00444218 push ebp
    CallAt(c, 0x0011E4B0, 0x0044421E);  // 00444219 call 0x0011E4B0
    c.esp = c.esp + 0x24u;  // 0044421E add esp, 0x24
    if (c.edi != 0x12u) goto loc_00444247;  // 00444224 jnz 0x00444247
    c.eax = R32(0x921CBCu);  // 00444226 mov eax, [0x00921CBC]
    if (c.eax != 0) {  // 0044422D jz 0x00444234
        c.eax = c.eax + 0x4u;  // 0044422F add eax, 0x04
        goto loc_00444236;  // 00444232 jmp 0x00444236
    }
    c.eax = 0u;  // 00444234 xor eax, eax
loc_00444236:
    c.edx = R32(c.eax);  // 00444236 mov edx, [eax]
    Push(c, 0x31C1F88Bu);  // 00444238 push 0x31C1F88B
    Push(c, c.edx);  // 0044423D push edx
    CallAt(c, R32(0x9221A4u), 0x00444244);  // 0044423E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00444244 add esp, 0x08
loc_00444247:
    c.edi = c.edi + 1u;  // 00444247 inc edi
    if (int32_t(c.edi) < int32_t(0x14u)) goto loc_00444190;  // 0044424B jl 0x00444190
    Push(c, 0x0u);  // 00444251 push 0x00
    CallAt(c, 0x0011E540, 0x00444258);  // 00444253 call 0x0011E540
    Push(c, c.esi);  // 00444258 push esi
    CallAt(c, R32(0x922540u), 0x0044425F);  // 00444259 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0044425F add esp, 0x08
    c.edi = Pop(c);  // 00444262 pop edi
    c.esi = Pop(c);  // 00444263 pop esi
    c.ebp = Pop(c);  // 00444264 pop ebp
    c.ebx = Pop(c);  // 00444265 pop ebx
    c.esp = c.esp + 0x44u;  // 00444266 add esp, 0x44
    return Ret(c);  // 00444269 ret
}

// BroLvl_prologue_Event3Mortars_WaitLoop_446AE9 (00446AE9): a piece of BroLvl_prologue_Event3Mortars (+0x5B9); the texts script_origin, artillery_dirt; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, Scr_Free; the script interface's 0x922B20, 0x9223C4, 0x922928, 0x92216C, 0x92222C, 0x9222F0, 0x9221DC, 0x922B90, 0x922428; a loop
void BroLvl_prologue_Event3Mortars_WaitLoop_446AE9(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp;  // 00446AE9 lea esp, [esp]
loc_00446AF0:
    c.edx = R32(0x921CD0u);  // 00446AF0 mov edx, [0x00921CD0]
    Push(c, c.edx);  // 00446AF6 push edx
    c.eax = c.esp + 0x38u;  // 00446AF7 lea eax, [esp+0x38]
    Push(c, c.eax);  // 00446AFB push eax
    CallAt(c, R32(0x922B20u), 0x00446B02);  // 00446AFC call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 00446B02 mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00446B05 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00446B07 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(0x7E5C14u));  // 00446B0A movss xmm0, dword ptr [0x007E5C14]
    c.esp = c.esp + 0x8u;  // 00446B12 add esp, 0x08
    W32(c.esp + 0x20u, c.edx);  // 00446B15 mov [esp+0x20], edx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0x1Cu, c.ecx);  // 00446B1E mov [esp+0x1C], ecx
    W32(c.esp + 0x24u, c.eax);  // 00446B22 mov [esp+0x24], eax
    if (!(fa > fb)) goto loc_00446BE0;  // 00446B26 jbe 0x00446BE0
    CallAt(c, R32(0x9223C4u), 0x00446B32);  // 00446B2C call [0x009223C4]
    c.ecx = 0u;  // 00446B32 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00446B36 setnle cl
    c.eax = c.ecx;  // 00446B39 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00446BA9;  // 00446B3D jz 0x00446BA9
    c.eax = R32(0x921CBCu);  // 00446B3F mov eax, [0x00921CBC]
    if (c.eax != c.ebx) {  // 00446B46 jz 0x00446B4D
        c.eax = c.eax + 0x4u;  // 00446B48 add eax, 0x04
        goto loc_00446B4F;  // 00446B4B jmp 0x00446B4F
    }
    c.eax = 0u;  // 00446B4D xor eax, eax
loc_00446B4F:
    c.esi = R32(c.eax);  // 00446B4F mov esi, [eax]
    Push(c, 0x14u);  // 00446B51 push 0x14
    CallAt(c, R32(0x922928u), 0x00446B59);  // 00446B53 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00446B59 add esp, 0x04
    if (c.eax != c.ebx) {  // 00446B5E jz 0x00446B7E
        W32(c.eax, 0x7F4B90u);  // 00446B60 mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x4u, 0x431E90u);  // 00446B66 mov dword ptr [eax+0x04], 0x431E90
        W32(c.eax + 0x8u, c.esi);  // 00446B6D mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00446B70 mov [eax+0x0C], edi
        c.edx = R32(0x922EBCu);  // 00446B73 mov edx, [0x00922EBC]
        W32(c.eax + 0x10u, c.edx);  // 00446B79 mov [eax+0x10], edx
        goto loc_00446B80;  // 00446B7C jmp 0x00446B80
    }
    c.eax = 0u;  // 00446B7E xor eax, eax
loc_00446B80:
    Push(c, c.ebx);  // 00446B80 push ebx
    Push(c, c.eax);  // 00446B81 push eax
    Push(c, c.esi);  // 00446B82 push esi
    Push(c, c.ebx);  // 00446B83 push ebx
    Push(c, c.ebx);  // 00446B84 push ebx
    Push(c, c.ebx);  // 00446B85 push ebx
    CallAt(c, R32(0x92216Cu), 0x00446B8C);  // 00446B86 call [0x0092216C]
    CallAt(c, R32(0x9223C4u), 0x00446B92);  // 00446B8C call [0x009223C4]
    Push(c, 0xBB8u);  // 00446B92 push 0xBB8
    c.esi = c.eax;  // 00446B97 mov esi, eax
    CallAt(c, R32(0x92222Cu), 0x00446B9F);  // 00446B99 call [0x0092222C]
    c.eax = c.eax + 0xBB8u;  // 00446B9F add eax, 0xBB8
    c.esp = c.esp + 0x1Cu;  // 00446BA4 add esp, 0x1C
    c.esi = c.esi + c.eax;  // 00446BA7 add esi, eax
loc_00446BA9:
    c.eax = R32(0x921CD0u);  // 00446BA9 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00446BAE push eax
    c.ecx = c.esp + 0x44u;  // 00446BAF lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00446BB3 push ecx
    CallAt(c, R32(0x922B20u), 0x00446BBA);  // 00446BB4 call [0x00922B20]
    c.edx = R32(c.eax);  // 00446BBA mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00446BBC mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x7F7D14u));  // 00446BBF movss xmm0, dword ptr [0x007F7D14]
    W32(c.esp + 0x18u, c.edx);  // 00446BC7 mov [esp+0x18], edx
    c.edx = R32(c.eax + 0x8u);  // 00446BCB mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00446BCE add esp, 0x08
    W32(c.esp + 0x14u, c.ecx);  // 00446BD1 mov [esp+0x14], ecx
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0x14u);
    W32(c.esp + 0x18u, c.edx);  // 00446BDA mov [esp+0x18], edx
    if (fa > fb) goto loc_00446BF2;  // 00446BDE jnbe 0x00446BF2
loc_00446BE0:
    Push(c, 0x3F000000u);  // 00446BE0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00446BEA);  // 00446BE5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00446BEA add esp, 0x04
    goto loc_00446AF0;  // 00446BED jmp 0x00446AF0
loc_00446BF2:
    c.eax = R32(0x921CBCu);  // 00446BF2 mov eax, [0x00921CBC]
    Push(c, 0x83AB88u);  // 00446BF7 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 00446BFC lea ecx, [esp+0x10]
    W8(c.eax + 0xF0u, uint8_t(0x1u));  // 00446C00 mov byte ptr [eax+0xF0], 0x01
    CallAt(c, 0x0011EB50, 0x00446C0C);  // 00446C07 call 0x0011EB50
    c.ecx = R32(0x921CD0u);  // 00446C0C mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00446C12 push ecx
    c.edx = c.esp + 0x44u;  // 00446C13 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00446C17 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00446C18 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x922B20u), 0x00446C23);  // 00446C1D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00446C23 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00446C25 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00446C29 mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 00446C2C mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 00446C30 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 00446C33 push ebx
    c.ecx = c.esp + 0x28u;  // 00446C34 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00446C38 push ecx
    c.edx = c.esp + 0x1Cu;  // 00446C39 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00446C3D push edx
    W32(c.esp + 0x38u, c.eax);  // 00446C3E mov [esp+0x38], eax
    CallAt(c, R32(0x9222F0u), 0x00446C48);  // 00446C42 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00446C48 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00446C4B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 00446C4F mov esi, eax
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00446C51 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00446C5A);  // 00446C55 call 0x0011D640
    Push(c, 0x7F7C7Cu);  // 00446C5A push 0x7F7C7C
    c.ecx = c.esp + 0x10u;  // 00446C5F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00446C68);  // 00446C63 call 0x0011EB50
    Push(c, c.ebx);  // 00446C68 push ebx
    Push(c, c.ebx);  // 00446C69 push ebx
    Push(c, c.ebx);  // 00446C6A push ebx
    c.eax = c.esp + 0x18u;  // 00446C6B lea eax, [esp+0x18]
    Push(c, c.eax);  // 00446C6F push eax
    Push(c, c.esi);  // 00446C70 push esi
    W8(c.esp + 0x68u, uint8_t(0x3u));  // 00446C71 mov byte ptr [esp+0x68], 0x03
    CallAt(c, R32(0x9221DCu), 0x00446C7C);  // 00446C76 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00446C7C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00446C7F lea ecx, [esp+0x0C]
    W8(c.esp + 0x54u, uint8_t((c.ebx & 0xFF)));  // 00446C83 mov byte ptr [esp+0x54], bl
    CallAt(c, 0x0011D640, 0x00446C8C);  // 00446C87 call 0x0011D640
    c.ecx = R32(0x921CD0u);  // 00446C8C mov ecx, [0x00921CD0]
    Push(c, c.ecx);  // 00446C92 push ecx
    CallAt(c, R32(0x922B90u), 0x00446C99);  // 00446C93 call [0x00922B90]
    c.edx = R32(0x921CD0u);  // 00446C99 mov edx, [0x00921CD0]
    c.eax = c.eax + 0x64u;  // 00446C9F add eax, 0x64
    Push(c, c.edx);  // 00446CA2 push edx
    W32(c.esp + 0x18u, c.eax);  // 00446CA3 mov [esp+0x18], eax
    CallAt(c, R32(0x922B90u), 0x00446CAD);  // 00446CA7 call [0x00922B90]
    c.eax = c.eax + 0x64u;  // 00446CAD add eax, 0x64
    W32(c.esp + 0x14u, c.eax);  // 00446CB0 mov [esp+0x14], eax
    c.eax = R32(0x921CD0u);  // 00446CB4 mov eax, [0x00921CD0]
    Push(c, c.eax);  // 00446CB9 push eax
    c.ecx = c.esp + 0x4Cu;  // 00446CBA lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00446CBE push ecx
    CallAt(c, R32(0x922B20u), 0x00446CC5);  // 00446CBF call [0x00922B20]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00446CC5 fild [esp+0x20]
    c.edx = R32(c.eax);  // 00446CC9 mov edx, [eax]
    W32(c.esp + 0x44u, c.edx);  // 00446CCB mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x4u);  // 00446CCF mov ecx, [eax+0x04]
    FstpF(c, c.esp + 0x20u);  // 00446CD2 fstp [esp+0x20]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 00446CD6 fild [esp+0x1C]
    W32(c.esp + 0x48u, c.ecx);  // 00446CDA mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x8u);  // 00446CDE mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x20u);  // 00446CE1 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00446CE5 push eax
    FstpF(c, c.esp + 0x20u);  // 00446CE6 fstp [esp+0x20]
    c.ecx = R32(c.esp + 0x20u);  // 00446CEA mov ecx, [esp+0x20]
    Push(c, c.ecx);  // 00446CEE push ecx
    W32(c.esp + 0x54u, c.edx);  // 00446CEF mov [esp+0x54], edx
    c.edx = c.esp + 0x4Cu;  // 00446CF3 lea edx, [esp+0x4C]
    Push(c, 0x43800000u);  // 00446CF7 push 0x43800000
    Push(c, c.edx);  // 00446CFC push edx
    CallAt(c, R32(0x922428u), 0x00446D03);  // 00446CFD call [0x00922428]
    c.eax = R32(c.esp + 0x48u);  // 00446D03 mov eax, [esp+0x48]
    c.esp = c.esp + 0x20u;  // 00446D07 add esp, 0x20
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 00446D0A mov dword ptr [esp+0x54], 0xFFFFFFFF
    if (c.eax != c.ebx) {  // 00446D14 jz 0x00446D1F
        Push(c, c.eax);  // 00446D16 push eax
        CallAt(c, 0x002F5E10, 0x00446D1C);  // 00446D17 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00446D1C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 00446D1F mov ecx, [esp+0x4C]
    c.edi = Pop(c);  // 00446D23 pop edi
    c.esi = Pop(c);  // 00446D24 pop esi
    W32(c.fs_base, c.ecx);  // 00446D25 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00446D2C pop ebx
    c.esp = c.esp + 0x4Cu;  // 00446D2D add esp, 0x4C
    return Ret(c);  // 00446D30 ret
}

// BroLvl_prologue_Event1Jeep1_Wait_451BA0 (00451BA0): a piece of BroLvl_prologue_Event1Jeep1 (+0x7F0); the texts ARPL_StukaBy_New_1, event1_stuka2_path, event1_aa_2, event1_aa_1; calls ScriptString_FromText, BroLvl_prologue_SpawnVehicleDrone, ScriptString_Release, Scr_Wait; the script interface's 0x9221C4, 0x922928, 0x92216C; an SEH frame
void BroLvl_prologue_Event1Jeep1_Wait_451BA0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00451BA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00451BA6 push 0xFFFFFFFF
    Push(c, 0x33D71Cu);  // 00451BA8 push 0x33D71C
    Push(c, c.eax);  // 00451BAD push eax
    W32(c.fs_base, c.esp);  // 00451BAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00451BB5 sub esp, 0x0C
    Push(c, c.esi);  // 00451BB8 push esi
    c.esi = R32(0x921CBCu);  // 00451BB9 mov esi, [0x00921CBC]
    ua = c.esi;
    Push(c, c.edi);  // 00451BC1 push edi
    if (ua != 0) {  // 00451BC2 jz 0x00451BC9
        c.esi = c.esi + 0x4u;  // 00451BC4 add esi, 0x04
        goto loc_00451BCB;  // 00451BC7 jmp 0x00451BCB
    }
    c.esi = 0u;  // 00451BC9 xor esi, esi
loc_00451BCB:
    LoadSS(c, 0, R32(0x83EBA8u));  // 00451BCB movss xmm0, dword ptr [0x0083EBA8]
    W8(c.esp + 0x8u, uint8_t(0x1u));  // 00451BD3 mov byte ptr [esp+0x08], 0x01
    c.eax = R32(c.esp + 0x8u);  // 00451BD8 mov eax, [esp+0x08]
    Push(c, c.eax);  // 00451BDC push eax
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00451BDD mov byte ptr [esp+0x0C], 0x00
    c.ecx = R32(c.esp + 0xCu);  // 00451BE2 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00451BE6 push ecx
    Push(c, c.ecx);  // 00451BE7 push ecx
    W32(c.esp + 0x18u, c.esp);  // 00451BE8 mov [esp+0x18], esp
    c.eax = c.esp;  // 00451BEC mov eax, esp
    Push(c, c.ecx);  // 00451BEE push ecx
    c.ecx = c.esp;  // 00451BEF mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00451BF1 mov [esp+0x1C], esp
    Push(c, 0x7F4ED4u);  // 00451BF5 push 0x7F4ED4
    W32(c.eax, c.xmm[0].u[0]);  // 00451BFA movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x00451C03);  // 00451BFE call 0x0011EB50
    Push(c, c.ecx);  // 00451C03 push ecx
    c.eax = c.esp;  // 00451C04 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00451C06 mov [esp+0x1C], esp
    W32(c.eax, 0x2710u);  // 00451C0A mov dword ptr [eax], 0x2710
    c.edx = R32(0x922EA4u);  // 00451C10 mov edx, [0x00922EA4]
    Push(c, c.edx);  // 00451C16 push edx
    Push(c, c.ecx);  // 00451C17 push ecx
    c.ecx = c.esp;  // 00451C18 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00451C1A mov [esp+0x24], esp
    Push(c, 0x7F86C4u);  // 00451C1E push 0x7F86C4
    W32(c.esp + 0x3Cu, 0x0u);  // 00451C23 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011EB50, 0x00451C30);  // 00451C2B call 0x0011EB50
    c.eax = 0x229C91ACu;  // 00451C30 mov eax, 0x229C91AC
    Push(c, c.eax);  // 00451C35 push eax
    Push(c, c.ecx);  // 00451C36 push ecx
    c.ecx = R32(c.esi);  // 00451C37 mov ecx, [esi]
    c.eax = c.esp;  // 00451C39 mov eax, esp
    c.edx = c.esp + 0x34u;  // 00451C3B lea edx, [esp+0x34]
    W32(c.esp + 0x30u, c.esp);  // 00451C3F mov [esp+0x30], esp
    Push(c, c.edx);  // 00451C43 push edx
    W32(c.eax, c.ecx);  // 00451C44 mov [eax], ecx
    W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 00451C46 mov dword ptr [esp+0x44], 0xFFFFFFFF
    CallAt(c, 0x0044E120, 0x00451C53);  // 00451C4E call 0x0044E120
    c.edi = R32(c.eax);  // 00451C53 mov edi, [eax]
    c.esp = c.esp + 0x28u;  // 00451C55 add esp, 0x28
    Push(c, 0x7F65C0u);  // 00451C58 push 0x7F65C0
    c.ecx = c.esp + 0xCu;  // 00451C5D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00451C66);  // 00451C61 call 0x0011EB50
    Push(c, 0x0u);  // 00451C66 push 0x00
    Push(c, 0x0u);  // 00451C68 push 0x00
    Push(c, 0x0u);  // 00451C6A push 0x00
    c.eax = c.esp + 0x14u;  // 00451C6C lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00451C70 push 0xD786B4C
    Push(c, c.eax);  // 00451C75 push eax
    W32(c.esp + 0x30u, 0x1u);  // 00451C76 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x00451C84);  // 00451C7E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00451C84 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00451C87 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00451C8B mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00451C8D mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00451C9A);  // 00451C95 call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00451C9A xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00451C9D movss [esp+0x0C], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00451CA3 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, 0x18u);  // 00451CAB push 0x18
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00451CAD movss [esp+0x0C], xmm0
    CallAt(c, R32(0x922928u), 0x00451CB9);  // 00451CB3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00451CB9 add esp, 0x04
    if (c.eax != 0) {  // 00451CBE jz 0x00451CE3
        c.ecx = R32(c.esp + 0x8u);  // 00451CC0 mov ecx, [esp+0x08]
        c.edx = R32(c.esp + 0xCu);  // 00451CC4 mov edx, [esp+0x0C]
        W32(c.eax, 0x7F4A4Cu);  // 00451CC8 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x425ED0u);  // 00451CCE mov dword ptr [eax+0x04], 0x425ED0
        W32(c.eax + 0x8u, c.esi);  // 00451CD5 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00451CD8 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 00451CDB mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 00451CDE mov [eax+0x14], edx
        goto loc_00451CE5;  // 00451CE1 jmp 0x00451CE5
    }
    c.eax = 0u;  // 00451CE3 xor eax, eax
loc_00451CE5:
    Push(c, 0x0u);  // 00451CE5 push 0x00
    Push(c, c.eax);  // 00451CE7 push eax
    Push(c, c.esi);  // 00451CE8 push esi
    Push(c, 0x0u);  // 00451CE9 push 0x00
    Push(c, 0x0u);  // 00451CEB push 0x00
    Push(c, 0x0u);  // 00451CED push 0x00
    CallAt(c, R32(0x92216Cu), 0x00451CF5);  // 00451CEF call [0x0092216C]
    Push(c, 0x40000000u);  // 00451CF5 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00451CFF);  // 00451CFA call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00451CFF add esp, 0x1C
    Push(c, 0x7F65D8u);  // 00451D02 push 0x7F65D8
    c.ecx = c.esp + 0xCu;  // 00451D07 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00451D10);  // 00451D0B call 0x0011EB50
    Push(c, 0x0u);  // 00451D10 push 0x00
    Push(c, 0x0u);  // 00451D12 push 0x00
    Push(c, 0x0u);  // 00451D14 push 0x00
    c.eax = c.esp + 0x14u;  // 00451D16 lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 00451D1A push 0xD786B4C
    Push(c, c.eax);  // 00451D1F push eax
    W32(c.esp + 0x30u, 0x2u);  // 00451D20 mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221C4u), 0x00451D2E);  // 00451D28 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00451D2E add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00451D31 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00451D35 mov esi, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00451D37 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00451D44);  // 00451D3F call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00451D44 xorps xmm0, xmm0
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00451D47 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 00451D4D movss xmm0, dword ptr [0x007BD0C8]
    Push(c, 0x18u);  // 00451D55 push 0x18
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00451D57 movss [esp+0x10], xmm0
    CallAt(c, R32(0x922928u), 0x00451D63);  // 00451D5D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00451D63 add esp, 0x04
    if (c.eax != 0) {  // 00451D68 jz 0x00451D8D
        c.ecx = R32(c.esp + 0xCu);  // 00451D6A mov ecx, [esp+0x0C]
        c.edx = R32(c.esp + 0x8u);  // 00451D6E mov edx, [esp+0x08]
        W32(c.eax, 0x7F4A4Cu);  // 00451D72 mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x4u, 0x425ED0u);  // 00451D78 mov dword ptr [eax+0x04], 0x425ED0
        W32(c.eax + 0x8u, c.esi);  // 00451D7F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00451D82 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 00451D85 mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 00451D88 mov [eax+0x14], edx
        goto loc_00451D8F;  // 00451D8B jmp 0x00451D8F
    }
    c.eax = 0u;  // 00451D8D xor eax, eax
loc_00451D8F:
    Push(c, 0x0u);  // 00451D8F push 0x00
    Push(c, c.eax);  // 00451D91 push eax
    Push(c, c.esi);  // 00451D92 push esi
    Push(c, 0x0u);  // 00451D93 push 0x00
    Push(c, 0x0u);  // 00451D95 push 0x00
    Push(c, 0x0u);  // 00451D97 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00451D9F);  // 00451D99 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 00451D9F mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 00451DA3 add esp, 0x18
    c.edi = Pop(c);  // 00451DA6 pop edi
    W32(c.fs_base, c.ecx);  // 00451DA7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00451DAE pop esi
    c.esp = c.esp + 0x18u;  // 00451DAF add esp, 0x18
    return Ret(c);  // 00451DB2 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041BC10) { decomp::BroLvl_prologue_InitMusic_WaitFrames_41BC10(ctx); }
DECOMP_FUNC(00420E10) { decomp::BroLvl_prologue_WaitTillLoop_420E10(ctx); }
DECOMP_FUNC(0042AD50) { decomp::BroLvl_prologue_WaitLoop_42AD50(ctx); }
DECOMP_FUNC(0042EE20) { decomp::BroLvl_prologue_Event6AllenMedic_WaitTill_42EE20(ctx); }
DECOMP_FUNC(00432A80) { decomp::BroLvl_prologue_WaitFramesLoop_432A80(ctx); }
DECOMP_FUNC(00432EC0) { decomp::BroLvl_prologue_StukaDeath_WaitTill_432EC0(ctx); }
DECOMP_FUNC(004340F0) { decomp::BroLvl_prologue_Wait_4340F0(ctx); }
DECOMP_FUNC(00444050) { decomp::BroLvl_prologue_WaitExactLoop_444050(ctx); }
DECOMP_FUNC(00446AE9) { decomp::BroLvl_prologue_Event3Mortars_WaitLoop_446AE9(ctx); }
DECOMP_FUNC(00451BA0) { decomp::BroLvl_prologue_Event1Jeep1_Wait_451BA0(ctx); }
