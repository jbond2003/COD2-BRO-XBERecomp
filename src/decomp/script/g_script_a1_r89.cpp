// script / g_script, agent 1 round 89: the threads of the flak guns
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

// BroScr_FlakFindTargets (00136C80): (a flak gun, its settings) the target for a flak gun: the entities of its script_targetname gathered (Scr_GetArgStrings), and of those alive, nearer than its range and in front of its barrel (tag_flash) the closest one's place taken
void BroScr_FlakFindTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00136C80 push 0xFFFFFFFF
    Push(c, 0x36BCBEu);  // 00136C82 push 0x36BCBE
    c.eax = R32(c.fs_base);  // 00136C87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00136C8D push eax
    W32(c.fs_base, c.esp);  // 00136C8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xDCu;  // 00136C95 sub esp, 0xDC
    Push(c, c.ebx);  // 00136C9B push ebx
    Push(c, c.ebp);  // 00136C9C push ebp
    c.ebp = 0u;  // 00136C9D xor ebp, ebp
    Push(c, c.esi);  // 00136C9F push esi
    Push(c, c.edi);  // 00136CA0 push edi
    W32(c.esp + 0x10u, c.ebp);  // 00136CA1 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00136CA5 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00136CA9 mov [esp+0x18], ebp
    c.ebx = R32(c.esp + 0x100u);  // 00136CAD mov ebx, [esp+0x100]
    Push(c, c.ebp);  // 00136CB4 push ebp
    c.ecx = c.esp + 0x14u;  // 00136CB5 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00136CB9 push ecx
    c.eax = 0x2D36ED4Eu;  // 00136CBA mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 00136CBF push eax
    Push(c, c.ebx);  // 00136CC0 push ebx
    W32(c.esp + 0x104u, c.ebp);  // 00136CC1 mov [esp+0x104], ebp
    CallAt(c, 0x0011DB20, 0x00136CCD);  // 00136CC8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00136CCD add esp, 0x04
    if (c.eax == c.ebp) {  // 00136CD2 jnz 0x00136CD9
        c.eax = 0x922E94u;  // 00136CD4 mov eax, 0x922E94
    }
    Push(c, 0x46861906u);  // 00136CD9 push 0x46861906
    c.ecx = c.eax;  // 00136CDE mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00136CE5);  // 00136CE0 call 0x00458DA0
    Push(c, c.eax);  // 00136CE5 push eax
    CallAt(c, 0x0011F5D0, 0x00136CEB);  // 00136CE6 call 0x0011F5D0
    Push(c, c.ebx);  // 00136CEB push ebx
    CallAt(c, 0x0011DB20, 0x00136CF1);  // 00136CEC call 0x0011DB20
    c.esi = c.eax;  // 00136CF1 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00136CF3 add esp, 0x14
    if (c.esi == c.ebp) {  // 00136CF8 jnz 0x00136CFF
        c.esi = 0x922E94u;  // 00136CFA mov esi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 00136CFF push 0x93C3CF6C
    c.ecx = c.esi;  // 00136D04 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00136D0B);  // 00136D06 call 0x0011DB70
    c.edi = c.eax;  // 00136D0B mov edi, eax
    if (c.edi == c.ebp) {  // 00136D0F jnz 0x00136D25
        c.eax = R32(0x922EC0u);  // 00136D11 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00136D16 push eax
        Push(c, 0x93C3CF6Cu);  // 00136D17 push 0x93C3CF6C
        c.ecx = c.esi;  // 00136D1C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00136D23);  // 00136D1E call 0x0011EA10
        c.edi = c.eax;  // 00136D23 mov edi, eax
    }
    Push(c, c.ebx);  // 00136D25 push ebx
    CallAt(c, 0x0011DB20, 0x00136D2B);  // 00136D26 call 0x0011DB20
    c.esi = c.eax;  // 00136D2B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00136D2D add esp, 0x04
    if (c.esi == c.ebp) {  // 00136D32 jnz 0x00136D39
        c.esi = 0x922E94u;  // 00136D34 mov esi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 00136D39 push 0x93C3CF6C
    c.ecx = c.esi;  // 00136D3E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00136D45);  // 00136D40 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00136D47 jnz 0x00136D5B
        c.eax = R32(0x922EC0u);  // 00136D49 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00136D4E push eax
        Push(c, 0x93C3CF6Cu);  // 00136D4F push 0x93C3CF6C
        c.ecx = c.esi;  // 00136D54 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00136D5B);  // 00136D56 call 0x0011EA10
    }
    c.ecx = R32(c.edi);  // 00136D5B mov ecx, [edi]
    c.eax = R32(c.eax);  // 00136D5D mov eax, [eax]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.ecx));  // 00136D5F imul eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00136D62 cvtsi2ss xmm0, eax
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00136D66 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00136D6C movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x8389C0u);  // 00136D74 push 0x8389C0
    c.ecx = c.esp + 0x24u;  // 00136D79 lea ecx, [esp+0x24]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00136D7D movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00136D83 movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00136D89 movss [esp+0x5C], xmm0
    CallAt(c, 0x0011EB50, 0x00136D94);  // 00136D8F call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00136D94 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x20u;  // 00136D9C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00136DA0 push edx
    c.eax = c.esp + 0x34u;  // 00136DA1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00136DA5 push eax
    Push(c, c.ebx);  // 00136DA6 push ebx
    W8(c.esp + 0x100u, uint8_t(0x1u));  // 00136DA7 mov byte ptr [esp+0x100], 0x01
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00136DAF movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00136DB5 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00136DBB movss [esp+0x44], xmm0
    CallAt(c, R32(0x922620u), 0x00136DC7);  // 00136DC1 call [0x00922620]
    c.ecx = R32(c.esp + 0x3Cu);  // 00136DC7 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 00136DCB mov edx, [esp+0x40]
    LoadSS(c, 0, R32(0x922EB8u));  // 00136DCF movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x44u);  // 00136DD7 mov eax, [esp+0x44]
    W32(c.esp + 0x50u, c.ecx);  // 00136DDB mov [esp+0x50], ecx
    c.ecx = c.esp + 0x50u;  // 00136DDF lea ecx, [esp+0x50]
    W32(c.esp + 0x54u, c.edx);  // 00136DE3 mov [esp+0x54], edx
    Push(c, c.ecx);  // 00136DE7 push ecx
    c.edx = c.esp + 0x34u;  // 00136DE8 lea edx, [esp+0x34]
    Push(c, c.edx);  // 00136DEC push edx
    W32(c.esp + 0x60u, c.eax);  // 00136DED mov [esp+0x60], eax
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00136DF1 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00136DF7 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00136DFD movss [esp+0x40], xmm0
    CallAt(c, R32(0x922290u), 0x00136E09);  // 00136E03 call [0x00922290]
    c.ecx = R32(c.esp + 0x3Cu);  // 00136E09 mov ecx, [esp+0x3C]
    c.eax = R32(c.esp + 0x38u);  // 00136E0D mov eax, [esp+0x38]
    c.edx = R32(c.esp + 0x40u);  // 00136E11 mov edx, [esp+0x40]
    W32(c.esp + 0x80u, c.ecx);  // 00136E15 mov [esp+0x80], ecx
    c.esp = c.esp + 0x14u;  // 00136E1C add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00136E1F lea ecx, [esp+0x20]
    W32(c.esp + 0x68u, c.eax);  // 00136E23 mov [esp+0x68], eax
    W32(c.esp + 0x70u, c.edx);  // 00136E27 mov [esp+0x70], edx
    W8(c.esp + 0xF4u, uint8_t(0x0u));  // 00136E2B mov byte ptr [esp+0xF4], 0x00
    CallAt(c, 0x0011D640, 0x00136E38);  // 00136E33 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 00136E38 mov ecx, [esp+0x18]
    LoadSS(c, 0, R32(0x83EFC8u));  // 00136E3C movss xmm0, dword ptr [0x0083EFC8]
    c.eax = 0u;  // 00136E44 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00136E48 setnle al
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00136E4B movss [esp+0x40], xmm0
    W32(c.esp + 0x20u, c.ebp);  // 00136E51 mov [esp+0x20], ebp
    if (c.eax == c.ebp) goto loc_001371E9;  // 00136E57 jz 0x001371E9
    c.edi = 0u;  // 00136E5D xor edi, edi
    c.esi = 0x1u;  // 00136E5F mov esi, 0x01
    goto loc_00136E70;  // 00136E64 jmp 0x00136E70
loc_00136E66:
    c.ebx = R32(c.esp + 0x100u);  // 00136E66 mov ebx, [esp+0x100]
    // 00136E6D lea ecx, [ecx] (filler)
loc_00136E70:
    c.ebp = c.esi - 0x1u;  // 00136E70 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00136E75 jnb 0x00136E7F
        c.eax = R32(c.esp + 0x10u);  // 00136E77 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00136E7B add eax, edi
        goto loc_00136E94;  // 00136E7D jmp 0x00136E94
    }
    c.ecx = c.esi + 0x3u;  // 00136E7F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00136E82 push ecx
    Push(c, c.esi);  // 00136E83 push esi
    c.ecx = c.esp + 0x18u;  // 00136E84 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00136E8D);  // 00136E88 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00136E8D mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00136E91 lea eax, [edi+edx*1]
loc_00136E94:
    c.eax = R32(c.eax);  // 00136E94 mov eax, [eax]
    Push(c, c.eax);  // 00136E96 push eax
    CallAt(c, R32(0x922210u), 0x00136E9D);  // 00136E97 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00136E9D add esp, 0x04
    if (c.eax == 0) goto loc_001371CB;  // 00136EA2 jz 0x001371CB
    if (c.ebp < R32(c.esp + 0x18u)) {  // 00136EAC jnb 0x00136EB6
        c.eax = R32(c.esp + 0x10u);  // 00136EAE mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00136EB2 add eax, edi
        goto loc_00136ECB;  // 00136EB4 jmp 0x00136ECB
    }
    c.ecx = c.esi + 0x3u;  // 00136EB6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00136EB9 push ecx
    Push(c, c.esi);  // 00136EBA push esi
    c.ecx = c.esp + 0x18u;  // 00136EBB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00136EC4);  // 00136EBF call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00136EC4 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00136EC8 lea eax, [edi+edx*1]
loc_00136ECB:
    c.eax = R32(c.eax);  // 00136ECB mov eax, [eax]
    Push(c, c.eax);  // 00136ECD push eax
    c.ecx = c.esp + 0xA8u;  // 00136ECE lea ecx, [esp+0xA8]
    Push(c, c.ecx);  // 00136ED5 push ecx
    CallAt(c, R32(0x922B20u), 0x00136EDC);  // 00136ED6 call [0x00922B20]
    c.edx = R32(c.eax);  // 00136EDC mov edx, [eax]
    W32(c.esp + 0x88u, c.edx);  // 00136EDE mov [esp+0x88], edx
    c.ecx = R32(c.eax + 0x4u);  // 00136EE5 mov ecx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.ecx);  // 00136EE8 mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00136EEF mov edx, [eax+0x08]
    c.eax = c.esp + 0xC4u;  // 00136EF2 lea eax, [esp+0xC4]
    Push(c, c.ebx);  // 00136EF9 push ebx
    Push(c, c.eax);  // 00136EFA push eax
    W32(c.esp + 0x98u, c.edx);  // 00136EFB mov [esp+0x98], edx
    CallAt(c, R32(0x922B20u), 0x00136F08);  // 00136F02 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00136F08 mov ecx, [eax]
    W32(c.esp + 0x9Cu, c.ecx);  // 00136F0A mov [esp+0x9C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00136F11 mov edx, [eax+0x04]
    W32(c.esp + 0xA0u, c.edx);  // 00136F14 mov [esp+0xA0], edx
    c.eax = R32(c.eax + 0x8u);  // 00136F1B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x90u;  // 00136F1E lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 00136F25 push ecx
    c.edx = c.esp + 0xA0u;  // 00136F26 lea edx, [esp+0xA0]
    Push(c, c.edx);  // 00136F2D push edx
    W32(c.esp + 0xACu, c.eax);  // 00136F2E mov [esp+0xAC], eax
    CallAt(c, R32(0x92226Cu), 0x00136F3B);  // 00136F35 call [0x0092226C]
    c.eax = R32(c.esp + 0x7Cu);  // 00136F3B mov eax, [esp+0x7C]
    FstpF(c, c.esp + 0x78u);  // 00136F3F fstp [esp+0x78]
    c.ecx = R32(c.esp + 0x78u);  // 00136F43 mov ecx, [esp+0x78]
    W32(c.esp + 0x54u, c.eax);  // 00136F47 mov [esp+0x54], eax
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 00136F4B movss xmm0, dword ptr [esp+0x54]
    c.esp = c.esp + 0x18u;  // 00136F51 add esp, 0x18
    W32(c.esp + 0x1Cu, c.ecx);  // 00136F54 mov [esp+0x1C], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 00136F5D jbe 0x00136F66
        c.eax = 0x1u;  // 00136F5F mov eax, 0x01
        goto loc_00136F68;  // 00136F64 jmp 0x00136F68
    }
    c.eax = 0u;  // 00136F66 xor eax, eax
loc_00136F68:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00136F68 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00136F73 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001371CB;  // 00136F77 jnp 0x001371CB
    c.edx = c.esp + 0xD4u;  // 00136F7D lea edx, [esp+0xD4]
    Push(c, c.ebx);  // 00136F84 push ebx
    Push(c, c.edx);  // 00136F85 push edx
    CallAt(c, R32(0x922B20u), 0x00136F8C);  // 00136F86 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00136F8C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00136F8E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00136F91 mov eax, [eax+0x08]
    W32(c.esp + 0x54u, c.eax);  // 00136F94 mov [esp+0x54], eax
    c.eax = R32(c.esp + 0x20u);  // 00136F98 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00136F9C add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x44u, c.ecx);  // 00136FA1 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 00136FA5 mov [esp+0x48], edx
    if (ua < ub) {  // 00136FA9 jnb 0x00136FB4
        c.ecx = R32(c.esp + 0x10u);  // 00136FAB mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 00136FAF lea eax, [edi+ecx*1]
        goto loc_00136FC8;  // 00136FB2 jmp 0x00136FC8
    }
    c.edx = c.esi + 0x3u;  // 00136FB4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00136FB7 push edx
    Push(c, c.esi);  // 00136FB8 push esi
    c.ecx = c.esp + 0x18u;  // 00136FB9 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00136FC2);  // 00136FBD call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00136FC2 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00136FC6 add eax, edi
loc_00136FC8:
    c.ecx = R32(c.eax);  // 00136FC8 mov ecx, [eax]
    Push(c, c.ecx);  // 00136FCA push ecx
    c.edx = c.esp + 0xB4u;  // 00136FCB lea edx, [esp+0xB4]
    Push(c, c.edx);  // 00136FD2 push edx
    CallAt(c, R32(0x922B20u), 0x00136FD9);  // 00136FD3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00136FD9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 00136FDB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00136FDE mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 00136FE1 mov [esp+0x38], ecx
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 00136FE5 movss xmm2, dword ptr [esp+0x38]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x4Cu);  // 00136FEB subss xmm2, [esp+0x4C]
    W32(c.esp + 0x3Cu, c.edx);  // 00136FF1 mov [esp+0x3C], edx
    LoadSS(c, 1, R32(c.esp + 0x3Cu));  // 00136FF5 movss xmm1, dword ptr [esp+0x3C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x50u);  // 00136FFB subss xmm1, [esp+0x50]
    W32(c.esp + 0x40u, c.eax);  // 00137001 mov [esp+0x40], eax
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00137005 movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 0013700B subss xmm0, [esp+0x54]
    c.ecx = c.esp + 0x7Cu;  // 00137011 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00137015 push ecx
    c.edx = c.esp + 0x30u;  // 00137016 lea edx, [esp+0x30]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0013701A movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00137023 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0013702B push edx
    W32(c.esp + 0x84u, c.xmm[2].u[0]);  // 0013702C movss [esp+0x84], xmm2
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00137035 movss [esp+0x88], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0013703E movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00137044 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0013704A movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922280u), 0x00137056);  // 00137050 call [0x00922280]
    c.eax = R32(c.esp + 0x34u);  // 00137056 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 0013705A mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0013705E mov edx, [esp+0x3C]
    W32(c.esp + 0x60u, c.eax);  // 00137062 mov [esp+0x60], eax
    c.eax = c.esp + 0x60u;  // 00137066 lea eax, [esp+0x60]
    W32(c.esp + 0x64u, c.ecx);  // 0013706A mov [esp+0x64], ecx
    Push(c, c.eax);  // 0013706E push eax
    c.ecx = c.esp + 0x7Cu;  // 0013706F lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00137073 push ecx
    W32(c.esp + 0x70u, c.edx);  // 00137074 mov [esp+0x70], edx
    CallAt(c, R32(0x92227Cu), 0x0013707E);  // 00137078 call [0x0092227C]
    c.edx = R32(c.esp + 0x58u);  // 0013707E mov edx, [esp+0x58]
    FstpF(c, c.esp + 0x74u);  // 00137082 fstp [esp+0x74]
    c.ebx = R32(c.esp + 0x74u);  // 00137086 mov ebx, [esp+0x74]
    W32(c.esp + 0x34u, c.ebx);  // 0013708A mov [esp+0x34], ebx
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0013708E movss xmm0, dword ptr [esp+0x34]
    c.esp = c.esp + 0x18u;  // 00137094 add esp, 0x18
    W32(c.esp + 0x3Cu, c.edx);  // 00137097 mov [esp+0x3C], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x3Cu)) {  // 001370A0 jbe 0x001370A9
        c.eax = 0x1u;  // 001370A2 mov eax, 0x01
        goto loc_001370AB;  // 001370A7 jmp 0x001370AB
    }
    c.eax = 0u;  // 001370A9 xor eax, eax
loc_001370AB:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001370AB cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001370B6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001371CB;  // 001370BA jnp 0x001371CB
    Push(c, c.ecx);  // 001370C0 push ecx
    c.ecx = R32(c.esp + 0x104u);  // 001370C1 mov ecx, [esp+0x104]
    c.eax = c.esp;  // 001370C8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 001370CA mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 001370CE mov [eax], ecx
    CallAt(c, 0x0012E6A0, 0x001370D5);  // 001370D0 call 0x0012E6A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001370D5 mov cl, byte ptr [eax]
    c.eax = R32(c.esp + 0x1Cu);  // 001370D7 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 001370DB add esp, 0x04
    if ((c.ecx & 0xFF) != 0) {  // 001370E0 jz 0x0013710C
        if (c.ebp < c.eax) {  // 001370E4 jnb 0x001370F2
            c.edx = R32(c.esp + 0x10u);  // 001370E6 mov edx, [esp+0x10]
            c.eax = c.edi + c.edx * 1;  // 001370EA lea eax, [edi+edx*1]
            goto loc_001371C1;  // 001370ED jmp 0x001371C1
        }
        c.eax = c.esi + 0x3u;  // 001370F2 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001370F5 push eax
        Push(c, c.esi);  // 001370F6 push esi
        c.ecx = c.esp + 0x18u;  // 001370F7 lea ecx, [esp+0x18]
        CallAt(c, 0x00015A90, 0x00137100);  // 001370FB call 0x00015A90
        c.ecx = R32(c.esp + 0x10u);  // 00137100 mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 00137104 lea eax, [edi+ecx*1]
        goto loc_001371C1;  // 00137107 jmp 0x001371C1
    }
    if (c.ebp < c.eax) {  // 0013710E jnb 0x00137119
        c.eax = R32(c.esp + 0x10u);  // 00137110 mov eax, [esp+0x10]
        c.ebp = c.edi + c.eax * 1;  // 00137114 lea ebp, [edi+eax*1]
        goto loc_0013712E;  // 00137117 jmp 0x0013712E
    }
    c.ecx = c.esi + 0x3u;  // 00137119 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0013711C push ecx
    Push(c, c.esi);  // 0013711D push esi
    c.ecx = c.esp + 0x18u;  // 0013711E lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00137127);  // 00137122 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00137127 mov edx, [esp+0x10]
    c.ebp = c.edi + c.edx * 1;  // 0013712B lea ebp, [edi+edx*1]
loc_0013712E:
    c.eax = R32(c.esp + 0x100u);  // 0013712E mov eax, [esp+0x100]
    Push(c, c.eax);  // 00137135 push eax
    c.ecx = c.esp + 0xCCu;  // 00137136 lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 0013713D push ecx
    CallAt(c, R32(0x922B20u), 0x00137144);  // 0013713E call [0x00922B20]
    c.edx = R32(c.eax);  // 00137144 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00137146 mov ecx, [eax+0x04]
    W32(c.esp + 0xA0u, c.edx);  // 00137149 mov [esp+0xA0], edx
    c.edx = R32(c.eax + 0x8u);  // 00137150 mov edx, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 00137153 add esp, 0x08
    c.eax = c.esp + 0xE0u;  // 00137156 lea eax, [esp+0xE0]
    W32(c.esp + 0x9Cu, c.ecx);  // 0013715D mov [esp+0x9C], ecx
    Push(c, c.eax);  // 00137164 push eax
    c.ecx = c.ebp;  // 00137165 mov ecx, ebp
    W32(c.esp + 0xA4u, c.edx);  // 00137167 mov [esp+0xA4], edx
    CallAt(c, 0x00119DA0, 0x00137173);  // 0013716E call 0x00119DA0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00137173 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xA0u);  // 00137178 subss xmm0, [esp+0xA0]
    c.ecx = R32(0x8CD170u);  // 00137181 mov ecx, [0x008CD170]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 00137187 cvttss2si eax, xmm0
    W32(c.esp + 0x1Cu, c.ecx);  // 0013718B mov [esp+0x1C], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013718F cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] > F(c.esp + 0x1Cu)) {  // 00137198 jbe 0x001371A1
        c.eax = 0x1u;  // 0013719A mov eax, 0x01
        goto loc_001371A3;  // 0013719F jmp 0x001371A3
    }
    c.eax = 0u;  // 001371A1 xor eax, eax
loc_001371A3:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001371A3 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001371AE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001371CB;  // 001371B2 jnp 0x001371CB
    c.eax = c.esi - 0x1u;  // 001371B4 lea eax, [esi-0x01]
    Push(c, c.eax);  // 001371B7 push eax
    c.ecx = c.esp + 0x14u;  // 001371B8 lea ecx, [esp+0x14]
    CallAt(c, 0x0045CB70, 0x001371C1);  // 001371BC call 0x0045CB70
loc_001371C1:
    c.edx = R32(c.eax);  // 001371C1 mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 001371C3 mov [esp+0x20], edx
    W32(c.esp + 0x40u, c.ebx);  // 001371C7 mov [esp+0x40], ebx
loc_001371CB:
    c.ecx = R32(c.esp + 0x18u);  // 001371CB mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 001371CF inc esi
    c.edx = 0u;  // 001371D0 xor edx, edx
    c.eax = c.esi - 0x1u;  // 001371D2 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 001371D5 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 001371DA setl dl
    c.eax = c.edx;  // 001371DD mov eax, edx
    if (c.eax != 0) goto loc_00136E66;  // 001371E1 jnz 0x00136E66
    c.ebp = 0u;  // 001371E7 xor ebp, ebp
loc_001371E9:
    c.eax = R32(c.esp + 0x20u);  // 001371E9 mov eax, [esp+0x20]
    c.esi = R32(c.esp + 0xFCu);  // 001371ED mov esi, [esp+0xFC]
    W32(c.esi, c.eax);  // 001371F4 mov [esi], eax
    c.eax = R32(c.esp + 0x10u);  // 001371F6 mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xF4u, 0xFFFFFFFFu);  // 001371FC mov dword ptr [esp+0xF4], 0xFFFFFFFF
    if (ua != ub) {  // 00137207 jz 0x00137212
        Push(c, c.eax);  // 00137209 push eax
        CallAt(c, 0x002F5E10, 0x0013720F);  // 0013720A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013720F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xECu);  // 00137212 mov ecx, [esp+0xEC]
    c.edi = Pop(c);  // 00137219 pop edi
    c.eax = c.esi;  // 0013721A mov eax, esi
    c.esi = Pop(c);  // 0013721C pop esi
    c.ebp = Pop(c);  // 0013721D pop ebp
    W32(c.fs_base, c.ecx);  // 0013721E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00137225 pop ebx
    c.esp = c.esp + 0xE8u;  // 00137226 add esp, 0xE8
    return Ret(c);  // 0013722C ret
}

// BroScr_FlakDeathTrigger (0013C810): (a flak gun, its number) a flak gun's death trigger: what hits it waited for until it is a trigger_damage not named deathtrig or the player_tank, the gun's death started, then, with its script_offtime and script_offradius, a wait while the player is near, and "flak died with flaknum" with its number notified
void BroScr_FlakDeathTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0013C810 push 0xFFFFFFFF
    Push(c, 0x36C296u);  // 0013C812 push 0x36C296
    c.eax = R32(c.fs_base);  // 0013C817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013C81D push eax
    W32(c.fs_base, c.esp);  // 0013C81E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x54u;  // 0013C825 sub esp, 0x54
    Push(c, c.ebx);  // 0013C828 push ebx
    Push(c, c.ebp);  // 0013C829 push ebp
    Push(c, c.esi);  // 0013C82A push esi
    Push(c, c.edi);  // 0013C82B push edi
    Push(c, 0x831F60u);  // 0013C82C push 0x831F60
    Push(c, c.ecx);  // 0013C831 push ecx
    c.ebx = 0u;  // 0013C832 xor ebx, ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0013C834 mov [esp+0x1C], ebx
    c.ecx = R32(c.esp + 0x80u);  // 0013C838 mov ecx, [esp+0x80]
    c.eax = c.esp;  // 0013C83F mov eax, esp
    c.edi = 0u;  // 0013C841 xor edi, edi
    W32(c.esp + 0x38u, c.esp);  // 0013C843 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0013C847 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0013C84E);  // 0013C849 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0013C84E add esp, 0x08
    W32(c.esp + 0x18u, c.edi);  // 0013C851 mov [esp+0x18], edi
loc_0013C855:
    c.edx = c.esp + 0x18u;  // 0013C855 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0013C859 push edx
    c.eax = 0xE2A210CFu;  // 0013C85A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0013C85F push eax
    Push(c, c.ecx);  // 0013C860 push ecx
    c.ecx = R32(c.esp + 0x84u);  // 0013C861 mov ecx, [esp+0x84]
    c.eax = c.esp;  // 0013C868 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0013C86A mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0013C86E mov [eax], ecx
    CallAt(c, 0x004B1590, 0x0013C875);  // 0013C870 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 0013C875 add esp, 0x0C
    c.edx = c.esp + 0x28u;  // 0013C878 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0013C87C push edx
    c.ecx = c.esp + 0x7Cu;  // 0013C87D lea ecx, [esp+0x7C]
    CallAt(c, 0x00119D00, 0x0013C886);  // 0013C881 call 0x00119D00
    c.esi = 0x1u;  // 0013C886 mov esi, 0x01
    Push(c, 0x83AA3Cu);  // 0013C88B push 0x83AA3C
    c.ebx = c.ebx | c.esi;  // 0013C890 or ebx, esi
    Push(c, c.eax);  // 0013C892 push eax
    W32(c.esp + 0x74u, c.edi);  // 0013C893 mov [esp+0x74], edi
    W32(c.esp + 0x1Cu, c.ebx);  // 0013C897 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0013C8A0);  // 0013C89B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013C8A0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013C8FA;  // 0013C8A5 jz 0x0013C8FA
    c.eax = c.esp + 0x24u;  // 0013C8A7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0013C8AB push eax
    c.ecx = c.esp + 0x7Cu;  // 0013C8AC lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0013C8B5);  // 0013C8B0 call 0x0011A0D0
    c.ecx = R32(c.eax);  // 0013C8B5 mov ecx, [eax]
    c.ebx = c.ebx | 0x2u;  // 0013C8B7 or ebx, 0x02
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x6Cu, c.esi);  // 0013C8BC mov [esp+0x6C], esi
    W32(c.esp + 0x14u, c.ebx);  // 0013C8C0 mov [esp+0x14], ebx
    if (ua == ub) goto loc_0013C8FA;  // 0013C8C4 jz 0x0013C8FA
    c.ecx = c.esp + 0x20u;  // 0013C8C6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0013C8CA push ecx
    c.ecx = c.esp + 0x7Cu;  // 0013C8CB lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0013C8D4);  // 0013C8CF call 0x0011A0D0
    Push(c, 0x824854u);  // 0013C8D4 push 0x824854
    c.ebx = c.ebx | 0x4u;  // 0013C8D9 or ebx, 0x04
    Push(c, c.eax);  // 0013C8DC push eax
    W32(c.esp + 0x74u, 0x2u);  // 0013C8DD mov dword ptr [esp+0x74], 0x02
    W32(c.esp + 0x1Cu, c.ebx);  // 0013C8E5 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0013C8EE);  // 0013C8E9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013C8EE add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0013C8F3 mov byte ptr [esp+0x13], 0x01
    if (ua != 0) goto loc_0013C8FF;  // 0013C8F8 jnz 0x0013C8FF
loc_0013C8FA:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0013C8FA mov byte ptr [esp+0x13], 0x00
loc_0013C8FF:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x6Cu, c.esi);  // 0013C902 mov [esp+0x6C], esi
    if ((ua & ub) != 0) {  // 0013C906 jz 0x0013C918
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 0013C908 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x20u;  // 0013C90B lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 0013C90F mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0013C918);  // 0013C913 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x6Cu, c.edi);  // 0013C91B mov [esp+0x6C], edi
    if ((ua & ub) != 0) {  // 0013C91F jz 0x0013C931
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0013C921 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 0013C924 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ebx);  // 0013C928 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0013C931);  // 0013C92C call 0x0011D640
    }
    c.esi = c.esi | 0xFFFFFFFFu;  // 0013C931 or esi, 0xFFFFFFFF
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x6Cu, c.esi);  // 0013C937 mov [esp+0x6C], esi
    if ((ua & ub) != 0) {  // 0013C93B jz 0x0013C949
        c.ecx = c.esp + 0x28u;  // 0013C93D lea ecx, [esp+0x28]
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0013C941 and ebx, 0xFFFFFFFE
        CallAt(c, 0x0011D640, 0x0013C949);  // 0013C944 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0013C949 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.ebp = R32(c.esp + 0x74u);  // 0013C94F mov ebp, [esp+0x74]
    if (ua == 0) goto loc_0013CA37;  // 0013C953 jz 0x0013CA37
    c.edx = R32(c.esp + 0x18u);  // 0013C959 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0013C95D push edx
    CallAt(c, R32(0x922214u), 0x0013C964);  // 0013C95E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013C964 add esp, 0x04
    if (c.eax == 0) goto loc_0013C9C2;  // 0013C969 jz 0x0013C9C2
    c.eax = c.esp + 0x30u;  // 0013C96B lea eax, [esp+0x30]
    Push(c, c.eax);  // 0013C96F push eax
    c.ecx = c.esp + 0x1Cu;  // 0013C970 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119EF0, 0x0013C979);  // 0013C974 call 0x00119EF0
    c.ecx = R32(c.eax);  // 0013C979 mov ecx, [eax]
    c.ebx = c.ebx | 0x8u;  // 0013C97B or ebx, 0x08
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x6Cu, 0x3u);  // 0013C980 mov dword ptr [esp+0x6C], 0x03
    W32(c.esp + 0x14u, c.ebx);  // 0013C988 mov [esp+0x14], ebx
    if (ua == ub) goto loc_0013C9C2;  // 0013C98C jz 0x0013C9C2
    c.ecx = c.esp + 0x2Cu;  // 0013C98E lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0013C992 push ecx
    c.ecx = c.esp + 0x1Cu;  // 0013C993 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119EF0, 0x0013C99C);  // 0013C997 call 0x00119EF0
    Push(c, 0x82DD9Cu);  // 0013C99C push 0x82DD9C
    c.ebx = c.ebx | 0x10u;  // 0013C9A1 or ebx, 0x10
    Push(c, c.eax);  // 0013C9A4 push eax
    W32(c.esp + 0x74u, 0x4u);  // 0013C9A5 mov dword ptr [esp+0x74], 0x04
    W32(c.esp + 0x1Cu, c.ebx);  // 0013C9AD mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0013C9B6);  // 0013C9B1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013C9B6 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0013C9BB mov byte ptr [esp+0x13], 0x01
    if (ua != 0) goto loc_0013C9C7;  // 0013C9C0 jnz 0x0013C9C7
loc_0013C9C2:
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0013C9C2 mov byte ptr [esp+0x13], 0x00
loc_0013C9C7:
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x6Cu, 0x3u);  // 0013C9CA mov dword ptr [esp+0x6C], 0x03
    if ((ua & ub) != 0) {  // 0013C9D2 jz 0x0013C9E4
        c.ebx = c.ebx & 0xFFFFFFEFu;  // 0013C9D4 and ebx, 0xFFFFFFEF
        c.ecx = c.esp + 0x2Cu;  // 0013C9D7 lea ecx, [esp+0x2C]
        W32(c.esp + 0x14u, c.ebx);  // 0013C9DB mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0013C9E4);  // 0013C9DF call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x6Cu, c.esi);  // 0013C9E7 mov [esp+0x6C], esi
    if ((ua & ub) != 0) {  // 0013C9EB jz 0x0013C9F9
        c.ecx = c.esp + 0x30u;  // 0013C9ED lea ecx, [esp+0x30]
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 0013C9F1 and ebx, 0xFFFFFFF7
        CallAt(c, 0x0011D640, 0x0013C9F9);  // 0013C9F4 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0013C9F9 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0013C855;  // 0013C9FF jz 0x0013C855
    Push(c, 0xCu);  // 0013CA05 push 0x0C
    CallAt(c, R32(0x922928u), 0x0013CA0D);  // 0013CA07 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0013CA0D add esp, 0x04
    if (c.eax != c.edi) {  // 0013CA12 jz 0x0013CA26
        W32(c.eax, 0x7F5BA0u);  // 0013CA14 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x122440u);  // 0013CA1A mov dword ptr [eax+0x04], 0x122440
        W32(c.eax + 0x8u, c.ebp);  // 0013CA21 mov [eax+0x08], ebp
        goto loc_0013CA28;  // 0013CA24 jmp 0x0013CA28
    }
    c.eax = 0u;  // 0013CA26 xor eax, eax
loc_0013CA28:
    Push(c, c.edi);  // 0013CA28 push edi
    Push(c, c.eax);  // 0013CA29 push eax
    Push(c, c.ebp);  // 0013CA2A push ebp
    Push(c, c.edi);  // 0013CA2B push edi
    Push(c, c.edi);  // 0013CA2C push edi
    Push(c, c.edi);  // 0013CA2D push edi
    CallAt(c, R32(0x92216Cu), 0x0013CA34);  // 0013CA2E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0013CA34 add esp, 0x18
loc_0013CA37:
    c.edx = R32(c.esp + 0x78u);  // 0013CA37 mov edx, [esp+0x78]
    Push(c, c.edx);  // 0013CA3B push edx
    CallAt(c, R32(0x922540u), 0x0013CA42);  // 0013CA3C call [0x00922540]
    c.eax = c.esp;  // 0013CA42 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 0013CA44 mov [esp+0x7C], esp
    W32(c.eax, c.ebp);  // 0013CA48 mov [eax], ebp
    c.eax = c.esp + 0x7Cu;  // 0013CA4A lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0013CA4E push eax
    CallAt(c, 0x00196900, 0x0013CA54);  // 0013CA4F call 0x00196900
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013CA54 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013CA56 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0013CA5B jz 0x0013CA72
        Push(c, c.ecx);  // 0013CA5D push ecx
        c.eax = c.esp;  // 0013CA5E mov eax, esp
        W32(c.esp + 0x7Cu, c.esp);  // 0013CA60 mov [esp+0x7C], esp
        W32(c.eax, c.ebp);  // 0013CA64 mov [eax], ebp
        CallAt(c, 0x001968C0, 0x0013CA6B);  // 0013CA66 call 0x001968C0
        c.esi = R32(c.eax);  // 0013CA6B mov esi, [eax]
        c.esp = c.esp + 0x4u;  // 0013CA6D add esp, 0x04
        goto loc_0013CA77;  // 0013CA70 jmp 0x0013CA77
    }
    c.esi = 0x4E20u;  // 0013CA72 mov esi, 0x4E20
loc_0013CA77:
    Push(c, c.ecx);  // 0013CA77 push ecx
    W32(c.esp + 0x7Cu, c.esp);  // 0013CA78 mov [esp+0x7C], esp
    c.eax = c.esp;  // 0013CA7C mov eax, esp
    c.ecx = c.esp + 0x7Cu;  // 0013CA7E lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0013CA82 push ecx
    W32(c.eax, c.ebp);  // 0013CA83 mov [eax], ebp
    CallAt(c, 0x00193430, 0x0013CA8A);  // 0013CA85 call 0x00193430
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013CA8A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013CA8C add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0013CA91 jz 0x0013CAA8
        Push(c, c.ecx);  // 0013CA93 push ecx
        c.eax = c.esp;  // 0013CA94 mov eax, esp
        W32(c.esp + 0x7Cu, c.esp);  // 0013CA96 mov [esp+0x7C], esp
        W32(c.eax, c.ebp);  // 0013CA9A mov [eax], ebp
        CallAt(c, 0x001933F0, 0x0013CAA1);  // 0013CA9C call 0x001933F0
        c.edi = R32(c.eax);  // 0013CAA1 mov edi, [eax]
        c.esp = c.esp + 0x4u;  // 0013CAA3 add esp, 0x04
        goto loc_0013CAAD;  // 0013CAA6 jmp 0x0013CAAD
    }
    c.edi = 0x15Eu;  // 0013CAA8 mov edi, 0x15E
loc_0013CAAD:
    CallAt(c, R32(0x9223C4u), 0x0013CAB3);  // 0013CAAD call [0x009223C4]
    c.esi = c.esi + c.eax;  // 0013CAB3 add esi, eax
    CallAt(c, R32(0x9223C4u), 0x0013CABB);  // 0013CAB5 call [0x009223C4]
    c.edx = 0u;  // 0013CABB xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 0013CABF setnle dl
    c.eax = c.edx;  // 0013CAC2 mov eax, edx
    if (c.eax == 0) goto loc_0013CB9A;  // 0013CAC6 jz 0x0013CB9A
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 0013CACC cvtsi2ss xmm0, edi
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0013CAD0 movss [esp+0x78], xmm0
loc_0013CAD6:
    c.eax = c.esp + 0x58u;  // 0013CAD6 lea eax, [esp+0x58]
    Push(c, c.ebp);  // 0013CADA push ebp
    Push(c, c.eax);  // 0013CADB push eax
    CallAt(c, R32(0x922B20u), 0x0013CAE2);  // 0013CADC call [0x00922B20]
    c.ecx = R32(c.eax);  // 0013CAE2 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 0013CAE4 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x48u, c.ecx);  // 0013CAEC mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 0013CAF0 mov edx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0013CAF3 mov [esp+0x4C], edx
    c.edx = R32(0x922EECu);  // 0013CAF7 mov edx, [0x00922EEC]
    c.eax = R32(c.eax + 0x8u);  // 0013CAFD mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0013CB00 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0013CB04 push ecx
    Push(c, c.edx);  // 0013CB05 push edx
    W32(c.esp + 0x58u, c.eax);  // 0013CB06 mov [esp+0x58], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0013CB0A movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0013CB10 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0013CB16 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922524u), 0x0013CB22);  // 0013CB1C call [0x00922524]
    c.eax = R32(c.esp + 0x44u);  // 0013CB22 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 0013CB26 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 0013CB2A mov edx, [esp+0x4C]
    W32(c.esp + 0x5Cu, c.eax);  // 0013CB2E mov [esp+0x5C], eax
    c.eax = c.esp + 0x50u;  // 0013CB32 lea eax, [esp+0x50]
    W32(c.esp + 0x60u, c.ecx);  // 0013CB36 mov [esp+0x60], ecx
    Push(c, c.eax);  // 0013CB3A push eax
    c.ecx = c.esp + 0x60u;  // 0013CB3B lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0013CB3F push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 0013CB40 mov [esp+0x6C], edx
    CallAt(c, R32(0x922268u), 0x0013CB4A);  // 0013CB44 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x90u)));  // 0013CB4A fld [esp+0x90]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0013CB51 fxch st1
    c.esp = c.esp + 0x18u;  // 0013CB53 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0013CB56 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0013CB58 fstp st0
    if (da > db) {  // 0013CB5A jbe 0x0013CB63
        c.eax = 0x1u;  // 0013CB5C mov eax, 0x01
        goto loc_0013CB65;  // 0013CB61 jmp 0x0013CB65
    }
    c.eax = 0u;  // 0013CB63 xor eax, eax
loc_0013CB65:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013CB65 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0013CB70 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0013CB9A;  // 0013CB74 jnp 0x0013CB9A
    Push(c, 0x3F800000u);  // 0013CB76 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0013CB80);  // 0013CB7B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0013CB80 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x0013CB89);  // 0013CB83 call [0x009223C4]
    c.edx = 0u;  // 0013CB89 xor edx, edx
    SetLow8(c.edx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 0013CB8D setnle dl
    c.eax = c.edx;  // 0013CB90 mov eax, edx
    if (c.eax != 0) goto loc_0013CAD6;  // 0013CB94 jnz 0x0013CAD6
loc_0013CB9A:
    c.edi = R32(0x922EE0u);  // 0013CB9A mov edi, [0x00922EE0]
    c.esi = R32(c.esp + 0x7Cu);  // 0013CBA0 mov esi, [esp+0x7C]
    c.eax = R32(c.edi + 0x68Cu);  // 0013CBA4 mov eax, [edi+0x68C]
    c.edi = c.edi + 0x684u;  // 0013CBAA add edi, 0x684
    if (c.esi >= c.eax) {  // 0013CBB2 jb 0x0013CBC3
        c.eax = c.esi + 0x4u;  // 0013CBB4 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0013CBB7 push eax
        c.ecx = c.esi + 0x1u;  // 0013CBB8 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0013CBBB push ecx
        c.ecx = c.edi;  // 0013CBBC mov ecx, edi
        CallAt(c, 0x0017BAA0, 0x0013CBC3);  // 0013CBBE call 0x0017BAA0
    }
    c.eax = R32(c.edi);  // 0013CBC3 mov eax, [edi]
    c.eax = c.eax + c.esi;  // 0013CBC5 add eax, esi
    Push(c, 0x824344u);  // 0013CBC7 push 0x824344
    c.ecx = c.esp + 0x20u;  // 0013CBCC lea ecx, [esp+0x20]
    W8(c.eax, uint8_t(0x0u));  // 0013CBD0 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0013CBD8);  // 0013CBD3 call 0x0011EB50
    Push(c, c.esi);  // 0013CBD8 push esi
    c.ecx = c.esp + 0x20u;  // 0013CBD9 lea ecx, [esp+0x20]
    W32(c.esp + 0x70u, 0x5u);  // 0013CBDD mov dword ptr [esp+0x70], 0x05
    CallAt(c, 0x0011EC30, 0x0013CBEA);  // 0013CBE5 call 0x0011EC30
    c.eax = R32(0x922EE0u);  // 0013CBEA mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0013CBF1 jz 0x0013CBF8
        c.esi = c.eax + 0x4u;  // 0013CBF3 lea esi, [eax+0x04]
        goto loc_0013CBFA;  // 0013CBF6 jmp 0x0013CBFA
    }
    c.esi = 0u;  // 0013CBF8 xor esi, esi
loc_0013CBFA:
    c.edx = c.esp + 0x1Cu;  // 0013CBFA lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0013CBFE push edx
    c.eax = c.esp + 0x78u;  // 0013CBFF lea eax, [esp+0x78]
    Push(c, c.eax);  // 0013CC03 push eax
    CallAt(c, 0x0011D8B0, 0x0013CC09);  // 0013CC04 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0013CC09 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0013CC0B mov ecx, [esi]
    Push(c, c.eax);  // 0013CC0D push eax
    Push(c, c.ecx);  // 0013CC0E push ecx
    CallAt(c, R32(0x9221A4u), 0x0013CC15);  // 0013CC0F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0013CC15 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0013CC18 lea ecx, [esp+0x1C]
    W32(c.esp + 0x6Cu, 0xFFFFFFFFu);  // 0013CC1C mov dword ptr [esp+0x6C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013CC29);  // 0013CC24 call 0x0011D640
    c.ecx = R32(c.esp + 0x64u);  // 0013CC29 mov ecx, [esp+0x64]
    c.edi = Pop(c);  // 0013CC2D pop edi
    c.esi = Pop(c);  // 0013CC2E pop esi
    c.ebp = Pop(c);  // 0013CC2F pop ebp
    W32(c.fs_base, c.ecx);  // 0013CC30 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013CC37 pop ebx
    c.esp = c.esp + 0x60u;  // 0013CC38 add esp, 0x60
    return Ret(c);  // 0013CC3B ret
}

// BroScr_FlakCrewAnim (00143CB0): (a crew member, the gun, the animation's name, a tag) one crew member's animation at a flak gun: played on the gun's tag (an error text for a name that has none), its notes waited for (clip on, clip off: the shell xmodel/panzerflak_ammo put in the left hand and taken away) until end, then flak_anim_done notified
void BroScr_FlakCrewAnim(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00143CB0 push 0xFFFFFFFF
    Push(c, 0x36C760u);  // 00143CB2 push 0x36C760
    c.eax = R32(c.fs_base);  // 00143CB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00143CBD push eax
    W32(c.fs_base, c.esp);  // 00143CBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 00143CC5 sub esp, 0x50
    Push(c, c.ebx);  // 00143CC8 push ebx
    Push(c, c.ebp);  // 00143CC9 push ebp
    Push(c, c.esi);  // 00143CCA push esi
    Push(c, c.edi);  // 00143CCB push edi
    c.ebp = 0u;  // 00143CCC xor ebp, ebp
    Push(c, c.ebp);  // 00143CCE push ebp
    c.ecx = c.esp + 0x14u;  // 00143CCF lea ecx, [esp+0x14]
    W32(c.esp + 0x6Cu, 0x0u);  // 00143CD3 mov dword ptr [esp+0x6C], 0x00
    CallAt(c, 0x0011D5D0, 0x00143CE0);  // 00143CDB call 0x0011D5D0
    c.eax = c.esp + 0x7Cu;  // 00143CE0 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00143CE4 push eax
    c.ecx = c.esp + 0x2Cu;  // 00143CE5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00143CE9 push ecx
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 00143CEA mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D8B0, 0x00143CF4);  // 00143CEF call 0x0011D8B0
    c.eax = R32(c.eax);  // 00143CF4 mov eax, [eax]
    c.esi = R32(c.esp + 0x78u);  // 00143CF6 mov esi, [esp+0x78]
    c.esp = c.esp + 0x8u;  // 00143CFA add esp, 0x08
    if (c.eax <= 0x3BDA2Eu) {  // 00143D02 jnbe 0x00143D77
        if (c.eax != 0x3BDA2Eu) {  // 00143D04 jz 0x00143D54
            if (c.eax != 0x32AA25u) {  // 00143D0B jz 0x00143D31
                if (c.eax != 0x351DE5u) goto loc_00143DCC;  // 00143D12 jnz 0x00143DCC
                Push(c, c.ecx);  // 00143D18 push ecx
                c.eax = c.esp;  // 00143D19 mov eax, esp
                W32(c.esp + 0x74u, c.esp);  // 00143D1B mov [esp+0x74], esp
                W32(c.eax, c.esi);  // 00143D1F mov [eax], esi
                CallAt(c, 0x00140090, 0x00143D26);  // 00143D21 call 0x00140090
                c.ebp = R32(c.eax + 0x14u);  // 00143D26 mov ebp, [eax+0x14]
                c.esp = c.esp + 0x4u;  // 00143D29 add esp, 0x04
                goto loc_00143DC8;  // 00143D2C jmp 0x00143DC8
            }
            Push(c, c.esi);  // 00143D31 push esi
            CallAt(c, 0x0011DB20, 0x00143D37);  // 00143D32 call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 00143D37 add esp, 0x04
            if (c.eax == 0) {  // 00143D3C jnz 0x00143D43
                c.eax = 0x922E94u;  // 00143D3E mov eax, 0x922E94
            }
            Push(c, 0xC4813666u);  // 00143D43 push 0xC4813666
            c.ecx = c.eax;  // 00143D48 mov ecx, eax
            CallAt(c, 0x0017C080, 0x00143D4F);  // 00143D4A call 0x0017C080
            c.ebp = R32(c.eax + 0x8u);  // 00143D4F mov ebp, [eax+0x08]
            goto loc_00143DC8;  // 00143D52 jmp 0x00143DC8
        }
        Push(c, c.esi);  // 00143D54 push esi
        CallAt(c, 0x0011DB20, 0x00143D5A);  // 00143D55 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00143D5A add esp, 0x04
        if (c.eax == 0) {  // 00143D5F jnz 0x00143D66
            c.eax = 0x922E94u;  // 00143D61 mov eax, 0x922E94
        }
        Push(c, 0xC4813666u);  // 00143D66 push 0xC4813666
        c.ecx = c.eax;  // 00143D6B mov ecx, eax
        CallAt(c, 0x0017C080, 0x00143D72);  // 00143D6D call 0x0017C080
        c.ebp = R32(c.eax + 0x4u);  // 00143D72 mov ebp, [eax+0x04]
        goto loc_00143DC8;  // 00143D75 jmp 0x00143DC8
    }
    if (c.eax != 0xE2651DF9u) {  // 00143D7C jz 0x00143DA8
        if (c.eax != 0xEF455C08u) goto loc_00143DCC;  // 00143D83 jnz 0x00143DCC
        Push(c, c.esi);  // 00143D85 push esi
        CallAt(c, 0x0011DB20, 0x00143D8B);  // 00143D86 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00143D8B add esp, 0x04
        if (c.eax == 0) {  // 00143D90 jnz 0x00143D97
            c.eax = 0x922E94u;  // 00143D92 mov eax, 0x922E94
        }
        Push(c, 0xC4813666u);  // 00143D97 push 0xC4813666
        c.ecx = c.eax;  // 00143D9C mov ecx, eax
        CallAt(c, 0x0017C080, 0x00143DA3);  // 00143D9E call 0x0017C080
        c.ebp = R32(c.eax + 0x18u);  // 00143DA3 mov ebp, [eax+0x18]
        goto loc_00143DC8;  // 00143DA6 jmp 0x00143DC8
    }
    Push(c, c.esi);  // 00143DA8 push esi
    CallAt(c, 0x0011DB20, 0x00143DAE);  // 00143DA9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00143DAE add esp, 0x04
    if (c.eax == 0) {  // 00143DB3 jnz 0x00143DBA
        c.eax = 0x922E94u;  // 00143DB5 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00143DBA push 0xC4813666
    c.ecx = c.eax;  // 00143DBF mov ecx, eax
    CallAt(c, 0x0017C080, 0x00143DC6);  // 00143DC1 call 0x0017C080
    c.ebp = R32(c.eax);  // 00143DC6 mov ebp, [eax]
loc_00143DC8:
    if (c.ebp != 0) goto loc_00143DF8;  // 00143DCA jnz 0x00143DF8
loc_00143DCC:
    Push(c, c.ecx);  // 00143DCC push ecx
    c.ecx = c.esp;  // 00143DCD mov ecx, esp
    W32(c.esp + 0x74u, c.esp);  // 00143DCF mov [esp+0x74], esp
    Push(c, 0x824A68u);  // 00143DD3 push 0x824A68
    CallAt(c, 0x0011EB50, 0x00143DDD);  // 00143DD8 call 0x0011EB50
    Push(c, c.ecx);  // 00143DDD push ecx
    c.eax = c.esp;  // 00143DDE mov eax, esp
    W32(c.esp + 0x78u, c.esp);  // 00143DE0 mov [esp+0x78], esp
    Push(c, c.ecx);  // 00143DE4 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00143DE5 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00143DE8 mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00143DEA mov [esp+0x7C], esp
    W32(c.eax, c.esi);  // 00143DEE mov [eax], esi
    CallAt(c, 0x001837E0, 0x00143DF5);  // 00143DF0 call 0x001837E0
    c.esp = c.esp + 0xCu;  // 00143DF5 add esp, 0x0C
loc_00143DF8:
    Push(c, 0x1u);  // 00143DF8 push 0x01
    Push(c, c.esi);  // 00143DFA push esi
    CallAt(c, R32(0x922D7Cu), 0x00143E01);  // 00143DFB call [0x00922D7C]
    c.edi = R32(0x922EE0u);  // 00143E01 mov edi, [0x00922EE0]
    c.ebx = R32(c.esp + 0x80u);  // 00143E07 mov ebx, [esp+0x80]
    c.eax = R32(c.edi + 0x514u);  // 00143E0E mov eax, [edi+0x514]
    c.edi = c.edi + 0x50Cu;  // 00143E14 add edi, 0x50C
    c.esp = c.esp + 0x8u;  // 00143E1A add esp, 0x08
    if (c.ebx >= c.eax) {  // 00143E1F jb 0x00143E30
        c.edx = c.ebx + 0x4u;  // 00143E21 lea edx, [ebx+0x04]
        Push(c, c.edx);  // 00143E24 push edx
        c.eax = c.ebx + 0x1u;  // 00143E25 lea eax, [ebx+0x01]
        Push(c, c.eax);  // 00143E28 push eax
        c.ecx = c.edi;  // 00143E29 mov ecx, edi
        CallAt(c, 0x0017B9A0, 0x00143E30);  // 00143E2B call 0x0017B9A0
    }
    c.eax = R32(c.edi);  // 00143E30 mov eax, [edi]
    c.edi = R32(c.esp + 0x74u);  // 00143E32 mov edi, [esp+0x74]
    c.ecx = c.ebx * 4;  // 00143E36 lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 00143E3D add eax, ecx
    W32(c.eax, R32(c.eax) + 1u);  // 00143E3F inc [eax]
    c.ecx = c.esp + 0x48u;  // 00143E41 lea ecx, [esp+0x48]
    Push(c, c.edi);  // 00143E45 push edi
    Push(c, c.ecx);  // 00143E46 push ecx
    CallAt(c, R32(0x922BA0u), 0x00143E4D);  // 00143E47 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00143E4D mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 00143E4F mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 00143E53 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 00143E56 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00143E5A mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 00143E5D lea eax, [esp+0x5C]
    Push(c, c.edi);  // 00143E61 push edi
    Push(c, c.eax);  // 00143E62 push eax
    W32(c.esp + 0x48u, c.edx);  // 00143E63 mov [esp+0x48], edx
    CallAt(c, R32(0x922B20u), 0x00143E6D);  // 00143E67 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00143E6D mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 00143E6F mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00143E73 mov edx, [eax+0x04]
    Push(c, c.ebp);  // 00143E76 push ebp
    W32(c.esp + 0x54u, c.edx);  // 00143E77 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00143E7B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00143E7E lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00143E82 push ecx
    c.edx = c.esp + 0x54u;  // 00143E83 lea edx, [esp+0x54]
    Push(c, c.edx);  // 00143E87 push edx
    Push(c, 0xFD3CF694u);  // 00143E88 push 0xFD3CF694
    Push(c, c.esi);  // 00143E8D push esi
    W32(c.esp + 0x68u, c.eax);  // 00143E8E mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x00143E98);  // 00143E92 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00143E98 add esp, 0x24
    c.ebp = 0xFD3CF694u;  // 00143E9B mov ebp, 0xFD3CF694
loc_00143EA0:
    c.eax = c.esp + 0x10u;  // 00143EA0 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00143EA4 push eax
    Push(c, c.ebp);  // 00143EA5 push ebp
    Push(c, c.ecx);  // 00143EA6 push ecx
    c.eax = c.esp;  // 00143EA7 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00143EA9 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00143EAD mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00143EB4);  // 00143EAF call 0x004B14F0
    c.ecx = c.esp + 0x1Cu;  // 00143EB4 lea ecx, [esp+0x1C]
    Push(c, 0x832B28u);  // 00143EB8 push 0x832B28
    Push(c, c.ecx);  // 00143EBD push ecx
    CallAt(c, 0x0011D7C0, 0x00143EC3);  // 00143EBE call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00143EC3 add esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_001440C7;  // 00143EC8 jnz 0x001440C7
    c.edx = c.esp + 0x10u;  // 00143ECE lea edx, [esp+0x10]
    Push(c, 0x824A60u);  // 00143ED2 push 0x824A60
    Push(c, c.edx);  // 00143ED7 push edx
    CallAt(c, 0x0011D7C0, 0x00143EDD);  // 00143ED8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00143EDD add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00143FC9;  // 00143EE2 jz 0x00143FC9
    Push(c, c.esi);  // 00143EE8 push esi
    CallAt(c, 0x0011DB20, 0x00143EEE);  // 00143EE9 call 0x0011DB20
    c.edi = c.eax;  // 00143EEE mov edi, eax
    c.esp = c.esp + 0x4u;  // 00143EF0 add esp, 0x04
    if (c.edi == 0) {  // 00143EF5 jnz 0x00143EFC
        c.edi = 0x922E94u;  // 00143EF7 mov edi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 00143EFC push 0x1EA97196
    c.ecx = c.edi;  // 00143F01 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00143F08);  // 00143F03 call 0x0011DB70
    if (c.eax == 0) {  // 00143F0A jnz 0x00143F26
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00143F0C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 00143F11 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 00143F15 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 00143F19 push ecx
        Push(c, 0x1EA97196u);  // 00143F1A push 0x1EA97196
        c.ecx = c.edi;  // 00143F1F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00143F26);  // 00143F21 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00143FC9;  // 00143F29 jnz 0x00143FC9
    Push(c, c.esi);  // 00143F2F push esi
    CallAt(c, 0x0011DB20, 0x00143F35);  // 00143F30 call 0x0011DB20
    c.edi = c.eax;  // 00143F35 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00143F37 add esp, 0x04
    if (c.edi == 0) {  // 00143F3C jnz 0x00143F43
        c.edi = 0x922E94u;  // 00143F3E mov edi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 00143F43 push 0x1EA97196
    c.ecx = c.edi;  // 00143F48 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00143F4F);  // 00143F4A call 0x0011DB70
    if (c.eax == 0) {  // 00143F51 jnz 0x00143F6E
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00143F53 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.edx & 0xFF)));  // 00143F59 mov byte ptr [esp+0x20], dl
        c.eax = R32(c.esp + 0x20u);  // 00143F5D mov eax, [esp+0x20]
        Push(c, c.eax);  // 00143F61 push eax
        Push(c, 0x1EA97196u);  // 00143F62 push 0x1EA97196
        c.ecx = c.edi;  // 00143F67 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00143F6E);  // 00143F69 call 0x0011EA10
    }
    Push(c, 0x831E28u);  // 00143F6E push 0x831E28
    c.ecx = c.esp + 0x7Cu;  // 00143F73 lea ecx, [esp+0x7C]
    W8(c.eax, uint8_t(0x1u));  // 00143F77 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00143F7F);  // 00143F7A call 0x0011EB50
    Push(c, 0x824860u);  // 00143F7F push 0x824860
    c.ecx = c.esp + 0x74u;  // 00143F84 lea ecx, [esp+0x74]
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00143F88 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, 0x0011EB50, 0x00143F92);  // 00143F8D call 0x0011EB50
    Push(c, 0x0u);  // 00143F92 push 0x00
    c.ecx = c.esp + 0x7Cu;  // 00143F94 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 00143F98 push ecx
    c.edx = c.esp + 0x78u;  // 00143F99 lea edx, [esp+0x78]
    Push(c, c.edx);  // 00143F9D push edx
    Push(c, c.esi);  // 00143F9E push esi
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 00143F9F mov byte ptr [esp+0x78], 0x03
    CallAt(c, R32(0x9224D0u), 0x00143FAA);  // 00143FA4 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00143FAA add esp, 0x10
    c.ecx = c.esp + 0x70u;  // 00143FAD lea ecx, [esp+0x70]
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 00143FB1 mov byte ptr [esp+0x68], 0x02
    CallAt(c, 0x0011D640, 0x00143FBB);  // 00143FB6 call 0x0011D640
    c.ecx = c.esp + 0x78u;  // 00143FBB lea ecx, [esp+0x78]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 00143FBF mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00143FC9);  // 00143FC4 call 0x0011D640
loc_00143FC9:
    c.eax = c.esp + 0x10u;  // 00143FC9 lea eax, [esp+0x10]
    Push(c, 0x824A54u);  // 00143FCD push 0x824A54
    Push(c, c.eax);  // 00143FD2 push eax
    CallAt(c, 0x0011D7C0, 0x00143FD8);  // 00143FD3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00143FD8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00143EA0;  // 00143FDD jz 0x00143EA0
    Push(c, c.esi);  // 00143FE3 push esi
    CallAt(c, 0x0011DB20, 0x00143FE9);  // 00143FE4 call 0x0011DB20
    c.edi = c.eax;  // 00143FE9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00143FEB add esp, 0x04
    if (c.edi == 0) {  // 00143FF0 jnz 0x00143FF7
        c.edi = 0x922E94u;  // 00143FF2 mov edi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 00143FF7 push 0x1EA97196
    c.ecx = c.edi;  // 00143FFC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00144003);  // 00143FFE call 0x0011DB70
    if (c.eax == 0) {  // 00144005 jnz 0x00144022
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00144007 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x24u, uint8_t((c.ecx & 0xFF)));  // 0014400D mov byte ptr [esp+0x24], cl
        c.edx = R32(c.esp + 0x24u);  // 00144011 mov edx, [esp+0x24]
        Push(c, c.edx);  // 00144015 push edx
        Push(c, 0x1EA97196u);  // 00144016 push 0x1EA97196
        c.ecx = c.edi;  // 0014401B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00144022);  // 0014401D call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00143EA0;  // 00144025 jz 0x00143EA0
    Push(c, c.esi);  // 0014402B push esi
    CallAt(c, 0x0011DB20, 0x00144031);  // 0014402C call 0x0011DB20
    c.edi = c.eax;  // 00144031 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00144033 add esp, 0x04
    if (c.edi == 0) {  // 00144038 jnz 0x0014403F
        c.edi = 0x922E94u;  // 0014403A mov edi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 0014403F push 0x1EA97196
    c.ecx = c.edi;  // 00144044 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014404B);  // 00144046 call 0x0011DB70
    if (c.eax == 0) {  // 0014404D jnz 0x00144069
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0014404F mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.eax & 0xFF)));  // 00144054 mov byte ptr [esp+0x28], al
        c.ecx = R32(c.esp + 0x28u);  // 00144058 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 0014405C push ecx
        Push(c, 0x1EA97196u);  // 0014405D push 0x1EA97196
        c.ecx = c.edi;  // 00144062 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00144069);  // 00144064 call 0x0011EA10
    }
    Push(c, 0x831E28u);  // 00144069 push 0x831E28
    c.ecx = c.esp + 0x1Cu;  // 0014406E lea ecx, [esp+0x1C]
    W8(c.eax, uint8_t(0x0u));  // 00144072 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x0014407A);  // 00144075 call 0x0011EB50
    Push(c, 0x824860u);  // 0014407A push 0x824860
    c.ecx = c.esp + 0x18u;  // 0014407F lea ecx, [esp+0x18]
    W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 00144083 mov byte ptr [esp+0x6C], 0x04
    CallAt(c, 0x0011EB50, 0x0014408D);  // 00144088 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 0014408D lea edx, [esp+0x18]
    Push(c, c.edx);  // 00144091 push edx
    c.eax = c.esp + 0x18u;  // 00144092 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00144096 push eax
    Push(c, c.esi);  // 00144097 push esi
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 00144098 mov byte ptr [esp+0x74], 0x05
    CallAt(c, R32(0x9224D8u), 0x001440A3);  // 0014409D call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 001440A3 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 001440A6 lea ecx, [esp+0x14]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 001440AA mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011D640, 0x001440B4);  // 001440AF call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 001440B4 lea ecx, [esp+0x18]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 001440B8 mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x001440C2);  // 001440BD call 0x0011D640
    goto loc_00143EA0;  // 001440C2 jmp 0x00143EA0
loc_001440C7:
    c.esi = R32(0x922EE0u);  // 001440C7 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x514u);  // 001440CD mov eax, [esi+0x514]
    c.esi = c.esi + 0x50Cu;  // 001440D3 add esi, 0x50C
    if (c.ebx >= c.eax) {  // 001440DB jb 0x001440EC
        c.ecx = c.ebx + 0x4u;  // 001440DD lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001440E0 push ecx
        c.edx = c.ebx + 0x1u;  // 001440E1 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 001440E4 push edx
        c.ecx = c.esi;  // 001440E5 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001440EC);  // 001440E7 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001440EC mov eax, [esi]
    c.ecx = c.ebx * 4;  // 001440EE lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 001440F5 add eax, ecx
    W32(c.eax, R32(c.eax) - 1u);  // 001440F7 dec [eax]
    c.esi = R32(0x922EE0u);  // 001440F9 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x514u);  // 001440FF mov eax, [esi+0x514]
    c.esi = c.esi + 0x50Cu;  // 00144105 add esi, 0x50C
    if (c.ebx >= c.eax) {  // 0014410D jb 0x0014411E
        c.eax = c.ebx + 0x4u;  // 0014410F lea eax, [ebx+0x04]
        Push(c, c.eax);  // 00144112 push eax
        c.ecx = c.ebx + 0x1u;  // 00144113 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 00144116 push ecx
        c.ecx = c.esi;  // 00144117 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x0014411E);  // 00144119 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 0014411E mov eax, [esi]
    c.ecx = c.ebx * 4;  // 00144120 lea ecx, [ebx*4]
    c.eax = c.eax + c.ecx;  // 00144127 add eax, ecx
    if (R32(c.eax) != 0x0u) goto loc_00144187;  // 0014412C jnz 0x00144187
    Push(c, 0x824A44u);  // 0014412E push 0x824A44
    c.ecx = c.esp + 0x74u;  // 00144133 lea ecx, [esp+0x74]
    CallAt(c, 0x0011EB50, 0x0014413C);  // 00144137 call 0x0011EB50
    Push(c, c.ebx);  // 0014413C push ebx
    c.ecx = c.esp + 0x74u;  // 0014413D lea ecx, [esp+0x74]
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 00144141 mov byte ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011EC30, 0x0014414B);  // 00144146 call 0x0011EC30
    c.eax = R32(0x922EE0u);  // 0014414B mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00144152 jz 0x00144159
        c.esi = c.eax + 0x4u;  // 00144154 lea esi, [eax+0x04]
        goto loc_0014415B;  // 00144157 jmp 0x0014415B
    }
    c.esi = 0u;  // 00144159 xor esi, esi
loc_0014415B:
    c.edx = c.esp + 0x70u;  // 0014415B lea edx, [esp+0x70]
    Push(c, c.edx);  // 0014415F push edx
    c.eax = c.esp + 0x7Cu;  // 00144160 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00144164 push eax
    CallAt(c, 0x0011D8B0, 0x0014416A);  // 00144165 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0014416A mov eax, [eax]
    c.ecx = R32(c.esi);  // 0014416C mov ecx, [esi]
    Push(c, c.eax);  // 0014416E push eax
    Push(c, c.ecx);  // 0014416F push ecx
    CallAt(c, R32(0x9221A4u), 0x00144176);  // 00144170 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 00144176 add esp, 0x10
    c.ecx = c.esp + 0x70u;  // 00144179 lea ecx, [esp+0x70]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0014417D mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011D640, 0x00144187);  // 00144182 call 0x0011D640
loc_00144187:
    c.ecx = c.esp + 0x10u;  // 00144187 lea ecx, [esp+0x10]
    W8(c.esp + 0x68u, uint8_t(0x0u));  // 0014418B mov byte ptr [esp+0x68], 0x00
    CallAt(c, 0x0011D640, 0x00144195);  // 00144190 call 0x0011D640
    c.ecx = c.esp + 0x7Cu;  // 00144195 lea ecx, [esp+0x7C]
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 00144199 mov dword ptr [esp+0x68], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001441A6);  // 001441A1 call 0x0011D640
    c.ecx = R32(c.esp + 0x60u);  // 001441A6 mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 001441AA pop edi
    c.esi = Pop(c);  // 001441AB pop esi
    c.ebp = Pop(c);  // 001441AC pop ebp
    W32(c.fs_base, c.ecx);  // 001441AD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001441B4 pop ebx
    c.esp = c.esp + 0x5Cu;  // 001441B5 add esp, 0x5C
    return Ret(c);  // 001441B8 ret
}

// BroScr_FlakCrewAnims (001441C0): (a crew member or the gun, the animation's name, a tag) an animation at a flak panzer: played by its slot (an error text for a name that has none), its notes waited for (clip_1 on to clip_4 off: each clip's model put on its tag or taken away; fire_1, fire_2: the shot) until end, then the loop's sound (flakpanzer_loop) and, when it has fired long enough, the cool down (flakpanzer_cooldown)
void BroScr_FlakCrewAnims(X86Context& c) {
    bool f_1443FC = false;
    Push(c, 0xFFFFFFFFu);  // 001441C0 push 0xFFFFFFFF
    Push(c, 0x36C835u);  // 001441C2 push 0x36C835
    c.eax = R32(c.fs_base);  // 001441C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001441CD push eax
    W32(c.fs_base, c.esp);  // 001441CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 001441D5 sub esp, 0x9C
    Push(c, c.ebx);  // 001441DB push ebx
    Push(c, c.ebp);  // 001441DC push ebp
    Push(c, c.esi);  // 001441DD push esi
    Push(c, c.edi);  // 001441DE push edi
    c.eax = c.esp + 0xC0u;  // 001441DF lea eax, [esp+0xC0]
    Push(c, c.eax);  // 001441E6 push eax
    c.ecx = c.esp + 0x18u;  // 001441E7 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 001441EB push ecx
    W32(c.esp + 0xBCu, 0x1u);  // 001441EC mov dword ptr [esp+0xBC], 0x01
    c.esi = 0u;  // 001441F7 xor esi, esi
    CallAt(c, 0x0011D8B0, 0x001441FE);  // 001441F9 call 0x0011D8B0
    c.eax = R32(c.eax);  // 001441FE mov eax, [eax]
    c.ebp = R32(c.esp + 0xC4u);  // 00144200 mov ebp, [esp+0xC4]
    c.esp = c.esp + 0x8u;  // 00144207 add esp, 0x08
    if (c.eax <= 0x65544C1u) {  // 0014420F jnbe 0x001442AB
        if (c.eax != 0x65544C1u) {  // 00144215 jz 0x00144288
            if (c.eax != 0x32AA25u) {  // 0014421C jz 0x00144262
                if (c.eax != 0x351DE5u) {  // 00144223 jz 0x00144249
                    if (c.eax != 0x3BDA2Eu) goto loc_0014431D;  // 0014422A jnz 0x0014431D
                    Push(c, c.ecx);  // 00144230 push ecx
                    c.eax = c.esp;  // 00144231 mov eax, esp
                    W32(c.esp + 0x20u, c.esp);  // 00144233 mov [esp+0x20], esp
                    W32(c.eax, c.ebp);  // 00144237 mov [eax], ebp
                    CallAt(c, 0x00140090, 0x0014423E);  // 00144239 call 0x00140090
                    c.esi = R32(c.eax + 0x4u);  // 0014423E mov esi, [eax+0x04]
                    c.esp = c.esp + 0x4u;  // 00144241 add esp, 0x04
                    goto loc_00144319;  // 00144244 jmp 0x00144319
                }
                Push(c, c.ecx);  // 00144249 push ecx
                c.eax = c.esp;  // 0014424A mov eax, esp
                W32(c.esp + 0x20u, c.esp);  // 0014424C mov [esp+0x20], esp
                W32(c.eax, c.ebp);  // 00144250 mov [eax], ebp
                CallAt(c, 0x00140090, 0x00144257);  // 00144252 call 0x00140090
                c.esi = R32(c.eax + 0x14u);  // 00144257 mov esi, [eax+0x14]
                c.esp = c.esp + 0x4u;  // 0014425A add esp, 0x04
                goto loc_00144319;  // 0014425D jmp 0x00144319
            }
            Push(c, c.ebp);  // 00144262 push ebp
            CallAt(c, 0x0011DB20, 0x00144268);  // 00144263 call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 00144268 add esp, 0x04
            if (c.eax == 0) {  // 0014426D jnz 0x00144274
                c.eax = 0x922E94u;  // 0014426F mov eax, 0x922E94
            }
            Push(c, 0xC4813666u);  // 00144274 push 0xC4813666
            c.ecx = c.eax;  // 00144279 mov ecx, eax
            CallAt(c, 0x0017C080, 0x00144280);  // 0014427B call 0x0017C080
            c.esi = R32(c.eax + 0x8u);  // 00144280 mov esi, [eax+0x08]
            goto loc_00144319;  // 00144283 jmp 0x00144319
        }
        Push(c, c.ebp);  // 00144288 push ebp
        CallAt(c, 0x0011DB20, 0x0014428E);  // 00144289 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0014428E add esp, 0x04
        if (c.eax == 0) {  // 00144293 jnz 0x0014429A
            c.eax = 0x922E94u;  // 00144295 mov eax, 0x922E94
        }
        Push(c, 0xC4813666u);  // 0014429A push 0xC4813666
        c.ecx = c.eax;  // 0014429F mov ecx, eax
        CallAt(c, 0x0017C080, 0x001442A6);  // 001442A1 call 0x0017C080
        c.esi = R32(c.eax + 0xCu);  // 001442A6 mov esi, [eax+0x0C]
        goto loc_00144319;  // 001442A9 jmp 0x00144319
    }
    if (c.eax != 0x65544C2u) {  // 001442B0 jz 0x001442F8
        if (c.eax != 0xE2651DF9u) {  // 001442B7 jz 0x001442D6
            if (c.eax != 0xEF455C08u) goto loc_0014431D;  // 001442BE jnz 0x0014431D
            Push(c, c.ecx);  // 001442C0 push ecx
            c.eax = c.esp;  // 001442C1 mov eax, esp
            W32(c.esp + 0x20u, c.esp);  // 001442C3 mov [esp+0x20], esp
            W32(c.eax, c.ebp);  // 001442C7 mov [eax], ebp
            CallAt(c, 0x00140090, 0x001442CE);  // 001442C9 call 0x00140090
            c.esi = R32(c.eax + 0x18u);  // 001442CE mov esi, [eax+0x18]
            c.esp = c.esp + 0x4u;  // 001442D1 add esp, 0x04
            goto loc_00144319;  // 001442D4 jmp 0x00144319
        }
        Push(c, c.ebp);  // 001442D6 push ebp
        CallAt(c, 0x0011DB20, 0x001442DC);  // 001442D7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001442DC add esp, 0x04
        if (c.eax == 0) {  // 001442E1 jnz 0x001442E8
            c.eax = 0x922E94u;  // 001442E3 mov eax, 0x922E94
        }
        Push(c, 0xC4813666u);  // 001442E8 push 0xC4813666
        c.ecx = c.eax;  // 001442ED mov ecx, eax
        CallAt(c, 0x0017C080, 0x001442F4);  // 001442EF call 0x0017C080
        c.esi = R32(c.eax);  // 001442F4 mov esi, [eax]
        goto loc_00144319;  // 001442F6 jmp 0x00144319
    }
    Push(c, c.ebp);  // 001442F8 push ebp
    CallAt(c, 0x0011DB20, 0x001442FE);  // 001442F9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001442FE add esp, 0x04
    if (c.eax == 0) {  // 00144303 jnz 0x0014430A
        c.eax = 0x922E94u;  // 00144305 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 0014430A push 0xC4813666
    c.ecx = c.eax;  // 0014430F mov ecx, eax
    CallAt(c, 0x0017C080, 0x00144316);  // 00144311 call 0x0017C080
    c.esi = R32(c.eax + 0x10u);  // 00144316 mov esi, [eax+0x10]
loc_00144319:
    if (c.esi != 0) goto loc_00144349;  // 0014431B jnz 0x00144349
loc_0014431D:
    Push(c, c.ecx);  // 0014431D push ecx
    c.ecx = c.esp;  // 0014431E mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00144320 mov [esp+0x18], esp
    Push(c, 0x824A68u);  // 00144324 push 0x824A68
    CallAt(c, 0x0011EB50, 0x0014432E);  // 00144329 call 0x0011EB50
    Push(c, c.ecx);  // 0014432E push ecx
    c.eax = c.esp;  // 0014432F mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00144331 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00144335 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00144336 mov byte ptr [eax], 0x00
    c.eax = c.esp;  // 00144339 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0014433B mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 0014433F mov [eax], ebp
    CallAt(c, 0x001837E0, 0x00144346);  // 00144341 call 0x001837E0
    c.esp = c.esp + 0xCu;  // 00144346 add esp, 0x0C
loc_00144349:
    CallAt(c, R32(0x9223C4u), 0x0014434F);  // 00144349 call [0x009223C4]
    Push(c, c.ebp);  // 0014434F push ebp
    CallAt(c, 0x0011DB20, 0x00144355);  // 00144350 call 0x0011DB20
    c.edi = c.eax;  // 00144355 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00144357 add esp, 0x04
    if (c.edi == 0) {  // 0014435C jnz 0x00144363
        c.edi = 0x922E94u;  // 0014435E mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00144363 push 0x9AF3E4C4
    c.ecx = c.edi;  // 00144368 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014436F);  // 0014436A call 0x0011DB70
    if (c.eax == 0) {  // 00144371 jnz 0x00144380
        Push(c, c.eax);  // 00144373 push eax
        Push(c, 0x9AF3E4C4u);  // 00144374 push 0x9AF3E4C4
        c.ecx = c.edi;  // 00144379 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00144380);  // 0014437B call 0x0011EA10
    }
    Push(c, c.ebp);  // 00144380 push ebp
    W32(c.eax, c.esi);  // 00144381 mov [eax], esi
    CallAt(c, 0x0011DB20, 0x00144388);  // 00144383 call 0x0011DB20
    c.esi = c.eax;  // 00144388 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014438A add esp, 0x04
    if (c.esi == 0) {  // 0014438F jnz 0x00144396
        c.esi = 0x922E94u;  // 00144391 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 00144396 push 0x9AF3E4C4
    c.ecx = c.esi;  // 0014439B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001443A2);  // 0014439D call 0x0011DB70
    if (c.eax == 0) {  // 001443A4 jnz 0x001443B3
        Push(c, c.eax);  // 001443A6 push eax
        Push(c, 0x9AF3E4C4u);  // 001443A7 push 0x9AF3E4C4
        c.ecx = c.esi;  // 001443AC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001443B3);  // 001443AE call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 001443B3 mov eax, [eax]
    Push(c, 0x1u);  // 001443B5 push 0x01
    Push(c, 0x3F800000u);  // 001443B7 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 001443BC push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 001443C1 push 0x3F800000
    Push(c, c.eax);  // 001443C6 push eax
    Push(c, 0x54E3B2B6u);  // 001443C7 push 0x54E3B2B6
    Push(c, c.ebp);  // 001443CC push ebp
    CallAt(c, R32(0x9225E0u), 0x001443D3);  // 001443CD call [0x009225E0]
    c.edx = c.esp + 0x34u;  // 001443D3 lea edx, [esp+0x34]
    Push(c, 0x824B54u);  // 001443D7 push 0x824B54
    Push(c, c.edx);  // 001443DC push edx
    CallAt(c, 0x0011A6B0, 0x001443E2);  // 001443DD call 0x0011A6B0
    Push(c, 0x8243A8u);  // 001443E2 push 0x8243A8
    Push(c, c.eax);  // 001443E7 push eax
    W8(c.esp + 0xE0u, uint8_t(0x2u));  // 001443E8 mov byte ptr [esp+0xE0], 0x02
    CallAt(c, 0x0011D7C0, 0x001443F5);  // 001443F0 call 0x0011D7C0
    c.esp = c.esp + 0x2Cu;  // 001443F5 add esp, 0x2C
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001443F8 mov bl, al
    f_1443FC = (c.ebx & 0xFF) != 0;  // 001443FA neg bl (the flags 001443FC uses)
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001443FA neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_1443FC) ? 1u : 0u));  // 001443FC sbb bl, bl
    c.ecx = c.esp + 0x18u;  // 001443FE lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00144402 inc bl
    W8(c.esp + 0xB4u, uint8_t(0x1u));  // 00144404 mov byte ptr [esp+0xB4], 0x01
    CallAt(c, 0x0011D640, 0x00144411);  // 0014440C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0014448E;  // 00144413 jz 0x0014448E
    c.eax = R32(c.esp + 0xC8u);  // 00144415 mov eax, [esp+0xC8]
    if (c.eax == 0) goto loc_0014448E;  // 0014441E jz 0x0014448E
    c.eax = c.esp + 0xC8u;  // 00144420 lea eax, [esp+0xC8]
    Push(c, 0x824B4Cu);  // 00144427 push 0x824B4C
    Push(c, c.eax);  // 0014442C push eax
    CallAt(c, 0x0011D7C0, 0x00144432);  // 0014442D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144432 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014448E;  // 00144437 jz 0x0014448E
    c.ecx = c.esp + 0xC0u;  // 00144439 lea ecx, [esp+0xC0]
    Push(c, 0x824B44u);  // 00144440 push 0x824B44
    Push(c, c.ecx);  // 00144445 push ecx
    CallAt(c, 0x0011D7C0, 0x0014444B);  // 00144446 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014444B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144450 jz 0x00144468
        c.edx = c.esp + 0xC4u;  // 00144452 lea edx, [esp+0xC4]
        Push(c, c.edx);  // 00144459 push edx
        Push(c, c.ecx);  // 0014445A push ecx
        W32(c.esp + 0x1Cu, c.esp);  // 0014445B mov [esp+0x1C], esp
        c.eax = c.esp;  // 0014445F mov eax, esp
        Push(c, 0x122910u);  // 00144461 push 0x122910
        goto loc_0014447C;  // 00144466 jmp 0x0014447C
    }
    c.eax = c.esp + 0xC4u;  // 00144468 lea eax, [esp+0xC4]
    Push(c, c.eax);  // 0014446F push eax
    Push(c, c.ecx);  // 00144470 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00144471 mov [esp+0x1C], esp
    c.eax = c.esp;  // 00144475 mov eax, esp
    Push(c, 0x122A20u);  // 00144477 push 0x122A20
loc_0014447C:
    Push(c, 0x0u);  // 0014447C push 0x00
    Push(c, 0x0u);  // 0014447E push 0x00
    Push(c, 0x0u);  // 00144480 push 0x00
    Push(c, 0x0u);  // 00144482 push 0x00
    W32(c.eax, c.ebp);  // 00144484 mov [eax], ebp
    CallAt(c, 0x0045A680, 0x0014448B);  // 00144486 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 0014448B add esp, 0x1C
loc_0014448E:
    Push(c, 0x0u);  // 0014448E push 0x00
    c.ecx = c.esp + 0x14u;  // 00144490 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x00144499);  // 00144494 call 0x0011D5D0
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00144499 mov byte ptr [esp+0xB4], 0x03
loc_001444A1:
    c.esi = R32(0x922EE0u);  // 001444A1 mov esi, [0x00922EE0]
    c.edi = R32(c.esp + 0xC4u);  // 001444A7 mov edi, [esp+0xC4]
    c.eax = R32(c.esi + 0x68Cu);  // 001444AE mov eax, [esi+0x68C]
    c.esi = c.esi + 0x684u;  // 001444B4 add esi, 0x684
    if (c.edi >= c.eax) {  // 001444BC jb 0x001444CD
        c.ecx = c.edi + 0x4u;  // 001444BE lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 001444C1 push ecx
        c.edx = c.edi + 0x1u;  // 001444C2 lea edx, [edi+0x01]
        Push(c, c.edx);  // 001444C5 push edx
        c.ecx = c.esi;  // 001444C6 mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x001444CD);  // 001444C8 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 001444CD mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 001444CF mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001444D2 add eax, edi
    if ((c.ecx & 0xFF) == 0) goto loc_00144FA7;  // 001444D6 jz 0x00144FA7
    c.ecx = c.esp + 0x10u;  // 001444DC lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 001444E0 push ecx
    c.eax = 0x54E3B2B6u;  // 001444E1 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 001444E6 push eax
    Push(c, c.ecx);  // 001444E7 push ecx
    c.eax = c.esp;  // 001444E8 mov eax, esp
    W32(c.esp + 0xB4u, c.esp);  // 001444EA mov [esp+0xB4], esp
    W32(c.eax, c.ebp);  // 001444F1 mov [eax], ebp
    CallAt(c, 0x004B14F0, 0x001444F8);  // 001444F3 call 0x004B14F0
    c.edx = c.esp + 0x1Cu;  // 001444F8 lea edx, [esp+0x1C]
    Push(c, 0x832B28u);  // 001444FC push 0x832B28
    Push(c, c.edx);  // 00144501 push edx
    CallAt(c, 0x0011D7C0, 0x00144507);  // 00144502 call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00144507 add esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_00144FA7;  // 0014450C jnz 0x00144FA7
    c.eax = c.esp + 0x10u;  // 00144512 lea eax, [esp+0x10]
    Push(c, 0x824B38u);  // 00144516 push 0x824B38
    Push(c, c.eax);  // 0014451B push eax
    CallAt(c, 0x0011D7C0, 0x00144521);  // 0014451C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144521 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144526 jz 0x0014461C
        Push(c, c.ebp);  // 0014452C push ebp
        CallAt(c, 0x0011DB20, 0x00144532);  // 0014452D call 0x0011DB20
        c.esi = c.eax;  // 00144532 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144534 add esp, 0x04
        if (c.esi == 0) {  // 00144539 jnz 0x00144540
            c.esi = 0x922E94u;  // 0014453B mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD1u);  // 00144540 push 0xC0F54BD1
        c.ecx = c.esi;  // 00144545 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0014454C);  // 00144547 call 0x0011DB70
        if (c.eax == 0) {  // 0014454E jnz 0x0014456B
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00144550 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x64u, uint8_t((c.ecx & 0xFF)));  // 00144556 mov byte ptr [esp+0x64], cl
            c.edx = R32(c.esp + 0x64u);  // 0014455A mov edx, [esp+0x64]
            Push(c, c.edx);  // 0014455E push edx
            Push(c, 0xC0F54BD1u);  // 0014455F push 0xC0F54BD1
            c.ecx = c.esi;  // 00144564 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0014456B);  // 00144566 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) == 0x0u) {  // 0014456E jnz 0x001445D4
            Push(c, 0x824B2Cu);  // 00144570 push 0x824B2C
            c.ecx = c.esp + 0x54u;  // 00144575 lea ecx, [esp+0x54]
            CallAt(c, 0x0011EB50, 0x0014457E);  // 00144579 call 0x0011EB50
            Push(c, 0x824860u);  // 0014457E push 0x824860
            c.ecx = c.esp + 0x40u;  // 00144583 lea ecx, [esp+0x40]
            W8(c.esp + 0xB8u, uint8_t(0x4u));  // 00144587 mov byte ptr [esp+0xB8], 0x04
            CallAt(c, 0x0011EB50, 0x00144594);  // 0014458F call 0x0011EB50
            Push(c, 0x0u);  // 00144594 push 0x00
            c.eax = c.esp + 0x54u;  // 00144596 lea eax, [esp+0x54]
            Push(c, c.eax);  // 0014459A push eax
            c.ecx = c.esp + 0x44u;  // 0014459B lea ecx, [esp+0x44]
            Push(c, c.ecx);  // 0014459F push ecx
            Push(c, c.ebp);  // 001445A0 push ebp
            W8(c.esp + 0xC4u, uint8_t(0x5u));  // 001445A1 mov byte ptr [esp+0xC4], 0x05
            CallAt(c, R32(0x9224D0u), 0x001445AF);  // 001445A9 call [0x009224D0]
            c.esp = c.esp + 0x10u;  // 001445AF add esp, 0x10
            c.ecx = c.esp + 0x3Cu;  // 001445B2 lea ecx, [esp+0x3C]
            W8(c.esp + 0xB4u, uint8_t(0x4u));  // 001445B6 mov byte ptr [esp+0xB4], 0x04
            CallAt(c, 0x0011D640, 0x001445C3);  // 001445BE call 0x0011D640
            c.ecx = c.esp + 0x50u;  // 001445C3 lea ecx, [esp+0x50]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 001445C7 mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x001445D4);  // 001445CF call 0x0011D640
        }
        Push(c, c.ebp);  // 001445D4 push ebp
        CallAt(c, 0x0011DB20, 0x001445DA);  // 001445D5 call 0x0011DB20
        c.esi = c.eax;  // 001445DA mov esi, eax
        c.esp = c.esp + 0x4u;  // 001445DC add esp, 0x04
        if (c.esi == 0) {  // 001445E1 jnz 0x001445E8
            c.esi = 0x922E94u;  // 001445E3 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD1u);  // 001445E8 push 0xC0F54BD1
        c.ecx = c.esi;  // 001445ED mov ecx, esi
        CallAt(c, 0x0011DB70, 0x001445F4);  // 001445EF call 0x0011DB70
        if (c.eax == 0) {  // 001445F6 jnz 0x00144619
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001445F8 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x98u, uint8_t((c.edx & 0xFF)));  // 001445FE mov byte ptr [esp+0x98], dl
            c.eax = R32(c.esp + 0x98u);  // 00144605 mov eax, [esp+0x98]
            Push(c, c.eax);  // 0014460C push eax
            Push(c, 0xC0F54BD1u);  // 0014460D push 0xC0F54BD1
            c.ecx = c.esi;  // 00144612 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144619);  // 00144614 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 00144619 mov byte ptr [eax], 0x01
    }
    c.ecx = c.esp + 0x10u;  // 0014461C lea ecx, [esp+0x10]
    Push(c, 0x824B20u);  // 00144620 push 0x824B20
    Push(c, c.ecx);  // 00144625 push ecx
    CallAt(c, 0x0011D7C0, 0x0014462B);  // 00144626 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014462B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144630 jz 0x00144725
        Push(c, c.ebp);  // 00144636 push ebp
        CallAt(c, 0x0011DB20, 0x0014463C);  // 00144637 call 0x0011DB20
        c.esi = c.eax;  // 0014463C mov esi, eax
        c.esp = c.esp + 0x4u;  // 0014463E add esp, 0x04
        if (c.esi == 0) {  // 00144643 jnz 0x0014464A
            c.esi = 0x922E94u;  // 00144645 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD2u);  // 0014464A push 0xC0F54BD2
        c.ecx = c.esi;  // 0014464F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144656);  // 00144651 call 0x0011DB70
        if (c.eax == 0) {  // 00144658 jnz 0x0014467B
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0014465A mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0xA0u, uint8_t((c.edx & 0xFF)));  // 00144660 mov byte ptr [esp+0xA0], dl
            c.eax = R32(c.esp + 0xA0u);  // 00144667 mov eax, [esp+0xA0]
            Push(c, c.eax);  // 0014466E push eax
            Push(c, 0xC0F54BD2u);  // 0014466F push 0xC0F54BD2
            c.ecx = c.esi;  // 00144674 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0014467B);  // 00144676 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) == 0x0u) {  // 0014467E jnz 0x001446E4
            Push(c, 0x824B14u);  // 00144680 push 0x824B14
            c.ecx = c.esp + 0x64u;  // 00144685 lea ecx, [esp+0x64]
            CallAt(c, 0x0011EB50, 0x0014468E);  // 00144689 call 0x0011EB50
            Push(c, 0x824860u);  // 0014468E push 0x824860
            c.ecx = c.esp + 0x5Cu;  // 00144693 lea ecx, [esp+0x5C]
            W8(c.esp + 0xB8u, uint8_t(0x6u));  // 00144697 mov byte ptr [esp+0xB8], 0x06
            CallAt(c, 0x0011EB50, 0x001446A4);  // 0014469F call 0x0011EB50
            Push(c, 0x0u);  // 001446A4 push 0x00
            c.ecx = c.esp + 0x64u;  // 001446A6 lea ecx, [esp+0x64]
            Push(c, c.ecx);  // 001446AA push ecx
            c.edx = c.esp + 0x60u;  // 001446AB lea edx, [esp+0x60]
            Push(c, c.edx);  // 001446AF push edx
            Push(c, c.ebp);  // 001446B0 push ebp
            W8(c.esp + 0xC4u, uint8_t(0x7u));  // 001446B1 mov byte ptr [esp+0xC4], 0x07
            CallAt(c, R32(0x9224D0u), 0x001446BF);  // 001446B9 call [0x009224D0]
            c.esp = c.esp + 0x10u;  // 001446BF add esp, 0x10
            c.ecx = c.esp + 0x58u;  // 001446C2 lea ecx, [esp+0x58]
            W8(c.esp + 0xB4u, uint8_t(0x6u));  // 001446C6 mov byte ptr [esp+0xB4], 0x06
            CallAt(c, 0x0011D640, 0x001446D3);  // 001446CE call 0x0011D640
            c.ecx = c.esp + 0x60u;  // 001446D3 lea ecx, [esp+0x60]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 001446D7 mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x001446E4);  // 001446DF call 0x0011D640
        }
        Push(c, c.ebp);  // 001446E4 push ebp
        CallAt(c, 0x0011DB20, 0x001446EA);  // 001446E5 call 0x0011DB20
        c.esi = c.eax;  // 001446EA mov esi, eax
        c.esp = c.esp + 0x4u;  // 001446EC add esp, 0x04
        if (c.esi == 0) {  // 001446F1 jnz 0x001446F8
            c.esi = 0x922E94u;  // 001446F3 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD2u);  // 001446F8 push 0xC0F54BD2
        c.ecx = c.esi;  // 001446FD mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144704);  // 001446FF call 0x0011DB70
        if (c.eax == 0) {  // 00144706 jnz 0x00144722
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00144708 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x6Cu, uint8_t((c.eax & 0xFF)));  // 0014470D mov byte ptr [esp+0x6C], al
            c.ecx = R32(c.esp + 0x6Cu);  // 00144711 mov ecx, [esp+0x6C]
            Push(c, c.ecx);  // 00144715 push ecx
            Push(c, 0xC0F54BD2u);  // 00144716 push 0xC0F54BD2
            c.ecx = c.esi;  // 0014471B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144722);  // 0014471D call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 00144722 mov byte ptr [eax], 0x01
    }
    c.edx = c.esp + 0x10u;  // 00144725 lea edx, [esp+0x10]
    Push(c, 0x824B08u);  // 00144729 push 0x824B08
    Push(c, c.edx);  // 0014472E push edx
    CallAt(c, 0x0011D7C0, 0x00144734);  // 0014472F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144734 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144739 jz 0x0014482E
        Push(c, c.ebp);  // 0014473F push ebp
        CallAt(c, 0x0011DB20, 0x00144745);  // 00144740 call 0x0011DB20
        c.esi = c.eax;  // 00144745 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144747 add esp, 0x04
        if (c.esi == 0) {  // 0014474C jnz 0x00144753
            c.esi = 0x922E94u;  // 0014474E mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD3u);  // 00144753 push 0xC0F54BD3
        c.ecx = c.esi;  // 00144758 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0014475F);  // 0014475A call 0x0011DB70
        if (c.eax == 0) {  // 00144761 jnz 0x00144783
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00144763 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x8Cu, uint8_t((c.eax & 0xFF)));  // 00144768 mov byte ptr [esp+0x8C], al
            c.ecx = R32(c.esp + 0x8Cu);  // 0014476F mov ecx, [esp+0x8C]
            Push(c, c.ecx);  // 00144776 push ecx
            Push(c, 0xC0F54BD3u);  // 00144777 push 0xC0F54BD3
            c.ecx = c.esi;  // 0014477C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144783);  // 0014477E call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) == 0x0u) {  // 00144786 jnz 0x001447EC
            Push(c, 0x824AFCu);  // 00144788 push 0x824AFC
            c.ecx = c.esp + 0x30u;  // 0014478D lea ecx, [esp+0x30]
            CallAt(c, 0x0011EB50, 0x00144796);  // 00144791 call 0x0011EB50
            Push(c, 0x824860u);  // 00144796 push 0x824860
            c.ecx = c.esp + 0x48u;  // 0014479B lea ecx, [esp+0x48]
            W8(c.esp + 0xB8u, uint8_t(0x8u));  // 0014479F mov byte ptr [esp+0xB8], 0x08
            CallAt(c, 0x0011EB50, 0x001447AC);  // 001447A7 call 0x0011EB50
            Push(c, 0x0u);  // 001447AC push 0x00
            c.edx = c.esp + 0x30u;  // 001447AE lea edx, [esp+0x30]
            Push(c, c.edx);  // 001447B2 push edx
            c.eax = c.esp + 0x4Cu;  // 001447B3 lea eax, [esp+0x4C]
            Push(c, c.eax);  // 001447B7 push eax
            Push(c, c.ebp);  // 001447B8 push ebp
            W8(c.esp + 0xC4u, uint8_t(0x9u));  // 001447B9 mov byte ptr [esp+0xC4], 0x09
            CallAt(c, R32(0x9224D0u), 0x001447C7);  // 001447C1 call [0x009224D0]
            c.esp = c.esp + 0x10u;  // 001447C7 add esp, 0x10
            c.ecx = c.esp + 0x44u;  // 001447CA lea ecx, [esp+0x44]
            W8(c.esp + 0xB4u, uint8_t(0x8u));  // 001447CE mov byte ptr [esp+0xB4], 0x08
            CallAt(c, 0x0011D640, 0x001447DB);  // 001447D6 call 0x0011D640
            c.ecx = c.esp + 0x2Cu;  // 001447DB lea ecx, [esp+0x2C]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 001447DF mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x001447EC);  // 001447E7 call 0x0011D640
        }
        Push(c, c.ebp);  // 001447EC push ebp
        CallAt(c, 0x0011DB20, 0x001447F2);  // 001447ED call 0x0011DB20
        c.esi = c.eax;  // 001447F2 mov esi, eax
        c.esp = c.esp + 0x4u;  // 001447F4 add esp, 0x04
        if (c.esi == 0) {  // 001447F9 jnz 0x00144800
            c.esi = 0x922E94u;  // 001447FB mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD3u);  // 00144800 push 0xC0F54BD3
        c.ecx = c.esi;  // 00144805 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0014480C);  // 00144807 call 0x0011DB70
        if (c.eax == 0) {  // 0014480E jnz 0x0014482B
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00144810 mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x74u, uint8_t((c.ecx & 0xFF)));  // 00144816 mov byte ptr [esp+0x74], cl
            c.edx = R32(c.esp + 0x74u);  // 0014481A mov edx, [esp+0x74]
            Push(c, c.edx);  // 0014481E push edx
            Push(c, 0xC0F54BD3u);  // 0014481F push 0xC0F54BD3
            c.ecx = c.esi;  // 00144824 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0014482B);  // 00144826 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 0014482B mov byte ptr [eax], 0x01
    }
    c.eax = c.esp + 0x10u;  // 0014482E lea eax, [esp+0x10]
    Push(c, 0x824AF0u);  // 00144832 push 0x824AF0
    Push(c, c.eax);  // 00144837 push eax
    CallAt(c, 0x0011D7C0, 0x0014483D);  // 00144838 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014483D add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144842 jz 0x00144938
        Push(c, c.ebp);  // 00144848 push ebp
        CallAt(c, 0x0011DB20, 0x0014484E);  // 00144849 call 0x0011DB20
        c.esi = c.eax;  // 0014484E mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144850 add esp, 0x04
        if (c.esi == 0) {  // 00144855 jnz 0x0014485C
            c.esi = 0x922E94u;  // 00144857 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD4u);  // 0014485C push 0xC0F54BD4
        c.ecx = c.esi;  // 00144861 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144868);  // 00144863 call 0x0011DB70
        if (c.eax == 0) {  // 0014486A jnz 0x0014488D
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0014486C mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x9Cu, uint8_t((c.ecx & 0xFF)));  // 00144872 mov byte ptr [esp+0x9C], cl
            c.edx = R32(c.esp + 0x9Cu);  // 00144879 mov edx, [esp+0x9C]
            Push(c, c.edx);  // 00144880 push edx
            Push(c, 0xC0F54BD4u);  // 00144881 push 0xC0F54BD4
            c.ecx = c.esi;  // 00144886 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0014488D);  // 00144888 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) == 0x0u) {  // 00144890 jnz 0x001448F6
            Push(c, 0x824AE4u);  // 00144892 push 0x824AE4
            c.ecx = c.esp + 0x38u;  // 00144897 lea ecx, [esp+0x38]
            CallAt(c, 0x0011EB50, 0x001448A0);  // 0014489B call 0x0011EB50
            Push(c, 0x824860u);  // 001448A0 push 0x824860
            c.ecx = c.esp + 0x58u;  // 001448A5 lea ecx, [esp+0x58]
            W8(c.esp + 0xB8u, uint8_t(0xAu));  // 001448A9 mov byte ptr [esp+0xB8], 0x0A
            CallAt(c, 0x0011EB50, 0x001448B6);  // 001448B1 call 0x0011EB50
            Push(c, 0x0u);  // 001448B6 push 0x00
            c.eax = c.esp + 0x38u;  // 001448B8 lea eax, [esp+0x38]
            Push(c, c.eax);  // 001448BC push eax
            c.ecx = c.esp + 0x5Cu;  // 001448BD lea ecx, [esp+0x5C]
            Push(c, c.ecx);  // 001448C1 push ecx
            Push(c, c.ebp);  // 001448C2 push ebp
            W8(c.esp + 0xC4u, uint8_t(0xBu));  // 001448C3 mov byte ptr [esp+0xC4], 0x0B
            CallAt(c, R32(0x9224D0u), 0x001448D1);  // 001448CB call [0x009224D0]
            c.esp = c.esp + 0x10u;  // 001448D1 add esp, 0x10
            c.ecx = c.esp + 0x54u;  // 001448D4 lea ecx, [esp+0x54]
            W8(c.esp + 0xB4u, uint8_t(0xAu));  // 001448D8 mov byte ptr [esp+0xB4], 0x0A
            CallAt(c, 0x0011D640, 0x001448E5);  // 001448E0 call 0x0011D640
            c.ecx = c.esp + 0x34u;  // 001448E5 lea ecx, [esp+0x34]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 001448E9 mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x001448F6);  // 001448F1 call 0x0011D640
        }
        Push(c, c.ebp);  // 001448F6 push ebp
        CallAt(c, 0x0011DB20, 0x001448FC);  // 001448F7 call 0x0011DB20
        c.esi = c.eax;  // 001448FC mov esi, eax
        c.esp = c.esp + 0x4u;  // 001448FE add esp, 0x04
        if (c.esi == 0) {  // 00144903 jnz 0x0014490A
            c.esi = 0x922E94u;  // 00144905 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD4u);  // 0014490A push 0xC0F54BD4
        c.ecx = c.esi;  // 0014490F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144916);  // 00144911 call 0x0011DB70
        if (c.eax == 0) {  // 00144918 jnz 0x00144935
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0014491A mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x7Cu, uint8_t((c.edx & 0xFF)));  // 00144920 mov byte ptr [esp+0x7C], dl
            c.eax = R32(c.esp + 0x7Cu);  // 00144924 mov eax, [esp+0x7C]
            Push(c, c.eax);  // 00144928 push eax
            Push(c, 0xC0F54BD4u);  // 00144929 push 0xC0F54BD4
            c.ecx = c.esi;  // 0014492E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144935);  // 00144930 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x1u));  // 00144935 mov byte ptr [eax], 0x01
    }
    c.ecx = c.esp + 0x10u;  // 00144938 lea ecx, [esp+0x10]
    Push(c, 0x824AD8u);  // 0014493C push 0x824AD8
    Push(c, c.ecx);  // 00144941 push ecx
    CallAt(c, 0x0011D7C0, 0x00144947);  // 00144942 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144947 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0014494C jz 0x00144A45
        Push(c, c.ebp);  // 00144952 push ebp
        CallAt(c, 0x0011DB20, 0x00144958);  // 00144953 call 0x0011DB20
        c.esi = c.eax;  // 00144958 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0014495A add esp, 0x04
        if (c.esi == 0) {  // 0014495F jnz 0x00144966
            c.esi = 0x922E94u;  // 00144961 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD1u);  // 00144966 push 0xC0F54BD1
        c.ecx = c.esi;  // 0014496B mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144972);  // 0014496D call 0x0011DB70
        if (c.eax == 0) {  // 00144974 jnz 0x00144997
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00144976 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x94u, uint8_t((c.edx & 0xFF)));  // 0014497C mov byte ptr [esp+0x94], dl
            c.eax = R32(c.esp + 0x94u);  // 00144983 mov eax, [esp+0x94]
            Push(c, c.eax);  // 0014498A push eax
            Push(c, 0xC0F54BD1u);  // 0014498B push 0xC0F54BD1
            c.ecx = c.esi;  // 00144990 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144997);  // 00144992 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) != 0x0u) {  // 0014499A jz 0x001449FE
            Push(c, 0x824B2Cu);  // 0014499C push 0x824B2C
            c.ecx = c.esp + 0x24u;  // 001449A1 lea ecx, [esp+0x24]
            CallAt(c, 0x0011EB50, 0x001449AA);  // 001449A5 call 0x0011EB50
            Push(c, 0x824860u);  // 001449AA push 0x824860
            c.ecx = c.esp + 0x50u;  // 001449AF lea ecx, [esp+0x50]
            W8(c.esp + 0xB8u, uint8_t(0xCu));  // 001449B3 mov byte ptr [esp+0xB8], 0x0C
            CallAt(c, 0x0011EB50, 0x001449C0);  // 001449BB call 0x0011EB50
            c.ecx = c.esp + 0x20u;  // 001449C0 lea ecx, [esp+0x20]
            Push(c, c.ecx);  // 001449C4 push ecx
            c.edx = c.esp + 0x50u;  // 001449C5 lea edx, [esp+0x50]
            Push(c, c.edx);  // 001449C9 push edx
            Push(c, c.ebp);  // 001449CA push ebp
            W8(c.esp + 0xC0u, uint8_t(0xDu));  // 001449CB mov byte ptr [esp+0xC0], 0x0D
            CallAt(c, R32(0x9224D8u), 0x001449D9);  // 001449D3 call [0x009224D8]
            c.esp = c.esp + 0xCu;  // 001449D9 add esp, 0x0C
            c.ecx = c.esp + 0x4Cu;  // 001449DC lea ecx, [esp+0x4C]
            W8(c.esp + 0xB4u, uint8_t(0xCu));  // 001449E0 mov byte ptr [esp+0xB4], 0x0C
            CallAt(c, 0x0011D640, 0x001449ED);  // 001449E8 call 0x0011D640
            c.ecx = c.esp + 0x20u;  // 001449ED lea ecx, [esp+0x20]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 001449F1 mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x001449FE);  // 001449F9 call 0x0011D640
        }
        Push(c, c.ebp);  // 001449FE push ebp
        CallAt(c, 0x0011DB20, 0x00144A04);  // 001449FF call 0x0011DB20
        c.esi = c.eax;  // 00144A04 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144A06 add esp, 0x04
        if (c.esi == 0) {  // 00144A0B jnz 0x00144A12
            c.esi = 0x922E94u;  // 00144A0D mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD1u);  // 00144A12 push 0xC0F54BD1
        c.ecx = c.esi;  // 00144A17 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144A1E);  // 00144A19 call 0x0011DB70
        if (c.eax == 0) {  // 00144A20 jnz 0x00144A42
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00144A22 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x84u, uint8_t((c.eax & 0xFF)));  // 00144A27 mov byte ptr [esp+0x84], al
            c.ecx = R32(c.esp + 0x84u);  // 00144A2E mov ecx, [esp+0x84]
            Push(c, c.ecx);  // 00144A35 push ecx
            Push(c, 0xC0F54BD1u);  // 00144A36 push 0xC0F54BD1
            c.ecx = c.esi;  // 00144A3B mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144A42);  // 00144A3D call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00144A42 mov byte ptr [eax], 0x00
    }
    c.edx = c.esp + 0x10u;  // 00144A45 lea edx, [esp+0x10]
    Push(c, 0x824ACCu);  // 00144A49 push 0x824ACC
    Push(c, c.edx);  // 00144A4E push edx
    CallAt(c, 0x0011D7C0, 0x00144A54);  // 00144A4F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144A54 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144A59 jz 0x00144B4C
        Push(c, c.ebp);  // 00144A5F push ebp
        CallAt(c, 0x0011DB20, 0x00144A65);  // 00144A60 call 0x0011DB20
        c.esi = c.eax;  // 00144A65 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144A67 add esp, 0x04
        if (c.esi == 0) {  // 00144A6C jnz 0x00144A73
            c.esi = 0x922E94u;  // 00144A6E mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD2u);  // 00144A73 push 0xC0F54BD2
        c.ecx = c.esi;  // 00144A78 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144A7F);  // 00144A7A call 0x0011DB70
        if (c.eax == 0) {  // 00144A81 jnz 0x00144AA3
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00144A83 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0xA4u, uint8_t((c.eax & 0xFF)));  // 00144A88 mov byte ptr [esp+0xA4], al
            c.ecx = R32(c.esp + 0xA4u);  // 00144A8F mov ecx, [esp+0xA4]
            Push(c, c.ecx);  // 00144A96 push ecx
            Push(c, 0xC0F54BD2u);  // 00144A97 push 0xC0F54BD2
            c.ecx = c.esi;  // 00144A9C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144AA3);  // 00144A9E call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) != 0x0u) {  // 00144AA6 jz 0x00144B0A
            Push(c, 0x824B14u);  // 00144AA8 push 0x824B14
            c.ecx = c.esp + 0x28u;  // 00144AAD lea ecx, [esp+0x28]
            CallAt(c, 0x0011EB50, 0x00144AB6);  // 00144AB1 call 0x0011EB50
            Push(c, 0x824860u);  // 00144AB6 push 0x824860
            c.ecx = c.esp + 0x60u;  // 00144ABB lea ecx, [esp+0x60]
            W8(c.esp + 0xB8u, uint8_t(0xEu));  // 00144ABF mov byte ptr [esp+0xB8], 0x0E
            CallAt(c, 0x0011EB50, 0x00144ACC);  // 00144AC7 call 0x0011EB50
            c.edx = c.esp + 0x24u;  // 00144ACC lea edx, [esp+0x24]
            Push(c, c.edx);  // 00144AD0 push edx
            c.eax = c.esp + 0x60u;  // 00144AD1 lea eax, [esp+0x60]
            Push(c, c.eax);  // 00144AD5 push eax
            Push(c, c.ebp);  // 00144AD6 push ebp
            W8(c.esp + 0xC0u, uint8_t(0xFu));  // 00144AD7 mov byte ptr [esp+0xC0], 0x0F
            CallAt(c, R32(0x9224D8u), 0x00144AE5);  // 00144ADF call [0x009224D8]
            c.esp = c.esp + 0xCu;  // 00144AE5 add esp, 0x0C
            c.ecx = c.esp + 0x5Cu;  // 00144AE8 lea ecx, [esp+0x5C]
            W8(c.esp + 0xB4u, uint8_t(0xEu));  // 00144AEC mov byte ptr [esp+0xB4], 0x0E
            CallAt(c, 0x0011D640, 0x00144AF9);  // 00144AF4 call 0x0011D640
            c.ecx = c.esp + 0x24u;  // 00144AF9 lea ecx, [esp+0x24]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00144AFD mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x00144B0A);  // 00144B05 call 0x0011D640
        }
        Push(c, c.ebp);  // 00144B0A push ebp
        CallAt(c, 0x0011DB20, 0x00144B10);  // 00144B0B call 0x0011DB20
        c.esi = c.eax;  // 00144B10 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144B12 add esp, 0x04
        if (c.esi == 0) {  // 00144B17 jnz 0x00144B1E
            c.esi = 0x922E94u;  // 00144B19 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD2u);  // 00144B1E push 0xC0F54BD2
        c.ecx = c.esi;  // 00144B23 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144B2A);  // 00144B25 call 0x0011DB70
        if (c.eax == 0) {  // 00144B2C jnz 0x00144B49
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00144B2E mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x68u, uint8_t((c.ecx & 0xFF)));  // 00144B34 mov byte ptr [esp+0x68], cl
            c.edx = R32(c.esp + 0x68u);  // 00144B38 mov edx, [esp+0x68]
            Push(c, c.edx);  // 00144B3C push edx
            Push(c, 0xC0F54BD2u);  // 00144B3D push 0xC0F54BD2
            c.ecx = c.esi;  // 00144B42 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144B49);  // 00144B44 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00144B49 mov byte ptr [eax], 0x00
    }
    c.eax = c.esp + 0x10u;  // 00144B4C lea eax, [esp+0x10]
    Push(c, 0x824AC0u);  // 00144B50 push 0x824AC0
    Push(c, c.eax);  // 00144B55 push eax
    CallAt(c, 0x0011D7C0, 0x00144B5B);  // 00144B56 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144B5B add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144B60 jz 0x00144C4E
        Push(c, c.ebp);  // 00144B66 push ebp
        CallAt(c, 0x0011DB20, 0x00144B6C);  // 00144B67 call 0x0011DB20
        c.esi = c.eax;  // 00144B6C mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144B6E add esp, 0x04
        if (c.esi == 0) {  // 00144B73 jnz 0x00144B7A
            c.esi = 0x922E94u;  // 00144B75 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD3u);  // 00144B7A push 0xC0F54BD3
        c.ecx = c.esi;  // 00144B7F mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144B86);  // 00144B81 call 0x0011DB70
        if (c.eax == 0) {  // 00144B88 jnz 0x00144BA5
            SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00144B8A mov cl, byte ptr [0x00922ED0]
            W8(c.esp + 0x70u, uint8_t((c.ecx & 0xFF)));  // 00144B90 mov byte ptr [esp+0x70], cl
            c.edx = R32(c.esp + 0x70u);  // 00144B94 mov edx, [esp+0x70]
            Push(c, c.edx);  // 00144B98 push edx
            Push(c, 0xC0F54BD3u);  // 00144B99 push 0xC0F54BD3
            c.ecx = c.esi;  // 00144B9E mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144BA5);  // 00144BA0 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) != 0x0u) {  // 00144BA8 jz 0x00144C0C
            Push(c, 0x824AFCu);  // 00144BAA push 0x824AFC
            c.ecx = c.esp + 0x34u;  // 00144BAF lea ecx, [esp+0x34]
            CallAt(c, 0x0011EB50, 0x00144BB8);  // 00144BB3 call 0x0011EB50
            Push(c, 0x824860u);  // 00144BB8 push 0x824860
            c.ecx = c.esp + 0x2Cu;  // 00144BBD lea ecx, [esp+0x2C]
            W8(c.esp + 0xB8u, uint8_t(0x10u));  // 00144BC1 mov byte ptr [esp+0xB8], 0x10
            CallAt(c, 0x0011EB50, 0x00144BCE);  // 00144BC9 call 0x0011EB50
            c.eax = c.esp + 0x30u;  // 00144BCE lea eax, [esp+0x30]
            Push(c, c.eax);  // 00144BD2 push eax
            c.ecx = c.esp + 0x2Cu;  // 00144BD3 lea ecx, [esp+0x2C]
            Push(c, c.ecx);  // 00144BD7 push ecx
            Push(c, c.ebp);  // 00144BD8 push ebp
            W8(c.esp + 0xC0u, uint8_t(0x11u));  // 00144BD9 mov byte ptr [esp+0xC0], 0x11
            CallAt(c, R32(0x9224D8u), 0x00144BE7);  // 00144BE1 call [0x009224D8]
            c.esp = c.esp + 0xCu;  // 00144BE7 add esp, 0x0C
            c.ecx = c.esp + 0x28u;  // 00144BEA lea ecx, [esp+0x28]
            W8(c.esp + 0xB4u, uint8_t(0x10u));  // 00144BEE mov byte ptr [esp+0xB4], 0x10
            CallAt(c, 0x0011D640, 0x00144BFB);  // 00144BF6 call 0x0011D640
            c.ecx = c.esp + 0x30u;  // 00144BFB lea ecx, [esp+0x30]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00144BFF mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x00144C0C);  // 00144C07 call 0x0011D640
        }
        Push(c, c.ebp);  // 00144C0C push ebp
        CallAt(c, 0x0011DB20, 0x00144C12);  // 00144C0D call 0x0011DB20
        c.esi = c.eax;  // 00144C12 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144C14 add esp, 0x04
        if (c.esi == 0) {  // 00144C19 jnz 0x00144C20
            c.esi = 0x922E94u;  // 00144C1B mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD3u);  // 00144C20 push 0xC0F54BD3
        c.ecx = c.esi;  // 00144C25 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144C2C);  // 00144C27 call 0x0011DB70
        if (c.eax == 0) {  // 00144C2E jnz 0x00144C4B
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00144C30 mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x78u, uint8_t((c.edx & 0xFF)));  // 00144C36 mov byte ptr [esp+0x78], dl
            c.eax = R32(c.esp + 0x78u);  // 00144C3A mov eax, [esp+0x78]
            Push(c, c.eax);  // 00144C3E push eax
            Push(c, 0xC0F54BD3u);  // 00144C3F push 0xC0F54BD3
            c.ecx = c.esi;  // 00144C44 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144C4B);  // 00144C46 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00144C4B mov byte ptr [eax], 0x00
    }
    c.ecx = c.esp + 0x10u;  // 00144C4E lea ecx, [esp+0x10]
    Push(c, 0x824AB4u);  // 00144C52 push 0x824AB4
    Push(c, c.ecx);  // 00144C57 push ecx
    CallAt(c, 0x0011D7C0, 0x00144C5D);  // 00144C58 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144C5D add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144C62 jz 0x00144D5B
        Push(c, c.ebp);  // 00144C68 push ebp
        CallAt(c, 0x0011DB20, 0x00144C6E);  // 00144C69 call 0x0011DB20
        c.esi = c.eax;  // 00144C6E mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144C70 add esp, 0x04
        if (c.esi == 0) {  // 00144C75 jnz 0x00144C7C
            c.esi = 0x922E94u;  // 00144C77 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD4u);  // 00144C7C push 0xC0F54BD4
        c.ecx = c.esi;  // 00144C81 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144C88);  // 00144C83 call 0x0011DB70
        if (c.eax == 0) {  // 00144C8A jnz 0x00144CAD
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00144C8C mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x80u, uint8_t((c.edx & 0xFF)));  // 00144C92 mov byte ptr [esp+0x80], dl
            c.eax = R32(c.esp + 0x80u);  // 00144C99 mov eax, [esp+0x80]
            Push(c, c.eax);  // 00144CA0 push eax
            Push(c, 0xC0F54BD4u);  // 00144CA1 push 0xC0F54BD4
            c.ecx = c.esi;  // 00144CA6 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144CAD);  // 00144CA8 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) != 0x0u) {  // 00144CB0 jz 0x00144D14
            Push(c, 0x824AE4u);  // 00144CB2 push 0x824AE4
            c.ecx = c.esp + 0x44u;  // 00144CB7 lea ecx, [esp+0x44]
            CallAt(c, 0x0011EB50, 0x00144CC0);  // 00144CBB call 0x0011EB50
            Push(c, 0x824860u);  // 00144CC0 push 0x824860
            c.ecx = c.esp + 0x3Cu;  // 00144CC5 lea ecx, [esp+0x3C]
            W8(c.esp + 0xB8u, uint8_t(0x12u));  // 00144CC9 mov byte ptr [esp+0xB8], 0x12
            CallAt(c, 0x0011EB50, 0x00144CD6);  // 00144CD1 call 0x0011EB50
            c.ecx = c.esp + 0x40u;  // 00144CD6 lea ecx, [esp+0x40]
            Push(c, c.ecx);  // 00144CDA push ecx
            c.edx = c.esp + 0x3Cu;  // 00144CDB lea edx, [esp+0x3C]
            Push(c, c.edx);  // 00144CDF push edx
            Push(c, c.ebp);  // 00144CE0 push ebp
            W8(c.esp + 0xC0u, uint8_t(0x13u));  // 00144CE1 mov byte ptr [esp+0xC0], 0x13
            CallAt(c, R32(0x9224D8u), 0x00144CEF);  // 00144CE9 call [0x009224D8]
            c.esp = c.esp + 0xCu;  // 00144CEF add esp, 0x0C
            c.ecx = c.esp + 0x38u;  // 00144CF2 lea ecx, [esp+0x38]
            W8(c.esp + 0xB4u, uint8_t(0x12u));  // 00144CF6 mov byte ptr [esp+0xB4], 0x12
            CallAt(c, 0x0011D640, 0x00144D03);  // 00144CFE call 0x0011D640
            c.ecx = c.esp + 0x40u;  // 00144D03 lea ecx, [esp+0x40]
            W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00144D07 mov byte ptr [esp+0xB4], 0x03
            CallAt(c, 0x0011D640, 0x00144D14);  // 00144D0F call 0x0011D640
        }
        Push(c, c.ebp);  // 00144D14 push ebp
        CallAt(c, 0x0011DB20, 0x00144D1A);  // 00144D15 call 0x0011DB20
        c.esi = c.eax;  // 00144D1A mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144D1C add esp, 0x04
        if (c.esi == 0) {  // 00144D21 jnz 0x00144D28
            c.esi = 0x922E94u;  // 00144D23 mov esi, 0x922E94
        }
        Push(c, 0xC0F54BD4u);  // 00144D28 push 0xC0F54BD4
        c.ecx = c.esi;  // 00144D2D mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144D34);  // 00144D2F call 0x0011DB70
        if (c.eax == 0) {  // 00144D36 jnz 0x00144D58
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00144D38 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x88u, uint8_t((c.eax & 0xFF)));  // 00144D3D mov byte ptr [esp+0x88], al
            c.ecx = R32(c.esp + 0x88u);  // 00144D44 mov ecx, [esp+0x88]
            Push(c, c.ecx);  // 00144D4B push ecx
            Push(c, 0xC0F54BD4u);  // 00144D4C push 0xC0F54BD4
            c.ecx = c.esi;  // 00144D51 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144D58);  // 00144D53 call 0x0011EA10
        }
        W8(c.eax, uint8_t(0x0u));  // 00144D58 mov byte ptr [eax], 0x00
    }
    c.edx = c.esp + 0x10u;  // 00144D5B lea edx, [esp+0x10]
    Push(c, 0x824AACu);  // 00144D5F push 0x824AAC
    Push(c, c.edx);  // 00144D64 push edx
    SetLow8(c.ebx, 0u);  // 00144D65 xor bl, bl
    CallAt(c, 0x0011D7C0, 0x00144D6C);  // 00144D67 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144D6C add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144D71 jz 0x00144D75
        SetLow8(c.ebx, 0x1u);  // 00144D73 mov bl, 0x01
    }
    c.eax = c.esp + 0x10u;  // 00144D75 lea eax, [esp+0x10]
    Push(c, 0x824AA4u);  // 00144D79 push 0x824AA4
    Push(c, c.eax);  // 00144D7E push eax
    CallAt(c, 0x0011D7C0, 0x00144D84);  // 00144D7F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00144D84 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 00144D89 jz 0x00144D8D
        SetLow8(c.ebx, 0x1u);  // 00144D8B mov bl, 0x01
    }
    c.eax = R32(c.esp + 0xC8u);  // 00144D8D mov eax, [esp+0xC8]
    if (c.eax != 0) {  // 00144D96 jz 0x00144DB5
        c.ecx = c.esp + 0xC8u;  // 00144D98 lea ecx, [esp+0xC8]
        Push(c, 0x824B4Cu);  // 00144D9F push 0x824B4C
        Push(c, c.ecx);  // 00144DA4 push ecx
        CallAt(c, 0x0011D7C0, 0x00144DAA);  // 00144DA5 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00144DAA add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001444A1;  // 00144DAF jnz 0x001444A1
    }
    if ((c.ebx & 0xFF) != 0) {  // 00144DB7 jz 0x00144ECB
        CallAt(c, R32(0x9223C4u), 0x00144DC3);  // 00144DBD call [0x009223C4]
        Push(c, c.ebp);  // 00144DC3 push ebp
        c.edi = c.eax + 0x258u;  // 00144DC4 lea edi, [eax+0x258]
        CallAt(c, 0x0011DB20, 0x00144DCF);  // 00144DCA call 0x0011DB20
        c.esi = c.eax;  // 00144DCF mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144DD1 add esp, 0x04
        if (c.esi == 0) {  // 00144DD6 jnz 0x00144DDD
            c.esi = 0x922E94u;  // 00144DD8 mov esi, 0x922E94
        }
        Push(c, 0x872C50BFu);  // 00144DDD push 0x872C50BF
        c.ecx = c.esi;  // 00144DE2 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144DE9);  // 00144DE4 call 0x0011DB70
        if (c.eax == 0) {  // 00144DEB jnz 0x00144DFF
            c.eax = R32(0x922EC0u);  // 00144DED mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00144DF2 push eax
            Push(c, 0x872C50BFu);  // 00144DF3 push 0x872C50BF
            c.ecx = c.esi;  // 00144DF8 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144DFF);  // 00144DFA call 0x0011EA10
        }
        Push(c, c.ebp);  // 00144DFF push ebp
        W32(c.eax, c.edi);  // 00144E00 mov [eax], edi
        CallAt(c, 0x0011DB20, 0x00144E07);  // 00144E02 call 0x0011DB20
        c.esi = c.eax;  // 00144E07 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144E09 add esp, 0x04
        if (c.esi == 0) {  // 00144E0E jnz 0x00144E15
            c.esi = 0x922E94u;  // 00144E10 mov esi, 0x922E94
        }
        Push(c, 0x34314719u);  // 00144E15 push 0x34314719
        c.ecx = c.esi;  // 00144E1A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144E21);  // 00144E1C call 0x0011DB70
        if (c.eax == 0) {  // 00144E23 jnz 0x00144E3F
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00144E25 mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 00144E2A mov byte ptr [esp+0x1C], al
            c.ecx = R32(c.esp + 0x1Cu);  // 00144E2E mov ecx, [esp+0x1C]
            Push(c, c.ecx);  // 00144E32 push ecx
            Push(c, 0x34314719u);  // 00144E33 push 0x34314719
            c.ecx = c.esi;  // 00144E38 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144E3F);  // 00144E3A call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) != 0x0u) goto loc_001444A1;  // 00144E42 jnz 0x001444A1
        Push(c, c.ebp);  // 00144E48 push ebp
        CallAt(c, 0x0011DB20, 0x00144E4E);  // 00144E49 call 0x0011DB20
        c.esi = c.eax;  // 00144E4E mov esi, eax
        c.esp = c.esp + 0x4u;  // 00144E50 add esp, 0x04
        if (c.esi == 0) {  // 00144E55 jnz 0x00144E5C
            c.esi = 0x922E94u;  // 00144E57 mov esi, 0x922E94
        }
        Push(c, 0x34314719u);  // 00144E5C push 0x34314719
        c.ecx = c.esi;  // 00144E61 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00144E68);  // 00144E63 call 0x0011DB70
        if (c.eax == 0) {  // 00144E6A jnz 0x00144E87
            SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00144E6C mov dl, byte ptr [0x00922ED0]
            W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 00144E72 mov byte ptr [esp+0x14], dl
            c.eax = R32(c.esp + 0x14u);  // 00144E76 mov eax, [esp+0x14]
            Push(c, c.eax);  // 00144E7A push eax
            Push(c, 0x34314719u);  // 00144E7B push 0x34314719
            c.ecx = c.esi;  // 00144E80 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00144E87);  // 00144E82 call 0x0011EA10
        }
        Push(c, 0x824A94u);  // 00144E87 push 0x824A94
        c.ecx = c.esp + 0x1Cu;  // 00144E8C lea ecx, [esp+0x1C]
        W8(c.eax, uint8_t(0x1u));  // 00144E90 mov byte ptr [eax], 0x01
        CallAt(c, 0x0011EB50, 0x00144E98);  // 00144E93 call 0x0011EB50
        Push(c, 0x0u);  // 00144E98 push 0x00
        Push(c, 0x0u);  // 00144E9A push 0x00
        Push(c, 0x0u);  // 00144E9C push 0x00
        c.ecx = c.esp + 0x24u;  // 00144E9E lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00144EA2 push ecx
        Push(c, c.ebp);  // 00144EA3 push ebp
        W8(c.esp + 0xC8u, uint8_t(0x15u));  // 00144EA4 mov byte ptr [esp+0xC8], 0x15
        CallAt(c, R32(0x9221DCu), 0x00144EB2);  // 00144EAC call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00144EB2 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 00144EB5 lea ecx, [esp+0x18]
        W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00144EB9 mov byte ptr [esp+0xB4], 0x03
        CallAt(c, 0x0011D640, 0x00144EC6);  // 00144EC1 call 0x0011D640
        goto loc_001444A1;  // 00144EC6 jmp 0x001444A1
    }
    Push(c, c.ebp);  // 00144ECB push ebp
    CallAt(c, 0x0011DB20, 0x00144ED1);  // 00144ECC call 0x0011DB20
    c.edi = c.eax;  // 00144ED1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00144ED3 add esp, 0x04
    if (c.edi == 0) {  // 00144ED8 jnz 0x00144EDF
        c.edi = 0x922E94u;  // 00144EDA mov edi, 0x922E94
    }
    Push(c, 0x872C50BFu);  // 00144EDF push 0x872C50BF
    c.ecx = c.edi;  // 00144EE4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00144EEB);  // 00144EE6 call 0x0011DB70
    c.esi = c.eax;  // 00144EEB mov esi, eax
    if (c.esi == 0) {  // 00144EEF jnz 0x00144F05
        c.eax = R32(0x922EC0u);  // 00144EF1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00144EF6 push eax
        Push(c, 0x872C50BFu);  // 00144EF7 push 0x872C50BF
        c.ecx = c.edi;  // 00144EFC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00144F03);  // 00144EFE call 0x0011EA10
        c.esi = c.eax;  // 00144F03 mov esi, eax
    }
    CallAt(c, R32(0x9223C4u), 0x00144F0B);  // 00144F05 call [0x009223C4]
    c.esi = R32(c.esi);  // 00144F0B mov esi, [esi]
    c.edx = 0u;  // 00144F0D xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00144F11 setnle dl
    c.eax = c.edx;  // 00144F14 mov eax, edx
    if (c.eax == 0) goto loc_001444A1;  // 00144F18 jz 0x001444A1
    Push(c, 0x824A80u);  // 00144F1E push 0x824A80
    c.ecx = c.esp + 0x4Cu;  // 00144F23 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x00144F2C);  // 00144F27 call 0x0011EB50
    Push(c, 0x0u);  // 00144F2C push 0x00
    Push(c, 0x0u);  // 00144F2E push 0x00
    Push(c, 0x0u);  // 00144F30 push 0x00
    c.eax = c.esp + 0x54u;  // 00144F32 lea eax, [esp+0x54]
    Push(c, c.eax);  // 00144F36 push eax
    Push(c, c.ebp);  // 00144F37 push ebp
    W8(c.esp + 0xC8u, uint8_t(0x14u));  // 00144F38 mov byte ptr [esp+0xC8], 0x14
    CallAt(c, R32(0x9221DCu), 0x00144F46);  // 00144F40 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00144F46 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 00144F49 lea ecx, [esp+0x48]
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 00144F4D mov byte ptr [esp+0xB4], 0x03
    CallAt(c, 0x0011D640, 0x00144F5A);  // 00144F55 call 0x0011D640
    Push(c, c.ebp);  // 00144F5A push ebp
    CallAt(c, 0x0011DB20, 0x00144F60);  // 00144F5B call 0x0011DB20
    c.esi = c.eax;  // 00144F60 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00144F62 add esp, 0x04
    if (c.esi == 0) {  // 00144F67 jnz 0x00144F6E
        c.esi = 0x922E94u;  // 00144F69 mov esi, 0x922E94
    }
    Push(c, 0x34314719u);  // 00144F6E push 0x34314719
    c.ecx = c.esi;  // 00144F73 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00144F7A);  // 00144F75 call 0x0011DB70
    if (c.eax == 0) {  // 00144F7C jnz 0x00144F9F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00144F7E mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x90u, uint8_t((c.ecx & 0xFF)));  // 00144F84 mov byte ptr [esp+0x90], cl
        c.edx = R32(c.esp + 0x90u);  // 00144F8B mov edx, [esp+0x90]
        Push(c, c.edx);  // 00144F92 push edx
        Push(c, 0x34314719u);  // 00144F93 push 0x34314719
        c.ecx = c.esi;  // 00144F98 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00144F9F);  // 00144F9A call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00144F9F mov byte ptr [eax], 0x00
    goto loc_001444A1;  // 00144FA2 jmp 0x001444A1
loc_00144FA7:
    c.ecx = c.esp + 0x10u;  // 00144FA7 lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x1u));  // 00144FAB mov byte ptr [esp+0xB4], 0x01
    CallAt(c, 0x0011D640, 0x00144FB8);  // 00144FB3 call 0x0011D640
    c.ecx = c.esp + 0xC0u;  // 00144FB8 lea ecx, [esp+0xC0]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 00144FBF mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x00144FCC);  // 00144FC7 call 0x0011D640
    c.ecx = c.esp + 0xC8u;  // 00144FCC lea ecx, [esp+0xC8]
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 00144FD3 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00144FE3);  // 00144FDE call 0x0011D640
    c.ecx = R32(c.esp + 0xACu);  // 00144FE3 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 00144FEA pop edi
    c.esi = Pop(c);  // 00144FEB pop esi
    c.ebp = Pop(c);  // 00144FEC pop ebp
    W32(c.fs_base, c.ecx);  // 00144FED mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00144FF4 pop ebx
    c.esp = c.esp + 0xA8u;  // 00144FF5 add esp, 0xA8
    return Ret(c);  // 00144FFB ret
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

// BroScr_FlakGunnerRespawnLoop (00158420): (a flak gun, its settings) a flak gun's crew kept complete: its seats' list looked through each second, the fallen counted, the others told to change places by their notifies, and new ones spawned (BroScr_VehicleSpawnRider)
void BroScr_FlakGunnerRespawnLoop(X86Context& c) {
    c.esp = c.esp - 0x1Cu;  // 00158420 sub esp, 0x1C
    Push(c, c.ebx);  // 00158423 push ebx
    Push(c, c.ebp);  // 00158424 push ebp
    Push(c, c.esi);  // 00158425 push esi
    c.esi = R32(c.esp + 0x2Cu);  // 00158426 mov esi, [esp+0x2C]
    Push(c, c.edi);  // 0015842A push edi
    Push(c, 0x6730AE8u);  // 0015842B push 0x6730AE8
    Push(c, c.esi);  // 00158430 push esi
    CallAt(c, R32(0x922188u), 0x00158437);  // 00158431 call [0x00922188]
    Push(c, 0xCA4175B9u);  // 00158437 push 0xCA4175B9
    Push(c, c.esi);  // 0015843C push esi
    CallAt(c, R32(0x922188u), 0x00158443);  // 0015843D call [0x00922188]
    Push(c, 0xBE7ADE77u);  // 00158443 push 0xBE7ADE77
    Push(c, c.esi);  // 00158448 push esi
    CallAt(c, R32(0x922188u), 0x0015844F);  // 00158449 call [0x00922188]
    c.esp = c.esp + 0x18u;  // 0015844F add esp, 0x18
loc_00158452:
    Push(c, 0x3F800000u);  // 00158452 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0015845C);  // 00158457 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015845C add esp, 0x04
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0015845F mov byte ptr [esp+0x10], 0x01
loc_00158464:
    Push(c, 0x0u);  // 00158464 push 0x00
    CallAt(c, 0x0011E540, 0x0015846B);  // 00158466 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0015846B add esp, 0x04
    c.ebp = 0u;  // 0015846E xor ebp, ebp
    c.esi = 0x1u;  // 00158470 mov esi, 0x01
loc_00158475:
    c.eax = R32(c.esp + 0x30u);  // 00158475 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00158479 push eax
    CallAt(c, 0x0011DB20, 0x0015847F);  // 0015847A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015847F add esp, 0x04
    if (c.eax == 0) {  // 00158484 jnz 0x0015848B
        c.eax = 0x922E94u;  // 00158486 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 0015848B push 0x2CD69A2A
    c.ecx = c.eax;  // 00158490 mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158497);  // 00158492 call 0x0017C660
    c.edi = c.eax;  // 00158497 mov edi, eax
    c.eax = R32(c.edi + 0x8u);  // 00158499 mov eax, [edi+0x08]
    c.ebx = c.esi - 0x1u;  // 0015849C lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 001584A1 jb 0x001584AF
        c.ecx = c.esi + 0x3u;  // 001584A3 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 001584A6 push ecx
        Push(c, c.esi);  // 001584A7 push esi
        c.ecx = c.edi;  // 001584A8 mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x001584AF);  // 001584AA call 0x0017BFB0
    }
    c.eax = R32(c.edi);  // 001584AF mov eax, [edi]
    c.edx = R32(c.eax + c.ebp * 1);  // 001584B1 mov edx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 001584B4 add eax, ebp
    Push(c, c.edx);  // 001584B6 push edx
    CallAt(c, R32(0x922214u), 0x001584BD);  // 001584B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001584BD add esp, 0x04
    if (c.eax == 0) goto loc_0015855B;  // 001584C2 jz 0x0015855B
    c.eax = R32(c.esp + 0x30u);  // 001584C8 mov eax, [esp+0x30]
    Push(c, c.eax);  // 001584CC push eax
    CallAt(c, 0x0011DB20, 0x001584D2);  // 001584CD call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001584D2 add esp, 0x04
    if (c.eax == 0) {  // 001584D7 jnz 0x001584DE
        c.eax = 0x922E94u;  // 001584D9 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 001584DE push 0x2CD69A2A
    c.ecx = c.eax;  // 001584E3 mov ecx, eax
    CallAt(c, 0x0017C660, 0x001584EA);  // 001584E5 call 0x0017C660
    c.edi = c.eax;  // 001584EA mov edi, eax
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 001584EF jb 0x001584FD
        c.ecx = c.esi + 0x3u;  // 001584F1 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 001584F4 push ecx
        Push(c, c.esi);  // 001584F5 push esi
        c.ecx = c.edi;  // 001584F6 mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x001584FD);  // 001584F8 call 0x0017BFB0
    }
    c.eax = R32(c.edi);  // 001584FD mov eax, [edi]
    c.eax = c.eax + c.ebp;  // 001584FF add eax, ebp
    c.eax = R32(c.eax);  // 00158501 mov eax, [eax]
    Push(c, c.eax);  // 00158503 push eax
    CallAt(c, R32(0x922210u), 0x0015850A);  // 00158504 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0015850A add esp, 0x04
    if (c.eax == 0) goto loc_0015855B;  // 0015850F jz 0x0015855B
    c.edx = R32(c.esp + 0x30u);  // 00158511 mov edx, [esp+0x30]
    Push(c, c.edx);  // 00158515 push edx
    CallAt(c, 0x0011DB20, 0x0015851B);  // 00158516 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015851B add esp, 0x04
    if (c.eax == 0) {  // 00158520 jnz 0x00158527
        c.eax = 0x922E94u;  // 00158522 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00158527 push 0x2CD69A2A
    c.ecx = c.eax;  // 0015852C mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158533);  // 0015852E call 0x0017C660
    c.edi = c.eax;  // 00158533 mov edi, eax
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 00158538 jb 0x00158546
        c.eax = c.esi + 0x3u;  // 0015853A lea eax, [esi+0x03]
        Push(c, c.eax);  // 0015853D push eax
        Push(c, c.esi);  // 0015853E push esi
        c.ecx = c.edi;  // 0015853F mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x00158546);  // 00158541 call 0x0017BFB0
    }
    c.eax = R32(c.edi);  // 00158546 mov eax, [edi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00158548 mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 0015854B add eax, ebp
    Push(c, 0x1u);  // 0015854D push 0x01
    Push(c, c.ecx);  // 0015854F push ecx
    CallAt(c, R32(0x922D14u), 0x00158556);  // 00158550 call [0x00922D14]
    c.esp = c.esp + 0x8u;  // 00158556 add esp, 0x08
    goto loc_001585AD;  // 00158559 jmp 0x001585AD
loc_0015855B:
    c.eax = R32(c.esp + 0x30u);  // 0015855B mov eax, [esp+0x30]
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0015855F mov dl, byte ptr [0x00922ED0]
    Push(c, c.eax);  // 00158565 push eax
    W8(c.esp + 0x24u, uint8_t((c.edx & 0xFF)));  // 00158566 mov byte ptr [esp+0x24], dl
    CallAt(c, 0x0011DB20, 0x0015856F);  // 0015856A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015856F add esp, 0x04
    if (c.eax == 0) {  // 00158574 jnz 0x0015857B
        c.eax = 0x922E94u;  // 00158576 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 0015857B push 0x2CD69A2A
    c.ecx = c.eax;  // 00158580 mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158587);  // 00158582 call 0x0017C660
    c.edi = c.eax;  // 00158587 mov edi, eax
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 0015858C jb 0x0015859A
        c.ecx = c.esi + 0x3u;  // 0015858E lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00158591 push ecx
        Push(c, c.esi);  // 00158592 push esi
        c.ecx = c.edi;  // 00158593 mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x0015859A);  // 00158595 call 0x0017BFB0
    }
    c.eax = R32(c.edi);  // 0015859A mov eax, [edi]
    c.edx = R32(c.esp + 0x20u);  // 0015859C mov edx, [esp+0x20]
    c.eax = c.eax + c.ebp;  // 001585A0 add eax, ebp
    c.ecx = 0u;  // 001585A2 xor ecx, ecx
    W32(c.eax, c.ecx);  // 001585A4 mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 001585A6 mov [eax+0x04], edx
    W8(c.esp + 0x10u, uint8_t((c.ecx & 0xFF)));  // 001585A9 mov byte ptr [esp+0x10], cl
loc_001585AD:
    c.esi = c.esi + 1u;  // 001585AD inc esi
    c.ecx = 0u;  // 001585AE xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 001585B0 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x8u;  // 001585B3 add ebp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x3u)) ? 1u : 0u);  // 001585B9 setl cl
    c.eax = c.ecx;  // 001585BC mov eax, ecx
    if (c.eax != 0) goto loc_00158475;  // 001585C0 jnz 0x00158475
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 001585C6 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) goto loc_00158464;  // 001585CC jnz 0x00158464
    c.edi = R32(c.esp + 0x30u);  // 001585D2 mov edi, [esp+0x30]
    Push(c, c.edi);  // 001585D6 push edi
    CallAt(c, 0x0011DB20, 0x001585DC);  // 001585D7 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001585DC add esp, 0x04
    if (c.eax == 0) {  // 001585E1 jnz 0x001585E8
        c.eax = 0x922E94u;  // 001585E3 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 001585E8 push 0x2CD69A2A
    c.ecx = c.eax;  // 001585ED mov ecx, eax
    CallAt(c, 0x0017C660, 0x001585F4);  // 001585EF call 0x0017C660
    c.esi = c.eax;  // 001585F4 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001585F6 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 001585FB jnbe 0x00158608
        Push(c, 0x4u);  // 001585FD push 0x04
        Push(c, 0x1u);  // 001585FF push 0x01
        c.ecx = c.esi;  // 00158601 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00158608);  // 00158603 call 0x0017BFB0
    }
    c.esi = R32(c.esi);  // 00158608 mov esi, [esi]
    c.edx = R32(c.esi);  // 0015860A mov edx, [esi]
    Push(c, c.edx);  // 0015860C push edx
    CallAt(c, R32(0x922214u), 0x00158613);  // 0015860D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00158613 add esp, 0x04
    if (c.eax == 0) goto loc_00158672;  // 00158618 jz 0x00158672
    Push(c, c.edi);  // 0015861A push edi
    CallAt(c, 0x0011DB20, 0x00158620);  // 0015861B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00158620 add esp, 0x04
    if (c.eax == 0) {  // 00158625 jnz 0x0015862C
        c.eax = 0x922E94u;  // 00158627 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 0015862C push 0x2CD69A2A
    c.ecx = c.eax;  // 00158631 mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158638);  // 00158633 call 0x0017C660
    c.esi = c.eax;  // 00158638 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0015863A mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0015863F jnbe 0x0015864C
        Push(c, 0x4u);  // 00158641 push 0x04
        Push(c, 0x1u);  // 00158643 push 0x01
        c.ecx = c.esi;  // 00158645 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x0015864C);  // 00158647 call 0x0017BFB0
    }
    c.esi = R32(c.esi);  // 0015864C mov esi, [esi]
    c.esi = R32(c.esi);  // 0015864E mov esi, [esi]
    Push(c, c.esi);  // 00158650 push esi
    CallAt(c, R32(0x922210u), 0x00158657);  // 00158651 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00158657 add esp, 0x04
    if (c.eax == 0) goto loc_00158672;  // 0015865C jz 0x00158672
    Push(c, 0x8D272E5u);  // 0015865E push 0x8D272E5
    Push(c, c.edi);  // 00158663 push edi
    CallAt(c, R32(0x9221A4u), 0x0015866A);  // 00158664 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0015866A add esp, 0x08
    goto loc_00158452;  // 0015866D jmp 0x00158452
loc_00158672:
    c.ebx = 0x8u;  // 00158672 mov ebx, 0x08
    c.edi = 0x2u;  // 00158677 mov edi, 0x02
    // 0015867C lea esp, [esp] (filler)
loc_00158680:
    c.eax = R32(c.esp + 0x30u);  // 00158680 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00158684 push eax
    CallAt(c, 0x0011DB20, 0x0015868A);  // 00158685 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015868A add esp, 0x04
    if (c.eax == 0) {  // 0015868F jnz 0x00158696
        c.eax = 0x922E94u;  // 00158691 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00158696 push 0x2CD69A2A
    c.ecx = c.eax;  // 0015869B mov ecx, eax
    CallAt(c, 0x0017C660, 0x001586A2);  // 0015869D call 0x0017C660
    c.esi = c.eax;  // 001586A2 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 001586A4 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 001586A7 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 001586AC jb 0x001586BA
        c.ecx = c.edi + 0x3u;  // 001586AE lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001586B1 push ecx
        Push(c, c.edi);  // 001586B2 push edi
        c.ecx = c.esi;  // 001586B3 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x001586BA);  // 001586B5 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 001586BA mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001586BC mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001586BF add eax, ebx
    Push(c, c.edx);  // 001586C1 push edx
    CallAt(c, R32(0x922214u), 0x001586C8);  // 001586C2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001586C8 add esp, 0x04
    if (c.eax == 0) goto loc_00158854;  // 001586CD jz 0x00158854
    c.eax = R32(c.esp + 0x30u);  // 001586D3 mov eax, [esp+0x30]
    Push(c, c.eax);  // 001586D7 push eax
    CallAt(c, 0x0011DB20, 0x001586DD);  // 001586D8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001586DD add esp, 0x04
    if (c.eax == 0) {  // 001586E2 jnz 0x001586E9
        c.eax = 0x922E94u;  // 001586E4 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 001586E9 push 0x2CD69A2A
    c.ecx = c.eax;  // 001586EE mov ecx, eax
    CallAt(c, 0x0017C660, 0x001586F5);  // 001586F0 call 0x0017C660
    c.esi = c.eax;  // 001586F5 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001586FA jb 0x00158708
        c.ecx = c.edi + 0x3u;  // 001586FC lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001586FF push ecx
        Push(c, c.edi);  // 00158700 push edi
        c.ecx = c.esi;  // 00158701 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00158708);  // 00158703 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 00158708 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0015870A add eax, ebx
    c.eax = R32(c.eax);  // 0015870C mov eax, [eax]
    Push(c, c.eax);  // 0015870E push eax
    CallAt(c, R32(0x922210u), 0x00158715);  // 0015870F call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00158715 add esp, 0x04
    if (c.eax == 0) goto loc_00158854;  // 0015871A jz 0x00158854
    c.edx = R32(c.esp + 0x30u);  // 00158720 mov edx, [esp+0x30]
    Push(c, c.edx);  // 00158724 push edx
    CallAt(c, 0x0011DB20, 0x0015872A);  // 00158725 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015872A add esp, 0x04
    if (c.eax == 0) {  // 0015872F jnz 0x00158736
        c.eax = 0x922E94u;  // 00158731 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00158736 push 0x2CD69A2A
    c.ecx = c.eax;  // 0015873B mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158742);  // 0015873D call 0x0017C660
    c.esi = c.eax;  // 00158742 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 00158747 jb 0x00158755
        c.eax = c.edi + 0x3u;  // 00158749 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0015874C push eax
        Push(c, c.edi);  // 0015874D push edi
        c.ecx = c.esi;  // 0015874E mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00158755);  // 00158750 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 00158755 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.ebx * 1 + 0x4u)));  // 00158757 mov cl, byte ptr [eax+ebx*1+0x04]
    c.eax = c.eax + c.ebx;  // 0015875B add eax, ebx
    if ((c.ecx & 0xFF) == 0) goto loc_00158854;  // 0015875F jz 0x00158854
    c.ecx = R32(c.esp + 0x30u);  // 00158765 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 00158769 push ecx
    CallAt(c, 0x0011DB20, 0x0015876F);  // 0015876A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015876F add esp, 0x04
    if (c.eax == 0) {  // 00158774 jnz 0x0015877B
        c.eax = 0x922E94u;  // 00158776 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 0015877B push 0x2CD69A2A
    c.ecx = c.eax;  // 00158780 mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158787);  // 00158782 call 0x0017C660
    c.esi = c.eax;  // 00158787 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 0015878C jb 0x0015879A
        c.edx = c.edi + 0x3u;  // 0015878E lea edx, [edi+0x03]
        Push(c, c.edx);  // 00158791 push edx
        Push(c, c.edi);  // 00158792 push edi
        c.ecx = c.esi;  // 00158793 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x0015879A);  // 00158795 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 0015879A mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0015879C add eax, ebx
    c.eax = R32(c.eax);  // 0015879E mov eax, [eax]
    Push(c, c.eax);  // 001587A0 push eax
    CallAt(c, 0x0011DB20, 0x001587A6);  // 001587A1 call 0x0011DB20
    c.esi = c.eax;  // 001587A6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001587A8 add esp, 0x04
    if (c.esi == 0) {  // 001587AD jnz 0x001587B4
        c.esi = 0x922E94u;  // 001587AF mov esi, 0x922E94
    }
    Push(c, 0x2CDBAAD4u);  // 001587B4 push 0x2CDBAAD4
    c.ecx = c.esi;  // 001587B9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001587C0);  // 001587BB call 0x0011DB70
    if (c.eax == 0) {  // 001587C2 jnz 0x001587DE
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001587C4 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 001587C9 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 001587CD mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 001587D1 push ecx
        Push(c, 0x2CDBAAD4u);  // 001587D2 push 0x2CDBAAD4
        c.ecx = c.esi;  // 001587D7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001587DE);  // 001587D9 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00158854;  // 001587E1 jnz 0x00158854
    c.edx = R32(c.esp + 0x30u);  // 001587E3 mov edx, [esp+0x30]
    Push(c, c.edx);  // 001587E7 push edx
    CallAt(c, 0x0011DB20, 0x001587ED);  // 001587E8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001587ED add esp, 0x04
    if (c.eax == 0) {  // 001587F2 jnz 0x001587F9
        c.eax = 0x922E94u;  // 001587F4 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 001587F9 push 0x2CD69A2A
    c.ecx = c.eax;  // 001587FE mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158805);  // 00158800 call 0x0017C660
    c.esi = c.eax;  // 00158805 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 0015880A jb 0x00158818
        c.eax = c.edi + 0x3u;  // 0015880C lea eax, [edi+0x03]
        Push(c, c.eax);  // 0015880F push eax
        Push(c, c.edi);  // 00158810 push edi
        c.ecx = c.esi;  // 00158811 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00158818);  // 00158813 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 00158818 mov eax, [esi]
    c.esi = R32(c.eax + c.ebx * 1);  // 0015881A mov esi, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0015881D add eax, ebx
    Push(c, 0xA0E65A8Eu);  // 0015881F push 0xA0E65A8E
    Push(c, c.esi);  // 00158824 push esi
    CallAt(c, R32(0x9221A4u), 0x0015882B);  // 00158825 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0015882B add esp, 0x08
    c.eax = 0x996A3647u;  // 0015882E mov eax, 0x996A3647
    Push(c, c.eax);  // 00158833 push eax
    Push(c, c.ecx);  // 00158834 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00158835 mov ecx, [esp+0x38]
    c.eax = c.esp;  // 00158839 mov eax, esp
    W32(c.eax, c.ecx);  // 0015883B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00158842);  // 0015883D call 0x0011E570
    Push(c, c.esi);  // 00158842 push esi
    CallAt(c, R32(0x922210u), 0x00158849);  // 00158843 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 00158849 add esp, 0x0C
    if (c.eax != 0) goto loc_00158452;  // 0015884E jnz 0x00158452
loc_00158854:
    c.edi = c.edi + 1u;  // 00158854 inc edi
    c.edx = c.edi - 0x1u;  // 00158855 lea edx, [edi-0x01]
    c.ebx = c.ebx + 0x8u;  // 00158858 add ebx, 0x08
    if (int32_t(c.edx) <= int32_t(0x2u)) goto loc_00158680;  // 0015885E jle 0x00158680
    c.ebx = 0x8u;  // 00158864 mov ebx, 0x08
    c.edi = 0x2u;  // 00158869 mov edi, 0x02
    // 0015886E mov edi, edi (filler)
loc_00158870:
    c.eax = R32(c.esp + 0x30u);  // 00158870 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00158874 push eax
    CallAt(c, 0x0011DB20, 0x0015887A);  // 00158875 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015887A add esp, 0x04
    if (c.eax == 0) {  // 0015887F jnz 0x00158886
        c.eax = 0x922E94u;  // 00158881 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00158886 push 0x2CD69A2A
    c.ecx = c.eax;  // 0015888B mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158892);  // 0015888D call 0x0017C660
    c.esi = c.eax;  // 00158892 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 00158894 mov eax, [esi+0x08]
    c.ebp = c.edi - 0x1u;  // 00158897 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0015889C jb 0x001588AA
        c.ecx = c.edi + 0x3u;  // 0015889E lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001588A1 push ecx
        Push(c, c.edi);  // 001588A2 push edi
        c.ecx = c.esi;  // 001588A3 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x001588AA);  // 001588A5 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 001588AA mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001588AC mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001588AF add eax, ebx
    Push(c, c.edx);  // 001588B1 push edx
    CallAt(c, R32(0x922214u), 0x001588B8);  // 001588B2 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001588B8 add esp, 0x04
    if (c.eax == 0) goto loc_00158A43;  // 001588BD jz 0x00158A43
    c.eax = R32(c.esp + 0x30u);  // 001588C3 mov eax, [esp+0x30]
    Push(c, c.eax);  // 001588C7 push eax
    CallAt(c, 0x0011DB20, 0x001588CD);  // 001588C8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001588CD add esp, 0x04
    if (c.eax == 0) {  // 001588D2 jnz 0x001588D9
        c.eax = 0x922E94u;  // 001588D4 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 001588D9 push 0x2CD69A2A
    c.ecx = c.eax;  // 001588DE mov ecx, eax
    CallAt(c, 0x0017C660, 0x001588E5);  // 001588E0 call 0x0017C660
    c.esi = c.eax;  // 001588E5 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001588EA jb 0x001588F8
        c.ecx = c.edi + 0x3u;  // 001588EC lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001588EF push ecx
        Push(c, c.edi);  // 001588F0 push edi
        c.ecx = c.esi;  // 001588F1 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x001588F8);  // 001588F3 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 001588F8 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001588FA add eax, ebx
    c.eax = R32(c.eax);  // 001588FC mov eax, [eax]
    Push(c, c.eax);  // 001588FE push eax
    CallAt(c, R32(0x922210u), 0x00158905);  // 001588FF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00158905 add esp, 0x04
    if (c.eax == 0) goto loc_00158A43;  // 0015890A jz 0x00158A43
    c.edx = R32(c.esp + 0x30u);  // 00158910 mov edx, [esp+0x30]
    Push(c, c.edx);  // 00158914 push edx
    CallAt(c, 0x0011DB20, 0x0015891A);  // 00158915 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015891A add esp, 0x04
    if (c.eax == 0) {  // 0015891F jnz 0x00158926
        c.eax = 0x922E94u;  // 00158921 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00158926 push 0x2CD69A2A
    c.ecx = c.eax;  // 0015892B mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158932);  // 0015892D call 0x0017C660
    c.esi = c.eax;  // 00158932 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 00158937 jb 0x00158945
        c.eax = c.edi + 0x3u;  // 00158939 lea eax, [edi+0x03]
        Push(c, c.eax);  // 0015893C push eax
        Push(c, c.edi);  // 0015893D push edi
        c.ecx = c.esi;  // 0015893E mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00158945);  // 00158940 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 00158945 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00158947 add eax, ebx
    c.eax = R32(c.eax);  // 00158949 mov eax, [eax]
    Push(c, c.eax);  // 0015894B push eax
    CallAt(c, 0x0011DB20, 0x00158951);  // 0015894C call 0x0011DB20
    c.esi = c.eax;  // 00158951 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00158953 add esp, 0x04
    if (c.esi == 0) {  // 00158958 jnz 0x0015895F
        c.esi = 0x922E94u;  // 0015895A mov esi, 0x922E94
    }
    Push(c, 0x2CDBAAD4u);  // 0015895F push 0x2CDBAAD4
    c.ecx = c.esi;  // 00158964 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0015896B);  // 00158966 call 0x0011DB70
    if (c.eax == 0) {  // 0015896D jnz 0x0015898A
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0015896F mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.ecx & 0xFF)));  // 00158975 mov byte ptr [esp+0x18], cl
        c.edx = R32(c.esp + 0x18u);  // 00158979 mov edx, [esp+0x18]
        Push(c, c.edx);  // 0015897D push edx
        Push(c, 0x2CDBAAD4u);  // 0015897E push 0x2CDBAAD4
        c.ecx = c.esi;  // 00158983 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0015898A);  // 00158985 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00158A43;  // 0015898D jnz 0x00158A43
    c.eax = R32(c.esp + 0x30u);  // 00158993 mov eax, [esp+0x30]
    Push(c, c.eax);  // 00158997 push eax
    CallAt(c, 0x0011DB20, 0x0015899D);  // 00158998 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015899D add esp, 0x04
    if (c.eax == 0) {  // 001589A2 jnz 0x001589A9
        c.eax = 0x922E94u;  // 001589A4 mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 001589A9 push 0x2CD69A2A
    c.ecx = c.eax;  // 001589AE mov ecx, eax
    CallAt(c, 0x0017C660, 0x001589B5);  // 001589B0 call 0x0017C660
    c.esi = c.eax;  // 001589B5 mov esi, eax
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 001589BA jb 0x001589C8
        c.ecx = c.edi + 0x3u;  // 001589BC lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 001589BF push ecx
        Push(c, c.edi);  // 001589C0 push edi
        c.ecx = c.esi;  // 001589C1 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x001589C8);  // 001589C3 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 001589C8 mov eax, [esi]
    c.ebp = R32(c.eax + c.ebx * 1);  // 001589CA mov ebp, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 001589CD add eax, ebx
    Push(c, 0x548B3B43u);  // 001589CF push 0x548B3B43
    Push(c, c.ebp);  // 001589D4 push ebp
    CallAt(c, R32(0x9221A4u), 0x001589DB);  // 001589D5 call [0x009221A4]
    Push(c, 0x0u);  // 001589DB push 0x00
    CallAt(c, 0x0011E540, 0x001589E2);  // 001589DD call 0x0011E540
    c.eax = R32(c.esp + 0x3Cu);  // 001589E2 mov eax, [esp+0x3C]
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 001589E6 mov dl, byte ptr [0x00922ED0]
    Push(c, c.eax);  // 001589EC push eax
    W8(c.esp + 0x38u, uint8_t((c.edx & 0xFF)));  // 001589ED mov byte ptr [esp+0x38], dl
    CallAt(c, 0x0011DB20, 0x001589F6);  // 001589F1 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 001589F6 add esp, 0x10
    if (c.eax == 0) {  // 001589FB jnz 0x00158A02
        c.eax = 0x922E94u;  // 001589FD mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00158A02 push 0x2CD69A2A
    c.ecx = c.eax;  // 00158A07 mov ecx, eax
    CallAt(c, 0x0017C660, 0x00158A0E);  // 00158A09 call 0x0017C660
    c.esi = c.eax;  // 00158A0E mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 00158A10 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 00158A13 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00158A18 jb 0x00158A26
        c.ecx = c.edi + 0x3u;  // 00158A1A lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 00158A1D push ecx
        Push(c, c.edi);  // 00158A1E push edi
        c.ecx = c.esi;  // 00158A1F mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00158A26);  // 00158A21 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 00158A26 mov eax, [esi]
    c.edx = R32(c.esp + 0x28u);  // 00158A28 mov edx, [esp+0x28]
    c.eax = c.eax + c.ebx;  // 00158A2C add eax, ebx
    c.ecx = 0u;  // 00158A2E xor ecx, ecx
    Push(c, c.ebp);  // 00158A30 push ebp
    W32(c.eax, c.ecx);  // 00158A31 mov [eax], ecx
    W32(c.eax + 0x4u, c.edx);  // 00158A33 mov [eax+0x04], edx
    CallAt(c, R32(0x922210u), 0x00158A3C);  // 00158A36 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00158A3C add esp, 0x04
    if (c.eax != 0) goto loc_00158A6B;  // 00158A41 jnz 0x00158A6B
loc_00158A43:
    c.edi = c.edi + 1u;  // 00158A43 inc edi
    c.eax = c.edi - 0x1u;  // 00158A44 lea eax, [edi-0x01]
    c.ebx = c.ebx + 0x8u;  // 00158A47 add ebx, 0x08
    if (int32_t(c.eax) <= int32_t(0x2u)) goto loc_00158870;  // 00158A4D jle 0x00158870
    c.edx = R32(c.esp + 0x30u);  // 00158A53 mov edx, [esp+0x30]
    Push(c, 0x8D272E5u);  // 00158A57 push 0x8D272E5
    Push(c, c.edx);  // 00158A5C push edx
    CallAt(c, R32(0x9221A4u), 0x00158A63);  // 00158A5D call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00158A63 add esp, 0x08
    goto loc_00158452;  // 00158A66 jmp 0x00158452
loc_00158A6B:
    Push(c, c.ecx);  // 00158A6B push ecx
    c.eax = c.esp;  // 00158A6C mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 00158A6E mov byte ptr [eax], 0x00
    Push(c, c.ecx);  // 00158A71 push ecx
    c.eax = c.esp;  // 00158A72 mov eax, esp
    W32(c.eax, 0x0u);  // 00158A74 mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 00158A7A push ecx
    c.eax = c.esp;  // 00158A7B mov eax, esp
    Push(c, c.ecx);  // 00158A7D push ecx
    c.ecx = R32(c.esp + 0x40u);  // 00158A7E mov ecx, [esp+0x40]
    W32(c.eax, c.ebp);  // 00158A82 mov [eax], ebp
    c.eax = c.esp;  // 00158A84 mov eax, esp
    W32(c.eax, c.ecx);  // 00158A86 mov [eax], ecx
    CallAt(c, 0x001580A0, 0x00158A8D);  // 00158A88 call 0x001580A0
    c.esp = c.esp + 0x10u;  // 00158A8D add esp, 0x10
    goto loc_00158452;  // 00158A90 jmp 0x00158452
}

// BroScr_FlakAutomatedThink (00159E40): (a flak gun, its settings) a flak gun that shoots by itself: a target taken when it has none, is dead or too far (BroScr_FlakFindTargets), looked at or led (BroScr_FlakPickLeadPos, another way for convoy3's planes; Ent_SetLookTarget), and when the line from tag_flash comes close enough to it and the shot is allowed (BroScr_FlakCanShootLow) the shot's notify queued, five times a second
void BroScr_FlakAutomatedThink(X86Context& c) {
    uint32_t ua = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 00159E40 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00159E46 push 0xFFFFFFFF
    Push(c, 0x36D983u);  // 00159E48 push 0x36D983
    Push(c, c.eax);  // 00159E4D push eax
    W32(c.fs_base, c.esp);  // 00159E4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x16Cu;  // 00159E55 sub esp, 0x16C
    Push(c, c.ebx);  // 00159E5B push ebx
    Push(c, c.ebp);  // 00159E5C push ebp
    Push(c, c.esi);  // 00159E5D push esi
    c.esi = R32(c.esp + 0x188u);  // 00159E5E mov esi, [esp+0x188]
    Push(c, c.edi);  // 00159E65 push edi
    Push(c, 0x6730AE8u);  // 00159E66 push 0x6730AE8
    Push(c, c.esi);  // 00159E6B push esi
    CallAt(c, R32(0x922188u), 0x00159E72);  // 00159E6C call [0x00922188]
    Push(c, 0xCA4175B9u);  // 00159E72 push 0xCA4175B9
    Push(c, c.esi);  // 00159E77 push esi
    CallAt(c, R32(0x922188u), 0x00159E7E);  // 00159E78 call [0x00922188]
    Push(c, 0xBE7ADE77u);  // 00159E7E push 0xBE7ADE77
    Push(c, c.esi);  // 00159E83 push esi
    CallAt(c, R32(0x922188u), 0x00159E8A);  // 00159E84 call [0x00922188]
    Push(c, 0xCu);  // 00159E8A push 0x0C
    CallAt(c, R32(0x922928u), 0x00159E92);  // 00159E8C call [0x00922928]
    c.ebp = 0u;  // 00159E92 xor ebp, ebp
    c.esp = c.esp + 0x1Cu;  // 00159E94 add esp, 0x1C
    if (c.eax != c.ebp) {  // 00159E99 jz 0x00159EAD
        W32(c.eax, 0x7F5BA0u);  // 00159E9B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x158420u);  // 00159EA1 mov dword ptr [eax+0x04], 0x158420
        W32(c.eax + 0x8u, c.esi);  // 00159EA8 mov [eax+0x08], esi
        goto loc_00159EAF;  // 00159EAB jmp 0x00159EAF
    }
    c.eax = 0u;  // 00159EAD xor eax, eax
loc_00159EAF:
    Push(c, c.ebp);  // 00159EAF push ebp
    Push(c, c.eax);  // 00159EB0 push eax
    Push(c, c.esi);  // 00159EB1 push esi
    Push(c, c.ebp);  // 00159EB2 push ebp
    Push(c, c.ebp);  // 00159EB3 push ebp
    Push(c, c.ebp);  // 00159EB4 push ebp
    CallAt(c, R32(0x92216Cu), 0x00159EBB);  // 00159EB5 call [0x0092216C]
    LoadSS(c, 0, R32(0x922EACu));  // 00159EBB movss xmm0, dword ptr [0x00922EAC]
    c.esp = c.esp + 0x18u;  // 00159EC3 add esp, 0x18
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00159EC6 movss [esp+0x14], xmm0
    // 00159ECC lea esp, [esp] (filler)
loc_00159ED0:
    Push(c, c.esi);  // 00159ED0 push esi
    CallAt(c, 0x0011DB20, 0x00159ED6);  // 00159ED1 call 0x0011DB20
    c.edi = c.eax;  // 00159ED6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00159ED8 add esp, 0x04
    if (c.edi == c.ebp) {  // 00159EDD jnz 0x00159EE4
        c.edi = 0x922E94u;  // 00159EDF mov edi, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00159EE4 push 0x2CD69A2A
    c.ecx = c.edi;  // 00159EE9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00159EF0);  // 00159EEB call 0x0011DB70
    if (c.eax == c.ebp) {  // 00159EF2 jnz 0x00159F30
        W32(c.esp + 0x9Cu, c.ebp);  // 00159EF4 mov [esp+0x9C], ebp
        W32(c.esp + 0xA0u, c.ebp);  // 00159EFB mov [esp+0xA0], ebp
        W32(c.esp + 0xA4u, c.ebp);  // 00159F02 mov [esp+0xA4], ebp
        c.eax = c.esp + 0x9Cu;  // 00159F09 lea eax, [esp+0x9C]
        Push(c, c.eax);  // 00159F10 push eax
        Push(c, 0x2CD69A2Au);  // 00159F11 push 0x2CD69A2A
        c.ecx = c.edi;  // 00159F16 mov ecx, edi
        W32(c.esp + 0x18Cu, c.ebp);  // 00159F18 mov [esp+0x18C], ebp
        CallAt(c, 0x0017C590, 0x00159F24);  // 00159F1F call 0x0017C590
        W32(c.esp + 0x184u, 0xFFFFFFFFu);  // 00159F24 mov dword ptr [esp+0x184], 0xFFFFFFFF
    }
    c.edi = R32(c.eax);  // 00159F30 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= c.ebp) {  // 00159F35 jnbe 0x00159F42
        Push(c, 0x4u);  // 00159F37 push 0x04
        Push(c, 0x1u);  // 00159F39 push 0x01
        c.ecx = c.edi;  // 00159F3B mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x00159F42);  // 00159F3D call 0x0017BFB0
    }
    c.edi = R32(c.edi);  // 00159F42 mov edi, [edi]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x4u)));  // 00159F44 mov al, byte ptr [edi+0x04]
    if ((c.eax & 0xFF) != 0) {  // 00159F49 jz 0x00159F85
        Push(c, c.esi);  // 00159F4B push esi
        CallAt(c, 0x0011DB20, 0x00159F51);  // 00159F4C call 0x0011DB20
        c.edi = c.eax;  // 00159F51 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00159F53 add esp, 0x04
        if (c.edi == c.ebp) {  // 00159F58 jnz 0x00159F5F
            c.edi = 0x922E94u;  // 00159F5A mov edi, 0x922E94
        }
        Push(c, 0xB330B301u);  // 00159F5F push 0xB330B301
        c.ecx = c.edi;  // 00159F64 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00159F6B);  // 00159F66 call 0x0011DB70
        if (c.eax == c.ebp) {  // 00159F6D jnz 0x00159F81
            c.eax = R32(0x922EC0u);  // 00159F6F mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00159F74 push eax
            Push(c, 0xB330B301u);  // 00159F75 push 0xB330B301
            c.ecx = c.edi;  // 00159F7A mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00159F81);  // 00159F7C call 0x0011EA10
        }
        if (R32(c.eax) == c.ebp) goto loc_00159FE5;  // 00159F83 jz 0x00159FE5
    }
    Push(c, c.esi);  // 00159F85 push esi
    CallAt(c, 0x0011DB20, 0x00159F8B);  // 00159F86 call 0x0011DB20
    c.edi = c.eax;  // 00159F8B mov edi, eax
    c.esp = c.esp + 0x4u;  // 00159F8D add esp, 0x04
    if (c.edi == c.ebp) {  // 00159F92 jnz 0x00159F99
        c.edi = 0x922E94u;  // 00159F94 mov edi, 0x922E94
    }
    Push(c, 0xD8E13E71u);  // 00159F99 push 0xD8E13E71
    c.ecx = c.edi;  // 00159F9E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00159FA5);  // 00159FA0 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00159FA7 jnz 0x00159FC4
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00159FA9 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x5Cu, uint8_t((c.ecx & 0xFF)));  // 00159FAF mov byte ptr [esp+0x5C], cl
        c.edx = R32(c.esp + 0x5Cu);  // 00159FB3 mov edx, [esp+0x5C]
        Push(c, c.edx);  // 00159FB7 push edx
        Push(c, 0xD8E13E71u);  // 00159FB8 push 0xD8E13E71
        c.ecx = c.edi;  // 00159FBD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00159FC4);  // 00159FBF call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00159FE5;  // 00159FC7 jnz 0x00159FE5
    Push(c, c.esi);  // 00159FC9 push esi
    CallAt(c, R32(0x9228D0u), 0x00159FD0);  // 00159FCA call [0x009228D0]
    c.esp = c.esp + 0x4u;  // 00159FD0 add esp, 0x04
    Push(c, 0x3E4CCCCDu);  // 00159FD3 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00159FDD);  // 00159FD8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00159FDD add esp, 0x04
    goto loc_00159ED0;  // 00159FE0 jmp 0x00159ED0
loc_00159FE5:
    Push(c, c.ecx);  // 00159FE5 push ecx
    c.eax = c.esp;  // 00159FE6 mov eax, esp
    W32(c.eax, c.esi);  // 00159FE8 mov [eax], esi
    c.eax = c.esp + 0x1Eu;  // 00159FEA lea eax, [esp+0x1E]
    W32(c.esp + 0x14u, c.esp);  // 00159FEE mov [esp+0x14], esp
    Push(c, c.eax);  // 00159FF2 push eax
    CallAt(c, 0x001294D0, 0x00159FF8);  // 00159FF3 call 0x001294D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00159FF8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00159FFA add esp, 0x08
    ua = (c.ecx & 0xFF);
    Push(c, c.esi);  // 00159FFF push esi
    if (ua == 0) goto loc_0015A381;  // 0015A000 jz 0x0015A381
    CallAt(c, R32(0x922214u), 0x0015A00C);  // 0015A006 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A00C add esp, 0x04
    if (c.eax == 0) goto loc_0015A1D6;  // 0015A011 jz 0x0015A1D6
    Push(c, c.esi);  // 0015A017 push esi
    CallAt(c, 0x0011DB20, 0x0015A01D);  // 0015A018 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015A01D add esp, 0x04
    if (c.eax == c.ebp) goto loc_0015A1D6;  // 0015A022 jz 0x0015A1D6
    Push(c, 0xD60FB3Du);  // 0015A028 push 0xD60FB3D
    c.ecx = c.eax;  // 0015A02D mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0015A034);  // 0015A02F call 0x0011DB70
    if (c.eax != c.ebp) {  // 0015A036 jz 0x0015A03C
        c.eax = R32(c.eax);  // 0015A038 mov eax, [eax]
        goto loc_0015A03E;  // 0015A03A jmp 0x0015A03E
    }
    c.eax = 0u;  // 0015A03C xor eax, eax
loc_0015A03E:
    Push(c, c.eax);  // 0015A03E push eax
    CallAt(c, R32(0x922214u), 0x0015A045);  // 0015A03F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A045 add esp, 0x04
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 0015A04A setnz cl
    c.eax = (c.ecx & 0xFF);  // 0015A04D movzx eax, cl
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 0015A052 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0015A1D6;  // 0015A057 jz 0x0015A1D6
    Push(c, c.esi);  // 0015A05D push esi
    CallAt(c, 0x0011DB20, 0x0015A063);  // 0015A05E call 0x0011DB20
    c.edi = c.eax;  // 0015A063 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A065 add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A06A jnz 0x0015A071
        c.edi = 0x922E94u;  // 0015A06C mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A071 push 0xD60FB3D
    c.ecx = c.edi;  // 0015A076 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A07D);  // 0015A078 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A07F jnz 0x0015A08E
        Push(c, c.ebp);  // 0015A081 push ebp
        Push(c, 0xD60FB3Du);  // 0015A082 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A087 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A08E);  // 0015A089 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015A08E mov eax, [eax]
    Push(c, c.eax);  // 0015A090 push eax
    CallAt(c, R32(0x922210u), 0x0015A097);  // 0015A091 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0015A097 add esp, 0x04
    if (c.eax == 0) goto loc_0015A1D6;  // 0015A09C jz 0x0015A1D6
    Push(c, c.esi);  // 0015A0A2 push esi
    CallAt(c, 0x0011DB20, 0x0015A0A8);  // 0015A0A3 call 0x0011DB20
    c.edi = c.eax;  // 0015A0A8 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A0AA add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A0AF jnz 0x0015A0B6
        c.edi = 0x922E94u;  // 0015A0B1 mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A0B6 push 0xD60FB3D
    c.ecx = c.edi;  // 0015A0BB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A0C2);  // 0015A0BD call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A0C4 jnz 0x0015A0D3
        Push(c, c.ebp);  // 0015A0C6 push ebp
        Push(c, 0xD60FB3Du);  // 0015A0C7 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A0CC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A0D3);  // 0015A0CE call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0015A0D3 mov edx, [eax]
    Push(c, c.edx);  // 0015A0D5 push edx
    c.eax = c.esp + 0x168u;  // 0015A0D6 lea eax, [esp+0x168]
    Push(c, c.eax);  // 0015A0DD push eax
    CallAt(c, R32(0x922B20u), 0x0015A0E4);  // 0015A0DE call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015A0E4 mov ecx, [eax]
    W32(c.esp + 0x74u, c.ecx);  // 0015A0E6 mov [esp+0x74], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015A0EA mov edx, [eax+0x04]
    W32(c.esp + 0x78u, c.edx);  // 0015A0ED mov [esp+0x78], edx
    c.eax = R32(c.eax + 0x8u);  // 0015A0F1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x178u;  // 0015A0F4 lea ecx, [esp+0x178]
    Push(c, c.esi);  // 0015A0FB push esi
    Push(c, c.ecx);  // 0015A0FC push ecx
    W32(c.esp + 0x84u, c.eax);  // 0015A0FD mov [esp+0x84], eax
    CallAt(c, R32(0x922B20u), 0x0015A10A);  // 0015A104 call [0x00922B20]
    c.edx = R32(c.eax);  // 0015A10A mov edx, [eax]
    W32(c.esp + 0xA0u, c.edx);  // 0015A10C mov [esp+0xA0], edx
    c.ecx = R32(c.eax + 0x4u);  // 0015A113 mov ecx, [eax+0x04]
    W32(c.esp + 0xA4u, c.ecx);  // 0015A116 mov [esp+0xA4], ecx
    c.edx = R32(c.eax + 0x8u);  // 0015A11D mov edx, [eax+0x08]
    c.eax = c.esp + 0x7Cu;  // 0015A120 lea eax, [esp+0x7C]
    Push(c, c.eax);  // 0015A124 push eax
    c.ecx = c.esp + 0xA4u;  // 0015A125 lea ecx, [esp+0xA4]
    Push(c, c.ecx);  // 0015A12C push ecx
    W32(c.esp + 0xB0u, c.edx);  // 0015A12D mov [esp+0xB0], edx
    CallAt(c, R32(0x922268u), 0x0015A13A);  // 0015A134 call [0x00922268]
    FstpF(c, c.esp + 0x2Cu);  // 0015A13A fstp [esp+0x2C]
    Push(c, c.esi);  // 0015A13E push esi
    CallAt(c, 0x0011DB20, 0x0015A144);  // 0015A13F call 0x0011DB20
    c.edi = c.eax;  // 0015A144 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0015A146 add esp, 0x1C
    if (c.edi == c.ebp) {  // 0015A14B jnz 0x0015A152
        c.edi = 0x922E94u;  // 0015A14D mov edi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 0015A152 push 0x93C3CF6C
    c.ecx = c.edi;  // 0015A157 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A15E);  // 0015A159 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A160 jnz 0x0015A174
        c.eax = R32(0x922EC0u);  // 0015A162 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015A167 push eax
        Push(c, 0x93C3CF6Cu);  // 0015A168 push 0x93C3CF6C
        c.ecx = c.edi;  // 0015A16D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A174);  // 0015A16F call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x14u);  // 0015A174 mov edx, [esp+0x14]
    c.eax = R32(c.eax);  // 0015A178 mov eax, [eax]
    W32(c.esp + 0x10u, c.edx);  // 0015A17A mov [esp+0x10], edx
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 0015A17E movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015A184 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0015A18B jbe 0x0015A194
        c.eax = 0x1u;  // 0015A18D mov eax, 0x01
        goto loc_0015A196;  // 0015A192 jmp 0x0015A196
    }
    c.eax = 0u;  // 0015A194 xor eax, eax
loc_0015A196:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015A196 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0015A1A1 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015A223;  // 0015A1A5 jnp 0x0015A223
    Push(c, c.ecx);  // 0015A1A7 push ecx
    c.eax = c.esp;  // 0015A1A8 mov eax, esp
    W32(c.eax, c.esi);  // 0015A1AA mov [eax], esi
    c.eax = c.esp + 0x10Cu;  // 0015A1AC lea eax, [esp+0x10C]
    W32(c.esp + 0x14u, c.esp);  // 0015A1B3 mov [esp+0x14], esp
    Push(c, c.eax);  // 0015A1B7 push eax
    CallAt(c, 0x00136C80, 0x0015A1BD);  // 0015A1B8 call 0x00136C80
    c.esp = c.esp + 0x4u;  // 0015A1BD add esp, 0x04
    c.edi = c.eax;  // 0015A1C0 mov edi, eax
    c.eax = c.esp;  // 0015A1C2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0015A1C4 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0015A1C8 mov [eax], esi
    CallAt(c, 0x0012D550, 0x0015A1CF);  // 0015A1CA call 0x0012D550
    c.ecx = R32(c.edi);  // 0015A1CF mov ecx, [edi]
    c.esp = c.esp + 0x4u;  // 0015A1D1 add esp, 0x04
    goto loc_0015A221;  // 0015A1D4 jmp 0x0015A221
loc_0015A1D6:
    Push(c, c.ecx);  // 0015A1D6 push ecx
    c.eax = c.esp;  // 0015A1D7 mov eax, esp
    c.edx = c.esp + 0x110u;  // 0015A1D9 lea edx, [esp+0x110]
    W32(c.esp + 0x14u, c.esp);  // 0015A1E0 mov [esp+0x14], esp
    Push(c, c.edx);  // 0015A1E4 push edx
    W32(c.eax, c.esi);  // 0015A1E5 mov [eax], esi
    CallAt(c, 0x00136C80, 0x0015A1EC);  // 0015A1E7 call 0x00136C80
    Push(c, c.esi);  // 0015A1EC push esi
    c.ebx = c.eax;  // 0015A1ED mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0015A1F4);  // 0015A1EF call 0x0011DB20
    c.edi = c.eax;  // 0015A1F4 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0015A1F6 add esp, 0x0C
    if (c.edi == c.ebp) {  // 0015A1FB jnz 0x0015A202
        c.edi = 0x922E94u;  // 0015A1FD mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A202 push 0xD60FB3D
    c.ecx = c.edi;  // 0015A207 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A20E);  // 0015A209 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A210 jnz 0x0015A21F
        Push(c, c.ebp);  // 0015A212 push ebp
        Push(c, 0xD60FB3Du);  // 0015A213 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A218 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A21F);  // 0015A21A call 0x0011EA10
    }
    c.ecx = R32(c.ebx);  // 0015A21F mov ecx, [ebx]
loc_0015A221:
    W32(c.eax, c.ecx);  // 0015A221 mov [eax], ecx
loc_0015A223:
    Push(c, c.esi);  // 0015A223 push esi
    CallAt(c, R32(0x922214u), 0x0015A22A);  // 0015A224 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A22A add esp, 0x04
    if (c.eax == 0) goto loc_0015A372;  // 0015A22F jz 0x0015A372
    Push(c, c.esi);  // 0015A235 push esi
    CallAt(c, 0x0011DB20, 0x0015A23B);  // 0015A236 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015A23B add esp, 0x04
    if (c.eax == c.ebp) goto loc_0015A372;  // 0015A240 jz 0x0015A372
    Push(c, 0xD60FB3Du);  // 0015A246 push 0xD60FB3D
    c.ecx = c.eax;  // 0015A24B mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0015A252);  // 0015A24D call 0x0011DB70
    if (c.eax != c.ebp) {  // 0015A254 jz 0x0015A25A
        c.eax = R32(c.eax);  // 0015A256 mov eax, [eax]
        goto loc_0015A25C;  // 0015A258 jmp 0x0015A25C
    }
    c.eax = 0u;  // 0015A25A xor eax, eax
loc_0015A25C:
    Push(c, c.eax);  // 0015A25C push eax
    CallAt(c, R32(0x922214u), 0x0015A263);  // 0015A25D call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A263 add esp, 0x04
    SetLow8(c.edx, (c.eax != 0) ? 1u : 0u);  // 0015A268 setnz dl
    c.eax = (c.edx & 0xFF);  // 0015A26B movzx eax, dl
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 0015A270 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0015A372;  // 0015A275 jz 0x0015A372
    Push(c, c.esi);  // 0015A27B push esi
    CallAt(c, 0x0011DB20, 0x0015A281);  // 0015A27C call 0x0011DB20
    c.edi = c.eax;  // 0015A281 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A283 add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A288 jnz 0x0015A28F
        c.edi = 0x922E94u;  // 0015A28A mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A28F push 0xD60FB3D
    c.ecx = c.edi;  // 0015A294 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A29B);  // 0015A296 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A29D jnz 0x0015A2AC
        Push(c, c.ebp);  // 0015A29F push ebp
        Push(c, 0xD60FB3Du);  // 0015A2A0 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A2A5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A2AC);  // 0015A2A7 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015A2AC mov eax, [eax]
    Push(c, c.eax);  // 0015A2AE push eax
    c.ecx = c.esp + 0x150u;  // 0015A2AF lea ecx, [esp+0x150]
    Push(c, c.ecx);  // 0015A2B6 push ecx
    CallAt(c, R32(0x922B20u), 0x0015A2BD);  // 0015A2B7 call [0x00922B20]
    c.edx = R32(c.eax);  // 0015A2BD mov edx, [eax]
    W32(c.esp + 0xD4u, c.edx);  // 0015A2BF mov [esp+0xD4], edx
    c.ecx = R32(c.eax + 0x4u);  // 0015A2C6 mov ecx, [eax+0x04]
    W32(c.esp + 0xD8u, c.ecx);  // 0015A2C9 mov [esp+0xD8], ecx
    c.edx = R32(c.eax + 0x8u);  // 0015A2D0 mov edx, [eax+0x08]
    c.eax = c.esp + 0x13Cu;  // 0015A2D3 lea eax, [esp+0x13C]
    Push(c, c.esi);  // 0015A2DA push esi
    Push(c, c.eax);  // 0015A2DB push eax
    W32(c.esp + 0xE4u, c.edx);  // 0015A2DC mov [esp+0xE4], edx
    CallAt(c, R32(0x922B20u), 0x0015A2E9);  // 0015A2E3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015A2E9 mov ecx, [eax]
    W32(c.esp + 0xC4u, c.ecx);  // 0015A2EB mov [esp+0xC4], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015A2F2 mov edx, [eax+0x04]
    W32(c.esp + 0xC8u, c.edx);  // 0015A2F5 mov [esp+0xC8], edx
    c.eax = R32(c.eax + 0x8u);  // 0015A2FC mov eax, [eax+0x08]
    c.ecx = c.esp + 0xDCu;  // 0015A2FF lea ecx, [esp+0xDC]
    Push(c, c.ecx);  // 0015A306 push ecx
    c.edx = c.esp + 0xC8u;  // 0015A307 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 0015A30E push edx
    W32(c.esp + 0xD4u, c.eax);  // 0015A30F mov [esp+0xD4], eax
    CallAt(c, R32(0x922268u), 0x0015A31C);  // 0015A316 call [0x00922268]
    FstpF(c, c.esp + 0x2Cu);  // 0015A31C fstp [esp+0x2C]
    Push(c, c.esi);  // 0015A320 push esi
    CallAt(c, 0x0011DB20, 0x0015A326);  // 0015A321 call 0x0011DB20
    c.edi = c.eax;  // 0015A326 mov edi, eax
    c.esp = c.esp + 0x1Cu;  // 0015A328 add esp, 0x1C
    if (c.edi == c.ebp) {  // 0015A32D jnz 0x0015A334
        c.edi = 0x922E94u;  // 0015A32F mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A334 push 0xD60FB3D
    c.ecx = c.edi;  // 0015A339 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A340);  // 0015A33B call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A342 jnz 0x0015A351
        Push(c, c.ebp);  // 0015A344 push ebp
        Push(c, 0xD60FB3Du);  // 0015A345 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A34A mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A351);  // 0015A34C call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015A351 mov eax, [eax]
    Push(c, c.ecx);  // 0015A353 push ecx
    c.ecx = c.esp;  // 0015A354 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0015A356 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0015A35A push ecx
    W32(c.ecx, c.eax);  // 0015A35B mov [ecx], eax
    c.eax = c.esp;  // 0015A35D mov eax, esp
    c.ecx = c.esp + 0x118u;  // 0015A35F lea ecx, [esp+0x118]
    W32(c.esp + 0x18u, c.esp);  // 0015A366 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0015A36A mov [eax], esi
    Push(c, c.ecx);  // 0015A36C push ecx
    goto loc_0015A5F4;  // 0015A36D jmp 0x0015A5F4
loc_0015A372:
    Push(c, c.esi);  // 0015A372 push esi
    CallAt(c, R32(0x9228D0u), 0x0015A379);  // 0015A373 call [0x009228D0]
    c.esp = c.esp + 0x4u;  // 0015A379 add esp, 0x04
    goto loc_0015A63A;  // 0015A37C jmp 0x0015A63A
loc_0015A381:
    CallAt(c, R32(0x922214u), 0x0015A387);  // 0015A381 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A387 add esp, 0x04
    if (c.eax == 0) goto loc_0015A63A;  // 0015A38C jz 0x0015A63A
    Push(c, c.esi);  // 0015A392 push esi
    CallAt(c, 0x0011DB20, 0x0015A398);  // 0015A393 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015A398 add esp, 0x04
    if (c.eax == c.ebp) goto loc_0015A63A;  // 0015A39D jz 0x0015A63A
    Push(c, 0xD60FB3Du);  // 0015A3A3 push 0xD60FB3D
    c.ecx = c.eax;  // 0015A3A8 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0015A3AF);  // 0015A3AA call 0x0011DB70
    if (c.eax != c.ebp) {  // 0015A3B1 jz 0x0015A3B7
        c.eax = R32(c.eax);  // 0015A3B3 mov eax, [eax]
        goto loc_0015A3B9;  // 0015A3B5 jmp 0x0015A3B9
    }
    c.eax = 0u;  // 0015A3B7 xor eax, eax
loc_0015A3B9:
    Push(c, c.eax);  // 0015A3B9 push eax
    CallAt(c, R32(0x922214u), 0x0015A3C0);  // 0015A3BA call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A3C0 add esp, 0x04
    SetLow8(c.edx, (c.eax != 0) ? 1u : 0u);  // 0015A3C5 setnz dl
    c.eax = (c.edx & 0xFF);  // 0015A3C8 movzx eax, dl
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 0015A3CD setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0015A63A;  // 0015A3D2 jz 0x0015A63A
    Push(c, c.esi);  // 0015A3D8 push esi
    CallAt(c, 0x0011DB20, 0x0015A3DE);  // 0015A3D9 call 0x0011DB20
    c.edi = c.eax;  // 0015A3DE mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A3E0 add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A3E5 jnz 0x0015A3EC
        c.edi = 0x922E94u;  // 0015A3E7 mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A3EC push 0xD60FB3D
    c.ecx = c.edi;  // 0015A3F1 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A3F8);  // 0015A3F3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A3FA jnz 0x0015A409
        Push(c, c.ebp);  // 0015A3FC push ebp
        Push(c, 0xD60FB3Du);  // 0015A3FD push 0xD60FB3D
        c.ecx = c.edi;  // 0015A402 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A409);  // 0015A404 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015A409 mov eax, [eax]
    Push(c, c.eax);  // 0015A40B push eax
    c.ecx = c.esp + 0x120u;  // 0015A40C lea ecx, [esp+0x120]
    Push(c, c.ecx);  // 0015A413 push ecx
    CallAt(c, R32(0x922B20u), 0x0015A41A);  // 0015A414 call [0x00922B20]
    c.edx = R32(c.eax);  // 0015A41A mov edx, [eax]
    W32(c.esp + 0x8Cu, c.edx);  // 0015A41C mov [esp+0x8C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0015A423 mov ecx, [eax+0x04]
    W32(c.esp + 0x90u, c.ecx);  // 0015A426 mov [esp+0x90], ecx
    c.edx = R32(c.eax + 0x8u);  // 0015A42D mov edx, [eax+0x08]
    c.eax = c.esp + 0x130u;  // 0015A430 lea eax, [esp+0x130]
    Push(c, c.esi);  // 0015A437 push esi
    Push(c, c.eax);  // 0015A438 push eax
    W32(c.esp + 0x9Cu, c.edx);  // 0015A439 mov [esp+0x9C], edx
    CallAt(c, R32(0x922B20u), 0x0015A446);  // 0015A440 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015A446 mov ecx, [eax]
    W32(c.esp + 0xB8u, c.ecx);  // 0015A448 mov [esp+0xB8], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015A44F mov edx, [eax+0x04]
    W32(c.esp + 0xBCu, c.edx);  // 0015A452 mov [esp+0xBC], edx
    c.eax = R32(c.eax + 0x8u);  // 0015A459 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x94u;  // 0015A45C lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0015A463 push ecx
    c.edx = c.esp + 0xBCu;  // 0015A464 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 0015A46B push edx
    W32(c.esp + 0xC8u, c.eax);  // 0015A46C mov [esp+0xC8], eax
    CallAt(c, R32(0x922268u), 0x0015A479);  // 0015A473 call [0x00922268]
    c.esp = c.esp + 0x18u;  // 0015A479 add esp, 0x18
    c.eax = c.esp + 0x54u;  // 0015A47C lea eax, [esp+0x54]
    Push(c, c.eax);  // 0015A480 push eax
    FstpF(c, c.esp + 0x18u);  // 0015A481 fstp [esp+0x18]
    Push(c, c.esi);  // 0015A485 push esi
    CallAt(c, 0x0011DB20, 0x0015A48B);  // 0015A486 call 0x0011DB20
    c.edi = c.eax;  // 0015A48B mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A48D add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A492 jnz 0x0015A499
        c.edi = 0x922E94u;  // 0015A494 mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A499 push 0xD60FB3D
    c.ecx = c.edi;  // 0015A49E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A4A5);  // 0015A4A0 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A4A7 jnz 0x0015A4B6
        Push(c, c.ebp);  // 0015A4A9 push ebp
        Push(c, 0xD60FB3Du);  // 0015A4AA push 0xD60FB3D
        c.ecx = c.edi;  // 0015A4AF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A4B6);  // 0015A4B1 call 0x0011EA10
    }
    c.ecx = c.eax;  // 0015A4B6 mov ecx, eax
    CallAt(c, 0x00119EF0, 0x0015A4BD);  // 0015A4B8 call 0x00119EF0
    Push(c, 0x7FA63Cu);  // 0015A4BD push 0x7FA63C
    Push(c, c.eax);  // 0015A4C2 push eax
    W32(c.esp + 0x18Cu, 0x1u);  // 0015A4C3 mov dword ptr [esp+0x18C], 0x01
    CallAt(c, 0x0011D7C0, 0x0015A4D3);  // 0015A4CE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015A4D3 add esp, 0x08
    c.ecx = c.esp + 0x54u;  // 0015A4D6 lea ecx, [esp+0x54]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0015A4DA mov bl, al
    W32(c.esp + 0x184u, 0xFFFFFFFFu);  // 0015A4DC mov dword ptr [esp+0x184], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015A4EC);  // 0015A4E7 call 0x0011D640
    Push(c, c.esi);  // 0015A4EC push esi
    CallAt(c, 0x0011DB20, 0x0015A4F2);  // 0015A4ED call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015A4F2 add esp, 0x04
    ua = (c.ebx & 0xFF);
    c.edi = c.eax;  // 0015A4F7 mov edi, eax
    if (ua != 0) {  // 0015A4F9 jz 0x0015A5B2
        if (c.edi == c.ebp) {  // 0015A501 jnz 0x0015A508
            c.edi = 0x922E94u;  // 0015A503 mov edi, 0x922E94
        }
        Push(c, 0xD60FB3Du);  // 0015A508 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A50D mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015A514);  // 0015A50F call 0x0011DB70
        if (c.eax == c.ebp) {  // 0015A516 jnz 0x0015A525
            Push(c, c.ebp);  // 0015A518 push ebp
            Push(c, 0xD60FB3Du);  // 0015A519 push 0xD60FB3D
            c.ecx = c.edi;  // 0015A51E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015A525);  // 0015A520 call 0x0011EA10
        }
        c.edx = R32(c.eax);  // 0015A525 mov edx, [eax]
        Push(c, c.ecx);  // 0015A527 push ecx
        c.ecx = c.esp;  // 0015A528 mov ecx, esp
        W32(c.esp + 0x14u, c.esp);  // 0015A52A mov [esp+0x14], esp
        Push(c, c.ecx);  // 0015A52E push ecx
        c.eax = c.esp;  // 0015A52F mov eax, esp
        W32(c.ecx, c.edx);  // 0015A531 mov [ecx], edx
        W32(c.eax, c.esi);  // 0015A533 mov [eax], esi
        c.eax = c.esp + 0x148u;  // 0015A535 lea eax, [esp+0x148]
        W32(c.esp + 0x18u, c.esp);  // 0015A53C mov [esp+0x18], esp
        Push(c, c.eax);  // 0015A540 push eax
        CallAt(c, 0x0012FA80, 0x0015A546);  // 0015A541 call 0x0012FA80
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 0015A546 movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 0015A54B movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.eax));  // 0015A550 movss xmm2, dword ptr [eax]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 0015A554 addss xmm0, [0x007E5BF0]
        Push(c, c.esi);  // 0015A55C push esi
        W32(c.esp + 0xD0u, c.xmm[2].u[0]);  // 0015A55D movss [esp+0xD0], xmm2
        W32(c.esp + 0xD4u, c.xmm[1].u[0]);  // 0015A566 movss [esp+0xD4], xmm1
        W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0015A56F movss [esp+0xD8], xmm0
        CallAt(c, 0x0011DB20, 0x0015A57D);  // 0015A578 call 0x0011DB20
        c.edi = c.eax;  // 0015A57D mov edi, eax
        c.esp = c.esp + 0x10u;  // 0015A57F add esp, 0x10
        if (c.edi == c.ebp) {  // 0015A584 jnz 0x0015A58B
            c.edi = 0x922E94u;  // 0015A586 mov edi, 0x922E94
        }
        Push(c, 0xD60FB3Du);  // 0015A58B push 0xD60FB3D
        c.ecx = c.edi;  // 0015A590 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015A597);  // 0015A592 call 0x0011DB70
        if (c.eax == c.ebp) {  // 0015A599 jnz 0x0015A5A8
            Push(c, c.ebp);  // 0015A59B push ebp
            Push(c, 0xD60FB3Du);  // 0015A59C push 0xD60FB3D
            c.ecx = c.edi;  // 0015A5A1 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015A5A8);  // 0015A5A3 call 0x0011EA10
        }
        c.ecx = c.esp + 0xC0u;  // 0015A5A8 lea ecx, [esp+0xC0]
        Push(c, c.ecx);  // 0015A5AF push ecx
        goto loc_0015A62D;  // 0015A5B0 jmp 0x0015A62D
    }
    if (c.edi == c.ebp) {  // 0015A5B4 jnz 0x0015A5BB
        c.edi = 0x922E94u;  // 0015A5B6 mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A5BB push 0xD60FB3D
    c.ecx = c.edi;  // 0015A5C0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A5C7);  // 0015A5C2 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A5C9 jnz 0x0015A5D8
        Push(c, c.ebp);  // 0015A5CB push ebp
        Push(c, 0xD60FB3Du);  // 0015A5CC push 0xD60FB3D
        c.ecx = c.edi;  // 0015A5D1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A5D8);  // 0015A5D3 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0015A5D8 mov edx, [eax]
    Push(c, c.ecx);  // 0015A5DA push ecx
    c.ecx = c.esp;  // 0015A5DB mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0015A5DD mov [esp+0x14], esp
    Push(c, c.ecx);  // 0015A5E1 push ecx
    c.eax = c.esp;  // 0015A5E2 mov eax, esp
    W32(c.ecx, c.edx);  // 0015A5E4 mov [ecx], edx
    W32(c.eax, c.esi);  // 0015A5E6 mov [eax], esi
    c.eax = c.esp + 0x160u;  // 0015A5E8 lea eax, [esp+0x160]
    W32(c.esp + 0x18u, c.esp);  // 0015A5EF mov [esp+0x18], esp
    Push(c, c.eax);  // 0015A5F3 push eax
loc_0015A5F4:
    CallAt(c, 0x0012FA80, 0x0015A5F9);  // 0015A5F4 call 0x0012FA80
    Push(c, c.esi);  // 0015A5F9 push esi
    c.ebx = c.eax;  // 0015A5FA mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0015A601);  // 0015A5FC call 0x0011DB20
    c.edi = c.eax;  // 0015A601 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0015A603 add esp, 0x10
    if (c.edi == c.ebp) {  // 0015A608 jnz 0x0015A60F
        c.edi = 0x922E94u;  // 0015A60A mov edi, 0x922E94
    }
    c.ecx = c.edi;  // 0015A60F mov ecx, edi
    Push(c, 0xD60FB3Du);  // 0015A611 push 0xD60FB3D
    CallAt(c, 0x0011DB70, 0x0015A61B);  // 0015A616 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A61D jnz 0x0015A62C
        Push(c, c.ebp);  // 0015A61F push ebp
        c.ecx = c.edi;  // 0015A620 mov ecx, edi
        Push(c, 0xD60FB3Du);  // 0015A622 push 0xD60FB3D
        CallAt(c, 0x0011EA10, 0x0015A62C);  // 0015A627 call 0x0011EA10
    }
    Push(c, c.ebx);  // 0015A62C push ebx
loc_0015A62D:
    c.eax = R32(c.eax);  // 0015A62D mov eax, [eax]
    Push(c, c.eax);  // 0015A62F push eax
    Push(c, c.esi);  // 0015A630 push esi
    CallAt(c, R32(0x9228CCu), 0x0015A637);  // 0015A631 call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 0015A637 add esp, 0x0C
loc_0015A63A:
    Push(c, c.esi);  // 0015A63A push esi
    CallAt(c, R32(0x922214u), 0x0015A641);  // 0015A63B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A641 add esp, 0x04
    if (c.eax == 0) goto loc_0015AA31;  // 0015A646 jz 0x0015AA31
    Push(c, c.esi);  // 0015A64C push esi
    CallAt(c, 0x0011DB20, 0x0015A652);  // 0015A64D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015A652 add esp, 0x04
    if (c.eax == c.ebp) goto loc_0015AA31;  // 0015A657 jz 0x0015AA31
    Push(c, 0xD60FB3Du);  // 0015A65D push 0xD60FB3D
    c.ecx = c.eax;  // 0015A662 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0015A669);  // 0015A664 call 0x0011DB70
    if (c.eax != c.ebp) {  // 0015A66B jz 0x0015A671
        c.eax = R32(c.eax);  // 0015A66D mov eax, [eax]
        goto loc_0015A673;  // 0015A66F jmp 0x0015A673
    }
    c.eax = 0u;  // 0015A671 xor eax, eax
loc_0015A673:
    Push(c, c.eax);  // 0015A673 push eax
    CallAt(c, R32(0x922214u), 0x0015A67A);  // 0015A674 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015A67A add esp, 0x04
    SetLow8(c.ecx, (c.eax != 0) ? 1u : 0u);  // 0015A67F setnz cl
    c.eax = (c.ecx & 0xFF);  // 0015A682 movzx eax, cl
    SetLow8(c.eax, (c.eax != c.ebp) ? 1u : 0u);  // 0015A687 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0015AA31;  // 0015A68C jz 0x0015AA31
    Push(c, c.esi);  // 0015A692 push esi
    CallAt(c, 0x0011DB20, 0x0015A698);  // 0015A693 call 0x0011DB20
    c.edi = c.eax;  // 0015A698 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A69A add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A69F jnz 0x0015A6A6
        c.edi = 0x922E94u;  // 0015A6A1 mov edi, 0x922E94
    }
    Push(c, 0xD60FB3Du);  // 0015A6A6 push 0xD60FB3D
    c.ecx = c.edi;  // 0015A6AB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A6B2);  // 0015A6AD call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A6B4 jnz 0x0015A6C3
        Push(c, c.ebp);  // 0015A6B6 push ebp
        Push(c, 0xD60FB3Du);  // 0015A6B7 push 0xD60FB3D
        c.ecx = c.edi;  // 0015A6BC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A6C3);  // 0015A6BE call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0015A6C3 mov edx, [eax]
    Push(c, c.ecx);  // 0015A6C5 push ecx
    c.ecx = c.esp;  // 0015A6C6 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0015A6C8 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0015A6CC push ecx
    c.eax = c.esp;  // 0015A6CD mov eax, esp
    W32(c.ecx, c.edx);  // 0015A6CF mov [ecx], edx
    W32(c.eax, c.esi);  // 0015A6D1 mov [eax], esi
    c.eax = c.esp + 0x23u;  // 0015A6D3 lea eax, [esp+0x23]
    W32(c.esp + 0x18u, c.esp);  // 0015A6D7 mov [esp+0x18], esp
    Push(c, c.eax);  // 0015A6DB push eax
    CallAt(c, 0x0012FF60, 0x0015A6E1);  // 0015A6DC call 0x0012FF60
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015A6E1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 0015A6E3 add esp, 0x0C
    if ((c.ecx & 0xFF) == 0) goto loc_0015AA31;  // 0015A6E8 jz 0x0015AA31
    Push(c, c.esi);  // 0015A6EE push esi
    CallAt(c, 0x0011DB20, 0x0015A6F4);  // 0015A6EF call 0x0011DB20
    c.edi = c.eax;  // 0015A6F4 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015A6F6 add esp, 0x04
    if (c.edi == c.ebp) {  // 0015A6FB jnz 0x0015A702
        c.edi = 0x922E94u;  // 0015A6FD mov edi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 0015A702 push 0x93C3CF6C
    c.ecx = c.edi;  // 0015A707 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A70E);  // 0015A709 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A710 jnz 0x0015A724
        c.eax = R32(0x922EC0u);  // 0015A712 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015A717 push eax
        Push(c, 0x93C3CF6Cu);  // 0015A718 push 0x93C3CF6C
        c.ecx = c.edi;  // 0015A71D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A724);  // 0015A71F call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015A724 mov eax, [eax]
    c.ebx = R32(c.esp + 0x14u);  // 0015A726 mov ebx, [esp+0x14]
    W32(c.esp + 0x10u, c.ebx);  // 0015A72A mov [esp+0x10], ebx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015A72E cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 0015A737 jbe 0x0015A740
        c.eax = 0x1u;  // 0015A739 mov eax, 0x01
        goto loc_0015A742;  // 0015A73E jmp 0x0015A742
    }
    c.eax = 0u;  // 0015A740 xor eax, eax
loc_0015A742:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015A742 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0015A74D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015AA31;  // 0015A751 jnp 0x0015AA31
    Push(c, 0x8389C0u);  // 0015A757 push 0x8389C0
    c.ecx = c.esp + 0x20u;  // 0015A75C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0015A765);  // 0015A760 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0015A765 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x1Cu;  // 0015A76D lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0015A771 push ecx
    c.edx = c.esp + 0x34u;  // 0015A772 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0015A776 push edx
    Push(c, c.esi);  // 0015A777 push esi
    W32(c.esp + 0x190u, 0x2u);  // 0015A778 mov dword ptr [esp+0x190], 0x02
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0015A783 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0015A789 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0015A78F movss [esp+0x44], xmm0
    CallAt(c, R32(0x92261Cu), 0x0015A79B);  // 0015A795 call [0x0092261C]
    c.ecx = R32(c.esp + 0x40u);  // 0015A79B mov ecx, [esp+0x40]
    c.eax = R32(c.esp + 0x3Cu);  // 0015A79F mov eax, [esp+0x3C]
    c.edx = R32(c.esp + 0x44u);  // 0015A7A3 mov edx, [esp+0x44]
    W32(c.esp + 0x34u, c.ecx);  // 0015A7A7 mov [esp+0x34], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 0015A7AB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 0015A7AE add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0015A7B1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x24u, c.eax);  // 0015A7B5 mov [esp+0x24], eax
    W32(c.esp + 0x2Cu, c.edx);  // 0015A7B9 mov [esp+0x2C], edx
    W32(c.esp + 0x184u, c.edi);  // 0015A7BD mov [esp+0x184], edi
    CallAt(c, 0x0011D640, 0x0015A7C9);  // 0015A7C4 call 0x0011D640
    Push(c, 0x8389C0u);  // 0015A7C9 push 0x8389C0
    c.ecx = c.esp + 0x24u;  // 0015A7CE lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0015A7D7);  // 0015A7D2 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0015A7D7 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x20u;  // 0015A7DF lea eax, [esp+0x20]
    Push(c, c.eax);  // 0015A7E3 push eax
    c.ecx = c.esp + 0x4Cu;  // 0015A7E4 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0015A7E8 push ecx
    Push(c, c.esi);  // 0015A7E9 push esi
    W32(c.esp + 0x190u, 0x3u);  // 0015A7EA mov dword ptr [esp+0x190], 0x03
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0015A7F5 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0015A7FB movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0015A801 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x922620u), 0x0015A80D);  // 0015A807 call [0x00922620]
    c.ecx = R32(c.esp + 0x5Cu);  // 0015A80D mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x54u);  // 0015A811 mov edx, [esp+0x54]
    c.eax = R32(c.esp + 0x58u);  // 0015A815 mov eax, [esp+0x58]
    W32(c.esp + 0xECu, c.ecx);  // 0015A819 mov [esp+0xEC], ecx
    c.esp = c.esp + 0xCu;  // 0015A820 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 0015A823 lea ecx, [esp+0x20]
    W32(c.esp + 0xD8u, c.edx);  // 0015A827 mov [esp+0xD8], edx
    W32(c.esp + 0xDCu, c.eax);  // 0015A82E mov [esp+0xDC], eax
    W32(c.esp + 0x184u, c.edi);  // 0015A835 mov [esp+0x184], edi
    CallAt(c, 0x0011D640, 0x0015A841);  // 0015A83C call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 0015A841 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0xD8u;  // 0015A849 lea edx, [esp+0xD8]
    Push(c, c.edx);  // 0015A850 push edx
    c.eax = c.esp + 0x40u;  // 0015A851 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0015A855 push eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0015A856 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0015A85C movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0015A862 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x0015A86E);  // 0015A868 call [0x00922290]
    c.ecx = R32(c.esp + 0x44u);  // 0015A86E mov ecx, [esp+0x44]
    c.edx = R32(c.esp + 0x48u);  // 0015A872 mov edx, [esp+0x48]
    c.eax = R32(c.esp + 0x4Cu);  // 0015A876 mov eax, [esp+0x4C]
    Push(c, c.esi);  // 0015A87A push esi
    W32(c.esp + 0x6Cu, c.ecx);  // 0015A87B mov [esp+0x6C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0015A87F mov [esp+0x70], edx
    W32(c.esp + 0x74u, c.eax);  // 0015A883 mov [esp+0x74], eax
    CallAt(c, 0x0011DB20, 0x0015A88C);  // 0015A887 call 0x0011DB20
    c.edi = c.eax;  // 0015A88C mov edi, eax
    c.esp = c.esp + 0xCu;  // 0015A88E add esp, 0x0C
    if (c.edi == c.ebp) {  // 0015A893 jnz 0x0015A89A
        c.edi = 0x922E94u;  // 0015A895 mov edi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 0015A89A push 0x93C3CF6C
    c.ecx = c.edi;  // 0015A89F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015A8A6);  // 0015A8A1 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015A8A8 jnz 0x0015A8BC
        c.eax = R32(0x922EC0u);  // 0015A8AA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015A8AF push eax
        Push(c, 0x93C3CF6Cu);  // 0015A8B0 push 0x93C3CF6C
        c.ecx = c.edi;  // 0015A8B5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015A8BC);  // 0015A8B7 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0015A8BC cvtsi2ss xmm0, [eax]
    LoadSS(c, 3, R32(c.esp + 0x2Cu));  // 0015A8C0 movss xmm3, dword ptr [esp+0x2C]
    c.xmm[1] = c.xmm[0];  // 0015A8C6 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x68u));  // 0015A8C9 mulss xmm1, [esp+0x68]
    c.xmm[2] = c.xmm[0];  // 0015A8CF movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x64u));  // 0015A8D2 mulss xmm2, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 0015A8D8 mulss xmm0, [esp+0x60]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 0015A8DE addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0015A8E2 movss xmm1, dword ptr [esp+0x28]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0015A8E8 addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x24u));  // 0015A8EC movss xmm2, dword ptr [esp+0x24]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0015A8F2 addss xmm2, xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0015A8F6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 0015A8FE push ebp
    c.ecx = c.esp + 0x108u;  // 0015A8FF lea ecx, [esp+0x108]
    W32(c.esp + 0x7Cu, c.xmm[2].u[0]);  // 0015A906 movss [esp+0x7C], xmm2
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 0015A90C movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[3].u[0]);  // 0015A915 movss [esp+0x84], xmm3
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0015A91E movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 0015A927 movss [esp+0xF0], xmm0
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 0015A930 movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.ebp);  // 0015A939 mov [esp+0xF8], ebp
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 0015A940 movss [esp+0xFC], xmm0
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 0015A949 movss [esp+0x100], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 0015A952 movss [esp+0x104], xmm0
    CallAt(c, 0x0011D5D0, 0x0015A960);  // 0015A95B call 0x0011D5D0
    Push(c, c.esi);  // 0015A960 push esi
    Push(c, c.ebp);  // 0015A961 push ebp
    c.ecx = c.esp + 0x80u;  // 0015A962 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0015A969 push ecx
    c.edx = c.esp + 0x30u;  // 0015A96A lea edx, [esp+0x30]
    Push(c, c.edx);  // 0015A96E push edx
    c.eax = c.esp + 0xF4u;  // 0015A96F lea eax, [esp+0xF4]
    Push(c, c.eax);  // 0015A976 push eax
    W32(c.esp + 0x198u, 0x4u);  // 0015A977 mov dword ptr [esp+0x198], 0x04
    CallAt(c, R32(0x922414u), 0x0015A988);  // 0015A982 call [0x00922414]
    c.ecx = c.esp + 0x38u;  // 0015A988 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0015A98C push ecx
    c.edx = c.esp + 0x100u;  // 0015A98D lea edx, [esp+0x100]
    Push(c, c.edx);  // 0015A994 push edx
    CallAt(c, R32(0x922268u), 0x0015A99B);  // 0015A995 call [0x00922268]
    W32(c.esp + 0x2Cu, c.ebx);  // 0015A99B mov [esp+0x2C], ebx
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0015A99F fld [esp+0x2C]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0015A9A3 fxch st1
    c.esp = c.esp + 0x1Cu;  // 0015A9A5 add esp, 0x1C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0015A9A8 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0015A9AA fstp st0
    if (da > db) {  // 0015A9AC jbe 0x0015A9B5
        c.eax = 0x1u;  // 0015A9AE mov eax, 0x01
        goto loc_0015A9B7;  // 0015A9B3 jmp 0x0015A9B7
    }
    c.eax = 0u;  // 0015A9B5 xor eax, eax
loc_0015A9B7:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015A9B7 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0015A9C2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0015A9C6 jp 0x0015AA0B
        Push(c, c.esi);  // 0015A9C8 push esi
        CallAt(c, 0x0011DB20, 0x0015A9CE);  // 0015A9C9 call 0x0011DB20
        c.edi = c.eax;  // 0015A9CE mov edi, eax
        c.esp = c.esp + 0x4u;  // 0015A9D0 add esp, 0x04
        if (c.edi == c.ebp) {  // 0015A9D5 jnz 0x0015A9DC
            c.edi = 0x922E94u;  // 0015A9D7 mov edi, 0x922E94
        }
        Push(c, 0x185DADCAu);  // 0015A9DC push 0x185DADCA
        c.ecx = c.edi;  // 0015A9E1 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015A9E8);  // 0015A9E3 call 0x0011DB70
        if (c.eax == c.ebp) {  // 0015A9EA jnz 0x0015AA06
            SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015A9EC mov al, byte ptr [0x00922ED0]
            W8(c.esp + 0x58u, uint8_t((c.eax & 0xFF)));  // 0015A9F1 mov byte ptr [esp+0x58], al
            c.ecx = R32(c.esp + 0x58u);  // 0015A9F5 mov ecx, [esp+0x58]
            Push(c, c.ecx);  // 0015A9F9 push ecx
            Push(c, 0x185DADCAu);  // 0015A9FA push 0x185DADCA
            c.ecx = c.edi;  // 0015A9FF mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015AA06);  // 0015AA01 call 0x0011EA10
        }
        if (uint32_t(R8(c.eax)) == 0x0u) goto loc_0015AA1A;  // 0015AA09 jz 0x0015AA1A
    }
    Push(c, 0xAC1C7BACu);  // 0015AA0B push 0xAC1C7BAC
    Push(c, c.esi);  // 0015AA10 push esi
    CallAt(c, R32(0x9221A4u), 0x0015AA17);  // 0015AA11 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0015AA17 add esp, 0x08
loc_0015AA1A:
    c.ecx = c.esp + 0x104u;  // 0015AA1A lea ecx, [esp+0x104]
    W32(c.esp + 0x184u, 0xFFFFFFFFu);  // 0015AA21 mov dword ptr [esp+0x184], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015AA31);  // 0015AA2C call 0x0011D640
loc_0015AA31:
    Push(c, 0x3E4CCCCDu);  // 0015AA31 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0015AA3B);  // 0015AA36 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015AA3B add esp, 0x04
    goto loc_00159ED0;  // 0015AA3E jmp 0x00159ED0
}

// BroScr_SetupFlak88s (0015E7F0): the level's flak guns set up: the script_model and script_vehicle entities with a Flak 88's model (xmodel/turret_flak88, its snow and broken ones) gathered, each one's animations set (flak88), its aim function picked by its type (flakair, flakairlow, controlled, flaktank, player_only) and its thread started
void BroScr_SetupFlak88s(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0015E7F0 push 0xFFFFFFFF
    Push(c, 0x36DDB9u);  // 0015E7F2 push 0x36DDB9
    c.eax = R32(c.fs_base);  // 0015E7F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015E7FD push eax
    W32(c.fs_base, c.esp);  // 0015E7FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0015E805 sub esp, 0x30
    Push(c, c.ebx);  // 0015E808 push ebx
    Push(c, c.ebp);  // 0015E809 push ebp
    c.ebp = 0u;  // 0015E80A xor ebp, ebp
    W32(c.esp + 0xCu, c.ebp);  // 0015E80C mov [esp+0x0C], ebp
    Push(c, c.esi);  // 0015E810 push esi
    Push(c, c.edi);  // 0015E811 push edi
    W32(c.esp + 0x28u, c.ebp);  // 0015E812 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0015E816 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0015E81A mov [esp+0x30], ebp
    W32(c.esp + 0x48u, c.ebp);  // 0015E81E mov [esp+0x48], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0015E822 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0015E826 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0015E82A mov [esp+0x3C], ebp
    Push(c, 0x83AB98u);  // 0015E82E push 0x83AB98
    c.ecx = c.esp + 0x1Cu;  // 0015E833 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0015E837 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011EB50, 0x0015E841);  // 0015E83C call 0x0011EB50
    Push(c, c.ebp);  // 0015E841 push ebp
    c.ecx = c.esp + 0x2Cu;  // 0015E842 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0015E846 push ecx
    c.eax = 0xA106E9BDu;  // 0015E847 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 0015E84C push eax
    c.edx = c.esp + 0x24u;  // 0015E84D lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015E851 push edx
    W8(c.esp + 0x58u, uint8_t(0x2u));  // 0015E852 mov byte ptr [esp+0x58], 0x02
    CallAt(c, 0x0011F5D0, 0x0015E85C);  // 0015E857 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0015E85C add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0015E85F lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0015E863 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0015E86D);  // 0015E868 call 0x0011D640
    Push(c, 0x83AB78u);  // 0015E86D push 0x83AB78
    c.ecx = c.esp + 0x1Cu;  // 0015E872 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0015E87B);  // 0015E876 call 0x0011EB50
    Push(c, c.ebp);  // 0015E87B push ebp
    c.ecx = c.esp + 0x38u;  // 0015E87C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0015E880 push ecx
    c.eax = 0xA106E9BDu;  // 0015E881 mov eax, 0xA106E9BD
    Push(c, c.eax);  // 0015E886 push eax
    c.edx = c.esp + 0x24u;  // 0015E887 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015E88B push edx
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0015E88C mov byte ptr [esp+0x58], 0x03
    CallAt(c, 0x0011F5D0, 0x0015E896);  // 0015E891 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0015E896 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0015E899 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0015E89D mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0015E8A7);  // 0015E8A2 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 0015E8A7 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 0015E8AB xor ecx, ecx
    c.esi = 0u;  // 0015E8AD xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0015E8B1 setnle cl
    if (c.ecx == c.ebp) goto loc_0015E8F7;  // 0015E8B6 jz 0x0015E8F7
loc_0015E8B8:
    if (c.esi < c.eax) {  // 0015E8BA jnb 0x0015E8C5
        c.eax = R32(c.esp + 0x34u);  // 0015E8BC mov eax, [esp+0x34]
        c.eax = c.eax + c.esi * 4;  // 0015E8C0 lea eax, [eax+esi*4]
        goto loc_0015E8DD;  // 0015E8C3 jmp 0x0015E8DD
    }
    c.eax = c.esi + 0x1u;  // 0015E8C5 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0015E8C8 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0015E8CB push ecx
    Push(c, c.eax);  // 0015E8CC push eax
    c.ecx = c.esp + 0x3Cu;  // 0015E8CD lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x0015E8D6);  // 0015E8D1 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 0015E8D6 mov edx, [esp+0x34]
    c.eax = c.edx + c.esi * 4;  // 0015E8DA lea eax, [edx+esi*4]
loc_0015E8DD:
    Push(c, c.eax);  // 0015E8DD push eax
    c.ecx = c.esp + 0x2Cu;  // 0015E8DE lea ecx, [esp+0x2C]
    CallAt(c, 0x00015B50, 0x0015E8E7);  // 0015E8E2 call 0x00015B50
    c.eax = R32(c.esp + 0x3Cu);  // 0015E8E7 mov eax, [esp+0x3C]
    c.esi = c.esi + 1u;  // 0015E8EB inc esi
    c.ecx = 0u;  // 0015E8EC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0015E8F0 setl cl
    if (c.ecx != c.ebp) goto loc_0015E8B8;  // 0015E8F5 jnz 0x0015E8B8
loc_0015E8F7:
    c.ecx = R32(c.esp + 0x30u);  // 0015E8F7 mov ecx, [esp+0x30]
    c.eax = 0u;  // 0015E8FB xor eax, eax
    c.esi = 0u;  // 0015E8FD xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0015E901 setnle al
    if (c.eax == c.ebp) goto loc_0015ECCF;  // 0015E906 jz 0x0015ECCF
    // 0015E90C lea esp, [esp] (filler)
loc_0015E910:
    if (c.esi >= c.ecx) {  // 0015E912 jb 0x0015E925
        c.ecx = c.esi + 0x4u;  // 0015E914 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015E917 push ecx
        c.edx = c.esi + 0x1u;  // 0015E918 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015E91B push edx
        c.ecx = c.esp + 0x30u;  // 0015E91C lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015E925);  // 0015E920 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015E925 mov eax, [esp+0x28]
    c.edx = c.esp + 0x20u;  // 0015E929 lea edx, [esp+0x20]
    c.ecx = c.eax + c.esi * 4;  // 0015E92D lea ecx, [eax+esi*4]
    Push(c, c.edx);  // 0015E930 push edx
    CallAt(c, 0x00119DE0, 0x0015E936);  // 0015E931 call 0x00119DE0
    c.edx = R32(c.esp + 0x14u);  // 0015E936 mov edx, [esp+0x14]
    c.edi = 0x1u;  // 0015E93A mov edi, 0x01
    c.edx = c.edx | c.edi;  // 0015E93F or edx, edi
    Push(c, 0x82521Cu);  // 0015E941 push 0x82521C
    Push(c, c.eax);  // 0015E946 push eax
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 0015E947 mov byte ptr [esp+0x50], 0x04
    W32(c.esp + 0x1Cu, c.edx);  // 0015E94C mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x0015E955);  // 0015E950 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015E955 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0015E9AD;  // 0015E95A jnz 0x0015E9AD
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015E960 jb 0x0015E973
        c.ecx = c.esi + 0x4u;  // 0015E962 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015E965 push ecx
        c.edx = c.esi + 0x1u;  // 0015E966 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015E969 push edx
        c.ecx = c.esp + 0x30u;  // 0015E96A lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015E973);  // 0015E96E call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015E973 mov eax, [esp+0x28]
    c.edx = c.esp + 0x1Cu;  // 0015E977 lea edx, [esp+0x1C]
    c.ecx = c.eax + c.esi * 4;  // 0015E97B lea ecx, [eax+esi*4]
    Push(c, c.edx);  // 0015E97E push edx
    CallAt(c, 0x00119DE0, 0x0015E984);  // 0015E97F call 0x00119DE0
    c.edx = R32(c.esp + 0x14u);  // 0015E984 mov edx, [esp+0x14]
    c.edx = c.edx | 0x2u;  // 0015E988 or edx, 0x02
    Push(c, 0x825200u);  // 0015E98B push 0x825200
    Push(c, c.eax);  // 0015E990 push eax
    W32(c.esp + 0x50u, 0x5u);  // 0015E991 mov dword ptr [esp+0x50], 0x05
    W32(c.esp + 0x1Cu, c.edx);  // 0015E999 mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x0015E9A2);  // 0015E99D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015E9A2 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0015E9AD;  // 0015E9A7 jnz 0x0015E9AD
    SetLow8(c.ebx, 0u);  // 0015E9A9 xor bl, bl
    goto loc_0015E9AF;  // 0015E9AB jmp 0x0015E9AF
loc_0015E9AD:
    SetLow8(c.ebx, 0x1u);  // 0015E9AD mov bl, 0x01
loc_0015E9AF:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x48u, 0x4u);  // 0015E9B4 mov dword ptr [esp+0x48], 0x04
    if ((ua & ub) != 0) {  // 0015E9BC jz 0x0015E9D2
        c.eax = R32(c.esp + 0x14u);  // 0015E9BE mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 0015E9C2 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0015E9C5 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 0015E9C9 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0015E9D2);  // 0015E9CD call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x48u, c.edi);  // 0015E9D7 mov [esp+0x48], edi
    if ((ua & ub) != 0) {  // 0015E9DB jz 0x0015E9F1
        c.eax = R32(c.esp + 0x14u);  // 0015E9DD mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0015E9E1 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x20u;  // 0015E9E4 lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 0015E9E8 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0015E9F1);  // 0015E9EC call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0015EEB1;  // 0015E9F3 jz 0x0015EEB1
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015E9FD jb 0x0015EA10
        c.ecx = c.esi + 0x4u;  // 0015E9FF lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EA02 push ecx
        c.edx = c.esi + 0x1u;  // 0015EA03 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EA06 push edx
        c.ecx = c.esp + 0x30u;  // 0015EA07 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EA10);  // 0015EA0B call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EA10 mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 0015EA14 lea eax, [eax+esi*4]
    c.eax = R32(c.eax);  // 0015EA17 mov eax, [eax]
    Push(c, 0x824654u);  // 0015EA19 push 0x824654
    Push(c, c.eax);  // 0015EA1E push eax
    CallAt(c, 0x0011DB20, 0x0015EA24);  // 0015EA1F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015EA24 add esp, 0x04
    if (c.eax == c.ebp) {  // 0015EA29 jnz 0x0015EA30
        c.eax = 0x922E94u;  // 0015EA2B mov eax, 0x922E94
    }
    Push(c, 0xB8EAFADDu);  // 0015EA30 push 0xB8EAFADD
    c.ecx = c.eax;  // 0015EA35 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0015EA3C);  // 0015EA37 call 0x00458DA0
    c.ecx = c.eax;  // 0015EA3C mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0015EA43);  // 0015EA3E call 0x0011DD20
    Push(c, 0x7F49D4u);  // 0015EA43 push 0x7F49D4
    c.ecx = c.esp + 0x1Cu;  // 0015EA48 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0015EA51);  // 0015EA4C call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x30u);
    W8(c.esp + 0x48u, uint8_t(0x6u));  // 0015EA55 mov byte ptr [esp+0x48], 0x06
    if (ua >= ub) {  // 0015EA5A jb 0x0015EA6D
        c.edx = c.esi + 0x4u;  // 0015EA5C lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015EA5F push edx
        c.eax = c.esi + 0x1u;  // 0015EA60 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015EA63 push eax
        c.ecx = c.esp + 0x30u;  // 0015EA64 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EA6D);  // 0015EA68 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 0015EA6D mov ecx, [esp+0x28]
    c.eax = c.ecx + c.esi * 4;  // 0015EA71 lea eax, [ecx+esi*4]
    c.eax = R32(c.eax);  // 0015EA74 mov eax, [eax]
    c.edx = c.esp + 0x18u;  // 0015EA76 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0015EA7A push edx
    Push(c, c.eax);  // 0015EA7B push eax
    CallAt(c, R32(0x9225F0u), 0x0015EA82);  // 0015EA7C call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015EA82 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0015EA85 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0015EA89 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0015EA93);  // 0015EA8E call 0x0011D640
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015EA97 jb 0x0015EAAA
        c.ecx = c.esi + 0x4u;  // 0015EA99 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EA9C push ecx
        c.edx = c.esi + 0x1u;  // 0015EA9D lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EAA0 push edx
        c.ecx = c.esp + 0x30u;  // 0015EAA1 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EAAA);  // 0015EAA5 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EAAA mov eax, [esp+0x28]
    c.edx = R32(c.eax + c.esi * 4);  // 0015EAAE mov edx, [eax+esi*4]
    c.eax = c.eax + c.esi * 4;  // 0015EAB1 lea eax, [eax+esi*4]
    Push(c, c.ecx);  // 0015EAB4 push ecx
    c.ecx = c.esp;  // 0015EAB5 mov ecx, esp
    c.eax = c.esp + 0x16u;  // 0015EAB7 lea eax, [esp+0x16]
    W32(c.esp + 0x28u, c.esp);  // 0015EABB mov [esp+0x28], esp
    Push(c, c.eax);  // 0015EABF push eax
    W32(c.ecx, c.edx);  // 0015EAC0 mov [ecx], edx
    CallAt(c, 0x001936B0, 0x0015EAC7);  // 0015EAC2 call 0x001936B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015EAC7 mov cl, byte ptr [eax]
    c.eax = R32(c.esp + 0x38u);  // 0015EAC9 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 0015EACD add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0015ED88;  // 0015EAD2 jz 0x0015ED88
    if (c.esi >= c.eax) {  // 0015EADA jb 0x0015EAED
        c.edx = c.esi + 0x4u;  // 0015EADC lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015EADF push edx
        c.eax = c.esi + 0x1u;  // 0015EAE0 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015EAE3 push eax
        c.ecx = c.esp + 0x30u;  // 0015EAE4 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EAED);  // 0015EAE8 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 0015EAED mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 0015EAF1 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 0015EAF4 lea eax, [ecx+esi*4]
    Push(c, 0x8251F8u);  // 0015EAF7 push 0x8251F8
    Push(c, c.ecx);  // 0015EAFC push ecx
    c.ecx = c.esp;  // 0015EAFD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015EAFF mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0015EB03 mov [ecx], edx
    CallAt(c, 0x00193680, 0x0015EB0A);  // 0015EB05 call 0x00193680
    c.esp = c.esp + 0x4u;  // 0015EB0A add esp, 0x04
    Push(c, c.eax);  // 0015EB0D push eax
    CallAt(c, 0x0011D7C0, 0x0015EB13);  // 0015EB0E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015EB13 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0015ED11;  // 0015EB18 jnz 0x0015ED11
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015EB22 jb 0x0015EB35
        c.ecx = c.esi + 0x4u;  // 0015EB24 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EB27 push ecx
        c.edx = c.esi + 0x1u;  // 0015EB28 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EB2B push edx
        c.ecx = c.esp + 0x30u;  // 0015EB2C lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EB35);  // 0015EB30 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EB35 mov eax, [esp+0x28]
    c.edx = R32(c.eax + c.esi * 4);  // 0015EB39 mov edx, [eax+esi*4]
    Push(c, 0x823538u);  // 0015EB3C push 0x823538
    Push(c, c.ecx);  // 0015EB41 push ecx
    c.eax = c.eax + c.esi * 4;  // 0015EB42 lea eax, [eax+esi*4]
    c.ecx = c.esp;  // 0015EB45 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015EB47 mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0015EB4B mov [ecx], edx
    CallAt(c, 0x00193680, 0x0015EB52);  // 0015EB4D call 0x00193680
    c.esp = c.esp + 0x4u;  // 0015EB52 add esp, 0x04
    Push(c, c.eax);  // 0015EB55 push eax
    CallAt(c, 0x0011D7C0, 0x0015EB5B);  // 0015EB56 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015EB5B add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0015ED11;  // 0015EB60 jnz 0x0015ED11
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015EB6A jb 0x0015EB7D
        c.ecx = c.esi + 0x4u;  // 0015EB6C lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EB6F push ecx
        c.edx = c.esi + 0x1u;  // 0015EB70 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EB73 push edx
        c.ecx = c.esp + 0x30u;  // 0015EB74 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EB7D);  // 0015EB78 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EB7D mov eax, [esp+0x28]
    c.edx = R32(c.eax + c.esi * 4);  // 0015EB81 mov edx, [eax+esi*4]
    Push(c, 0x8251ECu);  // 0015EB84 push 0x8251EC
    Push(c, c.ecx);  // 0015EB89 push ecx
    c.eax = c.eax + c.esi * 4;  // 0015EB8A lea eax, [eax+esi*4]
    c.ecx = c.esp;  // 0015EB8D mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015EB8F mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0015EB93 mov [ecx], edx
    CallAt(c, 0x00193680, 0x0015EB9A);  // 0015EB95 call 0x00193680
    c.esp = c.esp + 0x4u;  // 0015EB9A add esp, 0x04
    Push(c, c.eax);  // 0015EB9D push eax
    CallAt(c, 0x0011D7C0, 0x0015EBA3);  // 0015EB9E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015EBA3 add esp, 0x08
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x30u);  // 0015EBA8 mov eax, [esp+0x30]
    if (ua == 0) {  // 0015EBAC jnz 0x0015EBF4
        if (c.esi >= c.eax) {  // 0015EBB0 jb 0x0015EBC3
            c.ecx = c.esi + 0x4u;  // 0015EBB2 lea ecx, [esi+0x04]
            Push(c, c.ecx);  // 0015EBB5 push ecx
            c.edx = c.esi + 0x1u;  // 0015EBB6 lea edx, [esi+0x01]
            Push(c, c.edx);  // 0015EBB9 push edx
            c.ecx = c.esp + 0x30u;  // 0015EBBA lea ecx, [esp+0x30]
            CallAt(c, 0x00015A90, 0x0015EBC3);  // 0015EBBE call 0x00015A90
        }
        c.eax = R32(c.esp + 0x28u);  // 0015EBC3 mov eax, [esp+0x28]
        c.edx = R32(c.eax + c.esi * 4);  // 0015EBC7 mov edx, [eax+esi*4]
        Push(c, 0x823544u);  // 0015EBCA push 0x823544
        Push(c, c.ecx);  // 0015EBCF push ecx
        c.eax = c.eax + c.esi * 4;  // 0015EBD0 lea eax, [eax+esi*4]
        c.ecx = c.esp;  // 0015EBD3 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0015EBD5 mov [esp+0x2C], esp
        W32(c.ecx, c.edx);  // 0015EBD9 mov [ecx], edx
        CallAt(c, 0x00193680, 0x0015EBE0);  // 0015EBDB call 0x00193680
        c.esp = c.esp + 0x4u;  // 0015EBE0 add esp, 0x04
        Push(c, c.eax);  // 0015EBE3 push eax
        CallAt(c, 0x0011D7C0, 0x0015EBE9);  // 0015EBE4 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0015EBE9 add esp, 0x08
        ua = (c.eax & 0xFF);
        c.eax = R32(c.esp + 0x30u);  // 0015EBEE mov eax, [esp+0x30]
        if (ua == 0) goto loc_0015EC63;  // 0015EBF2 jz 0x0015EC63
    }
    if (c.esi >= c.eax) {  // 0015EBF6 jb 0x0015EC09
        c.ecx = c.esi + 0x4u;  // 0015EBF8 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EBFB push ecx
        c.edx = c.esi + 0x1u;  // 0015EBFC lea edx, [esi+0x01]
        c.ecx = c.esp + 0x2Cu;  // 0015EBFF lea ecx, [esp+0x2C]
        Push(c, c.edx);  // 0015EC03 push edx
        CallAt(c, 0x00015A90, 0x0015EC09);  // 0015EC04 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EC09 mov eax, [esp+0x28]
    c.edx = R32(c.eax + c.esi * 4);  // 0015EC0D mov edx, [eax+esi*4]
    Push(c, c.ecx);  // 0015EC10 push ecx
    c.eax = c.eax + c.esi * 4;  // 0015EC11 lea eax, [eax+esi*4]
    c.ecx = c.esp;  // 0015EC14 mov ecx, esp
    W32(c.ecx, c.edx);  // 0015EC16 mov [ecx], edx
    W32(c.esp + 0x28u, c.esp);  // 0015EC18 mov [esp+0x28], esp
    CallAt(c, 0x0012E800, 0x0015EC21);  // 0015EC1C call 0x0012E800
    W32(c.eax, 0x140BD0u);  // 0015EC21 mov dword ptr [eax], 0x140BD0
    c.eax = R32(c.esp + 0x34u);  // 0015EC27 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 0015EC2B add esp, 0x04
    if (c.esi >= c.eax) {  // 0015EC30 jb 0x0015EC43
        c.ecx = c.esi + 0x4u;  // 0015EC32 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EC35 push ecx
        c.edx = c.esi + 0x1u;  // 0015EC36 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EC39 push edx
        c.ecx = c.esp + 0x30u;  // 0015EC3A lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EC43);  // 0015EC3E call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EC43 mov eax, [esp+0x28]
    c.edx = R32(c.eax + c.esi * 4);  // 0015EC47 mov edx, [eax+esi*4]
    Push(c, c.ecx);  // 0015EC4A push ecx
    c.eax = c.eax + c.esi * 4;  // 0015EC4B lea eax, [eax+esi*4]
    c.ecx = c.esp;  // 0015EC4E mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0015EC50 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 0015EC54 mov [ecx], edx
    CallAt(c, 0x0012ACC0, 0x0015EC5B);  // 0015EC56 call 0x0012ACC0
    c.esp = c.esp + 0x4u;  // 0015EC5B add esp, 0x04
    goto loc_0015EE2E;  // 0015EC5E jmp 0x0015EE2E
loc_0015EC63:
    if (c.esi >= c.eax) {  // 0015EC65 jb 0x0015EC78
        c.ecx = c.esi + 0x4u;  // 0015EC67 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EC6A push ecx
        c.edx = c.esi + 0x1u;  // 0015EC6B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EC6E push edx
        c.ecx = c.esp + 0x30u;  // 0015EC6F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EC78);  // 0015EC73 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EC78 mov eax, [esp+0x28]
    c.edx = R32(c.eax + c.esi * 4);  // 0015EC7C mov edx, [eax+esi*4]
    Push(c, 0x8251E0u);  // 0015EC7F push 0x8251E0
    Push(c, c.ecx);  // 0015EC84 push ecx
    c.eax = c.eax + c.esi * 4;  // 0015EC85 lea eax, [eax+esi*4]
    c.ecx = c.esp;  // 0015EC88 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015EC8A mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0015EC8E mov [ecx], edx
    CallAt(c, 0x00193680, 0x0015EC95);  // 0015EC90 call 0x00193680
    c.esp = c.esp + 0x4u;  // 0015EC95 add esp, 0x04
    Push(c, c.eax);  // 0015EC98 push eax
    CallAt(c, 0x0011D7C0, 0x0015EC9E);  // 0015EC99 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015EC9E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0015EE34;  // 0015ECA3 jz 0x0015EE34
    Push(c, c.esi);  // 0015ECA9 push esi
    c.ecx = c.esp + 0x2Cu;  // 0015ECAA lea ecx, [esp+0x2C]
    CallAt(c, 0x0045CB70, 0x0015ECB3);  // 0015ECAE call 0x0045CB70
    c.eax = R32(c.eax);  // 0015ECB3 mov eax, [eax]
    Push(c, c.ecx);  // 0015ECB5 push ecx
    c.ecx = c.esp;  // 0015ECB6 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0015ECB8 mov [esp+0x28], esp
    Push(c, 0x15B990u);  // 0015ECBC push 0x15B990
    Push(c, c.ebp);  // 0015ECC1 push ebp
    Push(c, c.ebp);  // 0015ECC2 push ebp
    Push(c, c.ebp);  // 0015ECC3 push ebp
    Push(c, c.ebp);  // 0015ECC4 push ebp
    W32(c.ecx, c.eax);  // 0015ECC5 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0015ECCC);  // 0015ECC7 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0015ECCC add esp, 0x18
loc_0015ECCF:
    c.eax = R32(c.esp + 0x34u);  // 0015ECCF mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0015ECD5 mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 0015ECDA jz 0x0015ECE5
        Push(c, c.eax);  // 0015ECDC push eax
        CallAt(c, 0x002F5E10, 0x0015ECE2);  // 0015ECDD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0015ECE2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0015ECE5 mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0015ECEB mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 0015ECF3 jz 0x0015ECFE
        Push(c, c.eax);  // 0015ECF5 push eax
        CallAt(c, 0x002F5E10, 0x0015ECFB);  // 0015ECF6 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0015ECFB add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 0015ECFE mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0015ED02 pop edi
    c.esi = Pop(c);  // 0015ED03 pop esi
    c.ebp = Pop(c);  // 0015ED04 pop ebp
    W32(c.fs_base, c.ecx);  // 0015ED05 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0015ED0C pop ebx
    c.esp = c.esp + 0x3Cu;  // 0015ED0D add esp, 0x3C
    return Ret(c);  // 0015ED10 ret
loc_0015ED11:
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015ED15 jb 0x0015ED28
        c.ecx = c.esi + 0x4u;  // 0015ED17 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015ED1A push ecx
        c.edx = c.esi + 0x1u;  // 0015ED1B lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015ED1E push edx
        c.ecx = c.esp + 0x30u;  // 0015ED1F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015ED28);  // 0015ED23 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015ED28 mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 0015ED2C lea eax, [eax+esi*4]
    c.eax = R32(c.eax);  // 0015ED2F mov eax, [eax]
    Push(c, c.eax);  // 0015ED31 push eax
    CallAt(c, 0x0011DB20, 0x0015ED37);  // 0015ED32 call 0x0011DB20
    c.edi = c.eax;  // 0015ED37 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015ED39 add esp, 0x04
    if (c.edi == c.ebp) {  // 0015ED3E jnz 0x0015ED45
        c.edi = 0x922E94u;  // 0015ED40 mov edi, 0x922E94
    }
    Push(c, 0x2F31323Bu);  // 0015ED45 push 0x2F31323B
    c.ecx = c.edi;  // 0015ED4A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015ED51);  // 0015ED4C call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015ED53 jnz 0x0015ED62
        Push(c, c.ebp);  // 0015ED55 push ebp
        Push(c, 0x2F31323Bu);  // 0015ED56 push 0x2F31323B
        c.ecx = c.edi;  // 0015ED5B mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015ED62);  // 0015ED5D call 0x0011EA10
    }
    W32(c.eax, 0x140FC0u);  // 0015ED62 mov dword ptr [eax], 0x140FC0
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015ED6C jb 0x0015ED7F
        c.edx = c.esi + 0x4u;  // 0015ED6E lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015ED71 push edx
        c.eax = c.esi + 0x1u;  // 0015ED72 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015ED75 push eax
        c.ecx = c.esp + 0x30u;  // 0015ED76 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015ED7F);  // 0015ED7A call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 0015ED7F mov ecx, [esp+0x28]
    c.eax = c.ecx + c.esi * 4;  // 0015ED83 lea eax, [ecx+esi*4]
    goto loc_0015EDFB;  // 0015ED86 jmp 0x0015EDFB
loc_0015ED88:
    if (c.esi >= c.eax) {  // 0015ED8A jb 0x0015ED9D
        c.eax = c.esi + 0x4u;  // 0015ED8C lea eax, [esi+0x04]
        Push(c, c.eax);  // 0015ED8F push eax
        c.ecx = c.esi + 0x1u;  // 0015ED90 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0015ED93 push ecx
        c.ecx = c.esp + 0x30u;  // 0015ED94 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015ED9D);  // 0015ED98 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x28u);  // 0015ED9D mov edx, [esp+0x28]
    c.eax = c.edx + c.esi * 4;  // 0015EDA1 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0015EDA4 mov eax, [eax]
    Push(c, c.eax);  // 0015EDA6 push eax
    CallAt(c, 0x0011DB20, 0x0015EDAC);  // 0015EDA7 call 0x0011DB20
    c.edi = c.eax;  // 0015EDAC mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015EDAE add esp, 0x04
    if (c.edi == c.ebp) {  // 0015EDB3 jnz 0x0015EDBA
        c.edi = 0x922E94u;  // 0015EDB5 mov edi, 0x922E94
    }
    Push(c, 0x2F31323Bu);  // 0015EDBA push 0x2F31323B
    c.ecx = c.edi;  // 0015EDBF mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015EDC6);  // 0015EDC1 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015EDC8 jnz 0x0015EDD7
        Push(c, c.ebp);  // 0015EDCA push ebp
        Push(c, 0x2F31323Bu);  // 0015EDCB push 0x2F31323B
        c.ecx = c.edi;  // 0015EDD0 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015EDD7);  // 0015EDD2 call 0x0011EA10
    }
    W32(c.eax, 0x140BD0u);  // 0015EDD7 mov dword ptr [eax], 0x140BD0
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015EDE1 jb 0x0015EDF4
        c.ecx = c.esi + 0x4u;  // 0015EDE3 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015EDE6 push ecx
        c.edx = c.esi + 0x1u;  // 0015EDE7 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015EDEA push edx
        c.ecx = c.esp + 0x30u;  // 0015EDEB lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EDF4);  // 0015EDEF call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 0015EDF4 mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 0015EDF8 lea eax, [eax+esi*4]
loc_0015EDFB:
    c.eax = R32(c.eax);  // 0015EDFB mov eax, [eax]
    Push(c, c.eax);  // 0015EDFD push eax
    CallAt(c, 0x0011DB20, 0x0015EE03);  // 0015EDFE call 0x0011DB20
    c.edi = c.eax;  // 0015EE03 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015EE05 add esp, 0x04
    if (c.edi == c.ebp) {  // 0015EE0A jnz 0x0015EE11
        c.edi = 0x922E94u;  // 0015EE0C mov edi, 0x922E94
    }
    c.ecx = c.edi;  // 0015EE11 mov ecx, edi
    Push(c, 0xC511E266u);  // 0015EE13 push 0xC511E266
    CallAt(c, 0x0011DB70, 0x0015EE1D);  // 0015EE18 call 0x0011DB70
    if (c.eax != c.ebp) goto loc_0015EE2E;  // 0015EE1F jnz 0x0015EE2E
    Push(c, c.ebp);  // 0015EE21 push ebp
    c.ecx = c.edi;  // 0015EE22 mov ecx, edi
    Push(c, 0xC511E266u);  // 0015EE24 push 0xC511E266
    CallAt(c, 0x0011EA10, 0x0015EE2E);  // 0015EE29 call 0x0011EA10
loc_0015EE2E:
    W32(c.eax, 0x1204A0u);  // 0015EE2E mov dword ptr [eax], 0x1204A0
loc_0015EE34:
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015EE38 jb 0x0015EE4B
        c.edx = c.esi + 0x4u;  // 0015EE3A lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015EE3D push edx
        c.eax = c.esi + 0x1u;  // 0015EE3E lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015EE41 push eax
        c.ecx = c.esp + 0x30u;  // 0015EE42 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EE4B);  // 0015EE46 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 0015EE4B mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 0015EE4F mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 0015EE52 lea eax, [ecx+esi*4]
    Push(c, c.ecx);  // 0015EE55 push ecx
    c.ecx = c.esp;  // 0015EE56 mov ecx, esp
    c.eax = c.esp + 0x17u;  // 0015EE58 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0015EE5C mov [esp+0x28], esp
    Push(c, c.eax);  // 0015EE60 push eax
    W32(c.ecx, c.edx);  // 0015EE61 mov [ecx], edx
    CallAt(c, 0x001936B0, 0x0015EE68);  // 0015EE63 call 0x001936B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0015EE68 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015EE6A add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0015EEB1;  // 0015EE6F jz 0x0015EEB1
    if (c.esi >= R32(c.esp + 0x30u)) {  // 0015EE75 jb 0x0015EE88
        c.edx = c.esi + 0x4u;  // 0015EE77 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015EE7A push edx
        c.eax = c.esi + 0x1u;  // 0015EE7B lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015EE7E push eax
        c.ecx = c.esp + 0x30u;  // 0015EE7F lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0015EE88);  // 0015EE83 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 0015EE88 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 0015EE8C mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 0015EE8F lea eax, [ecx+esi*4]
    Push(c, 0x8251ECu);  // 0015EE92 push 0x8251EC
    Push(c, c.ecx);  // 0015EE97 push ecx
    c.ecx = c.esp;  // 0015EE98 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0015EE9A mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 0015EE9E mov [ecx], edx
    CallAt(c, 0x00193680, 0x0015EEA5);  // 0015EEA0 call 0x00193680
    c.esp = c.esp + 0x4u;  // 0015EEA5 add esp, 0x04
    Push(c, c.eax);  // 0015EEA8 push eax
    CallAt(c, 0x0011D7C0, 0x0015EEAE);  // 0015EEA9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015EEAE add esp, 0x08
loc_0015EEB1:
    c.ecx = R32(c.esp + 0x30u);  // 0015EEB1 mov ecx, [esp+0x30]
    c.esi = c.esi + 1u;  // 0015EEB5 inc esi
    c.eax = 0u;  // 0015EEB6 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0015EEBA setl al
    if (c.eax != c.ebp) goto loc_0015E910;  // 0015EEBF jnz 0x0015E910
    goto loc_0015ECCF;  // 0015EEC5 jmp 0x0015ECCF
}

// BroScr_FlakPanzerThink (00160D40): (a flak panzer) a flak panzer's thread: its type (flakair, flakairlow, flakpanzer, flaktank), trigger and models found, the crew spawned at start_turret, its four clips put on tag_clip_1 to 4, then its type's loop: the aim function run, the animations idle, turn, twitch and fire (fireA, fireB) of the gun and its crew in step (flak_anim_done), and the shots (Flak88_fire, flakpanzer_loop)
void BroScr_FlakPanzerThink(X86Context& c) {
    bool f_16213A = false, f_162205 = false, f_16250A = false, f_1628CA = false;
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00160D40 push 0xFFFFFFFF
    Push(c, 0x36E106u);  // 00160D42 push 0x36E106
    c.eax = R32(c.fs_base);  // 00160D47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00160D4D push eax
    W32(c.fs_base, c.esp);  // 00160D4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 00160D55 sub esp, 0x70
    Push(c, c.ebx);  // 00160D58 push ebx
    Push(c, c.ebp);  // 00160D59 push ebp
    Push(c, c.esi);  // 00160D5A push esi
    Push(c, c.edi);  // 00160D5B push edi
    c.esi = 0u;  // 00160D5C xor esi, esi
    Push(c, c.esi);  // 00160D5E push esi
    c.ecx = c.esp + 0x18u;  // 00160D5F lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x00160D68);  // 00160D63 call 0x0011D5D0
    c.eax = c.esp + 0x24u;  // 00160D68 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00160D6C push eax
    c.ecx = c.esp + 0x94u;  // 00160D6D lea ecx, [esp+0x94]
    W32(c.esp + 0x8Cu, c.esi);  // 00160D74 mov [esp+0x8C], esi
    CallAt(c, 0x00119DE0, 0x00160D80);  // 00160D7B call 0x00119DE0
    Push(c, 0x82534Cu);  // 00160D80 push 0x82534C
    Push(c, c.eax);  // 00160D85 push eax
    W8(c.esp + 0x90u, uint8_t(0x1u));  // 00160D86 mov byte ptr [esp+0x90], 0x01
    CallAt(c, 0x0011D7C0, 0x00160D93);  // 00160D8E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00160D93 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00160D96 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00160D9A mov bl, al
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 00160D9C mov byte ptr [esp+0x88], 0x00
    CallAt(c, 0x0011D640, 0x00160DA9);  // 00160DA4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00160DAB jz 0x00160DBB
        Push(c, 0x825340u);  // 00160DAD push 0x825340
        c.ecx = c.esp + 0x18u;  // 00160DB2 lea ecx, [esp+0x18]
        CallAt(c, 0x0011DD20, 0x00160DBB);  // 00160DB6 call 0x0011DD20
    }
    c.ebp = R32(c.esp + 0x90u);  // 00160DBB mov ebp, [esp+0x90]
    Push(c, c.ecx);  // 00160DC2 push ecx
    c.eax = c.esp;  // 00160DC3 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00160DC5 lea ecx, [esp+0x17]
    W32(c.esp + 0x2Cu, c.esp);  // 00160DC9 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 00160DCD push ecx
    W32(c.eax, c.ebp);  // 00160DCE mov [eax], ebp
    CallAt(c, 0x001936B0, 0x00160DD5);  // 00160DD0 call 0x001936B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00160DD5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00160DD7 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00160DDC jz 0x00160DF9
        Push(c, c.ecx);  // 00160DDE push ecx
        c.eax = c.esp;  // 00160DDF mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00160DE1 mov [esp+0x2C], esp
        W32(c.eax, c.ebp);  // 00160DE5 mov [eax], ebp
        CallAt(c, 0x00193680, 0x00160DEC);  // 00160DE7 call 0x00193680
        c.esp = c.esp + 0x4u;  // 00160DEC add esp, 0x04
        Push(c, c.eax);  // 00160DEF push eax
        c.ecx = c.esp + 0x18u;  // 00160DF0 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D600, 0x00160DF9);  // 00160DF4 call 0x0011D600
    }
    c.edx = c.esp + 0x14u;  // 00160DF9 lea edx, [esp+0x14]
    Push(c, 0x8251F8u);  // 00160DFD push 0x8251F8
    Push(c, c.edx);  // 00160E02 push edx
    CallAt(c, 0x0011D7C0, 0x00160E08);  // 00160E03 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00160E08 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00160E55;  // 00160E0D jnz 0x00160E55
    c.eax = c.esp + 0x14u;  // 00160E0F lea eax, [esp+0x14]
    Push(c, 0x823538u);  // 00160E13 push 0x823538
    Push(c, c.eax);  // 00160E18 push eax
    CallAt(c, 0x0011D7C0, 0x00160E1E);  // 00160E19 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00160E1E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00160E55;  // 00160E23 jnz 0x00160E55
    c.ecx = c.esp + 0x14u;  // 00160E25 lea ecx, [esp+0x14]
    Push(c, 0x825340u);  // 00160E29 push 0x825340
    Push(c, c.ecx);  // 00160E2E push ecx
    CallAt(c, 0x0011D7C0, 0x00160E34);  // 00160E2F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00160E34 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00160E55;  // 00160E39 jnz 0x00160E55
    c.edx = c.esp + 0x14u;  // 00160E3B lea edx, [esp+0x14]
    Push(c, 0x823544u);  // 00160E3F push 0x823544
    Push(c, c.edx);  // 00160E44 push edx
    CallAt(c, 0x0011D7C0, 0x00160E4A);  // 00160E45 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00160E4A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001615EF;  // 00160E4F jz 0x001615EF
loc_00160E55:
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 00160E55 mov bl, byte ptr [0x00922ED0]
    Push(c, 0x14u);  // 00160E5B push 0x14
    CallAt(c, R32(0x922928u), 0x00160E63);  // 00160E5D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00160E63 add esp, 0x04
    if (c.eax != c.esi) {  // 00160E68 jz 0x00160E89
        c.ecx = R32(c.esp + 0x94u);  // 00160E6A mov ecx, [esp+0x94]
        W32(c.eax, 0x8023C8u);  // 00160E71 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x13CC90u);  // 00160E77 mov dword ptr [eax+0x04], 0x13CC90
        W32(c.eax + 0x8u, c.ebp);  // 00160E7E mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 00160E81 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00160E84 mov byte ptr [eax+0x10], bl
        goto loc_00160E8B;  // 00160E87 jmp 0x00160E8B
    }
    c.eax = 0u;  // 00160E89 xor eax, eax
loc_00160E8B:
    Push(c, c.esi);  // 00160E8B push esi
    Push(c, c.eax);  // 00160E8C push eax
    Push(c, c.ebp);  // 00160E8D push ebp
    Push(c, c.esi);  // 00160E8E push esi
    Push(c, c.esi);  // 00160E8F push esi
    Push(c, c.esi);  // 00160E90 push esi
    CallAt(c, R32(0x92216Cu), 0x00160E97);  // 00160E91 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00160E97 add esp, 0x18
    W32(c.esp + 0x44u, c.esi);  // 00160E9A mov [esp+0x44], esi
    W32(c.esp + 0x48u, c.esi);  // 00160E9E mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.esi);  // 00160EA2 mov [esp+0x4C], esi
    c.edx = c.esp + 0x24u;  // 00160EA6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00160EAA push edx
    c.ecx = c.esp + 0x94u;  // 00160EAB lea ecx, [esp+0x94]
    W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 00160EB2 mov byte ptr [esp+0x8C], 0x02
    CallAt(c, 0x00119E50, 0x00160EBF);  // 00160EBA call 0x00119E50
    Push(c, c.esi);  // 00160EBF push esi
    c.edx = c.esp + 0x48u;  // 00160EC0 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00160EC4 push edx
    c.ecx = 0xD786B4Cu;  // 00160EC5 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00160ECA push ecx
    Push(c, c.eax);  // 00160ECB push eax
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 00160ECC mov byte ptr [esp+0x98], 0x03
    CallAt(c, 0x0011F5D0, 0x00160ED9);  // 00160ED4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00160ED9 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00160EDC lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 00160EE0 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011D640, 0x00160EED);  // 00160EE8 call 0x0011D640
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00160EED mov byte ptr [esp+0x1C], 0x00
    W32(c.esp + 0x50u, c.esi);  // 00160EF2 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.esi);  // 00160EF6 mov [esp+0x54], esi
    W32(c.esp + 0x58u, c.esi);  // 00160EFA mov [esp+0x58], esi
    c.ecx = R32(c.esp + 0x4Cu);  // 00160EFE mov ecx, [esp+0x4C]
    c.eax = 0u;  // 00160F02 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00160F06 setnle al
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 00160F09 mov byte ptr [esp+0x88], 0x04
    if (c.eax == c.esi) goto loc_00161122;  // 00160F13 jz 0x00161122
    c.edi = 0u;  // 00160F19 xor edi, edi
    c.esi = 0x1u;  // 00160F1B mov esi, 0x01
loc_00160F20:
    c.eax = c.esi - 0x1u;  // 00160F20 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00160F25 jnb 0x00160F30
        c.eax = R32(c.esp + 0x44u);  // 00160F27 mov eax, [esp+0x44]
        c.ecx = c.edi + c.eax * 1;  // 00160F2B lea ecx, [edi+eax*1]
        goto loc_00160F45;  // 00160F2E jmp 0x00160F45
    }
    c.ecx = c.esi + 0x3u;  // 00160F30 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00160F33 push ecx
    Push(c, c.esi);  // 00160F34 push esi
    c.ecx = c.esp + 0x4Cu;  // 00160F35 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00160F3E);  // 00160F39 call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 00160F3E mov edx, [esp+0x44]
    c.ecx = c.edi + c.edx * 1;  // 00160F42 lea ecx, [edi+edx*1]
loc_00160F45:
    c.eax = c.esp + 0x24u;  // 00160F45 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00160F49 push eax
    CallAt(c, 0x00119D00, 0x00160F4F);  // 00160F4A call 0x00119D00
    Push(c, 0x832270u);  // 00160F4F push 0x832270
    Push(c, c.eax);  // 00160F54 push eax
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 00160F55 mov byte ptr [esp+0x90], 0x05
    CallAt(c, 0x0011D7C0, 0x00160F62);  // 00160F5D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00160F62 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00160F65 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00160F69 mov bl, al
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 00160F6B mov byte ptr [esp+0x88], 0x04
    CallAt(c, 0x0011D640, 0x00160F78);  // 00160F73 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.esp + 0x4Cu);  // 00160F7A mov ecx, [esp+0x4C]
    c.eax = c.esi - 0x1u;  // 00160F7E lea eax, [esi-0x01]
    if (ua == 0) goto loc_00160FF4;  // 00160F81 jz 0x00160FF4
    if (c.eax < c.ecx) {  // 00160F85 jnb 0x00160F90
        c.ecx = R32(c.esp + 0x44u);  // 00160F87 mov ecx, [esp+0x44]
        c.ebx = c.edi + c.ecx * 1;  // 00160F8B lea ebx, [edi+ecx*1]
        goto loc_00160FA5;  // 00160F8E jmp 0x00160FA5
    }
    c.edx = c.esi + 0x3u;  // 00160F90 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00160F93 push edx
    Push(c, c.esi);  // 00160F94 push esi
    c.ecx = c.esp + 0x4Cu;  // 00160F95 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00160F9E);  // 00160F99 call 0x00015A90
    c.eax = R32(c.esp + 0x44u);  // 00160F9E mov eax, [esp+0x44]
    c.ebx = c.edi + c.eax * 1;  // 00160FA2 lea ebx, [edi+eax*1]
loc_00160FA5:
    Push(c, 0x14u);  // 00160FA5 push 0x14
    CallAt(c, R32(0x922928u), 0x00160FAD);  // 00160FA7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00160FAD add esp, 0x04
    if (c.eax != 0) {  // 00160FB2 jz 0x00160FD5
        c.edx = R32(c.esp + 0x94u);  // 00160FB4 mov edx, [esp+0x94]
        W32(c.eax, 0x7F4AF4u);  // 00160FBB mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x143B40u);  // 00160FC1 mov dword ptr [eax+0x04], 0x143B40
        W32(c.eax + 0x8u, c.ebp);  // 00160FC8 mov [eax+0x08], ebp
        c.ecx = R32(c.ebx);  // 00160FCB mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00160FCD mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00160FD0 mov [eax+0x10], edx
        goto loc_00160FD7;  // 00160FD3 jmp 0x00160FD7
    }
    c.eax = 0u;  // 00160FD5 xor eax, eax
loc_00160FD7:
    Push(c, 0x0u);  // 00160FD7 push 0x00
    Push(c, c.eax);  // 00160FD9 push eax
    Push(c, c.ebp);  // 00160FDA push ebp
    Push(c, 0x0u);  // 00160FDB push 0x00
    Push(c, 0x0u);  // 00160FDD push 0x00
    Push(c, 0x0u);  // 00160FDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00160FE7);  // 00160FE1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00160FE7 add esp, 0x18
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 00160FEA mov byte ptr [esp+0x1C], 0x01
    goto loc_001610E8;  // 00160FEF jmp 0x001610E8
loc_00160FF4:
    if (c.eax < c.ecx) {  // 00160FF6 jnb 0x00161001
        c.eax = R32(c.esp + 0x44u);  // 00160FF8 mov eax, [esp+0x44]
        c.ecx = c.edi + c.eax * 1;  // 00160FFC lea ecx, [edi+eax*1]
        goto loc_00161016;  // 00160FFF jmp 0x00161016
    }
    c.ecx = c.esi + 0x3u;  // 00161001 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00161004 push ecx
    Push(c, c.esi);  // 00161005 push esi
    c.ecx = c.esp + 0x4Cu;  // 00161006 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x0016100F);  // 0016100A call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 0016100F mov edx, [esp+0x44]
    c.ecx = c.edi + c.edx * 1;  // 00161013 lea ecx, [edi+edx*1]
loc_00161016:
    c.eax = c.esp + 0x28u;  // 00161016 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0016101A push eax
    CallAt(c, 0x00119D00, 0x00161020);  // 0016101B call 0x00119D00
    Push(c, 0x83AB98u);  // 00161020 push 0x83AB98
    Push(c, c.eax);  // 00161025 push eax
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 00161026 mov byte ptr [esp+0x90], 0x06
    CallAt(c, 0x0011D7C0, 0x00161033);  // 0016102E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161033 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00161036 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0016103A mov bl, al
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 0016103C mov byte ptr [esp+0x88], 0x04
    CallAt(c, 0x0011D640, 0x00161049);  // 00161044 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ecx = R32(c.esp + 0x4Cu);  // 0016104B mov ecx, [esp+0x4C]
    c.eax = c.esi - 0x1u;  // 0016104F lea eax, [esi-0x01]
    if (ua == 0) goto loc_001610BD;  // 00161052 jz 0x001610BD
    if (c.eax < c.ecx) {  // 00161056 jnb 0x00161061
        c.ecx = R32(c.esp + 0x44u);  // 00161058 mov ecx, [esp+0x44]
        c.ebx = c.edi + c.ecx * 1;  // 0016105C lea ebx, [edi+ecx*1]
        goto loc_00161076;  // 0016105F jmp 0x00161076
    }
    c.edx = c.esi + 0x3u;  // 00161061 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00161064 push edx
    Push(c, c.esi);  // 00161065 push esi
    c.ecx = c.esp + 0x4Cu;  // 00161066 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x0016106F);  // 0016106A call 0x00015A90
    c.eax = R32(c.esp + 0x44u);  // 0016106F mov eax, [esp+0x44]
    c.ebx = c.edi + c.eax * 1;  // 00161073 lea ebx, [edi+eax*1]
loc_00161076:
    Push(c, 0x14u);  // 00161076 push 0x14
    CallAt(c, R32(0x922928u), 0x0016107E);  // 00161078 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0016107E add esp, 0x04
    if (c.eax != 0) {  // 00161083 jz 0x001610A6
        c.edx = R32(c.esp + 0x94u);  // 00161085 mov edx, [esp+0x94]
        W32(c.eax, 0x7F4AF4u);  // 0016108C mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x1609F0u);  // 00161092 mov dword ptr [eax+0x04], 0x1609F0
        W32(c.eax + 0x8u, c.ebp);  // 00161099 mov [eax+0x08], ebp
        c.ecx = R32(c.ebx);  // 0016109C mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 0016109E mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 001610A1 mov [eax+0x10], edx
        goto loc_001610A8;  // 001610A4 jmp 0x001610A8
    }
    c.eax = 0u;  // 001610A6 xor eax, eax
loc_001610A8:
    Push(c, 0x0u);  // 001610A8 push 0x00
    Push(c, c.eax);  // 001610AA push eax
    Push(c, c.ebp);  // 001610AB push ebp
    Push(c, 0x0u);  // 001610AC push 0x00
    Push(c, 0x0u);  // 001610AE push 0x00
    Push(c, 0x0u);  // 001610B0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001610B8);  // 001610B2 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001610B8 add esp, 0x18
    goto loc_001610E8;  // 001610BB jmp 0x001610E8
loc_001610BD:
    if (c.eax < c.ecx) {  // 001610BF jnb 0x001610C9
        c.eax = R32(c.esp + 0x44u);  // 001610C1 mov eax, [esp+0x44]
        c.eax = c.eax + c.edi;  // 001610C5 add eax, edi
        goto loc_001610DE;  // 001610C7 jmp 0x001610DE
    }
    c.ecx = c.esi + 0x3u;  // 001610C9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001610CC push ecx
    Push(c, c.esi);  // 001610CD push esi
    c.ecx = c.esp + 0x4Cu;  // 001610CE lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x001610D7);  // 001610D2 call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 001610D7 mov edx, [esp+0x44]
    c.eax = c.edi + c.edx * 1;  // 001610DB lea eax, [edi+edx*1]
loc_001610DE:
    Push(c, c.eax);  // 001610DE push eax
    c.ecx = c.esp + 0x54u;  // 001610DF lea ecx, [esp+0x54]
    CallAt(c, 0x00015B50, 0x001610E8);  // 001610E3 call 0x00015B50
loc_001610E8:
    c.ecx = R32(c.esp + 0x4Cu);  // 001610E8 mov ecx, [esp+0x4C]
    c.esi = c.esi + 1u;  // 001610EC inc esi
    c.edx = 0u;  // 001610ED xor edx, edx
    c.eax = c.esi - 0x1u;  // 001610EF lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 001610F2 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 001610F7 setl dl
    c.eax = c.edx;  // 001610FA mov eax, edx
    if (c.eax != 0) goto loc_00160F20;  // 001610FE jnz 0x00160F20
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 00161104 mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) == 0) goto loc_00161122;  // 0016110A jz 0x00161122
    Push(c, 0x825330u);  // 0016110C push 0x825330
    Push(c, c.ecx);  // 00161111 push ecx
    c.eax = c.esp;  // 00161112 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00161114 mov [esp+0x30], esp
    W32(c.eax, c.ebp);  // 00161118 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x0016111F);  // 0016111A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0016111F add esp, 0x08
loc_00161122:
    c.ecx = 0u;  // 00161122 xor ecx, ecx
    W32(c.esp + 0x38u, c.ecx);  // 00161124 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.ecx);  // 00161128 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.ecx);  // 0016112C mov [esp+0x40], ecx
    c.esi = R32(c.esp + 0x58u);  // 00161130 mov esi, [esp+0x58]
    c.eax = 0u;  // 00161134 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ecx)) ? 1u : 0u);  // 00161138 setnle al
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 0016113B mov byte ptr [esp+0x88], 0x07
    if (c.eax == c.ecx) goto loc_001611C9;  // 00161145 jz 0x001611C9
    c.edi = 0u;  // 0016114B xor edi, edi
    c.esi = 0x1u;  // 0016114D mov esi, 0x01
loc_00161152:
    c.eax = R32(c.esp + 0x58u);  // 00161152 mov eax, [esp+0x58]
    c.ebp = c.esi - 0x1u;  // 00161156 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0016115B jnb 0x00161165
        c.eax = R32(c.esp + 0x50u);  // 0016115D mov eax, [esp+0x50]
        c.eax = c.eax + c.edi;  // 00161161 add eax, edi
        goto loc_0016117A;  // 00161163 jmp 0x0016117A
    }
    c.ecx = c.esi + 0x3u;  // 00161165 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00161168 push ecx
    Push(c, c.esi);  // 00161169 push esi
    c.ecx = c.esp + 0x58u;  // 0016116A lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x00161173);  // 0016116E call 0x00015A90
    c.edx = R32(c.esp + 0x50u);  // 00161173 mov edx, [esp+0x50]
    c.eax = c.edi + c.edx * 1;  // 00161177 lea eax, [edi+edx*1]
loc_0016117A:
    c.eax = R32(c.eax);  // 0016117A mov eax, [eax]
    Push(c, 0x0u);  // 0016117C push 0x00
    Push(c, c.eax);  // 0016117E push eax
    CallAt(c, R32(0x922518u), 0x00161185);  // 0016117F call [0x00922518]
    c.ebx = c.eax;  // 00161185 mov ebx, eax
    c.eax = R32(c.esp + 0x48u);  // 00161187 mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0016118B add esp, 0x08
    if (c.ebp < c.eax) {  // 00161190 jnb 0x0016119A
        c.eax = R32(c.esp + 0x38u);  // 00161192 mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 00161196 add eax, edi
        goto loc_001611AF;  // 00161198 jmp 0x001611AF
    }
    c.ecx = c.esi + 0x3u;  // 0016119A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0016119D push ecx
    Push(c, c.esi);  // 0016119E push esi
    c.ecx = c.esp + 0x40u;  // 0016119F lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001611A8);  // 001611A3 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 001611A8 mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 001611AC lea eax, [edi+edx*1]
loc_001611AF:
    c.edx = R32(c.esp + 0x58u);  // 001611AF mov edx, [esp+0x58]
    c.esi = c.esi + 1u;  // 001611B3 inc esi
    W32(c.eax, c.ebx);  // 001611B4 mov [eax], ebx
    c.ecx = 0u;  // 001611B6 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 001611B8 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 001611BB add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 001611C0 setl cl
    c.eax = c.ecx;  // 001611C3 mov eax, ecx
    if (c.eax != 0) goto loc_00161152;  // 001611C7 jnz 0x00161152
loc_001611C9:
    c.ebx = R32(c.esp + 0x40u);  // 001611C9 mov ebx, [esp+0x40]
    c.edi = R32(c.esp + 0x38u);  // 001611CD mov edi, [esp+0x38]
    c.eax = 0u;  // 001611D1 xor eax, eax
    c.esi = 0u;  // 001611D3 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 001611D7 setnle al
    if (c.eax == 0) goto loc_0016121E;  // 001611DC jz 0x0016121E
    // 001611DE mov edi, edi (filler)
loc_001611E0:
    if (c.esi >= c.ebx) {  // 001611E2 jb 0x001611FD
        c.eax = c.esi + 0x1u;  // 001611E4 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 001611E7 lea edx, [eax+0x03]
        Push(c, c.edx);  // 001611EA push edx
        Push(c, c.eax);  // 001611EB push eax
        c.ecx = c.esp + 0x40u;  // 001611EC lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001611F5);  // 001611F0 call 0x00015A90
        c.edi = R32(c.esp + 0x38u);  // 001611F5 mov edi, [esp+0x38]
        c.ebx = R32(c.esp + 0x40u);  // 001611F9 mov ebx, [esp+0x40]
    }
    c.eax = R32(c.edi + c.esi * 4);  // 001611FD mov eax, [edi+esi*4]
    Push(c, c.eax);  // 00161200 push eax
    CallAt(c, R32(0x922210u), 0x00161207);  // 00161201 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00161207 add esp, 0x04
    if (c.eax == 0) goto loc_001615A8;  // 0016120C jz 0x001615A8
    c.esi = c.esi + 1u;  // 00161212 inc esi
    c.eax = 0u;  // 00161213 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 00161217 setl al
    if (c.eax != 0) goto loc_001611E0;  // 0016121C jnz 0x001611E0
loc_0016121E:
    if (int32_t(c.ebx) < int32_t(R32(c.esp + 0x58u))) goto loc_001615A8;  // 00161222 jl 0x001615A8
    Push(c, 0x18u);  // 00161228 push 0x18
    CallAt(c, R32(0x922928u), 0x00161230);  // 0016122A call [0x00922928]
    c.esi = c.eax;  // 00161230 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161232 add esp, 0x04
    W32(c.esp + 0x28u, c.esi);  // 00161235 mov [esp+0x28], esi
    if (c.esi != 0) {  // 0016123B jz 0x00161275
        c.ebp = R32(c.esp + 0x90u);  // 0016123D mov ebp, [esp+0x90]
        W32(c.esi, 0x7F9A78u);  // 00161244 mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x13CEB0u);  // 0016124A mov dword ptr [esi+0x04], 0x13CEB0
        c.eax = 0u;  // 00161251 xor eax, eax
        c.ecx = c.esi + 0xCu;  // 00161253 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebp);  // 00161256 mov [esi+0x08], ebp
        W32(c.ecx, c.eax);  // 00161259 mov [ecx], eax
        W32(c.ecx + 0x4u, c.eax);  // 0016125B mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.eax);  // 0016125E mov [ecx+0x08], eax
        c.eax = c.esp + 0x38u;  // 00161261 lea eax, [esp+0x38]
        Push(c, c.eax);  // 00161265 push eax
        W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 00161266 mov byte ptr [esp+0x8C], 0x09
        CallAt(c, 0x0045C270, 0x00161273);  // 0016126E call 0x0045C270
        goto loc_0016127E;  // 00161273 jmp 0x0016127E
    }
    c.ebp = R32(c.esp + 0x90u);  // 00161275 mov ebp, [esp+0x90]
    c.esi = 0u;  // 0016127C xor esi, esi
loc_0016127E:
    Push(c, 0x0u);  // 0016127E push 0x00
    Push(c, c.esi);  // 00161280 push esi
    Push(c, c.ebp);  // 00161281 push ebp
    Push(c, 0x0u);  // 00161282 push 0x00
    Push(c, 0x0u);  // 00161284 push 0x00
    Push(c, 0x0u);  // 00161286 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x7u));  // 00161288 mov byte ptr [esp+0xA0], 0x07
    CallAt(c, R32(0x92216Cu), 0x00161296);  // 00161290 call [0x0092216C]
    c.ecx = c.esp + 0x2Cu;  // 00161296 lea ecx, [esp+0x2C]
    Push(c, 0x8251F8u);  // 0016129A push 0x8251F8
    Push(c, c.ecx);  // 0016129F push ecx
    CallAt(c, 0x0011D7C0, 0x001612A5);  // 001612A0 call 0x0011D7C0
    c.esp = c.esp + 0x20u;  // 001612A5 add esp, 0x20
    if ((c.eax & 0xFF) != 0) goto loc_00161619;  // 001612AA jnz 0x00161619
    c.edx = c.esp + 0x14u;  // 001612B0 lea edx, [esp+0x14]
    Push(c, 0x823538u);  // 001612B4 push 0x823538
    Push(c, c.edx);  // 001612B9 push edx
    CallAt(c, 0x0011D7C0, 0x001612BF);  // 001612BA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001612BF add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00161619;  // 001612C4 jnz 0x00161619
    c.eax = c.esp + 0x14u;  // 001612CA lea eax, [esp+0x14]
    Push(c, 0x823544u);  // 001612CE push 0x823544
    Push(c, c.eax);  // 001612D3 push eax
    CallAt(c, 0x0011D7C0, 0x001612D9);  // 001612D4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001612D9 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00161619;  // 001612DE jnz 0x00161619
    c.ecx = c.esp + 0x14u;  // 001612E4 lea ecx, [esp+0x14]
    Push(c, 0x825340u);  // 001612E8 push 0x825340
    Push(c, c.ecx);  // 001612ED push ecx
    CallAt(c, 0x0011D7C0, 0x001612F3);  // 001612EE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001612F3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00161626;  // 001612F8 jz 0x00161626
    Push(c, c.ebp);  // 001612FE push ebp
    CallAt(c, 0x0011DB20, 0x00161304);  // 001612FF call 0x0011DB20
    c.esi = c.eax;  // 00161304 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161306 add esp, 0x04
    if (c.esi == 0) {  // 0016130B jnz 0x00161312
        c.esi = 0x922E94u;  // 0016130D mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD1u);  // 00161312 push 0xC0F54BD1
    c.ecx = c.esi;  // 00161317 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016131E);  // 00161319 call 0x0011DB70
    if (c.eax == 0) {  // 00161320 jnz 0x0016133D
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00161322 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 00161328 mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 0016132C mov eax, [esp+0x28]
        Push(c, c.eax);  // 00161330 push eax
        Push(c, 0xC0F54BD1u);  // 00161331 push 0xC0F54BD1
        c.ecx = c.esi;  // 00161336 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0016133D);  // 00161338 call 0x0011EA10
    }
    Push(c, 0x824B2Cu);  // 0016133D push 0x824B2C
    c.ecx = c.esp + 0x28u;  // 00161342 lea ecx, [esp+0x28]
    W8(c.eax, uint8_t(0x1u));  // 00161346 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0016134E);  // 00161349 call 0x0011EB50
    SetLow8(c.ebx, 0xAu);  // 0016134E mov bl, 0x0A
    Push(c, 0x824860u);  // 00161350 push 0x824860
    c.ecx = c.esp + 0x20u;  // 00161355 lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 00161359 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011EB50, 0x00161365);  // 00161360 call 0x0011EB50
    Push(c, 0x0u);  // 00161365 push 0x00
    c.ecx = c.esp + 0x28u;  // 00161367 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0016136B push ecx
    c.edx = c.esp + 0x24u;  // 0016136C lea edx, [esp+0x24]
    Push(c, c.edx);  // 00161370 push edx
    Push(c, c.ebp);  // 00161371 push ebp
    W8(c.esp + 0x98u, uint8_t(0xBu));  // 00161372 mov byte ptr [esp+0x98], 0x0B
    CallAt(c, R32(0x9224D0u), 0x00161380);  // 0016137A call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00161380 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00161383 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 00161387 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x00161393);  // 0016138E call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 00161393 lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 00161397 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x001613A4);  // 0016139F call 0x0011D640
    Push(c, c.ebp);  // 001613A4 push ebp
    CallAt(c, 0x0011DB20, 0x001613AA);  // 001613A5 call 0x0011DB20
    c.esi = c.eax;  // 001613AA mov esi, eax
    c.esp = c.esp + 0x4u;  // 001613AC add esp, 0x04
    if (c.esi == 0) {  // 001613B1 jnz 0x001613B8
        c.esi = 0x922E94u;  // 001613B3 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD2u);  // 001613B8 push 0xC0F54BD2
    c.ecx = c.esi;  // 001613BD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001613C4);  // 001613BF call 0x0011DB70
    if (c.eax == 0) {  // 001613C6 jnz 0x001613E2
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001613C8 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.eax & 0xFF)));  // 001613CD mov byte ptr [esp+0x28], al
        c.ecx = R32(c.esp + 0x28u);  // 001613D1 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 001613D5 push ecx
        Push(c, 0xC0F54BD2u);  // 001613D6 push 0xC0F54BD2
        c.ecx = c.esi;  // 001613DB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001613E2);  // 001613DD call 0x0011EA10
    }
    Push(c, 0x824B14u);  // 001613E2 push 0x824B14
    c.ecx = c.esp + 0x20u;  // 001613E7 lea ecx, [esp+0x20]
    W8(c.eax, uint8_t(0x1u));  // 001613EB mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x001613F3);  // 001613EE call 0x0011EB50
    SetLow8(c.ebx, 0xCu);  // 001613F3 mov bl, 0x0C
    Push(c, 0x824860u);  // 001613F5 push 0x824860
    c.ecx = c.esp + 0x28u;  // 001613FA lea ecx, [esp+0x28]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 001613FE mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011EB50, 0x0016140A);  // 00161405 call 0x0011EB50
    Push(c, 0x0u);  // 0016140A push 0x00
    c.edx = c.esp + 0x20u;  // 0016140C lea edx, [esp+0x20]
    Push(c, c.edx);  // 00161410 push edx
    c.eax = c.esp + 0x2Cu;  // 00161411 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00161415 push eax
    Push(c, c.ebp);  // 00161416 push ebp
    W8(c.esp + 0x98u, uint8_t(0xDu));  // 00161417 mov byte ptr [esp+0x98], 0x0D
    CallAt(c, R32(0x9224D0u), 0x00161425);  // 0016141F call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00161425 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00161428 lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0016142C mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x00161438);  // 00161433 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00161438 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 0016143C mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x00161449);  // 00161444 call 0x0011D640
    Push(c, c.ebp);  // 00161449 push ebp
    CallAt(c, 0x0011DB20, 0x0016144F);  // 0016144A call 0x0011DB20
    c.esi = c.eax;  // 0016144F mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161451 add esp, 0x04
    if (c.esi == 0) {  // 00161456 jnz 0x0016145D
        c.esi = 0x922E94u;  // 00161458 mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD3u);  // 0016145D push 0xC0F54BD3
    c.ecx = c.esi;  // 00161462 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00161469);  // 00161464 call 0x0011DB70
    if (c.eax == 0) {  // 0016146B jnz 0x00161488
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0016146D mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 00161473 mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 00161477 mov edx, [esp+0x28]
        Push(c, c.edx);  // 0016147B push edx
        Push(c, 0xC0F54BD3u);  // 0016147C push 0xC0F54BD3
        c.ecx = c.esi;  // 00161481 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00161488);  // 00161483 call 0x0011EA10
    }
    Push(c, 0x824AFCu);  // 00161488 push 0x824AFC
    c.ecx = c.esp + 0x20u;  // 0016148D lea ecx, [esp+0x20]
    W8(c.eax, uint8_t(0x1u));  // 00161491 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x00161499);  // 00161494 call 0x0011EB50
    SetLow8(c.ebx, 0xEu);  // 00161499 mov bl, 0x0E
    Push(c, 0x824860u);  // 0016149B push 0x824860
    c.ecx = c.esp + 0x28u;  // 001614A0 lea ecx, [esp+0x28]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 001614A4 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011EB50, 0x001614B0);  // 001614AB call 0x0011EB50
    Push(c, 0x0u);  // 001614B0 push 0x00
    c.eax = c.esp + 0x20u;  // 001614B2 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001614B6 push eax
    c.ecx = c.esp + 0x2Cu;  // 001614B7 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001614BB push ecx
    Push(c, c.ebp);  // 001614BC push ebp
    W8(c.esp + 0x98u, uint8_t(0xFu));  // 001614BD mov byte ptr [esp+0x98], 0x0F
    CallAt(c, R32(0x9224D0u), 0x001614CB);  // 001614C5 call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 001614CB add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 001614CE lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 001614D2 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x001614DE);  // 001614D9 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 001614DE lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 001614E2 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x001614EF);  // 001614EA call 0x0011D640
    Push(c, c.ebp);  // 001614EF push ebp
    CallAt(c, 0x0011DB20, 0x001614F5);  // 001614F0 call 0x0011DB20
    c.esi = c.eax;  // 001614F5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001614F7 add esp, 0x04
    if (c.esi == 0) {  // 001614FC jnz 0x00161503
        c.esi = 0x922E94u;  // 001614FE mov esi, 0x922E94
    }
    Push(c, 0xC0F54BD4u);  // 00161503 push 0xC0F54BD4
    c.ecx = c.esi;  // 00161508 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016150F);  // 0016150A call 0x0011DB70
    if (c.eax == 0) {  // 00161511 jnz 0x0016152E
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00161513 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.edx & 0xFF)));  // 00161519 mov byte ptr [esp+0x28], dl
        c.eax = R32(c.esp + 0x28u);  // 0016151D mov eax, [esp+0x28]
        Push(c, c.eax);  // 00161521 push eax
        Push(c, 0xC0F54BD4u);  // 00161522 push 0xC0F54BD4
        c.ecx = c.esi;  // 00161527 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0016152E);  // 00161529 call 0x0011EA10
    }
    Push(c, 0x824AE4u);  // 0016152E push 0x824AE4
    c.ecx = c.esp + 0x20u;  // 00161533 lea ecx, [esp+0x20]
    W8(c.eax, uint8_t(0x1u));  // 00161537 mov byte ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x0016153F);  // 0016153A call 0x0011EB50
    Push(c, 0x824860u);  // 0016153F push 0x824860
    c.ecx = c.esp + 0x28u;  // 00161544 lea ecx, [esp+0x28]
    W8(c.esp + 0x8Cu, uint8_t(0x10u));  // 00161548 mov byte ptr [esp+0x8C], 0x10
    CallAt(c, 0x0011EB50, 0x00161555);  // 00161550 call 0x0011EB50
    Push(c, 0x0u);  // 00161555 push 0x00
    c.ecx = c.esp + 0x20u;  // 00161557 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0016155B push ecx
    c.edx = c.esp + 0x2Cu;  // 0016155C lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00161560 push edx
    Push(c, c.ebp);  // 00161561 push ebp
    W8(c.esp + 0x98u, uint8_t(0x11u));  // 00161562 mov byte ptr [esp+0x98], 0x11
    CallAt(c, R32(0x9224D0u), 0x00161570);  // 0016156A call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 00161570 add esp, 0x10
    c.ecx = c.esp + 0x24u;  // 00161573 lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t(0x10u));  // 00161577 mov byte ptr [esp+0x88], 0x10
    CallAt(c, 0x0011D640, 0x00161584);  // 0016157F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00161584 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 00161588 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x00161595);  // 00161590 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 00161595 mov eax, [esp+0x3C]
    if (c.eax == 0) goto loc_001615A8;  // 0016159B jz 0x001615A8
    if (R32(c.esp + 0x40u) == 0x3u) goto loc_00161626;  // 001615A2 jz 0x00161626
loc_001615A8:
    ua = c.edi;
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 001615AA mov byte ptr [esp+0x88], 0x04
    if (ua == 0) goto loc_001615BD;  // 001615B2 jz 0x001615BD
    Push(c, c.edi);  // 001615B4 push edi
loc_001615B5:
    CallAt(c, 0x002F5E10, 0x001615BA);  // 001615B5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001615BA add esp, 0x04
loc_001615BD:
    c.eax = R32(c.esp + 0x50u);  // 001615BD mov eax, [esp+0x50]
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 001615C3 mov byte ptr [esp+0x88], 0x02
    if (ua != 0) {  // 001615CB jz 0x001615D6
        Push(c, c.eax);  // 001615CD push eax
        CallAt(c, 0x002F5E10, 0x001615D3);  // 001615CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001615D3 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x44u);  // 001615D6 mov eax, [esp+0x44]
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 001615DC mov byte ptr [esp+0x88], 0x00
    if (ua == 0) goto loc_001615EF;  // 001615E4 jz 0x001615EF
    Push(c, c.eax);  // 001615E6 push eax
    CallAt(c, 0x002F5E10, 0x001615EC);  // 001615E7 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001615EC add esp, 0x04
loc_001615EF:
    c.ecx = c.esp + 0x14u;  // 001615EF lea ecx, [esp+0x14]
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 001615F3 mov dword ptr [esp+0x88], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00161603);  // 001615FE call 0x0011D640
    c.ecx = R32(c.esp + 0x80u);  // 00161603 mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0016160A pop edi
    c.esi = Pop(c);  // 0016160B pop esi
    c.ebp = Pop(c);  // 0016160C pop ebp
    W32(c.fs_base, c.ecx);  // 0016160D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00161614 pop ebx
    c.esp = c.esp + 0x7Cu;  // 00161615 add esp, 0x7C
    return Ret(c);  // 00161618 ret
loc_00161619:
    c.eax = R32(c.esp + 0x3Cu);  // 00161619 mov eax, [esp+0x3C]
    if (c.eax == 0) goto loc_001615A8;  // 0016161F jz 0x001615A8
    if (int32_t(c.ebx) < int32_t(0x3u)) goto loc_001615A8;  // 00161624 jl 0x001615A8
loc_00161626:
    c.eax = c.esp + 0x14u;  // 00161626 lea eax, [esp+0x14]
    Push(c, 0x8251F8u);  // 0016162A push 0x8251F8
    Push(c, c.eax);  // 0016162F push eax
    CallAt(c, 0x0011D7C0, 0x00161635);  // 00161630 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161635 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016169D;  // 0016163A jnz 0x0016169D
    c.ecx = c.esp + 0x14u;  // 0016163C lea ecx, [esp+0x14]
    Push(c, 0x823538u);  // 00161640 push 0x823538
    Push(c, c.ecx);  // 00161645 push ecx
    CallAt(c, 0x0011D7C0, 0x0016164B);  // 00161646 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016164B add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016169D;  // 00161650 jnz 0x0016169D
    c.edx = c.esp + 0x14u;  // 00161652 lea edx, [esp+0x14]
    Push(c, 0x823544u);  // 00161656 push 0x823544
    Push(c, c.edx);  // 0016165B push edx
    CallAt(c, 0x0011D7C0, 0x00161661);  // 0016165C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161661 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016169D;  // 00161666 jnz 0x0016169D
    c.eax = c.esp + 0x14u;  // 00161668 lea eax, [esp+0x14]
    Push(c, 0x825340u);  // 0016166C push 0x825340
    Push(c, c.eax);  // 00161671 push eax
    CallAt(c, 0x0011D7C0, 0x00161677);  // 00161672 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161677 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001616D5;  // 0016167C jz 0x001616D5
    Push(c, 0x82534Cu);  // 0016167E push 0x82534C
    c.ecx = c.esp + 0x28u;  // 00161683 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0016168C);  // 00161687 call 0x0011EB50
    Push(c, 0x0u);  // 0016168C push 0x00
    c.ecx = c.esp + 0x28u;  // 0016168E lea ecx, [esp+0x28]
    W8(c.esp + 0x8Cu, uint8_t(0x13u));  // 00161692 mov byte ptr [esp+0x8C], 0x13
    Push(c, c.ecx);  // 0016169A push ecx
    goto loc_001616BA;  // 0016169B jmp 0x001616BA
loc_0016169D:
    Push(c, 0x82521Cu);  // 0016169D push 0x82521C
    c.ecx = c.esp + 0x28u;  // 001616A2 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x001616AB);  // 001616A6 call 0x0011EB50
    Push(c, 0x0u);  // 001616AB push 0x00
    c.edx = c.esp + 0x28u;  // 001616AD lea edx, [esp+0x28]
    W8(c.esp + 0x8Cu, uint8_t(0x12u));  // 001616B1 mov byte ptr [esp+0x8C], 0x12
    Push(c, c.edx);  // 001616B9 push edx
loc_001616BA:
    Push(c, c.ebp);  // 001616BA push ebp
    CallAt(c, R32(0x922548u), 0x001616C1);  // 001616BB call [0x00922548]
    c.ecx = c.esp + 0x30u;  // 001616C1 lea ecx, [esp+0x30]
    c.esp = c.esp + 0xCu;  // 001616C5 add esp, 0x0C
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 001616C8 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x001616D5);  // 001616D0 call 0x0011D640
loc_001616D5:
    c.esi = R32(0x922EE0u);  // 001616D5 mov esi, [0x00922EE0]
    c.edi = R32(c.esp + 0x94u);  // 001616DB mov edi, [esp+0x94]
    c.eax = R32(c.esi + 0x68Cu);  // 001616E2 mov eax, [esi+0x68C]
    c.esi = c.esi + 0x684u;  // 001616E8 add esi, 0x684
    if (c.edi >= c.eax) {  // 001616F0 jb 0x00161701
        c.eax = c.edi + 0x4u;  // 001616F2 lea eax, [edi+0x04]
        Push(c, c.eax);  // 001616F5 push eax
        c.ecx = c.edi + 0x1u;  // 001616F6 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 001616F9 push ecx
        c.ecx = c.esi;  // 001616FA mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00161701);  // 001616FC call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00161701 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 00161703 add eax, edi
    W8(c.eax, uint8_t(0x1u));  // 00161705 mov byte ptr [eax], 0x01
    c.edx = R32(0x922EE0u);  // 00161708 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x4u);  // 0016170E mov eax, [edx+0x04]
    Push(c, c.eax);  // 00161711 push eax
    CallAt(c, 0x0011DB20, 0x00161717);  // 00161712 call 0x0011DB20
    c.esi = c.eax;  // 00161717 mov esi, eax
    c.ebx = 0u;  // 00161719 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0016171B add esp, 0x04
    if (c.esi == c.ebx) {  // 00161720 jnz 0x00161727
        c.esi = 0x922E94u;  // 00161722 mov esi, 0x922E94
    }
    Push(c, 0xE337F297u);  // 00161727 push 0xE337F297
    c.ecx = c.esi;  // 0016172C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00161733);  // 0016172E call 0x0011DB70
    if (c.eax == c.ebx) {  // 00161735 jnz 0x00161764
        W32(c.esp + 0x5Cu, c.ebx);  // 00161737 mov [esp+0x5C], ebx
        W32(c.esp + 0x60u, c.ebx);  // 0016173B mov [esp+0x60], ebx
        W32(c.esp + 0x64u, c.ebx);  // 0016173F mov [esp+0x64], ebx
        c.ecx = c.esp + 0x5Cu;  // 00161743 lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00161747 push ecx
        Push(c, 0xE337F297u);  // 00161748 push 0xE337F297
        c.ecx = c.esi;  // 0016174D mov ecx, esi
        W8(c.esp + 0x90u, uint8_t(0x14u));  // 0016174F mov byte ptr [esp+0x90], 0x14
        CallAt(c, 0x0017C460, 0x0016175C);  // 00161757 call 0x0017C460
        W8(c.esp + 0x88u, uint8_t(0x7u));  // 0016175C mov byte ptr [esp+0x88], 0x07
    }
    c.esi = R32(c.eax);  // 00161764 mov esi, [eax]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 00161769 jb 0x0016177A
        c.edx = c.edi + 0x4u;  // 0016176B lea edx, [edi+0x04]
        Push(c, c.edx);  // 0016176E push edx
        c.eax = c.edi + 0x1u;  // 0016176F lea eax, [edi+0x01]
        Push(c, c.eax);  // 00161772 push eax
        c.ecx = c.esi;  // 00161773 mov ecx, esi
        CallAt(c, 0x0017BF40, 0x0016177A);  // 00161775 call 0x0017BF40
    }
    c.eax = R32(c.esi);  // 0016177A mov eax, [esi]
    c.eax = c.eax + c.edi;  // 0016177C add eax, edi
    W8(c.eax, uint8_t(0x0u));  // 0016177E mov byte ptr [eax], 0x00
    c.esi = R32(0x922EE0u);  // 00161781 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x550u);  // 00161787 mov eax, [esi+0x550]
    c.esi = c.esi + 0x548u;  // 0016178D add esi, 0x548
    if (c.edi >= c.eax) {  // 00161795 jb 0x001617A6
        c.ecx = c.edi + 0x4u;  // 00161797 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0016179A push ecx
        c.edx = c.edi + 0x1u;  // 0016179B lea edx, [edi+0x01]
        Push(c, c.edx);  // 0016179E push edx
        c.ecx = c.esi;  // 0016179F mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x001617A6);  // 001617A1 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 001617A6 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 001617A8 add eax, edi
    Push(c, c.ebp);  // 001617AA push ebp
    W8(c.eax, uint8_t(0x0u));  // 001617AB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x001617B3);  // 001617AE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001617B3 add esp, 0x04
    if (c.eax == c.ebx) {  // 001617B8 jnz 0x001617BF
        c.eax = 0x922E94u;  // 001617BA mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 001617BF push 0xC4813666
    c.ecx = c.eax;  // 001617C4 mov ecx, eax
    CallAt(c, 0x0017C080, 0x001617CB);  // 001617C6 call 0x0017C080
    Push(c, c.eax);  // 001617CB push eax
    Push(c, c.ecx);  // 001617CC push ecx
    c.eax = c.esp + 0x1Cu;  // 001617CD lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 001617D1 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 001617D3 mov [esp+0x30], esp
    Push(c, c.eax);  // 001617D7 push eax
    CallAt(c, 0x0011D5E0, 0x001617DD);  // 001617D8 call 0x0011D5E0
    Push(c, c.ecx);  // 001617DD push ecx
    c.eax = c.esp;  // 001617DE mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001617E0 mov [esp+0x30], esp
    Push(c, c.ebp);  // 001617E4 push ebp
    W8(c.esp + 0x98u, uint8_t(0x15u));  // 001617E5 mov byte ptr [esp+0x98], 0x15
    W32(c.eax, c.ebp);  // 001617ED mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x001617F4);  // 001617EF call 0x0011DB20
    c.esi = c.eax;  // 001617F4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001617F6 add esp, 0x04
    if (c.esi == c.ebx) {  // 001617FB jnz 0x00161802
        c.esi = 0x922E94u;  // 001617FD mov esi, 0x922E94
    }
    Push(c, 0xC511E266u);  // 00161802 push 0xC511E266
    c.ecx = c.esi;  // 00161807 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016180E);  // 00161809 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00161810 jnz 0x0016181F
        Push(c, c.ebx);  // 00161812 push ebx
        Push(c, 0xC511E266u);  // 00161813 push 0xC511E266
        c.ecx = c.esi;  // 00161818 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0016181F);  // 0016181A call 0x0011EA10
    }
    W8(c.esp + 0x94u, uint8_t(0x7u));  // 0016181F mov byte ptr [esp+0x94], 0x07
    CallAt(c, R32(c.eax), 0x00161829);  // 00161827 call [eax]
    c.edx = R32(c.esp + 0x4Cu);  // 00161829 mov edx, [esp+0x4C]
    c.eax = 0u;  // 0016182D xor eax, eax
    c.esp = c.esp + 0xCu;  // 0016182F add esp, 0x0C
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 00161834 setnle al
    if (c.eax == c.ebx) goto loc_00161A57;  // 00161839 jz 0x00161A57
    W32(c.esp + 0x1Cu, 0x0u);  // 0016183F mov dword ptr [esp+0x1C], 0x00
    c.esi = 0x1u;  // 00161847 mov esi, 0x01
    // 0016184C lea esp, [esp] (filler)
loc_00161850:
    c.ecx = R32(c.esp + 0x40u);  // 00161850 mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 00161854 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00161859 jb 0x00161869
        c.eax = c.esi + 0x3u;  // 0016185B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0016185E push eax
        Push(c, c.esi);  // 0016185F push esi
        c.ecx = c.esp + 0x40u;  // 00161860 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00161869);  // 00161864 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 00161869 mov edx, [esp+0x1C]
    c.ecx = R32(c.esp + 0x38u);  // 0016186D mov ecx, [esp+0x38]
    c.ebp = c.edx + c.ecx * 1;  // 00161871 lea ebp, [edx+ecx*1]
    c.ecx = 0x36B1A5u;  // 00161874 mov ecx, 0x36B1A5
    Push(c, c.ecx);  // 00161879 push ecx
    Push(c, c.ecx);  // 0016187A push ecx
    c.eax = c.ebp;  // 0016187B mov eax, ebp
    c.eax = R32(c.eax);  // 0016187D mov eax, [eax]
    c.ecx = c.esp;  // 0016187F mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00161881 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 00161885 mov [ecx], eax
    CallAt(c, 0x001AD3F0, 0x0016188C);  // 00161887 call 0x001AD3F0
    c.ebx = R32(c.esp + 0x98u);  // 0016188C mov ebx, [esp+0x98]
    Push(c, c.ebx);  // 00161893 push ebx
    CallAt(c, 0x0011DB20, 0x00161899);  // 00161894 call 0x0011DB20
    c.edi = c.eax;  // 00161899 mov edi, eax
    c.esp = c.esp + 0xCu;  // 0016189B add esp, 0x0C
    if (c.edi == 0) {  // 001618A0 jnz 0x001618A7
        c.edi = 0x922E94u;  // 001618A2 mov edi, 0x922E94
    }
    Push(c, 0x2F31323Bu);  // 001618A7 push 0x2F31323B
    c.ecx = c.edi;  // 001618AC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001618B3);  // 001618AE call 0x0011DB70
    if (c.eax == 0) {  // 001618B5 jnz 0x001618C4
        Push(c, c.eax);  // 001618B7 push eax
        Push(c, 0x2F31323Bu);  // 001618B8 push 0x2F31323B
        c.ecx = c.edi;  // 001618BD mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001618C4);  // 001618BF call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 001618C4 mov edi, [eax]
    Push(c, c.ecx);  // 001618C6 push ecx
    c.ecx = c.esp;  // 001618C7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 001618C9 mov [esp+0x28], esp
    Push(c, 0x82531Cu);  // 001618CD push 0x82531C
    CallAt(c, 0x0011EB50, 0x001618D7);  // 001618D2 call 0x0011EB50
    Push(c, c.ecx);  // 001618D7 push ecx
    SetLow8(c.ecx, (c.edi != 0) ? 1u : 0u);  // 001618DA setnz cl
    c.eax = c.esp;  // 001618DD mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001618DF mov [esp+0x2C], esp
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 001618E3 mov byte ptr [eax], cl
    Push(c, c.ecx);  // 001618E5 push ecx
    c.eax = c.esp;  // 001618E6 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 001618E8 mov [esp+0x30], esp
    W32(c.eax, c.ebx);  // 001618EC mov [eax], ebx
    CallAt(c, 0x001837E0, 0x001618F3);  // 001618EE call 0x001837E0
    c.ecx = R32(c.esp + 0x4Cu);  // 001618F3 mov ecx, [esp+0x4C]
    c.eax = c.esi - 0x1u;  // 001618F7 lea eax, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 001618FA add esp, 0x0C
    if (c.eax >= c.ecx) {  // 001618FF jb 0x0016191A
        c.edx = c.esi + 0x3u;  // 00161901 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00161904 push edx
        Push(c, c.esi);  // 00161905 push esi
        c.ecx = c.esp + 0x40u;  // 00161906 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0016190F);  // 0016190A call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 0016190F mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x1Cu);  // 00161913 mov ecx, [esp+0x1C]
        c.ebp = c.ecx + c.eax * 1;  // 00161917 lea ebp, [ecx+eax*1]
    }
    c.ebx = R32(c.ebp);  // 0016191A mov ebx, [ebp]
    Push(c, 0x10u);  // 0016191D push 0x10
    CallAt(c, R32(0x922928u), 0x00161925);  // 0016191F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00161925 add esp, 0x04
    if (c.eax != 0) {  // 0016192A jz 0x00161940
        W32(c.eax, 0x7F4A1Cu);  // 0016192C mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.edi);  // 00161932 mov [eax+0x04], edi
        c.ecx = c.esi - 0x1u;  // 00161935 lea ecx, [esi-0x01]
        W32(c.eax + 0x8u, c.ebx);  // 00161938 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ecx);  // 0016193B mov [eax+0x0C], ecx
        goto loc_00161942;  // 0016193E jmp 0x00161942
    }
    c.eax = 0u;  // 00161940 xor eax, eax
loc_00161942:
    Push(c, 0x0u);  // 00161942 push 0x00
    Push(c, c.eax);  // 00161944 push eax
    Push(c, c.ebx);  // 00161945 push ebx
    Push(c, 0x0u);  // 00161946 push 0x00
    Push(c, 0x0u);  // 00161948 push 0x00
    Push(c, 0x0u);  // 0016194A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00161952);  // 0016194C call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 00161952 mov eax, [esp+0x58]
    c.edi = c.esi - 0x1u;  // 00161956 lea edi, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 00161959 add esp, 0x18
    if (c.edi >= c.eax) {  // 0016195E jb 0x00161979
        c.edx = c.esi + 0x3u;  // 00161960 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00161963 push edx
        Push(c, c.esi);  // 00161964 push esi
        c.ecx = c.esp + 0x40u;  // 00161965 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0016196E);  // 00161969 call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 0016196E mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x1Cu);  // 00161972 mov ecx, [esp+0x1C]
        c.ebp = c.ecx + c.eax * 1;  // 00161976 lea ebp, [ecx+eax*1]
    }
    Push(c, 0x14u);  // 00161979 push 0x14
    CallAt(c, R32(0x922928u), 0x00161981);  // 0016197B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00161981 add esp, 0x04
    if (c.eax != 0) {  // 00161986 jz 0x001619B1
        c.edx = R32(c.esp + 0x90u);  // 00161988 mov edx, [esp+0x90]
        W32(c.eax, 0x7F4AF4u);  // 0016198F mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x13C530u);  // 00161995 mov dword ptr [eax+0x04], 0x13C530
        W32(c.eax + 0x8u, c.edx);  // 0016199C mov [eax+0x08], edx
        c.ecx = R32(c.ebp);  // 0016199F mov ecx, [ebp]
        c.edx = R32(c.esp + 0x94u);  // 001619A2 mov edx, [esp+0x94]
        W32(c.eax + 0xCu, c.ecx);  // 001619A9 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 001619AC mov [eax+0x10], edx
        goto loc_001619B3;  // 001619AF jmp 0x001619B3
    }
    c.eax = 0u;  // 001619B1 xor eax, eax
loc_001619B3:
    Push(c, 0x0u);  // 001619B3 push 0x00
    Push(c, c.eax);  // 001619B5 push eax
    c.eax = R32(c.esp + 0x98u);  // 001619B6 mov eax, [esp+0x98]
    Push(c, c.eax);  // 001619BD push eax
    Push(c, 0x0u);  // 001619BE push 0x00
    Push(c, 0x0u);  // 001619C0 push 0x00
    Push(c, 0x0u);  // 001619C2 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001619CA);  // 001619C4 call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 001619CA mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 001619CE add esp, 0x18
    if (c.edi >= c.eax) {  // 001619D3 jb 0x001619EE
        c.ecx = c.esi + 0x3u;  // 001619D5 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 001619D8 push ecx
        Push(c, c.esi);  // 001619D9 push esi
        c.ecx = c.esp + 0x40u;  // 001619DA lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001619E3);  // 001619DE call 0x00015A90
        c.edx = R32(c.esp + 0x38u);  // 001619E3 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x1Cu);  // 001619E7 mov eax, [esp+0x1C]
        c.ebp = c.eax + c.edx * 1;  // 001619EB lea ebp, [eax+edx*1]
    }
    c.ebp = R32(c.ebp);  // 001619EE mov ebp, [ebp]
    Push(c, c.ebp);  // 001619F1 push ebp
    CallAt(c, 0x0011DB20, 0x001619F7);  // 001619F2 call 0x0011DB20
    c.edi = c.eax;  // 001619F7 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001619F9 add esp, 0x04
    if (c.edi == 0) {  // 001619FE jnz 0x00161A05
        c.edi = 0x922E94u;  // 00161A00 mov edi, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 00161A05 push 0x1EA97196
    c.ecx = c.edi;  // 00161A0A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00161A11);  // 00161A0C call 0x0011DB70
    if (c.eax == 0) {  // 00161A13 jnz 0x00161A30
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00161A15 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.ecx & 0xFF)));  // 00161A1B mov byte ptr [esp+0x28], cl
        c.edx = R32(c.esp + 0x28u);  // 00161A1F mov edx, [esp+0x28]
        Push(c, c.edx);  // 00161A23 push edx
        Push(c, 0x1EA97196u);  // 00161A24 push 0x1EA97196
        c.ecx = c.edi;  // 00161A29 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00161A30);  // 00161A2B call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x1Cu);  // 00161A30 mov edi, [esp+0x1C]
    c.edx = R32(c.esp + 0x40u);  // 00161A34 mov edx, [esp+0x40]
    c.esi = c.esi + 1u;  // 00161A38 inc esi
    W8(c.eax, uint8_t(0x0u));  // 00161A39 mov byte ptr [eax], 0x00
    c.ecx = 0u;  // 00161A3C xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 00161A3E add edi, 0x04
    c.eax = c.esi - 0x1u;  // 00161A41 lea eax, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 00161A46 setl cl
    W32(c.esp + 0x1Cu, c.edi);  // 00161A49 mov [esp+0x1C], edi
    c.eax = c.ecx;  // 00161A4D mov eax, ecx
    if (c.eax != 0) goto loc_00161850;  // 00161A51 jnz 0x00161850
loc_00161A57:
    c.ebp = R32(c.esp + 0x40u);  // 00161A57 mov ebp, [esp+0x40]
    c.eax = 0u;  // 00161A5B xor eax, eax
    c.esi = 0u;  // 00161A5D xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 00161A61 setnle al
    if (c.eax == 0) goto loc_00161B1A;  // 00161A66 jz 0x00161B1A
    // 00161A6C lea esp, [esp] (filler)
loc_00161A70:
    c.edx = R32(c.esp + 0x90u);  // 00161A70 mov edx, [esp+0x90]
    Push(c, c.edx);  // 00161A77 push edx
    c.eax = c.esp + 0x78u;  // 00161A78 lea eax, [esp+0x78]
    Push(c, c.eax);  // 00161A7C push eax
    CallAt(c, R32(0x922B20u), 0x00161A83);  // 00161A7D call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 00161A83 mov ecx, [eax+0x08]
    c.ebp = R32(c.eax);  // 00161A86 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00161A88 mov ebx, [eax+0x04]
    c.eax = R32(c.esp + 0x48u);  // 00161A8B mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 00161A8F add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x64u, c.ecx);  // 00161A94 mov [esp+0x64], ecx
    if (ua >= ub) {  // 00161A98 jb 0x00161AAB
        c.eax = c.esi + 0x1u;  // 00161A9A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00161A9D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00161AA0 push ecx
        Push(c, c.eax);  // 00161AA1 push eax
        c.ecx = c.esp + 0x40u;  // 00161AA2 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00161AAB);  // 00161AA6 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x38u);  // 00161AAB mov edx, [esp+0x38]
    c.edi = R32(c.edx + c.esi * 4);  // 00161AAF mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 00161AB2 lea eax, [edx+esi*4]
    Push(c, 0x1Cu);  // 00161AB5 push 0x1C
    CallAt(c, R32(0x922928u), 0x00161ABD);  // 00161AB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00161ABD add esp, 0x04
    if (c.eax != 0) {  // 00161AC2 jz 0x00161AEF
        c.edx = R32(c.esp + 0x64u);  // 00161AC4 mov edx, [esp+0x64]
        c.ecx = c.eax + 0xCu;  // 00161AC8 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F4B84u);  // 00161ACB mov dword ptr [eax], 0x7F4B84
        W32(c.eax + 0x4u, 0x122600u);  // 00161AD1 mov dword ptr [eax+0x04], 0x122600
        W32(c.eax + 0x8u, c.edi);  // 00161AD8 mov [eax+0x08], edi
        W32(c.ecx, c.ebp);  // 00161ADB mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 00161ADD mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 00161AE0 mov [ecx+0x08], edx
        c.ecx = R32(c.esp + 0x94u);  // 00161AE3 mov ecx, [esp+0x94]
        W32(c.eax + 0x18u, c.ecx);  // 00161AEA mov [eax+0x18], ecx
        goto loc_00161AF1;  // 00161AED jmp 0x00161AF1
    }
    c.eax = 0u;  // 00161AEF xor eax, eax
loc_00161AF1:
    Push(c, 0x0u);  // 00161AF1 push 0x00
    Push(c, c.eax);  // 00161AF3 push eax
    Push(c, c.edi);  // 00161AF4 push edi
    Push(c, 0x0u);  // 00161AF5 push 0x00
    Push(c, 0x0u);  // 00161AF7 push 0x00
    Push(c, 0x0u);  // 00161AF9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00161B01);  // 00161AFB call [0x0092216C]
    c.edx = R32(c.esp + 0x58u);  // 00161B01 mov edx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00161B05 add esp, 0x18
    c.esi = c.esi + 1u;  // 00161B08 inc esi
    c.eax = 0u;  // 00161B09 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00161B0D setl al
    if (c.eax != 0) goto loc_00161A70;  // 00161B12 jnz 0x00161A70
    c.ebp = c.edx;  // 00161B18 mov ebp, edx
loc_00161B1A:
    c.esi = R32(0x922EE0u);  // 00161B1A mov esi, [0x00922EE0]
    c.edi = R32(c.esp + 0x94u);  // 00161B20 mov edi, [esp+0x94]
    c.eax = R32(c.esi + 0x514u);  // 00161B27 mov eax, [esi+0x514]
    c.esi = c.esi + 0x50Cu;  // 00161B2D add esi, 0x50C
    if (c.edi < c.eax) {  // 00161B35 jnb 0x00161B48
        c.eax = R32(c.esi);  // 00161B37 mov eax, [esi]
        c.ebx = c.edi * 4;  // 00161B39 lea ebx, [edi*4]
        W32(c.esp + 0x1Cu, c.ebx);  // 00161B40 mov [esp+0x1C], ebx
        c.eax = c.eax + c.ebx;  // 00161B44 add eax, ebx
        goto loc_00161B68;  // 00161B46 jmp 0x00161B68
    }
    c.edx = c.edi + 0x4u;  // 00161B48 lea edx, [edi+0x04]
    Push(c, c.edx);  // 00161B4B push edx
    c.eax = c.edi + 0x1u;  // 00161B4C lea eax, [edi+0x01]
    Push(c, c.eax);  // 00161B4F push eax
    c.ecx = c.esi;  // 00161B50 mov ecx, esi
    CallAt(c, 0x0017B9A0, 0x00161B57);  // 00161B52 call 0x0017B9A0
    c.eax = R32(c.esi);  // 00161B57 mov eax, [esi]
    c.ecx = c.edi * 4;  // 00161B59 lea ecx, [edi*4]
    W32(c.esp + 0x1Cu, c.ecx);  // 00161B60 mov [esp+0x1C], ecx
    c.eax = c.eax + c.ecx;  // 00161B64 add eax, ecx
    c.ebx = c.ecx;  // 00161B66 mov ebx, ecx
loc_00161B68:
    W32(c.eax, 0x0u);  // 00161B68 mov dword ptr [eax], 0x00
    c.esi = R32(0x922EE0u);  // 00161B6E mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x2DCu);  // 00161B74 mov eax, [esi+0x2DC]
    c.esi = c.esi + 0x2D4u;  // 00161B7A add esi, 0x2D4
    if (c.edi >= c.eax) {  // 00161B82 jb 0x00161B93
        c.ecx = c.edi + 0x4u;  // 00161B84 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00161B87 push ecx
        c.edx = c.edi + 0x1u;  // 00161B88 lea edx, [edi+0x01]
        Push(c, c.edx);  // 00161B8B push edx
        c.ecx = c.esi;  // 00161B8C mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x00161B93);  // 00161B8E call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 00161B93 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00161B95 add eax, ebx
    c.ebx = R32(c.esp + 0x90u);  // 00161B97 mov ebx, [esp+0x90]
    Push(c, c.ebx);  // 00161B9E push ebx
    W32(c.eax, 0x0u);  // 00161B9F mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00161BAA);  // 00161BA5 call 0x0011DB20
    c.esi = c.eax;  // 00161BAA mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161BAC add esp, 0x04
    if (c.esi == 0) {  // 00161BB1 jnz 0x00161BB8
        c.esi = 0x922E94u;  // 00161BB3 mov esi, 0x922E94
    }
    Push(c, 0x34314719u);  // 00161BB8 push 0x34314719
    c.ecx = c.esi;  // 00161BBD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00161BC4);  // 00161BBF call 0x0011DB70
    if (c.eax == 0) {  // 00161BC6 jnz 0x00161BE2
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00161BC8 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x28u, uint8_t((c.eax & 0xFF)));  // 00161BCD mov byte ptr [esp+0x28], al
        c.ecx = R32(c.esp + 0x28u);  // 00161BD1 mov ecx, [esp+0x28]
        Push(c, c.ecx);  // 00161BD5 push ecx
        Push(c, 0x34314719u);  // 00161BD6 push 0x34314719
        c.ecx = c.esi;  // 00161BDB mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00161BE2);  // 00161BDD call 0x0011EA10
    }
    Push(c, c.ebx);  // 00161BE2 push ebx
    W8(c.eax, uint8_t(0x0u));  // 00161BE3 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00161BEB);  // 00161BE6 call 0x0011DB20
    c.esi = c.eax;  // 00161BEB mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161BED add esp, 0x04
    if (c.esi == 0) {  // 00161BF2 jnz 0x00161BF9
        c.esi = 0x922E94u;  // 00161BF4 mov esi, 0x922E94
    }
    Push(c, 0x872C50BFu);  // 00161BF9 push 0x872C50BF
    c.ecx = c.esi;  // 00161BFE mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00161C05);  // 00161C00 call 0x0011DB70
    if (c.eax == 0) {  // 00161C07 jnz 0x00161C1B
        c.eax = R32(0x922EC0u);  // 00161C09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00161C0E push eax
        Push(c, 0x872C50BFu);  // 00161C0F push 0x872C50BF
        c.ecx = c.esi;  // 00161C14 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00161C1B);  // 00161C16 call 0x0011EA10
    }
    Push(c, 0x18u);  // 00161C1B push 0x18
    W32(c.eax, 0x0u);  // 00161C1D mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x00161C29);  // 00161C23 call [0x00922928]
    c.esi = c.eax;  // 00161C29 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161C2B add esp, 0x04
    W32(c.esp + 0x28u, c.esi);  // 00161C2E mov [esp+0x28], esi
    if (c.esi != 0) {  // 00161C34 jz 0x00161C67
        W32(c.esi, 0x7F9A78u);  // 00161C36 mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x13CF40u);  // 00161C3C mov dword ptr [esi+0x04], 0x13CF40
        c.ecx = c.esi + 0xCu;  // 00161C43 lea ecx, [esi+0x0C]
        c.eax = 0u;  // 00161C46 xor eax, eax
        W32(c.esi + 0x8u, c.ebx);  // 00161C48 mov [esi+0x08], ebx
        c.edx = c.esp + 0x38u;  // 00161C4B lea edx, [esp+0x38]
        Push(c, c.edx);  // 00161C4F push edx
        W8(c.esp + 0x8Cu, uint8_t(0x17u));  // 00161C50 mov byte ptr [esp+0x8C], 0x17
        W32(c.ecx, c.eax);  // 00161C58 mov [ecx], eax
        W32(c.ecx + 0x4u, c.eax);  // 00161C5A mov [ecx+0x04], eax
        W32(c.ecx + 0x8u, c.eax);  // 00161C5D mov [ecx+0x08], eax
        CallAt(c, 0x0045C270, 0x00161C65);  // 00161C60 call 0x0045C270
        goto loc_00161C69;  // 00161C65 jmp 0x00161C69
    }
    c.esi = 0u;  // 00161C67 xor esi, esi
loc_00161C69:
    Push(c, 0x0u);  // 00161C69 push 0x00
    Push(c, c.esi);  // 00161C6B push esi
    Push(c, c.ebx);  // 00161C6C push ebx
    Push(c, 0x0u);  // 00161C6D push 0x00
    Push(c, 0x0u);  // 00161C6F push 0x00
    Push(c, 0x0u);  // 00161C71 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x7u));  // 00161C73 mov byte ptr [esp+0xA0], 0x07
    CallAt(c, R32(0x92216Cu), 0x00161C81);  // 00161C7B call [0x0092216C]
    Push(c, 0x10u);  // 00161C81 push 0x10
    CallAt(c, R32(0x922928u), 0x00161C89);  // 00161C83 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00161C89 add esp, 0x1C
    if (c.eax != 0) {  // 00161C8E jz 0x00161CA5
        W32(c.eax, 0x7F4A1Cu);  // 00161C90 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x122470u);  // 00161C96 mov dword ptr [eax+0x04], 0x122470
        W32(c.eax + 0x8u, c.ebx);  // 00161C9D mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00161CA0 mov [eax+0x0C], edi
        goto loc_00161CA7;  // 00161CA3 jmp 0x00161CA7
    }
    c.eax = 0u;  // 00161CA5 xor eax, eax
loc_00161CA7:
    Push(c, 0x0u);  // 00161CA7 push 0x00
    Push(c, c.eax);  // 00161CA9 push eax
    Push(c, c.ebx);  // 00161CAA push ebx
    Push(c, 0x0u);  // 00161CAB push 0x00
    Push(c, 0x0u);  // 00161CAD push 0x00
    Push(c, 0x0u);  // 00161CAF push 0x00
    CallAt(c, R32(0x92216Cu), 0x00161CB7);  // 00161CB1 call [0x0092216C]
    Push(c, 0x10u);  // 00161CB7 push 0x10
    CallAt(c, R32(0x922928u), 0x00161CBF);  // 00161CB9 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00161CBF add esp, 0x1C
    if (c.eax != 0) {  // 00161CC4 jz 0x00161CDB
        W32(c.eax, 0x7F4A1Cu);  // 00161CC6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x13C710u);  // 00161CCC mov dword ptr [eax+0x04], 0x13C710
        W32(c.eax + 0x8u, c.ebx);  // 00161CD3 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 00161CD6 mov [eax+0x0C], edi
        goto loc_00161CDD;  // 00161CD9 jmp 0x00161CDD
    }
    c.eax = 0u;  // 00161CDB xor eax, eax
loc_00161CDD:
    Push(c, 0x0u);  // 00161CDD push 0x00
    Push(c, c.eax);  // 00161CDF push eax
    Push(c, c.ebx);  // 00161CE0 push ebx
    Push(c, 0x0u);  // 00161CE1 push 0x00
    Push(c, 0x0u);  // 00161CE3 push 0x00
    Push(c, 0x0u);  // 00161CE5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00161CED);  // 00161CE7 call [0x0092216C]
    c.eax = c.esp + 0x2Cu;  // 00161CED lea eax, [esp+0x2C]
    Push(c, 0x825340u);  // 00161CF1 push 0x825340
    Push(c, c.eax);  // 00161CF6 push eax
    CallAt(c, 0x0011D7C0, 0x00161CFC);  // 00161CF7 call 0x0011D7C0
    c.esp = c.esp + 0x20u;  // 00161CFC add esp, 0x20
    if ((c.eax & 0xFF) == 0) goto loc_00161E25;  // 00161D01 jz 0x00161E25
    Push(c, 0x824A94u);  // 00161D07 push 0x824A94
    c.ecx = c.esp + 0x2Cu;  // 00161D0C lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00161D15);  // 00161D10 call 0x0011EB50
    c.ebx = c.eax;  // 00161D15 mov ebx, eax
    Push(c, 0x14u);  // 00161D17 push 0x14
    W8(c.esp + 0x8Cu, uint8_t(0x18u));  // 00161D19 mov byte ptr [esp+0x8C], 0x18
    CallAt(c, R32(0x922928u), 0x00161D27);  // 00161D21 call [0x00922928]
    c.esi = c.eax;  // 00161D27 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161D29 add esp, 0x04
    W32(c.esp + 0x24u, c.esi);  // 00161D2C mov [esp+0x24], esi
    if (c.esi != 0) {  // 00161D32 jz 0x00161D61
        c.ecx = R32(c.esp + 0x90u);  // 00161D34 mov ecx, [esp+0x90]
        W32(c.esi, 0x7F8F7Cu);  // 00161D3B mov dword ptr [esi], 0x7F8F7C
        W32(c.esi + 0x4u, 0x1336E0u);  // 00161D41 mov dword ptr [esi+0x04], 0x1336E0
        W32(c.esi + 0x8u, c.ecx);  // 00161D48 mov [esi+0x08], ecx
        Push(c, c.ebx);  // 00161D4B push ebx
        c.ecx = c.esi + 0xCu;  // 00161D4C lea ecx, [esi+0x0C]
        W8(c.esp + 0x8Cu, uint8_t(0x1Au));  // 00161D4F mov byte ptr [esp+0x8C], 0x1A
        CallAt(c, 0x0011D5E0, 0x00161D5C);  // 00161D57 call 0x0011D5E0
        W32(c.esi + 0x10u, c.edi);  // 00161D5C mov [esi+0x10], edi
        goto loc_00161D63;  // 00161D5F jmp 0x00161D63
    }
    c.esi = 0u;  // 00161D61 xor esi, esi
loc_00161D63:
    c.edx = R32(c.esp + 0x90u);  // 00161D63 mov edx, [esp+0x90]
    Push(c, 0x0u);  // 00161D6A push 0x00
    Push(c, c.esi);  // 00161D6C push esi
    Push(c, c.edx);  // 00161D6D push edx
    Push(c, 0x0u);  // 00161D6E push 0x00
    Push(c, 0x0u);  // 00161D70 push 0x00
    Push(c, 0x0u);  // 00161D72 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x18u));  // 00161D74 mov byte ptr [esp+0xA0], 0x18
    CallAt(c, R32(0x92216Cu), 0x00161D82);  // 00161D7C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00161D82 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00161D85 lea ecx, [esp+0x28]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 00161D89 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x00161D96);  // 00161D91 call 0x0011D640
    Push(c, 0x825304u);  // 00161D96 push 0x825304
    c.ecx = c.esp + 0x2Cu;  // 00161D9B lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00161DA4);  // 00161D9F call 0x0011EB50
    c.ebx = c.eax;  // 00161DA4 mov ebx, eax
    Push(c, 0x14u);  // 00161DA6 push 0x14
    W8(c.esp + 0x8Cu, uint8_t(0x1Bu));  // 00161DA8 mov byte ptr [esp+0x8C], 0x1B
    CallAt(c, R32(0x922928u), 0x00161DB6);  // 00161DB0 call [0x00922928]
    c.esi = c.eax;  // 00161DB6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00161DB8 add esp, 0x04
    W32(c.esp + 0x24u, c.esi);  // 00161DBB mov [esp+0x24], esi
    if (c.esi != 0) {  // 00161DC1 jz 0x00161DF0
        c.eax = R32(c.esp + 0x90u);  // 00161DC3 mov eax, [esp+0x90]
        W32(c.esi, 0x7F8F7Cu);  // 00161DCA mov dword ptr [esi], 0x7F8F7C
        W32(c.esi + 0x4u, 0x1336E0u);  // 00161DD0 mov dword ptr [esi+0x04], 0x1336E0
        Push(c, c.ebx);  // 00161DD7 push ebx
        c.ecx = c.esi + 0xCu;  // 00161DD8 lea ecx, [esi+0x0C]
        W8(c.esp + 0x8Cu, uint8_t(0x1Du));  // 00161DDB mov byte ptr [esp+0x8C], 0x1D
        W32(c.esi + 0x8u, c.eax);  // 00161DE3 mov [esi+0x08], eax
        CallAt(c, 0x0011D5E0, 0x00161DEB);  // 00161DE6 call 0x0011D5E0
        W32(c.esi + 0x10u, c.edi);  // 00161DEB mov [esi+0x10], edi
        goto loc_00161DF2;  // 00161DEE jmp 0x00161DF2
    }
    c.esi = 0u;  // 00161DF0 xor esi, esi
loc_00161DF2:
    c.ecx = R32(c.esp + 0x90u);  // 00161DF2 mov ecx, [esp+0x90]
    Push(c, 0x0u);  // 00161DF9 push 0x00
    Push(c, c.esi);  // 00161DFB push esi
    Push(c, c.ecx);  // 00161DFC push ecx
    Push(c, 0x0u);  // 00161DFD push 0x00
    Push(c, 0x0u);  // 00161DFF push 0x00
    Push(c, 0x0u);  // 00161E01 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x1Bu));  // 00161E03 mov byte ptr [esp+0xA0], 0x1B
    CallAt(c, R32(0x92216Cu), 0x00161E11);  // 00161E0B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00161E11 add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 00161E14 lea ecx, [esp+0x28]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 00161E18 mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x00161E25);  // 00161E20 call 0x0011D640
loc_00161E25:
    Push(c, 0x0u);  // 00161E25 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00161E27 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5D0, 0x00161E30);  // 00161E2B call 0x0011D5D0
    Push(c, 0x0u);  // 00161E30 push 0x00
    c.ecx = c.esp + 0x24u;  // 00161E32 lea ecx, [esp+0x24]
    W8(c.esp + 0x8Cu, uint8_t(0x1Eu));  // 00161E36 mov byte ptr [esp+0x8C], 0x1E
    CallAt(c, 0x0011D5D0, 0x00161E43);  // 00161E3E call 0x0011D5D0
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 00161E43 mov byte ptr [esp+0x88], 0x1F
    goto loc_00161E50;  // 00161E4B jmp 0x00161E50
loc_00161E50:
    c.esi = R32(0x922EE0u);  // 00161E50 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x68Cu);  // 00161E56 mov eax, [esi+0x68C]
    c.esi = c.esi + 0x684u;  // 00161E5C add esi, 0x684
    if (c.edi >= c.eax) {  // 00161E64 jb 0x00161E75
        c.edx = c.edi + 0x4u;  // 00161E66 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00161E69 push edx
        c.eax = c.edi + 0x1u;  // 00161E6A lea eax, [edi+0x01]
        Push(c, c.eax);  // 00161E6D push eax
        c.ecx = c.esi;  // 00161E6E mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00161E75);  // 00161E70 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00161E75 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 00161E77 mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00161E7A add eax, edi
    if ((c.ecx & 0xFF) == 0) goto loc_00162916;  // 00161E7E jz 0x00162916
    c.ecx = c.esp + 0x14u;  // 00161E84 lea ecx, [esp+0x14]
    Push(c, 0x8251F8u);  // 00161E88 push 0x8251F8
    Push(c, c.ecx);  // 00161E8D push ecx
    CallAt(c, 0x0011D7C0, 0x00161E93);  // 00161E8E call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161E93 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00162556;  // 00161E98 jnz 0x00162556
    c.edx = c.esp + 0x14u;  // 00161E9E lea edx, [esp+0x14]
    Push(c, 0x823544u);  // 00161EA2 push 0x823544
    Push(c, c.edx);  // 00161EA7 push edx
    CallAt(c, 0x0011D7C0, 0x00161EAD);  // 00161EA8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161EAD add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00162556;  // 00161EB2 jnz 0x00162556
    c.eax = c.esp + 0x14u;  // 00161EB8 lea eax, [esp+0x14]
    Push(c, 0x823538u);  // 00161EBC push 0x823538
    Push(c, c.eax);  // 00161EC1 push eax
    CallAt(c, 0x0011D7C0, 0x00161EC7);  // 00161EC2 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00161EC7 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00162251;  // 00161ECC jz 0x00162251
    c.ecx = R32(0x922EE0u);  // 00161ED2 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x4u);  // 00161ED8 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 00161EDB push edx
    CallAt(c, 0x0011DB20, 0x00161EE1);  // 00161EDC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00161EE1 add esp, 0x04
    if (c.eax == 0) {  // 00161EE6 jnz 0x00161EED
        c.eax = 0x922E94u;  // 00161EE8 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x5Cu;  // 00161EED lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00161EF1 push ecx
    c.ecx = c.eax + 0x10u;  // 00161EF2 lea ecx, [eax+0x10]
    CallAt(c, 0x0017CA10, 0x00161EFA);  // 00161EF5 call 0x0017CA10
    c.esi = c.eax;  // 00161EFA mov esi, eax
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W8(c.esp + 0x88u, uint8_t(0x26u));  // 00161EFF mov byte ptr [esp+0x88], 0x26
    if (ua >= ub) {  // 00161F07 jb 0x00161F18
        c.edx = c.edi + 0x4u;  // 00161F09 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00161F0C push edx
        c.eax = c.edi + 0x1u;  // 00161F0D lea eax, [edi+0x01]
        Push(c, c.eax);  // 00161F10 push eax
        c.ecx = c.esi;  // 00161F11 mov ecx, esi
        CallAt(c, 0x0017BF40, 0x00161F18);  // 00161F13 call 0x0017BF40
    }
    c.eax = R32(c.esi);  // 00161F18 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.edi * 1)));  // 00161F1A mov dl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00161F1D add eax, edi
    c.eax = R32(c.esp + 0x5Cu);  // 00161F1F mov eax, [esp+0x5C]
    SetLow8(c.ebx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 00161F25 setz bl
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 00161F2A mov byte ptr [esp+0x88], 0x1F
    if (ua != 0) {  // 00161F32 jz 0x00161F3D
        Push(c, c.eax);  // 00161F34 push eax
        CallAt(c, 0x002F5E10, 0x00161F3A);  // 00161F35 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00161F3A add esp, 0x04
    }
    c.eax = 0u;  // 00161F3D xor eax, eax
    c.esi = 0u;  // 00161F3F xor esi, esi
    if ((c.ebx & 0xFF) == 0) goto loc_001621F6;  // 00161F43 jz 0x001621F6
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 00161F4B setnle al
    if (c.eax == 0) goto loc_00161F99;  // 00161F50 jz 0x00161F99
    c.ebx = R32(c.esp + 0x38u);  // 00161F52 mov ebx, [esp+0x38]
loc_00161F56:
    if (c.esi >= c.ebp) {  // 00161F58 jb 0x00161F73
        c.eax = c.esi + 0x1u;  // 00161F5A lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00161F5D lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00161F60 push ecx
        Push(c, c.eax);  // 00161F61 push eax
        c.ecx = c.esp + 0x40u;  // 00161F62 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00161F6B);  // 00161F66 call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 00161F6B mov ebx, [esp+0x38]
        c.ebp = R32(c.esp + 0x40u);  // 00161F6F mov ebp, [esp+0x40]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 00161F73 mov edx, [ebx+esi*4]
    c.eax = 0x36B1A5u;  // 00161F76 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00161F7B push eax
    Push(c, c.ecx);  // 00161F7C push ecx
    c.eax = c.esp;  // 00161F7D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00161F7F mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00161F83 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00161F8A);  // 00161F85 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00161F8A add esp, 0x08
    c.esi = c.esi + 1u;  // 00161F8D inc esi
    c.eax = 0u;  // 00161F8E xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00161F92 setl al
    if (c.eax != 0) goto loc_00161F56;  // 00161F97 jnz 0x00161F56
loc_00161F99:
    c.esi = R32(0x922EE0u);  // 00161F99 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x550u);  // 00161F9F mov eax, [esi+0x550]
    c.esi = c.esi + 0x548u;  // 00161FA5 add esi, 0x548
    if (c.edi >= c.eax) {  // 00161FAD jb 0x00161FBE
        c.eax = c.edi + 0x4u;  // 00161FAF lea eax, [edi+0x04]
        Push(c, c.eax);  // 00161FB2 push eax
        c.ecx = c.edi + 0x1u;  // 00161FB3 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00161FB6 push ecx
        c.ecx = c.esi;  // 00161FB7 mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00161FBE);  // 00161FB9 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00161FBE mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 00161FC0 mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 00161FC3 add eax, edi
    if ((c.ecx & 0xFF) != 0) goto loc_00162030;  // 00161FC7 jnz 0x00162030
    c.esi = R32(0x922EE0u);  // 00161FC9 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x2DCu);  // 00161FCF mov eax, [esi+0x2DC]
    c.esi = c.esi + 0x2D4u;  // 00161FD5 add esi, 0x2D4
    if (c.edi >= c.eax) {  // 00161FDD jb 0x00161FEE
        c.edx = c.edi + 0x4u;  // 00161FDF lea edx, [edi+0x04]
        Push(c, c.edx);  // 00161FE2 push edx
        c.eax = c.edi + 0x1u;  // 00161FE3 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00161FE6 push eax
        c.ecx = c.esi;  // 00161FE7 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x00161FEE);  // 00161FE9 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 00161FEE mov eax, [esi]
    c.ebx = R32(c.esp + 0x1Cu);  // 00161FF0 mov ebx, [esp+0x1C]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00161FF4 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 00161FF7 add eax, ebx
    if (c.ecx != 0) goto loc_00162099;  // 00161FFB jnz 0x00162099
    c.esi = R32(0x922EE0u);  // 00162001 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x2DCu);  // 00162007 mov eax, [esi+0x2DC]
    c.esi = c.esi + 0x2D4u;  // 0016200D add esi, 0x2D4
    if (c.edi >= c.eax) {  // 00162015 jb 0x00162026
        c.ecx = c.edi + 0x4u;  // 00162017 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0016201A push ecx
        c.edx = c.edi + 0x1u;  // 0016201B lea edx, [edi+0x01]
        Push(c, c.edx);  // 0016201E push edx
        c.ecx = c.esi;  // 0016201F mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x00162026);  // 00162021 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 00162026 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 00162028 add eax, ebx
    W32(c.eax, 0x1u);  // 0016202A mov dword ptr [eax], 0x01
loc_00162030:
    Push(c, 0x804310u);  // 00162030 push 0x804310
loc_00162035:
    c.ecx = c.esp + 0x1Cu;  // 00162035 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011DD20, 0x0016203E);  // 00162039 call 0x0011DD20
    Push(c, 0x18u);  // 0016203E push 0x18
    CallAt(c, R32(0x922928u), 0x00162046);  // 00162040 call [0x00922928]
    c.esi = c.eax;  // 00162046 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00162048 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 0016204B mov [esp+0x2C], esi
    if (c.esi == 0) goto loc_001620B0;  // 00162051 jz 0x001620B0
    c.ebx = R32(c.esp + 0x90u);  // 00162053 mov ebx, [esp+0x90]
    c.eax = c.esp + 0x18u;  // 0016205A lea eax, [esp+0x18]
    W32(c.esi, 0x8244D0u);  // 0016205E mov dword ptr [esi], 0x8244D0
    W32(c.esi + 0x4u, 0x1441C0u);  // 00162064 mov dword ptr [esi+0x04], 0x1441C0
    Push(c, c.eax);  // 0016206B push eax
    c.ecx = c.esi + 0xCu;  // 0016206C lea ecx, [esi+0x0C]
    W8(c.esp + 0x8Cu, uint8_t(0x28u));  // 0016206F mov byte ptr [esp+0x8C], 0x28
    W32(c.esi + 0x8u, c.ebx);  // 00162077 mov [esi+0x08], ebx
    CallAt(c, 0x0011D5E0, 0x0016207F);  // 0016207A call 0x0011D5E0
    Push(c, 0x922E90u);  // 0016207F push 0x922E90
    c.ecx = c.esi + 0x14u;  // 00162084 lea ecx, [esi+0x14]
    W8(c.esp + 0x8Cu, uint8_t(0x29u));  // 00162087 mov byte ptr [esp+0x8C], 0x29
    W32(c.esi + 0x10u, c.edi);  // 0016208F mov [esi+0x10], edi
    CallAt(c, 0x0011D5E0, 0x00162097);  // 00162092 call 0x0011D5E0
    goto loc_001620B9;  // 00162097 jmp 0x001620B9
loc_00162099:
    Push(c, 0x64u);  // 00162099 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001620A1);  // 0016209B call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001620A1 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x46u)) goto loc_00162030;  // 001620A7 jle 0x00162030
    Push(c, 0x82C09Cu);  // 001620A9 push 0x82C09C
    goto loc_00162035;  // 001620AE jmp 0x00162035
loc_001620B0:
    c.ebx = R32(c.esp + 0x90u);  // 001620B0 mov ebx, [esp+0x90]
    c.esi = 0u;  // 001620B7 xor esi, esi
loc_001620B9:
    Push(c, 0x0u);  // 001620B9 push 0x00
    Push(c, c.esi);  // 001620BB push esi
    Push(c, c.ebx);  // 001620BC push ebx
    Push(c, 0x0u);  // 001620BD push 0x00
    Push(c, 0x0u);  // 001620BF push 0x00
    Push(c, 0x0u);  // 001620C1 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x1Fu));  // 001620C3 mov byte ptr [esp+0xA0], 0x1F
    CallAt(c, R32(0x92216Cu), 0x001620D1);  // 001620CB call [0x0092216C]
    c.ecx = c.esp + 0x30u;  // 001620D1 lea ecx, [esp+0x30]
    Push(c, 0x82C09Cu);  // 001620D5 push 0x82C09C
    Push(c, c.ecx);  // 001620DA push ecx
    CallAt(c, 0x0011D7C0, 0x001620E0);  // 001620DB call 0x0011D7C0
    c.esp = c.esp + 0x20u;  // 001620E0 add esp, 0x20
    if ((c.eax & 0xFF) != 0) {  // 001620E5 jz 0x00162123
        Push(c, 0x8252F8u);  // 001620E7 push 0x8252F8
        c.ecx = c.esp + 0x28u;  // 001620EC lea ecx, [esp+0x28]
        CallAt(c, 0x0011EB50, 0x001620F5);  // 001620F0 call 0x0011EB50
        Push(c, 0x0u);  // 001620F5 push 0x00
        Push(c, 0x0u);  // 001620F7 push 0x00
        Push(c, 0x0u);  // 001620F9 push 0x00
        c.edx = c.esp + 0x30u;  // 001620FB lea edx, [esp+0x30]
        Push(c, c.edx);  // 001620FF push edx
        Push(c, c.ebx);  // 00162100 push ebx
        W8(c.esp + 0x9Cu, uint8_t(0x2Au));  // 00162101 mov byte ptr [esp+0x9C], 0x2A
        CallAt(c, R32(0x9221DCu), 0x0016210F);  // 00162109 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0016210F add esp, 0x14
        c.ecx = c.esp + 0x24u;  // 00162112 lea ecx, [esp+0x24]
        W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 00162116 mov byte ptr [esp+0x88], 0x1F
        CallAt(c, 0x0011D640, 0x00162123);  // 0016211E call 0x0011D640
    }
    c.ebx = R32(c.esp + 0x40u);  // 00162123 mov ebx, [esp+0x40]
    c.eax = 0u;  // 00162127 xor eax, eax
    c.edi = 0u;  // 00162129 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0016212D setnle al
    if (c.eax == 0) goto loc_001621D9;  // 00162132 jz 0x001621D9
    f_16213A = c.edi >= c.ebx;  // 00162138 cmp edi, ebx (the flags 0016213A uses)
loc_0016213A:
    if (!(f_16213A)) {  // 0016213A jnb 0x00162145
        c.eax = R32(c.esp + 0x38u);  // 0016213C mov eax, [esp+0x38]
        c.eax = c.eax + c.edi * 4;  // 00162140 lea eax, [eax+edi*4]
        goto loc_00162161;  // 00162143 jmp 0x00162161
    }
    c.eax = c.edi + 0x1u;  // 00162145 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00162148 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0016214B push ecx
    Push(c, c.eax);  // 0016214C push eax
    c.ecx = c.esp + 0x40u;  // 0016214D lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00162156);  // 00162151 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00162156 mov edx, [esp+0x38]
    c.ebx = R32(c.esp + 0x40u);  // 0016215A mov ebx, [esp+0x40]
    c.eax = c.edx + c.edi * 4;  // 0016215E lea eax, [edx+edi*4]
loc_00162161:
    c.ebp = R32(c.eax);  // 00162161 mov ebp, [eax]
    Push(c, 0x18u);  // 00162163 push 0x18
    CallAt(c, R32(0x922928u), 0x0016216B);  // 00162165 call [0x00922928]
    c.esi = c.eax;  // 0016216B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016216D add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 00162170 mov [esp+0x2C], esi
    if (c.esi != 0) {  // 00162176 jz 0x001621B3
        c.eax = R32(c.esp + 0x90u);  // 00162178 mov eax, [esp+0x90]
        c.ecx = R32(c.esp + 0x94u);  // 0016217F mov ecx, [esp+0x94]
        W32(c.esi, 0x7FFB0Cu);  // 00162186 mov dword ptr [esi], 0x7FFB0C
        W32(c.esi + 0x4u, 0x143CB0u);  // 0016218C mov dword ptr [esi+0x04], 0x143CB0
        W32(c.esi + 0x8u, c.ebp);  // 00162193 mov [esi+0x08], ebp
        W32(c.esi + 0xCu, c.eax);  // 00162196 mov [esi+0x0C], eax
        c.edx = c.esp + 0x18u;  // 00162199 lea edx, [esp+0x18]
        W32(c.esi + 0x10u, c.ecx);  // 0016219D mov [esi+0x10], ecx
        Push(c, c.edx);  // 001621A0 push edx
        c.ecx = c.esi + 0x14u;  // 001621A1 lea ecx, [esi+0x14]
        W8(c.esp + 0x8Cu, uint8_t(0x2Cu));  // 001621A4 mov byte ptr [esp+0x8C], 0x2C
        CallAt(c, 0x0011D5E0, 0x001621B1);  // 001621AC call 0x0011D5E0
        goto loc_001621B5;  // 001621B1 jmp 0x001621B5
    }
    c.esi = 0u;  // 001621B3 xor esi, esi
loc_001621B5:
    Push(c, 0x0u);  // 001621B5 push 0x00
    Push(c, c.esi);  // 001621B7 push esi
    Push(c, c.ebp);  // 001621B8 push ebp
    Push(c, 0x0u);  // 001621B9 push 0x00
    Push(c, 0x0u);  // 001621BB push 0x00
    Push(c, 0x0u);  // 001621BD push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x1Fu));  // 001621BF mov byte ptr [esp+0xA0], 0x1F
    CallAt(c, R32(0x92216Cu), 0x001621CD);  // 001621C7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001621CD add esp, 0x18
    c.edi = c.edi + 1u;  // 001621D0 inc edi
    f_16213A = c.edi >= c.ebx;  // 001621D1 cmp edi, ebx (the flags 0016213A uses)
    if (int32_t(c.edi) < int32_t(c.ebx)) goto loc_0016213A;  // 001621D3 jl 0x0016213A
loc_001621D9:
    Push(c, 0x40000000u);  // 001621D9 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x001621E3);  // 001621DE call 0x0011E4F0
    c.ebp = R32(c.esp + 0x44u);  // 001621E3 mov ebp, [esp+0x44]
    c.edi = R32(c.esp + 0x98u);  // 001621E7 mov edi, [esp+0x98]
    c.esp = c.esp + 0x4u;  // 001621EE add esp, 0x04
    goto loc_00161E50;  // 001621F1 jmp 0x00161E50
loc_001621F6:
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 001621F8 setnle al
    if (c.eax == 0) goto loc_0016223F;  // 001621FD jz 0x0016223F
    c.ebx = R32(c.esp + 0x38u);  // 001621FF mov ebx, [esp+0x38]
    f_162205 = c.esi < c.ebp;  // 00162203 cmp esi, ebp (the flags 00162205 uses)
loc_00162205:
    if (!(f_162205)) {  // 00162205 jb 0x00162220
        c.eax = c.esi + 0x1u;  // 00162207 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0016220A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0016220D push ecx
        Push(c, c.eax);  // 0016220E push eax
        c.ecx = c.esp + 0x40u;  // 0016220F lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00162218);  // 00162213 call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 00162218 mov ebx, [esp+0x38]
        c.ebp = R32(c.esp + 0x40u);  // 0016221C mov ebp, [esp+0x40]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 00162220 mov edx, [ebx+esi*4]
    c.eax = 0x7151174u;  // 00162223 mov eax, 0x7151174
    Push(c, c.eax);  // 00162228 push eax
    Push(c, c.ecx);  // 00162229 push ecx
    c.eax = c.esp;  // 0016222A mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0016222C mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 00162230 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00162237);  // 00162232 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00162237 add esp, 0x08
    c.esi = c.esi + 1u;  // 0016223A inc esi
    f_162205 = c.esi < c.ebp;  // 0016223B cmp esi, ebp (the flags 00162205 uses)
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_00162205;  // 0016223D jl 0x00162205
loc_0016223F:
    Push(c, 0x3F800000u);  // 0016223F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00162249);  // 00162244 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00162249 add esp, 0x04
    goto loc_00161E50;  // 0016224C jmp 0x00161E50
loc_00162251:
    c.eax = c.esp + 0x14u;  // 00162251 lea eax, [esp+0x14]
    Push(c, 0x825340u);  // 00162255 push 0x825340
    Push(c, c.eax);  // 0016225A push eax
    CallAt(c, 0x0011D7C0, 0x00162260);  // 0016225B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00162260 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00161E50;  // 00162265 jz 0x00161E50
    c.ecx = R32(0x922EE0u);  // 0016226B mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x4u);  // 00162271 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 00162274 push edx
    CallAt(c, 0x0011DB20, 0x0016227A);  // 00162275 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016227A add esp, 0x04
    if (c.eax == 0) {  // 0016227F jnz 0x00162286
        c.eax = 0x922E94u;  // 00162281 mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x68u;  // 00162286 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0016228A push ecx
    c.ecx = c.eax + 0x10u;  // 0016228B lea ecx, [eax+0x10]
    CallAt(c, 0x0017CA10, 0x00162293);  // 0016228E call 0x0017CA10
    c.esi = c.eax;  // 00162293 mov esi, eax
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W8(c.esp + 0x88u, uint8_t(0x2Du));  // 00162298 mov byte ptr [esp+0x88], 0x2D
    if (ua >= ub) {  // 001622A0 jb 0x001622B1
        c.edx = c.edi + 0x4u;  // 001622A2 lea edx, [edi+0x04]
        Push(c, c.edx);  // 001622A5 push edx
        c.eax = c.edi + 0x1u;  // 001622A6 lea eax, [edi+0x01]
        Push(c, c.eax);  // 001622A9 push eax
        c.ecx = c.esi;  // 001622AA mov ecx, esi
        CallAt(c, 0x0017BF40, 0x001622B1);  // 001622AC call 0x0017BF40
    }
    c.eax = R32(c.esi);  // 001622B1 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.edi * 1)));  // 001622B3 mov dl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001622B6 add eax, edi
    c.eax = R32(c.esp + 0x68u);  // 001622B8 mov eax, [esp+0x68]
    SetLow8(c.ebx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 001622BE setz bl
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 001622C3 mov byte ptr [esp+0x88], 0x1F
    if (ua != 0) {  // 001622CB jz 0x001622D6
        Push(c, c.eax);  // 001622CD push eax
        CallAt(c, 0x002F5E10, 0x001622D3);  // 001622CE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001622D3 add esp, 0x04
    }
    c.eax = 0u;  // 001622D6 xor eax, eax
    c.esi = 0u;  // 001622D8 xor esi, esi
    if ((c.ebx & 0xFF) == 0) goto loc_001624FB;  // 001622DC jz 0x001624FB
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 001622E4 setnle al
    if (c.eax == 0) goto loc_00162332;  // 001622E9 jz 0x00162332
    c.edi = R32(c.esp + 0x38u);  // 001622EB mov edi, [esp+0x38]
    c.ebx = 0x36B1A5u;  // 001622EF mov ebx, 0x36B1A5
loc_001622F4:
    if (c.esi >= c.ebp) {  // 001622F6 jb 0x00162311
        c.eax = c.esi + 0x1u;  // 001622F8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001622FB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001622FE push ecx
        Push(c, c.eax);  // 001622FF push eax
        c.ecx = c.esp + 0x40u;  // 00162300 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00162309);  // 00162304 call 0x00015A90
        c.edi = R32(c.esp + 0x38u);  // 00162309 mov edi, [esp+0x38]
        c.ebp = R32(c.esp + 0x40u);  // 0016230D mov ebp, [esp+0x40]
    }
    c.edx = R32(c.edi + c.esi * 4);  // 00162311 mov edx, [edi+esi*4]
    Push(c, c.ebx);  // 00162314 push ebx
    Push(c, c.ecx);  // 00162315 push ecx
    c.eax = c.esp;  // 00162316 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00162318 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0016231C mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00162323);  // 0016231E call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00162323 add esp, 0x08
    c.esi = c.esi + 1u;  // 00162326 inc esi
    c.eax = 0u;  // 00162327 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0016232B setl al
    if (c.eax != 0) goto loc_001622F4;  // 00162330 jnz 0x001622F4
loc_00162332:
    Push(c, 0x64u);  // 00162332 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0016233A);  // 00162334 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0016233A add esp, 0x04
    ua = c.eax; ub = 0x32u;
    c.ecx = c.esp + 0x18u;  // 00162340 lea ecx, [esp+0x18]
    if (int32_t(ua) > int32_t(ub)) {  // 00162344 jle 0x0016234D
        Push(c, 0x824B44u);  // 00162346 push 0x824B44
        goto loc_00162352;  // 0016234B jmp 0x00162352
    }
    Push(c, 0x8252F0u);  // 0016234D push 0x8252F0
loc_00162352:
    CallAt(c, 0x0011DD20, 0x00162357);  // 00162352 call 0x0011DD20
    Push(c, 0x824B4Cu);  // 00162357 push 0x824B4C
    c.ecx = c.esp + 0x2Cu;  // 0016235C lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x00162365);  // 00162360 call 0x0011EB50
    c.edi = c.eax;  // 00162365 mov edi, eax
    Push(c, 0x18u);  // 00162367 push 0x18
    W8(c.esp + 0x8Cu, uint8_t(0x2Eu));  // 00162369 mov byte ptr [esp+0x8C], 0x2E
    CallAt(c, R32(0x922928u), 0x00162377);  // 00162371 call [0x00922928]
    c.esi = c.eax;  // 00162377 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00162379 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 0016237C mov [esp+0x2C], esi
    if (c.esi != 0) {  // 00162382 jz 0x001623CD
        c.ebx = R32(c.esp + 0x90u);  // 00162384 mov ebx, [esp+0x90]
        c.eax = c.esp + 0x18u;  // 0016238B lea eax, [esp+0x18]
        W32(c.esi, 0x8244D0u);  // 0016238F mov dword ptr [esi], 0x8244D0
        W32(c.esi + 0x4u, 0x1441C0u);  // 00162395 mov dword ptr [esi+0x04], 0x1441C0
        Push(c, c.eax);  // 0016239C push eax
        c.ecx = c.esi + 0xCu;  // 0016239D lea ecx, [esi+0x0C]
        W8(c.esp + 0x8Cu, uint8_t(0x30u));  // 001623A0 mov byte ptr [esp+0x8C], 0x30
        W32(c.esi + 0x8u, c.ebx);  // 001623A8 mov [esi+0x08], ebx
        CallAt(c, 0x0011D5E0, 0x001623B0);  // 001623AB call 0x0011D5E0
        c.ecx = R32(c.esp + 0x94u);  // 001623B0 mov ecx, [esp+0x94]
        W32(c.esi + 0x10u, c.ecx);  // 001623B7 mov [esi+0x10], ecx
        Push(c, c.edi);  // 001623BA push edi
        c.ecx = c.esi + 0x14u;  // 001623BB lea ecx, [esi+0x14]
        W8(c.esp + 0x8Cu, uint8_t(0x31u));  // 001623BE mov byte ptr [esp+0x8C], 0x31
        CallAt(c, 0x0011D5E0, 0x001623CB);  // 001623C6 call 0x0011D5E0
        goto loc_001623D6;  // 001623CB jmp 0x001623D6
    }
    c.ebx = R32(c.esp + 0x90u);  // 001623CD mov ebx, [esp+0x90]
    c.esi = 0u;  // 001623D4 xor esi, esi
loc_001623D6:
    Push(c, 0x0u);  // 001623D6 push 0x00
    Push(c, c.esi);  // 001623D8 push esi
    Push(c, c.ebx);  // 001623D9 push ebx
    Push(c, 0x0u);  // 001623DA push 0x00
    Push(c, 0x0u);  // 001623DC push 0x00
    Push(c, 0x0u);  // 001623DE push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x2Eu));  // 001623E0 mov byte ptr [esp+0xA0], 0x2E
    CallAt(c, R32(0x92216Cu), 0x001623EE);  // 001623E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001623EE add esp, 0x18
    c.ecx = c.esp + 0x28u;  // 001623F1 lea ecx, [esp+0x28]
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 001623F5 mov byte ptr [esp+0x88], 0x1F
    CallAt(c, 0x0011D640, 0x00162402);  // 001623FD call 0x0011D640
    c.edx = R32(c.esp + 0x40u);  // 00162402 mov edx, [esp+0x40]
    c.eax = 0u;  // 00162406 xor eax, eax
    c.edi = 0u;  // 00162408 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 0016240C setnle al
    if (c.eax == 0) goto loc_001624B2;  // 00162411 jz 0x001624B2
loc_00162417:
    if (c.edi >= R32(c.esp + 0x40u)) {  // 0016241B jb 0x0016242E
        c.eax = c.edi + 0x1u;  // 0016241D lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00162420 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00162423 push ecx
        Push(c, c.eax);  // 00162424 push eax
        c.ecx = c.esp + 0x40u;  // 00162425 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0016242E);  // 00162429 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x38u);  // 0016242E mov edx, [esp+0x38]
    c.ebp = R32(c.edx + c.edi * 4);  // 00162432 mov ebp, [edx+edi*4]
    c.eax = c.edx + c.edi * 4;  // 00162435 lea eax, [edx+edi*4]
    Push(c, 0x18u);  // 00162438 push 0x18
    CallAt(c, R32(0x922928u), 0x00162440);  // 0016243A call [0x00922928]
    c.esi = c.eax;  // 00162440 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00162442 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 00162445 mov [esp+0x2C], esi
    if (c.esi != 0) {  // 0016244B jz 0x00162481
        c.eax = R32(c.esp + 0x94u);  // 0016244D mov eax, [esp+0x94]
        W32(c.esi, 0x7FFB0Cu);  // 00162454 mov dword ptr [esi], 0x7FFB0C
        W32(c.esi + 0x4u, 0x143CB0u);  // 0016245A mov dword ptr [esi+0x04], 0x143CB0
        c.ecx = c.esp + 0x18u;  // 00162461 lea ecx, [esp+0x18]
        W32(c.esi + 0x8u, c.ebp);  // 00162465 mov [esi+0x08], ebp
        Push(c, c.ecx);  // 00162468 push ecx
        W32(c.esi + 0xCu, c.ebx);  // 00162469 mov [esi+0x0C], ebx
        c.ecx = c.esi + 0x14u;  // 0016246C lea ecx, [esi+0x14]
        W8(c.esp + 0x8Cu, uint8_t(0x33u));  // 0016246F mov byte ptr [esp+0x8C], 0x33
        W32(c.esi + 0x10u, c.eax);  // 00162477 mov [esi+0x10], eax
        CallAt(c, 0x0011D5E0, 0x0016247F);  // 0016247A call 0x0011D5E0
        goto loc_00162483;  // 0016247F jmp 0x00162483
    }
    c.esi = 0u;  // 00162481 xor esi, esi
loc_00162483:
    Push(c, 0x0u);  // 00162483 push 0x00
    Push(c, c.esi);  // 00162485 push esi
    Push(c, c.ebp);  // 00162486 push ebp
    Push(c, 0x0u);  // 00162487 push 0x00
    Push(c, 0x0u);  // 00162489 push 0x00
    Push(c, 0x0u);  // 0016248B push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x1Fu));  // 0016248D mov byte ptr [esp+0xA0], 0x1F
    CallAt(c, R32(0x92216Cu), 0x0016249B);  // 00162495 call [0x0092216C]
    c.edx = R32(c.esp + 0x58u);  // 0016249B mov edx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 0016249F add esp, 0x18
    c.edi = c.edi + 1u;  // 001624A2 inc edi
    c.eax = 0u;  // 001624A3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 001624A7 setl al
    if (c.eax != 0) goto loc_00162417;  // 001624AC jnz 0x00162417
loc_001624B2:
    Push(c, 0x824A44u);  // 001624B2 push 0x824A44
    c.ecx = c.esp + 0x24u;  // 001624B7 lea ecx, [esp+0x24]
    CallAt(c, 0x0011DD20, 0x001624C0);  // 001624BB call 0x0011DD20
    c.edx = R32(c.esp + 0x94u);  // 001624C0 mov edx, [esp+0x94]
    Push(c, c.edx);  // 001624C7 push edx
    c.ecx = c.esp + 0x24u;  // 001624C8 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EC30, 0x001624D1);  // 001624CC call 0x0011EC30
    c.eax = R32(0x922EE0u);  // 001624D1 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 001624D8 jz 0x001624DF
        c.esi = c.eax + 0x4u;  // 001624DA lea esi, [eax+0x04]
        goto loc_001624E1;  // 001624DD jmp 0x001624E1
    }
    c.esi = 0u;  // 001624DF xor esi, esi
loc_001624E1:
    c.eax = c.esp + 0x20u;  // 001624E1 lea eax, [esp+0x20]
    Push(c, c.eax);  // 001624E5 push eax
    c.ecx = c.esp + 0x34u;  // 001624E6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001624EA push ecx
    CallAt(c, 0x0011D8B0, 0x001624F0);  // 001624EB call 0x0011D8B0
    c.edx = R32(c.eax);  // 001624F0 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 001624F2 add esp, 0x08
    Push(c, c.edx);  // 001624F5 push edx
    goto loc_00162898;  // 001624F6 jmp 0x00162898
loc_001624FB:
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 001624FD setnle al
    if (c.eax == 0) goto loc_00162544;  // 00162502 jz 0x00162544
    c.ebx = R32(c.esp + 0x38u);  // 00162504 mov ebx, [esp+0x38]
    f_16250A = c.esi < c.ebp;  // 00162508 cmp esi, ebp (the flags 0016250A uses)
loc_0016250A:
    if (!(f_16250A)) {  // 0016250A jb 0x00162525
        c.eax = c.esi + 0x1u;  // 0016250C lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 0016250F lea edx, [eax+0x03]
        Push(c, c.edx);  // 00162512 push edx
        Push(c, c.eax);  // 00162513 push eax
        c.ecx = c.esp + 0x40u;  // 00162514 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x0016251D);  // 00162518 call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 0016251D mov ebx, [esp+0x38]
        c.ebp = R32(c.esp + 0x40u);  // 00162521 mov ebp, [esp+0x40]
    }
    c.eax = 0x7151174u;  // 00162525 mov eax, 0x7151174
    Push(c, c.eax);  // 0016252A push eax
    Push(c, c.ecx);  // 0016252B push ecx
    c.ecx = R32(c.ebx + c.esi * 4);  // 0016252C mov ecx, [ebx+esi*4]
    c.eax = c.esp;  // 0016252F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00162531 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 00162535 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x0016253C);  // 00162537 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 0016253C add esp, 0x08
    c.esi = c.esi + 1u;  // 0016253F inc esi
    f_16250A = c.esi < c.ebp;  // 00162540 cmp esi, ebp (the flags 0016250A uses)
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_0016250A;  // 00162542 jl 0x0016250A
loc_00162544:
    Push(c, 0x3F800000u);  // 00162544 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0016254E);  // 00162549 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016254E add esp, 0x04
    goto loc_00161E50;  // 00162551 jmp 0x00161E50
loc_00162556:
    c.edx = R32(0x922EE0u);  // 00162556 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x4u);  // 0016255C mov eax, [edx+0x04]
    Push(c, c.eax);  // 0016255F push eax
    CallAt(c, 0x0011DB20, 0x00162565);  // 00162560 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00162565 add esp, 0x04
    if (c.eax == 0) {  // 0016256A jnz 0x00162571
        c.eax = 0x922E94u;  // 0016256C mov eax, 0x922E94
    }
    c.ecx = c.esp + 0x74u;  // 00162571 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 00162575 push ecx
    c.ecx = c.eax + 0x10u;  // 00162576 lea ecx, [eax+0x10]
    CallAt(c, 0x0017CA10, 0x0016257E);  // 00162579 call 0x0017CA10
    c.esi = c.eax;  // 0016257E mov esi, eax
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W8(c.esp + 0x88u, uint8_t(0x20u));  // 00162583 mov byte ptr [esp+0x88], 0x20
    if (ua >= ub) {  // 0016258B jb 0x0016259C
        c.edx = c.edi + 0x4u;  // 0016258D lea edx, [edi+0x04]
        Push(c, c.edx);  // 00162590 push edx
        c.eax = c.edi + 0x1u;  // 00162591 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00162594 push eax
        c.ecx = c.esi;  // 00162595 mov ecx, esi
        CallAt(c, 0x0017BF40, 0x0016259C);  // 00162597 call 0x0017BF40
    }
    c.eax = R32(c.esi);  // 0016259C mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.edi * 1)));  // 0016259E mov dl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 001625A1 add eax, edi
    c.eax = R32(c.esp + 0x74u);  // 001625A3 mov eax, [esp+0x74]
    SetLow8(c.ebx, ((c.edx & 0xFF) == 0) ? 1u : 0u);  // 001625A9 setz bl
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x1Fu));  // 001625AE mov byte ptr [esp+0x88], 0x1F
    if (ua != 0) {  // 001625B6 jz 0x001625C1
        Push(c, c.eax);  // 001625B8 push eax
        CallAt(c, 0x002F5E10, 0x001625BE);  // 001625B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001625BE add esp, 0x04
    }
    c.eax = 0u;  // 001625C1 xor eax, eax
    c.esi = 0u;  // 001625C3 xor esi, esi
    if ((c.ebx & 0xFF) == 0) goto loc_001628BB;  // 001625C7 jz 0x001628BB
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 001625CF setnle al
    if (c.eax == 0) goto loc_00162623;  // 001625D4 jz 0x00162623
    c.ebx = R32(c.esp + 0x38u);  // 001625D6 mov ebx, [esp+0x38]
    // 001625DA lea ebx, [ebx] (filler)
loc_001625E0:
    if (c.esi >= c.ebp) {  // 001625E2 jb 0x001625FD
        c.eax = c.esi + 0x1u;  // 001625E4 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001625E7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001625EA push ecx
        Push(c, c.eax);  // 001625EB push eax
        c.ecx = c.esp + 0x40u;  // 001625EC lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001625F5);  // 001625F0 call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 001625F5 mov ebx, [esp+0x38]
        c.ebp = R32(c.esp + 0x40u);  // 001625F9 mov ebp, [esp+0x40]
    }
    c.edx = R32(c.ebx + c.esi * 4);  // 001625FD mov edx, [ebx+esi*4]
    c.eax = 0x36B1A5u;  // 00162600 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00162605 push eax
    Push(c, c.ecx);  // 00162606 push ecx
    c.eax = c.esp;  // 00162607 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00162609 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0016260D mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00162614);  // 0016260F call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00162614 add esp, 0x08
    c.esi = c.esi + 1u;  // 00162617 inc esi
    c.eax = 0u;  // 00162618 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0016261C setl al
    if (c.eax != 0) goto loc_001625E0;  // 00162621 jnz 0x001625E0
loc_00162623:
    c.esi = R32(0x922EE0u);  // 00162623 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x550u);  // 00162629 mov eax, [esi+0x550]
    c.esi = c.esi + 0x548u;  // 0016262F add esi, 0x548
    if (c.edi >= c.eax) {  // 00162637 jb 0x00162648
        c.eax = c.edi + 0x4u;  // 00162639 lea eax, [edi+0x04]
        Push(c, c.eax);  // 0016263C push eax
        c.ecx = c.edi + 0x1u;  // 0016263D lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00162640 push ecx
        c.ecx = c.esi;  // 00162641 mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00162648);  // 00162643 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00162648 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 0016264A mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0016264D add eax, edi
    if ((c.ecx & 0xFF) != 0) {  // 00162651 jz 0x0016265D
        Push(c, 0x8252E8u);  // 00162653 push 0x8252E8
        goto loc_001626FA;  // 00162658 jmp 0x001626FA
    }
    c.esi = R32(0x922EE0u);  // 0016265D mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x2DCu);  // 00162663 mov eax, [esi+0x2DC]
    c.esi = c.esi + 0x2D4u;  // 00162669 add esi, 0x2D4
    if (c.edi >= c.eax) {  // 00162671 jb 0x00162682
        c.edx = c.edi + 0x4u;  // 00162673 lea edx, [edi+0x04]
        Push(c, c.edx);  // 00162676 push edx
        c.eax = c.edi + 0x1u;  // 00162677 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0016267A push eax
        c.ecx = c.esi;  // 0016267B mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x00162682);  // 0016267D call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 00162682 mov eax, [esi]
    c.ebx = R32(c.esp + 0x1Cu);  // 00162684 mov ebx, [esp+0x1C]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00162688 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0016268B add eax, ebx
    if (c.ecx == 0) {  // 0016268F jnz 0x001626C7
        c.esi = R32(0x922EE0u);  // 00162691 mov esi, [0x00922EE0]
        c.eax = R32(c.esi + 0x2DCu);  // 00162697 mov eax, [esi+0x2DC]
        c.esi = c.esi + 0x2D4u;  // 0016269D add esi, 0x2D4
        if (c.edi >= c.eax) {  // 001626A5 jb 0x001626B6
            c.ecx = c.edi + 0x4u;  // 001626A7 lea ecx, [edi+0x04]
            Push(c, c.ecx);  // 001626AA push ecx
            c.edx = c.edi + 0x1u;  // 001626AB lea edx, [edi+0x01]
            Push(c, c.edx);  // 001626AE push edx
            c.ecx = c.esi;  // 001626AF mov ecx, esi
            CallAt(c, 0x0017B9A0, 0x001626B6);  // 001626B1 call 0x0017B9A0
        }
        c.eax = R32(c.esi);  // 001626B6 mov eax, [esi]
        c.eax = c.eax + c.ebx;  // 001626B8 add eax, ebx
        W32(c.eax, 0x1u);  // 001626BA mov dword ptr [eax], 0x01
        Push(c, 0x8252E0u);  // 001626C0 push 0x8252E0
        goto loc_001626FA;  // 001626C5 jmp 0x001626FA
    }
    Push(c, 0x64u);  // 001626C7 push 0x64
    CallAt(c, R32(0x92222Cu), 0x001626CF);  // 001626C9 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001626CF add esp, 0x04
    if (int32_t(c.eax) > int32_t(0x5Fu)) {  // 001626D5 jle 0x001626DE
        Push(c, 0x824C88u);  // 001626D7 push 0x824C88
        goto loc_001626FA;  // 001626DC jmp 0x001626FA
    }
    Push(c, 0x64u);  // 001626DE push 0x64
    CallAt(c, R32(0x92222Cu), 0x001626E6);  // 001626E0 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001626E6 add esp, 0x04
    if (int32_t(c.eax) > int32_t(0x3Cu)) {  // 001626EC jle 0x001626F5
        Push(c, 0x82C09Cu);  // 001626EE push 0x82C09C
        goto loc_001626FA;  // 001626F3 jmp 0x001626FA
    }
    Push(c, 0x804310u);  // 001626F5 push 0x804310
loc_001626FA:
    c.ecx = c.esp + 0x1Cu;  // 001626FA lea ecx, [esp+0x1C]
    CallAt(c, 0x0011DD20, 0x00162703);  // 001626FE call 0x0011DD20
    Push(c, 0x18u);  // 00162703 push 0x18
    CallAt(c, R32(0x922928u), 0x0016270B);  // 00162705 call [0x00922928]
    c.esi = c.eax;  // 0016270B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016270D add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 00162710 mov [esp+0x2C], esi
    if (c.esi != 0) {  // 00162716 jz 0x0016275E
        c.ebx = R32(c.esp + 0x90u);  // 00162718 mov ebx, [esp+0x90]
        c.eax = c.esp + 0x18u;  // 0016271F lea eax, [esp+0x18]
        W32(c.esi, 0x8244D0u);  // 00162723 mov dword ptr [esi], 0x8244D0
        W32(c.esi + 0x4u, 0x1441C0u);  // 00162729 mov dword ptr [esi+0x04], 0x1441C0
        Push(c, c.eax);  // 00162730 push eax
        c.ecx = c.esi + 0xCu;  // 00162731 lea ecx, [esi+0x0C]
        W8(c.esp + 0x8Cu, uint8_t(0x22u));  // 00162734 mov byte ptr [esp+0x8C], 0x22
        W32(c.esi + 0x8u, c.ebx);  // 0016273C mov [esi+0x08], ebx
        CallAt(c, 0x0011D5E0, 0x00162744);  // 0016273F call 0x0011D5E0
        Push(c, 0x922E90u);  // 00162744 push 0x922E90
        c.ecx = c.esi + 0x14u;  // 00162749 lea ecx, [esi+0x14]
        W8(c.esp + 0x8Cu, uint8_t(0x23u));  // 0016274C mov byte ptr [esp+0x8C], 0x23
        W32(c.esi + 0x10u, c.edi);  // 00162754 mov [esi+0x10], edi
        CallAt(c, 0x0011D5E0, 0x0016275C);  // 00162757 call 0x0011D5E0
        goto loc_00162767;  // 0016275C jmp 0x00162767
    }
    c.ebx = R32(c.esp + 0x90u);  // 0016275E mov ebx, [esp+0x90]
    c.esi = 0u;  // 00162765 xor esi, esi
loc_00162767:
    Push(c, 0x0u);  // 00162767 push 0x00
    Push(c, c.esi);  // 00162769 push esi
    Push(c, c.ebx);  // 0016276A push ebx
    Push(c, 0x0u);  // 0016276B push 0x00
    Push(c, 0x0u);  // 0016276D push 0x00
    Push(c, 0x0u);  // 0016276F push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x1Fu));  // 00162771 mov byte ptr [esp+0xA0], 0x1F
    CallAt(c, R32(0x92216Cu), 0x0016277F);  // 00162779 call [0x0092216C]
    c.ecx = c.esp + 0x30u;  // 0016277F lea ecx, [esp+0x30]
    Push(c, 0x82C09Cu);  // 00162783 push 0x82C09C
    Push(c, c.ecx);  // 00162788 push ecx
    CallAt(c, 0x0011D7C0, 0x0016278E);  // 00162789 call 0x0011D7C0
    c.esp = c.esp + 0x20u;  // 0016278E add esp, 0x20
    if ((c.eax & 0xFF) != 0) {  // 00162793 jz 0x0016279F
        Push(c, c.ebx);  // 00162795 push ebx
        CallAt(c, R32(0x9228D4u), 0x0016279C);  // 00162796 call [0x009228D4]
        c.esp = c.esp + 0x4u;  // 0016279C add esp, 0x04
    }
    c.ebx = R32(c.esp + 0x40u);  // 0016279F mov ebx, [esp+0x40]
    c.eax = 0u;  // 001627A3 xor eax, eax
    c.edi = 0u;  // 001627A5 xor edi, edi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 001627A9 setnle al
    if (c.eax == 0) goto loc_00162854;  // 001627AE jz 0x00162854
loc_001627B4:
    if (c.edi >= c.ebx) {  // 001627B6 jb 0x001627CD
        c.eax = c.edi + 0x1u;  // 001627B8 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 001627BB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001627BE push ecx
        Push(c, c.eax);  // 001627BF push eax
        c.ecx = c.esp + 0x40u;  // 001627C0 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001627C9);  // 001627C4 call 0x00015A90
        c.ebx = R32(c.esp + 0x40u);  // 001627C9 mov ebx, [esp+0x40]
    }
    c.edx = R32(c.esp + 0x38u);  // 001627CD mov edx, [esp+0x38]
    c.ebp = R32(c.edx + c.edi * 4);  // 001627D1 mov ebp, [edx+edi*4]
    c.eax = c.edx + c.edi * 4;  // 001627D4 lea eax, [edx+edi*4]
    Push(c, 0x18u);  // 001627D7 push 0x18
    CallAt(c, R32(0x922928u), 0x001627DF);  // 001627D9 call [0x00922928]
    c.esi = c.eax;  // 001627DF mov esi, eax
    c.esp = c.esp + 0x4u;  // 001627E1 add esp, 0x04
    W32(c.esp + 0x2Cu, c.esi);  // 001627E4 mov [esp+0x2C], esi
    if (c.esi != 0) {  // 001627EA jz 0x00162827
        c.eax = R32(c.esp + 0x90u);  // 001627EC mov eax, [esp+0x90]
        c.ecx = R32(c.esp + 0x94u);  // 001627F3 mov ecx, [esp+0x94]
        W32(c.esi, 0x7FFB0Cu);  // 001627FA mov dword ptr [esi], 0x7FFB0C
        W32(c.esi + 0x4u, 0x143CB0u);  // 00162800 mov dword ptr [esi+0x04], 0x143CB0
        W32(c.esi + 0x8u, c.ebp);  // 00162807 mov [esi+0x08], ebp
        W32(c.esi + 0xCu, c.eax);  // 0016280A mov [esi+0x0C], eax
        c.edx = c.esp + 0x18u;  // 0016280D lea edx, [esp+0x18]
        W32(c.esi + 0x10u, c.ecx);  // 00162811 mov [esi+0x10], ecx
        Push(c, c.edx);  // 00162814 push edx
        c.ecx = c.esi + 0x14u;  // 00162815 lea ecx, [esi+0x14]
        W8(c.esp + 0x8Cu, uint8_t(0x25u));  // 00162818 mov byte ptr [esp+0x8C], 0x25
        CallAt(c, 0x0011D5E0, 0x00162825);  // 00162820 call 0x0011D5E0
        goto loc_00162829;  // 00162825 jmp 0x00162829
    }
    c.esi = 0u;  // 00162827 xor esi, esi
loc_00162829:
    Push(c, 0x0u);  // 00162829 push 0x00
    Push(c, c.esi);  // 0016282B push esi
    Push(c, c.ebp);  // 0016282C push ebp
    Push(c, 0x0u);  // 0016282D push 0x00
    Push(c, 0x0u);  // 0016282F push 0x00
    Push(c, 0x0u);  // 00162831 push 0x00
    W8(c.esp + 0xA0u, uint8_t(0x1Fu));  // 00162833 mov byte ptr [esp+0xA0], 0x1F
    CallAt(c, R32(0x92216Cu), 0x00162841);  // 0016283B call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00162841 add esp, 0x18
    c.edi = c.edi + 1u;  // 00162844 inc edi
    c.eax = 0u;  // 00162845 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.ebx)) ? 1u : 0u);  // 00162849 setl al
    if (c.eax != 0) goto loc_001627B4;  // 0016284E jnz 0x001627B4
loc_00162854:
    Push(c, 0x824A44u);  // 00162854 push 0x824A44
    c.ecx = c.esp + 0x24u;  // 00162859 lea ecx, [esp+0x24]
    CallAt(c, 0x0011DD20, 0x00162862);  // 0016285D call 0x0011DD20
    c.eax = R32(c.esp + 0x94u);  // 00162862 mov eax, [esp+0x94]
    Push(c, c.eax);  // 00162869 push eax
    c.ecx = c.esp + 0x24u;  // 0016286A lea ecx, [esp+0x24]
    CallAt(c, 0x0011EC30, 0x00162873);  // 0016286E call 0x0011EC30
    c.eax = R32(0x922EE0u);  // 00162873 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0016287A jz 0x00162881
        c.esi = c.eax + 0x4u;  // 0016287C lea esi, [eax+0x04]
        goto loc_00162883;  // 0016287F jmp 0x00162883
    }
    c.esi = 0u;  // 00162881 xor esi, esi
loc_00162883:
    c.ecx = c.esp + 0x20u;  // 00162883 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00162887 push ecx
    c.edx = c.esp + 0x38u;  // 00162888 lea edx, [esp+0x38]
    Push(c, c.edx);  // 0016288C push edx
    CallAt(c, 0x0011D8B0, 0x00162892);  // 0016288D call 0x0011D8B0
    c.eax = R32(c.eax);  // 00162892 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 00162894 add esp, 0x08
    Push(c, c.eax);  // 00162897 push eax
loc_00162898:
    Push(c, c.ecx);  // 00162898 push ecx
    c.ecx = R32(c.esi);  // 00162899 mov ecx, [esi]
    c.eax = c.esp;  // 0016289B mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0016289D mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 001628A1 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001628A8);  // 001628A3 call 0x0011E570
    c.ebp = R32(c.esp + 0x48u);  // 001628A8 mov ebp, [esp+0x48]
    c.edi = R32(c.esp + 0x9Cu);  // 001628AC mov edi, [esp+0x9C]
    c.esp = c.esp + 0x8u;  // 001628B3 add esp, 0x08
    goto loc_00161E50;  // 001628B6 jmp 0x00161E50
loc_001628BB:
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 001628BD setnle al
    if (c.eax == 0) goto loc_00162904;  // 001628C2 jz 0x00162904
    c.ebx = R32(c.esp + 0x38u);  // 001628C4 mov ebx, [esp+0x38]
    f_1628CA = c.esi < c.ebp;  // 001628C8 cmp esi, ebp (the flags 001628CA uses)
loc_001628CA:
    if (!(f_1628CA)) {  // 001628CA jb 0x001628E5
        c.eax = c.esi + 0x1u;  // 001628CC lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 001628CF lea edx, [eax+0x03]
        Push(c, c.edx);  // 001628D2 push edx
        Push(c, c.eax);  // 001628D3 push eax
        c.ecx = c.esp + 0x40u;  // 001628D4 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001628DD);  // 001628D8 call 0x00015A90
        c.ebx = R32(c.esp + 0x38u);  // 001628DD mov ebx, [esp+0x38]
        c.ebp = R32(c.esp + 0x40u);  // 001628E1 mov ebp, [esp+0x40]
    }
    c.eax = 0x7151174u;  // 001628E5 mov eax, 0x7151174
    Push(c, c.eax);  // 001628EA push eax
    Push(c, c.ecx);  // 001628EB push ecx
    c.ecx = R32(c.ebx + c.esi * 4);  // 001628EC mov ecx, [ebx+esi*4]
    c.eax = c.esp;  // 001628EF mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001628F1 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 001628F5 mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x001628FC);  // 001628F7 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 001628FC add esp, 0x08
    c.esi = c.esi + 1u;  // 001628FF inc esi
    f_1628CA = c.esi < c.ebp;  // 00162900 cmp esi, ebp (the flags 001628CA uses)
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_001628CA;  // 00162902 jl 0x001628CA
loc_00162904:
    Push(c, 0x3F800000u);  // 00162904 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0016290E);  // 00162909 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016290E add esp, 0x04
    goto loc_00161E50;  // 00162911 jmp 0x00161E50
loc_00162916:
    c.ecx = c.esp + 0x20u;  // 00162916 lea ecx, [esp+0x20]
    W8(c.esp + 0x88u, uint8_t(0x1Eu));  // 0016291A mov byte ptr [esp+0x88], 0x1E
    CallAt(c, 0x0011D640, 0x00162927);  // 00162922 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00162927 lea ecx, [esp+0x18]
    W8(c.esp + 0x88u, uint8_t(0x7u));  // 0016292B mov byte ptr [esp+0x88], 0x07
    CallAt(c, 0x0011D640, 0x00162938);  // 00162933 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 00162938 mov eax, [esp+0x38]
    ua = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 0016293E mov byte ptr [esp+0x88], 0x04
    if (ua == 0) goto loc_001615BD;  // 00162946 jz 0x001615BD
    Push(c, c.eax);  // 0016294C push eax
    goto loc_001615B5;  // 0016294D jmp 0x001615B5
}

// BroScr_Flak88Think (00162960): (a Flak 88) a Flak 88's thread: its trigger and models found by its target (trigger_multiple, script_model), the crew spawned at start_turret, an error text when it has no aim function, then its loop: the aim function run, the crew's and the gun's animations preidle, turn and fire in step (BroScr_FlakCrewAnim, flak_anim_done), the shot (fire_turret, flak88_fire) unless it is a fake one, and other ways when the player controls it
void BroScr_Flak88Think(X86Context& c) {
    bool f_1638A6 = false;
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00162960 push 0xFFFFFFFF
    Push(c, 0x36E1D8u);  // 00162962 push 0x36E1D8
    c.eax = R32(c.fs_base);  // 00162967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016296D push eax
    W32(c.fs_base, c.esp);  // 0016296E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 00162975 sub esp, 0x64
    Push(c, c.ebx);  // 00162978 push ebx
    Push(c, c.ebp);  // 00162979 push ebp
    Push(c, c.esi);  // 0016297A push esi
    Push(c, c.edi);  // 0016297B push edi
    c.edi = 0u;  // 0016297C xor edi, edi
    Push(c, c.edi);  // 0016297E push edi
    c.ecx = c.esp + 0x20u;  // 0016297F lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.edi);  // 00162983 mov [esp+0x24], edi
    CallAt(c, 0x0011D5D0, 0x0016298C);  // 00162987 call 0x0011D5D0
    c.esi = R32(c.esp + 0x84u);  // 0016298C mov esi, [esp+0x84]
    Push(c, c.ecx);  // 00162993 push ecx
    c.eax = c.esp;  // 00162994 mov eax, esp
    W32(c.eax, c.esi);  // 00162996 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 00162998 lea eax, [esp+0x17]
    W32(c.esp + 0x30u, c.esp);  // 0016299C mov [esp+0x30], esp
    Push(c, c.eax);  // 001629A0 push eax
    W32(c.esp + 0x84u, c.edi);  // 001629A1 mov [esp+0x84], edi
    CallAt(c, 0x001936B0, 0x001629AD);  // 001629A8 call 0x001936B0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001629AD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001629AF add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 001629B4 jz 0x001629D1
        Push(c, c.ecx);  // 001629B6 push ecx
        c.eax = c.esp;  // 001629B7 mov eax, esp
        W32(c.esp + 0x30u, c.esp);  // 001629B9 mov [esp+0x30], esp
        W32(c.eax, c.esi);  // 001629BD mov [eax], esi
        CallAt(c, 0x00193680, 0x001629C4);  // 001629BF call 0x00193680
        c.esp = c.esp + 0x4u;  // 001629C4 add esp, 0x04
        Push(c, c.eax);  // 001629C7 push eax
        c.ecx = c.esp + 0x20u;  // 001629C8 lea ecx, [esp+0x20]
        CallAt(c, 0x0011D600, 0x001629D1);  // 001629CC call 0x0011D600
    }
    Push(c, 0x14u);  // 001629D1 push 0x14
    CallAt(c, R32(0x922928u), 0x001629D9);  // 001629D3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001629D9 add esp, 0x04
    if (c.eax != c.edi) {  // 001629DE jz 0x00162A00
        c.ecx = R32(c.esp + 0x88u);  // 001629E0 mov ecx, [esp+0x88]
        W32(c.eax, 0x8023C8u);  // 001629E7 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x13CC90u);  // 001629ED mov dword ptr [eax+0x04], 0x13CC90
        W32(c.eax + 0x8u, c.esi);  // 001629F4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 001629F7 mov [eax+0x0C], ecx
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 001629FA mov byte ptr [eax+0x10], 0x01
        goto loc_00162A02;  // 001629FE jmp 0x00162A02
    }
    c.eax = 0u;  // 00162A00 xor eax, eax
loc_00162A02:
    Push(c, c.edi);  // 00162A02 push edi
    Push(c, c.eax);  // 00162A03 push eax
    Push(c, c.esi);  // 00162A04 push esi
    Push(c, c.edi);  // 00162A05 push edi
    Push(c, c.edi);  // 00162A06 push edi
    Push(c, c.edi);  // 00162A07 push edi
    CallAt(c, R32(0x92216Cu), 0x00162A0E);  // 00162A08 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00162A0E add esp, 0x18
    W32(c.esp + 0x44u, c.edi);  // 00162A11 mov [esp+0x44], edi
    W32(c.esp + 0x48u, c.edi);  // 00162A15 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 00162A19 mov [esp+0x4C], edi
    c.edx = c.esp + 0x14u;  // 00162A1D lea edx, [esp+0x14]
    Push(c, c.edx);  // 00162A21 push edx
    c.ecx = c.esp + 0x88u;  // 00162A22 lea ecx, [esp+0x88]
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 00162A29 mov byte ptr [esp+0x80], 0x01
    CallAt(c, 0x00119E50, 0x00162A36);  // 00162A31 call 0x00119E50
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x14u;  // 00162A38 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00162A3C setnz bl
    CallAt(c, 0x0011D640, 0x00162A44);  // 00162A3F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00162A46 jz 0x00162A84
        c.eax = c.esp + 0x14u;  // 00162A48 lea eax, [esp+0x14]
        Push(c, c.eax);  // 00162A4C push eax
        c.ecx = c.esp + 0x88u;  // 00162A4D lea ecx, [esp+0x88]
        CallAt(c, 0x00119E50, 0x00162A59);  // 00162A54 call 0x00119E50
        Push(c, c.edi);  // 00162A59 push edi
        c.edx = c.esp + 0x48u;  // 00162A5A lea edx, [esp+0x48]
        Push(c, c.edx);  // 00162A5E push edx
        c.ecx = 0xD786B4Cu;  // 00162A5F mov ecx, 0xD786B4C
        Push(c, c.ecx);  // 00162A64 push ecx
        Push(c, c.eax);  // 00162A65 push eax
        W8(c.esp + 0x8Cu, uint8_t(0x2u));  // 00162A66 mov byte ptr [esp+0x8C], 0x02
        CallAt(c, 0x0011F5D0, 0x00162A73);  // 00162A6E call 0x0011F5D0
        c.esp = c.esp + 0x10u;  // 00162A73 add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 00162A76 lea ecx, [esp+0x14]
        W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00162A7A mov byte ptr [esp+0x7C], 0x01
        CallAt(c, 0x0011D640, 0x00162A84);  // 00162A7F call 0x0011D640
    }
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 00162A84 mov byte ptr [esp+0x14], 0x00
    W32(c.esp + 0x50u, c.edi);  // 00162A89 mov [esp+0x50], edi
    W32(c.esp + 0x54u, c.edi);  // 00162A8D mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.edi);  // 00162A91 mov [esp+0x58], edi
    ua = R32(c.esp + 0x48u); ub = c.edi;
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00162A99 mov byte ptr [esp+0x7C], 0x03
    if (ua == ub) goto loc_00162CB3;  // 00162A9E jz 0x00162CB3
    c.ecx = R32(c.esp + 0x4Cu);  // 00162AA4 mov ecx, [esp+0x4C]
    c.eax = 0u;  // 00162AA8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 00162AAC setnle al
    if (c.eax == 0) goto loc_00162CB3;  // 00162AB1 jz 0x00162CB3
    c.edi = 0u;  // 00162AB7 xor edi, edi
    c.esi = 0x1u;  // 00162AB9 mov esi, 0x01
    // 00162ABE mov edi, edi (filler)
loc_00162AC0:
    c.ebp = c.esi - 0x1u;  // 00162AC0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 00162AC5 jnb 0x00162AD0
        c.eax = R32(c.esp + 0x44u);  // 00162AC7 mov eax, [esp+0x44]
        c.ecx = c.edi + c.eax * 1;  // 00162ACB lea ecx, [edi+eax*1]
        goto loc_00162AE5;  // 00162ACE jmp 0x00162AE5
    }
    c.ecx = c.esi + 0x3u;  // 00162AD0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00162AD3 push ecx
    Push(c, c.esi);  // 00162AD4 push esi
    c.ecx = c.esp + 0x4Cu;  // 00162AD5 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00162ADE);  // 00162AD9 call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 00162ADE mov edx, [esp+0x44]
    c.ecx = c.edi + c.edx * 1;  // 00162AE2 lea ecx, [edi+edx*1]
loc_00162AE5:
    c.eax = c.esp + 0x28u;  // 00162AE5 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00162AE9 push eax
    CallAt(c, 0x00119D00, 0x00162AEF);  // 00162AEA call 0x00119D00
    Push(c, 0x832270u);  // 00162AEF push 0x832270
    Push(c, c.eax);  // 00162AF4 push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 00162AF5 mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x0011D7C0, 0x00162B02);  // 00162AFD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00162B02 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00162B05 lea ecx, [esp+0x28]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00162B09 mov bl, al
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00162B0B mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D640, 0x00162B15);  // 00162B10 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x4Cu);  // 00162B17 mov eax, [esp+0x4C]
    if (ua == 0) goto loc_00162B9C;  // 00162B1B jz 0x00162B9C
    if (c.ebp < c.eax) {  // 00162B1F jnb 0x00162B2A
        c.ecx = R32(c.esp + 0x44u);  // 00162B21 mov ecx, [esp+0x44]
        c.ebx = c.edi + c.ecx * 1;  // 00162B25 lea ebx, [edi+ecx*1]
        goto loc_00162B3F;  // 00162B28 jmp 0x00162B3F
    }
    c.edx = c.esi + 0x3u;  // 00162B2A lea edx, [esi+0x03]
    Push(c, c.edx);  // 00162B2D push edx
    Push(c, c.esi);  // 00162B2E push esi
    c.ecx = c.esp + 0x4Cu;  // 00162B2F lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00162B38);  // 00162B33 call 0x00015A90
    c.eax = R32(c.esp + 0x44u);  // 00162B38 mov eax, [esp+0x44]
    c.ebx = c.edi + c.eax * 1;  // 00162B3C lea ebx, [edi+eax*1]
loc_00162B3F:
    Push(c, 0x14u);  // 00162B3F push 0x14
    CallAt(c, R32(0x922928u), 0x00162B47);  // 00162B41 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00162B47 add esp, 0x04
    if (c.eax != 0) {  // 00162B4C jz 0x00162B76
        c.ecx = R32(c.esp + 0x84u);  // 00162B4E mov ecx, [esp+0x84]
        W32(c.eax, 0x7F4AF4u);  // 00162B55 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x143B40u);  // 00162B5B mov dword ptr [eax+0x04], 0x143B40
        W32(c.eax + 0x8u, c.ecx);  // 00162B62 mov [eax+0x08], ecx
        c.edx = R32(c.ebx);  // 00162B65 mov edx, [ebx]
        c.ecx = R32(c.esp + 0x88u);  // 00162B67 mov ecx, [esp+0x88]
        W32(c.eax + 0xCu, c.edx);  // 00162B6E mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ecx);  // 00162B71 mov [eax+0x10], ecx
        goto loc_00162B78;  // 00162B74 jmp 0x00162B78
    }
    c.eax = 0u;  // 00162B76 xor eax, eax
loc_00162B78:
    c.edx = R32(c.esp + 0x84u);  // 00162B78 mov edx, [esp+0x84]
    Push(c, 0x0u);  // 00162B7F push 0x00
    Push(c, c.eax);  // 00162B81 push eax
    Push(c, c.edx);  // 00162B82 push edx
    Push(c, 0x0u);  // 00162B83 push 0x00
    Push(c, 0x0u);  // 00162B85 push 0x00
    Push(c, 0x0u);  // 00162B87 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00162B8F);  // 00162B89 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00162B8F add esp, 0x18
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 00162B92 mov byte ptr [esp+0x14], 0x01
    goto loc_00162C72;  // 00162B97 jmp 0x00162C72
loc_00162B9C:
    if (c.ebp < c.eax) {  // 00162B9E jnb 0x00162BA9
        c.eax = R32(c.esp + 0x44u);  // 00162BA0 mov eax, [esp+0x44]
        c.ecx = c.edi + c.eax * 1;  // 00162BA4 lea ecx, [edi+eax*1]
        goto loc_00162BBE;  // 00162BA7 jmp 0x00162BBE
    }
    c.ecx = c.esi + 0x3u;  // 00162BA9 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00162BAC push ecx
    Push(c, c.esi);  // 00162BAD push esi
    c.ecx = c.esp + 0x4Cu;  // 00162BAE lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00162BB7);  // 00162BB2 call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 00162BB7 mov edx, [esp+0x44]
    c.ecx = c.edi + c.edx * 1;  // 00162BBB lea ecx, [edi+edx*1]
loc_00162BBE:
    c.eax = c.esp + 0x2Cu;  // 00162BBE lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00162BC2 push eax
    CallAt(c, 0x00119D00, 0x00162BC8);  // 00162BC3 call 0x00119D00
    Push(c, 0x83AB98u);  // 00162BC8 push 0x83AB98
    Push(c, c.eax);  // 00162BCD push eax
    W8(c.esp + 0x84u, uint8_t(0x5u));  // 00162BCE mov byte ptr [esp+0x84], 0x05
    CallAt(c, 0x0011D7C0, 0x00162BDB);  // 00162BD6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00162BDB add esp, 0x08
    c.ecx = c.esp + 0x2Cu;  // 00162BDE lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00162BE2 mov bl, al
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00162BE4 mov byte ptr [esp+0x7C], 0x03
    CallAt(c, 0x0011D640, 0x00162BEE);  // 00162BE9 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x4Cu);  // 00162BF0 mov eax, [esp+0x4C]
    if (ua == 0) goto loc_00162C47;  // 00162BF4 jz 0x00162C47
    if (c.ebp < c.eax) {  // 00162BF8 jnb 0x00162C03
        c.ecx = R32(c.esp + 0x44u);  // 00162BFA mov ecx, [esp+0x44]
        c.eax = c.edi + c.ecx * 1;  // 00162BFE lea eax, [edi+ecx*1]
        goto loc_00162C17;  // 00162C01 jmp 0x00162C17
    }
    c.edx = c.esi + 0x3u;  // 00162C03 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00162C06 push edx
    Push(c, c.esi);  // 00162C07 push esi
    c.ecx = c.esp + 0x4Cu;  // 00162C08 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00162C11);  // 00162C0C call 0x00015A90
    c.eax = R32(c.esp + 0x44u);  // 00162C11 mov eax, [esp+0x44]
    c.eax = c.eax + c.edi;  // 00162C15 add eax, edi
loc_00162C17:
    c.edx = R32(c.esp + 0x84u);  // 00162C17 mov edx, [esp+0x84]
    c.ecx = c.esp + 0x88u;  // 00162C1E lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 00162C25 push ecx
    Push(c, c.eax);  // 00162C26 push eax
    Push(c, c.ecx);  // 00162C27 push ecx
    c.eax = c.esp;  // 00162C28 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00162C2A mov [esp+0x3C], esp
    Push(c, 0x1609F0u);  // 00162C2E push 0x1609F0
    Push(c, 0x0u);  // 00162C33 push 0x00
    Push(c, 0x0u);  // 00162C35 push 0x00
    Push(c, 0x0u);  // 00162C37 push 0x00
    Push(c, 0x0u);  // 00162C39 push 0x00
    W32(c.eax, c.edx);  // 00162C3B mov [eax], edx
    CallAt(c, 0x0045AD90, 0x00162C42);  // 00162C3D call 0x0045AD90
    c.esp = c.esp + 0x20u;  // 00162C42 add esp, 0x20
    goto loc_00162C72;  // 00162C45 jmp 0x00162C72
loc_00162C47:
    if (c.ebp < c.eax) {  // 00162C49 jnb 0x00162C53
        c.eax = R32(c.esp + 0x44u);  // 00162C4B mov eax, [esp+0x44]
        c.eax = c.eax + c.edi;  // 00162C4F add eax, edi
        goto loc_00162C68;  // 00162C51 jmp 0x00162C68
    }
    c.ecx = c.esi + 0x3u;  // 00162C53 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00162C56 push ecx
    Push(c, c.esi);  // 00162C57 push esi
    c.ecx = c.esp + 0x4Cu;  // 00162C58 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00162C61);  // 00162C5C call 0x00015A90
    c.edx = R32(c.esp + 0x44u);  // 00162C61 mov edx, [esp+0x44]
    c.eax = c.edi + c.edx * 1;  // 00162C65 lea eax, [edi+edx*1]
loc_00162C68:
    Push(c, c.eax);  // 00162C68 push eax
    c.ecx = c.esp + 0x54u;  // 00162C69 lea ecx, [esp+0x54]
    CallAt(c, 0x00015B50, 0x00162C72);  // 00162C6D call 0x00015B50
loc_00162C72:
    c.ecx = R32(c.esp + 0x4Cu);  // 00162C72 mov ecx, [esp+0x4C]
    c.esi = c.esi + 1u;  // 00162C76 inc esi
    c.edx = 0u;  // 00162C77 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00162C79 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00162C7C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00162C81 setl dl
    c.eax = c.edx;  // 00162C84 mov eax, edx
    if (c.eax != 0) goto loc_00162AC0;  // 00162C88 jnz 0x00162AC0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x14u)));  // 00162C8E mov al, byte ptr [esp+0x14]
    if ((c.eax & 0xFF) == 0) goto loc_00162CB3;  // 00162C94 jz 0x00162CB3
    Push(c, 0x825330u);  // 00162C96 push 0x825330
    Push(c, c.ecx);  // 00162C9B push ecx
    c.ecx = R32(c.esp + 0x8Cu);  // 00162C9C mov ecx, [esp+0x8C]
    c.eax = c.esp;  // 00162CA3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00162CA5 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00162CA9 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x00162CB0);  // 00162CAB call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00162CB0 add esp, 0x08
loc_00162CB3:
    c.eax = 0u;  // 00162CB3 xor eax, eax
    W32(c.esp + 0x38u, c.eax);  // 00162CB5 mov [esp+0x38], eax
    W32(c.esp + 0x3Cu, c.eax);  // 00162CB9 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.eax);  // 00162CBD mov [esp+0x40], eax
    ua = R32(c.esp + 0x54u); ub = c.eax;
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 00162CC5 mov byte ptr [esp+0x7C], 0x06
    if (ua == ub) goto loc_00162DC3;  // 00162CCA jz 0x00162DC3
    c.edx = R32(c.esp + 0x58u);  // 00162CD0 mov edx, [esp+0x58]
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00162CD6 setnle al
    if (c.eax == 0) goto loc_00162D5B;  // 00162CDB jz 0x00162D5B
    c.edi = 0u;  // 00162CDD xor edi, edi
    c.esi = 0x1u;  // 00162CDF mov esi, 0x01
loc_00162CE4:
    c.eax = R32(c.esp + 0x58u);  // 00162CE4 mov eax, [esp+0x58]
    c.ebp = c.esi - 0x1u;  // 00162CE8 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00162CED jnb 0x00162CF8
        c.edx = R32(c.esp + 0x50u);  // 00162CEF mov edx, [esp+0x50]
        c.eax = c.edi + c.edx * 1;  // 00162CF3 lea eax, [edi+edx*1]
        goto loc_00162D0D;  // 00162CF6 jmp 0x00162D0D
    }
    c.eax = c.esi + 0x3u;  // 00162CF8 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00162CFB push eax
    Push(c, c.esi);  // 00162CFC push esi
    c.ecx = c.esp + 0x58u;  // 00162CFD lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x00162D06);  // 00162D01 call 0x00015A90
    c.ecx = R32(c.esp + 0x50u);  // 00162D06 mov ecx, [esp+0x50]
    c.eax = c.edi + c.ecx * 1;  // 00162D0A lea eax, [edi+ecx*1]
loc_00162D0D:
    c.eax = R32(c.eax);  // 00162D0D mov eax, [eax]
    Push(c, 0x0u);  // 00162D0F push 0x00
    Push(c, c.eax);  // 00162D11 push eax
    CallAt(c, R32(0x922518u), 0x00162D18);  // 00162D12 call [0x00922518]
    c.ebx = c.eax;  // 00162D18 mov ebx, eax
    c.eax = R32(c.esp + 0x48u);  // 00162D1A mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 00162D1E add esp, 0x08
    if (c.ebp < c.eax) {  // 00162D23 jnb 0x00162D2E
        c.edx = R32(c.esp + 0x38u);  // 00162D25 mov edx, [esp+0x38]
        c.eax = c.edi + c.edx * 1;  // 00162D29 lea eax, [edi+edx*1]
        goto loc_00162D43;  // 00162D2C jmp 0x00162D43
    }
    c.eax = c.esi + 0x3u;  // 00162D2E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00162D31 push eax
    Push(c, c.esi);  // 00162D32 push esi
    c.ecx = c.esp + 0x40u;  // 00162D33 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00162D3C);  // 00162D37 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 00162D3C mov ecx, [esp+0x38]
    c.eax = c.edi + c.ecx * 1;  // 00162D40 lea eax, [edi+ecx*1]
loc_00162D43:
    c.esi = c.esi + 1u;  // 00162D43 inc esi
    W32(c.eax, c.ebx);  // 00162D44 mov [eax], ebx
    c.ebx = R32(c.esp + 0x58u);  // 00162D46 mov ebx, [esp+0x58]
    c.eax = 0u;  // 00162D4A xor eax, eax
    c.edi = c.edi + 0x4u;  // 00162D4C add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00162D4F lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebx)) ? 1u : 0u);  // 00162D54 setl al
    if (c.eax != 0) goto loc_00162CE4;  // 00162D59 jnz 0x00162CE4
loc_00162D5B:
    c.ebx = R32(c.esp + 0x40u);  // 00162D5B mov ebx, [esp+0x40]
    c.edi = R32(c.esp + 0x38u);  // 00162D5F mov edi, [esp+0x38]
    c.eax = 0u;  // 00162D63 xor eax, eax
    c.esi = 0u;  // 00162D65 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 00162D69 setnle al
    if (c.eax == 0) goto loc_00162DAA;  // 00162D6E jz 0x00162DAA
loc_00162D70:
    if (c.esi >= c.ebx) {  // 00162D72 jb 0x00162D8D
        c.eax = c.esi + 0x1u;  // 00162D74 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00162D77 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00162D7A push ecx
        Push(c, c.eax);  // 00162D7B push eax
        c.ecx = c.esp + 0x40u;  // 00162D7C lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00162D85);  // 00162D80 call 0x00015A90
        c.edi = R32(c.esp + 0x38u);  // 00162D85 mov edi, [esp+0x38]
        c.ebx = R32(c.esp + 0x40u);  // 00162D89 mov ebx, [esp+0x40]
    }
    c.eax = R32(c.edi + c.esi * 4);  // 00162D8D mov eax, [edi+esi*4]
    Push(c, c.eax);  // 00162D90 push eax
    CallAt(c, R32(0x922210u), 0x00162D97);  // 00162D91 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00162D97 add esp, 0x04
    if (c.eax == 0) goto loc_00162DB0;  // 00162D9C jz 0x00162DB0
    c.esi = c.esi + 1u;  // 00162D9E inc esi
    c.eax = 0u;  // 00162D9F xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 00162DA3 setl al
    if (c.eax != 0) goto loc_00162D70;  // 00162DA8 jnz 0x00162D70
loc_00162DAA:
    if (int32_t(c.ebx) >= int32_t(R32(c.esp + 0x58u))) goto loc_00162DC3;  // 00162DAE jnl 0x00162DC3
loc_00162DB0:
    ua = c.edi;
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00162DB2 mov byte ptr [esp+0x7C], 0x03
    if (ua == 0) goto loc_00163921;  // 00162DB7 jz 0x00163921
    Push(c, c.edi);  // 00162DBD push edi
    goto loc_00163919;  // 00162DBE jmp 0x00163919
loc_00162DC3:
    c.edx = c.esp + 0x1Cu;  // 00162DC3 lea edx, [esp+0x1C]
    Push(c, 0x8251ECu);  // 00162DC7 push 0x8251EC
    Push(c, c.edx);  // 00162DCC push edx
    CallAt(c, 0x0011D7C0, 0x00162DD2);  // 00162DCD call 0x0011D7C0
    c.eax = c.esp + 0x24u;  // 00162DD2 lea eax, [esp+0x24]
    Push(c, 0x8251ECu);  // 00162DD6 push 0x8251EC
    Push(c, c.eax);  // 00162DDB push eax
    CallAt(c, 0x0011D7C0, 0x00162DE1);  // 00162DDC call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 00162DE1 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 00162DE6 jz 0x00162E27
        Push(c, 0x82521Cu);  // 00162DE8 push 0x82521C
        c.ecx = c.esp + 0x18u;  // 00162DED lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00162DF6);  // 00162DF1 call 0x0011EB50
        c.ebx = R32(c.esp + 0x84u);  // 00162DF6 mov ebx, [esp+0x84]
        c.ebp = 0u;  // 00162DFD xor ebp, ebp
        Push(c, c.ebp);  // 00162DFF push ebp
        c.ecx = c.esp + 0x18u;  // 00162E00 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00162E04 push ecx
        Push(c, c.ebx);  // 00162E05 push ebx
        W8(c.esp + 0x88u, uint8_t(0x7u));  // 00162E06 mov byte ptr [esp+0x88], 0x07
        CallAt(c, R32(0x922548u), 0x00162E14);  // 00162E0E call [0x00922548]
        c.esp = c.esp + 0xCu;  // 00162E14 add esp, 0x0C
        c.ecx = c.esp + 0x14u;  // 00162E17 lea ecx, [esp+0x14]
        W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 00162E1B mov byte ptr [esp+0x7C], 0x06
        CallAt(c, 0x0011D640, 0x00162E25);  // 00162E20 call 0x0011D640
        goto loc_00162E30;  // 00162E25 jmp 0x00162E30
    }
    c.ebx = R32(c.esp + 0x84u);  // 00162E27 mov ebx, [esp+0x84]
    c.ebp = 0u;  // 00162E2E xor ebp, ebp
loc_00162E30:
    c.esi = R32(0x922EE0u);  // 00162E30 mov esi, [0x00922EE0]
    c.edi = R32(c.esp + 0x88u);  // 00162E36 mov edi, [esp+0x88]
    c.eax = R32(c.esi + 0x68Cu);  // 00162E3D mov eax, [esi+0x68C]
    c.esi = c.esi + 0x684u;  // 00162E43 add esi, 0x684
    if (c.edi >= c.eax) {  // 00162E4B jb 0x00162E5C
        c.edx = c.edi + 0x4u;  // 00162E4D lea edx, [edi+0x04]
        Push(c, c.edx);  // 00162E50 push edx
        c.eax = c.edi + 0x1u;  // 00162E51 lea eax, [edi+0x01]
        Push(c, c.eax);  // 00162E54 push eax
        c.ecx = c.esi;  // 00162E55 mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00162E5C);  // 00162E57 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00162E5C mov eax, [esi]
    c.eax = c.eax + c.edi;  // 00162E5E add eax, edi
    W8(c.eax, uint8_t(0x1u));  // 00162E60 mov byte ptr [eax], 0x01
    c.ecx = R32(0x922EE0u);  // 00162E63 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x4u);  // 00162E69 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 00162E6C push edx
    CallAt(c, 0x0011DB20, 0x00162E72);  // 00162E6D call 0x0011DB20
    c.esi = c.eax;  // 00162E72 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00162E74 add esp, 0x04
    if (c.esi == c.ebp) {  // 00162E79 jnz 0x00162E80
        c.esi = 0x922E94u;  // 00162E7B mov esi, 0x922E94
    }
    Push(c, 0xE337F297u);  // 00162E80 push 0xE337F297
    c.ecx = c.esi;  // 00162E85 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00162E8C);  // 00162E87 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00162E8E jnz 0x00162EC0
        W32(c.esp + 0x5Cu, c.ebp);  // 00162E90 mov [esp+0x5C], ebp
        W32(c.esp + 0x60u, c.ebp);  // 00162E94 mov [esp+0x60], ebp
        W32(c.esp + 0x64u, c.ebp);  // 00162E98 mov [esp+0x64], ebp
        c.eax = c.esp + 0x5Cu;  // 00162E9C lea eax, [esp+0x5C]
        Push(c, c.eax);  // 00162EA0 push eax
        Push(c, 0xE337F297u);  // 00162EA1 push 0xE337F297
        c.ecx = c.esi;  // 00162EA6 mov ecx, esi
        W8(c.esp + 0x84u, uint8_t(0x8u));  // 00162EA8 mov byte ptr [esp+0x84], 0x08
        CallAt(c, 0x0017C460, 0x00162EB5);  // 00162EB0 call 0x0017C460
        W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 00162EB5 mov byte ptr [esp+0x7C], 0x06
        // 00162EBA lea ebx, [ebx] (filler)
    }
    c.esi = R32(c.eax);  // 00162EC0 mov esi, [eax]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 00162EC5 jb 0x00162ED6
        c.ecx = c.edi + 0x4u;  // 00162EC7 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00162ECA push ecx
        c.edx = c.edi + 0x1u;  // 00162ECB lea edx, [edi+0x01]
        Push(c, c.edx);  // 00162ECE push edx
        c.ecx = c.esi;  // 00162ECF mov ecx, esi
        CallAt(c, 0x0017BF40, 0x00162ED6);  // 00162ED1 call 0x0017BF40
    }
    c.eax = R32(c.esi);  // 00162ED6 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 00162ED8 add eax, edi
    W8(c.eax, uint8_t(0x0u));  // 00162EDA mov byte ptr [eax], 0x00
    c.esi = R32(0x922EE0u);  // 00162EDD mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x550u);  // 00162EE3 mov eax, [esi+0x550]
    c.esi = c.esi + 0x548u;  // 00162EE9 add esi, 0x548
    if (c.edi >= c.eax) {  // 00162EF1 jb 0x00162F02
        c.eax = c.edi + 0x4u;  // 00162EF3 lea eax, [edi+0x04]
        Push(c, c.eax);  // 00162EF6 push eax
        c.ecx = c.edi + 0x1u;  // 00162EF7 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00162EFA push ecx
        c.ecx = c.esi;  // 00162EFB mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00162F02);  // 00162EFD call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00162F02 mov eax, [esi]
    c.eax = c.eax + c.edi;  // 00162F04 add eax, edi
    Push(c, c.ebx);  // 00162F06 push ebx
    W8(c.eax, uint8_t(0x0u));  // 00162F07 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00162F0F);  // 00162F0A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00162F0F add esp, 0x04
    if (c.eax == c.ebp) {  // 00162F14 jnz 0x00162F1B
        c.eax = 0x922E94u;  // 00162F16 mov eax, 0x922E94
    }
    Push(c, 0xC4813666u);  // 00162F1B push 0xC4813666
    c.ecx = c.eax;  // 00162F20 mov ecx, eax
    CallAt(c, 0x0017C080, 0x00162F27);  // 00162F22 call 0x0017C080
    Push(c, c.eax);  // 00162F27 push eax
    Push(c, c.ecx);  // 00162F28 push ecx
    c.edx = c.esp + 0x24u;  // 00162F29 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 00162F2D mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00162F2F mov [esp+0x38], esp
    Push(c, c.edx);  // 00162F33 push edx
    CallAt(c, 0x0011D5E0, 0x00162F39);  // 00162F34 call 0x0011D5E0
    Push(c, c.ecx);  // 00162F39 push ecx
    c.eax = c.esp;  // 00162F3A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00162F3C mov [esp+0x38], esp
    Push(c, c.ebx);  // 00162F40 push ebx
    W8(c.esp + 0x8Cu, uint8_t(0x9u));  // 00162F41 mov byte ptr [esp+0x8C], 0x09
    W32(c.eax, c.ebx);  // 00162F49 mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x00162F50);  // 00162F4B call 0x0011DB20
    c.esi = c.eax;  // 00162F50 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00162F52 add esp, 0x04
    if (c.esi == c.ebp) {  // 00162F57 jnz 0x00162F5E
        c.esi = 0x922E94u;  // 00162F59 mov esi, 0x922E94
    }
    Push(c, 0xC511E266u);  // 00162F5E push 0xC511E266
    c.ecx = c.esi;  // 00162F63 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00162F6A);  // 00162F65 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00162F6C jnz 0x00162F7B
        Push(c, c.ebp);  // 00162F6E push ebp
        Push(c, 0xC511E266u);  // 00162F6F push 0xC511E266
        c.ecx = c.esi;  // 00162F74 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00162F7B);  // 00162F76 call 0x0011EA10
    }
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 00162F7B mov byte ptr [esp+0x88], 0x06
    CallAt(c, R32(c.eax), 0x00162F85);  // 00162F83 call [eax]
    c.eax = R32(c.esp + 0x48u);  // 00162F85 mov eax, [esp+0x48]
    c.esp = c.esp + 0xCu;  // 00162F89 add esp, 0x0C
    if (c.eax == c.ebp) goto loc_0016324D;  // 00162F8E jz 0x0016324D
    c.edx = R32(c.esp + 0x40u);  // 00162F94 mov edx, [esp+0x40]
    c.eax = 0u;  // 00162F98 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00162F9C setnle al
    if (c.eax == 0) goto loc_0016324D;  // 00162FA1 jz 0x0016324D
    W32(c.esp + 0x14u, 0x0u);  // 00162FA7 mov dword ptr [esp+0x14], 0x00
    c.esi = 0x1u;  // 00162FAF mov esi, 0x01
loc_00162FB4:
    c.ecx = R32(c.esp + 0x40u);  // 00162FB4 mov ecx, [esp+0x40]
    c.eax = c.esi - 0x1u;  // 00162FB8 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00162FBD jb 0x00162FCD
        c.edx = c.esi + 0x3u;  // 00162FBF lea edx, [esi+0x03]
        Push(c, c.edx);  // 00162FC2 push edx
        Push(c, c.esi);  // 00162FC3 push esi
        c.ecx = c.esp + 0x40u;  // 00162FC4 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00162FCD);  // 00162FC8 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 00162FCD mov ecx, [esp+0x14]
    c.eax = R32(c.esp + 0x38u);  // 00162FD1 mov eax, [esp+0x38]
    c.edi = c.ecx + c.eax * 1;  // 00162FD5 lea edi, [ecx+eax*1]
    c.ecx = 0x36B1A5u;  // 00162FD8 mov ecx, 0x36B1A5
    Push(c, c.ecx);  // 00162FDD push ecx
    Push(c, c.ecx);  // 00162FDE push ecx
    c.eax = c.edi;  // 00162FDF mov eax, edi
    c.edx = R32(c.eax);  // 00162FE1 mov edx, [eax]
    c.ecx = c.esp;  // 00162FE3 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00162FE5 mov [esp+0x38], esp
    W32(c.ecx, c.edx);  // 00162FE9 mov [ecx], edx
    CallAt(c, 0x001AD3F0, 0x00162FF0);  // 00162FEB call 0x001AD3F0
    c.ebx = R32(c.esp + 0x8Cu);  // 00162FF0 mov ebx, [esp+0x8C]
    Push(c, c.ebx);  // 00162FF7 push ebx
    CallAt(c, 0x0011DB20, 0x00162FFD);  // 00162FF8 call 0x0011DB20
    c.ebp = c.eax;  // 00162FFD mov ebp, eax
    c.esp = c.esp + 0xCu;  // 00162FFF add esp, 0x0C
    if (c.ebp == 0) {  // 00163004 jnz 0x0016300B
        c.ebp = 0x922E94u;  // 00163006 mov ebp, 0x922E94
    }
    Push(c, 0x2F31323Bu);  // 0016300B push 0x2F31323B
    c.ecx = c.ebp;  // 00163010 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00163017);  // 00163012 call 0x0011DB70
    if (c.eax == 0) {  // 00163019 jnz 0x00163028
        Push(c, c.eax);  // 0016301B push eax
        Push(c, 0x2F31323Bu);  // 0016301C push 0x2F31323B
        c.ecx = c.ebp;  // 00163021 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00163028);  // 00163023 call 0x0011EA10
    }
    c.ebp = R32(c.eax);  // 00163028 mov ebp, [eax]
    Push(c, c.ecx);  // 0016302A push ecx
    c.ecx = c.esp;  // 0016302B mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 0016302D mov [esp+0x34], esp
    Push(c, 0x82531Cu);  // 00163031 push 0x82531C
    CallAt(c, 0x0011EB50, 0x0016303B);  // 00163036 call 0x0011EB50
    Push(c, c.ecx);  // 0016303B push ecx
    SetLow8(c.ecx, (c.ebp != 0) ? 1u : 0u);  // 0016303E setnz cl
    c.eax = c.esp;  // 00163041 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00163043 mov [esp+0x38], esp
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00163047 mov byte ptr [eax], cl
    Push(c, c.ecx);  // 00163049 push ecx
    c.eax = c.esp;  // 0016304A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0016304C mov [esp+0x3C], esp
    W32(c.eax, c.ebx);  // 00163050 mov [eax], ebx
    CallAt(c, 0x001837E0, 0x00163057);  // 00163052 call 0x001837E0
    c.ecx = R32(c.esp + 0x4Cu);  // 00163057 mov ecx, [esp+0x4C]
    c.eax = c.esi - 0x1u;  // 0016305B lea eax, [esi-0x01]
    c.esp = c.esp + 0xCu;  // 0016305E add esp, 0x0C
    if (c.eax >= c.ecx) {  // 00163063 jb 0x0016307E
        c.edx = c.esi + 0x3u;  // 00163065 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00163068 push edx
        Push(c, c.esi);  // 00163069 push esi
        c.ecx = c.esp + 0x40u;  // 0016306A lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00163073);  // 0016306E call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 00163073 mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x14u);  // 00163077 mov ecx, [esp+0x14]
        c.edi = c.ecx + c.eax * 1;  // 0016307B lea edi, [ecx+eax*1]
    }
    c.ebx = R32(c.edi);  // 0016307E mov ebx, [edi]
    Push(c, 0x10u);  // 00163080 push 0x10
    CallAt(c, R32(0x922928u), 0x00163088);  // 00163082 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00163088 add esp, 0x04
    if (c.eax != 0) {  // 0016308D jz 0x001630A3
        W32(c.eax, 0x7F4A1Cu);  // 0016308F mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, c.ebp);  // 00163095 mov [eax+0x04], ebp
        c.ecx = c.esi - 0x1u;  // 00163098 lea ecx, [esi-0x01]
        W32(c.eax + 0x8u, c.ebx);  // 0016309B mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.ecx);  // 0016309E mov [eax+0x0C], ecx
        goto loc_001630A5;  // 001630A1 jmp 0x001630A5
    }
    c.eax = 0u;  // 001630A3 xor eax, eax
loc_001630A5:
    Push(c, 0x0u);  // 001630A5 push 0x00
    Push(c, c.eax);  // 001630A7 push eax
    Push(c, c.ebx);  // 001630A8 push ebx
    Push(c, 0x0u);  // 001630A9 push 0x00
    Push(c, 0x0u);  // 001630AB push 0x00
    Push(c, 0x0u);  // 001630AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x001630B5);  // 001630AF call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 001630B5 mov eax, [esp+0x58]
    c.ebx = c.esi - 0x1u;  // 001630B9 lea ebx, [esi-0x01]
    c.esp = c.esp + 0x18u;  // 001630BC add esp, 0x18
    if (c.ebx >= c.eax) {  // 001630C1 jb 0x001630DC
        c.edx = c.esi + 0x3u;  // 001630C3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 001630C6 push edx
        Push(c, c.esi);  // 001630C7 push esi
        c.ecx = c.esp + 0x40u;  // 001630C8 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001630D1);  // 001630CC call 0x00015A90
        c.eax = R32(c.esp + 0x38u);  // 001630D1 mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x14u);  // 001630D5 mov ecx, [esp+0x14]
        c.edi = c.ecx + c.eax * 1;  // 001630D9 lea edi, [ecx+eax*1]
    }
    Push(c, 0x14u);  // 001630DC push 0x14
    CallAt(c, R32(0x922928u), 0x001630E4);  // 001630DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001630E4 add esp, 0x04
    if (c.eax != 0) {  // 001630E9 jz 0x00163113
        c.edx = R32(c.esp + 0x84u);  // 001630EB mov edx, [esp+0x84]
        W32(c.eax, 0x7F4AF4u);  // 001630F2 mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x4u, 0x13C530u);  // 001630F8 mov dword ptr [eax+0x04], 0x13C530
        W32(c.eax + 0x8u, c.edx);  // 001630FF mov [eax+0x08], edx
        c.ecx = R32(c.edi);  // 00163102 mov ecx, [edi]
        c.edx = R32(c.esp + 0x88u);  // 00163104 mov edx, [esp+0x88]
        W32(c.eax + 0xCu, c.ecx);  // 0016310B mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0016310E mov [eax+0x10], edx
        goto loc_00163115;  // 00163111 jmp 0x00163115
    }
    c.eax = 0u;  // 00163113 xor eax, eax
loc_00163115:
    Push(c, 0x0u);  // 00163115 push 0x00
    Push(c, c.eax);  // 00163117 push eax
    c.eax = R32(c.esp + 0x8Cu);  // 00163118 mov eax, [esp+0x8C]
    Push(c, c.eax);  // 0016311F push eax
    Push(c, 0x0u);  // 00163120 push 0x00
    Push(c, 0x0u);  // 00163122 push 0x00
    Push(c, 0x0u);  // 00163124 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0016312C);  // 00163126 call [0x0092216C]
    c.eax = R32(c.esp + 0x58u);  // 0016312C mov eax, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00163130 add esp, 0x18
    if (c.ebx >= c.eax) {  // 00163135 jb 0x00163150
        c.ecx = c.esi + 0x3u;  // 00163137 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0016313A push ecx
        Push(c, c.esi);  // 0016313B push esi
        c.ecx = c.esp + 0x40u;  // 0016313C lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x00163145);  // 00163140 call 0x00015A90
        c.edx = R32(c.esp + 0x38u);  // 00163145 mov edx, [esp+0x38]
        c.eax = R32(c.esp + 0x14u);  // 00163149 mov eax, [esp+0x14]
        c.edi = c.eax + c.edx * 1;  // 0016314D lea edi, [eax+edx*1]
    }
    c.eax = R32(c.edi);  // 00163150 mov eax, [edi]
    Push(c, c.eax);  // 00163152 push eax
    CallAt(c, 0x0011DB20, 0x00163158);  // 00163153 call 0x0011DB20
    c.ebp = c.eax;  // 00163158 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0016315A add esp, 0x04
    if (c.ebp == 0) {  // 0016315F jnz 0x00163166
        c.ebp = 0x922E94u;  // 00163161 mov ebp, 0x922E94
    }
    Push(c, 0x1EA97196u);  // 00163166 push 0x1EA97196
    c.ecx = c.ebp;  // 0016316B mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00163172);  // 0016316D call 0x0011DB70
    if (c.eax == 0) {  // 00163174 jnz 0x00163191
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00163176 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 0016317C mov byte ptr [esp+0x2C], cl
        c.edx = R32(c.esp + 0x2Cu);  // 00163180 mov edx, [esp+0x2C]
        Push(c, c.edx);  // 00163184 push edx
        Push(c, 0x1EA97196u);  // 00163185 push 0x1EA97196
        c.ecx = c.ebp;  // 0016318A mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00163191);  // 0016318C call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00163191 mov byte ptr [eax], 0x00
    c.eax = R32(c.esp + 0x84u);  // 00163194 mov eax, [esp+0x84]
    Push(c, c.eax);  // 0016319B push eax
    c.ecx = c.esp + 0x6Cu;  // 0016319C lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 001631A0 push ecx
    CallAt(c, R32(0x922B20u), 0x001631A7);  // 001631A1 call [0x00922B20]
    c.edx = R32(c.eax + 0x8u);  // 001631A7 mov edx, [eax+0x08]
    c.ebx = R32(c.eax);  // 001631AA mov ebx, [eax]
    c.ebp = R32(c.eax + 0x4u);  // 001631AC mov ebp, [eax+0x04]
    c.ecx = R32(c.esp + 0x48u);  // 001631AF mov ecx, [esp+0x48]
    c.eax = c.esi - 0x1u;  // 001631B3 lea eax, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 001631B6 add esp, 0x08
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x64u, c.edx);  // 001631BB mov [esp+0x64], edx
    if (ua >= ub) {  // 001631BF jb 0x001631DA
        c.eax = c.esi + 0x3u;  // 001631C1 lea eax, [esi+0x03]
        Push(c, c.eax);  // 001631C4 push eax
        Push(c, c.esi);  // 001631C5 push esi
        c.ecx = c.esp + 0x40u;  // 001631C6 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001631CF);  // 001631CA call 0x00015A90
        c.ecx = R32(c.esp + 0x38u);  // 001631CF mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x14u);  // 001631D3 mov edx, [esp+0x14]
        c.edi = c.edx + c.ecx * 1;  // 001631D7 lea edi, [edx+ecx*1]
    }
    c.edi = R32(c.edi);  // 001631DA mov edi, [edi]
    Push(c, 0x1Cu);  // 001631DC push 0x1C
    CallAt(c, R32(0x922928u), 0x001631E4);  // 001631DE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001631E4 add esp, 0x04
    if (c.eax != 0) {  // 001631E9 jz 0x00163216
        c.edx = R32(c.esp + 0x64u);  // 001631EB mov edx, [esp+0x64]
        c.ecx = c.eax + 0xCu;  // 001631EF lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F4B84u);  // 001631F2 mov dword ptr [eax], 0x7F4B84
        W32(c.eax + 0x4u, 0x122600u);  // 001631F8 mov dword ptr [eax+0x04], 0x122600
        W32(c.eax + 0x8u, c.edi);  // 001631FF mov [eax+0x08], edi
        W32(c.ecx, c.ebx);  // 00163202 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebp);  // 00163204 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.edx);  // 00163207 mov [ecx+0x08], edx
        c.ecx = R32(c.esp + 0x88u);  // 0016320A mov ecx, [esp+0x88]
        W32(c.eax + 0x18u, c.ecx);  // 00163211 mov [eax+0x18], ecx
        goto loc_00163218;  // 00163214 jmp 0x00163218
    }
    c.eax = 0u;  // 00163216 xor eax, eax
loc_00163218:
    Push(c, 0x0u);  // 00163218 push 0x00
    Push(c, c.eax);  // 0016321A push eax
    Push(c, c.edi);  // 0016321B push edi
    Push(c, 0x0u);  // 0016321C push 0x00
    Push(c, 0x0u);  // 0016321E push 0x00
    Push(c, 0x0u);  // 00163220 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00163228);  // 00163222 call [0x0092216C]
    c.ebx = R32(c.esp + 0x2Cu);  // 00163228 mov ebx, [esp+0x2C]
    c.edi = R32(c.esp + 0x58u);  // 0016322C mov edi, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00163230 add esp, 0x18
    c.esi = c.esi + 1u;  // 00163233 inc esi
    c.ebx = c.ebx + 0x4u;  // 00163234 add ebx, 0x04
    c.eax = 0u;  // 00163237 xor eax, eax
    c.edx = c.esi - 0x1u;  // 00163239 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.edi)) ? 1u : 0u);  // 0016323E setl al
    W32(c.esp + 0x14u, c.ebx);  // 00163241 mov [esp+0x14], ebx
    if (c.eax != 0) goto loc_00162FB4;  // 00163247 jnz 0x00162FB4
loc_0016324D:
    c.esi = R32(0x922EE0u);  // 0016324D mov esi, [0x00922EE0]
    c.edi = R32(c.esp + 0x88u);  // 00163253 mov edi, [esp+0x88]
    c.eax = R32(c.esi + 0x514u);  // 0016325A mov eax, [esi+0x514]
    c.esi = c.esi + 0x50Cu;  // 00163260 add esi, 0x50C
    if (c.edi >= c.eax) {  // 00163268 jb 0x00163279
        c.eax = c.edi + 0x4u;  // 0016326A lea eax, [edi+0x04]
        Push(c, c.eax);  // 0016326D push eax
        c.ecx = c.edi + 0x1u;  // 0016326E lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00163271 push ecx
        c.ecx = c.esi;  // 00163272 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x00163279);  // 00163274 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 00163279 mov eax, [esi]
    c.ebx = c.edi * 4;  // 0016327B lea ebx, [edi*4]
    c.eax = c.eax + c.ebx;  // 00163282 add eax, ebx
    c.ebp = 0u;  // 00163284 xor ebp, ebp
    W32(c.eax, c.ebp);  // 00163286 mov [eax], ebp
    c.esi = R32(0x922EE0u);  // 00163288 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x2DCu);  // 0016328E mov eax, [esi+0x2DC]
    c.esi = c.esi + 0x2D4u;  // 00163294 add esi, 0x2D4
    if (c.edi >= c.eax) {  // 0016329C jb 0x001632AD
        c.edx = c.edi + 0x4u;  // 0016329E lea edx, [edi+0x04]
        Push(c, c.edx);  // 001632A1 push edx
        c.eax = c.edi + 0x1u;  // 001632A2 lea eax, [edi+0x01]
        Push(c, c.eax);  // 001632A5 push eax
        c.ecx = c.esi;  // 001632A6 mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x001632AD);  // 001632A8 call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 001632AD mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 001632AF add eax, ebx
    c.ebx = R32(c.esp + 0x84u);  // 001632B1 mov ebx, [esp+0x84]
    Push(c, c.ebx);  // 001632B8 push ebx
    W32(c.eax, c.ebp);  // 001632B9 mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x001632C0);  // 001632BB call 0x0011DB20
    c.esi = c.eax;  // 001632C0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001632C2 add esp, 0x04
    if (c.esi == c.ebp) {  // 001632C7 jnz 0x001632CE
        c.esi = 0x922E94u;  // 001632C9 mov esi, 0x922E94
    }
    Push(c, 0x34314719u);  // 001632CE push 0x34314719
    c.ecx = c.esi;  // 001632D3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001632DA);  // 001632D5 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001632DC jnz 0x001632F9
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001632DE mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x2Cu, uint8_t((c.ecx & 0xFF)));  // 001632E4 mov byte ptr [esp+0x2C], cl
        c.edx = R32(c.esp + 0x2Cu);  // 001632E8 mov edx, [esp+0x2C]
        Push(c, c.edx);  // 001632EC push edx
        Push(c, 0x34314719u);  // 001632ED push 0x34314719
        c.ecx = c.esi;  // 001632F2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001632F9);  // 001632F4 call 0x0011EA10
    }
    Push(c, c.ebx);  // 001632F9 push ebx
    W8(c.eax, uint8_t(0x0u));  // 001632FA mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00163302);  // 001632FD call 0x0011DB20
    c.esi = c.eax;  // 00163302 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00163304 add esp, 0x04
    if (c.esi == c.ebp) {  // 00163309 jnz 0x00163310
        c.esi = 0x922E94u;  // 0016330B mov esi, 0x922E94
    }
    Push(c, 0x872C50BFu);  // 00163310 push 0x872C50BF
    c.ecx = c.esi;  // 00163315 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016331C);  // 00163317 call 0x0011DB70
    if (c.eax == c.ebp) {  // 0016331E jnz 0x00163332
        c.eax = R32(0x922EC0u);  // 00163320 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00163325 push eax
        Push(c, 0x872C50BFu);  // 00163326 push 0x872C50BF
        c.ecx = c.esi;  // 0016332B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00163332);  // 0016332D call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 00163332 mov [eax], ebp
    if (R32(c.esp + 0x3Cu) == c.ebp) goto loc_00163397;  // 00163338 jz 0x00163397
    Push(c, 0x18u);  // 0016333A push 0x18
    CallAt(c, R32(0x922928u), 0x00163342);  // 0016333C call [0x00922928]
    c.esi = c.eax;  // 00163342 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00163344 add esp, 0x04
    W32(c.esp + 0x30u, c.esi);  // 00163347 mov [esp+0x30], esi
    if (c.esi != c.ebp) {  // 0016334D jz 0x0016337E
        W32(c.esi, 0x7F9A78u);  // 0016334F mov dword ptr [esi], 0x7F9A78
        W32(c.esi + 0x4u, 0x13CF40u);  // 00163355 mov dword ptr [esi+0x04], 0x13CF40
        c.ecx = c.esi + 0xCu;  // 0016335C lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebx);  // 0016335F mov [esi+0x08], ebx
        c.eax = c.esp + 0x38u;  // 00163362 lea eax, [esp+0x38]
        Push(c, c.eax);  // 00163366 push eax
        W8(c.esp + 0x80u, uint8_t(0xBu));  // 00163367 mov byte ptr [esp+0x80], 0x0B
        W32(c.ecx, c.ebp);  // 0016336F mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebp);  // 00163371 mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebp);  // 00163374 mov [ecx+0x08], ebp
        CallAt(c, 0x0045C270, 0x0016337C);  // 00163377 call 0x0045C270
        goto loc_00163380;  // 0016337C jmp 0x00163380
    }
    c.esi = 0u;  // 0016337E xor esi, esi
loc_00163380:
    Push(c, c.ebp);  // 00163380 push ebp
    Push(c, c.esi);  // 00163381 push esi
    Push(c, c.ebx);  // 00163382 push ebx
    Push(c, c.ebp);  // 00163383 push ebp
    Push(c, c.ebp);  // 00163384 push ebp
    Push(c, c.ebp);  // 00163385 push ebp
    W8(c.esp + 0x94u, uint8_t(0x6u));  // 00163386 mov byte ptr [esp+0x94], 0x06
    CallAt(c, R32(0x92216Cu), 0x00163394);  // 0016338E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00163394 add esp, 0x18
loc_00163397:
    Push(c, 0x10u);  // 00163397 push 0x10
    CallAt(c, R32(0x922928u), 0x0016339F);  // 00163399 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0016339F add esp, 0x04
    if (c.eax != c.ebp) {  // 001633A4 jz 0x001633BB
        W32(c.eax, 0x7F4A1Cu);  // 001633A6 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x122470u);  // 001633AC mov dword ptr [eax+0x04], 0x122470
        W32(c.eax + 0x8u, c.ebx);  // 001633B3 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 001633B6 mov [eax+0x0C], edi
        goto loc_001633BD;  // 001633B9 jmp 0x001633BD
    }
    c.eax = 0u;  // 001633BB xor eax, eax
loc_001633BD:
    Push(c, c.ebp);  // 001633BD push ebp
    Push(c, c.eax);  // 001633BE push eax
    Push(c, c.ebx);  // 001633BF push ebx
    Push(c, c.ebp);  // 001633C0 push ebp
    Push(c, c.ebp);  // 001633C1 push ebp
    Push(c, c.ebp);  // 001633C2 push ebp
    CallAt(c, R32(0x92216Cu), 0x001633C9);  // 001633C3 call [0x0092216C]
    Push(c, 0x10u);  // 001633C9 push 0x10
    CallAt(c, R32(0x922928u), 0x001633D1);  // 001633CB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 001633D1 add esp, 0x1C
    if (c.eax != c.ebp) {  // 001633D6 jz 0x001633ED
        W32(c.eax, 0x7F4A1Cu);  // 001633D8 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x13C710u);  // 001633DE mov dword ptr [eax+0x04], 0x13C710
        W32(c.eax + 0x8u, c.ebx);  // 001633E5 mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edi);  // 001633E8 mov [eax+0x0C], edi
        goto loc_001633EF;  // 001633EB jmp 0x001633EF
    }
    c.eax = 0u;  // 001633ED xor eax, eax
loc_001633EF:
    Push(c, c.ebp);  // 001633EF push ebp
    Push(c, c.eax);  // 001633F0 push eax
    Push(c, c.ebx);  // 001633F1 push ebx
    Push(c, c.ebp);  // 001633F2 push ebp
    Push(c, c.ebp);  // 001633F3 push ebp
    Push(c, c.ebp);  // 001633F4 push ebp
    CallAt(c, R32(0x92216Cu), 0x001633FB);  // 001633F5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001633FB add esp, 0x18
    Push(c, c.ebp);  // 001633FE push ebp
    c.ecx = c.esp + 0x1Cu;  // 001633FF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D5D0, 0x00163408);  // 00163403 call 0x0011D5D0
    Push(c, c.ebp);  // 00163408 push ebp
    c.ecx = c.esp + 0x28u;  // 00163409 lea ecx, [esp+0x28]
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0016340D mov byte ptr [esp+0x80], 0x0C
    CallAt(c, 0x0011D5D0, 0x0016341A);  // 00163415 call 0x0011D5D0
    W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 0016341A mov byte ptr [esp+0x7C], 0x0D
loc_0016341F:
    c.ebx = R32(c.esp + 0x40u);  // 0016341F mov ebx, [esp+0x40]
loc_00163423:
    c.esi = R32(0x922EE0u);  // 00163423 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x68Cu);  // 00163429 mov eax, [esi+0x68C]
    c.esi = c.esi + 0x684u;  // 0016342F add esi, 0x684
    if (c.edi >= c.eax) {  // 00163437 jb 0x00163448
        c.ecx = c.edi + 0x4u;  // 00163439 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0016343C push ecx
        c.edx = c.edi + 0x1u;  // 0016343D lea edx, [edi+0x01]
        Push(c, c.edx);  // 00163440 push edx
        c.ecx = c.esi;  // 00163441 mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00163448);  // 00163443 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00163448 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 0016344A mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0016344D add eax, edi
    if ((c.ecx & 0xFF) == 0) goto loc_001638EF;  // 00163451 jz 0x001638EF
    c.eax = R32(0x922EE0u);  // 00163457 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x4u);  // 0016345C mov ecx, [eax+0x04]
    Push(c, c.ecx);  // 0016345F push ecx
    CallAt(c, 0x0011DB20, 0x00163465);  // 00163460 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00163465 add esp, 0x04
    if (c.eax == 0) {  // 0016346A jnz 0x00163471
        c.eax = 0x922E94u;  // 0016346C mov eax, 0x922E94
    }
    c.edx = c.esp + 0x5Cu;  // 00163471 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00163475 push edx
    c.ecx = c.eax + 0x10u;  // 00163476 lea ecx, [eax+0x10]
    CallAt(c, 0x0017CA10, 0x0016347E);  // 00163479 call 0x0017CA10
    c.esi = c.eax;  // 0016347E mov esi, eax
    ua = c.edi; ub = R32(c.esi + 0x8u);
    W8(c.esp + 0x7Cu, uint8_t(0xEu));  // 00163483 mov byte ptr [esp+0x7C], 0x0E
    if (ua >= ub) {  // 00163488 jb 0x00163499
        c.eax = c.edi + 0x4u;  // 0016348A lea eax, [edi+0x04]
        Push(c, c.eax);  // 0016348D push eax
        c.ecx = c.edi + 0x1u;  // 0016348E lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 00163491 push ecx
        c.ecx = c.esi;  // 00163492 mov ecx, esi
        CallAt(c, 0x0017BF40, 0x00163499);  // 00163494 call 0x0017BF40
    }
    c.eax = R32(c.esi);  // 00163499 mov eax, [esi]
    SetLow8(c.edx, uint32_t(R8(c.eax + c.edi * 1)));  // 0016349B mov dl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0016349E add eax, edi
    c.eax = R32(c.esp + 0x5Cu);  // 001634A0 mov eax, [esp+0x5C]
    W8(c.esp + 0x13u, uint8_t(((c.edx & 0xFF) == 0) ? 1u : 0u));  // 001634A6 setz byte ptr [esp+0x13]
    ua = c.eax;
    W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 001634AD mov byte ptr [esp+0x7C], 0x0D
    if (ua != 0) {  // 001634B2 jz 0x001634BD
        Push(c, c.eax);  // 001634B4 push eax
        CallAt(c, 0x002F5E10, 0x001634BA);  // 001634B5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001634BA add esp, 0x04
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 001634BD mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x3Cu);  // 001634C3 mov eax, [esp+0x3C]
    if (ua == 0) goto loc_0016388E;  // 001634C7 jz 0x0016388E
    if (c.eax == 0) goto loc_00163523;  // 001634CF jz 0x00163523
    c.eax = 0u;  // 001634D1 xor eax, eax
    c.esi = 0u;  // 001634D3 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 001634D7 setnle al
    if (c.eax == 0) goto loc_00163523;  // 001634DC jz 0x00163523
    c.ebp = 0x36B1A5u;  // 001634DE mov ebp, 0x36B1A5
loc_001634E3:
    if (c.esi >= c.ebx) {  // 001634E5 jb 0x001634FC
        c.eax = c.esi + 0x1u;  // 001634E7 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001634EA lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001634ED push ecx
        Push(c, c.eax);  // 001634EE push eax
        c.ecx = c.esp + 0x40u;  // 001634EF lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001634F8);  // 001634F3 call 0x00015A90
        c.ebx = R32(c.esp + 0x40u);  // 001634F8 mov ebx, [esp+0x40]
    }
    c.edx = R32(c.esp + 0x38u);  // 001634FC mov edx, [esp+0x38]
    c.ecx = c.edx + c.esi * 4;  // 00163500 lea ecx, [edx+esi*4]
    Push(c, c.ebp);  // 00163503 push ebp
    Push(c, c.ecx);  // 00163504 push ecx
    c.ecx = R32(c.ecx);  // 00163505 mov ecx, [ecx]
    c.eax = c.esp;  // 00163507 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00163509 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0016350D mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x00163514);  // 0016350F call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00163514 add esp, 0x08
    c.esi = c.esi + 1u;  // 00163517 inc esi
    c.eax = 0u;  // 00163518 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0016351C setl al
    if (c.eax != 0) goto loc_001634E3;  // 00163521 jnz 0x001634E3
loc_00163523:
    c.esi = R32(0x922EE0u);  // 00163523 mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x550u);  // 00163529 mov eax, [esi+0x550]
    c.esi = c.esi + 0x548u;  // 0016352F add esi, 0x548
    if (c.edi >= c.eax) {  // 00163537 jb 0x00163548
        c.edx = c.edi + 0x4u;  // 00163539 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0016353C push edx
        c.eax = c.edi + 0x1u;  // 0016353D lea eax, [edi+0x01]
        Push(c, c.eax);  // 00163540 push eax
        c.ecx = c.esi;  // 00163541 mov ecx, esi
        CallAt(c, 0x0017BAA0, 0x00163548);  // 00163543 call 0x0017BAA0
    }
    c.eax = R32(c.esi);  // 00163548 mov eax, [esi]
    SetLow8(c.ecx, uint32_t(R8(c.eax + c.edi * 1)));  // 0016354A mov cl, byte ptr [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0016354D add eax, edi
    if ((c.ecx & 0xFF) != 0) {  // 00163551 jz 0x0016356D
        Push(c, 0x8252E8u);  // 00163553 push 0x8252E8
        c.ecx = c.esp + 0x1Cu;  // 00163558 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011DD20, 0x00163561);  // 0016355C call 0x0011DD20
        c.esi = R32(c.esp + 0x84u);  // 00163561 mov esi, [esp+0x84]
        goto loc_00163628;  // 00163568 jmp 0x00163628
    }
    c.esi = R32(0x922EE0u);  // 0016356D mov esi, [0x00922EE0]
    c.eax = R32(c.esi + 0x2DCu);  // 00163573 mov eax, [esi+0x2DC]
    c.esi = c.esi + 0x2D4u;  // 00163579 add esi, 0x2D4
    if (c.edi >= c.eax) {  // 00163581 jb 0x00163592
        c.ecx = c.edi + 0x4u;  // 00163583 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 00163586 push ecx
        c.edx = c.edi + 0x1u;  // 00163587 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0016358A push edx
        c.ecx = c.esi;  // 0016358B mov ecx, esi
        CallAt(c, 0x0017B9A0, 0x00163592);  // 0016358D call 0x0017B9A0
    }
    c.eax = R32(c.esi);  // 00163592 mov eax, [esi]
    c.ebx = c.edi * 4;  // 00163594 lea ebx, [edi*4]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0016359B mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0016359E add eax, ebx
    if (c.ecx == 0) {  // 001635A2 jnz 0x001635E8
        c.esi = R32(0x922EE0u);  // 001635A4 mov esi, [0x00922EE0]
        c.eax = R32(c.esi + 0x2DCu);  // 001635AA mov eax, [esi+0x2DC]
        c.esi = c.esi + 0x2D4u;  // 001635B0 add esi, 0x2D4
        if (c.edi >= c.eax) {  // 001635B8 jb 0x001635C7
            c.eax = c.edi + 0x4u;  // 001635BA lea eax, [edi+0x04]
            Push(c, c.eax);  // 001635BD push eax
            c.edi = c.edi + 1u;  // 001635BE inc edi
            Push(c, c.edi);  // 001635BF push edi
            c.ecx = c.esi;  // 001635C0 mov ecx, esi
            CallAt(c, 0x0017B9A0, 0x001635C7);  // 001635C2 call 0x0017B9A0
        }
        c.eax = R32(c.esi);  // 001635C7 mov eax, [esi]
        c.eax = c.eax + c.ebx;  // 001635C9 add eax, ebx
        Push(c, 0x8252E0u);  // 001635CB push 0x8252E0
        c.ecx = c.esp + 0x1Cu;  // 001635D0 lea ecx, [esp+0x1C]
        W32(c.eax, 0x1u);  // 001635D4 mov dword ptr [eax], 0x01
        CallAt(c, 0x0011DD20, 0x001635DF);  // 001635DA call 0x0011DD20
        c.esi = R32(c.esp + 0x84u);  // 001635DF mov esi, [esp+0x84]
        goto loc_00163628;  // 001635E6 jmp 0x00163628
    }
    Push(c, 0x10u);  // 001635E8 push 0x10
    CallAt(c, R32(0x922928u), 0x001635F0);  // 001635EA call [0x00922928]
    c.esi = R32(c.esp + 0x88u);  // 001635F0 mov esi, [esp+0x88]
    c.esp = c.esp + 0x4u;  // 001635F7 add esp, 0x04
    if (c.eax != 0) {  // 001635FC jz 0x00163613
        W32(c.eax, 0x7F4A1Cu);  // 001635FE mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x14BDF0u);  // 00163604 mov dword ptr [eax+0x04], 0x14BDF0
        W32(c.eax + 0x8u, c.esi);  // 0016360B mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 0016360E mov [eax+0x0C], edi
        goto loc_00163615;  // 00163611 jmp 0x00163615
    }
    c.eax = 0u;  // 00163613 xor eax, eax
loc_00163615:
    Push(c, 0x0u);  // 00163615 push 0x00
    Push(c, c.eax);  // 00163617 push eax
    Push(c, c.esi);  // 00163618 push esi
    Push(c, 0x0u);  // 00163619 push 0x00
    Push(c, 0x0u);  // 0016361B push 0x00
    Push(c, 0x0u);  // 0016361D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00163625);  // 0016361F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00163625 add esp, 0x18
loc_00163628:
    Push(c, 0x824C90u);  // 00163628 push 0x824C90
    Push(c, c.ecx);  // 0016362D push ecx
    c.eax = c.esp;  // 0016362E mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00163630 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 00163634 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0016363B);  // 00163636 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0016363B add esp, 0x08
    Push(c, 0x82C09Cu);  // 0016363E push 0x82C09C
    c.ecx = c.esp + 0x1Cu;  // 00163643 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011DD20, 0x0016364C);  // 00163647 call 0x0011DD20
    c.ecx = c.esp + 0x28u;  // 0016364C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00163650 push ecx
    c.ecx = c.esp + 0x88u;  // 00163651 lea ecx, [esp+0x88]
    CallAt(c, 0x0011A0D0, 0x0016365D);  // 00163658 call 0x0011A0D0
    c.ebx = R32(c.esp + 0x20u);  // 0016365D mov ebx, [esp+0x20]
    c.ecx = R32(c.eax);  // 00163661 mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 00163663 or ebx, 0x01
    ua = c.ecx;
    W8(c.esp + 0x7Cu, uint8_t(0xFu));  // 00163668 mov byte ptr [esp+0x7C], 0x0F
    W32(c.esp + 0x20u, c.ebx);  // 0016366D mov [esp+0x20], ebx
    if (ua != 0) {  // 00163671 jz 0x001636AD
        c.edx = c.esp + 0x2Cu;  // 00163673 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00163677 push edx
        c.ecx = c.esp + 0x88u;  // 00163678 lea ecx, [esp+0x88]
        CallAt(c, 0x0011A0D0, 0x00163684);  // 0016367F call 0x0011A0D0
        Push(c, 0x825378u);  // 00163684 push 0x825378
        c.ebx = c.ebx | 0x2u;  // 00163689 or ebx, 0x02
        Push(c, c.eax);  // 0016368C push eax
        W32(c.esp + 0x84u, 0x10u);  // 0016368D mov dword ptr [esp+0x84], 0x10
        W32(c.esp + 0x28u, c.ebx);  // 00163698 mov [esp+0x28], ebx
        CallAt(c, 0x0011D7C0, 0x001636A1);  // 0016369C call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001636A1 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 001636A6 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_001636B2;  // 001636AB jnz 0x001636B2
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 001636AD mov byte ptr [esp+0x13], 0x00
loc_001636B2:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x7Cu, 0xFu);  // 001636B5 mov dword ptr [esp+0x7C], 0x0F
    if ((ua & ub) != 0) {  // 001636BD jz 0x001636CF
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 001636BF and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x2Cu;  // 001636C2 lea ecx, [esp+0x2C]
        W32(c.esp + 0x20u, c.ebx);  // 001636C6 mov [esp+0x20], ebx
        CallAt(c, 0x0011D640, 0x001636CF);  // 001636CA call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x7Cu, 0xDu);  // 001636D2 mov dword ptr [esp+0x7C], 0x0D
    if ((ua & ub) != 0) {  // 001636DA jz 0x001636EC
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 001636DC and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x28u;  // 001636DF lea ecx, [esp+0x28]
        W32(c.esp + 0x20u, c.ebx);  // 001636E3 mov [esp+0x20], ebx
        CallAt(c, 0x0011D640, 0x001636EC);  // 001636E7 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 001636EC mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    Push(c, 0x82C09Cu);  // 001636F2 push 0x82C09C
    if (ua != 0) {  // 001636F7 jz 0x00163745
        c.eax = c.esp + 0x1Cu;  // 001636F9 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 001636FD push eax
        CallAt(c, 0x0011D7C0, 0x00163703);  // 001636FE call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00163703 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_00163760;  // 00163708 jz 0x00163760
        Push(c, 0x82536Cu);  // 0016370A push 0x82536C
        c.ecx = c.esp + 0x18u;  // 0016370F lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00163718);  // 00163713 call 0x0011EB50
        Push(c, 0x0u);  // 00163718 push 0x00
        Push(c, 0x0u);  // 0016371A push 0x00
        Push(c, 0x0u);  // 0016371C push 0x00
        c.ecx = c.esp + 0x20u;  // 0016371E lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00163722 push ecx
        Push(c, c.esi);  // 00163723 push esi
        W8(c.esp + 0x90u, uint8_t(0x11u));  // 00163724 mov byte ptr [esp+0x90], 0x11
        CallAt(c, R32(0x9221DCu), 0x00163732);  // 0016372C call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 00163732 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 00163735 lea ecx, [esp+0x14]
        W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 00163739 mov byte ptr [esp+0x7C], 0x0D
        CallAt(c, 0x0011D640, 0x00163743);  // 0016373E call 0x0011D640
        goto loc_00163760;  // 00163743 jmp 0x00163760
    }
    c.edx = c.esp + 0x1Cu;  // 00163745 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00163749 push edx
    CallAt(c, 0x0011D7C0, 0x0016374F);  // 0016374A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016374F add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00163760;  // 00163754 jz 0x00163760
    Push(c, c.esi);  // 00163756 push esi
    CallAt(c, R32(0x9228D4u), 0x0016375D);  // 00163757 call [0x009228D4]
    c.esp = c.esp + 0x4u;  // 0016375D add esp, 0x04
loc_00163760:
    c.eax = R32(c.esp + 0x3Cu);  // 00163760 mov eax, [esp+0x3C]
    if (c.eax == 0) goto loc_0016382B;  // 00163766 jz 0x0016382B
    c.edx = R32(c.esp + 0x40u);  // 0016376C mov edx, [esp+0x40]
    c.eax = 0u;  // 00163770 xor eax, eax
    c.edi = 0u;  // 00163772 xor edi, edi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00163776 setnle al
    if (c.eax == 0) goto loc_0016382B;  // 0016377B jz 0x0016382B
loc_00163781:
    if (c.edi < R32(c.esp + 0x40u)) {  // 00163785 jnb 0x00163790
        c.eax = R32(c.esp + 0x38u);  // 00163787 mov eax, [esp+0x38]
        c.eax = c.eax + c.edi * 4;  // 0016378B lea eax, [eax+edi*4]
        goto loc_001637A8;  // 0016378E jmp 0x001637A8
    }
    c.eax = c.edi + 0x1u;  // 00163790 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 00163793 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00163796 push ecx
    Push(c, c.eax);  // 00163797 push eax
    c.ecx = c.esp + 0x40u;  // 00163798 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x001637A1);  // 0016379C call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 001637A1 mov edx, [esp+0x38]
    c.eax = c.edx + c.edi * 4;  // 001637A5 lea eax, [edx+edi*4]
loc_001637A8:
    c.ebp = R32(c.eax);  // 001637A8 mov ebp, [eax]
    Push(c, 0x18u);  // 001637AA push 0x18
    CallAt(c, R32(0x922928u), 0x001637B2);  // 001637AC call [0x00922928]
    c.esi = c.eax;  // 001637B2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001637B4 add esp, 0x04
    W32(c.esp + 0x30u, c.esi);  // 001637B7 mov [esp+0x30], esi
    if (c.esi != 0) {  // 001637BD jz 0x001637FA
        c.eax = R32(c.esp + 0x84u);  // 001637BF mov eax, [esp+0x84]
        c.ecx = R32(c.esp + 0x88u);  // 001637C6 mov ecx, [esp+0x88]
        W32(c.esi, 0x7FFB0Cu);  // 001637CD mov dword ptr [esi], 0x7FFB0C
        W32(c.esi + 0x4u, 0x143CB0u);  // 001637D3 mov dword ptr [esi+0x04], 0x143CB0
        W32(c.esi + 0x8u, c.ebp);  // 001637DA mov [esi+0x08], ebp
        W32(c.esi + 0xCu, c.eax);  // 001637DD mov [esi+0x0C], eax
        c.edx = c.esp + 0x18u;  // 001637E0 lea edx, [esp+0x18]
        W32(c.esi + 0x10u, c.ecx);  // 001637E4 mov [esi+0x10], ecx
        Push(c, c.edx);  // 001637E7 push edx
        c.ecx = c.esi + 0x14u;  // 001637E8 lea ecx, [esi+0x14]
        W8(c.esp + 0x80u, uint8_t(0x13u));  // 001637EB mov byte ptr [esp+0x80], 0x13
        CallAt(c, 0x0011D5E0, 0x001637F8);  // 001637F3 call 0x0011D5E0
        goto loc_001637FC;  // 001637F8 jmp 0x001637FC
    }
    c.esi = 0u;  // 001637FA xor esi, esi
loc_001637FC:
    Push(c, 0x0u);  // 001637FC push 0x00
    Push(c, c.esi);  // 001637FE push esi
    Push(c, c.ebp);  // 001637FF push ebp
    Push(c, 0x0u);  // 00163800 push 0x00
    Push(c, 0x0u);  // 00163802 push 0x00
    Push(c, 0x0u);  // 00163804 push 0x00
    W8(c.esp + 0x94u, uint8_t(0xDu));  // 00163806 mov byte ptr [esp+0x94], 0x0D
    CallAt(c, R32(0x92216Cu), 0x00163814);  // 0016380E call [0x0092216C]
    c.edx = R32(c.esp + 0x58u);  // 00163814 mov edx, [esp+0x58]
    c.esp = c.esp + 0x18u;  // 00163818 add esp, 0x18
    c.edi = c.edi + 1u;  // 0016381B inc edi
    c.eax = 0u;  // 0016381C xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 00163820 setl al
    if (c.eax != 0) goto loc_00163781;  // 00163825 jnz 0x00163781
loc_0016382B:
    Push(c, 0x824A44u);  // 0016382B push 0x824A44
    c.ecx = c.esp + 0x28u;  // 00163830 lea ecx, [esp+0x28]
    CallAt(c, 0x0011DD20, 0x00163839);  // 00163834 call 0x0011DD20
    c.eax = R32(c.esp + 0x88u);  // 00163839 mov eax, [esp+0x88]
    Push(c, c.eax);  // 00163840 push eax
    c.ecx = c.esp + 0x28u;  // 00163841 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EC30, 0x0016384A);  // 00163845 call 0x0011EC30
    c.eax = R32(0x922EE0u);  // 0016384A mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00163851 jz 0x00163858
        c.esi = c.eax + 0x4u;  // 00163853 lea esi, [eax+0x04]
        goto loc_0016385A;  // 00163856 jmp 0x0016385A
    }
    c.esi = 0u;  // 00163858 xor esi, esi
loc_0016385A:
    c.ecx = c.esp + 0x24u;  // 0016385A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0016385E push ecx
    c.edx = c.esp + 0x38u;  // 0016385F lea edx, [esp+0x38]
    Push(c, c.edx);  // 00163863 push edx
    CallAt(c, 0x0011D8B0, 0x00163869);  // 00163864 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00163869 mov eax, [eax]
    c.esp = c.esp + 0x8u;  // 0016386B add esp, 0x08
    Push(c, c.eax);  // 0016386E push eax
    Push(c, c.ecx);  // 0016386F push ecx
    c.ecx = R32(c.esi);  // 00163870 mov ecx, [esi]
    c.eax = c.esp;  // 00163872 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00163874 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 00163878 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0016387F);  // 0016387A call 0x0011E570
    c.edi = R32(c.esp + 0x90u);  // 0016387F mov edi, [esp+0x90]
    c.esp = c.esp + 0x8u;  // 00163886 add esp, 0x08
    goto loc_0016341F;  // 00163889 jmp 0x0016341F
loc_0016388E:
    if (c.eax == 0) goto loc_001638DD;  // 00163890 jz 0x001638DD
    c.eax = 0u;  // 00163892 xor eax, eax
    c.esi = 0u;  // 00163894 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 00163898 setnle al
    if (c.eax == 0) goto loc_001638DD;  // 0016389D jz 0x001638DD
    c.ebp = 0x7151174u;  // 0016389F mov ebp, 0x7151174
    f_1638A6 = c.esi < c.ebx;  // 001638A4 cmp esi, ebx (the flags 001638A6 uses)
loc_001638A6:
    if (!(f_1638A6)) {  // 001638A6 jb 0x001638BD
        c.eax = c.esi + 0x1u;  // 001638A8 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 001638AB lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 001638AE push ecx
        Push(c, c.eax);  // 001638AF push eax
        c.ecx = c.esp + 0x40u;  // 001638B0 lea ecx, [esp+0x40]
        CallAt(c, 0x00015A90, 0x001638B9);  // 001638B4 call 0x00015A90
        c.ebx = R32(c.esp + 0x40u);  // 001638B9 mov ebx, [esp+0x40]
    }
    c.edx = R32(c.esp + 0x38u);  // 001638BD mov edx, [esp+0x38]
    c.ecx = c.edx + c.esi * 4;  // 001638C1 lea ecx, [edx+esi*4]
    Push(c, c.ebp);  // 001638C4 push ebp
    Push(c, c.ecx);  // 001638C5 push ecx
    c.ecx = R32(c.ecx);  // 001638C6 mov ecx, [ecx]
    c.eax = c.esp;  // 001638C8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001638CA mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 001638CE mov [eax], ecx
    CallAt(c, 0x001AD3F0, 0x001638D5);  // 001638D0 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 001638D5 add esp, 0x08
    c.esi = c.esi + 1u;  // 001638D8 inc esi
    f_1638A6 = c.esi < c.ebx;  // 001638D9 cmp esi, ebx (the flags 001638A6 uses)
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_001638A6;  // 001638DB jl 0x001638A6
loc_001638DD:
    Push(c, 0x3F800000u);  // 001638DD push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x001638E7);  // 001638E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001638E7 add esp, 0x04
    goto loc_00163423;  // 001638EA jmp 0x00163423
loc_001638EF:
    c.ecx = c.esp + 0x24u;  // 001638EF lea ecx, [esp+0x24]
    W8(c.esp + 0x7Cu, uint8_t(0xCu));  // 001638F3 mov byte ptr [esp+0x7C], 0x0C
    CallAt(c, 0x0011D640, 0x001638FD);  // 001638F8 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 001638FD lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x6u));  // 00163901 mov byte ptr [esp+0x7C], 0x06
    CallAt(c, 0x0011D640, 0x0016390B);  // 00163906 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 0016390B mov eax, [esp+0x38]
    ua = c.eax;
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 00163911 mov byte ptr [esp+0x7C], 0x03
    if (ua == 0) goto loc_00163921;  // 00163916 jz 0x00163921
    Push(c, c.eax);  // 00163918 push eax
loc_00163919:
    CallAt(c, 0x002F5E10, 0x0016391E);  // 00163919 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0016391E add esp, 0x04
loc_00163921:
    c.eax = R32(c.esp + 0x50u);  // 00163921 mov eax, [esp+0x50]
    ua = c.eax;
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 00163927 mov byte ptr [esp+0x7C], 0x01
    if (ua != 0) {  // 0016392C jz 0x00163937
        Push(c, c.eax);  // 0016392E push eax
        CallAt(c, 0x002F5E10, 0x00163934);  // 0016392F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00163934 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x44u);  // 00163937 mov eax, [esp+0x44]
    ua = c.eax;
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0016393D mov byte ptr [esp+0x7C], 0x00
    if (ua != 0) {  // 00163942 jz 0x0016394D
        Push(c, c.eax);  // 00163944 push eax
        CallAt(c, 0x002F5E10, 0x0016394A);  // 00163945 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0016394A add esp, 0x04
    }
    c.ecx = c.esp + 0x1Cu;  // 0016394D lea ecx, [esp+0x1C]
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 00163951 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016395E);  // 00163959 call 0x0011D640
    c.ecx = R32(c.esp + 0x74u);  // 0016395E mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 00163962 pop edi
    c.esi = Pop(c);  // 00163963 pop esi
    c.ebp = Pop(c);  // 00163964 pop ebp
    W32(c.fs_base, c.ecx);  // 00163965 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016396C pop ebx
    c.esp = c.esp + 0x70u;  // 0016396D add esp, 0x70
    return Ret(c);  // 00163970 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00136C80) { decomp::BroScr_FlakFindTargets(ctx); }
DECOMP_FUNC(0013C810) { decomp::BroScr_FlakDeathTrigger(ctx); }
DECOMP_FUNC(00143CB0) { decomp::BroScr_FlakCrewAnim(ctx); }
DECOMP_FUNC(001441C0) { decomp::BroScr_FlakCrewAnims(ctx); }
DECOMP_FUNC(00158420) { decomp::BroScr_FlakGunnerRespawnLoop(ctx); }
DECOMP_FUNC(00159E40) { decomp::BroScr_FlakAutomatedThink(ctx); }
DECOMP_FUNC(0015E7F0) { decomp::BroScr_SetupFlak88s(ctx); }
DECOMP_FUNC(00160D40) { decomp::BroScr_FlakPanzerThink(ctx); }
DECOMP_FUNC(00162960) { decomp::BroScr_Flak88Think(ctx); }
