// script / g_script, agent 1 round 91: threads of the common scripts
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

// BroScr_ThrowGrenadeAtTarget_2 (00125290): (an AI, a target place) a scripted grenade throw: the start velocity worked out from the distance and g_gravity, the AI's grenadeattack animation played turned toward the target, the hand's offset from tag_weapon_left and Bip01 R Hand taken, and at the note the grenade thrown from the hand (Scr_ActorMagicGrenade, or its default form)
void BroScr_ThrowGrenadeAtTarget_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00125290 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00125296 push 0xFFFFFFFF
    Push(c, 0x36B4E2u);  // 00125298 push 0x36B4E2
    Push(c, c.eax);  // 0012529D push eax
    W32(c.fs_base, c.esp);  // 0012529E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 001252A5 sub esp, 0x40
    Push(c, c.esi);  // 001252A8 push esi
    c.esi = R32(c.esp + 0x54u);  // 001252A9 mov esi, [esp+0x54]
    Push(c, c.edi);  // 001252AD push edi
    Push(c, 0x6730AE8u);  // 001252AE push 0x6730AE8
    Push(c, c.esi);  // 001252B3 push esi
    CallAt(c, R32(0x922188u), 0x001252BA);  // 001252B4 call [0x00922188]
    LoadSS(c, 0, R32(0x922EB8u));  // 001252BA movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 001252C2 movss xmm1, dword ptr [esp+0x78]
    c.esp = c.esp + 0x8u;  // 001252C8 add esp, 0x08
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001252CE lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012531F;  // 001252D2 jp 0x0012531F
    LoadSS(c, 1, R32(c.esp + 0x74u));  // 001252D4 movss xmm1, dword ptr [esp+0x74]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001252DD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012531F;  // 001252E1 jp 0x0012531F
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 001252E3 movss xmm1, dword ptr [esp+0x78]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001252EC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0012531F;  // 001252F0 jp 0x0012531F
    c.xmm[0] = X86Xmm{};  // 001252F2 xorps xmm0, xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 001252F5 movss [esp+0x0C], xmm0
    c.eax = R32(c.esp + 0xCu);  // 001252FB mov eax, [esp+0x0C]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 001252FF movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00125305 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00125309 movss [esp+0x14], xmm0
    c.edx = R32(c.esp + 0x14u);  // 0012530F mov edx, [esp+0x14]
    W32(c.esp + 0x70u, c.eax);  // 00125313 mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.ecx);  // 00125317 mov [esp+0x74], ecx
    W32(c.esp + 0x78u, c.edx);  // 0012531B mov [esp+0x78], edx
loc_0012531F:
    c.eax = R32(c.esp + 0x80u);  // 0012531F mov eax, [esp+0x80]
    W32(c.esp + 0x8u, c.eax);  // 00125326 mov [esp+0x08], eax
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 0012532A movss xmm0, dword ptr [esp+0x08]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00125337 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0012533B jp 0x00125349
        c.xmm[0] = X86Xmm{};  // 0012533D xorps xmm0, xmm0
        W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00125340 movss [esp+0x80], xmm0
    }
    c.ecx = c.esp + 0x3Cu;  // 00125349 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 0012534D push esi
    Push(c, c.ecx);  // 0012534E push ecx
    CallAt(c, R32(0x922B20u), 0x00125355);  // 0012534F call [0x00922B20]
    c.edx = R32(c.eax);  // 00125355 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00125357 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0012535A movss xmm0, dword ptr [esp+0x6C]
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 00125360 movss xmm1, dword ptr [esp+0x68]
    LoadSS(c, 2, R32(c.esp + 0x64u));  // 00125366 movss xmm2, dword ptr [esp+0x64]
    W32(c.esp + 0x14u, c.edx);  // 0012536C mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x8u);  // 00125370 mov edx, [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x14u);  // 00125373 subss xmm2, [esp+0x14]
    W32(c.esp + 0x18u, c.ecx);  // 00125379 mov [esp+0x18], ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x18u);  // 0012537D subss xmm1, [esp+0x18]
    W32(c.esp + 0x1Cu, c.edx);  // 00125383 mov [esp+0x1C], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 00125387 subss xmm0, [esp+0x1C]
    c.eax = c.esp + 0x38u;  // 0012538D lea eax, [esp+0x38]
    Push(c, c.eax);  // 00125391 push eax
    c.ecx = c.esp + 0x18u;  // 00125392 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00125396 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0012539C movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 001253A4 push ecx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 001253A5 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 001253AB movss [esp+0x44], xmm1
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 001253B1 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 001253B7 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001253BD movss [esp+0x24], xmm0
    CallAt(c, R32(0x922284u), 0x001253C9);  // 001253C3 call [0x00922284]
    c.edx = R32(c.esp + 0x1Cu);  // 001253C9 mov edx, [esp+0x1C]
    c.eax = R32(c.esp + 0x20u);  // 001253CD mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 001253D1 mov ecx, [esp+0x24]
    Push(c, 0x83365Cu);  // 001253D5 push 0x83365C
    W32(c.esp + 0x44u, c.edx);  // 001253DA mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 001253DE mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 001253E2 mov [esp+0x4C], ecx
    CallAt(c, R32(0x9222DCu), 0x001253EC);  // 001253E6 call [0x009222DC]
    c.edx = c.esp + 0x50u;  // 001253EC lea edx, [esp+0x50]
    c.eax = 0u - c.eax;  // 001253F0 neg eax
    Push(c, c.esi);  // 001253F2 push esi
    Push(c, c.edx);  // 001253F3 push edx
    c.edi = c.eax;  // 001253F4 mov edi, eax
    CallAt(c, R32(0x922B20u), 0x001253FC);  // 001253F6 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001253FC mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001253FE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00125401 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 00125404 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00125408 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x8Cu));  // 0012540E addss xmm0, [esp+0x8C]
    c.ecx = R32(c.esp + 0x84u);  // 00125417 mov ecx, [esp+0x84]
    W32(c.esp + 0x30u, c.eax);  // 0012541E mov [esp+0x30], eax
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00125422 movss xmm1, dword ptr [esp+0x30]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x94u));  // 00125428 addss xmm1, [esp+0x94]
    c.esp = c.esp + 0x1Cu;  // 00125431 add esp, 0x1C
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 00125434 movss [esp+0x20], xmm1
    W32(c.esp + 0x70u, c.ecx);  // 0012543A mov [esp+0x70], ecx
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 0012543E movss xmm1, dword ptr [esp+0x70]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x922EACu)));  // 0012544B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x10u, c.edx);  // 0012544F mov [esp+0x10], edx
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 00125453 movss xmm2, dword ptr [esp+0x10]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x74u));  // 00125459 addss xmm2, [esp+0x74]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0012545F movss [esp+0x18], xmm0
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00125465 movss [esp+0x1C], xmm2
    if (!EvenParity(ua & ub)) {  // 0012546B jp 0x00125494
        c.ecx = c.esp + 0x5Cu;  // 0012546D lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 00125471 push ecx
        c.edx = c.esp + 0x1Cu;  // 00125472 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00125476 push edx
        CallAt(c, R32(0x922268u), 0x0012547D);  // 00125477 call [0x00922268]
        { uint32_t ea = (uint32_t)(0x83F07Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0012547D fmul [0x0083F07C]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00125483 movss xmm0, dword ptr [esp+0x20]
        c.esp = c.esp + 0x8u;  // 00125489 add esp, 0x08
        FstpF(c, c.esp + 0x68u);  // 0012548C fstp [esp+0x68]
        c.ecx = R32(c.esp + 0x68u);  // 00125490 mov ecx, [esp+0x68]
    }
    LoadSS(c, 3, R32(c.esp + 0x5Cu));  // 00125494 movss xmm3, dword ptr [esp+0x5C]
    LoadSS(c, 1, R32(c.esp + 0x64u));  // 0012549A movss xmm1, dword ptr [esp+0x64]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 001254A0 subss xmm1, [esp+0x20]
    LoadSS(c, 2, R32(c.esp + 0x60u));  // 001254A6 movss xmm2, dword ptr [esp+0x60]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 001254AC subss xmm2, [esp+0x1C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[0].f[0];  // 001254B2 subss xmm3, xmm0
    W32(c.esp + 0x70u, c.ecx);  // 001254B6 mov [esp+0x70], ecx
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 001254BA movss xmm0, dword ptr [esp+0x70]
    W32(c.esp + 0x8u, c.ecx);  // 001254C0 mov [esp+0x08], ecx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 001254C4 mulss xmm0, [esp+0x08]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 001254CA movss [esp+0x70], xmm0
    c.eax = R32(c.esp + 0x70u);  // 001254D0 mov eax, [esp+0x70]
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 001254D4 cvtsi2ss xmm0, edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 001254D8 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 001254E0 movss [esp+0x08], xmm0
    c.ecx = R32(c.esp + 0x8u);  // 001254E6 mov ecx, [esp+0x08]
    LoadSS(c, 0, R32(0x83EB20u));  // 001254EA movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x68u);  // 001254F2 divss xmm0, [esp+0x68]
    W32(c.esp + 0x70u, c.eax);  // 001254F8 mov [esp+0x70], eax
    LoadSS(c, 4, R32(c.esp + 0x70u));  // 001254FC movss xmm4, dword ptr [esp+0x70]
    W32(c.esp + 0x8u, c.ecx);  // 00125502 mov [esp+0x08], ecx
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x8u));  // 00125506 mulss xmm4, [esp+0x08]
    Push(c, c.ecx);  // 0012550C push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 0012550D subss xmm1, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00125511 mulss xmm1, xmm0
    c.xmm[4] = c.xmm[0];  // 00125515 movaps xmm4, xmm0
    c.ecx = c.esp;  // 00125518 mov ecx, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0012551A mov [esp+0x6C], esp
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0012551E mulss xmm4, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00125522 mulss xmm0, xmm3
    Push(c, 0x8244E4u);  // 00125526 push 0x8244E4
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0012552B movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[4].u[0]);  // 00125531 movss [esp+0x30], xmm4
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00125537 movss [esp+0x34], xmm1
    CallAt(c, 0x0011EB50, 0x00125542);  // 0012553D call 0x0011EB50
    Push(c, c.ecx);  // 00125542 push ecx
    c.eax = c.esp;  // 00125543 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 00125545 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 00125549 mov [eax], esi
    CallAt(c, 0x001C70A0, 0x00125550);  // 0012554B call 0x001C70A0
    c.edx = R32(c.esp + 0x88u);  // 00125550 mov edx, [esp+0x88]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00125557 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[1] = X86Xmm{};  // 0012555D xorps xmm1, xmm1
    c.eax = c.esp + 0x44u;  // 00125560 lea eax, [esp+0x44]
    W32(c.esp + 0x70u, c.edx);  // 00125564 mov [esp+0x70], edx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 00125568 addss xmm0, [esp+0x70]
    Push(c, c.esi);  // 0012556E push esi
    Push(c, c.eax);  // 0012556F push eax
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 00125570 movss [esp+0x80], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00125579 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[1].u[0]);  // 00125582 movss [esp+0x88], xmm1
    CallAt(c, R32(0x922B20u), 0x00125591);  // 0012558B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00125591 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00125593 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00125597 mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x7Cu);  // 0012559A mov ecx, [esp+0x7C]
    W32(c.esp + 0x44u, c.edx);  // 0012559E mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 001255A2 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 001255A5 push ecx
    c.edx = c.esp + 0x84u;  // 001255A6 lea edx, [esp+0x84]
    Push(c, c.edx);  // 001255AD push edx
    W32(c.esp + 0x50u, c.eax);  // 001255AE mov [esp+0x50], eax
    c.eax = c.esp + 0x48u;  // 001255B2 lea eax, [esp+0x48]
    Push(c, c.eax);  // 001255B6 push eax
    Push(c, 0x59414211u);  // 001255B7 push 0x59414211
    Push(c, c.esi);  // 001255BC push esi
    CallAt(c, R32(0x9224C0u), 0x001255C3);  // 001255BD call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 001255C3 add esp, 0x20
    c.eax = c.esp;  // 001255C6 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001255C8 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 001255CC mov [eax], esi
    CallAt(c, 0x001941E0, 0x001255D3);  // 001255CE call 0x001941E0
    W32(c.eax, 0x1u);  // 001255D3 mov dword ptr [eax], 0x01
    c.eax = c.esp;  // 001255D9 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001255DB mov [esp+0x6C], esp
    W32(c.eax, 0x0u);  // 001255DF mov dword ptr [eax], 0x00
    Push(c, c.ecx);  // 001255E5 push ecx
    c.eax = c.esp;  // 001255E6 mov eax, esp
    W32(c.eax, 0x0u);  // 001255E8 mov dword ptr [eax], 0x00
    W32(c.esp + 0x70u, c.esp);  // 001255EE mov [esp+0x70], esp
    c.eax = 0x32AA25u;  // 001255F2 mov eax, 0x32AA25
    Push(c, c.eax);  // 001255F7 push eax
    c.ecx = 0x59414211u;  // 001255F8 mov ecx, 0x59414211
    Push(c, c.ecx);  // 001255FD push ecx
    Push(c, c.ecx);  // 001255FE push ecx
    c.eax = c.esp;  // 001255FF mov eax, esp
    W32(c.esp + 0x7Cu, c.esp);  // 00125601 mov [esp+0x7C], esp
    W32(c.eax, c.esi);  // 00125605 mov [eax], esi
    CallAt(c, 0x0011E650, 0x0012560C);  // 00125607 call 0x0011E650
    c.eax = R32(c.esp + 0x98u);  // 0012560C mov eax, [esp+0x98]
    c.ecx = R32(0x922EB4u);  // 00125613 mov ecx, [0x00922EB4]
    c.esp = c.esp + 0x14u;  // 00125619 add esp, 0x14
    if (c.eax == c.ecx) goto loc_00125701;  // 0012561E jz 0x00125701
    if (c.eax == 0x7151174u) goto loc_00125701;  // 00125629 jz 0x00125701
    if (c.eax != 0x3798B4u) goto loc_00125834;  // 00125634 jnz 0x00125834
    c.edi = R32(c.esp + 0x7Cu);  // 0012563A mov edi, [esp+0x7C]
    W32(c.esp + 0x68u, c.edi);  // 0012563E mov [esp+0x68], edi
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 00125642 movss xmm0, dword ptr [esp+0x68]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0012564F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001256CC;  // 00125653 jnp 0x001256CC
    c.xmm[0] = X86Xmm{};  // 00125655 xorps xmm0, xmm0
    W32(c.esp + 0x68u, c.edi);  // 00125658 mov [esp+0x68], edi
    if (c.xmm[0].f[0] > F(c.esp + 0x68u)) {  // 00125661 jbe 0x0012566A
        c.eax = 0x1u;  // 00125663 mov eax, 0x01
        goto loc_0012566C;  // 00125668 jmp 0x0012566C
    }
    c.eax = 0u;  // 0012566A xor eax, eax
loc_0012566C:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0012566C cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00125673 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001256CC;  // 00125677 jp 0x001256CC
    W32(c.esp + 0x68u, c.edi);  // 00125679 mov [esp+0x68], edi
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 0012567D movss xmm1, dword ptr [esp+0x68]
    if (c.xmm[1].f[0] > F(0x83ECE8u)) {  // 0012568A jbe 0x00125693
        c.eax = 0x1u;  // 0012568C mov eax, 0x01
        goto loc_00125695;  // 00125691 jmp 0x00125695
    }
    c.eax = 0u;  // 00125693 xor eax, eax
loc_00125695:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00125695 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012569C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001256CC;  // 001256A0 jp 0x001256CC
    Push(c, 0x831E28u);  // 001256A2 push 0x831E28
    c.ecx = c.esp + 0x6Cu;  // 001256A7 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x001256B0);  // 001256AB call 0x0011EB50
    c.ecx = c.esp + 0x68u;  // 001256B0 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 001256B4 push ecx
    c.edx = c.esp + 0x5Cu;  // 001256B5 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 001256B9 push edx
    c.eax = c.esp + 0x78u;  // 001256BA lea eax, [esp+0x78]
    W32(c.esp + 0x58u, 0x3u);  // 001256BE mov dword ptr [esp+0x58], 0x03
    Push(c, c.eax);  // 001256C6 push eax
    goto loc_00125792;  // 001256C7 jmp 0x00125792
loc_001256CC:
    Push(c, 0x831E28u);  // 001256CC push 0x831E28
    c.ecx = c.esp + 0x6Cu;  // 001256D1 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x001256DA);  // 001256D5 call 0x0011EB50
    c.edx = c.esp + 0x68u;  // 001256DA lea edx, [esp+0x68]
    Push(c, c.edx);  // 001256DE push edx
    c.eax = c.esp + 0x5Cu;  // 001256DF lea eax, [esp+0x5C]
    Push(c, c.eax);  // 001256E3 push eax
    c.ecx = c.esp + 0x78u;  // 001256E4 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 001256E8 push ecx
    W32(c.esp + 0x5Cu, 0x2u);  // 001256E9 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011A4A0, 0x001256F6);  // 001256F1 call 0x0011A4A0
    c.edx = c.esp + 0x30u;  // 001256F6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 001256FA push edx
    Push(c, c.eax);  // 001256FB push eax
    goto loc_00125819;  // 001256FC jmp 0x00125819
loc_00125701:
    c.edi = R32(c.esp + 0x7Cu);  // 00125701 mov edi, [esp+0x7C]
    W32(c.esp + 0x68u, c.edi);  // 00125705 mov [esp+0x68], edi
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 00125709 movss xmm0, dword ptr [esp+0x68]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00125716 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001257AA;  // 0012571A jnp 0x001257AA
    c.xmm[0] = X86Xmm{};  // 00125720 xorps xmm0, xmm0
    W32(c.esp + 0x68u, c.edi);  // 00125723 mov [esp+0x68], edi
    if (c.xmm[0].f[0] > F(c.esp + 0x68u)) {  // 0012572C jbe 0x00125735
        c.eax = 0x1u;  // 0012572E mov eax, 0x01
        goto loc_00125737;  // 00125733 jmp 0x00125737
    }
    c.eax = 0u;  // 00125735 xor eax, eax
loc_00125737:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00125737 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0012573E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001257AA;  // 00125742 jp 0x001257AA
    W32(c.esp + 0x68u, c.edi);  // 00125744 mov [esp+0x68], edi
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 00125748 movss xmm1, dword ptr [esp+0x68]
    if (c.xmm[1].f[0] > F(0x83ECE8u)) {  // 00125755 jbe 0x0012575E
        c.eax = 0x1u;  // 00125757 mov eax, 0x01
        goto loc_00125760;  // 0012575C jmp 0x00125760
    }
    c.eax = 0u;  // 0012575E xor eax, eax
loc_00125760:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00125760 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00125767 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001257AA;  // 0012576B jp 0x001257AA
    Push(c, 0x83C66Cu);  // 0012576D push 0x83C66C
    c.ecx = c.esp + 0x6Cu;  // 00125772 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x0012577B);  // 00125776 call 0x0011EB50
    c.eax = c.esp + 0x68u;  // 0012577B lea eax, [esp+0x68]
    Push(c, c.eax);  // 0012577F push eax
    c.ecx = c.esp + 0x5Cu;  // 00125780 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00125784 push ecx
    c.edx = c.esp + 0x78u;  // 00125785 lea edx, [esp+0x78]
    W32(c.esp + 0x58u, 0x1u);  // 00125789 mov dword ptr [esp+0x58], 0x01
    Push(c, c.edx);  // 00125791 push edx
loc_00125792:
    CallAt(c, 0x0011A4A0, 0x00125797);  // 00125792 call 0x0011A4A0
    Push(c, c.edi);  // 00125797 push edi
    c.ecx = c.esp + 0x34u;  // 00125798 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0012579C push ecx
    Push(c, c.eax);  // 0012579D push eax
    Push(c, c.esi);  // 0012579E push esi
    CallAt(c, R32(0x92260Cu), 0x001257A5);  // 0012579F call [0x0092260C]
    c.esp = c.esp + 0x1Cu;  // 001257A5 add esp, 0x1C
    goto loc_00125823;  // 001257A8 jmp 0x00125823
loc_001257AA:
    Push(c, 0x83C66Cu);  // 001257AA push 0x83C66C
    c.ecx = c.esp + 0x6Cu;  // 001257AF lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x001257B8);  // 001257B3 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 001257B8 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x68u;  // 001257C0 lea edx, [esp+0x68]
    Push(c, c.edx);  // 001257C4 push edx
    c.eax = c.esp + 0x74u;  // 001257C5 lea eax, [esp+0x74]
    Push(c, c.eax);  // 001257C9 push eax
    Push(c, c.esi);  // 001257CA push esi
    W32(c.esp + 0x5Cu, 0x0u);  // 001257CB mov dword ptr [esp+0x5C], 0x00
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001257D3 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 001257D9 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 001257E2 movss [esp+0x84], xmm0
    CallAt(c, R32(0x92261Cu), 0x001257F1);  // 001257EB call [0x0092261C]
    c.ecx = R32(c.esp + 0x7Cu);  // 001257F1 mov ecx, [esp+0x7C]
    c.edx = R32(c.esp + 0x80u);  // 001257F5 mov edx, [esp+0x80]
    c.eax = R32(c.esp + 0x84u);  // 001257FC mov eax, [esp+0x84]
    W32(c.esp + 0x3Cu, c.ecx);  // 00125803 mov [esp+0x3C], ecx
    c.ecx = c.esp + 0x30u;  // 00125807 lea ecx, [esp+0x30]
    W32(c.esp + 0x40u, c.edx);  // 0012580B mov [esp+0x40], edx
    Push(c, c.ecx);  // 0012580F push ecx
    c.edx = c.esp + 0x40u;  // 00125810 lea edx, [esp+0x40]
    W32(c.esp + 0x48u, c.eax);  // 00125814 mov [esp+0x48], eax
    Push(c, c.edx);  // 00125818 push edx
loc_00125819:
    Push(c, c.esi);  // 00125819 push esi
    CallAt(c, R32(0x922610u), 0x00125820);  // 0012581A call [0x00922610]
    c.esp = c.esp + 0x18u;  // 00125820 add esp, 0x18
loc_00125823:
    c.ecx = c.esp + 0x68u;  // 00125823 lea ecx, [esp+0x68]
    W32(c.esp + 0x50u, 0xFFFFFFFFu);  // 00125827 mov dword ptr [esp+0x50], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00125834);  // 0012582F call 0x0011D640
loc_00125834:
    Push(c, c.ecx);  // 00125834 push ecx
    c.eax = c.esp;  // 00125835 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00125837 mov [esp+0x6C], esp
    W32(c.eax, c.esi);  // 0012583B mov [eax], esi
    CallAt(c, 0x001941E0, 0x00125842);  // 0012583D call 0x001941E0
    Push(c, 0x3D8CF578u);  // 00125842 push 0x3D8CF578
    Push(c, c.esi);  // 00125847 push esi
    W32(c.eax, 0x0u);  // 00125848 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x9221A4u), 0x00125854);  // 0012584E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00125854 add esp, 0x08
    c.ecx = c.esp;  // 00125857 mov ecx, esp
    W32(c.esp + 0x6Cu, c.esp);  // 00125859 mov [esp+0x6C], esp
    Push(c, 0x922E90u);  // 0012585D push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00125867);  // 00125862 call 0x0011D5E0
    Push(c, 0x0u);  // 00125867 push 0x00
    c.eax = 0x59414211u;  // 00125869 mov eax, 0x59414211
    Push(c, c.eax);  // 0012586E push eax
    Push(c, c.ecx);  // 0012586F push ecx
    c.eax = c.esp;  // 00125870 mov eax, esp
    W32(c.eax, c.esi);  // 00125872 mov [eax], esi
    c.eax = c.esp + 0x68u;  // 00125874 lea eax, [esp+0x68]
    W32(c.esp + 0x78u, c.esp);  // 00125878 mov [esp+0x78], esp
    Push(c, c.eax);  // 0012587C push eax
    CallAt(c, 0x001ADA20, 0x00125882);  // 0012587D call 0x001ADA20
    c.esp = c.esp + 0x14u;  // 00125882 add esp, 0x14
    c.ecx = c.esp + 0x58u;  // 00125885 lea ecx, [esp+0x58]
    CallAt(c, 0x0011D640, 0x0012588E);  // 00125889 call 0x0011D640
    c.ecx = R32(c.esp + 0x48u);  // 0012588E mov ecx, [esp+0x48]
    c.edi = Pop(c);  // 00125892 pop edi
    W32(c.fs_base, c.ecx);  // 00125893 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0012589A pop esi
    c.esp = c.esp + 0x4Cu;  // 0012589B add esp, 0x4C
    return Ret(c);  // 0012589E ret
}

// Bro__treefall_callbacked__treefall (001288E0): (a tree, what hit it) a tree knocked over by a script_vehicle: the vehicle pushed back a little, a script_origin put at the tree's foot and turned the way it was hit, the tree linked to it, its effect (script_fxid) and sound (treefall) played, the fall and two bounces turned in three timed steps, and the helpers deleted
void Bro__treefall_callbacked__treefall(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 001288E0 push 0xFFFFFFFF
    Push(c, 0x36B7A3u);  // 001288E2 push 0x36B7A3
    c.eax = R32(c.fs_base);  // 001288E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001288ED push eax
    W32(c.fs_base, c.esp);  // 001288EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 001288F5 sub esp, 0x58
    Push(c, c.ebx);  // 001288F8 push ebx
    Push(c, c.ebp);  // 001288F9 push ebp
    c.ebp = R32(c.esp + 0x70u);  // 001288FA mov ebp, [esp+0x70]
    Push(c, c.esi);  // 001288FE push esi
    c.esi = R32(c.esp + 0x78u);  // 001288FF mov esi, [esp+0x78]
    Push(c, c.edi);  // 00128903 push edi
    Push(c, c.ebp);  // 00128904 push ebp
    W32(c.esp + 0x18u, c.esi);  // 00128905 mov [esp+0x18], esi
    CallAt(c, R32(0x922214u), 0x0012890F);  // 00128909 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0012890F add esp, 0x04
    if (c.eax == 0) goto loc_00128E8E;  // 00128914 jz 0x00128E8E
    Push(c, c.esi);  // 0012891A push esi
    CallAt(c, R32(0x922214u), 0x00128921);  // 0012891B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00128921 add esp, 0x04
    if (c.eax == 0) {  // 00128926 jnz 0x001289C8
        Push(c, 0x83AB88u);  // 0012892C push 0x83AB88
        c.ecx = c.esp + 0x80u;  // 00128931 lea ecx, [esp+0x80]
        CallAt(c, 0x0011EB50, 0x0012893D);  // 00128938 call 0x0011EB50
        c.eax = R32(0x922EECu);  // 0012893D mov eax, [0x00922EEC]
        Push(c, c.eax);  // 00128942 push eax
        c.ecx = c.esp + 0x30u;  // 00128943 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00128947 push ecx
        W32(c.esp + 0x78u, 0x0u);  // 00128948 mov dword ptr [esp+0x78], 0x00
        CallAt(c, R32(0x922B20u), 0x00128956);  // 00128950 call [0x00922B20]
        c.edx = R32(c.eax);  // 00128956 mov edx, [eax]
        W32(c.esp + 0x28u, c.edx);  // 00128958 mov [esp+0x28], edx
        c.ecx = R32(c.eax + 0x4u);  // 0012895C mov ecx, [eax+0x04]
        W32(c.esp + 0x2Cu, c.ecx);  // 0012895F mov [esp+0x2C], ecx
        c.edx = R32(c.eax + 0x8u);  // 00128963 mov edx, [eax+0x08]
        Push(c, 0x0u);  // 00128966 push 0x00
        c.eax = c.esp + 0x2Cu;  // 00128968 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0012896C push eax
        c.ecx = c.esp + 0x8Cu;  // 0012896D lea ecx, [esp+0x8C]
        Push(c, c.ecx);  // 00128974 push ecx
        W32(c.esp + 0x3Cu, c.edx);  // 00128975 mov [esp+0x3C], edx
        CallAt(c, R32(0x9222F0u), 0x0012897F);  // 00128979 call [0x009222F0]
        c.esi = c.eax;  // 0012897F mov esi, eax
        c.esp = c.esp + 0x14u;  // 00128981 add esp, 0x14
        c.ecx = c.esp + 0x7Cu;  // 00128984 lea ecx, [esp+0x7C]
        W32(c.esp + 0x14u, c.esi);  // 00128988 mov [esp+0x14], esi
        W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0012898C mov dword ptr [esp+0x70], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00128999);  // 00128994 call 0x0011D640
        c.edx = R32(0x922EECu);  // 00128999 mov edx, [0x00922EEC]
        Push(c, c.edx);  // 0012899F push edx
        c.eax = c.esp + 0x30u;  // 001289A0 lea eax, [esp+0x30]
        Push(c, c.eax);  // 001289A4 push eax
        CallAt(c, R32(0x922BA0u), 0x001289AB);  // 001289A5 call [0x00922BA0]
        c.edx = R32(c.eax);  // 001289AB mov edx, [eax]
        Push(c, c.ecx);  // 001289AD push ecx
        c.ecx = c.esp;  // 001289AE mov ecx, esp
        W32(c.ecx, c.edx);  // 001289B0 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 001289B2 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 001289B5 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 001289B8 mov [ecx+0x04], edx
        Push(c, c.esi);  // 001289BB push esi
        W32(c.ecx + 0x8u, c.eax);  // 001289BC mov [ecx+0x08], eax
        CallAt(c, R32(0x922BA4u), 0x001289C5);  // 001289BF call [0x00922BA4]
        c.esp = c.esp + 0x10u;  // 001289C5 add esp, 0x10
    }
    c.ecx = c.esp + 0x7Cu;  // 001289C8 lea ecx, [esp+0x7C]
    Push(c, 0x824570u);  // 001289CC push 0x824570
    Push(c, c.ecx);  // 001289D1 push ecx
    CallAt(c, 0x0011D890, 0x001289D7);  // 001289D2 call 0x0011D890
    c.eax = R32(c.eax);  // 001289D7 mov eax, [eax]
    Push(c, c.eax);  // 001289D9 push eax
    Push(c, 0xE2A210CFu);  // 001289DA push 0xE2A210CF
    Push(c, c.ebp);  // 001289DF push ebp
    CallAt(c, R32(0x9221C0u), 0x001289E6);  // 001289E0 call [0x009221C0]
    c.esp = c.esp + 0x14u;  // 001289E6 add esp, 0x14
    c.edx = c.esp + 0x7Cu;  // 001289E9 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 001289ED push edx
    c.ecx = c.esp + 0x7Cu;  // 001289EE lea ecx, [esp+0x7C]
    CallAt(c, 0x00119E50, 0x001289F7);  // 001289F2 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x7Cu;  // 001289FA lea ecx, [esp+0x7C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001289FE setz bl
    CallAt(c, 0x0011D640, 0x00128A06);  // 00128A01 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00128E8E;  // 00128A08 jnz 0x00128E8E
    c.eax = c.esp + 0x7Cu;  // 00128A0E lea eax, [esp+0x7C]
    Push(c, c.eax);  // 00128A12 push eax
    c.ecx = c.esp + 0x7Cu;  // 00128A13 lea ecx, [esp+0x7C]
    CallAt(c, 0x00119E50, 0x00128A1C);  // 00128A17 call 0x00119E50
    Push(c, 0x0u);  // 00128A1C push 0x00
    Push(c, 0x0u);  // 00128A1E push 0x00
    Push(c, 0x0u);  // 00128A20 push 0x00
    Push(c, 0xD786B4Cu);  // 00128A22 push 0xD786B4C
    Push(c, c.eax);  // 00128A27 push eax
    W32(c.esp + 0x84u, 0x1u);  // 00128A28 mov dword ptr [esp+0x84], 0x01
    CallAt(c, R32(0x9221C4u), 0x00128A39);  // 00128A33 call [0x009221C4]
    c.edi = c.eax;  // 00128A39 mov edi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00128A3B or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00128A3E add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00128A41 lea ecx, [esp+0x7C]
    W32(c.esp + 0x10u, c.edi);  // 00128A45 mov [esp+0x10], edi
    W32(c.esp + 0x70u, c.ebx);  // 00128A49 mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00128A52);  // 00128A4D call 0x0011D640
    Push(c, c.edi);  // 00128A52 push edi
    CallAt(c, R32(0x922214u), 0x00128A59);  // 00128A53 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00128A59 add esp, 0x04
    if (c.eax == 0) goto loc_00128E8E;  // 00128A5E jz 0x00128E8E
    c.ecx = c.esp + 0x18u;  // 00128A64 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00128A68 push ecx
    c.ecx = c.esp + 0x14u;  // 00128A69 lea ecx, [esp+0x14]
    CallAt(c, 0x00119E50, 0x00128A72);  // 00128A6D call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00128A75 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t((ua != ub) ? 1u : 0u));  // 00128A79 setnz byte ptr [esp+0x7C]
    CallAt(c, 0x0011D640, 0x00128A83);  // 00128A7E call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 00128A83 mov al, byte ptr [esp+0x7C]
    if ((c.eax & 0xFF) == 0) goto loc_00128AE0;  // 00128A89 jz 0x00128AE0
    c.edx = c.esp + 0x7Cu;  // 00128A8B lea edx, [esp+0x7C]
    Push(c, c.edx);  // 00128A8F push edx
    c.ecx = c.esp + 0x14u;  // 00128A90 lea ecx, [esp+0x14]
    CallAt(c, 0x00119E50, 0x00128A99);  // 00128A94 call 0x00119E50
    Push(c, 0x0u);  // 00128A99 push 0x00
    Push(c, 0x0u);  // 00128A9B push 0x00
    Push(c, 0x0u);  // 00128A9D push 0x00
    Push(c, 0xD786B4Cu);  // 00128A9F push 0xD786B4C
    Push(c, c.eax);  // 00128AA4 push eax
    W32(c.esp + 0x84u, 0x2u);  // 00128AA5 mov dword ptr [esp+0x84], 0x02
    CallAt(c, R32(0x9221C4u), 0x00128AB6);  // 00128AB0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00128AB6 add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00128AB9 lea ecx, [esp+0x7C]
    c.esi = c.eax;  // 00128ABD mov esi, eax
    W32(c.esp + 0x70u, c.ebx);  // 00128ABF mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00128AC8);  // 00128AC3 call 0x0011D640
    Push(c, c.esi);  // 00128AC8 push esi
    CallAt(c, R32(0x922214u), 0x00128ACF);  // 00128AC9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00128ACF add esp, 0x04
    if (c.eax == 0) goto loc_00128AE0;  // 00128AD4 jz 0x00128AE0
    Push(c, c.esi);  // 00128AD6 push esi
    CallAt(c, R32(0x922540u), 0x00128ADD);  // 00128AD7 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00128ADD add esp, 0x04
loc_00128AE0:
    c.eax = c.esp + 0x18u;  // 00128AE0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00128AE4 push eax
    c.ecx = c.esp + 0x18u;  // 00128AE5 lea ecx, [esp+0x18]
    CallAt(c, 0x00119D00, 0x00128AEE);  // 00128AE9 call 0x00119D00
    Push(c, 0x83AB78u);  // 00128AEE push 0x83AB78
    Push(c, c.eax);  // 00128AF3 push eax
    W32(c.esp + 0x78u, 0x3u);  // 00128AF4 mov dword ptr [esp+0x78], 0x03
    CallAt(c, 0x0011D7C0, 0x00128B01);  // 00128AFC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00128B01 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00128B04 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t((c.eax & 0xFF)));  // 00128B08 mov byte ptr [esp+0x7C], al
    W32(c.esp + 0x70u, c.ebx);  // 00128B0C mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00128B15);  // 00128B10 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x7Cu)));  // 00128B15 mov al, byte ptr [esp+0x7C]
    if ((c.eax & 0xFF) != 0) {  // 00128B1B jz 0x00128B75
        c.ecx = c.esp + 0x2Cu;  // 00128B1D lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00128B21 push ecx
        c.ecx = c.esp + 0x14u;  // 00128B22 lea ecx, [esp+0x14]
        CallAt(c, 0x00119DA0, 0x00128B2B);  // 00128B26 call 0x00119DA0
        LoadSS(c, 0, R32(c.eax + 0x8u));  // 00128B2B movss xmm0, dword ptr [eax+0x08]
        LoadSS(c, 1, R32(c.eax + 0x4u));  // 00128B30 movss xmm1, dword ptr [eax+0x04]
        LoadSS(c, 2, R32(c.eax));  // 00128B35 movss xmm2, dword ptr [eax]
        c.eax = R32(c.esp + 0x14u);  // 00128B39 mov eax, [esp+0x14]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00128B3D addss xmm0, [0x007E5BF0]
        Push(c, 0x41300000u);  // 00128B45 push 0x41300000
        Push(c, 0x3F2B851Fu);  // 00128B4A push 0x3F2B851F
        Push(c, 0x3E99999Au);  // 00128B4F push 0x3E99999A
        c.edx = c.esp + 0x2Cu;  // 00128B54 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 00128B58 push edx
        Push(c, c.eax);  // 00128B59 push eax
        W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 00128B5A movss [esp+0x34], xmm2
        W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00128B60 movss [esp+0x38], xmm1
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00128B66 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x922898u), 0x00128B72);  // 00128B6C call [0x00922898]
        c.esp = c.esp + 0x14u;  // 00128B72 add esp, 0x14
    }
    c.ecx = c.esp + 0x2Cu;  // 00128B75 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00128B79 push ecx
    c.ecx = c.esp + 0x14u;  // 00128B7A lea ecx, [esp+0x14]
    CallAt(c, 0x00119DA0, 0x00128B83);  // 00128B7E call 0x00119DA0
    c.edx = c.esp + 0x20u;  // 00128B83 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00128B87 push edx
    c.ecx = 0x922EECu;  // 00128B88 mov ecx, 0x922EEC
    c.esi = c.eax;  // 00128B8D mov esi, eax
    CallAt(c, 0x00119DA0, 0x00128B94);  // 00128B8F call 0x00119DA0
    Push(c, c.esi);  // 00128B94 push esi
    Push(c, c.eax);  // 00128B95 push eax
    CallAt(c, R32(0x922268u), 0x00128B9C);  // 00128B96 call [0x00922268]
    x87_push(c, double(F(0x83EBE8u)));  // 00128B9C fld [0x0083EBE8]
    c.esp = c.esp + 0x8u;  // 00128BA2 add esp, 0x08
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00128BA5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00128BA7 fstp st0
    if (da > db) {  // 00128BA9 jbe 0x00128C1A
        Push(c, 0x824568u);  // 00128BAB push 0x824568
        c.ecx = c.esp + 0x1Cu;  // 00128BB0 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00128BB9);  // 00128BB4 call 0x0011EB50
        Push(c, 0x7F9190u);  // 00128BB9 push 0x7F9190
        c.ecx = c.esp + 0x80u;  // 00128BBE lea ecx, [esp+0x80]
        W32(c.esp + 0x74u, 0x4u);  // 00128BC5 mov dword ptr [esp+0x74], 0x04
        CallAt(c, 0x0011EB50, 0x00128BD2);  // 00128BCD call 0x0011EB50
        Push(c, 0x0u);  // 00128BD2 push 0x00
        Push(c, c.ecx);  // 00128BD4 push ecx
        c.eax = c.esp + 0x84u;  // 00128BD5 lea eax, [esp+0x84]
        c.ecx = c.esp;  // 00128BDC mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00128BDE mov [esp+0x24], esp
        Push(c, c.eax);  // 00128BE2 push eax
        W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 00128BE3 mov byte ptr [esp+0x7C], 0x05
        CallAt(c, 0x0011D5E0, 0x00128BED);  // 00128BE8 call 0x0011D5E0
        c.ecx = c.esp + 0x20u;  // 00128BED lea ecx, [esp+0x20]
        Push(c, 0x3F99999Au);  // 00128BF1 push 0x3F99999A
        Push(c, c.ecx);  // 00128BF6 push ecx
        CallAt(c, 0x0011B3D0, 0x00128BFC);  // 00128BF7 call 0x0011B3D0
        c.esp = c.esp + 0x10u;  // 00128BFC add esp, 0x10
        c.ecx = c.esp + 0x7Cu;  // 00128BFF lea ecx, [esp+0x7C]
        W8(c.esp + 0x70u, uint8_t(0x4u));  // 00128C03 mov byte ptr [esp+0x70], 0x04
        CallAt(c, 0x0011D640, 0x00128C0D);  // 00128C08 call 0x0011D640
        c.ecx = c.esp + 0x18u;  // 00128C0D lea ecx, [esp+0x18]
        W32(c.esp + 0x70u, c.ebx);  // 00128C11 mov [esp+0x70], ebx
        CallAt(c, 0x0011D640, 0x00128C1A);  // 00128C15 call 0x0011D640
    }
    Push(c, 0x83AB88u);  // 00128C1A push 0x83AB88
    c.ecx = c.esp + 0x80u;  // 00128C1F lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x00128C2B);  // 00128C26 call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 00128C2B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00128C2F push edx
    c.ecx = c.esp + 0x14u;  // 00128C30 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0x6u);  // 00128C34 mov dword ptr [esp+0x74], 0x06
    CallAt(c, 0x00119DA0, 0x00128C41);  // 00128C3C call 0x00119DA0
    Push(c, 0x0u);  // 00128C41 push 0x00
    Push(c, c.eax);  // 00128C43 push eax
    c.eax = c.esp + 0x84u;  // 00128C44 lea eax, [esp+0x84]
    Push(c, c.eax);  // 00128C4B push eax
    CallAt(c, R32(0x9222F0u), 0x00128C52);  // 00128C4C call [0x009222F0]
    c.esi = c.eax;  // 00128C52 mov esi, eax
    c.esp = c.esp + 0xCu;  // 00128C54 add esp, 0x0C
    c.ecx = c.esp + 0x7Cu;  // 00128C57 lea ecx, [esp+0x7C]
    W32(c.esp + 0x18u, c.esi);  // 00128C5B mov [esp+0x18], esi
    W32(c.esp + 0x70u, c.ebx);  // 00128C5F mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00128C68);  // 00128C63 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 00128C68 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00128C6C push ecx
    c.ecx = c.esp + 0x14u;  // 00128C6D lea ecx, [esp+0x14]
    CallAt(c, 0x00119DA0, 0x00128C76);  // 00128C71 call 0x00119DA0
    Push(c, c.eax);  // 00128C76 push eax
    c.ecx = c.esp + 0x1Cu;  // 00128C77 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119D70, 0x00128C80);  // 00128C7B call 0x00119D70
    c.edx = c.esp + 0x44u;  // 00128C80 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00128C84 push edx
    c.ecx = c.esp + 0x18u;  // 00128C85 lea ecx, [esp+0x18]
    CallAt(c, 0x00119FF0, 0x00128C8E);  // 00128C89 call 0x00119FF0
    Push(c, c.eax);  // 00128C8E push eax
    c.ecx = c.esp + 0x1Cu;  // 00128C8F lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x00128C98);  // 00128C93 call 0x00119FC0
    Push(c, c.ecx);  // 00128C98 push ecx
    c.eax = c.esp;  // 00128C99 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00128C9B mov [esp+0x80], esp
    W32(c.eax, c.ebp);  // 00128CA2 mov [eax], ebp
    c.eax = c.esp + 0x80u;  // 00128CA4 lea eax, [esp+0x80]
    Push(c, c.eax);  // 00128CAB push eax
    CallAt(c, 0x00197550, 0x00128CB1);  // 00128CAC call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00128CB1 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00128CB3 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00128CB8 jz 0x00128CDE
        Push(c, c.ecx);  // 00128CBA push ecx
        c.eax = c.esp;  // 00128CBB mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 00128CBD mov [esp+0x80], esp
        W32(c.eax, c.ebp);  // 00128CC4 mov [eax], ebp
        CallAt(c, 0x00197520, 0x00128CCB);  // 00128CC6 call 0x00197520
        Push(c, 0x0u);  // 00128CCB push 0x00
        Push(c, 0x0u);  // 00128CCD push 0x00
        Push(c, 0x0u);  // 00128CCF push 0x00
        Push(c, c.eax);  // 00128CD1 push eax
        Push(c, c.esi);  // 00128CD2 push esi
        CallAt(c, R32(0x9221DCu), 0x00128CD9);  // 00128CD3 call [0x009221DC]
        c.esp = c.esp + 0x18u;  // 00128CD9 add esp, 0x18
        goto loc_00128D1F;  // 00128CDC jmp 0x00128D1F
    }
    Push(c, 0x82455Cu);  // 00128CDE push 0x82455C
    c.ecx = c.esp + 0x80u;  // 00128CE3 lea ecx, [esp+0x80]
    CallAt(c, 0x0011EB50, 0x00128CEF);  // 00128CEA call 0x0011EB50
    Push(c, 0x0u);  // 00128CEF push 0x00
    Push(c, 0x0u);  // 00128CF1 push 0x00
    Push(c, 0x0u);  // 00128CF3 push 0x00
    c.ecx = c.esp + 0x88u;  // 00128CF5 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 00128CFC push ecx
    Push(c, c.esi);  // 00128CFD push esi
    W32(c.esp + 0x84u, 0x7u);  // 00128CFE mov dword ptr [esp+0x84], 0x07
    CallAt(c, R32(0x9221DCu), 0x00128D0F);  // 00128D09 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00128D0F add esp, 0x14
    c.ecx = c.esp + 0x7Cu;  // 00128D12 lea ecx, [esp+0x7C]
    W32(c.esp + 0x70u, c.ebx);  // 00128D16 mov [esp+0x70], ebx
    CallAt(c, 0x0011D640, 0x00128D1F);  // 00128D1A call 0x0011D640
loc_00128D1F:
    c.edx = c.esp + 0x44u;  // 00128D1F lea edx, [esp+0x44]
    Push(c, c.edx);  // 00128D23 push edx
    c.ecx = c.esp + 0x14u;  // 00128D24 lea ecx, [esp+0x14]
    CallAt(c, 0x00119FF0, 0x00128D2D);  // 00128D28 call 0x00119FF0
    c.eax = c.esp + 0x44u;  // 00128D2D lea eax, [esp+0x44]
    Push(c, c.eax);  // 00128D31 push eax
    c.ecx = c.esp + 0x1Cu;  // 00128D32 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FF0, 0x00128D3B);  // 00128D36 call 0x00119FF0
    c.ecx = c.esp + 0x20u;  // 00128D3B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00128D3F push ecx
    c.ecx = c.esp + 0x18u;  // 00128D40 lea ecx, [esp+0x18]
    CallAt(c, 0x00119DA0, 0x00128D49);  // 00128D44 call 0x00119DA0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00128D49 movss xmm0, dword ptr [esp+0x20]
    c.edx = c.esp + 0x50u;  // 00128D4F lea edx, [esp+0x50]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00128D53 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00128D59 movss xmm0, dword ptr [esp+0x24]
    Push(c, c.edx);  // 00128D5F push edx
    c.ecx = c.esp + 0x14u;  // 00128D60 lea ecx, [esp+0x14]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00128D64 movss [esp+0x34], xmm0
    CallAt(c, 0x00119DA0, 0x00128D6F);  // 00128D6A call 0x00119DA0
    c.edx = R32(c.eax + 0x4u);  // 00128D6F mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 00128D72 mov ecx, [eax]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00128D74 movss xmm0, dword ptr [esp+0x30]
    c.eax = R32(c.eax + 0x8u);  // 00128D7A mov eax, [eax+0x08]
    W32(c.esp + 0x24u, c.edx);  // 00128D7D mov [esp+0x24], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 00128D81 subss xmm0, [esp+0x24]
    c.xmm[1] = c.xmm[0];  // 00128D87 movaps xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00128D8A movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x20u, c.ecx);  // 00128D90 mov [esp+0x20], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 00128D94 subss xmm0, [esp+0x20]
    c.ecx = c.esp + 0x38u;  // 00128D9A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00128D9E push ecx
    c.edx = c.esp + 0x60u;  // 00128D9F lea edx, [esp+0x60]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00128DA3 movss [esp+0x3C], xmm0
    c.xmm[0] = X86Xmm{};  // 00128DA9 xorps xmm0, xmm0
    Push(c, c.edx);  // 00128DAC push edx
    W32(c.esp + 0x30u, c.eax);  // 00128DAD mov [esp+0x30], eax
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00128DB1 movss [esp+0x44], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00128DB7 movss [esp+0x48], xmm0
    CallAt(c, 0x0011A610, 0x00128DC2);  // 00128DBD call 0x0011A610
    c.esp = c.esp + 0x8u;  // 00128DC2 add esp, 0x08
    Push(c, c.eax);  // 00128DC5 push eax
    c.ecx = c.esp + 0x1Cu;  // 00128DC6 lea ecx, [esp+0x1C]
    CallAt(c, 0x00119FC0, 0x00128DCF);  // 00128DCA call 0x00119FC0
    Push(c, c.esi);  // 00128DCF push esi
    Push(c, c.edi);  // 00128DD0 push edi
    CallAt(c, R32(0x9224FCu), 0x00128DD7);  // 00128DD1 call [0x009224FC]
    Push(c, 0x3E4CCCCDu);  // 00128DD7 push 0x3E4CCCCD
    Push(c, 0x3D4CCCCDu);  // 00128DDC push 0x3D4CCCCD
    Push(c, 0x3F8CCCCDu);  // 00128DE1 push 0x3F8CCCCD
    Push(c, 0xC2AD0000u);  // 00128DE6 push 0xC2AD0000
    Push(c, c.esi);  // 00128DEB push esi
    CallAt(c, R32(0x9227ACu), 0x00128DF2);  // 00128DEC call [0x009227AC]
    c.esp = c.esp + 0x1Cu;  // 00128DF2 add esp, 0x1C
    c.eax = 0xAE6D9D1Du;  // 00128DF5 mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00128DFA push eax
    Push(c, c.ecx);  // 00128DFB push ecx
    c.eax = c.esp;  // 00128DFC mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 00128DFE mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 00128E05 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00128E0C);  // 00128E07 call 0x0011E570
    Push(c, 0x3E19999Au);  // 00128E0C push 0x3E19999A
    Push(c, 0x3D4CCCCDu);  // 00128E11 push 0x3D4CCCCD
    Push(c, 0x3E570A3Du);  // 00128E16 push 0x3E570A3D
    Push(c, 0x40A00000u);  // 00128E1B push 0x40A00000
    Push(c, c.esi);  // 00128E20 push esi
    CallAt(c, R32(0x9227ACu), 0x00128E27);  // 00128E21 call [0x009227AC]
    c.esp = c.esp + 0x1Cu;  // 00128E27 add esp, 0x1C
    c.eax = 0xAE6D9D1Du;  // 00128E2A mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00128E2F push eax
    Push(c, c.ecx);  // 00128E30 push ecx
    c.eax = c.esp;  // 00128E31 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 00128E33 mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 00128E3A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00128E41);  // 00128E3C call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 00128E41 push 0x3DCCCCCD
    Push(c, 0x3E19999Au);  // 00128E46 push 0x3E19999A
    Push(c, 0x3E851EB8u);  // 00128E4B push 0x3E851EB8
    Push(c, 0xC0A00000u);  // 00128E50 push 0xC0A00000
    Push(c, c.esi);  // 00128E55 push esi
    CallAt(c, R32(0x9227ACu), 0x00128E5C);  // 00128E56 call [0x009227AC]
    c.esp = c.esp + 0x1Cu;  // 00128E5C add esp, 0x1C
    c.eax = 0xAE6D9D1Du;  // 00128E5F mov eax, 0xAE6D9D1D
    Push(c, c.eax);  // 00128E64 push eax
    Push(c, c.ecx);  // 00128E65 push ecx
    c.eax = c.esp;  // 00128E66 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 00128E68 mov [esp+0x84], esp
    W32(c.eax, c.esi);  // 00128E6F mov [eax], esi
    CallAt(c, 0x0011E570, 0x00128E76);  // 00128E71 call 0x0011E570
    Push(c, c.edi);  // 00128E76 push edi
    CallAt(c, R32(0x92250Cu), 0x00128E7D);  // 00128E77 call [0x0092250C]
    Push(c, c.esi);  // 00128E7D push esi
    CallAt(c, R32(0x922540u), 0x00128E84);  // 00128E7E call [0x00922540]
    Push(c, c.ebp);  // 00128E84 push ebp
    CallAt(c, R32(0x922540u), 0x00128E8B);  // 00128E85 call [0x00922540]
    c.esp = c.esp + 0x14u;  // 00128E8B add esp, 0x14
loc_00128E8E:
    c.ecx = R32(c.esp + 0x68u);  // 00128E8E mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 00128E92 pop edi
    c.esi = Pop(c);  // 00128E93 pop esi
    c.ebp = Pop(c);  // 00128E94 pop ebp
    W32(c.fs_base, c.ecx);  // 00128E95 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00128E9C pop ebx
    c.esp = c.esp + 0x64u;  // 00128E9D add esp, 0x64
    return Ret(c);  // 00128EA0 ret
}

// BroScr_StrafeImpacts (001301D0): a plane's strafing bullets: the line from its tag_flash traced, a wait by the distance, and by the surface hit the effect and sound (strafe_concrete_hit, strafe_sand_hit, strafe_dirt_hit, strafe_metal_hit, strafe_wood_hit, strafe_grass_hit or none) started at the place, then the damage's thread
void BroScr_StrafeImpacts(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 001301D0 push 0xFFFFFFFF
    Push(c, 0x36B89Au);  // 001301D2 push 0x36B89A
    c.eax = R32(c.fs_base);  // 001301D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001301DD push eax
    W32(c.fs_base, c.esp);  // 001301DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x78u;  // 001301E5 sub esp, 0x78
    Push(c, c.ebx);  // 001301E8 push ebx
    Push(c, c.ebp);  // 001301E9 push ebp
    Push(c, c.esi);  // 001301EA push esi
    Push(c, c.edi);  // 001301EB push edi
    Push(c, 0x8389C0u);  // 001301EC push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 001301F1 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001301FA);  // 001301F5 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 001301FA movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x98u);  // 00130202 mov esi, [esp+0x98]
    c.eax = c.esp + 0x10u;  // 00130209 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0013020D push eax
    c.ecx = c.esp + 0x38u;  // 0013020E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00130212 push ecx
    c.ebp = 0u;  // 00130213 xor ebp, ebp
    Push(c, c.esi);  // 00130215 push esi
    W32(c.esp + 0x9Cu, c.ebp);  // 00130216 mov [esp+0x9C], ebp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0013021D movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00130223 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00130229 movss [esp+0x48], xmm0
    CallAt(c, R32(0x92261Cu), 0x00130235);  // 0013022F call [0x0092261C]
    c.ecx = R32(c.esp + 0x48u);  // 00130235 mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x40u);  // 00130239 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 0013023D mov eax, [esp+0x44]
    W32(c.esp + 0x3Cu, c.ecx);  // 00130241 mov [esp+0x3C], ecx
    c.edi = c.edi | 0xFFFFFFFFu;  // 00130245 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0xCu;  // 00130248 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0013024B lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edx);  // 0013024F mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.eax);  // 00130253 mov [esp+0x2C], eax
    W32(c.esp + 0x90u, c.edi);  // 00130257 mov [esp+0x90], edi
    CallAt(c, 0x0011D640, 0x00130263);  // 0013025E call 0x0011D640
    Push(c, 0x8389C0u);  // 00130263 push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 00130268 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00130271);  // 0013026C call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00130271 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 00130279 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0013027D push edx
    c.eax = c.esp + 0x38u;  // 0013027E lea eax, [esp+0x38]
    Push(c, c.eax);  // 00130282 push eax
    Push(c, c.esi);  // 00130283 push esi
    W32(c.esp + 0x9Cu, 0x1u);  // 00130284 mov dword ptr [esp+0x9C], 0x01
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0013028F movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00130295 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0013029B movss [esp+0x48], xmm0
    CallAt(c, R32(0x922620u), 0x001302A7);  // 001302A1 call [0x00922620]
    c.ecx = R32(c.esp + 0x40u);  // 001302A7 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 001302AB mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 001302AF mov eax, [esp+0x48]
    W32(c.esp + 0x64u, c.ecx);  // 001302B3 mov [esp+0x64], ecx
    c.esp = c.esp + 0xCu;  // 001302B7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 001302BA lea ecx, [esp+0x10]
    W32(c.esp + 0x5Cu, c.edx);  // 001302BE mov [esp+0x5C], edx
    W32(c.esp + 0x60u, c.eax);  // 001302C2 mov [esp+0x60], eax
    W32(c.esp + 0x90u, c.edi);  // 001302C6 mov [esp+0x90], edi
    CallAt(c, 0x0011D640, 0x001302D2);  // 001302CD call 0x0011D640
    LoadSS(c, 0, R32(0x922EB8u));  // 001302D2 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x58u;  // 001302DA lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 001302DE push ecx
    c.edx = c.esp + 0x38u;  // 001302DF lea edx, [esp+0x38]
    Push(c, c.edx);  // 001302E3 push edx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001302E4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001302EA movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001302F0 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x001302FC);  // 001302F6 call [0x00922290]
    c.eax = R32(c.esp + 0x3Cu);  // 001302FC mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x40u);  // 00130300 mov ecx, [esp+0x40]
    c.edx = R32(c.esp + 0x44u);  // 00130304 mov edx, [esp+0x44]
    Push(c, c.esi);  // 00130308 push esi
    W32(c.esp + 0x58u, c.eax);  // 00130309 mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 0013030D mov [esp+0x5C], ecx
    W32(c.esp + 0x60u, c.edx);  // 00130311 mov [esp+0x60], edx
    CallAt(c, 0x0011DB20, 0x0013031A);  // 00130315 call 0x0011DB20
    c.edi = c.eax;  // 0013031A mov edi, eax
    c.esp = c.esp + 0xCu;  // 0013031C add esp, 0x0C
    if (c.edi == c.ebp) {  // 00130321 jnz 0x00130328
        c.edi = 0x922E94u;  // 00130323 mov edi, 0x922E94
    }
    Push(c, 0x93C3CF6Cu);  // 00130328 push 0x93C3CF6C
    c.ecx = c.edi;  // 0013032D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00130334);  // 0013032F call 0x0011DB70
    if (c.eax == c.ebp) {  // 00130336 jnz 0x0013034A
        c.eax = R32(0x922EC0u);  // 00130338 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0013033D push eax
        Push(c, 0x93C3CF6Cu);  // 0013033E push 0x93C3CF6C
        c.ecx = c.edi;  // 00130343 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0013034A);  // 00130345 call 0x0011EA10
    }
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0013034A cvtsi2ss xmm0, [eax]
    LoadSS(c, 1, R32(c.esp + 0x54u));  // 0013034E movss xmm1, dword ptr [esp+0x54]
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 00130354 movss xmm2, dword ptr [esp+0x50]
    LoadSS(c, 3, R32(c.esp + 0x4Cu));  // 0013035A movss xmm3, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00130360 mulss xmm2, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00130364 mulss xmm1, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 00130368 mulss xmm3, xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0013036C movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00130372 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00130376 movss xmm1, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0013037C addss xmm1, xmm2
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 00130380 movss xmm2, dword ptr [esp+0x28]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00130386 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0013038C movss xmm0, dword ptr [0x00922EB8]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00130394 addss xmm2, xmm3
    Push(c, c.ebp);  // 00130398 push ebp
    c.ecx = c.esp + 0x88u;  // 00130399 lea ecx, [esp+0x88]
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 001303A0 movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 001303A6 movss [esp+0x48], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 001303AC movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 001303B2 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 001303B8 movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.ebp);  // 001303BE mov [esp+0x78], ebp
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 001303C2 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 001303C8 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 001303D1 movss [esp+0x84], xmm0
    CallAt(c, 0x0011D5D0, 0x001303DF);  // 001303DA call 0x0011D5D0
    Push(c, c.esi);  // 001303DF push esi
    Push(c, c.ebp);  // 001303E0 push ebp
    c.eax = c.esp + 0x48u;  // 001303E1 lea eax, [esp+0x48]
    Push(c, c.eax);  // 001303E5 push eax
    c.ecx = c.esp + 0x34u;  // 001303E6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001303EA push ecx
    c.edx = c.esp + 0x74u;  // 001303EB lea edx, [esp+0x74]
    Push(c, c.edx);  // 001303EF push edx
    W32(c.esp + 0xA4u, 0x2u);  // 001303F0 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, R32(0x922414u), 0x00130401);  // 001303FB call [0x00922414]
    c.eax = c.esp + 0x3Cu;  // 00130401 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00130405 push eax
    c.ecx = c.esp + 0x80u;  // 00130406 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0013040D push ecx
    CallAt(c, R32(0x922268u), 0x00130414);  // 0013040E call [0x00922268]
    LoadSS(c, 0, R32(0x922EB8u));  // 00130414 movss xmm0, dword ptr [0x00922EB8]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 0013041C mov bl, byte ptr [0x00922ED0]
    c.edx = c.esp + 0xA0u;  // 00130422 lea edx, [esp+0xA0]
    Push(c, 0x831F70u);  // 00130429 push 0x831F70
    FstpF(c, c.esp + 0x30u);  // 0013042E fstp [esp+0x30]
    Push(c, c.edx);  // 00130432 push edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00130433 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00130439 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0013043F movss [esp+0x48], xmm0
    CallAt(c, 0x0011D7C0, 0x0013044A);  // 00130445 call 0x0011D7C0
    c.esp = c.esp + 0x24u;  // 0013044A add esp, 0x24
    if ((c.eax & 0xFF) != 0) goto loc_001304CD;  // 0013044F jnz 0x001304CD
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 00130451 movss xmm0, dword ptr [esp+0x64]
    if (c.xmm[0].f[0] > F(0x7E4400u)) goto loc_001304CD;  // 0013045E jnbe 0x001304CD
    Push(c, c.ecx);  // 00130460 push ecx
    c.eax = c.esp;  // 00130461 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00130463 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 00130467 mov [eax], esi
    CallAt(c, 0x0012A8A0, 0x0013046E);  // 00130469 call 0x0012A8A0
    c.eax = R32(c.eax);  // 0013046E mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 00130470 mov esi, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00130474 add esp, 0x04
    W32(c.esp + 0x10u, c.esi);  // 00130477 mov [esp+0x10], esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013047B cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00130484 jbe 0x0013048D
        c.eax = 0x1u;  // 00130486 mov eax, 0x01
        goto loc_0013048F;  // 0013048B jmp 0x0013048F
    }
    c.eax = 0u;  // 0013048D xor eax, eax
loc_0013048F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013048F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0013049A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001304E2;  // 0013049E jnp 0x001304E2
    c.ebx = R32(c.esp + 0x68u);  // 001304A0 mov ebx, [esp+0x68]
    c.edi = R32(c.esp + 0x6Cu);  // 001304A4 mov edi, [esp+0x6C]
    c.ebp = R32(c.esp + 0x70u);  // 001304A8 mov ebp, [esp+0x70]
    Push(c, 0x64u);  // 001304AC push 0x64
    W32(c.esp + 0x20u, c.ebx);  // 001304AE mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.edi);  // 001304B2 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.ebp);  // 001304B6 mov [esp+0x28], ebp
    CallAt(c, R32(0x92222Cu), 0x001304C0);  // 001304BA call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 001304C0 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(0x5Fu)) goto loc_001304EA;  // 001304C6 jle 0x001304EA
    goto loc_001307C7;  // 001304C8 jmp 0x001307C7
loc_001304CD:
    c.ebx = R32(c.esp + 0x40u);  // 001304CD mov ebx, [esp+0x40]
    c.edi = R32(c.esp + 0x44u);  // 001304D1 mov edi, [esp+0x44]
    c.ebp = R32(c.esp + 0x48u);  // 001304D5 mov ebp, [esp+0x48]
    c.esi = R32(c.esp + 0x10u);  // 001304D9 mov esi, [esp+0x10]
    goto loc_001307C7;  // 001304DD jmp 0x001307C7
loc_001304E2:
    if ((c.ebx & 0xFF) != 0) goto loc_001307BB;  // 001304E4 jnz 0x001307BB
loc_001304EA:
    W32(c.esp + 0x10u, c.esi);  // 001304EA mov [esp+0x10], esi
    x87_push(c, double(F(c.esp + 0x10u)));  // 001304EE fld [esp+0x10]
    { uint32_t ea = (uint32_t)(0x8245E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001304F2 fmul [0x008245E4]
    FstpF(c, c.esp + 0x10u);  // 001304F8 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 001304FC mov eax, [esp+0x10]
    Push(c, c.eax);  // 00130500 push eax
    CallAt(c, 0x0011E4F0, 0x00130506);  // 00130501 call 0x0011E4F0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 00130506 movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x28u);  // 0013050C subss xmm0, [esp+0x28]
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00130512 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00130518 movss xmm2, dword ptr [esp+0x2C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x24u);  // 0013051E subss xmm1, [esp+0x24]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x20u);  // 00130524 subss xmm2, [esp+0x20]
    c.ecx = c.esp + 0x38u;  // 0013052A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0013052E push ecx
    c.edx = c.esp + 0x54u;  // 0013052F lea edx, [esp+0x54]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00130533 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00130539 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 00130541 push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 00130542 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 00130548 movss [esp+0x44], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0013054E movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00130554 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0013055A movss [esp+0x60], xmm0
    CallAt(c, R32(0x922280u), 0x00130566);  // 00130560 call [0x00922280]
    c.eax = R32(c.esp + 0x58u);  // 00130566 mov eax, [esp+0x58]
    c.ecx = R32(c.esp + 0x5Cu);  // 0013056A mov ecx, [esp+0x5C]
    c.edx = R32(c.esp + 0x60u);  // 0013056E mov edx, [esp+0x60]
    W32(c.esp + 0x40u, c.eax);  // 00130572 mov [esp+0x40], eax
    c.eax = c.esp + 0x90u;  // 00130576 lea eax, [esp+0x90]
    W32(c.esp + 0x44u, c.ecx);  // 0013057D mov [esp+0x44], ecx
    Push(c, c.eax);  // 00130581 push eax
    c.ecx = c.esp + 0x24u;  // 00130582 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00130586 push ecx
    W32(c.esp + 0x50u, c.edx);  // 00130587 mov [esp+0x50], edx
    CallAt(c, 0x0011D8B0, 0x00130590);  // 0013058B call 0x0011D8B0
    c.eax = R32(c.esp + 0x28u);  // 00130590 mov eax, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 00130594 add esp, 0x14
    if (c.eax != 0x1A0899E6u) goto loc_00130606;  // 0013059C jnz 0x00130606
    c.esi = R32(0x922EE0u);  // 0013059E mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 001305A6 jz 0x001305AD
        c.esi = c.esi + 0x4u;  // 001305A8 add esi, 0x04
        goto loc_001305AF;  // 001305AB jmp 0x001305AF
    }
    c.esi = 0u;  // 001305AD xor esi, esi
loc_001305AF:
    Push(c, 0x7FA3D4u);  // 001305AF push 0x7FA3D4
    c.ecx = c.esp + 0x14u;  // 001305B4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001305BD);  // 001305B8 call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x3u));  // 001305BD mov byte ptr [esp+0x90], 0x03
loc_001305C5:
    c.edx = c.esp + 0x34u;  // 001305C5 lea edx, [esp+0x34]
    Push(c, c.edx);  // 001305C9 push edx
    Push(c, c.eax);  // 001305CA push eax
    c.eax = c.esp + 0x24u;  // 001305CB lea eax, [esp+0x24]
    Push(c, c.eax);  // 001305CF push eax
    Push(c, c.ecx);  // 001305D0 push ecx
    c.ecx = R32(c.esi);  // 001305D1 mov ecx, [esi]
    c.eax = c.esp;  // 001305D3 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001305D5 mov [esp+0x28], esp
    Push(c, 0x120750u);  // 001305D9 push 0x120750
    Push(c, 0x0u);  // 001305DE push 0x00
    Push(c, 0x0u);  // 001305E0 push 0x00
    Push(c, 0x0u);  // 001305E2 push 0x00
    Push(c, 0x0u);  // 001305E4 push 0x00
    W32(c.eax, c.ecx);  // 001305E6 mov [eax], ecx
    CallAt(c, 0x006D1370, 0x001305ED);  // 001305E8 call 0x006D1370
    c.ecx = c.esp + 0x34u;  // 001305ED lea ecx, [esp+0x34]
    c.esp = c.esp + 0x24u;  // 001305F1 add esp, 0x24
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 001305F4 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x00130601);  // 001305FC call 0x0011D640
    goto loc_00130839;  // 00130601 jmp 0x00130839
loc_00130606:
    if (c.eax != 0x3809A4u) goto loc_00130636;  // 0013060B jnz 0x00130636
    c.esi = R32(0x922EE0u);  // 0013060D mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 00130615 jz 0x0013061C
        c.esi = c.esi + 0x4u;  // 00130617 add esi, 0x04
        goto loc_0013061E;  // 0013061A jmp 0x0013061E
    }
    c.esi = 0u;  // 0013061C xor esi, esi
loc_0013061E:
    Push(c, 0x7FA3C4u);  // 0013061E push 0x7FA3C4
    c.ecx = c.esp + 0x14u;  // 00130623 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0013062C);  // 00130627 call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 0013062C mov byte ptr [esp+0x90], 0x04
    goto loc_001305C5;  // 00130634 jmp 0x001305C5
loc_00130636:
    if (c.eax != 0x33AA34u) goto loc_00130669;  // 0013063B jnz 0x00130669
    c.esi = R32(0x922EE0u);  // 0013063D mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 00130645 jz 0x0013064C
        c.esi = c.esi + 0x4u;  // 00130647 add esi, 0x04
        goto loc_0013064E;  // 0013064A jmp 0x0013064E
    }
    c.esi = 0u;  // 0013064C xor esi, esi
loc_0013064E:
    Push(c, 0x7FA3B4u);  // 0013064E push 0x7FA3B4
    c.ecx = c.esp + 0x14u;  // 00130653 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0013065C);  // 00130657 call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 0013065C mov byte ptr [esp+0x90], 0x05
    goto loc_001305C5;  // 00130664 jmp 0x001305C5
loc_00130669:
    if (c.eax != 0x38B00Bu) goto loc_0013069C;  // 0013066E jnz 0x0013069C
    c.esi = R32(0x922EE0u);  // 00130670 mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 00130678 jz 0x0013067F
        c.esi = c.esi + 0x4u;  // 0013067A add esi, 0x04
        goto loc_00130681;  // 0013067D jmp 0x00130681
    }
    c.esi = 0u;  // 0013067F xor esi, esi
loc_00130681:
    Push(c, 0x7FA3D4u);  // 00130681 push 0x7FA3D4
    c.ecx = c.esp + 0x14u;  // 00130686 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0013068F);  // 0013068A call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 0013068F mov byte ptr [esp+0x90], 0x06
    goto loc_001305C5;  // 00130697 jmp 0x001305C5
loc_0013069C:
    if (c.eax != 0xC91154CCu) goto loc_001306CF;  // 001306A1 jnz 0x001306CF
    c.esi = R32(0x922EE0u);  // 001306A3 mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 001306AB jz 0x001306B2
        c.esi = c.esi + 0x4u;  // 001306AD add esi, 0x04
        goto loc_001306B4;  // 001306B0 jmp 0x001306B4
    }
    c.esi = 0u;  // 001306B2 xor esi, esi
loc_001306B4:
    Push(c, 0x7FA3D4u);  // 001306B4 push 0x7FA3D4
    c.ecx = c.esp + 0x14u;  // 001306B9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001306C2);  // 001306BD call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x7u));  // 001306C2 mov byte ptr [esp+0x90], 0x07
    goto loc_001305C5;  // 001306CA jmp 0x001305C5
loc_001306CF:
    if (c.eax != 0x6E35C4Cu) goto loc_00130702;  // 001306D4 jnz 0x00130702
    c.esi = R32(0x922EE0u);  // 001306D6 mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 001306DE jz 0x001306E5
        c.esi = c.esi + 0x4u;  // 001306E0 add esi, 0x04
        goto loc_001306E7;  // 001306E3 jmp 0x001306E7
    }
    c.esi = 0u;  // 001306E5 xor esi, esi
loc_001306E7:
    Push(c, 0x7FA3A0u);  // 001306E7 push 0x7FA3A0
    c.ecx = c.esp + 0x14u;  // 001306EC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x001306F5);  // 001306F0 call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x8u));  // 001306F5 mov byte ptr [esp+0x90], 0x08
    goto loc_001305C5;  // 001306FD jmp 0x001305C5
loc_00130702:
    if (c.eax != 0x3A3184u) goto loc_00130735;  // 00130707 jnz 0x00130735
    c.esi = R32(0x922EE0u);  // 00130709 mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 00130711 jz 0x00130718
        c.esi = c.esi + 0x4u;  // 00130713 add esi, 0x04
        goto loc_0013071A;  // 00130716 jmp 0x0013071A
    }
    c.esi = 0u;  // 00130718 xor esi, esi
loc_0013071A:
    Push(c, 0x7FA390u);  // 0013071A push 0x7FA390
    c.ecx = c.esp + 0x14u;  // 0013071F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00130728);  // 00130723 call 0x0011EB50
    W8(c.esp + 0x90u, uint8_t(0x9u));  // 00130728 mov byte ptr [esp+0x90], 0x09
    goto loc_001305C5;  // 00130730 jmp 0x001305C5
loc_00130735:
    if (c.eax != 0x6488A13u) goto loc_001307A4;  // 0013073A jnz 0x001307A4
    c.esi = R32(0x922EE0u);  // 0013073C mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 00130744 jz 0x0013074B
        c.esi = c.esi + 0x4u;  // 00130746 add esi, 0x04
        goto loc_0013074D;  // 00130749 jmp 0x0013074D
    }
    c.esi = 0u;  // 0013074B xor esi, esi
loc_0013074D:
    Push(c, 0x7FA37Cu);  // 0013074D push 0x7FA37C
    c.ecx = c.esp + 0x1Cu;  // 00130752 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0013075B);  // 00130756 call 0x0011EB50
    c.edx = c.esp + 0x34u;  // 0013075B lea edx, [esp+0x34]
    Push(c, c.edx);  // 0013075F push edx
    Push(c, c.eax);  // 00130760 push eax
    c.eax = c.esp + 0x24u;  // 00130761 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00130765 push eax
    Push(c, c.ecx);  // 00130766 push ecx
    c.ecx = R32(c.esi);  // 00130767 mov ecx, [esi]
    c.eax = c.esp;  // 00130769 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0013076B mov [esp+0x20], esp
    Push(c, 0x120750u);  // 0013076F push 0x120750
    Push(c, 0x0u);  // 00130774 push 0x00
    Push(c, 0x0u);  // 00130776 push 0x00
    Push(c, 0x0u);  // 00130778 push 0x00
    Push(c, 0x0u);  // 0013077A push 0x00
    W8(c.esp + 0xB4u, uint8_t(0xAu));  // 0013077C mov byte ptr [esp+0xB4], 0x0A
    W32(c.eax, c.ecx);  // 00130784 mov [eax], ecx
    CallAt(c, 0x006D1370, 0x0013078B);  // 00130786 call 0x006D1370
    c.ecx = c.esp + 0x3Cu;  // 0013078B lea ecx, [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 0013078F add esp, 0x24
    W8(c.esp + 0x90u, uint8_t(0x2u));  // 00130792 mov byte ptr [esp+0x90], 0x02
    CallAt(c, 0x0011D640, 0x0013079F);  // 0013079A call 0x0011D640
    goto loc_00130839;  // 0013079F jmp 0x00130839
loc_001307A4:
    c.edx = c.esp + 0x84u;  // 001307A4 lea edx, [esp+0x84]
    Push(c, 0x831F70u);  // 001307AB push 0x831F70
    Push(c, c.edx);  // 001307B0 push edx
    CallAt(c, 0x0011D7C0, 0x001307B6);  // 001307B1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001307B6 add esp, 0x08
    goto loc_00130839;  // 001307B9 jmp 0x00130839
loc_001307BB:
    c.edi = R32(c.esp + 0x20u);  // 001307BB mov edi, [esp+0x20]
    c.ebp = R32(c.esp + 0x24u);  // 001307BF mov ebp, [esp+0x24]
    c.ebx = R32(c.esp + 0x1Cu);  // 001307C3 mov ebx, [esp+0x1C]
loc_001307C7:
    W32(c.esp + 0x18u, c.esi);  // 001307C7 mov [esp+0x18], esi
    x87_push(c, double(F(c.esp + 0x18u)));  // 001307CB fld [esp+0x18]
    { uint32_t ea = (uint32_t)(0x8245E4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001307CF fmul [0x008245E4]
    FstpF(c, c.esp + 0x18u);  // 001307D5 fstp [esp+0x18]
    c.eax = R32(c.esp + 0x18u);  // 001307D9 mov eax, [esp+0x18]
    Push(c, c.eax);  // 001307DD push eax
    CallAt(c, 0x0011E4F0, 0x001307E3);  // 001307DE call 0x0011E4F0
    c.eax = R32(0x922EE0u);  // 001307E3 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 001307E8 add esp, 0x04
    if (c.eax != 0) {  // 001307ED jz 0x001307F4
        c.eax = c.eax + 0x4u;  // 001307EF add eax, 0x04
        goto loc_001307F6;  // 001307F2 jmp 0x001307F6
    }
    c.eax = 0u;  // 001307F4 xor eax, eax
loc_001307F6:
    c.esi = R32(c.eax);  // 001307F6 mov esi, [eax]
    Push(c, 0x18u);  // 001307F8 push 0x18
    CallAt(c, R32(0x922928u), 0x00130800);  // 001307FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00130800 add esp, 0x04
    if (c.eax != 0) {  // 00130805 jz 0x00130824
        c.ecx = c.eax + 0xCu;  // 00130807 lea ecx, [eax+0x0C]
        W32(c.eax, 0x7F49E0u);  // 0013080A mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x4u, 0x120650u);  // 00130810 mov dword ptr [eax+0x04], 0x120650
        W32(c.eax + 0x8u, c.esi);  // 00130817 mov [eax+0x08], esi
        W32(c.ecx, c.ebx);  // 0013081A mov [ecx], ebx
        W32(c.ecx + 0x4u, c.edi);  // 0013081C mov [ecx+0x04], edi
        W32(c.ecx + 0x8u, c.ebp);  // 0013081F mov [ecx+0x08], ebp
        goto loc_00130826;  // 00130822 jmp 0x00130826
    }
    c.eax = 0u;  // 00130824 xor eax, eax
loc_00130826:
    Push(c, 0x0u);  // 00130826 push 0x00
    Push(c, c.eax);  // 00130828 push eax
    Push(c, c.esi);  // 00130829 push esi
    Push(c, 0x0u);  // 0013082A push 0x00
    Push(c, 0x0u);  // 0013082C push 0x00
    Push(c, 0x0u);  // 0013082E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00130836);  // 00130830 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00130836 add esp, 0x18
loc_00130839:
    c.ecx = c.esp + 0x84u;  // 00130839 lea ecx, [esp+0x84]
    W32(c.esp + 0x90u, 0xFFFFFFFFu);  // 00130840 mov dword ptr [esp+0x90], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00130850);  // 0013084B call 0x0011D640
    c.ecx = R32(c.esp + 0x88u);  // 00130850 mov ecx, [esp+0x88]
    c.edi = Pop(c);  // 00130857 pop edi
    c.esi = Pop(c);  // 00130858 pop esi
    c.ebp = Pop(c);  // 00130859 pop ebp
    W32(c.fs_base, c.ecx);  // 0013085A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00130861 pop ebx
    c.esp = c.esp + 0x84u;  // 00130862 add esp, 0x84
    return Ret(c);  // 00130868 ret
}

// BroScr_EngineSmokeTrail (00133950): (a plane, two times) smoke from a damaged engine: a script_origin linked to tag_engine, its speed worked out from its places, and smk_trail_thick_lg_black_a played on it again and again, by the way it has gone or by a random wait, until the time is up
void BroScr_EngineSmokeTrail(X86Context& c) {
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00133950 push 0xFFFFFFFF
    Push(c, 0x36BA70u);  // 00133952 push 0x36BA70
    c.eax = R32(c.fs_base);  // 00133957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013395D push eax
    W32(c.fs_base, c.esp);  // 0013395E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00133965 sub esp, 0x44
    Push(c, c.ebp);  // 00133968 push ebp
    c.ebp = R32(c.esp + 0x58u);  // 00133969 mov ebp, [esp+0x58]
    Push(c, c.esi);  // 0013396D push esi
    Push(c, c.edi);  // 0013396E push edi
    Push(c, 0x6730AE8u);  // 0013396F push 0x6730AE8
    Push(c, c.ebp);  // 00133974 push ebp
    CallAt(c, R32(0x922188u), 0x0013397B);  // 00133975 call [0x00922188]
    LoadSS(c, 0, R32(0x83ECD8u));  // 0013397B movss xmm0, dword ptr [0x0083ECD8]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00133983 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00133989 movss xmm0, dword ptr [0x0083EB4C]
    c.esp = c.esp + 0x8u;  // 00133991 add esp, 0x08
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00133994 movss [esp+0x60], xmm0
    CallAt(c, R32(0x9223C4u), 0x001339A0);  // 0013399A call [0x009223C4]
    c.eax = c.eax + 0x2710u;  // 001339A0 add eax, 0x2710
    Push(c, 0x7FCF20u);  // 001339A5 push 0x7FCF20
    c.ecx = c.esp + 0x18u;  // 001339AA lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 001339AE mov [esp+0x10], eax
    CallAt(c, 0x0011EB50, 0x001339B7);  // 001339B2 call 0x0011EB50
    Push(c, 0x83AB88u);  // 001339B7 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 001339BC lea ecx, [esp+0x14]
    W32(c.esp + 0x5Cu, 0x0u);  // 001339C0 mov dword ptr [esp+0x5C], 0x00
    CallAt(c, 0x0011EB50, 0x001339CD);  // 001339C8 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 001339CD movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 001339D5 lea eax, [esp+0x14]
    Push(c, c.eax);  // 001339D9 push eax
    c.ecx = c.esp + 0x24u;  // 001339DA lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 001339DE push ecx
    Push(c, c.ebp);  // 001339DF push ebp
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 001339E0 mov byte ptr [esp+0x64], 0x01
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001339E5 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 001339EB movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001339F1 movss [esp+0x34], xmm0
    CallAt(c, R32(0x92261Cu), 0x001339FD);  // 001339F7 call [0x0092261C]
    c.edx = R32(c.esp + 0x2Cu);  // 001339FD mov edx, [esp+0x2C]
    c.eax = R32(c.esp + 0x30u);  // 00133A01 mov eax, [esp+0x30]
    c.ecx = R32(c.esp + 0x34u);  // 00133A05 mov ecx, [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 00133A09 mov [esp+0x38], edx
    Push(c, 0x0u);  // 00133A0D push 0x00
    c.edx = c.esp + 0x3Cu;  // 00133A0F lea edx, [esp+0x3C]
    W32(c.esp + 0x40u, c.eax);  // 00133A13 mov [esp+0x40], eax
    Push(c, c.edx);  // 00133A17 push edx
    c.eax = c.esp + 0x24u;  // 00133A18 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00133A1C push eax
    W32(c.esp + 0x4Cu, c.ecx);  // 00133A1D mov [esp+0x4C], ecx
    CallAt(c, R32(0x9222F0u), 0x00133A27);  // 00133A21 call [0x009222F0]
    Push(c, c.ebp);  // 00133A27 push ebp
    c.edi = c.eax;  // 00133A28 mov edi, eax
    CallAt(c, 0x0011DB20, 0x00133A2F);  // 00133A2A call 0x0011DB20
    c.esi = c.eax;  // 00133A2F mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00133A31 add esp, 0x1C
    if (c.esi == 0) {  // 00133A36 jnz 0x00133A3D
        c.esi = 0x922E94u;  // 00133A38 mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 00133A3D push 0x4C9E9556
    c.ecx = c.esi;  // 00133A42 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00133A49);  // 00133A44 call 0x0011DB70
    if (c.eax == 0) {  // 00133A4B jnz 0x00133A5A
        Push(c, c.eax);  // 00133A4D push eax
        Push(c, 0x4C9E9556u);  // 00133A4E push 0x4C9E9556
        c.ecx = c.esi;  // 00133A53 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00133A5A);  // 00133A55 call 0x0011EA10
    }
    c.ecx = c.esp + 0x10u;  // 00133A5A lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 00133A5E mov [eax], edi
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 00133A60 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x00133A6A);  // 00133A65 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00133A6A lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00133A6E mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00133A7B);  // 00133A76 call 0x0011D640
    Push(c, c.ebp);  // 00133A7B push ebp
    CallAt(c, 0x0011DB20, 0x00133A81);  // 00133A7C call 0x0011DB20
    c.esi = c.eax;  // 00133A81 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00133A83 add esp, 0x04
    if (c.esi == 0) {  // 00133A88 jnz 0x00133A8F
        c.esi = 0x922E94u;  // 00133A8A mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 00133A8F push 0x4C9E9556
    c.ecx = c.esi;  // 00133A94 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00133A9B);  // 00133A96 call 0x0011DB70
    if (c.eax == 0) {  // 00133A9D jnz 0x00133AAC
        Push(c, c.eax);  // 00133A9F push eax
        Push(c, 0x4C9E9556u);  // 00133AA0 push 0x4C9E9556
        c.ecx = c.esi;  // 00133AA5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00133AAC);  // 00133AA7 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00133AAC mov eax, [eax]
    Push(c, c.ebp);  // 00133AAE push ebp
    Push(c, c.eax);  // 00133AAF push eax
    CallAt(c, R32(0x9224FCu), 0x00133AB6);  // 00133AB0 call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00133AB6 add esp, 0x08
    c.edi = 0x2u;  // 00133AB9 mov edi, 0x02
    // 00133ABE mov edi, edi (filler)
loc_00133AC0:
    Push(c, c.ebp);  // 00133AC0 push ebp
    CallAt(c, R32(0x922B38u), 0x00133AC7);  // 00133AC1 call [0x00922B38]
    x87_push(c, double(F(0x83EB90u)));  // 00133AC7 fld [0x0083EB90]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00133ACD fxch st1
    c.esp = c.esp + 0x4u;  // 00133ACF add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00133AD2 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00133AD4 fstp st0
    if (da > db) {  // 00133AD6 jbe 0x00133ADF
        c.eax = 0x1u;  // 00133AD8 mov eax, 0x01
        goto loc_00133AE1;  // 00133ADD jmp 0x00133AE1
    }
    c.eax = 0u;  // 00133ADF xor eax, eax
loc_00133AE1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00133AE1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00133AEC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133CDA;  // 00133AF0 jnp 0x00133CDA
    CallAt(c, R32(0x9223C4u), 0x00133AFC);  // 00133AF6 call [0x009223C4]
    c.edx = R32(c.esp + 0xCu);  // 00133AFC mov edx, [esp+0x0C]
    c.ecx = 0u;  // 00133B00 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) > int32_t(c.eax)) ? 1u : 0u);  // 00133B04 setnle cl
    c.eax = c.ecx;  // 00133B07 mov eax, ecx
    if (c.eax == 0) goto loc_00133CDA;  // 00133B0B jz 0x00133CDA
    Push(c, c.ebp);  // 00133B11 push ebp
    CallAt(c, 0x0011DB20, 0x00133B17);  // 00133B12 call 0x0011DB20
    c.esi = c.eax;  // 00133B17 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00133B19 add esp, 0x04
    if (c.esi == 0) {  // 00133B1E jnz 0x00133B25
        c.esi = 0x922E94u;  // 00133B20 mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 00133B25 push 0x4C9E9556
    c.ecx = c.esi;  // 00133B2A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00133B31);  // 00133B2C call 0x0011DB70
    if (c.eax == 0) {  // 00133B33 jnz 0x00133B42
        Push(c, c.eax);  // 00133B35 push eax
        Push(c, 0x4C9E9556u);  // 00133B36 push 0x4C9E9556
        c.ecx = c.esi;  // 00133B3B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00133B42);  // 00133B3D call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 00133B42 mov edx, [eax]
    Push(c, c.edx);  // 00133B44 push edx
    c.eax = c.esp + 0x3Cu;  // 00133B45 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00133B49 push eax
    CallAt(c, R32(0x922B20u), 0x00133B50);  // 00133B4A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00133B50 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00133B52 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00133B56 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00133B59 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 00133B5D mov eax, [eax+0x08]
    Push(c, 0x3D4CCCCDu);  // 00133B60 push 0x3D4CCCCD
    W32(c.esp + 0x34u, c.eax);  // 00133B65 mov [esp+0x34], eax
    CallAt(c, 0x0011E4F0, 0x00133B6E);  // 00133B69 call 0x0011E4F0
    Push(c, c.ebp);  // 00133B6E push ebp
    CallAt(c, 0x0011DB20, 0x00133B74);  // 00133B6F call 0x0011DB20
    c.esi = c.eax;  // 00133B74 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00133B76 add esp, 0x10
    if (c.esi == 0) {  // 00133B7B jnz 0x00133B82
        c.esi = 0x922E94u;  // 00133B7D mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 00133B82 push 0x4C9E9556
    c.ecx = c.esi;  // 00133B87 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00133B8E);  // 00133B89 call 0x0011DB70
    if (c.eax == 0) {  // 00133B90 jnz 0x00133B9F
        Push(c, c.eax);  // 00133B92 push eax
        Push(c, 0x4C9E9556u);  // 00133B93 push 0x4C9E9556
        c.ecx = c.esi;  // 00133B98 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00133B9F);  // 00133B9A call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00133B9F mov ecx, [eax]
    Push(c, c.ecx);  // 00133BA1 push ecx
    c.edx = c.esp + 0x48u;  // 00133BA2 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00133BA6 push edx
    CallAt(c, R32(0x922B20u), 0x00133BAD);  // 00133BA7 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00133BAD mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 00133BAF mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00133BB3 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 00133BB6 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00133BBA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 00133BBD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00133BC1 push ecx
    c.edx = c.esp + 0x2Cu;  // 00133BC2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00133BC6 push edx
    W32(c.esp + 0x44u, c.eax);  // 00133BC7 mov [esp+0x44], eax
    CallAt(c, R32(0x922268u), 0x00133BD1);  // 00133BCB call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0x70u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00133BD1 fadd [esp+0x70]
    Push(c, c.ebp);  // 00133BD5 push ebp
    FstpF(c, c.esp + 0x74u);  // 00133BD6 fstp [esp+0x74]
    CallAt(c, R32(0x922B38u), 0x00133BE0);  // 00133BDA call [0x00922B38]
    x87_push(c, double(F(0x83EB20u)));  // 00133BE0 fld [0x0083EB20]
    c.esp = c.esp + 0x14u;  // 00133BE6 add esp, 0x14
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00133BE9 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00133BEB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00133BED fstp st0
    if (da > db) {  // 00133BEF jbe 0x00133BF8
        c.eax = 0x1u;  // 00133BF1 mov eax, 0x01
        goto loc_00133BFA;  // 00133BF6 jmp 0x00133BFA
    }
    c.eax = 0u;  // 00133BF8 xor eax, eax
loc_00133BFA:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00133BFA cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00133C05 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133AC0;  // 00133C09 jnp 0x00133AC0
    c.ecx = R32(c.esp + 0x60u);  // 00133C0F mov ecx, [esp+0x60]
    c.eax = R32(c.esp + 0x1Cu);  // 00133C13 mov eax, [esp+0x1C]
    W32(c.esp + 0x18u, c.ecx);  // 00133C17 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 00133C1B movss xmm0, dword ptr [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 00133C21 mov [esp+0x10], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x10u)) {  // 00133C2A jbe 0x00133C33
        c.eax = 0x1u;  // 00133C2C mov eax, 0x01
        goto loc_00133C35;  // 00133C31 jmp 0x00133C35
    }
    c.eax = 0u;  // 00133C33 xor eax, eax
loc_00133C35:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00133C35 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00133C40 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00133AC0;  // 00133C44 jnp 0x00133AC0
    Push(c, c.ebp);  // 00133C4A push ebp
    CallAt(c, R32(0x922B38u), 0x00133C51);  // 00133C4B call [0x00922B38]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00133C51 fstp st0
    c.esp = c.esp + 0x4u;  // 00133C53 add esp, 0x04
    Push(c, 0x7FCF04u);  // 00133C56 push 0x7FCF04
    c.ecx = c.esp + 0x18u;  // 00133C5B lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00133C64);  // 00133C5F call 0x0011EB50
    Push(c, c.ebp);  // 00133C64 push ebp
    W32(c.esp + 0x5Cu, c.edi);  // 00133C65 mov [esp+0x5C], edi
    CallAt(c, 0x0011DB20, 0x00133C6E);  // 00133C69 call 0x0011DB20
    c.esi = c.eax;  // 00133C6E mov esi, eax
    c.esp = c.esp + 0x4u;  // 00133C70 add esp, 0x04
    if (c.esi == 0) {  // 00133C75 jnz 0x00133C7C
        c.esi = 0x922E94u;  // 00133C77 mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 00133C7C push 0x4C9E9556
    c.ecx = c.esi;  // 00133C81 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00133C88);  // 00133C83 call 0x0011DB70
    if (c.eax == 0) {  // 00133C8A jnz 0x00133C99
        Push(c, c.eax);  // 00133C8C push eax
        Push(c, 0x4C9E9556u);  // 00133C8D push 0x4C9E9556
        c.ecx = c.esi;  // 00133C92 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00133C99);  // 00133C94 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00133C99 mov eax, [eax]
    Push(c, 0x0u);  // 00133C9B push 0x00
    Push(c, 0x0u);  // 00133C9D push 0x00
    Push(c, 0x0u);  // 00133C9F push 0x00
    c.edx = c.esp + 0x20u;  // 00133CA1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00133CA5 push edx
    Push(c, c.eax);  // 00133CA6 push eax
    CallAt(c, R32(0x9221DCu), 0x00133CAD);  // 00133CA7 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00133CAD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00133CB0 lea ecx, [esp+0x14]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00133CB4 mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00133CC1);  // 00133CBC call 0x0011D640
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 00133CC1 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ECD8u);  // 00133CC7 subss xmm0, [0x0083ECD8]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00133CCF movss [esp+0x60], xmm0
    goto loc_00133AC0;  // 00133CD5 jmp 0x00133AC0
loc_00133CDA:
    CallAt(c, R32(0x9223C4u), 0x00133CE0);  // 00133CDA call [0x009223C4]
    c.edx = R32(c.esp + 0xCu);  // 00133CE0 mov edx, [esp+0x0C]
    c.ecx = 0u;  // 00133CE4 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edx) > int32_t(c.eax)) ? 1u : 0u);  // 00133CE8 setnle cl
    c.eax = c.ecx;  // 00133CEB mov eax, ecx
    if (c.eax == 0) goto loc_00133D97;  // 00133CEF jz 0x00133D97
    c.edi = 0x3u;  // 00133CF5 mov edi, 0x03
    // 00133CFA lea ebx, [ebx] (filler)
loc_00133D00:
    Push(c, 0x7FCF04u);  // 00133D00 push 0x7FCF04
    c.ecx = c.esp + 0x1Cu;  // 00133D05 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00133D0E);  // 00133D09 call 0x0011EB50
    Push(c, c.ebp);  // 00133D0E push ebp
    W32(c.esp + 0x5Cu, c.edi);  // 00133D0F mov [esp+0x5C], edi
    CallAt(c, 0x0011DB20, 0x00133D18);  // 00133D13 call 0x0011DB20
    c.esi = c.eax;  // 00133D18 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00133D1A add esp, 0x04
    if (c.esi == 0) {  // 00133D1F jnz 0x00133D26
        c.esi = 0x922E94u;  // 00133D21 mov esi, 0x922E94
    }
    Push(c, 0x4C9E9556u);  // 00133D26 push 0x4C9E9556
    c.ecx = c.esi;  // 00133D2B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00133D32);  // 00133D2D call 0x0011DB70
    if (c.eax == 0) {  // 00133D34 jnz 0x00133D43
        Push(c, c.eax);  // 00133D36 push eax
        Push(c, 0x4C9E9556u);  // 00133D37 push 0x4C9E9556
        c.ecx = c.esi;  // 00133D3C mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00133D43);  // 00133D3E call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00133D43 mov eax, [eax]
    Push(c, 0x0u);  // 00133D45 push 0x00
    Push(c, 0x0u);  // 00133D47 push 0x00
    Push(c, 0x0u);  // 00133D49 push 0x00
    c.edx = c.esp + 0x24u;  // 00133D4B lea edx, [esp+0x24]
    Push(c, c.edx);  // 00133D4F push edx
    Push(c, c.eax);  // 00133D50 push eax
    CallAt(c, R32(0x9221DCu), 0x00133D57);  // 00133D51 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00133D57 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00133D5A lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 00133D5E mov dword ptr [esp+0x58], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00133D6B);  // 00133D66 call 0x0011D640
    Push(c, 0x3E99999Au);  // 00133D6B push 0x3E99999A
    CallAt(c, R32(0x922230u), 0x00133D76);  // 00133D70 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBF8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00133D76 fadd [0x0083EBF8]
    FstpF(c, c.esp);  // 00133D7C fstp [esp]
    CallAt(c, 0x0011E4F0, 0x00133D84);  // 00133D7F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00133D84 add esp, 0x04
    CallAt(c, R32(0x9223C4u), 0x00133D8D);  // 00133D87 call [0x009223C4]
    if (int32_t(R32(c.esp + 0xCu)) > int32_t(c.eax)) goto loc_00133D00;  // 00133D91 jnle 0x00133D00
loc_00133D97:
    c.ecx = R32(c.esp + 0x50u);  // 00133D97 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 00133D9B pop edi
    c.esi = Pop(c);  // 00133D9C pop esi
    W32(c.fs_base, c.ecx);  // 00133D9D mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 00133DA4 pop ebp
    c.esp = c.esp + 0x50u;  // 00133DA5 add esp, 0x50
    return Ret(c);  // 00133DA8 ret
}

// BroScr_PlayerHopSplineMath (00135870): (the points, a count, the result) the places of a wall hop spread evenly along the line through its points: each point copied or put at its share of the whole length, piece by piece, and appended to the result
void BroScr_PlayerHopSplineMath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x922EE0u);  // 00135870 mov eax, [0x00922EE0]
    c.esp = c.esp - 0xC4u;  // 00135875 sub esp, 0xC4
    ua = c.eax;
    Push(c, c.esi);  // 0013587D push esi
    Push(c, c.edi);  // 0013587E push edi
    if (ua != 0) {  // 0013587F jz 0x00135886
        c.esi = c.eax + 0x4u;  // 00135881 lea esi, [eax+0x04]
        goto loc_00135888;  // 00135884 jmp 0x00135888
    }
    c.esi = 0u;  // 00135886 xor esi, esi
loc_00135888:
    c.eax = c.esp + 0x40u;  // 00135888 lea eax, [esp+0x40]
    Push(c, 0x824638u);  // 0013588C push 0x824638
    Push(c, c.eax);  // 00135891 push eax
    CallAt(c, 0x0011D890, 0x00135897);  // 00135892 call 0x0011D890
    c.ecx = R32(c.eax);  // 00135897 mov ecx, [eax]
    c.edx = R32(c.esi);  // 00135899 mov edx, [esi]
    Push(c, c.ecx);  // 0013589B push ecx
    Push(c, c.edx);  // 0013589C push edx
    CallAt(c, R32(0x9221A4u), 0x001358A3);  // 0013589D call [0x009221A4]
    c.esi = R32(c.esp + 0xE0u);  // 001358A3 mov esi, [esp+0xE0]
    c.eax = R32(c.esi + 0x8u);  // 001358AA mov eax, [esi+0x08]
    c.esp = c.esp + 0x10u;  // 001358AD add esp, 0x10
    if (c.eax <= 0x1u) {  // 001358B3 jnbe 0x001358C0
        Push(c, 0x5u);  // 001358B5 push 0x05
        Push(c, 0x2u);  // 001358B7 push 0x02
        c.ecx = c.esi;  // 001358B9 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x001358C0);  // 001358BB call 0x0045CDE0
    }
    c.ecx = R32(c.esi + 0x8u);  // 001358C0 mov ecx, [esi+0x08]
    ua = c.ecx;
    c.eax = R32(c.esi);  // 001358C5 mov eax, [esi]
    c.edi = c.eax + 0xCu;  // 001358C7 lea edi, [eax+0x0C]
    if (int32_t(ua) == 0) {  // 001358CA jnbe 0x001358D9
        Push(c, 0x4u);  // 001358CC push 0x04
        Push(c, 0x1u);  // 001358CE push 0x01
        c.ecx = c.esi;  // 001358D0 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x001358D7);  // 001358D2 call 0x0045CDE0
        c.eax = R32(c.esi);  // 001358D7 mov eax, [esi]
    }
    Push(c, c.edi);  // 001358D9 push edi
    Push(c, c.eax);  // 001358DA push eax
    CallAt(c, R32(0x922268u), 0x001358E1);  // 001358DB call [0x00922268]
    c.eax = R32(c.esi + 0x8u);  // 001358E1 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 001358E4 add esp, 0x08
    ua = c.eax;
    FstpF(c, c.esp + 0xB0u);  // 001358E9 fstp [esp+0xB0]
    if (int32_t(ua) == 0) {  // 001358F0 jnbe 0x001358FD
        Push(c, 0x4u);  // 001358F2 push 0x04
        Push(c, 0x1u);  // 001358F4 push 0x01
        c.ecx = c.esi;  // 001358F6 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x001358FD);  // 001358F8 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 001358FD mov eax, [esi]
    c.ecx = R32(c.eax);  // 001358FF mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00135901 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00135905 mov edx, [eax+0x04]
    W32(c.esp + 0x54u, c.edx);  // 00135908 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x8u);  // 0013590C mov ecx, [eax+0x08]
    W32(c.esp + 0x58u, c.ecx);  // 0013590F mov [esp+0x58], ecx
    c.ecx = R32(c.esi + 0x8u);  // 00135913 mov ecx, [esi+0x08]
    if (int32_t(c.ecx) == 0) {  // 00135918 jnbe 0x00135927
        Push(c, 0x4u);  // 0013591A push 0x04
        Push(c, 0x1u);  // 0013591C push 0x01
        c.ecx = c.esi;  // 0013591E mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x00135925);  // 00135920 call 0x0045CDE0
        c.eax = R32(c.esi);  // 00135925 mov eax, [esi]
    }
    c.edx = R32(c.eax);  // 00135927 mov edx, [eax]
    W32(c.esp + 0x8u, c.edx);  // 00135929 mov [esp+0x08], edx
    c.ecx = R32(c.eax + 0x4u);  // 0013592D mov ecx, [eax+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00135930 mov [esp+0x0C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00135934 mov edx, [eax+0x08]
    c.eax = R32(c.esi + 0x8u);  // 00135937 mov eax, [esi+0x08]
    ua = c.eax;
    W32(c.esp + 0x10u, c.edx);  // 0013593C mov [esp+0x10], edx
    if (int32_t(ua) <= 0) goto loc_001359BF;  // 00135940 jle 0x001359BF
    Push(c, c.ebx);  // 00135942 push ebx
    c.ebx = 0u;  // 00135943 xor ebx, ebx
    Push(c, c.ebp);  // 00135945 push ebp
    W32(c.esp + 0x40u, c.ebx);  // 00135946 mov [esp+0x40], ebx
    c.ebp = 0x4u;  // 0013594A mov ebp, 0x04
loc_00135950:
    c.ecx = c.ebp - 0x4u;  // 00135950 lea ecx, [ebp-0x04]
    c.edx = c.eax - 0x1u;  // 00135953 lea edx, [eax-0x01]
    ua = c.ecx; ub = c.edx;
    c.ecx = c.ebp - 0x4u;  // 00135958 lea ecx, [ebp-0x04]
    if (ua != ub) goto loc_001359C8;  // 0013595B jnz 0x001359C8
    if (c.ecx >= c.eax) {  // 0013595F jb 0x0013596D
        Push(c, c.ebp);  // 00135961 push ebp
        c.edx = c.ebp - 0x3u;  // 00135962 lea edx, [ebp-0x03]
        Push(c, c.edx);  // 00135965 push edx
        c.ecx = c.esi;  // 00135966 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x0013596D);  // 00135968 call 0x0045CDE0
    }
    c.edi = R32(c.esi);  // 0013596D mov edi, [esi]
    c.ecx = R32(c.esp + 0xE4u);  // 0013596F mov ecx, [esp+0xE4]
    c.edi = c.edi + c.ebx;  // 00135976 add edi, ebx
    c.ebx = R32(c.ecx + 0x8u);  // 00135978 mov ebx, [ecx+0x08]
    c.eax = c.ebx + 0x4u;  // 0013597B lea eax, [ebx+0x04]
    Push(c, c.eax);  // 0013597E push eax
    c.edx = c.ebx + 0x1u;  // 0013597F lea edx, [ebx+0x01]
    Push(c, c.edx);  // 00135982 push edx
    CallAt(c, 0x0045CDE0, 0x00135988);  // 00135983 call 0x0045CDE0
    c.ecx = R32(c.esp + 0xE4u);  // 00135988 mov ecx, [esp+0xE4]
    c.edx = R32(c.ecx);  // 0013598F mov edx, [ecx]
    c.ecx = R32(c.edi);  // 00135991 mov ecx, [edi]
    c.eax = c.ebx + c.ebx * 2;  // 00135993 lea eax, [ebx+ebx*2]
    c.ebx = R32(c.esp + 0x40u);  // 00135996 mov ebx, [esp+0x40]
    c.eax = c.edx + c.eax * 4;  // 0013599A lea eax, [edx+eax*4]
    W32(c.eax, c.ecx);  // 0013599D mov [eax], ecx
    c.edx = R32(c.edi + 0x4u);  // 0013599F mov edx, [edi+0x04]
    W32(c.eax + 0x4u, c.edx);  // 001359A2 mov [eax+0x04], edx
    c.ecx = R32(c.edi + 0x8u);  // 001359A5 mov ecx, [edi+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 001359A8 mov [eax+0x08], ecx
loc_001359AB:
    c.eax = R32(c.esi + 0x8u);  // 001359AB mov eax, [esi+0x08]
    c.ebp = c.ebp + 1u;  // 001359AE inc ebp
    c.ebx = c.ebx + 0xCu;  // 001359AF add ebx, 0x0C
    c.edx = c.ebp - 0x4u;  // 001359B2 lea edx, [ebp-0x04]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x40u, c.ebx);  // 001359B7 mov [esp+0x40], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_00135950;  // 001359BB jl 0x00135950
    c.ebp = Pop(c);  // 001359BD pop ebp
    c.ebx = Pop(c);  // 001359BE pop ebx
loc_001359BF:
    c.edi = Pop(c);  // 001359BF pop edi
    c.esi = Pop(c);  // 001359C0 pop esi
    c.esp = c.esp + 0xC4u;  // 001359C1 add esp, 0xC4
    return Ret(c);  // 001359C7 ret
loc_001359C8:
    if (c.ecx >= c.eax) {  // 001359CA jb 0x001359D8
        Push(c, c.ebp);  // 001359CC push ebp
        c.edx = c.ebp - 0x3u;  // 001359CD lea edx, [ebp-0x03]
        Push(c, c.edx);  // 001359D0 push edx
        c.ecx = c.esi;  // 001359D1 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x001359D8);  // 001359D3 call 0x0045CDE0
    }
    c.edx = R32(c.esi + 0x8u);  // 001359D8 mov edx, [esi+0x08]
    c.eax = R32(c.esi);  // 001359DB mov eax, [esi]
    c.ecx = c.ebp - 0x3u;  // 001359DD lea ecx, [ebp-0x03]
    ua = c.ecx; ub = c.edx;
    c.edi = c.ebx + c.eax * 1;  // 001359E2 lea edi, [ebx+eax*1]
    if (ua < ub) {  // 001359E5 jnb 0x001359ED
        c.eax = c.ebx + c.eax * 1 + 0xCu;  // 001359E7 lea eax, [ebx+eax*1+0x0C]
        goto loc_00135A02;  // 001359EB jmp 0x00135A02
    }
    c.eax = c.ebp - 0x2u;  // 001359ED lea eax, [ebp-0x02]
    c.ecx = c.eax + 0x3u;  // 001359F0 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 001359F3 push ecx
    Push(c, c.eax);  // 001359F4 push eax
    c.ecx = c.esi;  // 001359F5 mov ecx, esi
    CallAt(c, 0x0045CDE0, 0x001359FC);  // 001359F7 call 0x0045CDE0
    c.edx = R32(c.esi);  // 001359FC mov edx, [esi]
    c.eax = c.ebx + c.edx * 1 + 0xCu;  // 001359FE lea eax, [ebx+edx*1+0x0C]
loc_00135A02:
    LoadSS(c, 0, R32(c.eax));  // 00135A02 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi);  // 00135A06 subss xmm0, [edi]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00135A0A movss [esp+0x70], xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00135A10 movss xmm0, dword ptr [eax+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x4u);  // 00135A15 subss xmm0, [edi+0x04]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00135A1A movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00135A20 movss xmm0, dword ptr [eax+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edi + 0x8u);  // 00135A25 subss xmm0, [edi+0x08]
    c.eax = R32(c.esp + 0x70u);  // 00135A2A mov eax, [esp+0x70]
    c.ecx = R32(c.esp + 0x74u);  // 00135A2E mov ecx, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00135A32 movss [esp+0x78], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00135A38 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0xDCu);  // 00135A40 divss xmm0, [esp+0xDC]
    c.edx = R32(c.esp + 0x78u);  // 00135A49 mov edx, [esp+0x78]
    W32(c.esp + 0x7Cu, c.eax);  // 00135A4D mov [esp+0x7C], eax
    c.xmm[1] = c.xmm[0];  // 00135A51 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x7Cu));  // 00135A54 mulss xmm1, [esp+0x7C]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 00135A5A movss [esp+0x4C], xmm1
    c.xmm[1] = c.xmm[0];  // 00135A60 movaps xmm1, xmm0
    c.eax = c.esp + 0x4Cu;  // 00135A63 lea eax, [esp+0x4C]
    W32(c.esp + 0x80u, c.ecx);  // 00135A67 mov [esp+0x80], ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x80u));  // 00135A6E mulss xmm1, [esp+0x80]
    W32(c.esp + 0x84u, c.edx);  // 00135A77 mov [esp+0x84], edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x84u));  // 00135A7E mulss xmm0, [esp+0x84]
    Push(c, c.eax);  // 00135A87 push eax
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 00135A88 movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00135A8E movss [esp+0x58], xmm0
    CallAt(c, R32(0x922270u), 0x00135A9A);  // 00135A94 call [0x00922270]
    c.ecx = R32(c.esi + 0x8u);  // 00135A9A mov ecx, [esi+0x08]
    c.eax = c.ebp - 0x4u;  // 00135A9D lea eax, [ebp-0x04]
    c.esp = c.esp + 0x4u;  // 00135AA0 add esp, 0x04
    ua = c.eax; ub = c.ecx;
    FstpF(c, c.esp + 0xB4u);  // 00135AA5 fstp [esp+0xB4]
    if (ua >= ub) {  // 00135AAC jb 0x00135ABA
        Push(c, c.ebp);  // 00135AAE push ebp
        c.eax = c.ebp - 0x3u;  // 00135AAF lea eax, [ebp-0x03]
        Push(c, c.eax);  // 00135AB2 push eax
        c.ecx = c.esi;  // 00135AB3 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x00135ABA);  // 00135AB5 call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 00135ABA mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 00135ABC mov ecx, [eax+ebx*1]
    c.edx = R32(c.eax + c.ebx * 1 + 0x4u);  // 00135ABF mov edx, [eax+ebx*1+0x04]
    c.eax = c.eax + c.ebx;  // 00135AC3 add eax, ebx
    c.eax = R32(c.eax + 0x8u);  // 00135AC5 mov eax, [eax+0x08]
    W32(c.esp + 0x20u, c.ecx);  // 00135AC8 mov [esp+0x20], ecx
    c.ecx = R32(c.esp + 0xDCu);  // 00135ACC mov ecx, [esp+0xDC]
    W32(c.esp + 0x24u, c.edx);  // 00135AD3 mov [esp+0x24], edx
    W32(c.esp + 0x28u, c.eax);  // 00135AD7 mov [esp+0x28], eax
    W32(c.esp + 0x3Cu, 0x0u);  // 00135ADB mov dword ptr [esp+0x3C], 0x00
    W32(c.esp + 0xA4u, c.ecx);  // 00135AE3 mov [esp+0xA4], ecx
    // 00135AEA lea ebx, [ebx] (filler)
loc_00135AF0:
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0x3Cu)));  // 00135AF0 cvtsi2ss xmm0, [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0xA4u));  // 00135AF6 movss xmm1, dword ptr [esp+0xA4]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00135B02 jbe 0x00135B0B
        c.eax = 0x1u;  // 00135B04 mov eax, 0x01
        goto loc_00135B0D;  // 00135B09 jmp 0x00135B0D
    }
    c.eax = 0u;  // 00135B0B xor eax, eax
loc_00135B0D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00135B0D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00135B18 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_001359AB;  // 00135B1C jnp 0x001359AB
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00135B22 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 00135B28 addss xmm0, [esp+0x4C]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00135B2E movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00135B37 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 00135B3D addss xmm0, [esp+0x50]
    c.edx = R32(c.esp + 0x88u);  // 00135B43 mov edx, [esp+0x88]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 00135B4A movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00135B53 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x54u));  // 00135B59 addss xmm0, [esp+0x54]
    c.eax = R32(c.esp + 0x8Cu);  // 00135B5F mov eax, [esp+0x8C]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 00135B66 movss [esp+0x90], xmm0
    c.ecx = R32(c.esp + 0x90u);  // 00135B6F mov ecx, [esp+0x90]
    W32(c.esp + 0x20u, c.edx);  // 00135B76 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00135B7A movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 00135B80 subss xmm0, [esp+0x10]
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00135B86 movss [esp+0xBC], xmm0
    W32(c.esp + 0x24u, c.eax);  // 00135B8F mov [esp+0x24], eax
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 00135B93 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 00135B99 subss xmm0, [esp+0x14]
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 00135B9F movss [esp+0xC0], xmm0
    W32(c.esp + 0x28u, c.ecx);  // 00135BA8 mov [esp+0x28], ecx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00135BAC movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 00135BB2 subss xmm0, [esp+0x18]
    c.edx = c.esp + 0xBCu;  // 00135BB8 lea edx, [esp+0xBC]
    Push(c, c.edx);  // 00135BBF push edx
    c.eax = c.esp + 0x68u;  // 00135BC0 lea eax, [esp+0x68]
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 00135BC4 movss [esp+0xC8], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00135BCD movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 00135BD5 push eax
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00135BD6 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00135BDC movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00135BE2 movss [esp+0x74], xmm0
    CallAt(c, R32(0x922280u), 0x00135BEE);  // 00135BE8 call [0x00922280]
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00135BEE movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 00135BF4 subss xmm0, [esp+0x18]
    c.edx = R32(c.esp + 0x70u);  // 00135BFA mov edx, [esp+0x70]
    c.ecx = R32(c.esp + 0x6Cu);  // 00135BFE mov ecx, [esp+0x6C]
    c.eax = R32(c.esp + 0x74u);  // 00135C02 mov eax, [esp+0x74]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 00135C06 movss [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00135C0F movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x1Cu);  // 00135C15 subss xmm0, [esp+0x1C]
    W32(c.esp + 0x38u, c.edx);  // 00135C1B mov [esp+0x38], edx
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00135C1F movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00135C28 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x20u);  // 00135C2E subss xmm0, [esp+0x20]
    W32(c.esp + 0x34u, c.ecx);  // 00135C34 mov [esp+0x34], ecx
    c.ecx = R32(c.esp + 0xBCu);  // 00135C38 mov ecx, [esp+0xBC]
    c.edx = c.esp + 0xD0u;  // 00135C3F lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00135C46 push edx
    W32(c.esp + 0x40u, c.eax);  // 00135C47 mov [esp+0x40], eax
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 00135C4B movss [esp+0xDC], xmm0
    W32(c.esp + 0x50u, c.ecx);  // 00135C54 mov [esp+0x50], ecx
    CallAt(c, R32(0x922270u), 0x00135C5E);  // 00135C58 call [0x00922270]
    { uint32_t ea = (uint32_t)(c.esp + 0xC4u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Div(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00135C5E fdiv [esp+0xC4]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00135C65 movss xmm0, dword ptr [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x50u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00135C6B fmul [esp+0x50]
    FstpF(c, c.esp + 0xA0u);  // 00135C6F fstp [esp+0xA0]
    c.eax = R32(c.esp + 0xA0u);  // 00135C76 mov eax, [esp+0xA0]
    W32(c.esp + 0x50u, c.eax);  // 00135C7D mov [esp+0x50], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x50u));  // 00135C81 mulss xmm0, [esp+0x50]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00135C87 movss [esp+0xA4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00135C90 movss xmm0, dword ptr [esp+0x3C]
    W32(c.esp + 0x44u, c.eax);  // 00135C96 mov [esp+0x44], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 00135C9A mulss xmm0, [esp+0x44]
    W32(c.esp + 0xA8u, c.xmm[0].u[0]);  // 00135CA0 movss [esp+0xA8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00135CA9 movss xmm0, dword ptr [esp+0x40]
    c.ecx = R32(c.esp + 0xA8u);  // 00135CAF mov ecx, [esp+0xA8]
    W32(c.esp + 0x28u, c.eax);  // 00135CB6 mov [esp+0x28], eax
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 00135CBA mulss xmm0, [esp+0x28]
    c.eax = R32(c.esp + 0xA4u);  // 00135CC0 mov eax, [esp+0xA4]
    W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 00135CC7 movss [esp+0xAC], xmm0
    c.edx = R32(c.esp + 0xACu);  // 00135CD0 mov edx, [esp+0xAC]
    W32(c.esp + 0x38u, c.eax);  // 00135CD7 mov [esp+0x38], eax
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00135CDB movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00135CE1 addss xmm0, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.ecx);  // 00135CE7 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 00135CEB mov [esp+0x40], edx
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 00135CEF movss [esp+0xB4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 00135CF8 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00135CFE addss xmm0, [esp+0x20]
    c.eax = R32(c.esp + 0xB4u);  // 00135D04 mov eax, [esp+0xB4]
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 00135D0B movss [esp+0xB8], xmm0
    c.ecx = R32(c.esp + 0xB8u);  // 00135D14 mov ecx, [esp+0xB8]
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00135D1B movss xmm0, dword ptr [esp+0x40]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x24u));  // 00135D21 addss xmm0, [esp+0x24]
    W32(c.esp + 0x1Cu, c.eax);  // 00135D27 mov [esp+0x1C], eax
    c.eax = c.esp + 0x1Cu;  // 00135D2B lea eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 00135D2F mov [esp+0x20], ecx
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 00135D33 movss [esp+0xBC], xmm0
    c.edx = R32(c.esp + 0xBCu);  // 00135D3C mov edx, [esp+0xBC]
    Push(c, c.eax);  // 00135D43 push eax
    c.ecx = c.esp + 0x68u;  // 00135D44 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 00135D48 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 00135D49 mov [esp+0x2C], edx
    CallAt(c, R32(0x922268u), 0x00135D53);  // 00135D4D call [0x00922268]
    c.ecx = R32(c.esp + 0xF4u);  // 00135D53 mov ecx, [esp+0xF4]
    c.esp = c.esp + 0x14u;  // 00135D5A add esp, 0x14
    W32(c.esp + 0x1Cu, c.ecx);  // 00135D5D mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00135D61 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00135D6E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    FstpF(c, c.esp + 0x48u);  // 00135D72 fstp [esp+0x48]
    if (!EvenParity(ua & ub)) goto loc_00135DAB;  // 00135D76 jnp 0x00135DAB
    c.edx = R32(c.esp + 0x48u);  // 00135D78 mov edx, [esp+0x48]
    W32(c.esp + 0x1Cu, c.ecx);  // 00135D7C mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00135D80 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x38u, c.edx);  // 00135D86 mov [esp+0x38], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x38u)) {  // 00135D8F jbe 0x00135D98
        c.eax = 0x1u;  // 00135D91 mov eax, 0x01
        goto loc_00135D9A;  // 00135D96 jmp 0x00135D9A
    }
    c.eax = 0u;  // 00135D98 xor eax, eax
loc_00135D9A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00135D9A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00135DA5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00135DFC;  // 00135DA9 jp 0x00135DFC
loc_00135DAB:
    c.eax = R32(c.esp + 0x10u);  // 00135DAB mov eax, [esp+0x10]
    c.ebx = R32(c.esp + 0xE4u);  // 00135DAF mov ebx, [esp+0xE4]
    c.edi = R32(c.ebx + 0x8u);  // 00135DB6 mov edi, [ebx+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 00135DB9 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00135DBD mov edx, [esp+0x18]
    W32(c.esp + 0x58u, c.eax);  // 00135DC1 mov [esp+0x58], eax
    W32(c.esp + 0x5Cu, c.ecx);  // 00135DC5 mov [esp+0x5C], ecx
    c.eax = c.edi + 0x4u;  // 00135DC9 lea eax, [edi+0x04]
    Push(c, c.eax);  // 00135DCC push eax
    c.ecx = c.edi + 0x1u;  // 00135DCD lea ecx, [edi+0x01]
    Push(c, c.ecx);  // 00135DD0 push ecx
    c.ecx = c.ebx;  // 00135DD1 mov ecx, ebx
    W32(c.esp + 0x68u, c.edx);  // 00135DD3 mov [esp+0x68], edx
    CallAt(c, 0x0045CDE0, 0x00135DDC);  // 00135DD7 call 0x0045CDE0
    c.eax = R32(c.ebx);  // 00135DDC mov eax, [ebx]
    c.ecx = R32(c.esp + 0x10u);  // 00135DDE mov ecx, [esp+0x10]
    c.ebx = R32(c.esp + 0x40u);  // 00135DE2 mov ebx, [esp+0x40]
    c.edx = c.edi + c.edi * 2;  // 00135DE6 lea edx, [edi+edi*2]
    c.eax = c.eax + c.edx * 4;  // 00135DE9 lea eax, [eax+edx*4]
    W32(c.eax, c.ecx);  // 00135DEC mov [eax], ecx
    c.edx = R32(c.esp + 0x14u);  // 00135DEE mov edx, [esp+0x14]
    W32(c.eax + 0x4u, c.edx);  // 00135DF2 mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x18u);  // 00135DF5 mov ecx, [esp+0x18]
    W32(c.eax + 0x8u, c.ecx);  // 00135DF9 mov [eax+0x08], ecx
loc_00135DFC:
    W32(c.esp + 0x3Cu, R32(c.esp + 0x3Cu) + 1u);  // 00135DFC inc [esp+0x3C]
    goto loc_00135AF0;  // 00135E00 jmp 0x00135AF0
}

// BroScr_SetupExploders (00137D60): the level's exploders set up: every entity with script_exploder looked at: exploder, notsolid, exploderchunk, "exploderchunk visible", item_health and xmodel/fx ones hidden, made not solid or shown by their targetname, script_noteworthy and model, those with a target replaced by it, and the used up ones deleted
void BroScr_SetupExploders(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00137D60 push 0xFFFFFFFF
    Push(c, 0x36BDD5u);  // 00137D62 push 0x36BDD5
    c.eax = R32(c.fs_base);  // 00137D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00137D6D push eax
    W32(c.fs_base, c.esp);  // 00137D6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00137D75 sub esp, 0x10
    Push(c, c.ebx);  // 00137D78 push ebx
    Push(c, c.ebp);  // 00137D79 push ebp
    Push(c, c.esi);  // 00137D7A push esi
    Push(c, c.edi);  // 00137D7B push edi
    Push(c, c.ecx);  // 00137D7C push ecx
    c.esi = 0u;  // 00137D7D xor esi, esi
    W32(c.esp + 0x18u, c.esi);  // 00137D7F mov [esp+0x18], esi
    c.ebp = R32(c.esp + 0x34u);  // 00137D83 mov ebp, [esp+0x34]
    c.eax = c.esp;  // 00137D87 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00137D89 mov [esp+0x20], esp
    W32(c.eax, c.ebp);  // 00137D8D mov [eax], ebp
    CallAt(c, 0x0018F410, 0x00137D94);  // 00137D8F call 0x0018F410
    c.eax = R32(c.eax);  // 00137D94 mov eax, [eax]
    Push(c, c.eax);  // 00137D96 push eax
    CallAt(c, R32(0x9223C0u), 0x00137D9D);  // 00137D97 call [0x009223C0]
    c.ecx = R32(0x922EC0u);  // 00137D9D mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 00137DA3 add esp, 0x08
    if (c.eax == c.ecx) goto loc_0013809E;  // 00137DA8 jz 0x0013809E
    if (c.eax == c.esi) goto loc_0013809E;  // 00137DB0 jz 0x0013809E
    c.eax = c.esp + 0x18u;  // 00137DB6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00137DBA push eax
    c.ecx = c.esp + 0x34u;  // 00137DBB lea ecx, [esp+0x34]
    CallAt(c, 0x00119D00, 0x00137DC4);  // 00137DBF call 0x00119D00
    Push(c, 0x824708u);  // 00137DC4 push 0x824708
    Push(c, c.eax);  // 00137DC9 push eax
    W32(c.esp + 0x30u, 0x2u);  // 00137DCA mov dword ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D7C0, 0x00137DD7);  // 00137DD2 call 0x0011D7C0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00137DD7 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00137DDA add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00137DDD lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00137DE1 mov bl, al
    W32(c.esp + 0x28u, c.edi);  // 00137DE3 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00137DEC);  // 00137DE7 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0013802C;  // 00137DEE jnz 0x0013802C
    c.ecx = c.esp + 0x18u;  // 00137DF4 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00137DF8 push ecx
    c.ecx = c.esp + 0x34u;  // 00137DF9 lea ecx, [esp+0x34]
    CallAt(c, 0x00119EF0, 0x00137E02);  // 00137DFD call 0x00119EF0
    Push(c, 0x8246FCu);  // 00137E02 push 0x8246FC
    Push(c, c.eax);  // 00137E07 push eax
    W32(c.esp + 0x30u, 0x3u);  // 00137E08 mov dword ptr [esp+0x30], 0x03
    CallAt(c, 0x0011D7C0, 0x00137E15);  // 00137E10 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137E15 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00137E18 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00137E1C mov bl, al
    W32(c.esp + 0x28u, c.edi);  // 00137E1E mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00137E27);  // 00137E22 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00137F0D;  // 00137E29 jz 0x00137F0D
    Push(c, c.ebp);  // 00137E2F push ebp
    CallAt(c, R32(0x922564u), 0x00137E36);  // 00137E30 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 00137E36 add esp, 0x04
    c.edx = c.esp + 0x1Cu;  // 00137E39 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00137E3D push edx
    c.ecx = c.esp + 0x34u;  // 00137E3E lea ecx, [esp+0x34]
    CallAt(c, 0x0011A0D0, 0x00137E47);  // 00137E42 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.esi = 0x4u;  // 00137E4A mov esi, 0x04
    c.ebx = 0x2u;  // 00137E4F mov ebx, 0x02
    W32(c.esp + 0x28u, c.esi);  // 00137E54 mov [esp+0x28], esi
    W32(c.esp + 0x14u, c.ebx);  // 00137E58 mov [esp+0x14], ebx
    if (ua != ub) {  // 00137E5C jz 0x00137E94
        c.eax = c.esp + 0x18u;  // 00137E5E lea eax, [esp+0x18]
        Push(c, c.eax);  // 00137E62 push eax
        c.ecx = c.esp + 0x34u;  // 00137E63 lea ecx, [esp+0x34]
        CallAt(c, 0x0011A0D0, 0x00137E6C);  // 00137E67 call 0x0011A0D0
        Push(c, 0x8246F0u);  // 00137E6C push 0x8246F0
        c.ebx = 0x6u;  // 00137E71 mov ebx, 0x06
        Push(c, c.eax);  // 00137E76 push eax
        W32(c.esp + 0x30u, 0x5u);  // 00137E77 mov dword ptr [esp+0x30], 0x05
        W32(c.esp + 0x1Cu, c.ebx);  // 00137E7F mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x00137E88);  // 00137E83 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00137E88 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x30u, uint8_t(0x1u));  // 00137E8D mov byte ptr [esp+0x30], 0x01
        if (ua != 0) goto loc_00137E99;  // 00137E92 jnz 0x00137E99
    }
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 00137E94 mov byte ptr [esp+0x30], 0x00
loc_00137E99:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x28u, c.esi);  // 00137E9C mov [esp+0x28], esi
    if ((ua & ub) != 0) {  // 00137EA0 jz 0x00137EB2
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 00137EA2 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x18u;  // 00137EA5 lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ebx);  // 00137EA9 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x00137EB2);  // 00137EAD call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x28u, c.edi);  // 00137EB5 mov [esp+0x28], edi
    if ((ua & ub) != 0) {  // 00137EB9 jz 0x00137EC4
        c.ecx = c.esp + 0x1Cu;  // 00137EBB lea ecx, [esp+0x1C]
        CallAt(c, 0x0011D640, 0x00137EC4);  // 00137EBF call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x30u)));  // 00137EC4 mov al, byte ptr [esp+0x30]
    ua = (c.eax & 0xFF);
    Push(c, c.ebp);  // 00137ECA push ebp
    if (ua != 0) {  // 00137ECB jz 0x00137ED5
        CallAt(c, R32(0x9227C0u), 0x00137ED3);  // 00137ECD call [0x009227C0]
        goto loc_00137EDB;  // 00137ED3 jmp 0x00137EDB
    }
    CallAt(c, R32(0x9227BCu), 0x00137EDB);  // 00137ED5 call [0x009227BC]
loc_00137EDB:
    c.esp = c.esp + 0x4u;  // 00137EDB add esp, 0x04
    Push(c, c.ebp);  // 00137EDE push ebp
    CallAt(c, R32(0x922B30u), 0x00137EE5);  // 00137EDF call [0x00922B30]
    c.esp = c.esp + 0x4u;  // 00137EE5 add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_001381ED;  // 00137EEA jz 0x001381ED
    Push(c, c.ebp);  // 00137EF0 push ebp
    CallAt(c, R32(0x922574u), 0x00137EF7);  // 00137EF1 call [0x00922574]
    c.esp = c.esp + 0x4u;  // 00137EF7 add esp, 0x04
    c.ecx = R32(c.esp + 0x20u);  // 00137EFA mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 00137EFE mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00137F05 pop edi
    c.esi = Pop(c);  // 00137F06 pop esi
    c.ebp = Pop(c);  // 00137F07 pop ebp
    c.ebx = Pop(c);  // 00137F08 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00137F09 add esp, 0x1C
    return Ret(c);  // 00137F0C ret
loc_00137F0D:
    c.ecx = c.esp + 0x18u;  // 00137F0D lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00137F11 push ecx
    c.ecx = c.esp + 0x34u;  // 00137F12 lea ecx, [esp+0x34]
    CallAt(c, 0x00119EF0, 0x00137F1B);  // 00137F16 call 0x00119EF0
    Push(c, 0x8246E0u);  // 00137F1B push 0x8246E0
    c.esi = 0x6u;  // 00137F20 mov esi, 0x06
    c.ebx = 0x8u;  // 00137F25 mov ebx, 0x08
    Push(c, c.eax);  // 00137F2A push eax
    W32(c.esp + 0x30u, c.esi);  // 00137F2B mov [esp+0x30], esi
    W32(c.esp + 0x1Cu, c.ebx);  // 00137F2F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x00137F38);  // 00137F33 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00137F38 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00137F3D jnz 0x00137F75
        c.edx = c.esp + 0x1Cu;  // 00137F3F lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00137F43 push edx
        c.ecx = c.esp + 0x34u;  // 00137F44 lea ecx, [esp+0x34]
        CallAt(c, 0x00119EF0, 0x00137F4D);  // 00137F48 call 0x00119EF0
        Push(c, 0x8246C8u);  // 00137F4D push 0x8246C8
        c.ebx = 0x18u;  // 00137F52 mov ebx, 0x18
        Push(c, c.eax);  // 00137F57 push eax
        W32(c.esp + 0x30u, 0x7u);  // 00137F58 mov dword ptr [esp+0x30], 0x07
        W32(c.esp + 0x1Cu, c.ebx);  // 00137F60 mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x00137F69);  // 00137F64 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00137F69 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x0u));  // 00137F6E mov byte ptr [esp+0x13], 0x00
        if (ua == 0) goto loc_00137F7A;  // 00137F73 jz 0x00137F7A
    }
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 00137F75 mov byte ptr [esp+0x13], 0x01
loc_00137F7A:
    ua = (c.ebx & 0xFF); ub = 0x10u;
    W32(c.esp + 0x28u, c.esi);  // 00137F7D mov [esp+0x28], esi
    if ((ua & ub) != 0) {  // 00137F81 jz 0x00137F93
        c.ebx = c.ebx & 0xFFFFFFEFu;  // 00137F83 and ebx, 0xFFFFFFEF
        c.ecx = c.esp + 0x1Cu;  // 00137F86 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.ebx);  // 00137F8A mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x00137F93);  // 00137F8E call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x28u, c.edi);  // 00137F96 mov [esp+0x28], edi
    if ((ua & ub) != 0) {  // 00137F9A jz 0x00137FA5
        c.ecx = c.esp + 0x18u;  // 00137F9C lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x00137FA5);  // 00137FA0 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00137FA5 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_00138049;  // 00137FAB jz 0x00138049
    c.eax = c.esp + 0x1Cu;  // 00137FB1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00137FB5 push eax
    c.ecx = c.esp + 0x34u;  // 00137FB6 lea ecx, [esp+0x34]
    CallAt(c, 0x00119E50, 0x00137FBF);  // 00137FBA call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x1Cu;  // 00137FC2 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00137FC6 setnz bl
    CallAt(c, 0x0011D640, 0x00137FCE);  // 00137FC9 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0013802C;  // 00137FD0 jz 0x0013802C
    c.ecx = c.esp + 0x1Cu;  // 00137FD2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00137FD6 push ecx
    c.ecx = c.esp + 0x34u;  // 00137FD7 lea ecx, [esp+0x34]
    CallAt(c, 0x00119E50, 0x00137FE0);  // 00137FDB call 0x00119E50
    Push(c, 0x0u);  // 00137FE0 push 0x00
    c.ecx = 0xD786B4Cu;  // 00137FE2 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00137FE7 push ecx
    Push(c, c.eax);  // 00137FE8 push eax
    c.edx = c.esp + 0x20u;  // 00137FE9 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00137FED push edx
    W32(c.esp + 0x38u, 0x8u);  // 00137FEE mov dword ptr [esp+0x38], 0x08
    CallAt(c, 0x0011A2E0, 0x00137FFB);  // 00137FF6 call 0x0011A2E0
    c.esi = R32(c.eax);  // 00137FFB mov esi, [eax]
    c.esp = c.esp + 0x10u;  // 00137FFD add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 00138000 lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.esi);  // 00138004 mov [esp+0x18], esi
    W32(c.esp + 0x28u, c.edi);  // 00138008 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00138011);  // 0013800C call 0x0011D640
    c.eax = c.esp + 0x18u;  // 00138011 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00138015 push eax
    CallAt(c, 0x0011A860, 0x0013801B);  // 00138016 call 0x0011A860
    c.esp = c.esp + 0x4u;  // 0013801B add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0013802C;  // 00138020 jz 0x0013802C
    Push(c, c.esi);  // 00138022 push esi
    CallAt(c, R32(0x922540u), 0x00138029);  // 00138023 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00138029 add esp, 0x04
loc_0013802C:
    Push(c, c.ebp);  // 0013802C push ebp
    CallAt(c, R32(0x922540u), 0x00138033);  // 0013802D call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00138033 add esp, 0x04
    c.ecx = R32(c.esp + 0x20u);  // 00138036 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0013803A mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00138041 pop edi
    c.esi = Pop(c);  // 00138042 pop esi
    c.ebp = Pop(c);  // 00138043 pop ebp
    c.ebx = Pop(c);  // 00138044 pop ebx
    c.esp = c.esp + 0x1Cu;  // 00138045 add esp, 0x1C
    return Ret(c);  // 00138048 ret
loc_00138049:
    Push(c, c.ecx);  // 00138049 push ecx
    W32(c.esp + 0x34u, c.esp);  // 0013804A mov [esp+0x34], esp
    c.eax = c.esp;  // 0013804E mov eax, esp
    c.ecx = c.esp + 0x34u;  // 00138050 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00138054 push ecx
    W32(c.eax, c.ebp);  // 00138055 mov [eax], ebp
    CallAt(c, 0x00197550, 0x0013805C);  // 00138057 call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013805C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013805E add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_001381ED;  // 00138063 jnz 0x001381ED
    Push(c, c.ebp);  // 00138069 push ebp
    CallAt(c, R32(0x922B30u), 0x00138070);  // 0013806A call [0x00922B30]
    c.esp = c.esp + 0x4u;  // 00138070 add esp, 0x04
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 00138075 jz 0x00138081
        Push(c, c.ebp);  // 00138077 push ebp
        CallAt(c, R32(0x922574u), 0x0013807E);  // 00138078 call [0x00922574]
        c.esp = c.esp + 0x4u;  // 0013807E add esp, 0x04
    }
    Push(c, c.ebp);  // 00138081 push ebp
    CallAt(c, R32(0x922540u), 0x00138088);  // 00138082 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00138088 add esp, 0x04
    c.ecx = R32(c.esp + 0x20u);  // 0013808B mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0013808F mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00138096 pop edi
    c.esi = Pop(c);  // 00138097 pop esi
    c.ebp = Pop(c);  // 00138098 pop ebp
    c.ebx = Pop(c);  // 00138099 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0013809A add esp, 0x1C
    return Ret(c);  // 0013809D ret
loc_0013809E:
    c.edx = c.esp + 0x18u;  // 0013809E lea edx, [esp+0x18]
    Push(c, c.edx);  // 001380A2 push edx
    c.ecx = c.esp + 0x34u;  // 001380A3 lea ecx, [esp+0x34]
    CallAt(c, 0x00119EF0, 0x001380AC);  // 001380A7 call 0x00119EF0
    c.eax = c.esp + 0x1Cu;  // 001380AC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001380B0 push eax
    c.ecx = c.esp + 0x34u;  // 001380B1 lea ecx, [esp+0x34]
    W32(c.esp + 0x2Cu, c.esi);  // 001380B5 mov [esp+0x2C], esi
    CallAt(c, 0x00119DE0, 0x001380BE);  // 001380B9 call 0x00119DE0
    Push(c, 0x8246BCu);  // 001380BE push 0x8246BC
    Push(c, c.eax);  // 001380C3 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 001380C4 mov byte ptr [esp+0x30], 0x01
    W32(c.esp + 0x1Cu, 0x1u);  // 001380C9 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D7C0, 0x001380D6);  // 001380D1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001380D6 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001380FD;  // 001380DB jz 0x001380FD
    if (R32(c.esp + 0x18u) != c.esi) {  // 001380E1 jz 0x001380F9
        c.ecx = c.esp + 0x18u;  // 001380E3 lea ecx, [esp+0x18]
        Push(c, 0x8246E0u);  // 001380E7 push 0x8246E0
        Push(c, c.ecx);  // 001380EC push ecx
        CallAt(c, 0x0011D7C0, 0x001380F2);  // 001380ED call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001380F2 add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_001380FD;  // 001380F7 jnz 0x001380FD
    }
    SetLow8(c.ebx, 0x1u);  // 001380F9 mov bl, 0x01
    goto loc_001380FF;  // 001380FB jmp 0x001380FF
loc_001380FD:
    SetLow8(c.ebx, 0u);  // 001380FD xor bl, bl
loc_001380FF:
    c.ecx = c.esp + 0x1Cu;  // 001380FF lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.esi);  // 00138103 mov [esp+0x28], esi
    CallAt(c, 0x0011D640, 0x0013810C);  // 00138107 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0013810E jz 0x00138119
        Push(c, c.ebp);  // 00138110 push ebp
        CallAt(c, R32(0x922568u), 0x00138117);  // 00138111 call [0x00922568]
        goto loc_00138168;  // 00138117 jmp 0x00138168
    }
    c.edx = c.esp + 0x18u;  // 00138119 lea edx, [esp+0x18]
    Push(c, 0x8246FCu);  // 0013811D push 0x8246FC
    Push(c, c.edx);  // 00138122 push edx
    CallAt(c, 0x0011D7C0, 0x00138128);  // 00138123 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00138128 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0013812D jnz 0x00138145
        c.eax = c.esp + 0x18u;  // 0013812F lea eax, [esp+0x18]
        Push(c, 0x8246E0u);  // 00138133 push 0x8246E0
        Push(c, c.eax);  // 00138138 push eax
        CallAt(c, 0x0011D7C0, 0x0013813E);  // 00138139 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0013813E add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_0013816B;  // 00138143 jz 0x0013816B
    }
    Push(c, c.ebp);  // 00138145 push ebp
    CallAt(c, R32(0x922568u), 0x0013814C);  // 00138146 call [0x00922568]
    Push(c, c.ebp);  // 0013814C push ebp
    CallAt(c, R32(0x9227C0u), 0x00138153);  // 0013814D call [0x009227C0]
    Push(c, c.ebp);  // 00138153 push ebp
    CallAt(c, R32(0x922B30u), 0x0013815A);  // 00138154 call [0x00922B30]
    c.esp = c.esp + 0xCu;  // 0013815A add esp, 0x0C
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0013816B;  // 0013815F jz 0x0013816B
    Push(c, c.ebp);  // 00138161 push ebp
    CallAt(c, R32(0x922574u), 0x00138168);  // 00138162 call [0x00922574]
loc_00138168:
    c.esp = c.esp + 0x4u;  // 00138168 add esp, 0x04
loc_0013816B:
    c.eax = R32(0x922EE0u);  // 0013816B mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x80u);  // 00138170 mov ecx, [eax+0x80]
    c.edx = 0u;  // 00138176 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0013817A setnle dl
    c.ecx = c.edx;  // 0013817D mov ecx, edx
    if (c.ecx == 0) goto loc_001381CF;  // 00138181 jz 0x001381CF
loc_00138183:
    c.edi = c.eax + 0x78u;  // 00138183 lea edi, [eax+0x78]
    if (c.esi < R32(c.edi + 0x8u)) {  // 00138189 jnb 0x00138192
        c.eax = R32(c.edi);  // 0013818B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0013818D lea eax, [eax+esi*4]
        goto loc_001381A6;  // 00138190 jmp 0x001381A6
    }
    c.eax = c.esi + 0x1u;  // 00138192 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00138195 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00138198 push ecx
    Push(c, c.eax);  // 00138199 push eax
    c.ecx = c.edi;  // 0013819A mov ecx, edi
    CallAt(c, 0x00015A90, 0x001381A1);  // 0013819C call 0x00015A90
    c.edx = R32(c.edi);  // 001381A1 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 001381A3 lea eax, [edx+esi*4]
loc_001381A6:
    c.eax = R32(c.eax);  // 001381A6 mov eax, [eax]
    Push(c, c.eax);  // 001381A8 push eax
    CallAt(c, R32(0x922214u), 0x001381AF);  // 001381A9 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001381AF add esp, 0x04
    if (c.eax == 0) goto loc_00138200;  // 001381B4 jz 0x00138200
    c.eax = R32(0x922EE0u);  // 001381B6 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x80u);  // 001381BB mov ecx, [eax+0x80]
    c.edx = 0u;  // 001381C1 xor edx, edx
    c.esi = c.esi + 1u;  // 001381C3 inc esi
    SetLow8(c.edx, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 001381C6 setl dl
    c.ecx = c.edx;  // 001381C9 mov ecx, edx
    if (c.ecx != 0) goto loc_00138183;  // 001381CD jnz 0x00138183
loc_001381CF:
    c.edx = c.esp + 0x30u;  // 001381CF lea edx, [esp+0x30]
    c.ecx = c.eax + 0x78u;  // 001381D3 lea ecx, [eax+0x78]
    Push(c, c.edx);  // 001381D6 push edx
    CallAt(c, 0x00015B50, 0x001381DC);  // 001381D7 call 0x00015B50
loc_001381DC:
    c.ecx = c.esp + 0x18u;  // 001381DC lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 001381E0 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001381ED);  // 001381E8 call 0x0011D640
loc_001381ED:
    c.ecx = R32(c.esp + 0x20u);  // 001381ED mov ecx, [esp+0x20]
    c.edi = Pop(c);  // 001381F1 pop edi
    c.esi = Pop(c);  // 001381F2 pop esi
    c.ebp = Pop(c);  // 001381F3 pop ebp
    W32(c.fs_base, c.ecx);  // 001381F4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001381FB pop ebx
    c.esp = c.esp + 0x1Cu;  // 001381FC add esp, 0x1C
    return Ret(c);  // 001381FF ret
loc_00138200:
    c.edi = R32(0x922EE0u);  // 00138200 mov edi, [0x00922EE0]
    c.eax = R32(c.edi + 0x80u);  // 00138206 mov eax, [edi+0x80]
    c.edi = c.edi + 0x78u;  // 0013820C add edi, 0x78
    if (c.esi >= c.eax) {  // 00138211 jb 0x00138222
        c.ecx = c.esi + 0x4u;  // 00138213 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 00138216 push ecx
        c.edx = c.esi + 0x1u;  // 00138217 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0013821A push edx
        c.ecx = c.edi;  // 0013821B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00138222);  // 0013821D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00138222 mov eax, [edi]
    c.eax = c.eax + c.esi * 4;  // 00138224 lea eax, [eax+esi*4]
    W32(c.eax, c.ebp);  // 00138227 mov [eax], ebp
    goto loc_001381DC;  // 00138229 jmp 0x001381DC
}

// BroScr_PanzerfaustAmmoBox (00138BA0): (the box's trigger, its settings) a box of panzerfausts: the models of its parts changed to the ones without the objective's glow, a script_origin kept for the player's old weapon, the hint text (DAWNVILLE_PANZER), and in a loop for each use of its trigger the notifies "picked up infinite panzerfaust" and "infinite panzerfaust objective off" and a panzerfaust given in the slot primary or primaryb, the weapon there taken
void BroScr_PanzerfaustAmmoBox(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00138BA0 push 0xFFFFFFFF
    Push(c, 0x36BF88u);  // 00138BA2 push 0x36BF88
    c.eax = R32(c.fs_base);  // 00138BA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00138BAD push eax
    W32(c.fs_base, c.esp);  // 00138BAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB0u;  // 00138BB5 sub esp, 0xB0
    Push(c, c.ebx);  // 00138BBB push ebx
    Push(c, c.ebp);  // 00138BBC push ebp
    Push(c, c.esi);  // 00138BBD push esi
    c.esi = 0u;  // 00138BBE xor esi, esi
    Push(c, c.edi);  // 00138BC0 push edi
    W32(c.esp + 0x34u, c.esi);  // 00138BC1 mov [esp+0x34], esi
    W32(c.esp + 0x38u, c.esi);  // 00138BC5 mov [esp+0x38], esi
    W32(c.esp + 0x3Cu, c.esi);  // 00138BC9 mov [esp+0x3C], esi
    W32(c.esp + 0xC8u, c.esi);  // 00138BCD mov [esp+0xC8], esi
    W32(c.esp + 0x4Cu, c.esi);  // 00138BD4 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 00138BD8 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.esi);  // 00138BDC mov [esp+0x54], esi
    c.eax = c.esp + 0x40u;  // 00138BE0 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00138BE4 push eax
    c.ecx = c.esp + 0xD4u;  // 00138BE5 lea ecx, [esp+0xD4]
    W8(c.esp + 0xCCu, uint8_t(0x1u));  // 00138BEC mov byte ptr [esp+0xCC], 0x01
    CallAt(c, 0x00119E50, 0x00138BF9);  // 00138BF4 call 0x00119E50
    Push(c, c.esi);  // 00138BF9 push esi
    c.edx = c.esp + 0x38u;  // 00138BFA lea edx, [esp+0x38]
    Push(c, c.edx);  // 00138BFE push edx
    c.ecx = 0xD786B4Cu;  // 00138BFF mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 00138C04 push ecx
    Push(c, c.eax);  // 00138C05 push eax
    W8(c.esp + 0xD8u, uint8_t(0x2u));  // 00138C06 mov byte ptr [esp+0xD8], 0x02
    CallAt(c, 0x0011F5D0, 0x00138C13);  // 00138C0E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00138C13 add esp, 0x10
    c.ecx = c.esp + 0x40u;  // 00138C16 lea ecx, [esp+0x40]
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00138C1A mov byte ptr [esp+0xC8], 0x01
    CallAt(c, 0x0011D640, 0x00138C27);  // 00138C22 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 00138C27 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 00138C2B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00138C2F setnle cl
    W32(c.esp + 0x20u, c.esi);  // 00138C32 mov [esp+0x20], esi
    W32(c.esp + 0x24u, c.esi);  // 00138C36 mov [esp+0x24], esi
    if (c.ecx == c.esi) goto loc_00138E18;  // 00138C3C jz 0x00138E18
    c.edi = 0u;  // 00138C42 xor edi, edi
    c.esi = 0x1u;  // 00138C44 mov esi, 0x01
    // 00138C49 lea esp, [esp] (filler)
loc_00138C50:
    c.ebp = c.esi - 0x1u;  // 00138C50 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 00138C55 jnb 0x00138C60
        c.eax = R32(c.esp + 0x34u);  // 00138C57 mov eax, [esp+0x34]
        c.ecx = c.edi + c.eax * 1;  // 00138C5B lea ecx, [edi+eax*1]
        goto loc_00138C75;  // 00138C5E jmp 0x00138C75
    }
    c.ecx = c.esi + 0x3u;  // 00138C60 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00138C63 push ecx
    Push(c, c.esi);  // 00138C64 push esi
    c.ecx = c.esp + 0x3Cu;  // 00138C65 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00138C6E);  // 00138C69 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 00138C6E mov edx, [esp+0x34]
    c.ecx = c.edi + c.edx * 1;  // 00138C72 lea ecx, [edi+edx*1]
loc_00138C75:
    c.eax = c.esp + 0x40u;  // 00138C75 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00138C79 push eax
    CallAt(c, 0x00119DE0, 0x00138C7F);  // 00138C7A call 0x00119DE0
    Push(c, 0x823670u);  // 00138C7F push 0x823670
    Push(c, c.eax);  // 00138C84 push eax
    W8(c.esp + 0xD0u, uint8_t(0x3u));  // 00138C85 mov byte ptr [esp+0xD0], 0x03
    CallAt(c, 0x0011D7C0, 0x00138C92);  // 00138C8D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00138C92 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 00138C95 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00138C99 mov bl, al
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00138C9B mov byte ptr [esp+0xC8], 0x01
    CallAt(c, 0x0011D640, 0x00138CA8);  // 00138CA3 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x3Cu);  // 00138CAA mov eax, [esp+0x3C]
    if (ua == 0) goto loc_00138D14;  // 00138CAE jz 0x00138D14
    if (c.ebp < c.eax) {  // 00138CB2 jnb 0x00138CBD
        c.ecx = R32(c.esp + 0x34u);  // 00138CB4 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 00138CB8 lea eax, [edi+ecx*1]
        goto loc_00138CD1;  // 00138CBB jmp 0x00138CD1
    }
    c.edx = c.esi + 0x3u;  // 00138CBD lea edx, [esi+0x03]
    Push(c, c.edx);  // 00138CC0 push edx
    Push(c, c.esi);  // 00138CC1 push esi
    c.ecx = c.esp + 0x3Cu;  // 00138CC2 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00138CCB);  // 00138CC6 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 00138CCB mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 00138CCF add eax, edi
loc_00138CD1:
    c.ebx = R32(c.eax);  // 00138CD1 mov ebx, [eax]
    Push(c, 0x823608u);  // 00138CD3 push 0x823608
    c.ecx = c.esp + 0x14u;  // 00138CD8 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 00138CDC mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x00138CE5);  // 00138CE0 call 0x0011EB50
    Push(c, 0x0u);  // 00138CE5 push 0x00
    c.ecx = c.esp + 0x14u;  // 00138CE7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00138CEB push ecx
    Push(c, c.ebx);  // 00138CEC push ebx
    W8(c.esp + 0xD4u, uint8_t(0x4u));  // 00138CED mov byte ptr [esp+0xD4], 0x04
    CallAt(c, R32(0x922548u), 0x00138CFB);  // 00138CF5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00138CFB add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00138CFE lea ecx, [esp+0x10]
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00138D02 mov byte ptr [esp+0xC8], 0x01
    CallAt(c, 0x0011D640, 0x00138D0F);  // 00138D0A call 0x0011D640
    goto loc_00138DFC;  // 00138D0F jmp 0x00138DFC
loc_00138D14:
    if (c.ebp < c.eax) {  // 00138D16 jnb 0x00138D21
        c.edx = R32(c.esp + 0x34u);  // 00138D18 mov edx, [esp+0x34]
        c.ecx = c.edi + c.edx * 1;  // 00138D1C lea ecx, [edi+edx*1]
        goto loc_00138D35;  // 00138D1F jmp 0x00138D35
    }
    c.eax = c.esi + 0x3u;  // 00138D21 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00138D24 push eax
    Push(c, c.esi);  // 00138D25 push esi
    c.ecx = c.esp + 0x3Cu;  // 00138D26 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00138D2F);  // 00138D2A call 0x00015A90
    c.ecx = R32(c.esp + 0x34u);  // 00138D2F mov ecx, [esp+0x34]
    c.ecx = c.ecx + c.edi;  // 00138D33 add ecx, edi
loc_00138D35:
    c.edx = c.esp + 0x58u;  // 00138D35 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00138D39 push edx
    CallAt(c, 0x00119DE0, 0x00138D3F);  // 00138D3A call 0x00119DE0
    Push(c, 0x823648u);  // 00138D3F push 0x823648
    Push(c, c.eax);  // 00138D44 push eax
    W8(c.esp + 0xD0u, uint8_t(0x5u));  // 00138D45 mov byte ptr [esp+0xD0], 0x05
    CallAt(c, 0x0011D7C0, 0x00138D52);  // 00138D4D call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00138D52 add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 00138D55 lea ecx, [esp+0x58]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00138D59 mov bl, al
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00138D5B mov byte ptr [esp+0xC8], 0x01
    CallAt(c, 0x0011D640, 0x00138D68);  // 00138D63 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.eax = R32(c.esp + 0x3Cu);  // 00138D6A mov eax, [esp+0x3C]
    if (ua == 0) goto loc_00138DD1;  // 00138D6E jz 0x00138DD1
    if (c.ebp < c.eax) {  // 00138D72 jnb 0x00138D7C
        c.eax = R32(c.esp + 0x34u);  // 00138D74 mov eax, [esp+0x34]
        c.eax = c.eax + c.edi;  // 00138D78 add eax, edi
        goto loc_00138D91;  // 00138D7A jmp 0x00138D91
    }
    c.ecx = c.esi + 0x3u;  // 00138D7C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00138D7F push ecx
    Push(c, c.esi);  // 00138D80 push esi
    c.ecx = c.esp + 0x3Cu;  // 00138D81 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00138D8A);  // 00138D85 call 0x00015A90
    c.edx = R32(c.esp + 0x34u);  // 00138D8A mov edx, [esp+0x34]
    c.eax = c.edi + c.edx * 1;  // 00138D8E lea eax, [edi+edx*1]
loc_00138D91:
    c.ebx = R32(c.eax);  // 00138D91 mov ebx, [eax]
    Push(c, 0x8235E8u);  // 00138D93 push 0x8235E8
    c.ecx = c.esp + 0x4Cu;  // 00138D98 lea ecx, [esp+0x4C]
    W32(c.esp + 0x28u, c.ebx);  // 00138D9C mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x00138DA5);  // 00138DA0 call 0x0011EB50
    Push(c, 0x0u);  // 00138DA5 push 0x00
    c.eax = c.esp + 0x4Cu;  // 00138DA7 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 00138DAB push eax
    Push(c, c.ebx);  // 00138DAC push ebx
    W8(c.esp + 0xD4u, uint8_t(0x6u));  // 00138DAD mov byte ptr [esp+0xD4], 0x06
    CallAt(c, R32(0x922548u), 0x00138DBB);  // 00138DB5 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00138DBB add esp, 0x0C
    c.ecx = c.esp + 0x48u;  // 00138DBE lea ecx, [esp+0x48]
    W8(c.esp + 0xC8u, uint8_t(0x1u));  // 00138DC2 mov byte ptr [esp+0xC8], 0x01
    CallAt(c, 0x0011D640, 0x00138DCF);  // 00138DCA call 0x0011D640
    goto loc_00138DFC;  // 00138DCF jmp 0x00138DFC
loc_00138DD1:
    if (c.ebp < c.eax) {  // 00138DD3 jnb 0x00138DDE
        c.ecx = R32(c.esp + 0x34u);  // 00138DD5 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 00138DD9 lea eax, [edi+ecx*1]
        goto loc_00138DF2;  // 00138DDC jmp 0x00138DF2
    }
    c.edx = c.esi + 0x3u;  // 00138DDE lea edx, [esi+0x03]
    Push(c, c.edx);  // 00138DE1 push edx
    Push(c, c.esi);  // 00138DE2 push esi
    c.ecx = c.esp + 0x3Cu;  // 00138DE3 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00138DEC);  // 00138DE7 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 00138DEC mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 00138DF0 add eax, edi
loc_00138DF2:
    Push(c, c.eax);  // 00138DF2 push eax
    c.ecx = c.esp + 0x50u;  // 00138DF3 lea ecx, [esp+0x50]
    CallAt(c, 0x00015B50, 0x00138DFC);  // 00138DF7 call 0x00015B50
loc_00138DFC:
    c.eax = R32(c.esp + 0x3Cu);  // 00138DFC mov eax, [esp+0x3C]
    c.esi = c.esi + 1u;  // 00138E00 inc esi
    c.edx = 0u;  // 00138E01 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00138E03 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00138E06 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 00138E0B setl dl
    c.ecx = c.edx;  // 00138E0E mov ecx, edx
    if (c.ecx != 0) goto loc_00138C50;  // 00138E12 jnz 0x00138C50
loc_00138E18:
    c.eax = R32(c.esp + 0x20u);  // 00138E18 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00138E1C push eax
    CallAt(c, R32(0x922214u), 0x00138E23);  // 00138E1D call [0x00922214]
    c.ecx = R32(c.esp + 0x28u);  // 00138E23 mov ecx, [esp+0x28]
    Push(c, c.ecx);  // 00138E27 push ecx
    CallAt(c, R32(0x922214u), 0x00138E2E);  // 00138E28 call [0x00922214]
    c.ecx = 0u;  // 00138E2E xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 00138E30 add esp, 0x08
    W32(c.esp + 0x28u, c.ecx);  // 00138E33 mov [esp+0x28], ecx
    W32(c.esp + 0x2Cu, c.ecx);  // 00138E37 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.ecx);  // 00138E3B mov [esp+0x30], ecx
    c.esi = R32(c.esp + 0x54u);  // 00138E3F mov esi, [esp+0x54]
    c.eax = 0u;  // 00138E43 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > int32_t(c.ecx)) ? 1u : 0u);  // 00138E47 setnle al
    W8(c.esp + 0xC8u, uint8_t(0x7u));  // 00138E4A mov byte ptr [esp+0xC8], 0x07
    if (c.eax == c.ecx) goto loc_00139053;  // 00138E54 jz 0x00139053
    c.ebp = 0u;  // 00138E5A xor ebp, ebp
    c.esi = 0x1u;  // 00138E5C mov esi, 0x01
loc_00138E61:
    Push(c, 0x83AB88u);  // 00138E61 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00138E66 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00138E6F);  // 00138E6A call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00138E6F xorps xmm0, xmm0
    Push(c, 0x0u);  // 00138E72 push 0x00
    c.edx = c.esp + 0x78u;  // 00138E74 lea edx, [esp+0x78]
    Push(c, c.edx);  // 00138E78 push edx
    c.eax = c.esp + 0x18u;  // 00138E79 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00138E7D push eax
    W8(c.esp + 0xD4u, uint8_t(0x8u));  // 00138E7E mov byte ptr [esp+0xD4], 0x08
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00138E86 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00138E8F movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00138E98 movss [esp+0x88], xmm0
    CallAt(c, R32(0x9222F0u), 0x00138EA7);  // 00138EA1 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 00138EA7 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 00138EAA lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00138EAE mov ebx, eax
    W8(c.esp + 0xC8u, uint8_t(0x7u));  // 00138EB0 mov byte ptr [esp+0xC8], 0x07
    CallAt(c, 0x0011D640, 0x00138EBD);  // 00138EB8 call 0x0011D640
    c.ecx = R32(c.esp + 0x54u);  // 00138EBD mov ecx, [esp+0x54]
    c.eax = c.esi - 0x1u;  // 00138EC1 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00138EC6 jnb 0x00138ED1
        c.ecx = R32(c.esp + 0x4Cu);  // 00138EC8 mov ecx, [esp+0x4C]
        c.edi = c.ecx + c.ebp * 1;  // 00138ECC lea edi, [ecx+ebp*1]
        goto loc_00138EE6;  // 00138ECF jmp 0x00138EE6
    }
    c.edx = c.esi + 0x3u;  // 00138ED1 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00138ED4 push edx
    Push(c, c.esi);  // 00138ED5 push esi
    c.ecx = c.esp + 0x54u;  // 00138ED6 lea ecx, [esp+0x54]
    CallAt(c, 0x00015A90, 0x00138EDF);  // 00138EDA call 0x00015A90
    c.eax = R32(c.esp + 0x4Cu);  // 00138EDF mov eax, [esp+0x4C]
    c.edi = c.eax + c.ebp * 1;  // 00138EE3 lea edi, [eax+ebp*1]
loc_00138EE6:
    c.ecx = R32(c.edi);  // 00138EE6 mov ecx, [edi]
    Push(c, c.ecx);  // 00138EE8 push ecx
    c.edx = c.esp + 0xB8u;  // 00138EE9 lea edx, [esp+0xB8]
    Push(c, c.edx);  // 00138EF0 push edx
    CallAt(c, R32(0x922B20u), 0x00138EF7);  // 00138EF1 call [0x00922B20]
    c.edx = R32(c.eax);  // 00138EF7 mov edx, [eax]
    Push(c, c.ecx);  // 00138EF9 push ecx
    c.ecx = c.esp;  // 00138EFA mov ecx, esp
    W32(c.ecx, c.edx);  // 00138EFC mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00138EFE mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00138F01 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00138F04 mov [ecx+0x04], edx
    Push(c, c.ebx);  // 00138F07 push ebx
    W32(c.ecx + 0x8u, c.eax);  // 00138F08 mov [ecx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x00138F11);  // 00138F0B call [0x00922B24]
    c.ecx = R32(c.esp + 0x64u);  // 00138F11 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 00138F15 lea eax, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 00138F18 add esp, 0x10
    if (c.eax >= c.ecx) {  // 00138F1D jb 0x00138F34
        c.ecx = c.esi + 0x3u;  // 00138F1F lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00138F22 push ecx
        Push(c, c.esi);  // 00138F23 push esi
        c.ecx = c.esp + 0x54u;  // 00138F24 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x00138F2D);  // 00138F28 call 0x00015A90
        c.edx = R32(c.esp + 0x4Cu);  // 00138F2D mov edx, [esp+0x4C]
        c.edi = c.edx + c.ebp * 1;  // 00138F31 lea edi, [edx+ebp*1]
    }
    c.eax = R32(c.edi);  // 00138F34 mov eax, [edi]
    Push(c, c.eax);  // 00138F36 push eax
    c.ecx = c.esp + 0xACu;  // 00138F37 lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 00138F3E push ecx
    CallAt(c, R32(0x922BA0u), 0x00138F45);  // 00138F3F call [0x00922BA0]
    Push(c, c.ecx);  // 00138F45 push ecx
    c.ecx = R32(c.eax);  // 00138F46 mov ecx, [eax]
    c.edx = c.esp;  // 00138F48 mov edx, esp
    W32(c.edx, c.ecx);  // 00138F4A mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00138F4C mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00138F4F mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00138F52 mov [edx+0x04], ecx
    Push(c, c.ebx);  // 00138F55 push ebx
    W32(c.edx + 0x8u, c.eax);  // 00138F56 mov [edx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00138F5F);  // 00138F59 call [0x00922BA4]
    c.ecx = c.esp + 0xACu;  // 00138F5F lea ecx, [esp+0xAC]
    Push(c, c.ebx);  // 00138F66 push ebx
    Push(c, c.ecx);  // 00138F67 push ecx
    CallAt(c, R32(0x922BA0u), 0x00138F6E);  // 00138F68 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00138F6E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00138F70 mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00138F73 mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 00138F77 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00138F7A movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 00138F80 mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 00138F84 movss xmm1, dword ptr [esp+0x30]
    c.esp = c.esp + 0xCu;  // 00138F8A add esp, 0x0C
    W32(c.esp + 0x28u, c.edx);  // 00138F8D mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00138F91 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EFCCu));  // 00138F97 addss xmm0, [0x0083EFCC]
    W32(c.esp + 0x90u, c.xmm[2].u[0]);  // 00138F9F movss [esp+0x90], xmm2
    c.ecx = R32(c.esp + 0x90u);  // 00138FA8 mov ecx, [esp+0x90]
    c.eax = c.esp;  // 00138FAF mov eax, esp
    W32(c.eax, c.ecx);  // 00138FB1 mov [eax], ecx
    W32(c.esp + 0x94u, c.xmm[1].u[0]);  // 00138FB3 movss [esp+0x94], xmm1
    c.edx = R32(c.esp + 0x94u);  // 00138FBC mov edx, [esp+0x94]
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00138FC3 movss [esp+0x98], xmm0
    c.ecx = R32(c.esp + 0x98u);  // 00138FCC mov ecx, [esp+0x98]
    W32(c.eax + 0x4u, c.edx);  // 00138FD3 mov [eax+0x04], edx
    Push(c, c.ebx);  // 00138FD6 push ebx
    W32(c.eax + 0x8u, c.ecx);  // 00138FD7 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x00138FE0);  // 00138FDA call [0x00922BA4]
    c.ecx = R32(c.esp + 0x64u);  // 00138FE0 mov ecx, [esp+0x64]
    c.eax = c.esi - 0x1u;  // 00138FE4 lea eax, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 00138FE7 add esp, 0x10
    if (c.eax >= c.ecx) {  // 00138FEC jb 0x00139003
        c.edx = c.esi + 0x3u;  // 00138FEE lea edx, [esi+0x03]
        Push(c, c.edx);  // 00138FF1 push edx
        Push(c, c.esi);  // 00138FF2 push esi
        c.ecx = c.esp + 0x54u;  // 00138FF3 lea ecx, [esp+0x54]
        CallAt(c, 0x00015A90, 0x00138FFC);  // 00138FF7 call 0x00015A90
        c.eax = R32(c.esp + 0x4Cu);  // 00138FFC mov eax, [esp+0x4C]
        c.edi = c.eax + c.ebp * 1;  // 00139000 lea edi, [eax+ebp*1]
    }
    c.edi = R32(c.edi);  // 00139003 mov edi, [edi]
    Push(c, c.edi);  // 00139005 push edi
    CallAt(c, R32(0x922540u), 0x0013900C);  // 00139006 call [0x00922540]
    c.ecx = R32(c.esp + 0x34u);  // 0013900C mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 00139010 lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 00139013 add esp, 0x04
    if (c.eax < c.ecx) {  // 00139018 jnb 0x00139023
        c.ecx = R32(c.esp + 0x28u);  // 0013901A mov ecx, [esp+0x28]
        c.eax = c.ecx + c.ebp * 1;  // 0013901E lea eax, [ecx+ebp*1]
        goto loc_00139037;  // 00139021 jmp 0x00139037
    }
    c.edx = c.esi + 0x3u;  // 00139023 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00139026 push edx
    Push(c, c.esi);  // 00139027 push esi
    c.ecx = c.esp + 0x30u;  // 00139028 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00139031);  // 0013902C call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00139031 mov eax, [esp+0x28]
    c.eax = c.eax + c.ebp;  // 00139035 add eax, ebp
loc_00139037:
    c.edx = R32(c.esp + 0x54u);  // 00139037 mov edx, [esp+0x54]
    c.esi = c.esi + 1u;  // 0013903B inc esi
    W32(c.eax, c.ebx);  // 0013903C mov [eax], ebx
    c.eax = 0u;  // 0013903E xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00139040 add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 00139043 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00139048 setl al
    if (c.eax != 0) goto loc_00138E61;  // 0013904D jnz 0x00138E61
loc_00139053:
    Push(c, 0x82477Cu);  // 00139053 push 0x82477C
    c.ecx = c.esp + 0x14u;  // 00139058 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00139061);  // 0013905C call 0x0011EB50
    c.edi = R32(c.esp + 0xD0u);  // 00139061 mov edi, [esp+0xD0]
    c.edx = c.esp + 0x10u;  // 00139068 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0013906C push edx
    Push(c, c.edi);  // 0013906D push edi
    W8(c.esp + 0xD0u, uint8_t(0x9u));  // 0013906E mov byte ptr [esp+0xD0], 0x09
    CallAt(c, R32(0x9225B8u), 0x0013907C);  // 00139076 call [0x009225B8]
    c.esp = c.esp + 0x8u;  // 0013907C add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0013907F lea ecx, [esp+0x10]
    W8(c.esp + 0xC8u, uint8_t(0x7u));  // 00139083 mov byte ptr [esp+0xC8], 0x07
    CallAt(c, 0x0011D640, 0x00139090);  // 0013908B call 0x0011D640
    c.eax = R32(0x922EE0u);  // 00139090 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00139097 jz 0x0013909E
        c.eax = c.eax + 0x4u;  // 00139099 add eax, 0x04
        goto loc_001390A0;  // 0013909C jmp 0x001390A0
    }
    c.eax = 0u;  // 0013909E xor eax, eax
loc_001390A0:
    c.esi = R32(c.eax);  // 001390A0 mov esi, [eax]
    Push(c, 0x18u);  // 001390A2 push 0x18
    CallAt(c, R32(0x922928u), 0x001390AA);  // 001390A4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001390AA add esp, 0x04
    if (c.eax != 0) {  // 001390AF jz 0x001390D4
        c.ecx = R32(c.esp + 0x20u);  // 001390B1 mov ecx, [esp+0x20]
        c.edx = R32(c.esp + 0x24u);  // 001390B5 mov edx, [esp+0x24]
        W32(c.eax, 0x7FFB6Cu);  // 001390B9 mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x121110u);  // 001390BF mov dword ptr [eax+0x04], 0x121110
        W32(c.eax + 0x8u, c.esi);  // 001390C6 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 001390C9 mov [eax+0x0C], edi
        W32(c.eax + 0x10u, c.ecx);  // 001390CC mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.edx);  // 001390CF mov [eax+0x14], edx
        goto loc_001390D6;  // 001390D2 jmp 0x001390D6
    }
    c.eax = 0u;  // 001390D4 xor eax, eax
loc_001390D6:
    Push(c, 0x0u);  // 001390D6 push 0x00
    Push(c, c.eax);  // 001390D8 push eax
    Push(c, c.esi);  // 001390D9 push esi
    Push(c, 0x0u);  // 001390DA push 0x00
    Push(c, 0x0u);  // 001390DC push 0x00
    Push(c, 0x0u);  // 001390DE push 0x00
    CallAt(c, R32(0x92216Cu), 0x001390E6);  // 001390E0 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001390E6 add esp, 0x18
    // 001390E9 lea esp, [esp] (filler)
loc_001390F0:
    c.edi = R32(c.esp + 0xD0u);  // 001390F0 mov edi, [esp+0xD0]
    Push(c, 0x83AA58u);  // 001390F7 push 0x83AA58
    Push(c, c.ecx);  // 001390FC push ecx
    c.eax = c.esp;  // 001390FD mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 001390FF mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00139103 mov [eax], edi
    CallAt(c, 0x0011E750, 0x0013910A);  // 00139105 call 0x0011E750
    c.esi = R32(0x922EE0u);  // 0013910A mov esi, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 00139110 add esp, 0x08
    if (c.esi != 0) {  // 00139115 jz 0x0013911C
        c.esi = c.esi + 0x4u;  // 00139117 add esi, 0x04
        goto loc_0013911E;  // 0013911A jmp 0x0013911E
    }
    c.esi = 0u;  // 0013911C xor esi, esi
loc_0013911E:
    c.eax = c.esp + 0x94u;  // 0013911E lea eax, [esp+0x94]
    Push(c, 0x82475Cu);  // 00139125 push 0x82475C
    Push(c, c.eax);  // 0013912A push eax
    CallAt(c, 0x0011D890, 0x00139130);  // 0013912B call 0x0011D890
    c.eax = R32(c.eax);  // 00139130 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00139132 mov ecx, [esi]
    Push(c, c.eax);  // 00139134 push eax
    Push(c, c.ecx);  // 00139135 push ecx
    CallAt(c, R32(0x9221A4u), 0x0013913C);  // 00139136 call [0x009221A4]
    c.ecx = c.esp + 0xA8u;  // 0013913C lea ecx, [esp+0xA8]
    Push(c, 0x823624u);  // 00139143 push 0x823624
    Push(c, c.ecx);  // 00139148 push ecx
    CallAt(c, 0x0011D890, 0x0013914E);  // 00139149 call 0x0011D890
    c.eax = R32(c.eax);  // 0013914E mov eax, [eax]
    Push(c, c.eax);  // 00139150 push eax
    Push(c, c.edi);  // 00139151 push edi
    CallAt(c, R32(0x9221A4u), 0x00139158);  // 00139152 call [0x009221A4]
    c.eax = 0u;  // 00139158 xor eax, eax
    c.esp = c.esp + 0x20u;  // 0013915A add esp, 0x20
    W32(c.esp + 0x14u, c.eax);  // 0013915D mov [esp+0x14], eax
    W32(c.esp + 0x18u, c.eax);  // 00139161 mov [esp+0x18], eax
    W32(c.esp + 0x1Cu, c.eax);  // 00139165 mov [esp+0x1C], eax
    Push(c, 0x836830u);  // 00139169 push 0x836830
    c.ecx = c.esp + 0x74u;  // 0013916E lea ecx, [esp+0x74]
    W8(c.esp + 0xCCu, uint8_t(0xAu));  // 00139172 mov byte ptr [esp+0xCC], 0x0A
    CallAt(c, 0x0011EB50, 0x0013917F);  // 0013917A call 0x0011EB50
    Push(c, 0x4u);  // 0013917F push 0x04
    Push(c, 0x1u);  // 00139181 push 0x01
    c.ecx = c.esp + 0x1Cu;  // 00139183 lea ecx, [esp+0x1C]
    W8(c.esp + 0xD0u, uint8_t(0xBu));  // 00139187 mov byte ptr [esp+0xD0], 0x0B
    CallAt(c, 0x0045C2E0, 0x00139194);  // 0013918F call 0x0045C2E0
    c.ebp = R32(c.esp + 0x14u);  // 00139194 mov ebp, [esp+0x14]
    c.eax = R32(0x922EECu);  // 00139198 mov eax, [0x00922EEC]
    Push(c, c.ebp);  // 0013919D push ebp
    c.edx = c.esp + 0x74u;  // 0013919E lea edx, [esp+0x74]
    Push(c, c.edx);  // 001391A2 push edx
    Push(c, c.eax);  // 001391A3 push eax
    CallAt(c, R32(0x922860u), 0x001391AA);  // 001391A4 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 001391AA add esp, 0x0C
    c.ecx = c.esp + 0x70u;  // 001391AD lea ecx, [esp+0x70]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 001391B1 mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x001391BE);  // 001391B9 call 0x0011D640
    Push(c, 0x836824u);  // 001391BE push 0x836824
    c.ecx = c.esp + 0x70u;  // 001391C3 lea ecx, [esp+0x70]
    CallAt(c, 0x0011EB50, 0x001391CC);  // 001391C7 call 0x0011EB50
    c.ebx = R32(c.esp + 0x1Cu);  // 001391CC mov ebx, [esp+0x1C]
    ua = c.ebx; ub = 0x1u;
    W8(c.esp + 0xC8u, uint8_t(0xCu));  // 001391D3 mov byte ptr [esp+0xC8], 0x0C
    if (ua <= ub) {  // 001391DB jnbe 0x001391F2
        Push(c, 0x5u);  // 001391DD push 0x05
        Push(c, 0x2u);  // 001391DF push 0x02
        c.ecx = c.esp + 0x1Cu;  // 001391E1 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x001391EA);  // 001391E5 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 001391EA mov ebp, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 001391EE mov ebx, [esp+0x1C]
    }
    c.edx = R32(0x922EECu);  // 001391F2 mov edx, [0x00922EEC]
    c.eax = c.ebp + 0x4u;  // 001391F8 lea eax, [ebp+0x04]
    Push(c, c.eax);  // 001391FB push eax
    c.ecx = c.esp + 0x70u;  // 001391FC lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00139200 push ecx
    Push(c, c.edx);  // 00139201 push edx
    CallAt(c, R32(0x922860u), 0x00139208);  // 00139202 call [0x00922860]
    c.esp = c.esp + 0xCu;  // 00139208 add esp, 0x0C
    c.ecx = c.esp + 0x6Cu;  // 0013920B lea ecx, [esp+0x6C]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 0013920F mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x0013921C);  // 00139217 call 0x0011D640
    if (int32_t(c.ebx) == 0) {  // 0013921E jnbe 0x00139235
        Push(c, 0x4u);  // 00139220 push 0x04
        Push(c, 0x1u);  // 00139222 push 0x01
        c.ecx = c.esp + 0x1Cu;  // 00139224 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0013922D);  // 00139228 call 0x0045C2E0
        c.ebx = R32(c.esp + 0x1Cu);  // 0013922D mov ebx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x14u);  // 00139231 mov ebp, [esp+0x14]
    }
    Push(c, 0x824750u);  // 00139235 push 0x824750
    Push(c, c.ebp);  // 0013923A push ebp
    CallAt(c, 0x0011D7C0, 0x00139240);  // 0013923B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00139240 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013932C;  // 00139245 jz 0x0013932C
    if (int32_t(c.ebx) == 0) {  // 0013924D jnbe 0x00139264
        Push(c, 0x4u);  // 0013924F push 0x04
        Push(c, 0x1u);  // 00139251 push 0x01
        c.ecx = c.esp + 0x1Cu;  // 00139253 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0013925C);  // 00139257 call 0x0045C2E0
        c.ebx = R32(c.esp + 0x1Cu);  // 0013925C mov ebx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x14u);  // 00139260 mov ebp, [esp+0x14]
    }
    c.eax = R32(0x922EECu);  // 00139264 mov eax, [0x00922EEC]
    Push(c, c.ebp);  // 00139269 push ebp
    Push(c, c.eax);  // 0013926A push eax
    CallAt(c, R32(0x9227CCu), 0x00139271);  // 0013926B call [0x009227CC]
    Push(c, 0x3DCCCCCDu);  // 00139271 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0013927B);  // 00139276 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0013927B add esp, 0x0C
    Push(c, 0x824750u);  // 0013927E push 0x824750
    c.ecx = c.esp + 0x64u;  // 00139283 lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x0013928C);  // 00139287 call 0x0011EB50
    c.edx = R32(0x922EECu);  // 0013928C mov edx, [0x00922EEC]
    c.ecx = c.esp + 0x60u;  // 00139292 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00139296 push ecx
    Push(c, c.edx);  // 00139297 push edx
    W8(c.esp + 0xD0u, uint8_t(0xDu));  // 00139298 mov byte ptr [esp+0xD0], 0x0D
    CallAt(c, R32(0x9227C4u), 0x001392A6);  // 001392A0 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 001392A6 add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 001392A9 lea ecx, [esp+0x60]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 001392AD mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x001392BA);  // 001392B5 call 0x0011D640
    Push(c, 0x824750u);  // 001392BA push 0x824750
    c.ecx = c.esp + 0x68u;  // 001392BF lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x001392C8);  // 001392C3 call 0x0011EB50
    c.ecx = R32(0x922EECu);  // 001392C8 mov ecx, [0x00922EEC]
    c.eax = c.esp + 0x64u;  // 001392CE lea eax, [esp+0x64]
    Push(c, c.eax);  // 001392D2 push eax
    Push(c, c.ecx);  // 001392D3 push ecx
    W8(c.esp + 0xD0u, uint8_t(0xEu));  // 001392D4 mov byte ptr [esp+0xD0], 0x0E
    CallAt(c, R32(0x9227E0u), 0x001392E2);  // 001392DC call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 001392E2 add esp, 0x08
    c.ecx = c.esp + 0x64u;  // 001392E5 lea ecx, [esp+0x64]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 001392E9 mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x001392F6);  // 001392F1 call 0x0011D640
    ua = c.ebp;
    W8(c.esp + 0xC8u, uint8_t(0x7u));  // 001392F8 mov byte ptr [esp+0xC8], 0x07
    if (ua == 0) goto loc_001390F0;  // 00139300 jz 0x001390F0
    c.edi = c.ebp + c.ebx * 4;  // 00139306 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 0013930C mov esi, ebp
    if (ua == ub) goto loc_0013931E;  // 0013930E jz 0x0013931E
loc_00139310:
    c.ecx = c.esi;  // 00139310 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00139317);  // 00139312 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00139317 add esi, 0x04
    if (c.esi != c.edi) goto loc_00139310;  // 0013931C jnz 0x00139310
loc_0013931E:
    Push(c, c.ebp);  // 0013931E push ebp
    CallAt(c, 0x002F5E10, 0x00139324);  // 0013931F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00139324 add esp, 0x04
    goto loc_001390F0;  // 00139327 jmp 0x001390F0
loc_0013932C:
    if (c.ebx <= 0x1u) {  // 0013932F jnbe 0x00139346
        Push(c, 0x5u);  // 00139331 push 0x05
        Push(c, 0x2u);  // 00139333 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 00139335 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x0013933E);  // 00139339 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 0013933E mov ebp, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 00139342 mov ebx, [esp+0x1C]
    }
    c.esi = c.ebp + 0x4u;  // 00139346 lea esi, [ebp+0x04]
    c.eax = c.esi;  // 00139349 mov eax, esi
    Push(c, 0x824750u);  // 0013934B push 0x824750
    Push(c, c.eax);  // 00139350 push eax
    CallAt(c, 0x0011D7C0, 0x00139356);  // 00139351 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00139356 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013944C;  // 0013935B jz 0x0013944C
    if (c.ebx <= 0x1u) {  // 00139364 jnbe 0x0013937E
        Push(c, 0x5u);  // 00139366 push 0x05
        Push(c, 0x2u);  // 00139368 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0013936A lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00139373);  // 0013936E call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 00139373 mov ebp, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 00139377 mov ebx, [esp+0x1C]
        c.esi = c.ebp + 0x4u;  // 0013937B lea esi, [ebp+0x04]
    }
    c.edx = R32(0x922EECu);  // 0013937E mov edx, [0x00922EEC]
    Push(c, c.esi);  // 00139384 push esi
    Push(c, c.edx);  // 00139385 push edx
    CallAt(c, R32(0x9227CCu), 0x0013938C);  // 00139386 call [0x009227CC]
    Push(c, 0x3DCCCCCDu);  // 0013938C push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00139396);  // 00139391 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00139396 add esp, 0x0C
    Push(c, 0x824750u);  // 00139399 push 0x824750
    c.ecx = c.esp + 0x6Cu;  // 0013939E lea ecx, [esp+0x6C]
    CallAt(c, 0x0011EB50, 0x001393A7);  // 001393A2 call 0x0011EB50
    c.ecx = R32(0x922EECu);  // 001393A7 mov ecx, [0x00922EEC]
    c.eax = c.esp + 0x68u;  // 001393AD lea eax, [esp+0x68]
    Push(c, c.eax);  // 001393B1 push eax
    Push(c, c.ecx);  // 001393B2 push ecx
    W8(c.esp + 0xD0u, uint8_t(0xFu));  // 001393B3 mov byte ptr [esp+0xD0], 0x0F
    CallAt(c, R32(0x9227C4u), 0x001393C1);  // 001393BB call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 001393C1 add esp, 0x08
    c.ecx = c.esp + 0x68u;  // 001393C4 lea ecx, [esp+0x68]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 001393C8 mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x001393D5);  // 001393D0 call 0x0011D640
    Push(c, 0x824750u);  // 001393D5 push 0x824750
    c.ecx = c.esp + 0x60u;  // 001393DA lea ecx, [esp+0x60]
    CallAt(c, 0x0011EB50, 0x001393E3);  // 001393DE call 0x0011EB50
    c.eax = R32(0x922EECu);  // 001393E3 mov eax, [0x00922EEC]
    c.edx = c.esp + 0x5Cu;  // 001393E8 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 001393EC push edx
    Push(c, c.eax);  // 001393ED push eax
    W8(c.esp + 0xD0u, uint8_t(0x10u));  // 001393EE mov byte ptr [esp+0xD0], 0x10
    CallAt(c, R32(0x9227E0u), 0x001393FC);  // 001393F6 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 001393FC add esp, 0x08
    c.ecx = c.esp + 0x5Cu;  // 001393FF lea ecx, [esp+0x5C]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 00139403 mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x00139410);  // 0013940B call 0x0011D640
    ua = c.ebp;
    W8(c.esp + 0xC8u, uint8_t(0x7u));  // 00139412 mov byte ptr [esp+0xC8], 0x07
    if (ua == 0) goto loc_001390F0;  // 0013941A jz 0x001390F0
    c.edi = c.ebp + c.ebx * 4;  // 00139420 lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 00139426 mov esi, ebp
    if (ua == ub) goto loc_0013943E;  // 00139428 jz 0x0013943E
    // 0013942A lea ebx, [ebx] (filler)
loc_00139430:
    c.ecx = c.esi;  // 00139430 mov ecx, esi
    CallAt(c, 0x0011D640, 0x00139437);  // 00139432 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 00139437 add esi, 0x04
    if (c.esi != c.edi) goto loc_00139430;  // 0013943C jnz 0x00139430
loc_0013943E:
    Push(c, c.ebp);  // 0013943E push ebp
    CallAt(c, 0x002F5E10, 0x00139444);  // 0013943F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00139444 add esp, 0x04
    goto loc_001390F0;  // 00139447 jmp 0x001390F0
loc_0013944C:
    Push(c, 0x0u);  // 0013944C push 0x00
    c.ecx = c.esp + 0x48u;  // 0013944E lea ecx, [esp+0x48]
    CallAt(c, 0x0011D5D0, 0x00139457);  // 00139452 call 0x0011D5D0
    Push(c, 0x0u);  // 00139457 push 0x00
    c.ecx = c.esp + 0x14u;  // 00139459 lea ecx, [esp+0x14]
    W8(c.esp + 0xCCu, uint8_t(0x11u));  // 0013945D mov byte ptr [esp+0xCC], 0x11
    CallAt(c, 0x0011D5D0, 0x0013946A);  // 00139465 call 0x0011D5D0
    c.edx = R32(0x922EECu);  // 0013946A mov edx, [0x00922EEC]
    c.ecx = c.esp + 0x10u;  // 00139470 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00139474 push ecx
    Push(c, c.edx);  // 00139475 push edx
    W8(c.esp + 0xD0u, uint8_t(0x12u));  // 00139476 mov byte ptr [esp+0xD0], 0x12
    CallAt(c, R32(0x9227D4u), 0x00139484);  // 0013947E call [0x009227D4]
    c.esp = c.esp + 0x8u;  // 00139484 add esp, 0x08
    if (int32_t(c.ebx) == 0) {  // 00139489 jnbe 0x001394A0
        Push(c, 0x4u);  // 0013948B push 0x04
        Push(c, 0x1u);  // 0013948D push 0x01
        c.ecx = c.esp + 0x1Cu;  // 0013948F lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x00139498);  // 00139493 call 0x0045C2E0
        c.ebx = R32(c.esp + 0x1Cu);  // 00139498 mov ebx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x14u);  // 0013949C mov ebp, [esp+0x14]
    }
    Push(c, 0x832430u);  // 001394A0 push 0x832430
    Push(c, c.ebp);  // 001394A5 push ebp
    CallAt(c, 0x0011D7C0, 0x001394AB);  // 001394A6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001394AB add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001394B0 jz 0x001394B9
        Push(c, 0x836830u);  // 001394B2 push 0x836830
        goto loc_0013951F;  // 001394B7 jmp 0x0013951F
    }
    if (c.ebx <= 0x1u) {  // 001394BC jnbe 0x001394D3
        Push(c, 0x5u);  // 001394BE push 0x05
        Push(c, 0x2u);  // 001394C0 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 001394C2 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x001394CB);  // 001394C6 call 0x0045C2E0
        c.ebp = R32(c.esp + 0x14u);  // 001394CB mov ebp, [esp+0x14]
        c.ebx = R32(c.esp + 0x1Cu);  // 001394CF mov ebx, [esp+0x1C]
    }
    c.eax = c.ebp + 0x4u;  // 001394D3 lea eax, [ebp+0x04]
    Push(c, 0x832430u);  // 001394D6 push 0x832430
    Push(c, c.eax);  // 001394DB push eax
    CallAt(c, 0x0011D7C0, 0x001394E1);  // 001394DC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001394E1 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0013951A;  // 001394E6 jnz 0x0013951A
    if (int32_t(c.ebx) == 0) {  // 001394EA jnbe 0x00139501
        Push(c, 0x4u);  // 001394EC push 0x04
        Push(c, 0x1u);  // 001394EE push 0x01
        c.ecx = c.esp + 0x1Cu;  // 001394F0 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045C2E0, 0x001394F9);  // 001394F4 call 0x0045C2E0
        c.ebx = R32(c.esp + 0x1Cu);  // 001394F9 mov ebx, [esp+0x1C]
        c.ebp = R32(c.esp + 0x14u);  // 001394FD mov ebp, [esp+0x14]
    }
    c.eax = c.esp + 0x10u;  // 00139501 lea eax, [esp+0x10]
    Push(c, c.ebp);  // 00139505 push ebp
    Push(c, c.eax);  // 00139506 push eax
    CallAt(c, 0x0011D820, 0x0013950C);  // 00139507 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0013950C add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013951A;  // 00139511 jz 0x0013951A
    Push(c, 0x836830u);  // 00139513 push 0x836830
    goto loc_0013951F;  // 00139518 jmp 0x0013951F
loc_0013951A:
    Push(c, 0x836824u);  // 0013951A push 0x836824
loc_0013951F:
    c.ecx = c.esp + 0x48u;  // 0013951F lea ecx, [esp+0x48]
    CallAt(c, 0x0011DD20, 0x00139528);  // 00139523 call 0x0011DD20
    Push(c, 0x0u);  // 00139528 push 0x00
    c.ecx = c.esp + 0x28u;  // 0013952A lea ecx, [esp+0x28]
    CallAt(c, 0x0011D5D0, 0x00139533);  // 0013952E call 0x0011D5D0
    c.eax = R32(0x922EECu);  // 00139533 mov eax, [0x00922EEC]
    c.ecx = c.esp + 0x24u;  // 00139538 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0013953C push ecx
    c.edx = c.esp + 0x48u;  // 0013953D lea edx, [esp+0x48]
    Push(c, c.edx);  // 00139541 push edx
    Push(c, c.eax);  // 00139542 push eax
    W8(c.esp + 0xD4u, uint8_t(0x13u));  // 00139543 mov byte ptr [esp+0xD4], 0x13
    CallAt(c, R32(0x922860u), 0x00139551);  // 0013954B call [0x00922860]
    c.ecx = c.esp + 0x30u;  // 00139551 lea ecx, [esp+0x30]
    Push(c, 0x832430u);  // 00139555 push 0x832430
    Push(c, c.ecx);  // 0013955A push ecx
    CallAt(c, 0x0011D7C0, 0x00139560);  // 0013955B call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 00139560 add esp, 0x14
    if ((c.eax & 0xFF) != 0) goto loc_001397E0;  // 00139565 jnz 0x001397E0
    Push(c, 0x0u);  // 0013956B push 0x00
    c.ecx = c.esp + 0x4Cu;  // 0013956D lea ecx, [esp+0x4C]
    CallAt(c, 0x0011D5D0, 0x00139576);  // 00139571 call 0x0011D5D0
    c.edx = R32(c.esp + 0x30u);  // 00139576 mov edx, [esp+0x30]
    c.eax = 0u;  // 0013957A xor eax, eax
    c.esi = 0u;  // 0013957C xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 00139580 setnle al
    W8(c.esp + 0xC8u, uint8_t(0x14u));  // 00139583 mov byte ptr [esp+0xC8], 0x14
    if (c.eax == 0) goto loc_001397CF;  // 0013958D jz 0x001397CF
loc_00139593:
    if (c.esi >= R32(c.esp + 0x30u)) {  // 00139597 jb 0x001395AA
        c.eax = c.esi + 0x1u;  // 00139599 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0013959C lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0013959F push ecx
        Push(c, c.eax);  // 001395A0 push eax
        c.ecx = c.esp + 0x30u;  // 001395A1 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x001395AA);  // 001395A5 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x28u);  // 001395AA mov edx, [esp+0x28]
    c.edi = R32(c.edx + c.esi * 4);  // 001395AE mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 001395B1 lea eax, [edx+esi*4]
    Push(c, c.edi);  // 001395B4 push edi
    CallAt(c, R32(0x922214u), 0x001395BB);  // 001395B5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001395BB add esp, 0x04
    if (c.eax == 0) goto loc_00139615;  // 001395C0 jz 0x00139615
    Push(c, c.edi);  // 001395C2 push edi
    CallAt(c, 0x0011DB20, 0x001395C8);  // 001395C3 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001395C8 add esp, 0x04
    if (c.eax == 0) goto loc_00139615;  // 001395CD jz 0x00139615
    Push(c, 0xDA24DBE7u);  // 001395CF push 0xDA24DBE7
    c.ecx = c.eax;  // 001395D4 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x001395DB);  // 001395D6 call 0x0011DB70
    if (c.eax != 0) {  // 001395DD jz 0x001395E3
        c.eax = R32(c.eax);  // 001395DF mov eax, [eax]
        goto loc_001395E5;  // 001395E1 jmp 0x001395E5
    }
    c.eax = 0u;  // 001395E3 xor eax, eax
loc_001395E5:
    Push(c, c.eax);  // 001395E5 push eax
    CallAt(c, R32(0x922214u), 0x001395EC);  // 001395E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001395EC add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 001395F1 setnz al
    c.eax = (c.eax & 0xFF);  // 001395F4 movzx eax, al
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 001395F9 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_00139615;  // 001395FE jz 0x00139615
    c.edx = R32(c.esp + 0x30u);  // 00139600 mov edx, [esp+0x30]
    c.esi = c.esi + 1u;  // 00139604 inc esi
    c.eax = 0u;  // 00139605 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 00139609 setl al
    if (c.eax != 0) goto loc_00139593;  // 0013960E jnz 0x00139593
    goto loc_001397CF;  // 00139610 jmp 0x001397CF
loc_00139615:
    c.ecx = c.esp + 0x24u;  // 00139615 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00139619 push ecx
    c.edx = c.esp + 0x94u;  // 0013961A lea edx, [esp+0x94]
    Push(c, c.edx);  // 00139621 push edx
    CallAt(c, 0x0011D8B0, 0x00139627);  // 00139622 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00139627 mov eax, [eax]
    Push(c, c.eax);  // 00139629 push eax
    c.ecx = c.esp + 0x8Cu;  // 0013962A lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00139631 push ecx
    CallAt(c, 0x0011F960, 0x00139637);  // 00139632 call 0x0011F960
    c.esp = c.esp + 0x10u;  // 00139637 add esp, 0x10
    Push(c, c.eax);  // 0013963A push eax
    c.ecx = c.esp + 0x4Cu;  // 0013963B lea ecx, [esp+0x4C]
    W8(c.esp + 0xCCu, uint8_t(0x15u));  // 0013963F mov byte ptr [esp+0xCC], 0x15
    CallAt(c, 0x0011D600, 0x0013964C);  // 00139647 call 0x0011D600
    c.ecx = c.esp + 0x80u;  // 0013964C lea ecx, [esp+0x80]
    W8(c.esp + 0xC8u, uint8_t(0x14u));  // 00139653 mov byte ptr [esp+0xC8], 0x14
    CallAt(c, 0x0011D640, 0x00139660);  // 0013965B call 0x0011D640
    c.xmm[0] = X86Xmm{};  // 00139660 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00139663 push 0x00
    c.edx = c.esp + 0x78u;  // 00139665 lea edx, [esp+0x78]
    Push(c, c.edx);  // 00139669 push edx
    c.eax = c.esp + 0x50u;  // 0013966A lea eax, [esp+0x50]
    Push(c, c.eax);  // 0013966E push eax
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0013966F movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 00139678 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00139681 movss [esp+0x88], xmm0
    CallAt(c, R32(0x9222F0u), 0x00139690);  // 0013968A call [0x009222F0]
    W32(c.esp + 0x2Cu, c.eax);  // 00139690 mov [esp+0x2C], eax
    c.eax = R32(c.esp + 0x3Cu);  // 00139694 mov eax, [esp+0x3C]
    c.esp = c.esp + 0xCu;  // 00139698 add esp, 0x0C
    if (c.esi >= c.eax) {  // 0013969D jb 0x001396B0
        c.edx = c.esi + 0x4u;  // 0013969F lea edx, [esi+0x04]
        Push(c, c.edx);  // 001396A2 push edx
        c.eax = c.esi + 0x1u;  // 001396A3 lea eax, [esi+0x01]
        Push(c, c.eax);  // 001396A6 push eax
        c.ecx = c.esp + 0x30u;  // 001396A7 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x001396B0);  // 001396AB call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 001396B0 mov ecx, [esp+0x28]
    c.ebx = c.esi * 4;  // 001396B4 lea ebx, [esi*4]
    c.edx = R32(c.ebx + c.ecx * 1);  // 001396BB mov edx, [ebx+ecx*1]
    c.edi = c.ebx + c.ecx * 1;  // 001396BE lea edi, [ebx+ecx*1]
    Push(c, c.edx);  // 001396C1 push edx
    c.eax = c.esp + 0xA0u;  // 001396C2 lea eax, [esp+0xA0]
    Push(c, c.eax);  // 001396C9 push eax
    CallAt(c, R32(0x922B20u), 0x001396D0);  // 001396CA call [0x00922B20]
    c.edx = R32(c.eax);  // 001396D0 mov edx, [eax]
    Push(c, c.ecx);  // 001396D2 push ecx
    c.ecx = c.esp;  // 001396D3 mov ecx, esp
    W32(c.ecx, c.edx);  // 001396D5 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 001396D7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001396DA mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 001396DD mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 001396E0 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x2Cu);  // 001396E3 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001396E7 push ecx
    CallAt(c, R32(0x922B24u), 0x001396EE);  // 001396E8 call [0x00922B24]
    c.eax = R32(c.esp + 0x40u);  // 001396EE mov eax, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 001396F2 add esp, 0x10
    if (c.esi >= c.eax) {  // 001396F7 jb 0x00139711
        c.edx = c.esi + 0x4u;  // 001396F9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 001396FC push edx
        c.eax = c.esi + 0x1u;  // 001396FD lea eax, [esi+0x01]
        Push(c, c.eax);  // 00139700 push eax
        c.ecx = c.esp + 0x30u;  // 00139701 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0013970A);  // 00139705 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 0013970A mov ecx, [esp+0x28]
        c.edi = c.ebx + c.ecx * 1;  // 0013970E lea edi, [ebx+ecx*1]
    }
    c.edx = R32(c.edi);  // 00139711 mov edx, [edi]
    Push(c, c.edx);  // 00139713 push edx
    c.eax = c.esp + 0xACu;  // 00139714 lea eax, [esp+0xAC]
    Push(c, c.eax);  // 0013971B push eax
    CallAt(c, R32(0x922BA0u), 0x00139722);  // 0013971C call [0x00922BA0]
    c.edx = R32(c.eax);  // 00139722 mov edx, [eax]
    Push(c, c.ecx);  // 00139724 push ecx
    c.ecx = c.esp;  // 00139725 mov ecx, esp
    W32(c.ecx, c.edx);  // 00139727 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00139729 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0013972C mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0013972F mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00139732 mov [ecx+0x08], eax
    c.ecx = R32(c.esp + 0x2Cu);  // 00139735 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00139739 push ecx
    CallAt(c, R32(0x922BA4u), 0x00139740);  // 0013973A call [0x00922BA4]
    c.eax = R32(c.esp + 0x40u);  // 00139740 mov eax, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 00139744 add esp, 0x10
    if (c.esi >= c.eax) {  // 00139749 jb 0x00139763
        c.edx = c.esi + 0x4u;  // 0013974B lea edx, [esi+0x04]
        Push(c, c.edx);  // 0013974E push edx
        c.eax = c.esi + 0x1u;  // 0013974F lea eax, [esi+0x01]
        Push(c, c.eax);  // 00139752 push eax
        c.ecx = c.esp + 0x30u;  // 00139753 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0013975C);  // 00139757 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 0013975C mov ecx, [esp+0x28]
        c.edi = c.ebx + c.ecx * 1;  // 00139760 lea edi, [ebx+ecx*1]
    }
    c.eax = R32(c.edi);  // 00139763 mov eax, [edi]
    c.edx = R32(c.esp + 0x20u);  // 00139765 mov edx, [esp+0x20]
    Push(c, c.eax);  // 00139769 push eax
    Push(c, c.edx);  // 0013976A push edx
    CallAt(c, R32(0x9224FCu), 0x00139771);  // 0013976B call [0x009224FC]
    c.eax = R32(c.esp + 0x38u);  // 00139771 mov eax, [esp+0x38]
    c.esp = c.esp + 0x8u;  // 00139775 add esp, 0x08
    if (c.esi >= c.eax) {  // 0013977A jb 0x00139792
        c.eax = c.esi + 0x4u;  // 0013977C lea eax, [esi+0x04]
        Push(c, c.eax);  // 0013977F push eax
        c.esi = c.esi + 1u;  // 00139780 inc esi
        Push(c, c.esi);  // 00139781 push esi
        c.ecx = c.esp + 0x30u;  // 00139782 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0013978B);  // 00139786 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 0013978B mov ecx, [esp+0x28]
        c.edi = c.ebx + c.ecx * 1;  // 0013978F lea edi, [ebx+ecx*1]
    }
    c.edi = R32(c.edi);  // 00139792 mov edi, [edi]
    Push(c, c.edi);  // 00139794 push edi
    CallAt(c, 0x0011DB20, 0x0013979A);  // 00139795 call 0x0011DB20
    c.esi = c.eax;  // 0013979A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013979C add esp, 0x04
    if (c.esi == 0) {  // 001397A1 jnz 0x001397A8
        c.esi = 0x922E94u;  // 001397A3 mov esi, 0x922E94
    }
    Push(c, 0xDA24DBE7u);  // 001397A8 push 0xDA24DBE7
    c.ecx = c.esi;  // 001397AD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001397B4);  // 001397AF call 0x0011DB70
    if (c.eax == 0) {  // 001397B6 jnz 0x001397C5
        Push(c, c.eax);  // 001397B8 push eax
        Push(c, 0xDA24DBE7u);  // 001397B9 push 0xDA24DBE7
        c.ecx = c.esi;  // 001397BE mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001397C5);  // 001397C0 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x20u);  // 001397C5 mov edx, [esp+0x20]
    c.ebx = R32(c.esp + 0x1Cu);  // 001397C9 mov ebx, [esp+0x1C]
    W32(c.eax, c.edx);  // 001397CD mov [eax], edx
loc_001397CF:
    c.ecx = c.esp + 0x48u;  // 001397CF lea ecx, [esp+0x48]
    W8(c.esp + 0xC8u, uint8_t(0x13u));  // 001397D3 mov byte ptr [esp+0xC8], 0x13
    CallAt(c, 0x0011D640, 0x001397E0);  // 001397DB call 0x0011D640
loc_001397E0:
    c.ecx = R32(0x922EECu);  // 001397E0 mov ecx, [0x00922EEC]
    c.eax = c.esp + 0x24u;  // 001397E6 lea eax, [esp+0x24]
    Push(c, c.eax);  // 001397EA push eax
    Push(c, c.ecx);  // 001397EB push ecx
    CallAt(c, R32(0x9227CCu), 0x001397F2);  // 001397EC call [0x009227CC]
    c.esp = c.esp + 0x8u;  // 001397F2 add esp, 0x08
    Push(c, 0x824750u);  // 001397F5 push 0x824750
    c.ecx = c.esp + 0x5Cu;  // 001397FA lea ecx, [esp+0x5C]
    CallAt(c, 0x0011EB50, 0x00139803);  // 001397FE call 0x0011EB50
    c.eax = R32(0x922EECu);  // 00139803 mov eax, [0x00922EEC]
    c.edx = c.esp + 0x58u;  // 00139808 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0013980C push edx
    Push(c, c.eax);  // 0013980D push eax
    W8(c.esp + 0xD0u, uint8_t(0x16u));  // 0013980E mov byte ptr [esp+0xD0], 0x16
    CallAt(c, R32(0x9227C4u), 0x0013981C);  // 00139816 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 0013981C add esp, 0x08
    c.ecx = c.esp + 0x58u;  // 0013981F lea ecx, [esp+0x58]
    W8(c.esp + 0xC8u, uint8_t(0x13u));  // 00139823 mov byte ptr [esp+0xC8], 0x13
    CallAt(c, 0x0011D640, 0x00139830);  // 0013982B call 0x0011D640
    Push(c, 0x824750u);  // 00139830 push 0x824750
    c.ecx = c.esp + 0x44u;  // 00139835 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0013983E);  // 00139839 call 0x0011EB50
    c.edx = R32(0x922EECu);  // 0013983E mov edx, [0x00922EEC]
    c.ecx = c.esp + 0x40u;  // 00139844 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00139848 push ecx
    Push(c, c.edx);  // 00139849 push edx
    W8(c.esp + 0xD0u, uint8_t(0x17u));  // 0013984A mov byte ptr [esp+0xD0], 0x17
    CallAt(c, R32(0x9227E0u), 0x00139858);  // 00139852 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 00139858 add esp, 0x08
    c.ecx = c.esp + 0x40u;  // 0013985B lea ecx, [esp+0x40]
    W8(c.esp + 0xC8u, uint8_t(0x13u));  // 0013985F mov byte ptr [esp+0xC8], 0x13
    CallAt(c, 0x0011D640, 0x0013986C);  // 00139867 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0013986C lea ecx, [esp+0x24]
    W8(c.esp + 0xC8u, uint8_t(0x12u));  // 00139870 mov byte ptr [esp+0xC8], 0x12
    CallAt(c, 0x0011D640, 0x0013987D);  // 00139878 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0013987D lea ecx, [esp+0x10]
    W8(c.esp + 0xC8u, uint8_t(0x11u));  // 00139881 mov byte ptr [esp+0xC8], 0x11
    CallAt(c, 0x0011D640, 0x0013988E);  // 00139889 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 0013988E lea ecx, [esp+0x44]
    W8(c.esp + 0xC8u, uint8_t(0xAu));  // 00139892 mov byte ptr [esp+0xC8], 0x0A
    CallAt(c, 0x0011D640, 0x0013989F);  // 0013989A call 0x0011D640
    ua = c.ebp;
    W8(c.esp + 0xC8u, uint8_t(0x7u));  // 001398A1 mov byte ptr [esp+0xC8], 0x07
    if (ua == 0) goto loc_001390F0;  // 001398A9 jz 0x001390F0
    c.edi = c.ebp + c.ebx * 4;  // 001398AF lea edi, [ebp+ebx*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 001398B5 mov esi, ebp
    if (ua == ub) goto loc_001398CE;  // 001398B7 jz 0x001398CE
    // 001398B9 lea esp, [esp] (filler)
loc_001398C0:
    c.ecx = c.esi;  // 001398C0 mov ecx, esi
    CallAt(c, 0x0011D640, 0x001398C7);  // 001398C2 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 001398C7 add esi, 0x04
    if (c.esi != c.edi) goto loc_001398C0;  // 001398CC jnz 0x001398C0
loc_001398CE:
    Push(c, c.ebp);  // 001398CE push ebp
    CallAt(c, 0x002F5E10, 0x001398D4);  // 001398CF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001398D4 add esp, 0x04
    goto loc_001390F0;  // 001398D7 jmp 0x001390F0
}

// BroScr_TankSpawnerThink (0013ACA0): (a tank) soldiers that come out of a tank: its tankspawner entities gathered, a random count of them kept, and each one, while fewer than 32 axis soldiers are there, moved to tag_hatch and spawned by its own thread, then a notify after ten seconds
void BroScr_TankSpawnerThink(X86Context& c) {
    bool f_13B1D6 = false;
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0013ACA0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0013ACA6 push 0xFFFFFFFF
    Push(c, 0x36C06Fu);  // 0013ACA8 push 0x36C06F
    Push(c, c.eax);  // 0013ACAD push eax
    W32(c.fs_base, c.esp);  // 0013ACAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 0013ACB5 sub esp, 0x9C
    Push(c, c.ebx);  // 0013ACBB push ebx
    Push(c, c.ebp);  // 0013ACBC push ebp
    c.ebp = R32(c.esp + 0xB8u);  // 0013ACBD mov ebp, [esp+0xB8]
    Push(c, c.esi);  // 0013ACC4 push esi
    Push(c, c.edi);  // 0013ACC5 push edi
    Push(c, c.ebp);  // 0013ACC6 push ebp
    CallAt(c, 0x0011DB20, 0x0013ACCC);  // 0013ACC7 call 0x0011DB20
    c.esi = c.eax;  // 0013ACCC mov esi, eax
    c.ebx = 0u;  // 0013ACCE xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 0013ACD0 add esp, 0x04
    if (c.esi == c.ebx) {  // 0013ACD5 jnz 0x0013ACDC
        c.esi = 0x922E94u;  // 0013ACD7 mov esi, 0x922E94
    }
    Push(c, 0x86550BEu);  // 0013ACDC push 0x86550BE
    c.ecx = c.esi;  // 0013ACE1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0013ACE8);  // 0013ACE3 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0013ACEA jnz 0x0013ACFE
        c.eax = R32(0x922EC0u);  // 0013ACEC mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0013ACF1 push eax
        Push(c, 0x86550BEu);  // 0013ACF2 push 0x86550BE
        c.ecx = c.esi;  // 0013ACF7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0013ACFE);  // 0013ACF9 call 0x0011EA10
    }
    c.ecx = c.esp + 0x4Cu;  // 0013ACFE lea ecx, [esp+0x4C]
    W32(c.eax, 0x1u);  // 0013AD02 mov dword ptr [eax], 0x01
    CallAt(c, 0x0017AC70, 0x0013AD0D);  // 0013AD08 call 0x0017AC70
    W32(c.esp + 0x14u, c.ebx);  // 0013AD0D mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 0013AD11 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0013AD15 mov [esp+0x1C], ebx
    Push(c, 0x8007D0u);  // 0013AD19 push 0x8007D0
    c.ecx = c.esp + 0x14u;  // 0013AD1E lea ecx, [esp+0x14]
    W32(c.esp + 0xB8u, c.ebx);  // 0013AD22 mov [esp+0xB8], ebx
    CallAt(c, 0x0011EB50, 0x0013AD2E);  // 0013AD29 call 0x0011EB50
    Push(c, c.ebx);  // 0013AD2E push ebx
    c.ecx = c.esp + 0x18u;  // 0013AD2F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0013AD33 push ecx
    c.eax = 0xD786B4Cu;  // 0013AD34 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0013AD39 push eax
    c.edx = c.esp + 0x1Cu;  // 0013AD3A lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0013AD3E push edx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 0013AD3F mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011F5D0, 0x0013AD4C);  // 0013AD47 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0013AD4C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0013AD4F lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 0013AD53 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x0013AD60);  // 0013AD5B call 0x0011D640
    if (R32(c.esp + 0x1Cu) <= c.ebx) {  // 0013AD64 jnbe 0x0013AD73
        Push(c, 0x4u);  // 0013AD66 push 0x04
        Push(c, 0x1u);  // 0013AD68 push 0x01
        c.ecx = c.esp + 0x1Cu;  // 0013AD6A lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0013AD73);  // 0013AD6E call 0x00015A90
    }
    c.eax = R32(c.esp + 0x14u);  // 0013AD73 mov eax, [esp+0x14]
    c.ecx = R32(c.eax);  // 0013AD77 mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 0013AD79 mov [esp+0x50], ecx
    if (R32(c.esp + 0x1Cu) <= 0x1u) {  // 0013AD82 jnbe 0x0013AD95
        Push(c, 0x5u);  // 0013AD84 push 0x05
        Push(c, 0x2u);  // 0013AD86 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 0013AD88 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0013AD91);  // 0013AD8C call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 0013AD91 mov eax, [esp+0x14]
    }
    ua = R32(c.esp + 0x1Cu); ub = 0x2u;
    c.edx = R32(c.eax + 0x4u);  // 0013AD9A mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 0013AD9D mov [esp+0x64], edx
    if (ua <= ub) {  // 0013ADA1 jnbe 0x0013ADB4
        Push(c, 0x6u);  // 0013ADA3 push 0x06
        Push(c, 0x3u);  // 0013ADA5 push 0x03
        c.ecx = c.esp + 0x1Cu;  // 0013ADA7 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0013ADB0);  // 0013ADAB call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 0013ADB0 mov eax, [esp+0x14]
    }
    c.ecx = R32(0x8CD3E0u);  // 0013ADB4 mov ecx, [0x008CD3E0]
    c.edx = R32(0x8CD3C8u);  // 0013ADBA mov edx, [0x008CD3C8]
    c.eax = c.eax + 0x8u;  // 0013ADC0 add eax, 0x08
    c.eax = R32(c.eax);  // 0013ADC3 mov eax, [eax]
    W32(c.esp + 0x78u, c.eax);  // 0013ADC5 mov [esp+0x78], eax
    c.eax = R32(0x8CD3B0u);  // 0013ADC9 mov eax, [0x008CD3B0]
    W32(c.esp + 0x54u, c.ecx);  // 0013ADCE mov [esp+0x54], ecx
    c.ecx = R32(0x8CD3ECu);  // 0013ADD2 mov ecx, [0x008CD3EC]
    W32(c.esp + 0x68u, c.edx);  // 0013ADD8 mov [esp+0x68], edx
    c.edx = R32(0x8CD3D4u);  // 0013ADDC mov edx, [0x008CD3D4]
    W32(c.esp + 0x7Cu, c.eax);  // 0013ADE2 mov [esp+0x7C], eax
    c.eax = R32(0x8CD3BCu);  // 0013ADE6 mov eax, [0x008CD3BC]
    Push(c, 0x2u);  // 0013ADEB push 0x02
    W32(c.esp + 0x5Cu, c.ecx);  // 0013ADED mov [esp+0x5C], ecx
    W32(c.esp + 0x70u, c.edx);  // 0013ADF1 mov [esp+0x70], edx
    W32(c.esp + 0x84u, c.eax);  // 0013ADF5 mov [esp+0x84], eax
    CallAt(c, R32(0x92222Cu), 0x0013AE02);  // 0013ADFC call [0x0092222C]
    c.eax = c.eax - 1u;  // 0013AE02 dec eax
    Push(c, 0x2u);  // 0013AE03 push 0x02
    W32(c.esp + 0x64u, c.eax);  // 0013AE05 mov [esp+0x64], eax
    CallAt(c, R32(0x92222Cu), 0x0013AE0F);  // 0013AE09 call [0x0092222C]
    c.eax = c.eax - 1u;  // 0013AE0F dec eax
    Push(c, 0x2u);  // 0013AE10 push 0x02
    W32(c.esp + 0x7Cu, c.eax);  // 0013AE12 mov [esp+0x7C], eax
    CallAt(c, R32(0x92222Cu), 0x0013AE1C);  // 0013AE16 call [0x0092222C]
    c.xmm[0] = X86Xmm{};  // 0013AE1C xorps xmm0, xmm0
    c.eax = c.eax - 1u;  // 0013AE1F dec eax
    Push(c, 0x3F800000u);  // 0013AE20 push 0x3F800000
    W32(c.esp + 0x94u, c.eax);  // 0013AE25 mov [esp+0x94], eax
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0013AE2C movss [esp+0x70], xmm0
    CallAt(c, R32(0x922230u), 0x0013AE38);  // 0013AE32 call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EBA8u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0013AE38 fadd [0x0083EBA8]
    Push(c, 0x3F800000u);  // 0013AE3E push 0x3F800000
    FstpF(c, c.esp + 0x88u);  // 0013AE43 fstp [esp+0x88]
    CallAt(c, R32(0x922230u), 0x0013AE50);  // 0013AE4A call [0x00922230]
    c.ecx = R32(c.esp + 0x88u);  // 0013AE50 mov ecx, [esp+0x88]
    c.esp = c.esp + 0x14u;  // 0013AE57 add esp, 0x14
    c.eax = 0x84785EA9u;  // 0013AE5A mov eax, 0x84785EA9
    Push(c, c.eax);  // 0013AE5F push eax
    Push(c, c.ecx);  // 0013AE60 push ecx
    FstpF(c, c.esp + 0x28u);  // 0013AE61 fstp [esp+0x28]
    W32(c.esp + 0x18u, c.ecx);  // 0013AE65 mov [esp+0x18], ecx
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0013AE69 movss xmm0, dword ptr [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 0013AE6F addss xmm0, [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBA8u));  // 0013AE75 addss xmm0, [0x0083EBA8]
    c.eax = c.esp;  // 0013AE7D mov eax, esp
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0013AE7F movss [esp+0x90], xmm0
    W32(c.esp + 0x28u, c.esp);  // 0013AE88 mov [esp+0x28], esp
    W32(c.eax, c.ebp);  // 0013AE8C mov [eax], ebp
    CallAt(c, 0x0011E570, 0x0013AE93);  // 0013AE8E call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0013AE93 add esp, 0x04
    c.eax = c.esp;  // 0013AE96 mov eax, esp
    c.edx = c.esp + 0x2Bu;  // 0013AE98 lea edx, [esp+0x2B]
    W32(c.esp + 0x24u, c.esp);  // 0013AE9C mov [esp+0x24], esp
    Push(c, c.edx);  // 0013AEA0 push edx
    W32(c.eax, c.ebp);  // 0013AEA1 mov [eax], ebp
    CallAt(c, 0x0012F0C0, 0x0013AEA8);  // 0013AEA3 call 0x0012F0C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013AEA8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013AEAA add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0013AEAF jz 0x0013AEF4
        Push(c, c.ebp);  // 0013AEB1 push ebp
        CallAt(c, 0x0011DB20, 0x0013AEB7);  // 0013AEB2 call 0x0011DB20
        c.esi = c.eax;  // 0013AEB7 mov esi, eax
        c.esp = c.esp + 0x4u;  // 0013AEB9 add esp, 0x04
        if (c.esi == c.ebx) {  // 0013AEBE jnz 0x0013AEC5
            c.esi = 0x922E94u;  // 0013AEC0 mov esi, 0x922E94
        }
        Push(c, 0x86550BEu);  // 0013AEC5 push 0x86550BE
        c.ecx = c.esi;  // 0013AECA mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0013AED1);  // 0013AECC call 0x0011DB70
        if (c.eax == c.ebx) {  // 0013AED3 jnz 0x0013AEE7
            c.eax = R32(0x922EC0u);  // 0013AED5 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0013AEDA push eax
            Push(c, 0x86550BEu);  // 0013AEDB push 0x86550BE
            c.ecx = c.esi;  // 0013AEE0 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0013AEE7);  // 0013AEE2 call 0x0011EA10
        }
        W32(c.eax, c.ebx);  // 0013AEE7 mov [eax], ebx
        c.eax = R32(c.esp + 0x14u);  // 0013AEE9 mov eax, [esp+0x14]
        f_13B1D6 = c.eax == c.ebx;  // 0013AEED cmp eax, ebx (the flags 0013B1D6 uses)
        goto loc_0013B1CB;  // 0013AEEF jmp 0x0013B1CB
    }
    Push(c, 0x8007C4u);  // 0013AEF4 push 0x8007C4
    c.ecx = c.esp + 0x14u;  // 0013AEF9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0013AF02);  // 0013AEFD call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0013AF02 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x10u;  // 0013AF0A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0013AF0E push eax
    c.ecx = c.esp + 0x2Cu;  // 0013AF0F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0013AF13 push ecx
    Push(c, c.ebp);  // 0013AF14 push ebp
    W8(c.esp + 0xC0u, uint8_t(0x2u));  // 0013AF15 mov byte ptr [esp+0xC0], 0x02
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0013AF1D movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0013AF23 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0013AF29 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x0013AF35);  // 0013AF2F call [0x0092261C]
    c.esp = c.esp + 0xCu;  // 0013AF35 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0013AF38 lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 0013AF3C mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x0013AF49);  // 0013AF44 call 0x0011D640
    Push(c, 0x8007C4u);  // 0013AF49 push 0x8007C4
    c.ecx = c.esp + 0x14u;  // 0013AF4E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0013AF57);  // 0013AF52 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0013AF57 movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x10u;  // 0013AF5F lea edx, [esp+0x10]
    Push(c, c.edx);  // 0013AF63 push edx
    c.eax = c.esp + 0x38u;  // 0013AF64 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0013AF68 push eax
    Push(c, c.ebp);  // 0013AF69 push ebp
    W8(c.esp + 0xC0u, uint8_t(0x3u));  // 0013AF6A mov byte ptr [esp+0xC0], 0x03
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0013AF72 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0013AF78 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0013AF7E movss [esp+0x48], xmm0
    CallAt(c, R32(0x922620u), 0x0013AF8A);  // 0013AF84 call [0x00922620]
    c.esp = c.esp + 0xCu;  // 0013AF8A add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0013AF8D lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 0013AF91 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x0013AF9E);  // 0013AF99 call 0x0011D640
    W32(c.esp + 0x40u, c.ebx);  // 0013AF9E mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 0013AFA2 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.ebx);  // 0013AFA6 mov [esp+0x48], ebx
    c.edi = R32(c.esp + 0x4Cu);  // 0013AFAA mov edi, [esp+0x4C]
    c.ecx = 0u;  // 0013AFAE xor ecx, ecx
    c.esi = 0u;  // 0013AFB0 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 0013AFB4 setnle cl
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0013AFB7 mov byte ptr [esp+0xB4], 0x04
    c.ebx = c.ecx;  // 0013AFBF mov ebx, ecx
    if (c.ebx == 0) goto loc_0013B037;  // 0013AFC3 jz 0x0013B037
    goto loc_0013AFD0;  // 0013AFC5 jmp 0x0013AFD0
loc_0013AFD0:
    Push(c, 0x83208Cu);  // 0013AFD0 push 0x83208C
    c.ecx = c.esp + 0x14u;  // 0013AFD5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0013AFDE);  // 0013AFD9 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 0013AFDE lea edx, [esp+0x10]
    Push(c, c.edx);  // 0013AFE2 push edx
    c.eax = c.esp + 0x44u;  // 0013AFE3 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0013AFE7 push eax
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 0013AFE8 mov byte ptr [esp+0xBC], 0x05
    CallAt(c, R32(0x9223D0u), 0x0013AFF6);  // 0013AFF0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0013AFF6 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0013AFF9 lea ecx, [esp+0x10]
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 0013AFFD mov byte ptr [esp+0xB4], 0x04
    CallAt(c, 0x0011D640, 0x0013B00A);  // 0013B005 call 0x0011D640
    if (int32_t(R32(c.esp + 0x48u)) > int32_t(0xAu)) {  // 0013B00F jle 0x0013B01B
        W32(c.esp + 0x5Cu, 0x1u);  // 0013B011 mov dword ptr [esp+0x5C], 0x01
        goto loc_0013B02B;  // 0013B019 jmp 0x0013B02B
    }
    Push(c, 0x2u);  // 0013B01B push 0x02
    CallAt(c, R32(0x92222Cu), 0x0013B023);  // 0013B01D call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0013B023 add esp, 0x04
    c.eax = c.eax - 1u;  // 0013B026 dec eax
    W32(c.esp + 0x5Cu, c.eax);  // 0013B027 mov [esp+0x5C], eax
loc_0013B02B:
    c.esi = c.esi + 1u;  // 0013B02B inc esi
    c.eax = 0u;  // 0013B02C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0013B030 setl al
    if (c.eax != 0) goto loc_0013AFD0;  // 0013B035 jnz 0x0013AFD0
loc_0013B037:
    c.ecx = R32(c.esp + 0x50u);  // 0013B037 mov ecx, [esp+0x50]
    Push(c, c.ecx);  // 0013B03B push ecx
    CallAt(c, R32(0x922214u), 0x0013B042);  // 0013B03C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013B042 add esp, 0x04
    if (c.eax == 0) {  // 0013B047 jnz 0x0013B05D
        c.eax = 0x1u;  // 0013B049 mov eax, 0x01
        W32(c.esp + 0x5Cu, c.eax);  // 0013B04E mov [esp+0x5C], eax
        W32(c.esp + 0x70u, c.eax);  // 0013B052 mov [esp+0x70], eax
        W32(c.esp + 0x84u, c.eax);  // 0013B056 mov [esp+0x84], eax
    }
    c.edi = 0u;  // 0013B05D xor edi, edi
    if (c.ebx == 0) goto loc_0013B193;  // 0013B061 jz 0x0013B193
    c.ebx = R32(c.esp + 0xBCu);  // 0013B067 mov ebx, [esp+0xBC]
    c.esi = c.esp + 0x50u;  // 0013B06E lea esi, [esp+0x50]
    W32(c.esp + 0x10u, c.esi);  // 0013B072 mov [esp+0x10], esi
    goto loc_0013B080;  // 0013B076 jmp 0x0013B080
loc_0013B078:
    c.esi = R32(c.esp + 0x10u);  // 0013B078 mov esi, [esp+0x10]
    // 0013B07C lea esp, [esp] (filler)
loc_0013B080:
    ua = c.edi; ub = 0x4u;
    c.eax = c.esi;  // 0013B083 mov eax, esi
    if (ua >= ub) {  // 0013B085 jb 0x0013B08E
        c.eax = c.esp + 0x8Cu;  // 0013B087 lea eax, [esp+0x8C]
    }
    c.edx = R32(c.eax);  // 0013B08E mov edx, [eax]
    Push(c, c.edx);  // 0013B090 push edx
    CallAt(c, R32(0x922214u), 0x0013B097);  // 0013B091 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013B097 add esp, 0x04
    if (c.eax != 0) {  // 0013B09C jz 0x0013B0F8
        ua = c.edi; ub = 0x4u;
        c.eax = c.esi;  // 0013B0A1 mov eax, esi
        if (ua >= ub) {  // 0013B0A3 jb 0x0013B0AC
            c.eax = c.esp + 0x8Cu;  // 0013B0A5 lea eax, [esp+0x8C]
        }
        c.eax = R32(c.eax);  // 0013B0AC mov eax, [eax]
        Push(c, 0x1u);  // 0013B0AE push 0x01
        Push(c, c.eax);  // 0013B0B0 push eax
        CallAt(c, R32(0x922B8Cu), 0x0013B0B7);  // 0013B0B1 call [0x00922B8C]
        c.ecx = c.esp + 0xA8u;  // 0013B0B7 lea ecx, [esp+0xA8]
        Push(c, c.ebp);  // 0013B0BE push ebp
        Push(c, c.ecx);  // 0013B0BF push ecx
        CallAt(c, R32(0x922B20u), 0x0013B0C6);  // 0013B0C0 call [0x00922B20]
        c.esp = c.esp + 0x10u;  // 0013B0C6 add esp, 0x10
        ua = c.edi; ub = 0x4u;
        c.ecx = c.esi;  // 0013B0CC mov ecx, esi
        if (ua >= ub) {  // 0013B0CE jb 0x0013B0D7
            c.ecx = c.esp + 0x8Cu;  // 0013B0D0 lea ecx, [esp+0x8C]
        }
        c.esi = R32(c.eax);  // 0013B0D7 mov esi, [eax]
        c.ecx = R32(c.ecx);  // 0013B0D9 mov ecx, [ecx]
        c.esp = c.esp - 0xCu;  // 0013B0DB sub esp, 0x0C
        c.edx = c.esp;  // 0013B0DE mov edx, esp
        W32(c.edx, c.esi);  // 0013B0E0 mov [edx], esi
        c.esi = R32(c.eax + 0x4u);  // 0013B0E2 mov esi, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 0013B0E5 mov eax, [eax+0x08]
        W32(c.edx + 0x4u, c.esi);  // 0013B0E8 mov [edx+0x04], esi
        Push(c, c.ecx);  // 0013B0EB push ecx
        W32(c.edx + 0x8u, c.eax);  // 0013B0EC mov [edx+0x08], eax
        CallAt(c, R32(0x922B24u), 0x0013B0F5);  // 0013B0EF call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 0013B0F5 add esp, 0x10
    }
    Push(c, 0x80u);  // 0013B0F8 push 0x80
    CallAt(c, R32(0x922928u), 0x0013B103);  // 0013B0FD call [0x00922928]
    c.esi = c.eax;  // 0013B103 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0013B105 add esp, 0x04
    if (c.esi != 0) {  // 0013B10A jz 0x0013B15F
        c.edx = c.esp + 0x4Cu;  // 0013B10C lea edx, [esp+0x4C]
        W32(c.esi, 0x8245B4u);  // 0013B110 mov dword ptr [esi], 0x8245B4
        W32(c.esi + 0x4u, 0x132490u);  // 0013B116 mov dword ptr [esi+0x04], 0x132490
        Push(c, c.edx);  // 0013B11D push edx
        c.ecx = c.esi + 0xCu;  // 0013B11E lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.ebx);  // 0013B121 mov [esi+0x08], ebx
        CallAt(c, 0x0017AD50, 0x0013B129);  // 0013B124 call 0x0017AD50
        c.ecx = R32(c.esp + 0x28u);  // 0013B129 mov ecx, [esp+0x28]
        c.edx = R32(c.esp + 0x2Cu);  // 0013B12D mov edx, [esp+0x2C]
        c.eax = c.esi + 0x68u;  // 0013B131 lea eax, [esi+0x68]
        W32(c.esi + 0x60u, c.edi);  // 0013B134 mov [esi+0x60], edi
        W32(c.esi + 0x64u, c.ebp);  // 0013B137 mov [esi+0x64], ebp
        W32(c.eax, c.ecx);  // 0013B13A mov [eax], ecx
        c.ecx = R32(c.esp + 0x30u);  // 0013B13C mov ecx, [esp+0x30]
        W32(c.eax + 0x4u, c.edx);  // 0013B140 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.ecx);  // 0013B143 mov [eax+0x08], ecx
        c.eax = R32(c.esp + 0x34u);  // 0013B146 mov eax, [esp+0x34]
        c.ecx = R32(c.esp + 0x38u);  // 0013B14A mov ecx, [esp+0x38]
        c.edx = c.esi + 0x74u;  // 0013B14E lea edx, [esi+0x74]
        W32(c.edx, c.eax);  // 0013B151 mov [edx], eax
        c.eax = R32(c.esp + 0x3Cu);  // 0013B153 mov eax, [esp+0x3C]
        W32(c.edx + 0x4u, c.ecx);  // 0013B157 mov [edx+0x04], ecx
        W32(c.edx + 0x8u, c.eax);  // 0013B15A mov [edx+0x08], eax
        goto loc_0013B161;  // 0013B15D jmp 0x0013B161
    }
    c.esi = 0u;  // 0013B15F xor esi, esi
loc_0013B161:
    Push(c, 0x0u);  // 0013B161 push 0x00
    Push(c, c.esi);  // 0013B163 push esi
    Push(c, c.ebx);  // 0013B164 push ebx
    Push(c, 0x0u);  // 0013B165 push 0x00
    Push(c, 0x0u);  // 0013B167 push 0x00
    Push(c, 0x0u);  // 0013B169 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0013B171);  // 0013B16B call [0x0092216C]
    c.esi = R32(c.esp + 0x28u);  // 0013B171 mov esi, [esp+0x28]
    c.edx = R32(c.esp + 0x64u);  // 0013B175 mov edx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 0013B179 add esp, 0x18
    c.edi = c.edi + 1u;  // 0013B17C inc edi
    c.esi = c.esi + 0x14u;  // 0013B17D add esi, 0x14
    c.eax = 0u;  // 0013B180 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 0013B184 setl al
    W32(c.esp + 0x10u, c.esi);  // 0013B187 mov [esp+0x10], esi
    if (c.eax != 0) goto loc_0013B078;  // 0013B18D jnz 0x0013B078
loc_0013B193:
    Push(c, 0x41200000u);  // 0013B193 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x0013B19D);  // 0013B198 call 0x0011E4F0
    Push(c, 0x9D03D3CFu);  // 0013B19D push 0x9D03D3CF
    Push(c, c.ebp);  // 0013B1A2 push ebp
    CallAt(c, R32(0x9221A4u), 0x0013B1A9);  // 0013B1A3 call [0x009221A4]
    c.eax = R32(c.esp + 0x4Cu);  // 0013B1A9 mov eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 0013B1AD add esp, 0x0C
    ua = c.eax;
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 0013B1B2 mov byte ptr [esp+0xB4], 0x00
    if (ua != 0) {  // 0013B1BA jz 0x0013B1C5
        Push(c, c.eax);  // 0013B1BC push eax
        CallAt(c, 0x002F5E10, 0x0013B1C2);  // 0013B1BD call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013B1C2 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 0013B1C5 mov eax, [esp+0x14]
    f_13B1D6 = c.eax == 0;  // 0013B1C9 test eax, eax (the flags 0013B1D6 uses)
loc_0013B1CB:
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 0013B1CB mov dword ptr [esp+0xB4], 0xFFFFFFFF
    if (!(f_13B1D6)) {  // 0013B1D6 jz 0x0013B1E1
        Push(c, c.eax);  // 0013B1D8 push eax
        CallAt(c, 0x002F5E10, 0x0013B1DE);  // 0013B1D9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0013B1DE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xACu);  // 0013B1E1 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 0013B1E8 pop edi
    c.esi = Pop(c);  // 0013B1E9 pop esi
    c.ebp = Pop(c);  // 0013B1EA pop ebp
    W32(c.fs_base, c.ecx);  // 0013B1EB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013B1F2 pop ebx
    c.esp = c.esp + 0xA8u;  // 0013B1F3 add esp, 0xA8
    return Ret(c);  // 0013B1F9 ret
}

// BroScr_FollowNodeChain (0013B880): (an AI, its first node, the settings) an AI sent along a chain of nodes: at each its goal radius and goal set and the arrival waited for, a gun there used (misc_mg42, misc_turret; BroScr_UseNodeTurret), the node's delay waited, its panzer or notify handled, and the next node taken by its target, a random one of several; at the end the last goal's radius by the node's text (no_last_goal, sometimes, player)
void BroScr_FollowNodeChain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0013B880 push 0xFFFFFFFF
    Push(c, 0x36C117u);  // 0013B882 push 0x36C117
    c.eax = R32(c.fs_base);  // 0013B887 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0013B88D push eax
    W32(c.fs_base, c.esp);  // 0013B88E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0013B895 sub esp, 0x48
    Push(c, c.ebx);  // 0013B898 push ebx
    Push(c, c.ebp);  // 0013B899 push ebp
    Push(c, c.esi);  // 0013B89A push esi
    c.esi = 0u;  // 0013B89B xor esi, esi
    Push(c, c.edi);  // 0013B89D push edi
    W32(c.esp + 0x14u, c.esi);  // 0013B89E mov [esp+0x14], esi
    c.edi = R32(c.esp + 0x68u);  // 0013B8A2 mov edi, [esp+0x68]
    Push(c, 0x6730AE8u);  // 0013B8A6 push 0x6730AE8
    Push(c, c.edi);  // 0013B8AB push edi
    W32(c.esp + 0x68u, c.esi);  // 0013B8AC mov [esp+0x68], esi
    CallAt(c, R32(0x922188u), 0x0013B8B6);  // 0013B8B0 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0013B8B6 add esp, 0x08
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0013B8B9 mov byte ptr [esp+0x1C], 0x00
    c.ebp = 0u;  // 0013B8BE xor ebp, ebp
loc_0013B8C0:
    c.eax = R32(c.esp + 0x6Cu);  // 0013B8C0 mov eax, [esp+0x6C]
loc_0013B8C4:
    if (c.eax == c.esi) goto loc_0013BBFC;  // 0013B8C6 jz 0x0013BBFC
    if (c.eax == 0xFFFFFFFFu) goto loc_0013BBFC;  // 0013B8CF jz 0x0013BBFC
    Push(c, c.eax);  // 0013B8D5 push eax
    c.eax = c.esp + 0x6Cu;  // 0013B8D6 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0013B8DA push eax
    CallAt(c, 0x0018B200, 0x0013B8E0);  // 0013B8DB call 0x0018B200
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013B8E0 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013B8E2 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0013B8E7 jz 0x0013B90B
        c.ecx = R32(c.esp + 0x6Cu);  // 0013B8E9 mov ecx, [esp+0x6C]
        Push(c, c.ecx);  // 0013B8ED push ecx
        c.edx = c.esp + 0x48u;  // 0013B8EE lea edx, [esp+0x48]
        Push(c, c.edx);  // 0013B8F2 push edx
        CallAt(c, 0x0018B1E0, 0x0013B8F8);  // 0013B8F3 call 0x0018B1E0
        c.eax = R32(c.eax);  // 0013B8F8 mov eax, [eax]
        c.ecx = c.eax;  // 0013B8FA mov ecx, eax
        Push(c, c.ecx);  // 0013B8FC push ecx
        Push(c, c.edi);  // 0013B8FD push edi
        W32(c.esp + 0x34u, c.eax);  // 0013B8FE mov [esp+0x34], eax
        CallAt(c, R32(0x922DF4u), 0x0013B908);  // 0013B902 call [0x00922DF4]
        c.esp = c.esp + 0x10u;  // 0013B908 add esp, 0x10
    }
    c.edx = c.esp + 0x28u;  // 0013B90B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0013B90F push edx
    c.ecx = c.esp + 0x70u;  // 0013B910 lea ecx, [esp+0x70]
    CallAt(c, 0x00119A80, 0x0013B919);  // 0013B914 call 0x00119A80
    ua = R32(c.eax); ub = c.esi;
    c.ecx = c.esp + 0x28u;  // 0013B91B lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0013B91F setnz bl
    CallAt(c, 0x0011D640, 0x0013B927);  // 0013B922 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0013BA6C;  // 0013B929 jz 0x0013BA6C
    c.eax = c.esp + 0x2Cu;  // 0013B92F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0013B933 push eax
    c.ecx = c.esp + 0x70u;  // 0013B934 lea ecx, [esp+0x70]
    CallAt(c, 0x00119A80, 0x0013B93D);  // 0013B938 call 0x00119A80
    Push(c, 0x1u);  // 0013B93D push 0x01
    Push(c, c.esi);  // 0013B93F push esi
    Push(c, c.esi);  // 0013B940 push esi
    Push(c, 0xD786B4Cu);  // 0013B941 push 0xD786B4C
    Push(c, c.eax);  // 0013B946 push eax
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0013B947 mov byte ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x0013B952);  // 0013B94C call [0x009221C4]
    c.ebp = c.eax;  // 0013B952 mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0013B954 add esp, 0x14
    c.ecx = c.esp + 0x2Cu;  // 0013B957 lea ecx, [esp+0x2C]
    W32(c.esp + 0x18u, c.ebp);  // 0013B95B mov [esp+0x18], ebp
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0013B95F mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x0013B969);  // 0013B964 call 0x0011D640
    Push(c, c.ebp);  // 0013B969 push ebp
    CallAt(c, R32(0x922214u), 0x0013B970);  // 0013B96A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013B970 add esp, 0x04
    if (c.eax == 0) goto loc_0013B9DE;  // 0013B975 jz 0x0013B9DE
    c.ecx = c.esp + 0x34u;  // 0013B977 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0013B97B push ecx
    c.ecx = c.esp + 0x1Cu;  // 0013B97C lea ecx, [esp+0x1C]
    CallAt(c, 0x00119D00, 0x0013B985);  // 0013B980 call 0x00119D00
    c.edx = R32(c.esp + 0x14u);  // 0013B985 mov edx, [esp+0x14]
    c.edx = c.edx | 0x1u;  // 0013B989 or edx, 0x01
    Push(c, 0x839E80u);  // 0013B98C push 0x839E80
    Push(c, c.eax);  // 0013B991 push eax
    W8(c.esp + 0x68u, uint8_t(0x2u));  // 0013B992 mov byte ptr [esp+0x68], 0x02
    W32(c.esp + 0x1Cu, c.edx);  // 0013B997 mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x0013B9A0);  // 0013B99B call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013B9A0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0013B9A5 jnz 0x0013B9DA
        c.edx = c.esp + 0x30u;  // 0013B9A7 lea edx, [esp+0x30]
        Push(c, c.edx);  // 0013B9AB push edx
        c.ecx = c.esp + 0x1Cu;  // 0013B9AC lea ecx, [esp+0x1C]
        CallAt(c, 0x00119D00, 0x0013B9B5);  // 0013B9B0 call 0x00119D00
        c.edx = R32(c.esp + 0x14u);  // 0013B9B5 mov edx, [esp+0x14]
        c.edx = c.edx | 0x2u;  // 0013B9B9 or edx, 0x02
        Push(c, 0x839E8Cu);  // 0013B9BC push 0x839E8C
        Push(c, c.eax);  // 0013B9C1 push eax
        W32(c.esp + 0x68u, 0x3u);  // 0013B9C2 mov dword ptr [esp+0x68], 0x03
        W32(c.esp + 0x1Cu, c.edx);  // 0013B9CA mov [esp+0x1C], edx
        CallAt(c, 0x0011D7C0, 0x0013B9D3);  // 0013B9CE call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0013B9D3 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_0013B9DE;  // 0013B9D8 jz 0x0013B9DE
    }
    SetLow8(c.ebx, 0x1u);  // 0013B9DA mov bl, 0x01
    goto loc_0013B9E0;  // 0013B9DC jmp 0x0013B9E0
loc_0013B9DE:
    SetLow8(c.ebx, 0u);  // 0013B9DE xor bl, bl
loc_0013B9E0:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x60u, 0x2u);  // 0013B9E5 mov dword ptr [esp+0x60], 0x02
    if ((ua & ub) != 0) {  // 0013B9ED jz 0x0013BA03
        c.eax = R32(c.esp + 0x14u);  // 0013B9EF mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 0013B9F3 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x30u;  // 0013B9F6 lea ecx, [esp+0x30]
        W32(c.esp + 0x14u, c.eax);  // 0013B9FA mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0013BA03);  // 0013B9FE call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x60u, c.esi);  // 0013BA08 mov [esp+0x60], esi
    if ((ua & ub) != 0) {  // 0013BA0C jz 0x0013BA22
        c.eax = R32(c.esp + 0x14u);  // 0013BA0E mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0013BA12 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x34u;  // 0013BA15 lea ecx, [esp+0x34]
        W32(c.esp + 0x14u, c.eax);  // 0013BA19 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0013BA22);  // 0013BA1D call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0013BA6C;  // 0013BA24 jz 0x0013BA6C
    Push(c, 0x10u);  // 0013BA26 push 0x10
    CallAt(c, R32(0x922928u), 0x0013BA2E);  // 0013BA28 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0013BA2E add esp, 0x04
    if (c.eax != c.esi) {  // 0013BA33 jz 0x0013BA4A
        W32(c.eax, 0x7F4A28u);  // 0013BA35 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x19A400u);  // 0013BA3B mov dword ptr [eax+0x04], 0x19A400
        W32(c.eax + 0x8u, c.ebp);  // 0013BA42 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.edi);  // 0013BA45 mov [eax+0x0C], edi
        goto loc_0013BA4C;  // 0013BA48 jmp 0x0013BA4C
    }
    c.eax = 0u;  // 0013BA4A xor eax, eax
loc_0013BA4C:
    Push(c, c.esi);  // 0013BA4C push esi
    Push(c, c.eax);  // 0013BA4D push eax
    Push(c, c.ebp);  // 0013BA4E push ebp
    Push(c, c.esi);  // 0013BA4F push esi
    Push(c, c.esi);  // 0013BA50 push esi
    Push(c, c.esi);  // 0013BA51 push esi
    CallAt(c, R32(0x92216Cu), 0x0013BA58);  // 0013BA52 call [0x0092216C]
    Push(c, 0x40800000u);  // 0013BA58 push 0x40800000
    Push(c, c.edi);  // 0013BA5D push edi
    CallAt(c, R32(0x922DF4u), 0x0013BA64);  // 0013BA5E call [0x00922DF4]
    c.esp = c.esp + 0x20u;  // 0013BA64 add esp, 0x20
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0013BA67 mov byte ptr [esp+0x1C], 0x01
loc_0013BA6C:
    c.eax = c.esp + 0x6Cu;  // 0013BA6C lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0013BA70 push eax
    Push(c, c.edi);  // 0013BA71 push edi
    CallAt(c, R32(0x922688u), 0x0013BA78);  // 0013BA72 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0013BA78 add esp, 0x08
    c.eax = 0x32304Cu;  // 0013BA7B mov eax, 0x32304C
    Push(c, c.eax);  // 0013BA80 push eax
    Push(c, c.ecx);  // 0013BA81 push ecx
    c.eax = c.esp;  // 0013BA82 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0013BA84 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0013BA88 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0013BA8F);  // 0013BA8A call 0x0011E570
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x24u)));  // 0013BA8F mov al, byte ptr [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0013BA93 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013BAC9;  // 0013BA98 jz 0x0013BAC9
    Push(c, c.ebp);  // 0013BA9A push ebp
    CallAt(c, R32(0x922214u), 0x0013BAA1);  // 0013BA9B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0013BAA1 add esp, 0x04
    if (c.eax == 0) goto loc_0013BAC9;  // 0013BAA6 jz 0x0013BAC9
    c.ecx = R32(0x922EA8u);  // 0013BAA8 mov ecx, [0x00922EA8]
    Push(c, c.ecx);  // 0013BAAE push ecx
    Push(c, c.ecx);  // 0013BAAF push ecx
    c.eax = c.esp;  // 0013BAB0 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0013BAB2 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0013BAB6 push ecx
    W32(c.eax, c.ebp);  // 0013BAB7 mov [eax], ebp
    c.eax = c.esp;  // 0013BAB9 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0013BABB mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0013BABF mov [eax], edi
    CallAt(c, 0x001A6730, 0x0013BAC6);  // 0013BAC1 call 0x001A6730
    c.esp = c.esp + 0xCu;  // 0013BAC6 add esp, 0x0C
loc_0013BAC9:
    c.edx = R32(c.esp + 0x6Cu);  // 0013BAC9 mov edx, [esp+0x6C]
    Push(c, c.edx);  // 0013BACD push edx
    c.eax = c.esp + 0x17u;  // 0013BACE lea eax, [esp+0x17]
    Push(c, c.eax);  // 0013BAD2 push eax
    CallAt(c, 0x00198A80, 0x0013BAD8);  // 0013BAD3 call 0x00198A80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013BAD8 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013BADA add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0013BADF jz 0x0013BB01
        c.ecx = R32(c.esp + 0x6Cu);  // 0013BAE1 mov ecx, [esp+0x6C]
        Push(c, c.ecx);  // 0013BAE5 push ecx
        c.edx = c.esp + 0x4Cu;  // 0013BAE6 lea edx, [esp+0x4C]
        Push(c, c.edx);  // 0013BAEA push edx
        CallAt(c, 0x0018B150, 0x0013BAF0);  // 0013BAEB call 0x0018B150
        c.eax = R32(c.eax);  // 0013BAF0 mov eax, [eax]
        c.ecx = c.eax;  // 0013BAF2 mov ecx, eax
        Push(c, c.ecx);  // 0013BAF4 push ecx
        W32(c.esp + 0x44u, c.eax);  // 0013BAF5 mov [esp+0x44], eax
        CallAt(c, 0x0011E4F0, 0x0013BAFE);  // 0013BAF9 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 0013BAFE add esp, 0x0C
    }
    c.edx = c.esp + 0x3Cu;  // 0013BB01 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0013BB05 push edx
    c.ecx = c.esp + 0x70u;  // 0013BB06 lea ecx, [esp+0x70]
    CallAt(c, 0x00119A80, 0x0013BB0F);  // 0013BB0A call 0x00119A80
    ua = R32(c.eax); ub = c.esi;
    c.ecx = c.esp + 0x3Cu;  // 0013BB11 lea ecx, [esp+0x3C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0013BB15 setnz bl
    CallAt(c, 0x0011D640, 0x0013BB1D);  // 0013BB18 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0013BBFC;  // 0013BB1F jz 0x0013BBFC
    W32(c.esp + 0x4Cu, c.esi);  // 0013BB25 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 0013BB29 mov [esp+0x50], esi
    W32(c.esp + 0x54u, c.esi);  // 0013BB2D mov [esp+0x54], esi
    Push(c, 0x82DDA8u);  // 0013BB31 push 0x82DDA8
    c.ecx = c.esp + 0x24u;  // 0013BB36 lea ecx, [esp+0x24]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 0013BB3A mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011EB50, 0x0013BB44);  // 0013BB3F call 0x0011EB50
    c.eax = c.esp + 0x40u;  // 0013BB44 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0013BB48 push eax
    c.ecx = c.esp + 0x70u;  // 0013BB49 lea ecx, [esp+0x70]
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0013BB4D mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x00119A80, 0x0013BB57);  // 0013BB52 call 0x00119A80
    c.ecx = c.esp + 0x4Cu;  // 0013BB57 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0013BB5B push ecx
    c.edx = c.esp + 0x24u;  // 0013BB5C lea edx, [esp+0x24]
    Push(c, c.edx);  // 0013BB60 push edx
    Push(c, c.eax);  // 0013BB61 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 0013BB62 mov byte ptr [esp+0x6C], 0x06
    CallAt(c, 0x0011F1B0, 0x0013BB6C);  // 0013BB67 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0013BB6C add esp, 0x0C
    c.ecx = c.esp + 0x40u;  // 0013BB6F lea ecx, [esp+0x40]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 0013BB73 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x0013BB7D);  // 0013BB78 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 0013BB7D lea ecx, [esp+0x20]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 0013BB81 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x0013BB8B);  // 0013BB86 call 0x0011D640
    c.eax = R32(c.esp + 0x54u);  // 0013BB8B mov eax, [esp+0x54]
    if (int32_t(c.eax) > int32_t(0x1u)) {  // 0013BB92 jle 0x0013BBC6
        Push(c, c.eax);  // 0013BB94 push eax
        CallAt(c, R32(0x92222Cu), 0x0013BB9B);  // 0013BB95 call [0x0092222C]
        c.esi = c.eax;  // 0013BB9B mov esi, eax
        c.eax = R32(c.esp + 0x58u);  // 0013BB9D mov eax, [esp+0x58]
        c.esp = c.esp + 0x4u;  // 0013BBA1 add esp, 0x04
        if (c.esi >= c.eax) {  // 0013BBA6 jb 0x0013BBB9
            c.eax = c.esi + 0x4u;  // 0013BBA8 lea eax, [esi+0x04]
            Push(c, c.eax);  // 0013BBAB push eax
            c.ecx = c.esi + 0x1u;  // 0013BBAC lea ecx, [esi+0x01]
            Push(c, c.ecx);  // 0013BBAF push ecx
            c.ecx = c.esp + 0x54u;  // 0013BBB0 lea ecx, [esp+0x54]
            CallAt(c, 0x0045D480, 0x0013BBB9);  // 0013BBB4 call 0x0045D480
        }
        c.ecx = R32(c.esp + 0x4Cu);  // 0013BBB9 mov ecx, [esp+0x4C]
        c.eax = c.ecx + c.esi * 4;  // 0013BBBD lea eax, [ecx+esi*4]
        c.eax = R32(c.eax);  // 0013BBC0 mov eax, [eax]
        c.esi = 0u;  // 0013BBC2 xor esi, esi
        goto loc_0013BBDD;  // 0013BBC4 jmp 0x0013BBDD
    }
    if (c.eax <= c.esi) {  // 0013BBC8 jnbe 0x0013BBD7
        Push(c, 0x4u);  // 0013BBCA push 0x04
        Push(c, 0x1u);  // 0013BBCC push 0x01
        c.ecx = c.esp + 0x54u;  // 0013BBCE lea ecx, [esp+0x54]
        CallAt(c, 0x0045D480, 0x0013BBD7);  // 0013BBD2 call 0x0045D480
    }
    c.ecx = R32(c.esp + 0x4Cu);  // 0013BBD7 mov ecx, [esp+0x4C]
    c.eax = R32(c.ecx);  // 0013BBDB mov eax, [ecx]
loc_0013BBDD:
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x6Cu, c.eax);  // 0013BBDF mov [esp+0x6C], eax
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0013BBE3 mov byte ptr [esp+0x60], 0x00
    if (ua == ub) goto loc_0013B8C4;  // 0013BBE8 jz 0x0013B8C4
    Push(c, c.ecx);  // 0013BBEE push ecx
    CallAt(c, 0x002F5E10, 0x0013BBF4);  // 0013BBEF call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0013BBF4 add esp, 0x04
    goto loc_0013B8C0;  // 0013BBF7 jmp 0x0013B8C0
loc_0013BBFC:
    Push(c, c.ecx);  // 0013BBFC push ecx
    W32(c.esp + 0x6Cu, c.esp);  // 0013BBFD mov [esp+0x6C], esp
    c.eax = c.esp;  // 0013BC01 mov eax, esp
    c.edx = c.esp + 0x6Cu;  // 0013BC03 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 0013BC07 push edx
    W32(c.eax, c.edi);  // 0013BC08 mov [eax], edi
    CallAt(c, 0x0018F100, 0x0013BC0F);  // 0013BC0A call 0x0018F100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0013BC0F mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0013BC11 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0013BC55;  // 0013BC16 jz 0x0013BC55
    Push(c, c.ecx);  // 0013BC18 push ecx
    c.eax = c.esp;  // 0013BC19 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0013BC1B mov [esp+0x6C], esp
    W32(c.eax, c.edi);  // 0013BC1F mov [eax], edi
    CallAt(c, 0x0018F0C0, 0x0013BC26);  // 0013BC21 call 0x0018F0C0
    c.ecx = R32(c.eax);  // 0013BC26 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0013BC28 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_0013BC55;  // 0013BC2E jnz 0x0013BC55
    c.eax = R32(0x922EE0u);  // 0013BC30 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x318u);  // 0013BC35 mov ecx, [eax+0x318]
    if (c.ecx == c.esi) goto loc_0013BC55;  // 0013BC3D jz 0x0013BC55
    Push(c, c.ecx);  // 0013BC3F push ecx
    c.eax = c.esp;  // 0013BC40 mov eax, esp
    W32(c.esp + 0x6Cu, c.esp);  // 0013BC42 mov [esp+0x6C], esp
    Push(c, c.ecx);  // 0013BC46 push ecx
    Push(c, c.esi);  // 0013BC47 push esi
    Push(c, c.esi);  // 0013BC48 push esi
    Push(c, c.esi);  // 0013BC49 push esi
    Push(c, c.esi);  // 0013BC4A push esi
    W32(c.eax, c.edi);  // 0013BC4B mov [eax], edi
    CallAt(c, 0x0011A910, 0x0013BC52);  // 0013BC4D call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0013BC52 add esp, 0x18
loc_0013BC55:
    c.eax = R32(c.esp + 0x6Cu);  // 0013BC55 mov eax, [esp+0x6C]
    if (c.eax == c.esi) goto loc_0013BC85;  // 0013BC5B jz 0x0013BC85
    if (c.eax == 0xFFFFFFFFu) goto loc_0013BC85;  // 0013BC60 jz 0x0013BC85
    c.ecx = c.esp + 0x68u;  // 0013BC62 lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 0013BC66 push ecx
    c.ecx = c.esp + 0x70u;  // 0013BC67 lea ecx, [esp+0x70]
    CallAt(c, 0x0011B9A0, 0x0013BC70);  // 0013BC6B call 0x0011B9A0
    c.edx = R32(c.esp + 0x14u);  // 0013BC70 mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 0013BC74 mov ecx, [eax]
    c.edx = c.edx | 0x4u;  // 0013BC76 or edx, 0x04
    ua = c.ecx; ub = c.esi;
    W32(c.esp + 0x14u, c.edx);  // 0013BC7B mov [esp+0x14], edx
    if (ua == ub) goto loc_0013BC85;  // 0013BC7F jz 0x0013BC85
    SetLow8(c.ebx, 0x1u);  // 0013BC81 mov bl, 0x01
    goto loc_0013BC87;  // 0013BC83 jmp 0x0013BC87
loc_0013BC85:
    SetLow8(c.ebx, 0u);  // 0013BC85 xor bl, bl
loc_0013BC87:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x4u) != 0) {  // 0013BC8C jz 0x0013BC97
        c.ecx = c.esp + 0x68u;  // 0013BC8E lea ecx, [esp+0x68]
        CallAt(c, 0x0011D640, 0x0013BC97);  // 0013BC92 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0013BC99 jz 0x0013BCD4
        c.edx = c.esp + 0x68u;  // 0013BC9B lea edx, [esp+0x68]
        Push(c, c.edx);  // 0013BC9F push edx
        c.ecx = c.esp + 0x70u;  // 0013BCA0 lea ecx, [esp+0x70]
        CallAt(c, 0x0011B9A0, 0x0013BCA9);  // 0013BCA4 call 0x0011B9A0
        Push(c, 0x824838u);  // 0013BCA9 push 0x824838
        Push(c, c.eax);  // 0013BCAE push eax
        W8(c.esp + 0x68u, uint8_t(0x7u));  // 0013BCAF mov byte ptr [esp+0x68], 0x07
        CallAt(c, 0x0011D7C0, 0x0013BCB9);  // 0013BCB4 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0013BCB9 add esp, 0x08
        c.ecx = c.esp + 0x68u;  // 0013BCBC lea ecx, [esp+0x68]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 0013BCC0 mov bl, al
        W8(c.esp + 0x60u, uint8_t(0x0u));  // 0013BCC2 mov byte ptr [esp+0x60], 0x00
        CallAt(c, 0x0011D640, 0x0013BCCC);  // 0013BCC7 call 0x0011D640
        if ((c.ebx & 0xFF) != 0) goto loc_0013BDD8;  // 0013BCCE jnz 0x0013BDD8
    }
    if (R32(c.esp + 0x70u) == c.esi) goto loc_0013BDB5;  // 0013BCD8 jz 0x0013BDB5
    c.eax = c.esp + 0x70u;  // 0013BCDE lea eax, [esp+0x70]
    Push(c, 0x7F5CD0u);  // 0013BCE2 push 0x7F5CD0
    Push(c, c.eax);  // 0013BCE7 push eax
    CallAt(c, 0x0011D7C0, 0x0013BCED);  // 0013BCE8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013BCED add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013BD50;  // 0013BCF2 jz 0x0013BD50
    Push(c, 0x64u);  // 0013BCF4 push 0x64
    CallAt(c, R32(0x92222Cu), 0x0013BCFC);  // 0013BCF6 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0013BCFC add esp, 0x04
    if (int32_t(c.eax) < int32_t(0x32u)) goto loc_0013BDD8;  // 0013BD02 jl 0x0013BDD8
    Push(c, c.edi);  // 0013BD08 push edi
    CallAt(c, R32(0x922DF0u), 0x0013BD0F);  // 0013BD09 call [0x00922DF0]
    x87_push(c, double(F(0x7E5C14u)));  // 0013BD0F fld [0x007E5C14]
    c.esp = c.esp + 0x4u;  // 0013BD15 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0013BD18 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0013BD1A fstp st0
    if (da > db) {  // 0013BD1C jbe 0x0013BD25
        c.eax = 0x1u;  // 0013BD1E mov eax, 0x01
        goto loc_0013BD27;  // 0013BD23 jmp 0x0013BD27
    }
    c.eax = 0u;  // 0013BD25 xor eax, eax
loc_0013BD27:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013BD27 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0013BD32 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0013BD36 jnp 0x0013BD47
        Push(c, 0x43400000u);  // 0013BD38 push 0x43400000
        Push(c, c.edi);  // 0013BD3D push edi
        CallAt(c, R32(0x922DF4u), 0x0013BD44);  // 0013BD3E call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0013BD44 add esp, 0x08
    }
    c.ecx = R32(0x922EECu);  // 0013BD47 mov ecx, [0x00922EEC]
    Push(c, c.ecx);  // 0013BD4D push ecx
    goto loc_0013BDAB;  // 0013BD4E jmp 0x0013BDAB
loc_0013BD50:
    c.edx = c.esp + 0x70u;  // 0013BD50 lea edx, [esp+0x70]
    Push(c, 0x83AC1Cu);  // 0013BD54 push 0x83AC1C
    Push(c, c.edx);  // 0013BD59 push edx
    CallAt(c, 0x0011D7C0, 0x0013BD5F);  // 0013BD5A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0013BD5F add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0013BDB5;  // 0013BD64 jz 0x0013BDB5
    Push(c, c.edi);  // 0013BD66 push edi
    CallAt(c, R32(0x922DF0u), 0x0013BD6D);  // 0013BD67 call [0x00922DF0]
    x87_push(c, double(F(0x83EBE8u)));  // 0013BD6D fld [0x0083EBE8]
    c.esp = c.esp + 0x4u;  // 0013BD73 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0013BD76 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0013BD78 fstp st0
    if (da > db) {  // 0013BD7A jbe 0x0013BD83
        c.eax = 0x1u;  // 0013BD7C mov eax, 0x01
        goto loc_0013BD85;  // 0013BD81 jmp 0x0013BD85
    }
    c.eax = 0u;  // 0013BD83 xor eax, eax
loc_0013BD85:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0013BD85 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0013BD90 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0013BD94 jnp 0x0013BDA5
        Push(c, 0x43000000u);  // 0013BD96 push 0x43000000
        Push(c, c.edi);  // 0013BD9B push edi
        CallAt(c, R32(0x922DF4u), 0x0013BDA2);  // 0013BD9C call [0x00922DF4]
        c.esp = c.esp + 0x8u;  // 0013BDA2 add esp, 0x08
    }
    c.eax = R32(0x922EECu);  // 0013BDA5 mov eax, [0x00922EEC]
    Push(c, c.eax);  // 0013BDAA push eax
loc_0013BDAB:
    Push(c, c.edi);  // 0013BDAB push edi
    CallAt(c, R32(0x92268Cu), 0x0013BDB2);  // 0013BDAC call [0x0092268C]
    c.esp = c.esp + 0x8u;  // 0013BDB2 add esp, 0x08
loc_0013BDB5:
    c.eax = 0x32304Cu;  // 0013BDB5 mov eax, 0x32304C
    Push(c, c.eax);  // 0013BDBA push eax
    Push(c, c.ecx);  // 0013BDBB push ecx
    c.eax = c.esp;  // 0013BDBC mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0013BDBE mov [esp+0x50], esp
    W32(c.eax, c.edi);  // 0013BDC2 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0013BDC9);  // 0013BDC4 call 0x0011E570
    Push(c, 0x44000000u);  // 0013BDC9 push 0x44000000
    Push(c, c.edi);  // 0013BDCE push edi
    CallAt(c, R32(0x922DF4u), 0x0013BDD5);  // 0013BDCF call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 0013BDD5 add esp, 0x10
loc_0013BDD8:
    c.ecx = c.esp + 0x70u;  // 0013BDD8 lea ecx, [esp+0x70]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0013BDDC mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0013BDE9);  // 0013BDE4 call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 0013BDE9 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 0013BDED pop edi
    c.esi = Pop(c);  // 0013BDEE pop esi
    c.ebp = Pop(c);  // 0013BDEF pop ebp
    W32(c.fs_base, c.ecx);  // 0013BDF0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0013BDF7 pop ebx
    c.esp = c.esp + 0x54u;  // 0013BDF8 add esp, 0x54
    return Ret(c);  // 0013BDFB ret
}

// BroScr_PlayerHopOverWall (001400C0): (the player, the wall's points, the settings) the player's hop over a wall: the move worked out (BroScr_WallHopMove, BroScr_WallHopMidpoint, BroScr_PlayerHopSplineMath), two script_origins made, the player attached to one, moved from place to place in timed steps until movedone, then let go and the helpers deleted
void BroScr_PlayerHopOverWall(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001400C0 push 0xFFFFFFFF
    Push(c, 0x36C4FEu);  // 001400C2 push 0x36C4FE
    c.eax = R32(c.fs_base);  // 001400C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001400CD push eax
    W32(c.fs_base, c.esp);  // 001400CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x94u;  // 001400D5 sub esp, 0x94
    Push(c, c.ebx);  // 001400DB push ebx
    Push(c, c.ebp);  // 001400DC push ebp
    Push(c, c.esi);  // 001400DD push esi
    Push(c, c.edi);  // 001400DE push edi
    c.eax = R32(c.esp + 0xC0u);  // 001400DF mov eax, [esp+0xC0]
    c.ebx = 0u;  // 001400E6 xor ebx, ebx
    c.edi = 0x1u;  // 001400E8 mov edi, 0x01
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0xACu, c.ebx);  // 001400EF mov [esp+0xAC], ebx
    if (ua <= ub) {  // 001400F6 jnbe 0x00140108
        Push(c, 0x5u);  // 001400F8 push 0x05
        Push(c, 0x2u);  // 001400FA push 0x02
        c.ecx = c.esp + 0xC0u;  // 001400FC lea ecx, [esp+0xC0]
        CallAt(c, 0x0045CDE0, 0x00140108);  // 00140103 call 0x0045CDE0
    }
    c.edx = R32(c.esp + 0xC4u);  // 00140108 mov edx, [esp+0xC4]
    c.eax = R32(c.esp + 0xB8u);  // 0014010F mov eax, [esp+0xB8]
    c.esi = R32(c.esp + 0xB4u);  // 00140116 mov esi, [esp+0xB4]
    c.esp = c.esp - 0xCu;  // 0014011D sub esp, 0x0C
    c.ecx = c.esp;  // 00140120 mov ecx, esp
    W32(c.ecx, c.edx);  // 00140122 mov [ecx], edx
    c.edx = R32(c.esp + 0xD4u);  // 00140124 mov edx, [esp+0xD4]
    W32(c.ecx + 0x4u, c.edx);  // 0014012B mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xD8u);  // 0014012E mov edx, [esp+0xD8]
    W32(c.ecx + 0x8u, c.edx);  // 00140135 mov [ecx+0x08], edx
    c.edx = R32(c.eax + 0xCu);  // 00140138 mov edx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 0014013B add eax, 0x0C
    c.esp = c.esp - 0xCu;  // 0014013E sub esp, 0x0C
    c.ecx = c.esp;  // 00140141 mov ecx, esp
    W32(c.ecx, c.edx);  // 00140143 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00140145 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00140148 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0014014B mov [ecx+0x04], edx
    Push(c, c.ecx);  // 0014014E push ecx
    W32(c.ecx + 0x8u, c.eax);  // 0014014F mov [ecx+0x08], eax
    c.eax = c.esp;  // 00140152 mov eax, esp
    c.ecx = c.esp + 0x80u;  // 00140154 lea ecx, [esp+0x80]
    W32(c.esp + 0x64u, c.esp);  // 0014015B mov [esp+0x64], esp
    Push(c, c.ecx);  // 0014015F push ecx
    W32(c.eax, c.esi);  // 00140160 mov [eax], esi
    CallAt(c, 0x0012F4D0, 0x00140167);  // 00140162 call 0x0012F4D0
    c.xmm[0] = X86Xmm{};  // 00140167 xorps xmm0, xmm0
    c.esp = c.esp + 0x14u;  // 0014016A add esp, 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014016D movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00140173 mov eax, [esp+0x20]
    c.edx = c.esp;  // 00140177 mov edx, esp
    W32(c.edx, c.eax);  // 00140179 mov [edx], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014017B movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 00140181 movss xmm0, dword ptr [0x0083EB3C]
    c.ecx = R32(c.esp + 0x24u);  // 00140189 mov ecx, [esp+0x24]
    W32(c.edx + 0x4u, c.ecx);  // 0014018D mov [edx+0x04], ecx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00140190 movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 00140196 mov eax, [esp+0x28]
    W32(c.edx + 0x8u, c.eax);  // 0014019A mov [edx+0x08], eax
    c.edx = R32(c.esp + 0x70u);  // 0014019D mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 001401A1 mov eax, [esp+0x74]
    c.esp = c.esp - 0xCu;  // 001401A5 sub esp, 0x0C
    c.ecx = c.esp;  // 001401A8 mov ecx, esp
    W32(c.ecx, c.edx);  // 001401AA mov [ecx], edx
    c.edx = R32(c.esp + 0x84u);  // 001401AC mov edx, [esp+0x84]
    W32(c.ecx + 0x4u, c.eax);  // 001401B3 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 001401B6 push ecx
    c.eax = c.esp;  // 001401B7 mov eax, esp
    W32(c.eax, c.esi);  // 001401B9 mov [eax], esi
    c.eax = c.esp + 0x48u;  // 001401BB lea eax, [esp+0x48]
    W32(c.esp + 0x64u, c.esp);  // 001401BF mov [esp+0x64], esp
    Push(c, c.eax);  // 001401C3 push eax
    W32(c.ecx + 0x8u, c.edx);  // 001401C4 mov [ecx+0x08], edx
    CallAt(c, 0x00124DB0, 0x001401CC);  // 001401C7 call 0x00124DB0
    W32(c.esp + 0x78u, c.ebx);  // 001401CC mov [esp+0x78], ebx
    W32(c.esp + 0x7Cu, c.ebx);  // 001401D0 mov [esp+0x7C], ebx
    W32(c.esp + 0x80u, c.ebx);  // 001401D4 mov [esp+0x80], ebx
    c.ecx = R32(0x922EECu);  // 001401DB mov ecx, [0x00922EEC]
    Push(c, c.ecx);  // 001401E1 push ecx
    c.edx = c.esp + 0x98u;  // 001401E2 lea edx, [esp+0x98]
    Push(c, c.edx);  // 001401E9 push edx
    W8(c.esp + 0xD4u, uint8_t(0x1u));  // 001401EA mov byte ptr [esp+0xD4], 0x01
    CallAt(c, R32(0x922B20u), 0x001401F8);  // 001401F2 call [0x00922B20]
    c.ecx = R32(c.eax);  // 001401F8 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001401FA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001401FD mov eax, [eax+0x08]
    c.esp = c.esp + 0x28u;  // 00140200 add esp, 0x28
    W32(c.esp + 0x14u, c.ecx);  // 00140203 mov [esp+0x14], ecx
    LoadSS(c, 2, R32(c.esp + 0x14u));  // 00140207 movss xmm2, dword ptr [esp+0x14]
    W32(c.esp + 0x1Cu, c.eax);  // 0014020D mov [esp+0x1C], eax
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 00140211 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 00140217 addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x18u, c.edx);  // 0014021F mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00140223 movss xmm1, dword ptr [esp+0x18]
    Push(c, 0x4u);  // 00140229 push 0x04
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0014022B movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 00140231 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00140237 movss [esp+0x20], xmm0
    Push(c, c.edi);  // 0014023D push edi
    c.ecx = c.esp + 0x60u;  // 0014023E lea ecx, [esp+0x60]
    CallAt(c, 0x0045CDE0, 0x00140247);  // 00140242 call 0x0045CDE0
    c.eax = R32(c.esp + 0x58u);  // 00140247 mov eax, [esp+0x58]
    c.edx = R32(c.esp + 0x14u);  // 0014024B mov edx, [esp+0x14]
    c.ecx = c.eax;  // 0014024F mov ecx, eax
    W32(c.ecx, c.edx);  // 00140251 mov [ecx], edx
    c.edx = R32(c.esp + 0x18u);  // 00140253 mov edx, [esp+0x18]
    W32(c.ecx + 0x4u, c.edx);  // 00140257 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x1Cu);  // 0014025A mov edx, [esp+0x1C]
    W32(c.ecx + 0x8u, c.edx);  // 0014025E mov [ecx+0x08], edx
    if (R32(c.esp + 0x60u) <= c.edi) {  // 00140265 jnbe 0x00140278
        Push(c, 0x5u);  // 00140267 push 0x05
        Push(c, 0x2u);  // 00140269 push 0x02
        c.ecx = c.esp + 0x60u;  // 0014026B lea ecx, [esp+0x60]
        CallAt(c, 0x0045CDE0, 0x00140274);  // 0014026F call 0x0045CDE0
        c.eax = R32(c.esp + 0x58u);  // 00140274 mov eax, [esp+0x58]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00140278 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 0014027C mov edx, [esp+0x30]
    W32(c.eax + 0xCu, c.ecx);  // 00140280 mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x34u);  // 00140283 mov ecx, [esp+0x34]
    W32(c.eax + 0x10u, c.edx);  // 00140287 mov [eax+0x10], edx
    W32(c.eax + 0x14u, c.ecx);  // 0014028A mov [eax+0x14], ecx
    if (R32(c.esp + 0x60u) <= 0x2u) {  // 00140292 jnbe 0x001402A5
        Push(c, 0x6u);  // 00140294 push 0x06
        Push(c, 0x3u);  // 00140296 push 0x03
        c.ecx = c.esp + 0x60u;  // 00140298 lea ecx, [esp+0x60]
        CallAt(c, 0x0045CDE0, 0x001402A1);  // 0014029C call 0x0045CDE0
        c.eax = R32(c.esp + 0x58u);  // 001402A1 mov eax, [esp+0x58]
    }
    c.edx = R32(c.esp + 0x64u);  // 001402A5 mov edx, [esp+0x64]
    c.eax = c.eax + 0x18u;  // 001402A9 add eax, 0x18
    W32(c.eax, c.edx);  // 001402AC mov [eax], edx
    c.ecx = R32(c.esp + 0x68u);  // 001402AE mov ecx, [esp+0x68]
    W32(c.eax + 0x4u, c.ecx);  // 001402B2 mov [eax+0x04], ecx
    c.edx = R32(c.esp + 0x6Cu);  // 001402B5 mov edx, [esp+0x6C]
    W32(c.eax + 0x8u, c.edx);  // 001402B9 mov [eax+0x08], edx
    W32(c.esp + 0x3Cu, c.ebx);  // 001402BC mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 001402C0 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 001402C4 mov [esp+0x44], ebx
    LoadSS(c, 0, R32(0x7BD0C8u));  // 001402C8 movss xmm0, dword ptr [0x007BD0C8]
    c.eax = c.esp + 0x3Cu;  // 001402D0 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001402D4 push eax
    Push(c, c.ecx);  // 001402D5 push ecx
    c.eax = c.esp;  // 001402D6 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 001402D8 mov [esp+0x50], esp
    Push(c, c.ecx);  // 001402DC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 001402DD movss [eax], xmm0
    c.eax = c.esp;  // 001402E1 mov eax, esp
    c.ecx = c.esp + 0x64u;  // 001402E3 lea ecx, [esp+0x64]
    W32(c.esp + 0x54u, c.esp);  // 001402E7 mov [esp+0x54], esp
    Push(c, c.ecx);  // 001402EB push ecx
    W8(c.esp + 0xBCu, uint8_t(0x2u));  // 001402EC mov byte ptr [esp+0xBC], 0x02
    W32(c.eax, c.xmm[0].u[0]);  // 001402F4 movss [eax], xmm0
    CallAt(c, 0x00135870, 0x001402FD);  // 001402F8 call 0x00135870
    c.esp = c.esp + 0x10u;  // 001402FD add esp, 0x10
    Push(c, 0x83AB88u);  // 00140300 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 00140305 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0014030E);  // 00140309 call 0x0011EB50
    c.edx = R32(0x922EECu);  // 0014030E mov edx, [0x00922EEC]
    Push(c, c.edx);  // 00140314 push edx
    c.eax = c.esp + 0x78u;  // 00140315 lea eax, [esp+0x78]
    Push(c, c.eax);  // 00140319 push eax
    W8(c.esp + 0xB4u, uint8_t(0x3u));  // 0014031A mov byte ptr [esp+0xB4], 0x03
    CallAt(c, R32(0x922B20u), 0x00140328);  // 00140322 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00140328 mov ecx, [eax]
    W32(c.esp + 0x1Cu, c.ecx);  // 0014032A mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0014032E mov edx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 00140331 mov [esp+0x20], edx
    c.eax = R32(c.eax + 0x8u);  // 00140335 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 00140338 push ebx
    c.ecx = c.esp + 0x20u;  // 00140339 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0014033D push ecx
    c.edx = c.esp + 0x20u;  // 0014033E lea edx, [esp+0x20]
    Push(c, c.edx);  // 00140342 push edx
    W32(c.esp + 0x30u, c.eax);  // 00140343 mov [esp+0x30], eax
    CallAt(c, R32(0x9222F0u), 0x0014034D);  // 00140347 call [0x009222F0]
    c.esi = c.eax;  // 0014034D mov esi, eax
    c.esp = c.esp + 0x14u;  // 0014034F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00140352 lea ecx, [esp+0x10]
    W32(c.esp + 0x48u, c.esi);  // 00140356 mov [esp+0x48], esi
    W8(c.esp + 0xACu, uint8_t(0x2u));  // 0014035A mov byte ptr [esp+0xAC], 0x02
    CallAt(c, 0x0011D640, 0x00140367);  // 00140362 call 0x0011D640
    Push(c, 0x83AB88u);  // 00140367 push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0014036C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00140375);  // 00140370 call 0x0011EB50
    c.eax = R32(0x922EECu);  // 00140375 mov eax, [0x00922EEC]
    Push(c, c.eax);  // 0014037A push eax
    c.ecx = c.esp + 0x78u;  // 0014037B lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0014037F push ecx
    W8(c.esp + 0xB4u, uint8_t(0x4u));  // 00140380 mov byte ptr [esp+0xB4], 0x04
    CallAt(c, R32(0x922B20u), 0x0014038E);  // 00140388 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014038E mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00140390 mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00140393 mov [esp+0x1C], edx
    c.edx = R32(c.eax + 0x8u);  // 00140397 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0014039A movss xmm2, dword ptr [esp+0x1C]
    W32(c.esp + 0x24u, c.edx);  // 001403A0 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 001403A4 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 001403AA addss xmm0, [0x0083EB3C]
    W32(c.esp + 0x20u, c.ecx);  // 001403B2 mov [esp+0x20], ecx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 001403B6 movss xmm1, dword ptr [esp+0x20]
    Push(c, c.ebx);  // 001403BC push ebx
    c.eax = c.esp + 0x38u;  // 001403BD lea eax, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 001403C1 movss [esp+0x38], xmm2
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 001403C7 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001403CD movss [esp+0x40], xmm0
    Push(c, c.eax);  // 001403D3 push eax
    c.ecx = c.esp + 0x20u;  // 001403D4 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 001403D8 push ecx
    CallAt(c, R32(0x9222F0u), 0x001403DF);  // 001403D9 call [0x009222F0]
    c.edi = c.eax;  // 001403DF mov edi, eax
    c.esp = c.esp + 0x14u;  // 001403E1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 001403E4 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, c.edi);  // 001403E8 mov [esp+0x4C], edi
    W8(c.esp + 0xACu, uint8_t(0x2u));  // 001403EC mov byte ptr [esp+0xAC], 0x02
    CallAt(c, 0x0011D640, 0x001403F9);  // 001403F4 call 0x0011D640
    Push(c, c.edi);  // 001403F9 push edi
    Push(c, c.esi);  // 001403FA push esi
    CallAt(c, R32(0x9224FCu), 0x00140401);  // 001403FB call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 00140401 add esp, 0x08
    Push(c, 0x82DFEBu);  // 00140404 push 0x82DFEB
    c.ecx = c.esp + 0x14u;  // 00140409 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00140412);  // 0014040D call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 00140412 movss xmm0, dword ptr [0x0083EB20]
    c.ecx = R32(0x922EECu);  // 0014041A mov ecx, [0x00922EEC]
    c.edx = c.esp + 0x14u;  // 00140420 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00140424 push edx
    c.eax = c.esp + 0x14u;  // 00140425 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00140429 push eax
    Push(c, c.esi);  // 0014042A push esi
    Push(c, c.ecx);  // 0014042B push ecx
    W8(c.esp + 0xBCu, uint8_t(0x5u));  // 0014042C mov byte ptr [esp+0xBC], 0x05
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00140434 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014043A movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00140440 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922500u), 0x0014044C);  // 00140446 call [0x00922500]
    c.esp = c.esp + 0x10u;  // 0014044C add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0014044F lea ecx, [esp+0x10]
    W8(c.esp + 0xACu, uint8_t(0x2u));  // 00140453 mov byte ptr [esp+0xAC], 0x02
    CallAt(c, 0x0011D640, 0x00140460);  // 0014045B call 0x0011D640
    c.edx = c.esp + 0x74u;  // 00140460 lea edx, [esp+0x74]
    Push(c, c.esi);  // 00140464 push esi
    Push(c, c.edx);  // 00140465 push edx
    CallAt(c, R32(0x922B20u), 0x0014046C);  // 00140466 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014046C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014046E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00140471 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 00140474 movss xmm0, dword ptr [esp+0x74]
    LoadSS(c, 1, R32(c.esp + 0x70u));  // 0014047A movss xmm1, dword ptr [esp+0x70]
    LoadSS(c, 2, R32(c.esp + 0x6Cu));  // 00140480 movss xmm2, dword ptr [esp+0x6C]
    W32(c.esp + 0x1Cu, c.ecx);  // 00140486 mov [esp+0x1C], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x1Cu);  // 0014048A subss xmm2, [esp+0x1C]
    W32(c.esp + 0x20u, c.edx);  // 00140490 mov [esp+0x20], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x20u);  // 00140494 subss xmm1, [esp+0x20]
    W32(c.esp + 0x24u, c.eax);  // 0014049A mov [esp+0x24], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x24u);  // 0014049E subss xmm0, [esp+0x24]
    c.ecx = c.esp + 0x34u;  // 001404A4 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 001404A8 push ecx
    c.edx = c.esp + 0x20u;  // 001404A9 lea edx, [esp+0x20]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001404AD movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 001404B3 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 001404BB push edx
    W32(c.esp + 0x3Cu, c.xmm[2].u[0]);  // 001404BC movss [esp+0x3C], xmm2
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 001404C2 movss [esp+0x40], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 001404C8 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001404CE movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 001404D4 movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922290u), 0x001404E0);  // 001404DA call [0x00922290]
    c.eax = R32(c.esp + 0x24u);  // 001404E0 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 001404E4 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 001404E8 mov edx, [esp+0x2C]
    c.xmm[0] = X86Xmm{};  // 001404EC xorps xmm0, xmm0
    W32(c.esp + 0x3Cu, c.eax);  // 001404EF mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 001404F3 mov [esp+0x40], ecx
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 001404F7 movss xmm1, dword ptr [esp+0x40]
    c.esp = c.esp + 0x4u;  // 001404FD add esp, 0x04
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00140500 movss [esp+0x20], xmm0
    c.ecx = R32(c.esp + 0x20u);  // 00140506 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0014050A mov eax, esp
    W32(c.eax, c.ecx);  // 0014050C mov [eax], ecx
    W32(c.esp + 0x40u, c.edx);  // 0014050E mov [esp+0x40], edx
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00140512 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 00140518 mov edx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014051C movss [esp+0x28], xmm0
    c.ecx = R32(c.esp + 0x28u);  // 00140522 mov ecx, [esp+0x28]
    W32(c.eax + 0x4u, c.edx);  // 00140526 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00140529 mov [eax+0x08], ecx
    Push(c, c.edi);  // 0014052C push edi
    CallAt(c, R32(0x922BA4u), 0x00140533);  // 0014052D call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00140533 add esp, 0x10
    W32(c.esp + 0x20u, c.ebx);  // 00140536 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 0014053A mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 0014053E mov [esp+0x28], ebx
    W32(c.esp + 0x14u, c.ebx);  // 00140542 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00140546 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 0014054A mov [esp+0x1C], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0014054E mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 00140552 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 00140556 mov [esp+0x34], ebx
    c.ebp = R32(c.esp + 0x44u);  // 0014055A mov ebp, [esp+0x44]
    c.eax = 0u;  // 0014055E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 00140562 setnle al
    W8(c.esp + 0xACu, uint8_t(0x8u));  // 00140565 mov byte ptr [esp+0xAC], 0x08
    if (c.eax == c.ebx) goto loc_0014076B;  // 0014056F jz 0x0014076B
    c.edi = 0u;  // 00140575 xor edi, edi
    W32(c.esp + 0x10u, c.edi);  // 00140577 mov [esp+0x10], edi
    c.esi = 0x1u;  // 0014057B mov esi, 0x01
    W32(c.esp + 0x54u, c.ebx);  // 00140580 mov [esp+0x54], ebx
loc_00140584:
    c.edx = R32(c.esp + 0x4Cu);  // 00140584 mov edx, [esp+0x4C]
    Push(c, c.edx);  // 00140588 push edx
    c.eax = c.esp + 0x9Cu;  // 00140589 lea eax, [esp+0x9C]
    Push(c, c.eax);  // 00140590 push eax
    CallAt(c, R32(0x922B20u), 0x00140597);  // 00140591 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00140597 mov ecx, [eax]
    W32(c.esp + 0x7Cu, c.ecx);  // 00140599 mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0014059D mov edx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 001405A0 mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 001405A7 mov eax, [eax+0x08]
    W32(c.esp + 0x84u, c.eax);  // 001405AA mov [esp+0x84], eax
    c.eax = R32(c.esp + 0x4Cu);  // 001405B1 mov eax, [esp+0x4C]
    c.ebp = c.esi - 0x1u;  // 001405B5 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 001405B8 add esp, 0x08
    if (c.ebp < c.eax) {  // 001405BD jnb 0x001405C8
        c.ecx = R32(c.esp + 0x3Cu);  // 001405BF mov ecx, [esp+0x3C]
        c.eax = c.ebx + c.ecx * 1;  // 001405C3 lea eax, [ebx+ecx*1]
        goto loc_001405DC;  // 001405C6 jmp 0x001405DC
    }
    c.edx = c.esi + 0x3u;  // 001405C8 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001405CB push edx
    Push(c, c.esi);  // 001405CC push esi
    c.ecx = c.esp + 0x44u;  // 001405CD lea ecx, [esp+0x44]
    CallAt(c, 0x0045CDE0, 0x001405D6);  // 001405D1 call 0x0045CDE0
    c.eax = R32(c.esp + 0x3Cu);  // 001405D6 mov eax, [esp+0x3C]
    c.eax = c.eax + c.ebx;  // 001405DA add eax, ebx
loc_001405DC:
    c.ecx = R32(c.eax);  // 001405DC mov ecx, [eax]
    W32(c.esp + 0x8Cu, c.ecx);  // 001405DE mov [esp+0x8C], ecx
    c.edx = R32(c.eax + 0x4u);  // 001405E5 mov edx, [eax+0x04]
    W32(c.esp + 0x90u, c.edx);  // 001405E8 mov [esp+0x90], edx
    c.ecx = c.esp + 0x8Cu;  // 001405EF lea ecx, [esp+0x8C]
    W32(c.esp + 0x70u, c.eax);  // 001405F6 mov [esp+0x70], eax
    c.eax = R32(c.eax + 0x8u);  // 001405FA mov eax, [eax+0x08]
    Push(c, c.ecx);  // 001405FD push ecx
    c.edx = c.esp + 0x78u;  // 001405FE lea edx, [esp+0x78]
    Push(c, c.edx);  // 00140602 push edx
    W32(c.esp + 0x9Cu, c.eax);  // 00140603 mov [esp+0x9C], eax
    CallAt(c, R32(0x922268u), 0x00140610);  // 0014060A call [0x00922268]
    c.eax = R32(c.esp + 0x30u);  // 00140610 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00140614 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    FstpF(c, c.esp + 0x50u);  // 00140619 fstp [esp+0x50]
    if (ua < ub) {  // 0014061D jnb 0x00140628
        c.eax = R32(c.esp + 0x20u);  // 0014061F mov eax, [esp+0x20]
        c.ebp = c.edi + c.eax * 1;  // 00140623 lea ebp, [edi+eax*1]
        goto loc_0014063D;  // 00140626 jmp 0x0014063D
    }
    c.ecx = c.esi + 0x3u;  // 00140628 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0014062B push ecx
    Push(c, c.esi);  // 0014062C push esi
    c.ecx = c.esp + 0x28u;  // 0014062D lea ecx, [esp+0x28]
    CallAt(c, 0x0052D530, 0x00140636);  // 00140631 call 0x0052D530
    c.edx = R32(c.esp + 0x20u);  // 00140636 mov edx, [esp+0x20]
    c.ebp = c.edi + c.edx * 1;  // 0014063A lea ebp, [edi+edx*1]
loc_0014063D:
    c.ecx = R32(c.esp + 0x28u);  // 0014063D mov ecx, [esp+0x28]
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 00140641 movss xmm0, dword ptr [esp+0x50]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F0E4u));  // 00140647 mulss xmm0, [0x0083F0E4]
    c.eax = c.esi - 0x1u;  // 0014064F lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.ebp, c.xmm[0].u[0]);  // 00140654 movss [ebp], xmm0
    if (ua >= ub) {  // 00140659 jb 0x00140670
        c.eax = c.esi + 0x3u;  // 0014065B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0014065E push eax
        Push(c, c.esi);  // 0014065F push esi
        c.ecx = c.esp + 0x28u;  // 00140660 lea ecx, [esp+0x28]
        CallAt(c, 0x0052D530, 0x00140669);  // 00140664 call 0x0052D530
        c.ecx = R32(c.esp + 0x20u);  // 00140669 mov ecx, [esp+0x20]
        c.ebp = c.edi + c.ecx * 1;  // 0014066D lea ebp, [edi+ecx*1]
    }
    c.edx = R32(c.ebp);  // 00140670 mov edx, [ebp]
    W32(c.esp + 0x38u, c.edx);  // 00140673 mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00140677 movss xmm0, dword ptr [esp+0x38]
    if (c.xmm[0].f[0] > F(0x83EDC8u)) {  // 00140684 jbe 0x0014068D
        c.eax = 0x1u;  // 00140686 mov eax, 0x01
        goto loc_0014068F;  // 0014068B jmp 0x0014068F
    }
    c.eax = 0u;  // 0014068D xor eax, eax
loc_0014068F:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014068F cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0014069A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00140744;  // 0014069E jnp 0x00140744
    c.ecx = R32(c.esp + 0x44u);  // 001406A4 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x1u;  // 001406A8 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 001406AD jnb 0x001406B5
        c.edi = R32(c.esp + 0x70u);  // 001406AF mov edi, [esp+0x70]
        goto loc_001406CA;  // 001406B3 jmp 0x001406CA
    }
    c.eax = c.esi + 0x3u;  // 001406B5 lea eax, [esi+0x03]
    Push(c, c.eax);  // 001406B8 push eax
    Push(c, c.esi);  // 001406B9 push esi
    c.ecx = c.esp + 0x44u;  // 001406BA lea ecx, [esp+0x44]
    CallAt(c, 0x0045CDE0, 0x001406C3);  // 001406BE call 0x0045CDE0
    c.ecx = R32(c.esp + 0x3Cu);  // 001406C3 mov ecx, [esp+0x3C]
    c.edi = c.ebx + c.ecx * 1;  // 001406C7 lea edi, [ebx+ecx*1]
loc_001406CA:
    c.ebx = R32(c.esp + 0x34u);  // 001406CA mov ebx, [esp+0x34]
    c.edx = c.ebx + 0x4u;  // 001406CE lea edx, [ebx+0x04]
    Push(c, c.edx);  // 001406D1 push edx
    c.eax = c.ebx + 0x1u;  // 001406D2 lea eax, [ebx+0x01]
    Push(c, c.eax);  // 001406D5 push eax
    c.ecx = c.esp + 0x34u;  // 001406D6 lea ecx, [esp+0x34]
    CallAt(c, 0x0045CDE0, 0x001406DF);  // 001406DA call 0x0045CDE0
    c.edx = R32(c.esp + 0x2Cu);  // 001406DF mov edx, [esp+0x2C]
    c.ecx = c.ebx + c.ebx * 2;  // 001406E3 lea ecx, [ebx+ebx*2]
    c.eax = c.edx + c.ecx * 4;  // 001406E6 lea eax, [edx+ecx*4]
    c.ecx = R32(c.edi);  // 001406E9 mov ecx, [edi]
    W32(c.eax, c.ecx);  // 001406EB mov [eax], ecx
    c.edx = R32(c.edi + 0x4u);  // 001406ED mov edx, [edi+0x04]
    W32(c.eax + 0x4u, c.edx);  // 001406F0 mov [eax+0x04], edx
    c.ecx = R32(c.edi + 0x8u);  // 001406F3 mov ecx, [edi+0x08]
    W32(c.eax + 0x8u, c.ecx);  // 001406F6 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0x28u);  // 001406F9 mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 001406FD lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00140702 jb 0x0014071D
        c.edx = c.esi + 0x3u;  // 00140704 lea edx, [esi+0x03]
        Push(c, c.edx);  // 00140707 push edx
        Push(c, c.esi);  // 00140708 push esi
        c.ecx = c.esp + 0x28u;  // 00140709 lea ecx, [esp+0x28]
        CallAt(c, 0x0052D530, 0x00140712);  // 0014070D call 0x0052D530
        c.eax = R32(c.esp + 0x10u);  // 00140712 mov eax, [esp+0x10]
        c.ecx = R32(c.esp + 0x20u);  // 00140716 mov ecx, [esp+0x20]
        c.ebp = c.eax + c.ecx * 1;  // 0014071A lea ebp, [eax+ecx*1]
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0014071D mov eax, [esp+0x1C]
    c.edx = c.eax + 0x4u;  // 00140721 lea edx, [eax+0x04]
    c.edi = c.eax;  // 00140724 mov edi, eax
    Push(c, c.edx);  // 00140726 push edx
    c.eax = c.eax + 1u;  // 00140727 inc eax
    Push(c, c.eax);  // 00140728 push eax
    c.ecx = c.esp + 0x1Cu;  // 00140729 lea ecx, [esp+0x1C]
    CallAt(c, 0x0052D530, 0x00140732);  // 0014072D call 0x0052D530
    c.eax = R32(c.ebp);  // 00140732 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 00140735 mov ecx, [esp+0x14]
    c.ebx = R32(c.esp + 0x54u);  // 00140739 mov ebx, [esp+0x54]
    W32(c.ecx + c.edi * 4, c.eax);  // 0014073D mov [ecx+edi*4], eax
    c.edi = R32(c.esp + 0x10u);  // 00140740 mov edi, [esp+0x10]
loc_00140744:
    c.ebp = R32(c.esp + 0x44u);  // 00140744 mov ebp, [esp+0x44]
    c.ebx = c.ebx + 0xCu;  // 00140748 add ebx, 0x0C
    c.esi = c.esi + 1u;  // 0014074B inc esi
    c.edi = c.edi + 0x4u;  // 0014074C add edi, 0x04
    c.eax = 0u;  // 0014074F xor eax, eax
    c.edx = c.esi - 0x1u;  // 00140751 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ebp)) ? 1u : 0u);  // 00140756 setl al
    W32(c.esp + 0x54u, c.ebx);  // 00140759 mov [esp+0x54], ebx
    W32(c.esp + 0x10u, c.edi);  // 0014075D mov [esp+0x10], edi
    if (c.eax != 0) goto loc_00140584;  // 00140763 jnz 0x00140584
    c.ebx = 0u;  // 00140769 xor ebx, ebx
loc_0014076B:
    c.eax = 0u;  // 0014076B xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 0014076F setnle al
    if (c.eax == c.ebx) goto loc_001407F2;  // 00140774 jz 0x001407F2
    c.ecx = R32(c.esp + 0x2Cu);  // 00140776 mov ecx, [esp+0x2C]
    c.edi = 0u;  // 0014077A xor edi, edi
    c.esi = 0x1u;  // 0014077C mov esi, 0x01
loc_00140781:
    c.edx = R32(c.esp + 0x34u);  // 00140781 mov edx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 00140785 lea eax, [esi-0x01]
    if (c.eax >= c.edx) {  // 0014078A jb 0x0014079E
        c.eax = c.esi + 0x3u;  // 0014078C lea eax, [esi+0x03]
        Push(c, c.eax);  // 0014078F push eax
        Push(c, c.esi);  // 00140790 push esi
        c.ecx = c.esp + 0x34u;  // 00140791 lea ecx, [esp+0x34]
        CallAt(c, 0x0045CDE0, 0x0014079A);  // 00140795 call 0x0045CDE0
        c.ecx = R32(c.esp + 0x2Cu);  // 0014079A mov ecx, [esp+0x2C]
    }
    c.eax = c.esi - 0x1u;  // 0014079E lea eax, [esi-0x01]
    if (c.eax < c.ebp) {  // 001407A3 jnb 0x001407AE
        c.edx = R32(c.esp + 0x3Cu);  // 001407A5 mov edx, [esp+0x3C]
        c.eax = c.edi + c.edx * 1;  // 001407A9 lea eax, [edi+edx*1]
        goto loc_001407CB;  // 001407AC jmp 0x001407CB
    }
    c.eax = c.esi + 0x3u;  // 001407AE lea eax, [esi+0x03]
    Push(c, c.eax);  // 001407B1 push eax
    Push(c, c.esi);  // 001407B2 push esi
    c.ecx = c.esp + 0x44u;  // 001407B3 lea ecx, [esp+0x44]
    CallAt(c, 0x0045CDE0, 0x001407BC);  // 001407B7 call 0x0045CDE0
    c.ecx = R32(c.esp + 0x3Cu);  // 001407BC mov ecx, [esp+0x3C]
    c.ebp = R32(c.esp + 0x44u);  // 001407C0 mov ebp, [esp+0x44]
    c.eax = c.edi + c.ecx * 1;  // 001407C4 lea eax, [edi+ecx*1]
    c.ecx = R32(c.esp + 0x2Cu);  // 001407C7 mov ecx, [esp+0x2C]
loc_001407CB:
    c.edx = R32(c.edi + c.ecx * 1);  // 001407CB mov edx, [edi+ecx*1]
    W32(c.eax, c.edx);  // 001407CE mov [eax], edx
    c.edx = R32(c.edi + c.ecx * 1 + 0x4u);  // 001407D0 mov edx, [edi+ecx*1+0x04]
    W32(c.eax + 0x4u, c.edx);  // 001407D4 mov [eax+0x04], edx
    c.edx = R32(c.edi + c.ecx * 1 + 0x8u);  // 001407D7 mov edx, [edi+ecx*1+0x08]
    W32(c.eax + 0x8u, c.edx);  // 001407DB mov [eax+0x08], edx
    c.esi = c.esi + 1u;  // 001407DE inc esi
    c.edx = 0u;  // 001407DF xor edx, edx
    c.eax = c.esi - 0x1u;  // 001407E1 lea eax, [esi-0x01]
    c.edi = c.edi + 0xCu;  // 001407E4 add edi, 0x0C
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 001407E9 setl dl
    c.eax = c.edx;  // 001407EC mov eax, edx
    if (c.eax != c.ebx) goto loc_00140781;  // 001407F0 jnz 0x00140781
loc_001407F2:
    c.eax = 0u;  // 001407F2 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.ebx)) ? 1u : 0u);  // 001407F6 setnle al
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x38u, c.eax);  // 001407FB mov [esp+0x38], eax
    if (ua == ub) goto loc_0014086E;  // 001407FF jz 0x0014086E
    c.edi = 0u;  // 00140801 xor edi, edi
    c.esi = 0x1u;  // 00140803 mov esi, 0x01
    goto loc_00140810;  // 00140808 jmp 0x00140810
loc_00140810:
    c.ecx = R32(c.esp + 0x1Cu);  // 00140810 mov ecx, [esp+0x1C]
    c.eax = c.esi - 0x1u;  // 00140814 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00140819 jb 0x00140829
        c.eax = c.esi + 0x3u;  // 0014081B lea eax, [esi+0x03]
        Push(c, c.eax);  // 0014081E push eax
        Push(c, c.esi);  // 0014081F push esi
        c.ecx = c.esp + 0x1Cu;  // 00140820 lea ecx, [esp+0x1C]
        CallAt(c, 0x0052D530, 0x00140829);  // 00140824 call 0x0052D530
    }
    c.ecx = R32(c.esp + 0x28u);  // 00140829 mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 0014082D lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00140832 jnb 0x0014083D
        c.ecx = R32(c.esp + 0x20u);  // 00140834 mov ecx, [esp+0x20]
        c.eax = c.edi + c.ecx * 1;  // 00140838 lea eax, [edi+ecx*1]
        goto loc_00140851;  // 0014083B jmp 0x00140851
    }
    c.edx = c.esi + 0x3u;  // 0014083D lea edx, [esi+0x03]
    Push(c, c.edx);  // 00140840 push edx
    Push(c, c.esi);  // 00140841 push esi
    c.ecx = c.esp + 0x28u;  // 00140842 lea ecx, [esp+0x28]
    CallAt(c, 0x0052D530, 0x0014084B);  // 00140846 call 0x0052D530
    c.eax = R32(c.esp + 0x20u);  // 0014084B mov eax, [esp+0x20]
    c.eax = c.eax + c.edi;  // 0014084F add eax, edi
loc_00140851:
    c.ecx = R32(c.esp + 0x14u);  // 00140851 mov ecx, [esp+0x14]
    c.edx = R32(c.edi + c.ecx * 1);  // 00140855 mov edx, [edi+ecx*1]
    c.esi = c.esi + 1u;  // 00140858 inc esi
    W32(c.eax, c.edx);  // 00140859 mov [eax], edx
    c.ecx = 0u;  // 0014085B xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 0014085D lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00140860 add edi, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.ebp)) ? 1u : 0u);  // 00140865 setl cl
    c.eax = c.ecx;  // 00140868 mov eax, ecx
    if (c.eax != c.ebx) goto loc_00140810;  // 0014086C jnz 0x00140810
loc_0014086E:
    c.edx = c.ebp + 0x1u;  // 0014086E lea edx, [ebp+0x01]
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 00140871 cvtsi2ss xmm0, edx
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00140875 mulss xmm0, [0x0083EB24]
    c.eax = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0014087D cvttss2si eax, xmm0
    W32(c.esp + 0x10u, c.eax);  // 00140881 mov [esp+0x10], eax
    c.eax = c.ebp;  // 00140885 mov eax, ebp
    c.eax = c.eax & 0x80000001u;  // 00140887 and eax, 0x80000001
    if (int32_t(c.eax) < 0) {  // 0014088C jns 0x00140893
        c.eax = c.eax - 1u;  // 0014088E dec eax
        c.eax = c.eax | 0xFFFFFFFEu;  // 0014088F or eax, 0xFFFFFFFE
        c.eax = c.eax + 1u;  // 00140892 inc eax
    }
    c.ecx = 0u;  // 00140893 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 00140897 setnle cl
    c.eax = c.ecx;  // 0014089A mov eax, ecx
    if (c.eax != c.ebx) {  // 0014089E jz 0x001408A4
        W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 001408A0 inc [esp+0x10]
    }
    c.eax = R32(0x922EE0u);  // 001408A4 mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 001408AB jz 0x001408B2
        c.eax = c.eax + 0x4u;  // 001408AD add eax, 0x04
        goto loc_001408B4;  // 001408B0 jmp 0x001408B4
    }
    c.eax = 0u;  // 001408B2 xor eax, eax
loc_001408B4:
    c.edi = R32(c.eax);  // 001408B4 mov edi, [eax]
    Push(c, 0x20u);  // 001408B6 push 0x20
    CallAt(c, R32(0x922928u), 0x001408BE);  // 001408B8 call [0x00922928]
    c.esi = c.eax;  // 001408BE mov esi, eax
    c.esp = c.esp + 0x4u;  // 001408C0 add esp, 0x04
    W32(c.esp + 0x50u, c.esi);  // 001408C3 mov [esp+0x50], esi
    if (c.esi != c.ebx) {  // 001408C9 jz 0x00140908
        c.edx = R32(c.esp + 0x4Cu);  // 001408CB mov edx, [esp+0x4C]
        W32(c.esi, 0x824630u);  // 001408CF mov dword ptr [esi], 0x824630
        W32(c.esi + 0x4u, 0x1356F0u);  // 001408D5 mov dword ptr [esi+0x04], 0x1356F0
        W32(c.esi + 0x8u, c.edi);  // 001408DC mov [esi+0x08], edi
        c.ecx = c.esi + 0x10u;  // 001408DF lea ecx, [esi+0x10]
        W32(c.esi + 0xCu, c.edx);  // 001408E2 mov [esi+0x0C], edx
        c.eax = c.esp + 0x20u;  // 001408E5 lea eax, [esp+0x20]
        Push(c, c.eax);  // 001408E9 push eax
        W8(c.esp + 0xB0u, uint8_t(0xAu));  // 001408EA mov byte ptr [esp+0xB0], 0x0A
        W32(c.ecx, c.ebx);  // 001408F2 mov [ecx], ebx
        W32(c.ecx + 0x4u, c.ebx);  // 001408F4 mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.ebx);  // 001408F7 mov [ecx+0x08], ebx
        CallAt(c, 0x0052D600, 0x001408FF);  // 001408FA call 0x0052D600
        c.ecx = R32(c.esp + 0x10u);  // 001408FF mov ecx, [esp+0x10]
        W32(c.esi + 0x1Cu, c.ecx);  // 00140903 mov [esi+0x1C], ecx
        goto loc_0014090A;  // 00140906 jmp 0x0014090A
    }
    c.esi = 0u;  // 00140908 xor esi, esi
loc_0014090A:
    Push(c, c.ebx);  // 0014090A push ebx
    Push(c, c.esi);  // 0014090B push esi
    Push(c, c.edi);  // 0014090C push edi
    Push(c, c.ebx);  // 0014090D push ebx
    Push(c, c.ebx);  // 0014090E push ebx
    Push(c, c.ebx);  // 0014090F push ebx
    W8(c.esp + 0xC4u, uint8_t(0x8u));  // 00140910 mov byte ptr [esp+0xC4], 0x08
    CallAt(c, R32(0x92216Cu), 0x0014091E);  // 00140918 call [0x0092216C]
    c.eax = R32(c.esp + 0x50u);  // 0014091E mov eax, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00140922 add esp, 0x18
    ua = c.eax; ub = c.ebx;
    c.ebx = R32(c.esp + 0x20u);  // 00140927 mov ebx, [esp+0x20]
    if (ua == ub) goto loc_00140A82;  // 0014092B jz 0x00140A82
    c.ebp = 0u;  // 00140931 xor ebp, ebp
    c.esi = 0x1u;  // 00140933 mov esi, 0x01
    W32(c.esp + 0x10u, c.ebp);  // 00140938 mov [esp+0x10], ebp
    // 0014093C lea esp, [esp] (filler)
loc_00140940:
    c.ecx = R32(c.esp + 0x28u);  // 00140940 mov ecx, [esp+0x28]
    c.eax = c.esi - 0x1u;  // 00140944 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00140949 jb 0x0014095D
        c.edx = c.esi + 0x3u;  // 0014094B lea edx, [esi+0x03]
        Push(c, c.edx);  // 0014094E push edx
        Push(c, c.esi);  // 0014094F push esi
        c.ecx = c.esp + 0x28u;  // 00140950 lea ecx, [esp+0x28]
        CallAt(c, 0x0052D530, 0x00140959);  // 00140954 call 0x0052D530
        c.ebx = R32(c.esp + 0x20u);  // 00140959 mov ebx, [esp+0x20]
    }
    c.ecx = R32(c.esp + 0x44u);  // 0014095D mov ecx, [esp+0x44]
    LoadSS(c, 0, R32(c.ebx + c.ebp * 1));  // 00140961 movss xmm0, dword ptr [ebx+ebp*1]
    c.edi = c.ebx + c.ebp * 1;  // 00140966 lea edi, [ebx+ebp*1]
    c.eax = c.esi - 0x1u;  // 00140969 lea eax, [esi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0014096E movss [esp+0x38], xmm0
    if (ua < ub) {  // 00140974 jnb 0x00140980
        c.eax = R32(c.esp + 0x3Cu);  // 00140976 mov eax, [esp+0x3C]
        c.ecx = R32(c.esp + 0x10u);  // 0014097A mov ecx, [esp+0x10]
        goto loc_00140996;  // 0014097E jmp 0x00140996
    }
    c.edx = c.esi + 0x3u;  // 00140980 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00140983 push edx
    Push(c, c.esi);  // 00140984 push esi
    c.ecx = c.esp + 0x44u;  // 00140985 lea ecx, [esp+0x44]
    CallAt(c, 0x0045CDE0, 0x0014098E);  // 00140989 call 0x0045CDE0
    c.eax = R32(c.esp + 0x10u);  // 0014098E mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x3Cu);  // 00140992 mov ecx, [esp+0x3C]
loc_00140996:
    c.edx = R32(c.esp + 0x38u);  // 00140996 mov edx, [esp+0x38]
    Push(c, 0x0u);  // 0014099A push 0x00
    Push(c, 0x0u);  // 0014099C push 0x00
    c.eax = c.eax + c.ecx;  // 0014099E add eax, ecx
    Push(c, c.edx);  // 001409A0 push edx
    Push(c, c.eax);  // 001409A1 push eax
    c.eax = R32(c.esp + 0x5Cu);  // 001409A2 mov eax, [esp+0x5C]
    Push(c, c.eax);  // 001409A6 push eax
    CallAt(c, R32(0x922794u), 0x001409AD);  // 001409A7 call [0x00922794]
    c.ecx = R32(c.esp + 0x3Cu);  // 001409AD mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 001409B1 lea eax, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 001409B4 add esp, 0x14
    if (c.eax >= c.ecx) {  // 001409B9 jb 0x001409D0
        c.ecx = c.esi + 0x3u;  // 001409BB lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 001409BE push ecx
        Push(c, c.esi);  // 001409BF push esi
        c.ecx = c.esp + 0x28u;  // 001409C0 lea ecx, [esp+0x28]
        CallAt(c, 0x0052D530, 0x001409C9);  // 001409C4 call 0x0052D530
        c.ebx = R32(c.esp + 0x20u);  // 001409C9 mov ebx, [esp+0x20]
        c.edi = c.ebx + c.ebp * 1;  // 001409CD lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 001409D0 mov edx, [edi]
    W32(c.esp + 0x50u, c.edx);  // 001409D2 mov [esp+0x50], edx
    LoadSS(c, 0, R32(c.esp + 0x50u));  // 001409D6 movss xmm0, dword ptr [esp+0x50]
    if (c.xmm[0].f[0] > F(0x83EBF8u)) {  // 001409E3 jbe 0x001409EC
        c.eax = 0x1u;  // 001409E5 mov eax, 0x01
        goto loc_001409EE;  // 001409EA jmp 0x001409EE
    }
    c.eax = 0u;  // 001409EC xor eax, eax
loc_001409EE:
    c.ecx = R32(c.esp + 0x28u);  // 001409EE mov ecx, [esp+0x28]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 001409F2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 001409FD lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    c.eax = c.esi - 0x1u;  // 00140A01 lea eax, [esi-0x01]
    if (EvenParity(ua & ub)) {  // 00140A04 jnp 0x00140A33
        if (c.eax >= c.ecx) {  // 00140A08 jb 0x00140A1F
            c.eax = c.esi + 0x3u;  // 00140A0A lea eax, [esi+0x03]
            Push(c, c.eax);  // 00140A0D push eax
            Push(c, c.esi);  // 00140A0E push esi
            c.ecx = c.esp + 0x28u;  // 00140A0F lea ecx, [esp+0x28]
            CallAt(c, 0x0052D530, 0x00140A18);  // 00140A13 call 0x0052D530
            c.ebx = R32(c.esp + 0x20u);  // 00140A18 mov ebx, [esp+0x20]
            c.edi = c.ebx + c.ebp * 1;  // 00140A1C lea edi, [ebx+ebp*1]
        }
        LoadSS(c, 0, R32(c.edi));  // 00140A1F movss xmm0, dword ptr [edi]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EDC8u);  // 00140A23 subss xmm0, [0x0083EDC8]
        Push(c, c.ecx);  // 00140A2B push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00140A2C movss [esp], xmm0
        goto loc_00140A55;  // 00140A31 jmp 0x00140A55
    }
    if (c.eax >= c.ecx) {  // 00140A35 jb 0x00140A4C
        c.ecx = c.esi + 0x3u;  // 00140A37 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 00140A3A push ecx
        Push(c, c.esi);  // 00140A3B push esi
        c.ecx = c.esp + 0x28u;  // 00140A3C lea ecx, [esp+0x28]
        CallAt(c, 0x0052D530, 0x00140A45);  // 00140A40 call 0x0052D530
        c.ebx = R32(c.esp + 0x20u);  // 00140A45 mov ebx, [esp+0x20]
        c.edi = c.ebx + c.ebp * 1;  // 00140A49 lea edi, [ebx+ebp*1]
    }
    c.edx = R32(c.edi);  // 00140A4C mov edx, [edi]
    c.eax = c.edx;  // 00140A4E mov eax, edx
    W32(c.esp + 0x54u, c.edx);  // 00140A50 mov [esp+0x54], edx
    Push(c, c.eax);  // 00140A54 push eax
loc_00140A55:
    CallAt(c, 0x0011E4F0, 0x00140A5A);  // 00140A55 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x14u);  // 00140A5A mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x48u);  // 00140A5E mov edx, [esp+0x48]
    c.ecx = c.ecx + 0xCu;  // 00140A62 add ecx, 0x0C
    c.esp = c.esp + 0x4u;  // 00140A65 add esp, 0x04
    c.esi = c.esi + 1u;  // 00140A68 inc esi
    W32(c.esp + 0x10u, c.ecx);  // 00140A69 mov [esp+0x10], ecx
    c.eax = 0u;  // 00140A6D xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00140A6F add ebp, 0x04
    c.ecx = c.esi - 0x1u;  // 00140A72 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.edx)) ? 1u : 0u);  // 00140A77 setl al
    if (c.eax != 0) goto loc_00140940;  // 00140A7C jnz 0x00140940
loc_00140A82:
    c.esi = R32(c.esp + 0x4Cu);  // 00140A82 mov esi, [esp+0x4C]
    c.edx = c.esp + 0x98u;  // 00140A86 lea edx, [esp+0x98]
    Push(c, c.esi);  // 00140A8D push esi
    Push(c, c.edx);  // 00140A8E push edx
    CallAt(c, R32(0x922B20u), 0x00140A95);  // 00140A8F call [0x00922B20]
    c.ecx = R32(c.eax);  // 00140A95 mov ecx, [eax]
    W32(c.esp + 0x88u, c.ecx);  // 00140A97 mov [esp+0x88], ecx
    c.edx = R32(c.eax + 0x4u);  // 00140A9E mov edx, [eax+0x04]
    W32(c.esp + 0x8Cu, c.edx);  // 00140AA1 mov [esp+0x8C], edx
    c.eax = R32(c.eax + 0x8u);  // 00140AA8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 00140AAB lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00140AAF push ecx
    c.edx = c.esp + 0x8Cu;  // 00140AB0 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 00140AB7 push edx
    W32(c.esp + 0x98u, c.eax);  // 00140AB8 mov [esp+0x98], eax
    CallAt(c, R32(0x922268u), 0x00140AC5);  // 00140ABF call [0x00922268]
    { uint32_t ea = (uint32_t)(0x81C378u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00140AC5 fmul [0x0081C378]
    Push(c, 0x0u);  // 00140ACB push 0x00
    Push(c, 0x0u);  // 00140ACD push 0x00
    FstpF(c, c.esp + 0x50u);  // 00140ACF fstp [esp+0x50]
    c.eax = R32(c.esp + 0x50u);  // 00140AD3 mov eax, [esp+0x50]
    Push(c, c.eax);  // 00140AD7 push eax
    c.ecx = c.esp + 0x80u;  // 00140AD8 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 00140ADF push ecx
    Push(c, c.esi);  // 00140AE0 push esi
    CallAt(c, R32(0x922794u), 0x00140AE7);  // 00140AE1 call [0x00922794]
    c.esp = c.esp + 0x24u;  // 00140AE7 add esp, 0x24
    Push(c, 0x83AC7Cu);  // 00140AEA push 0x83AC7C
    Push(c, c.ecx);  // 00140AEF push ecx
    c.eax = c.esp;  // 00140AF0 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00140AF2 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 00140AF6 mov [eax], esi
    CallAt(c, 0x0011E750, 0x00140AFD);  // 00140AF8 call 0x0011E750
    c.edx = R32(0x922EECu);  // 00140AFD mov edx, [0x00922EEC]
    Push(c, c.edx);  // 00140B03 push edx
    CallAt(c, R32(0x92250Cu), 0x00140B0A);  // 00140B04 call [0x0092250C]
    c.eax = R32(c.esp + 0x54u);  // 00140B0A mov eax, [esp+0x54]
    Push(c, c.eax);  // 00140B0E push eax
    CallAt(c, R32(0x922540u), 0x00140B15);  // 00140B0F call [0x00922540]
    Push(c, c.esi);  // 00140B15 push esi
    CallAt(c, R32(0x922540u), 0x00140B1C);  // 00140B16 call [0x00922540]
    c.eax = R32(c.esp + 0x40u);  // 00140B1C mov eax, [esp+0x40]
    c.esp = c.esp + 0x14u;  // 00140B20 add esp, 0x14
    ua = c.eax;
    W8(c.esp + 0xACu, uint8_t(0x7u));  // 00140B25 mov byte ptr [esp+0xAC], 0x07
    if (ua != 0) {  // 00140B2D jz 0x00140B38
        Push(c, c.eax);  // 00140B2F push eax
        CallAt(c, 0x002F5E10, 0x00140B35);  // 00140B30 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00140B35 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x14u);  // 00140B38 mov eax, [esp+0x14]
    ua = c.eax;
    W8(c.esp + 0xACu, uint8_t(0x6u));  // 00140B3E mov byte ptr [esp+0xAC], 0x06
    if (ua != 0) {  // 00140B46 jz 0x00140B51
        Push(c, c.eax);  // 00140B48 push eax
        CallAt(c, 0x002F5E10, 0x00140B4E);  // 00140B49 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00140B4E add esp, 0x04
    }
    ua = c.ebx;
    W8(c.esp + 0xACu, uint8_t(0x2u));  // 00140B53 mov byte ptr [esp+0xAC], 0x02
    if (ua != 0) {  // 00140B5B jz 0x00140B66
        Push(c, c.ebx);  // 00140B5D push ebx
        CallAt(c, 0x002F5E10, 0x00140B63);  // 00140B5E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00140B63 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 00140B66 mov eax, [esp+0x3C]
    ua = c.eax;
    W8(c.esp + 0xACu, uint8_t(0x1u));  // 00140B6C mov byte ptr [esp+0xAC], 0x01
    if (ua != 0) {  // 00140B74 jz 0x00140B7F
        Push(c, c.eax);  // 00140B76 push eax
        CallAt(c, 0x002F5E10, 0x00140B7C);  // 00140B77 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00140B7C add esp, 0x04
    }
    c.eax = R32(c.esp + 0x58u);  // 00140B7F mov eax, [esp+0x58]
    ua = c.eax;
    W8(c.esp + 0xACu, uint8_t(0x0u));  // 00140B85 mov byte ptr [esp+0xAC], 0x00
    if (ua != 0) {  // 00140B8D jz 0x00140B98
        Push(c, c.eax);  // 00140B8F push eax
        CallAt(c, 0x002F5E10, 0x00140B95);  // 00140B90 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00140B95 add esp, 0x04
    }
    c.eax = R32(c.esp + 0xB8u);  // 00140B98 mov eax, [esp+0xB8]
    ua = c.eax;
    W32(c.esp + 0xACu, 0xFFFFFFFFu);  // 00140BA1 mov dword ptr [esp+0xAC], 0xFFFFFFFF
    if (ua != 0) {  // 00140BAC jz 0x00140BB7
        Push(c, c.eax);  // 00140BAE push eax
        CallAt(c, 0x002F5E10, 0x00140BB4);  // 00140BAF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00140BB4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xA4u);  // 00140BB7 mov ecx, [esp+0xA4]
    c.edi = Pop(c);  // 00140BBE pop edi
    c.esi = Pop(c);  // 00140BBF pop esi
    c.ebp = Pop(c);  // 00140BC0 pop ebp
    W32(c.fs_base, c.ecx);  // 00140BC1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00140BC8 pop ebx
    c.esp = c.esp + 0xA0u;  // 00140BC9 add esp, 0xA0
    return Ret(c);  // 00140BCF ret
}

// BroScr_HalftrackGunnerGrenadeHint (00141C00): (a trigger, its settings) a trigger's hint about a halftrack's gunner: until the player or one of the friends (allies) touches it waited, then, while the closest soldier to it is one of the axis, "grenades" with the key's hint (SCRIPT_HINT_SWITCHTOGRENADE) or "get halftrack gunner" notified, and the trigger deleted
void BroScr_HalftrackGunnerGrenadeHint(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00141C00 push 0xFFFFFFFF
    Push(c, 0x36C594u);  // 00141C02 push 0x36C594
    c.eax = R32(c.fs_base);  // 00141C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00141C0D push eax
    W32(c.fs_base, c.esp);  // 00141C0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00141C15 sub esp, 0x44
    Push(c, c.ebx);  // 00141C18 push ebx
    Push(c, c.ebp);  // 00141C19 push ebp
    Push(c, c.esi);  // 00141C1A push esi
    Push(c, c.edi);  // 00141C1B push edi
    c.eax = c.esp + 0x14u;  // 00141C1C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00141C20 push eax
    c.ecx = c.esp + 0x6Cu;  // 00141C21 lea ecx, [esp+0x6C]
    CallAt(c, 0x00119E50, 0x00141C2A);  // 00141C25 call 0x00119E50
    c.ebp = 0u;  // 00141C2A xor ebp, ebp
    Push(c, c.ebp);  // 00141C2C push ebp
    Push(c, c.ebp);  // 00141C2D push ebp
    Push(c, c.ebp);  // 00141C2E push ebp
    Push(c, 0xD786B4Cu);  // 00141C2F push 0xD786B4C
    Push(c, c.eax);  // 00141C34 push eax
    W32(c.esp + 0x70u, c.ebp);  // 00141C35 mov [esp+0x70], ebp
    CallAt(c, R32(0x9221C4u), 0x00141C3F);  // 00141C39 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00141C3F add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00141C42 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00141C46 mov edi, eax
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00141C48 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00141C55);  // 00141C50 call 0x0011D640
    Push(c, c.edi);  // 00141C55 push edi
    CallAt(c, R32(0x922214u), 0x00141C5C);  // 00141C56 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00141C5C add esp, 0x04
    if (c.eax == 0) goto loc_00141CF3;  // 00141C61 jz 0x00141CF3
    Push(c, c.ecx);  // 00141C67 push ecx
    c.eax = c.esp;  // 00141C68 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 00141C6A lea ecx, [esp+0x17]
    W32(c.esp + 0x1Cu, c.esp);  // 00141C6E mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00141C72 push ecx
    W32(c.eax, c.edi);  // 00141C73 mov [eax], edi
    CallAt(c, 0x0012CE70, 0x00141C7A);  // 00141C75 call 0x0012CE70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00141C7A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00141C7C add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_00141CDD;  // 00141C81 jnz 0x00141CDD
    c.eax = R32(0x922EE0u);  // 00141C83 mov eax, [0x00922EE0]
    if (c.eax != c.ebp) {  // 00141C8A jz 0x00141C91
        c.eax = c.eax + 0x4u;  // 00141C8C add eax, 0x04
        goto loc_00141C93;  // 00141C8F jmp 0x00141C93
    }
    c.eax = 0u;  // 00141C91 xor eax, eax
loc_00141C93:
    c.esi = R32(c.eax);  // 00141C93 mov esi, [eax]
    Push(c, 0x10u);  // 00141C95 push 0x10
    CallAt(c, R32(0x922928u), 0x00141C9D);  // 00141C97 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00141C9D add esp, 0x04
    if (c.eax != c.ebp) {  // 00141CA2 jz 0x00141CB9
        W32(c.eax, 0x7F4A28u);  // 00141CA4 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x138760u);  // 00141CAA mov dword ptr [eax+0x04], 0x138760
        W32(c.eax + 0x8u, c.esi);  // 00141CB1 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 00141CB4 mov [eax+0x0C], edi
        goto loc_00141CBB;  // 00141CB7 jmp 0x00141CBB
    }
    c.eax = 0u;  // 00141CB9 xor eax, eax
loc_00141CBB:
    Push(c, c.ebp);  // 00141CBB push ebp
    Push(c, c.eax);  // 00141CBC push eax
    Push(c, c.esi);  // 00141CBD push esi
    Push(c, c.ebp);  // 00141CBE push ebp
    Push(c, c.ebp);  // 00141CBF push ebp
    Push(c, c.ebp);  // 00141CC0 push ebp
    CallAt(c, R32(0x92216Cu), 0x00141CC7);  // 00141CC1 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00141CC7 add esp, 0x14
    c.eax = c.esp;  // 00141CCA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00141CCC mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00141CD0 mov [eax], edi
    CallAt(c, 0x0012CE20, 0x00141CD7);  // 00141CD2 call 0x0012CE20
    c.esp = c.esp + 0x4u;  // 00141CD7 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00141CDA mov byte ptr [eax], 0x01
loc_00141CDD:
    Push(c, 0x831F60u);  // 00141CDD push 0x831F60
    Push(c, c.ecx);  // 00141CE2 push ecx
    c.eax = c.esp;  // 00141CE3 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00141CE5 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 00141CE9 mov [eax], edi
    CallAt(c, 0x0011D930, 0x00141CF0);  // 00141CEB call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00141CF0 add esp, 0x08
loc_00141CF3:
    W32(c.esp + 0x14u, c.ebp);  // 00141CF3 mov [esp+0x14], ebp
    c.esi = 0xE2A210CFu;  // 00141CF7 mov esi, 0xE2A210CF
    // 00141CFC lea esp, [esp] (filler)
loc_00141D00:
    c.ebx = R32(c.esp + 0x68u);  // 00141D00 mov ebx, [esp+0x68]
    c.edx = c.esp + 0x14u;  // 00141D04 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00141D08 push edx
    Push(c, c.esi);  // 00141D09 push esi
    Push(c, c.ecx);  // 00141D0A push ecx
    c.eax = c.esp;  // 00141D0B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00141D0D mov [esp+0x2C], esp
    W32(c.eax, c.ebx);  // 00141D11 mov [eax], ebx
    CallAt(c, 0x004B1590, 0x00141D18);  // 00141D13 call 0x004B1590
    Push(c, c.ebx);  // 00141D18 push ebx
    CallAt(c, R32(0x922B30u), 0x00141D1F);  // 00141D19 call [0x00922B30]
    c.esp = c.esp + 0x10u;  // 00141D1F add esp, 0x10
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 00141D24 jz 0x00141D83
        Push(c, c.edi);  // 00141D26 push edi
        CallAt(c, R32(0x922214u), 0x00141D2D);  // 00141D27 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00141D2D add esp, 0x04
        if (c.eax != 0) {  // 00141D32 jz 0x00141D3F
            if (R32(c.esp + 0x14u) != c.edi) goto loc_00141D00;  // 00141D38 jnz 0x00141D00
            goto loc_00141E37;  // 00141D3A jmp 0x00141E37
        }
        c.eax = c.esp + 0x18u;  // 00141D3F lea eax, [esp+0x18]
        Push(c, c.eax);  // 00141D43 push eax
        c.ecx = c.esp + 0x18u;  // 00141D44 lea ecx, [esp+0x18]
        CallAt(c, 0x0011B2D0, 0x00141D4D);  // 00141D48 call 0x0011B2D0
        Push(c, 0x832084u);  // 00141D4D push 0x832084
        Push(c, c.eax);  // 00141D52 push eax
        W32(c.esp + 0x64u, 0x1u);  // 00141D53 mov dword ptr [esp+0x64], 0x01
        CallAt(c, 0x0011D7C0, 0x00141D60);  // 00141D5B call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 00141D60 add esp, 0x08
        c.ecx = c.esp + 0x18u;  // 00141D63 lea ecx, [esp+0x18]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 00141D67 mov bl, al
        W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00141D69 mov dword ptr [esp+0x5C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00141D76);  // 00141D71 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00141D00;  // 00141D78 jz 0x00141D00
        c.edi = R32(c.esp + 0x14u);  // 00141D7A mov edi, [esp+0x14]
        goto loc_00141E37;  // 00141D7E jmp 0x00141E37
    }
    c.ecx = R32(c.esp + 0x14u);  // 00141D83 mov ecx, [esp+0x14]
    if (c.ecx != R32(0x922EECu)) goto loc_00141D00;  // 00141D8D jnz 0x00141D00
    Push(c, c.edi);  // 00141D93 push edi
    CallAt(c, R32(0x922214u), 0x00141D9A);  // 00141D94 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00141D9A add esp, 0x04
    if (c.eax != 0) goto loc_00141E37;  // 00141D9F jnz 0x00141E37
    W32(c.esp + 0x3Cu, c.ebp);  // 00141DA5 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 00141DA9 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 00141DAD mov [esp+0x44], ebp
    c.edx = c.esp + 0x3Cu;  // 00141DB1 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00141DB5 push edx
    Push(c, c.ecx);  // 00141DB6 push ecx
    c.ecx = c.esp;  // 00141DB7 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00141DB9 mov [esp+0x28], esp
    c.ebx = 0x2u;  // 00141DBD mov ebx, 0x02
    Push(c, 0x832084u);  // 00141DC2 push 0x832084
    W32(c.esp + 0x68u, c.ebx);  // 00141DC7 mov [esp+0x68], ebx
    CallAt(c, 0x0011EB50, 0x00141DD0);  // 00141DCB call 0x0011EB50
    c.eax = c.esp + 0x50u;  // 00141DD0 lea eax, [esp+0x50]
    Push(c, 0x922EECu);  // 00141DD4 push 0x922EEC
    Push(c, c.eax);  // 00141DD9 push eax
    W8(c.esp + 0x6Cu, uint8_t((c.ebx & 0xFF)));  // 00141DDA mov byte ptr [esp+0x6C], bl
    CallAt(c, 0x0011BA30, 0x00141DE3);  // 00141DDE call 0x0011BA30
    c.edx = R32(c.eax);  // 00141DE3 mov edx, [eax]
    Push(c, c.ecx);  // 00141DE5 push ecx
    c.ecx = c.esp;  // 00141DE6 mov ecx, esp
    W32(c.ecx, c.edx);  // 00141DE8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00141DEA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00141DED mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00141DF0 mov [ecx+0x04], edx
    W32(c.ecx + 0x8u, c.eax);  // 00141DF3 mov [ecx+0x08], eax
    c.ecx = c.esp + 0x30u;  // 00141DF6 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00141DFA push ecx
    CallAt(c, 0x001A94C0, 0x00141E00);  // 00141DFB call 0x001A94C0
    c.edi = R32(c.eax);  // 00141E00 mov edi, [eax]
    Push(c, c.edi);  // 00141E02 push edi
    CallAt(c, R32(0x922214u), 0x00141E09);  // 00141E03 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00141E09 add esp, 0x1C
    ua = c.eax;
    c.eax = R32(c.esp + 0x3Cu);  // 00141E0E mov eax, [esp+0x3C]
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00141E12 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua == 0) {  // 00141E1A jnz 0x00141E2A
        if (c.eax == c.ebp) goto loc_00142053;  // 00141E1E jz 0x00142053
        Push(c, c.eax);  // 00141E24 push eax
        goto loc_0014204B;  // 00141E25 jmp 0x0014204B
    }
    if (c.eax == c.ebp) goto loc_00141E37;  // 00141E2C jz 0x00141E37
    Push(c, c.eax);  // 00141E2E push eax
    CallAt(c, 0x002F5E10, 0x00141E34);  // 00141E2F call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00141E34 add esp, 0x04
loc_00141E37:
    W32(c.esp + 0x30u, c.ebp);  // 00141E37 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00141E3B mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00141E3F mov [esp+0x38], ebp
    W32(c.esp + 0x5Cu, 0x4u);  // 00141E43 mov dword ptr [esp+0x5C], 0x04
    W32(c.esp + 0x24u, c.ebp);  // 00141E4B mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 00141E4F mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 00141E53 mov [esp+0x2C], ebp
    Push(c, 0x83208Cu);  // 00141E57 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 00141E5C lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 00141E60 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011EB50, 0x00141E6A);  // 00141E65 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 00141E6A lea edx, [esp+0x14]
    Push(c, c.edx);  // 00141E6E push edx
    c.eax = c.esp + 0x28u;  // 00141E6F lea eax, [esp+0x28]
    Push(c, c.eax);  // 00141E73 push eax
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 00141E74 mov byte ptr [esp+0x64], 0x06
    CallAt(c, R32(0x9223D0u), 0x00141E7F);  // 00141E79 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00141E7F add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00141E82 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00141E86 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D640, 0x00141E90);  // 00141E8B call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00141E90 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 00141E94 xor ecx, ecx
    c.esi = 0u;  // 00141E96 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00141E9A setnle cl
    if (c.ecx == c.ebp) goto loc_00141FF9;  // 00141E9F jz 0x00141FF9
    c.ebx = R32(c.esp + 0x68u);  // 00141EA5 mov ebx, [esp+0x68]
    // 00141EA9 lea esp, [esp] (filler)
loc_00141EB0:
    if (c.esi < c.eax) {  // 00141EB2 jnb 0x00141EBD
        c.ecx = R32(c.esp + 0x24u);  // 00141EB4 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.esi * 4;  // 00141EB8 lea eax, [ecx+esi*4]
        goto loc_00141ED5;  // 00141EBB jmp 0x00141ED5
    }
    c.eax = c.esi + 0x1u;  // 00141EBD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00141EC0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00141EC3 push edx
    Push(c, c.eax);  // 00141EC4 push eax
    c.ecx = c.esp + 0x2Cu;  // 00141EC5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00141ECE);  // 00141EC9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00141ECE mov eax, [esp+0x24]
    c.eax = c.eax + c.esi * 4;  // 00141ED2 lea eax, [eax+esi*4]
loc_00141ED5:
    c.eax = R32(c.eax);  // 00141ED5 mov eax, [eax]
    Push(c, c.eax);  // 00141ED7 push eax
    Push(c, c.ebx);  // 00141ED8 push ebx
    CallAt(c, R32(0x922530u), 0x00141EDF);  // 00141ED9 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00141EDF add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00141EE4 jnz 0x00141EFB
        c.eax = R32(c.esp + 0x2Cu);  // 00141EE6 mov eax, [esp+0x2C]
        c.esi = c.esi + 1u;  // 00141EEA inc esi
        c.ecx = 0u;  // 00141EEB xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 00141EEF setl cl
        if (c.ecx != c.ebp) goto loc_00141EB0;  // 00141EF4 jnz 0x00141EB0
        goto loc_00141FF9;  // 00141EF6 jmp 0x00141FF9
    }
    c.ecx = c.esp + 0x18u;  // 00141EFB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00141EFF push ecx
    c.ecx = c.esp + 0x6Cu;  // 00141F00 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011A0D0, 0x00141F09);  // 00141F04 call 0x0011A0D0
    Push(c, 0x8249B0u);  // 00141F09 push 0x8249B0
    Push(c, c.eax);  // 00141F0E push eax
    W8(c.esp + 0x64u, uint8_t(0x7u));  // 00141F0F mov byte ptr [esp+0x64], 0x07
    CallAt(c, 0x0011D7C0, 0x00141F19);  // 00141F14 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00141F19 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00141F1C lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00141F20 mov bl, al
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00141F22 mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D640, 0x00141F2C);  // 00141F27 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00141F2E jz 0x00141FA4
        Push(c, 0x8249B0u);  // 00141F30 push 0x8249B0
        Push(c, c.ecx);  // 00141F35 push ecx
        c.eax = c.esp;  // 00141F36 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00141F38 mov [esp+0x28], esp
        W32(c.eax, c.edi);  // 00141F3C mov [eax], edi
        CallAt(c, 0x0011E750, 0x00141F43);  // 00141F3E call 0x0011E750
        Push(c, 0x3F99999Au);  // 00141F43 push 0x3F99999A
        CallAt(c, 0x0011E4F0, 0x00141F4D);  // 00141F48 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 00141F4D add esp, 0x0C
        Push(c, 0x82499Cu);  // 00141F50 push 0x82499C
        c.ecx = c.esp + 0x18u;  // 00141F55 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x00141F5E);  // 00141F59 call 0x0011EB50
        c.edx = c.esp + 0x14u;  // 00141F5E lea edx, [esp+0x14]
        Push(c, c.edx);  // 00141F62 push edx
        c.eax = c.esp + 0x34u;  // 00141F63 lea eax, [esp+0x34]
        Push(c, c.eax);  // 00141F67 push eax
        W8(c.esp + 0x64u, uint8_t(0x8u));  // 00141F68 mov byte ptr [esp+0x64], 0x08
        CallAt(c, R32(0x9223F0u), 0x00141F73);  // 00141F6D call [0x009223F0]
        c.esp = c.esp + 0x8u;  // 00141F73 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 00141F76 lea ecx, [esp+0x14]
        W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00141F7A mov byte ptr [esp+0x5C], 0x05
        CallAt(c, 0x0011D640, 0x00141F84);  // 00141F7F call 0x0011D640
        c.ecx = c.esp + 0x30u;  // 00141F84 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00141F88 push ecx
        Push(c, c.ecx);  // 00141F89 push ecx
        c.ecx = c.esp;  // 00141F8A mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 00141F8C mov [esp+0x28], esp
        Push(c, 0x824980u);  // 00141F90 push 0x824980
        CallAt(c, 0x0011EB50, 0x00141F9A);  // 00141F95 call 0x0011EB50
        CallAt(c, 0x00182480, 0x00141F9F);  // 00141F9A call 0x00182480
        c.esp = c.esp + 0x8u;  // 00141F9F add esp, 0x08
        goto loc_00141FF9;  // 00141FA2 jmp 0x00141FF9
    }
    c.edx = c.esp + 0x1Cu;  // 00141FA4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00141FA8 push edx
    c.ecx = c.esp + 0x6Cu;  // 00141FA9 lea ecx, [esp+0x6C]
    CallAt(c, 0x0011A0D0, 0x00141FB2);  // 00141FAD call 0x0011A0D0
    Push(c, 0x824968u);  // 00141FB2 push 0x824968
    Push(c, c.eax);  // 00141FB7 push eax
    W8(c.esp + 0x64u, uint8_t(0x9u));  // 00141FB8 mov byte ptr [esp+0x64], 0x09
    CallAt(c, 0x0011D7C0, 0x00141FC2);  // 00141FBD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00141FC2 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 00141FC5 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00141FC9 mov bl, al
    W8(c.esp + 0x5Cu, uint8_t(0x5u));  // 00141FCB mov byte ptr [esp+0x5C], 0x05
    CallAt(c, 0x0011D640, 0x00141FD5);  // 00141FD0 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00141FF9;  // 00141FD7 jz 0x00141FF9
    Push(c, 0x824968u);  // 00141FD9 push 0x824968
    Push(c, c.ecx);  // 00141FDE push ecx
    c.eax = c.esp;  // 00141FDF mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00141FE1 mov [esp+0x28], esp
    W32(c.eax, c.edi);  // 00141FE5 mov [eax], edi
    CallAt(c, 0x0011E750, 0x00141FEC);  // 00141FE7 call 0x0011E750
    Push(c, 0x3F800000u);  // 00141FEC push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00141FF6);  // 00141FF1 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00141FF6 add esp, 0x0C
loc_00141FF9:
    c.eax = R32(c.esp + 0x68u);  // 00141FF9 mov eax, [esp+0x68]
    Push(c, c.eax);  // 00141FFD push eax
    CallAt(c, R32(0x922540u), 0x00142004);  // 00141FFE call [0x00922540]
    c.eax = R32(c.esp + 0x28u);  // 00142004 mov eax, [esp+0x28]
    c.esp = c.esp + 0x4u;  // 00142008 add esp, 0x04
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x5Cu, uint8_t(0x4u));  // 0014200D mov byte ptr [esp+0x5C], 0x04
    if (ua != ub) {  // 00142012 jz 0x0014201D
        Push(c, c.eax);  // 00142014 push eax
        CallAt(c, 0x002F5E10, 0x0014201A);  // 00142015 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014201A add esp, 0x04
    }
    c.esi = R32(c.esp + 0x30u);  // 0014201D mov esi, [esp+0x30]
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 00142023 mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua == ub) goto loc_00142053;  // 0014202B jz 0x00142053
    c.ecx = R32(c.esp + 0x38u);  // 0014202D mov ecx, [esp+0x38]
    c.edi = c.esi + c.ecx * 4;  // 00142031 lea edi, [esi+ecx*4]
    if (c.esi == c.edi) goto loc_0014204A;  // 00142036 jz 0x0014204A
loc_00142038:
    c.ecx = c.esi;  // 00142038 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0014203F);  // 0014203A call 0x0011D640
    c.esi = c.esi + 0x4u;  // 0014203F add esi, 0x04
    if (c.esi != c.edi) goto loc_00142038;  // 00142044 jnz 0x00142038
    c.esi = R32(c.esp + 0x30u);  // 00142046 mov esi, [esp+0x30]
loc_0014204A:
    Push(c, c.esi);  // 0014204A push esi
loc_0014204B:
    CallAt(c, 0x002F5E10, 0x00142050);  // 0014204B call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00142050 add esp, 0x04
loc_00142053:
    c.ecx = R32(c.esp + 0x54u);  // 00142053 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 00142057 pop edi
    c.esi = Pop(c);  // 00142058 pop esi
    c.ebp = Pop(c);  // 00142059 pop ebp
    W32(c.fs_base, c.ecx);  // 0014205A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00142061 pop ebx
    c.esp = c.esp + 0x50u;  // 00142062 add esp, 0x50
    return Ret(c);  // 00142065 ret
}

// BroScr_SpawnGuyDiedThink (00142070): (a trigger, its settings) a trigger that spawns when the soldiers in it have died: the player or a friend (allies) touching it waited for, the axis soldiers that touch it gathered, each one's death waited for by a thread, and when none are left "spawn guy died" notified, two seconds later its own notify, and the trigger deleted
void BroScr_SpawnGuyDiedThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00142070 push 0xFFFFFFFF
    Push(c, 0x36C60Eu);  // 00142072 push 0x36C60E
    c.eax = R32(c.fs_base);  // 00142077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014207D push eax
    W32(c.fs_base, c.esp);  // 0014207E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 00142085 sub esp, 0x58
    Push(c, c.ebx);  // 00142088 push ebx
    Push(c, c.ebp);  // 00142089 push ebp
    Push(c, c.esi);  // 0014208A push esi
    Push(c, c.edi);  // 0014208B push edi
    c.eax = c.esp + 0x14u;  // 0014208C lea eax, [esp+0x14]
    Push(c, c.eax);  // 00142090 push eax
    c.ecx = c.esp + 0x80u;  // 00142091 lea ecx, [esp+0x80]
    CallAt(c, 0x00119E50, 0x0014209D);  // 00142098 call 0x00119E50
    c.ebp = 0u;  // 0014209D xor ebp, ebp
    Push(c, c.ebp);  // 0014209F push ebp
    Push(c, c.ebp);  // 001420A0 push ebp
    Push(c, c.ebp);  // 001420A1 push ebp
    Push(c, 0xD786B4Cu);  // 001420A2 push 0xD786B4C
    Push(c, c.eax);  // 001420A7 push eax
    W32(c.esp + 0x84u, c.ebp);  // 001420A8 mov [esp+0x84], ebp
    CallAt(c, R32(0x9221C4u), 0x001420B5);  // 001420AF call [0x009221C4]
    c.esi = c.eax;  // 001420B5 mov esi, eax
    c.esp = c.esp + 0x14u;  // 001420B7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 001420BA lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.esi);  // 001420BE mov [esp+0x18], esi
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 001420C2 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001420CF);  // 001420CA call 0x0011D640
    Push(c, c.esi);  // 001420CF push esi
    CallAt(c, R32(0x922214u), 0x001420D6);  // 001420D0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001420D6 add esp, 0x04
    if (c.eax == 0) goto loc_00142166;  // 001420DB jz 0x00142166
    Push(c, c.ecx);  // 001420E1 push ecx
    c.eax = c.esp;  // 001420E2 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001420E4 lea ecx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 001420E8 mov [esp+0x24], esp
    Push(c, c.ecx);  // 001420EC push ecx
    W32(c.eax, c.esi);  // 001420ED mov [eax], esi
    CallAt(c, 0x0012CE70, 0x001420F4);  // 001420EF call 0x0012CE70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001420F4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001420F6 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_00142157;  // 001420FB jnz 0x00142157
    c.eax = R32(0x922EE0u);  // 001420FD mov eax, [0x00922EE0]
    if (c.eax != c.ebp) {  // 00142104 jz 0x0014210B
        c.eax = c.eax + 0x4u;  // 00142106 add eax, 0x04
        goto loc_0014210D;  // 00142109 jmp 0x0014210D
    }
    c.eax = 0u;  // 0014210B xor eax, eax
loc_0014210D:
    c.edi = R32(c.eax);  // 0014210D mov edi, [eax]
    Push(c, 0x10u);  // 0014210F push 0x10
    CallAt(c, R32(0x922928u), 0x00142117);  // 00142111 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00142117 add esp, 0x04
    if (c.eax != c.ebp) {  // 0014211C jz 0x00142133
        W32(c.eax, 0x7F4A28u);  // 0014211E mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x138760u);  // 00142124 mov dword ptr [eax+0x04], 0x138760
        W32(c.eax + 0x8u, c.edi);  // 0014212B mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0014212E mov [eax+0x0C], esi
        goto loc_00142135;  // 00142131 jmp 0x00142135
    }
    c.eax = 0u;  // 00142133 xor eax, eax
loc_00142135:
    Push(c, c.ebp);  // 00142135 push ebp
    Push(c, c.eax);  // 00142136 push eax
    Push(c, c.edi);  // 00142137 push edi
    Push(c, c.ebp);  // 00142138 push ebp
    Push(c, c.ebp);  // 00142139 push ebp
    Push(c, c.ebp);  // 0014213A push ebp
    CallAt(c, R32(0x92216Cu), 0x00142141);  // 0014213B call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00142141 add esp, 0x14
    c.eax = c.esp;  // 00142144 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00142146 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0014214A mov [eax], esi
    CallAt(c, 0x0012CE20, 0x00142151);  // 0014214C call 0x0012CE20
    c.esp = c.esp + 0x4u;  // 00142151 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00142154 mov byte ptr [eax], 0x01
loc_00142157:
    Push(c, 0x6730AE8u);  // 00142157 push 0x6730AE8
    Push(c, c.esi);  // 0014215C push esi
    CallAt(c, R32(0x922188u), 0x00142163);  // 0014215D call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00142163 add esp, 0x08
loc_00142166:
    W32(c.esp + 0x14u, c.ebp);  // 00142166 mov [esp+0x14], ebp
    c.edi = 0xE2A210CFu;  // 0014216A mov edi, 0xE2A210CF
loc_00142170:
    c.ebx = R32(c.esp + 0x7Cu);  // 00142170 mov ebx, [esp+0x7C]
    c.edx = c.esp + 0x14u;  // 00142174 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00142178 push edx
    Push(c, c.edi);  // 00142179 push edi
    Push(c, c.ecx);  // 0014217A push ecx
    c.eax = c.esp;  // 0014217B mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0014217D mov [esp+0x3C], esp
    W32(c.eax, c.ebx);  // 00142181 mov [eax], ebx
    CallAt(c, 0x004B1590, 0x00142188);  // 00142183 call 0x004B1590
    Push(c, c.ebx);  // 00142188 push ebx
    CallAt(c, R32(0x922B30u), 0x0014218F);  // 00142189 call [0x00922B30]
    c.esp = c.esp + 0x10u;  // 0014218F add esp, 0x10
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 00142194 jz 0x001421F7
        Push(c, c.esi);  // 00142196 push esi
        CallAt(c, R32(0x922214u), 0x0014219D);  // 00142197 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 0014219D add esp, 0x04
        if (c.eax != 0) {  // 001421A2 jz 0x001421AF
            if (R32(c.esp + 0x14u) != c.esi) goto loc_00142170;  // 001421A8 jnz 0x00142170
            goto loc_001422A8;  // 001421AA jmp 0x001422A8
        }
        c.eax = c.esp + 0x20u;  // 001421AF lea eax, [esp+0x20]
        Push(c, c.eax);  // 001421B3 push eax
        c.ecx = c.esp + 0x18u;  // 001421B4 lea ecx, [esp+0x18]
        CallAt(c, 0x0011B2D0, 0x001421BD);  // 001421B8 call 0x0011B2D0
        Push(c, 0x832084u);  // 001421BD push 0x832084
        Push(c, c.eax);  // 001421C2 push eax
        W32(c.esp + 0x78u, 0x1u);  // 001421C3 mov dword ptr [esp+0x78], 0x01
        CallAt(c, 0x0011D7C0, 0x001421D0);  // 001421CB call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001421D0 add esp, 0x08
        c.ecx = c.esp + 0x20u;  // 001421D3 lea ecx, [esp+0x20]
        SetLow8(c.ebx, (c.eax & 0xFF));  // 001421D7 mov bl, al
        W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 001421D9 mov dword ptr [esp+0x70], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x001421E6);  // 001421E1 call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_00142170;  // 001421E8 jz 0x00142170
        c.edx = R32(c.esp + 0x14u);  // 001421EA mov edx, [esp+0x14]
        W32(c.esp + 0x18u, c.edx);  // 001421EE mov [esp+0x18], edx
        goto loc_001422A8;  // 001421F2 jmp 0x001422A8
    }
    c.ecx = R32(c.esp + 0x14u);  // 001421F7 mov ecx, [esp+0x14]
    if (c.ecx != R32(0x922EECu)) goto loc_00142170;  // 00142201 jnz 0x00142170
    Push(c, c.esi);  // 00142207 push esi
    CallAt(c, R32(0x922214u), 0x0014220E);  // 00142208 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014220E add esp, 0x04
    if (c.eax != 0) goto loc_001422A8;  // 00142213 jnz 0x001422A8
    W32(c.esp + 0x50u, c.ebp);  // 00142219 mov [esp+0x50], ebp
    W32(c.esp + 0x54u, c.ebp);  // 0014221D mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 00142221 mov [esp+0x58], ebp
    c.eax = c.esp + 0x50u;  // 00142225 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00142229 push eax
    Push(c, c.ecx);  // 0014222A push ecx
    c.ecx = c.esp;  // 0014222B mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0014222D mov [esp+0x38], esp
    c.ebx = 0x2u;  // 00142231 mov ebx, 0x02
    Push(c, 0x832084u);  // 00142236 push 0x832084
    W32(c.esp + 0x7Cu, c.ebx);  // 0014223B mov [esp+0x7C], ebx
    CallAt(c, 0x0011EB50, 0x00142244);  // 0014223F call 0x0011EB50
    c.ecx = c.esp + 0x64u;  // 00142244 lea ecx, [esp+0x64]
    Push(c, 0x922EECu);  // 00142248 push 0x922EEC
    Push(c, c.ecx);  // 0014224D push ecx
    W8(c.esp + 0x80u, uint8_t((c.ebx & 0xFF)));  // 0014224E mov byte ptr [esp+0x80], bl
    CallAt(c, 0x0011BA30, 0x0014225A);  // 00142255 call 0x0011BA30
    Push(c, c.ecx);  // 0014225A push ecx
    c.ecx = R32(c.eax);  // 0014225B mov ecx, [eax]
    c.edx = c.esp;  // 0014225D mov edx, esp
    W32(c.edx, c.ecx);  // 0014225F mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00142261 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00142264 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00142267 mov [edx+0x04], ecx
    c.ecx = c.esp + 0x40u;  // 0014226A lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0014226E push ecx
    W32(c.edx + 0x8u, c.eax);  // 0014226F mov [edx+0x08], eax
    CallAt(c, 0x001A94C0, 0x00142277);  // 00142272 call 0x001A94C0
    c.eax = R32(c.eax);  // 00142277 mov eax, [eax]
    Push(c, c.eax);  // 00142279 push eax
    W32(c.esp + 0x34u, c.eax);  // 0014227A mov [esp+0x34], eax
    CallAt(c, R32(0x922214u), 0x00142284);  // 0014227E call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 00142284 add esp, 0x1C
    ua = c.eax;
    c.eax = R32(c.esp + 0x50u);  // 00142289 mov eax, [esp+0x50]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0014228D mov dword ptr [esp+0x70], 0xFFFFFFFF
    if (ua == 0) goto loc_001427D5;  // 00142295 jz 0x001427D5
    if (c.eax == c.ebp) goto loc_001422A8;  // 0014229D jz 0x001422A8
    Push(c, c.eax);  // 0014229F push eax
    CallAt(c, 0x002F5E10, 0x001422A5);  // 001422A0 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001422A5 add esp, 0x04
loc_001422A8:
    W32(c.esp + 0x44u, c.ebp);  // 001422A8 mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 001422AC mov [esp+0x48], ebp
    W32(c.esp + 0x4Cu, c.ebp);  // 001422B0 mov [esp+0x4C], ebp
    W32(c.esp + 0x70u, 0x4u);  // 001422B4 mov dword ptr [esp+0x70], 0x04
    W32(c.esp + 0x38u, c.ebp);  // 001422BC mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 001422C0 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 001422C4 mov [esp+0x40], ebp
    Push(c, 0x83208Cu);  // 001422C8 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 001422CD lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 001422D1 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011EB50, 0x001422DB);  // 001422D6 call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 001422DB lea edx, [esp+0x14]
    Push(c, c.edx);  // 001422DF push edx
    c.eax = c.esp + 0x3Cu;  // 001422E0 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 001422E4 push eax
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 001422E5 mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x9223D0u), 0x001422F0);  // 001422EA call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 001422F0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 001422F3 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 001422F7 mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D640, 0x00142301);  // 001422FC call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 00142301 mov ecx, [esp+0x40]
    c.eax = 0u;  // 00142305 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 00142309 setnle al
    if (c.eax == c.ebp) goto loc_0014239D;  // 0014230E jz 0x0014239D
    c.edi = 0u;  // 00142314 xor edi, edi
    c.esi = 0x1u;  // 00142316 mov esi, 0x01
    goto loc_00142320;  // 0014231B jmp 0x00142320
loc_00142320:
    c.ebx = c.esi - 0x1u;  // 00142320 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00142325 jnb 0x00142330
        c.ecx = R32(c.esp + 0x38u);  // 00142327 mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 0014232B lea eax, [edi+ecx*1]
        goto loc_00142344;  // 0014232E jmp 0x00142344
    }
    c.edx = c.esi + 0x3u;  // 00142330 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00142333 push edx
    Push(c, c.esi);  // 00142334 push esi
    c.ecx = c.esp + 0x40u;  // 00142335 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014233E);  // 00142339 call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0014233E mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 00142342 add eax, edi
loc_00142344:
    c.ecx = R32(c.esp + 0x7Cu);  // 00142344 mov ecx, [esp+0x7C]
    c.eax = R32(c.eax);  // 00142348 mov eax, [eax]
    Push(c, c.ecx);  // 0014234A push ecx
    Push(c, c.eax);  // 0014234B push eax
    CallAt(c, R32(0x922530u), 0x00142352);  // 0014234C call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00142352 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00142387;  // 00142357 jz 0x00142387
    if (c.ebx < R32(c.esp + 0x40u)) {  // 0014235D jnb 0x00142368
        c.edx = R32(c.esp + 0x38u);  // 0014235F mov edx, [esp+0x38]
        c.eax = c.edi + c.edx * 1;  // 00142363 lea eax, [edi+edx*1]
        goto loc_0014237D;  // 00142366 jmp 0x0014237D
    }
    c.eax = c.esi + 0x3u;  // 00142368 lea eax, [esi+0x03]
    Push(c, c.eax);  // 0014236B push eax
    Push(c, c.esi);  // 0014236C push esi
    c.ecx = c.esp + 0x40u;  // 0014236D lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00142376);  // 00142371 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 00142376 mov ecx, [esp+0x38]
    c.eax = c.edi + c.ecx * 1;  // 0014237A lea eax, [edi+ecx*1]
loc_0014237D:
    Push(c, c.eax);  // 0014237D push eax
    c.ecx = c.esp + 0x48u;  // 0014237E lea ecx, [esp+0x48]
    CallAt(c, 0x00015B50, 0x00142387);  // 00142382 call 0x00015B50
loc_00142387:
    c.ecx = R32(c.esp + 0x40u);  // 00142387 mov ecx, [esp+0x40]
    c.esi = c.esi + 1u;  // 0014238B inc esi
    c.eax = 0u;  // 0014238C xor eax, eax
    c.edi = c.edi + 0x4u;  // 0014238E add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00142391 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00142396 setl al
    if (c.eax != c.ebp) goto loc_00142320;  // 0014239B jnz 0x00142320
loc_0014239D:
    Push(c, 0x83208Cu);  // 0014239D push 0x83208C
    c.ecx = c.esp + 0x18u;  // 001423A2 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x001423AB);  // 001423A6 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 001423AB lea eax, [esp+0x14]
    Push(c, c.eax);  // 001423AF push eax
    c.ecx = c.esp + 0x3Cu;  // 001423B0 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001423B4 push ecx
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 001423B5 mov byte ptr [esp+0x78], 0x07
    CallAt(c, R32(0x9223DCu), 0x001423C0);  // 001423BA call [0x009223DC]
    c.esp = c.esp + 0x8u;  // 001423C0 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 001423C3 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 001423C7 mov byte ptr [esp+0x70], 0x05
    CallAt(c, 0x0011D640, 0x001423D1);  // 001423CC call 0x0011D640
    c.ebp = 0u;  // 001423D1 xor ebp, ebp
    W32(c.esp + 0x50u, c.ebp);  // 001423D3 mov [esp+0x50], ebp
    W32(c.esp + 0x54u, c.ebp);  // 001423D7 mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 001423DB mov [esp+0x58], ebp
    c.eax = R32(c.esp + 0x40u);  // 001423DF mov eax, [esp+0x40]
    c.ecx = 0u;  // 001423E3 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001423E7 setnle cl
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 001423EA mov byte ptr [esp+0x70], 0x08
    if (c.ecx == c.ebp) goto loc_001424B9;  // 001423F1 jz 0x001424B9
    c.edi = 0u;  // 001423F7 xor edi, edi
    c.esi = 0x1u;  // 001423F9 mov esi, 0x01
    // 001423FE mov edi, edi (filler)
loc_00142400:
    c.ebx = c.esi - 0x1u;  // 00142400 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00142405 jnb 0x00142410
        c.edx = R32(c.esp + 0x38u);  // 00142407 mov edx, [esp+0x38]
        c.eax = c.edi + c.edx * 1;  // 0014240B lea eax, [edi+edx*1]
        goto loc_00142425;  // 0014240E jmp 0x00142425
    }
    c.eax = c.esi + 0x3u;  // 00142410 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00142413 push eax
    Push(c, c.esi);  // 00142414 push esi
    c.ecx = c.esp + 0x40u;  // 00142415 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014241E);  // 00142419 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 0014241E mov ecx, [esp+0x38]
    c.eax = c.edi + c.ecx * 1;  // 00142422 lea eax, [edi+ecx*1]
loc_00142425:
    c.edx = R32(c.eax);  // 00142425 mov edx, [eax]
    Push(c, c.edx);  // 00142427 push edx
    CallAt(c, R32(0x922B88u), 0x0014242E);  // 00142428 call [0x00922B88]
    c.esp = c.esp + 0x4u;  // 0014242E add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_0014249F;  // 00142433 jle 0x0014249F
    if (c.ebx < R32(c.esp + 0x40u)) {  // 00142439 jnb 0x00142443
        c.eax = R32(c.esp + 0x38u);  // 0014243B mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 0014243F add eax, edi
        goto loc_00142458;  // 00142441 jmp 0x00142458
    }
    c.ecx = c.esi + 0x3u;  // 00142443 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00142446 push ecx
    Push(c, c.esi);  // 00142447 push esi
    c.ecx = c.esp + 0x40u;  // 00142448 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00142451);  // 0014244C call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00142451 mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 00142455 lea eax, [edi+edx*1]
loc_00142458:
    c.ecx = R32(c.esp + 0x7Cu);  // 00142458 mov ecx, [esp+0x7C]
    c.eax = R32(c.eax);  // 0014245C mov eax, [eax]
    Push(c, c.ecx);  // 0014245E push ecx
    Push(c, c.eax);  // 0014245F push eax
    CallAt(c, R32(0x922530u), 0x00142466);  // 00142460 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00142466 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014249F;  // 0014246B jz 0x0014249F
    if (c.ebx < R32(c.esp + 0x40u)) {  // 00142471 jnb 0x0014247C
        c.edx = R32(c.esp + 0x38u);  // 00142473 mov edx, [esp+0x38]
        c.eax = c.edi + c.edx * 1;  // 00142477 lea eax, [edi+edx*1]
        goto loc_00142491;  // 0014247A jmp 0x00142491
    }
    c.eax = c.esi + 0x3u;  // 0014247C lea eax, [esi+0x03]
    Push(c, c.eax);  // 0014247F push eax
    Push(c, c.esi);  // 00142480 push esi
    c.ecx = c.esp + 0x40u;  // 00142481 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014248A);  // 00142485 call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 0014248A mov ecx, [esp+0x38]
    c.eax = c.edi + c.ecx * 1;  // 0014248E lea eax, [edi+ecx*1]
loc_00142491:
    Push(c, c.eax);  // 00142491 push eax
    c.ecx = c.esp + 0x54u;  // 00142492 lea ecx, [esp+0x54]
    CallAt(c, 0x00015B50, 0x0014249B);  // 00142496 call 0x00015B50
    c.ebp = R32(c.esp + 0x58u);  // 0014249B mov ebp, [esp+0x58]
loc_0014249F:
    c.eax = R32(c.esp + 0x40u);  // 0014249F mov eax, [esp+0x40]
    c.esi = c.esi + 1u;  // 001424A3 inc esi
    c.ecx = 0u;  // 001424A4 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 001424A6 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 001424A9 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 001424AE setl cl
    if (c.ecx != 0) goto loc_00142400;  // 001424B3 jnz 0x00142400
loc_001424B9:
    Push(c, 0x0u);  // 001424B9 push 0x00
    CallAt(c, 0x0011DB20, 0x001424C0);  // 001424BB call 0x0011DB20
    c.esi = c.eax;  // 001424C0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001424C2 add esp, 0x04
    if (c.esi == 0) {  // 001424C7 jnz 0x001424CE
        c.esi = 0x922E94u;  // 001424C9 mov esi, 0x922E94
    }
    Push(c, 0xB31E91B0u);  // 001424CE push 0xB31E91B0
    c.ecx = c.esi;  // 001424D3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001424DA);  // 001424D5 call 0x0011DB70
    if (c.eax == 0) {  // 001424DC jnz 0x001424F0
        c.eax = R32(0x922EC0u);  // 001424DE mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001424E3 push eax
        Push(c, 0xB31E91B0u);  // 001424E4 push 0xB31E91B0
        c.ecx = c.esi;  // 001424E9 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001424F0);  // 001424EB call 0x0011EA10
    }
    W32(c.eax, c.ebp);  // 001424F0 mov [eax], ebp
    c.eax = 0u;  // 001424F2 xor eax, eax
    c.esi = 0u;  // 001424F4 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > 0) ? 1u : 0u);  // 001424F8 setnle al
    if (c.eax == 0) goto loc_0014257E;  // 001424FD jz 0x0014257E
    c.ebx = 0x138650u;  // 001424FF mov ebx, 0x138650
loc_00142504:
    c.eax = R32(0x922EE0u);  // 00142504 mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 0014250B jz 0x00142512
        c.edi = c.eax + 0x4u;  // 0014250D lea edi, [eax+0x04]
        goto loc_00142514;  // 00142510 jmp 0x00142514
    }
    c.edi = 0u;  // 00142512 xor edi, edi
loc_00142514:
    if (c.esi >= c.ebp) {  // 00142516 jb 0x0014252D
        c.eax = c.esi + 0x1u;  // 00142518 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0014251B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0014251E push ecx
        Push(c, c.eax);  // 0014251F push eax
        c.ecx = c.esp + 0x58u;  // 00142520 lea ecx, [esp+0x58]
        CallAt(c, 0x00015A90, 0x00142529);  // 00142524 call 0x00015A90
        c.ebp = R32(c.esp + 0x58u);  // 00142529 mov ebp, [esp+0x58]
    }
    c.edi = R32(c.edi);  // 0014252D mov edi, [edi]
    Push(c, 0x14u);  // 0014252F push 0x14
    CallAt(c, R32(0x922928u), 0x00142537);  // 00142531 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00142537 add esp, 0x04
    if (c.eax != 0) {  // 0014253C jz 0x0014255D
        c.edx = R32(c.esp + 0x50u);  // 0014253E mov edx, [esp+0x50]
        W32(c.eax, 0x7F4A10u);  // 00142542 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, c.ebx);  // 00142548 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 0014254B mov [eax+0x08], edi
        c.ecx = R32(c.edx + c.esi * 4);  // 0014254E mov ecx, [edx+esi*4]
        W32(c.eax + 0xCu, c.ecx);  // 00142551 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x0u);  // 00142554 mov dword ptr [eax+0x10], 0x00
        goto loc_0014255F;  // 0014255B jmp 0x0014255F
    }
    c.eax = 0u;  // 0014255D xor eax, eax
loc_0014255F:
    Push(c, 0x0u);  // 0014255F push 0x00
    Push(c, c.eax);  // 00142561 push eax
    Push(c, c.edi);  // 00142562 push edi
    Push(c, 0x0u);  // 00142563 push 0x00
    Push(c, 0x0u);  // 00142565 push 0x00
    Push(c, 0x0u);  // 00142567 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014256F);  // 00142569 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0014256F add esp, 0x18
    c.esi = c.esi + 1u;  // 00142572 inc esi
    c.eax = 0u;  // 00142573 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 00142577 setl al
    if (c.eax != 0) goto loc_00142504;  // 0014257C jnz 0x00142504
loc_0014257E:
    c.ebp = 0u;  // 0014257E xor ebp, ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 00142580 mov [esp+0x5C], ebp
    W32(c.esp + 0x60u, c.ebp);  // 00142584 mov [esp+0x60], ebp
    W32(c.esp + 0x64u, c.ebp);  // 00142588 mov [esp+0x64], ebp
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0014258C mov byte ptr [esp+0x70], 0x09
loc_00142591:
    c.eax = R32(c.esp + 0x4Cu);  // 00142591 mov eax, [esp+0x4C]
loc_00142595:
    ua = c.eax; ub = c.ebp;
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00142665;  // 00142597 jle 0x00142665
    c.esi = 0x6730AE8u;  // 0014259D mov esi, 0x6730AE8
    if (ua <= ub) {  // 001425A2 jnbe 0x001425B1
        Push(c, 0x4u);  // 001425A4 push 0x04
        Push(c, 0x1u);  // 001425A6 push 0x01
        c.ecx = c.esp + 0x4Cu;  // 001425A8 lea ecx, [esp+0x4C]
        CallAt(c, 0x00015A90, 0x001425B1);  // 001425AC call 0x00015A90
    }
    c.edx = R32(c.esp + 0x44u);  // 001425B1 mov edx, [esp+0x44]
    Push(c, c.esi);  // 001425B5 push esi
    Push(c, c.ecx);  // 001425B6 push ecx
    c.ecx = R32(c.edx);  // 001425B7 mov ecx, [edx]
    c.eax = c.esp;  // 001425B9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001425BB mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 001425BF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x001425C6);  // 001425C1 call 0x0011E570
    c.eax = R32(c.esp + 0x54u);  // 001425C6 mov eax, [esp+0x54]
    c.esp = c.esp + 0x8u;  // 001425CA add esp, 0x08
    if (int32_t(c.eax) <= int32_t(c.ebp)) goto loc_00142665;  // 001425CF jle 0x00142665
    c.edi = 0u;  // 001425D5 xor edi, edi
    c.esi = 0x1u;  // 001425D7 mov esi, 0x01
    // 001425DC lea esp, [esp] (filler)
loc_001425E0:
    c.ebx = c.esi - 0x1u;  // 001425E0 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 001425E5 jnb 0x001425F0
        c.edx = R32(c.esp + 0x44u);  // 001425E7 mov edx, [esp+0x44]
        c.eax = c.edi + c.edx * 1;  // 001425EB lea eax, [edi+edx*1]
        goto loc_00142605;  // 001425EE jmp 0x00142605
    }
    c.eax = c.esi + 0x3u;  // 001425F0 lea eax, [esi+0x03]
    Push(c, c.eax);  // 001425F3 push eax
    Push(c, c.esi);  // 001425F4 push esi
    c.ecx = c.esp + 0x4Cu;  // 001425F5 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x001425FE);  // 001425F9 call 0x00015A90
    c.ecx = R32(c.esp + 0x44u);  // 001425FE mov ecx, [esp+0x44]
    c.eax = c.edi + c.ecx * 1;  // 00142602 lea eax, [edi+ecx*1]
loc_00142605:
    c.eax = R32(c.eax);  // 00142605 mov eax, [eax]
    Push(c, c.eax);  // 00142607 push eax
    CallAt(c, R32(0x922210u), 0x0014260E);  // 00142608 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0014260E add esp, 0x04
    if (c.eax != 0) goto loc_00142651;  // 00142613 jnz 0x00142651
    if (c.ebx < R32(c.esp + 0x4Cu)) {  // 00142619 jnb 0x00142624
        c.edx = R32(c.esp + 0x44u);  // 0014261B mov edx, [esp+0x44]
        c.eax = c.edi + c.edx * 1;  // 0014261F lea eax, [edi+edx*1]
        goto loc_00142639;  // 00142622 jmp 0x00142639
    }
    c.eax = c.esi + 0x3u;  // 00142624 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00142627 push eax
    Push(c, c.esi);  // 00142628 push esi
    c.ecx = c.esp + 0x4Cu;  // 00142629 lea ecx, [esp+0x4C]
    CallAt(c, 0x00015A90, 0x00142632);  // 0014262D call 0x00015A90
    c.ecx = R32(c.esp + 0x44u);  // 00142632 mov ecx, [esp+0x44]
    c.eax = c.edi + c.ecx * 1;  // 00142636 lea eax, [edi+ecx*1]
loc_00142639:
    c.edx = R32(c.eax);  // 00142639 mov edx, [eax]
    Push(c, c.ecx);  // 0014263B push ecx
    c.ecx = c.esp;  // 0014263C mov ecx, esp
    c.eax = c.esp + 0x48u;  // 0014263E lea eax, [esp+0x48]
    W32(c.esp + 0x34u, c.esp);  // 00142642 mov [esp+0x34], esp
    Push(c, c.eax);  // 00142646 push eax
    W32(c.ecx, c.edx);  // 00142647 mov [ecx], edx
    CallAt(c, 0x0019BA60, 0x0014264E);  // 00142649 call 0x0019BA60
    c.esp = c.esp + 0x8u;  // 0014264E add esp, 0x08
loc_00142651:
    c.eax = R32(c.esp + 0x4Cu);  // 00142651 mov eax, [esp+0x4C]
    c.esi = c.esi + 1u;  // 00142655 inc esi
    c.ecx = c.esi - 0x1u;  // 00142656 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00142659 add edi, 0x04
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_001425E0;  // 0014265E jl 0x001425E0
    goto loc_00142595;  // 00142660 jmp 0x00142595
loc_00142665:
    Push(c, c.ebp);  // 00142665 push ebp
    CallAt(c, 0x0011DB20, 0x0014266B);  // 00142666 call 0x0011DB20
    c.esi = c.eax;  // 0014266B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014266D add esp, 0x04
    if (c.esi == c.ebp) {  // 00142672 jnz 0x00142679
        c.esi = 0x922E94u;  // 00142674 mov esi, 0x922E94
    }
    Push(c, 0xB31E91B0u);  // 00142679 push 0xB31E91B0
    c.ecx = c.esi;  // 0014267E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00142685);  // 00142680 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00142687 jnz 0x0014269B
        c.eax = R32(0x922EC0u);  // 00142689 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014268E push eax
        Push(c, 0xB31E91B0u);  // 0014268F push 0xB31E91B0
        c.ecx = c.esi;  // 00142694 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014269B);  // 00142696 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0014269B mov eax, [eax]
    c.edx = 0u;  // 0014269D xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001426A1 setnle dl
    c.eax = c.edx;  // 001426A4 mov eax, edx
    if (c.eax != c.ebp) {  // 001426A8 jz 0x001426C5
        Push(c, 0x824714u);  // 001426AA push 0x824714
        Push(c, c.ecx);  // 001426AF push ecx
        c.eax = c.esp;  // 001426B0 mov eax, esp
        W32(c.esp + 0x38u, c.esp);  // 001426B2 mov [esp+0x38], esp
        W32(c.eax, c.ebp);  // 001426B6 mov [eax], ebp
        CallAt(c, 0x0011E750, 0x001426BD);  // 001426B8 call 0x0011E750
        c.esp = c.esp + 0x8u;  // 001426BD add esp, 0x08
        goto loc_00142591;  // 001426C0 jmp 0x00142591
    }
    Push(c, 0x40000000u);  // 001426C5 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x001426CF);  // 001426CA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001426CF add esp, 0x04
    c.eax = c.esp + 0x1Cu;  // 001426D2 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001426D6 push eax
    c.ecx = c.esp + 0x1Cu;  // 001426D7 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A170, 0x001426E0);  // 001426DB call 0x0011A170
    c.eax = R32(0x922EE0u);  // 001426E0 mov eax, [0x00922EE0]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 001426E7 mov byte ptr [esp+0x70], 0x0A
    if (ua != ub) {  // 001426EC jz 0x001426F3
        c.edi = c.eax + 0x4u;  // 001426EE lea edi, [eax+0x04]
        goto loc_001426F5;  // 001426F1 jmp 0x001426F5
    }
    c.edi = 0u;  // 001426F3 xor edi, edi
loc_001426F5:
    c.ecx = c.esp + 0x2Cu;  // 001426F5 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 001426F9 push ecx
    c.ecx = c.esp + 0x80u;  // 001426FA lea ecx, [esp+0x80]
    CallAt(c, 0x0011A0D0, 0x00142706);  // 00142701 call 0x0011A0D0
    c.esi = c.eax;  // 00142706 mov esi, eax
    Push(c, 0x82D6E4u);  // 00142708 push 0x82D6E4
    c.edx = c.esp + 0x20u;  // 0014270D lea edx, [esp+0x20]
    Push(c, c.edx);  // 00142711 push edx
    c.eax = c.esp + 0x30u;  // 00142712 lea eax, [esp+0x30]
    Push(c, c.eax);  // 00142716 push eax
    W8(c.esp + 0x7Cu, uint8_t(0xBu));  // 00142717 mov byte ptr [esp+0x7C], 0x0B
    CallAt(c, 0x0011EEC0, 0x00142721);  // 0014271C call 0x0011EEC0
    Push(c, c.esi);  // 00142721 push esi
    Push(c, c.eax);  // 00142722 push eax
    c.ecx = c.esp + 0x38u;  // 00142723 lea ecx, [esp+0x38]
    SetLow8(c.ebx, 0xCu);  // 00142727 mov bl, 0x0C
    Push(c, c.ecx);  // 00142729 push ecx
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0014272A mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011E340, 0x00142736);  // 00142731 call 0x0011E340
    Push(c, c.eax);  // 00142736 push eax
    c.edx = c.esp + 0x50u;  // 00142737 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0014273B push edx
    W8(c.esp + 0x90u, uint8_t(0xDu));  // 0014273C mov byte ptr [esp+0x90], 0x0D
    CallAt(c, 0x0011D8B0, 0x00142749);  // 00142744 call 0x0011D8B0
    c.eax = R32(c.eax);  // 00142749 mov eax, [eax]
    c.ecx = R32(c.edi);  // 0014274B mov ecx, [edi]
    Push(c, c.eax);  // 0014274D push eax
    Push(c, c.ecx);  // 0014274E push ecx
    CallAt(c, R32(0x9221A4u), 0x00142755);  // 0014274F call [0x009221A4]
    c.esp = c.esp + 0x28u;  // 00142755 add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 00142758 lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0014275C mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x00142765);  // 00142760 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00142765 lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t(0xBu));  // 00142769 mov byte ptr [esp+0x70], 0x0B
    CallAt(c, 0x0011D640, 0x00142773);  // 0014276E call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 00142773 lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t(0xAu));  // 00142777 mov byte ptr [esp+0x70], 0x0A
    CallAt(c, 0x0011D640, 0x00142781);  // 0014277C call 0x0011D640
    c.eax = R32(c.esp + 0x7Cu);  // 00142781 mov eax, [esp+0x7C]
    Push(c, c.eax);  // 00142785 push eax
    CallAt(c, R32(0x922540u), 0x0014278C);  // 00142786 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0014278C add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0014278F lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 00142793 mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x0014279D);  // 00142798 call 0x0011D640
    c.eax = R32(c.esp + 0x50u);  // 0014279D mov eax, [esp+0x50]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x70u, uint8_t(0x5u));  // 001427A3 mov byte ptr [esp+0x70], 0x05
    if (ua != ub) {  // 001427A8 jz 0x001427B3
        Push(c, c.eax);  // 001427AA push eax
        CallAt(c, 0x002F5E10, 0x001427B0);  // 001427AB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001427B0 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 001427B3 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 001427B9 mov byte ptr [esp+0x70], 0x04
    if (ua != ub) {  // 001427BE jz 0x001427C9
        Push(c, c.eax);  // 001427C0 push eax
        CallAt(c, 0x002F5E10, 0x001427C6);  // 001427C1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001427C6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x44u);  // 001427C9 mov eax, [esp+0x44]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 001427CD mov dword ptr [esp+0x70], 0xFFFFFFFF
loc_001427D5:
    if (c.eax != c.ebp) {  // 001427D7 jz 0x001427E2
        Push(c, c.eax);  // 001427D9 push eax
        CallAt(c, 0x002F5E10, 0x001427DF);  // 001427DA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 001427DF add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x68u);  // 001427E2 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 001427E6 pop edi
    c.esi = Pop(c);  // 001427E7 pop esi
    c.ebp = Pop(c);  // 001427E8 pop ebp
    W32(c.fs_base, c.ecx);  // 001427E9 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001427F0 pop ebx
    c.esp = c.esp + 0x64u;  // 001427F1 add esp, 0x64
    return Ret(c);  // 001427F4 ret
}

// BroScr_InfinitePanzerfaust (00142800): (a panzerfaust's entity) a panzerfaust that comes back: a script_origin kept at its place, and in a loop, whenever it is gone, "picked up infinite panzerfaust" notified and after three seconds a new weapon_panzerfaust (respawn) spawned there, until it is told to stop
void BroScr_InfinitePanzerfaust(X86Context& c) {
    bool f_142D04 = false;
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00142800 push 0xFFFFFFFF
    Push(c, 0x36C648u);  // 00142802 push 0x36C648
    c.eax = R32(c.fs_base);  // 00142807 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014280D push eax
    W32(c.fs_base, c.esp);  // 0014280E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 00142815 sub esp, 0x70
    Push(c, c.ebx);  // 00142818 push ebx
    Push(c, c.ebp);  // 00142819 push ebp
    Push(c, c.esi);  // 0014281A push esi
    Push(c, c.edi);  // 0014281B push edi
    c.edi = 0u;  // 0014281C xor edi, edi
    W32(c.esp + 0x20u, c.edi);  // 0014281E mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00142822 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00142826 mov [esp+0x28], edi
    c.eax = c.esp + 0x20u;  // 0014282A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0014282E push eax
    W32(c.esp + 0x8Cu, c.edi);  // 0014282F mov [esp+0x8C], edi
    CallAt(c, 0x00138A40, 0x0014283B);  // 00142836 call 0x00138A40
    c.ecx = R32(c.esp + 0x2Cu);  // 0014283B mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 0014283F add esp, 0x04
    if (c.ecx == c.edi) {  // 00142844 jnz 0x00142878
        c.eax = R32(c.esp + 0x20u);  // 00142846 mov eax, [esp+0x20]
        ua = c.eax; ub = c.edi;
        W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0014284C mov dword ptr [esp+0x88], 0xFFFFFFFF
        if (ua != ub) {  // 00142857 jz 0x00142862
            Push(c, c.eax);  // 00142859 push eax
            CallAt(c, 0x002F5E10, 0x0014285F);  // 0014285A call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 0014285F add esp, 0x04
        }
        c.ecx = R32(c.esp + 0x80u);  // 00142862 mov ecx, [esp+0x80]
        c.edi = Pop(c);  // 00142869 pop edi
        c.esi = Pop(c);  // 0014286A pop esi
        c.ebp = Pop(c);  // 0014286B pop ebp
        W32(c.fs_base, c.ecx);  // 0014286C mov fs:[0x00000000], ecx
        c.ebx = Pop(c);  // 00142873 pop ebx
        c.esp = c.esp + 0x7Cu;  // 00142874 add esp, 0x7C
        return Ret(c);  // 00142877 ret
    }
    W32(c.esp + 0x2Cu, c.edi);  // 00142878 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0014287C mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 00142880 mov [esp+0x34], edi
    c.eax = 0u;  // 00142884 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00142888 setnle al
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 0014288B mov byte ptr [esp+0x88], 0x01
    if (c.eax == c.edi) goto loc_00142B55;  // 00142895 jz 0x00142B55
    c.esi = 0x1u;  // 0014289B mov esi, 0x01
loc_001428A0:
    c.ebp = c.esi - 0x1u;  // 001428A0 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 001428A5 jnb 0x001428AF
        c.ecx = R32(c.esp + 0x20u);  // 001428A7 mov ecx, [esp+0x20]
        c.ecx = c.ecx + c.edi;  // 001428AB add ecx, edi
        goto loc_001428C4;  // 001428AD jmp 0x001428C4
    }
    c.edx = c.esi + 0x3u;  // 001428AF lea edx, [esi+0x03]
    Push(c, c.edx);  // 001428B2 push edx
    Push(c, c.esi);  // 001428B3 push esi
    c.ecx = c.esp + 0x28u;  // 001428B4 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x001428BD);  // 001428B8 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 001428BD mov eax, [esp+0x20]
    c.ecx = c.edi + c.eax * 1;  // 001428C1 lea ecx, [edi+eax*1]
loc_001428C4:
    c.edx = c.esp + 0x14u;  // 001428C4 lea edx, [esp+0x14]
    Push(c, c.edx);  // 001428C8 push edx
    CallAt(c, 0x00119E50, 0x001428CE);  // 001428C9 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 001428D1 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 001428D5 setnz bl
    CallAt(c, 0x0011D640, 0x001428DD);  // 001428D8 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_001429FA;  // 001428DF jz 0x001429FA
    if (c.ebp < R32(c.esp + 0x28u)) {  // 001428E9 jnb 0x001428F4
        c.eax = R32(c.esp + 0x20u);  // 001428EB mov eax, [esp+0x20]
        c.ecx = c.edi + c.eax * 1;  // 001428EF lea ecx, [edi+eax*1]
        goto loc_00142909;  // 001428F2 jmp 0x00142909
    }
    c.ecx = c.esi + 0x3u;  // 001428F4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001428F7 push ecx
    Push(c, c.esi);  // 001428F8 push esi
    c.ecx = c.esp + 0x28u;  // 001428F9 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00142902);  // 001428FD call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00142902 mov edx, [esp+0x20]
    c.ecx = c.edi + c.edx * 1;  // 00142906 lea ecx, [edi+edx*1]
loc_00142909:
    c.eax = c.esp + 0x1Cu;  // 00142909 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0014290D push eax
    CallAt(c, 0x00119E50, 0x00142913);  // 0014290E call 0x00119E50
    Push(c, 0x0u);  // 00142913 push 0x00
    Push(c, 0x0u);  // 00142915 push 0x00
    Push(c, 0x0u);  // 00142917 push 0x00
    Push(c, 0xD786B4Cu);  // 00142919 push 0xD786B4C
    Push(c, c.eax);  // 0014291E push eax
    W8(c.esp + 0x9Cu, uint8_t(0x2u));  // 0014291F mov byte ptr [esp+0x9C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0014292D);  // 00142927 call [0x009221C4]
    W32(c.esp + 0x2Cu, c.eax);  // 0014292D mov [esp+0x2C], eax
    c.eax = R32(c.esp + 0x48u);  // 00142931 mov eax, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 00142935 add esp, 0x14
    if (c.ebp < c.eax) {  // 0014293A jnb 0x00142945
        c.ecx = R32(c.esp + 0x2Cu);  // 0014293C mov ecx, [esp+0x2C]
        c.ebx = c.edi + c.ecx * 1;  // 00142940 lea ebx, [edi+ecx*1]
        goto loc_0014295A;  // 00142943 jmp 0x0014295A
    }
    c.edx = c.esi + 0x3u;  // 00142945 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00142948 push edx
    Push(c, c.esi);  // 00142949 push esi
    c.ecx = c.esp + 0x34u;  // 0014294A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00142953);  // 0014294E call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00142953 mov eax, [esp+0x2C]
    c.ebx = c.edi + c.eax * 1;  // 00142957 lea ebx, [edi+eax*1]
loc_0014295A:
    c.ecx = R32(c.esp + 0x18u);  // 0014295A mov ecx, [esp+0x18]
    c.eax = c.ebx;  // 0014295E mov eax, ebx
    W32(c.eax, c.ecx);  // 00142960 mov [eax], ecx
    c.ecx = c.esp + 0x1Cu;  // 00142962 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 00142966 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011D640, 0x00142973);  // 0014296E call 0x0011D640
    if (c.ebp < R32(c.esp + 0x28u)) {  // 00142977 jnb 0x00142982
        c.edx = R32(c.esp + 0x20u);  // 00142979 mov edx, [esp+0x20]
        c.eax = c.edi + c.edx * 1;  // 0014297D lea eax, [edi+edx*1]
        goto loc_00142997;  // 00142980 jmp 0x00142997
    }
    c.eax = c.esi + 0x3u;  // 00142982 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00142985 push eax
    Push(c, c.esi);  // 00142986 push esi
    c.ecx = c.esp + 0x28u;  // 00142987 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00142990);  // 0014298B call 0x00015A90
    c.ecx = R32(c.esp + 0x20u);  // 00142990 mov ecx, [esp+0x20]
    c.eax = c.edi + c.ecx * 1;  // 00142994 lea eax, [edi+ecx*1]
loc_00142997:
    c.edx = R32(c.eax);  // 00142997 mov edx, [eax]
    Push(c, c.edx);  // 00142999 push edx
    c.eax = c.esp + 0x60u;  // 0014299A lea eax, [esp+0x60]
    Push(c, c.eax);  // 0014299E push eax
    CallAt(c, R32(0x922BA0u), 0x001429A5);  // 0014299F call [0x00922BA0]
    c.ecx = R32(c.eax);  // 001429A5 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001429A7 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001429AA mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 001429AD mov [esp+0x48], eax
    c.eax = R32(c.esp + 0x3Cu);  // 001429B1 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 001429B5 add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x38u, c.ecx);  // 001429BA mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 001429BE mov [esp+0x3C], edx
    if (ua >= ub) {  // 001429C2 jb 0x001429D9
        c.ecx = c.esi + 0x3u;  // 001429C4 lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 001429C7 push ecx
        Push(c, c.esi);  // 001429C8 push esi
        c.ecx = c.esp + 0x34u;  // 001429C9 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x001429D2);  // 001429CD call 0x00015A90
        c.edx = R32(c.esp + 0x2Cu);  // 001429D2 mov edx, [esp+0x2C]
        c.ebx = c.edi + c.edx * 1;  // 001429D6 lea ebx, [edi+edx*1]
    }
    c.ecx = R32(c.esp + 0x38u);  // 001429D9 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 001429DD mov edx, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 001429E1 sub esp, 0x0C
    c.eax = c.esp;  // 001429E4 mov eax, esp
    W32(c.eax, c.ecx);  // 001429E6 mov [eax], ecx
    c.ecx = R32(c.esp + 0x4Cu);  // 001429E8 mov ecx, [esp+0x4C]
    W32(c.eax + 0x4u, c.edx);  // 001429EC mov [eax+0x04], edx
    c.edx = R32(c.ebx);  // 001429EF mov edx, [ebx]
    W32(c.eax + 0x8u, c.ecx);  // 001429F1 mov [eax+0x08], ecx
    Push(c, c.edx);  // 001429F4 push edx
    goto loc_00142B2E;  // 001429F5 jmp 0x00142B2E
loc_001429FA:
    Push(c, 0x83AB88u);  // 001429FA push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 001429FF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00142A08);  // 00142A03 call 0x0011EB50
    ua = c.ebp; ub = R32(c.esp + 0x28u);
    W8(c.esp + 0x88u, uint8_t(0x3u));  // 00142A0C mov byte ptr [esp+0x88], 0x03
    if (ua < ub) {  // 00142A14 jnb 0x00142A1E
        c.eax = R32(c.esp + 0x20u);  // 00142A16 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 00142A1A add eax, edi
        goto loc_00142A33;  // 00142A1C jmp 0x00142A33
    }
    c.ecx = c.esi + 0x3u;  // 00142A1E lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00142A21 push ecx
    Push(c, c.esi);  // 00142A22 push esi
    c.ecx = c.esp + 0x28u;  // 00142A23 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00142A2C);  // 00142A27 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00142A2C mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 00142A30 lea eax, [edi+edx*1]
loc_00142A33:
    c.eax = R32(c.eax);  // 00142A33 mov eax, [eax]
    Push(c, c.eax);  // 00142A35 push eax
    c.ecx = c.esp + 0x6Cu;  // 00142A36 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00142A3A push ecx
    CallAt(c, R32(0x922B20u), 0x00142A41);  // 00142A3B call [0x00922B20]
    c.edx = R32(c.eax);  // 00142A41 mov edx, [eax]
    W32(c.esp + 0x58u, c.edx);  // 00142A43 mov [esp+0x58], edx
    c.ecx = R32(c.eax + 0x4u);  // 00142A47 mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.ecx);  // 00142A4A mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x8u);  // 00142A4E mov edx, [eax+0x08]
    Push(c, 0x0u);  // 00142A51 push 0x00
    c.eax = c.esp + 0x5Cu;  // 00142A53 lea eax, [esp+0x5C]
    Push(c, c.eax);  // 00142A57 push eax
    c.ecx = c.esp + 0x20u;  // 00142A58 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00142A5C push ecx
    W32(c.esp + 0x6Cu, c.edx);  // 00142A5D mov [esp+0x6C], edx
    CallAt(c, R32(0x9222F0u), 0x00142A67);  // 00142A61 call [0x009222F0]
    W32(c.esp + 0x2Cu, c.eax);  // 00142A67 mov [esp+0x2C], eax
    c.eax = R32(c.esp + 0x48u);  // 00142A6B mov eax, [esp+0x48]
    c.esp = c.esp + 0x14u;  // 00142A6F add esp, 0x14
    if (c.ebp < c.eax) {  // 00142A74 jnb 0x00142A7F
        c.edx = R32(c.esp + 0x2Cu);  // 00142A76 mov edx, [esp+0x2C]
        c.ebx = c.edi + c.edx * 1;  // 00142A7A lea ebx, [edi+edx*1]
        goto loc_00142A94;  // 00142A7D jmp 0x00142A94
    }
    c.eax = c.esi + 0x3u;  // 00142A7F lea eax, [esi+0x03]
    Push(c, c.eax);  // 00142A82 push eax
    Push(c, c.esi);  // 00142A83 push esi
    c.ecx = c.esp + 0x34u;  // 00142A84 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00142A8D);  // 00142A88 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00142A8D mov ecx, [esp+0x2C]
    c.ebx = c.edi + c.ecx * 1;  // 00142A91 lea ebx, [edi+ecx*1]
loc_00142A94:
    c.edx = R32(c.esp + 0x18u);  // 00142A94 mov edx, [esp+0x18]
    c.eax = c.ebx;  // 00142A98 mov eax, ebx
    c.ecx = c.esp + 0x10u;  // 00142A9A lea ecx, [esp+0x10]
    W32(c.eax, c.edx);  // 00142A9E mov [eax], edx
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 00142AA0 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011D640, 0x00142AAD);  // 00142AA8 call 0x0011D640
    if (c.ebp < R32(c.esp + 0x28u)) {  // 00142AB1 jnb 0x00142ABB
        c.eax = R32(c.esp + 0x20u);  // 00142AB3 mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 00142AB7 add eax, edi
        goto loc_00142AD0;  // 00142AB9 jmp 0x00142AD0
    }
    c.ecx = c.esi + 0x3u;  // 00142ABB lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00142ABE push ecx
    Push(c, c.esi);  // 00142ABF push esi
    c.ecx = c.esp + 0x28u;  // 00142AC0 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00142AC9);  // 00142AC4 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00142AC9 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 00142ACD lea eax, [edi+edx*1]
loc_00142AD0:
    c.eax = R32(c.eax);  // 00142AD0 mov eax, [eax]
    Push(c, c.eax);  // 00142AD2 push eax
    c.ecx = c.esp + 0x78u;  // 00142AD3 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 00142AD7 push ecx
    CallAt(c, R32(0x922BA0u), 0x00142ADE);  // 00142AD8 call [0x00922BA0]
    c.edx = R32(c.eax);  // 00142ADE mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00142AE0 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 00142AE3 mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 00142AE7 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x3Cu);  // 00142AEA mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00142AEE add esp, 0x08
    ua = c.ebp; ub = c.eax;
    W32(c.esp + 0x48u, c.ecx);  // 00142AF3 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 00142AF7 mov [esp+0x4C], edx
    if (ua >= ub) {  // 00142AFB jb 0x00142B12
        c.eax = c.esi + 0x3u;  // 00142AFD lea eax, [esi+0x03]
        Push(c, c.eax);  // 00142B00 push eax
        Push(c, c.esi);  // 00142B01 push esi
        c.ecx = c.esp + 0x34u;  // 00142B02 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00142B0B);  // 00142B06 call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 00142B0B mov ecx, [esp+0x2C]
        c.ebx = c.edi + c.ecx * 1;  // 00142B0F lea ebx, [edi+ecx*1]
    }
    c.eax = R32(c.esp + 0x44u);  // 00142B12 mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00142B16 mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 00142B1A sub esp, 0x0C
    c.edx = c.esp;  // 00142B1D mov edx, esp
    W32(c.edx, c.eax);  // 00142B1F mov [edx], eax
    c.eax = R32(c.esp + 0x58u);  // 00142B21 mov eax, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 00142B25 mov [edx+0x04], ecx
    c.ecx = R32(c.ebx);  // 00142B28 mov ecx, [ebx]
    W32(c.edx + 0x8u, c.eax);  // 00142B2A mov [edx+0x08], eax
    Push(c, c.ecx);  // 00142B2D push ecx
loc_00142B2E:
    CallAt(c, R32(0x922BA4u), 0x00142B34);  // 00142B2E call [0x00922BA4]
    c.ecx = R32(c.esp + 0x38u);  // 00142B34 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x10u;  // 00142B38 add esp, 0x10
    c.esi = c.esi + 1u;  // 00142B3B inc esi
    c.eax = 0u;  // 00142B3C xor eax, eax
    c.edi = c.edi + 0x4u;  // 00142B3E add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00142B41 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00142B46 setl al
    if (c.eax != 0) goto loc_001428A0;  // 00142B4B jnz 0x001428A0
    c.edi = R32(c.esp + 0x34u);  // 00142B51 mov edi, [esp+0x34]
loc_00142B55:
    Push(c, 0x40400000u);  // 00142B55 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x00142B5F);  // 00142B5A call 0x0011E4F0
    c.eax = c.esp + 0x24u;  // 00142B5F lea eax, [esp+0x24]
    Push(c, c.eax);  // 00142B63 push eax
    CallAt(c, 0x00138A40, 0x00142B69);  // 00142B64 call 0x00138A40
    c.eax = R32(c.esp + 0x30u);  // 00142B69 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 00142B6D add esp, 0x08
    if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_00142B55;  // 00142B72 jnl 0x00142B55
    c.esi = R32(0x922EE0u);  // 00142B74 mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 00142B7C jz 0x00142B83
        c.esi = c.esi + 0x4u;  // 00142B7E add esi, 0x04
        goto loc_00142B85;  // 00142B81 jmp 0x00142B85
    }
    c.esi = 0u;  // 00142B83 xor esi, esi
loc_00142B85:
    c.ecx = c.esp + 0x1Cu;  // 00142B85 lea ecx, [esp+0x1C]
    Push(c, 0x82475Cu);  // 00142B89 push 0x82475C
    Push(c, c.ecx);  // 00142B8E push ecx
    CallAt(c, 0x0011D890, 0x00142B94);  // 00142B8F call 0x0011D890
    c.eax = R32(c.eax);  // 00142B94 mov eax, [eax]
    c.ecx = R32(c.esi);  // 00142B96 mov ecx, [esi]
    Push(c, c.eax);  // 00142B98 push eax
    Push(c, c.ecx);  // 00142B99 push ecx
    CallAt(c, R32(0x9221A4u), 0x00142BA0);  // 00142B9A call [0x009221A4]
    c.eax = 0u;  // 00142BA0 xor eax, eax
    c.esp = c.esp + 0x10u;  // 00142BA2 add esp, 0x10
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 00142BA7 setnle al
    if (c.eax == 0) goto loc_00142CE7;  // 00142BAC jz 0x00142CE7
    c.ebp = 0u;  // 00142BB2 xor ebp, ebp
    c.esi = 0x1u;  // 00142BB4 mov esi, 0x01
    // 00142BB9 lea esp, [esp] (filler)
loc_00142BC0:
    Push(c, 0x82473Cu);  // 00142BC0 push 0x82473C
    c.ecx = c.esp + 0x14u;  // 00142BC5 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00142BCE);  // 00142BC9 call 0x0011EB50
    c.eax = c.esi - 0x1u;  // 00142BCE lea eax, [esi-0x01]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x88u, uint8_t(0x4u));  // 00142BD3 mov byte ptr [esp+0x88], 0x04
    if (ua < ub) {  // 00142BDB jnb 0x00142BE6
        c.edx = R32(c.esp + 0x2Cu);  // 00142BDD mov edx, [esp+0x2C]
        c.ebx = c.edx + c.ebp * 1;  // 00142BE1 lea ebx, [edx+ebp*1]
        goto loc_00142BFB;  // 00142BE4 jmp 0x00142BFB
    }
    c.eax = c.esi + 0x3u;  // 00142BE6 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00142BE9 push eax
    Push(c, c.esi);  // 00142BEA push esi
    c.ecx = c.esp + 0x34u;  // 00142BEB lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00142BF4);  // 00142BEF call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00142BF4 mov ecx, [esp+0x2C]
    c.ebx = c.ecx + c.ebp * 1;  // 00142BF8 lea ebx, [ecx+ebp*1]
loc_00142BFB:
    c.edx = R32(c.ebx);  // 00142BFB mov edx, [ebx]
    Push(c, c.edx);  // 00142BFD push edx
    c.eax = c.esp + 0x78u;  // 00142BFE lea eax, [esp+0x78]
    Push(c, c.eax);  // 00142C02 push eax
    CallAt(c, R32(0x922B20u), 0x00142C09);  // 00142C03 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00142C09 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 00142C0B mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 00142C0F mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 00142C12 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 00142C16 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00142C19 push 0x00
    c.ecx = c.esp + 0x5Cu;  // 00142C1B lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00142C1F push ecx
    c.edx = c.esp + 0x20u;  // 00142C20 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00142C24 push edx
    W32(c.esp + 0x6Cu, c.eax);  // 00142C25 mov [esp+0x6C], eax
    CallAt(c, R32(0x9222F0u), 0x00142C2F);  // 00142C29 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00142C2F add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00142C32 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00142C36 mov edi, eax
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 00142C38 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011D640, 0x00142C45);  // 00142C40 call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00142C45 mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 00142C49 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 00142C4E jb 0x00142C65
        c.eax = c.esi + 0x3u;  // 00142C50 lea eax, [esi+0x03]
        Push(c, c.eax);  // 00142C53 push eax
        Push(c, c.esi);  // 00142C54 push esi
        c.ecx = c.esp + 0x34u;  // 00142C55 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00142C5E);  // 00142C59 call 0x00015A90
        c.ecx = R32(c.esp + 0x2Cu);  // 00142C5E mov ecx, [esp+0x2C]
        c.ebx = c.ecx + c.ebp * 1;  // 00142C62 lea ebx, [ecx+ebp*1]
    }
    c.edx = R32(c.ebx);  // 00142C65 mov edx, [ebx]
    Push(c, c.edx);  // 00142C67 push edx
    c.eax = c.esp + 0x6Cu;  // 00142C68 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00142C6C push eax
    CallAt(c, R32(0x922BA0u), 0x00142C73);  // 00142C6D call [0x00922BA0]
    c.edx = R32(c.eax);  // 00142C73 mov edx, [eax]
    Push(c, c.ecx);  // 00142C75 push ecx
    c.ecx = c.esp;  // 00142C76 mov ecx, esp
    W32(c.ecx, c.edx);  // 00142C78 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00142C7A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00142C7D mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00142C80 mov [ecx+0x04], edx
    Push(c, c.edi);  // 00142C83 push edi
    W32(c.ecx + 0x8u, c.eax);  // 00142C84 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x00142C8D);  // 00142C87 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 00142C8D add esp, 0x10
    Push(c, 0x824734u);  // 00142C90 push 0x824734
    c.ecx = c.esp + 0x18u;  // 00142C95 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00142C9E);  // 00142C99 call 0x0011EB50
    Push(c, c.ecx);  // 00142C9E push ecx
    c.edx = c.esp + 0x18u;  // 00142C9F lea edx, [esp+0x18]
    c.ecx = c.esp;  // 00142CA3 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00142CA5 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00142CA9 push edx
    W8(c.esp + 0x90u, uint8_t(0x5u));  // 00142CAA mov byte ptr [esp+0x90], 0x05
    CallAt(c, 0x0011D5E0, 0x00142CB7);  // 00142CB2 call 0x0011D5E0
    Push(c, c.edi);  // 00142CB7 push edi
    CallAt(c, R32(0x922B54u), 0x00142CBE);  // 00142CB8 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 00142CBE add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 00142CC1 lea ecx, [esp+0x14]
    W8(c.esp + 0x88u, uint8_t(0x1u));  // 00142CC5 mov byte ptr [esp+0x88], 0x01
    CallAt(c, 0x0011D640, 0x00142CD2);  // 00142CCD call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 00142CD2 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 00142CD6 inc esi
    c.eax = c.esi - 0x1u;  // 00142CD7 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00142CDA add ebp, 0x04
    ua = c.eax; ub = c.ecx;
    c.edi = c.ecx;  // 00142CDF mov edi, ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_00142BC0;  // 00142CE1 jl 0x00142BC0
loc_00142CE7:
    Push(c, 0x3E99999Au);  // 00142CE7 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00142CF1);  // 00142CEC call 0x0011E4F0
    c.eax = R32(c.esp + 0x2Cu);  // 00142CF1 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00142CF5 add esp, 0x04
    c.esi = 0u;  // 00142CF8 xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_00142B55;  // 00142CFC jle 0x00142B55
    f_142D04 = c.esi >= c.eax;  // 00142D02 cmp esi, eax (the flags 00142D04 uses)
loc_00142D04:
    if (!(f_142D04)) {  // 00142D04 jnb 0x00142D0F
        c.ecx = R32(c.esp + 0x20u);  // 00142D06 mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 00142D0A lea eax, [ecx+esi*4]
        goto loc_00142D27;  // 00142D0D jmp 0x00142D27
    }
    c.eax = c.esi + 0x1u;  // 00142D0F lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 00142D12 lea edx, [eax+0x03]
    Push(c, c.edx);  // 00142D15 push edx
    Push(c, c.eax);  // 00142D16 push eax
    c.ecx = c.esp + 0x28u;  // 00142D17 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00142D20);  // 00142D1B call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 00142D20 mov eax, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 00142D24 lea eax, [eax+esi*4]
loc_00142D27:
    c.ecx = R32(c.eax);  // 00142D27 mov ecx, [eax]
    Push(c, c.ecx);  // 00142D29 push ecx
    CallAt(c, R32(0x922540u), 0x00142D30);  // 00142D2A call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 00142D30 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00142D34 add esp, 0x04
    c.esi = c.esi + 1u;  // 00142D37 inc esi
    f_142D04 = c.esi >= c.eax;  // 00142D38 cmp esi, eax (the flags 00142D04 uses)
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_00142D04;  // 00142D3A jl 0x00142D04
    goto loc_00142B55;  // 00142D3C jmp 0x00142B55
}

// BroScr_VehicleRiderMount (00148080): (an AI, the vehicle, its seat's tag) an AI that gets on a vehicle: its mount animation (tag_gunner, tag_passenger1, tag_passenger2) played at the tag's place and waited for, taken into the vehicle's list and linked to the tag, its seated animations set (BroScr_SetRiderAnimForTag) and its threads started
void BroScr_VehicleRiderMount(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00148080 push 0xFFFFFFFF
    Push(c, 0x36CA5Au);  // 00148082 push 0x36CA5A
    c.eax = R32(c.fs_base);  // 00148087 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014808D push eax
    W32(c.fs_base, c.esp);  // 0014808E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00148095 sub esp, 0x34
    Push(c, c.ebx);  // 00148098 push ebx
    Push(c, c.ebp);  // 00148099 push ebp
    Push(c, c.esi);  // 0014809A push esi
    Push(c, c.edi);  // 0014809B push edi
    c.ebx = R32(c.esp + 0x58u);  // 0014809C mov ebx, [esp+0x58]
    Push(c, 0x6730AE8u);  // 001480A0 push 0x6730AE8
    c.ebp = 0u;  // 001480A5 xor ebp, ebp
    Push(c, c.ebx);  // 001480A7 push ebx
    W32(c.esp + 0x54u, c.ebp);  // 001480A8 mov [esp+0x54], ebp
    CallAt(c, R32(0x922188u), 0x001480B2);  // 001480AC call [0x00922188]
    c.esp = c.esp + 0x8u;  // 001480B2 add esp, 0x08
    c.eax = 0xA0E65A8Eu;  // 001480B5 mov eax, 0xA0E65A8E
    Push(c, c.eax);  // 001480BA push eax
    Push(c, c.ecx);  // 001480BB push ecx
    c.eax = c.esp;  // 001480BC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 001480BE mov [esp+0x1C], esp
    W32(c.eax, c.ebx);  // 001480C2 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x001480C9);  // 001480C4 call 0x0011E570
    c.edi = R32(c.esp + 0x5Cu);  // 001480C9 mov edi, [esp+0x5C]
    Push(c, c.edi);  // 001480CD push edi
    CallAt(c, 0x0011DB20, 0x001480D3);  // 001480CE call 0x0011DB20
    c.esi = c.eax;  // 001480D3 mov esi, eax
    c.esp = c.esp + 0xCu;  // 001480D5 add esp, 0x0C
    if (c.esi == c.ebp) {  // 001480DA jnz 0x001480E1
        c.esi = 0x922E94u;  // 001480DC mov esi, 0x922E94
    }
    Push(c, 0xB330B301u);  // 001480E1 push 0xB330B301
    c.ecx = c.esi;  // 001480E6 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001480ED);  // 001480E8 call 0x0011DB70
    if (c.eax == c.ebp) {  // 001480EF jnz 0x00148103
        c.eax = R32(0x922EC0u);  // 001480F1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001480F6 push eax
        Push(c, 0xB330B301u);  // 001480F7 push 0xB330B301
        c.ecx = c.esi;  // 001480FC mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00148103);  // 001480FE call 0x0011EA10
    }
    W32(c.eax, R32(c.eax) + 1u);  // 00148103 inc [eax]
    c.eax = c.esp + 0x58u;  // 00148105 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00148109 push eax
    Push(c, c.ecx);  // 0014810A push ecx
    c.eax = c.esp;  // 0014810B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0014810D mov [esp+0x1C], esp
    Push(c, 0x12FE80u);  // 00148111 push 0x12FE80
    Push(c, c.ebp);  // 00148116 push ebp
    Push(c, c.ebp);  // 00148117 push ebp
    Push(c, c.ebp);  // 00148118 push ebp
    Push(c, c.ebp);  // 00148119 push ebp
    W32(c.eax, c.edi);  // 0014811A mov [eax], edi
    CallAt(c, 0x004B09E0, 0x00148121);  // 0014811C call 0x004B09E0
    c.ecx = c.esp + 0x78u;  // 00148121 lea ecx, [esp+0x78]
    Push(c, 0x7FA47Cu);  // 00148125 push 0x7FA47C
    Push(c, c.ecx);  // 0014812A push ecx
    CallAt(c, 0x0011D7C0, 0x00148130);  // 0014812B call 0x0011D7C0
    c.esp = c.esp + 0x24u;  // 00148130 add esp, 0x24
    if ((c.eax & 0xFF) != 0) goto loc_00148277;  // 00148135 jnz 0x00148277
    c.edx = c.esp + 0x5Cu;  // 0014813B lea edx, [esp+0x5C]
    Push(c, 0x7FC0BCu);  // 0014813F push 0x7FC0BC
    Push(c, c.edx);  // 00148144 push edx
    CallAt(c, 0x0011D7C0, 0x0014814A);  // 00148145 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014814A add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0014814F jz 0x001481FB
        c.eax = R32(0x8CD1DCu);  // 00148155 mov eax, [0x008CD1DC]
        Push(c, c.eax);  // 0014815A push eax
        Push(c, c.ebx);  // 0014815B push ebx
        CallAt(c, R32(0x922748u), 0x00148162);  // 0014815C call [0x00922748]
        LoadSS(c, 0, R32(0x922EB8u));  // 00148162 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x64u;  // 0014816A lea ecx, [esp+0x64]
        Push(c, c.ecx);  // 0014816E push ecx
        c.edx = c.esp + 0x20u;  // 0014816F lea edx, [esp+0x20]
        Push(c, c.edx);  // 00148173 push edx
        Push(c, c.edi);  // 00148174 push edi
        W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00148175 movss [esp+0x28], xmm0
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0014817B movss [esp+0x2C], xmm0
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00148181 movss [esp+0x30], xmm0
        CallAt(c, R32(0x922620u), 0x0014818D);  // 00148187 call [0x00922620]
        c.eax = R32(c.esp + 0x28u);  // 0014818D mov eax, [esp+0x28]
        c.ecx = R32(c.esp + 0x2Cu);  // 00148191 mov ecx, [esp+0x2C]
        LoadSS(c, 0, R32(0x922EB8u));  // 00148195 movss xmm0, dword ptr [0x00922EB8]
        c.edx = R32(c.esp + 0x30u);  // 0014819D mov edx, [esp+0x30]
        W32(c.esp + 0x40u, c.eax);  // 001481A1 mov [esp+0x40], eax
        c.eax = c.esp + 0x70u;  // 001481A5 lea eax, [esp+0x70]
        W32(c.esp + 0x44u, c.ecx);  // 001481A9 mov [esp+0x44], ecx
        Push(c, c.eax);  // 001481AD push eax
        c.ecx = c.esp + 0x38u;  // 001481AE lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 001481B2 push ecx
        Push(c, c.edi);  // 001481B3 push edi
        W32(c.esp + 0x54u, c.edx);  // 001481B4 mov [esp+0x54], edx
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 001481B8 movss [esp+0x40], xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 001481BE movss [esp+0x44], xmm0
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 001481C4 movss [esp+0x48], xmm0
        CallAt(c, R32(0x92261Cu), 0x001481D0);  // 001481CA call [0x0092261C]
        c.edx = R32(c.esp + 0x40u);  // 001481D0 mov edx, [esp+0x40]
        c.eax = R32(c.esp + 0x44u);  // 001481D4 mov eax, [esp+0x44]
        c.ecx = R32(c.esp + 0x48u);  // 001481D8 mov ecx, [esp+0x48]
        W32(c.esp + 0x58u, c.edx);  // 001481DC mov [esp+0x58], edx
        c.edx = R32(0x8CD1DCu);  // 001481E0 mov edx, [0x008CD1DC]
        W32(c.esp + 0x5Cu, c.eax);  // 001481E6 mov [esp+0x5C], eax
        Push(c, c.edx);  // 001481EA push edx
        c.eax = c.esp + 0x50u;  // 001481EB lea eax, [esp+0x50]
        W32(c.esp + 0x64u, c.ecx);  // 001481EF mov [esp+0x64], ecx
        Push(c, c.eax);  // 001481F3 push eax
        c.ecx = c.esp + 0x60u;  // 001481F4 lea ecx, [esp+0x60]
        Push(c, c.ecx);  // 001481F8 push ecx
        goto loc_00148251;  // 001481F9 jmp 0x00148251
    }
    c.edx = c.esp + 0x5Cu;  // 001481FB lea edx, [esp+0x5C]
    Push(c, 0x7F5C08u);  // 001481FF push 0x7F5C08
    Push(c, c.edx);  // 00148204 push edx
    CallAt(c, 0x0011D7C0, 0x0014820A);  // 00148205 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014820A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00148277;  // 0014820F jz 0x00148277
    c.eax = R32(0x8CD1E8u);  // 00148211 mov eax, [0x008CD1E8]
    Push(c, c.eax);  // 00148216 push eax
    Push(c, c.ebx);  // 00148217 push ebx
    CallAt(c, R32(0x922748u), 0x0014821E);  // 00148218 call [0x00922748]
    c.esi = R32(0x8CD1E8u);  // 0014821E mov esi, [0x008CD1E8]
    c.ecx = c.esp + 0x64u;  // 00148224 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00148228 push ecx
    c.edx = c.esp + 0x60u;  // 00148229 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0014822D push edx
    c.eax = c.esp + 0x48u;  // 0014822E lea eax, [esp+0x48]
    Push(c, c.eax);  // 00148232 push eax
    CallAt(c, 0x0011A500, 0x00148238);  // 00148233 call 0x0011A500
    c.ecx = c.esp + 0x70u;  // 00148238 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 0014823C push ecx
    c.edx = c.esp + 0x6Cu;  // 0014823D lea edx, [esp+0x6C]
    c.edi = c.eax;  // 00148241 mov edi, eax
    Push(c, c.edx);  // 00148243 push edx
    c.eax = c.esp + 0x48u;  // 00148244 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00148248 push eax
    CallAt(c, 0x0011A4A0, 0x0014824E);  // 00148249 call 0x0011A4A0
    Push(c, c.esi);  // 0014824E push esi
    Push(c, c.edi);  // 0014824F push edi
    Push(c, c.eax);  // 00148250 push eax
loc_00148251:
    Push(c, 0x54E3B2B6u);  // 00148251 push 0x54E3B2B6
    Push(c, c.ebx);  // 00148256 push ebx
    CallAt(c, R32(0x9224C0u), 0x0014825D);  // 00148257 call [0x009224C0]
    c.eax = 0x54E3B2B6u;  // 0014825D mov eax, 0x54E3B2B6
    c.esp = c.esp + 0x34u;  // 00148262 add esp, 0x34
    Push(c, c.eax);  // 00148265 push eax
    Push(c, c.ecx);  // 00148266 push ecx
    c.eax = c.esp;  // 00148267 mov eax, esp
    W32(c.eax, c.ebx);  // 00148269 mov [eax], ebx
    W32(c.esp + 0x1Cu, c.esp);  // 0014826B mov [esp+0x1C], esp
    CallAt(c, 0x0011E570, 0x00148274);  // 0014826F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00148274 add esp, 0x08
loc_00148277:
    c.edi = 0x1u;  // 00148277 mov edi, 0x01
    // 0014827C lea esp, [esp] (filler)
loc_00148280:
    c.ecx = R32(c.esp + 0x54u);  // 00148280 mov ecx, [esp+0x54]
    Push(c, c.ecx);  // 00148284 push ecx
    CallAt(c, 0x0011DB20, 0x0014828A);  // 00148285 call 0x0011DB20
    c.esi = c.eax;  // 0014828A mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014828C add esp, 0x04
    if (c.esi == 0) {  // 00148291 jnz 0x00148298
        c.esi = 0x922E94u;  // 00148293 mov esi, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00148298 push 0x2CD69A2A
    c.ecx = c.esi;  // 0014829D mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001482A4);  // 0014829F call 0x0011DB70
    c.ecx = 0u;  // 001482A4 xor ecx, ecx
    if (c.eax == c.ecx) {  // 001482A8 jnz 0x001482D1
        W32(c.esp + 0x38u, c.ecx);  // 001482AA mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.ecx);  // 001482AE mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.ecx);  // 001482B2 mov [esp+0x40], ecx
        c.edx = c.esp + 0x38u;  // 001482B6 lea edx, [esp+0x38]
        Push(c, c.edx);  // 001482BA push edx
        Push(c, 0x2CD69A2Au);  // 001482BB push 0x2CD69A2A
        c.ecx = c.esi;  // 001482C0 mov ecx, esi
        W8(c.esp + 0x54u, uint8_t(0x1u));  // 001482C2 mov byte ptr [esp+0x54], 0x01
        CallAt(c, 0x0017C590, 0x001482CC);  // 001482C7 call 0x0017C590
        W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 001482CC mov byte ptr [esp+0x4C], 0x00
    }
    c.esi = R32(c.eax);  // 001482D1 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 001482D3 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 001482D6 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 001482DB jb 0x001482E9
        c.eax = c.edi + 0x3u;  // 001482DD lea eax, [edi+0x03]
        Push(c, c.eax);  // 001482E0 push eax
        Push(c, c.edi);  // 001482E1 push edi
        c.ecx = c.esi;  // 001482E2 mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x001482E9);  // 001482E4 call 0x0017BFB0
    }
    c.eax = R32(c.esi);  // 001482E9 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 001482EB mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 001482EE add eax, ebp
    if (c.ecx == c.ebx) {  // 001482F2 jnz 0x00148391
        c.edx = R32(c.esp + 0x54u);  // 001482F8 mov edx, [esp+0x54]
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 001482FC mov cl, byte ptr [0x00922ED0]
        Push(c, c.edx);  // 00148302 push edx
        c.ebx = 0u;  // 00148303 xor ebx, ebx
        W8(c.esp + 0x1Cu, uint8_t((c.ecx & 0xFF)));  // 00148305 mov byte ptr [esp+0x1C], cl
        CallAt(c, 0x0011DB20, 0x0014830E);  // 00148309 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0014830E add esp, 0x04
        if (c.eax == 0) {  // 00148313 jnz 0x0014831A
            c.eax = 0x922E94u;  // 00148315 mov eax, 0x922E94
        }
        Push(c, 0x2CD69A2Au);  // 0014831A push 0x2CD69A2A
        c.ecx = c.eax;  // 0014831F mov ecx, eax
        CallAt(c, 0x0017C660, 0x00148326);  // 00148321 call 0x0017C660
        c.esi = c.eax;  // 00148326 mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 00148328 mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 0014832B lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 00148330 jb 0x0014833E
            c.eax = c.edi + 0x3u;  // 00148332 lea eax, [edi+0x03]
            Push(c, c.eax);  // 00148335 push eax
            Push(c, c.edi);  // 00148336 push edi
            c.ecx = c.esi;  // 00148337 mov ecx, esi
            CallAt(c, 0x0017BFB0, 0x0014833E);  // 00148339 call 0x0017BFB0
        }
        c.eax = R32(c.esi);  // 0014833E mov eax, [esi]
        c.edx = R32(c.esp + 0x54u);  // 00148340 mov edx, [esp+0x54]
        c.ecx = R32(c.esp + 0x18u);  // 00148344 mov ecx, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 00148348 add eax, ebp
        Push(c, c.edx);  // 0014834A push edx
        W32(c.eax, c.ebx);  // 0014834B mov [eax], ebx
        W32(c.eax + 0x4u, c.ecx);  // 0014834D mov [eax+0x04], ecx
        CallAt(c, 0x0011DB20, 0x00148355);  // 00148350 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00148355 add esp, 0x04
        if (c.eax == 0) {  // 0014835A jnz 0x00148361
            c.eax = 0x922E94u;  // 0014835C mov eax, 0x922E94
        }
        Push(c, 0x2CD69A2Au);  // 00148361 push 0x2CD69A2A
        c.ecx = c.eax;  // 00148366 mov ecx, eax
        CallAt(c, 0x0017C660, 0x0014836D);  // 00148368 call 0x0017C660
        c.esi = c.eax;  // 0014836D mov esi, eax
        c.ecx = R32(c.esi + 0x8u);  // 0014836F mov ecx, [esi+0x08]
        c.eax = c.edi - 0x1u;  // 00148372 lea eax, [edi-0x01]
        if (c.eax >= c.ecx) {  // 00148377 jb 0x00148385
            c.eax = c.edi + 0x3u;  // 00148379 lea eax, [edi+0x03]
            Push(c, c.eax);  // 0014837C push eax
            Push(c, c.edi);  // 0014837D push edi
            c.ecx = c.esi;  // 0014837E mov ecx, esi
            CallAt(c, 0x0017BFB0, 0x00148385);  // 00148380 call 0x0017BFB0
        }
        c.eax = R32(c.esi);  // 00148385 mov eax, [esi]
        c.ebx = R32(c.esp + 0x58u);  // 00148387 mov ebx, [esp+0x58]
        c.eax = c.eax + c.ebp;  // 0014838B add eax, ebp
        W8(c.eax + 0x4u, uint8_t(0x0u));  // 0014838D mov byte ptr [eax+0x04], 0x00
    }
    c.edi = c.edi + 1u;  // 00148391 inc edi
    c.eax = 0u;  // 00148392 xor eax, eax
    c.ebp = c.ebp + 0x8u;  // 00148394 add ebp, 0x08
    c.ecx = c.edi - 0x1u;  // 00148397 lea ecx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(0x3u)) ? 1u : 0u);  // 0014839D setl al
    if (c.eax != 0) goto loc_00148280;  // 001483A2 jnz 0x00148280
    Push(c, c.ebx);  // 001483A8 push ebx
    CallAt(c, R32(0x92250Cu), 0x001483AF);  // 001483A9 call [0x0092250C]
    c.ebp = R32(c.esp + 0x58u);  // 001483AF mov ebp, [esp+0x58]
    Push(c, c.ebp);  // 001483B3 push ebp
    CallAt(c, 0x0011DB20, 0x001483B9);  // 001483B4 call 0x0011DB20
    c.esi = c.eax;  // 001483B9 mov esi, eax
    c.esp = c.esp + 0x8u;  // 001483BB add esp, 0x08
    if (c.esi == 0) {  // 001483C0 jnz 0x001483C7
        c.esi = 0x922E94u;  // 001483C2 mov esi, 0x922E94
    }
    Push(c, 0xB330B301u);  // 001483C7 push 0xB330B301
    c.ecx = c.esi;  // 001483CC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001483D3);  // 001483CE call 0x0011DB70
    if (c.eax == 0) {  // 001483D5 jnz 0x001483E9
        c.eax = R32(0x922EC0u);  // 001483D7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001483DC push eax
        Push(c, 0xB330B301u);  // 001483DD push 0xB330B301
        c.ecx = c.esi;  // 001483E2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001483E9);  // 001483E4 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 001483E9 mov edx, [eax]
    c.edx = c.edx - 1u;  // 001483EB dec edx
    Push(c, 0x996A3647u);  // 001483EC push 0x996A3647
    Push(c, c.ebp);  // 001483F1 push ebp
    W32(c.eax, c.edx);  // 001483F2 mov [eax], edx
    CallAt(c, R32(0x9221A4u), 0x001483FA);  // 001483F4 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 001483FA add esp, 0x04
    c.eax = c.esp;  // 001483FD mov eax, esp
    c.ecx = c.esp + 0x18u;  // 001483FF lea ecx, [esp+0x18]
    W32(c.esp + 0x58u, c.esp);  // 00148403 mov [esp+0x58], esp
    W32(c.eax, c.ebx);  // 00148407 mov [eax], ebx
    CallAt(c, 0x0011FA40, 0x0014840E);  // 00148409 call 0x0011FA40
    Push(c, c.ebp);  // 0014840E push ebp
    c.edi = c.eax;  // 0014840F mov edi, eax
    CallAt(c, 0x0011DB20, 0x00148416);  // 00148411 call 0x0011DB20
    c.esi = c.eax;  // 00148416 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00148418 add esp, 0x04
    if (c.esi == 0) {  // 0014841D jnz 0x00148424
        c.esi = 0x922E94u;  // 0014841F mov esi, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00148424 push 0x2CD69A2A
    c.ecx = c.esi;  // 00148429 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00148430);  // 0014842B call 0x0011DB70
    c.ecx = 0u;  // 00148430 xor ecx, ecx
    if (c.eax == c.ecx) {  // 00148434 jnz 0x00148460
        W32(c.esp + 0x38u, c.ecx);  // 00148436 mov [esp+0x38], ecx
        W32(c.esp + 0x3Cu, c.ecx);  // 0014843A mov [esp+0x3C], ecx
        W32(c.esp + 0x40u, c.ecx);  // 0014843E mov [esp+0x40], ecx
        c.edx = c.esp + 0x38u;  // 00148442 lea edx, [esp+0x38]
        Push(c, c.edx);  // 00148446 push edx
        Push(c, 0x2CD69A2Au);  // 00148447 push 0x2CD69A2A
        c.ecx = c.esi;  // 0014844C mov ecx, esi
        W8(c.esp + 0x54u, uint8_t(0x2u));  // 0014844E mov byte ptr [esp+0x54], 0x02
        CallAt(c, 0x0017C590, 0x00148458);  // 00148453 call 0x0017C590
        W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00148458 mov byte ptr [esp+0x4C], 0x00
        c.ecx = 0u;  // 0014845D xor ecx, ecx
    }
    c.esi = R32(c.eax);  // 00148460 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ecx) {  // 00148465 jnbe 0x00148472
        Push(c, 0x4u);  // 00148467 push 0x04
        Push(c, 0x1u);  // 00148469 push 0x01
        c.ecx = c.esi;  // 0014846B mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x00148472);  // 0014846D call 0x0017BFB0
    }
    c.esi = R32(c.esi);  // 00148472 mov esi, [esi]
    c.eax = R32(c.edi);  // 00148474 mov eax, [edi]
    W32(c.esi, c.eax);  // 00148476 mov [esi], eax
    c.ecx = R32(c.edi + 0x4u);  // 00148478 mov ecx, [edi+0x04]
    Push(c, c.ebp);  // 0014847B push ebp
    W32(c.esi + 0x4u, c.ecx);  // 0014847C mov [esi+0x04], ecx
    CallAt(c, 0x0011DB20, 0x00148484);  // 0014847F call 0x0011DB20
    c.esi = c.eax;  // 00148484 mov esi, eax
    c.edi = 0u;  // 00148486 xor edi, edi
    c.esp = c.esp + 0x4u;  // 00148488 add esp, 0x04
    if (c.esi == c.edi) {  // 0014848D jnz 0x00148494
        c.esi = 0x922E94u;  // 0014848F mov esi, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 00148494 push 0x2CD69A2A
    c.ecx = c.esi;  // 00148499 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001484A0);  // 0014849B call 0x0011DB70
    if (c.eax != c.edi) goto loc_001484D0;  // 001484A2 jnz 0x001484D0
    W32(c.esp + 0x38u, c.edi);  // 001484A4 mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 001484A8 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 001484AC mov [esp+0x40], edi
    c.edx = c.esp + 0x38u;  // 001484B0 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001484B4 push edx
    Push(c, 0x2CD69A2Au);  // 001484B5 push 0x2CD69A2A
    c.ecx = c.esi;  // 001484BA mov ecx, esi
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 001484BC mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0017C590, 0x001484C6);  // 001484C1 call 0x0017C590
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 001484C6 mov byte ptr [esp+0x4C], 0x00
    goto loc_001484D0;  // 001484CB jmp 0x001484D0
loc_001484D0:
    c.esi = R32(c.eax);  // 001484D0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 001484D5 jnbe 0x001484E2
        Push(c, 0x4u);  // 001484D7 push 0x04
        Push(c, 0x1u);  // 001484D9 push 0x01
        c.ecx = c.esi;  // 001484DB mov ecx, esi
        CallAt(c, 0x0017BFB0, 0x001484E2);  // 001484DD call 0x0017BFB0
    }
    c.esi = R32(c.esi);  // 001484E2 mov esi, [esi]
    Push(c, 0x7FA47Cu);  // 001484E4 push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 001484E9 lea ecx, [esp+0x14]
    W8(c.esi + 0x4u, uint8_t(0x1u));  // 001484ED mov byte ptr [esi+0x04], 0x01
    CallAt(c, 0x0011EB50, 0x001484F6);  // 001484F1 call 0x0011EB50
    Push(c, c.edi);  // 001484F6 push edi
    W8(c.esp + 0x50u, uint8_t(0x4u));  // 001484F7 mov byte ptr [esp+0x50], 0x04
    CallAt(c, 0x0011E540, 0x00148501);  // 001484FC call 0x0011E540
    c.xmm[0] = X86Xmm{};  // 00148501 xorps xmm0, xmm0
    Push(c, c.edi);  // 00148504 push edi
    c.eax = c.esp + 0x40u;  // 00148505 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00148509 push eax
    c.ecx = c.esp + 0x38u;  // 0014850A lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0014850E push ecx
    c.edx = c.esp + 0x20u;  // 0014850F lea edx, [esp+0x20]
    Push(c, c.edx);  // 00148513 push edx
    Push(c, c.ebp);  // 00148514 push ebp
    Push(c, c.ebx);  // 00148515 push ebx
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00148516 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014851C movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00148522 movss [esp+0x5C], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00148528 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0014852E movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00148534 movss [esp+0x50], xmm0
    CallAt(c, R32(0x9224F4u), 0x00148540);  // 0014853A call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 00148540 add esp, 0x18
    c.eax = c.esp + 0x14u;  // 00148543 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 00148547 mov ecx, esp
    W32(c.esp + 0x58u, c.esp);  // 00148549 mov [esp+0x58], esp
    Push(c, c.eax);  // 0014854D push eax
    CallAt(c, 0x0011D5E0, 0x00148553);  // 0014854E call 0x0011D5E0
    Push(c, c.ecx);  // 00148553 push ecx
    c.eax = c.esp;  // 00148554 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 00148556 mov [esp+0x5C], esp
    W32(c.eax, c.ebx);  // 0014855A mov [eax], ebx
    CallAt(c, 0x00136AB0, 0x00148561);  // 0014855C call 0x00136AB0
    Push(c, 0x10u);  // 00148561 push 0x10
    CallAt(c, R32(0x922928u), 0x00148569);  // 00148563 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00148569 add esp, 0x0C
    if (c.eax != c.edi) {  // 0014856E jz 0x00148585
        W32(c.eax, 0x7F4A28u);  // 00148570 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x12FE30u);  // 00148576 mov dword ptr [eax+0x04], 0x12FE30
        W32(c.eax + 0x8u, c.ebp);  // 0014857D mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 00148580 mov [eax+0x0C], ebx
        goto loc_00148587;  // 00148583 jmp 0x00148587
    }
    c.eax = 0u;  // 00148585 xor eax, eax
loc_00148587:
    Push(c, c.edi);  // 00148587 push edi
    Push(c, c.eax);  // 00148588 push eax
    Push(c, c.ebp);  // 00148589 push ebp
    Push(c, c.edi);  // 0014858A push edi
    Push(c, c.edi);  // 0014858B push edi
    Push(c, c.edi);  // 0014858C push edi
    CallAt(c, R32(0x92216Cu), 0x00148593);  // 0014858D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00148593 add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00148596 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0014859A push ecx
    c.edx = c.esp + 0x5Cu;  // 0014859B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0014859F push edx
    Push(c, c.ecx);  // 001485A0 push ecx
    c.eax = c.esp;  // 001485A1 mov eax, esp
    W32(c.esp + 0x60u, c.esp);  // 001485A3 mov [esp+0x60], esp
    Push(c, 0x150180u);  // 001485A7 push 0x150180
    Push(c, c.edi);  // 001485AC push edi
    Push(c, c.edi);  // 001485AD push edi
    Push(c, c.edi);  // 001485AE push edi
    Push(c, c.edi);  // 001485AF push edi
    W32(c.eax, c.ebp);  // 001485B0 mov [eax], ebp
    CallAt(c, 0x0045B3B0, 0x001485B7);  // 001485B2 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 001485B7 add esp, 0x20
    c.ecx = c.esp + 0x10u;  // 001485BA lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 001485BE mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x001485C8);  // 001485C3 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 001485C8 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 001485CC mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x001485D9);  // 001485D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 001485D9 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 001485DD pop edi
    c.esi = Pop(c);  // 001485DE pop esi
    c.ebp = Pop(c);  // 001485DF pop ebp
    W32(c.fs_base, c.ecx);  // 001485E0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001485E7 pop ebx
    c.esp = c.esp + 0x40u;  // 001485E8 add esp, 0x40
    return Ret(c);  // 001485EB ret
}

// BroScr_FriendlyChatTriggerThink (00149200): (a trigger) a friendly chat trigger's thread: the player or a friend (allies) touching it, or its notify (script_waittill), waited for, the friend who shall speak found by script_animname or as the closest, enough friends there waited for (script_min_friendlies), and by the reason the line said, then the trigger deleted
void BroScr_FriendlyChatTriggerThink(X86Context& c) {
    bool f_14946C = false, f_1495CB = false;
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00149200 push 0xFFFFFFFF
    Push(c, 0x36CB30u);  // 00149202 push 0x36CB30
    c.eax = R32(c.fs_base);  // 00149207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014920D push eax
    W32(c.fs_base, c.esp);  // 0014920E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 00149215 sub esp, 0x5C
    Push(c, c.ebx);  // 00149218 push ebx
    Push(c, c.ebp);  // 00149219 push ebp
    Push(c, c.esi);  // 0014921A push esi
    Push(c, c.edi);  // 0014921B push edi
    c.eax = c.esp + 0x20u;  // 0014921C lea eax, [esp+0x20]
    c.edi = 0u;  // 00149220 xor edi, edi
    Push(c, c.eax);  // 00149222 push eax
    c.ecx = c.esp + 0x80u;  // 00149223 lea ecx, [esp+0x80]
    W32(c.esp + 0x18u, c.edi);  // 0014922A mov [esp+0x18], edi
    CallAt(c, 0x00119E50, 0x00149233);  // 0014922E call 0x00119E50
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x20u;  // 00149235 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00149239 setnz bl
    CallAt(c, 0x0011D640, 0x00149241);  // 0014923C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0014934F;  // 00149243 jz 0x0014934F
    c.ecx = c.esp + 0x20u;  // 00149249 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0014924D push ecx
    c.ecx = c.esp + 0x80u;  // 0014924E lea ecx, [esp+0x80]
    CallAt(c, 0x00119E50, 0x0014925A);  // 00149255 call 0x00119E50
    Push(c, c.edi);  // 0014925A push edi
    Push(c, c.edi);  // 0014925B push edi
    Push(c, c.edi);  // 0014925C push edi
    Push(c, 0xD786B4Cu);  // 0014925D push 0xD786B4C
    Push(c, c.eax);  // 00149262 push eax
    W32(c.esp + 0x88u, c.edi);  // 00149263 mov [esp+0x88], edi
    CallAt(c, R32(0x9221C4u), 0x00149270);  // 0014926A call [0x009221C4]
    c.esi = c.eax;  // 00149270 mov esi, eax
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 00149272 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00149275 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00149278 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, c.esi);  // 0014927C mov [esp+0x14], esi
    W32(c.esp + 0x74u, c.ebx);  // 00149280 mov [esp+0x74], ebx
    CallAt(c, 0x0011D640, 0x00149289);  // 00149284 call 0x0011D640
    Push(c, c.esi);  // 00149289 push esi
    CallAt(c, R32(0x922214u), 0x00149290);  // 0014928A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00149290 add esp, 0x04
    c.edx = c.esp + 0x20u;  // 00149293 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00149297 push edx
    c.ecx = c.esp + 0x18u;  // 00149298 lea ecx, [esp+0x18]
    CallAt(c, 0x0011B2D0, 0x001492A1);  // 0014929C call 0x0011B2D0
    Push(c, 0x832084u);  // 001492A1 push 0x832084
    Push(c, c.eax);  // 001492A6 push eax
    W32(c.esp + 0x7Cu, 0x1u);  // 001492A7 mov dword ptr [esp+0x7C], 0x01
    CallAt(c, 0x0011D7C0, 0x001492B4);  // 001492AF call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001492B4 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 001492B7 lea ecx, [esp+0x20]
    W32(c.esp + 0x74u, c.ebx);  // 001492BB mov [esp+0x74], ebx
    CallAt(c, 0x0011D640, 0x001492C4);  // 001492BF call 0x0011D640
    Push(c, c.ecx);  // 001492C4 push ecx
    c.eax = c.esp;  // 001492C5 mov eax, esp
    W32(c.eax, c.esi);  // 001492C7 mov [eax], esi
    c.eax = c.esp + 0x16u;  // 001492C9 lea eax, [esp+0x16]
    W32(c.esp + 0x34u, c.esp);  // 001492CD mov [esp+0x34], esp
    Push(c, c.eax);  // 001492D1 push eax
    CallAt(c, 0x0012CE70, 0x001492D7);  // 001492D2 call 0x0012CE70
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001492D7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001492D9 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_0014933A;  // 001492DE jnz 0x0014933A
    c.eax = R32(0x922EE0u);  // 001492E0 mov eax, [0x00922EE0]
    if (c.eax != c.edi) {  // 001492E7 jz 0x001492EE
        c.eax = c.eax + 0x4u;  // 001492E9 add eax, 0x04
        goto loc_001492F0;  // 001492EC jmp 0x001492F0
    }
    c.eax = 0u;  // 001492EE xor eax, eax
loc_001492F0:
    c.ebx = R32(c.eax);  // 001492F0 mov ebx, [eax]
    Push(c, 0x10u);  // 001492F2 push 0x10
    CallAt(c, R32(0x922928u), 0x001492FA);  // 001492F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 001492FA add esp, 0x04
    if (c.eax != c.edi) {  // 001492FF jz 0x00149316
        W32(c.eax, 0x7F4A28u);  // 00149301 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x138760u);  // 00149307 mov dword ptr [eax+0x04], 0x138760
        W32(c.eax + 0x8u, c.ebx);  // 0014930E mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.esi);  // 00149311 mov [eax+0x0C], esi
        goto loc_00149318;  // 00149314 jmp 0x00149318
    }
    c.eax = 0u;  // 00149316 xor eax, eax
loc_00149318:
    Push(c, c.edi);  // 00149318 push edi
    Push(c, c.eax);  // 00149319 push eax
    Push(c, c.ebx);  // 0014931A push ebx
    Push(c, c.edi);  // 0014931B push edi
    Push(c, c.edi);  // 0014931C push edi
    Push(c, c.edi);  // 0014931D push edi
    CallAt(c, R32(0x92216Cu), 0x00149324);  // 0014931E call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 00149324 add esp, 0x14
    c.eax = c.esp;  // 00149327 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00149329 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0014932D mov [eax], esi
    CallAt(c, 0x0012CE20, 0x00149334);  // 0014932F call 0x0012CE20
    c.esp = c.esp + 0x4u;  // 00149334 add esp, 0x04
    W8(c.eax, uint8_t(0x1u));  // 00149337 mov byte ptr [eax], 0x01
loc_0014933A:
    Push(c, 0x6730AE8u);  // 0014933A push 0x6730AE8
    Push(c, c.esi);  // 0014933F push esi
    CallAt(c, R32(0x922188u), 0x00149346);  // 00149340 call [0x00922188]
    c.ebp = R32(c.esp + 0x84u);  // 00149346 mov ebp, [esp+0x84]
    goto loc_00149366;  // 0014934D jmp 0x00149366
loc_0014934F:
    c.ebp = R32(c.esp + 0x7Cu);  // 0014934F mov ebp, [esp+0x7C]
    Push(c, c.ecx);  // 00149353 push ecx
    c.eax = c.esp;  // 00149354 mov eax, esp
    c.ecx = c.esp + 0x16u;  // 00149356 lea ecx, [esp+0x16]
    W32(c.esp + 0x34u, c.esp);  // 0014935A mov [esp+0x34], esp
    Push(c, c.ecx);  // 0014935E push ecx
    W32(c.eax, c.ebp);  // 0014935F mov [eax], ebp
    CallAt(c, 0x0018FD60, 0x00149366);  // 00149361 call 0x0018FD60
loc_00149366:
    c.esp = c.esp + 0x8u;  // 00149366 add esp, 0x08
    Push(c, c.ecx);  // 00149369 push ecx
    c.eax = c.esp;  // 0014936A mov eax, esp
    c.edx = c.esp + 0x16u;  // 0014936C lea edx, [esp+0x16]
    W32(c.esp + 0x34u, c.esp);  // 00149370 mov [esp+0x34], esp
    Push(c, c.edx);  // 00149374 push edx
    W32(c.eax, c.ebp);  // 00149375 mov [eax], ebp
    CallAt(c, 0x0018F2D0, 0x0014937C);  // 00149377 call 0x0018F2D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014937C mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014937E add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_001493C7;  // 00149383 jz 0x001493C7
    c.eax = R32(0x922EE0u);  // 00149385 mov eax, [0x00922EE0]
    if (c.eax != c.edi) {  // 0014938C jz 0x00149393
        c.esi = c.eax + 0x4u;  // 0014938E lea esi, [eax+0x04]
        goto loc_00149395;  // 00149391 jmp 0x00149395
    }
    c.esi = 0u;  // 00149393 xor esi, esi
loc_00149395:
    Push(c, c.ecx);  // 00149395 push ecx
    c.eax = c.esp;  // 00149396 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 00149398 mov [esp+0x34], esp
    W32(c.eax, c.ebp);  // 0014939C mov [eax], ebp
    CallAt(c, 0x0018F2A0, 0x001493A3);  // 0014939E call 0x0018F2A0
    Push(c, c.eax);  // 001493A3 push eax
    c.eax = c.esp + 0x38u;  // 001493A4 lea eax, [esp+0x38]
    Push(c, c.eax);  // 001493A8 push eax
    CallAt(c, 0x0011D8B0, 0x001493AE);  // 001493A9 call 0x0011D8B0
    c.ecx = R32(c.eax);  // 001493AE mov ecx, [eax]
    c.edx = R32(c.esi);  // 001493B0 mov edx, [esi]
    c.esp = c.esp + 0xCu;  // 001493B2 add esp, 0x0C
    Push(c, c.ecx);  // 001493B5 push ecx
    Push(c, c.ecx);  // 001493B6 push ecx
    c.eax = c.esp;  // 001493B7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 001493B9 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 001493BD mov [eax], edx
    CallAt(c, 0x0011E570, 0x001493C4);  // 001493BF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001493C4 add esp, 0x08
loc_001493C7:
    W32(c.esp + 0x18u, c.edi);  // 001493C7 mov [esp+0x18], edi
    goto loc_001493D0;  // 001493CB jmp 0x001493D0
loc_001493D0:
    c.eax = c.esp + 0x18u;  // 001493D0 lea eax, [esp+0x18]
    Push(c, c.eax);  // 001493D4 push eax
    c.eax = 0xE2A210CFu;  // 001493D5 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 001493DA push eax
    Push(c, c.ecx);  // 001493DB push ecx
    c.eax = c.esp;  // 001493DC mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 001493DE mov [esp+0x40], esp
    W32(c.eax, c.ebp);  // 001493E2 mov [eax], ebp
    CallAt(c, 0x004B1590, 0x001493E9);  // 001493E4 call 0x004B1590
    Push(c, c.ebp);  // 001493E9 push ebp
    CallAt(c, R32(0x922B30u), 0x001493F0);  // 001493EA call [0x00922B30]
    c.esp = c.esp + 0x10u;  // 001493F0 add esp, 0x10
    if (((c.eax & 0xFF) & 0x8u) != 0) {  // 001493F5 jz 0x00149496
        c.esi = R32(c.esp + 0x14u);  // 001493FB mov esi, [esp+0x14]
        Push(c, c.esi);  // 001493FF push esi
        CallAt(c, R32(0x922214u), 0x00149406);  // 00149400 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00149406 add esp, 0x04
        if (c.eax != 0) {  // 0014940B jz 0x00149418
            if (R32(c.esp + 0x18u) != c.esi) goto loc_001493D0;  // 00149411 jnz 0x001493D0
            goto loc_001497AA;  // 00149413 jmp 0x001497AA
        }
        c.ecx = c.esp + 0x24u;  // 00149418 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0014941C push ecx
        c.ecx = c.esp + 0x1Cu;  // 0014941D lea ecx, [esp+0x1C]
        CallAt(c, 0x0011A170, 0x00149426);  // 00149421 call 0x0011A170
        ua = R32(c.eax); ub = c.edi;
        c.ecx = c.esp + 0x24u;  // 00149428 lea ecx, [esp+0x24]
        SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0014942C setz bl
        CallAt(c, 0x0011D640, 0x00149434);  // 0014942F call 0x0011D640
        if ((c.ebx & 0xFF) != 0) goto loc_001493D0;  // 00149436 jnz 0x001493D0
        c.edx = c.esp + 0x28u;  // 00149438 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0014943C push edx
        c.ecx = c.esp + 0x1Cu;  // 0014943D lea ecx, [esp+0x1C]
        CallAt(c, 0x0011A170, 0x00149446);  // 00149441 call 0x0011A170
        c.esi = c.eax;  // 00149446 mov esi, eax
        Push(c, c.ecx);  // 00149448 push ecx
        c.eax = c.esp;  // 00149449 mov eax, esp
        W32(c.esp + 0x78u, 0x2u);  // 0014944B mov dword ptr [esp+0x78], 0x02
        W32(c.esp + 0x38u, c.esp);  // 00149453 mov [esp+0x38], esp
        W32(c.eax, c.ebp);  // 00149457 mov [eax], ebp
        CallAt(c, 0x0018FD30, 0x0014945E);  // 00149459 call 0x0018FD30
        Push(c, c.eax);  // 0014945E push eax
        Push(c, c.esi);  // 0014945F push esi
        CallAt(c, 0x0011D820, 0x00149465);  // 00149460 call 0x0011D820
        c.esp = c.esp + 0xCu;  // 00149465 add esp, 0x0C
        SetLow8(c.ebx, (c.eax & 0xFF));  // 00149468 mov bl, al
        f_14946C = (c.ebx & 0xFF) != 0;  // 0014946A neg bl (the flags 0014946C uses)
        SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 0014946A neg bl
        SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_14946C) ? 1u : 0u));  // 0014946C sbb bl, bl
        c.ecx = c.esp + 0x28u;  // 0014946E lea ecx, [esp+0x28]
        SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00149472 inc bl
        W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 00149474 mov dword ptr [esp+0x74], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00149481);  // 0014947C call 0x0011D640
        if ((c.ebx & 0xFF) != 0) goto loc_001493D0;  // 00149483 jnz 0x001493D0
        c.ecx = R32(c.esp + 0x18u);  // 00149489 mov ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.ecx);  // 0014948D mov [esp+0x14], ecx
        goto loc_001497AA;  // 00149491 jmp 0x001497AA
    }
    c.eax = R32(c.esp + 0x18u);  // 00149496 mov eax, [esp+0x18]
    if (c.eax != R32(0x922EECu)) goto loc_001493D0;  // 001494A0 jnz 0x001493D0
    c.ecx = R32(c.esp + 0x14u);  // 001494A6 mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 001494AA push ecx
    CallAt(c, R32(0x922214u), 0x001494B1);  // 001494AB call [0x00922214]
    c.esp = c.esp + 0x4u;  // 001494B1 add esp, 0x04
    if (c.eax != 0) goto loc_001497AA;  // 001494B6 jnz 0x001497AA
    W32(c.esp + 0x48u, c.edi);  // 001494BC mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 001494C0 mov [esp+0x4C], edi
    W32(c.esp + 0x50u, c.edi);  // 001494C4 mov [esp+0x50], edi
    W32(c.esp + 0x74u, 0x3u);  // 001494C8 mov dword ptr [esp+0x74], 0x03
    W32(c.esp + 0x3Cu, c.edi);  // 001494D0 mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 001494D4 mov [esp+0x40], edi
    W32(c.esp + 0x44u, c.edi);  // 001494D8 mov [esp+0x44], edi
    Push(c, 0x832084u);  // 001494DC push 0x832084
    c.ecx = c.esp + 0x24u;  // 001494E1 lea ecx, [esp+0x24]
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 001494E5 mov byte ptr [esp+0x78], 0x04
    CallAt(c, 0x0011EB50, 0x001494EF);  // 001494EA call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 001494EF lea edx, [esp+0x20]
    Push(c, c.edx);  // 001494F3 push edx
    c.eax = c.esp + 0x40u;  // 001494F4 lea eax, [esp+0x40]
    Push(c, c.eax);  // 001494F8 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 001494F9 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, R32(0x9223D0u), 0x00149504);  // 001494FE call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00149504 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 00149507 lea ecx, [esp+0x20]
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 0014950B mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011D640, 0x00149515);  // 00149510 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 00149515 mov ecx, [esp+0x44]
    c.eax = 0u;  // 00149519 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0014951D setnle al
    if (c.eax == c.edi) goto loc_00149648;  // 00149522 jz 0x00149648
    c.esi = 0x1u;  // 00149528 mov esi, 0x01
    // 0014952D lea ecx, [ecx] (filler)
loc_00149530:
    c.eax = c.esi - 0x1u;  // 00149530 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 00149535 jnb 0x0014953F
        c.ecx = R32(c.esp + 0x3Cu);  // 00149537 mov ecx, [esp+0x3C]
        c.ecx = c.ecx + c.edi;  // 0014953B add ecx, edi
        goto loc_00149554;  // 0014953D jmp 0x00149554
    }
    c.edx = c.esi + 0x3u;  // 0014953F lea edx, [esi+0x03]
    Push(c, c.edx);  // 00149542 push edx
    Push(c, c.esi);  // 00149543 push esi
    c.ecx = c.esp + 0x44u;  // 00149544 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x0014954D);  // 00149548 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 0014954D mov eax, [esp+0x3C]
    c.ecx = c.edi + c.eax * 1;  // 00149551 lea ecx, [edi+eax*1]
loc_00149554:
    c.edx = c.esp + 0x2Cu;  // 00149554 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00149558 push edx
    CallAt(c, 0x0011A170, 0x0014955E);  // 00149559 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x2Cu;  // 00149561 lea ecx, [esp+0x2C]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 00149565 setz bl
    CallAt(c, 0x0011D640, 0x0014956D);  // 00149568 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0014962C;  // 0014956F jnz 0x0014962C
    c.ecx = R32(c.esp + 0x44u);  // 00149575 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x1u;  // 00149579 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0014957E jnb 0x00149589
        c.eax = R32(c.esp + 0x3Cu);  // 00149580 mov eax, [esp+0x3C]
        c.ecx = c.edi + c.eax * 1;  // 00149584 lea ecx, [edi+eax*1]
        goto loc_0014959E;  // 00149587 jmp 0x0014959E
    }
    c.ecx = c.esi + 0x3u;  // 00149589 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0014958C push ecx
    Push(c, c.esi);  // 0014958D push esi
    c.ecx = c.esp + 0x44u;  // 0014958E lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00149597);  // 00149592 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 00149597 mov edx, [esp+0x3C]
    c.ecx = c.edi + c.edx * 1;  // 0014959B lea ecx, [edi+edx*1]
loc_0014959E:
    c.eax = c.esp + 0x30u;  // 0014959E lea eax, [esp+0x30]
    Push(c, c.eax);  // 001495A2 push eax
    CallAt(c, 0x0011A170, 0x001495A8);  // 001495A3 call 0x0011A170
    c.ebx = c.eax;  // 001495A8 mov ebx, eax
    Push(c, c.ecx);  // 001495AA push ecx
    c.eax = c.esp;  // 001495AB mov eax, esp
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 001495AD mov byte ptr [esp+0x78], 0x06
    W32(c.esp + 0x38u, c.esp);  // 001495B2 mov [esp+0x38], esp
    W32(c.eax, c.ebp);  // 001495B6 mov [eax], ebp
    CallAt(c, 0x0018FD30, 0x001495BD);  // 001495B8 call 0x0018FD30
    Push(c, c.eax);  // 001495BD push eax
    Push(c, c.ebx);  // 001495BE push ebx
    CallAt(c, 0x0011D820, 0x001495C4);  // 001495BF call 0x0011D820
    c.esp = c.esp + 0xCu;  // 001495C4 add esp, 0x0C
    SetLow8(c.ebx, (c.eax & 0xFF));  // 001495C7 mov bl, al
    f_1495CB = (c.ebx & 0xFF) != 0;  // 001495C9 neg bl (the flags 001495CB uses)
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 001495C9 neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_1495CB) ? 1u : 0u));  // 001495CB sbb bl, bl
    c.ecx = c.esp + 0x30u;  // 001495CD lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 001495D1 inc bl
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 001495D3 mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011D640, 0x001495DD);  // 001495D8 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0014962C;  // 001495DF jnz 0x0014962C
    c.ecx = R32(c.esp + 0x44u);  // 001495E1 mov ecx, [esp+0x44]
    c.eax = c.esi - 0x1u;  // 001495E5 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 001495EA jnb 0x001495F5
        c.ecx = R32(c.esp + 0x3Cu);  // 001495EC mov ecx, [esp+0x3C]
        c.ebx = c.edi + c.ecx * 1;  // 001495F0 lea ebx, [edi+ecx*1]
        goto loc_0014960A;  // 001495F3 jmp 0x0014960A
    }
    c.edx = c.esi + 0x3u;  // 001495F5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001495F8 push edx
    Push(c, c.esi);  // 001495F9 push esi
    c.ecx = c.esp + 0x44u;  // 001495FA lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00149603);  // 001495FE call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 00149603 mov eax, [esp+0x3C]
    c.ebx = c.edi + c.eax * 1;  // 00149607 lea ebx, [edi+eax*1]
loc_0014960A:
    c.eax = R32(c.esp + 0x50u);  // 0014960A mov eax, [esp+0x50]
    c.ecx = c.eax + 0x4u;  // 0014960E lea ecx, [eax+0x04]
    c.ebp = c.eax;  // 00149611 mov ebp, eax
    Push(c, c.ecx);  // 00149613 push ecx
    c.eax = c.eax + 1u;  // 00149614 inc eax
    Push(c, c.eax);  // 00149615 push eax
    c.ecx = c.esp + 0x50u;  // 00149616 lea ecx, [esp+0x50]
    CallAt(c, 0x00015A90, 0x0014961F);  // 0014961A call 0x00015A90
    c.edx = R32(c.ebx);  // 0014961F mov edx, [ebx]
    c.eax = R32(c.esp + 0x48u);  // 00149621 mov eax, [esp+0x48]
    W32(c.eax + c.ebp * 4, c.edx);  // 00149625 mov [eax+ebp*4], edx
    c.ebp = R32(c.esp + 0x7Cu);  // 00149628 mov ebp, [esp+0x7C]
loc_0014962C:
    c.ecx = R32(c.esp + 0x44u);  // 0014962C mov ecx, [esp+0x44]
    c.esi = c.esi + 1u;  // 00149630 inc esi
    c.eax = 0u;  // 00149631 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00149633 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00149636 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0014963B setl al
    if (c.eax != 0) goto loc_00149530;  // 00149640 jnz 0x00149530
    c.edi = 0u;  // 00149646 xor edi, edi
loc_00149648:
    if (R32(c.esp + 0x50u) == c.edi) {  // 0014964C jnz 0x00149686
        c.eax = R32(c.esp + 0x3Cu);  // 0014964E mov eax, [esp+0x3C]
        ua = c.eax; ub = c.edi;
        W8(c.esp + 0x74u, uint8_t(0x3u));  // 00149654 mov byte ptr [esp+0x74], 0x03
        if (ua != ub) {  // 00149659 jz 0x00149664
            Push(c, c.eax);  // 0014965B push eax
            CallAt(c, 0x002F5E10, 0x00149661);  // 0014965C call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00149661 add esp, 0x04
        }
        c.eax = R32(c.esp + 0x48u);  // 00149664 mov eax, [esp+0x48]
        ua = c.eax; ub = c.edi;
        W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0014966A mov dword ptr [esp+0x74], 0xFFFFFFFF
        if (ua == ub) goto loc_001493D0;  // 00149672 jz 0x001493D0
        Push(c, c.eax);  // 00149678 push eax
        CallAt(c, 0x002F5E10, 0x0014967E);  // 00149679 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014967E add esp, 0x04
        goto loc_001493D0;  // 00149681 jmp 0x001493D0
    }
    Push(c, c.edi);  // 00149686 push edi
    Push(c, c.edi);  // 00149687 push edi
    c.ecx = c.esp + 0x44u;  // 00149688 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00149691);  // 0014968C call 0x00015A90
    W32(c.esp + 0x60u, c.edi);  // 00149691 mov [esp+0x60], edi
    W32(c.esp + 0x64u, c.edi);  // 00149695 mov [esp+0x64], edi
    W32(c.esp + 0x68u, c.edi);  // 00149699 mov [esp+0x68], edi
    LoadSS(c, 0, R32(0x922EB8u));  // 0014969D movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(0x922EECu);  // 001496A5 mov ecx, [0x00922EEC]
    c.eax = c.esp + 0x54u;  // 001496AB lea eax, [esp+0x54]
    Push(c, c.eax);  // 001496AF push eax
    Push(c, c.ecx);  // 001496B0 push ecx
    W8(c.esp + 0x7Cu, uint8_t(0x7u));  // 001496B1 mov byte ptr [esp+0x7C], 0x07
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001496B6 movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001496BC movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 001496C2 movss [esp+0x64], xmm0
    CallAt(c, R32(0x922524u), 0x001496CE);  // 001496C8 call [0x00922524]
    c.esp = c.esp + 0x8u;  // 001496CE add esp, 0x08
    c.edx = c.esp + 0x60u;  // 001496D1 lea edx, [esp+0x60]
    Push(c, c.edx);  // 001496D5 push edx
    c.edx = R32(c.esp + 0x58u);  // 001496D6 mov edx, [esp+0x58]
    c.eax = c.esp + 0x4Cu;  // 001496DA lea eax, [esp+0x4C]
    Push(c, c.eax);  // 001496DE push eax
    c.eax = R32(c.esp + 0x60u);  // 001496DF mov eax, [esp+0x60]
    c.esp = c.esp - 0xCu;  // 001496E3 sub esp, 0x0C
    c.ecx = c.esp;  // 001496E6 mov ecx, esp
    W32(c.ecx, c.edx);  // 001496E8 mov [ecx], edx
    c.edx = R32(c.esp + 0x70u);  // 001496EA mov edx, [esp+0x70]
    W32(c.ecx + 0x4u, c.eax);  // 001496EE mov [ecx+0x04], eax
    c.eax = c.esp + 0x4Cu;  // 001496F1 lea eax, [esp+0x4C]
    Push(c, c.eax);  // 001496F5 push eax
    W32(c.ecx + 0x8u, c.edx);  // 001496F6 mov [ecx+0x08], edx
    CallAt(c, 0x001A8A90, 0x001496FE);  // 001496F9 call 0x001A8A90
    c.esi = R32(c.eax);  // 001496FE mov esi, [eax]
    c.esp = c.esp + 0x18u;  // 00149700 add esp, 0x18
    Push(c, c.edi);  // 00149703 push edi
    Push(c, c.edi);  // 00149704 push edi
    c.ecx = c.esp + 0x50u;  // 00149705 lea ecx, [esp+0x50]
    W32(c.esp + 0x1Cu, c.esi);  // 00149709 mov [esp+0x1C], esi
    CallAt(c, 0x00015A90, 0x00149712);  // 0014970D call 0x00015A90
    Push(c, c.esi);  // 00149712 push esi
    CallAt(c, R32(0x922214u), 0x00149719);  // 00149713 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00149719 add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x60u);  // 0014971E mov eax, [esp+0x60]
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 00149722 mov byte ptr [esp+0x74], 0x04
    if (ua == 0) {  // 00149727 jnz 0x0014976E
        if (c.eax != c.edi) {  // 0014972B jz 0x00149736
            Push(c, c.eax);  // 0014972D push eax
            CallAt(c, 0x002F5E10, 0x00149733);  // 0014972E call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00149733 add esp, 0x04
        }
        c.eax = R32(c.esp + 0x3Cu);  // 00149736 mov eax, [esp+0x3C]
        ua = c.eax; ub = c.edi;
        W8(c.esp + 0x74u, uint8_t(0x3u));  // 0014973C mov byte ptr [esp+0x74], 0x03
        if (ua != ub) {  // 00149741 jz 0x0014974C
            Push(c, c.eax);  // 00149743 push eax
            CallAt(c, 0x002F5E10, 0x00149749);  // 00149744 call 0x002F5E10
            c.esp = c.esp + 0x4u;  // 00149749 add esp, 0x04
        }
        c.eax = R32(c.esp + 0x48u);  // 0014974C mov eax, [esp+0x48]
        ua = c.eax; ub = c.edi;
        W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 00149752 mov dword ptr [esp+0x74], 0xFFFFFFFF
        if (ua == ub) goto loc_001493D0;  // 0014975A jz 0x001493D0
        Push(c, c.eax);  // 00149760 push eax
        CallAt(c, 0x002F5E10, 0x00149766);  // 00149761 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00149766 add esp, 0x04
        goto loc_001493D0;  // 00149769 jmp 0x001493D0
    }
    if (c.eax != c.edi) {  // 00149770 jz 0x0014977B
        Push(c, c.eax);  // 00149772 push eax
        CallAt(c, 0x002F5E10, 0x00149778);  // 00149773 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00149778 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 0014977B mov eax, [esp+0x3C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 00149781 mov byte ptr [esp+0x74], 0x03
    if (ua != ub) {  // 00149786 jz 0x00149791
        Push(c, c.eax);  // 00149788 push eax
        CallAt(c, 0x002F5E10, 0x0014978E);  // 00149789 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014978E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x48u);  // 00149791 mov eax, [esp+0x48]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 00149797 mov dword ptr [esp+0x74], 0xFFFFFFFF
    if (ua == ub) goto loc_001497AA;  // 0014979F jz 0x001497AA
    Push(c, c.eax);  // 001497A1 push eax
    CallAt(c, 0x002F5E10, 0x001497A7);  // 001497A2 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 001497A7 add esp, 0x04
loc_001497AA:
    Push(c, 0x824C6Cu);  // 001497AA push 0x824C6C
    c.ecx = c.esp + 0x20u;  // 001497AF lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x001497B8);  // 001497B3 call 0x0011EB50
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 001497B8 mov bl, byte ptr [0x00922ED0]
    Push(c, c.ecx);  // 001497BE push ecx
    W32(c.esp + 0x80u, c.esp);  // 001497BF mov [esp+0x80], esp
    c.eax = c.esp;  // 001497C6 mov eax, esp
    c.edx = c.esp + 0x80u;  // 001497C8 lea edx, [esp+0x80]
    Push(c, c.edx);  // 001497CF push edx
    W32(c.esp + 0x7Cu, 0x8u);  // 001497D0 mov dword ptr [esp+0x7C], 0x08
    W32(c.eax, c.ebp);  // 001497D8 mov [eax], ebp
    CallAt(c, 0x00198210, 0x001497DF);  // 001497DA call 0x00198210
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001497DF mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001497E1 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 001497E6 jnz 0x0014980E
        Push(c, c.ecx);  // 001497E8 push ecx
        c.eax = c.esp;  // 001497E9 mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 001497EB mov [esp+0x80], esp
        W32(c.eax, c.ebp);  // 001497F2 mov [eax], ebp
        c.eax = c.esp + 0x80u;  // 001497F4 lea eax, [esp+0x80]
        Push(c, c.eax);  // 001497FB push eax
        CallAt(c, 0x00194D80, 0x00149801);  // 001497FC call 0x00194D80
        SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00149801 mov cl, byte ptr [eax]
        c.esp = c.esp + 0x8u;  // 00149803 add esp, 0x08
        if ((c.ecx & 0xFF) == 0) goto loc_00149971;  // 00149808 jz 0x00149971
    }
    Push(c, c.ecx);  // 0014980E push ecx
    W32(c.esp + 0x80u, c.esp);  // 0014980F mov [esp+0x80], esp
    c.eax = c.esp;  // 00149816 mov eax, esp
    c.ecx = c.esp + 0x80u;  // 00149818 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0014981F push ecx
    W32(c.eax, c.ebp);  // 00149820 mov [eax], ebp
    CallAt(c, 0x00197100, 0x00149827);  // 00149822 call 0x00197100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00149827 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00149829 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0014982E jnz 0x00149834
        c.esi = 0u;  // 00149830 xor esi, esi
        goto loc_00149854;  // 00149832 jmp 0x00149854
    }
    Push(c, c.ecx);  // 00149834 push ecx
    c.eax = c.esp;  // 00149835 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00149837 mov [esp+0x80], esp
    W32(c.eax, c.ebp);  // 0014983E mov [eax], ebp
    CallAt(c, 0x001970C0, 0x00149845);  // 00149840 call 0x001970C0
    c.esp = c.esp + 0x4u;  // 00149845 add esp, 0x04
    c.esi = c.eax;  // 00149848 mov esi, eax
    CallAt(c, R32(0x9223C4u), 0x00149850);  // 0014984A call [0x009223C4]
    c.esi = R32(c.esi);  // 00149850 mov esi, [esi]
    c.esi = c.esi + c.eax;  // 00149852 add esi, eax
loc_00149854:
    CallAt(c, R32(0x9223C4u), 0x0014985A);  // 00149854 call [0x009223C4]
    c.edx = 0u;  // 0014985A xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.esi)) ? 1u : 0u);  // 0014985E setl dl
    c.eax = c.edx;  // 00149861 mov eax, edx
    if (c.eax == c.edi) {  // 00149865 jnz 0x0014986F
        if (c.esi != c.edi) goto loc_00149971;  // 00149869 jnz 0x00149971
    }
    Push(c, c.ecx);  // 0014986F push ecx
    c.eax = c.esp;  // 00149870 mov eax, esp
    W32(c.eax, c.ebp);  // 00149872 mov [eax], ebp
    c.eax = c.esp + 0x80u;  // 00149874 lea eax, [esp+0x80]
    W32(c.esp + 0x3Cu, c.esp);  // 0014987B mov [esp+0x3C], esp
    Push(c, c.eax);  // 0014987F push eax
    SetLow8(c.ebx, 0x1u);  // 00149880 mov bl, 0x01
    CallAt(c, 0x00198210, 0x00149887);  // 00149882 call 0x00198210
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00149887 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00149889 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0014988E jz 0x001498D9
        LoadSS(c, 0, R32(0x922EACu));  // 00149890 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00149898 movss [esp+0x30], xmm0
        c.ecx = R32(c.esp + 0x30u);  // 0014989E mov ecx, [esp+0x30]
        Push(c, c.ecx);  // 001498A2 push ecx
        Push(c, c.ecx);  // 001498A3 push ecx
        c.eax = c.esp;  // 001498A4 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 001498A6 mov [esp+0x40], esp
        W32(c.eax, c.ebp);  // 001498AA mov [eax], ebp
        CallAt(c, 0x001981D0, 0x001498B1);  // 001498AC call 0x001981D0
        c.edx = R32(c.eax);  // 001498B1 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 001498B3 add esp, 0x04
        Push(c, c.edx);  // 001498B6 push edx
        Push(c, c.ecx);  // 001498B7 push ecx
        c.ecx = c.esp;  // 001498B8 mov ecx, esp
        W32(c.esp + 0x44u, c.esp);  // 001498BA mov [esp+0x44], esp
        Push(c, 0x832084u);  // 001498BE push 0x832084
        CallAt(c, 0x0011EB50, 0x001498C8);  // 001498C3 call 0x0011EB50
        Push(c, c.ecx);  // 001498C8 push ecx
        c.eax = c.esp;  // 001498C9 mov eax, esp
        W32(c.esp + 0x48u, c.esp);  // 001498CB mov [esp+0x48], esp
        W32(c.eax, c.ebp);  // 001498CF mov [eax], ebp
        CallAt(c, 0x001A7EC0, 0x001498D6);  // 001498D1 call 0x001A7EC0
        c.esp = c.esp + 0x10u;  // 001498D6 add esp, 0x10
    }
    Push(c, c.ecx);  // 001498D9 push ecx
    c.eax = c.esp;  // 001498DA mov eax, esp
    W32(c.eax, c.ebp);  // 001498DC mov [eax], ebp
    c.eax = c.esp + 0x17u;  // 001498DE lea eax, [esp+0x17]
    W32(c.esp + 0x3Cu, c.esp);  // 001498E2 mov [esp+0x3C], esp
    Push(c, c.eax);  // 001498E6 push eax
    CallAt(c, 0x00194D80, 0x001498EC);  // 001498E7 call 0x00194D80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001498EC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001498EE add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00149918;  // 001498F3 jz 0x00149918
    c.ecx = R32(c.esp + 0x14u);  // 001498F5 mov ecx, [esp+0x14]
    Push(c, c.ebp);  // 001498F9 push ebp
    Push(c, c.ecx);  // 001498FA push ecx
    CallAt(c, R32(0x922530u), 0x00149901);  // 001498FB call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00149901 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00149918;  // 00149906 jnz 0x00149918
    Push(c, 0x824C60u);  // 00149908 push 0x824C60
    c.ecx = c.esp + 0x20u;  // 0014990D lea ecx, [esp+0x20]
    CallAt(c, 0x0011DD20, 0x00149916);  // 00149911 call 0x0011DD20
    SetLow8(c.ebx, 0u);  // 00149916 xor bl, bl
loc_00149918:
    Push(c, c.ebp);  // 00149918 push ebp
    CallAt(c, R32(0x922B30u), 0x0014991F);  // 00149919 call [0x00922B30]
    c.esp = c.esp + 0x4u;  // 0014991F add esp, 0x04
    if (((c.eax & 0xFF) & 0x8u) == 0) goto loc_0014995B;  // 00149924 jz 0x0014995B
    c.edx = R32(c.esp + 0x14u);  // 00149926 mov edx, [esp+0x14]
    Push(c, c.ebp);  // 0014992A push ebp
    Push(c, c.edx);  // 0014992B push edx
    CallAt(c, R32(0x922530u), 0x00149932);  // 0014992C call [0x00922530]
    c.esp = c.esp + 0x8u;  // 00149932 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0014995B;  // 00149937 jnz 0x0014995B
    Push(c, 0x824C54u);  // 00149939 push 0x824C54
    c.ecx = c.esp + 0x20u;  // 0014993E lea ecx, [esp+0x20]
    CallAt(c, 0x0011DD20, 0x00149947);  // 00149942 call 0x0011DD20
    Push(c, 0x3F800000u);  // 00149947 push 0x3F800000
    SetLow8(c.ebx, 0u);  // 0014994C xor bl, bl
    CallAt(c, 0x0011E4F0, 0x00149953);  // 0014994E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00149953 add esp, 0x04
    goto loc_00149854;  // 00149956 jmp 0x00149854
loc_0014995B:
    if ((c.ebx & 0xFF) != 0) goto loc_00149971;  // 0014995D jnz 0x00149971
    Push(c, 0x3F800000u);  // 0014995F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00149969);  // 00149964 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00149969 add esp, 0x04
    goto loc_00149854;  // 0014996C jmp 0x00149854
loc_00149971:
    Push(c, c.ebp);  // 00149971 push ebp
    CallAt(c, R32(0x922540u), 0x00149978);  // 00149972 call [0x00922540]
    c.ecx = c.esp + 0x20u;  // 00149978 lea ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0014997C add esp, 0x04
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0014997F mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0014998C);  // 00149987 call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 0014998C mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 00149990 pop edi
    c.esi = Pop(c);  // 00149991 pop esi
    c.ebp = Pop(c);  // 00149992 pop ebp
    W32(c.fs_base, c.ecx);  // 00149993 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014999A pop ebx
    c.esp = c.esp + 0x68u;  // 0014999B add esp, 0x68
    return Ret(c);  // 0014999E ret
}

// BroScr_DeleteRiders (00149B90): (a vehicle) the drones on a vehicle deleted: its own list of riders walked, each one found in the level's list too, deleted and taken out of it, and at the end the vehicle's list emptied
void BroScr_DeleteRiders(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00149B90 push 0xFFFFFFFF
    Push(c, 0x36CB5Au);  // 00149B92 push 0x36CB5A
    c.eax = R32(c.fs_base);  // 00149B97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00149B9D push eax
    W32(c.fs_base, c.esp);  // 00149B9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 00149BA5 sub esp, 0x1C
    Push(c, c.ebx);  // 00149BA8 push ebx
    Push(c, c.ebp);  // 00149BA9 push ebp
    Push(c, c.esi);  // 00149BAA push esi
    Push(c, c.edi);  // 00149BAB push edi
    c.ebp = R32(0x922EC0u);  // 00149BAC mov ebp, [0x00922EC0]
    c.edi = 0u;  // 00149BB2 xor edi, edi
    c.ebx = 0u;  // 00149BB4 xor ebx, ebx
    W32(c.esp + 0x10u, c.ebx);  // 00149BB6 mov [esp+0x10], ebx
    W32(c.esp + 0x34u, c.edi);  // 00149BBA mov [esp+0x34], edi
    W32(c.esp + 0x10u, 0x1u);  // 00149BBE mov dword ptr [esp+0x10], 0x01
loc_00149BC6:
    c.eax = R32(c.esp + 0x3Cu);  // 00149BC6 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00149BCA push eax
    CallAt(c, 0x0011DB20, 0x00149BD0);  // 00149BCB call 0x0011DB20
    c.esi = c.eax;  // 00149BD0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00149BD2 add esp, 0x04
    if (c.esi == c.edi) {  // 00149BD7 jnz 0x00149BDE
        c.esi = 0x922E94u;  // 00149BD9 mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00149BDE push 0xE2A39A33
    c.ecx = c.esi;  // 00149BE3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00149BEA);  // 00149BE5 call 0x0011DB70
    if (c.eax == c.edi) {  // 00149BEC jnz 0x00149C15
        W32(c.esp + 0x14u, c.edi);  // 00149BEE mov [esp+0x14], edi
        W32(c.esp + 0x18u, c.edi);  // 00149BF2 mov [esp+0x18], edi
        W32(c.esp + 0x1Cu, c.edi);  // 00149BF6 mov [esp+0x1C], edi
        c.ecx = c.esp + 0x14u;  // 00149BFA lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 00149BFE push ecx
        Push(c, 0xE2A39A33u);  // 00149BFF push 0xE2A39A33
        c.ecx = c.esi;  // 00149C04 mov ecx, esi
        W8(c.esp + 0x3Cu, uint8_t(0x1u));  // 00149C06 mov byte ptr [esp+0x3C], 0x01
        CallAt(c, 0x0045CC80, 0x00149C10);  // 00149C0B call 0x0045CC80
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 00149C10 mov byte ptr [esp+0x34], 0x00
    }
    c.eax = R32(c.eax);  // 00149C15 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 00149C17 mov eax, [eax+0x08]
    c.edx = 0u;  // 00149C1A xor edx, edx
    SetLow8(c.edx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 00149C1E setl dl
    c.eax = c.edx;  // 00149C21 mov eax, edx
    if (c.eax == c.edi) goto loc_00149DF5;  // 00149C25 jz 0x00149DF5
    c.eax = R32(c.esp + 0x3Cu);  // 00149C2B mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00149C2F push eax
    CallAt(c, 0x0011DB20, 0x00149C35);  // 00149C30 call 0x0011DB20
    c.esi = c.eax;  // 00149C35 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00149C37 add esp, 0x04
    if (c.esi == c.edi) {  // 00149C3C jnz 0x00149C43
        c.esi = 0x922E94u;  // 00149C3E mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00149C43 push 0xE2A39A33
    c.ecx = c.esi;  // 00149C48 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00149C4F);  // 00149C4A call 0x0011DB70
    if (c.eax == c.edi) {  // 00149C51 jnz 0x00149C80
        W32(c.esp + 0x20u, c.edi);  // 00149C53 mov [esp+0x20], edi
        W32(c.esp + 0x24u, c.edi);  // 00149C57 mov [esp+0x24], edi
        W32(c.esp + 0x28u, c.edi);  // 00149C5B mov [esp+0x28], edi
        c.ecx = c.esp + 0x20u;  // 00149C5F lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 00149C63 push ecx
        Push(c, 0xE2A39A33u);  // 00149C64 push 0xE2A39A33
        c.ecx = c.esi;  // 00149C69 mov ecx, esi
        W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00149C6B mov byte ptr [esp+0x3C], 0x02
        CallAt(c, 0x0045CC80, 0x00149C75);  // 00149C70 call 0x0045CC80
        W8(c.esp + 0x34u, uint8_t(0x0u));  // 00149C75 mov byte ptr [esp+0x34], 0x00
        // 00149C7A lea ebx, [ebx] (filler)
    }
    c.edi = R32(c.eax);  // 00149C80 mov edi, [eax]
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 00149C85 jb 0x00149C97
        c.eax = R32(c.esp + 0x10u);  // 00149C87 mov eax, [esp+0x10]
        c.edx = c.eax + 0x3u;  // 00149C8B lea edx, [eax+0x03]
        Push(c, c.edx);  // 00149C8E push edx
        Push(c, c.eax);  // 00149C8F push eax
        c.ecx = c.edi;  // 00149C90 mov ecx, edi
        CallAt(c, 0x00015A90, 0x00149C97);  // 00149C92 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00149C97 mov eax, [edi]
    c.esi = c.ebx * 4;  // 00149C99 lea esi, [ebx*4]
    c.eax = c.eax + c.esi;  // 00149CA0 add eax, esi
    c.eax = R32(c.eax);  // 00149CA2 mov eax, [eax]
    Push(c, c.eax);  // 00149CA4 push eax
    CallAt(c, R32(0x922214u), 0x00149CAB);  // 00149CA5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00149CAB add esp, 0x04
    if (c.eax != 0) {  // 00149CB0 jz 0x00149D22
        c.edx = R32(c.esp + 0x3Cu);  // 00149CB2 mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 00149CB6 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00149CBA push ecx
        Push(c, c.edx);  // 00149CBB push edx
        CallAt(c, 0x0011DB20, 0x00149CC1);  // 00149CBC call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00149CC1 add esp, 0x04
        if (c.eax == 0) {  // 00149CC6 jnz 0x00149CCD
            c.eax = 0x922E94u;  // 00149CC8 mov eax, 0x922E94
        }
        Push(c, 0xE2A39A33u);  // 00149CCD push 0xE2A39A33
        c.ecx = c.eax;  // 00149CD2 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00149CD9);  // 00149CD4 call 0x0045CD50
        c.edi = c.eax;  // 00149CD9 mov edi, eax
        if (c.ebx >= R32(c.edi + 0x8u)) {  // 00149CDE jb 0x00149CF0
            c.eax = R32(c.esp + 0x14u);  // 00149CE0 mov eax, [esp+0x14]
            c.ecx = c.eax + 0x3u;  // 00149CE4 lea ecx, [eax+0x03]
            Push(c, c.ecx);  // 00149CE7 push ecx
            Push(c, c.eax);  // 00149CE8 push eax
            c.ecx = c.edi;  // 00149CE9 mov ecx, edi
            CallAt(c, 0x00015A90, 0x00149CF0);  // 00149CEB call 0x00015A90
        }
        c.eax = R32(c.edi);  // 00149CF0 mov eax, [edi]
        c.edx = R32(c.eax + c.esi * 1);  // 00149CF2 mov edx, [eax+esi*1]
        c.eax = c.eax + c.esi;  // 00149CF5 add eax, esi
        Push(c, c.edx);  // 00149CF7 push edx
        CallAt(c, 0x0011DB20, 0x00149CFD);  // 00149CF8 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00149CFD add esp, 0x04
        if (c.eax == 0) {  // 00149D02 jnz 0x00149D09
            c.eax = 0x922E94u;  // 00149D04 mov eax, 0x922E94
        }
        Push(c, 0xD91E5C5Bu);  // 00149D09 push 0xD91E5C5B
        c.ecx = c.eax;  // 00149D0E mov ecx, eax
        CallAt(c, 0x00458DA0, 0x00149D15);  // 00149D10 call 0x00458DA0
        Push(c, c.eax);  // 00149D15 push eax
        CallAt(c, 0x0011D820, 0x00149D1B);  // 00149D16 call 0x0011D820
        c.esp = c.esp + 0x8u;  // 00149D1B add esp, 0x08
        if ((c.eax & 0xFF) != 0) goto loc_00149D33;  // 00149D20 jnz 0x00149D33
    }
    c.eax = R32(c.esp + 0x10u);  // 00149D22 mov eax, [esp+0x10]
    c.ebx = c.ebx + 1u;  // 00149D26 inc ebx
    c.eax = c.eax + 1u;  // 00149D27 inc eax
    W32(c.esp + 0x10u, c.eax);  // 00149D28 mov [esp+0x10], eax
    c.edi = 0u;  // 00149D2C xor edi, edi
    goto loc_00149BC6;  // 00149D2E jmp 0x00149BC6
loc_00149D33:
    c.eax = R32(0x922EE0u);  // 00149D33 mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x4F4u);  // 00149D38 mov eax, [eax+0x4F4]
    c.ecx = 0u;  // 00149D3E xor ecx, ecx
    c.ebp = 0u;  // 00149D40 xor ebp, ebp
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 00149D44 setnle cl
    W32(c.esp + 0x10u, c.ebx);  // 00149D47 mov [esp+0x10], ebx
    c.eax = c.ecx;  // 00149D4B mov eax, ecx
    if (c.eax == 0) goto loc_00149DF1;  // 00149D4F jz 0x00149DF1
    c.ebx = c.ebx << 2u;  // 00149D55 shl ebx, 0x02
    goto loc_00149D60;  // 00149D58 jmp 0x00149D60
loc_00149D60:
    c.edx = R32(c.esp + 0x3Cu);  // 00149D60 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00149D64 push edx
    CallAt(c, 0x0011DB20, 0x00149D6A);  // 00149D65 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00149D6A add esp, 0x04
    if (c.eax == 0) {  // 00149D6F jnz 0x00149D76
        c.eax = 0x922E94u;  // 00149D71 mov eax, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00149D76 push 0xE2A39A33
    c.ecx = c.eax;  // 00149D7B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00149D82);  // 00149D7D call 0x0045CD50
    c.esi = c.eax;  // 00149D82 mov esi, eax
    c.eax = R32(c.esp + 0x10u);  // 00149D84 mov eax, [esp+0x10]
    if (c.eax >= R32(c.esi + 0x8u)) {  // 00149D8B jb 0x00149D9A
        c.ecx = c.eax + 0x4u;  // 00149D8D lea ecx, [eax+0x04]
        Push(c, c.ecx);  // 00149D90 push ecx
        c.eax = c.eax + 1u;  // 00149D91 inc eax
        Push(c, c.eax);  // 00149D92 push eax
        c.ecx = c.esi;  // 00149D93 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00149D9A);  // 00149D95 call 0x00015A90
    }
    c.edi = R32(0x922EE0u);  // 00149D9A mov edi, [0x00922EE0]
    c.esi = R32(c.esi);  // 00149DA0 mov esi, [esi]
    c.eax = R32(c.edi + 0x4F4u);  // 00149DA2 mov eax, [edi+0x4F4]
    c.edi = c.edi + 0x4ECu;  // 00149DA8 add edi, 0x4EC
    c.esi = c.esi + c.ebx;  // 00149DAE add esi, ebx
    if (c.ebp >= c.eax) {  // 00149DB2 jb 0x00149DC3
        c.eax = c.ebp + 0x1u;  // 00149DB4 lea eax, [ebp+0x01]
        c.ecx = c.eax + 0x3u;  // 00149DB7 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00149DBA push ecx
        Push(c, c.eax);  // 00149DBB push eax
        c.ecx = c.edi;  // 00149DBC mov ecx, edi
        CallAt(c, 0x00015A90, 0x00149DC3);  // 00149DBE call 0x00015A90
    }
    c.edx = R32(c.edi);  // 00149DC3 mov edx, [edi]
    c.ecx = R32(c.esi);  // 00149DC5 mov ecx, [esi]
    c.eax = c.edx + c.ebp * 4;  // 00149DC7 lea eax, [edx+ebp*4]
    c.eax = R32(c.eax);  // 00149DCA mov eax, [eax]
    if (c.eax != c.ecx) {  // 00149DCE jz 0x00149DED
        c.eax = R32(0x922EE0u);  // 00149DD0 mov eax, [0x00922EE0]
        c.eax = R32(c.eax + 0x4F4u);  // 00149DD5 mov eax, [eax+0x4F4]
        c.ecx = 0u;  // 00149DDB xor ecx, ecx
        c.ebp = c.ebp + 1u;  // 00149DDD inc ebp
        SetLow8(c.ecx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 00149DE0 setl cl
        c.eax = c.ecx;  // 00149DE3 mov eax, ecx
        if (c.eax != 0) goto loc_00149D60;  // 00149DE7 jnz 0x00149D60
    }
    c.ebx = R32(c.esp + 0x10u);  // 00149DED mov ebx, [esp+0x10]
loc_00149DF1:
    c.edi = 0u;  // 00149DF1 xor edi, edi
    goto loc_00149DF9;  // 00149DF3 jmp 0x00149DF9
loc_00149DF5:
    W32(c.esp + 0x10u, c.ebx);  // 00149DF5 mov [esp+0x10], ebx
loc_00149DF9:
    c.edx = R32(c.esp + 0x3Cu);  // 00149DF9 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00149DFD push edx
    CallAt(c, 0x0011DB20, 0x00149E03);  // 00149DFE call 0x0011DB20
    c.esi = c.eax;  // 00149E03 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00149E05 add esp, 0x04
    if (c.esi == c.edi) {  // 00149E0A jnz 0x00149E11
        c.esi = 0x922E94u;  // 00149E0C mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00149E11 push 0xE2A39A33
    c.ecx = c.esi;  // 00149E16 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00149E1D);  // 00149E18 call 0x0011DB70
    if (c.eax != c.edi) goto loc_00149E50;  // 00149E1F jnz 0x00149E50
    W32(c.esp + 0x20u, c.edi);  // 00149E21 mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 00149E25 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 00149E29 mov [esp+0x28], edi
    c.eax = c.esp + 0x20u;  // 00149E2D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00149E31 push eax
    Push(c, 0xE2A39A33u);  // 00149E32 push 0xE2A39A33
    c.ecx = c.esi;  // 00149E37 mov ecx, esi
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00149E39 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0045CC80, 0x00149E43);  // 00149E3E call 0x0045CC80
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00149E43 mov byte ptr [esp+0x34], 0x00
    goto loc_00149E50;  // 00149E48 jmp 0x00149E50
loc_00149E50:
    c.eax = R32(c.eax);  // 00149E50 mov eax, [eax]
    if (c.ebx == R32(c.eax + 0x8u)) goto loc_00149F32;  // 00149E55 jz 0x00149F32
    if (c.ebp == R32(0x922EC0u)) goto loc_00149ED8;  // 00149E61 jz 0x00149ED8
    c.eax = R32(0x922EE0u);  // 00149E63 mov eax, [0x00922EE0]
    if (c.ebp == R32(c.eax + 0x4F4u)) goto loc_00149ED8;  // 00149E6E jz 0x00149ED8
    c.esi = c.eax + 0x4ECu;  // 00149E70 lea esi, [eax+0x4EC]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 00149E79 jb 0x00149E8A
        c.edx = c.ebp + 0x4u;  // 00149E7B lea edx, [ebp+0x04]
        Push(c, c.edx);  // 00149E7E push edx
        c.eax = c.ebp + 0x1u;  // 00149E7F lea eax, [ebp+0x01]
        Push(c, c.eax);  // 00149E82 push eax
        c.ecx = c.esi;  // 00149E83 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00149E8A);  // 00149E85 call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 00149E8A mov ecx, [esi]
    c.eax = c.ecx + c.ebp * 4;  // 00149E8C lea eax, [ecx+ebp*4]
    c.eax = R32(c.eax);  // 00149E8F mov eax, [eax]
    Push(c, c.eax);  // 00149E91 push eax
    CallAt(c, R32(0x922540u), 0x00149E98);  // 00149E92 call [0x00922540]
    c.ecx = R32(0x922EE0u);  // 00149E98 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x4F4u);  // 00149E9E mov edx, [ecx+0x4F4]
    c.ecx = c.ecx + 0x4ECu;  // 00149EA4 add ecx, 0x4EC
    c.esp = c.esp + 0x4u;  // 00149EAA add esp, 0x04
    ua = c.ebp; ub = c.edx;
    c.esi = c.ebp;  // 00149EAF mov esi, ebp
    if (ua >= ub) goto loc_00149ED8;  // 00149EB1 jnb 0x00149ED8
    c.eax = R32(c.ecx);  // 00149EB3 mov eax, [ecx]
    c.edx = c.eax + c.edx * 4;  // 00149EB5 lea edx, [eax+edx*4]
    if (c.eax == c.edx) goto loc_00149ED8;  // 00149EBA jz 0x00149ED8
    // 00149EBC lea esp, [esp] (filler)
loc_00149EC0:
    if (c.esi != c.edi) {  // 00149EC2 jz 0x00149ECE
        c.eax = c.eax + 0x4u;  // 00149EC4 add eax, 0x04
        c.esi = c.esi - 1u;  // 00149EC7 dec esi
        if (c.eax != c.edx) goto loc_00149EC0;  // 00149ECA jnz 0x00149EC0
        goto loc_00149ED8;  // 00149ECC jmp 0x00149ED8
    }
    if (c.eax == c.edx) goto loc_00149ED8;  // 00149ED0 jz 0x00149ED8
    Push(c, c.eax);  // 00149ED2 push eax
    CallAt(c, 0x004AFB70, 0x00149ED8);  // 00149ED3 call 0x004AFB70
loc_00149ED8:
    if (c.ebx == R32(0x922EC0u)) goto loc_00149F32;  // 00149EDE jz 0x00149F32
    if (c.ebx == c.edi) goto loc_00149F32;  // 00149EE2 jz 0x00149F32
    c.edx = R32(c.esp + 0x3Cu);  // 00149EE4 mov edx, [esp+0x3C]
    Push(c, c.edx);  // 00149EE8 push edx
    CallAt(c, 0x0011DB20, 0x00149EEE);  // 00149EE9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00149EEE add esp, 0x04
    if (c.eax == c.edi) {  // 00149EF3 jnz 0x00149EFA
        c.eax = 0x922E94u;  // 00149EF5 mov eax, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 00149EFA push 0xE2A39A33
    c.ecx = c.eax;  // 00149EFF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00149F06);  // 00149F01 call 0x0045CD50
    c.edi = R32(c.eax + 0x8u);  // 00149F06 mov edi, [eax+0x08]
    ua = c.ebx; ub = c.edi;
    c.esi = c.ebx;  // 00149F0B mov esi, ebx
    if (ua >= ub) goto loc_00149F32;  // 00149F0D jnb 0x00149F32
    c.edx = R32(c.eax);  // 00149F0F mov edx, [eax]
    c.edi = c.edx + c.edi * 4;  // 00149F11 lea edi, [edx+edi*4]
    if (c.edx == c.edi) goto loc_00149F32;  // 00149F16 jz 0x00149F32
loc_00149F18:
    if (c.esi != 0) {  // 00149F1A jz 0x00149F26
        c.edx = c.edx + 0x4u;  // 00149F1C add edx, 0x04
        c.esi = c.esi - 1u;  // 00149F1F dec esi
        if (c.edx != c.edi) goto loc_00149F18;  // 00149F22 jnz 0x00149F18
        goto loc_00149F32;  // 00149F24 jmp 0x00149F32
    }
    if (c.edx == c.edi) goto loc_00149F32;  // 00149F28 jz 0x00149F32
    Push(c, c.edx);  // 00149F2A push edx
    c.ecx = c.eax;  // 00149F2B mov ecx, eax
    CallAt(c, 0x004AFB70, 0x00149F32);  // 00149F2D call 0x004AFB70
loc_00149F32:
    c.ecx = c.esp + 0x40u;  // 00149F32 lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00149F36 mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00149F43);  // 00149F3E call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00149F43 mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00149F47 pop edi
    c.esi = Pop(c);  // 00149F48 pop esi
    c.ebp = Pop(c);  // 00149F49 pop ebp
    W32(c.fs_base, c.ecx);  // 00149F4A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00149F51 pop ebx
    c.esp = c.esp + 0x28u;  // 00149F52 add esp, 0x28
    return Ret(c);  // 00149F55 ret
}

// BroScr_StukaDropBombs (0014AAA0): (a Stuka) a Stuka's bombs hung on it: script_model entities with the model stuka_bomb made on some levels, put at tag_bombleft, tag_bombright and tag_bombmid of the Stuka's models (stuka, stuka_flying, stuka_prologue) or at its own place, and linked to it
void BroScr_StukaDropBombs(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0014AAA0 push 0xFFFFFFFF
    Push(c, 0x36CC6Du);  // 0014AAA2 push 0x36CC6D
    c.eax = R32(c.fs_base);  // 0014AAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014AAAD push eax
    W32(c.fs_base, c.esp);  // 0014AAAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x138u;  // 0014AAB5 sub esp, 0x138
    Push(c, c.ebx);  // 0014AABB push ebx
    Push(c, c.ebp);  // 0014AABC push ebp
    Push(c, c.esi);  // 0014AABD push esi
    c.ebx = 0u;  // 0014AABE xor ebx, ebx
    Push(c, c.edi);  // 0014AAC0 push edi
    W32(c.esp + 0x14u, c.ebx);  // 0014AAC1 mov [esp+0x14], ebx
    c.esi = R32(c.esp + 0x158u);  // 0014AAC5 mov esi, [esp+0x158]
    Push(c, c.esi);  // 0014AACC push esi
    W32(c.esp + 0x154u, c.ebx);  // 0014AACD mov [esp+0x154], ebx
    CallAt(c, 0x0011DB20, 0x0014AAD9);  // 0014AAD4 call 0x0011DB20
    c.edi = c.eax;  // 0014AAD9 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0014AADB add esp, 0x04
    if (c.edi == c.ebx) {  // 0014AAE0 jnz 0x0014AAE7
        c.edi = 0x922E94u;  // 0014AAE2 mov edi, 0x922E94
    }
    Push(c, 0x380A75C4u);  // 0014AAE7 push 0x380A75C4
    c.ecx = c.edi;  // 0014AAEC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014AAF3);  // 0014AAEE call 0x0011DB70
    if (c.eax == c.ebx) {  // 0014AAF5 jnz 0x0014AB09
        c.eax = R32(0x922EC0u);  // 0014AAF7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014AAFC push eax
        Push(c, 0x380A75C4u);  // 0014AAFD push 0x380A75C4
        c.ecx = c.edi;  // 0014AB02 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0014AB09);  // 0014AB04 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x15Cu);  // 0014AB09 mov ecx, [esp+0x15C]
    Push(c, c.esi);  // 0014AB10 push esi
    W32(c.eax, c.ecx);  // 0014AB11 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0014AB18);  // 0014AB13 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014AB18 add esp, 0x04
    if (c.eax == c.ebx) {  // 0014AB1D jnz 0x0014AB24
        c.eax = 0x922E94u;  // 0014AB1F mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014AB24 push 0x30B1C2
    c.ecx = c.eax;  // 0014AB29 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014AB30);  // 0014AB2B call 0x0045CD50
    Push(c, c.ebx);  // 0014AB30 push ebx
    Push(c, c.ebx);  // 0014AB31 push ebx
    c.ecx = c.eax;  // 0014AB32 mov ecx, eax
    CallAt(c, 0x00015A90, 0x0014AB39);  // 0014AB34 call 0x00015A90
    Push(c, c.ebx);  // 0014AB39 push ebx
    c.ecx = c.esp + 0x94u;  // 0014AB3A lea ecx, [esp+0x94]
    CallAt(c, 0x0011D5D0, 0x0014AB46);  // 0014AB41 call 0x0011D5D0
    c.eax = R32(0x922EE0u);  // 0014AB46 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x358u);  // 0014AB4B mov ecx, [eax+0x358]
    c.edx = R32(0x922EC0u);  // 0014AB51 mov edx, [0x00922EC0]
    c.eax = c.eax + 0x358u;  // 0014AB57 add eax, 0x358
    ua = c.ecx; ub = c.ebx;
    W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014AB5E mov byte ptr [esp+0x150], 0x01
    W32(c.esp + 0x18u, c.edx);  // 0014AB66 mov [esp+0x18], edx
    W32(c.esp + 0x1Cu, c.ebx);  // 0014AB6A mov [esp+0x1C], ebx
    if (ua != ub) {  // 0014AB6E jz 0x0014AB7E
        Push(c, c.eax);  // 0014AB70 push eax
        CallAt(c, R32(0x922494u), 0x0014AB77);  // 0014AB71 call [0x00922494]
        c.esp = c.esp + 0x4u;  // 0014AB77 add esp, 0x04
        W32(c.esp + 0x1Cu, c.eax);  // 0014AB7A mov [esp+0x1C], eax
    }
    c.edi = 0u;  // 0014AB7E xor edi, edi
loc_0014AB80:
    Push(c, c.esi);  // 0014AB80 push esi
    CallAt(c, 0x0011DB20, 0x0014AB86);  // 0014AB81 call 0x0011DB20
    c.ebp = c.eax;  // 0014AB86 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0014AB88 add esp, 0x04
    if (c.ebp == c.ebx) {  // 0014AB8D jnz 0x0014AB94
        c.ebp = 0x922E94u;  // 0014AB8F mov ebp, 0x922E94
    }
    Push(c, 0x380A75C4u);  // 0014AB94 push 0x380A75C4
    c.ecx = c.ebp;  // 0014AB99 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0014ABA0);  // 0014AB9B call 0x0011DB70
    if (c.eax == c.ebx) {  // 0014ABA2 jnz 0x0014ABB6
        c.eax = R32(0x922EC0u);  // 0014ABA4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014ABA9 push eax
        Push(c, 0x380A75C4u);  // 0014ABAA push 0x380A75C4
        c.ecx = c.ebp;  // 0014ABAF mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0014ABB6);  // 0014ABB1 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0014ABB6 mov eax, [eax]
    c.ecx = 0u;  // 0014ABB8 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0014ABBC setl cl
    c.eax = c.ecx;  // 0014ABBF mov eax, ecx
    if (c.eax == c.ebx) goto loc_0014B72E;  // 0014ABC3 jz 0x0014B72E
    Push(c, 0x83AB98u);  // 0014ABC9 push 0x83AB98
    c.ecx = c.esp + 0x30u;  // 0014ABCE lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0014ABD7);  // 0014ABD2 call 0x0011EB50
    c.edx = c.esp + 0x124u;  // 0014ABD7 lea edx, [esp+0x124]
    Push(c, c.esi);  // 0014ABDE push esi
    Push(c, c.edx);  // 0014ABDF push edx
    W8(c.esp + 0x158u, uint8_t(0x2u));  // 0014ABE0 mov byte ptr [esp+0x158], 0x02
    CallAt(c, R32(0x922B20u), 0x0014ABEE);  // 0014ABE8 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014ABEE mov ecx, [eax]
    W32(c.esp + 0xC0u, c.ecx);  // 0014ABF0 mov [esp+0xC0], ecx
    c.edx = R32(c.eax + 0x4u);  // 0014ABF7 mov edx, [eax+0x04]
    W32(c.esp + 0xC4u, c.edx);  // 0014ABFA mov [esp+0xC4], edx
    c.eax = R32(c.eax + 0x8u);  // 0014AC01 mov eax, [eax+0x08]
    Push(c, c.ebx);  // 0014AC04 push ebx
    c.ecx = c.esp + 0xC4u;  // 0014AC05 lea ecx, [esp+0xC4]
    Push(c, c.ecx);  // 0014AC0C push ecx
    c.edx = c.esp + 0x3Cu;  // 0014AC0D lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0014AC11 push edx
    W32(c.esp + 0xD4u, c.eax);  // 0014AC12 mov [esp+0xD4], eax
    CallAt(c, R32(0x9222F0u), 0x0014AC1F);  // 0014AC19 call [0x009222F0]
    Push(c, c.esi);  // 0014AC1F push esi
    W32(c.esp + 0xA4u, c.eax);  // 0014AC20 mov [esp+0xA4], eax
    CallAt(c, 0x0011DB20, 0x0014AC2C);  // 0014AC27 call 0x0011DB20
    c.ebp = c.eax;  // 0014AC2C mov ebp, eax
    c.esp = c.esp + 0x18u;  // 0014AC2E add esp, 0x18
    if (c.ebp == c.ebx) {  // 0014AC33 jnz 0x0014AC3A
        c.ebp = 0x922E94u;  // 0014AC35 mov ebp, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014AC3A push 0x30B1C2
    c.ecx = c.ebp;  // 0014AC3F mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0014AC46);  // 0014AC41 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0014AC48 jnz 0x0014AC83
        W32(c.esp + 0xA0u, c.ebx);  // 0014AC4A mov [esp+0xA0], ebx
        W32(c.esp + 0xA4u, c.ebx);  // 0014AC51 mov [esp+0xA4], ebx
        W32(c.esp + 0xA8u, c.ebx);  // 0014AC58 mov [esp+0xA8], ebx
        c.eax = c.esp + 0xA0u;  // 0014AC5F lea eax, [esp+0xA0]
        Push(c, c.eax);  // 0014AC66 push eax
        Push(c, 0x30B1C2u);  // 0014AC67 push 0x30B1C2
        c.ecx = c.ebp;  // 0014AC6C mov ecx, ebp
        W8(c.esp + 0x158u, uint8_t(0x3u));  // 0014AC6E mov byte ptr [esp+0x158], 0x03
        CallAt(c, 0x0045CC80, 0x0014AC7B);  // 0014AC76 call 0x0045CC80
        W8(c.esp + 0x150u, uint8_t(0x2u));  // 0014AC7B mov byte ptr [esp+0x150], 0x02
    }
    c.ebp = R32(c.eax);  // 0014AC83 mov ebp, [eax]
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014AC88 jb 0x0014AC99
        c.ecx = c.edi + 0x4u;  // 0014AC8A lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0014AC8D push ecx
        c.edx = c.edi + 0x1u;  // 0014AC8E lea edx, [edi+0x01]
        Push(c, c.edx);  // 0014AC91 push edx
        c.ecx = c.ebp;  // 0014AC92 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014AC99);  // 0014AC94 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014AC99 mov eax, [ebp]
    c.ecx = R32(c.esp + 0x8Cu);  // 0014AC9C mov ecx, [esp+0x8C]
    c.ebx = c.edi * 4;  // 0014ACA3 lea ebx, [edi*4]
    c.eax = c.eax + c.ebx;  // 0014ACAA add eax, ebx
    W32(c.eax, c.ecx);  // 0014ACAC mov [eax], ecx
    c.ecx = c.esp + 0x2Cu;  // 0014ACAE lea ecx, [esp+0x2C]
    W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014ACB2 mov byte ptr [esp+0x150], 0x01
    CallAt(c, 0x0011D640, 0x0014ACBF);  // 0014ACBA call 0x0011D640
    c.eax = R32(c.esp + 0x160u);  // 0014ACBF mov eax, [esp+0x160]
    c.edx = R32(0x922EE0u);  // 0014ACC6 mov edx, [0x00922EE0]
    ua = c.eax;
    c.eax = R32(c.edx + 0x358u);  // 0014ACCE mov eax, [edx+0x358]
    if (ua == 0) {  // 0014ACD4 jnz 0x0014ADCC
        ua = c.eax;
        Push(c, 0x7F766Cu);  // 0014ACDC push 0x7F766C
        if (ua != 0) {  // 0014ACE1 jz 0x0014AD59
            c.ecx = c.esp + 0x38u;  // 0014ACE3 lea ecx, [esp+0x38]
            CallAt(c, 0x0011EB50, 0x0014ACEC);  // 0014ACE7 call 0x0011EB50
            Push(c, c.esi);  // 0014ACEC push esi
            W8(c.esp + 0x154u, uint8_t(0x4u));  // 0014ACED mov byte ptr [esp+0x154], 0x04
            CallAt(c, 0x0011DB20, 0x0014ACFA);  // 0014ACF5 call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 0014ACFA add esp, 0x04
            if (c.eax == 0) {  // 0014ACFF jnz 0x0014AD06
                c.eax = 0x922E94u;  // 0014AD01 mov eax, 0x922E94
            }
            Push(c, 0x30B1C2u);  // 0014AD06 push 0x30B1C2
            c.ecx = c.eax;  // 0014AD0B mov ecx, eax
            CallAt(c, 0x0045CD50, 0x0014AD12);  // 0014AD0D call 0x0045CD50
            c.ebp = c.eax;  // 0014AD12 mov ebp, eax
            if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014AD17 jb 0x0014AD28
                c.eax = c.edi + 0x4u;  // 0014AD19 lea eax, [edi+0x04]
                Push(c, c.eax);  // 0014AD1C push eax
                c.ecx = c.edi + 0x1u;  // 0014AD1D lea ecx, [edi+0x01]
                Push(c, c.ecx);  // 0014AD20 push ecx
                c.ecx = c.ebp;  // 0014AD21 mov ecx, ebp
                CallAt(c, 0x00015A90, 0x0014AD28);  // 0014AD23 call 0x00015A90
            }
            c.eax = R32(c.ebp);  // 0014AD28 mov eax, [ebp]
            c.edx = R32(c.esp + 0x1Cu);  // 0014AD2B mov edx, [esp+0x1C]
            Push(c, c.edx);  // 0014AD2F push edx
            c.eax = c.eax + c.ebx;  // 0014AD30 add eax, ebx
            c.eax = R32(c.eax);  // 0014AD32 mov eax, [eax]
            c.ecx = c.esp + 0x38u;  // 0014AD34 lea ecx, [esp+0x38]
            Push(c, c.ecx);  // 0014AD38 push ecx
            Push(c, c.eax);  // 0014AD39 push eax
            CallAt(c, R32(0x922548u), 0x0014AD40);  // 0014AD3A call [0x00922548]
            c.esp = c.esp + 0xCu;  // 0014AD40 add esp, 0x0C
            c.ecx = c.esp + 0x34u;  // 0014AD43 lea ecx, [esp+0x34]
            W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014AD47 mov byte ptr [esp+0x150], 0x01
            CallAt(c, 0x0011D640, 0x0014AD54);  // 0014AD4F call 0x0011D640
            goto loc_0014AE59;  // 0014AD54 jmp 0x0014AE59
        }
        c.ecx = c.esp + 0x24u;  // 0014AD59 lea ecx, [esp+0x24]
        CallAt(c, 0x0011EB50, 0x0014AD62);  // 0014AD5D call 0x0011EB50
        Push(c, c.esi);  // 0014AD62 push esi
        W8(c.esp + 0x154u, uint8_t(0x5u));  // 0014AD63 mov byte ptr [esp+0x154], 0x05
        CallAt(c, 0x0011DB20, 0x0014AD70);  // 0014AD6B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0014AD70 add esp, 0x04
        if (c.eax == 0) {  // 0014AD75 jnz 0x0014AD7C
            c.eax = 0x922E94u;  // 0014AD77 mov eax, 0x922E94
        }
        Push(c, 0x30B1C2u);  // 0014AD7C push 0x30B1C2
        c.ecx = c.eax;  // 0014AD81 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0014AD88);  // 0014AD83 call 0x0045CD50
        c.ebp = c.eax;  // 0014AD88 mov ebp, eax
        if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014AD8D jb 0x0014AD9E
            c.edx = c.edi + 0x4u;  // 0014AD8F lea edx, [edi+0x04]
            Push(c, c.edx);  // 0014AD92 push edx
            c.eax = c.edi + 0x1u;  // 0014AD93 lea eax, [edi+0x01]
            Push(c, c.eax);  // 0014AD96 push eax
            c.ecx = c.ebp;  // 0014AD97 mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0014AD9E);  // 0014AD99 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0014AD9E mov eax, [ebp]
        c.eax = c.eax + c.ebx;  // 0014ADA1 add eax, ebx
        c.eax = R32(c.eax);  // 0014ADA3 mov eax, [eax]
        Push(c, 0x0u);  // 0014ADA5 push 0x00
        c.ecx = c.esp + 0x24u;  // 0014ADA7 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 0014ADAB push ecx
        Push(c, c.eax);  // 0014ADAC push eax
        CallAt(c, R32(0x922548u), 0x0014ADB3);  // 0014ADAD call [0x00922548]
        c.esp = c.esp + 0xCu;  // 0014ADB3 add esp, 0x0C
        c.ecx = c.esp + 0x20u;  // 0014ADB6 lea ecx, [esp+0x20]
        W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014ADBA mov byte ptr [esp+0x150], 0x01
        CallAt(c, 0x0011D640, 0x0014ADC7);  // 0014ADC2 call 0x0011D640
        goto loc_0014AE59;  // 0014ADC7 jmp 0x0014AE59
    }
    ua = c.eax;
    Push(c, c.esi);  // 0014ADCE push esi
    if (ua != 0) {  // 0014ADCF jz 0x0014AE0B
        CallAt(c, 0x0011DB20, 0x0014ADD6);  // 0014ADD1 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0014ADD6 add esp, 0x04
        if (c.eax == 0) {  // 0014ADDB jnz 0x0014ADE2
            c.eax = 0x922E94u;  // 0014ADDD mov eax, 0x922E94
        }
        Push(c, 0x30B1C2u);  // 0014ADE2 push 0x30B1C2
        c.ecx = c.eax;  // 0014ADE7 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0014ADEE);  // 0014ADE9 call 0x0045CD50
        c.ebp = c.eax;  // 0014ADEE mov ebp, eax
        if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014ADF3 jb 0x0014AE04
            c.eax = c.edi + 0x4u;  // 0014ADF5 lea eax, [edi+0x04]
            Push(c, c.eax);  // 0014ADF8 push eax
            c.ecx = c.edi + 0x1u;  // 0014ADF9 lea ecx, [edi+0x01]
            Push(c, c.ecx);  // 0014ADFC push ecx
            c.ecx = c.ebp;  // 0014ADFD mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0014AE04);  // 0014ADFF call 0x00015A90
        }
        c.edx = R32(c.esp + 0x1Cu);  // 0014AE04 mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0014AE08 push edx
        goto loc_0014AE40;  // 0014AE09 jmp 0x0014AE40
    }
    CallAt(c, 0x0011DB20, 0x0014AE10);  // 0014AE0B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014AE10 add esp, 0x04
    if (c.eax == 0) {  // 0014AE15 jnz 0x0014AE1C
        c.eax = 0x922E94u;  // 0014AE17 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014AE1C push 0x30B1C2
    c.ecx = c.eax;  // 0014AE21 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014AE28);  // 0014AE23 call 0x0045CD50
    c.ebp = c.eax;  // 0014AE28 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014AE2D jb 0x0014AE3E
        c.edx = c.edi + 0x4u;  // 0014AE2F lea edx, [edi+0x04]
        Push(c, c.edx);  // 0014AE32 push edx
        c.eax = c.edi + 0x1u;  // 0014AE33 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0014AE36 push eax
        c.ecx = c.ebp;  // 0014AE37 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014AE3E);  // 0014AE39 call 0x00015A90
    }
    Push(c, 0x0u);  // 0014AE3E push 0x00
loc_0014AE40:
    c.eax = R32(c.ebp);  // 0014AE40 mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 0014AE43 add eax, ebx
    c.eax = R32(c.eax);  // 0014AE45 mov eax, [eax]
    c.ecx = c.esp + 0x164u;  // 0014AE47 lea ecx, [esp+0x164]
    Push(c, c.ecx);  // 0014AE4E push ecx
    Push(c, c.eax);  // 0014AE4F push eax
    CallAt(c, R32(0x922548u), 0x0014AE56);  // 0014AE50 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0014AE56 add esp, 0x0C
loc_0014AE59:
    Push(c, c.esi);  // 0014AE59 push esi
    CallAt(c, 0x0011DB20, 0x0014AE5F);  // 0014AE5A call 0x0011DB20
    c.ebp = c.eax;  // 0014AE5F mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0014AE61 add esp, 0x04
    if (c.ebp == 0) {  // 0014AE66 jnz 0x0014AE6D
        c.ebp = 0x922E94u;  // 0014AE68 mov ebp, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014AE6D push 0x30B1C2
    c.ecx = c.ebp;  // 0014AE72 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0014AE79);  // 0014AE74 call 0x0011DB70
    if (c.eax == 0) {  // 0014AE7B jnz 0x0014AEB6
        W32(c.esp + 0x100u, c.eax);  // 0014AE7D mov [esp+0x100], eax
        W32(c.esp + 0x104u, c.eax);  // 0014AE84 mov [esp+0x104], eax
        W32(c.esp + 0x108u, c.eax);  // 0014AE8B mov [esp+0x108], eax
        c.edx = c.esp + 0x100u;  // 0014AE92 lea edx, [esp+0x100]
        Push(c, c.edx);  // 0014AE99 push edx
        Push(c, 0x30B1C2u);  // 0014AE9A push 0x30B1C2
        c.ecx = c.ebp;  // 0014AE9F mov ecx, ebp
        W8(c.esp + 0x158u, uint8_t(0x6u));  // 0014AEA1 mov byte ptr [esp+0x158], 0x06
        CallAt(c, 0x0045CC80, 0x0014AEAE);  // 0014AEA9 call 0x0045CC80
        W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014AEAE mov byte ptr [esp+0x150], 0x01
    }
    c.ebp = R32(c.eax);  // 0014AEB6 mov ebp, [eax]
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014AEBB jb 0x0014AECC
        c.eax = c.edi + 0x4u;  // 0014AEBD lea eax, [edi+0x04]
        Push(c, c.eax);  // 0014AEC0 push eax
        c.ecx = c.edi + 0x1u;  // 0014AEC1 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0014AEC4 push ecx
        c.ecx = c.ebp;  // 0014AEC5 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014AECC);  // 0014AEC7 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014AECC mov eax, [ebp]
    c.eax = c.eax + c.ebx;  // 0014AECF add eax, ebx
    c.eax = R32(c.eax);  // 0014AED1 mov eax, [eax]
    Push(c, c.eax);  // 0014AED3 push eax
    CallAt(c, 0x0011DB20, 0x0014AED9);  // 0014AED4 call 0x0011DB20
    c.ebp = c.eax;  // 0014AED9 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0014AEDB add esp, 0x04
    if (c.ebp == 0) {  // 0014AEE0 jnz 0x0014AEE7
        c.ebp = 0x922E94u;  // 0014AEE2 mov ebp, 0x922E94
    }
    Push(c, 0xE2C9CCDDu);  // 0014AEE7 push 0xE2C9CCDD
    c.ecx = c.ebp;  // 0014AEEC mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0014AEF3);  // 0014AEEE call 0x0011DB70
    if (c.eax == 0) {  // 0014AEF5 jnz 0x0014AF09
        c.eax = R32(0x922EC0u);  // 0014AEF7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014AEFC push eax
        Push(c, 0xE2C9CCDDu);  // 0014AEFD push 0xE2C9CCDD
        c.ecx = c.ebp;  // 0014AF02 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0014AF09);  // 0014AF04 call 0x0011EA10
    }
    c.edx = c.esp + 0x98u;  // 0014AF09 lea edx, [esp+0x98]
    Push(c, c.edx);  // 0014AF10 push edx
    c.ecx = c.esp + 0x15Cu;  // 0014AF11 lea ecx, [esp+0x15C]
    W32(c.eax, 0x0u);  // 0014AF18 mov dword ptr [eax], 0x00
    CallAt(c, 0x00119DE0, 0x0014AF23);  // 0014AF1E call 0x00119DE0
    c.ebx = R32(c.esp + 0x14u);  // 0014AF23 mov ebx, [esp+0x14]
    c.ebp = 0x1u;  // 0014AF27 mov ebp, 0x01
    Push(c, 0x7F4970u);  // 0014AF2C push 0x7F4970
    c.ebx = c.ebx | c.ebp;  // 0014AF31 or ebx, ebp
    Push(c, c.eax);  // 0014AF33 push eax
    W8(c.esp + 0x158u, uint8_t(0x7u));  // 0014AF34 mov byte ptr [esp+0x158], 0x07
    W32(c.esp + 0x1Cu, c.ebx);  // 0014AF3C mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0014AF45);  // 0014AF40 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014AF45 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0014AFC1;  // 0014AF4A jnz 0x0014AFC1
    c.eax = c.esp + 0x9Cu;  // 0014AF4C lea eax, [esp+0x9C]
    Push(c, c.eax);  // 0014AF53 push eax
    c.ecx = c.esp + 0x15Cu;  // 0014AF54 lea ecx, [esp+0x15C]
    CallAt(c, 0x00119DE0, 0x0014AF60);  // 0014AF5B call 0x00119DE0
    Push(c, 0x7F8DB8u);  // 0014AF60 push 0x7F8DB8
    c.ebx = c.ebx | 0x2u;  // 0014AF65 or ebx, 0x02
    Push(c, c.eax);  // 0014AF68 push eax
    W32(c.esp + 0x158u, 0x8u);  // 0014AF69 mov dword ptr [esp+0x158], 0x08
    W32(c.esp + 0x1Cu, c.ebx);  // 0014AF74 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0014AF7D);  // 0014AF78 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014AF7D add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0014AFC1;  // 0014AF82 jnz 0x0014AFC1
    c.ecx = c.esp + 0x94u;  // 0014AF84 lea ecx, [esp+0x94]
    Push(c, c.ecx);  // 0014AF8B push ecx
    c.ecx = c.esp + 0x15Cu;  // 0014AF8C lea ecx, [esp+0x15C]
    CallAt(c, 0x00119DE0, 0x0014AF98);  // 0014AF93 call 0x00119DE0
    Push(c, 0x7F60C0u);  // 0014AF98 push 0x7F60C0
    c.ebx = c.ebx | 0x4u;  // 0014AF9D or ebx, 0x04
    Push(c, c.eax);  // 0014AFA0 push eax
    W32(c.esp + 0x158u, 0x9u);  // 0014AFA1 mov dword ptr [esp+0x158], 0x09
    W32(c.esp + 0x1Cu, c.ebx);  // 0014AFAC mov [esp+0x1C], ebx
    CallAt(c, 0x0011D7C0, 0x0014AFB5);  // 0014AFB0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014AFB5 add esp, 0x08
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0014AFBA mov byte ptr [esp+0x13], 0x00
    if (ua == 0) goto loc_0014AFC6;  // 0014AFBF jz 0x0014AFC6
loc_0014AFC1:
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0014AFC1 mov byte ptr [esp+0x13], 0x01
loc_0014AFC6:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x150u, 0x8u);  // 0014AFC9 mov dword ptr [esp+0x150], 0x08
    if ((ua & ub) != 0) {  // 0014AFD4 jz 0x0014AFE9
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 0014AFD6 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x94u;  // 0014AFD9 lea ecx, [esp+0x94]
        W32(c.esp + 0x14u, c.ebx);  // 0014AFE0 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0014AFE9);  // 0014AFE4 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x150u, 0x7u);  // 0014AFEC mov dword ptr [esp+0x150], 0x07
    if ((ua & ub) != 0) {  // 0014AFF7 jz 0x0014B00C
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0014AFF9 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x9Cu;  // 0014AFFC lea ecx, [esp+0x9C]
        W32(c.esp + 0x14u, c.ebx);  // 0014B003 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0014B00C);  // 0014B007 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x150u, c.ebp);  // 0014B00F mov [esp+0x150], ebp
    if ((ua & ub) != 0) {  // 0014B016 jz 0x0014B02B
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 0014B018 and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x98u;  // 0014B01B lea ecx, [esp+0x98]
        W32(c.esp + 0x14u, c.ebx);  // 0014B022 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0014B02B);  // 0014B026 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0014B02B mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0014B5C7;  // 0014B031 jz 0x0014B5C7
    c.eax = R32(c.esp + 0x18u);  // 0014B037 mov eax, [esp+0x18]
    if (c.eax != R32(0x922EC0u)) {  // 0014B041 jz 0x0014B04F
        c.ecx = 0u;  // 0014B043 xor ecx, ecx
        SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x3u)) ? 1u : 0u);  // 0014B048 setnle cl
        if (c.ecx == 0) goto loc_0014B055;  // 0014B04D jz 0x0014B055
    }
    W32(c.esp + 0x18u, c.ebp);  // 0014B04F mov [esp+0x18], ebp
    goto loc_0014B05D;  // 0014B053 jmp 0x0014B05D
loc_0014B055:
    if (c.eax != c.ebp) goto loc_0014B20A;  // 0014B057 jnz 0x0014B20A
loc_0014B05D:
    Push(c, 0x7F87E4u);  // 0014B05D push 0x7F87E4
    c.ecx = c.esp + 0x40u;  // 0014B062 lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x0014B06B);  // 0014B066 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0014B06B movss xmm0, dword ptr [0x00922EB8]
    c.edx = c.esp + 0x3Cu;  // 0014B073 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0014B077 push edx
    c.eax = c.esp + 0x48u;  // 0014B078 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0014B07C push eax
    Push(c, c.esi);  // 0014B07D push esi
    W8(c.esp + 0x15Cu, uint8_t(0xAu));  // 0014B07E mov byte ptr [esp+0x15C], 0x0A
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0014B086 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0014B08C movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014B092 movss [esp+0x58], xmm0
    CallAt(c, R32(0x92261Cu), 0x0014B09E);  // 0014B098 call [0x0092261C]
    c.ecx = R32(c.esp + 0x54u);  // 0014B09E mov ecx, [esp+0x54]
    c.edx = R32(c.esp + 0x58u);  // 0014B0A2 mov edx, [esp+0x58]
    c.ebx = R32(c.esp + 0x50u);  // 0014B0A6 mov ebx, [esp+0x50]
    Push(c, c.esi);  // 0014B0AA push esi
    W32(c.esp + 0xE4u, c.ecx);  // 0014B0AB mov [esp+0xE4], ecx
    W32(c.esp + 0xE8u, c.edx);  // 0014B0B2 mov [esp+0xE8], edx
    CallAt(c, 0x0011DB20, 0x0014B0BE);  // 0014B0B9 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0014B0BE add esp, 0x10
    if (c.eax == 0) {  // 0014B0C3 jnz 0x0014B0CA
        c.eax = 0x922E94u;  // 0014B0C5 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B0CA push 0x30B1C2
    c.ecx = c.eax;  // 0014B0CF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B0D6);  // 0014B0D1 call 0x0045CD50
    c.ebp = c.eax;  // 0014B0D6 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B0DB jb 0x0014B0EC
        c.eax = c.edi + 0x4u;  // 0014B0DD lea eax, [edi+0x04]
        Push(c, c.eax);  // 0014B0E0 push eax
        c.ecx = c.edi + 0x1u;  // 0014B0E1 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 0014B0E4 push ecx
        c.ecx = c.ebp;  // 0014B0E5 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B0EC);  // 0014B0E7 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B0EC mov eax, [ebp]
    c.esp = c.esp - 0xCu;  // 0014B0EF sub esp, 0x0C
    c.ecx = c.edi * 4;  // 0014B0F2 lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B0F9 add eax, ecx
    c.ecx = R32(c.esp + 0xE0u);  // 0014B0FB mov ecx, [esp+0xE0]
    c.edx = c.esp;  // 0014B102 mov edx, esp
    W32(c.edx, c.ebx);  // 0014B104 mov [edx], ebx
    W32(c.edx + 0x4u, c.ecx);  // 0014B106 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0xE4u);  // 0014B109 mov ecx, [esp+0xE4]
    W32(c.edx + 0x8u, c.ecx);  // 0014B110 mov [edx+0x08], ecx
    c.edx = R32(c.eax);  // 0014B113 mov edx, [eax]
    Push(c, c.edx);  // 0014B115 push edx
    CallAt(c, R32(0x922B24u), 0x0014B11C);  // 0014B116 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0014B11C add esp, 0x10
    c.ecx = c.esp + 0x3Cu;  // 0014B11F lea ecx, [esp+0x3C]
    W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014B123 mov byte ptr [esp+0x150], 0x01
    CallAt(c, 0x0011D640, 0x0014B130);  // 0014B12B call 0x0011D640
    Push(c, 0x7F87E4u);  // 0014B130 push 0x7F87E4
    c.ecx = c.esp + 0x28u;  // 0014B135 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0014B13E);  // 0014B139 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0014B13E movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x24u;  // 0014B146 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0014B14A push eax
    c.ecx = c.esp + 0x78u;  // 0014B14B lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0014B14F push ecx
    Push(c, c.esi);  // 0014B150 push esi
    W8(c.esp + 0x15Cu, uint8_t(0xBu));  // 0014B151 mov byte ptr [esp+0x15C], 0x0B
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0014B159 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0014B162 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0014B16B movss [esp+0x88], xmm0
    CallAt(c, R32(0x922620u), 0x0014B17A);  // 0014B174 call [0x00922620]
    c.edx = R32(c.esp + 0x84u);  // 0014B17A mov edx, [esp+0x84]
    c.eax = R32(c.esp + 0x88u);  // 0014B181 mov eax, [esp+0x88]
    c.ebx = R32(c.esp + 0x80u);  // 0014B188 mov ebx, [esp+0x80]
    Push(c, c.esi);  // 0014B18F push esi
    W32(c.esp + 0x12Cu, c.edx);  // 0014B190 mov [esp+0x12C], edx
    W32(c.esp + 0x130u, c.eax);  // 0014B197 mov [esp+0x130], eax
    CallAt(c, 0x0011DB20, 0x0014B1A3);  // 0014B19E call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0014B1A3 add esp, 0x10
    if (c.eax == 0) {  // 0014B1A8 jnz 0x0014B1AF
        c.eax = 0x922E94u;  // 0014B1AA mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B1AF push 0x30B1C2
    c.ecx = c.eax;  // 0014B1B4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B1BB);  // 0014B1B6 call 0x0045CD50
    c.ebp = c.eax;  // 0014B1BB mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B1C0 jb 0x0014B1D1
        c.ecx = c.edi + 0x4u;  // 0014B1C2 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0014B1C5 push ecx
        c.edx = c.edi + 0x1u;  // 0014B1C6 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0014B1C9 push edx
        c.ecx = c.ebp;  // 0014B1CA mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B1D1);  // 0014B1CC call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B1D1 mov eax, [ebp]
    c.edx = R32(c.esp + 0x11Cu);  // 0014B1D4 mov edx, [esp+0x11C]
    c.ecx = c.edi * 4;  // 0014B1DB lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B1E2 add eax, ecx
    c.eax = R32(c.eax);  // 0014B1E4 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0014B1E6 sub esp, 0x0C
    c.ecx = c.esp;  // 0014B1E9 mov ecx, esp
    W32(c.ecx, c.ebx);  // 0014B1EB mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0014B1ED mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x12Cu);  // 0014B1F0 mov edx, [esp+0x12C]
    Push(c, c.eax);  // 0014B1F7 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0014B1F8 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0014B201);  // 0014B1FB call [0x00922BA4]
    c.ecx = c.esp + 0x34u;  // 0014B201 lea ecx, [esp+0x34]
    goto loc_0014B559;  // 0014B205 jmp 0x0014B559
loc_0014B20A:
    if (c.eax == 0x2u) {  // 0014B20D jnz 0x0014B3AE
        Push(c, 0x7F87F4u);  // 0014B213 push 0x7F87F4
        c.ecx = c.esp + 0x2Cu;  // 0014B218 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011EB50, 0x0014B221);  // 0014B21C call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 0014B221 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x28u;  // 0014B229 lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 0014B22D push ecx
        c.edx = c.esp + 0x54u;  // 0014B22E lea edx, [esp+0x54]
        Push(c, c.edx);  // 0014B232 push edx
        Push(c, c.esi);  // 0014B233 push esi
        W8(c.esp + 0x15Cu, uint8_t(0xCu));  // 0014B234 mov byte ptr [esp+0x15C], 0x0C
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014B23C movss [esp+0x5C], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0014B242 movss [esp+0x60], xmm0
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0014B248 movss [esp+0x64], xmm0
        CallAt(c, R32(0x92261Cu), 0x0014B254);  // 0014B24E call [0x0092261C]
        c.eax = R32(c.esp + 0x60u);  // 0014B254 mov eax, [esp+0x60]
        c.ecx = R32(c.esp + 0x64u);  // 0014B258 mov ecx, [esp+0x64]
        c.ebx = R32(c.esp + 0x5Cu);  // 0014B25C mov ebx, [esp+0x5C]
        Push(c, c.esi);  // 0014B260 push esi
        W32(c.esp + 0xFCu, c.eax);  // 0014B261 mov [esp+0xFC], eax
        W32(c.esp + 0x100u, c.ecx);  // 0014B268 mov [esp+0x100], ecx
        CallAt(c, 0x0011DB20, 0x0014B274);  // 0014B26F call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 0014B274 add esp, 0x10
        if (c.eax == 0) {  // 0014B279 jnz 0x0014B280
            c.eax = 0x922E94u;  // 0014B27B mov eax, 0x922E94
        }
        Push(c, 0x30B1C2u);  // 0014B280 push 0x30B1C2
        c.ecx = c.eax;  // 0014B285 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0014B28C);  // 0014B287 call 0x0045CD50
        c.ebp = c.eax;  // 0014B28C mov ebp, eax
        if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B291 jb 0x0014B2A2
            c.edx = c.edi + 0x4u;  // 0014B293 lea edx, [edi+0x04]
            Push(c, c.edx);  // 0014B296 push edx
            c.eax = c.edi + 0x1u;  // 0014B297 lea eax, [edi+0x01]
            Push(c, c.eax);  // 0014B29A push eax
            c.ecx = c.ebp;  // 0014B29B mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0014B2A2);  // 0014B29D call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0014B2A2 mov eax, [ebp]
        c.edx = R32(c.esp + 0xECu);  // 0014B2A5 mov edx, [esp+0xEC]
        c.ecx = c.edi * 4;  // 0014B2AC lea ecx, [edi*4]
        c.eax = c.eax + c.ecx;  // 0014B2B3 add eax, ecx
        c.eax = R32(c.eax);  // 0014B2B5 mov eax, [eax]
        c.esp = c.esp - 0xCu;  // 0014B2B7 sub esp, 0x0C
        c.ecx = c.esp;  // 0014B2BA mov ecx, esp
        W32(c.ecx, c.ebx);  // 0014B2BC mov [ecx], ebx
        W32(c.ecx + 0x4u, c.edx);  // 0014B2BE mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0xFCu);  // 0014B2C1 mov edx, [esp+0xFC]
        Push(c, c.eax);  // 0014B2C8 push eax
        W32(c.ecx + 0x8u, c.edx);  // 0014B2C9 mov [ecx+0x08], edx
        CallAt(c, R32(0x922B24u), 0x0014B2D2);  // 0014B2CC call [0x00922B24]
        c.esp = c.esp + 0x10u;  // 0014B2D2 add esp, 0x10
        c.ecx = c.esp + 0x28u;  // 0014B2D5 lea ecx, [esp+0x28]
        W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014B2D9 mov byte ptr [esp+0x150], 0x01
        CallAt(c, 0x0011D640, 0x0014B2E6);  // 0014B2E1 call 0x0011D640
        Push(c, 0x7F87F4u);  // 0014B2E6 push 0x7F87F4
        c.ecx = c.esp + 0x34u;  // 0014B2EB lea ecx, [esp+0x34]
        CallAt(c, 0x0011EB50, 0x0014B2F4);  // 0014B2EF call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 0014B2F4 movss xmm0, dword ptr [0x00922EB8]
        c.ecx = c.esp + 0x30u;  // 0014B2FC lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0014B300 push ecx
        c.edx = c.esp + 0x6Cu;  // 0014B301 lea edx, [esp+0x6C]
        Push(c, c.edx);  // 0014B305 push edx
        Push(c, c.esi);  // 0014B306 push esi
        W8(c.esp + 0x15Cu, uint8_t(0xDu));  // 0014B307 mov byte ptr [esp+0x15C], 0x0D
        W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0014B30F movss [esp+0x74], xmm0
        W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0014B315 movss [esp+0x78], xmm0
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0014B31B movss [esp+0x7C], xmm0
        CallAt(c, R32(0x922620u), 0x0014B327);  // 0014B321 call [0x00922620]
        c.eax = R32(c.esp + 0x78u);  // 0014B327 mov eax, [esp+0x78]
        c.ecx = R32(c.esp + 0x7Cu);  // 0014B32B mov ecx, [esp+0x7C]
        c.ebx = R32(c.esp + 0x74u);  // 0014B32F mov ebx, [esp+0x74]
        Push(c, c.esi);  // 0014B333 push esi
        W32(c.esp + 0x120u, c.eax);  // 0014B334 mov [esp+0x120], eax
        W32(c.esp + 0x124u, c.ecx);  // 0014B33B mov [esp+0x124], ecx
        CallAt(c, 0x0011DB20, 0x0014B347);  // 0014B342 call 0x0011DB20
        c.esp = c.esp + 0x10u;  // 0014B347 add esp, 0x10
        if (c.eax == 0) {  // 0014B34C jnz 0x0014B353
            c.eax = 0x922E94u;  // 0014B34E mov eax, 0x922E94
        }
        Push(c, 0x30B1C2u);  // 0014B353 push 0x30B1C2
        c.ecx = c.eax;  // 0014B358 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0014B35F);  // 0014B35A call 0x0045CD50
        c.ebp = c.eax;  // 0014B35F mov ebp, eax
        if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B364 jb 0x0014B375
            c.edx = c.edi + 0x4u;  // 0014B366 lea edx, [edi+0x04]
            Push(c, c.edx);  // 0014B369 push edx
            c.eax = c.edi + 0x1u;  // 0014B36A lea eax, [edi+0x01]
            Push(c, c.eax);  // 0014B36D push eax
            c.ecx = c.ebp;  // 0014B36E mov ecx, ebp
            CallAt(c, 0x00015A90, 0x0014B375);  // 0014B370 call 0x00015A90
        }
        c.eax = R32(c.ebp);  // 0014B375 mov eax, [ebp]
        c.edx = R32(c.esp + 0x110u);  // 0014B378 mov edx, [esp+0x110]
        c.ecx = c.edi * 4;  // 0014B37F lea ecx, [edi*4]
        c.eax = c.eax + c.ecx;  // 0014B386 add eax, ecx
        c.eax = R32(c.eax);  // 0014B388 mov eax, [eax]
        c.esp = c.esp - 0xCu;  // 0014B38A sub esp, 0x0C
        c.ecx = c.esp;  // 0014B38D mov ecx, esp
        W32(c.ecx, c.ebx);  // 0014B38F mov [ecx], ebx
        W32(c.ecx + 0x4u, c.edx);  // 0014B391 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x120u);  // 0014B394 mov edx, [esp+0x120]
        Push(c, c.eax);  // 0014B39B push eax
        W32(c.ecx + 0x8u, c.edx);  // 0014B39C mov [ecx+0x08], edx
        CallAt(c, R32(0x922BA4u), 0x0014B3A5);  // 0014B39F call [0x00922BA4]
        c.ecx = c.esp + 0x40u;  // 0014B3A5 lea ecx, [esp+0x40]
        goto loc_0014B559;  // 0014B3A9 jmp 0x0014B559
    }
    Push(c, 0x824C7Cu);  // 0014B3AE push 0x824C7C
    c.ecx = c.esp + 0x3Cu;  // 0014B3B3 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0014B3BC);  // 0014B3B7 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0014B3BC movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x38u;  // 0014B3C4 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0014B3C8 push ecx
    c.edx = c.esp + 0x84u;  // 0014B3C9 lea edx, [esp+0x84]
    Push(c, c.edx);  // 0014B3D0 push edx
    Push(c, c.esi);  // 0014B3D1 push esi
    W8(c.esp + 0x15Cu, uint8_t(0xEu));  // 0014B3D2 mov byte ptr [esp+0x15C], 0x0E
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0014B3DA movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0014B3E3 movss [esp+0x90], xmm0
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0014B3EC movss [esp+0x94], xmm0
    CallAt(c, R32(0x92261Cu), 0x0014B3FB);  // 0014B3F5 call [0x0092261C]
    c.eax = R32(c.esp + 0x90u);  // 0014B3FB mov eax, [esp+0x90]
    c.ecx = R32(c.esp + 0x94u);  // 0014B402 mov ecx, [esp+0x94]
    c.ebx = R32(c.esp + 0x8Cu);  // 0014B409 mov ebx, [esp+0x8C]
    Push(c, c.esi);  // 0014B410 push esi
    W32(c.esp + 0xC0u, c.eax);  // 0014B411 mov [esp+0xC0], eax
    W32(c.esp + 0xC4u, c.ecx);  // 0014B418 mov [esp+0xC4], ecx
    CallAt(c, 0x0011DB20, 0x0014B424);  // 0014B41F call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0014B424 add esp, 0x10
    if (c.eax == 0) {  // 0014B429 jnz 0x0014B430
        c.eax = 0x922E94u;  // 0014B42B mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B430 push 0x30B1C2
    c.ecx = c.eax;  // 0014B435 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B43C);  // 0014B437 call 0x0045CD50
    c.ebp = c.eax;  // 0014B43C mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B441 jb 0x0014B452
        c.edx = c.edi + 0x4u;  // 0014B443 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0014B446 push edx
        c.eax = c.edi + 0x1u;  // 0014B447 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0014B44A push eax
        c.ecx = c.ebp;  // 0014B44B mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B452);  // 0014B44D call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B452 mov eax, [ebp]
    c.edx = R32(c.esp + 0xB0u);  // 0014B455 mov edx, [esp+0xB0]
    c.ecx = c.edi * 4;  // 0014B45C lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B463 add eax, ecx
    c.eax = R32(c.eax);  // 0014B465 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0014B467 sub esp, 0x0C
    c.ecx = c.esp;  // 0014B46A mov ecx, esp
    W32(c.ecx, c.ebx);  // 0014B46C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0014B46E mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xC0u);  // 0014B471 mov edx, [esp+0xC0]
    Push(c, c.eax);  // 0014B478 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0014B479 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0014B482);  // 0014B47C call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0014B482 add esp, 0x10
    c.ecx = c.esp + 0x38u;  // 0014B485 lea ecx, [esp+0x38]
    W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014B489 mov byte ptr [esp+0x150], 0x01
    CallAt(c, 0x0011D640, 0x0014B496);  // 0014B491 call 0x0011D640
    Push(c, 0x824C7Cu);  // 0014B496 push 0x824C7C
    c.ecx = c.esp + 0x44u;  // 0014B49B lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0014B4A4);  // 0014B49F call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 0014B4A4 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x40u;  // 0014B4AC lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0014B4B0 push ecx
    c.edx = c.esp + 0x60u;  // 0014B4B1 lea edx, [esp+0x60]
    Push(c, c.edx);  // 0014B4B5 push edx
    Push(c, c.esi);  // 0014B4B6 push esi
    W8(c.esp + 0x15Cu, uint8_t(0xFu));  // 0014B4B7 mov byte ptr [esp+0x15C], 0x0F
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0014B4BF movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0014B4C5 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0014B4CB movss [esp+0x70], xmm0
    CallAt(c, R32(0x922620u), 0x0014B4D7);  // 0014B4D1 call [0x00922620]
    c.eax = R32(c.esp + 0x6Cu);  // 0014B4D7 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 0014B4DB mov ecx, [esp+0x70]
    c.ebx = R32(c.esp + 0x68u);  // 0014B4DF mov ebx, [esp+0x68]
    Push(c, c.esi);  // 0014B4E3 push esi
    W32(c.esp + 0xD8u, c.eax);  // 0014B4E4 mov [esp+0xD8], eax
    W32(c.esp + 0xDCu, c.ecx);  // 0014B4EB mov [esp+0xDC], ecx
    CallAt(c, 0x0011DB20, 0x0014B4F7);  // 0014B4F2 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0014B4F7 add esp, 0x10
    if (c.eax == 0) {  // 0014B4FC jnz 0x0014B503
        c.eax = 0x922E94u;  // 0014B4FE mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B503 push 0x30B1C2
    c.ecx = c.eax;  // 0014B508 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B50F);  // 0014B50A call 0x0045CD50
    c.ebp = c.eax;  // 0014B50F mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B514 jb 0x0014B525
        c.edx = c.edi + 0x4u;  // 0014B516 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0014B519 push edx
        c.eax = c.edi + 0x1u;  // 0014B51A lea eax, [edi+0x01]
        Push(c, c.eax);  // 0014B51D push eax
        c.ecx = c.ebp;  // 0014B51E mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B525);  // 0014B520 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B525 mov eax, [ebp]
    c.edx = R32(c.esp + 0xC8u);  // 0014B528 mov edx, [esp+0xC8]
    c.ecx = c.edi * 4;  // 0014B52F lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B536 add eax, ecx
    c.eax = R32(c.eax);  // 0014B538 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0014B53A sub esp, 0x0C
    c.ecx = c.esp;  // 0014B53D mov ecx, esp
    W32(c.ecx, c.ebx);  // 0014B53F mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0014B541 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xD8u);  // 0014B544 mov edx, [esp+0xD8]
    Push(c, c.eax);  // 0014B54B push eax
    W32(c.ecx + 0x8u, c.edx);  // 0014B54C mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0014B555);  // 0014B54F call [0x00922BA4]
    c.ecx = c.esp + 0x50u;  // 0014B555 lea ecx, [esp+0x50]
loc_0014B559:
    c.esp = c.esp + 0x10u;  // 0014B559 add esp, 0x10
    W8(c.esp + 0x150u, uint8_t(0x1u));  // 0014B55C mov byte ptr [esp+0x150], 0x01
    CallAt(c, 0x0011D640, 0x0014B569);  // 0014B564 call 0x0011D640
    Push(c, c.esi);  // 0014B569 push esi
    CallAt(c, 0x0011DB20, 0x0014B56F);  // 0014B56A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014B56F add esp, 0x04
    if (c.eax == 0) {  // 0014B574 jnz 0x0014B57B
        c.eax = 0x922E94u;  // 0014B576 mov eax, 0x922E94
    }
    c.ecx = c.eax;  // 0014B57B mov ecx, eax
    Push(c, 0x30B1C2u);  // 0014B57D push 0x30B1C2
    CallAt(c, 0x0045CD50, 0x0014B587);  // 0014B582 call 0x0045CD50
    c.ebp = c.eax;  // 0014B587 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B58C jb 0x0014B59D
        c.ecx = c.edi + 0x4u;  // 0014B58E lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0014B591 push ecx
        c.edx = c.edi + 0x1u;  // 0014B592 lea edx, [edi+0x01]
        c.ecx = c.ebp;  // 0014B595 mov ecx, ebp
        Push(c, c.edx);  // 0014B597 push edx
        CallAt(c, 0x00015A90, 0x0014B59D);  // 0014B598 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B59D mov eax, [ebp]
    c.ecx = c.edi * 4;  // 0014B5A0 lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B5A7 add eax, ecx
    c.eax = R32(c.eax);  // 0014B5A9 mov eax, [eax]
    Push(c, c.esi);  // 0014B5AB push esi
    Push(c, c.eax);  // 0014B5AC push eax
    CallAt(c, R32(0x9224FCu), 0x0014B5B3);  // 0014B5AD call [0x009224FC]
    c.eax = R32(c.esp + 0x20u);  // 0014B5B3 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 0014B5B7 add esp, 0x08
    c.eax = c.eax + 1u;  // 0014B5BA inc eax
    c.edi = c.edi + 1u;  // 0014B5BB inc edi
    W32(c.esp + 0x18u, c.eax);  // 0014B5BC mov [esp+0x18], eax
    c.ebx = 0u;  // 0014B5C0 xor ebx, ebx
    goto loc_0014AB80;  // 0014B5C2 jmp 0x0014AB80
loc_0014B5C7:
    c.ecx = c.esp + 0x130u;  // 0014B5C7 lea ecx, [esp+0x130]
    Push(c, c.esi);  // 0014B5CE push esi
    Push(c, c.ecx);  // 0014B5CF push ecx
    CallAt(c, R32(0x922B20u), 0x0014B5D6);  // 0014B5D0 call [0x00922B20]
    c.edx = R32(c.eax + 0x4u);  // 0014B5D6 mov edx, [eax+0x04]
    c.ebx = R32(c.eax);  // 0014B5D9 mov ebx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0014B5DB mov eax, [eax+0x08]
    Push(c, c.esi);  // 0014B5DE push esi
    W32(c.esp + 0xECu, c.edx);  // 0014B5DF mov [esp+0xEC], edx
    W32(c.esp + 0xF0u, c.eax);  // 0014B5E6 mov [esp+0xF0], eax
    CallAt(c, 0x0011DB20, 0x0014B5F2);  // 0014B5ED call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 0014B5F2 add esp, 0x0C
    if (c.eax == 0) {  // 0014B5F7 jnz 0x0014B5FE
        c.eax = 0x922E94u;  // 0014B5F9 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B5FE push 0x30B1C2
    c.ecx = c.eax;  // 0014B603 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B60A);  // 0014B605 call 0x0045CD50
    c.ebp = c.eax;  // 0014B60A mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B60F jb 0x0014B620
        c.ecx = c.edi + 0x4u;  // 0014B611 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0014B614 push ecx
        c.edx = c.edi + 0x1u;  // 0014B615 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0014B618 push edx
        c.ecx = c.ebp;  // 0014B619 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B620);  // 0014B61B call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B620 mov eax, [ebp]
    c.edx = R32(c.esp + 0xE0u);  // 0014B623 mov edx, [esp+0xE0]
    c.ecx = c.edi * 4;  // 0014B62A lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B631 add eax, ecx
    c.eax = R32(c.eax);  // 0014B633 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0014B635 sub esp, 0x0C
    c.ecx = c.esp;  // 0014B638 mov ecx, esp
    W32(c.ecx, c.ebx);  // 0014B63A mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0014B63C mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0xF0u);  // 0014B63F mov edx, [esp+0xF0]
    Push(c, c.eax);  // 0014B646 push eax
    W32(c.ecx + 0x8u, c.edx);  // 0014B647 mov [ecx+0x08], edx
    CallAt(c, R32(0x922B24u), 0x0014B650);  // 0014B64A call [0x00922B24]
    c.ecx = c.esp + 0x14Cu;  // 0014B650 lea ecx, [esp+0x14C]
    Push(c, c.esi);  // 0014B657 push esi
    Push(c, c.ecx);  // 0014B658 push ecx
    CallAt(c, R32(0x922BA0u), 0x0014B65F);  // 0014B659 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 0014B65F mov edx, [eax+0x04]
    c.ebx = R32(c.eax);  // 0014B662 mov ebx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0014B664 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0014B667 push esi
    W32(c.esp + 0x114u, c.edx);  // 0014B668 mov [esp+0x114], edx
    W32(c.esp + 0x118u, c.eax);  // 0014B66F mov [esp+0x118], eax
    CallAt(c, 0x0011DB20, 0x0014B67B);  // 0014B676 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 0014B67B add esp, 0x1C
    if (c.eax == 0) {  // 0014B680 jnz 0x0014B687
        c.eax = 0x922E94u;  // 0014B682 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B687 push 0x30B1C2
    c.ecx = c.eax;  // 0014B68C mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B693);  // 0014B68E call 0x0045CD50
    c.ebp = c.eax;  // 0014B693 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B698 jb 0x0014B6A9
        c.ecx = c.edi + 0x4u;  // 0014B69A lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0014B69D push ecx
        c.edx = c.edi + 0x1u;  // 0014B69E lea edx, [edi+0x01]
        Push(c, c.edx);  // 0014B6A1 push edx
        c.ecx = c.ebp;  // 0014B6A2 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B6A9);  // 0014B6A4 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B6A9 mov eax, [ebp]
    c.edx = R32(c.esp + 0xF8u);  // 0014B6AC mov edx, [esp+0xF8]
    c.ecx = c.edi * 4;  // 0014B6B3 lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B6BA add eax, ecx
    c.eax = R32(c.eax);  // 0014B6BC mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 0014B6BE sub esp, 0x0C
    c.ecx = c.esp;  // 0014B6C1 mov ecx, esp
    W32(c.ecx, c.ebx);  // 0014B6C3 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.edx);  // 0014B6C5 mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x108u);  // 0014B6C8 mov edx, [esp+0x108]
    Push(c, c.eax);  // 0014B6CF push eax
    W32(c.ecx + 0x8u, c.edx);  // 0014B6D0 mov [ecx+0x08], edx
    CallAt(c, R32(0x922BA4u), 0x0014B6D9);  // 0014B6D3 call [0x00922BA4]
    Push(c, c.esi);  // 0014B6D9 push esi
    CallAt(c, 0x0011DB20, 0x0014B6DF);  // 0014B6DA call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 0014B6DF add esp, 0x14
    if (c.eax == 0) {  // 0014B6E4 jnz 0x0014B6EB
        c.eax = 0x922E94u;  // 0014B6E6 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0014B6EB push 0x30B1C2
    c.ecx = c.eax;  // 0014B6F0 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014B6F7);  // 0014B6F2 call 0x0045CD50
    c.ebp = c.eax;  // 0014B6F7 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0014B6FC jb 0x0014B70D
        c.ecx = c.edi + 0x4u;  // 0014B6FE lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0014B701 push ecx
        c.edx = c.edi + 0x1u;  // 0014B702 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0014B705 push edx
        c.ecx = c.ebp;  // 0014B706 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0014B70D);  // 0014B708 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0014B70D mov eax, [ebp]
    c.ecx = c.edi * 4;  // 0014B710 lea ecx, [edi*4]
    c.eax = c.eax + c.ecx;  // 0014B717 add eax, ecx
    c.eax = R32(c.eax);  // 0014B719 mov eax, [eax]
    Push(c, c.esi);  // 0014B71B push esi
    Push(c, c.eax);  // 0014B71C push eax
    CallAt(c, R32(0x9224FCu), 0x0014B723);  // 0014B71D call [0x009224FC]
    c.esp = c.esp + 0x8u;  // 0014B723 add esp, 0x08
    c.edi = c.edi + 1u;  // 0014B726 inc edi
    c.ebx = 0u;  // 0014B727 xor ebx, ebx
    goto loc_0014AB80;  // 0014B729 jmp 0x0014AB80
loc_0014B72E:
    c.ecx = c.esp + 0x90u;  // 0014B72E lea ecx, [esp+0x90]
    W8(c.esp + 0x150u, uint8_t(0x0u));  // 0014B735 mov byte ptr [esp+0x150], 0x00
    CallAt(c, 0x0011D640, 0x0014B742);  // 0014B73D call 0x0011D640
    c.ecx = c.esp + 0x160u;  // 0014B742 lea ecx, [esp+0x160]
    W32(c.esp + 0x150u, 0xFFFFFFFFu);  // 0014B749 mov dword ptr [esp+0x150], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0014B759);  // 0014B754 call 0x0011D640
    c.ecx = R32(c.esp + 0x148u);  // 0014B759 mov ecx, [esp+0x148]
    c.edi = Pop(c);  // 0014B760 pop edi
    c.esi = Pop(c);  // 0014B761 pop esi
    c.ebp = Pop(c);  // 0014B762 pop ebp
    W32(c.fs_base, c.ecx);  // 0014B763 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014B76A pop ebx
    c.esp = c.esp + 0x144u;  // 0014B76B add esp, 0x144
    return Ret(c);  // 0014B771 ret
}

// BroScr_SquadManagerSpawnSquad (0014C5A0): (the squad manager, its settings) a squad kept up by a squad manager: its spawners and goal nodes gathered by the squad's name (BroScr_GetSpawnersByGroupField, targetname), an error text when there are none, and while fewer than wanted live an AI spawned, sent to a node and its threads started, with a wait
void BroScr_SquadManagerSpawnSquad(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0014C5A0 push 0xFFFFFFFF
    Push(c, 0x36CD91u);  // 0014C5A2 push 0x36CD91
    c.eax = R32(c.fs_base);  // 0014C5A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014C5AD push eax
    W32(c.fs_base, c.esp);  // 0014C5AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0014C5B5 sub esp, 0x28
    Push(c, c.ebx);  // 0014C5B8 push ebx
    Push(c, c.ebp);  // 0014C5B9 push ebp
    Push(c, c.esi);  // 0014C5BA push esi
    Push(c, c.edi);  // 0014C5BB push edi
    c.eax = R32(c.esp + 0x58u);  // 0014C5BC mov eax, [esp+0x58]
    c.edi = 0u;  // 0014C5C0 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x40u, 0x1u);  // 0014C5C4 mov dword ptr [esp+0x40], 0x01
    if (ua != ub) {  // 0014C5CC jz 0x0014C5D3
        c.eax = c.eax + 0x6u;  // 0014C5CE add eax, 0x06
        goto loc_0014C5D5;  // 0014C5D1 jmp 0x0014C5D5
    }
    c.eax = 0u;  // 0014C5D3 xor eax, eax
loc_0014C5D5:
    Push(c, c.eax);  // 0014C5D5 push eax
    Push(c, c.ecx);  // 0014C5D6 push ecx
    c.ecx = R32(c.esp + 0x50u);  // 0014C5D7 mov ecx, [esp+0x50]
    c.eax = c.esp;  // 0014C5DB mov eax, esp
    W32(c.eax, c.ecx);  // 0014C5DD mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0014C5E4);  // 0014C5DF call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0014C5E4 add esp, 0x08
    c.ebp = 0u;  // 0014C5E7 xor ebp, ebp
    W32(c.esp + 0x48u, c.edi);  // 0014C5E9 mov [esp+0x48], edi
    W32(c.esp + 0x20u, c.edi);  // 0014C5ED mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 0014C5F1 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 0014C5F5 mov [esp+0x28], edi
    W32(c.esp + 0x14u, c.edi);  // 0014C5F9 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 0014C5FD mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 0014C601 mov [esp+0x1C], edi
    W32(c.esp + 0x2Cu, c.edi);  // 0014C605 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0014C609 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0014C60D mov [esp+0x34], edi
    SetLow8(c.ebx, 0x4u);  // 0014C611 mov bl, 0x04
    Push(c, 0x82DDA8u);  // 0014C613 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0014C618 lea ecx, [esp+0x14]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0014C61C mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011EB50, 0x0014C625);  // 0014C620 call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0014C625 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0014C629 push edx
    c.eax = c.esp + 0x14u;  // 0014C62A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0014C62E push eax
    c.ecx = c.esp + 0x54u;  // 0014C62F lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 0014C633 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x5u));  // 0014C634 mov byte ptr [esp+0x4C], 0x05
    CallAt(c, 0x0011F1B0, 0x0014C63E);  // 0014C639 call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0014C63E add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0014C641 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0014C645 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0014C64E);  // 0014C649 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0014C64E lea edx, [esp+0x14]
    Push(c, c.edx);  // 0014C652 push edx
    Push(c, c.ecx);  // 0014C653 push ecx
    c.eax = c.esp + 0x54u;  // 0014C654 lea eax, [esp+0x54]
    c.ecx = c.esp;  // 0014C658 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0014C65A mov [esp+0x18], esp
    Push(c, c.eax);  // 0014C65E push eax
    CallAt(c, 0x0011D5E0, 0x0014C664);  // 0014C65F call 0x0011D5E0
    CallAt(c, 0x0014C400, 0x0014C669);  // 0014C664 call 0x0014C400
    c.eax = R32(c.esp + 0x24u);  // 0014C669 mov eax, [esp+0x24]
    c.esp = c.esp + 0x8u;  // 0014C66D add esp, 0x08
    if (c.eax != c.edi) goto loc_0014C718;  // 0014C672 jnz 0x0014C718
    Push(c, 0x824CD4u);  // 0014C678 push 0x824CD4
    c.ecx = c.esp + 0x4Cu;  // 0014C67D lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0014C686);  // 0014C681 call 0x0011EB50
    W8(c.esp + 0x40u, uint8_t(0x6u));  // 0014C686 mov byte ptr [esp+0x40], 0x06
loc_0014C68B:
    Push(c, c.ecx);  // 0014C68B push ecx
    c.ecx = c.esp;  // 0014C68C mov ecx, esp
    c.edx = c.esp + 0x50u;  // 0014C68E lea edx, [esp+0x50]
    W32(c.esp + 0x14u, c.esp);  // 0014C692 mov [esp+0x14], esp
    Push(c, c.edx);  // 0014C696 push edx
    c.eax = c.esp + 0x50u;  // 0014C697 lea eax, [esp+0x50]
    Push(c, c.eax);  // 0014C69B push eax
    Push(c, c.ecx);  // 0014C69C push ecx
    CallAt(c, 0x0011E340, 0x0014C6A2);  // 0014C69D call 0x0011E340
    c.esp = c.esp + 0xCu;  // 0014C6A2 add esp, 0x0C
    CallAt(c, 0x00182060, 0x0014C6AA);  // 0014C6A5 call 0x00182060
    c.ecx = c.esp + 0x4Cu;  // 0014C6AA lea ecx, [esp+0x4C]
    c.esp = c.esp + 0x4u;  // 0014C6AE add esp, 0x04
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 0014C6B1 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x0014C6BA);  // 0014C6B5 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 0014C6BA mov eax, [esp+0x14]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 0014C6C0 mov byte ptr [esp+0x40], 0x02
    if (ua != ub) {  // 0014C6C5 jz 0x0014C6D0
        Push(c, c.eax);  // 0014C6C7 push eax
        CallAt(c, 0x002F5E10, 0x0014C6CD);  // 0014C6C8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014C6CD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x20u);  // 0014C6D0 mov eax, [esp+0x20]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 0014C6D6 mov byte ptr [esp+0x40], 0x01
    if (ua != ub) {  // 0014C6DB jz 0x0014C6E6
        Push(c, c.eax);  // 0014C6DD push eax
        CallAt(c, 0x002F5E10, 0x0014C6E3);  // 0014C6DE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014C6E3 add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 0014C6E6 lea ecx, [esp+0x4C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 0014C6EA mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x0014C6F4);  // 0014C6EF call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 0014C6F4 lea ecx, [esp+0x58]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 0014C6F8 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0014C705);  // 0014C700 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 0014C705 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 0014C709 pop edi
    c.esi = Pop(c);  // 0014C70A pop esi
    c.ebp = Pop(c);  // 0014C70B pop ebp
    W32(c.fs_base, c.ecx);  // 0014C70C mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014C713 pop ebx
    c.esp = c.esp + 0x34u;  // 0014C714 add esp, 0x34
    return Ret(c);  // 0014C717 ret
loc_0014C718:
    if (R32(c.esp + 0x28u) == c.edi) {  // 0014C71C jnz 0x0014C736
        Push(c, 0x824C9Cu);  // 0014C71E push 0x824C9C
        c.ecx = c.esp + 0x4Cu;  // 0014C723 lea ecx, [esp+0x4C]
        CallAt(c, 0x0011EB50, 0x0014C72C);  // 0014C727 call 0x0011EB50
        W8(c.esp + 0x40u, uint8_t(0x7u));  // 0014C72C mov byte ptr [esp+0x40], 0x07
        goto loc_0014C68B;  // 0014C731 jmp 0x0014C68B
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 0014C736 mov ecx, [esp+0x5C]
    W32(c.esp + 0x10u, c.ecx);  // 0014C73A mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0014C73E movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0014C74B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0014C760;  // 0014C74F jp 0x0014C760
    LoadSS(c, 0, R32(0x83EDC8u));  // 0014C751 movss xmm0, dword ptr [0x0083EDC8]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0014C759 movss [esp+0x5C], xmm0
loc_0014C760:
    c.edx = c.esp + 0x2Cu;  // 0014C760 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0014C764 push edx
    Push(c, c.ecx);  // 0014C765 push ecx
    c.eax = c.esp + 0x54u;  // 0014C766 lea eax, [esp+0x54]
    c.ecx = c.esp;  // 0014C76A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0014C76C mov [esp+0x18], esp
    Push(c, c.eax);  // 0014C770 push eax
    CallAt(c, 0x0011D5E0, 0x0014C776);  // 0014C771 call 0x0011D5E0
    CallAt(c, 0x0014C260, 0x0014C77B);  // 0014C776 call 0x0014C260
    c.eax = R32(c.esp + 0x3Cu);  // 0014C77B mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x58u);  // 0014C77F mov ecx, [esp+0x58]
    c.esp = c.esp + 0x8u;  // 0014C783 add esp, 0x08
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_0014CA06;  // 0014C788 jnl 0x0014CA06
    if (int32_t(c.eax) >= int32_t(R32(c.esp + 0x54u))) goto loc_0014CA06;  // 0014C792 jnl 0x0014CA06
loc_0014C798:
    if (c.ebp >= R32(c.esp + 0x1Cu)) {  // 0014C79C jb 0x0014C7AF
        c.edx = c.ebp + 0x4u;  // 0014C79E lea edx, [ebp+0x04]
        Push(c, c.edx);  // 0014C7A1 push edx
        c.eax = c.ebp + 0x1u;  // 0014C7A2 lea eax, [ebp+0x01]
        Push(c, c.eax);  // 0014C7A5 push eax
        c.ecx = c.esp + 0x1Cu;  // 0014C7A6 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0014C7AF);  // 0014C7AA call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 0014C7AF mov ecx, [esp+0x14]
    c.esi = c.ecx + c.ebp * 4;  // 0014C7B3 lea esi, [ecx+ebp*4]
    c.eax = c.esi;  // 0014C7B6 mov eax, esi
    c.edx = R32(c.eax);  // 0014C7B8 mov edx, [eax]
    Push(c, c.edx);  // 0014C7BA push edx
    CallAt(c, 0x0011DB20, 0x0014C7C0);  // 0014C7BB call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014C7C0 add esp, 0x04
    if (c.eax == 0) {  // 0014C7C5 jnz 0x0014C7CC
        c.eax = 0x922E94u;  // 0014C7C7 mov eax, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 0014C7CC push 0x2D62A20
    c.ecx = c.eax;  // 0014C7D1 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0014C7D8);  // 0014C7D3 call 0x0011DB70
    if (c.eax == 0) goto loc_0014C87E;  // 0014C7DA jz 0x0014C87E
    c.eax = R32(c.eax);  // 0014C7E0 mov eax, [eax]
    if (c.eax == R32(0x922EC0u)) goto loc_0014C87E;  // 0014C7E8 jz 0x0014C87E
    if (c.ebp >= R32(c.esp + 0x1Cu)) {  // 0014C7F2 jb 0x0014C80C
        c.eax = c.ebp + 0x4u;  // 0014C7F4 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 0014C7F7 push eax
        c.ecx = c.ebp + 0x1u;  // 0014C7F8 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0014C7FB push ecx
        c.ecx = c.esp + 0x1Cu;  // 0014C7FC lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0014C805);  // 0014C800 call 0x00015A90
        c.edx = R32(c.esp + 0x14u);  // 0014C805 mov edx, [esp+0x14]
        c.esi = c.edx + c.ebp * 4;  // 0014C809 lea esi, [edx+ebp*4]
    }
    c.eax = c.esi;  // 0014C80C mov eax, esi
    c.eax = R32(c.eax);  // 0014C80E mov eax, [eax]
    Push(c, c.eax);  // 0014C810 push eax
    CallAt(c, 0x0011DB20, 0x0014C816);  // 0014C811 call 0x0011DB20
    c.edi = c.eax;  // 0014C816 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0014C818 add esp, 0x04
    if (c.edi == 0) {  // 0014C81D jnz 0x0014C824
        c.edi = 0x922E94u;  // 0014C81F mov edi, 0x922E94
    }
    Push(c, 0x2D62A20u);  // 0014C824 push 0x2D62A20
    c.ecx = c.edi;  // 0014C829 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014C830);  // 0014C82B call 0x0011DB70
    if (c.eax == 0) {  // 0014C832 jnz 0x0014C846
        c.eax = R32(0x922EC0u);  // 0014C834 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014C839 push eax
        Push(c, 0x2D62A20u);  // 0014C83A push 0x2D62A20
        c.ecx = c.edi;  // 0014C83F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0014C846);  // 0014C841 call 0x0011EA10
    }
    if (R32(c.eax) != 0x0u) {  // 0014C849 jz 0x0014C87A
        if (c.ebp >= R32(c.esp + 0x1Cu)) {  // 0014C84F jb 0x0014C869
            c.ecx = c.ebp + 0x4u;  // 0014C851 lea ecx, [ebp+0x04]
            Push(c, c.ecx);  // 0014C854 push ecx
            c.edx = c.ebp + 0x1u;  // 0014C855 lea edx, [ebp+0x01]
            Push(c, c.edx);  // 0014C858 push edx
            c.ecx = c.esp + 0x1Cu;  // 0014C859 lea ecx, [esp+0x1C]
            CallAt(c, 0x00015A90, 0x0014C862);  // 0014C85D call 0x00015A90
            c.eax = R32(c.esp + 0x14u);  // 0014C862 mov eax, [esp+0x14]
            c.esi = c.eax + c.ebp * 4;  // 0014C866 lea esi, [eax+ebp*4]
        }
        c.esi = R32(c.esi);  // 0014C869 mov esi, [esi]
        Push(c, 0x0u);  // 0014C86B push 0x00
        Push(c, c.esi);  // 0014C86D push esi
        CallAt(c, R32(0x922520u), 0x0014C874);  // 0014C86E call [0x00922520]
        c.edi = R32(c.esp + 0x50u);  // 0014C874 mov edi, [esp+0x50]
        goto loc_0014C8A7;  // 0014C878 jmp 0x0014C8A7
    }
    c.edi = R32(c.esp + 0x48u);  // 0014C87A mov edi, [esp+0x48]
loc_0014C87E:
    if (c.ebp >= R32(c.esp + 0x1Cu)) {  // 0014C882 jb 0x0014C89C
        c.ecx = c.ebp + 0x4u;  // 0014C884 lea ecx, [ebp+0x04]
        Push(c, c.ecx);  // 0014C887 push ecx
        c.edx = c.ebp + 0x1u;  // 0014C888 lea edx, [ebp+0x01]
        Push(c, c.edx);  // 0014C88B push edx
        c.ecx = c.esp + 0x1Cu;  // 0014C88C lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x0014C895);  // 0014C890 call 0x00015A90
        c.eax = R32(c.esp + 0x14u);  // 0014C895 mov eax, [esp+0x14]
        c.esi = c.eax + c.ebp * 4;  // 0014C899 lea esi, [eax+ebp*4]
    }
    c.esi = R32(c.esi);  // 0014C89C mov esi, [esi]
    Push(c, 0x0u);  // 0014C89E push 0x00
    Push(c, c.esi);  // 0014C8A0 push esi
    CallAt(c, R32(0x922518u), 0x0014C8A7);  // 0014C8A1 call [0x00922518]
loc_0014C8A7:
    c.esi = c.eax;  // 0014C8A7 mov esi, eax
    c.esp = c.esp + 0x8u;  // 0014C8A9 add esp, 0x08
    Push(c, c.esi);  // 0014C8AC push esi
    CallAt(c, R32(0x922214u), 0x0014C8B3);  // 0014C8AD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014C8B3 add esp, 0x04
    if (c.eax == 0) goto loc_0014C9DE;  // 0014C8B8 jz 0x0014C9DE
    if (c.edi >= R32(c.esp + 0x28u)) {  // 0014C8C2 jb 0x0014C8D5
        c.edx = c.edi + 0x4u;  // 0014C8C4 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0014C8C7 push edx
        c.eax = c.edi + 0x1u;  // 0014C8C8 lea eax, [edi+0x01]
        Push(c, c.eax);  // 0014C8CB push eax
        c.ecx = c.esp + 0x28u;  // 0014C8CC lea ecx, [esp+0x28]
        CallAt(c, 0x0045D480, 0x0014C8D5);  // 0014C8D0 call 0x0045D480
    }
    c.ecx = R32(c.esp + 0x20u);  // 0014C8D5 mov ecx, [esp+0x20]
    c.ebx = c.edi * 4;  // 0014C8D9 lea ebx, [edi*4]
    c.eax = c.ebx + c.ecx * 1;  // 0014C8E0 lea eax, [ebx+ecx*1]
    Push(c, c.eax);  // 0014C8E3 push eax
    Push(c, c.esi);  // 0014C8E4 push esi
    CallAt(c, R32(0x922688u), 0x0014C8EB);  // 0014C8E5 call [0x00922688]
    c.eax = R32(c.esp + 0x30u);  // 0014C8EB mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 0014C8EF add esp, 0x08
    if (c.edi < c.eax) {  // 0014C8F4 jnb 0x0014C8FE
        c.edx = R32(c.esp + 0x20u);  // 0014C8F6 mov edx, [esp+0x20]
        c.ebx = c.ebx + c.edx;  // 0014C8FA add ebx, edx
        goto loc_0014C913;  // 0014C8FC jmp 0x0014C913
    }
    c.eax = c.edi + 0x4u;  // 0014C8FE lea eax, [edi+0x04]
    Push(c, c.eax);  // 0014C901 push eax
    c.edi = c.edi + 1u;  // 0014C902 inc edi
    Push(c, c.edi);  // 0014C903 push edi
    c.ecx = c.esp + 0x28u;  // 0014C904 lea ecx, [esp+0x28]
    CallAt(c, 0x0045D480, 0x0014C90D);  // 0014C908 call 0x0045D480
    c.ecx = R32(c.esp + 0x20u);  // 0014C90D mov ecx, [esp+0x20]
    c.ebx = c.ebx + c.ecx;  // 0014C911 add ebx, ecx
loc_0014C913:
    Push(c, c.esi);  // 0014C913 push esi
    CallAt(c, 0x0011DB20, 0x0014C919);  // 0014C914 call 0x0011DB20
    c.edi = c.eax;  // 0014C919 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0014C91B add esp, 0x04
    if (c.edi == 0) {  // 0014C920 jnz 0x0014C927
        c.edi = 0x922E94u;  // 0014C922 mov edi, 0x922E94
    }
    Push(c, 0x5374CC6u);  // 0014C927 push 0x5374CC6
    c.ecx = c.edi;  // 0014C92C mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0014C933);  // 0014C92E call 0x0011DB70
    if (c.eax == 0) {  // 0014C935 jnz 0x0014C944
        Push(c, c.eax);  // 0014C937 push eax
        Push(c, 0x5374CC6u);  // 0014C938 push 0x5374CC6
        c.ecx = c.edi;  // 0014C93D mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0014C944);  // 0014C93F call 0x0011EA10
    }
    c.edx = R32(c.ebx);  // 0014C944 mov edx, [ebx]
    W32(c.eax, c.edx);  // 0014C946 mov [eax], edx
    c.eax = R32(c.esp + 0x48u);  // 0014C948 mov eax, [esp+0x48]
    c.ecx = R32(c.esp + 0x28u);  // 0014C94C mov ecx, [esp+0x28]
    c.eax = c.eax + 1u;  // 0014C950 inc eax
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x48u, c.eax);  // 0014C953 mov [esp+0x48], eax
    if (int32_t(ua) >= int32_t(ub)) {  // 0014C957 jl 0x0014C961
        W32(c.esp + 0x48u, 0x0u);  // 0014C959 mov dword ptr [esp+0x48], 0x00
    }
    Push(c, 0x3C23D70Au);  // 0014C961 push 0x3C23D70A
    CallAt(c, 0x0011E4F0, 0x0014C96B);  // 0014C966 call 0x0011E4F0
    c.edi = R32(c.esp + 0x38u);  // 0014C96B mov edi, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0014C96F add esp, 0x04
    c.eax = c.edi + 0x4u;  // 0014C972 lea eax, [edi+0x04]
    Push(c, c.eax);  // 0014C975 push eax
    c.ecx = c.edi + 0x1u;  // 0014C976 lea ecx, [edi+0x01]
    Push(c, c.ecx);  // 0014C979 push ecx
    c.ecx = c.esp + 0x34u;  // 0014C97A lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014C983);  // 0014C97E call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0014C983 mov edx, [esp+0x2C]
    W32(c.edx + c.edi * 4, c.esi);  // 0014C987 mov [edx+edi*4], esi
    c.edi = R32(c.esp + 0x60u);  // 0014C98A mov edi, [esp+0x60]
    Push(c, 0xCu);  // 0014C98E push 0x0C
    CallAt(c, R32(0x922928u), 0x0014C996);  // 0014C990 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0014C996 add esp, 0x04
    if (c.edi != 0) {  // 0014C99B jz 0x0014C9AF
        if (c.eax == 0) goto loc_0014C9C5;  // 0014C99F jz 0x0014C9C5
        W32(c.eax, 0x7F5BA0u);  // 0014C9A1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, c.edi);  // 0014C9A7 mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0014C9AA mov [eax+0x08], esi
        goto loc_0014C9C7;  // 0014C9AD jmp 0x0014C9C7
    }
    if (c.eax == 0) goto loc_0014C9C5;  // 0014C9B1 jz 0x0014C9C5
    W32(c.eax, 0x7F5BA0u);  // 0014C9B3 mov dword ptr [eax], 0x7F5BA0
    W32(c.eax + 0x4u, 0x145310u);  // 0014C9B9 mov dword ptr [eax+0x04], 0x145310
    W32(c.eax + 0x8u, c.esi);  // 0014C9C0 mov [eax+0x08], esi
    goto loc_0014C9C7;  // 0014C9C3 jmp 0x0014C9C7
loc_0014C9C5:
    c.eax = 0u;  // 0014C9C5 xor eax, eax
loc_0014C9C7:
    Push(c, 0x0u);  // 0014C9C7 push 0x00
    Push(c, c.eax);  // 0014C9C9 push eax
    Push(c, c.esi);  // 0014C9CA push esi
    Push(c, 0x0u);  // 0014C9CB push 0x00
    Push(c, 0x0u);  // 0014C9CD push 0x00
    Push(c, 0x0u);  // 0014C9CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014C9D7);  // 0014C9D1 call [0x0092216C]
    c.edi = R32(c.esp + 0x60u);  // 0014C9D7 mov edi, [esp+0x60]
    c.esp = c.esp + 0x18u;  // 0014C9DB add esp, 0x18
loc_0014C9DE:
    c.eax = R32(c.esp + 0x1Cu);  // 0014C9DE mov eax, [esp+0x1C]
    c.ebp = c.ebp + 1u;  // 0014C9E2 inc ebp
    if (int32_t(c.ebp) >= int32_t(c.eax)) {  // 0014C9E5 jl 0x0014C9E9
        c.ebp = 0u;  // 0014C9E7 xor ebp, ebp
    }
    c.eax = R32(c.esp + 0x5Cu);  // 0014C9E9 mov eax, [esp+0x5C]
    Push(c, c.eax);  // 0014C9ED push eax
    CallAt(c, 0x0011E4F0, 0x0014C9F3);  // 0014C9EE call 0x0011E4F0
    c.ecx = R32(c.esp + 0x58u);  // 0014C9F3 mov ecx, [esp+0x58]
    c.eax = R32(c.esp + 0x38u);  // 0014C9F7 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0014C9FB add esp, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0014C798;  // 0014CA00 jl 0x0014C798
loc_0014CA06:
    Push(c, 0x3D4CCCCDu);  // 0014CA06 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0014CA10);  // 0014CA0B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0014CA10 add esp, 0x04
    goto loc_0014C760;  // 0014CA13 jmp 0x0014C760
}

// BroScr_VehicleCheckBlocker (0014E020): (a vehicle, its settings) what stands in a vehicle's way: the vehicles of the level's list walked, the nearest one that is close enough and in front of it kept under its key, and forgotten when it is far enough again
void BroScr_VehicleCheckBlocker(X86Context& c) {
    double da = 0, db = 0;
    c.esp = c.esp - 0x94u;  // 0014E020 sub esp, 0x94
    Push(c, c.ebx);  // 0014E026 push ebx
    Push(c, c.ebp);  // 0014E027 push ebp
    c.ebp = R32(c.esp + 0xA8u);  // 0014E028 mov ebp, [esp+0xA8]
    Push(c, c.esi);  // 0014E02F push esi
    Push(c, c.edi);  // 0014E030 push edi
    Push(c, c.ebp);  // 0014E031 push ebp
    CallAt(c, 0x0011DB20, 0x0014E037);  // 0014E032 call 0x0011DB20
    c.esi = c.eax;  // 0014E037 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014E039 add esp, 0x04
    if (c.esi == 0) {  // 0014E03E jnz 0x0014E045
        c.esi = 0x922E94u;  // 0014E040 mov esi, 0x922E94
    }
    Push(c, 0xCC043125u);  // 0014E045 push 0xCC043125
    c.ecx = c.esi;  // 0014E04A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E051);  // 0014E04C call 0x0011DB70
    if (c.eax == 0) {  // 0014E053 jnz 0x0014E06A
        W32(c.esp + 0x28u, c.eax);  // 0014E055 mov [esp+0x28], eax
        c.eax = c.esp + 0x28u;  // 0014E059 lea eax, [esp+0x28]
        Push(c, c.eax);  // 0014E05D push eax
        Push(c, 0xCC043125u);  // 0014E05E push 0xCC043125
        c.ecx = c.esi;  // 0014E063 mov ecx, esi
        CallAt(c, 0x00458E10, 0x0014E06A);  // 0014E065 call 0x00458E10
    }
    c.ecx = R32(c.eax);  // 0014E06A mov ecx, [eax]
    Push(c, c.ecx);  // 0014E06C push ecx
    c.edx = c.esp + 0x74u;  // 0014E06D lea edx, [esp+0x74]
    Push(c, c.edx);  // 0014E071 push edx
    CallAt(c, R32(0x922B20u), 0x0014E078);  // 0014E072 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014E078 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014E07A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014E07D mov eax, [eax+0x08]
    c.esi = R32(c.esp + 0xBCu);  // 0014E080 mov esi, [esp+0xBC]
    W32(c.esp + 0x24u, c.ecx);  // 0014E087 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0014E08B movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0014E091 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0014E097 mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edx);  // 0014E09B mov [esp+0x28], edx
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 0014E09F movss xmm0, dword ptr [esp+0x28]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0014E0A5 movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 0014E0AB xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0014E0AE mov edx, [esp+0x1C]
    W32(c.esp + 0x68u, c.ecx);  // 0014E0B2 mov [esp+0x68], ecx
    W32(c.esp + 0x2Cu, c.eax);  // 0014E0B6 mov [esp+0x2C], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014E0BA movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 0014E0C0 mov eax, [esp+0x20]
    c.ecx = c.esp + 0x78u;  // 0014E0C4 lea ecx, [esp+0x78]
    Push(c, c.esi);  // 0014E0C8 push esi
    Push(c, c.ecx);  // 0014E0C9 push ecx
    W32(c.esp + 0x74u, c.edx);  // 0014E0CA mov [esp+0x74], edx
    W32(c.esp + 0x78u, c.eax);  // 0014E0CE mov [esp+0x78], eax
    CallAt(c, R32(0x922B20u), 0x0014E0D8);  // 0014E0D2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014E0D8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014E0DA mov ecx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0014E0DD mov [esp+0x2C], edx
    c.edx = R32(c.eax + 0x8u);  // 0014E0E1 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 0014E0E4 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 0014E0EA mov [esp+0x30], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014E0EE movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0014E0F4 movss xmm0, dword ptr [esp+0x30]
    c.eax = R32(c.esp + 0x20u);  // 0014E0FA mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014E0FE movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0014E104 mov ecx, [esp+0x24]
    c.xmm[0] = X86Xmm{};  // 0014E108 xorps xmm0, xmm0
    W32(c.esp + 0x58u, c.eax);  // 0014E10B mov [esp+0x58], eax
    c.eax = c.esp + 0x58u;  // 0014E10F lea eax, [esp+0x58]
    W32(c.esp + 0x5Cu, c.ecx);  // 0014E113 mov [esp+0x5C], ecx
    W32(c.esp + 0x34u, c.edx);  // 0014E117 mov [esp+0x34], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014E11B movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 0014E121 mov edx, [esp+0x28]
    Push(c, c.eax);  // 0014E125 push eax
    c.ecx = c.esp + 0x74u;  // 0014E126 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0014E12A push ecx
    W32(c.esp + 0x68u, c.edx);  // 0014E12B mov [esp+0x68], edx
    CallAt(c, R32(0x922268u), 0x0014E135);  // 0014E12F call [0x00922268]
    c.edx = R32(c.esp + 0xD0u);  // 0014E135 mov edx, [esp+0xD0]
    FstpF(c, c.esp + 0x40u);  // 0014E13C fstp [esp+0x40]
    c.eax = R32(c.esp + 0x40u);  // 0014E140 mov eax, [esp+0x40]
    W32(c.esp + 0x44u, c.edx);  // 0014E144 mov [esp+0x44], edx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0014E148 movss xmm0, dword ptr [esp+0x44]
    c.esp = c.esp + 0x18u;  // 0014E14E add esp, 0x18
    W32(c.esp + 0x28u, c.eax);  // 0014E151 mov [esp+0x28], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x28u)) {  // 0014E15A jbe 0x0014E163
        c.eax = 0x1u;  // 0014E15C mov eax, 0x01
        goto loc_0014E165;  // 0014E161 jmp 0x0014E165
    }
    c.eax = 0u;  // 0014E163 xor eax, eax
loc_0014E165:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014E165 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0014E170 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0014E6FC;  // 0014E174 jnp 0x0014E6FC
    if (c.ebp == c.esi) goto loc_0014E684;  // 0014E17C jz 0x0014E684
    c.ecx = R32(0x922EE0u);  // 0014E182 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x6ECu);  // 0014E188 mov edx, [ecx+0x6EC]
    Push(c, c.edx);  // 0014E18E push edx
    CallAt(c, R32(0x922214u), 0x0014E195);  // 0014E18F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014E195 add esp, 0x04
    if (c.eax == 0) goto loc_0014E3B2;  // 0014E19A jz 0x0014E3B2
    c.edi = 0u;  // 0014E1A0 xor edi, edi
loc_0014E1A2:
    c.eax = R32(0x922EE0u);  // 0014E1A2 mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x6ECu);  // 0014E1A7 mov eax, [eax+0x6EC]
    Push(c, c.eax);  // 0014E1AD push eax
    CallAt(c, 0x0011DB20, 0x0014E1B3);  // 0014E1AE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E1B3 add esp, 0x04
    if (c.eax == 0) {  // 0014E1B8 jnz 0x0014E1BF
        c.eax = 0x922E94u;  // 0014E1BA mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 0014E1BF push 0xB0996BDC
    c.ecx = c.eax;  // 0014E1C4 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E1CB);  // 0014E1C6 call 0x0045CD50
    if (int32_t(c.edi) >= int32_t(R32(c.eax + 0x8u))) goto loc_0014E3B2;  // 0014E1CE jnl 0x0014E3B2
    Push(c, c.ecx);  // 0014E1D4 push ecx
    c.ecx = R32(0x922EE0u);  // 0014E1D5 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x6ECu);  // 0014E1DB mov edx, [ecx+0x6EC]
    c.eax = c.esp;  // 0014E1E1 mov eax, esp
    W32(c.eax, c.edx);  // 0014E1E3 mov [eax], edx
    CallAt(c, 0x00129BC0, 0x0014E1EA);  // 0014E1E5 call 0x00129BC0
    c.ebx = c.eax;  // 0014E1EA mov ebx, eax
    c.eax = R32(0x922EE0u);  // 0014E1EC mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x6ECu);  // 0014E1F1 mov eax, [eax+0x6EC]
    Push(c, c.eax);  // 0014E1F7 push eax
    CallAt(c, 0x0011DB20, 0x0014E1FD);  // 0014E1F8 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 0014E1FD add esp, 0x08
    if (c.eax == 0) {  // 0014E202 jnz 0x0014E209
        c.eax = 0x922E94u;  // 0014E204 mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 0014E209 push 0xB0996BDC
    c.ecx = c.eax;  // 0014E20E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E215);  // 0014E210 call 0x0045CD50
    c.esi = c.eax;  // 0014E215 mov esi, eax
    if (c.edi < R32(c.esi + 0x8u)) {  // 0014E21A jnb 0x0014E223
        c.ecx = R32(c.esi);  // 0014E21C mov ecx, [esi]
        c.eax = c.ecx + c.edi * 4;  // 0014E21E lea eax, [ecx+edi*4]
        goto loc_0014E237;  // 0014E221 jmp 0x0014E237
    }
    c.eax = c.edi + 0x1u;  // 0014E223 lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 0014E226 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0014E229 push edx
    Push(c, c.eax);  // 0014E22A push eax
    c.ecx = c.esi;  // 0014E22B mov ecx, esi
    CallAt(c, 0x00015A90, 0x0014E232);  // 0014E22D call 0x00015A90
    c.eax = R32(c.esi);  // 0014E232 mov eax, [esi]
    c.eax = c.eax + c.edi * 4;  // 0014E234 lea eax, [eax+edi*4]
loc_0014E237:
    c.ecx = R32(c.eax);  // 0014E237 mov ecx, [eax]
    Push(c, c.ecx);  // 0014E239 push ecx
    c.edx = c.esp + 0x9Cu;  // 0014E23A lea edx, [esp+0x9C]
    Push(c, c.edx);  // 0014E241 push edx
    CallAt(c, R32(0x922B20u), 0x0014E248);  // 0014E242 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014E248 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014E24A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014E24D mov eax, [eax+0x08]
    W32(c.esp + 0x88u, c.ecx);  // 0014E250 mov [esp+0x88], ecx
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0014E257 movss xmm0, dword ptr [esp+0x88]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0014E260 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0014E266 mov ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, c.edx);  // 0014E26A mov [esp+0x8C], edx
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0014E271 movss xmm0, dword ptr [esp+0x8C]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0014E27A movss [esp+0x1C], xmm0
    c.xmm[0] = X86Xmm{};  // 0014E280 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 0014E283 mov edx, [esp+0x1C]
    W32(c.esp + 0x90u, c.eax);  // 0014E287 mov [esp+0x90], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014E28E movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 0014E294 mov eax, [esp+0x20]
    Push(c, c.ebp);  // 0014E298 push ebp
    W32(c.esp + 0x3Cu, c.ecx);  // 0014E299 mov [esp+0x3C], ecx
    W32(c.esp + 0x40u, c.edx);  // 0014E29D mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.eax);  // 0014E2A1 mov [esp+0x44], eax
    CallAt(c, 0x0011DB20, 0x0014E2AA);  // 0014E2A5 call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 0014E2AA add esp, 0x0C
    if (c.eax == 0) {  // 0014E2AF jnz 0x0014E2B6
        c.eax = 0x922E94u;  // 0014E2B1 mov eax, 0x922E94
    }
    Push(c, 0xB0996BDCu);  // 0014E2B6 push 0xB0996BDC
    c.ecx = c.eax;  // 0014E2BB mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E2C2);  // 0014E2BD call 0x0045CD50
    c.esi = c.eax;  // 0014E2C2 mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0014E2C4 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 0014E2C9 jnbe 0x0014E2D6
        Push(c, 0x4u);  // 0014E2CB push 0x04
        Push(c, 0x1u);  // 0014E2CD push 0x01
        c.ecx = c.esi;  // 0014E2CF mov ecx, esi
        CallAt(c, 0x00015A90, 0x0014E2D6);  // 0014E2D1 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0014E2D6 mov esi, [esi]
    c.ecx = R32(c.esi);  // 0014E2D8 mov ecx, [esi]
    Push(c, c.ecx);  // 0014E2DA push ecx
    c.edx = c.esp + 0x90u;  // 0014E2DB lea edx, [esp+0x90]
    Push(c, c.edx);  // 0014E2E2 push edx
    CallAt(c, R32(0x922B20u), 0x0014E2E9);  // 0014E2E3 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014E2E9 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014E2EB mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014E2EE mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.ecx);  // 0014E2F1 mov [esp+0x5C], ecx
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0014E2F5 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x60u, c.edx);  // 0014E2FB mov [esp+0x60], edx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014E2FF movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0014E305 movss xmm0, dword ptr [esp+0x60]
    c.ecx = R32(c.esp + 0x24u);  // 0014E30B mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014E30F movss [esp+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 0014E315 xorps xmm0, xmm0
    c.edx = R32(c.esp + 0x28u);  // 0014E318 mov edx, [esp+0x28]
    W32(c.esp + 0x64u, c.eax);  // 0014E31C mov [esp+0x64], eax
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0014E320 movss [esp+0x2C], xmm0
    c.eax = R32(c.esp + 0x2Cu);  // 0014E326 mov eax, [esp+0x2C]
    W32(c.esp + 0x48u, c.edx);  // 0014E32A mov [esp+0x48], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0014E32E mov [esp+0x4C], eax
    c.edx = c.esp + 0x38u;  // 0014E332 lea edx, [esp+0x38]
    W32(c.esp + 0x44u, c.ecx);  // 0014E336 mov [esp+0x44], ecx
    c.ecx = R32(c.ebx);  // 0014E33A mov ecx, [ebx]
    Push(c, c.edx);  // 0014E33C push edx
    c.eax = c.esp + 0x48u;  // 0014E33D lea eax, [esp+0x48]
    Push(c, c.eax);  // 0014E341 push eax
    W32(c.esp + 0x3Cu, c.ecx);  // 0014E342 mov [esp+0x3C], ecx
    CallAt(c, R32(0x922268u), 0x0014E34C);  // 0014E346 call [0x00922268]
    x87_push(c, double(F(c.esp + 0x3Cu)));  // 0014E34C fld [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 0014E350 add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0014E353 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0014E355 fstp st0
    if (da > db) {  // 0014E357 jbe 0x0014E360
        c.eax = 0x1u;  // 0014E359 mov eax, 0x01
        goto loc_0014E362;  // 0014E35E jmp 0x0014E362
    }
    c.eax = 0u;  // 0014E360 xor eax, eax
loc_0014E362:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014E362 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0014E36D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0014E371 jp 0x0014E380
        c.esi = R32(c.esp + 0xB4u);  // 0014E373 mov esi, [esp+0xB4]
        c.edi = c.edi + 1u;  // 0014E37A inc edi
        goto loc_0014E1A2;  // 0014E37B jmp 0x0014E1A2
    }
    Push(c, c.ecx);  // 0014E380 push ecx
    c.ecx = R32(c.esp + 0xB0u);  // 0014E381 mov ecx, [esp+0xB0]
    c.eax = c.esp;  // 0014E388 mov eax, esp
    W32(c.eax, c.ecx);  // 0014E38A mov [eax], ecx
    CallAt(c, 0x0012EE70, 0x0014E391);  // 0014E38C call 0x0012EE70
    W32(c.eax, 0x1u);  // 0014E391 mov dword ptr [eax], 0x01
    c.eax = R32(c.esp + 0xACu);  // 0014E397 mov eax, [esp+0xAC]
    c.esp = c.esp + 0x4u;  // 0014E39E add esp, 0x04
    W32(c.eax, 0x2u);  // 0014E3A1 mov dword ptr [eax], 0x02
    c.edi = Pop(c);  // 0014E3A7 pop edi
    c.esi = Pop(c);  // 0014E3A8 pop esi
    c.ebp = Pop(c);  // 0014E3A9 pop ebp
    c.ebx = Pop(c);  // 0014E3AA pop ebx
    c.esp = c.esp + 0x94u;  // 0014E3AB add esp, 0x94
    return Ret(c);  // 0014E3B1 ret
loc_0014E3B2:
    c.edx = c.esp + 0x8Cu;  // 0014E3B2 lea edx, [esp+0x8C]
    Push(c, c.ebp);  // 0014E3B9 push ebp
    Push(c, c.edx);  // 0014E3BA push edx
    CallAt(c, R32(0x922BA0u), 0x0014E3C1);  // 0014E3BB call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0014E3C1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014E3C3 mov edx, [eax+0x04]
    c.xmm[0] = X86Xmm{};  // 0014E3C6 xorps xmm0, xmm0
    c.eax = R32(c.eax + 0x8u);  // 0014E3C9 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.edx);  // 0014E3CC mov [esp+0x48], edx
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0014E3D0 movss xmm1, dword ptr [esp+0x48]
    W32(c.esp + 0x44u, c.ecx);  // 0014E3D6 mov [esp+0x44], ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014E3DA movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0014E3E0 mov ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0014E3E4 movss [esp+0x28], xmm1
    c.edx = R32(c.esp + 0x28u);  // 0014E3EA mov edx, [esp+0x28]
    W32(c.esp + 0x38u, c.ecx);  // 0014E3EE mov [esp+0x38], ecx
    c.ecx = c.esp + 0x38u;  // 0014E3F2 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0014E3F6 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0014E3FC movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x3Cu, c.edx);  // 0014E404 mov [esp+0x3C], edx
    W32(c.esp + 0x4Cu, c.eax);  // 0014E408 mov [esp+0x4C], eax
    c.eax = R32(c.esp + 0x2Cu);  // 0014E40C mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 0014E410 push ecx
    c.edx = c.esp + 0x1Cu;  // 0014E411 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0014E415 push edx
    W32(c.esp + 0x48u, c.eax);  // 0014E416 mov [esp+0x48], eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014E41A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014E420 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014E426 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922290u), 0x0014E432);  // 0014E42C call [0x00922290]
    c.eax = R32(c.esp + 0x20u);  // 0014E432 mov eax, [esp+0x20]
    c.ecx = R32(c.esp + 0x24u);  // 0014E436 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0014E43A mov edx, [esp+0x28]
    c.esp = c.esp + 0x10u;  // 0014E43E add esp, 0x10
    W32(c.esp + 0x70u, c.eax);  // 0014E441 mov [esp+0x70], eax
    W32(c.esp + 0x74u, c.ecx);  // 0014E445 mov [esp+0x74], ecx
    W32(c.esp + 0x78u, c.edx);  // 0014E449 mov [esp+0x78], edx
    c.edi = 0u;  // 0014E44D xor edi, edi
loc_0014E450:
    Push(c, c.esi);  // 0014E450 push esi
    CallAt(c, 0x0011DB20, 0x0014E456);  // 0014E451 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E456 add esp, 0x04
    if (c.eax == 0) {  // 0014E45B jnz 0x0014E462
        c.eax = 0x922E94u;  // 0014E45D mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014E462 push 0x9ECCE58A
    c.ecx = c.eax;  // 0014E467 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E46E);  // 0014E469 call 0x0045CD50
    if (int32_t(c.edi) >= int32_t(R32(c.eax + 0x8u))) goto loc_0014E684;  // 0014E471 jnl 0x0014E684
    Push(c, c.esi);  // 0014E477 push esi
    CallAt(c, 0x0011DB20, 0x0014E47D);  // 0014E478 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014E47D add esp, 0x04
    if (c.eax == 0) {  // 0014E482 jnz 0x0014E489
        c.eax = 0x922E94u;  // 0014E484 mov eax, 0x922E94
    }
    Push(c, 0x9ECCE58Au);  // 0014E489 push 0x9ECCE58A
    c.ecx = c.eax;  // 0014E48E mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0014E495);  // 0014E490 call 0x0045CD50
    c.esi = c.eax;  // 0014E495 mov esi, eax
    if (c.edi < R32(c.esi + 0x8u)) {  // 0014E49A jnb 0x0014E4A3
        c.eax = R32(c.esi);  // 0014E49C mov eax, [esi]
        c.eax = c.eax + c.edi * 4;  // 0014E49E lea eax, [eax+edi*4]
        goto loc_0014E4B7;  // 0014E4A1 jmp 0x0014E4B7
    }
    c.eax = c.edi + 0x1u;  // 0014E4A3 lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0014E4A6 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0014E4A9 push ecx
    Push(c, c.eax);  // 0014E4AA push eax
    c.ecx = c.esi;  // 0014E4AB mov ecx, esi
    CallAt(c, 0x00015A90, 0x0014E4B2);  // 0014E4AD call 0x00015A90
    c.edx = R32(c.esi);  // 0014E4B2 mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 0014E4B4 lea eax, [edx+edi*4]
loc_0014E4B7:
    c.eax = R32(c.eax);  // 0014E4B7 mov eax, [eax]
    Push(c, c.eax);  // 0014E4B9 push eax
    c.ecx = c.esp + 0x90u;  // 0014E4BA lea ecx, [esp+0x90]
    Push(c, c.ecx);  // 0014E4C1 push ecx
    CallAt(c, R32(0x922B20u), 0x0014E4C8);  // 0014E4C2 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014E4C8 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014E4CA mov ecx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0014E4CD mov [esp+0x5C], edx
    c.edx = R32(c.eax + 0x8u);  // 0014E4D1 mov edx, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0014E4D4 movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014E4DA movss [esp+0x24], xmm0
    c.eax = R32(c.esp + 0x24u);  // 0014E4E0 mov eax, [esp+0x24]
    W32(c.esp + 0x60u, c.ecx);  // 0014E4E4 mov [esp+0x60], ecx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0014E4E8 movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014E4EE movss [esp+0x28], xmm0
    c.xmm[0] = X86Xmm{};  // 0014E4F4 xorps xmm0, xmm0
    c.ecx = R32(c.esp + 0x28u);  // 0014E4F7 mov ecx, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0014E4FB movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0014E501 movss xmm0, dword ptr [esp+0x68]
    W32(c.esp + 0x50u, c.eax);  // 0014E507 mov [esp+0x50], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 0014E50B subss xmm0, [esp+0x50]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0014E511 movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 0014E517 movss xmm0, dword ptr [esp+0x6C]
    W32(c.esp + 0x54u, c.ecx);  // 0014E51D mov [esp+0x54], ecx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x54u);  // 0014E521 subss xmm0, [esp+0x54]
    W32(c.esp + 0x64u, c.edx);  // 0014E527 mov [esp+0x64], edx
    c.edx = R32(c.esp + 0x2Cu);  // 0014E52B mov edx, [esp+0x2C]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0014E52F movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0014E535 movss xmm0, dword ptr [esp+0x70]
    c.eax = c.esp + 0x44u;  // 0014E53B lea eax, [esp+0x44]
    W32(c.esp + 0x58u, c.edx);  // 0014E53F mov [esp+0x58], edx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x58u);  // 0014E543 subss xmm0, [esp+0x58]
    Push(c, c.eax);  // 0014E549 push eax
    c.ecx = c.esp + 0x1Cu;  // 0014E54A lea ecx, [esp+0x1C]
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0014E54E movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0014E554 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0014E55C push ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0014E55D movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014E563 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0014E569 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922280u), 0x0014E575);  // 0014E56F call [0x00922280]
    c.edx = R32(c.esp + 0x20u);  // 0014E575 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 0014E579 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 0014E57D mov ecx, [esp+0x28]
    W32(c.esp + 0x40u, c.edx);  // 0014E581 mov [esp+0x40], edx
    c.edx = c.esp + 0x40u;  // 0014E585 lea edx, [esp+0x40]
    W32(c.esp + 0x44u, c.eax);  // 0014E589 mov [esp+0x44], eax
    Push(c, c.edx);  // 0014E58D push edx
    c.eax = c.esp + 0x84u;  // 0014E58E lea eax, [esp+0x84]
    Push(c, c.eax);  // 0014E595 push eax
    W32(c.esp + 0x50u, c.ecx);  // 0014E596 mov [esp+0x50], ecx
    CallAt(c, R32(0x92227Cu), 0x0014E5A0);  // 0014E59A call [0x0092227C]
    c.ebx = R32(c.esp + 0xC4u);  // 0014E5A0 mov ebx, [esp+0xC4]
    FstpF(c, c.esp + 0x40u);  // 0014E5A7 fstp [esp+0x40]
    Push(c, c.ebx);  // 0014E5AB push ebx
    CallAt(c, 0x0011DB20, 0x0014E5B1);  // 0014E5AC call 0x0011DB20
    c.esi = c.eax;  // 0014E5B1 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 0014E5B3 add esp, 0x1C
    if (c.esi == 0) {  // 0014E5B8 jnz 0x0014E5BF
        c.esi = 0x922E94u;  // 0014E5BA mov esi, 0x922E94
    }
    Push(c, 0x515816FAu);  // 0014E5BF push 0x515816FA
    c.ecx = c.esi;  // 0014E5C4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E5CB);  // 0014E5C6 call 0x0011DB70
    if (c.eax == 0) {  // 0014E5CD jnz 0x0014E5EE
        LoadSS(c, 0, R32(0x922EACu));  // 0014E5CF movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0014E5D7 movss [esp+0x2C], xmm0
        c.ecx = R32(c.esp + 0x2Cu);  // 0014E5DD mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0014E5E1 push ecx
        Push(c, 0x515816FAu);  // 0014E5E2 push 0x515816FA
        c.ecx = c.esi;  // 0014E5E7 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014E5EE);  // 0014E5E9 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0014E5EE mov edx, [eax]
    c.eax = R32(c.esp + 0x28u);  // 0014E5F0 mov eax, [esp+0x28]
    W32(c.esp + 0x7Cu, c.edx);  // 0014E5F4 mov [esp+0x7C], edx
    LoadSS(c, 0, R32(c.esp + 0x7Cu));  // 0014E5F8 movss xmm0, dword ptr [esp+0x7C]
    W32(c.esp + 0x6Cu, c.eax);  // 0014E5FE mov [esp+0x6C], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x6Cu)) {  // 0014E607 jbe 0x0014E610
        c.eax = 0x1u;  // 0014E609 mov eax, 0x01
        goto loc_0014E612;  // 0014E60E jmp 0x0014E612
    }
    c.eax = 0u;  // 0014E610 xor eax, eax
loc_0014E612:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014E612 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0014E61D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0014E621 jp 0x0014E630
        c.esi = R32(c.esp + 0xB4u);  // 0014E623 mov esi, [esp+0xB4]
        c.edi = c.edi + 1u;  // 0014E62A inc edi
        goto loc_0014E450;  // 0014E62B jmp 0x0014E450
    }
    Push(c, c.ebx);  // 0014E630 push ebx
    CallAt(c, 0x0011DB20, 0x0014E636);  // 0014E631 call 0x0011DB20
    c.esi = c.eax;  // 0014E636 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014E638 add esp, 0x04
    if (c.esi == 0) {  // 0014E63D jnz 0x0014E644
        c.esi = 0x922E94u;  // 0014E63F mov esi, 0x922E94
    }
    Push(c, 0x8C05EF86u);  // 0014E644 push 0x8C05EF86
    c.ecx = c.esi;  // 0014E649 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E650);  // 0014E64B call 0x0011DB70
    if (c.eax == 0) {  // 0014E652 jnz 0x0014E666
        c.eax = R32(0x922EC0u);  // 0014E654 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014E659 push eax
        Push(c, 0x8C05EF86u);  // 0014E65A push 0x8C05EF86
        c.ecx = c.esi;  // 0014E65F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014E666);  // 0014E661 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 0014E666 mov dword ptr [eax], 0x01
    c.eax = R32(c.esp + 0xA8u);  // 0014E66C mov eax, [esp+0xA8]
    W32(c.eax, 0x1u);  // 0014E673 mov dword ptr [eax], 0x01
    c.edi = Pop(c);  // 0014E679 pop edi
    c.esi = Pop(c);  // 0014E67A pop esi
    c.ebp = Pop(c);  // 0014E67B pop ebp
    c.ebx = Pop(c);  // 0014E67C pop ebx
    c.esp = c.esp + 0x94u;  // 0014E67D add esp, 0x94
    return Ret(c);  // 0014E683 ret
loc_0014E684:
    c.edi = R32(c.esp + 0xACu);  // 0014E684 mov edi, [esp+0xAC]
    Push(c, c.edi);  // 0014E68B push edi
    CallAt(c, 0x0011DB20, 0x0014E691);  // 0014E68C call 0x0011DB20
    c.esi = c.eax;  // 0014E691 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014E693 add esp, 0x04
    if (c.esi == 0) {  // 0014E698 jnz 0x0014E69F
        c.esi = 0x922E94u;  // 0014E69A mov esi, 0x922E94
    }
    Push(c, 0x8C05EF86u);  // 0014E69F push 0x8C05EF86
    c.ecx = c.esi;  // 0014E6A4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E6AB);  // 0014E6A6 call 0x0011DB70
    if (c.eax == 0) {  // 0014E6AD jnz 0x0014E6C1
        c.eax = R32(0x922EC0u);  // 0014E6AF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014E6B4 push eax
        Push(c, 0x8C05EF86u);  // 0014E6B5 push 0x8C05EF86
        c.ecx = c.esi;  // 0014E6BA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014E6C1);  // 0014E6BC call 0x0011EA10
    }
    Push(c, c.edi);  // 0014E6C1 push edi
    W32(c.eax, 0x0u);  // 0014E6C2 mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x0014E6CD);  // 0014E6C8 call 0x0011DB20
    c.esi = c.eax;  // 0014E6CD mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014E6CF add esp, 0x04
    if (c.esi == 0) {  // 0014E6D4 jnz 0x0014E6DB
        c.esi = 0x922E94u;  // 0014E6D6 mov esi, 0x922E94
    }
    Push(c, 0xCD84C908u);  // 0014E6DB push 0xCD84C908
    c.ecx = c.esi;  // 0014E6E0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E6E7);  // 0014E6E2 call 0x0011DB70
    if (c.eax != 0) goto loc_0014E775;  // 0014E6E9 jnz 0x0014E775
    c.eax = R32(0x922EC0u);  // 0014E6EF mov eax, [0x00922EC0]
    Push(c, c.eax);  // 0014E6F4 push eax
    Push(c, 0xCD84C908u);  // 0014E6F5 push 0xCD84C908
    goto loc_0014E76E;  // 0014E6FA jmp 0x0014E76E
loc_0014E6FC:
    c.edi = R32(c.esp + 0xACu);  // 0014E6FC mov edi, [esp+0xAC]
    Push(c, c.edi);  // 0014E703 push edi
    CallAt(c, 0x0011DB20, 0x0014E709);  // 0014E704 call 0x0011DB20
    c.esi = c.eax;  // 0014E709 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014E70B add esp, 0x04
    if (c.esi == 0) {  // 0014E710 jnz 0x0014E717
        c.esi = 0x922E94u;  // 0014E712 mov esi, 0x922E94
    }
    Push(c, 0xCD84C908u);  // 0014E717 push 0xCD84C908
    c.ecx = c.esi;  // 0014E71C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E723);  // 0014E71E call 0x0011DB70
    if (c.eax == 0) {  // 0014E725 jnz 0x0014E739
        c.eax = R32(0x922EC0u);  // 0014E727 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0014E72C push eax
        Push(c, 0xCD84C908u);  // 0014E72D push 0xCD84C908
        c.ecx = c.esi;  // 0014E732 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0014E739);  // 0014E734 call 0x0011EA10
    }
    Push(c, c.edi);  // 0014E739 push edi
    W32(c.eax, 0x0u);  // 0014E73A mov dword ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x0014E745);  // 0014E740 call 0x0011DB20
    c.esi = c.eax;  // 0014E745 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0014E747 add esp, 0x04
    if (c.esi == 0) {  // 0014E74C jnz 0x0014E753
        c.esi = 0x922E94u;  // 0014E74E mov esi, 0x922E94
    }
    Push(c, 0x8C05EF86u);  // 0014E753 push 0x8C05EF86
    c.ecx = c.esi;  // 0014E758 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0014E75F);  // 0014E75A call 0x0011DB70
    if (c.eax != 0) goto loc_0014E775;  // 0014E761 jnz 0x0014E775
    c.eax = R32(0x922EC0u);  // 0014E763 mov eax, [0x00922EC0]
    Push(c, c.eax);  // 0014E768 push eax
    Push(c, 0x8C05EF86u);  // 0014E769 push 0x8C05EF86
loc_0014E76E:
    c.ecx = c.esi;  // 0014E76E mov ecx, esi
    CallAt(c, 0x0011EA10, 0x0014E775);  // 0014E770 call 0x0011EA10
loc_0014E775:
    c.edi = Pop(c);  // 0014E775 pop edi
    c.esi = Pop(c);  // 0014E776 pop esi
    W32(c.eax, 0x0u);  // 0014E777 mov dword ptr [eax], 0x00
    c.eax = R32(c.esp + 0xA0u);  // 0014E77D mov eax, [esp+0xA0]
    c.ebp = Pop(c);  // 0014E784 pop ebp
    W32(c.eax, 0x0u);  // 0014E785 mov dword ptr [eax], 0x00
    c.ebx = Pop(c);  // 0014E78B pop ebx
    c.esp = c.esp + 0x94u;  // 0014E78C add esp, 0x94
    return Ret(c);  // 0014E792 ret
}

// BroScr_SetupStackers_2 (0014F000): (a stacker) a pile that falls when it is shot: the parts named stacker of its target made solid or not in turn, its health (script_health), its damage waited for (not that of worldspawn) until the health is used up, then the parts shown and the threads of the fall started at its place
void BroScr_SetupStackers_2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0014F000 push 0xFFFFFFFF
    Push(c, 0x36CF16u);  // 0014F002 push 0x36CF16
    c.eax = R32(c.fs_base);  // 0014F007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014F00D push eax
    W32(c.fs_base, c.esp);  // 0014F00E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 0014F015 sub esp, 0x4C
    Push(c, c.ebx);  // 0014F018 push ebx
    Push(c, c.ebp);  // 0014F019 push ebp
    c.ebp = 0u;  // 0014F01A xor ebp, ebp
    W32(c.esp + 0xCu, c.ebp);  // 0014F01C mov [esp+0x0C], ebp
    c.ecx = R32(0x922EE0u);  // 0014F020 mov ecx, [0x00922EE0]
    c.eax = R32(c.ecx + 0x314u);  // 0014F026 mov eax, [ecx+0x314]
    ua = c.eax; ub = R32(0x922EC0u);
    Push(c, c.esi);  // 0014F032 push esi
    Push(c, c.edi);  // 0014F033 push edi
    if (ua == ub) {  // 0014F034 jnz 0x0014F03C
        W32(c.ecx + 0x314u, c.ebp);  // 0014F036 mov [ecx+0x314], ebp
    }
    c.eax = R32(c.esp + 0x6Cu);  // 0014F03C mov eax, [esp+0x6C]
    c.esi = 0x1u;  // 0014F040 mov esi, 0x01
    Push(c, c.esi);  // 0014F045 push esi
    Push(c, c.eax);  // 0014F046 push eax
    CallAt(c, R32(0x92255Cu), 0x0014F04D);  // 0014F047 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 0014F04D add esp, 0x08
    W32(c.esp + 0x2Cu, c.ebp);  // 0014F050 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0014F054 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0014F058 mov [esp+0x34], ebp
    c.edi = 0u;  // 0014F05C xor edi, edi
    W32(c.esp + 0x64u, c.ebp);  // 0014F05E mov [esp+0x64], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0014F062 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0014F066 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.edi);  // 0014F06A mov [esp+0x40], edi
    c.ecx = c.esp + 0x18u;  // 0014F06E lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0014F072 push ecx
    c.ecx = c.esp + 0x70u;  // 0014F073 lea ecx, [esp+0x70]
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 0014F077 mov byte ptr [esp+0x68], 0x01
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0014F07C mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011A0D0, 0x0014F086);  // 0014F081 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x2u));  // 0014F088 mov byte ptr [esp+0x64], 0x02
    W32(c.esp + 0x14u, c.esi);  // 0014F08D mov [esp+0x14], esi
    if (ua == ub) goto loc_0014F0C4;  // 0014F091 jz 0x0014F0C4
    c.edx = c.esp + 0x1Cu;  // 0014F093 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0014F097 push edx
    c.ecx = c.esp + 0x70u;  // 0014F098 lea ecx, [esp+0x70]
    CallAt(c, 0x0011A0D0, 0x0014F0A1);  // 0014F09C call 0x0011A0D0
    c.ecx = 0x3u;  // 0014F0A1 mov ecx, 0x03
    Push(c, 0x824D34u);  // 0014F0A6 push 0x824D34
    Push(c, c.eax);  // 0014F0AB push eax
    W32(c.esp + 0x6Cu, c.ecx);  // 0014F0AC mov [esp+0x6C], ecx
    W32(c.esp + 0x1Cu, c.ecx);  // 0014F0B0 mov [esp+0x1C], ecx
    CallAt(c, 0x0011D7C0, 0x0014F0B9);  // 0014F0B4 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014F0B9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0014F0C4;  // 0014F0BE jz 0x0014F0C4
    SetLow8(c.ebx, 0x1u);  // 0014F0C0 mov bl, 0x01
    goto loc_0014F0C6;  // 0014F0C2 jmp 0x0014F0C6
loc_0014F0C4:
    SetLow8(c.ebx, 0u);  // 0014F0C4 xor bl, bl
loc_0014F0C6:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x2u;
    W32(c.esp + 0x64u, 0x2u);  // 0014F0CB mov dword ptr [esp+0x64], 0x02
    if ((ua & ub) != 0) {  // 0014F0D3 jz 0x0014F0E9
        c.eax = R32(c.esp + 0x14u);  // 0014F0D5 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFDu;  // 0014F0D9 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x1Cu;  // 0014F0DC lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 0014F0E0 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0014F0E9);  // 0014F0E4 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x1u;
    W32(c.esp + 0x64u, c.esi);  // 0014F0EE mov [esp+0x64], esi
    if ((ua & ub) != 0) {  // 0014F0F2 jz 0x0014F108
        c.eax = R32(c.esp + 0x14u);  // 0014F0F4 mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0014F0F8 and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x18u;  // 0014F0FB lea ecx, [esp+0x18]
        W32(c.esp + 0x14u, c.eax);  // 0014F0FF mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0014F108);  // 0014F103 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0014F10A jz 0x0014F116
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0014F10C mov byte ptr [esp+0x20], 0x01
        goto loc_0014F242;  // 0014F111 jmp 0x0014F242
    }
    c.eax = c.esp + 0x1Cu;  // 0014F116 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0014F11A push eax
    c.ecx = c.esp + 0x70u;  // 0014F11B lea ecx, [esp+0x70]
    CallAt(c, 0x00119E50, 0x0014F124);  // 0014F11F call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x1Cu;  // 0014F126 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0014F12A setnz bl
    CallAt(c, 0x0011D640, 0x0014F132);  // 0014F12D call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0014F242;  // 0014F134 jz 0x0014F242
    c.ecx = c.esp + 0x1Cu;  // 0014F13A lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0014F13E push ecx
    c.ecx = c.esp + 0x70u;  // 0014F13F lea ecx, [esp+0x70]
    CallAt(c, 0x00119E50, 0x0014F148);  // 0014F143 call 0x00119E50
    Push(c, c.ebp);  // 0014F148 push ebp
    c.edx = c.esp + 0x30u;  // 0014F149 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0014F14D push edx
    c.ecx = 0xD786B4Cu;  // 0014F14E mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0014F153 push ecx
    Push(c, c.eax);  // 0014F154 push eax
    W8(c.esp + 0x74u, uint8_t(0x4u));  // 0014F155 mov byte ptr [esp+0x74], 0x04
    CallAt(c, 0x0011F5D0, 0x0014F15F);  // 0014F15A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0014F15F add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0014F162 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0014F166 mov byte ptr [esp+0x64], 0x01
    CallAt(c, 0x0011D640, 0x0014F170);  // 0014F16B call 0x0011D640
    c.ecx = R32(c.esp + 0x34u);  // 0014F170 mov ecx, [esp+0x34]
    c.eax = 0u;  // 0014F174 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0014F178 setnle al
    if (c.eax == c.ebp) goto loc_0014F242;  // 0014F17D jz 0x0014F242
    c.edi = 0u;  // 0014F183 xor edi, edi
    c.esi = 0x1u;  // 0014F185 mov esi, 0x01
    // 0014F18A lea ebx, [ebx] (filler)
loc_0014F190:
    c.ebx = c.esi - 0x1u;  // 0014F190 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 0014F195 jnb 0x0014F19F
        c.eax = R32(c.esp + 0x2Cu);  // 0014F197 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 0014F19B add eax, edi
        goto loc_0014F1B4;  // 0014F19D jmp 0x0014F1B4
    }
    c.ecx = c.esi + 0x3u;  // 0014F19F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0014F1A2 push ecx
    Push(c, c.esi);  // 0014F1A3 push esi
    c.ecx = c.esp + 0x34u;  // 0014F1A4 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014F1AD);  // 0014F1A8 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0014F1AD mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 0014F1B1 lea eax, [edi+edx*1]
loc_0014F1B4:
    c.eax = R32(c.eax);  // 0014F1B4 mov eax, [eax]
    Push(c, c.eax);  // 0014F1B6 push eax
    CallAt(c, R32(0x922214u), 0x0014F1BD);  // 0014F1B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014F1BD add esp, 0x04
    if (c.eax == 0) goto loc_0014F222;  // 0014F1C2 jz 0x0014F222
    if (c.ebx < R32(c.esp + 0x34u)) {  // 0014F1C8 jnb 0x0014F1D3
        c.ecx = R32(c.esp + 0x2Cu);  // 0014F1CA mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 0014F1CE lea eax, [edi+ecx*1]
        goto loc_0014F1E7;  // 0014F1D1 jmp 0x0014F1E7
    }
    c.edx = c.esi + 0x3u;  // 0014F1D3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0014F1D6 push edx
    Push(c, c.esi);  // 0014F1D7 push esi
    c.ecx = c.esp + 0x34u;  // 0014F1D8 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014F1E1);  // 0014F1DC call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0014F1E1 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 0014F1E5 add eax, edi
loc_0014F1E7:
    c.eax = R32(c.eax);  // 0014F1E7 mov eax, [eax]
    Push(c, c.eax);  // 0014F1E9 push eax
    CallAt(c, R32(0x922568u), 0x0014F1F0);  // 0014F1EA call [0x00922568]
    c.eax = R32(c.esp + 0x38u);  // 0014F1F0 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0014F1F4 add esp, 0x04
    if (c.ebx < c.eax) {  // 0014F1F9 jnb 0x0014F204
        c.ecx = R32(c.esp + 0x2Cu);  // 0014F1FB mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 0014F1FF lea eax, [edi+ecx*1]
        goto loc_0014F218;  // 0014F202 jmp 0x0014F218
    }
    c.edx = c.esi + 0x3u;  // 0014F204 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0014F207 push edx
    Push(c, c.esi);  // 0014F208 push esi
    c.ecx = c.esp + 0x34u;  // 0014F209 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014F212);  // 0014F20D call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0014F212 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 0014F216 add eax, edi
loc_0014F218:
    Push(c, c.eax);  // 0014F218 push eax
    c.ecx = c.esp + 0x3Cu;  // 0014F219 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015B50, 0x0014F222);  // 0014F21D call 0x00015B50
loc_0014F222:
    c.ecx = R32(c.esp + 0x34u);  // 0014F222 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 0014F226 inc esi
    c.eax = 0u;  // 0014F227 xor eax, eax
    c.edi = c.edi + 0x4u;  // 0014F229 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0014F22C lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 0014F231 setl al
    if (c.eax != 0) goto loc_0014F190;  // 0014F236 jnz 0x0014F190
    c.edi = R32(c.esp + 0x40u);  // 0014F23C mov edi, [esp+0x40]
    c.ebp = 0u;  // 0014F240 xor ebp, ebp
loc_0014F242:
    c.ebx = R32(c.esp + 0x6Cu);  // 0014F242 mov ebx, [esp+0x6C]
    Push(c, c.ecx);  // 0014F246 push ecx
    c.eax = c.esp;  // 0014F247 mov eax, esp
    W32(c.eax, c.ebx);  // 0014F249 mov [eax], ebx
    c.eax = c.esp + 0x17u;  // 0014F24B lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0014F24F mov [esp+0x28], esp
    Push(c, c.eax);  // 0014F253 push eax
    c.esi = 0x1u;  // 0014F254 mov esi, 0x01
    CallAt(c, 0x00196780, 0x0014F25E);  // 0014F259 call 0x00196780
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0014F25E mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0014F260 add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0014F265 jz 0x0014F27A
        Push(c, c.ecx);  // 0014F267 push ecx
        c.eax = c.esp;  // 0014F268 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 0014F26A mov [esp+0x28], esp
        W32(c.eax, c.ebx);  // 0014F26E mov [eax], ebx
        CallAt(c, 0x00196740, 0x0014F275);  // 0014F270 call 0x00196740
        c.esi = R32(c.eax);  // 0014F275 mov esi, [eax]
        c.esp = c.esp + 0x4u;  // 0014F277 add esp, 0x04
    }
    c.ecx = R32(0x922EC0u);  // 0014F27A mov ecx, [0x00922EC0]
    c.eax = 0u;  // 0014F280 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0014F284 setnle al
    W32(c.esp + 0x1Cu, c.ecx);  // 0014F287 mov [esp+0x1C], ecx
    W32(c.esp + 0x18u, c.ebp);  // 0014F28B mov [esp+0x18], ebp
    if (c.eax == 0) goto loc_0014F369;  // 0014F291 jz 0x0014F369
    c.edi = 0xCE270885u;  // 0014F297 mov edi, 0xCE270885
    // 0014F29C lea esp, [esp] (filler)
loc_0014F2A0:
    c.edx = c.esp + 0x18u;  // 0014F2A0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0014F2A4 push edx
    c.eax = c.esp + 0x20u;  // 0014F2A5 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0014F2A9 push eax
    Push(c, c.edi);  // 0014F2AA push edi
    Push(c, c.ecx);  // 0014F2AB push ecx
    c.ecx = R32(c.esp + 0x7Cu);  // 0014F2AC mov ecx, [esp+0x7C]
    c.eax = c.esp;  // 0014F2B0 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 0014F2B2 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 0014F2B6 mov [eax], ecx
    CallAt(c, 0x0045CF40, 0x0014F2BD);  // 0014F2B8 call 0x0045CF40
    c.edx = R32(0x922EE0u);  // 0014F2BD mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F0u);  // 0014F2C3 mov eax, [edx+0x7F0]
    Push(c, c.eax);  // 0014F2C9 push eax
    CallAt(c, R32(0x922214u), 0x0014F2D0);  // 0014F2CA call [0x00922214]
    c.ebp = R32(c.esp + 0x2Cu);  // 0014F2D0 mov ebp, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 0014F2D4 add esp, 0x14
    if (c.eax == 0) goto loc_0014F352;  // 0014F2D9 jz 0x0014F352
    c.ecx = R32(0x922EE0u);  // 0014F2DB mov ecx, [0x00922EE0]
    c.eax = R32(c.ecx + 0x7F0u);  // 0014F2E1 mov eax, [ecx+0x7F0]
    Push(c, c.eax);  // 0014F2E7 push eax
    CallAt(c, R32(0x922588u), 0x0014F2EE);  // 0014F2E8 call [0x00922588]
    c.esp = c.esp + 0x4u;  // 0014F2EE add esp, 0x04
    if (c.eax == c.ebp) goto loc_0014F329;  // 0014F2F3 jz 0x0014F329
    c.edx = c.esp + 0x24u;  // 0014F2F5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0014F2F9 push edx
    c.ecx = c.esp + 0x1Cu;  // 0014F2FA lea ecx, [esp+0x1C]
    CallAt(c, 0x00119D00, 0x0014F303);  // 0014F2FE call 0x00119D00
    c.edx = R32(c.esp + 0x14u);  // 0014F303 mov edx, [esp+0x14]
    c.edx = c.edx | 0x4u;  // 0014F307 or edx, 0x04
    Push(c, 0x83A984u);  // 0014F30A push 0x83A984
    Push(c, c.eax);  // 0014F30F push eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 0014F310 mov byte ptr [esp+0x6C], 0x05
    W32(c.esp + 0x1Cu, c.edx);  // 0014F315 mov [esp+0x1C], edx
    CallAt(c, 0x0011D7C0, 0x0014F31E);  // 0014F319 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0014F31E add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0014F329;  // 0014F323 jnz 0x0014F329
    SetLow8(c.ebx, 0u);  // 0014F325 xor bl, bl
    goto loc_0014F32B;  // 0014F327 jmp 0x0014F32B
loc_0014F329:
    SetLow8(c.ebx, 0x1u);  // 0014F329 mov bl, 0x01
loc_0014F32B:
    ua = uint32_t(R8(c.esp + 0x14u)); ub = 0x4u;
    W32(c.esp + 0x64u, 0x1u);  // 0014F330 mov dword ptr [esp+0x64], 0x01
    if ((ua & ub) != 0) {  // 0014F338 jz 0x0014F34E
        c.eax = R32(c.esp + 0x14u);  // 0014F33A mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFBu;  // 0014F33E and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x24u;  // 0014F341 lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.eax);  // 0014F345 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0014F34E);  // 0014F349 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0014F356;  // 0014F350 jz 0x0014F356
loc_0014F352:
    c.esi = c.esi - R32(c.esp + 0x1Cu);  // 0014F352 sub esi, [esp+0x1C]
loc_0014F356:
    c.eax = 0u;  // 0014F356 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) > 0) ? 1u : 0u);  // 0014F35A setnle al
    if (c.eax != 0) goto loc_0014F2A0;  // 0014F35F jnz 0x0014F2A0
    c.edi = R32(c.esp + 0x40u);  // 0014F365 mov edi, [esp+0x40]
loc_0014F369:
    c.eax = 0u;  // 0014F369 xor eax, eax
    c.esi = 0u;  // 0014F36B xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 0014F36F setnle al
    if (c.eax == 0) goto loc_0014F3B7;  // 0014F374 jz 0x0014F3B7
loc_0014F376:
    if (c.esi < c.edi) {  // 0014F378 jnb 0x0014F383
        c.eax = R32(c.esp + 0x38u);  // 0014F37A mov eax, [esp+0x38]
        c.eax = c.eax + c.esi * 4;  // 0014F37E lea eax, [eax+esi*4]
        goto loc_0014F39F;  // 0014F381 jmp 0x0014F39F
    }
    c.eax = c.esi + 0x1u;  // 0014F383 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0014F386 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0014F389 push ecx
    Push(c, c.eax);  // 0014F38A push eax
    c.ecx = c.esp + 0x40u;  // 0014F38B lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014F394);  // 0014F38F call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 0014F394 mov edx, [esp+0x38]
    c.edi = R32(c.esp + 0x40u);  // 0014F398 mov edi, [esp+0x40]
    c.eax = c.edx + c.esi * 4;  // 0014F39C lea eax, [edx+esi*4]
loc_0014F39F:
    c.eax = R32(c.eax);  // 0014F39F mov eax, [eax]
    Push(c, c.eax);  // 0014F3A1 push eax
    CallAt(c, R32(0x922564u), 0x0014F3A8);  // 0014F3A2 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0014F3A8 add esp, 0x04
    c.esi = c.esi + 1u;  // 0014F3AB inc esi
    c.eax = 0u;  // 0014F3AC xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 0014F3B0 setl al
    if (c.eax != 0) goto loc_0014F376;  // 0014F3B5 jnz 0x0014F376
loc_0014F3B7:
    c.eax = c.esp + 0x50u;  // 0014F3B7 lea eax, [esp+0x50]
    Push(c, c.ebp);  // 0014F3BB push ebp
    Push(c, c.eax);  // 0014F3BC push eax
    CallAt(c, R32(0x922B20u), 0x0014F3C3);  // 0014F3BD call [0x00922B20]
    c.ecx = R32(c.eax);  // 0014F3C3 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0014F3C5 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0014F3C8 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 0014F3CB xorps xmm0, xmm0
    c.esp = c.esp + 0x8u;  // 0014F3CE add esp, 0x08
    W32(c.esp + 0x44u, c.ecx);  // 0014F3D1 mov [esp+0x44], ecx
    LoadSS(c, 1, R32(c.esp + 0x44u));  // 0014F3D5 movss xmm1, dword ptr [esp+0x44]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x4Cu, c.eax);  // 0014F3DE mov [esp+0x4C], eax
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0014F3E2 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x48u, c.edx);  // 0014F3E6 mov [esp+0x48], edx
    if (EvenParity(ua & ub)) goto loc_0014F4B0;  // 0014F3EA jp 0x0014F4B0
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0014F3F0 movss xmm1, dword ptr [esp+0x48]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0014F3F9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0014F4B0;  // 0014F3FD jp 0x0014F4B0
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0014F403 movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0014F40C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0014F4B0;  // 0014F410 jp 0x0014F4B0
    c.esi = R32(c.esp + 0x6Cu);  // 0014F416 mov esi, [esp+0x6C]
    c.ecx = c.esp + 0x50u;  // 0014F41A lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0014F41E push esi
    Push(c, c.ecx);  // 0014F41F push ecx
    CallAt(c, R32(0x922B20u), 0x0014F426);  // 0014F420 call [0x00922B20]
    c.edx = R32(c.eax);  // 0014F426 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0014F428 mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.edx);  // 0014F42B mov [esp+0x4C], edx
    c.edx = R32(c.eax + 0x8u);  // 0014F42F mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0014F432 movss xmm2, dword ptr [esp+0x4C]
    W32(c.esp + 0x54u, c.edx);  // 0014F438 mov [esp+0x54], edx
    LoadSS(c, 0, R32(c.esp + 0x54u));  // 0014F43C movss xmm0, dword ptr [esp+0x54]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83ED10u);  // 0014F442 subss xmm0, [0x0083ED10]
    W32(c.esp + 0x50u, c.ecx);  // 0014F44A mov [esp+0x50], ecx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0014F44E movss xmm1, dword ptr [esp+0x50]
    Push(c, 0x1Cu);  // 0014F454 push 0x1C
    W32(c.esp + 0x50u, c.xmm[2].u[0]);  // 0014F456 movss [esp+0x50], xmm2
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0014F45C movss [esp+0x54], xmm1
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0014F462 movss [esp+0x58], xmm0
    CallAt(c, R32(0x922928u), 0x0014F46E);  // 0014F468 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0014F46E add esp, 0x0C
    if (c.eax != 0) {  // 0014F473 jz 0x0014F4A9
        c.edx = R32(c.esp + 0x44u);  // 0014F475 mov edx, [esp+0x44]
        c.ecx = c.eax + 0xCu;  // 0014F479 lea ecx, [eax+0x0C]
        W32(c.eax, 0x8244DCu);  // 0014F47C mov dword ptr [eax], 0x8244DC
        W32(c.eax + 0x4u, 0x145E80u);  // 0014F482 mov dword ptr [eax+0x04], 0x145E80
        W32(c.eax + 0x8u, c.esi);  // 0014F489 mov [eax+0x08], esi
        W32(c.ecx, c.edx);  // 0014F48C mov [ecx], edx
        c.edx = R32(c.esp + 0x48u);  // 0014F48E mov edx, [esp+0x48]
        W32(c.ecx + 0x4u, c.edx);  // 0014F492 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x4Cu);  // 0014F495 mov edx, [esp+0x4C]
        Push(c, 0x0u);  // 0014F499 push 0x00
        W32(c.ecx + 0x8u, c.edx);  // 0014F49B mov [ecx+0x08], edx
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x24u)));  // 0014F49E mov cl, byte ptr [esp+0x24]
        Push(c, c.eax);  // 0014F4A2 push eax
        W8(c.eax + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0014F4A3 mov byte ptr [eax+0x18], cl
        Push(c, c.esi);  // 0014F4A6 push esi
        goto loc_0014F505;  // 0014F4A7 jmp 0x0014F505
    }
    c.eax = 0u;  // 0014F4A9 xor eax, eax
    Push(c, c.eax);  // 0014F4AB push eax
    Push(c, c.eax);  // 0014F4AC push eax
    Push(c, c.esi);  // 0014F4AD push esi
    goto loc_0014F505;  // 0014F4AE jmp 0x0014F505
loc_0014F4B0:
    c.edx = c.esp + 0x50u;  // 0014F4B0 lea edx, [esp+0x50]
    Push(c, c.ebp);  // 0014F4B4 push ebp
    Push(c, c.edx);  // 0014F4B5 push edx
    CallAt(c, R32(0x922B20u), 0x0014F4BC);  // 0014F4B6 call [0x00922B20]
    c.esi = R32(c.eax);  // 0014F4BC mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 0014F4BE mov edi, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 0014F4C1 mov ebp, [eax+0x08]
    Push(c, 0x1Cu);  // 0014F4C4 push 0x1C
    CallAt(c, R32(0x922928u), 0x0014F4CC);  // 0014F4C6 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0014F4CC add esp, 0x0C
    if (c.eax != 0) {  // 0014F4D1 jz 0x0014F4FB
        c.ecx = R32(c.esp + 0x6Cu);  // 0014F4D3 mov ecx, [esp+0x6C]
        c.edx = c.eax + 0xCu;  // 0014F4D7 lea edx, [eax+0x0C]
        W32(c.eax, 0x8244DCu);  // 0014F4DA mov dword ptr [eax], 0x8244DC
        W32(c.eax + 0x4u, 0x145E80u);  // 0014F4E0 mov dword ptr [eax+0x04], 0x145E80
        W32(c.eax + 0x8u, c.ecx);  // 0014F4E7 mov [eax+0x08], ecx
        SetLow8(c.ecx, uint32_t(R8(c.esp + 0x20u)));  // 0014F4EA mov cl, byte ptr [esp+0x20]
        W32(c.edx, c.esi);  // 0014F4EE mov [edx], esi
        W32(c.edx + 0x4u, c.edi);  // 0014F4F0 mov [edx+0x04], edi
        W32(c.edx + 0x8u, c.ebp);  // 0014F4F3 mov [edx+0x08], ebp
        W8(c.eax + 0x18u, uint8_t((c.ecx & 0xFF)));  // 0014F4F6 mov byte ptr [eax+0x18], cl
        goto loc_0014F4FD;  // 0014F4F9 jmp 0x0014F4FD
    }
    c.eax = 0u;  // 0014F4FB xor eax, eax
loc_0014F4FD:
    c.edx = R32(c.esp + 0x6Cu);  // 0014F4FD mov edx, [esp+0x6C]
    Push(c, 0x0u);  // 0014F501 push 0x00
    Push(c, c.eax);  // 0014F503 push eax
    Push(c, c.edx);  // 0014F504 push edx
loc_0014F505:
    Push(c, 0x0u);  // 0014F505 push 0x00
    Push(c, 0x0u);  // 0014F507 push 0x00
    Push(c, 0x0u);  // 0014F509 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014F511);  // 0014F50B call [0x0092216C]
    c.eax = R32(c.esp + 0x50u);  // 0014F511 mov eax, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 0014F515 add esp, 0x18
    ua = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x0u));  // 0014F51A mov byte ptr [esp+0x64], 0x00
    if (ua != 0) {  // 0014F51F jz 0x0014F52A
        Push(c, c.eax);  // 0014F521 push eax
        CallAt(c, 0x002F5E10, 0x0014F527);  // 0014F522 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014F527 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0014F52A mov eax, [esp+0x2C]
    ua = c.eax;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 0014F530 mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua != 0) {  // 0014F538 jz 0x0014F543
        Push(c, c.eax);  // 0014F53A push eax
        CallAt(c, 0x002F5E10, 0x0014F540);  // 0014F53B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014F540 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x5Cu);  // 0014F543 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 0014F547 pop edi
    c.esi = Pop(c);  // 0014F548 pop esi
    c.ebp = Pop(c);  // 0014F549 pop ebp
    W32(c.fs_base, c.ecx);  // 0014F54A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014F551 pop ebx
    c.esp = c.esp + 0x58u;  // 0014F552 add esp, 0x58
    return Ret(c);  // 0014F555 ret
}

// BroScr_SetupStackers (0014F560): (a stacker) a pile that falls when its trigger is used: the parts named stacker of its targets gathered and made solid or not, the trigger waited for, then the parts shown, the threads of the fall started at its place, and the trigger deleted
void BroScr_SetupStackers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0014F560 push 0xFFFFFFFF
    Push(c, 0x36CF82u);  // 0014F562 push 0x36CF82
    c.eax = R32(c.fs_base);  // 0014F567 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014F56D push eax
    W32(c.fs_base, c.esp);  // 0014F56E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x64u;  // 0014F575 sub esp, 0x64
    Push(c, c.ebx);  // 0014F578 push ebx
    Push(c, c.ebp);  // 0014F579 push ebp
    Push(c, c.esi);  // 0014F57A push esi
    Push(c, c.edi);  // 0014F57B push edi
    c.eax = c.esp + 0x18u;  // 0014F57C lea eax, [esp+0x18]
    c.edi = 0u;  // 0014F580 xor edi, edi
    Push(c, c.eax);  // 0014F582 push eax
    c.ecx = c.esp + 0x88u;  // 0014F583 lea ecx, [esp+0x88]
    W32(c.esp + 0x18u, c.edi);  // 0014F58A mov [esp+0x18], edi
    CallAt(c, 0x00119E50, 0x0014F593);  // 0014F58E call 0x00119E50
    ua = R32(c.eax); ub = c.edi;
    c.ecx = c.esp + 0x18u;  // 0014F595 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0014F599 setz bl
    CallAt(c, 0x0011D640, 0x0014F5A1);  // 0014F59C call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0014F5A3 jz 0x0014F5B8
        c.ecx = R32(c.esp + 0x84u);  // 0014F5A5 mov ecx, [esp+0x84]
        Push(c, c.ecx);  // 0014F5AC push ecx
        CallAt(c, R32(0x922540u), 0x0014F5B3);  // 0014F5AD call [0x00922540]
        goto loc_0014FB50;  // 0014F5B3 jmp 0x0014FB50
    }
    c.eax = R32(0x922EE0u);  // 0014F5B8 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x314u);  // 0014F5BD mov ecx, [eax+0x314]
    if (c.ecx == R32(0x922EC0u)) {  // 0014F5C9 jnz 0x0014F5D1
        W32(c.eax + 0x314u, c.edi);  // 0014F5CB mov [eax+0x314], edi
    }
    W32(c.esp + 0x2Cu, c.edi);  // 0014F5D1 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 0014F5D5 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0014F5D9 mov [esp+0x34], edi
    c.edx = c.esp + 0x18u;  // 0014F5DD lea edx, [esp+0x18]
    Push(c, c.edx);  // 0014F5E1 push edx
    c.ecx = c.esp + 0x88u;  // 0014F5E2 lea ecx, [esp+0x88]
    W32(c.esp + 0x80u, c.edi);  // 0014F5E9 mov [esp+0x80], edi
    CallAt(c, 0x00119E50, 0x0014F5F5);  // 0014F5F0 call 0x00119E50
    Push(c, c.edi);  // 0014F5F5 push edi
    c.edx = c.esp + 0x30u;  // 0014F5F6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0014F5FA push edx
    c.ecx = 0xD786B4Cu;  // 0014F5FB mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0014F600 push ecx
    Push(c, c.eax);  // 0014F601 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x1u));  // 0014F602 mov byte ptr [esp+0x8C], 0x01
    CallAt(c, 0x0011F5D0, 0x0014F60F);  // 0014F60A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0014F60F add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0014F612 lea ecx, [esp+0x18]
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0014F616 mov byte ptr [esp+0x7C], 0x00
    CallAt(c, 0x0011D640, 0x0014F620);  // 0014F61B call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 0014F620 mov eax, [esp+0x34]
    if (c.eax == c.edi) {  // 0014F626 jnz 0x0014F63B
        c.eax = R32(c.esp + 0x84u);  // 0014F628 mov eax, [esp+0x84]
        Push(c, c.eax);  // 0014F62F push eax
        CallAt(c, R32(0x922540u), 0x0014F636);  // 0014F630 call [0x00922540]
        goto loc_0014FB37;  // 0014F636 jmp 0x0014FB37
    }
    W32(c.esp + 0x38u, c.edi);  // 0014F63B mov [esp+0x38], edi
    W32(c.esp + 0x3Cu, c.edi);  // 0014F63F mov [esp+0x3C], edi
    W32(c.esp + 0x40u, c.edi);  // 0014F643 mov [esp+0x40], edi
    c.ebp = 0u;  // 0014F647 xor ebp, ebp
    W32(c.esp + 0x50u, c.edi);  // 0014F649 mov [esp+0x50], edi
    W32(c.esp + 0x54u, c.edi);  // 0014F64D mov [esp+0x54], edi
    W32(c.esp + 0x58u, c.ebp);  // 0014F651 mov [esp+0x58], ebp
    W32(c.esp + 0x44u, c.edi);  // 0014F655 mov [esp+0x44], edi
    W32(c.esp + 0x48u, c.edi);  // 0014F659 mov [esp+0x48], edi
    W32(c.esp + 0x4Cu, c.edi);  // 0014F65D mov [esp+0x4C], edi
    c.esi = 0u;  // 0014F661 xor esi, esi
    c.ecx = 0u;  // 0014F663 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0014F667 setnle cl
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0014F66A mov byte ptr [esp+0x7C], 0x04
    W32(c.esp + 0x18u, c.esi);  // 0014F66F mov [esp+0x18], esi
    if (c.ecx == c.edi) goto loc_0014F960;  // 0014F675 jz 0x0014F960
    goto loc_0014F680;  // 0014F67B jmp 0x0014F680
loc_0014F680:
    if (c.esi < c.eax) {  // 0014F682 jnb 0x0014F68D
        c.ecx = R32(c.esp + 0x2Cu);  // 0014F684 mov ecx, [esp+0x2C]
        c.eax = c.ecx + c.esi * 4;  // 0014F688 lea eax, [ecx+esi*4]
        goto loc_0014F6A5;  // 0014F68B jmp 0x0014F6A5
    }
    c.eax = c.esi + 0x1u;  // 0014F68D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0014F690 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0014F693 push edx
    Push(c, c.eax);  // 0014F694 push eax
    c.ecx = c.esp + 0x34u;  // 0014F695 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014F69E);  // 0014F699 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0014F69E mov eax, [esp+0x2C]
    c.eax = c.eax + c.esi * 4;  // 0014F6A2 lea eax, [eax+esi*4]
loc_0014F6A5:
    c.ecx = R32(c.eax);  // 0014F6A5 mov ecx, [eax]
    Push(c, c.ecx);  // 0014F6A7 push ecx
    CallAt(c, R32(0x922214u), 0x0014F6AE);  // 0014F6A8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014F6AE add esp, 0x04
    if (c.eax == 0) goto loc_0014F6F2;  // 0014F6B3 jz 0x0014F6F2
    if (c.esi >= R32(c.esp + 0x34u)) {  // 0014F6B9 jb 0x0014F6CC
        c.eax = c.esi + 0x1u;  // 0014F6BB lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0014F6BE lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0014F6C1 push ecx
        Push(c, c.eax);  // 0014F6C2 push eax
        c.ecx = c.esp + 0x34u;  // 0014F6C3 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x0014F6CC);  // 0014F6C7 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0014F6CC mov edx, [esp+0x2C]
    c.eax = c.esp + 0x1Cu;  // 0014F6D0 lea eax, [esp+0x1C]
    c.ecx = c.edx + c.esi * 4;  // 0014F6D4 lea ecx, [edx+esi*4]
    Push(c, c.eax);  // 0014F6D7 push eax
    CallAt(c, 0x00119E50, 0x0014F6DD);  // 0014F6D8 call 0x00119E50
    c.edx = R32(c.esp + 0x14u);  // 0014F6DD mov edx, [esp+0x14]
    c.ecx = R32(c.eax);  // 0014F6E1 mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 0014F6E3 or edx, 0x01
    ua = c.ecx; ub = c.edi;
    W32(c.esp + 0x14u, c.edx);  // 0014F6E8 mov [esp+0x14], edx
    if (ua == ub) goto loc_0014F6F2;  // 0014F6EC jz 0x0014F6F2
    SetLow8(c.ebx, 0u);  // 0014F6EE xor bl, bl
    goto loc_0014F6F4;  // 0014F6F0 jmp 0x0014F6F4
loc_0014F6F2:
    SetLow8(c.ebx, 0x1u);  // 0014F6F2 mov bl, 0x01
loc_0014F6F4:
    if ((uint32_t(R8(c.esp + 0x14u)) & 0x1u) != 0) {  // 0014F6F9 jz 0x0014F70F
        c.eax = R32(c.esp + 0x14u);  // 0014F6FB mov eax, [esp+0x14]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0014F6FF and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x1Cu;  // 0014F702 lea ecx, [esp+0x1C]
        W32(c.esp + 0x14u, c.eax);  // 0014F706 mov [esp+0x14], eax
        CallAt(c, 0x0011D640, 0x0014F70F);  // 0014F70A call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) goto loc_0014F948;  // 0014F711 jnz 0x0014F948
    c.ecx = c.esp + 0x24u;  // 0014F717 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0014F71B push ecx
    c.ecx = c.esp + 0x88u;  // 0014F71C lea ecx, [esp+0x88]
    CallAt(c, 0x0011A0D0, 0x0014F728);  // 0014F723 call 0x0011A0D0
    c.ebx = R32(c.esp + 0x14u);  // 0014F728 mov ebx, [esp+0x14]
    c.ecx = R32(c.eax);  // 0014F72C mov ecx, [eax]
    c.ebx = c.ebx | 0x2u;  // 0014F72E or ebx, 0x02
    ua = c.ecx; ub = c.edi;
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 0014F733 mov byte ptr [esp+0x7C], 0x05
    W32(c.esp + 0x14u, c.ebx);  // 0014F738 mov [esp+0x14], ebx
    if (ua != ub) {  // 0014F73C jz 0x0014F778
        c.edx = c.esp + 0x20u;  // 0014F73E lea edx, [esp+0x20]
        Push(c, c.edx);  // 0014F742 push edx
        c.ecx = c.esp + 0x88u;  // 0014F743 lea ecx, [esp+0x88]
        CallAt(c, 0x0011A0D0, 0x0014F74F);  // 0014F74A call 0x0011A0D0
        Push(c, 0x824D34u);  // 0014F74F push 0x824D34
        c.ebx = c.ebx | 0x4u;  // 0014F754 or ebx, 0x04
        Push(c, c.eax);  // 0014F757 push eax
        W32(c.esp + 0x84u, 0x6u);  // 0014F758 mov dword ptr [esp+0x84], 0x06
        W32(c.esp + 0x1Cu, c.ebx);  // 0014F763 mov [esp+0x1C], ebx
        CallAt(c, 0x0011D7C0, 0x0014F76C);  // 0014F767 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0014F76C add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 0014F771 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_0014F77D;  // 0014F776 jnz 0x0014F77D
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 0014F778 mov byte ptr [esp+0x13], 0x00
loc_0014F77D:
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x7Cu, 0x5u);  // 0014F780 mov dword ptr [esp+0x7C], 0x05
    if ((ua & ub) != 0) {  // 0014F788 jz 0x0014F79A
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 0014F78A and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x20u;  // 0014F78D lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.ebx);  // 0014F791 mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0014F79A);  // 0014F795 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x7Cu, 0x4u);  // 0014F79D mov dword ptr [esp+0x7C], 0x04
    if ((ua & ub) != 0) {  // 0014F7A5 jz 0x0014F7B7
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0014F7A7 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x24u;  // 0014F7AA lea ecx, [esp+0x24]
        W32(c.esp + 0x14u, c.ebx);  // 0014F7AE mov [esp+0x14], ebx
        CallAt(c, 0x0011D640, 0x0014F7B7);  // 0014F7B2 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0014F7B7 mov al, byte ptr [esp+0x13]
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4Cu);  // 0014F7BD mov eax, [esp+0x4C]
    if (ua != 0) {  // 0014F7C1 jz 0x0014F7F5
        if (c.esi < c.eax) {  // 0014F7C5 jnb 0x0014F7D5
            c.eax = R32(c.esp + 0x44u);  // 0014F7C7 mov eax, [esp+0x44]
            c.eax = c.eax + c.esi;  // 0014F7CB add eax, esi
            W8(c.eax, uint8_t(0x1u));  // 0014F7CD mov byte ptr [eax], 0x01
            goto loc_0014F948;  // 0014F7D0 jmp 0x0014F948
        }
        c.eax = c.esi + 0x1u;  // 0014F7D5 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0014F7D8 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0014F7DB push ecx
        Push(c, c.eax);  // 0014F7DC push eax
        c.ecx = c.esp + 0x4Cu;  // 0014F7DD lea ecx, [esp+0x4C]
        CallAt(c, 0x0017BAA0, 0x0014F7E6);  // 0014F7E1 call 0x0017BAA0
        c.edx = R32(c.esp + 0x44u);  // 0014F7E6 mov edx, [esp+0x44]
        c.eax = c.esi + c.edx * 1;  // 0014F7EA lea eax, [esi+edx*1]
        W8(c.eax, uint8_t(0x1u));  // 0014F7ED mov byte ptr [eax], 0x01
        goto loc_0014F948;  // 0014F7F0 jmp 0x0014F948
    }
    if (c.esi < c.eax) {  // 0014F7F7 jnb 0x0014F801
        c.eax = R32(c.esp + 0x44u);  // 0014F7F9 mov eax, [esp+0x44]
        c.eax = c.eax + c.esi;  // 0014F7FD add eax, esi
        goto loc_0014F819;  // 0014F7FF jmp 0x0014F819
    }
    c.eax = c.esi + 0x1u;  // 0014F801 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0014F804 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0014F807 push ecx
    Push(c, c.eax);  // 0014F808 push eax
    c.ecx = c.esp + 0x4Cu;  // 0014F809 lea ecx, [esp+0x4C]
    CallAt(c, 0x0017BAA0, 0x0014F812);  // 0014F80D call 0x0017BAA0
    c.edx = R32(c.esp + 0x44u);  // 0014F812 mov edx, [esp+0x44]
    c.eax = c.esi + c.edx * 1;  // 0014F816 lea eax, [esi+edx*1]
loc_0014F819:
    W8(c.eax, uint8_t(0x0u));  // 0014F819 mov byte ptr [eax], 0x00
    if (c.esi < R32(c.esp + 0x34u)) {  // 0014F820 jnb 0x0014F82B
        c.eax = R32(c.esp + 0x2Cu);  // 0014F822 mov eax, [esp+0x2C]
        c.ecx = c.eax + c.esi * 4;  // 0014F826 lea ecx, [eax+esi*4]
        goto loc_0014F843;  // 0014F829 jmp 0x0014F843
    }
    c.eax = c.esi + 0x1u;  // 0014F82B lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0014F82E lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0014F831 push ecx
    Push(c, c.eax);  // 0014F832 push eax
    c.ecx = c.esp + 0x34u;  // 0014F833 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014F83C);  // 0014F837 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0014F83C mov edx, [esp+0x2C]
    c.ecx = c.edx + c.esi * 4;  // 0014F840 lea ecx, [edx+esi*4]
loc_0014F843:
    c.eax = c.esp + 0x28u;  // 0014F843 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0014F847 push eax
    CallAt(c, 0x00119E50, 0x0014F84D);  // 0014F848 call 0x00119E50
    Push(c, c.edi);  // 0014F84D push edi
    c.edx = c.esp + 0x3Cu;  // 0014F84E lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0014F852 push edx
    c.ecx = 0xD786B4Cu;  // 0014F853 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0014F858 push ecx
    Push(c, c.eax);  // 0014F859 push eax
    W8(c.esp + 0x8Cu, uint8_t(0x7u));  // 0014F85A mov byte ptr [esp+0x8C], 0x07
    CallAt(c, 0x0011F5D0, 0x0014F867);  // 0014F862 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0014F867 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 0014F86A lea ecx, [esp+0x28]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0014F86E mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011D640, 0x0014F878);  // 0014F873 call 0x0011D640
    c.eax = R32(c.esp + 0x40u);  // 0014F878 mov eax, [esp+0x40]
    c.ecx = 0u;  // 0014F87C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 0014F880 setnle cl
    if (c.ecx == c.edi) goto loc_0014F948;  // 0014F885 jz 0x0014F948
    c.esi = 0x1u;  // 0014F88B mov esi, 0x01
loc_0014F890:
    c.ebp = c.esi - 0x1u;  // 0014F890 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 0014F895 jnb 0x0014F89F
        c.eax = R32(c.esp + 0x38u);  // 0014F897 mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 0014F89B add eax, edi
        goto loc_0014F8B4;  // 0014F89D jmp 0x0014F8B4
    }
    c.ecx = c.esi + 0x3u;  // 0014F89F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0014F8A2 push ecx
    Push(c, c.esi);  // 0014F8A3 push esi
    c.ecx = c.esp + 0x40u;  // 0014F8A4 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014F8AD);  // 0014F8A8 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 0014F8AD mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 0014F8B1 lea eax, [edi+edx*1]
loc_0014F8B4:
    c.eax = R32(c.eax);  // 0014F8B4 mov eax, [eax]
    Push(c, c.eax);  // 0014F8B6 push eax
    CallAt(c, R32(0x922214u), 0x0014F8BD);  // 0014F8B7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014F8BD add esp, 0x04
    if (c.eax == 0) goto loc_0014F922;  // 0014F8C2 jz 0x0014F922
    if (c.ebp < R32(c.esp + 0x40u)) {  // 0014F8C8 jnb 0x0014F8D3
        c.ecx = R32(c.esp + 0x38u);  // 0014F8CA mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 0014F8CE lea eax, [edi+ecx*1]
        goto loc_0014F8E7;  // 0014F8D1 jmp 0x0014F8E7
    }
    c.edx = c.esi + 0x3u;  // 0014F8D3 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0014F8D6 push edx
    Push(c, c.esi);  // 0014F8D7 push esi
    c.ecx = c.esp + 0x40u;  // 0014F8D8 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014F8E1);  // 0014F8DC call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0014F8E1 mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 0014F8E5 add eax, edi
loc_0014F8E7:
    c.eax = R32(c.eax);  // 0014F8E7 mov eax, [eax]
    Push(c, c.eax);  // 0014F8E9 push eax
    CallAt(c, R32(0x922568u), 0x0014F8F0);  // 0014F8EA call [0x00922568]
    c.eax = R32(c.esp + 0x44u);  // 0014F8F0 mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 0014F8F4 add esp, 0x04
    if (c.ebp < c.eax) {  // 0014F8F9 jnb 0x0014F904
        c.ecx = R32(c.esp + 0x38u);  // 0014F8FB mov ecx, [esp+0x38]
        c.eax = c.edi + c.ecx * 1;  // 0014F8FF lea eax, [edi+ecx*1]
        goto loc_0014F918;  // 0014F902 jmp 0x0014F918
    }
    c.edx = c.esi + 0x3u;  // 0014F904 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0014F907 push edx
    Push(c, c.esi);  // 0014F908 push esi
    c.ecx = c.esp + 0x40u;  // 0014F909 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0014F912);  // 0014F90D call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0014F912 mov eax, [esp+0x38]
    c.eax = c.eax + c.edi;  // 0014F916 add eax, edi
loc_0014F918:
    Push(c, c.eax);  // 0014F918 push eax
    c.ecx = c.esp + 0x54u;  // 0014F919 lea ecx, [esp+0x54]
    CallAt(c, 0x00015B50, 0x0014F922);  // 0014F91D call 0x00015B50
loc_0014F922:
    c.eax = R32(c.esp + 0x40u);  // 0014F922 mov eax, [esp+0x40]
    c.esi = c.esi + 1u;  // 0014F926 inc esi
    c.edx = 0u;  // 0014F927 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 0014F929 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 0014F92C add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0014F931 setl dl
    c.ecx = c.edx;  // 0014F934 mov ecx, edx
    if (c.ecx != 0) goto loc_0014F890;  // 0014F938 jnz 0x0014F890
    c.ebp = R32(c.esp + 0x58u);  // 0014F93E mov ebp, [esp+0x58]
    c.esi = R32(c.esp + 0x18u);  // 0014F942 mov esi, [esp+0x18]
    c.edi = 0u;  // 0014F946 xor edi, edi
loc_0014F948:
    c.eax = R32(c.esp + 0x34u);  // 0014F948 mov eax, [esp+0x34]
    c.esi = c.esi + 1u;  // 0014F94C inc esi
    c.ecx = 0u;  // 0014F94D xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0014F951 setl cl
    W32(c.esp + 0x18u, c.esi);  // 0014F954 mov [esp+0x18], esi
    if (c.ecx != c.edi) goto loc_0014F680;  // 0014F95A jnz 0x0014F680
loc_0014F960:
    c.edx = R32(c.esp + 0x84u);  // 0014F960 mov edx, [esp+0x84]
    c.ecx = c.esp + 0x18u;  // 0014F967 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0014F96B push ecx
    c.eax = 0xE2A210CFu;  // 0014F96C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0014F971 push eax
    Push(c, c.ecx);  // 0014F972 push ecx
    c.eax = c.esp;  // 0014F973 mov eax, esp
    W32(c.esp + 0x24u, c.edi);  // 0014F975 mov [esp+0x24], edi
    W32(c.esp + 0x34u, c.esp);  // 0014F979 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0014F97D mov [eax], edx
    CallAt(c, 0x004B1590, 0x0014F984);  // 0014F97F call 0x004B1590
    c.eax = 0u;  // 0014F984 xor eax, eax
    c.esp = c.esp + 0xCu;  // 0014F986 add esp, 0x0C
    c.esi = 0u;  // 0014F989 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebp) > int32_t(c.edi)) ? 1u : 0u);  // 0014F98D setnle al
    if (c.eax == c.edi) goto loc_0014F9D5;  // 0014F992 jz 0x0014F9D5
loc_0014F994:
    if (c.esi < c.ebp) {  // 0014F996 jnb 0x0014F9A1
        c.eax = R32(c.esp + 0x50u);  // 0014F998 mov eax, [esp+0x50]
        c.eax = c.eax + c.esi * 4;  // 0014F99C lea eax, [eax+esi*4]
        goto loc_0014F9BD;  // 0014F99F jmp 0x0014F9BD
    }
    c.eax = c.esi + 0x1u;  // 0014F9A1 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0014F9A4 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0014F9A7 push ecx
    Push(c, c.eax);  // 0014F9A8 push eax
    c.ecx = c.esp + 0x58u;  // 0014F9A9 lea ecx, [esp+0x58]
    CallAt(c, 0x00015A90, 0x0014F9B2);  // 0014F9AD call 0x00015A90
    c.edx = R32(c.esp + 0x50u);  // 0014F9B2 mov edx, [esp+0x50]
    c.ebp = R32(c.esp + 0x58u);  // 0014F9B6 mov ebp, [esp+0x58]
    c.eax = c.edx + c.esi * 4;  // 0014F9BA lea eax, [edx+esi*4]
loc_0014F9BD:
    c.eax = R32(c.eax);  // 0014F9BD mov eax, [eax]
    Push(c, c.eax);  // 0014F9BF push eax
    CallAt(c, R32(0x922564u), 0x0014F9C6);  // 0014F9C0 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0014F9C6 add esp, 0x04
    c.esi = c.esi + 1u;  // 0014F9C9 inc esi
    c.eax = 0u;  // 0014F9CA xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebp)) ? 1u : 0u);  // 0014F9CE setl al
    if (c.eax != c.edi) goto loc_0014F994;  // 0014F9D3 jnz 0x0014F994
loc_0014F9D5:
    c.ecx = R32(c.esp + 0x34u);  // 0014F9D5 mov ecx, [esp+0x34]
    c.eax = 0u;  // 0014F9D9 xor eax, eax
    c.esi = 0u;  // 0014F9DB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0014F9DF setnle al
    if (c.eax == c.edi) goto loc_0014FAE7;  // 0014F9E4 jz 0x0014FAE7
    // 0014F9EA lea ebx, [ebx] (filler)
loc_0014F9F0:
    if (c.esi < c.ecx) {  // 0014F9F2 jnb 0x0014F9FD
        c.eax = R32(c.esp + 0x2Cu);  // 0014F9F4 mov eax, [esp+0x2C]
        c.eax = c.eax + c.esi * 4;  // 0014F9F8 lea eax, [eax+esi*4]
        goto loc_0014FA15;  // 0014F9FB jmp 0x0014FA15
    }
    c.eax = c.esi + 0x1u;  // 0014F9FD lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0014FA00 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0014FA03 push ecx
    Push(c, c.eax);  // 0014FA04 push eax
    c.ecx = c.esp + 0x34u;  // 0014FA05 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0014FA0E);  // 0014FA09 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0014FA0E mov edx, [esp+0x2C]
    c.eax = c.edx + c.esi * 4;  // 0014FA12 lea eax, [edx+esi*4]
loc_0014FA15:
    c.eax = R32(c.eax);  // 0014FA15 mov eax, [eax]
    Push(c, c.eax);  // 0014FA17 push eax
    CallAt(c, R32(0x922214u), 0x0014FA1E);  // 0014FA18 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0014FA1E add esp, 0x04
    if (c.eax == 0) goto loc_0014FAD3;  // 0014FA23 jz 0x0014FAD3
    if (c.esi >= R32(c.esp + 0x4Cu)) {  // 0014FA2D jb 0x0014FA40
        c.eax = c.esi + 0x1u;  // 0014FA2F lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0014FA32 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0014FA35 push ecx
        Push(c, c.eax);  // 0014FA36 push eax
        c.ecx = c.esp + 0x4Cu;  // 0014FA37 lea ecx, [esp+0x4C]
        CallAt(c, 0x0017BAA0, 0x0014FA40);  // 0014FA3B call 0x0017BAA0
    }
    c.edx = R32(c.esp + 0x18u);  // 0014FA40 mov edx, [esp+0x18]
    Push(c, c.edx);  // 0014FA44 push edx
    c.eax = c.esp + 0x6Cu;  // 0014FA45 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0014FA49 push eax
    CallAt(c, R32(0x922B20u), 0x0014FA50);  // 0014FA4A call [0x00922B20]
    c.ecx = R32(c.eax + 0x8u);  // 0014FA50 mov ecx, [eax+0x08]
    c.ebp = R32(c.eax);  // 0014FA53 mov ebp, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 0014FA55 mov ebx, [eax+0x04]
    c.eax = R32(c.esp + 0x3Cu);  // 0014FA58 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 0014FA5C add esp, 0x08
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x64u, c.ecx);  // 0014FA61 mov [esp+0x64], ecx
    if (ua >= ub) {  // 0014FA65 jb 0x0014FA78
        c.eax = c.esi + 0x1u;  // 0014FA67 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 0014FA6A lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 0014FA6D push ecx
        Push(c, c.eax);  // 0014FA6E push eax
        c.ecx = c.esp + 0x34u;  // 0014FA6F lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x0014FA78);  // 0014FA73 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x2Cu);  // 0014FA78 mov edx, [esp+0x2C]
    c.edi = R32(c.edx + c.esi * 4);  // 0014FA7C mov edi, [edx+esi*4]
    c.eax = c.edx + c.esi * 4;  // 0014FA7F lea eax, [edx+esi*4]
    Push(c, 0x1Cu);  // 0014FA82 push 0x1C
    CallAt(c, R32(0x922928u), 0x0014FA8A);  // 0014FA84 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0014FA8A add esp, 0x04
    if (c.eax != 0) {  // 0014FA8F jz 0x0014FABC
        c.edx = R32(c.esp + 0x64u);  // 0014FA91 mov edx, [esp+0x64]
        W32(c.eax, 0x8244DCu);  // 0014FA95 mov dword ptr [eax], 0x8244DC
        W32(c.eax + 0x4u, 0x145E80u);  // 0014FA9B mov dword ptr [eax+0x04], 0x145E80
        W32(c.eax + 0x8u, c.edi);  // 0014FAA2 mov [eax+0x08], edi
        c.ecx = c.eax + 0xCu;  // 0014FAA5 lea ecx, [eax+0x0C]
        W32(c.ecx, c.ebp);  // 0014FAA8 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebx);  // 0014FAAA mov [ecx+0x04], ebx
        W32(c.ecx + 0x8u, c.edx);  // 0014FAAD mov [ecx+0x08], edx
        c.ecx = R32(c.esp + 0x44u);  // 0014FAB0 mov ecx, [esp+0x44]
        SetLow8(c.edx, uint32_t(R8(c.esi + c.ecx * 1)));  // 0014FAB4 mov dl, byte ptr [esi+ecx*1]
        W8(c.eax + 0x18u, uint8_t((c.edx & 0xFF)));  // 0014FAB7 mov byte ptr [eax+0x18], dl
        goto loc_0014FABE;  // 0014FABA jmp 0x0014FABE
    }
    c.eax = 0u;  // 0014FABC xor eax, eax
loc_0014FABE:
    Push(c, 0x0u);  // 0014FABE push 0x00
    Push(c, c.eax);  // 0014FAC0 push eax
    Push(c, c.edi);  // 0014FAC1 push edi
    Push(c, 0x0u);  // 0014FAC2 push 0x00
    Push(c, 0x0u);  // 0014FAC4 push 0x00
    Push(c, 0x0u);  // 0014FAC6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0014FACE);  // 0014FAC8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0014FACE add esp, 0x18
    c.edi = 0u;  // 0014FAD1 xor edi, edi
loc_0014FAD3:
    c.ecx = R32(c.esp + 0x34u);  // 0014FAD3 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 0014FAD7 inc esi
    c.eax = 0u;  // 0014FAD8 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0014FADC setl al
    if (c.eax != c.edi) goto loc_0014F9F0;  // 0014FAE1 jnz 0x0014F9F0
loc_0014FAE7:
    c.eax = R32(c.esp + 0x84u);  // 0014FAE7 mov eax, [esp+0x84]
    Push(c, c.eax);  // 0014FAEE push eax
    CallAt(c, R32(0x922540u), 0x0014FAF5);  // 0014FAEF call [0x00922540]
    c.eax = R32(c.esp + 0x48u);  // 0014FAF5 mov eax, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 0014FAF9 add esp, 0x04
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x7Cu, uint8_t(0x3u));  // 0014FAFE mov byte ptr [esp+0x7C], 0x03
    if (ua != ub) {  // 0014FB03 jz 0x0014FB0E
        Push(c, c.eax);  // 0014FB05 push eax
        CallAt(c, 0x002F5E10, 0x0014FB0B);  // 0014FB06 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014FB0B add esp, 0x04
    }
    c.eax = R32(c.esp + 0x50u);  // 0014FB0E mov eax, [esp+0x50]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x7Cu, uint8_t(0x2u));  // 0014FB14 mov byte ptr [esp+0x7C], 0x02
    if (ua != ub) {  // 0014FB19 jz 0x0014FB24
        Push(c, c.eax);  // 0014FB1B push eax
        CallAt(c, 0x002F5E10, 0x0014FB21);  // 0014FB1C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014FB21 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 0014FB24 mov eax, [esp+0x38]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x7Cu, uint8_t(0x0u));  // 0014FB2A mov byte ptr [esp+0x7C], 0x00
    if (ua == ub) goto loc_0014FB3A;  // 0014FB2F jz 0x0014FB3A
    Push(c, c.eax);  // 0014FB31 push eax
    CallAt(c, 0x002F5E10, 0x0014FB37);  // 0014FB32 call 0x002F5E10
loc_0014FB37:
    c.esp = c.esp + 0x4u;  // 0014FB37 add esp, 0x04
loc_0014FB3A:
    c.eax = R32(c.esp + 0x2Cu);  // 0014FB3A mov eax, [esp+0x2C]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x7Cu, 0xFFFFFFFFu);  // 0014FB40 mov dword ptr [esp+0x7C], 0xFFFFFFFF
    if (ua == ub) goto loc_0014FB53;  // 0014FB48 jz 0x0014FB53
    Push(c, c.eax);  // 0014FB4A push eax
    CallAt(c, 0x002F5E10, 0x0014FB50);  // 0014FB4B call 0x002F5E10
loc_0014FB50:
    c.esp = c.esp + 0x4u;  // 0014FB50 add esp, 0x04
loc_0014FB53:
    c.ecx = R32(c.esp + 0x74u);  // 0014FB53 mov ecx, [esp+0x74]
    c.edi = Pop(c);  // 0014FB57 pop edi
    c.esi = Pop(c);  // 0014FB58 pop esi
    c.ebp = Pop(c);  // 0014FB59 pop ebp
    W32(c.fs_base, c.ecx);  // 0014FB5A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014FB61 pop ebx
    c.esp = c.esp + 0x70u;  // 0014FB62 add esp, 0x70
    return Ret(c);  // 0014FB65 ret
}

// BroScr_WallHopTrigger (0014FB70): (the player, a trigger) the thread of a wall to hop over: its points gathered once (BroScr_WallHopGetScriptOrigins), and whenever the player stands in the trigger, near its side and facing it (BroScr_WallHopGetPointsNearFirst), "Press Activate to Hop over wall." shown and, with the use button, the hop run (BroScr_PlayerHopOverWall)
void BroScr_WallHopTrigger(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0014FB70 push 0xFFFFFFFF
    Push(c, 0x36CF94u);  // 0014FB72 push 0x36CF94
    c.eax = R32(c.fs_base);  // 0014FB77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0014FB7D push eax
    W32(c.fs_base, c.esp);  // 0014FB7E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0014FB85 sub esp, 0x60
    Push(c, c.ebx);  // 0014FB88 push ebx
    Push(c, c.ebp);  // 0014FB89 push ebp
    Push(c, c.esi);  // 0014FB8A push esi
    c.esi = R32(c.esp + 0x7Cu);  // 0014FB8B mov esi, [esp+0x7C]
    Push(c, c.edi);  // 0014FB8F push edi
    Push(c, 0x831F60u);  // 0014FB90 push 0x831F60
    Push(c, c.ecx);  // 0014FB95 push ecx
    c.eax = c.esp;  // 0014FB96 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0014FB98 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0014FB9C mov [eax], esi
    CallAt(c, 0x0011D930, 0x0014FBA3);  // 0014FB9E call 0x0011D930
    c.esp = c.esp + 0x4u;  // 0014FBA3 add esp, 0x04
    c.eax = c.esp;  // 0014FBA6 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0014FBA8 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0014FBAC mov [eax], esi
    CallAt(c, 0x00147000, 0x0014FBB3);  // 0014FBAE call 0x00147000
    c.eax = c.esp;  // 0014FBB3 mov eax, esp
    W32(c.eax, c.esi);  // 0014FBB5 mov [eax], esi
    c.eax = c.esp + 0x17u;  // 0014FBB7 lea eax, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 0014FBBB mov [esp+0x28], esp
    Push(c, c.eax);  // 0014FBBF push eax
    CallAt(c, 0x00146590, 0x0014FBC5);  // 0014FBC0 call 0x00146590
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014FBC5 mov al, byte ptr [eax]
    c.ebx = 0u;  // 0014FBC7 xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 0014FBC9 add esp, 0x08
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_0014FFB4;  // 0014FBCE jz 0x0014FFB4
    Push(c, c.esi);  // 0014FBD4 push esi
    CallAt(c, 0x0011DB20, 0x0014FBDA);  // 0014FBD5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014FBDA add esp, 0x04
    if (c.eax == c.ebx) {  // 0014FBDF jnz 0x0014FBE6
        c.eax = 0x922E94u;  // 0014FBE1 mov eax, 0x922E94
    }
    Push(c, 0x4F7C0A56u);  // 0014FBE6 push 0x4F7C0A56
    c.ecx = c.eax;  // 0014FBEB mov ecx, eax
    CallAt(c, 0x00602A40, 0x0014FBF2);  // 0014FBED call 0x00602A40
    c.eax = R32(c.eax + 0x8u);  // 0014FBF2 mov eax, [eax+0x08]
    if (int32_t(c.eax) < int32_t(0x2u)) goto loc_0014FFB4;  // 0014FBF8 jl 0x0014FFB4
    // 0014FBFE mov edi, edi (filler)
loc_0014FC00:
    Push(c, 0x83AA58u);  // 0014FC00 push 0x83AA58
    Push(c, c.ecx);  // 0014FC05 push ecx
    c.eax = c.esp;  // 0014FC06 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0014FC08 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0014FC0C mov [eax], esi
    CallAt(c, 0x0011E750, 0x0014FC13);  // 0014FC0E call 0x0011E750
    c.ecx = R32(0x922EECu);  // 0014FC13 mov ecx, [0x00922EEC]
    Push(c, c.esi);  // 0014FC19 push esi
    Push(c, c.ecx);  // 0014FC1A push ecx
    CallAt(c, R32(0x922530u), 0x0014FC21);  // 0014FC1B call [0x00922530]
    c.esp = c.esp + 0x10u;  // 0014FC21 add esp, 0x10
    if ((c.eax & 0xFF) == 0) goto loc_0014FC00;  // 0014FC26 jz 0x0014FC00
    goto loc_0014FC30;  // 0014FC28 jmp 0x0014FC30
loc_0014FC30:
    W32(c.esp + 0x28u, c.ebx);  // 0014FC30 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 0014FC34 mov [esp+0x2C], ebx
    W32(c.esp + 0x30u, c.ebx);  // 0014FC38 mov [esp+0x30], ebx
    c.esp = c.esp - 0xCu;  // 0014FC3C sub esp, 0x0C
    c.ecx = c.esp;  // 0014FC3F mov ecx, esp
    c.edx = c.esp + 0x34u;  // 0014FC41 lea edx, [esp+0x34]
    W32(c.esp + 0x30u, c.esp);  // 0014FC45 mov [esp+0x30], esp
    Push(c, c.edx);  // 0014FC49 push edx
    W32(c.esp + 0x88u, c.ebx);  // 0014FC4A mov [esp+0x88], ebx
    W32(c.ecx, c.ebx);  // 0014FC51 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0014FC53 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0014FC56 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C410, 0x0014FC5E);  // 0014FC59 call 0x0045C410
    Push(c, c.ecx);  // 0014FC5E push ecx
    c.eax = c.esp;  // 0014FC5F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0014FC61 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 0014FC65 mov [eax], esi
    CallAt(c, 0x001471F0, 0x0014FC6C);  // 0014FC67 call 0x001471F0
    c.esp = c.esp + 0x10u;  // 0014FC6C add esp, 0x10
    Push(c, 0x4u);  // 0014FC6F push 0x04
    Push(c, 0x1u);  // 0014FC71 push 0x01
    c.ecx = c.esp + 0x30u;  // 0014FC73 lea ecx, [esp+0x30]
    CallAt(c, 0x0045CDE0, 0x0014FC7C);  // 0014FC77 call 0x0045CDE0
    ua = R32(c.esp + 0x30u); ub = 0x1u;
    c.edi = R32(c.esp + 0x28u);  // 0014FC81 mov edi, [esp+0x28]
    c.esi = c.edi;  // 0014FC85 mov esi, edi
    if (ua <= ub) {  // 0014FC87 jnbe 0x0014FC9A
        Push(c, 0x5u);  // 0014FC89 push 0x05
        Push(c, 0x2u);  // 0014FC8B push 0x02
        c.ecx = c.esp + 0x30u;  // 0014FC8D lea ecx, [esp+0x30]
        CallAt(c, 0x0045CDE0, 0x0014FC96);  // 0014FC91 call 0x0045CDE0
        c.edi = R32(c.esp + 0x28u);  // 0014FC96 mov edi, [esp+0x28]
    }
    LoadSS(c, 0, R32(c.edi + 0x14u));  // 0014FC9A movss xmm0, dword ptr [edi+0x14]
    LoadSS(c, 1, R32(c.edi + 0x10u));  // 0014FC9F movss xmm1, dword ptr [edi+0x10]
    LoadSS(c, 2, R32(c.edi + 0xCu));  // 0014FCA4 movss xmm2, dword ptr [edi+0x0C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esi + 0x8u);  // 0014FCA9 subss xmm0, [esi+0x08]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esi + 0x4u);  // 0014FCAE subss xmm1, [esi+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esi);  // 0014FCB3 subss xmm2, [esi]
    c.eax = c.esp + 0x40u;  // 0014FCB7 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0014FCBB push eax
    c.ecx = c.esp + 0x38u;  // 0014FCBC lea ecx, [esp+0x38]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0014FCC0 movss [esp+0x4C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0014FCC6 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0014FCCE push ecx
    W32(c.esp + 0x48u, c.xmm[2].u[0]);  // 0014FCCF movss [esp+0x48], xmm2
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 0014FCD5 movss [esp+0x4C], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0014FCDB movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0014FCE1 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0014FCE7 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x0014FCF3);  // 0014FCED call [0x00922284]
    c.edx = R32(c.esp + 0x40u);  // 0014FCF3 mov edx, [esp+0x40]
    c.ecx = R32(0x922EECu);  // 0014FCF7 mov ecx, [0x00922EEC]
    c.eax = R32(c.esp + 0x44u);  // 0014FCFD mov eax, [esp+0x44]
    c.ebp = R32(c.esp + 0x3Cu);  // 0014FD01 mov ebp, [esp+0x3C]
    W32(c.esp + 0x64u, c.edx);  // 0014FD05 mov [esp+0x64], edx
    Push(c, c.ecx);  // 0014FD09 push ecx
    c.edx = c.esp + 0x70u;  // 0014FD0A lea edx, [esp+0x70]
    Push(c, c.edx);  // 0014FD0E push edx
    W32(c.esp + 0x68u, c.ebp);  // 0014FD0F mov [esp+0x68], ebp
    W32(c.esp + 0x70u, c.eax);  // 0014FD13 mov [esp+0x70], eax
    CallAt(c, R32(0x922BA0u), 0x0014FD1D);  // 0014FD17 call [0x00922BA0]
    c.edx = R32(c.eax + 0x4u);  // 0014FD1D mov edx, [eax+0x04]
    c.ecx = R32(c.eax);  // 0014FD20 mov ecx, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0014FD22 mov eax, [eax+0x08]
    c.xmm[1] = X86Xmm{};  // 0014FD25 xorps xmm1, xmm1
    W32(c.esp + 0x60u, c.edx);  // 0014FD28 mov [esp+0x60], edx
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0014FD2C movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0014FD32 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 0014FD38 mov edx, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0014FD3C add esp, 0x10
    W32(c.esp + 0x20u, c.edx);  // 0014FD3F mov [esp+0x20], edx
    fa = c.xmm[1].f[0]; fb = F(c.esp + 0x20u);
    W32(c.esp + 0x4Cu, c.ecx);  // 0014FD48 mov [esp+0x4C], ecx
    W32(c.esp + 0x54u, c.eax);  // 0014FD4C mov [esp+0x54], eax
    if (fa > fb) {  // 0014FD50 jbe 0x0014FD59
        c.eax = 0x1u;  // 0014FD52 mov eax, 0x01
        goto loc_0014FD5B;  // 0014FD57 jmp 0x0014FD5B
    }
    c.eax = 0u;  // 0014FD59 xor eax, eax
loc_0014FD5B:
    LoadSS(c, 3, R32(0x83EBCCu));  // 0014FD5B movss xmm3, dword ptr [0x0083EBCC]
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0014FD63 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[1].f[0]));  // 0014FD6A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0014FD6E jnp 0x0014FD7E
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0014FD70 addss xmm0, xmm3
        W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0014FD74 movss [esp+0x14], xmm0
        c.edx = R32(c.esp + 0x14u);  // 0014FD7A mov edx, [esp+0x14]
    }
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 0014FD7E movss xmm2, dword ptr [esp+0x5C]
    LoadSS(c, 4, R32(0x83EF1Cu));  // 0014FD84 movss xmm4, dword ptr [0x0083EF1C]
    c.xmm[0] = c.xmm[2];  // 0014FD8C movaps xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0014FD8F addss xmm0, xmm4
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0014FD93 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0014FD99 mov ecx, [esp+0x1C]
    W32(c.esp + 0x20u, c.ecx);  // 0014FD9D mov [esp+0x20], ecx
    LoadSS(c, 5, R32(c.esp + 0x20u));  // 0014FDA1 movss xmm5, dword ptr [esp+0x20]
    if (c.xmm[5].f[0] > c.xmm[3].f[0]) {  // 0014FDAA jbe 0x0014FDB3
        c.eax = 0x1u;  // 0014FDAC mov eax, 0x01
        goto loc_0014FDB5;  // 0014FDB1 jmp 0x0014FDB5
    }
    c.eax = 0u;  // 0014FDB3 xor eax, eax
loc_0014FDB5:
    c.xmm[5].f[0] = float(int32_t(c.eax));  // 0014FDB5 cvtsi2ss xmm5, eax
    SetHigh8(c.eax, LahfOf(c.xmm[5].f[0], c.xmm[1].f[0]));  // 0014FDBC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0014FDC0 jnp 0x0014FDCC
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[3].f[0];  // 0014FDC2 subss xmm0, xmm3
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0014FDC6 movss [esp+0x1C], xmm0
    }
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 0014FDCC subss xmm2, xmm4
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0014FDD0 movss [esp+0x18], xmm2
    c.ecx = R32(c.esp + 0x18u);  // 0014FDD6 mov ecx, [esp+0x18]
    W32(c.esp + 0x20u, c.ecx);  // 0014FDDA mov [esp+0x20], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x20u)) {  // 0014FDE3 jbe 0x0014FDEC
        c.eax = 0x1u;  // 0014FDE5 mov eax, 0x01
        goto loc_0014FDEE;  // 0014FDEA jmp 0x0014FDEE
    }
    c.eax = 0u;  // 0014FDEC xor eax, eax
loc_0014FDEE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014FDEE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0014FDF5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0014FDF9 jnp 0x0014FE13
        W32(c.esp + 0x20u, c.ecx);  // 0014FDFB mov [esp+0x20], ecx
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0014FDFF movss xmm0, dword ptr [esp+0x20]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0014FE05 addss xmm0, xmm3
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0014FE09 movss [esp+0x18], xmm0
        c.ecx = R32(c.esp + 0x18u);  // 0014FE0F mov ecx, [esp+0x18]
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0014FE13 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.eax);  // 0014FE17 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0014FE1B movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 0014FE21 mov [esp+0x24], edx
    if (c.xmm[0].f[0] > F(c.esp + 0x24u)) {  // 0014FE2A jbe 0x0014FE33
        c.eax = 0x1u;  // 0014FE2C mov eax, 0x01
        goto loc_0014FE35;  // 0014FE31 jmp 0x0014FE35
    }
    c.eax = 0u;  // 0014FE33 xor eax, eax
loc_0014FE35:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014FE35 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0014FE3C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0014FF67;  // 0014FE40 jnp 0x0014FF67
    W32(c.esp + 0x24u, c.edx);  // 0014FE46 mov [esp+0x24], edx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0014FE4A movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x20u, c.ecx);  // 0014FE50 mov [esp+0x20], ecx
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0014FE59 jbe 0x0014FE62
        c.eax = 0x1u;  // 0014FE5B mov eax, 0x01
        goto loc_0014FE64;  // 0014FE60 jmp 0x0014FE64
    }
    c.eax = 0u;  // 0014FE62 xor eax, eax
loc_0014FE64:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0014FE64 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 0014FE6B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0014FF67;  // 0014FE6F jnp 0x0014FF67
    c.ecx = R32(0x922EE0u);  // 0014FE75 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x4u);  // 0014FE7B mov edx, [ecx+0x04]
    Push(c, c.edx);  // 0014FE7E push edx
    CallAt(c, 0x0011DB20, 0x0014FE84);  // 0014FE7F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0014FE84 add esp, 0x04
    if (c.eax == c.ebx) {  // 0014FE89 jnz 0x0014FE90
        c.eax = 0x922E94u;  // 0014FE8B mov eax, 0x922E94
    }
    Push(c, 0xDDFA2C42u);  // 0014FE90 push 0xDDFA2C42
    c.ecx = c.eax;  // 0014FE95 mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0014FE9C);  // 0014FE97 call 0x0011DB70
    if (c.eax != c.ebx) {  // 0014FE9E jz 0x0014FEA4
        SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0014FEA0 mov al, byte ptr [eax]
        goto loc_0014FEA9;  // 0014FEA2 jmp 0x0014FEA9
    }
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0014FEA4 mov al, byte ptr [0x00922ED0]
loc_0014FEA9:
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_0014FEF7;  // 0014FEAB jnz 0x0014FEF7
    Push(c, 0x824D3Cu);  // 0014FEAD push 0x824D3C
    CallAt(c, 0x005B45B0, 0x0014FEB7);  // 0014FEB2 call 0x005B45B0
    Push(c, 0xCu);  // 0014FEB7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0014FEBF);  // 0014FEB9 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0014FEBF add esp, 0x08
    if (c.eax != c.ebx) {  // 0014FEC4 jz 0x0014FEDF
        c.ecx = R32(c.esp + 0x80u);  // 0014FEC6 mov ecx, [esp+0x80]
        W32(c.eax, 0x7F5BA0u);  // 0014FECD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x124D40u);  // 0014FED3 mov dword ptr [eax+0x04], 0x124D40
        W32(c.eax + 0x8u, c.ecx);  // 0014FEDA mov [eax+0x08], ecx
        goto loc_0014FEE1;  // 0014FEDD jmp 0x0014FEE1
    }
    c.eax = 0u;  // 0014FEDF xor eax, eax
loc_0014FEE1:
    c.edx = R32(c.esp + 0x80u);  // 0014FEE1 mov edx, [esp+0x80]
    Push(c, c.ebx);  // 0014FEE8 push ebx
    Push(c, c.eax);  // 0014FEE9 push eax
    Push(c, c.edx);  // 0014FEEA push edx
    Push(c, c.ebx);  // 0014FEEB push ebx
    Push(c, c.ebx);  // 0014FEEC push ebx
    Push(c, c.ebx);  // 0014FEED push ebx
    CallAt(c, R32(0x92216Cu), 0x0014FEF4);  // 0014FEEE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0014FEF4 add esp, 0x18
loc_0014FEF7:
    c.eax = R32(0x922EECu);  // 0014FEF7 mov eax, [0x00922EEC]
    Push(c, c.eax);  // 0014FEFC push eax
    CallAt(c, R32(0x922804u), 0x0014FF03);  // 0014FEFD call [0x00922804]
    c.esp = c.esp + 0x4u;  // 0014FF03 add esp, 0x04
    if (c.eax == 0) goto loc_0014FF67;  // 0014FF08 jz 0x0014FF67
    c.eax = R32(0x922EE0u);  // 0014FF0A mov eax, [0x00922EE0]
    if (c.eax != c.ebx) {  // 0014FF11 jz 0x0014FF18
        c.esi = c.eax + 0x4u;  // 0014FF13 lea esi, [eax+0x04]
        goto loc_0014FF1A;  // 0014FF16 jmp 0x0014FF1A
    }
    c.esi = 0u;  // 0014FF18 xor esi, esi
loc_0014FF1A:
    c.edx = R32(c.esp + 0x38u);  // 0014FF1A mov edx, [esp+0x38]
    c.eax = R32(c.esp + 0x3Cu);  // 0014FF1E mov eax, [esp+0x3C]
    c.esp = c.esp - 0xCu;  // 0014FF22 sub esp, 0x0C
    c.ecx = c.esp;  // 0014FF25 mov ecx, esp
    W32(c.ecx, c.ebp);  // 0014FF27 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.edx);  // 0014FF29 mov [ecx+0x04], edx
    c.esp = c.esp - 0xCu;  // 0014FF2C sub esp, 0x0C
    W32(c.ecx + 0x8u, c.eax);  // 0014FF2F mov [ecx+0x08], eax
    c.ecx = c.esp;  // 0014FF32 mov ecx, esp
    c.edx = c.esp + 0x40u;  // 0014FF34 lea edx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.esp);  // 0014FF38 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0014FF3C push edx
    W32(c.ecx, c.ebx);  // 0014FF3D mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0014FF3F mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0014FF42 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C410, 0x0014FF4A);  // 0014FF45 call 0x0045C410
    Push(c, c.ecx);  // 0014FF4A push ecx
    c.ecx = R32(c.esi);  // 0014FF4B mov ecx, [esi]
    c.eax = c.esp;  // 0014FF4D mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0014FF4F mov [esp+0x40], esp
    W32(c.eax, c.ecx);  // 0014FF53 mov [eax], ecx
    CallAt(c, 0x001400C0, 0x0014FF5A);  // 0014FF55 call 0x001400C0
    Push(c, 0x3F800000u);  // 0014FF5A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0014FF64);  // 0014FF5F call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 0014FF64 add esp, 0x20
loc_0014FF67:
    Push(c, 0x3D4CCCCDu);  // 0014FF67 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0014FF71);  // 0014FF6C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0014FF71 add esp, 0x04
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0014FF76 mov dword ptr [esp+0x78], 0xFFFFFFFF
    if (ua != ub) {  // 0014FF7E jz 0x0014FF89
        Push(c, c.edi);  // 0014FF80 push edi
        CallAt(c, 0x002F5E10, 0x0014FF86);  // 0014FF81 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0014FF86 add esp, 0x04
    }
    c.edx = R32(c.esp + 0x80u);  // 0014FF89 mov edx, [esp+0x80]
    c.eax = R32(0x922EECu);  // 0014FF90 mov eax, [0x00922EEC]
    Push(c, c.edx);  // 0014FF95 push edx
    Push(c, c.eax);  // 0014FF96 push eax
    CallAt(c, R32(0x922530u), 0x0014FF9D);  // 0014FF97 call [0x00922530]
    c.esi = R32(c.esp + 0x88u);  // 0014FF9D mov esi, [esp+0x88]
    c.esp = c.esp + 0x8u;  // 0014FFA4 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0014FC30;  // 0014FFA9 jnz 0x0014FC30
    goto loc_0014FC00;  // 0014FFAF jmp 0x0014FC00
loc_0014FFB4:
    c.ecx = R32(c.esp + 0x70u);  // 0014FFB4 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0014FFB8 pop edi
    c.esi = Pop(c);  // 0014FFB9 pop esi
    c.ebp = Pop(c);  // 0014FFBA pop ebp
    W32(c.fs_base, c.ecx);  // 0014FFBB mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0014FFC2 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0014FFC3 add esp, 0x6C
    return Ret(c);  // 0014FFC6 ret
}

// BroScr_FollowEntUpdate (00151370): (the followed entity, the steps, a string) the trail of a followed entity: its settings made on the first call, the trail begun at its place, then the entities of its target gone along one after another, the way to each cut into steps whose places are put at the trail's end, and at the last one each place traced to the ground (Vec_TraceDownOffset) with a formation offset (BroScr_InitRandomFormationOffset)
void BroScr_FollowEntUpdate(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00151370 push 0xFFFFFFFF
    Push(c, 0x36D181u);  // 00151372 push 0x36D181
    c.eax = R32(c.fs_base);  // 00151377 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015137D push eax
    W32(c.fs_base, c.esp);  // 0015137E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xB8u;  // 00151385 sub esp, 0xB8
    Push(c, c.ebx);  // 0015138B push ebx
    Push(c, c.ebp);  // 0015138C push ebp
    Push(c, c.esi);  // 0015138D push esi
    Push(c, c.edi);  // 0015138E push edi
    c.eax = c.esp + 0x14u;  // 0015138F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00151393 push eax
    c.ecx = c.esp + 0xDCu;  // 00151394 lea ecx, [esp+0xDC]
    CallAt(c, 0x00119E50, 0x001513A0);  // 0015139B call 0x00119E50
    c.ecx = R32(c.eax);  // 001513A0 mov ecx, [eax]
    c.ebx = 0u;  // 001513A2 xor ebx, ebx
    ua = c.ecx; ub = c.ebx;
    c.ecx = c.esp + 0x14u;  // 001513A6 lea ecx, [esp+0x14]
    W8(c.esp + 0x13u, uint8_t((ua == ub) ? 1u : 0u));  // 001513AA setz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x001513B4);  // 001513AF call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) goto loc_00151B8F;  // 001513B8 jnz 0x00151B8F
    c.ebp = R32(c.esp + 0xDCu);  // 001513BE mov ebp, [esp+0xDC]
    if (c.ebp != R32(0x922EC0u)) {  // 001513CB jz 0x001513D9
        c.eax = 0u;  // 001513CD xor eax, eax
        SetLow8(c.eax, (int32_t(c.ebp) < int32_t(0x10u)) ? 1u : 0u);  // 001513D2 setl al
        if (c.eax == c.ebx) goto loc_001513EB;  // 001513D7 jz 0x001513EB
    }
    W32(c.esp + 0xDCu, 0x10u);  // 001513D9 mov dword ptr [esp+0xDC], 0x10
    c.ebp = R32(c.esp + 0xDCu);  // 001513E4 mov ebp, [esp+0xDC]
loc_001513EB:
    c.esi = R32(c.esp + 0xD8u);  // 001513EB mov esi, [esp+0xD8]
    Push(c, c.ecx);  // 001513F2 push ecx
    c.eax = c.esp;  // 001513F3 mov eax, esp
    c.ecx = c.esp + 0x17u;  // 001513F5 lea ecx, [esp+0x17]
    W32(c.esp + 0x28u, c.esp);  // 001513F9 mov [esp+0x28], esp
    Push(c, c.ecx);  // 001513FD push ecx
    W32(c.eax, c.esi);  // 001513FE mov [eax], esi
    CallAt(c, 0x0012D100, 0x00151405);  // 00151400 call 0x0012D100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00151405 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00151407 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0015140C jnz 0x00151421
        Push(c, c.ecx);  // 0015140E push ecx
        c.eax = c.esp;  // 0015140F mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00151411 mov [esp+0x28], esp
        W32(c.eax, c.esi);  // 00151415 mov [eax], esi
        CallAt(c, 0x0012D0C0, 0x0015141C);  // 00151417 call 0x0012D0C0
        c.esp = c.esp + 0x4u;  // 0015141C add esp, 0x04
        W32(c.eax, c.ebx);  // 0015141F mov [eax], ebx
    }
    Push(c, c.esi);  // 00151421 push esi
    CallAt(c, 0x0011DB20, 0x00151427);  // 00151422 call 0x0011DB20
    c.edi = c.eax;  // 00151427 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00151429 add esp, 0x04
    if (c.edi == c.ebx) {  // 0015142E jnz 0x00151435
        c.edi = 0x922E94u;  // 00151430 mov edi, 0x922E94
    }
    Push(c, 0xEA4A313Au);  // 00151435 push 0xEA4A313A
    c.ecx = c.edi;  // 0015143A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00151441);  // 0015143C call 0x0011DB70
    if (c.eax == c.ebx) {  // 00151443 jnz 0x00151457
        c.eax = R32(0x922EC0u);  // 00151445 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015144A push eax
        Push(c, 0xEA4A313Au);  // 0015144B push 0xEA4A313A
        c.ecx = c.edi;  // 00151450 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00151457);  // 00151452 call 0x0011EA10
    }
    Push(c, c.esi);  // 00151457 push esi
    W32(c.eax, c.ebp);  // 00151458 mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x0015145F);  // 0015145A call 0x0011DB20
    c.edi = c.eax;  // 0015145F mov edi, eax
    c.esp = c.esp + 0x4u;  // 00151461 add esp, 0x04
    if (c.edi == c.ebx) {  // 00151466 jnz 0x0015146D
        c.edi = 0x922E94u;  // 00151468 mov edi, 0x922E94
    }
    Push(c, 0x96F9883Fu);  // 0015146D push 0x96F9883F
    c.ecx = c.edi;  // 00151472 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00151479);  // 00151474 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0015147B jnz 0x0015148F
        c.eax = R32(0x922EC0u);  // 0015147D mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00151482 push eax
        Push(c, 0x96F9883Fu);  // 00151483 push 0x96F9883F
        c.ecx = c.edi;  // 00151488 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015148F);  // 0015148A call 0x0011EA10
    }
    Push(c, c.ecx);  // 0015148F push ecx
    c.ebp = c.ebp - 1u;  // 00151490 dec ebp
    W32(c.eax, c.ebp);  // 00151491 mov [eax], ebp
    c.eax = c.esp;  // 00151493 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00151495 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 00151499 mov [eax], esi
    CallAt(c, 0x0012E8E0, 0x001514A0);  // 0015149B call 0x0012E8E0
    c.edx = c.esp + 0x38u;  // 001514A0 lea edx, [esp+0x38]
    Push(c, c.esi);  // 001514A4 push esi
    Push(c, c.edx);  // 001514A5 push edx
    W8(c.eax, uint8_t(0x1u));  // 001514A6 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x922B20u), 0x001514AF);  // 001514A9 call [0x00922B20]
    c.edx = R32(c.eax);  // 001514AF mov edx, [eax]
    c.ecx = c.eax;  // 001514B1 mov ecx, eax
    c.esi = R32(c.ecx);  // 001514B3 mov esi, [ecx]
    c.edi = R32(c.ecx + 0x4u);  // 001514B5 mov edi, [ecx+0x04]
    c.ebp = R32(c.ecx + 0x8u);  // 001514B8 mov ebp, [ecx+0x08]
    c.ecx = R32(c.eax + 0x4u);  // 001514BB mov ecx, [eax+0x04]
    W32(c.esp + 0x88u, c.edx);  // 001514BE mov [esp+0x88], edx
    c.edx = R32(c.eax + 0x8u);  // 001514C5 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0xE4u);  // 001514C8 mov eax, [esp+0xE4]
    Push(c, c.eax);  // 001514CF push eax
    W32(c.esp + 0x90u, c.ecx);  // 001514D0 mov [esp+0x90], ecx
    W32(c.esp + 0x94u, c.edx);  // 001514D7 mov [esp+0x94], edx
    CallAt(c, 0x0011DB20, 0x001514E3);  // 001514DE call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 001514E3 add esp, 0x10
    if (c.eax == c.ebx) {  // 001514E8 jnz 0x001514EF
        c.eax = 0x922E94u;  // 001514EA mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 001514EF push 0xAEAE4E0B
    c.ecx = c.eax;  // 001514F4 mov ecx, eax
    CallAt(c, 0x0017C400, 0x001514FB);  // 001514F6 call 0x0017C400
    ua = R32(c.eax + 0x8u); ub = c.ebx;
    W32(c.esp + 0x14u, c.eax);  // 001514FE mov [esp+0x14], eax
    if (ua > ub) {  // 00151502 jbe 0x00151508
        c.eax = R32(c.eax);  // 00151504 mov eax, [eax]
        goto loc_00151519;  // 00151506 jmp 0x00151519
    }
    Push(c, 0x4u);  // 00151508 push 0x04
    Push(c, 0x1u);  // 0015150A push 0x01
    c.ecx = c.eax;  // 0015150C mov ecx, eax
    CallAt(c, 0x0017BD20, 0x00151513);  // 0015150E call 0x0017BD20
    c.ecx = R32(c.esp + 0x14u);  // 00151513 mov ecx, [esp+0x14]
    c.eax = R32(c.ecx);  // 00151517 mov eax, [ecx]
loc_00151519:
    c.edx = R32(c.esp + 0x7Cu);  // 00151519 mov edx, [esp+0x7C]
    c.ecx = R32(c.esp + 0x80u);  // 0015151D mov ecx, [esp+0x80]
    W32(c.eax, c.esi);  // 00151524 mov [eax], esi
    W32(c.eax + 0x4u, c.edi);  // 00151526 mov [eax+0x04], edi
    W32(c.eax + 0x8u, c.ebp);  // 00151529 mov [eax+0x08], ebp
    W32(c.eax + 0xCu, c.edx);  // 0015152C mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x84u);  // 0015152F mov edx, [esp+0x84]
    W32(c.eax + 0x10u, c.ecx);  // 00151536 mov [eax+0x10], ecx
    W32(c.eax + 0x14u, c.edx);  // 00151539 mov [eax+0x14], edx
    LoadSS(c, 0, R32(0x922EB8u));  // 0015153C movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x14u;  // 00151544 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00151548 push eax
    c.ecx = c.esp + 0xDCu;  // 00151549 lea ecx, [esp+0xDC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00151550 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00151556 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0015155C movss [esp+0x24], xmm0
    CallAt(c, 0x00119E50, 0x00151567);  // 00151562 call 0x00119E50
    Push(c, c.ebx);  // 00151567 push ebx
    Push(c, c.ebx);  // 00151568 push ebx
    Push(c, c.ebx);  // 00151569 push ebx
    Push(c, 0xD786B4Cu);  // 0015156A push 0xD786B4C
    Push(c, c.eax);  // 0015156F push eax
    W32(c.esp + 0xE4u, c.ebx);  // 00151570 mov [esp+0xE4], ebx
    CallAt(c, R32(0x9221C4u), 0x0015157D);  // 00151577 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0015157D add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00151580 lea ecx, [esp+0x14]
    c.edi = c.eax;  // 00151584 mov edi, eax
    W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 00151586 mov dword ptr [esp+0xD0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00151596);  // 00151591 call 0x0011D640
    Push(c, c.edi);  // 00151596 push edi
    CallAt(c, R32(0x922214u), 0x0015159D);  // 00151597 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015159D add esp, 0x04
    if (c.eax == 0) goto loc_0015195E;  // 001515A2 jz 0x0015195E
    goto loc_001515B0;  // 001515A8 jmp 0x001515B0
loc_001515B0:
    c.ebp = R32(c.esp + 0xD8u);  // 001515B0 mov ebp, [esp+0xD8]
    Push(c, c.ebp);  // 001515B7 push ebp
    CallAt(c, 0x0011DB20, 0x001515BD);  // 001515B8 call 0x0011DB20
    c.esi = c.eax;  // 001515BD mov esi, eax
    c.esp = c.esp + 0x4u;  // 001515BF add esp, 0x04
    if (c.esi == c.ebx) {  // 001515C4 jnz 0x001515CB
        c.esi = 0x922E94u;  // 001515C6 mov esi, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 001515CB push 0xAEAE4E0B
    c.ecx = c.esi;  // 001515D0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001515D7);  // 001515D2 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001515D9 jnz 0x00151610
        W32(c.esp + 0x40u, c.ebx);  // 001515DB mov [esp+0x40], ebx
        W32(c.esp + 0x44u, c.ebx);  // 001515DF mov [esp+0x44], ebx
        W32(c.esp + 0x48u, c.ebx);  // 001515E3 mov [esp+0x48], ebx
        c.ecx = c.esp + 0x40u;  // 001515E7 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 001515EB push ecx
        Push(c, 0xAEAE4E0Bu);  // 001515EC push 0xAEAE4E0B
        c.ecx = c.esi;  // 001515F1 mov ecx, esi
        W32(c.esp + 0xD8u, 0x1u);  // 001515F3 mov dword ptr [esp+0xD8], 0x01
        CallAt(c, 0x0017C330, 0x00151603);  // 001515FE call 0x0017C330
        W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 00151603 mov dword ptr [esp+0xD0], 0xFFFFFFFF
        // 0015160E mov edi, edi (filler)
    }
    c.esi = R32(c.eax);  // 00151610 mov esi, [eax]
    c.edx = c.esp + 0xBCu;  // 00151612 lea edx, [esp+0xBC]
    Push(c, c.edi);  // 00151619 push edi
    Push(c, c.edx);  // 0015161A push edx
    CallAt(c, R32(0x922B20u), 0x00151621);  // 0015161B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00151621 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00151623 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00151627 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0015162A mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0015162E mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 00151631 mov [esp+0x5C], eax
    c.eax = R32(c.esi + 0x8u);  // 00151635 mov eax, [esi+0x08]
    c.edx = R32(c.esi);  // 00151638 mov edx, [esi]
    c.ecx = c.eax + c.eax * 2;  // 0015163A lea ecx, [eax+eax*2]
    c.eax = c.edx + c.ecx * 8 - 0x18u;  // 0015163D lea eax, [edx+ecx*8-0x18]
    Push(c, c.eax);  // 00151641 push eax
    c.eax = c.esp + 0x58u;  // 00151642 lea eax, [esp+0x58]
    Push(c, c.eax);  // 00151646 push eax
    CallAt(c, R32(0x922268u), 0x0015164D);  // 00151647 call [0x00922268]
    c.esp = c.esp + 0x10u;  // 0015164D add esp, 0x10
    CallAt(c, 0x001F0BF4, 0x00151655);  // 00151650 call 0x001F0BF4
    c.esi = R32(c.esp + 0xDCu);  // 00151655 mov esi, [esp+0xDC]
    c.ecx = 0u;  // 0015165C xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 00151660 setnle cl
    if (c.ecx == c.ebx) goto loc_001518CE;  // 00151665 jz 0x001518CE
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0015166B cdq
    { int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)c.esi; if (!d) x86_trap(c, 0x15166C, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x15166C, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x15166C, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0015166C idiv esi
    if (c.edx == c.ebx) {  // 00151670 jnz 0x00151673
        c.eax = c.eax - 1u;  // 00151672 dec eax
    }
    Push(c, c.ebp);  // 00151673 push ebp
    W32(c.esp + 0x18u, c.eax);  // 00151674 mov [esp+0x18], eax
    CallAt(c, 0x0011DB20, 0x0015167D);  // 00151678 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015167D add esp, 0x04
    if (c.eax == c.ebx) {  // 00151682 jnz 0x00151689
        c.eax = 0x922E94u;  // 00151684 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00151689 push 0xAEAE4E0B
    c.ecx = c.eax;  // 0015168E mov ecx, eax
    CallAt(c, 0x0017C400, 0x00151695);  // 00151690 call 0x0017C400
    c.ecx = R32(c.eax + 0x8u);  // 00151695 mov ecx, [eax+0x08]
    c.edx = R32(c.eax);  // 00151698 mov edx, [eax]
    c.ecx = c.ecx + c.ecx * 2;  // 0015169A lea ecx, [ecx+ecx*2]
    c.eax = c.edx + c.ecx * 8 - 0x18u;  // 0015169D lea eax, [edx+ecx*8-0x18]
    c.ecx = R32(c.eax);  // 001516A1 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 001516A3 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 001516A6 mov eax, [eax+0x08]
    W32(c.esp + 0x28u, c.ecx);  // 001516A9 mov [esp+0x28], ecx
    c.ecx = c.esp + 0xA4u;  // 001516AD lea ecx, [esp+0xA4]
    Push(c, c.edi);  // 001516B4 push edi
    Push(c, c.ecx);  // 001516B5 push ecx
    W32(c.esp + 0x34u, c.edx);  // 001516B6 mov [esp+0x34], edx
    W32(c.esp + 0x38u, c.eax);  // 001516BA mov [esp+0x38], eax
    CallAt(c, R32(0x922B20u), 0x001516C4);  // 001516BE call [0x00922B20]
    c.edx = R32(c.eax);  // 001516C4 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001516C6 mov ecx, [eax+0x04]
    W32(c.esp + 0x90u, c.edx);  // 001516C9 mov [esp+0x90], edx
    c.edx = R32(c.eax + 0x8u);  // 001516D0 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x90u));  // 001516D3 movss xmm2, dword ptr [esp+0x90]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x30u);  // 001516DC subss xmm2, [esp+0x30]
    W32(c.esp + 0x94u, c.ecx);  // 001516E2 mov [esp+0x94], ecx
    LoadSS(c, 1, R32(c.esp + 0x94u));  // 001516E9 movss xmm1, dword ptr [esp+0x94]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x34u);  // 001516F2 subss xmm1, [esp+0x34]
    W32(c.esp + 0x9Cu, c.xmm[2].u[0]);  // 001516F8 movss [esp+0x9C], xmm2
    c.eax = R32(c.esp + 0x9Cu);  // 00151701 mov eax, [esp+0x9C]
    W32(c.esp + 0x98u, c.edx);  // 00151708 mov [esp+0x98], edx
    LoadSS(c, 0, R32(c.esp + 0x98u));  // 0015170F movss xmm0, dword ptr [esp+0x98]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x38u);  // 00151718 subss xmm0, [esp+0x38]
    W32(c.esp + 0xA0u, c.xmm[1].u[0]);  // 0015171E movss [esp+0xA0], xmm1
    c.ecx = R32(c.esp + 0xA0u);  // 00151727 mov ecx, [esp+0xA0]
    W32(c.esp + 0x20u, c.eax);  // 0015172E mov [esp+0x20], eax
    c.eax = c.esp + 0x20u;  // 00151732 lea eax, [esp+0x20]
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00151736 movss [esp+0xA4], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0015173F movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xA4u);  // 00151747 mov edx, [esp+0xA4]
    W32(c.esp + 0x24u, c.ecx);  // 0015174E mov [esp+0x24], ecx
    Push(c, c.eax);  // 00151752 push eax
    c.ecx = c.esp + 0x64u;  // 00151753 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 00151757 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00151758 mov [esp+0x30], edx
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0015175C movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00151762 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00151768 movss [esp+0x70], xmm0
    CallAt(c, R32(0x922280u), 0x00151774);  // 0015176E call [0x00922280]
    c.eax = R32(c.esp + 0x6Cu);  // 00151774 mov eax, [esp+0x6C]
    c.ecx = R32(c.esp + 0x70u);  // 00151778 mov ecx, [esp+0x70]
    c.edx = R32(c.esp + 0x68u);  // 0015177C mov edx, [esp+0x68]
    W32(c.esp + 0x2Cu, c.eax);  // 00151780 mov [esp+0x2C], eax
    LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 00151784 movss xmm2, dword ptr [esp+0x2C]
    W32(c.esp + 0x30u, c.ecx);  // 0015178A mov [esp+0x30], ecx
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0015178E movss xmm1, dword ptr [esp+0x30]
    W32(c.esp + 0x28u, c.edx);  // 00151794 mov [esp+0x28], edx
    c.xmm[0].f[0] = float(int32_t(c.esi));  // 00151798 cvtsi2ss xmm0, esi
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0015179C mulss xmm1, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 001517A0 mulss xmm2, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 001517A4 mulss xmm0, [esp+0x28]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 001517AA movss [esp+0x74], xmm0
    c.edx = R32(c.esp + 0x74u);  // 001517B0 mov edx, [esp+0x74]
    W32(c.esp + 0x78u, c.xmm[2].u[0]);  // 001517B4 movss [esp+0x78], xmm2
    c.eax = R32(c.esp + 0x78u);  // 001517BA mov eax, [esp+0x78]
    W32(c.esp + 0x28u, c.edx);  // 001517BE mov [esp+0x28], edx
    c.edx = R32(c.esp + 0x24u);  // 001517C2 mov edx, [esp+0x24]
    W32(c.esp + 0x2Cu, c.eax);  // 001517C6 mov [esp+0x2C], eax
    c.eax = 0u;  // 001517CA xor eax, eax
    c.esp = c.esp + 0x10u;  // 001517CC add esp, 0x10
    c.ebp = 0u;  // 001517CF xor ebp, ebp
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebx)) ? 1u : 0u);  // 001517D3 setnle al
    W32(c.esp + 0x6Cu, c.xmm[1].u[0]);  // 001517D6 movss [esp+0x6C], xmm1
    c.ecx = R32(c.esp + 0x6Cu);  // 001517DC mov ecx, [esp+0x6C]
    W32(c.esp + 0x20u, c.ecx);  // 001517E0 mov [esp+0x20], ecx
    if (c.eax == c.ebx) goto loc_001518CE;  // 001517E6 jz 0x001518CE
    // 001517EC lea esp, [esp] (filler)
loc_001517F0:
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 001517F0 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 001517F6 addss xmm0, [esp+0x18]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 001517FC movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00151802 movss xmm0, dword ptr [esp+0x2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00151808 addss xmm0, [esp+0x1C]
    c.eax = R32(c.esp + 0x28u);  // 0015180E mov eax, [esp+0x28]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00151812 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00151818 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 0015181E addss xmm0, [esp+0x20]
    c.ecx = R32(c.esp + 0x2Cu);  // 00151824 mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00151828 movss [esp+0x30], xmm0
    c.edx = R32(c.esp + 0x30u);  // 0015182E mov edx, [esp+0x30]
    W32(c.esp + 0x78u, c.edx);  // 00151832 mov [esp+0x78], edx
    W32(c.esp + 0x84u, c.edx);  // 00151836 mov [esp+0x84], edx
    c.edx = c.esp + 0x70u;  // 0015183D lea edx, [esp+0x70]
    W32(c.esp + 0x70u, c.eax);  // 00151841 mov [esp+0x70], eax
    W32(c.esp + 0x7Cu, c.eax);  // 00151845 mov [esp+0x7C], eax
    c.eax = R32(c.esp + 0xD8u);  // 00151849 mov eax, [esp+0xD8]
    Push(c, c.edx);  // 00151850 push edx
    Push(c, c.eax);  // 00151851 push eax
    W32(c.esp + 0x7Cu, c.ecx);  // 00151852 mov [esp+0x7C], ecx
    W32(c.esp + 0x88u, c.ecx);  // 00151856 mov [esp+0x88], ecx
    CallAt(c, 0x0011DB20, 0x00151862);  // 0015185D call 0x0011DB20
    c.esi = c.eax;  // 00151862 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00151864 add esp, 0x04
    if (c.esi == c.ebx) {  // 00151869 jnz 0x00151870
        c.esi = 0x922E94u;  // 0015186B mov esi, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00151870 push 0xAEAE4E0B
    c.ecx = c.esi;  // 00151875 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0015187C);  // 00151877 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0015187E jnz 0x001518B3
        W32(c.esp + 0x38u, c.ebx);  // 00151880 mov [esp+0x38], ebx
        W32(c.esp + 0x3Cu, c.ebx);  // 00151884 mov [esp+0x3C], ebx
        W32(c.esp + 0x40u, c.ebx);  // 00151888 mov [esp+0x40], ebx
        c.ecx = c.esp + 0x38u;  // 0015188C lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 00151890 push ecx
        Push(c, 0xAEAE4E0Bu);  // 00151891 push 0xAEAE4E0B
        c.ecx = c.esi;  // 00151896 mov ecx, esi
        W32(c.esp + 0xDCu, 0x2u);  // 00151898 mov dword ptr [esp+0xDC], 0x02
        CallAt(c, 0x0017C330, 0x001518A8);  // 001518A3 call 0x0017C330
        W32(c.esp + 0xD4u, 0xFFFFFFFFu);  // 001518A8 mov dword ptr [esp+0xD4], 0xFFFFFFFF
    }
    c.ecx = R32(c.eax);  // 001518B3 mov ecx, [eax]
    CallAt(c, 0x0017BE80, 0x001518BA);  // 001518B5 call 0x0017BE80
    c.edx = R32(c.esp + 0x14u);  // 001518BA mov edx, [esp+0x14]
    c.ebp = c.ebp + 1u;  // 001518BE inc ebp
    c.eax = 0u;  // 001518BF xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebp) < int32_t(c.edx)) ? 1u : 0u);  // 001518C3 setl al
    if (c.eax != c.ebx) goto loc_001517F0;  // 001518C8 jnz 0x001517F0
loc_001518CE:
    c.edx = c.esp + 0xA0u;  // 001518CE lea edx, [esp+0xA0]
    c.esi = c.edi;  // 001518D5 mov esi, edi
    c.edi = R32(0x922E84u);  // 001518D7 mov edi, [0x00922E84]
    Push(c, c.edx);  // 001518DD push edx
    c.ecx = c.esp + 0x18u;  // 001518DE lea ecx, [esp+0x18]
    W32(c.esp + 0x18u, c.esi);  // 001518E2 mov [esp+0x18], esi
    CallAt(c, 0x00119E50, 0x001518EB);  // 001518E6 call 0x00119E50
    ua = R32(c.eax); ub = c.ebx;
    c.ecx = c.esp + 0xA0u;  // 001518ED lea ecx, [esp+0xA0]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 001518F4 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x001518FE);  // 001518F9 call 0x0011D640
    if (uint32_t(R8(c.esp + 0x13u)) != (c.ebx & 0xFF)) {  // 00151902 jz 0x00151945
        c.eax = c.esp + 0x24u;  // 00151904 lea eax, [esp+0x24]
        Push(c, c.eax);  // 00151908 push eax
        c.ecx = c.esp + 0x18u;  // 00151909 lea ecx, [esp+0x18]
        CallAt(c, 0x00119E50, 0x00151912);  // 0015190D call 0x00119E50
        Push(c, c.ebx);  // 00151912 push ebx
        Push(c, c.ebx);  // 00151913 push ebx
        Push(c, c.ebx);  // 00151914 push ebx
        Push(c, 0xD786B4Cu);  // 00151915 push 0xD786B4C
        Push(c, c.eax);  // 0015191A push eax
        W32(c.esp + 0xE4u, 0x3u);  // 0015191B mov dword ptr [esp+0xE4], 0x03
        CallAt(c, R32(0x9221C4u), 0x0015192C);  // 00151926 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0015192C add esp, 0x14
        c.ecx = c.esp + 0x24u;  // 0015192F lea ecx, [esp+0x24]
        c.edi = c.eax;  // 00151933 mov edi, eax
        W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 00151935 mov dword ptr [esp+0xD0], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00151945);  // 00151940 call 0x0011D640
    }
    Push(c, c.esi);  // 00151945 push esi
    CallAt(c, R32(0x922540u), 0x0015194C);  // 00151946 call [0x00922540]
    Push(c, c.edi);  // 0015194C push edi
    CallAt(c, R32(0x922214u), 0x00151953);  // 0015194D call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00151953 add esp, 0x08
    if (c.eax != 0) goto loc_001515B0;  // 00151958 jnz 0x001515B0
loc_0015195E:
    c.edi = 0u;  // 0015195E xor edi, edi
    c.ebp = 0u;  // 00151960 xor ebp, ebp
    W32(c.esp + 0x14u, c.ebp);  // 00151962 mov [esp+0x14], ebp
    goto loc_00151970;  // 00151966 jmp 0x00151970
loc_00151970:
    c.ecx = R32(c.esp + 0xD8u);  // 00151970 mov ecx, [esp+0xD8]
    Push(c, c.ecx);  // 00151977 push ecx
    CallAt(c, 0x0011DB20, 0x0015197D);  // 00151978 call 0x0011DB20
    c.esi = c.eax;  // 0015197D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0015197F add esp, 0x04
    if (c.esi == c.ebx) {  // 00151984 jnz 0x0015198B
        c.esi = 0x922E94u;  // 00151986 mov esi, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 0015198B push 0xAEAE4E0B
    c.ecx = c.esi;  // 00151990 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151997);  // 00151992 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00151999 jnz 0x001519D0
        W32(c.esp + 0x34u, c.ebx);  // 0015199B mov [esp+0x34], ebx
        W32(c.esp + 0x38u, c.ebx);  // 0015199F mov [esp+0x38], ebx
        W32(c.esp + 0x3Cu, c.ebx);  // 001519A3 mov [esp+0x3C], ebx
        c.edx = c.esp + 0x34u;  // 001519A7 lea edx, [esp+0x34]
        Push(c, c.edx);  // 001519AB push edx
        Push(c, 0xAEAE4E0Bu);  // 001519AC push 0xAEAE4E0B
        c.ecx = c.esi;  // 001519B1 mov ecx, esi
        W32(c.esp + 0xD8u, 0x4u);  // 001519B3 mov dword ptr [esp+0xD8], 0x04
        CallAt(c, 0x0017C330, 0x001519C3);  // 001519BE call 0x0017C330
        W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 001519C3 mov dword ptr [esp+0xD0], 0xFFFFFFFF
        // 001519CE mov edi, edi (filler)
    }
    c.eax = R32(c.eax);  // 001519D0 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 001519D2 mov eax, [eax+0x08]
    c.ecx = 0u;  // 001519D5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 001519D9 setl cl
    c.eax = c.ecx;  // 001519DC mov eax, ecx
    if (c.eax == c.ebx) goto loc_00151B8F;  // 001519E0 jz 0x00151B8F
    c.edx = R32(c.esp + 0xD8u);  // 001519E6 mov edx, [esp+0xD8]
    Push(c, c.edx);  // 001519ED push edx
    CallAt(c, 0x0011DB20, 0x001519F3);  // 001519EE call 0x0011DB20
    c.esi = c.eax;  // 001519F3 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001519F5 add esp, 0x04
    if (c.esi == c.ebx) {  // 001519FA jnz 0x00151A01
        c.esi = 0x922E94u;  // 001519FC mov esi, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00151A01 push 0xAEAE4E0B
    c.ecx = c.esi;  // 00151A06 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151A0D);  // 00151A08 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00151A0F jnz 0x00151A44
        W32(c.esp + 0x4Cu, c.ebx);  // 00151A11 mov [esp+0x4C], ebx
        W32(c.esp + 0x50u, c.ebx);  // 00151A15 mov [esp+0x50], ebx
        W32(c.esp + 0x54u, c.ebx);  // 00151A19 mov [esp+0x54], ebx
        c.eax = c.esp + 0x4Cu;  // 00151A1D lea eax, [esp+0x4C]
        Push(c, c.eax);  // 00151A21 push eax
        Push(c, 0xAEAE4E0Bu);  // 00151A22 push 0xAEAE4E0B
        c.ecx = c.esi;  // 00151A27 mov ecx, esi
        W32(c.esp + 0xD8u, 0x5u);  // 00151A29 mov dword ptr [esp+0xD8], 0x05
        CallAt(c, 0x0017C330, 0x00151A39);  // 00151A34 call 0x0017C330
        W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 00151A39 mov dword ptr [esp+0xD0], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00151A44 mov esi, [eax]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 00151A49 jb 0x00151A5A
        c.eax = c.edi + 0x1u;  // 00151A4B lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00151A4E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00151A51 push ecx
        Push(c, c.eax);  // 00151A52 push eax
        c.ecx = c.esi;  // 00151A53 mov ecx, esi
        CallAt(c, 0x0017BD20, 0x00151A5A);  // 00151A55 call 0x0017BD20
    }
    c.eax = R32(c.esi);  // 00151A5A mov eax, [esi]
    c.ecx = R32(c.eax + c.ebp * 1);  // 00151A5C mov ecx, [eax+ebp*1]
    c.eax = c.eax + c.ebp;  // 00151A5F add eax, ebp
    c.esp = c.esp - 0xCu;  // 00151A61 sub esp, 0x0C
    c.edx = c.esp;  // 00151A64 mov edx, esp
    W32(c.edx, c.ecx);  // 00151A66 mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 00151A68 mov ecx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00151A6B mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.ecx);  // 00151A6E mov [edx+0x04], ecx
    c.ecx = c.esp + 0x70u;  // 00151A71 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00151A75 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00151A76 mov [edx+0x08], eax
    CallAt(c, 0x00121B30, 0x00151A7E);  // 00151A79 call 0x00121B30
    c.edx = c.eax;  // 00151A7E mov edx, eax
    c.ebp = R32(c.edx);  // 00151A80 mov ebp, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 00151A82 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00151A85 mov edx, [edx+0x08]
    W32(c.esp + 0xB8u, c.ecx);  // 00151A88 mov [esp+0xB8], ecx
    c.ecx = R32(c.eax);  // 00151A8F mov ecx, [eax]
    W32(c.esp + 0xBCu, c.edx);  // 00151A91 mov [esp+0xBC], edx
    c.edx = R32(c.eax + 0x4u);  // 00151A98 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00151A9B mov eax, [eax+0x08]
    W32(c.esp + 0xC0u, c.ecx);  // 00151A9E mov [esp+0xC0], ecx
    c.ecx = R32(c.esp + 0xE8u);  // 00151AA5 mov ecx, [esp+0xE8]
    Push(c, c.ecx);  // 00151AAC push ecx
    W32(c.esp + 0xC8u, c.edx);  // 00151AAD mov [esp+0xC8], edx
    W32(c.esp + 0xCCu, c.eax);  // 00151AB4 mov [esp+0xCC], eax
    CallAt(c, 0x0011DB20, 0x00151AC0);  // 00151ABB call 0x0011DB20
    c.esi = c.eax;  // 00151AC0 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00151AC2 add esp, 0x14
    if (c.esi == c.ebx) {  // 00151AC7 jnz 0x00151ACE
        c.esi = 0x922E94u;  // 00151AC9 mov esi, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 00151ACE push 0xAEAE4E0B
    c.ecx = c.esi;  // 00151AD3 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151ADA);  // 00151AD5 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00151ADC jnz 0x00151B11
        W32(c.esp + 0x40u, c.ebx);  // 00151ADE mov [esp+0x40], ebx
        W32(c.esp + 0x44u, c.ebx);  // 00151AE2 mov [esp+0x44], ebx
        W32(c.esp + 0x48u, c.ebx);  // 00151AE6 mov [esp+0x48], ebx
        c.edx = c.esp + 0x40u;  // 00151AEA lea edx, [esp+0x40]
        Push(c, c.edx);  // 00151AEE push edx
        Push(c, 0xAEAE4E0Bu);  // 00151AEF push 0xAEAE4E0B
        c.ecx = c.esi;  // 00151AF4 mov ecx, esi
        W32(c.esp + 0xD8u, 0x6u);  // 00151AF6 mov dword ptr [esp+0xD8], 0x06
        CallAt(c, 0x0017C330, 0x00151B06);  // 00151B01 call 0x0017C330
        W32(c.esp + 0xD0u, 0xFFFFFFFFu);  // 00151B06 mov dword ptr [esp+0xD0], 0xFFFFFFFF
    }
    c.esi = R32(c.eax);  // 00151B11 mov esi, [eax]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 00151B16 jb 0x00151B27
        c.eax = c.edi + 0x1u;  // 00151B18 lea eax, [edi+0x01]
        c.ecx = c.eax + 0x3u;  // 00151B1B lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00151B1E push ecx
        Push(c, c.eax);  // 00151B1F push eax
        c.ecx = c.esi;  // 00151B20 mov ecx, esi
        CallAt(c, 0x0017BD20, 0x00151B27);  // 00151B22 call 0x0017BD20
    }
    c.eax = R32(c.esi);  // 00151B27 mov eax, [esi]
    c.ecx = R32(c.esp + 0x14u);  // 00151B29 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0xA8u);  // 00151B2D mov edx, [esp+0xA8]
    c.eax = c.eax + c.ecx;  // 00151B34 add eax, ecx
    c.ecx = R32(c.esp + 0xACu);  // 00151B36 mov ecx, [esp+0xAC]
    W32(c.eax, c.ebp);  // 00151B3D mov [eax], ebp
    W32(c.eax + 0x4u, c.edx);  // 00151B3F mov [eax+0x04], edx
    c.edx = R32(c.esp + 0xB0u);  // 00151B42 mov edx, [esp+0xB0]
    W32(c.eax + 0x8u, c.ecx);  // 00151B49 mov [eax+0x08], ecx
    c.ecx = R32(c.esp + 0xB4u);  // 00151B4C mov ecx, [esp+0xB4]
    W32(c.eax + 0xCu, c.edx);  // 00151B53 mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0xB8u);  // 00151B56 mov edx, [esp+0xB8]
    W32(c.eax + 0x10u, c.ecx);  // 00151B5D mov [eax+0x10], ecx
    Push(c, c.edi);  // 00151B60 push edi
    Push(c, c.ecx);  // 00151B61 push ecx
    c.ecx = R32(c.esp + 0xE0u);  // 00151B62 mov ecx, [esp+0xE0]
    W32(c.eax + 0x14u, c.edx);  // 00151B69 mov [eax+0x14], edx
    c.eax = c.esp;  // 00151B6C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00151B6E mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 00151B72 mov [eax], ecx
    CallAt(c, 0x0014A6D0, 0x00151B79);  // 00151B74 call 0x0014A6D0
    c.eax = R32(c.esp + 0x1Cu);  // 00151B79 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 00151B7D add esp, 0x08
    c.edi = c.edi + 1u;  // 00151B80 inc edi
    c.eax = c.eax + 0x18u;  // 00151B81 add eax, 0x18
    W32(c.esp + 0x14u, c.eax);  // 00151B84 mov [esp+0x14], eax
    c.ebp = c.eax;  // 00151B88 mov ebp, eax
    goto loc_00151970;  // 00151B8A jmp 0x00151970
loc_00151B8F:
    c.ecx = R32(c.esp + 0xC8u);  // 00151B8F mov ecx, [esp+0xC8]
    c.edi = Pop(c);  // 00151B96 pop edi
    c.esi = Pop(c);  // 00151B97 pop esi
    c.ebp = Pop(c);  // 00151B98 pop ebp
    W32(c.fs_base, c.ecx);  // 00151B99 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00151BA0 pop ebx
    c.esp = c.esp + 0xC4u;  // 00151BA1 add esp, 0xC4
    return Ret(c);  // 00151BA7 ret
}

// BroScr_FollowEntInit (00151E70): (an AI, the one to follow) an AI that follows another's trail: its end notifies set, its goal radius set, its place in the formation picked (BroScr_InitRandomFormationOffset), and the trail's places taken as its goal one after another (GScr_SetActorGoalPos), each arrival waited for, with notifies at the end
void BroScr_FollowEntInit(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 00151E70 push ebx
    Push(c, c.ebp);  // 00151E71 push ebp
    Push(c, c.esi);  // 00151E72 push esi
    c.esi = R32(c.esp + 0x14u);  // 00151E73 mov esi, [esp+0x14]
    Push(c, c.edi);  // 00151E77 push edi
    Push(c, 0x6730AE8u);  // 00151E78 push 0x6730AE8
    Push(c, c.esi);  // 00151E7D push esi
    CallAt(c, R32(0x922188u), 0x00151E84);  // 00151E7E call [0x00922188]
    Push(c, 0x49C98989u);  // 00151E84 push 0x49C98989
    Push(c, c.esi);  // 00151E89 push esi
    CallAt(c, R32(0x922188u), 0x00151E90);  // 00151E8A call [0x00922188]
    c.ebp = R32(c.esp + 0x24u);  // 00151E90 mov ebp, [esp+0x24]
    Push(c, 0xB93F38BFu);  // 00151E94 push 0xB93F38BF
    Push(c, c.ebp);  // 00151E99 push ebp
    CallAt(c, R32(0x922188u), 0x00151EA0);  // 00151E9A call [0x00922188]
    Push(c, 0xCC07A20Au);  // 00151EA0 push 0xCC07A20A
    Push(c, c.ebp);  // 00151EA5 push ebp
    CallAt(c, R32(0x922188u), 0x00151EAC);  // 00151EA6 call [0x00922188]
    Push(c, 0x0u);  // 00151EAC push 0x00
    Push(c, c.esi);  // 00151EAE push esi
    CallAt(c, R32(0x922DF4u), 0x00151EB5);  // 00151EAF call [0x00922DF4]
    c.esi = R32(0x922EC0u);  // 00151EB5 mov esi, [0x00922EC0]
    c.esp = c.esp + 0x28u;  // 00151EBB add esp, 0x28
    // 00151EBE mov edi, edi (filler)
loc_00151EC0:
    c.eax = 0x14559F8Cu;  // 00151EC0 mov eax, 0x14559F8C
    Push(c, c.eax);  // 00151EC5 push eax
    Push(c, c.ecx);  // 00151EC6 push ecx
    c.eax = c.esp;  // 00151EC7 mov eax, esp
    W32(c.eax, c.ebp);  // 00151EC9 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x00151ED0);  // 00151ECB call 0x0011E570
    c.eax = R32(0x922EC0u);  // 00151ED0 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 00151ED5 add esp, 0x08
    if (c.esi != c.eax) {  // 00151EDA jz 0x00151EEA
        Push(c, c.esi);  // 00151EDC push esi
        Push(c, c.ecx);  // 00151EDD push ecx
        c.eax = c.esp;  // 00151EDE mov eax, esp
        W32(c.eax, c.ebp);  // 00151EE0 mov [eax], ebp
        CallAt(c, 0x0014A6D0, 0x00151EE7);  // 00151EE2 call 0x0014A6D0
        c.esp = c.esp + 0x8u;  // 00151EE7 add esp, 0x08
    }
    Push(c, c.ebp);  // 00151EEA push ebp
    CallAt(c, 0x0011DB20, 0x00151EF0);  // 00151EEB call 0x0011DB20
    c.esi = c.eax;  // 00151EF0 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00151EF2 add esp, 0x04
    if (c.esi == 0) {  // 00151EF7 jnz 0x00151EFE
        c.esi = 0x922E94u;  // 00151EF9 mov esi, 0x922E94
    }
    Push(c, 0xEA4A313Au);  // 00151EFE push 0xEA4A313A
    c.ecx = c.esi;  // 00151F03 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151F0A);  // 00151F05 call 0x0011DB70
    if (c.eax == 0) {  // 00151F0C jnz 0x00151F20
        c.eax = R32(0x922EC0u);  // 00151F0E mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00151F13 push eax
        Push(c, 0xEA4A313Au);  // 00151F14 push 0xEA4A313A
        c.ecx = c.esi;  // 00151F19 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00151F20);  // 00151F1B call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 00151F20 mov edi, [eax]
    Push(c, c.ebp);  // 00151F22 push ebp
    CallAt(c, 0x0011DB20, 0x00151F28);  // 00151F23 call 0x0011DB20
    c.esi = c.eax;  // 00151F28 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00151F2A add esp, 0x04
    if (c.esi == 0) {  // 00151F2F jnz 0x00151F36
        c.esi = 0x922E94u;  // 00151F31 mov esi, 0x922E94
    }
    Push(c, 0x96F9883Fu);  // 00151F36 push 0x96F9883F
    c.ecx = c.esi;  // 00151F3B mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151F42);  // 00151F3D call 0x0011DB70
    c.ecx = c.eax;  // 00151F42 mov ecx, eax
    if (c.ecx == 0) {  // 00151F46 jnz 0x00151F5C
        c.eax = R32(0x922EC0u);  // 00151F48 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00151F4D push eax
        Push(c, 0x96F9883Fu);  // 00151F4E push 0x96F9883F
        c.ecx = c.esi;  // 00151F53 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00151F5A);  // 00151F55 call 0x0011EA10
        c.ecx = c.eax;  // 00151F5A mov ecx, eax
    }
    c.eax = c.edi;  // 00151F5C mov eax, edi
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 00151F5E cdq
    { uint32_t ea = (uint32_t)(c.ecx); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x151F5F, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x151F5F, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x151F5F, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 00151F5F idiv [ecx]
    Push(c, c.ebp);  // 00151F61 push ebp
    c.ebx = c.eax;  // 00151F62 mov ebx, eax
    c.ebx = c.ebx << 1u;  // 00151F64 shl ebx, 0x01
    CallAt(c, 0x0011DB20, 0x00151F6B);  // 00151F66 call 0x0011DB20
    c.esi = c.eax;  // 00151F6B mov esi, eax
    c.esp = c.esp + 0x4u;  // 00151F6D add esp, 0x04
    if (c.esi == 0) {  // 00151F72 jnz 0x00151F79
        c.esi = 0x922E94u;  // 00151F74 mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 00151F79 push 0x5CD3D8B8
    c.ecx = c.esi;  // 00151F7E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151F85);  // 00151F80 call 0x0011DB70
    c.edi = c.eax;  // 00151F85 mov edi, eax
    if (c.edi == 0) {  // 00151F89 jnz 0x00151F9F
        c.eax = R32(0x922EC0u);  // 00151F8B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00151F90 push eax
        Push(c, 0x5CD3D8B8u);  // 00151F91 push 0x5CD3D8B8
        c.ecx = c.esi;  // 00151F96 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00151F9D);  // 00151F98 call 0x0011EA10
        c.edi = c.eax;  // 00151F9D mov edi, eax
    }
    c.eax = R32(c.esp + 0x18u);  // 00151F9F mov eax, [esp+0x18]
    Push(c, c.eax);  // 00151FA3 push eax
    CallAt(c, 0x0011DB20, 0x00151FA9);  // 00151FA4 call 0x0011DB20
    c.esi = c.eax;  // 00151FA9 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00151FAB add esp, 0x04
    if (c.esi == 0) {  // 00151FB0 jnz 0x00151FB7
        c.esi = 0x922E94u;  // 00151FB2 mov esi, 0x922E94
    }
    Push(c, 0x185CAC5Bu);  // 00151FB7 push 0x185CAC5B
    c.ecx = c.esi;  // 00151FBC mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00151FC3);  // 00151FBE call 0x0011DB70
    if (c.eax == 0) {  // 00151FC5 jnz 0x00151FD9
        c.eax = R32(0x922EC0u);  // 00151FC7 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00151FCC push eax
        Push(c, 0x185CAC5Bu);  // 00151FCD push 0x185CAC5B
        c.ecx = c.esi;  // 00151FD2 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00151FD9);  // 00151FD4 call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 00151FD9 mov ecx, [eax]
    ua = c.ecx; ub = R32(c.edi);
    Push(c, c.ebp);  // 00151FDD push ebp
    if (int32_t(ua) < int32_t(ub)) {  // 00151FDE jnl 0x0015209C
        CallAt(c, 0x0011DB20, 0x00151FE9);  // 00151FE4 call 0x0011DB20
        c.esi = c.eax;  // 00151FE9 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00151FEB add esp, 0x04
        if (c.esi == 0) {  // 00151FF0 jnz 0x00151FF7
            c.esi = 0x922E94u;  // 00151FF2 mov esi, 0x922E94
        }
        Push(c, 0x5CD3D8B8u);  // 00151FF7 push 0x5CD3D8B8
        c.ecx = c.esi;  // 00151FFC mov ecx, esi
        CallAt(c, 0x0011DB70, 0x00152003);  // 00151FFE call 0x0011DB70
        c.edi = c.eax;  // 00152003 mov edi, eax
        if (c.edi == 0) {  // 00152007 jnz 0x0015201D
            c.eax = R32(0x922EC0u);  // 00152009 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 0015200E push eax
            Push(c, 0x5CD3D8B8u);  // 0015200F push 0x5CD3D8B8
            c.ecx = c.esi;  // 00152014 mov ecx, esi
            CallAt(c, 0x0011EA10, 0x0015201B);  // 00152016 call 0x0011EA10
            c.edi = c.eax;  // 0015201B mov edi, eax
        }
        Push(c, c.ebp);  // 0015201D push ebp
        CallAt(c, 0x0011DB20, 0x00152023);  // 0015201E call 0x0011DB20
        c.esi = c.eax;  // 00152023 mov esi, eax
        c.esp = c.esp + 0x4u;  // 00152025 add esp, 0x04
        if (c.esi == 0) {  // 0015202A jnz 0x00152031
            c.esi = 0x922E94u;  // 0015202C mov esi, 0x922E94
        }
        Push(c, 0x9AEC9C1Au);  // 00152031 push 0x9AEC9C1A
        c.ecx = c.esi;  // 00152036 mov ecx, esi
        CallAt(c, 0x0011DB70, 0x0015203D);  // 00152038 call 0x0011DB70
        if (c.eax == 0) {  // 0015203F jnz 0x00152053
            c.eax = R32(0x922EC0u);  // 00152041 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00152046 push eax
            Push(c, 0x9AEC9C1Au);  // 00152047 push 0x9AEC9C1A
            c.ecx = c.esi;  // 0015204C mov ecx, esi
            CallAt(c, 0x0011EA10, 0x00152053);  // 0015204E call 0x0011EA10
        }
        c.eax = R32(c.eax);  // 00152053 mov eax, [eax]
        c.esi = R32(c.edi);  // 00152055 mov esi, [edi]
        c.eax = c.eax + c.ebx;  // 00152057 add eax, ebx
        c.ebx = R32(c.esp + 0x18u);  // 00152059 mov ebx, [esp+0x18]
        Push(c, c.ebx);  // 0015205D push ebx
        c.esi = c.esi + c.eax;  // 0015205E add esi, eax
        CallAt(c, 0x0011DB20, 0x00152065);  // 00152060 call 0x0011DB20
        c.edi = c.eax;  // 00152065 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00152067 add esp, 0x04
        if (c.edi == 0) {  // 0015206C jnz 0x00152073
            c.edi = 0x922E94u;  // 0015206E mov edi, 0x922E94
        }
        Push(c, 0x185CAC5Bu);  // 00152073 push 0x185CAC5B
        c.ecx = c.edi;  // 00152078 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015207F);  // 0015207A call 0x0011DB70
        if (c.eax == 0) {  // 00152081 jnz 0x00152095
            c.eax = R32(0x922EC0u);  // 00152083 mov eax, [0x00922EC0]
            Push(c, c.eax);  // 00152088 push eax
            Push(c, 0x185CAC5Bu);  // 00152089 push 0x185CAC5B
            c.ecx = c.edi;  // 0015208E mov ecx, edi
            CallAt(c, 0x0011EA10, 0x00152095);  // 00152090 call 0x0011EA10
        }
        c.esi = c.esi - R32(c.eax);  // 00152095 sub esi, [eax]
        goto loc_0015214F;  // 00152097 jmp 0x0015214F
    }
    CallAt(c, 0x0011DB20, 0x001520A1);  // 0015209C call 0x0011DB20
    c.esi = c.eax;  // 001520A1 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001520A3 add esp, 0x04
    if (c.esi == 0) {  // 001520A8 jnz 0x001520AF
        c.esi = 0x922E94u;  // 001520AA mov esi, 0x922E94
    }
    Push(c, 0x9AEC9C1Au);  // 001520AF push 0x9AEC9C1A
    c.ecx = c.esi;  // 001520B4 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001520BB);  // 001520B6 call 0x0011DB70
    if (c.eax == 0) {  // 001520BD jnz 0x001520D1
        c.eax = R32(0x922EC0u);  // 001520BF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001520C4 push eax
        Push(c, 0x9AEC9C1Au);  // 001520C5 push 0x9AEC9C1A
        c.ecx = c.esi;  // 001520CA mov ecx, esi
        CallAt(c, 0x0011EA10, 0x001520D1);  // 001520CC call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x18u);  // 001520D1 mov edx, [esp+0x18]
    c.ebx = R32(c.eax);  // 001520D5 mov ebx, [eax]
    Push(c, c.edx);  // 001520D7 push edx
    CallAt(c, 0x0011DB20, 0x001520DD);  // 001520D8 call 0x0011DB20
    c.esi = c.eax;  // 001520DD mov esi, eax
    c.esp = c.esp + 0x4u;  // 001520DF add esp, 0x04
    if (c.esi == 0) {  // 001520E4 jnz 0x001520EB
        c.esi = 0x922E94u;  // 001520E6 mov esi, 0x922E94
    }
    Push(c, 0x185CAC5Bu);  // 001520EB push 0x185CAC5B
    c.ecx = c.esi;  // 001520F0 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x001520F7);  // 001520F2 call 0x0011DB70
    if (c.eax == 0) {  // 001520F9 jnz 0x0015210D
        c.eax = R32(0x922EC0u);  // 001520FB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00152100 push eax
        Push(c, 0x185CAC5Bu);  // 00152101 push 0x185CAC5B
        c.ecx = c.esi;  // 00152106 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0015210D);  // 00152108 call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 0015210D mov edi, [eax]
    Push(c, c.ebp);  // 0015210F push ebp
    CallAt(c, 0x0011DB20, 0x00152115);  // 00152110 call 0x0011DB20
    c.esi = c.eax;  // 00152115 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00152117 add esp, 0x04
    if (c.esi == 0) {  // 0015211C jnz 0x00152123
        c.esi = 0x922E94u;  // 0015211E mov esi, 0x922E94
    }
    Push(c, 0x5CD3D8B8u);  // 00152123 push 0x5CD3D8B8
    c.ecx = c.esi;  // 00152128 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0015212F);  // 0015212A call 0x0011DB70
    if (c.eax == 0) {  // 00152131 jnz 0x00152145
        c.eax = R32(0x922EC0u);  // 00152133 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00152138 push eax
        Push(c, 0x5CD3D8B8u);  // 00152139 push 0x5CD3D8B8
        c.ecx = c.esi;  // 0015213E mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00152145);  // 00152140 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 00152145 mov esi, [eax]
    c.esi = c.esi - c.edi;  // 00152147 sub esi, edi
    c.esi = c.esi + c.ebx;  // 00152149 add esi, ebx
    c.ebx = R32(c.esp + 0x18u);  // 0015214B mov ebx, [esp+0x18]
loc_0015214F:
    if (int32_t(c.esi) < 0) goto loc_00152238;  // 00152151 jl 0x00152238
    Push(c, c.ebp);  // 00152157 push ebp
    CallAt(c, 0x0011DB20, 0x0015215D);  // 00152158 call 0x0011DB20
    c.edi = c.eax;  // 0015215D mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015215F add esp, 0x04
    if (c.edi == 0) {  // 00152164 jnz 0x0015216B
        c.edi = 0x922E94u;  // 00152166 mov edi, 0x922E94
    }
    Push(c, 0x217D7784u);  // 0015216B push 0x217D7784
    c.ecx = c.edi;  // 00152170 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00152177);  // 00152172 call 0x0011DB70
    if (c.eax == 0) {  // 00152179 jnz 0x00152195
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015217B mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.eax & 0xFF)));  // 00152180 mov byte ptr [esp+0x14], al
        c.ecx = R32(c.esp + 0x14u);  // 00152184 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 00152188 push ecx
        Push(c, 0x217D7784u);  // 00152189 push 0x217D7784
        c.ecx = c.edi;  // 0015218E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00152195);  // 00152190 call 0x0011EA10
    }
    ua = uint32_t(R8(c.eax)); ub = 0x0u;
    Push(c, c.ebp);  // 00152198 push ebp
    if (ua != ub) {  // 00152199 jz 0x001521E8
        CallAt(c, 0x0011DB20, 0x001521A0);  // 0015219B call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 001521A0 add esp, 0x04
        if (c.eax == 0) {  // 001521A5 jnz 0x001521AC
            c.eax = 0x922E94u;  // 001521A7 mov eax, 0x922E94
        }
        Push(c, 0xAEAE4E0Bu);  // 001521AC push 0xAEAE4E0B
        c.ecx = c.eax;  // 001521B1 mov ecx, eax
        CallAt(c, 0x0017C400, 0x001521B8);  // 001521B3 call 0x0017C400
        c.edi = c.eax;  // 001521B8 mov edi, eax
        if (c.esi < R32(c.edi + 0x8u)) {  // 001521BD jnb 0x001521CC
            c.eax = R32(c.edi);  // 001521BF mov eax, [edi]
            c.edx = c.esi + c.esi * 2;  // 001521C1 lea edx, [esi+esi*2]
            c.eax = c.eax + c.edx * 8;  // 001521C4 lea eax, [eax+edx*8]
            c.eax = c.eax + 0xCu;  // 001521C7 add eax, 0x0C
            goto loc_0015222D;  // 001521CA jmp 0x0015222D
        }
        c.ecx = c.esi + 0x4u;  // 001521CC lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 001521CF push ecx
        c.edx = c.esi + 0x1u;  // 001521D0 lea edx, [esi+0x01]
        Push(c, c.edx);  // 001521D3 push edx
        c.ecx = c.edi;  // 001521D4 mov ecx, edi
        CallAt(c, 0x0017BD20, 0x001521DB);  // 001521D6 call 0x0017BD20
        c.ecx = R32(c.edi);  // 001521DB mov ecx, [edi]
        c.eax = c.esi + c.esi * 2;  // 001521DD lea eax, [esi+esi*2]
        c.eax = c.ecx + c.eax * 8;  // 001521E0 lea eax, [ecx+eax*8]
        c.eax = c.eax + 0xCu;  // 001521E3 add eax, 0x0C
        goto loc_0015222D;  // 001521E6 jmp 0x0015222D
    }
    CallAt(c, 0x0011DB20, 0x001521ED);  // 001521E8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001521ED add esp, 0x04
    if (c.eax == 0) {  // 001521F2 jnz 0x001521F9
        c.eax = 0x922E94u;  // 001521F4 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 001521F9 push 0xAEAE4E0B
    c.ecx = c.eax;  // 001521FE mov ecx, eax
    CallAt(c, 0x0017C400, 0x00152205);  // 00152200 call 0x0017C400
    c.edi = c.eax;  // 00152205 mov edi, eax
    if (c.esi < R32(c.edi + 0x8u)) {  // 0015220A jnb 0x00152216
        c.eax = R32(c.edi);  // 0015220C mov eax, [edi]
        c.edx = c.esi + c.esi * 2;  // 0015220E lea edx, [esi+esi*2]
        c.eax = c.eax + c.edx * 8;  // 00152211 lea eax, [eax+edx*8]
        goto loc_0015222D;  // 00152214 jmp 0x0015222D
    }
    c.ecx = c.esi + 0x4u;  // 00152216 lea ecx, [esi+0x04]
    Push(c, c.ecx);  // 00152219 push ecx
    c.edx = c.esi + 0x1u;  // 0015221A lea edx, [esi+0x01]
    Push(c, c.edx);  // 0015221D push edx
    c.ecx = c.edi;  // 0015221E mov ecx, edi
    CallAt(c, 0x0017BD20, 0x00152225);  // 00152220 call 0x0017BD20
    c.ecx = R32(c.edi);  // 00152225 mov ecx, [edi]
    c.eax = c.esi + c.esi * 2;  // 00152227 lea eax, [esi+esi*2]
    c.eax = c.ecx + c.eax * 8;  // 0015222A lea eax, [ecx+eax*8]
loc_0015222D:
    Push(c, c.eax);  // 0015222D push eax
    Push(c, c.ebx);  // 0015222E push ebx
    CallAt(c, R32(0x922684u), 0x00152235);  // 0015222F call [0x00922684]
    c.esp = c.esp + 0x8u;  // 00152235 add esp, 0x08
loc_00152238:
    Push(c, c.ebp);  // 00152238 push ebp
    CallAt(c, 0x0011DB20, 0x0015223E);  // 00152239 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015223E add esp, 0x04
    if (c.eax == 0) {  // 00152243 jnz 0x0015224A
        c.eax = 0x922E94u;  // 00152245 mov eax, 0x922E94
    }
    Push(c, 0xAEAE4E0Bu);  // 0015224A push 0xAEAE4E0B
    c.ecx = c.eax;  // 0015224F mov ecx, eax
    CallAt(c, 0x0017C400, 0x00152256);  // 00152251 call 0x0017C400
    c.edx = R32(c.eax + 0x8u);  // 00152256 mov edx, [eax+0x08]
    c.edx = c.edx - 1u;  // 00152259 dec edx
    if (c.esi != c.edx) goto loc_00151EC0;  // 0015225C jnz 0x00151EC0
    Push(c, 0xCC07A20Au);  // 00152262 push 0xCC07A20A
    Push(c, c.ebp);  // 00152267 push ebp
    CallAt(c, R32(0x9221A4u), 0x0015226E);  // 00152268 call [0x009221A4]
    Push(c, 0xA3122EC6u);  // 0015226E push 0xA3122EC6
    Push(c, c.ebp);  // 00152273 push ebp
    CallAt(c, R32(0x9221A4u), 0x0015227A);  // 00152274 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0015227A add esp, 0x0C
    c.eax = c.esp;  // 0015227D mov eax, esp
    Push(c, 0x151BB0u);  // 0015227F push 0x151BB0
    Push(c, 0x0u);  // 00152284 push 0x00
    Push(c, 0x0u);  // 00152286 push 0x00
    Push(c, 0x0u);  // 00152288 push 0x00
    Push(c, 0x0u);  // 0015228A push 0x00
    W32(c.eax, c.ebp);  // 0015228C mov [eax], ebp
    CallAt(c, 0x0011A910, 0x00152293);  // 0015228E call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00152293 add esp, 0x18
    goto loc_00151EC0;  // 00152296 jmp 0x00151EC0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00125290) { decomp::BroScr_ThrowGrenadeAtTarget_2(ctx); }
DECOMP_FUNC(001288E0) { decomp::Bro__treefall_callbacked__treefall(ctx); }
DECOMP_FUNC(001301D0) { decomp::BroScr_StrafeImpacts(ctx); }
DECOMP_FUNC(00133950) { decomp::BroScr_EngineSmokeTrail(ctx); }
DECOMP_FUNC(00135870) { decomp::BroScr_PlayerHopSplineMath(ctx); }
DECOMP_FUNC(00137D60) { decomp::BroScr_SetupExploders(ctx); }
DECOMP_FUNC(00138BA0) { decomp::BroScr_PanzerfaustAmmoBox(ctx); }
DECOMP_FUNC(0013ACA0) { decomp::BroScr_TankSpawnerThink(ctx); }
DECOMP_FUNC(0013B880) { decomp::BroScr_FollowNodeChain(ctx); }
DECOMP_FUNC(001400C0) { decomp::BroScr_PlayerHopOverWall(ctx); }
DECOMP_FUNC(00141C00) { decomp::BroScr_HalftrackGunnerGrenadeHint(ctx); }
DECOMP_FUNC(00142070) { decomp::BroScr_SpawnGuyDiedThink(ctx); }
DECOMP_FUNC(00142800) { decomp::BroScr_InfinitePanzerfaust(ctx); }
DECOMP_FUNC(00148080) { decomp::BroScr_VehicleRiderMount(ctx); }
DECOMP_FUNC(00149200) { decomp::BroScr_FriendlyChatTriggerThink(ctx); }
DECOMP_FUNC(00149B90) { decomp::BroScr_DeleteRiders(ctx); }
DECOMP_FUNC(0014AAA0) { decomp::BroScr_StukaDropBombs(ctx); }
DECOMP_FUNC(0014C5A0) { decomp::BroScr_SquadManagerSpawnSquad(ctx); }
DECOMP_FUNC(0014E020) { decomp::BroScr_VehicleCheckBlocker(ctx); }
DECOMP_FUNC(0014F000) { decomp::BroScr_SetupStackers_2(ctx); }
DECOMP_FUNC(0014F560) { decomp::BroScr_SetupStackers(ctx); }
DECOMP_FUNC(0014FB70) { decomp::BroScr_WallHopTrigger(ctx); }
DECOMP_FUNC(00151370) { decomp::BroScr_FollowEntUpdate(ctx); }
DECOMP_FUNC(00151E70) { decomp::BroScr_FollowEntInit(ctx); }
