// script / g_script, agent 1 round 92: threads of the common scripts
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

// BroScr_TankHullGunnerThink (00153420): (a tank's gun, its settings) a tank's hull gunner: its team (axis when it has none), the first notify waited for, then in a loop the player followed (ScrEnt_TrackPlayer) with an error that grows with the distance and shrinks with script_accuracy, bursts fired by notifies with waits between them, a pause whenever it is stunned (BroScr_StunnedWait), and a queue of other targets taken first
void BroScr_TankHullGunnerThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00153420 push 0xFFFFFFFF
    Push(c, 0x36D2CFu);  // 00153422 push 0x36D2CF
    c.eax = R32(c.fs_base);  // 00153427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015342D push eax
    W32(c.fs_base, c.esp);  // 0015342E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xDCu;  // 00153435 sub esp, 0xDC
    Push(c, c.ebx);  // 0015343B push ebx
    Push(c, c.ebp);  // 0015343C push ebp
    Push(c, c.esi);  // 0015343D push esi
    Push(c, c.edi);  // 0015343E push edi
    c.esi = R32(c.esp + 0xFCu);  // 0015343F mov esi, [esp+0xFC]
    c.eax = c.esp + 0x104u;  // 00153446 lea eax, [esp+0x104]
    Push(c, c.eax);  // 0015344D push eax
    c.ecx = c.esp + 0x104u;  // 0015344E lea ecx, [esp+0x104]
    Push(c, c.ecx);  // 00153455 push ecx
    Push(c, c.ecx);  // 00153456 push ecx
    c.eax = c.esp;  // 00153457 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00153459 mov [esp+0x28], esp
    Push(c, 0x13F190u);  // 0015345D push 0x13F190
    c.ebx = 0u;  // 00153462 xor ebx, ebx
    Push(c, c.ebx);  // 00153464 push ebx
    Push(c, c.ebx);  // 00153465 push ebx
    Push(c, c.ebx);  // 00153466 push ebx
    Push(c, c.ebx);  // 00153467 push ebx
    W32(c.esp + 0x114u, 0x1u);  // 00153468 mov dword ptr [esp+0x114], 0x01
    W32(c.eax, c.esi);  // 00153473 mov [eax], esi
    CallAt(c, 0x0045AFF0, 0x0015347A);  // 00153475 call 0x0045AFF0
    Push(c, 0x6730AE8u);  // 0015347A push 0x6730AE8
    Push(c, c.esi);  // 0015347F push esi
    CallAt(c, R32(0x922188u), 0x00153486);  // 00153480 call [0x00922188]
    c.esp = c.esp + 0x24u;  // 00153486 add esp, 0x24
    c.eax = c.esp;  // 00153489 mov eax, esp
    c.edx = c.esp + 0x1Fu;  // 0015348B lea edx, [esp+0x1F]
    W32(c.esp + 0x20u, c.esp);  // 0015348F mov [esp+0x20], esp
    Push(c, c.edx);  // 00153493 push edx
    W32(c.eax, c.esi);  // 00153494 mov [eax], esi
    CallAt(c, 0x001925E0, 0x0015349B);  // 00153496 call 0x001925E0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0015349B mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015349D add esp, 0x08
    if ((c.eax & 0xFF) == (c.ebx & 0xFF)) goto loc_00153506;  // 001534A2 jz 0x00153506
    Push(c, 0x83208Cu);  // 001534A4 push 0x83208C
    Push(c, c.ecx);  // 001534A9 push ecx
    c.eax = c.esp;  // 001534AA mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 001534AC mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 001534B0 mov [eax], esi
    CallAt(c, 0x001925B0, 0x001534B7);  // 001534B2 call 0x001925B0
    c.esp = c.esp + 0x4u;  // 001534B7 add esp, 0x04
    Push(c, c.eax);  // 001534BA push eax
    CallAt(c, 0x0011D7C0, 0x001534C0);  // 001534BB call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001534C0 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00153506;  // 001534C5 jz 0x00153506
    Push(c, c.esi);  // 001534C7 push esi
    CallAt(c, 0x0011DB20, 0x001534CD);  // 001534C8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001534CD add esp, 0x04
    if (c.eax == c.ebx) {  // 001534D2 jnz 0x001534D9
        c.eax = 0x922E94u;  // 001534D4 mov eax, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 001534D9 push 0x4CED49F6
    c.ecx = c.eax;  // 001534DE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001534E5);  // 001534E0 call 0x0045CD50
    c.edi = c.eax;  // 001534E5 mov edi, eax
    if (R32(c.edi + 0x8u) <= c.ebx) {  // 001534EA jnbe 0x001534F7
        Push(c, 0x4u);  // 001534EC push 0x04
        Push(c, 0x1u);  // 001534EE push 0x01
        c.ecx = c.edi;  // 001534F0 mov ecx, edi
        CallAt(c, 0x00015A90, 0x001534F7);  // 001534F2 call 0x00015A90
    }
    c.eax = R32(0x922EE0u);  // 001534F7 mov eax, [0x00922EE0]
    c.edi = R32(c.edi);  // 001534FC mov edi, [edi]
    c.ecx = R32(c.eax + 0x6ECu);  // 001534FE mov ecx, [eax+0x6EC]
    W32(c.edi, c.ecx);  // 00153504 mov [edi], ecx
loc_00153506:
    Push(c, c.ecx);  // 00153506 push ecx
    c.eax = c.esp;  // 00153507 mov eax, esp
    c.edx = c.esp + 0x1Fu;  // 00153509 lea edx, [esp+0x1F]
    W32(c.esp + 0x20u, c.esp);  // 0015350D mov [esp+0x20], esp
    Push(c, c.edx);  // 00153511 push edx
    W32(c.eax, c.esi);  // 00153512 mov [eax], esi
    CallAt(c, 0x00129830, 0x00153519);  // 00153514 call 0x00129830
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153519 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0015351B add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 00153520 jz 0x00153539
        c.eax = 0x9A652FCDu;  // 00153522 mov eax, 0x9A652FCD
        Push(c, c.eax);  // 00153527 push eax
        Push(c, c.ecx);  // 00153528 push ecx
        c.eax = c.esp;  // 00153529 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0015352B mov [esp+0x24], esp
        W32(c.eax, c.esi);  // 0015352F mov [eax], esi
        CallAt(c, 0x0011E570, 0x00153536);  // 00153531 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 00153536 add esp, 0x08
    }
    W32(c.esp + 0x28u, c.ebx);  // 00153539 mov [esp+0x28], ebx
    // 0015353D lea ecx, [ecx] (filler)
loc_00153540:
    Push(c, c.ecx);  // 00153540 push ecx
    c.eax = c.esp;  // 00153541 mov eax, esp
    W32(c.eax, c.esi);  // 00153543 mov [eax], esi
    c.eax = c.esp + 0x1Fu;  // 00153545 lea eax, [esp+0x1F]
    W32(c.esp + 0x14u, c.esp);  // 00153549 mov [esp+0x14], esp
    Push(c, c.eax);  // 0015354D push eax
    CallAt(c, 0x0014E8C0, 0x00153553);  // 0015354E call 0x0014E8C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153553 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00153555 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153D8C;  // 0015355A jz 0x00153D8C
    Push(c, c.ecx);  // 00153560 push ecx
    c.ecx = R32(0x922E84u);  // 00153561 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153567 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00153569 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0015356D push ecx
    W32(c.eax, c.ecx);  // 0015356E mov [eax], ecx
    c.eax = c.esp;  // 00153570 mov eax, esp
    c.edx = c.esp + 0x3Fu;  // 00153572 lea edx, [esp+0x3F]
    W32(c.esp + 0x18u, c.esp);  // 00153576 mov [esp+0x18], esp
    Push(c, c.edx);  // 0015357A push edx
    W32(c.eax, c.esi);  // 0015357B mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153582);  // 0015357D call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153582 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153584 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153D8C;  // 00153589 jz 0x00153D8C
    c.xmm[0] = X86Xmm{};  // 0015358F xorps xmm0, xmm0
    Push(c, c.ecx);  // 00153592 push ecx
    c.eax = c.esp;  // 00153593 mov eax, esp
    W32(c.eax, c.esi);  // 00153595 mov [eax], esi
    c.eax = c.esp + 0x39u;  // 00153597 lea eax, [esp+0x39]
    W32(c.esp + 0x14u, c.esp);  // 0015359B mov [esp+0x14], esp
    Push(c, c.eax);  // 0015359F push eax
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 001535A0 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 001535A6 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001535AC movss [esp+0x54], xmm0
    CallAt(c, 0x001927C0, 0x001535B7);  // 001535B2 call 0x001927C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001535B7 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 001535B9 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 001535BE jz 0x0015386B
        Push(c, c.esi);  // 001535C4 push esi
        CallAt(c, 0x0011DB20, 0x001535CA);  // 001535C5 call 0x0011DB20
        c.edi = c.eax;  // 001535CA mov edi, eax
        c.esp = c.esp + 0x4u;  // 001535CC add esp, 0x04
        if (c.edi == c.ebx) {  // 001535D1 jnz 0x001535D8
            c.edi = 0x922E94u;  // 001535D3 mov edi, 0x922E94
        }
        Push(c, 0x4CED49F6u);  // 001535D8 push 0x4CED49F6
        c.ecx = c.edi;  // 001535DD mov ecx, edi
        CallAt(c, 0x0011DB70, 0x001535E4);  // 001535DF call 0x0011DB70
        if (c.eax == c.ebx) {  // 001535E6 jnz 0x00153621
            W32(c.esp + 0x8Cu, c.ebx);  // 001535E8 mov [esp+0x8C], ebx
            W32(c.esp + 0x90u, c.ebx);  // 001535EF mov [esp+0x90], ebx
            W32(c.esp + 0x94u, c.ebx);  // 001535F6 mov [esp+0x94], ebx
            c.ecx = c.esp + 0x8Cu;  // 001535FD lea ecx, [esp+0x8C]
            Push(c, c.ecx);  // 00153604 push ecx
            Push(c, 0x4CED49F6u);  // 00153605 push 0x4CED49F6
            c.ecx = c.edi;  // 0015360A mov ecx, edi
            W8(c.esp + 0xFCu, uint8_t(0x2u));  // 0015360C mov byte ptr [esp+0xFC], 0x02
            CallAt(c, 0x0045CC80, 0x00153619);  // 00153614 call 0x0045CC80
            W8(c.esp + 0xF4u, uint8_t(0x1u));  // 00153619 mov byte ptr [esp+0xF4], 0x01
        }
        c.edi = R32(c.eax);  // 00153621 mov edi, [eax]
        if (R32(c.edi + 0x8u) <= c.ebx) {  // 00153626 jnbe 0x00153633
            Push(c, 0x4u);  // 00153628 push 0x04
            Push(c, 0x1u);  // 0015362A push 0x01
            c.ecx = c.edi;  // 0015362C mov ecx, edi
            CallAt(c, 0x00015A90, 0x00153633);  // 0015362E call 0x00015A90
        }
        c.edi = R32(c.edi);  // 00153633 mov edi, [edi]
        c.edx = R32(c.edi);  // 00153635 mov edx, [edi]
        Push(c, c.edx);  // 00153637 push edx
        c.eax = c.esp + 0xD8u;  // 00153638 lea eax, [esp+0xD8]
        Push(c, c.eax);  // 0015363F push eax
        CallAt(c, R32(0x922B20u), 0x00153646);  // 00153640 call [0x00922B20]
        c.ecx = R32(c.eax);  // 00153646 mov ecx, [eax]
        W32(c.esp + 0x7Cu, c.ecx);  // 00153648 mov [esp+0x7C], ecx
        c.edx = R32(c.eax + 0x4u);  // 0015364C mov edx, [eax+0x04]
        W32(c.esp + 0x80u, c.edx);  // 0015364F mov [esp+0x80], edx
        c.eax = R32(c.eax + 0x8u);  // 00153656 mov eax, [eax+0x08]
        c.ecx = c.esp + 0xE8u;  // 00153659 lea ecx, [esp+0xE8]
        Push(c, c.esi);  // 00153660 push esi
        Push(c, c.ecx);  // 00153661 push ecx
        W32(c.esp + 0x8Cu, c.eax);  // 00153662 mov [esp+0x8C], eax
        CallAt(c, R32(0x922B20u), 0x0015366F);  // 00153669 call [0x00922B20]
        c.edx = R32(c.eax);  // 0015366F mov edx, [eax]
        W32(c.esp + 0xCCu, c.edx);  // 00153671 mov [esp+0xCC], edx
        c.ecx = R32(c.eax + 0x4u);  // 00153678 mov ecx, [eax+0x04]
        W32(c.esp + 0xD0u, c.ecx);  // 0015367B mov [esp+0xD0], ecx
        c.edx = R32(c.eax + 0x8u);  // 00153682 mov edx, [eax+0x08]
        c.eax = c.esp + 0x84u;  // 00153685 lea eax, [esp+0x84]
        Push(c, c.eax);  // 0015368C push eax
        c.ecx = c.esp + 0xD0u;  // 0015368D lea ecx, [esp+0xD0]
        Push(c, c.ecx);  // 00153694 push ecx
        W32(c.esp + 0xDCu, c.edx);  // 00153695 mov [esp+0xDC], edx
        CallAt(c, R32(0x922268u), 0x001536A2);  // 0015369C call [0x00922268]
        c.esp = c.esp + 0x14u;  // 001536A2 add esp, 0x14
        c.eax = c.esp;  // 001536A5 mov eax, esp
        FstpF(c, c.esp + 0x5Cu);  // 001536A7 fstp [esp+0x5C]
        W32(c.esp + 0x14u, c.esp);  // 001536AB mov [esp+0x14], esp
        W32(c.eax, c.esi);  // 001536AF mov [eax], esi
        CallAt(c, 0x00192770, 0x001536B6);  // 001536B1 call 0x00192770
        c.edx = R32(c.eax);  // 001536B6 mov edx, [eax]
        LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 001536B8 movss xmm0, dword ptr [esp+0x5C]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x7FEC48u));  // 001536BE mulss xmm0, [0x007FEC48]
        W32(c.esp + 0x18u, c.edx);  // 001536C6 mov [esp+0x18], edx
        LoadSS(c, 1, R32(c.esp + 0x18u));  // 001536CA movss xmm1, dword ptr [esp+0x18]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 001536D0 mulss xmm1, xmm0
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 001536D4 movss [esp+0x3C], xmm1
        c.eax = R32(c.esp + 0x3Cu);  // 001536DA mov eax, [esp+0x3C]
        Push(c, c.eax);  // 001536DE push eax
        CallAt(c, R32(0x922260u), 0x001536E5);  // 001536DF call [0x00922260]
        FstpF(c, c.esp + 0x48u);  // 001536E5 fstp [esp+0x48]
        LoadSS(c, 0, R32(0x922EACu));  // 001536E9 movss xmm0, dword ptr [0x00922EAC]
        c.esp = c.esp + 0x8u;  // 001536F1 add esp, 0x08
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001536F4 movss [esp+0x3C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x38u));  // 001536FA movss xmm0, dword ptr [esp+0x38]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00153707 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0015370B jnp 0x00153719
            c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x40u);  // 0015370D divss xmm0, [esp+0x40]
            W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00153713 movss [esp+0x3C], xmm0
        }
        c.edi = R32(c.esp + 0x40u);  // 00153719 mov edi, [esp+0x40]
        W32(c.esp + 0x14u, c.edi);  // 0015371D mov [esp+0x14], edi
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00153721 movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00153727 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x14u, c.edi);  // 0015372F mov [esp+0x14], edi
        x87_push(c, double(F(c.esp + 0x14u)));  // 00153733 fld [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00153737 fmul [0x0083F008]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0015373D movss [esp+0x50], xmm0
        FstpF(c, c.esp + 0x14u);  // 00153743 fstp [esp+0x14]
        c.ecx = R32(c.esp + 0x14u);  // 00153747 mov ecx, [esp+0x14]
        Push(c, c.ecx);  // 0015374B push ecx
        CallAt(c, R32(0x922230u), 0x00153752);  // 0015374C call [0x00922230]
        c.edx = R32(c.esp + 0x54u);  // 00153752 mov edx, [esp+0x54]
        c.ebp = R32(c.esp + 0x40u);  // 00153756 mov ebp, [esp+0x40]
        FstpF(c, c.esp + 0x14u);  // 0015375A fstp [esp+0x14]
        W32(c.esp + 0x18u, c.edx);  // 0015375E mov [esp+0x18], edx
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 00153762 movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00153768 addss xmm0, [esp+0x14]
        W32(c.esp + 0x14u, c.ebp);  // 0015376E mov [esp+0x14], ebp
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x14u));  // 00153772 mulss xmm0, [esp+0x14]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00153778 movss [esp+0x60], xmm0
        W32(c.esp + 0x14u, c.edi);  // 0015377E mov [esp+0x14], edi
        LoadSS(c, 0, R32(c.esp + 0x14u));  // 00153782 movss xmm0, dword ptr [esp+0x14]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00153788 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x14u, c.edi);  // 00153790 mov [esp+0x14], edi
        x87_push(c, double(F(c.esp + 0x14u)));  // 00153794 fld [esp+0x14]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00153798 fmul [0x0083F008]
        W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0015379E movss [esp+0x64], xmm0
        FstpF(c, c.esp + 0x14u);  // 001537A4 fstp [esp+0x14]
        c.eax = R32(c.esp + 0x14u);  // 001537A8 mov eax, [esp+0x14]
        Push(c, c.eax);  // 001537AC push eax
        CallAt(c, R32(0x922230u), 0x001537B3);  // 001537AD call [0x00922230]
        c.ecx = R32(c.esp + 0x68u);  // 001537B3 mov ecx, [esp+0x68]
        W32(c.esp + 0x18u, c.ecx);  // 001537B7 mov [esp+0x18], ecx
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 001537BB movss xmm0, dword ptr [esp+0x18]
        FstpF(c, c.esp + 0x1Cu);  // 001537C1 fstp [esp+0x1C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 001537C5 addss xmm0, [esp+0x1C]
        W32(c.esp + 0x18u, c.ebp);  // 001537CB mov [esp+0x18], ebp
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 001537CF mulss xmm0, [esp+0x18]
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001537D5 movss [esp+0x5C], xmm0
        W32(c.esp + 0x18u, c.edi);  // 001537DB mov [esp+0x18], edi
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 001537DF movss xmm0, dword ptr [esp+0x18]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 001537E5 mulss xmm0, [0x0083ED2C]
        W32(c.esp + 0x18u, c.edi);  // 001537ED mov [esp+0x18], edi
        x87_push(c, double(F(c.esp + 0x18u)));  // 001537F1 fld [esp+0x18]
        { uint32_t ea = (uint32_t)(0x83F008u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 001537F5 fmul [0x0083F008]
        W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 001537FB movss [esp+0x6C], xmm0
        FstpF(c, c.esp + 0x18u);  // 00153801 fstp [esp+0x18]
        c.edx = R32(c.esp + 0x18u);  // 00153805 mov edx, [esp+0x18]
        Push(c, c.edx);  // 00153809 push edx
        CallAt(c, R32(0x922230u), 0x00153810);  // 0015380A call [0x00922230]
        c.eax = R32(c.esp + 0x70u);  // 00153810 mov eax, [esp+0x70]
        LoadSS(c, 1, R32(c.esp + 0x68u));  // 00153814 movss xmm1, dword ptr [esp+0x68]
        W32(c.esp + 0x1Cu, c.eax);  // 0015381A mov [esp+0x1C], eax
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0015381E movss xmm0, dword ptr [esp+0x1C]
        FstpF(c, c.esp + 0x20u);  // 00153824 fstp [esp+0x20]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00153828 addss xmm0, [esp+0x20]
        W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0015382E movss [esp+0x74], xmm1
        LoadSS(c, 1, R32(c.esp + 0x60u));  // 00153834 movss xmm1, dword ptr [esp+0x60]
        c.ecx = R32(c.esp + 0x74u);  // 0015383A mov ecx, [esp+0x74]
        W32(c.esp + 0x1Cu, c.ebp);  // 0015383E mov [esp+0x1C], ebp
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00153842 mulss xmm0, [esp+0x1C]
        W32(c.esp + 0x78u, c.xmm[1].u[0]);  // 00153848 movss [esp+0x78], xmm1
        c.edx = R32(c.esp + 0x78u);  // 0015384E mov edx, [esp+0x78]
        W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00153852 movss [esp+0x7C], xmm0
        c.eax = R32(c.esp + 0x7Cu);  // 00153858 mov eax, [esp+0x7C]
        c.esp = c.esp + 0xCu;  // 0015385C add esp, 0x0C
        W32(c.esp + 0x44u, c.ecx);  // 0015385F mov [esp+0x44], ecx
        W32(c.esp + 0x48u, c.edx);  // 00153863 mov [esp+0x48], edx
        W32(c.esp + 0x4Cu, c.eax);  // 00153867 mov [esp+0x4C], eax
    }
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0015386B movss xmm0, dword ptr [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7E5BF0u));  // 00153871 addss xmm0, [0x007E5BF0]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00153879 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 2, R32(c.esp + 0x44u));  // 0015387F movss xmm2, dword ptr [esp+0x44]
    Push(c, c.esi);  // 00153885 push esi
    W32(c.esp + 0xCCu, c.xmm[2].u[0]);  // 00153886 movss [esp+0xCC], xmm2
    W32(c.esp + 0xD0u, c.xmm[1].u[0]);  // 0015388F movss [esp+0xD0], xmm1
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 00153898 movss [esp+0xD4], xmm0
    CallAt(c, 0x0011DB20, 0x001538A6);  // 001538A1 call 0x0011DB20
    c.edi = c.eax;  // 001538A6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001538A8 add esp, 0x04
    if (c.edi == c.ebx) {  // 001538AD jnz 0x001538B4
        c.edi = 0x922E94u;  // 001538AF mov edi, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 001538B4 push 0x4CED49F6
    c.ecx = c.edi;  // 001538B9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001538C0);  // 001538BB call 0x0011DB70
    if (c.eax == c.ebx) {  // 001538C2 jnz 0x00153900
        W32(c.esp + 0xA4u, c.ebx);  // 001538C4 mov [esp+0xA4], ebx
        W32(c.esp + 0xA8u, c.ebx);  // 001538CB mov [esp+0xA8], ebx
        W32(c.esp + 0xACu, c.ebx);  // 001538D2 mov [esp+0xAC], ebx
        c.ecx = c.esp + 0xA4u;  // 001538D9 lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 001538E0 push ecx
        Push(c, 0x4CED49F6u);  // 001538E1 push 0x4CED49F6
        c.ecx = c.edi;  // 001538E6 mov ecx, edi
        W8(c.esp + 0xFCu, uint8_t(0x3u));  // 001538E8 mov byte ptr [esp+0xFC], 0x03
        CallAt(c, 0x0045CC80, 0x001538F5);  // 001538F0 call 0x0045CC80
        W8(c.esp + 0xF4u, uint8_t(0x1u));  // 001538F5 mov byte ptr [esp+0xF4], 0x01
        // 001538FD lea ecx, [ecx] (filler)
    }
    c.edi = R32(c.eax);  // 00153900 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= c.ebx) {  // 00153905 jnbe 0x00153912
        Push(c, 0x4u);  // 00153907 push 0x04
        Push(c, 0x1u);  // 00153909 push 0x01
        c.ecx = c.edi;  // 0015390B mov ecx, edi
        CallAt(c, 0x00015A90, 0x00153912);  // 0015390D call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00153912 mov edi, [edi]
    c.edi = R32(c.edi);  // 00153914 mov edi, [edi]
    c.edx = c.esp + 0xC8u;  // 00153916 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 0015391D push edx
    Push(c, c.edi);  // 0015391E push edi
    Push(c, c.esi);  // 0015391F push esi
    CallAt(c, R32(0x9228CCu), 0x00153926);  // 00153920 call [0x009228CC]
    Push(c, c.esi);  // 00153926 push esi
    CallAt(c, 0x0011DB20, 0x0015392C);  // 00153927 call 0x0011DB20
    c.edi = c.eax;  // 0015392C mov edi, eax
    c.esp = c.esp + 0x10u;  // 0015392E add esp, 0x10
    if (c.edi == c.ebx) {  // 00153933 jnz 0x0015393A
        c.edi = 0x922E94u;  // 00153935 mov edi, 0x922E94
    }
    Push(c, 0x4D917BA7u);  // 0015393A push 0x4D917BA7
    c.ecx = c.edi;  // 0015393F mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00153946);  // 00153941 call 0x0011DB70
    if (c.eax == c.ebx) {  // 00153948 jnz 0x0015395C
        c.eax = R32(0x922EC0u);  // 0015394A mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015394F push eax
        Push(c, 0x4D917BA7u);  // 00153950 push 0x4D917BA7
        c.ecx = c.edi;  // 00153955 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015395C);  // 00153957 call 0x0011EA10
    }
    Push(c, 0xCu);  // 0015395C push 0x0C
    W32(c.eax, c.ebx);  // 0015395E mov [eax], ebx
    CallAt(c, R32(0x922928u), 0x00153966);  // 00153960 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00153966 add esp, 0x04
    if (c.eax != c.ebx) {  // 0015396B jz 0x0015397F
        W32(c.eax, 0x7F5BA0u);  // 0015396D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x134C40u);  // 00153973 mov dword ptr [eax+0x04], 0x134C40
        W32(c.eax + 0x8u, c.esi);  // 0015397A mov [eax+0x08], esi
        goto loc_00153981;  // 0015397D jmp 0x00153981
    }
    c.eax = 0u;  // 0015397F xor eax, eax
loc_00153981:
    Push(c, c.ebx);  // 00153981 push ebx
    Push(c, c.eax);  // 00153982 push eax
    Push(c, c.esi);  // 00153983 push esi
    Push(c, c.ebx);  // 00153984 push ebx
    Push(c, c.ebx);  // 00153985 push ebx
    Push(c, c.ebx);  // 00153986 push ebx
    CallAt(c, R32(0x92216Cu), 0x0015398D);  // 00153987 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0015398D add esp, 0x18
loc_00153990:
    Push(c, c.ecx);  // 00153990 push ecx
    c.ecx = R32(0x922E84u);  // 00153991 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153997 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00153999 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0015399D push ecx
    W32(c.eax, c.ecx);  // 0015399E mov [eax], ecx
    c.eax = c.esp;  // 001539A0 mov eax, esp
    c.edx = c.esp + 0x3Eu;  // 001539A2 lea edx, [esp+0x3E]
    W32(c.esp + 0x18u, c.esp);  // 001539A6 mov [esp+0x18], esp
    Push(c, c.edx);  // 001539AA push edx
    W32(c.eax, c.esi);  // 001539AB mov [eax], esi
    CallAt(c, 0x0014EA50, 0x001539B2);  // 001539AD call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 001539B2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 001539B4 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153A04;  // 001539B9 jz 0x00153A04
    Push(c, c.esi);  // 001539BB push esi
    CallAt(c, 0x0011DB20, 0x001539C1);  // 001539BC call 0x0011DB20
    c.edi = c.eax;  // 001539C1 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001539C3 add esp, 0x04
    if (c.edi == c.ebx) {  // 001539C8 jnz 0x001539CF
        c.edi = 0x922E94u;  // 001539CA mov edi, 0x922E94
    }
    Push(c, 0x4D917BA7u);  // 001539CF push 0x4D917BA7
    c.ecx = c.edi;  // 001539D4 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001539DB);  // 001539D6 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001539DD jnz 0x001539F1
        c.eax = R32(0x922EC0u);  // 001539DF mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001539E4 push eax
        Push(c, 0x4D917BA7u);  // 001539E5 push 0x4D917BA7
        c.ecx = c.edi;  // 001539EA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001539F1);  // 001539EC call 0x0011EA10
    }
    if (R32(c.eax) != c.ebx) goto loc_00153A04;  // 001539F3 jnz 0x00153A04
    Push(c, 0x3E4CCCCDu);  // 001539F5 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x001539FF);  // 001539FA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 001539FF add esp, 0x04
    goto loc_00153990;  // 00153A02 jmp 0x00153990
loc_00153A04:
    Push(c, 0x2F9D0580u);  // 00153A04 push 0x2F9D0580
    Push(c, c.esi);  // 00153A09 push esi
    CallAt(c, R32(0x9221A4u), 0x00153A10);  // 00153A0A call [0x009221A4]
    Push(c, c.esi);  // 00153A10 push esi
    CallAt(c, 0x0011DB20, 0x00153A16);  // 00153A11 call 0x0011DB20
    c.edi = c.eax;  // 00153A16 mov edi, eax
    c.esp = c.esp + 0xCu;  // 00153A18 add esp, 0x0C
    if (c.edi == c.ebx) {  // 00153A1D jnz 0x00153A24
        c.edi = 0x922E94u;  // 00153A1F mov edi, 0x922E94
    }
    Push(c, 0x4D917BA7u);  // 00153A24 push 0x4D917BA7
    c.ecx = c.edi;  // 00153A29 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00153A30);  // 00153A2B call 0x0011DB70
    if (c.eax == c.ebx) {  // 00153A32 jnz 0x00153A46
        c.eax = R32(0x922EC0u);  // 00153A34 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00153A39 push eax
        Push(c, 0x4D917BA7u);  // 00153A3A push 0x4D917BA7
        c.ecx = c.edi;  // 00153A3F mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00153A46);  // 00153A41 call 0x0011EA10
    }
    W32(c.eax, c.ebx);  // 00153A46 mov [eax], ebx
    Push(c, c.ecx);  // 00153A48 push ecx
    c.ecx = R32(0x922E84u);  // 00153A49 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153A4F mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00153A51 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00153A55 push ecx
    W32(c.eax, c.ecx);  // 00153A56 mov [eax], ecx
    c.eax = c.esp;  // 00153A58 mov eax, esp
    c.edx = c.esp + 0x3Bu;  // 00153A5A lea edx, [esp+0x3B]
    W32(c.esp + 0x18u, c.esp);  // 00153A5E mov [esp+0x18], esp
    Push(c, c.edx);  // 00153A62 push edx
    W32(c.eax, c.esi);  // 00153A63 mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153A6A);  // 00153A65 call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153A6A mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153A6C add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153D8C;  // 00153A71 jz 0x00153D8C
    Push(c, c.esi);  // 00153A77 push esi
    CallAt(c, R32(0x9228D0u), 0x00153A7E);  // 00153A78 call [0x009228D0]
    c.eax = R32(0x922EE0u);  // 00153A7E mov eax, [0x00922EE0]
    c.eax = R32(c.eax + 0x77Cu);  // 00153A83 mov eax, [eax+0x77C]
    c.ecx = R32(0x922EC0u);  // 00153A89 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x4u;  // 00153A8F add esp, 0x04
    if (c.eax == c.ecx) goto loc_00153B29;  // 00153A94 jz 0x00153B29
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x3E8u));  // 00153A9A imul eax, eax, 0x3E8
    c.edi = c.eax;  // 00153AA0 mov edi, eax
    CallAt(c, R32(0x9223C4u), 0x00153AA8);  // 00153AA2 call [0x009223C4]
    c.eax = c.eax + c.edi;  // 00153AA8 add eax, edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153AAA cvtsi2ss xmm0, eax
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00153AAE movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 00153AB4 mov ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.ecx);  // 00153AB8 mov [esp+0x10], ecx
    // 00153ABC lea esp, [esp] (filler)
loc_00153AC0:
    CallAt(c, R32(0x9223C4u), 0x00153AC6);  // 00153AC0 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00153AC6 movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153ACC cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00153AD3 jbe 0x00153ADC
        c.eax = 0x1u;  // 00153AD5 mov eax, 0x01
        goto loc_00153ADE;  // 00153ADA jmp 0x00153ADE
    }
    c.eax = 0u;  // 00153ADC xor eax, eax
loc_00153ADE:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153ADE cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00153AE9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00153B29;  // 00153AED jnp 0x00153B29
    c.edx = R32(0x922E84u);  // 00153AEF mov edx, [0x00922E84]
    Push(c, c.ecx);  // 00153AF5 push ecx
    c.eax = c.esp;  // 00153AF6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00153AF8 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00153AFC push ecx
    W32(c.eax, c.edx);  // 00153AFD mov [eax], edx
    c.eax = c.esp;  // 00153AFF mov eax, esp
    W32(c.eax, c.esi);  // 00153B01 mov [eax], esi
    c.eax = c.esp + 0x38u;  // 00153B03 lea eax, [esp+0x38]
    W32(c.esp + 0x1Cu, c.esp);  // 00153B07 mov [esp+0x1C], esp
    Push(c, c.eax);  // 00153B0B push eax
    CallAt(c, 0x0014EA50, 0x00153B11);  // 00153B0C call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153B11 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153B13 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153B29;  // 00153B18 jz 0x00153B29
    Push(c, 0x3E4CCCCDu);  // 00153B1A push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x00153B24);  // 00153B1F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00153B24 add esp, 0x04
    goto loc_00153AC0;  // 00153B27 jmp 0x00153AC0
loc_00153B29:
    Push(c, c.ecx);  // 00153B29 push ecx
    c.ecx = R32(0x922E84u);  // 00153B2A mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153B30 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00153B32 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00153B36 push ecx
    W32(c.eax, c.ecx);  // 00153B37 mov [eax], ecx
    c.eax = c.esp;  // 00153B39 mov eax, esp
    c.edx = c.esp + 0x36u;  // 00153B3B lea edx, [esp+0x36]
    W32(c.esp + 0x18u, c.esp);  // 00153B3F mov [esp+0x18], esp
    Push(c, c.edx);  // 00153B43 push edx
    W32(c.eax, c.esi);  // 00153B44 mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153B4B);  // 00153B46 call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153B4B mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153B4D add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153D8C;  // 00153B52 jz 0x00153D8C
    Push(c, 0xAC1C7BACu);  // 00153B58 push 0xAC1C7BAC
    Push(c, c.esi);  // 00153B5D push esi
    CallAt(c, R32(0x9221A4u), 0x00153B64);  // 00153B5E call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 00153B64 add esp, 0x08
    CallAt(c, R32(0x9223C4u), 0x00153B6D);  // 00153B67 call [0x009223C4]
    c.eax = c.eax + 0x3E8u;  // 00153B6D add eax, 0x3E8
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153B72 cvtsi2ss xmm0, eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00153B76 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 00153B7C mov eax, [esp+0x20]
    W32(c.esp + 0x10u, c.eax);  // 00153B80 mov [esp+0x10], eax
loc_00153B84:
    CallAt(c, R32(0x9223C4u), 0x00153B8A);  // 00153B84 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00153B8A movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153B90 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00153B97 jbe 0x00153BA0
        c.eax = 0x1u;  // 00153B99 mov eax, 0x01
        goto loc_00153BA2;  // 00153B9E jmp 0x00153BA2
    }
    c.eax = 0u;  // 00153BA0 xor eax, eax
loc_00153BA2:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153BA2 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00153BAD lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00153BE9;  // 00153BB1 jnp 0x00153BE9
    Push(c, c.ecx);  // 00153BB3 push ecx
    c.ecx = R32(0x922E84u);  // 00153BB4 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153BBA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00153BBC mov [esp+0x18], esp
    Push(c, c.ecx);  // 00153BC0 push ecx
    W32(c.eax, c.ecx);  // 00153BC1 mov [eax], ecx
    c.eax = c.esp;  // 00153BC3 mov eax, esp
    c.edx = c.esp + 0x37u;  // 00153BC5 lea edx, [esp+0x37]
    W32(c.esp + 0x1Cu, c.esp);  // 00153BC9 mov [esp+0x1C], esp
    Push(c, c.edx);  // 00153BCD push edx
    W32(c.eax, c.esi);  // 00153BCE mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153BD5);  // 00153BD0 call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153BD5 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153BD7 add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153BE9;  // 00153BDC jz 0x00153BE9
    Push(c, c.ebx);  // 00153BDE push ebx
    CallAt(c, 0x0011E4F0, 0x00153BE4);  // 00153BDF call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00153BE4 add esp, 0x04
    goto loc_00153B84;  // 00153BE7 jmp 0x00153B84
loc_00153BE9:
    Push(c, c.ecx);  // 00153BE9 push ecx
    c.ecx = R32(0x922E84u);  // 00153BEA mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153BF0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00153BF2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00153BF6 push ecx
    W32(c.eax, c.ecx);  // 00153BF7 mov [eax], ecx
    c.eax = c.esp;  // 00153BF9 mov eax, esp
    c.edx = c.esp + 0x39u;  // 00153BFB lea edx, [esp+0x39]
    W32(c.esp + 0x18u, c.esp);  // 00153BFF mov [esp+0x18], esp
    Push(c, c.edx);  // 00153C03 push edx
    W32(c.eax, c.esi);  // 00153C04 mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153C0B);  // 00153C06 call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153C0B mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153C0D add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153D8C;  // 00153C12 jz 0x00153D8C
    c.xmm[0] = X86Xmm{};  // 00153C18 xorps xmm0, xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 00153C1B movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 00153C24 movss [esp+0x9C], xmm0
    LoadSS(c, 0, R32(0x7E5BF0u));  // 00153C2D movss xmm0, dword ptr [0x007E5BF0]
    Push(c, c.esi);  // 00153C35 push esi
    W32(c.esp + 0xA4u, c.xmm[0].u[0]);  // 00153C36 movss [esp+0xA4], xmm0
    CallAt(c, 0x0011DB20, 0x00153C44);  // 00153C3F call 0x0011DB20
    c.edi = c.eax;  // 00153C44 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00153C46 add esp, 0x04
    if (c.edi == c.ebx) {  // 00153C4B jnz 0x00153C52
        c.edi = 0x922E94u;  // 00153C4D mov edi, 0x922E94
    }
    Push(c, 0x4CED49F6u);  // 00153C52 push 0x4CED49F6
    c.ecx = c.edi;  // 00153C57 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00153C5E);  // 00153C59 call 0x0011DB70
    if (c.eax != c.ebx) goto loc_00153CA0;  // 00153C60 jnz 0x00153CA0
    W32(c.esp + 0x80u, c.ebx);  // 00153C62 mov [esp+0x80], ebx
    W32(c.esp + 0x84u, c.ebx);  // 00153C69 mov [esp+0x84], ebx
    W32(c.esp + 0x88u, c.ebx);  // 00153C70 mov [esp+0x88], ebx
    c.eax = c.esp + 0x80u;  // 00153C77 lea eax, [esp+0x80]
    Push(c, c.eax);  // 00153C7E push eax
    Push(c, 0x4CED49F6u);  // 00153C7F push 0x4CED49F6
    c.ecx = c.edi;  // 00153C84 mov ecx, edi
    W8(c.esp + 0xFCu, uint8_t(0x4u));  // 00153C86 mov byte ptr [esp+0xFC], 0x04
    CallAt(c, 0x0045CC80, 0x00153C93);  // 00153C8E call 0x0045CC80
    W8(c.esp + 0xF4u, uint8_t(0x1u));  // 00153C93 mov byte ptr [esp+0xF4], 0x01
    goto loc_00153CA0;  // 00153C9B jmp 0x00153CA0
loc_00153CA0:
    c.edi = R32(c.eax);  // 00153CA0 mov edi, [eax]
    if (R32(c.edi + 0x8u) <= c.ebx) {  // 00153CA5 jnbe 0x00153CB2
        Push(c, 0x4u);  // 00153CA7 push 0x04
        Push(c, 0x1u);  // 00153CA9 push 0x01
        c.ecx = c.edi;  // 00153CAB mov ecx, edi
        CallAt(c, 0x00015A90, 0x00153CB2);  // 00153CAD call 0x00015A90
    }
    c.edi = R32(c.edi);  // 00153CB2 mov edi, [edi]
    c.eax = R32(c.edi);  // 00153CB4 mov eax, [edi]
    c.ecx = c.esp + 0x98u;  // 00153CB6 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 00153CBD push ecx
    Push(c, c.eax);  // 00153CBE push eax
    Push(c, c.esi);  // 00153CBF push esi
    CallAt(c, R32(0x9228CCu), 0x00153CC6);  // 00153CC0 call [0x009228CC]
    Push(c, 0x7D0u);  // 00153CC6 push 0x7D0
    CallAt(c, R32(0x92222Cu), 0x00153CD1);  // 00153CCB call [0x0092222C]
    c.edi = c.eax;  // 00153CD1 mov edi, eax
    c.esp = c.esp + 0x10u;  // 00153CD3 add esp, 0x10
    c.edi = c.edi + 0x5DCu;  // 00153CD6 add edi, 0x5DC
    CallAt(c, R32(0x9223C4u), 0x00153CE2);  // 00153CDC call [0x009223C4]
    c.ecx = R32(0x922EC0u);  // 00153CE2 mov ecx, [0x00922EC0]
    c.eax = c.eax + c.edi;  // 00153CE8 add eax, edi
    ua = c.eax; ub = c.ecx;
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153CEC cvtsi2ss xmm0, eax
    if (ua == ub) {  // 00153CF0 jnz 0x00153CFA
        LoadSS(c, 0, R32(0x922EACu));  // 00153CF2 movss xmm0, dword ptr [0x00922EAC]
    }
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00153CFA movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 00153D00 mov edx, [esp+0x20]
    W32(c.esp + 0x10u, c.edx);  // 00153D04 mov [esp+0x10], edx
loc_00153D08:
    CallAt(c, R32(0x9223C4u), 0x00153D0E);  // 00153D08 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 00153D0E movss xmm1, dword ptr [esp+0x10]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153D14 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00153D1B jbe 0x00153D24
        c.eax = 0x1u;  // 00153D1D mov eax, 0x01
        goto loc_00153D26;  // 00153D22 jmp 0x00153D26
    }
    c.eax = 0u;  // 00153D24 xor eax, eax
loc_00153D26:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00153D26 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00153D31 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00153D71;  // 00153D35 jnp 0x00153D71
    Push(c, c.ecx);  // 00153D37 push ecx
    c.ecx = R32(0x922E84u);  // 00153D38 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153D3E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00153D40 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00153D44 push ecx
    W32(c.eax, c.ecx);  // 00153D45 mov [eax], ecx
    c.eax = c.esp;  // 00153D47 mov eax, esp
    c.edx = c.esp + 0x3Cu;  // 00153D49 lea edx, [esp+0x3C]
    W32(c.esp + 0x1Cu, c.esp);  // 00153D4D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00153D51 push edx
    W32(c.eax, c.esi);  // 00153D52 mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153D59);  // 00153D54 call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153D59 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153D5B add esp, 0x0C
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153D71;  // 00153D60 jz 0x00153D71
    Push(c, 0x3E99999Au);  // 00153D62 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00153D6C);  // 00153D67 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00153D6C add esp, 0x04
    goto loc_00153D08;  // 00153D6F jmp 0x00153D08
loc_00153D71:
    c.eax = R32(c.esp + 0x28u);  // 00153D71 mov eax, [esp+0x28]
    c.eax = c.eax + 1u;  // 00153D75 inc eax
    c.ecx = 0u;  // 00153D76 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(0x1u)) ? 1u : 0u);  // 00153D7B setnle cl
    W32(c.esp + 0x28u, c.eax);  // 00153D7E mov [esp+0x28], eax
    c.eax = c.ecx;  // 00153D82 mov eax, ecx
    if (c.eax == c.ebx) goto loc_00153540;  // 00153D86 jz 0x00153540
loc_00153D8C:
    Push(c, c.ecx);  // 00153D8C push ecx
    c.eax = c.esp;  // 00153D8D mov eax, esp
    c.edx = c.esp + 0x36u;  // 00153D8F lea edx, [esp+0x36]
    W32(c.esp + 0x14u, c.esp);  // 00153D93 mov [esp+0x14], esp
    Push(c, c.edx);  // 00153D97 push edx
    W32(c.esp + 0x30u, c.ebx);  // 00153D98 mov [esp+0x30], ebx
    W32(c.eax, c.esi);  // 00153D9C mov [eax], esi
    CallAt(c, 0x00146B30, 0x00153DA3);  // 00153D9E call 0x00146B30
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153DA3 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00153DA5 add esp, 0x08
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) goto loc_00153EAE;  // 00153DAA jz 0x00153EAE
    Push(c, c.ecx);  // 00153DB0 push ecx
    c.ecx = R32(0x922E84u);  // 00153DB1 mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00153DB7 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00153DB9 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00153DBD push ecx
    W32(c.eax, c.ecx);  // 00153DBE mov [eax], ecx
    c.eax = c.esp;  // 00153DC0 mov eax, esp
    c.edx = c.esp + 0x2Fu;  // 00153DC2 lea edx, [esp+0x2F]
    W32(c.esp + 0x18u, c.esp);  // 00153DC6 mov [esp+0x18], esp
    Push(c, c.edx);  // 00153DCA push edx
    W32(c.eax, c.esi);  // 00153DCB mov [eax], esi
    CallAt(c, 0x0014EA50, 0x00153DD2);  // 00153DCD call 0x0014EA50
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00153DD2 mov cl, byte ptr [eax]
    c.esp = c.esp + 0xCu;  // 00153DD4 add esp, 0x0C
    ua = (c.ecx & 0xFF); ub = (c.ebx & 0xFF);
    Push(c, c.esi);  // 00153DD9 push esi
    if (ua == ub) {  // 00153DDA jnz 0x00153E6F
        CallAt(c, 0x0011DB20, 0x00153DE5);  // 00153DE0 call 0x0011DB20
        c.edi = c.eax;  // 00153DE5 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00153DE7 add esp, 0x04
        if (c.edi == c.ebx) {  // 00153DEC jnz 0x00153DF3
            c.edi = 0x922E94u;  // 00153DEE mov edi, 0x922E94
        }
        Push(c, 0x4CED49F6u);  // 00153DF3 push 0x4CED49F6
        c.ecx = c.edi;  // 00153DF8 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x00153DFF);  // 00153DFA call 0x0011DB70
        if (c.eax == c.ebx) {  // 00153E01 jnz 0x00153E40
            W32(c.esp + 0xB0u, c.ebx);  // 00153E03 mov [esp+0xB0], ebx
            W32(c.esp + 0xB4u, c.ebx);  // 00153E0A mov [esp+0xB4], ebx
            W32(c.esp + 0xB8u, c.ebx);  // 00153E11 mov [esp+0xB8], ebx
            c.eax = c.esp + 0xB0u;  // 00153E18 lea eax, [esp+0xB0]
            Push(c, c.eax);  // 00153E1F push eax
            Push(c, 0x4CED49F6u);  // 00153E20 push 0x4CED49F6
            c.ecx = c.edi;  // 00153E25 mov ecx, edi
            W8(c.esp + 0xFCu, uint8_t(0x5u));  // 00153E27 mov byte ptr [esp+0xFC], 0x05
            CallAt(c, 0x0045CC80, 0x00153E34);  // 00153E2F call 0x0045CC80
            W8(c.esp + 0xF4u, uint8_t(0x1u));  // 00153E34 mov byte ptr [esp+0xF4], 0x01
            // 00153E3C lea esp, [esp] (filler)
        }
        c.edi = R32(c.eax);  // 00153E40 mov edi, [eax]
        if (R32(c.edi + 0x8u) <= c.ebx) {  // 00153E45 jnbe 0x00153E52
            Push(c, 0x4u);  // 00153E47 push 0x04
            Push(c, 0x1u);  // 00153E49 push 0x01
            c.ecx = c.edi;  // 00153E4B mov ecx, edi
            CallAt(c, 0x00015A90, 0x00153E52);  // 00153E4D call 0x00015A90
        }
        c.edi = R32(c.edi);  // 00153E52 mov edi, [edi]
        Push(c, c.ecx);  // 00153E54 push ecx
        c.ecx = R32(c.edi);  // 00153E55 mov ecx, [edi]
        c.eax = c.esp;  // 00153E57 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00153E59 mov [esp+0x14], esp
        Push(c, c.ecx);  // 00153E5D push ecx
        W32(c.eax, c.ecx);  // 00153E5E mov [eax], ecx
        c.eax = c.esp;  // 00153E60 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00153E62 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 00153E66 mov [eax], esi
        CallAt(c, 0x0014EBC0, 0x00153E6D);  // 00153E68 call 0x0014EBC0
        goto loc_00153EBA;  // 00153E6D jmp 0x00153EBA
    }
    CallAt(c, R32(0x922214u), 0x00153E75);  // 00153E6F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00153E75 add esp, 0x04
    if (c.eax == 0) goto loc_00153EAE;  // 00153E7A jz 0x00153EAE
    Push(c, c.esi);  // 00153E7C push esi
    CallAt(c, 0x0011DB20, 0x00153E82);  // 00153E7D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00153E82 add esp, 0x04
    if (c.eax == c.ebx) goto loc_00153EAE;  // 00153E87 jz 0x00153EAE
    Push(c, 0xDE065107u);  // 00153E89 push 0xDE065107
    c.ecx = c.eax;  // 00153E8E mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00153E95);  // 00153E90 call 0x0011DB70
    ua = c.eax; ub = c.ebx;
    c.ecx = R32(0x922EC0u);  // 00153E97 mov ecx, [0x00922EC0]
    if (ua != ub) {  // 00153E9D jz 0x00153EA3
        c.eax = R32(c.eax);  // 00153E9F mov eax, [eax]
        goto loc_00153EA5;  // 00153EA1 jmp 0x00153EA5
    }
    c.eax = c.ecx;  // 00153EA3 mov eax, ecx
loc_00153EA5:
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00153EA7 setnz al
    if ((c.eax & 0xFF) != (c.ebx & 0xFF)) goto loc_00153EBD;  // 00153EAC jnz 0x00153EBD
loc_00153EAE:
    Push(c, 0x4D7BEB69u);  // 00153EAE push 0x4D7BEB69
    Push(c, c.esi);  // 00153EB3 push esi
    CallAt(c, R32(0x9221A4u), 0x00153EBA);  // 00153EB4 call [0x009221A4]
loc_00153EBA:
    c.esp = c.esp + 0x8u;  // 00153EBA add esp, 0x08
loc_00153EBD:
    Push(c, 0x3E99999Au);  // 00153EBD push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00153EC7);  // 00153EC2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00153EC7 add esp, 0x04
    goto loc_00153540;  // 00153ECA jmp 0x00153540
}

// BroScr_VehicleMountRiders (001542B0): (an AI, the vehicle, its seat's tag, a node) an AI that walks to a vehicle and gets on: sent to a node and to the seat's entry tag (tag_entry_gunner, tag_entry_loaderL, Tag_entry_loaderR), its mount animation played there unless the vehicle has no_mount_anim, then linked to the seat's tag, its seated animations set (BroScr_SetRiderAnimForTag) and its threads started
void BroScr_VehicleMountRiders(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001542B0 push 0xFFFFFFFF
    Push(c, 0x36D367u);  // 001542B2 push 0x36D367
    c.eax = R32(c.fs_base);  // 001542B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001542BD push eax
    W32(c.fs_base, c.esp);  // 001542BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 001542C5 sub esp, 0x48
    Push(c, c.ebx);  // 001542C8 push ebx
    Push(c, c.ebp);  // 001542C9 push ebp
    Push(c, c.esi);  // 001542CA push esi
    c.ebx = 0u;  // 001542CB xor ebx, ebx
    Push(c, c.edi);  // 001542CD push edi
    W32(c.esp + 0x10u, c.ebx);  // 001542CE mov [esp+0x10], ebx
    c.esi = R32(c.esp + 0x6Cu);  // 001542D2 mov esi, [esp+0x6C]
    Push(c, 0x1u);  // 001542D6 push 0x01
    Push(c, 0x1u);  // 001542D8 push 0x01
    Push(c, 0x1u);  // 001542DA push 0x01
    Push(c, c.esi);  // 001542DC push esi
    W32(c.esp + 0x70u, c.ebx);  // 001542DD mov [esp+0x70], ebx
    CallAt(c, R32(0x9223A0u), 0x001542E7);  // 001542E1 call [0x009223A0]
    Push(c, 0x40800000u);  // 001542E7 push 0x40800000
    Push(c, c.esi);  // 001542EC push esi
    CallAt(c, R32(0x922DF4u), 0x001542F3);  // 001542ED call [0x00922DF4]
    Push(c, 0x3F800000u);  // 001542F3 push 0x3F800000
    Push(c, c.esi);  // 001542F8 push esi
    CallAt(c, R32(0x922CFCu), 0x001542FF);  // 001542F9 call [0x00922CFC]
    Push(c, 0x6730AE8u);  // 001542FF push 0x6730AE8
    Push(c, c.esi);  // 00154304 push esi
    CallAt(c, R32(0x922188u), 0x0015430B);  // 00154305 call [0x00922188]
    Push(c, 0x548B3B43u);  // 0015430B push 0x548B3B43
    Push(c, c.esi);  // 00154310 push esi
    CallAt(c, R32(0x922188u), 0x00154317);  // 00154311 call [0x00922188]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xA8u)));  // 00154317 mov al, byte ptr [esp+0xA8]
    c.ebp = R32(c.esp + 0x98u);  // 0015431E mov ebp, [esp+0x98]
    c.esp = c.esp + 0x30u;  // 00154325 add esp, 0x30
    if ((c.eax & 0xFF) == 0) {  // 0015432A jnz 0x00154382
        Push(c, c.ebp);  // 0015432C push ebp
        CallAt(c, 0x0011DB20, 0x00154332);  // 0015432D call 0x0011DB20
        c.edi = c.eax;  // 00154332 mov edi, eax
        c.esp = c.esp + 0x4u;  // 00154334 add esp, 0x04
        if (c.edi == c.ebx) {  // 00154339 jnz 0x00154340
            c.edi = 0x922E94u;  // 0015433B mov edi, 0x922E94
        }
        Push(c, 0x6DCB7C56u);  // 00154340 push 0x6DCB7C56
        c.ecx = c.edi;  // 00154345 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0015434C);  // 00154347 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0015434E jnz 0x0015435D
            Push(c, c.ebx);  // 00154350 push ebx
            Push(c, 0x6DCB7C56u);  // 00154351 push 0x6DCB7C56
            c.ecx = c.edi;  // 00154356 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0015435D);  // 00154358 call 0x0011EA10
        }
        Push(c, c.eax);  // 0015435D push eax
        Push(c, c.esi);  // 0015435E push esi
        CallAt(c, R32(0x922688u), 0x00154365);  // 0015435F call [0x00922688]
        c.esp = c.esp + 0x8u;  // 00154365 add esp, 0x08
        c.eax = 0x32304Cu;  // 00154368 mov eax, 0x32304C
        Push(c, c.eax);  // 0015436D push eax
        Push(c, c.ecx);  // 0015436E push ecx
        c.eax = c.esp;  // 0015436F mov eax, esp
        W32(c.esp + 0x80u, c.esp);  // 00154371 mov [esp+0x80], esp
        W32(c.eax, c.esi);  // 00154378 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0015437F);  // 0015437A call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0015437F add esp, 0x08
    }
    Push(c, c.ebp);  // 00154382 push ebp
    CallAt(c, 0x0011DB20, 0x00154388);  // 00154383 call 0x0011DB20
    c.edi = c.eax;  // 00154388 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0015438A add esp, 0x04
    if (c.edi == c.ebx) {  // 0015438F jnz 0x00154396
        c.edi = 0x922E94u;  // 00154391 mov edi, 0x922E94
    }
    Push(c, 0xB330B301u);  // 00154396 push 0xB330B301
    c.ecx = c.edi;  // 0015439B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001543A2);  // 0015439D call 0x0011DB70
    if (c.eax == c.ebx) {  // 001543A4 jnz 0x001543B8
        c.eax = R32(0x922EC0u);  // 001543A6 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001543AB push eax
        Push(c, 0xB330B301u);  // 001543AC push 0xB330B301
        c.ecx = c.edi;  // 001543B1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001543B8);  // 001543B3 call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 001543B8 mov edi, [eax]
    c.edi = c.edi + 1u;  // 001543BA inc edi
    Push(c, c.esi);  // 001543BB push esi
    W32(c.eax, c.edi);  // 001543BC mov [eax], edi
    CallAt(c, 0x0011DB20, 0x001543C3);  // 001543BE call 0x0011DB20
    c.edi = c.eax;  // 001543C3 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001543C5 add esp, 0x04
    if (c.edi == c.ebx) {  // 001543CA jnz 0x001543D1
        c.edi = 0x922E94u;  // 001543CC mov edi, 0x922E94
    }
    Push(c, 0x2CDBAAD4u);  // 001543D1 push 0x2CDBAAD4
    c.ecx = c.edi;  // 001543D6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001543DD);  // 001543D8 call 0x0011DB70
    if (c.eax == c.ebx) {  // 001543DF jnz 0x001543FB
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 001543E1 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x78u, uint8_t((c.eax & 0xFF)));  // 001543E6 mov byte ptr [esp+0x78], al
        c.ecx = R32(c.esp + 0x78u);  // 001543EA mov ecx, [esp+0x78]
        Push(c, c.ecx);  // 001543EE push ecx
        Push(c, 0x2CDBAAD4u);  // 001543EF push 0x2CDBAAD4
        c.ecx = c.edi;  // 001543F4 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001543FB);  // 001543F6 call 0x0011EA10
    }
    c.edx = c.esp + 0x6Cu;  // 001543FB lea edx, [esp+0x6C]
    Push(c, c.edx);  // 001543FF push edx
    Push(c, c.ecx);  // 00154400 push ecx
    W32(c.esp + 0x80u, c.esp);  // 00154401 mov [esp+0x80], esp
    W8(c.eax, uint8_t(0x1u));  // 00154408 mov byte ptr [eax], 0x01
    c.eax = c.esp;  // 0015440B mov eax, esp
    Push(c, 0x12FDB0u);  // 0015440D push 0x12FDB0
    Push(c, c.ebx);  // 00154412 push ebx
    Push(c, c.ebx);  // 00154413 push ebx
    Push(c, c.ebx);  // 00154414 push ebx
    Push(c, c.ebx);  // 00154415 push ebx
    W32(c.eax, c.ebp);  // 00154416 mov [eax], ebp
    CallAt(c, 0x004B09E0, 0x0015441D);  // 00154418 call 0x004B09E0
    LoadSS(c, 0, R32(0x922EB8u));  // 0015441D movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x90u;  // 00154425 lea eax, [esp+0x90]
    Push(c, 0x7FA47Cu);  // 0015442C push 0x7FA47C
    Push(c, c.eax);  // 00154431 push eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00154432 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00154438 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0015443E movss [esp+0x48], xmm0
    CallAt(c, 0x0011D7C0, 0x00154449);  // 00154444 call 0x0011D7C0
    c.esp = c.esp + 0x24u;  // 00154449 add esp, 0x24
    if ((c.eax & 0xFF) != 0) {  // 0015444E jz 0x00154465
        Push(c, 0x824DD0u);  // 00154450 push 0x824DD0
        c.ecx = c.esp + 0x7Cu;  // 00154455 lea ecx, [esp+0x7C]
        CallAt(c, 0x0011EB50, 0x0015445E);  // 00154459 call 0x0011EB50
        W8(c.esp + 0x60u, uint8_t(0x1u));  // 0015445E mov byte ptr [esp+0x60], 0x01
        goto loc_0015448E;  // 00154463 jmp 0x0015448E
    }
    c.eax = c.esp + 0x74u;  // 00154465 lea eax, [esp+0x74]
    Push(c, 0x7FC0BCu);  // 00154469 push 0x7FC0BC
    Push(c, c.eax);  // 0015446E push eax
    CallAt(c, 0x0011D7C0, 0x00154474);  // 0015446F call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00154474 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001544D3;  // 00154479 jz 0x001544D3
    Push(c, 0x824DBCu);  // 0015447B push 0x824DBC
    c.ecx = c.esp + 0x7Cu;  // 00154480 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x00154489);  // 00154484 call 0x0011EB50
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 00154489 mov byte ptr [esp+0x60], 0x02
loc_0015448E:
    LoadSS(c, 0, R32(0x922EB8u));  // 0015448E movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x78u;  // 00154496 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 0015449A push ecx
    c.edx = c.esp + 0x2Cu;  // 0015449B lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0015449F push edx
    Push(c, c.ebp);  // 001544A0 push ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 001544A1 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 001544A7 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 001544AD movss [esp+0x3C], xmm0
    CallAt(c, R32(0x92261Cu), 0x001544B9);  // 001544B3 call [0x0092261C]
    c.eax = R32(c.esp + 0x34u);  // 001544B9 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x38u);  // 001544BD mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 001544C1 mov edx, [esp+0x3C]
    W32(c.esp + 0x28u, c.eax);  // 001544C5 mov [esp+0x28], eax
    W32(c.esp + 0x2Cu, c.ecx);  // 001544C9 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 001544CD mov [esp+0x30], edx
    goto loc_00154524;  // 001544D1 jmp 0x00154524
loc_001544D3:
    c.eax = c.esp + 0x74u;  // 001544D3 lea eax, [esp+0x74]
    Push(c, 0x7F5C08u);  // 001544D7 push 0x7F5C08
    Push(c, c.eax);  // 001544DC push eax
    CallAt(c, 0x0011D7C0, 0x001544E2);  // 001544DD call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001544E2 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00154538;  // 001544E7 jz 0x00154538
    Push(c, 0x824DA8u);  // 001544E9 push 0x824DA8
    c.ecx = c.esp + 0x7Cu;  // 001544EE lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x001544F7);  // 001544F2 call 0x0011EB50
    c.ecx = c.esp + 0x78u;  // 001544F7 lea ecx, [esp+0x78]
    Push(c, c.ecx);  // 001544FB push ecx
    c.edx = c.esp + 0x6Cu;  // 001544FC lea edx, [esp+0x6C]
    Push(c, c.edx);  // 00154500 push edx
    c.eax = c.esp + 0x48u;  // 00154501 lea eax, [esp+0x48]
    Push(c, c.eax);  // 00154505 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 00154506 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011A4A0, 0x00154510);  // 0015450B call 0x0011A4A0
    c.ecx = R32(c.eax);  // 00154510 mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00154512 mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 00154516 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 00154519 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0015451D mov eax, [eax+0x08]
    W32(c.esp + 0x30u, c.eax);  // 00154520 mov [esp+0x30], eax
loc_00154524:
    c.ecx = c.esp + 0x84u;  // 00154524 lea ecx, [esp+0x84]
    c.esp = c.esp + 0xCu;  // 0015452B add esp, 0x0C
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0015452E mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x00154538);  // 00154533 call 0x0011D640
loc_00154538:
    c.ecx = c.esp + 0x1Cu;  // 00154538 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0015453C push ecx
    Push(c, c.esi);  // 0015453D push esi
    CallAt(c, R32(0x922684u), 0x00154544);  // 0015453E call [0x00922684]
    c.esp = c.esp + 0x8u;  // 00154544 add esp, 0x08
    c.eax = 0x32304Cu;  // 00154547 mov eax, 0x32304C
    Push(c, c.eax);  // 0015454C push eax
    Push(c, c.ecx);  // 0015454D push ecx
    c.eax = c.esp;  // 0015454E mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 00154550 mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 00154557 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0015455E);  // 00154559 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0015455E add esp, 0x08
    c.eax = 0x36B1A5u;  // 00154561 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00154566 push eax
    Push(c, c.ecx);  // 00154567 push ecx
    c.eax = c.esp;  // 00154568 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0015456A mov [esp+0x80], esp
    W32(c.eax, c.esi);  // 00154571 mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00154578);  // 00154573 call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00154578 add esp, 0x08
    c.edx = c.esp + 0x18u;  // 0015457B lea edx, [esp+0x18]
    Push(c, c.edx);  // 0015457F push edx
    c.ecx = c.esp + 0x70u;  // 00154580 lea ecx, [esp+0x70]
    CallAt(c, 0x0011A0D0, 0x00154589);  // 00154584 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 0015458C mov ebx, 0x01
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 00154591 mov byte ptr [esp+0x60], 0x04
    W32(c.esp + 0x10u, c.ebx);  // 00154596 mov [esp+0x10], ebx
    if (ua != ub) {  // 0015459A jz 0x001545D2
        c.eax = c.esp + 0x14u;  // 0015459C lea eax, [esp+0x14]
        Push(c, c.eax);  // 001545A0 push eax
        c.ecx = c.esp + 0x70u;  // 001545A1 lea ecx, [esp+0x70]
        CallAt(c, 0x0011A0D0, 0x001545AA);  // 001545A5 call 0x0011A0D0
        Push(c, 0x7F69B8u);  // 001545AA push 0x7F69B8
        c.ebx = 0x3u;  // 001545AF mov ebx, 0x03
        Push(c, c.eax);  // 001545B4 push eax
        W32(c.esp + 0x68u, 0x5u);  // 001545B5 mov dword ptr [esp+0x68], 0x05
        W32(c.esp + 0x18u, c.ebx);  // 001545BD mov [esp+0x18], ebx
        CallAt(c, 0x0011D7C0, 0x001545C6);  // 001545C1 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 001545C6 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x78u, uint8_t(0x0u));  // 001545CB mov byte ptr [esp+0x78], 0x00
        if (ua != 0) goto loc_001545D7;  // 001545D0 jnz 0x001545D7
    }
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 001545D2 mov byte ptr [esp+0x78], 0x01
loc_001545D7:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x60u, 0x4u);  // 001545DA mov dword ptr [esp+0x60], 0x04
    if ((ua & ub) != 0) {  // 001545E2 jz 0x001545F4
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 001545E4 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x14u;  // 001545E7 lea ecx, [esp+0x14]
        W32(c.esp + 0x10u, c.ebx);  // 001545EB mov [esp+0x10], ebx
        CallAt(c, 0x0011D640, 0x001545F4);  // 001545EF call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x60u, 0x0u);  // 001545F7 mov dword ptr [esp+0x60], 0x00
    if ((ua & ub) != 0) {  // 001545FF jz 0x0015460A
        c.ecx = c.esp + 0x18u;  // 00154601 lea ecx, [esp+0x18]
        CallAt(c, 0x0011D640, 0x0015460A);  // 00154605 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x78u)));  // 0015460A mov al, byte ptr [esp+0x78]
    if ((c.eax & 0xFF) == 0) goto loc_001547C0;  // 00154610 jz 0x001547C0
    c.ecx = c.esp + 0x74u;  // 00154616 lea ecx, [esp+0x74]
    Push(c, 0x7FA47Cu);  // 0015461A push 0x7FA47C
    Push(c, c.ecx);  // 0015461F push ecx
    CallAt(c, 0x0011D7C0, 0x00154625);  // 00154620 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00154625 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0015462A jz 0x001546E0
        c.edx = R32(0x8CD1F4u);  // 00154630 mov edx, [0x008CD1F4]
        Push(c, c.edx);  // 00154636 push edx
        Push(c, c.esi);  // 00154637 push esi
        CallAt(c, R32(0x922748u), 0x0015463E);  // 00154638 call [0x00922748]
        c.esp = c.esp + 0x8u;  // 0015463E add esp, 0x08
        Push(c, 0x824DD0u);  // 00154641 push 0x824DD0
        c.ecx = c.esp + 0x6Cu;  // 00154646 lea ecx, [esp+0x6C]
        CallAt(c, 0x0011EB50, 0x0015464F);  // 0015464A call 0x0011EB50
        LoadSS(c, 0, R32(0x922EB8u));  // 0015464F movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x68u;  // 00154657 lea eax, [esp+0x68]
        Push(c, c.eax);  // 0015465B push eax
        c.ecx = c.esp + 0x2Cu;  // 0015465C lea ecx, [esp+0x2C]
        Push(c, c.ecx);  // 00154660 push ecx
        Push(c, c.ebp);  // 00154661 push ebp
        W8(c.esp + 0x6Cu, uint8_t(0x6u));  // 00154662 mov byte ptr [esp+0x6C], 0x06
        W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00154667 movss [esp+0x34], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0015466D movss [esp+0x38], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00154673 movss [esp+0x3C], xmm0
        CallAt(c, R32(0x922620u), 0x0015467F);  // 00154679 call [0x00922620]
        c.edx = R32(c.esp + 0x34u);  // 0015467F mov edx, [esp+0x34]
        c.eax = R32(c.esp + 0x38u);  // 00154683 mov eax, [esp+0x38]
        c.ecx = R32(c.esp + 0x3Cu);  // 00154687 mov ecx, [esp+0x3C]
        W32(c.esp + 0x40u, c.edx);  // 0015468B mov [esp+0x40], edx
        c.edx = c.esp + 0x58u;  // 0015468F lea edx, [esp+0x58]
        Push(c, c.esi);  // 00154693 push esi
        Push(c, c.edx);  // 00154694 push edx
        W32(c.esp + 0x4Cu, c.eax);  // 00154695 mov [esp+0x4C], eax
        W32(c.esp + 0x50u, c.ecx);  // 00154699 mov [esp+0x50], ecx
        CallAt(c, R32(0x922B20u), 0x001546A3);  // 0015469D call [0x00922B20]
        c.ecx = R32(c.eax);  // 001546A3 mov ecx, [eax]
        W32(c.esp + 0x54u, c.ecx);  // 001546A5 mov [esp+0x54], ecx
        c.edx = R32(c.eax + 0x4u);  // 001546A9 mov edx, [eax+0x04]
        c.ecx = R32(0x8CD1F4u);  // 001546AC mov ecx, [0x008CD1F4]
        W32(c.esp + 0x58u, c.edx);  // 001546B2 mov [esp+0x58], edx
        c.eax = R32(c.eax + 0x8u);  // 001546B6 mov eax, [eax+0x08]
        Push(c, c.ecx);  // 001546B9 push ecx
        c.edx = c.esp + 0x4Cu;  // 001546BA lea edx, [esp+0x4C]
        Push(c, c.edx);  // 001546BE push edx
        W32(c.esp + 0x64u, c.eax);  // 001546BF mov [esp+0x64], eax
        c.eax = c.esp + 0x5Cu;  // 001546C3 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 001546C7 push eax
        Push(c, 0x54E3B2B6u);  // 001546C8 push 0x54E3B2B6
        Push(c, c.esi);  // 001546CD push esi
        CallAt(c, R32(0x9224C0u), 0x001546D4);  // 001546CE call [0x009224C0]
        c.esp = c.esp + 0x28u;  // 001546D4 add esp, 0x28
        c.ecx = c.esp + 0x68u;  // 001546D7 lea ecx, [esp+0x68]
        goto loc_0015479F;  // 001546DB jmp 0x0015479F
    }
    c.ecx = c.esp + 0x74u;  // 001546E0 lea ecx, [esp+0x74]
    Push(c, 0x7FC0BCu);  // 001546E4 push 0x7FC0BC
    Push(c, c.ecx);  // 001546E9 push ecx
    CallAt(c, 0x0011D7C0, 0x001546EF);  // 001546EA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 001546EF add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 001546F4 jz 0x00154722
        c.edx = R32(0x8CD218u);  // 001546F6 mov edx, [0x008CD218]
        Push(c, c.edx);  // 001546FC push edx
        Push(c, c.esi);  // 001546FD push esi
        CallAt(c, R32(0x922748u), 0x00154704);  // 001546FE call [0x00922748]
        c.esp = c.esp + 0x8u;  // 00154704 add esp, 0x08
        Push(c, 0x824DBCu);  // 00154707 push 0x824DBC
        c.ecx = c.esp + 0x7Cu;  // 0015470C lea ecx, [esp+0x7C]
        CallAt(c, 0x0011EB50, 0x00154715);  // 00154710 call 0x0011EB50
        c.edi = R32(0x8CD218u);  // 00154715 mov edi, [0x008CD218]
        W8(c.esp + 0x60u, uint8_t(0x7u));  // 0015471B mov byte ptr [esp+0x60], 0x07
        goto loc_00154762;  // 00154720 jmp 0x00154762
    }
    c.ecx = c.esp + 0x74u;  // 00154722 lea ecx, [esp+0x74]
    Push(c, 0x7F5C08u);  // 00154726 push 0x7F5C08
    Push(c, c.ecx);  // 0015472B push ecx
    CallAt(c, 0x0011D7C0, 0x00154731);  // 0015472C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00154731 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001547A9;  // 00154736 jz 0x001547A9
    c.edx = R32(0x8CD224u);  // 00154738 mov edx, [0x008CD224]
    Push(c, c.edx);  // 0015473E push edx
    Push(c, c.esi);  // 0015473F push esi
    CallAt(c, R32(0x922748u), 0x00154746);  // 00154740 call [0x00922748]
    c.esp = c.esp + 0x8u;  // 00154746 add esp, 0x08
    Push(c, 0x824DA8u);  // 00154749 push 0x824DA8
    c.ecx = c.esp + 0x7Cu;  // 0015474E lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x00154757);  // 00154752 call 0x0011EB50
    c.edi = R32(0x8CD224u);  // 00154757 mov edi, [0x008CD224]
    W8(c.esp + 0x60u, uint8_t(0x8u));  // 0015475D mov byte ptr [esp+0x60], 0x08
loc_00154762:
    c.eax = c.esp + 0x78u;  // 00154762 lea eax, [esp+0x78]
    Push(c, c.eax);  // 00154766 push eax
    c.ecx = c.esp + 0x6Cu;  // 00154767 lea ecx, [esp+0x6C]
    c.edx = c.esp + 0x50u;  // 0015476B lea edx, [esp+0x50]
    Push(c, c.ecx);  // 0015476F push ecx
    Push(c, c.edx);  // 00154770 push edx
    CallAt(c, 0x0011A500, 0x00154776);  // 00154771 call 0x0011A500
    c.ebx = c.eax;  // 00154776 mov ebx, eax
    c.eax = c.esp + 0x4Cu;  // 00154778 lea eax, [esp+0x4C]
    c.esp = c.esp + 0xCu;  // 0015477C add esp, 0x0C
    c.ecx = c.esp + 0x6Cu;  // 0015477F lea ecx, [esp+0x6C]
    Push(c, c.eax);  // 00154783 push eax
    CallAt(c, 0x00119DA0, 0x00154789);  // 00154784 call 0x00119DA0
    Push(c, c.edi);  // 00154789 push edi
    Push(c, c.ebx);  // 0015478A push ebx
    Push(c, c.eax);  // 0015478B push eax
    Push(c, 0x54E3B2B6u);  // 0015478C push 0x54E3B2B6
    Push(c, c.esi);  // 00154791 push esi
    CallAt(c, R32(0x9224C0u), 0x00154798);  // 00154792 call [0x009224C0]
    c.esp = c.esp + 0x14u;  // 00154798 add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 0015479B lea ecx, [esp+0x78]
loc_0015479F:
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 0015479F mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x001547A9);  // 001547A4 call 0x0011D640
loc_001547A9:
    c.eax = 0x54E3B2B6u;  // 001547A9 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 001547AE push eax
    Push(c, c.ecx);  // 001547AF push ecx
    c.eax = c.esp;  // 001547B0 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001547B2 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001547B6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x001547BD);  // 001547B8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 001547BD add esp, 0x08
loc_001547C0:
    Push(c, c.ebp);  // 001547C0 push ebp
    CallAt(c, 0x0011DB20, 0x001547C6);  // 001547C1 call 0x0011DB20
    c.edi = c.eax;  // 001547C6 mov edi, eax
    c.esp = c.esp + 0x4u;  // 001547C8 add esp, 0x04
    if (c.edi == 0) {  // 001547CD jnz 0x001547D4
        c.edi = 0x922E94u;  // 001547CF mov edi, 0x922E94
    }
    Push(c, 0xB330B301u);  // 001547D4 push 0xB330B301
    c.ecx = c.edi;  // 001547D9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x001547E0);  // 001547DB call 0x0011DB70
    if (c.eax == 0) {  // 001547E2 jnz 0x001547F6
        c.eax = R32(0x922EC0u);  // 001547E4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 001547E9 push eax
        Push(c, 0xB330B301u);  // 001547EA push 0xB330B301
        c.ecx = c.edi;  // 001547EF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x001547F6);  // 001547F1 call 0x0011EA10
    }
    c.edi = R32(c.eax);  // 001547F6 mov edi, [eax]
    c.edi = c.edi - 1u;  // 001547F8 dec edi
    Push(c, c.esi);  // 001547F9 push esi
    W32(c.eax, c.edi);  // 001547FA mov [eax], edi
    CallAt(c, 0x0011DB20, 0x00154801);  // 001547FC call 0x0011DB20
    c.edi = c.eax;  // 00154801 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00154803 add esp, 0x04
    if (c.edi == 0) {  // 00154808 jnz 0x0015480F
        c.edi = 0x922E94u;  // 0015480A mov edi, 0x922E94
    }
    Push(c, 0x2CDBAAD4u);  // 0015480F push 0x2CDBAAD4
    c.ecx = c.edi;  // 00154814 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015481B);  // 00154816 call 0x0011DB70
    if (c.eax == 0) {  // 0015481D jnz 0x0015483A
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0015481F mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x68u, uint8_t((c.ecx & 0xFF)));  // 00154825 mov byte ptr [esp+0x68], cl
        c.edx = R32(c.esp + 0x68u);  // 00154829 mov edx, [esp+0x68]
        Push(c, c.edx);  // 0015482D push edx
        Push(c, 0x2CDBAAD4u);  // 0015482E push 0x2CDBAAD4
        c.ecx = c.edi;  // 00154833 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015483A);  // 00154835 call 0x0011EA10
    }
    Push(c, c.ebp);  // 0015483A push ebp
    W8(c.eax, uint8_t(0x0u));  // 0015483B mov byte ptr [eax], 0x00
    CallAt(c, 0x0011DB20, 0x00154843);  // 0015483E call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00154843 add esp, 0x04
    if (c.eax == 0) {  // 00154848 jnz 0x0015484F
        c.eax = 0x922E94u;  // 0015484A mov eax, 0x922E94
    }
    Push(c, 0x2CD69A2Au);  // 0015484F push 0x2CD69A2A
    c.ecx = c.eax;  // 00154854 mov ecx, eax
    CallAt(c, 0x0017C660, 0x0015485B);  // 00154856 call 0x0017C660
    c.ebx = R32(c.esp + 0x70u);  // 0015485B mov ebx, [esp+0x70]
    c.edi = c.eax;  // 0015485F mov edi, eax
    if (c.ebx >= R32(c.edi + 0x8u)) {  // 00154864 jb 0x00154875
        c.ecx = c.ebx + 0x4u;  // 00154866 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 00154869 push ecx
        c.edx = c.ebx + 0x1u;  // 0015486A lea edx, [ebx+0x01]
        Push(c, c.edx);  // 0015486D push edx
        c.ecx = c.edi;  // 0015486E mov ecx, edi
        CallAt(c, 0x0017BFB0, 0x00154875);  // 00154870 call 0x0017BFB0
    }
    c.eax = R32(c.edi);  // 00154875 mov eax, [edi]
    c.eax = c.eax + c.ebx * 8;  // 00154877 lea eax, [eax+ebx*8]
    Push(c, 0x9966DCDFu);  // 0015487A push 0x9966DCDF
    Push(c, c.esi);  // 0015487F push esi
    W8(c.eax + 0x4u, uint8_t(0x1u));  // 00154880 mov byte ptr [eax+0x04], 0x01
    CallAt(c, R32(0x9221A4u), 0x0015488A);  // 00154884 call [0x009221A4]
    c.xmm[0] = X86Xmm{};  // 0015488A xorps xmm0, xmm0
    Push(c, 0x0u);  // 0015488D push 0x00
    c.ecx = c.esp + 0x4Cu;  // 0015488F lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00154893 push ecx
    c.edx = c.esp + 0x44u;  // 00154894 lea edx, [esp+0x44]
    Push(c, c.edx);  // 00154898 push edx
    c.eax = c.esp + 0x88u;  // 00154899 lea eax, [esp+0x88]
    Push(c, c.eax);  // 001548A0 push eax
    Push(c, c.ebp);  // 001548A1 push ebp
    Push(c, c.esi);  // 001548A2 push esi
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001548A3 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 001548A9 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 001548AF movss [esp+0x68], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 001548B5 movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 001548BB movss [esp+0x58], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 001548C1 movss [esp+0x5C], xmm0
    CallAt(c, R32(0x9224F4u), 0x001548CD);  // 001548C7 call [0x009224F4]
    c.esp = c.esp + 0x1Cu;  // 001548CD add esp, 0x1C
    c.edx = c.esp + 0x78u;  // 001548D0 lea edx, [esp+0x78]
    c.ecx = c.esp;  // 001548D4 mov ecx, esp
    W32(c.esp + 0x6Cu, c.esp);  // 001548D6 mov [esp+0x6C], esp
    Push(c, c.edx);  // 001548DA push edx
    CallAt(c, 0x0011D5E0, 0x001548E0);  // 001548DB call 0x0011D5E0
    Push(c, c.ecx);  // 001548E0 push ecx
    c.eax = c.esp;  // 001548E1 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001548E3 mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001548E7 mov [eax], esi
    CallAt(c, 0x00136AB0, 0x001548EE);  // 001548E9 call 0x00136AB0
    c.esp = c.esp + 0x8u;  // 001548EE add esp, 0x08
    c.eax = 0x36B1A5u;  // 001548F1 mov eax, 0x36B1A5
    Push(c, c.eax);  // 001548F6 push eax
    Push(c, c.ecx);  // 001548F7 push ecx
    c.eax = c.esp;  // 001548F8 mov eax, esp
    W32(c.esp + 0x70u, c.esp);  // 001548FA mov [esp+0x70], esp
    W32(c.eax, c.esi);  // 001548FE mov [eax], esi
    CallAt(c, 0x001AD3F0, 0x00154905);  // 00154900 call 0x001AD3F0
    Push(c, 0x10u);  // 00154905 push 0x10
    CallAt(c, R32(0x922928u), 0x0015490D);  // 00154907 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0015490D add esp, 0x0C
    if (c.eax != 0) {  // 00154912 jz 0x00154929
        W32(c.eax, 0x7F4A28u);  // 00154914 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x12FE30u);  // 0015491A mov dword ptr [eax+0x04], 0x12FE30
        W32(c.eax + 0x8u, c.ebp);  // 00154921 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.esi);  // 00154924 mov [eax+0x0C], esi
        goto loc_0015492B;  // 00154927 jmp 0x0015492B
    }
    c.eax = 0u;  // 00154929 xor eax, eax
loc_0015492B:
    Push(c, 0x0u);  // 0015492B push 0x00
    Push(c, c.eax);  // 0015492D push eax
    Push(c, c.ebp);  // 0015492E push ebp
    Push(c, 0x0u);  // 0015492F push 0x00
    Push(c, 0x0u);  // 00154931 push 0x00
    Push(c, 0x0u);  // 00154933 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0015493B);  // 00154935 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0015493B add esp, 0x18
    c.eax = c.esp + 0x74u;  // 0015493E lea eax, [esp+0x74]
    Push(c, c.eax);  // 00154942 push eax
    c.ecx = c.esp + 0x70u;  // 00154943 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00154947 push ecx
    Push(c, c.ecx);  // 00154948 push ecx
    c.eax = c.esp;  // 00154949 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 0015494B mov [esp+0x74], esp
    Push(c, 0x150180u);  // 0015494F push 0x150180
    Push(c, 0x0u);  // 00154954 push 0x00
    Push(c, 0x0u);  // 00154956 push 0x00
    Push(c, 0x0u);  // 00154958 push 0x00
    Push(c, 0x0u);  // 0015495A push 0x00
    W32(c.eax, c.ebp);  // 0015495C mov [eax], ebp
    CallAt(c, 0x0045B3B0, 0x00154963);  // 0015495E call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 00154963 add esp, 0x20
    c.ecx = c.esp + 0x74u;  // 00154966 lea ecx, [esp+0x74]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0015496A mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00154977);  // 00154972 call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 00154977 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 0015497B pop edi
    c.esi = Pop(c);  // 0015497C pop esi
    c.ebp = Pop(c);  // 0015497D pop ebp
    W32(c.fs_base, c.ecx);  // 0015497E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00154985 pop ebx
    c.esp = c.esp + 0x54u;  // 00154986 add esp, 0x54
    return Ret(c);  // 00154989 ret
}

// BroScr_TreeBurstSetup (0015D7B0): (a tree's trigger, a flag) the trees of a tree burst set up: for each of its targets, or for itself, a script_model with the undamaged model (BroScr_TreeBurst_GetUndamagedModel) made at the tree's place, named tree_to_die_ with a number, its animations set (treeburst), and the tree itself hidden
void BroScr_TreeBurstSetup(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0015D7B0 push 0xFFFFFFFF
    Push(c, 0x36DCA1u);  // 0015D7B2 push 0x36DCA1
    c.eax = R32(c.fs_base);  // 0015D7B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015D7BD push eax
    W32(c.fs_base, c.esp);  // 0015D7BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x60u;  // 0015D7C5 sub esp, 0x60
    Push(c, c.ebx);  // 0015D7C8 push ebx
    Push(c, c.ebp);  // 0015D7C9 push ebp
    Push(c, c.esi);  // 0015D7CA push esi
    Push(c, c.edi);  // 0015D7CB push edi
    c.ebp = 0u;  // 0015D7CC xor ebp, ebp
    Push(c, c.ebp);  // 0015D7CE push ebp
    c.ecx = c.esp + 0x14u;  // 0015D7CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0015D7D8);  // 0015D7D3 call 0x0011D5D0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x84u)));  // 0015D7D8 mov al, byte ptr [esp+0x84]
    ua = (c.eax & 0xFF);
    W32(c.esp + 0x78u, c.ebp);  // 0015D7E1 mov [esp+0x78], ebp
    if (ua == 0) goto loc_0015DC30;  // 0015D7E5 jz 0x0015DC30
    W32(c.esp + 0x40u, c.ebp);  // 0015D7EB mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 0015D7EF mov [esp+0x44], ebp
    W32(c.esp + 0x48u, c.ebp);  // 0015D7F3 mov [esp+0x48], ebp
    c.eax = c.esp + 0x84u;  // 0015D7F7 lea eax, [esp+0x84]
    Push(c, c.eax);  // 0015D7FE push eax
    c.ecx = c.esp + 0x84u;  // 0015D7FF lea ecx, [esp+0x84]
    W8(c.esp + 0x7Cu, uint8_t(0x1u));  // 0015D806 mov byte ptr [esp+0x7C], 0x01
    CallAt(c, 0x00119E50, 0x0015D810);  // 0015D80B call 0x00119E50
    Push(c, c.ebp);  // 0015D810 push ebp
    c.edx = c.esp + 0x44u;  // 0015D811 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0015D815 push edx
    c.ecx = 0xD786B4Cu;  // 0015D816 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 0015D81B push ecx
    Push(c, c.eax);  // 0015D81C push eax
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0015D81D mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011F5D0, 0x0015D82A);  // 0015D825 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0015D82A add esp, 0x10
    c.ecx = c.esp + 0x84u;  // 0015D82D lea ecx, [esp+0x84]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0015D834 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0015D83E);  // 0015D839 call 0x0011D640
    c.eax = c.esp + 0x84u;  // 0015D83E lea eax, [esp+0x84]
    Push(c, c.eax);  // 0015D845 push eax
    c.ecx = c.esp + 0x84u;  // 0015D846 lea ecx, [esp+0x84]
    CallAt(c, 0x00119E50, 0x0015D852);  // 0015D84D call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x84u;  // 0015D854 lea ecx, [esp+0x84]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0015D85B setnz bl
    CallAt(c, 0x0011D640, 0x0015D863);  // 0015D85E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0015DC11;  // 0015D865 jz 0x0015DC11
    c.edx = R32(c.esp + 0x48u);  // 0015D86B mov edx, [esp+0x48]
    c.eax = 0u;  // 0015D86F xor eax, eax
    c.esi = 0u;  // 0015D871 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 0015D875 setnle al
    if (c.eax == c.ebp) goto loc_0015DC11;  // 0015D87A jz 0x0015DC11
    SetLow8(c.ebx, 0x6u);  // 0015D880 mov bl, 0x06
loc_0015D882:
    Push(c, 0x83AB98u);  // 0015D882 push 0x83AB98
    c.ecx = c.esp + 0x88u;  // 0015D887 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x0015D893);  // 0015D88E call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x78u, uint8_t(0x3u));  // 0015D897 mov byte ptr [esp+0x78], 0x03
    if (ua >= ub) {  // 0015D89C jb 0x0015D8AF
        c.edx = c.esi + 0x4u;  // 0015D89E lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015D8A1 push edx
        c.eax = c.esi + 0x1u;  // 0015D8A2 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015D8A5 push eax
        c.ecx = c.esp + 0x48u;  // 0015D8A6 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015D8AF);  // 0015D8AA call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 0015D8AF mov ecx, [esp+0x40]
    c.edx = R32(c.ecx + c.esi * 4);  // 0015D8B3 mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 0015D8B6 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 0015D8B9 push edx
    c.eax = c.esp + 0x5Cu;  // 0015D8BA lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0015D8BE push eax
    CallAt(c, R32(0x922B20u), 0x0015D8C5);  // 0015D8BF call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015D8C5 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0015D8C7 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015D8CB mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0015D8CE mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0015D8D2 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0015D8D5 push 0x00
    c.ecx = c.esp + 0x58u;  // 0015D8D7 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0015D8DB push ecx
    c.edx = c.esp + 0x94u;  // 0015D8DC lea edx, [esp+0x94]
    Push(c, c.edx);  // 0015D8E3 push edx
    W32(c.esp + 0x68u, c.eax);  // 0015D8E4 mov [esp+0x68], eax
    CallAt(c, R32(0x9222F0u), 0x0015D8EE);  // 0015D8E8 call [0x009222F0]
    c.ebp = c.eax;  // 0015D8EE mov ebp, eax
    c.esp = c.esp + 0x14u;  // 0015D8F0 add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 0015D8F3 lea ecx, [esp+0x84]
    W32(c.esp + 0x2Cu, c.ebp);  // 0015D8FA mov [esp+0x2C], ebp
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0015D8FE mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0015D908);  // 0015D903 call 0x0011D640
    if (c.esi >= R32(c.esp + 0x48u)) {  // 0015D90C jb 0x0015D91F
        c.ecx = c.esi + 0x4u;  // 0015D90E lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015D911 push ecx
        c.edx = c.esi + 0x1u;  // 0015D912 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015D915 push edx
        c.ecx = c.esp + 0x48u;  // 0015D916 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015D91F);  // 0015D91A call 0x00015A90
    }
    c.eax = R32(c.esp + 0x40u);  // 0015D91F mov eax, [esp+0x40]
    c.ecx = c.eax + c.esi * 4;  // 0015D923 lea ecx, [eax+esi*4]
    Push(c, c.ecx);  // 0015D926 push ecx
    c.edx = c.esp;  // 0015D927 mov edx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0015D929 mov [esp+0x3C], esp
    Push(c, c.edx);  // 0015D92D push edx
    CallAt(c, 0x00119DE0, 0x0015D933);  // 0015D92E call 0x00119DE0
    c.eax = c.esp + 0x24u;  // 0015D933 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0015D937 push eax
    CallAt(c, 0x0015D650, 0x0015D93D);  // 0015D938 call 0x0015D650
    c.esp = c.esp + 0x8u;  // 0015D93D add esp, 0x08
    Push(c, c.eax);  // 0015D940 push eax
    c.ecx = c.esp + 0x14u;  // 0015D941 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0015D945 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011D600, 0x0015D94F);  // 0015D94A call 0x0011D600
    c.ecx = c.esp + 0x20u;  // 0015D94F lea ecx, [esp+0x20]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0015D953 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0015D95D);  // 0015D958 call 0x0011D640
    Push(c, 0x0u);  // 0015D95D push 0x00
    c.ecx = c.esp + 0x14u;  // 0015D95F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0015D963 push ecx
    Push(c, c.ebp);  // 0015D964 push ebp
    CallAt(c, R32(0x922548u), 0x0015D96B);  // 0015D965 call [0x00922548]
    c.edx = R32(c.esp + 0x8Cu);  // 0015D96B mov edx, [esp+0x8C]
    Push(c, c.edx);  // 0015D972 push edx
    CallAt(c, 0x0011DB20, 0x0015D978);  // 0015D973 call 0x0011DB20
    c.edi = c.eax;  // 0015D978 mov edi, eax
    c.esp = c.esp + 0x10u;  // 0015D97A add esp, 0x10
    if (c.edi == 0) {  // 0015D97F jnz 0x0015D986
        c.edi = 0x922E94u;  // 0015D981 mov edi, 0x922E94
    }
    Push(c, 0x4C7E3571u);  // 0015D986 push 0x4C7E3571
    c.ecx = c.edi;  // 0015D98B mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0015D992);  // 0015D98D call 0x0011DB70
    if (c.eax == 0) {  // 0015D994 jnz 0x0015D9A8
        c.eax = R32(0x922EC0u);  // 0015D996 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015D99B push eax
        Push(c, 0x4C7E3571u);  // 0015D99C push 0x4C7E3571
        c.ecx = c.edi;  // 0015D9A1 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0015D9A8);  // 0015D9A3 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015D9A8 mov eax, [eax]
    Push(c, c.eax);  // 0015D9AA push eax
    c.ecx = c.esp + 0x20u;  // 0015D9AB lea ecx, [esp+0x20]
    CallAt(c, 0x0011DF90, 0x0015D9B4);  // 0015D9AF call 0x0011DF90
    Push(c, c.esi);  // 0015D9B4 push esi
    c.ecx = c.esp + 0x1Cu;  // 0015D9B5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x7Cu, uint8_t(0x5u));  // 0015D9B9 mov byte ptr [esp+0x7C], 0x05
    CallAt(c, 0x0011DF90, 0x0015D9C3);  // 0015D9BE call 0x0011DF90
    Push(c, 0x825060u);  // 0015D9C3 push 0x825060
    c.eax = c.esp + 0x20u;  // 0015D9C8 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0015D9CC push eax
    c.ecx = c.esp + 0x30u;  // 0015D9CD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0015D9D1 push ecx
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0015D9D2 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011EEC0, 0x0015D9DE);  // 0015D9D9 call 0x0011EEC0
    c.edx = c.esp + 0x24u;  // 0015D9DE lea edx, [esp+0x24]
    Push(c, c.edx);  // 0015D9E2 push edx
    Push(c, c.eax);  // 0015D9E3 push eax
    c.eax = c.esp + 0x38u;  // 0015D9E4 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0015D9E8 push eax
    W8(c.esp + 0x90u, uint8_t(0x7u));  // 0015D9E9 mov byte ptr [esp+0x90], 0x07
    CallAt(c, 0x0011E340, 0x0015D9F6);  // 0015D9F1 call 0x0011E340
    c.esp = c.esp + 0x14u;  // 0015D9F6 add esp, 0x14
    c.ecx = c.esp;  // 0015D9F9 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0015D9FB mov [esp+0x3C], esp
    Push(c, c.eax);  // 0015D9FF push eax
    W8(c.esp + 0x80u, uint8_t(0x8u));  // 0015DA00 mov byte ptr [esp+0x80], 0x08
    CallAt(c, 0x0011D5E0, 0x0015DA0D);  // 0015DA08 call 0x0011D5E0
    Push(c, c.ebp);  // 0015DA0D push ebp
    CallAt(c, R32(0x922B54u), 0x0015DA14);  // 0015DA0E call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0015DA14 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0015DA17 lea ecx, [esp+0x24]
    W8(c.esp + 0x78u, uint8_t(0x7u));  // 0015DA1B mov byte ptr [esp+0x78], 0x07
    CallAt(c, 0x0011D640, 0x0015DA25);  // 0015DA20 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0015DA25 lea ecx, [esp+0x28]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DA29 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DA32);  // 0015DA2D call 0x0011D640
    if (c.esi >= R32(c.esp + 0x48u)) {  // 0015DA36 jb 0x0015DA49
        c.edx = c.esi + 0x4u;  // 0015DA38 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015DA3B push edx
        c.eax = c.esi + 0x1u;  // 0015DA3C lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015DA3F push eax
        c.ecx = c.esp + 0x48u;  // 0015DA40 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015DA49);  // 0015DA44 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 0015DA49 mov ecx, [esp+0x40]
    c.edx = R32(c.ecx + c.esi * 4);  // 0015DA4D mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 0015DA50 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 0015DA53 push edx
    c.eax = c.esp + 0x68u;  // 0015DA54 lea eax, [esp+0x68]
    Push(c, c.eax);  // 0015DA58 push eax
    CallAt(c, R32(0x922BA0u), 0x0015DA5F);  // 0015DA59 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0015DA5F mov edx, [eax]
    Push(c, c.ecx);  // 0015DA61 push ecx
    c.ecx = c.esp;  // 0015DA62 mov ecx, esp
    W32(c.ecx, c.edx);  // 0015DA64 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0015DA66 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0015DA69 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0015DA6C mov [ecx+0x04], edx
    Push(c, c.ebp);  // 0015DA6F push ebp
    W32(c.ecx + 0x8u, c.eax);  // 0015DA70 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0015DA79);  // 0015DA73 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0015DA79 add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 0015DA7C lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0015DA80 push ecx
    c.ecx = c.esp + 0x30u;  // 0015DA81 lea ecx, [esp+0x30]
    CallAt(c, 0x00119EF0, 0x0015DA8A);  // 0015DA85 call 0x00119EF0
    c.ebp = c.eax;  // 0015DA8A mov ebp, eax
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x78u, uint8_t(0x9u));  // 0015DA90 mov byte ptr [esp+0x78], 0x09
    if (ua >= ub) {  // 0015DA95 jb 0x0015DAA8
        c.eax = c.esi + 0x4u;  // 0015DA97 lea eax, [esi+0x04]
        Push(c, c.eax);  // 0015DA9A push eax
        c.ecx = c.esi + 0x1u;  // 0015DA9B lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0015DA9E push ecx
        c.ecx = c.esp + 0x48u;  // 0015DA9F lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015DAA8);  // 0015DAA3 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x40u);  // 0015DAA8 mov edx, [esp+0x40]
    Push(c, c.ecx);  // 0015DAAC push ecx
    c.ecx = c.esp;  // 0015DAAD mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0015DAAF mov [esp+0x3C], esp
    Push(c, c.ebp);  // 0015DAB3 push ebp
    c.edi = c.edx + c.esi * 4;  // 0015DAB4 lea edi, [edx+esi*4]
    CallAt(c, 0x0011D5E0, 0x0015DABC);  // 0015DAB7 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0015DABC mov eax, [edi]
    Push(c, c.eax);  // 0015DABE push eax
    CallAt(c, R32(0x922B4Cu), 0x0015DAC5);  // 0015DABF call [0x00922B4C]
    c.esp = c.esp + 0x8u;  // 0015DAC5 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0015DAC8 lea ecx, [esp+0x30]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DACC mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DAD5);  // 0015DAD0 call 0x0011D640
    Push(c, 0x7F4954u);  // 0015DAD5 push 0x7F4954
    c.ecx = c.esp + 0x18u;  // 0015DADA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0015DAE3);  // 0015DADE call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0015DAE7 mov byte ptr [esp+0x78], 0x0A
    if (ua >= ub) {  // 0015DAEC jb 0x0015DAFF
        c.edx = c.esi + 0x4u;  // 0015DAEE lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015DAF1 push edx
        c.eax = c.esi + 0x1u;  // 0015DAF2 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015DAF5 push eax
        c.ecx = c.esp + 0x48u;  // 0015DAF6 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015DAFF);  // 0015DAFA call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 0015DAFF mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 0015DB03 push ecx
    c.edi = c.ecx + c.esi * 4;  // 0015DB04 lea edi, [ecx+esi*4]
    c.edx = c.esp + 0x18u;  // 0015DB07 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0015DB0B mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0015DB0D mov [esp+0x3C], esp
    Push(c, c.edx);  // 0015DB11 push edx
    CallAt(c, 0x0011D5E0, 0x0015DB17);  // 0015DB12 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0015DB17 mov eax, [edi]
    Push(c, c.eax);  // 0015DB19 push eax
    CallAt(c, R32(0x922C44u), 0x0015DB20);  // 0015DB1A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0015DB20 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0015DB23 lea ecx, [esp+0x14]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DB27 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DB30);  // 0015DB2B call 0x0011D640
    if (c.esi >= R32(c.esp + 0x48u)) {  // 0015DB34 jb 0x0015DB47
        c.edx = c.esi + 0x4u;  // 0015DB36 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0015DB39 push edx
        c.eax = c.esi + 0x1u;  // 0015DB3A lea eax, [esi+0x01]
        Push(c, c.eax);  // 0015DB3D push eax
        c.ecx = c.esp + 0x48u;  // 0015DB3E lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015DB47);  // 0015DB42 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 0015DB47 mov ecx, [esp+0x40]
    c.edx = c.esp + 0x34u;  // 0015DB4B lea edx, [esp+0x34]
    c.ecx = c.ecx + c.esi * 4;  // 0015DB4F lea ecx, [ecx+esi*4]
    Push(c, c.edx);  // 0015DB52 push edx
    CallAt(c, 0x0011A170, 0x0015DB58);  // 0015DB53 call 0x0011A170
    c.ebp = c.eax;  // 0015DB58 mov ebp, eax
    ua = c.esi; ub = R32(c.esp + 0x48u);
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 0015DB5E mov byte ptr [esp+0x78], 0x0B
    if (ua >= ub) {  // 0015DB63 jb 0x0015DB76
        c.ecx = c.esi + 0x4u;  // 0015DB65 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 0015DB68 push ecx
        c.edx = c.esi + 0x1u;  // 0015DB69 lea edx, [esi+0x01]
        Push(c, c.edx);  // 0015DB6C push edx
        c.ecx = c.esp + 0x48u;  // 0015DB6D lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015DB76);  // 0015DB71 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x40u);  // 0015DB76 mov eax, [esp+0x40]
    c.ecx = c.esp + 0x3Cu;  // 0015DB7A lea ecx, [esp+0x3C]
    Push(c, c.ebp);  // 0015DB7E push ebp
    Push(c, c.ecx);  // 0015DB7F push ecx
    c.edi = c.eax + c.esi * 4;  // 0015DB80 lea edi, [eax+esi*4]
    CallAt(c, 0x0011D8B0, 0x0015DB88);  // 0015DB83 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0015DB88 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015DB8E add esp, 0x08
    Push(c, c.eax);  // 0015DB91 push eax
    c.ecx = c.ecx + 0x238u;  // 0015DB92 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0015DB9D);  // 0015DB98 call 0x00461120
    c.ecx = R32(c.edi);  // 0015DB9D mov ecx, [edi]
    Push(c, c.eax);  // 0015DB9F push eax
    Push(c, c.ecx);  // 0015DBA0 push ecx
    CallAt(c, R32(0x9225F0u), 0x0015DBA7);  // 0015DBA1 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015DBA7 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0015DBAA lea ecx, [esp+0x34]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DBAE mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DBB7);  // 0015DBB2 call 0x0011D640
    if (c.esi >= R32(c.esp + 0x48u)) {  // 0015DBBB jb 0x0015DBCE
        c.eax = c.esi + 0x4u;  // 0015DBBD lea eax, [esi+0x04]
        Push(c, c.eax);  // 0015DBC0 push eax
        c.ecx = c.esi + 0x1u;  // 0015DBC1 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0015DBC4 push ecx
        c.ecx = c.esp + 0x48u;  // 0015DBC5 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x0015DBCE);  // 0015DBC9 call 0x00015A90
    }
    c.edx = R32(c.esp + 0x40u);  // 0015DBCE mov edx, [esp+0x40]
    c.eax = c.edx + c.esi * 4;  // 0015DBD2 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 0015DBD5 mov eax, [eax]
    Push(c, c.eax);  // 0015DBD7 push eax
    CallAt(c, R32(0x922568u), 0x0015DBDE);  // 0015DBD8 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0015DBDE add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0015DBE1 lea ecx, [esp+0x18]
    W8(c.esp + 0x78u, uint8_t(0x5u));  // 0015DBE5 mov byte ptr [esp+0x78], 0x05
    CallAt(c, 0x0011D640, 0x0015DBEF);  // 0015DBEA call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0015DBEF lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x1u));  // 0015DBF3 mov byte ptr [esp+0x78], 0x01
    CallAt(c, 0x0011D640, 0x0015DBFD);  // 0015DBF8 call 0x0011D640
    c.edx = R32(c.esp + 0x48u);  // 0015DBFD mov edx, [esp+0x48]
    c.esi = c.esi + 1u;  // 0015DC01 inc esi
    c.eax = 0u;  // 0015DC02 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 0015DC06 setl al
    if (c.eax != 0) goto loc_0015D882;  // 0015DC0B jnz 0x0015D882
loc_0015DC11:
    c.eax = R32(c.esp + 0x40u);  // 0015DC11 mov eax, [esp+0x40]
    ua = c.eax;
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0015DC17 mov byte ptr [esp+0x78], 0x00
    if (ua == 0) goto loc_0015DEC6;  // 0015DC1C jz 0x0015DEC6
    Push(c, c.eax);  // 0015DC22 push eax
    CallAt(c, 0x002F5E10, 0x0015DC28);  // 0015DC23 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 0015DC28 add esp, 0x04
    goto loc_0015DEC6;  // 0015DC2B jmp 0x0015DEC6
loc_0015DC30:
    Push(c, 0x83AB98u);  // 0015DC30 push 0x83AB98
    c.ecx = c.esp + 0x88u;  // 0015DC35 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x0015DC41);  // 0015DC3C call 0x0011EB50
    c.esi = R32(c.esp + 0x80u);  // 0015DC41 mov esi, [esp+0x80]
    c.eax = c.esp + 0x64u;  // 0015DC48 lea eax, [esp+0x64]
    Push(c, c.esi);  // 0015DC4C push esi
    Push(c, c.eax);  // 0015DC4D push eax
    W8(c.esp + 0x80u, uint8_t(0xCu));  // 0015DC4E mov byte ptr [esp+0x80], 0x0C
    CallAt(c, R32(0x922B20u), 0x0015DC5C);  // 0015DC56 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015DC5C mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 0015DC5E mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015DC62 mov edx, [eax+0x04]
    W32(c.esp + 0x58u, c.edx);  // 0015DC65 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 0015DC69 mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0015DC6C push ebp
    c.ecx = c.esp + 0x58u;  // 0015DC6D lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0015DC71 push ecx
    c.edx = c.esp + 0x94u;  // 0015DC72 lea edx, [esp+0x94]
    Push(c, c.edx);  // 0015DC79 push edx
    W32(c.esp + 0x68u, c.eax);  // 0015DC7A mov [esp+0x68], eax
    CallAt(c, R32(0x9222F0u), 0x0015DC84);  // 0015DC7E call [0x009222F0]
    c.edi = c.eax;  // 0015DC84 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0015DC86 add esp, 0x14
    c.ecx = c.esp + 0x84u;  // 0015DC89 lea ecx, [esp+0x84]
    W32(c.esp + 0x30u, c.edi);  // 0015DC90 mov [esp+0x30], edi
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0015DC94 mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x0015DC9E);  // 0015DC99 call 0x0011D640
    Push(c, c.ecx);  // 0015DC9E push ecx
    c.eax = c.esp;  // 0015DC9F mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 0015DCA1 mov [esp+0x88], esp
    Push(c, c.eax);  // 0015DCA8 push eax
    c.ecx = c.esp + 0x88u;  // 0015DCA9 lea ecx, [esp+0x88]
    CallAt(c, 0x00119DE0, 0x0015DCB5);  // 0015DCB0 call 0x00119DE0
    c.ecx = c.esp + 0x88u;  // 0015DCB5 lea ecx, [esp+0x88]
    Push(c, c.ecx);  // 0015DCBC push ecx
    CallAt(c, 0x0015D650, 0x0015DCC2);  // 0015DCBD call 0x0015D650
    c.esp = c.esp + 0x8u;  // 0015DCC2 add esp, 0x08
    Push(c, c.eax);  // 0015DCC5 push eax
    c.ecx = c.esp + 0x14u;  // 0015DCC6 lea ecx, [esp+0x14]
    W8(c.esp + 0x7Cu, uint8_t(0xDu));  // 0015DCCA mov byte ptr [esp+0x7C], 0x0D
    CallAt(c, 0x0011D600, 0x0015DCD4);  // 0015DCCF call 0x0011D600
    c.ecx = c.esp + 0x84u;  // 0015DCD4 lea ecx, [esp+0x84]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0015DCDB mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x0015DCE5);  // 0015DCE0 call 0x0011D640
    Push(c, c.ebp);  // 0015DCE5 push ebp
    c.edx = c.esp + 0x14u;  // 0015DCE6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0015DCEA push edx
    Push(c, c.edi);  // 0015DCEB push edi
    CallAt(c, R32(0x922548u), 0x0015DCF2);  // 0015DCEC call [0x00922548]
    Push(c, c.esi);  // 0015DCF2 push esi
    CallAt(c, 0x0011DB20, 0x0015DCF8);  // 0015DCF3 call 0x0011DB20
    c.ebx = c.eax;  // 0015DCF8 mov ebx, eax
    c.esp = c.esp + 0x10u;  // 0015DCFA add esp, 0x10
    if (c.ebx == c.ebp) {  // 0015DCFF jnz 0x0015DD06
        c.ebx = 0x922E94u;  // 0015DD01 mov ebx, 0x922E94
    }
    Push(c, 0x4C7E3571u);  // 0015DD06 push 0x4C7E3571
    c.ecx = c.ebx;  // 0015DD0B mov ecx, ebx
    CallAt(c, 0x0011DB70, 0x0015DD12);  // 0015DD0D call 0x0011DB70
    if (c.eax == c.ebp) {  // 0015DD14 jnz 0x0015DD28
        c.eax = R32(0x922EC0u);  // 0015DD16 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0015DD1B push eax
        Push(c, 0x4C7E3571u);  // 0015DD1C push 0x4C7E3571
        c.ecx = c.ebx;  // 0015DD21 mov ecx, ebx
        CallAt(c, 0x0011EA10, 0x0015DD28);  // 0015DD23 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0015DD28 mov eax, [eax]
    Push(c, c.eax);  // 0015DD2A push eax
    c.ecx = c.esp + 0x20u;  // 0015DD2B lea ecx, [esp+0x20]
    CallAt(c, 0x0011DF90, 0x0015DD34);  // 0015DD2F call 0x0011DF90
    Push(c, 0x825060u);  // 0015DD34 push 0x825060
    c.eax = c.esp + 0x20u;  // 0015DD39 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0015DD3D push eax
    c.ecx = c.esp + 0x3Cu;  // 0015DD3E lea ecx, [esp+0x3C]
    SetLow8(c.ebx, 0xEu);  // 0015DD42 mov bl, 0x0E
    Push(c, c.ecx);  // 0015DD44 push ecx
    W8(c.esp + 0x84u, uint8_t((c.ebx & 0xFF)));  // 0015DD45 mov byte ptr [esp+0x84], bl
    CallAt(c, 0x0011EEC0, 0x0015DD51);  // 0015DD4C call 0x0011EEC0
    Push(c, c.ebp);  // 0015DD51 push ebp
    Push(c, c.eax);  // 0015DD52 push eax
    c.edx = c.esp + 0x98u;  // 0015DD53 lea edx, [esp+0x98]
    Push(c, c.edx);  // 0015DD5A push edx
    W8(c.esp + 0x90u, uint8_t(0xFu));  // 0015DD5B mov byte ptr [esp+0x90], 0x0F
    CallAt(c, 0x0011B1C0, 0x0015DD68);  // 0015DD63 call 0x0011B1C0
    c.esp = c.esp + 0x14u;  // 0015DD68 add esp, 0x14
    c.ecx = c.esp;  // 0015DD6B mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0015DD6D mov [esp+0x40], esp
    Push(c, c.eax);  // 0015DD71 push eax
    W8(c.esp + 0x80u, uint8_t(0x10u));  // 0015DD72 mov byte ptr [esp+0x80], 0x10
    CallAt(c, 0x0011D5E0, 0x0015DD7F);  // 0015DD7A call 0x0011D5E0
    Push(c, c.edi);  // 0015DD7F push edi
    CallAt(c, R32(0x922B54u), 0x0015DD86);  // 0015DD80 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0015DD86 add esp, 0x08
    c.ecx = c.esp + 0x84u;  // 0015DD89 lea ecx, [esp+0x84]
    W8(c.esp + 0x78u, uint8_t(0xFu));  // 0015DD90 mov byte ptr [esp+0x78], 0x0F
    CallAt(c, 0x0011D640, 0x0015DD9A);  // 0015DD95 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 0015DD9A lea ecx, [esp+0x34]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DD9E mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DDA7);  // 0015DDA2 call 0x0011D640
    c.eax = c.esp + 0x64u;  // 0015DDA7 lea eax, [esp+0x64]
    Push(c, c.esi);  // 0015DDAB push esi
    Push(c, c.eax);  // 0015DDAC push eax
    CallAt(c, R32(0x922BA0u), 0x0015DDB3);  // 0015DDAD call [0x00922BA0]
    c.edx = R32(c.eax);  // 0015DDB3 mov edx, [eax]
    Push(c, c.ecx);  // 0015DDB5 push ecx
    c.ecx = c.esp;  // 0015DDB6 mov ecx, esp
    W32(c.ecx, c.edx);  // 0015DDB8 mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 0015DDBA mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0015DDBD mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 0015DDC0 mov [ecx+0x04], edx
    Push(c, c.edi);  // 0015DDC3 push edi
    W32(c.ecx + 0x8u, c.eax);  // 0015DDC4 mov [ecx+0x08], eax
    CallAt(c, R32(0x922BA4u), 0x0015DDCD);  // 0015DDC7 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 0015DDCD add esp, 0x10
    c.ecx = c.esp + 0x84u;  // 0015DDD0 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0015DDD7 push ecx
    c.ecx = c.esp + 0x34u;  // 0015DDD8 lea ecx, [esp+0x34]
    CallAt(c, 0x00119EF0, 0x0015DDE1);  // 0015DDDC call 0x00119EF0
    Push(c, c.ecx);  // 0015DDE1 push ecx
    c.ecx = c.esp;  // 0015DDE2 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0015DDE4 mov [esp+0x40], esp
    Push(c, c.eax);  // 0015DDE8 push eax
    W8(c.esp + 0x80u, uint8_t(0x11u));  // 0015DDE9 mov byte ptr [esp+0x80], 0x11
    CallAt(c, 0x0011D5E0, 0x0015DDF6);  // 0015DDF1 call 0x0011D5E0
    Push(c, c.esi);  // 0015DDF6 push esi
    CallAt(c, R32(0x922B4Cu), 0x0015DDFD);  // 0015DDF7 call [0x00922B4C]
    c.esp = c.esp + 0x8u;  // 0015DDFD add esp, 0x08
    c.ecx = c.esp + 0x84u;  // 0015DE00 lea ecx, [esp+0x84]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DE07 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DE10);  // 0015DE0B call 0x0011D640
    Push(c, 0x7F4954u);  // 0015DE10 push 0x7F4954
    c.ecx = c.esp + 0x88u;  // 0015DE15 lea ecx, [esp+0x88]
    CallAt(c, 0x0011EB50, 0x0015DE21);  // 0015DE1C call 0x0011EB50
    Push(c, c.ecx);  // 0015DE21 push ecx
    c.edx = c.esp + 0x88u;  // 0015DE22 lea edx, [esp+0x88]
    c.ecx = c.esp;  // 0015DE29 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 0015DE2B mov [esp+0x40], esp
    Push(c, c.edx);  // 0015DE2F push edx
    W8(c.esp + 0x80u, uint8_t(0x12u));  // 0015DE30 mov byte ptr [esp+0x80], 0x12
    CallAt(c, 0x0011D5E0, 0x0015DE3D);  // 0015DE38 call 0x0011D5E0
    Push(c, c.esi);  // 0015DE3D push esi
    CallAt(c, R32(0x922C44u), 0x0015DE44);  // 0015DE3E call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0015DE44 add esp, 0x08
    c.ecx = c.esp + 0x84u;  // 0015DE47 lea ecx, [esp+0x84]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DE4E mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DE57);  // 0015DE52 call 0x0011D640
    c.eax = c.esp + 0x84u;  // 0015DE57 lea eax, [esp+0x84]
    Push(c, c.eax);  // 0015DE5E push eax
    c.ecx = c.esp + 0x84u;  // 0015DE5F lea ecx, [esp+0x84]
    CallAt(c, 0x0011A170, 0x0015DE6B);  // 0015DE66 call 0x0011A170
    Push(c, c.eax);  // 0015DE6B push eax
    c.ecx = c.esp + 0x40u;  // 0015DE6C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0015DE70 push ecx
    W8(c.esp + 0x80u, uint8_t(0x13u));  // 0015DE71 mov byte ptr [esp+0x80], 0x13
    CallAt(c, 0x0011D8B0, 0x0015DE7E);  // 0015DE79 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0015DE7E mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015DE84 add esp, 0x08
    Push(c, c.eax);  // 0015DE87 push eax
    c.ecx = c.ecx + 0x238u;  // 0015DE88 add ecx, 0x238
    CallAt(c, 0x00461120, 0x0015DE93);  // 0015DE8E call 0x00461120
    Push(c, c.eax);  // 0015DE93 push eax
    Push(c, c.esi);  // 0015DE94 push esi
    CallAt(c, R32(0x9225F0u), 0x0015DE9B);  // 0015DE95 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0015DE9B add esp, 0x08
    c.ecx = c.esp + 0x84u;  // 0015DE9E lea ecx, [esp+0x84]
    W8(c.esp + 0x78u, uint8_t((c.ebx & 0xFF)));  // 0015DEA5 mov byte ptr [esp+0x78], bl
    CallAt(c, 0x0011D640, 0x0015DEAE);  // 0015DEA9 call 0x0011D640
    Push(c, c.esi);  // 0015DEAE push esi
    CallAt(c, R32(0x922568u), 0x0015DEB5);  // 0015DEAF call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0015DEB5 add esp, 0x04
    c.ecx = c.esp + 0x1Cu;  // 0015DEB8 lea ecx, [esp+0x1C]
    W8(c.esp + 0x78u, uint8_t(0x0u));  // 0015DEBC mov byte ptr [esp+0x78], 0x00
    CallAt(c, 0x0011D640, 0x0015DEC6);  // 0015DEC1 call 0x0011D640
loc_0015DEC6:
    c.ecx = c.esp + 0x10u;  // 0015DEC6 lea ecx, [esp+0x10]
    W32(c.esp + 0x78u, 0xFFFFFFFFu);  // 0015DECA mov dword ptr [esp+0x78], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015DED7);  // 0015DED2 call 0x0011D640
    c.ecx = R32(c.esp + 0x70u);  // 0015DED7 mov ecx, [esp+0x70]
    c.edi = Pop(c);  // 0015DEDB pop edi
    c.esi = Pop(c);  // 0015DEDC pop esi
    c.ebp = Pop(c);  // 0015DEDD pop ebp
    W32(c.fs_base, c.ecx);  // 0015DEDE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0015DEE5 pop ebx
    c.esp = c.esp + 0x6Cu;  // 0015DEE6 add esp, 0x6C
    return Ret(c);  // 0015DEE9 ret
}

// Bro__treeburst_gmi__tree_burst_playBurst (0015DEF0): (a tree, its settings) a tree hit by artillery: the offset of its model looked up (BroScr_LevelMapIndexByName; an error text when it has no model or no offset), the tree shown and its stand-in hidden, a script_origin with the sounds artillery_treeburst, tree_shatter and tree_fall_start, its fall animated, then tree_fall_imp after a wait
void Bro__treeburst_gmi__tree_burst_playBurst(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0015DEF0 push 0xFFFFFFFF
    Push(c, 0x36DD43u);  // 0015DEF2 push 0x36DD43
    c.eax = R32(c.fs_base);  // 0015DEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015DEFD push eax
    W32(c.fs_base, c.esp);  // 0015DEFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x58u;  // 0015DF05 sub esp, 0x58
    Push(c, c.ebx);  // 0015DF08 push ebx
    Push(c, c.ebp);  // 0015DF09 push ebp
    Push(c, c.esi);  // 0015DF0A push esi
    Push(c, c.edi);  // 0015DF0B push edi
    c.ebp = 0u;  // 0015DF0C xor ebp, ebp
    Push(c, c.ebp);  // 0015DF0E push ebp
    c.ecx = c.esp + 0x14u;  // 0015DF0F lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0015DF18);  // 0015DF13 call 0x0011D5D0
    Push(c, 0x825150u);  // 0015DF18 push 0x825150
    c.ecx = c.esp + 0x38u;  // 0015DF1D lea ecx, [esp+0x38]
    W32(c.esp + 0x74u, c.ebp);  // 0015DF21 mov [esp+0x74], ebp
    CallAt(c, 0x0011EB50, 0x0015DF2A);  // 0015DF25 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 0015DF2A lea eax, [esp+0x14]
    Push(c, c.eax);  // 0015DF2E push eax
    c.ecx = c.esp + 0x7Cu;  // 0015DF2F lea ecx, [esp+0x7C]
    W8(c.esp + 0x74u, uint8_t(0x1u));  // 0015DF33 mov byte ptr [esp+0x74], 0x01
    CallAt(c, 0x00119DE0, 0x0015DF3D);  // 0015DF38 call 0x00119DE0
    Push(c, c.eax);  // 0015DF3D push eax
    c.ecx = c.esp + 0x14u;  // 0015DF3E lea ecx, [esp+0x14]
    W8(c.esp + 0x74u, uint8_t(0x2u));  // 0015DF42 mov byte ptr [esp+0x74], 0x02
    CallAt(c, 0x0011D600, 0x0015DF4C);  // 0015DF47 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0015DF4C lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0015DF50 mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0015DF5A);  // 0015DF55 call 0x0011D640
    Push(c, 0x8250D8u);  // 0015DF5A push 0x8250D8
    c.ecx = c.esp + 0x18u;  // 0015DF5F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0015DF68);  // 0015DF63 call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 0015DF68 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0015DF6C push ecx
    c.ecx = c.esp + 0x7Cu;  // 0015DF6D lea ecx, [esp+0x7C]
    W8(c.esp + 0x74u, uint8_t(0x3u));  // 0015DF71 mov byte ptr [esp+0x74], 0x03
    CallAt(c, 0x00119EF0, 0x0015DF7B);  // 0015DF76 call 0x00119EF0
    Push(c, c.eax);  // 0015DF7B push eax
    c.edx = c.esp + 0x18u;  // 0015DF7C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0015DF80 push edx
    c.eax = c.esp + 0x20u;  // 0015DF81 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0015DF85 push eax
    W8(c.esp + 0x7Cu, uint8_t(0x4u));  // 0015DF86 mov byte ptr [esp+0x7C], 0x04
    CallAt(c, 0x0011E340, 0x0015DF90);  // 0015DF8B call 0x0011E340
    Push(c, 0x8250B4u);  // 0015DF90 push 0x8250B4
    Push(c, c.eax);  // 0015DF95 push eax
    c.ecx = c.esp + 0x44u;  // 0015DF96 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0015DF9A push ecx
    W8(c.esp + 0x88u, uint8_t(0x5u));  // 0015DF9B mov byte ptr [esp+0x88], 0x05
    CallAt(c, 0x0011EEC0, 0x0015DFA8);  // 0015DFA3 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 0015DFA8 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0015DFAB lea ecx, [esp+0x18]
    W8(c.esp + 0x70u, uint8_t(0x9u));  // 0015DFAF mov byte ptr [esp+0x70], 0x09
    CallAt(c, 0x0011D640, 0x0015DFB9);  // 0015DFB4 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0015DFB9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 0015DFBD mov byte ptr [esp+0x70], 0x08
    CallAt(c, 0x0011D640, 0x0015DFC7);  // 0015DFC2 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0015DFC7 lea ecx, [esp+0x14]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0015DFCB mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x0015DFD5);  // 0015DFD0 call 0x0011D640
    c.eax = R32(c.esp + 0x10u);  // 0015DFD5 mov eax, [esp+0x10]
    if (c.eax == 0) {  // 0015DFDB jnz 0x0015E00C
        c.xmm[0] = X86Xmm{};  // 0015DFDD xorps xmm0, xmm0
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0015DFE0 movss [esp+0x44], xmm0
        c.edx = R32(c.esp + 0x44u);  // 0015DFE6 mov edx, [esp+0x44]
        W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0015DFEA movss [esp+0x48], xmm0
        c.eax = R32(c.esp + 0x48u);  // 0015DFF0 mov eax, [esp+0x48]
        W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0015DFF4 movss [esp+0x4C], xmm0
        c.ecx = R32(c.esp + 0x4Cu);  // 0015DFFA mov ecx, [esp+0x4C]
        W32(c.esp + 0x38u, c.edx);  // 0015DFFE mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.eax);  // 0015E002 mov [esp+0x3C], eax
        W32(c.esp + 0x40u, c.ecx);  // 0015E006 mov [esp+0x40], ecx
        goto loc_0015E03E;  // 0015E00A jmp 0x0015E03E
    }
    Push(c, c.ecx);  // 0015E00C push ecx
    c.edx = c.esp + 0x14u;  // 0015E00D lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0015E011 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0015E013 mov [esp+0x24], esp
    Push(c, c.edx);  // 0015E017 push edx
    CallAt(c, 0x0011D5E0, 0x0015E01D);  // 0015E018 call 0x0011D5E0
    c.eax = c.esp + 0x54u;  // 0015E01D lea eax, [esp+0x54]
    Push(c, c.eax);  // 0015E021 push eax
    CallAt(c, 0x0015D510, 0x0015E027);  // 0015E022 call 0x0015D510
    c.ecx = R32(c.eax);  // 0015E027 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0015E029 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0015E02C mov eax, [eax+0x08]
    c.esp = c.esp + 0x8u;  // 0015E02F add esp, 0x08
    W32(c.esp + 0x38u, c.ecx);  // 0015E032 mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 0015E036 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0015E03A mov [esp+0x40], eax
loc_0015E03E:
    c.ecx = c.esp + 0x20u;  // 0015E03E lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0015E042 push ecx
    c.ecx = c.esp + 0x7Cu;  // 0015E043 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0015E04C);  // 0015E047 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 0015E04F lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0015E053 setz bl
    CallAt(c, 0x0011D640, 0x0015E05B);  // 0015E056 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0015E135;  // 0015E05D jnz 0x0015E135
    c.edx = c.esp + 0x20u;  // 0015E063 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0015E067 push edx
    c.ecx = c.esp + 0x7Cu;  // 0015E068 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0015E071);  // 0015E06C call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x20u;  // 0015E074 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0015E078 setnz bl
    CallAt(c, 0x0011D640, 0x0015E080);  // 0015E07B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0015E13B;  // 0015E082 jz 0x0015E13B
    c.eax = c.esp + 0x20u;  // 0015E088 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0015E08C push eax
    c.ecx = c.esp + 0x7Cu;  // 0015E08D lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0015E096);  // 0015E091 call 0x0011A0D0
    Push(c, 0x416FCCu);  // 0015E096 push 0x416FCC
    Push(c, c.eax);  // 0015E09B push eax
    W8(c.esp + 0x78u, uint8_t(0xAu));  // 0015E09C mov byte ptr [esp+0x78], 0x0A
    CallAt(c, 0x0011D7C0, 0x0015E0A6);  // 0015E0A1 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015E0A6 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0015E0A9 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0015E0AD mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0015E0AF mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x0015E0B9);  // 0015E0B4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_0015E135;  // 0015E0BB jnz 0x0015E135
    c.ecx = c.esp + 0x20u;  // 0015E0BD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0015E0C1 push ecx
    c.ecx = c.esp + 0x7Cu;  // 0015E0C2 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0015E0CB);  // 0015E0C6 call 0x0011A0D0
    Push(c, 0x416FC8u);  // 0015E0CB push 0x416FC8
    Push(c, c.eax);  // 0015E0D0 push eax
    W8(c.esp + 0x78u, uint8_t(0xBu));  // 0015E0D1 mov byte ptr [esp+0x78], 0x0B
    CallAt(c, 0x0011D7C0, 0x0015E0DB);  // 0015E0D6 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015E0DB add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0015E0DE lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0015E0E2 mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0015E0E4 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x0015E0EE);  // 0015E0E9 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0015E0F0 jz 0x0015E0FA
        c.ebp = R32(0x8CD404u);  // 0015E0F2 mov ebp, [0x008CD404]
        goto loc_0015E13B;  // 0015E0F8 jmp 0x0015E13B
    }
    c.edx = c.esp + 0x20u;  // 0015E0FA lea edx, [esp+0x20]
    Push(c, c.edx);  // 0015E0FE push edx
    c.ecx = c.esp + 0x7Cu;  // 0015E0FF lea ecx, [esp+0x7C]
    CallAt(c, 0x0011A0D0, 0x0015E108);  // 0015E103 call 0x0011A0D0
    Push(c, 0x416FC4u);  // 0015E108 push 0x416FC4
    Push(c, c.eax);  // 0015E10D push eax
    W8(c.esp + 0x78u, uint8_t(0xCu));  // 0015E10E mov byte ptr [esp+0x78], 0x0C
    CallAt(c, 0x0011D7C0, 0x0015E118);  // 0015E113 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0015E118 add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 0015E11B lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0015E11F mov bl, al
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0015E121 mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x0015E12B);  // 0015E126 call 0x0011D640
    ua = (c.ebx & 0xFF);
    c.ebp = R32(0x8CD410u);  // 0015E12D mov ebp, [0x008CD410]
    if (ua != 0) goto loc_0015E13B;  // 0015E133 jnz 0x0015E13B
loc_0015E135:
    c.ebp = R32(0x8CD3F8u);  // 0015E135 mov ebp, [0x008CD3F8]
loc_0015E13B:
    c.edi = R32(c.esp + 0x78u);  // 0015E13B mov edi, [esp+0x78]
    Push(c, c.edi);  // 0015E13F push edi
    CallAt(c, R32(0x922564u), 0x0015E146);  // 0015E140 call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0015E146 add esp, 0x04
    c.eax = c.esp + 0x2Cu;  // 0015E149 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0015E14D push eax
    c.ecx = c.esp + 0x7Cu;  // 0015E14E lea ecx, [esp+0x7C]
    CallAt(c, 0x00119EF0, 0x0015E157);  // 0015E152 call 0x00119EF0
    c.ecx = c.esp + 0x28u;  // 0015E157 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0015E15B push ecx
    c.ecx = c.esp + 0x7Cu;  // 0015E15C lea ecx, [esp+0x7C]
    W8(c.esp + 0x74u, uint8_t(0xDu));  // 0015E160 mov byte ptr [esp+0x74], 0x0D
    CallAt(c, 0x00119E50, 0x0015E16A);  // 0015E165 call 0x00119E50
    Push(c, c.edi);  // 0015E16A push edi
    W8(c.esp + 0x74u, uint8_t(0xEu));  // 0015E16B mov byte ptr [esp+0x74], 0x0E
    CallAt(c, 0x0011DB20, 0x0015E175);  // 0015E170 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0015E175 add esp, 0x04
    if (c.eax == 0) {  // 0015E17A jnz 0x0015E181
        c.eax = 0x922E94u;  // 0015E17C mov eax, 0x922E94
    }
    Push(c, 0x2A11980Eu);  // 0015E181 push 0x2A11980E
    c.ecx = c.eax;  // 0015E186 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0015E18D);  // 0015E188 call 0x00458DA0
    Push(c, c.eax);  // 0015E18D push eax
    c.ecx = c.esp + 0x28u;  // 0015E18E lea ecx, [esp+0x28]
    CallAt(c, 0x0011D5E0, 0x0015E197);  // 0015E192 call 0x0011D5E0
    c.edx = c.esp + 0x20u;  // 0015E197 lea edx, [esp+0x20]
    SetLow8(c.ebx, 0xFu);  // 0015E19B mov bl, 0x0F
    Push(c, c.edx);  // 0015E19D push edx
    c.ecx = c.esp + 0x7Cu;  // 0015E19E lea ecx, [esp+0x7C]
    W8(c.esp + 0x74u, uint8_t((c.ebx & 0xFF)));  // 0015E1A2 mov byte ptr [esp+0x74], bl
    CallAt(c, 0x00119E50, 0x0015E1AB);  // 0015E1A6 call 0x00119E50
    Push(c, 0x0u);  // 0015E1AB push 0x00
    Push(c, 0x0u);  // 0015E1AD push 0x00
    Push(c, 0x0u);  // 0015E1AF push 0x00
    Push(c, 0xD786B4Cu);  // 0015E1B1 push 0xD786B4C
    Push(c, c.eax);  // 0015E1B6 push eax
    W8(c.esp + 0x84u, uint8_t(0x10u));  // 0015E1B7 mov byte ptr [esp+0x84], 0x10
    CallAt(c, R32(0x9221C4u), 0x0015E1C5);  // 0015E1BF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0015E1C5 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 0015E1C8 lea ecx, [esp+0x20]
    c.esi = c.eax;  // 0015E1CC mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0015E1CE mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0015E1D7);  // 0015E1D2 call 0x0011D640
    Push(c, c.esi);  // 0015E1D7 push esi
    CallAt(c, R32(0x922568u), 0x0015E1DE);  // 0015E1D8 call [0x00922568]
    c.esp = c.esp + 0x4u;  // 0015E1DE add esp, 0x04
    Push(c, 0x83AB88u);  // 0015E1E1 push 0x83AB88
    c.ecx = c.esp + 0x7Cu;  // 0015E1E6 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x0015E1EF);  // 0015E1EA call 0x0011EB50
    c.eax = c.esp + 0x5Cu;  // 0015E1EF lea eax, [esp+0x5C]
    Push(c, c.edi);  // 0015E1F3 push edi
    Push(c, c.eax);  // 0015E1F4 push eax
    W8(c.esp + 0x78u, uint8_t(0x11u));  // 0015E1F5 mov byte ptr [esp+0x78], 0x11
    CallAt(c, R32(0x922B20u), 0x0015E200);  // 0015E1FA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015E200 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0015E202 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0015E205 mov eax, [eax+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 0015E208 mov [esp+0x4C], ecx
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0015E20C movss xmm2, dword ptr [esp+0x4C]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x40u));  // 0015E212 addss xmm2, [esp+0x40]
    W32(c.esp + 0x50u, c.edx);  // 0015E218 mov [esp+0x50], edx
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0015E21C movss xmm1, dword ptr [esp+0x50]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x44u));  // 0015E222 addss xmm1, [esp+0x44]
    Push(c, 0x0u);  // 0015E228 push 0x00
    c.ecx = c.esp + 0x5Cu;  // 0015E22A lea ecx, [esp+0x5C]
    W32(c.esp + 0x58u, c.eax);  // 0015E22E mov [esp+0x58], eax
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0015E232 movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x4Cu));  // 0015E238 addss xmm0, [esp+0x4C]
    Push(c, c.ecx);  // 0015E23E push ecx
    c.edx = c.esp + 0x88u;  // 0015E23F lea edx, [esp+0x88]
    Push(c, c.edx);  // 0015E246 push edx
    W32(c.esp + 0x64u, c.xmm[2].u[0]);  // 0015E247 movss [esp+0x64], xmm2
    W32(c.esp + 0x68u, c.xmm[1].u[0]);  // 0015E24D movss [esp+0x68], xmm1
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0015E253 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x9222F0u), 0x0015E25F);  // 0015E259 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0015E25F add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 0015E262 lea ecx, [esp+0x78]
    c.esi = c.eax;  // 0015E266 mov esi, eax
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0015E268 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0015E271);  // 0015E26C call 0x0011D640
    Push(c, 0x8250A0u);  // 0015E271 push 0x8250A0
    c.ecx = c.esp + 0x7Cu;  // 0015E276 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x0015E27F);  // 0015E27A call 0x0011EB50
    Push(c, 0x0u);  // 0015E27F push 0x00
    Push(c, 0x0u);  // 0015E281 push 0x00
    Push(c, 0x0u);  // 0015E283 push 0x00
    c.eax = c.esp + 0x84u;  // 0015E285 lea eax, [esp+0x84]
    Push(c, c.eax);  // 0015E28C push eax
    Push(c, c.esi);  // 0015E28D push esi
    W8(c.esp + 0x84u, uint8_t(0x12u));  // 0015E28E mov byte ptr [esp+0x84], 0x12
    CallAt(c, R32(0x9221DCu), 0x0015E29C);  // 0015E296 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0015E29C add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 0015E29F lea ecx, [esp+0x78]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0015E2A3 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0015E2AC);  // 0015E2A7 call 0x0011D640
    Push(c, 0x825090u);  // 0015E2AC push 0x825090
    c.ecx = c.esp + 0x7Cu;  // 0015E2B1 lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x0015E2BA);  // 0015E2B5 call 0x0011EB50
    Push(c, 0x0u);  // 0015E2BA push 0x00
    Push(c, 0x0u);  // 0015E2BC push 0x00
    Push(c, 0x0u);  // 0015E2BE push 0x00
    c.ecx = c.esp + 0x84u;  // 0015E2C0 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 0015E2C7 push ecx
    Push(c, c.esi);  // 0015E2C8 push esi
    W8(c.esp + 0x84u, uint8_t(0x13u));  // 0015E2C9 mov byte ptr [esp+0x84], 0x13
    CallAt(c, R32(0x9221DCu), 0x0015E2D7);  // 0015E2D1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0015E2D7 add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 0015E2DA lea ecx, [esp+0x78]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0015E2DE mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0015E2E7);  // 0015E2E2 call 0x0011D640
    Push(c, 0x825080u);  // 0015E2E7 push 0x825080
    c.ecx = c.esp + 0x7Cu;  // 0015E2EC lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x0015E2F5);  // 0015E2F0 call 0x0011EB50
    Push(c, 0x0u);  // 0015E2F5 push 0x00
    Push(c, 0x0u);  // 0015E2F7 push 0x00
    Push(c, 0x0u);  // 0015E2F9 push 0x00
    c.edx = c.esp + 0x84u;  // 0015E2FB lea edx, [esp+0x84]
    Push(c, c.edx);  // 0015E302 push edx
    Push(c, c.esi);  // 0015E303 push esi
    W8(c.esp + 0x84u, uint8_t(0x14u));  // 0015E304 mov byte ptr [esp+0x84], 0x14
    CallAt(c, R32(0x9221DCu), 0x0015E312);  // 0015E30C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0015E312 add esp, 0x14
    c.ecx = c.esp + 0x78u;  // 0015E315 lea ecx, [esp+0x78]
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0015E319 mov byte ptr [esp+0x70], bl
    CallAt(c, 0x0011D640, 0x0015E322);  // 0015E31D call 0x0011D640
    c.eax = c.esp + 0x5Cu;  // 0015E322 lea eax, [esp+0x5C]
    Push(c, c.edi);  // 0015E326 push edi
    Push(c, c.eax);  // 0015E327 push eax
    CallAt(c, R32(0x922BA0u), 0x0015E32E);  // 0015E328 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0015E32E mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0015E330 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015E334 mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0015E337 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0015E33B mov eax, [eax+0x08]
    c.ecx = c.esp + 0x40u;  // 0015E33E lea ecx, [esp+0x40]
    Push(c, c.edi);  // 0015E342 push edi
    Push(c, c.ecx);  // 0015E343 push ecx
    W32(c.esp + 0x68u, c.eax);  // 0015E344 mov [esp+0x68], eax
    CallAt(c, R32(0x922B20u), 0x0015E34E);  // 0015E348 call [0x00922B20]
    c.edx = R32(c.eax);  // 0015E34E mov edx, [eax]
    W32(c.esp + 0x54u, c.edx);  // 0015E350 mov [esp+0x54], edx
    c.ecx = R32(c.eax + 0x4u);  // 0015E354 mov ecx, [eax+0x04]
    W32(c.esp + 0x58u, c.ecx);  // 0015E357 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x8u);  // 0015E35B mov edx, [eax+0x08]
    Push(c, c.ebp);  // 0015E35E push ebp
    c.eax = c.esp + 0x64u;  // 0015E35F lea eax, [esp+0x64]
    Push(c, c.eax);  // 0015E363 push eax
    c.ecx = c.esp + 0x5Cu;  // 0015E364 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0015E368 push ecx
    Push(c, 0xCE00786Eu);  // 0015E369 push 0xCE00786E
    Push(c, c.edi);  // 0015E36E push edi
    W32(c.esp + 0x70u, c.edx);  // 0015E36F mov [esp+0x70], edx
    CallAt(c, R32(0x9224C0u), 0x0015E379);  // 0015E373 call [0x009224C0]
    Push(c, 0x3F800000u);  // 0015E379 push 0x3F800000
    Push(c, 0x3F000000u);  // 0015E37E push 0x3F000000
    CallAt(c, R32(0x922238u), 0x0015E389);  // 0015E383 call [0x00922238]
    FstpF(c, c.esp + 0x28u);  // 0015E389 fstp [esp+0x28]
    c.esp = c.esp + 0x28u;  // 0015E38D add esp, 0x28
    CallAt(c, 0x0011E4F0, 0x0015E395);  // 0015E390 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015E395 add esp, 0x04
    Push(c, 0x825070u);  // 0015E398 push 0x825070
    c.ecx = c.esp + 0x7Cu;  // 0015E39D lea ecx, [esp+0x7C]
    CallAt(c, 0x0011EB50, 0x0015E3A6);  // 0015E3A1 call 0x0011EB50
    Push(c, 0x0u);  // 0015E3A6 push 0x00
    Push(c, 0x0u);  // 0015E3A8 push 0x00
    Push(c, 0x0u);  // 0015E3AA push 0x00
    c.edx = c.esp + 0x84u;  // 0015E3AC lea edx, [esp+0x84]
    Push(c, c.edx);  // 0015E3B3 push edx
    Push(c, c.esi);  // 0015E3B4 push esi
    W8(c.esp + 0x84u, uint8_t(0x15u));  // 0015E3B5 mov byte ptr [esp+0x84], 0x15
    CallAt(c, R32(0x9221DCu), 0x0015E3C3);  // 0015E3BD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0015E3C3 add esp, 0x14
    W8(c.esp + 0x70u, uint8_t((c.ebx & 0xFF)));  // 0015E3C6 mov byte ptr [esp+0x70], bl
    c.ecx = c.esp + 0x78u;  // 0015E3CA lea ecx, [esp+0x78]
    CallAt(c, 0x0011D640, 0x0015E3D3);  // 0015E3CE call 0x0011D640
    Push(c, c.esi);  // 0015E3D3 push esi
    CallAt(c, R32(0x922540u), 0x0015E3DA);  // 0015E3D4 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0015E3DA add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0015E3DD lea ecx, [esp+0x24]
    W8(c.esp + 0x70u, uint8_t(0xEu));  // 0015E3E1 mov byte ptr [esp+0x70], 0x0E
    CallAt(c, 0x0011D640, 0x0015E3EB);  // 0015E3E6 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 0015E3EB lea ecx, [esp+0x28]
    W8(c.esp + 0x70u, uint8_t(0xDu));  // 0015E3EF mov byte ptr [esp+0x70], 0x0D
    CallAt(c, 0x0011D640, 0x0015E3F9);  // 0015E3F4 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0015E3F9 lea ecx, [esp+0x2C]
    W8(c.esp + 0x70u, uint8_t(0x7u));  // 0015E3FD mov byte ptr [esp+0x70], 0x07
    CallAt(c, 0x0011D640, 0x0015E407);  // 0015E402 call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0015E407 lea ecx, [esp+0x30]
    W8(c.esp + 0x70u, uint8_t(0x1u));  // 0015E40B mov byte ptr [esp+0x70], 0x01
    CallAt(c, 0x0011D640, 0x0015E415);  // 0015E410 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 0015E415 lea ecx, [esp+0x34]
    W8(c.esp + 0x70u, uint8_t(0x0u));  // 0015E419 mov byte ptr [esp+0x70], 0x00
    CallAt(c, 0x0011D640, 0x0015E423);  // 0015E41E call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0015E423 lea ecx, [esp+0x10]
    W32(c.esp + 0x70u, 0xFFFFFFFFu);  // 0015E427 mov dword ptr [esp+0x70], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015E434);  // 0015E42F call 0x0011D640
    c.ecx = R32(c.esp + 0x68u);  // 0015E434 mov ecx, [esp+0x68]
    c.edi = Pop(c);  // 0015E438 pop edi
    c.esi = Pop(c);  // 0015E439 pop esi
    c.ebp = Pop(c);  // 0015E43A pop ebp
    W32(c.fs_base, c.ecx);  // 0015E43B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0015E442 pop ebx
    c.esp = c.esp + 0x64u;  // 0015E443 add esp, 0x64
    return Ret(c);  // 0015E446 ret
}

// BroScr_TankShellReadyHud_2 (0015EED0): (a tank, the player, its settings) the shell icon of a tank's gun: a hud element with gfx/hud/hud@fire_ready_shell.tga shown while the player is on the turret, its fade threads started when the gun is loaded or fired, and hidden with the notify "player not on turret" when the player leaves
void BroScr_TankShellReadyHud_2(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 0015EED0 push ebp
    c.ebp = c.esp;  // 0015EED1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF8u;  // 0015EED3 and esp, 0xFFFFFFF8
    Push(c, 0xFFFFFFFFu);  // 0015EED6 push 0xFFFFFFFF
    Push(c, 0x36DDCBu);  // 0015EED8 push 0x36DDCB
    c.eax = R32(c.fs_base);  // 0015EEDD mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015EEE3 push eax
    W32(c.fs_base, c.esp);  // 0015EEE4 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 0015EEEB sub esp, 0x38
    Push(c, c.ebx);  // 0015EEEE push ebx
    Push(c, c.esi);  // 0015EEEF push esi
    Push(c, c.edi);  // 0015EEF0 push edi
    c.edi = R32(c.ebp + 0x8u);  // 0015EEF1 mov edi, [ebp+0x08]
    Push(c, 0x831F60u);  // 0015EEF4 push 0x831F60
    Push(c, c.ecx);  // 0015EEF9 push ecx
    c.eax = c.esp;  // 0015EEFA mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0015EEFC mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 0015EF00 mov [eax], edi
    CallAt(c, 0x0011D930, 0x0015EF07);  // 0015EF02 call 0x0011D930
    c.eax = c.esp + 0x1Cu;  // 0015EF07 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0015EF0B push eax
    CallAt(c, R32(0x92248Cu), 0x0015EF12);  // 0015EF0C call [0x0092248C]
    c.eax = R32(c.eax);  // 0015EF12 mov eax, [eax]
    c.ecx = R32(0x922EE0u);  // 0015EF14 mov ecx, [0x00922EE0]
    W32(c.ecx + 0x80Cu, c.eax);  // 0015EF1A mov [ecx+0x80C], eax
    c.edx = R32(0x922EE0u);  // 0015EF20 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x80Cu);  // 0015EF26 mov eax, [edx+0x80C]
    Push(c, 0x1u);  // 0015EF2C push 0x01
    Push(c, c.eax);  // 0015EF2E push eax
    CallAt(c, R32(0x922A58u), 0x0015EF35);  // 0015EF2F call [0x00922A58]
    c.ecx = R32(0x922EE0u);  // 0015EF35 mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x80Cu);  // 0015EF3B mov edx, [ecx+0x80C]
    Push(c, 0x1u);  // 0015EF41 push 0x01
    Push(c, c.edx);  // 0015EF43 push edx
    CallAt(c, R32(0x922A60u), 0x0015EF4A);  // 0015EF44 call [0x00922A60]
    c.eax = R32(0x922EE0u);  // 0015EF4A mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x80Cu);  // 0015EF4F mov ecx, [eax+0x80C]
    Push(c, 0x24Eu);  // 0015EF55 push 0x24E
    Push(c, c.ecx);  // 0015EF5A push ecx
    CallAt(c, R32(0x922A48u), 0x0015EF61);  // 0015EF5B call [0x00922A48]
    c.edx = R32(0x922EE0u);  // 0015EF61 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x80Cu);  // 0015EF67 mov eax, [edx+0x80C]
    Push(c, 0x1A4u);  // 0015EF6D push 0x1A4
    Push(c, c.eax);  // 0015EF72 push eax
    CallAt(c, R32(0x922A50u), 0x0015EF79);  // 0015EF73 call [0x00922A50]
    c.esp = c.esp + 0x2Cu;  // 0015EF79 add esp, 0x2C
    Push(c, 0x824F38u);  // 0015EF7C push 0x824F38
    c.ecx = c.esp + 0x10u;  // 0015EF81 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0015EF8A);  // 0015EF85 call 0x0011EB50
    c.eax = R32(0x922EE0u);  // 0015EF8A mov eax, [0x00922EE0]
    Push(c, 0x40u);  // 0015EF8F push 0x40
    Push(c, 0x40u);  // 0015EF91 push 0x40
    c.ecx = c.esp + 0x14u;  // 0015EF93 lea ecx, [esp+0x14]
    c.eax = c.eax + 0x80Cu;  // 0015EF97 add eax, 0x80C
    Push(c, c.ecx);  // 0015EF9C push ecx
    c.esi = 0u;  // 0015EF9D xor esi, esi
    Push(c, c.eax);  // 0015EF9F push eax
    W32(c.esp + 0x5Cu, c.esi);  // 0015EFA0 mov [esp+0x5C], esi
    CallAt(c, R32(0x9228ECu), 0x0015EFAA);  // 0015EFA4 call [0x009228EC]
    c.esp = c.esp + 0x10u;  // 0015EFAA add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0015EFAD lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0015EFB1 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0015EFBE);  // 0015EFB9 call 0x0011D640
    c.edx = R32(0x922EE0u);  // 0015EFBE mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x80Cu);  // 0015EFC4 mov eax, [edx+0x80C]
    Push(c, c.esi);  // 0015EFCA push esi
    Push(c, c.eax);  // 0015EFCB push eax
    CallAt(c, R32(0x922A78u), 0x0015EFD2);  // 0015EFCC call [0x00922A78]
    c.ecx = R32(0x922EE0u);  // 0015EFD2 mov ecx, [0x00922EE0]
    W32(c.ecx + 0x3B0u, c.esi);  // 0015EFD8 mov [ecx+0x3B0], esi
    c.eax = R32(0x922EE0u);  // 0015EFDE mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x204u);  // 0015EFE3 mov ecx, [eax+0x204]
    c.ecx = c.ecx & 0xFFFFFFFEu;  // 0015EFE9 and ecx, 0xFFFFFFFE
    Push(c, 0xCu);  // 0015EFEC push 0x0C
    W32(c.eax + 0x204u, c.ecx);  // 0015EFEE mov [eax+0x204], ecx
    CallAt(c, R32(0x922928u), 0x0015EFFA);  // 0015EFF4 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0015EFFA add esp, 0x0C
    if (c.eax != c.esi) {  // 0015EFFF jz 0x0015F013
        W32(c.eax, 0x7F5BA0u);  // 0015F001 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x15B8D0u);  // 0015F007 mov dword ptr [eax+0x04], 0x15B8D0
        W32(c.eax + 0x8u, c.edi);  // 0015F00E mov [eax+0x08], edi
        goto loc_0015F015;  // 0015F011 jmp 0x0015F015
    }
    c.eax = 0u;  // 0015F013 xor eax, eax
loc_0015F015:
    Push(c, c.esi);  // 0015F015 push esi
    Push(c, c.eax);  // 0015F016 push eax
    Push(c, c.edi);  // 0015F017 push edi
    Push(c, c.esi);  // 0015F018 push esi
    Push(c, c.esi);  // 0015F019 push esi
    Push(c, c.esi);  // 0015F01A push esi
    CallAt(c, R32(0x92216Cu), 0x0015F021);  // 0015F01B call [0x0092216C]
    c.ebx = R32(c.ebp + 0xCu);  // 0015F021 mov ebx, [ebp+0x0C]
    Push(c, c.ebx);  // 0015F024 push ebx
    CallAt(c, R32(0x922214u), 0x0015F02B);  // 0015F025 call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 0015F02B add esp, 0x1C
    if (c.eax == 0) goto loc_0015F1F7;  // 0015F030 jz 0x0015F1F7
    c.edx = R32(c.ebp + 0x10u);  // 0015F036 mov edx, [ebp+0x10]
    Push(c, c.edx);  // 0015F039 push edx
    CallAt(c, R32(0x922214u), 0x0015F040);  // 0015F03A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015F040 add esp, 0x04
    if (c.eax == 0) goto loc_0015F1F7;  // 0015F045 jz 0x0015F1F7
    goto loc_0015F050;  // 0015F04B jmp 0x0015F050
loc_0015F050:
    Push(c, c.ebx);  // 0015F050 push ebx
    CallAt(c, R32(0x9228A8u), 0x0015F057);  // 0015F051 call [0x009228A8]
    c.esi = c.eax;  // 0015F057 mov esi, eax
    c.eax = R32(c.ebp + 0x10u);  // 0015F059 mov eax, [ebp+0x10]
    Push(c, c.eax);  // 0015F05C push eax
    CallAt(c, R32(0x9228A8u), 0x0015F063);  // 0015F05D call [0x009228A8]
    Push(c, c.esi);  // 0015F063 push esi
    c.edi = c.eax;  // 0015F064 mov edi, eax
    CallAt(c, R32(0x922214u), 0x0015F06C);  // 0015F066 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0015F06C add esp, 0x0C
    if (c.eax != 0) goto loc_0015F10B;  // 0015F071 jnz 0x0015F10B
    Push(c, c.edi);  // 0015F077 push edi
    CallAt(c, R32(0x922214u), 0x0015F07E);  // 0015F078 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0015F07E add esp, 0x04
    if (c.eax != 0) goto loc_0015F10B;  // 0015F083 jnz 0x0015F10B
    c.ecx = R32(0x922EE0u);  // 0015F089 mov ecx, [0x00922EE0]
    c.esi = 0u;  // 0015F08F xor esi, esi
    W32(c.ecx + 0x3B0u, c.esi);  // 0015F091 mov [ecx+0x3B0], esi
    c.edx = R32(0x922EE0u);  // 0015F097 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x80Cu);  // 0015F09D mov eax, [edx+0x80C]
    Push(c, c.esi);  // 0015F0A3 push esi
    Push(c, c.eax);  // 0015F0A4 push eax
    CallAt(c, R32(0x922A78u), 0x0015F0AB);  // 0015F0A5 call [0x00922A78]
    c.eax = R32(0x922EE0u);  // 0015F0AB mov eax, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015F0B0 add esp, 0x08
    if (c.eax != c.esi) {  // 0015F0B5 jz 0x0015F0BA
        c.esi = c.eax + 0x4u;  // 0015F0B7 lea esi, [eax+0x04]
    }
    c.ecx = c.esp + 0x14u;  // 0015F0BA lea ecx, [esp+0x14]
    Push(c, 0x824F20u);  // 0015F0BE push 0x824F20
    Push(c, c.ecx);  // 0015F0C3 push ecx
    CallAt(c, 0x0011D890, 0x0015F0C9);  // 0015F0C4 call 0x0011D890
    c.eax = R32(c.eax);  // 0015F0C9 mov eax, [eax]
    c.edx = R32(c.esi);  // 0015F0CB mov edx, [esi]
    Push(c, c.eax);  // 0015F0CD push eax
    Push(c, c.edx);  // 0015F0CE push edx
    CallAt(c, R32(0x9221A4u), 0x0015F0D5);  // 0015F0CF call [0x009221A4]
    c.ecx = R32(0x922EE0u);  // 0015F0D5 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0015F0DB add esp, 0x10
    c.eax = c.esp + 0x10u;  // 0015F0DE lea eax, [esp+0x10]
    Push(c, c.eax);  // 0015F0E2 push eax
    c.ecx = c.ecx + 0x32Cu;  // 0015F0E3 add ecx, 0x32C
    W32(c.esp + 0x14u, 0xA26502A4u);  // 0015F0E9 mov dword ptr [esp+0x14], 0xA26502A4
    CallAt(c, 0x004611E0, 0x0015F0F6);  // 0015F0F1 call 0x004611E0
    Push(c, 0x3EB33333u);  // 0015F0F6 push 0x3EB33333
    W8(c.eax, uint8_t(0x0u));  // 0015F0FB mov byte ptr [eax], 0x00
    CallAt(c, 0x0011E4F0, 0x0015F103);  // 0015F0FE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015F103 add esp, 0x04
    goto loc_0015F050;  // 0015F106 jmp 0x0015F050
loc_0015F10B:
    c.ecx = R32(0x922EE0u);  // 0015F10B mov ecx, [0x00922EE0]
    W32(c.ecx + 0x3B0u, 0x1u);  // 0015F111 mov dword ptr [ecx+0x3B0], 0x01
    c.esi = R32(0x922EE0u);  // 0015F11B mov esi, [0x00922EE0]
    c.edx = c.esp + 0x10u;  // 0015F121 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0015F125 push edx
    c.eax = c.esp + 0x10u;  // 0015F126 lea eax, [esp+0x10]
    c.esi = c.esi + 0x32Cu;  // 0015F12A add esi, 0x32C
    c.edi = 0xA26502A4u;  // 0015F130 mov edi, 0xA26502A4
    Push(c, c.eax);  // 0015F135 push eax
    c.ecx = c.esi;  // 0015F136 mov ecx, esi
    W32(c.esp + 0x18u, c.edi);  // 0015F138 mov [esp+0x18], edi
    CallAt(c, 0x0045E6D0, 0x0015F141);  // 0015F13C call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0015F141 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0015F148 jnz 0x0015F16F
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0015F14A mov cl, byte ptr [0x00922ED0]
        c.edx = c.esp + 0x18u;  // 0015F150 lea edx, [esp+0x18]
        Push(c, c.edx);  // 0015F154 push edx
        c.eax = c.esp + 0x2Cu;  // 0015F155 lea eax, [esp+0x2C]
        W8(c.esp + 0x20u, uint8_t((c.ecx & 0xFF)));  // 0015F159 mov byte ptr [esp+0x20], cl
        Push(c, c.eax);  // 0015F15D push eax
        c.ecx = c.esi;  // 0015F15E mov ecx, esi
        W32(c.esp + 0x20u, c.edi);  // 0015F160 mov [esp+0x20], edi
        CallAt(c, 0x004608A0, 0x0015F169);  // 0015F164 call 0x004608A0
        c.eax = R32(c.eax);  // 0015F169 mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0015F16B mov [esp+0x0C], eax
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xCu)));  // 0015F16F mov cl, byte ptr [eax+0x0C]
    if ((c.ecx & 0xFF) != 0) goto loc_0015F1E5;  // 0015F174 jnz 0x0015F1E5
    Push(c, 0xCu);  // 0015F176 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015F17E);  // 0015F178 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0015F17E add esp, 0x04
    if (c.eax != 0) {  // 0015F183 jz 0x0015F197
        W32(c.eax, 0x7F5BA0u);  // 0015F185 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x15B7E0u);  // 0015F18B mov dword ptr [eax+0x04], 0x15B7E0
        W32(c.eax + 0x8u, c.ebx);  // 0015F192 mov [eax+0x08], ebx
        goto loc_0015F199;  // 0015F195 jmp 0x0015F199
    }
    c.eax = 0u;  // 0015F197 xor eax, eax
loc_0015F199:
    Push(c, 0x0u);  // 0015F199 push 0x00
    Push(c, c.eax);  // 0015F19B push eax
    Push(c, c.ebx);  // 0015F19C push ebx
    Push(c, 0x0u);  // 0015F19D push 0x00
    Push(c, 0x0u);  // 0015F19F push 0x00
    Push(c, 0x0u);  // 0015F1A1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0015F1A9);  // 0015F1A3 call [0x0092216C]
    Push(c, 0xCu);  // 0015F1A9 push 0x0C
    CallAt(c, R32(0x922928u), 0x0015F1B1);  // 0015F1AB call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0015F1B1 add esp, 0x1C
    if (c.eax != 0) {  // 0015F1B6 jz 0x0015F1CD
        c.ecx = R32(c.ebp + 0x10u);  // 0015F1B8 mov ecx, [ebp+0x10]
        W32(c.eax, 0x7F5BA0u);  // 0015F1BB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x15B7E0u);  // 0015F1C1 mov dword ptr [eax+0x04], 0x15B7E0
        W32(c.eax + 0x8u, c.ecx);  // 0015F1C8 mov [eax+0x08], ecx
        goto loc_0015F1CF;  // 0015F1CB jmp 0x0015F1CF
    }
    c.eax = 0u;  // 0015F1CD xor eax, eax
loc_0015F1CF:
    c.edx = R32(c.ebp + 0x10u);  // 0015F1CF mov edx, [ebp+0x10]
    Push(c, 0x0u);  // 0015F1D2 push 0x00
    Push(c, c.eax);  // 0015F1D4 push eax
    Push(c, c.edx);  // 0015F1D5 push edx
    Push(c, 0x0u);  // 0015F1D6 push 0x00
    Push(c, 0x0u);  // 0015F1D8 push 0x00
    Push(c, 0x0u);  // 0015F1DA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0015F1E2);  // 0015F1DC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0015F1E2 add esp, 0x18
loc_0015F1E5:
    Push(c, 0x3EB33333u);  // 0015F1E5 push 0x3EB33333
    CallAt(c, 0x0011E4F0, 0x0015F1EF);  // 0015F1EA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015F1EF add esp, 0x04
    goto loc_0015F050;  // 0015F1F2 jmp 0x0015F050
loc_0015F1F7:
    Push(c, c.edi);  // 0015F1F7 push edi
    CallAt(c, R32(0x9228A8u), 0x0015F1FE);  // 0015F1F8 call [0x009228A8]
    Push(c, c.eax);  // 0015F1FE push eax
    CallAt(c, R32(0x922214u), 0x0015F205);  // 0015F1FF call [0x00922214]
    c.esp = c.esp + 0x8u;  // 0015F205 add esp, 0x08
    ua = c.eax;
    c.eax = R32(0x922EE0u);  // 0015F20A mov eax, [0x00922EE0]
    if (ua == 0) goto loc_0015F2C7;  // 0015F20F jz 0x0015F2C7
    W32(c.eax + 0x3B0u, 0x1u);  // 0015F215 mov dword ptr [eax+0x3B0], 0x01
    c.esi = R32(0x922EE0u);  // 0015F21F mov esi, [0x00922EE0]
    c.ecx = c.esp + 0x14u;  // 0015F225 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0015F229 push ecx
    c.edx = c.esp + 0x10u;  // 0015F22A lea edx, [esp+0x10]
    c.esi = c.esi + 0x32Cu;  // 0015F22E add esi, 0x32C
    c.ebx = 0xA26502A4u;  // 0015F234 mov ebx, 0xA26502A4
    Push(c, c.edx);  // 0015F239 push edx
    c.ecx = c.esi;  // 0015F23A mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 0015F23C mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x0015F245);  // 0015F240 call 0x0045E6D0
    c.eax = R32(c.esp + 0xCu);  // 0015F245 mov eax, [esp+0x0C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0015F24C jnz 0x0015F272
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0015F24E mov al, byte ptr [0x00922ED0]
        c.ecx = c.esp + 0x20u;  // 0015F253 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0015F257 push ecx
        c.edx = c.esp + 0x34u;  // 0015F258 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0015F25C push edx
        c.ecx = c.esi;  // 0015F25D mov ecx, esi
        W32(c.esp + 0x28u, c.ebx);  // 0015F25F mov [esp+0x28], ebx
        W8(c.esp + 0x2Cu, uint8_t((c.eax & 0xFF)));  // 0015F263 mov byte ptr [esp+0x2C], al
        CallAt(c, 0x004608A0, 0x0015F26C);  // 0015F267 call 0x004608A0
        c.eax = R32(c.eax);  // 0015F26C mov eax, [eax]
        W32(c.esp + 0xCu, c.eax);  // 0015F26E mov [esp+0x0C], eax
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xCu)));  // 0015F272 mov cl, byte ptr [eax+0x0C]
    if ((c.ecx & 0xFF) != 0) goto loc_0015F366;  // 0015F277 jnz 0x0015F366
    Push(c, 0xCu);  // 0015F27D push 0x0C
    CallAt(c, R32(0x922928u), 0x0015F285);  // 0015F27F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0015F285 add esp, 0x04
    if (c.eax != 0) {  // 0015F28A jz 0x0015F29E
        W32(c.eax, 0x7F5BA0u);  // 0015F28C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x15B7E0u);  // 0015F292 mov dword ptr [eax+0x04], 0x15B7E0
        W32(c.eax + 0x8u, c.edi);  // 0015F299 mov [eax+0x08], edi
        goto loc_0015F2A0;  // 0015F29C jmp 0x0015F2A0
    }
    c.eax = 0u;  // 0015F29E xor eax, eax
loc_0015F2A0:
    Push(c, 0x0u);  // 0015F2A0 push 0x00
    Push(c, c.eax);  // 0015F2A2 push eax
    Push(c, c.edi);  // 0015F2A3 push edi
    Push(c, 0x0u);  // 0015F2A4 push 0x00
    Push(c, 0x0u);  // 0015F2A6 push 0x00
    Push(c, 0x0u);  // 0015F2A8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0015F2B0);  // 0015F2AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0015F2B0 add esp, 0x18
    Push(c, 0x3E19999Au);  // 0015F2B3 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0015F2BD);  // 0015F2B8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015F2BD add esp, 0x04
    c.esi = 0u;  // 0015F2C0 xor esi, esi
    goto loc_0015F1F7;  // 0015F2C2 jmp 0x0015F1F7
loc_0015F2C7:
    W32(c.eax + 0x3B0u, c.esi);  // 0015F2C7 mov [eax+0x3B0], esi
    c.ecx = R32(0x922EE0u);  // 0015F2CD mov ecx, [0x00922EE0]
    c.edx = R32(c.ecx + 0x80Cu);  // 0015F2D3 mov edx, [ecx+0x80C]
    Push(c, c.esi);  // 0015F2D9 push esi
    Push(c, c.edx);  // 0015F2DA push edx
    CallAt(c, R32(0x922A78u), 0x0015F2E1);  // 0015F2DB call [0x00922A78]
    c.eax = R32(0x922EE0u);  // 0015F2E1 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0015F2E6 add esp, 0x08
    if (c.eax != c.esi) {  // 0015F2EB jz 0x0015F2F0
        c.esi = c.eax + 0x4u;  // 0015F2ED lea esi, [eax+0x04]
    }
    c.eax = c.esp + 0x18u;  // 0015F2F0 lea eax, [esp+0x18]
    Push(c, 0x824F20u);  // 0015F2F4 push 0x824F20
    Push(c, c.eax);  // 0015F2F9 push eax
    CallAt(c, 0x0011D890, 0x0015F2FF);  // 0015F2FA call 0x0011D890
    c.eax = R32(c.eax);  // 0015F2FF mov eax, [eax]
    c.ecx = R32(c.esi);  // 0015F301 mov ecx, [esi]
    Push(c, c.eax);  // 0015F303 push eax
    Push(c, c.ecx);  // 0015F304 push ecx
    CallAt(c, R32(0x9221A4u), 0x0015F30B);  // 0015F305 call [0x009221A4]
    c.esi = R32(0x922EE0u);  // 0015F30B mov esi, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0015F311 add esp, 0x10
    c.edx = c.esp + 0x14u;  // 0015F314 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0015F318 push edx
    c.eax = c.esp + 0x14u;  // 0015F319 lea eax, [esp+0x14]
    c.esi = c.esi + 0x32Cu;  // 0015F31D add esi, 0x32C
    c.ebx = 0xA26502A4u;  // 0015F323 mov ebx, 0xA26502A4
    Push(c, c.eax);  // 0015F328 push eax
    c.ecx = c.esi;  // 0015F329 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 0015F32B mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x0015F334);  // 0015F32F call 0x0045E6D0
    c.eax = R32(c.esp + 0x10u);  // 0015F334 mov eax, [esp+0x10]
    if (c.eax == R32(c.esi + 0x8u)) {  // 0015F33B jnz 0x0015F362
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0015F33D mov cl, byte ptr [0x00922ED0]
        c.edx = c.esp + 0x28u;  // 0015F343 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0015F347 push edx
        c.eax = c.esp + 0x3Cu;  // 0015F348 lea eax, [esp+0x3C]
        W8(c.esp + 0x30u, uint8_t((c.ecx & 0xFF)));  // 0015F34C mov byte ptr [esp+0x30], cl
        Push(c, c.eax);  // 0015F350 push eax
        c.ecx = c.esi;  // 0015F351 mov ecx, esi
        W32(c.esp + 0x30u, c.ebx);  // 0015F353 mov [esp+0x30], ebx
        CallAt(c, 0x004608A0, 0x0015F35C);  // 0015F357 call 0x004608A0
        c.eax = R32(c.eax);  // 0015F35C mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0015F35E mov [esp+0x10], eax
    }
    W8(c.eax + 0xCu, uint8_t(0x0u));  // 0015F362 mov byte ptr [eax+0x0C], 0x00
loc_0015F366:
    Push(c, 0x3E19999Au);  // 0015F366 push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x0015F370);  // 0015F36B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015F370 add esp, 0x04
    c.esi = 0u;  // 0015F373 xor esi, esi
    goto loc_0015F1F7;  // 0015F375 jmp 0x0015F1F7
}

// BroScr_FxCreationSoundThink (0015F720): (an entry of the effects' list) an effect played as a loop near the player: its thread started, its direction made, and while the player is near enough its sound and effect played again and again with a random wait, until it is one of _fx_creation, then deleted
void BroScr_FxCreationSoundThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0015F720 push 0xFFFFFFFF
    Push(c, 0x36DE43u);  // 0015F722 push 0x36DE43
    c.eax = R32(c.fs_base);  // 0015F727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0015F72D push eax
    W32(c.fs_base, c.esp);  // 0015F72E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 0015F735 sub esp, 0x50
    Push(c, c.ebx);  // 0015F738 push ebx
    Push(c, c.ebp);  // 0015F739 push ebp
    Push(c, c.esi);  // 0015F73A push esi
    Push(c, c.edi);  // 0015F73B push edi
    Push(c, 0x0u);  // 0015F73C push 0x00
    W32(c.esp + 0x1Cu, 0x0u);  // 0015F73E mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011E540, 0x0015F74B);  // 0015F746 call 0x0011E540
    c.esi = R32(c.esp + 0x88u);  // 0015F74B mov esi, [esp+0x88]
    c.eax = R32(0x922EB4u);  // 0015F752 mov eax, [0x00922EB4]
    c.ebx = R32(c.esp + 0x78u);  // 0015F757 mov ebx, [esp+0x78]
    LoadSS(c, 0, R32(0x922EACu));  // 0015F75B movss xmm0, dword ptr [0x00922EAC]
    c.ebp = R32(0x922EC0u);  // 0015F763 mov ebp, [0x00922EC0]
    c.edi = R32(c.esp + 0x74u);  // 0015F769 mov edi, [esp+0x74]
    c.esp = c.esp + 0x4u;  // 0015F76D add esp, 0x04
    ua = c.esi; ub = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0015F772 movss [esp+0x18], xmm0
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0015F778 mov byte ptr [esp+0x10], 0x00
    W8(c.esp + 0x1Cu, uint8_t(0x1u));  // 0015F77D mov byte ptr [esp+0x1C], 0x01
    W32(c.esp + 0x14u, c.ebx);  // 0015F782 mov [esp+0x14], ebx
    if (ua == ub) goto loc_0015F7D5;  // 0015F786 jz 0x0015F7D5
    Push(c, c.ecx);  // 0015F788 push ecx
    c.eax = c.esp;  // 0015F789 mov eax, esp
    W32(c.esp + 0x88u, c.esp);  // 0015F78B mov [esp+0x88], esp
    W32(c.eax, c.edi);  // 0015F792 mov [eax], edi
    CallAt(c, 0x0012EFC0, 0x0015F799);  // 0015F794 call 0x0012EFC0
    Push(c, 0x10u);  // 0015F799 push 0x10
    W8(c.eax, uint8_t(0x0u));  // 0015F79B mov byte ptr [eax], 0x00
    CallAt(c, R32(0x922928u), 0x0015F7A4);  // 0015F79E call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0015F7A4 add esp, 0x08
    if (c.eax != 0) {  // 0015F7A9 jz 0x0015F7C0
        W32(c.eax, 0x7F4B00u);  // 0015F7AB mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x130870u);  // 0015F7B1 mov dword ptr [eax+0x04], 0x130870
        W32(c.eax + 0x8u, c.edi);  // 0015F7B8 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0015F7BB mov [eax+0x0C], esi
        goto loc_0015F7C2;  // 0015F7BE jmp 0x0015F7C2
    }
    c.eax = 0u;  // 0015F7C0 xor eax, eax
loc_0015F7C2:
    Push(c, 0x0u);  // 0015F7C2 push 0x00
    Push(c, c.eax);  // 0015F7C4 push eax
    Push(c, c.edi);  // 0015F7C5 push edi
    Push(c, 0x0u);  // 0015F7C6 push 0x00
    Push(c, 0x0u);  // 0015F7C8 push 0x00
    Push(c, 0x0u);  // 0015F7CA push 0x00
    CallAt(c, R32(0x92216Cu), 0x0015F7D2);  // 0015F7CC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0015F7D2 add esp, 0x18
loc_0015F7D5:
    c.ecx = R32(c.esp + 0x88u);  // 0015F7D5 mov ecx, [esp+0x88]
    W32(c.esp + 0x84u, c.ecx);  // 0015F7DC mov [esp+0x84], ecx
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0015F7E3 movss xmm0, dword ptr [esp+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0015F7F3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0015F7F7 jnp 0x0015F841
        W32(c.esp + 0x84u, c.ecx);  // 0015F7F9 mov [esp+0x84], ecx
        LoadSS(c, 0, R32(c.esp + 0x84u));  // 0015F800 movss xmm0, dword ptr [esp+0x84]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 0015F809 mulss xmm0, [0x0083EB9C]
        W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0015F811 movss [esp+0x84], xmm0
        CallAt(c, R32(0x9223C4u), 0x0015F820);  // 0015F81A call [0x009223C4]
        c.ecx = R32(c.esp + 0x84u);  // 0015F820 mov ecx, [esp+0x84]
        W32(c.esp + 0x84u, c.ecx);  // 0015F827 mov [esp+0x84], ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015F82E cvtsi2ss xmm0, eax
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x84u));  // 0015F832 addss xmm0, [esp+0x84]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0015F83B movss [esp+0x18], xmm0
    }
    c.ecx = R32(0x922EE0u);  // 0015F841 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x74u;  // 0015F847 lea edx, [esp+0x74]
    Push(c, c.edx);  // 0015F84B push edx
    c.ecx = c.ecx + 0x458u;  // 0015F84C add ecx, 0x458
    CallAt(c, 0x00461120, 0x0015F857);  // 0015F852 call 0x00461120
    if (R32(c.eax) == 0x0u) goto loc_0015F898;  // 0015F85A jz 0x0015F898
    Push(c, 0x14u);  // 0015F85C push 0x14
    CallAt(c, R32(0x922928u), 0x0015F864);  // 0015F85E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0015F864 add esp, 0x04
    if (c.eax != 0) {  // 0015F869 jz 0x0015F883
        W32(c.eax, 0x824464u);  // 0015F86B mov dword ptr [eax], 0x824464
        W32(c.eax + 0x4u, 0x15BD20u);  // 0015F871 mov dword ptr [eax+0x04], 0x15BD20
        W32(c.eax + 0x8u, c.edi);  // 0015F878 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebx);  // 0015F87B mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.esi);  // 0015F87E mov [eax+0x10], esi
        goto loc_0015F885;  // 0015F881 jmp 0x0015F885
    }
    c.eax = 0u;  // 0015F883 xor eax, eax
loc_0015F885:
    Push(c, 0x0u);  // 0015F885 push 0x00
    Push(c, c.eax);  // 0015F887 push eax
    Push(c, c.edi);  // 0015F888 push edi
    Push(c, 0x0u);  // 0015F889 push 0x00
    Push(c, 0x0u);  // 0015F88B push 0x00
    Push(c, 0x0u);  // 0015F88D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0015F895);  // 0015F88F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0015F895 add esp, 0x18
loc_0015F898:
    LoadSS(c, 0, R32(0x922EB8u));  // 0015F898 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0015F8A0 movss xmm1, dword ptr [esp+0x78]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0015F8A9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015F8D4;  // 0015F8AD jp 0x0015F8D4
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0015F8AF movss xmm1, dword ptr [esp+0x7C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0015F8B8 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015F8D4;  // 0015F8BC jp 0x0015F8D4
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0015F8BE movss xmm1, dword ptr [esp+0x80]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0015F8CA lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015F97D;  // 0015F8CE jnp 0x0015F97D
loc_0015F8D4:
    c.eax = c.esp + 0x3Cu;  // 0015F8D4 lea eax, [esp+0x3C]
    Push(c, c.edi);  // 0015F8D8 push edi
    Push(c, c.eax);  // 0015F8D9 push eax
    CallAt(c, R32(0x922B20u), 0x0015F8E0);  // 0015F8DA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015F8E0 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0015F8E2 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0015F8E5 mov eax, [eax+0x08]
    LoadSS(c, 0, R32(c.esp + 0x88u));  // 0015F8E8 movss xmm0, dword ptr [esp+0x88]
    LoadSS(c, 1, R32(c.esp + 0x84u));  // 0015F8F1 movss xmm1, dword ptr [esp+0x84]
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 0015F8FA movss xmm2, dword ptr [esp+0x80]
    W32(c.esp + 0x2Cu, c.ecx);  // 0015F903 mov [esp+0x2C], ecx
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x2Cu);  // 0015F907 subss xmm2, [esp+0x2C]
    W32(c.esp + 0x30u, c.edx);  // 0015F90D mov [esp+0x30], edx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 0015F911 subss xmm1, [esp+0x30]
    W32(c.esp + 0x34u, c.eax);  // 0015F917 mov [esp+0x34], eax
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 0015F91B subss xmm0, [esp+0x34]
    c.ecx = c.esp + 0x38u;  // 0015F921 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0015F925 push ecx
    c.edx = c.esp + 0x30u;  // 0015F926 lea edx, [esp+0x30]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0015F92A movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0015F930 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.edx);  // 0015F938 push edx
    W32(c.esp + 0x40u, c.xmm[2].u[0]);  // 0015F939 movss [esp+0x40], xmm2
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0015F93F movss [esp+0x44], xmm1
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0015F945 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0015F94B movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0015F951 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922280u), 0x0015F95D);  // 0015F957 call [0x00922280]
    c.eax = R32(c.esp + 0x34u);  // 0015F95D mov eax, [esp+0x34]
    c.ebx = R32(c.esp + 0x38u);  // 0015F961 mov ebx, [esp+0x38]
    c.ecx = R32(c.esp + 0x3Cu);  // 0015F965 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 0015F969 add esp, 0x10
    W32(c.esp + 0x78u, c.eax);  // 0015F96C mov [esp+0x78], eax
    W32(c.esp + 0x7Cu, c.ebx);  // 0015F970 mov [esp+0x7C], ebx
    W32(c.esp + 0x80u, c.ecx);  // 0015F974 mov [esp+0x80], ecx
    goto loc_0015F981;  // 0015F97B jmp 0x0015F981
loc_0015F97D:
    c.ebx = R32(c.esp + 0x7Cu);  // 0015F97D mov ebx, [esp+0x7C]
loc_0015F981:
    c.ecx = R32(c.esp + 0x90u);  // 0015F981 mov ecx, [esp+0x90]
    W32(c.esp + 0x84u, c.ecx);  // 0015F988 mov [esp+0x84], ecx
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0015F98F movss xmm0, dword ptr [esp+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0015F99F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0015F9A3 jnp 0x0015F9CE
        W32(c.esp + 0x84u, c.ecx);  // 0015F9A5 mov [esp+0x84], ecx
        LoadSS(c, 0, R32(c.esp + 0x84u));  // 0015F9AC movss xmm0, dword ptr [esp+0x84]
        W32(c.esp + 0x88u, c.ecx);  // 0015F9B5 mov [esp+0x88], ecx
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x88u));  // 0015F9BC mulss xmm0, [esp+0x88]
        W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0015F9C5 movss [esp+0x90], xmm0
    }
    c.edx = R32(c.esp + 0x18u);  // 0015F9CE mov edx, [esp+0x18]
    W32(c.esp + 0x84u, c.edx);  // 0015F9D2 mov [esp+0x84], edx
    // 0015F9D9 lea esp, [esp] (filler)
loc_0015F9E0:
    LoadSS(c, 0, R32(c.esp + 0x84u));  // 0015F9E0 movss xmm0, dword ptr [esp+0x84]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0015F9F0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015FA33;  // 0015F9F4 jnp 0x0015FA33
    CallAt(c, R32(0x9223C4u), 0x0015F9FC);  // 0015F9F6 call [0x009223C4]
    c.ecx = R32(c.esp + 0x18u);  // 0015F9FC mov ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.ecx);  // 0015FA00 mov [esp+0x88], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015FA07 cvtsi2ss xmm0, eax
    if (c.xmm[0].f[0] > F(c.esp + 0x88u)) {  // 0015FA13 jbe 0x0015FA1C
        c.eax = 0x1u;  // 0015FA15 mov eax, 0x01
        goto loc_0015FA1E;  // 0015FA1A jmp 0x0015FA1E
    }
    c.eax = 0u;  // 0015FA1C xor eax, eax
loc_0015FA1E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015FA1E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0015FA29 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015FC3B;  // 0015FA2D jp 0x0015FC3B
loc_0015FA33:
    Push(c, c.edi);  // 0015FA33 push edi
    CallAt(c, 0x0011DB20, 0x0015FA39);  // 0015FA34 call 0x0011DB20
    c.esi = c.eax;  // 0015FA39 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0015FA3B add esp, 0x04
    if (c.esi == 0) {  // 0015FA40 jnz 0x0015FA47
        c.esi = 0x922E94u;  // 0015FA42 mov esi, 0x922E94
    }
    Push(c, 0x75C85F71u);  // 0015FA47 push 0x75C85F71
    c.ecx = c.esi;  // 0015FA4C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0015FA53);  // 0015FA4E call 0x0011DB70
    if (c.eax == 0) {  // 0015FA55 jnz 0x0015FA72
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0015FA57 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.edx & 0xFF)));  // 0015FA5D mov byte ptr [esp+0x20], dl
        c.eax = R32(c.esp + 0x20u);  // 0015FA61 mov eax, [esp+0x20]
        Push(c, c.eax);  // 0015FA65 push eax
        Push(c, 0x75C85F71u);  // 0015FA66 push 0x75C85F71
        c.ecx = c.esi;  // 0015FA6B mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0015FA72);  // 0015FA6D call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_0015FC3B;  // 0015FA75 jnz 0x0015FC3B
    c.esi = R32(c.esp + 0x8Cu);  // 0015FA7B mov esi, [esp+0x8C]
    if (c.esi == R32(0x922EB4u)) goto loc_0015FB36;  // 0015FA88 jz 0x0015FB36
    c.ecx = c.esp + 0x48u;  // 0015FA8E lea ecx, [esp+0x48]
    Push(c, c.edi);  // 0015FA92 push edi
    Push(c, c.ecx);  // 0015FA93 push ecx
    CallAt(c, R32(0x922B20u), 0x0015FA9A);  // 0015FA94 call [0x00922B20]
    c.edx = R32(c.eax);  // 0015FA9A mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0015FA9C mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0015FAA0 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0015FAA3 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0015FAA7 mov edx, [eax+0x08]
    c.eax = R32(0x922EE0u);  // 0015FAAA mov eax, [0x00922EE0]
    W32(c.esp + 0x40u, c.edx);  // 0015FAAF mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x7F8u);  // 0015FAB3 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 0015FAB9 push ecx
    c.edx = c.esp + 0x60u;  // 0015FABA lea edx, [esp+0x60]
    Push(c, c.edx);  // 0015FABE push edx
    CallAt(c, R32(0x922B20u), 0x0015FAC5);  // 0015FABF call [0x00922B20]
    c.ecx = R32(c.eax);  // 0015FAC5 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 0015FAC7 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 0015FACB mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0xA0u);  // 0015FACE mov ecx, [esp+0xA0]
    W32(c.esp + 0x38u, c.edx);  // 0015FAD5 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 0015FAD9 mov eax, [eax+0x08]
    c.edx = c.esp + 0x40u;  // 0015FADC lea edx, [esp+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 0015FAE0 mov [esp+0x3C], eax
    Push(c, c.edx);  // 0015FAE4 push edx
    c.eax = c.esp + 0x38u;  // 0015FAE5 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0015FAE9 push eax
    W32(c.esp + 0xA0u, c.ecx);  // 0015FAEA mov [esp+0xA0], ecx
    CallAt(c, R32(0x92226Cu), 0x0015FAF7);  // 0015FAF1 call [0x0092226C]
    x87_push(c, double(F(c.esp + 0xA0u)));  // 0015FAF7 fld [esp+0xA0]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0015FAFE fxch st1
    c.esp = c.esp + 0x18u;  // 0015FB00 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0015FB03 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0015FB05 fstp st0
    if (da > db) {  // 0015FB07 jbe 0x0015FB10
        c.eax = 0x1u;  // 0015FB09 mov eax, 0x01
        goto loc_0015FB12;  // 0015FB0E jmp 0x0015FB12
    }
    c.eax = 0u;  // 0015FB10 xor eax, eax
loc_0015FB12:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0015FB12 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0015FB1D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015FB36;  // 0015FB21 jnp 0x0015FB36
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0015FB23 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) != 0) goto loc_0015FB4D;  // 0015FB29 jnz 0x0015FB4D
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 0015FB2B mov byte ptr [esp+0x10], 0x01
    W32(c.esp + 0x14u, c.esi);  // 0015FB30 mov [esp+0x14], esi
    goto loc_0015FB59;  // 0015FB34 jmp 0x0015FB59
loc_0015FB36:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x10u)));  // 0015FB36 mov al, byte ptr [esp+0x10]
    if ((c.eax & 0xFF) == 0) goto loc_0015FB4D;  // 0015FB3C jz 0x0015FB4D
    c.ecx = R32(c.esp + 0x74u);  // 0015FB3E mov ecx, [esp+0x74]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 0015FB42 mov byte ptr [esp+0x10], 0x00
    W32(c.esp + 0x14u, c.ecx);  // 0015FB47 mov [esp+0x14], ecx
    goto loc_0015FB59;  // 0015FB4B jmp 0x0015FB59
loc_0015FB4D:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Cu)));  // 0015FB4D mov al, byte ptr [esp+0x1C]
    if ((c.eax & 0xFF) == 0) goto loc_0015FC17;  // 0015FB53 jz 0x0015FC17
loc_0015FB59:
    ua = c.ebp; ub = R32(0x922EC0u);
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0015FB5F mov byte ptr [esp+0x1C], 0x00
    if (ua != ub) {  // 0015FB64 jz 0x0015FB70
        Push(c, c.ebp);  // 0015FB66 push ebp
        CallAt(c, R32(0x9221F4u), 0x0015FB6D);  // 0015FB67 call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0015FB6D add esp, 0x04
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0015FB70 movss xmm0, dword ptr [0x00922EB8]
    LoadSS(c, 1, R32(c.esp + 0x78u));  // 0015FB78 movss xmm1, dword ptr [esp+0x78]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0015FB81 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015FBA8;  // 0015FB85 jp 0x0015FBA8
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0015FB87 movss xmm1, dword ptr [esp+0x7C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0015FB90 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015FBA8;  // 0015FB94 jp 0x0015FBA8
    LoadSS(c, 1, R32(c.esp + 0x80u));  // 0015FB96 movss xmm1, dword ptr [esp+0x80]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0015FBA2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0015FBEB;  // 0015FBA6 jnp 0x0015FBEB
loc_0015FBA8:
    c.edx = R32(c.esp + 0x78u);  // 0015FBA8 mov edx, [esp+0x78]
    c.eax = R32(c.esp + 0x80u);  // 0015FBAC mov eax, [esp+0x80]
    c.ecx = c.esp + 0x14u;  // 0015FBB3 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0015FBB7 push ecx
    c.ecx = R32(0x922EE0u);  // 0015FBB8 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x57Cu;  // 0015FBBE add ecx, 0x57C
    W32(c.esp + 0x40u, c.edx);  // 0015FBC4 mov [esp+0x40], edx
    W32(c.esp + 0x44u, c.ebx);  // 0015FBC8 mov [esp+0x44], ebx
    W32(c.esp + 0x48u, c.eax);  // 0015FBCC mov [esp+0x48], eax
    CallAt(c, 0x00461120, 0x0015FBD5);  // 0015FBD0 call 0x00461120
    Push(c, 0x1u);  // 0015FBD5 push 0x01
    Push(c, 0x75C3B344u);  // 0015FBD7 push 0x75C3B344
    c.edx = c.esp + 0x44u;  // 0015FBDC lea edx, [esp+0x44]
    Push(c, c.edx);  // 0015FBE0 push edx
    Push(c, c.eax);  // 0015FBE1 push eax
    Push(c, c.edi);  // 0015FBE2 push edi
    CallAt(c, R32(0x9221E0u), 0x0015FBE9);  // 0015FBE3 call [0x009221E0]
    goto loc_0015FC12;  // 0015FBE9 jmp 0x0015FC12
loc_0015FBEB:
    c.ecx = R32(0x922EE0u);  // 0015FBEB mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x14u;  // 0015FBF1 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0015FBF5 push eax
    c.ecx = c.ecx + 0x57Cu;  // 0015FBF6 add ecx, 0x57C
    CallAt(c, 0x00461120, 0x0015FC01);  // 0015FBFC call 0x00461120
    Push(c, 0x0u);  // 0015FC01 push 0x00
    Push(c, 0x1u);  // 0015FC03 push 0x01
    Push(c, 0x75C3B344u);  // 0015FC05 push 0x75C3B344
    Push(c, c.eax);  // 0015FC0A push eax
    Push(c, c.edi);  // 0015FC0B push edi
    CallAt(c, R32(0x9221DCu), 0x0015FC12);  // 0015FC0C call [0x009221DC]
loc_0015FC12:
    c.esp = c.esp + 0x14u;  // 0015FC12 add esp, 0x14
    c.ebp = c.eax;  // 0015FC15 mov ebp, eax
loc_0015FC17:
    Push(c, 0x3F19999Au);  // 0015FC17 push 0x3F19999A
    Push(c, 0x3ECCCCCDu);  // 0015FC1C push 0x3ECCCCCD
    CallAt(c, R32(0x922238u), 0x0015FC27);  // 0015FC21 call [0x00922238]
    FstpF(c, c.esp + 0x4u);  // 0015FC27 fstp [esp+0x04]
    c.esp = c.esp + 0x4u;  // 0015FC2B add esp, 0x04
    CallAt(c, 0x0011E4F0, 0x0015FC33);  // 0015FC2E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0015FC33 add esp, 0x04
    goto loc_0015F9E0;  // 0015FC36 jmp 0x0015F9E0
loc_0015FC3B:
    Push(c, c.edi);  // 0015FC3B push edi
    CallAt(c, 0x0011DB20, 0x0015FC41);  // 0015FC3C call 0x0011DB20
    c.esi = c.eax;  // 0015FC41 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0015FC43 add esp, 0x04
    if (c.esi == 0) {  // 0015FC48 jnz 0x0015FC4F
        c.esi = 0x922E94u;  // 0015FC4A mov esi, 0x922E94
    }
    Push(c, 0x75C85F71u);  // 0015FC4F push 0x75C85F71
    c.ecx = c.esi;  // 0015FC54 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0015FC5B);  // 0015FC56 call 0x0011DB70
    if (c.eax == 0) {  // 0015FC5D jnz 0x0015FC80
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 0015FC5F mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0x90u, uint8_t((c.ecx & 0xFF)));  // 0015FC65 mov byte ptr [esp+0x90], cl
        c.edx = R32(c.esp + 0x90u);  // 0015FC6C mov edx, [esp+0x90]
        Push(c, c.edx);  // 0015FC73 push edx
        Push(c, 0x75C85F71u);  // 0015FC74 push 0x75C85F71
        c.ecx = c.esi;  // 0015FC79 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0015FC80);  // 0015FC7B call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0015FC80 mov byte ptr [eax], 0x01
    if (c.ebp != R32(0x922EC0u)) {  // 0015FC89 jz 0x0015FC95
        Push(c, c.ebp);  // 0015FC8B push ebp
        CallAt(c, R32(0x9221F4u), 0x0015FC92);  // 0015FC8C call [0x009221F4]
        c.esp = c.esp + 0x4u;  // 0015FC92 add esp, 0x04
    }
    c.eax = c.esp + 0x78u;  // 0015FC95 lea eax, [esp+0x78]
    Push(c, c.eax);  // 0015FC99 push eax
    c.ecx = c.esp + 0x74u;  // 0015FC9A lea ecx, [esp+0x74]
    CallAt(c, 0x00119EF0, 0x0015FCA3);  // 0015FC9E call 0x00119EF0
    ua = R32(c.eax); ub = 0x0u;
    c.ebx = 0x1u;  // 0015FCA6 mov ebx, 0x01
    W32(c.esp + 0x68u, 0x0u);  // 0015FCAB mov dword ptr [esp+0x68], 0x00
    W32(c.esp + 0x18u, c.ebx);  // 0015FCB3 mov [esp+0x18], ebx
    if (ua != ub) {  // 0015FCB7 jz 0x0015FCEE
        c.ecx = c.esp + 0x74u;  // 0015FCB9 lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 0015FCBD push ecx
        c.ecx = c.esp + 0x74u;  // 0015FCBE lea ecx, [esp+0x74]
        CallAt(c, 0x00119EF0, 0x0015FCC7);  // 0015FCC2 call 0x00119EF0
        W32(c.esp + 0x68u, c.ebx);  // 0015FCC7 mov [esp+0x68], ebx
        Push(c, 0x825234u);  // 0015FCCB push 0x825234
        c.ebx = 0x3u;  // 0015FCD0 mov ebx, 0x03
        Push(c, c.eax);  // 0015FCD5 push eax
        W32(c.esp + 0x20u, c.ebx);  // 0015FCD6 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x0015FCDF);  // 0015FCDA call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0015FCDF add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x90u, uint8_t(0x1u));  // 0015FCE4 mov byte ptr [esp+0x90], 0x01
        if (ua != 0) goto loc_0015FCF6;  // 0015FCEC jnz 0x0015FCF6
    }
    W8(c.esp + 0x90u, uint8_t(0x0u));  // 0015FCEE mov byte ptr [esp+0x90], 0x00
loc_0015FCF6:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x68u, 0x0u);  // 0015FCF9 mov dword ptr [esp+0x68], 0x00
    if ((ua & ub) != 0) {  // 0015FD01 jz 0x0015FD13
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0015FD03 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x74u;  // 0015FD06 lea ecx, [esp+0x74]
        W32(c.esp + 0x18u, c.ebx);  // 0015FD0A mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x0015FD13);  // 0015FD0E call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x68u, 0xFFFFFFFFu);  // 0015FD16 mov dword ptr [esp+0x68], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 0015FD1E jz 0x0015FD29
        c.ecx = c.esp + 0x78u;  // 0015FD20 lea ecx, [esp+0x78]
        CallAt(c, 0x0011D640, 0x0015FD29);  // 0015FD24 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x90u)));  // 0015FD29 mov al, byte ptr [esp+0x90]
    if ((c.eax & 0xFF) != 0) {  // 0015FD32 jz 0x0015FD3E
        Push(c, c.edi);  // 0015FD34 push edi
        CallAt(c, R32(0x922540u), 0x0015FD3B);  // 0015FD35 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0015FD3B add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x60u);  // 0015FD3E mov ecx, [esp+0x60]
    c.edi = Pop(c);  // 0015FD42 pop edi
    c.esi = Pop(c);  // 0015FD43 pop esi
    c.ebp = Pop(c);  // 0015FD44 pop ebp
    W32(c.fs_base, c.ecx);  // 0015FD45 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0015FD4C pop ebx
    c.esp = c.esp + 0x5Cu;  // 0015FD4D add esp, 0x5C
    return Ret(c);  // 0015FD50 ret
}

// BroScr_TreadFx (00163B40): (a vehicle, a wheel's tag, its settings) dust from a vehicle's treads: an error text when the level has no tread effects (_treadfx::main()), then, while it moves, a wait by its speed, the surface under the wheel looked up (BroScr_TreadFxSurfaceThink), and its effect played unless it is nofx
void BroScr_TreadFx(X86Context& c) {
    bool f_163BB1 = false;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 00163B40 push 0xFFFFFFFF
    Push(c, 0x36E228u);  // 00163B42 push 0x36E228
    c.eax = R32(c.fs_base);  // 00163B47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00163B4D push eax
    W32(c.fs_base, c.esp);  // 00163B4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xECu;  // 00163B55 sub esp, 0xEC
    Push(c, c.ebx);  // 00163B5B push ebx
    Push(c, c.ebp);  // 00163B5C push ebp
    c.ebp = R32(c.esp + 0x108u);  // 00163B5D mov ebp, [esp+0x108]
    Push(c, c.esi);  // 00163B64 push esi
    Push(c, c.edi);  // 00163B65 push edi
    Push(c, 0x6730AE8u);  // 00163B66 push 0x6730AE8
    Push(c, c.ebp);  // 00163B6B push ebp
    CallAt(c, R32(0x922188u), 0x00163B72);  // 00163B6C call [0x00922188]
    c.esi = R32(c.esp + 0x114u);  // 00163B72 mov esi, [esp+0x114]
    Push(c, 0x6730AE8u);  // 00163B79 push 0x6730AE8
    Push(c, c.esi);  // 00163B7E push esi
    CallAt(c, R32(0x922188u), 0x00163B85);  // 00163B7F call [0x00922188]
    c.eax = c.esp + 0x20u;  // 00163B85 lea eax, [esp+0x20]
    Push(c, 0x8253E4u);  // 00163B89 push 0x8253E4
    Push(c, c.eax);  // 00163B8E push eax
    CallAt(c, 0x0011A6B0, 0x00163B94);  // 00163B8F call 0x0011A6B0
    Push(c, 0x82E098u);  // 00163B94 push 0x82E098
    Push(c, c.eax);  // 00163B99 push eax
    W32(c.esp + 0x124u, 0x0u);  // 00163B9A mov dword ptr [esp+0x124], 0x00
    CallAt(c, 0x0011D7C0, 0x00163BAA);  // 00163BA5 call 0x0011D7C0
    c.esp = c.esp + 0x20u;  // 00163BAA add esp, 0x20
    SetLow8(c.ebx, (c.eax & 0xFF));  // 00163BAD mov bl, al
    f_163BB1 = (c.ebx & 0xFF) != 0;  // 00163BAF neg bl (the flags 00163BB1 uses)
    SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 00163BAF neg bl
    SetLow8(c.ebx, (c.ebx & 0xFF) - (c.ebx & 0xFF) - ((f_163BB1) ? 1u : 0u));  // 00163BB1 sbb bl, bl
    c.ecx = c.esp + 0x10u;  // 00163BB3 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 00163BB7 inc bl
    W32(c.esp + 0x104u, 0xFFFFFFFFu);  // 00163BB9 mov dword ptr [esp+0x104], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00163BC9);  // 00163BC4 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_00164099;  // 00163BCB jnz 0x00164099
    c.eax = R32(0x922EE0u);  // 00163BD1 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x57Cu;  // 00163BD6 add eax, 0x57C
    Push(c, c.eax);  // 00163BDB push eax
    c.ecx = c.esp + 0xD8u;  // 00163BDC lea ecx, [esp+0xD8]
    CallAt(c, 0x00460D40, 0x00163BE8);  // 00163BE3 call 0x00460D40
    c.ecx = c.esp + 0xD4u;  // 00163BE8 lea ecx, [esp+0xD4]
    CallAt(c, 0x0045EBE0, 0x00163BF4);  // 00163BEF call 0x0045EBE0
    c.ecx = c.esp + 0x10u;  // 00163BF4 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00163BF8 push ecx
    c.ecx = R32(0x922EE0u);  // 00163BF9 mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x57Cu;  // 00163BFF add ecx, 0x57C
    W32(c.esp + 0x14u, 0x438C482Fu);  // 00163C05 mov dword ptr [esp+0x14], 0x438C482F
    CallAt(c, 0x00461120, 0x00163C12);  // 00163C0D call 0x00461120
    if (R32(c.eax) == 0x0u) {  // 00163C15 jnz 0x00163C30
        Push(c, c.ecx);  // 00163C17 push ecx
        c.ecx = c.esp;  // 00163C18 mov ecx, esp
        W32(c.esp + 0x20u, c.esp);  // 00163C1A mov [esp+0x20], esp
        Push(c, 0x8253A0u);  // 00163C1E push 0x8253A0
        CallAt(c, 0x0011EB50, 0x00163C28);  // 00163C23 call 0x0011EB50
        CallAt(c, 0x00182060, 0x00163C2D);  // 00163C28 call 0x00182060
        c.esp = c.esp + 0x4u;  // 00163C2D add esp, 0x04
    }
    c.edx = R32(c.esp + 0x114u);  // 00163C30 mov edx, [esp+0x114]
    Push(c, c.edx);  // 00163C37 push edx
    Push(c, c.ecx);  // 00163C38 push ecx
    c.eax = c.esp;  // 00163C39 mov eax, esp
    W32(c.eax, c.esi);  // 00163C3B mov [eax], esi
    c.eax = c.esp + 0x1Cu;  // 00163C3D lea eax, [esp+0x1C]
    W32(c.esp + 0x24u, c.esp);  // 00163C41 mov [esp+0x24], esp
    Push(c, c.eax);  // 00163C45 push eax
    CallAt(c, 0x0015D2C0, 0x00163C4B);  // 00163C46 call 0x0015D2C0
    LoadSS(c, 0, R32(0x83EB4Cu));  // 00163C4B movss xmm0, dword ptr [0x0083EB4C]
    c.esp = c.esp + 0x8u;  // 00163C53 add esp, 0x08
    c.eax = c.esp;  // 00163C56 mov eax, esp
    c.ecx = c.esp + 0x2Bu;  // 00163C58 lea ecx, [esp+0x2B]
    c.edi = 0x1u;  // 00163C5C mov edi, 0x01
    W32(c.esp + 0x20u, c.esp);  // 00163C61 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00163C65 push ecx
    W32(c.esp + 0x10Cu, c.edi);  // 00163C66 mov [esp+0x10C], edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00163C6D movss [esp+0x20], xmm0
    W32(c.eax, c.esi);  // 00163C73 mov [eax], esi
    CallAt(c, 0x0012AE10, 0x00163C7A);  // 00163C75 call 0x0012AE10
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00163C7A mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00163C7C add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 00163C81 jz 0x00163C9C
        Push(c, c.ecx);  // 00163C83 push ecx
        c.eax = c.esp;  // 00163C84 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 00163C86 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 00163C8A mov [eax], esi
        CallAt(c, 0x0012ADD0, 0x00163C91);  // 00163C8C call 0x0012ADD0
        c.edx = R32(c.eax);  // 00163C91 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 00163C93 add esp, 0x04
        W32(c.esp + 0x10u, c.edx);  // 00163C96 mov [esp+0x10], edx
        goto loc_00163CA0;  // 00163C9A jmp 0x00163CA0
    }
    W32(c.esp + 0x10u, c.edi);  // 00163C9C mov [esp+0x10], edi
loc_00163CA0:
    Push(c, c.ebp);  // 00163CA0 push ebp
    CallAt(c, R32(0x922214u), 0x00163CA7);  // 00163CA1 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00163CA7 add esp, 0x04
    if (c.eax == 0) goto loc_00164085;  // 00163CAC jz 0x00164085
loc_00163CB2:
    c.eax = c.esp + 0x8Cu;  // 00163CB2 lea eax, [esp+0x8C]
    Push(c, c.ebp);  // 00163CB9 push ebp
    Push(c, c.eax);  // 00163CBA push eax
    CallAt(c, R32(0x922B20u), 0x00163CC1);  // 00163CBB call [0x00922B20]
    c.ecx = R32(c.eax);  // 00163CC1 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 00163CC3 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 00163CC7 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 00163CCA mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 00163CCE mov eax, [eax+0x08]
    Push(c, 0x3E4CCCCDu);  // 00163CD1 push 0x3E4CCCCD
    W32(c.esp + 0x70u, c.eax);  // 00163CD6 mov [esp+0x70], eax
    CallAt(c, R32(0x922230u), 0x00163CE0);  // 00163CDA call [0x00922230]
    FstpF(c, c.esp + 0x8u);  // 00163CE0 fstp [esp+0x08]
    c.esp = c.esp + 0x8u;  // 00163CE4 add esp, 0x08
    CallAt(c, 0x0011E4F0, 0x00163CEC);  // 00163CE7 call 0x0011E4F0
    c.ecx = c.esp + 0xCCu;  // 00163CEC lea ecx, [esp+0xCC]
    Push(c, c.ebp);  // 00163CF3 push ebp
    Push(c, c.ecx);  // 00163CF4 push ecx
    CallAt(c, R32(0x922B20u), 0x00163CFB);  // 00163CF5 call [0x00922B20]
    c.edx = R32(c.eax);  // 00163CFB mov edx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00163CFD mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x4u);  // 00163D01 mov ecx, [eax+0x04]
    W32(c.esp + 0x54u, c.ecx);  // 00163D04 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x8u);  // 00163D08 mov edx, [eax+0x08]
    c.eax = c.esp + 0x50u;  // 00163D0B lea eax, [esp+0x50]
    Push(c, c.eax);  // 00163D0F push eax
    c.ecx = c.esp + 0x6Cu;  // 00163D10 lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 00163D14 push ecx
    W32(c.esp + 0x60u, c.edx);  // 00163D15 mov [esp+0x60], edx
    CallAt(c, R32(0x922268u), 0x00163D1F);  // 00163D19 call [0x00922268]
    c.edx = R32(c.esp + 0x2Cu);  // 00163D1F mov edx, [esp+0x2C]
    W32(c.esp + 0x2Cu, c.edx);  // 00163D23 mov [esp+0x2C], edx
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00163D27 fadd [esp+0x2C]
    Push(c, c.esi);  // 00163D2B push esi
    FstpF(c, c.esp + 0x50u);  // 00163D2C fstp [esp+0x50]
    c.ebx = R32(c.esp + 0x50u);  // 00163D30 mov ebx, [esp+0x50]
    W32(c.esp + 0x30u, c.ebx);  // 00163D34 mov [esp+0x30], ebx
    CallAt(c, R32(0x922B38u), 0x00163D3E);  // 00163D38 call [0x00922B38]
    x87_push(c, double(F(0x83EB20u)));  // 00163D3E fld [0x0083EB20]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 00163D44 fxch st1
    c.esp = c.esp + 0x18u;  // 00163D46 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00163D49 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00163D4B fstp st0
    if (da > db) {  // 00163D4D jbe 0x00163D56
        c.eax = 0x1u;  // 00163D4F mov eax, 0x01
        goto loc_00163D58;  // 00163D54 jmp 0x00163D58
    }
    c.eax = 0u;  // 00163D56 xor eax, eax
loc_00163D58:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00163D58 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00163D63 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00164073;  // 00163D67 jnp 0x00164073
    c.eax = c.esp + 0xB0u;  // 00163D6D lea eax, [esp+0xB0]
    Push(c, c.esi);  // 00163D74 push esi
    Push(c, c.eax);  // 00163D75 push eax
    CallAt(c, R32(0x922B20u), 0x00163D7C);  // 00163D76 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00163D7C mov ecx, [eax]
    W32(c.esp + 0x7Cu, c.ecx);  // 00163D7E mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00163D82 mov edx, [eax+0x04]
    c.ecx = R32(0x922EECu);  // 00163D85 mov ecx, [0x00922EEC]
    W32(c.esp + 0x80u, c.edx);  // 00163D8B mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 00163D92 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00163D95 push ecx
    c.edx = c.esp + 0xA4u;  // 00163D96 lea edx, [esp+0xA4]
    Push(c, c.edx);  // 00163D9D push edx
    W32(c.esp + 0x8Cu, c.eax);  // 00163D9E mov [esp+0x8C], eax
    CallAt(c, R32(0x922B20u), 0x00163DAB);  // 00163DA5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00163DAB mov ecx, [eax]
    W32(c.esp + 0x60u, c.ecx);  // 00163DAD mov [esp+0x60], ecx
    c.edx = R32(c.eax + 0x4u);  // 00163DB1 mov edx, [eax+0x04]
    W32(c.esp + 0x64u, c.edx);  // 00163DB4 mov [esp+0x64], edx
    c.eax = R32(c.eax + 0x8u);  // 00163DB8 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x84u;  // 00163DBB lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 00163DC2 push ecx
    c.edx = c.esp + 0x64u;  // 00163DC3 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00163DC7 push edx
    W32(c.esp + 0x70u, c.eax);  // 00163DC8 mov [esp+0x70], eax
    CallAt(c, R32(0x922268u), 0x00163DD2);  // 00163DCC call [0x00922268]
    x87_push(c, double(F(0x8016ECu)));  // 00163DD2 fld [0x008016EC]
    c.esp = c.esp + 0x18u;  // 00163DD8 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 00163DDB fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 00163DDD fstp st0
    if (!(da > db)) goto loc_00164073;  // 00163DDF jbe 0x00164073
    Push(c, c.esi);  // 00163DE5 push esi
    CallAt(c, 0x0011DB20, 0x00163DEB);  // 00163DE6 call 0x0011DB20
    c.edi = c.eax;  // 00163DEB mov edi, eax
    c.esp = c.esp + 0x4u;  // 00163DED add esp, 0x04
    if (c.edi == 0) {  // 00163DF2 jnz 0x00163DF9
        c.edi = 0x922E94u;  // 00163DF4 mov edi, 0x922E94
    }
    Push(c, 0x8473DD9Du);  // 00163DF9 push 0x8473DD9D
    c.ecx = c.edi;  // 00163DFE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00163E05);  // 00163E00 call 0x0011DB70
    if (c.eax == 0) {  // 00163E07 jnz 0x00163E1B
        c.eax = R32(0x922EC0u);  // 00163E09 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00163E0E push eax
        Push(c, 0x8473DD9Du);  // 00163E0F push 0x8473DD9D
        c.ecx = c.edi;  // 00163E14 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00163E1B);  // 00163E16 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 00163E1B mov eax, [eax]
    W32(c.esp + 0x20u, c.ebx);  // 00163E1D mov [esp+0x20], ebx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00163E21 movss xmm1, dword ptr [esp+0x20]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00163E27 cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00163E2E jbe 0x00163E37
        c.eax = 0x1u;  // 00163E30 mov eax, 0x01
        goto loc_00163E39;  // 00163E35 jmp 0x00163E39
    }
    c.eax = 0u;  // 00163E37 xor eax, eax
loc_00163E39:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00163E39 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00163E44 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00164073;  // 00163E48 jnp 0x00164073
    c.eax = c.esp + 0xA4u;  // 00163E4E lea eax, [esp+0xA4]
    Push(c, c.ebp);  // 00163E55 push ebp
    Push(c, c.eax);  // 00163E56 push eax
    CallAt(c, R32(0x922BA0u), 0x00163E5D);  // 00163E57 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00163E5D mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 00163E5F movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x70u, c.ecx);  // 00163E67 mov [esp+0x70], ecx
    c.edx = R32(c.eax + 0x4u);  // 00163E6B mov edx, [eax+0x04]
    W32(c.esp + 0x74u, c.edx);  // 00163E6E mov [esp+0x74], edx
    c.eax = R32(c.eax + 0x8u);  // 00163E72 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x70u;  // 00163E75 lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00163E79 push ecx
    c.edx = c.esp + 0x38u;  // 00163E7A lea edx, [esp+0x38]
    Push(c, c.edx);  // 00163E7E push edx
    W32(c.esp + 0x80u, c.eax);  // 00163E7F mov [esp+0x80], eax
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00163E86 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00163E8C movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00163E92 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922290u), 0x00163E9E);  // 00163E98 call [0x00922290]
    Push(c, c.esi);  // 00163E9E push esi
    CallAt(c, R32(0x922B38u), 0x00163EA5);  // 00163E9F call [0x00922B38]
    FstpF(c, c.esp + 0x34u);  // 00163EA5 fstp [esp+0x34]
    Push(c, c.esi);  // 00163EA9 push esi
    CallAt(c, 0x0011DB20, 0x00163EAF);  // 00163EAA call 0x0011DB20
    c.edi = c.eax;  // 00163EAF mov edi, eax
    c.esp = c.esp + 0x18u;  // 00163EB1 add esp, 0x18
    if (c.edi == 0) {  // 00163EB6 jnz 0x00163EBD
        c.edi = 0x922E94u;  // 00163EB8 mov edi, 0x922E94
    }
    Push(c, 0xDF09FD77u);  // 00163EBD push 0xDF09FD77
    c.ecx = c.edi;  // 00163EC2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00163EC9);  // 00163EC4 call 0x0011DB70
    if (c.eax == 0) {  // 00163ECB jnz 0x00163EEC
        LoadSS(c, 0, R32(0x922EACu));  // 00163ECD movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00163ED5 movss [esp+0x3C], xmm0
        c.eax = R32(c.esp + 0x3Cu);  // 00163EDB mov eax, [esp+0x3C]
        Push(c, c.eax);  // 00163EDF push eax
        Push(c, 0xDF09FD77u);  // 00163EE0 push 0xDF09FD77
        c.ecx = c.edi;  // 00163EE5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00163EEC);  // 00163EE7 call 0x0011EA10
    }
    LoadSS(c, 1, R32(c.eax));  // 00163EEC movss xmm1, dword ptr [eax]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00163EF0 movss xmm0, dword ptr [esp+0x20]
    c.eax = R32(c.esp + 0x2Cu);  // 00163EF6 mov eax, [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00163EFA divss xmm0, xmm1
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x10u)));  // 00163EFE cvtsi2ss xmm1, [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00163F04 mulss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB34u));  // 00163F08 mulss xmm0, [0x0083EB34]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00163F10 movss [esp+0x40], xmm0
    c.ecx = R32(c.esp + 0x40u);  // 00163F16 mov ecx, [esp+0x40]
    Push(c, c.ecx);  // 00163F1A push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00163F1B mov ecx, [esp+0x34]
    c.esp = c.esp - 0xCu;  // 00163F1F sub esp, 0x0C
    c.edx = c.esp;  // 00163F22 mov edx, esp
    W32(c.edx, c.eax);  // 00163F24 mov [edx], eax
    c.eax = R32(c.esp + 0x44u);  // 00163F26 mov eax, [esp+0x44]
    W32(c.edx + 0x4u, c.ecx);  // 00163F2A mov [edx+0x04], ecx
    c.ecx = c.esp + 0xCCu;  // 00163F2D lea ecx, [esp+0xCC]
    Push(c, c.ecx);  // 00163F34 push ecx
    W32(c.edx + 0x8u, c.eax);  // 00163F35 mov [edx+0x08], eax
    CallAt(c, 0x00182270, 0x00163F3D);  // 00163F38 call 0x00182270
    c.edi = R32(c.eax);  // 00163F3D mov edi, [eax]
    c.ebx = R32(c.eax + 0x4u);  // 00163F3F mov ebx, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 00163F42 mov ebp, [eax+0x08]
    c.esp = c.esp + 0x14u;  // 00163F45 add esp, 0x14
    c.edx = c.esp + 0x14u;  // 00163F48 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00163F4C push edx
    c.ecx = c.esp + 0x2Cu;  // 00163F4D lea ecx, [esp+0x2C]
    CallAt(c, 0x0011D5E0, 0x00163F56);  // 00163F51 call 0x0011D5E0
    c.eax = R32(c.esp + 0x114u);  // 00163F56 mov eax, [esp+0x114]
    Push(c, c.eax);  // 00163F5D push eax
    Push(c, c.ecx);  // 00163F5E push ecx
    c.eax = c.esp;  // 00163F5F mov eax, esp
    c.ecx = c.esp + 0x24u;  // 00163F61 lea ecx, [esp+0x24]
    W32(c.esp + 0x28u, c.esp);  // 00163F65 mov [esp+0x28], esp
    Push(c, c.ecx);  // 00163F69 push ecx
    W8(c.esp + 0x110u, uint8_t(0x2u));  // 00163F6A mov byte ptr [esp+0x110], 0x02
    W32(c.eax, c.esi);  // 00163F72 mov [eax], esi
    CallAt(c, 0x0015D2C0, 0x00163F79);  // 00163F74 call 0x0015D2C0
    c.esp = c.esp + 0xCu;  // 00163F79 add esp, 0x0C
    Push(c, c.eax);  // 00163F7C push eax
    c.ecx = c.esp + 0x18u;  // 00163F7D lea ecx, [esp+0x18]
    W8(c.esp + 0x108u, uint8_t(0x3u));  // 00163F81 mov byte ptr [esp+0x108], 0x03
    CallAt(c, 0x0011D600, 0x00163F8E);  // 00163F89 call 0x0011D600
    c.ecx = c.esp + 0x1Cu;  // 00163F8E lea ecx, [esp+0x1C]
    W8(c.esp + 0x104u, uint8_t(0x2u));  // 00163F92 mov byte ptr [esp+0x104], 0x02
    CallAt(c, 0x0011D640, 0x00163F9F);  // 00163F9A call 0x0011D640
    c.edx = c.esp + 0x28u;  // 00163F9F lea edx, [esp+0x28]
    Push(c, c.edx);  // 00163FA3 push edx
    c.eax = c.esp + 0x18u;  // 00163FA4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00163FA8 push eax
    CallAt(c, 0x0011D820, 0x00163FAE);  // 00163FA9 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00163FAE add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00163FB3 jnz 0x00163FC4
        Push(c, 0xD33DC7A9u);  // 00163FB5 push 0xD33DC7A9
        Push(c, c.esi);  // 00163FBA push esi
        CallAt(c, R32(0x9221A4u), 0x00163FC1);  // 00163FBB call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 00163FC1 add esp, 0x08
    }
    c.ecx = c.esp + 0x14u;  // 00163FC4 lea ecx, [esp+0x14]
    Push(c, 0x824FB0u);  // 00163FC8 push 0x824FB0
    Push(c, c.ecx);  // 00163FCD push ecx
    CallAt(c, 0x0011D7C0, 0x00163FD3);  // 00163FCE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00163FD3 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 00163FD8 jnz 0x00164011
        c.ecx = R32(c.esp + 0x110u);  // 00163FDA mov ecx, [esp+0x110]
        Push(c, 0x0u);  // 00163FE1 push 0x00
        Push(c, 0x0u);  // 00163FE3 push 0x00
        c.edx = c.esp + 0x88u;  // 00163FE5 lea edx, [esp+0x88]
        Push(c, c.edx);  // 00163FEC push edx
        c.eax = c.esp + 0x20u;  // 00163FED lea eax, [esp+0x20]
        Push(c, c.eax);  // 00163FF1 push eax
        Push(c, c.ecx);  // 00163FF2 push ecx
        W32(c.esp + 0x94u, c.edi);  // 00163FF3 mov [esp+0x94], edi
        W32(c.esp + 0x98u, c.ebx);  // 00163FFA mov [esp+0x98], ebx
        W32(c.esp + 0x9Cu, c.ebp);  // 00164001 mov [esp+0x9C], ebp
        CallAt(c, R32(0x9221E0u), 0x0016400E);  // 00164008 call [0x009221E0]
        c.esp = c.esp + 0x14u;  // 0016400E add esp, 0x14
    }
    Push(c, c.esi);  // 00164011 push esi
    CallAt(c, 0x0011DB20, 0x00164017);  // 00164012 call 0x0011DB20
    c.edi = c.eax;  // 00164017 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00164019 add esp, 0x04
    if (c.edi == 0) {  // 0016401E jnz 0x00164025
        c.edi = 0x922E94u;  // 00164020 mov edi, 0x922E94
    }
    Push(c, 0x8473DD9Du);  // 00164025 push 0x8473DD9D
    c.ecx = c.edi;  // 0016402A mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00164031);  // 0016402C call 0x0011DB70
    if (c.eax == 0) {  // 00164033 jnz 0x00164047
        c.eax = R32(0x922EC0u);  // 00164035 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0016403A push eax
        Push(c, 0x8473DD9Du);  // 0016403B push 0x8473DD9D
        c.ecx = c.edi;  // 00164040 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00164047);  // 00164042 call 0x0011EA10
    }
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00164047 movss xmm1, dword ptr [esp+0x18]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax)));  // 0016404D cvtsi2ss xmm0, [eax]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00164051 subss xmm1, xmm0
    c.ecx = c.esp + 0x28u;  // 00164055 lea ecx, [esp+0x28]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 00164059 movss [esp+0x18], xmm1
    W8(c.esp + 0x104u, uint8_t(0x1u));  // 0016405F mov byte ptr [esp+0x104], 0x01
    CallAt(c, 0x0011D640, 0x0016406C);  // 00164067 call 0x0011D640
    c.ebp = R32(c.esp + 0x110u);  // 0016406C mov ebp, [esp+0x110]
loc_00164073:
    Push(c, c.ebp);  // 00164073 push ebp
    CallAt(c, R32(0x922214u), 0x0016407A);  // 00164074 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016407A add esp, 0x04
    if (c.eax != 0) goto loc_00163CB2;  // 0016407F jnz 0x00163CB2
loc_00164085:
    c.ecx = c.esp + 0x14u;  // 00164085 lea ecx, [esp+0x14]
    W32(c.esp + 0x104u, 0xFFFFFFFFu);  // 00164089 mov dword ptr [esp+0x104], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00164099);  // 00164094 call 0x0011D640
loc_00164099:
    c.ecx = R32(c.esp + 0xFCu);  // 00164099 mov ecx, [esp+0xFC]
    c.edi = Pop(c);  // 001640A0 pop edi
    c.esi = Pop(c);  // 001640A1 pop esi
    c.ebp = Pop(c);  // 001640A2 pop ebp
    W32(c.fs_base, c.ecx);  // 001640A3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001640AA pop ebx
    c.esp = c.esp + 0xF8u;  // 001640AB add esp, 0xF8
    return Ret(c);  // 001640B1 ret
}

// BroScr_WindowBreakThink (001642B0): (a window's trigger) a window that breaks set up: its broken part (its target) found and hidden, the script_origins that touch it gathered, a script_origin made at its middle when it has none, and the thread that waits for its damage started (Scr_StartThreadFunctor_20_3); an entity without its parts deleted
void BroScr_WindowBreakThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 001642B0 push 0xFFFFFFFF
    Push(c, 0x36E2D8u);  // 001642B2 push 0x36E2D8
    c.eax = R32(c.fs_base);  // 001642B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 001642BD push eax
    W32(c.fs_base, c.esp);  // 001642BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x4Cu;  // 001642C5 sub esp, 0x4C
    Push(c, c.ebx);  // 001642C8 push ebx
    Push(c, c.ebp);  // 001642C9 push ebp
    Push(c, c.esi);  // 001642CA push esi
    Push(c, c.edi);  // 001642CB push edi
    c.eax = c.esp + 0x24u;  // 001642CC lea eax, [esp+0x24]
    c.ebp = 0u;  // 001642D0 xor ebp, ebp
    Push(c, c.eax);  // 001642D2 push eax
    c.ecx = c.esp + 0x70u;  // 001642D3 lea ecx, [esp+0x70]
    W32(c.esp + 0x14u, c.ebp);  // 001642D7 mov [esp+0x14], ebp
    CallAt(c, 0x00119E50, 0x001642E0);  // 001642DB call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x24u;  // 001642E2 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 001642E6 setz bl
    CallAt(c, 0x0011D640, 0x001642EE);  // 001642E9 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 001642F0 jz 0x00164302
        c.ecx = R32(c.esp + 0x6Cu);  // 001642F2 mov ecx, [esp+0x6C]
        Push(c, c.ecx);  // 001642F6 push ecx
        CallAt(c, R32(0x922540u), 0x001642FD);  // 001642F7 call [0x00922540]
        goto loc_0016472F;  // 001642FD jmp 0x0016472F
    }
    c.edx = c.esp + 0x24u;  // 00164302 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00164306 push edx
    c.ecx = c.esp + 0x70u;  // 00164307 lea ecx, [esp+0x70]
    CallAt(c, 0x00119E50, 0x00164310);  // 0016430B call 0x00119E50
    Push(c, c.ebp);  // 00164310 push ebp
    Push(c, c.ebp);  // 00164311 push ebp
    Push(c, c.ebp);  // 00164312 push ebp
    Push(c, 0xD786B4Cu);  // 00164313 push 0xD786B4C
    Push(c, c.eax);  // 00164318 push eax
    W32(c.esp + 0x78u, c.ebp);  // 00164319 mov [esp+0x78], ebp
    CallAt(c, R32(0x9221C4u), 0x00164323);  // 0016431D call [0x009221C4]
    c.edi = c.eax;  // 00164323 mov edi, eax
    c.esp = c.esp + 0x14u;  // 00164325 add esp, 0x14
    c.ecx = c.esp + 0x24u;  // 00164328 lea ecx, [esp+0x24]
    W32(c.esp + 0x14u, c.edi);  // 0016432C mov [esp+0x14], edi
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 00164330 mov dword ptr [esp+0x64], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016433D);  // 00164338 call 0x0011D640
    Push(c, c.edi);  // 0016433D push edi
    CallAt(c, R32(0x922214u), 0x00164344);  // 0016433E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00164344 add esp, 0x04
    if (c.eax == 0) {  // 00164349 jnz 0x0016435B
        c.eax = R32(c.esp + 0x6Cu);  // 0016434B mov eax, [esp+0x6C]
        Push(c, c.eax);  // 0016434F push eax
        CallAt(c, R32(0x922540u), 0x00164356);  // 00164350 call [0x00922540]
        goto loc_0016472F;  // 00164356 jmp 0x0016472F
    }
    c.ecx = c.esp + 0x28u;  // 0016435B lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0016435F push ecx
    c.ecx = c.esp + 0x18u;  // 00164360 lea ecx, [esp+0x18]
    W32(c.esp + 0x1Cu, c.ebp);  // 00164364 mov [esp+0x1C], ebp
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00164368 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00119E50, 0x00164372);  // 0016436D call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.esi = 0x1u;  // 00164374 mov esi, 0x01
    W32(c.esp + 0x64u, c.esi);  // 00164379 mov [esp+0x64], esi
    W32(c.esp + 0x10u, c.esi);  // 0016437D mov [esp+0x10], esi
    if (ua == ub) goto loc_001643C6;  // 00164381 jz 0x001643C6
    c.edx = c.esp + 0x20u;  // 00164383 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00164387 push edx
    c.ecx = c.esp + 0x18u;  // 00164388 lea ecx, [esp+0x18]
    CallAt(c, 0x00119E50, 0x00164391);  // 0016438C call 0x00119E50
    Push(c, c.ebp);  // 00164391 push ebp
    Push(c, c.ebp);  // 00164392 push ebp
    Push(c, c.ebp);  // 00164393 push ebp
    Push(c, 0xD786B4Cu);  // 00164394 push 0xD786B4C
    Push(c, c.eax);  // 00164399 push eax
    W32(c.esp + 0x78u, 0x2u);  // 0016439A mov dword ptr [esp+0x78], 0x02
    W32(c.esp + 0x24u, 0x3u);  // 001643A2 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x9221C4u), 0x001643B0);  // 001643AA call [0x009221C4]
    Push(c, c.eax);  // 001643B0 push eax
    W32(c.esp + 0x30u, c.eax);  // 001643B1 mov [esp+0x30], eax
    CallAt(c, R32(0x922214u), 0x001643BB);  // 001643B5 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 001643BB add esp, 0x18
    if (c.eax == 0) goto loc_001643C6;  // 001643C0 jz 0x001643C6
    SetLow8(c.ebx, 0u);  // 001643C2 xor bl, bl
    goto loc_001643C8;  // 001643C4 jmp 0x001643C8
loc_001643C6:
    SetLow8(c.ebx, 0x1u);  // 001643C6 mov bl, 0x01
loc_001643C8:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x2u;
    W32(c.esp + 0x64u, c.esi);  // 001643CD mov [esp+0x64], esi
    if ((ua & ub) != 0) {  // 001643D1 jz 0x001643E7
        c.eax = R32(c.esp + 0x10u);  // 001643D3 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFDu;  // 001643D7 and eax, 0xFFFFFFFD
        c.ecx = c.esp + 0x20u;  // 001643DA lea ecx, [esp+0x20]
        W32(c.esp + 0x10u, c.eax);  // 001643DE mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x001643E7);  // 001643E2 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x1u;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 001643EC mov dword ptr [esp+0x64], 0xFFFFFFFF
    if ((ua & ub) != 0) {  // 001643F4 jz 0x0016440A
        c.eax = R32(c.esp + 0x10u);  // 001643F6 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFEu;  // 001643FA and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x28u;  // 001643FD lea ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.eax);  // 00164401 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x0016440A);  // 00164405 call 0x0011D640
    }
    if ((c.ebx & 0xFF) != 0) {  // 0016440C jz 0x00164413
        W8(c.esp + 0x24u, uint8_t(0x0u));  // 0016440E mov byte ptr [esp+0x24], 0x00
    }
    c.eax = R32(c.esp + 0x6Cu);  // 00164413 mov eax, [esp+0x6C]
    Push(c, c.eax);  // 00164417 push eax
    CallAt(c, R32(0x922644u), 0x0016441E);  // 00164418 call [0x00922644]
    Push(c, c.edi);  // 0016441E push edi
    CallAt(c, R32(0x922650u), 0x00164425);  // 0016441F call [0x00922650]
    c.esp = c.esp + 0x8u;  // 00164425 add esp, 0x08
    c.ecx = c.esp + 0x28u;  // 00164428 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0016442C push ecx
    c.ecx = c.esp + 0x70u;  // 0016442D lea ecx, [esp+0x70]
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 00164431 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x0011A0D0, 0x0016443B);  // 00164436 call 0x0011A0D0
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x28u;  // 0016443D lea ecx, [esp+0x28]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 00164441 setnz bl
    CallAt(c, 0x0011D640, 0x00164449);  // 00164444 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0016444B jz 0x00164452
        W8(c.esp + 0x20u, uint8_t(0x1u));  // 0016444D mov byte ptr [esp+0x20], 0x01
    }
    W32(c.esp + 0x38u, c.ebp);  // 00164452 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 00164456 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0016445A mov [esp+0x40], ebp
    W32(c.esp + 0x64u, 0x3u);  // 0016445E mov dword ptr [esp+0x64], 0x03
    W32(c.esp + 0x2Cu, c.ebp);  // 00164466 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0016446A mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0016446E mov [esp+0x34], ebp
    Push(c, 0x83AB88u);  // 00164472 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 00164477 lea ecx, [esp+0x20]
    W8(c.esp + 0x68u, uint8_t(0x4u));  // 0016447B mov byte ptr [esp+0x68], 0x04
    CallAt(c, 0x0011EB50, 0x00164485);  // 00164480 call 0x0011EB50
    Push(c, c.ebp);  // 00164485 push ebp
    c.edx = c.esp + 0x30u;  // 00164486 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0016448A push edx
    c.eax = 0xA106E9BDu;  // 0016448B mov eax, 0xA106E9BD
    Push(c, c.eax);  // 00164490 push eax
    c.eax = c.esp + 0x28u;  // 00164491 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00164495 push eax
    W8(c.esp + 0x74u, uint8_t(0x5u));  // 00164496 mov byte ptr [esp+0x74], 0x05
    CallAt(c, 0x0011F5D0, 0x001644A0);  // 0016449B call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001644A0 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 001644A3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 001644A7 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x001644B1);  // 001644AC call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 001644B1 mov eax, [esp+0x34]
    c.ecx = 0u;  // 001644B5 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 001644B9 setnle cl
    if (c.ecx == c.ebp) goto loc_00164626;  // 001644BE jz 0x00164626
    c.edi = 0u;  // 001644C4 xor edi, edi
loc_001644C6:
    c.ebx = c.esi - 0x1u;  // 001644C6 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 001644CB jnb 0x001644D6
        c.ecx = R32(c.esp + 0x2Cu);  // 001644CD mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 001644D1 lea eax, [edi+ecx*1]
        goto loc_001644EA;  // 001644D4 jmp 0x001644EA
    }
    c.edx = c.esi + 0x3u;  // 001644D6 lea edx, [esi+0x03]
    Push(c, c.edx);  // 001644D9 push edx
    Push(c, c.esi);  // 001644DA push esi
    c.ecx = c.esp + 0x34u;  // 001644DB lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001644E4);  // 001644DF call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 001644E4 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 001644E8 add eax, edi
loc_001644EA:
    c.eax = R32(c.eax);  // 001644EA mov eax, [eax]
    c.ecx = R32(c.esp + 0x6Cu);  // 001644EC mov ecx, [esp+0x6C]
    Push(c, c.eax);  // 001644F0 push eax
    Push(c, c.ecx);  // 001644F1 push ecx
    CallAt(c, R32(0x922530u), 0x001644F8);  // 001644F2 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 001644F8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_001645FC;  // 001644FD jz 0x001645FC
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x20u)));  // 00164503 mov al, byte ptr [esp+0x20]
    if ((c.eax & 0xFF) == 0) goto loc_00164582;  // 00164509 jz 0x00164582
    c.edx = c.esp + 0x1Cu;  // 0016450B lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0016450F push edx
    c.ecx = c.esp + 0x70u;  // 00164510 lea ecx, [esp+0x70]
    CallAt(c, 0x0011A0D0, 0x00164519);  // 00164514 call 0x0011A0D0
    c.ebp = c.eax;  // 00164519 mov ebp, eax
    c.ecx = R32(c.esp + 0x10u);  // 0016451B mov ecx, [esp+0x10]
    c.eax = R32(c.esp + 0x34u);  // 0016451F mov eax, [esp+0x34]
    c.ecx = c.ecx | 0x4u;  // 00164523 or ecx, 0x04
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x64u, uint8_t(0x6u));  // 00164528 mov byte ptr [esp+0x64], 0x06
    W32(c.esp + 0x10u, c.ecx);  // 0016452D mov [esp+0x10], ecx
    if (ua < ub) {  // 00164531 jnb 0x0016453C
        c.eax = R32(c.esp + 0x2Cu);  // 00164533 mov eax, [esp+0x2C]
        c.ecx = c.edi + c.eax * 1;  // 00164537 lea ecx, [edi+eax*1]
        goto loc_00164551;  // 0016453A jmp 0x00164551
    }
    c.ecx = c.esi + 0x3u;  // 0016453C lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0016453F push ecx
    Push(c, c.esi);  // 00164540 push esi
    c.ecx = c.esp + 0x34u;  // 00164541 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0016454A);  // 00164545 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0016454A mov edx, [esp+0x2C]
    c.ecx = c.edi + c.edx * 1;  // 0016454E lea ecx, [edi+edx*1]
loc_00164551:
    c.eax = c.esp + 0x28u;  // 00164551 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00164555 push eax
    CallAt(c, 0x00119EF0, 0x0016455B);  // 00164556 call 0x00119EF0
    c.edx = R32(c.esp + 0x10u);  // 0016455B mov edx, [esp+0x10]
    c.edx = c.edx | 0x8u;  // 0016455F or edx, 0x08
    Push(c, c.ebp);  // 00164562 push ebp
    Push(c, c.eax);  // 00164563 push eax
    W32(c.esp + 0x6Cu, 0x7u);  // 00164564 mov dword ptr [esp+0x6C], 0x07
    W32(c.esp + 0x18u, c.edx);  // 0016456C mov [esp+0x18], edx
    CallAt(c, 0x0011D820, 0x00164575);  // 00164570 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 00164575 add esp, 0x08
    c.ebp = 0u;  // 00164578 xor ebp, ebp
    if ((c.eax & 0xFF) == 0) goto loc_00164582;  // 0016457C jz 0x00164582
    SetLow8(c.ebx, 0x1u);  // 0016457E mov bl, 0x01
    goto loc_00164584;  // 00164580 jmp 0x00164584
loc_00164582:
    SetLow8(c.ebx, 0u);  // 00164582 xor bl, bl
loc_00164584:
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x8u;
    W32(c.esp + 0x64u, 0x6u);  // 00164589 mov dword ptr [esp+0x64], 0x06
    if ((ua & ub) != 0) {  // 00164591 jz 0x001645A7
        c.eax = R32(c.esp + 0x10u);  // 00164593 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFF7u;  // 00164597 and eax, 0xFFFFFFF7
        c.ecx = c.esp + 0x28u;  // 0016459A lea ecx, [esp+0x28]
        W32(c.esp + 0x10u, c.eax);  // 0016459E mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x001645A7);  // 001645A2 call 0x0011D640
    }
    ua = uint32_t(R8(c.esp + 0x10u)); ub = 0x4u;
    W32(c.esp + 0x64u, 0x4u);  // 001645AC mov dword ptr [esp+0x64], 0x04
    if ((ua & ub) != 0) {  // 001645B4 jz 0x001645CA
        c.eax = R32(c.esp + 0x10u);  // 001645B6 mov eax, [esp+0x10]
        c.eax = c.eax & 0xFFFFFFFBu;  // 001645BA and eax, 0xFFFFFFFB
        c.ecx = c.esp + 0x1Cu;  // 001645BD lea ecx, [esp+0x1C]
        W32(c.esp + 0x10u, c.eax);  // 001645C1 mov [esp+0x10], eax
        CallAt(c, 0x0011D640, 0x001645CA);  // 001645C5 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x34u);  // 001645CA mov ecx, [esp+0x34]
    c.eax = c.esi - 0x1u;  // 001645CE lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 001645D3 jnb 0x001645DE
        c.ecx = R32(c.esp + 0x2Cu);  // 001645D5 mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 001645D9 lea eax, [edi+ecx*1]
        goto loc_001645F2;  // 001645DC jmp 0x001645F2
    }
    c.edx = c.esi + 0x3u;  // 001645DE lea edx, [esi+0x03]
    Push(c, c.edx);  // 001645E1 push edx
    c.ecx = c.esp + 0x30u;  // 001645E2 lea ecx, [esp+0x30]
    Push(c, c.esi);  // 001645E6 push esi
    CallAt(c, 0x00015A90, 0x001645EC);  // 001645E7 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 001645EC mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 001645F0 add eax, edi
loc_001645F2:
    c.ecx = c.esp + 0x38u;  // 001645F2 lea ecx, [esp+0x38]
    Push(c, c.eax);  // 001645F6 push eax
    CallAt(c, 0x00015B50, 0x001645FC);  // 001645F7 call 0x00015B50
loc_001645FC:
    c.eax = R32(c.esp + 0x34u);  // 001645FC mov eax, [esp+0x34]
    c.esi = c.esi + 1u;  // 00164600 inc esi
    c.edx = 0u;  // 00164601 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 00164603 lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00164606 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0016460B setl dl
    c.ecx = c.edx;  // 0016460E mov ecx, edx
    if (c.ecx != c.ebp) goto loc_001644C6;  // 00164612 jnz 0x001644C6
    ua = R32(c.esp + 0x40u); ub = c.ebp;
    c.edi = R32(c.esp + 0x14u);  // 0016461C mov edi, [esp+0x14]
    if (ua != ub) goto loc_001646AF;  // 00164620 jnz 0x001646AF
loc_00164626:
    Push(c, 0x83AB88u);  // 00164626 push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 0016462B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00164634);  // 0016462F call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 00164634 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x6Cu);  // 0016463C mov ecx, [esp+0x6C]
    c.eax = c.esp + 0x44u;  // 00164640 lea eax, [esp+0x44]
    Push(c, c.eax);  // 00164644 push eax
    Push(c, c.ecx);  // 00164645 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x8u));  // 00164646 mov byte ptr [esp+0x6C], 0x08
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0016464B movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00164651 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00164657 movss [esp+0x54], xmm0
    CallAt(c, R32(0x922524u), 0x00164663);  // 0016465D call [0x00922524]
    c.edx = R32(c.esp + 0x4Cu);  // 00164663 mov edx, [esp+0x4C]
    c.eax = R32(c.esp + 0x50u);  // 00164667 mov eax, [esp+0x50]
    c.ecx = R32(c.esp + 0x54u);  // 0016466B mov ecx, [esp+0x54]
    W32(c.esp + 0x58u, c.edx);  // 0016466F mov [esp+0x58], edx
    Push(c, c.ebp);  // 00164673 push ebp
    c.edx = c.esp + 0x5Cu;  // 00164674 lea edx, [esp+0x5C]
    W32(c.esp + 0x60u, c.eax);  // 00164678 mov [esp+0x60], eax
    Push(c, c.edx);  // 0016467C push edx
    c.eax = c.esp + 0x2Cu;  // 0016467D lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00164681 push eax
    W32(c.esp + 0x6Cu, c.ecx);  // 00164682 mov [esp+0x6C], ecx
    CallAt(c, R32(0x9222F0u), 0x0016468C);  // 00164686 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0016468C add esp, 0x14
    c.ecx = c.esp + 0x28u;  // 0016468F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00164693 push ecx
    c.ecx = c.esp + 0x3Cu;  // 00164694 lea ecx, [esp+0x3C]
    W32(c.esp + 0x2Cu, c.eax);  // 00164698 mov [esp+0x2C], eax
    CallAt(c, 0x00015B50, 0x001646A1);  // 0016469C call 0x00015B50
    c.ecx = c.esp + 0x1Cu;  // 001646A1 lea ecx, [esp+0x1C]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 001646A5 mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011D640, 0x001646AF);  // 001646AA call 0x0011D640
loc_001646AF:
    Push(c, c.edi);  // 001646AF push edi
    CallAt(c, R32(0x922564u), 0x001646B6);  // 001646B0 call [0x00922564]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 001646B6 mov al, byte ptr [esp+0x28]
    c.esp = c.esp + 0x4u;  // 001646BA add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 001646BF jz 0x001646D6
        c.esi = R32(c.esp + 0x18u);  // 001646C1 mov esi, [esp+0x18]
        Push(c, c.esi);  // 001646C5 push esi
        CallAt(c, R32(0x922568u), 0x001646CC);  // 001646C6 call [0x00922568]
        Push(c, c.esi);  // 001646CC push esi
        CallAt(c, R32(0x9227C0u), 0x001646D3);  // 001646CD call [0x009227C0]
        c.esp = c.esp + 0x8u;  // 001646D3 add esp, 0x08
    }
    c.edx = c.esp + 0x38u;  // 001646D6 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001646DA push edx
    c.edx = R32(c.esp + 0x70u);  // 001646DB mov edx, [esp+0x70]
    c.eax = c.esp + 0x1Cu;  // 001646DF lea eax, [esp+0x1C]
    Push(c, c.eax);  // 001646E3 push eax
    c.ecx = c.esp + 0x1Cu;  // 001646E4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 001646E8 push ecx
    Push(c, c.ecx);  // 001646E9 push ecx
    c.eax = c.esp;  // 001646EA mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 001646EC mov [esp+0x38], esp
    Push(c, 0x15E4C0u);  // 001646F0 push 0x15E4C0
    Push(c, c.ebp);  // 001646F5 push ebp
    Push(c, c.ebp);  // 001646F6 push ebp
    Push(c, c.ebp);  // 001646F7 push ebp
    Push(c, c.ebp);  // 001646F8 push ebp
    W32(c.eax, c.edx);  // 001646F9 mov [eax], edx
    CallAt(c, 0x0017CCC0, 0x00164700);  // 001646FB call 0x0017CCC0
    c.eax = R32(c.esp + 0x50u);  // 00164700 mov eax, [esp+0x50]
    c.esp = c.esp + 0x24u;  // 00164704 add esp, 0x24
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x64u, uint8_t(0x3u));  // 00164709 mov byte ptr [esp+0x64], 0x03
    if (ua != ub) {  // 0016470E jz 0x00164719
        Push(c, c.eax);  // 00164710 push eax
        CallAt(c, 0x002F5E10, 0x00164716);  // 00164711 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00164716 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x38u);  // 00164719 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x64u, 0xFFFFFFFFu);  // 0016471F mov dword ptr [esp+0x64], 0xFFFFFFFF
    if (ua == ub) goto loc_00164732;  // 00164727 jz 0x00164732
    Push(c, c.eax);  // 00164729 push eax
    CallAt(c, 0x002F5E10, 0x0016472F);  // 0016472A call 0x002F5E10
loc_0016472F:
    c.esp = c.esp + 0x4u;  // 0016472F add esp, 0x04
loc_00164732:
    c.ecx = R32(c.esp + 0x5Cu);  // 00164732 mov ecx, [esp+0x5C]
    c.edi = Pop(c);  // 00164736 pop edi
    c.esi = Pop(c);  // 00164737 pop esi
    c.ebp = Pop(c);  // 00164738 pop ebp
    W32(c.fs_base, c.ecx);  // 00164739 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00164740 pop ebx
    c.esp = c.esp + 0x58u;  // 00164741 add esp, 0x58
    return Ret(c);  // 00164744 ret
}

// BroScr_StartLoopingFx (00164750): the level's looping effects started: the entities named _fx_looping gathered, each one's effect (script_fxid) started at its place toward its target or upward with its delay, by a thread, and the entity deleted
void BroScr_StartLoopingFx(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00164750 push 0xFFFFFFFF
    Push(c, 0x36E308u);  // 00164752 push 0x36E308
    c.eax = R32(c.fs_base);  // 00164757 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016475D push eax
    W32(c.fs_base, c.esp);  // 0016475E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 00164765 sub esp, 0x9C
    Push(c, c.ebx);  // 0016476B push ebx
    Push(c, c.ebp);  // 0016476C push ebp
    c.ebp = 0u;  // 0016476D xor ebp, ebp
    Push(c, c.esi);  // 0016476F push esi
    Push(c, c.edi);  // 00164770 push edi
    W32(c.esp + 0x10u, c.ebp);  // 00164771 mov [esp+0x10], ebp
    W32(c.esp + 0x14u, c.ebp);  // 00164775 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 00164779 mov [esp+0x18], ebp
    Push(c, c.ebp);  // 0016477D push ebp
    W32(c.esp + 0xB8u, c.ebp);  // 0016477E mov [esp+0xB8], ebp
    CallAt(c, 0x0011E540, 0x0016478A);  // 00164785 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 0016478A add esp, 0x04
    Push(c, 0x8253F4u);  // 0016478D push 0x8253F4
    c.ecx = c.esp + 0x30u;  // 00164792 lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0016479B);  // 00164796 call 0x0011EB50
    Push(c, c.ebp);  // 0016479B push ebp
    c.ecx = c.esp + 0x14u;  // 0016479C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 001647A0 push ecx
    c.eax = 0xD786B4Cu;  // 001647A1 mov eax, 0xD786B4C
    Push(c, c.eax);  // 001647A6 push eax
    c.edx = c.esp + 0x38u;  // 001647A7 lea edx, [esp+0x38]
    Push(c, c.edx);  // 001647AB push edx
    W8(c.esp + 0xC4u, uint8_t(0x1u));  // 001647AC mov byte ptr [esp+0xC4], 0x01
    CallAt(c, 0x0011F5D0, 0x001647B9);  // 001647B4 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001647B9 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 001647BC lea ecx, [esp+0x2C]
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 001647C0 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x001647CD);  // 001647C8 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 001647CD mov ecx, [esp+0x18]
    c.eax = 0u;  // 001647D1 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001647D5 setnle al
    if (c.eax == c.ebp) goto loc_00164DEA;  // 001647DA jz 0x00164DEA
    c.edi = 0u;  // 001647E0 xor edi, edi
    c.esi = 0x1u;  // 001647E2 mov esi, 0x01
loc_001647E7:
    c.ebx = c.esi - 0x1u;  // 001647E7 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 001647EC jnb 0x001647F6
        c.eax = R32(c.esp + 0x10u);  // 001647EE mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 001647F2 add eax, edi
        goto loc_0016480B;  // 001647F4 jmp 0x0016480B
    }
    c.ecx = c.esi + 0x3u;  // 001647F6 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001647F9 push ecx
    Push(c, c.esi);  // 001647FA push esi
    c.ecx = c.esp + 0x18u;  // 001647FB lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164804);  // 001647FF call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164804 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00164808 lea eax, [edi+edx*1]
loc_0016480B:
    c.eax = R32(c.eax);  // 0016480B mov eax, [eax]
    Push(c, c.ecx);  // 0016480D push ecx
    c.ecx = c.esp;  // 0016480E mov ecx, esp
    W32(c.ecx, c.eax);  // 00164810 mov [ecx], eax
    c.ecx = c.esp + 0x36u;  // 00164812 lea ecx, [esp+0x36]
    W32(c.esp + 0x24u, c.esp);  // 00164816 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0016481A push ecx
    CallAt(c, 0x00197550, 0x00164820);  // 0016481B call 0x00197550
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00164820 mov cl, byte ptr [eax]
    c.eax = R32(c.esp + 0x20u);  // 00164822 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00164826 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00164B15;  // 0016482B jz 0x00164B15
    if (c.ebx < c.eax) {  // 00164833 jnb 0x0016483E
        c.edx = R32(c.esp + 0x10u);  // 00164835 mov edx, [esp+0x10]
        c.ecx = c.edi + c.edx * 1;  // 00164839 lea ecx, [edi+edx*1]
        goto loc_00164852;  // 0016483C jmp 0x00164852
    }
    c.eax = c.esi + 0x3u;  // 0016483E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00164841 push eax
    Push(c, c.esi);  // 00164842 push esi
    c.ecx = c.esp + 0x18u;  // 00164843 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x0016484C);  // 00164847 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 0016484C mov ecx, [esp+0x10]
    c.ecx = c.ecx + c.edi;  // 00164850 add ecx, edi
loc_00164852:
    c.edx = c.esp + 0x2Cu;  // 00164852 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00164856 push edx
    CallAt(c, 0x00119E50, 0x0016485C);  // 00164857 call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x2Cu;  // 0016485E lea ecx, [esp+0x2C]
    W8(c.esp + 0x1Fu, uint8_t((ua != ub) ? 1u : 0u));  // 00164862 setnz byte ptr [esp+0x1F]
    CallAt(c, 0x0011D640, 0x0016486C);  // 00164867 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Fu)));  // 0016486C mov al, byte ptr [esp+0x1F]
    if ((c.eax & 0xFF) == 0) goto loc_00164A04;  // 00164872 jz 0x00164A04
    if (c.ebx < R32(c.esp + 0x18u)) {  // 0016487C jnb 0x00164887
        c.eax = R32(c.esp + 0x10u);  // 0016487E mov eax, [esp+0x10]
        c.ecx = c.edi + c.eax * 1;  // 00164882 lea ecx, [edi+eax*1]
        goto loc_0016489C;  // 00164885 jmp 0x0016489C
    }
    c.ecx = c.esi + 0x3u;  // 00164887 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0016488A push ecx
    Push(c, c.esi);  // 0016488B push esi
    c.ecx = c.esp + 0x18u;  // 0016488C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164895);  // 00164890 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164895 mov edx, [esp+0x10]
    c.ecx = c.edi + c.edx * 1;  // 00164899 lea ecx, [edi+edx*1]
loc_0016489C:
    c.eax = c.esp + 0x6Cu;  // 0016489C lea eax, [esp+0x6C]
    Push(c, c.eax);  // 001648A0 push eax
    CallAt(c, 0x00119E50, 0x001648A6);  // 001648A1 call 0x00119E50
    Push(c, c.ebp);  // 001648A6 push ebp
    Push(c, c.ebp);  // 001648A7 push ebp
    Push(c, c.ebp);  // 001648A8 push ebp
    Push(c, 0xD786B4Cu);  // 001648A9 push 0xD786B4C
    Push(c, c.eax);  // 001648AE push eax
    W8(c.esp + 0xC8u, uint8_t(0x2u));  // 001648AF mov byte ptr [esp+0xC8], 0x02
    CallAt(c, R32(0x9221C4u), 0x001648BD);  // 001648B7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 001648BD add esp, 0x14
    c.ecx = c.esp + 0x6Cu;  // 001648C0 lea ecx, [esp+0x6C]
    c.ebp = c.eax;  // 001648C4 mov ebp, eax
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 001648C6 mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x001648D3);  // 001648CE call 0x0011D640
    c.ecx = c.esp + 0x94u;  // 001648D3 lea ecx, [esp+0x94]
    Push(c, c.ebp);  // 001648DA push ebp
    Push(c, c.ecx);  // 001648DB push ecx
    CallAt(c, R32(0x922B20u), 0x001648E2);  // 001648DC call [0x00922B20]
    c.edx = R32(c.eax);  // 001648E2 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 001648E4 mov ecx, [eax+0x04]
    LoadSS(c, 0, R32(0x922EACu));  // 001648E7 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x3Cu, c.edx);  // 001648EF mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 001648F3 mov edx, [eax+0x08]
    c.eax = R32(0x922EB4u);  // 001648F6 mov eax, [0x00922EB4]
    W32(c.esp + 0x28u, c.eax);  // 001648FB mov [esp+0x28], eax
    W32(c.esp + 0x30u, c.eax);  // 001648FF mov [esp+0x30], eax
    c.eax = R32(c.esp + 0x20u);  // 00164903 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 00164907 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x38u, c.ecx);  // 0016490C mov [esp+0x38], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00164910 mov [esp+0x3C], edx
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 00164914 movss [esp+0x74], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0016491A movss [esp+0x54], xmm0
    if (ua < ub) {  // 00164920 jnb 0x0016492A
        c.eax = R32(c.esp + 0x10u);  // 00164922 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00164926 add eax, edi
        goto loc_0016493F;  // 00164928 jmp 0x0016493F
    }
    c.ecx = c.esi + 0x3u;  // 0016492A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0016492D push ecx
    Push(c, c.esi);  // 0016492E push esi
    c.ecx = c.esp + 0x18u;  // 0016492F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164938);  // 00164933 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164938 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 0016493C lea eax, [edi+edx*1]
loc_0016493F:
    c.eax = R32(c.eax);  // 0016493F mov eax, [eax]
    Push(c, c.ecx);  // 00164941 push ecx
    c.ecx = c.esp;  // 00164942 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00164944 mov [esp+0x28], esp
    W32(c.ecx, c.eax);  // 00164948 mov [ecx], eax
    CallAt(c, 0x00197520, 0x0016494F);  // 0016494A call 0x00197520
    W32(c.esp + 0x28u, c.eax);  // 0016494F mov [esp+0x28], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00164953 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00164957 add esp, 0x04
    if (c.ebx < c.eax) {  // 0016495C jnb 0x00164967
        c.ecx = R32(c.esp + 0x10u);  // 0016495E mov ecx, [esp+0x10]
        c.eax = c.edi + c.ecx * 1;  // 00164962 lea eax, [edi+ecx*1]
        goto loc_0016497B;  // 00164965 jmp 0x0016497B
    }
    c.edx = c.esi + 0x3u;  // 00164967 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0016496A push edx
    Push(c, c.esi);  // 0016496B push esi
    c.ecx = c.esp + 0x18u;  // 0016496C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164975);  // 00164970 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00164975 mov eax, [esp+0x10]
    c.eax = c.eax + c.edi;  // 00164979 add eax, edi
loc_0016497B:
    c.ecx = R32(c.esp + 0x24u);  // 0016497B mov ecx, [esp+0x24]
    c.ebp = R32(c.eax);  // 0016497F mov ebp, [eax]
    Push(c, c.ecx);  // 00164981 push ecx
    c.edx = c.esp + 0x88u;  // 00164982 lea edx, [esp+0x88]
    Push(c, c.edx);  // 00164989 push edx
    CallAt(c, 0x0011D8B0, 0x0016498F);  // 0016498A call 0x0011D8B0
    Push(c, 0x2Cu);  // 0016498F push 0x2C
    c.ebx = c.eax;  // 00164991 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00164999);  // 00164993 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00164999 add esp, 0x0C
    if (c.eax == 0) goto loc_001649EA;  // 0016499E jz 0x001649EA
    W32(c.eax, 0x824458u);  // 001649A0 mov dword ptr [eax], 0x824458
    W32(c.eax + 0x4u, 0x15F720u);  // 001649A6 mov dword ptr [eax+0x04], 0x15F720
    W32(c.eax + 0x8u, c.ebp);  // 001649AD mov [eax+0x08], ebp
    c.ecx = R32(c.ebx);  // 001649B0 mov ecx, [ebx]
    W32(c.eax + 0xCu, c.ecx);  // 001649B2 mov [eax+0x0C], ecx
    c.ecx = R32(c.esp + 0x34u);  // 001649B5 mov ecx, [esp+0x34]
    c.edx = c.eax + 0x10u;  // 001649B9 lea edx, [eax+0x10]
    W32(c.edx, c.ecx);  // 001649BC mov [edx], ecx
    c.ecx = R32(c.esp + 0x38u);  // 001649BE mov ecx, [esp+0x38]
    W32(c.edx + 0x4u, c.ecx);  // 001649C2 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 001649C5 mov ecx, [esp+0x3C]
    W32(c.edx + 0x8u, c.ecx);  // 001649C9 mov [edx+0x08], ecx
    c.edx = R32(c.esp + 0x28u);  // 001649CC mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x54u);  // 001649D0 mov ecx, [esp+0x54]
    W32(c.eax + 0x1Cu, c.edx);  // 001649D4 mov [eax+0x1C], edx
    c.edx = R32(c.esp + 0x20u);  // 001649D7 mov edx, [esp+0x20]
    W32(c.eax + 0x20u, c.ecx);  // 001649DB mov [eax+0x20], ecx
    c.ecx = R32(c.esp + 0x74u);  // 001649DE mov ecx, [esp+0x74]
    W32(c.eax + 0x24u, c.edx);  // 001649E2 mov [eax+0x24], edx
    W32(c.eax + 0x28u, c.ecx);  // 001649E5 mov [eax+0x28], ecx
    goto loc_001649EC;  // 001649E8 jmp 0x001649EC
loc_001649EA:
    c.eax = 0u;  // 001649EA xor eax, eax
loc_001649EC:
    Push(c, 0x0u);  // 001649EC push 0x00
    Push(c, c.eax);  // 001649EE push eax
    Push(c, c.ebp);  // 001649EF push ebp
    Push(c, 0x0u);  // 001649F0 push 0x00
    Push(c, 0x0u);  // 001649F2 push 0x00
    Push(c, 0x0u);  // 001649F4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x001649FC);  // 001649F6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 001649FC add esp, 0x18
    goto loc_00164DCC;  // 001649FF jmp 0x00164DCC
loc_00164A04:
    c.eax = R32(0x922EB4u);  // 00164A04 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x922EACu));  // 00164A09 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x24u, c.eax);  // 00164A11 mov [esp+0x24], eax
    W32(c.esp + 0x28u, c.eax);  // 00164A15 mov [esp+0x28], eax
    ua = c.ebx; ub = R32(c.esp + 0x18u);
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00164A1D movss [esp+0x4C], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00164A23 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00164A29 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 00164A31 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 00164A37 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00164A3D movss [esp+0x68], xmm0
    if (ua < ub) {  // 00164A43 jnb 0x00164A4E
        c.edx = R32(c.esp + 0x10u);  // 00164A45 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 00164A49 lea eax, [edi+edx*1]
        goto loc_00164A63;  // 00164A4C jmp 0x00164A63
    }
    c.eax = c.esi + 0x3u;  // 00164A4E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00164A51 push eax
    Push(c, c.esi);  // 00164A52 push esi
    c.ecx = c.esp + 0x18u;  // 00164A53 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164A5C);  // 00164A57 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 00164A5C mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 00164A60 lea eax, [edi+ecx*1]
loc_00164A63:
    c.edx = R32(c.eax);  // 00164A63 mov edx, [eax]
    Push(c, c.ecx);  // 00164A65 push ecx
    c.ecx = c.esp;  // 00164A66 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00164A68 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 00164A6C mov [ecx], edx
    CallAt(c, 0x00197520, 0x00164A73);  // 00164A6E call 0x00197520
    W32(c.esp + 0x24u, c.eax);  // 00164A73 mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00164A77 mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00164A7B add esp, 0x04
    if (c.ebx < c.eax) {  // 00164A80 jnb 0x00164A8A
        c.eax = R32(c.esp + 0x10u);  // 00164A82 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00164A86 add eax, edi
        goto loc_00164A9F;  // 00164A88 jmp 0x00164A9F
    }
    c.ecx = c.esi + 0x3u;  // 00164A8A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00164A8D push ecx
    Push(c, c.esi);  // 00164A8E push esi
    c.ecx = c.esp + 0x18u;  // 00164A8F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164A98);  // 00164A93 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164A98 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00164A9C lea eax, [edi+edx*1]
loc_00164A9F:
    c.ebp = R32(c.eax);  // 00164A9F mov ebp, [eax]
    c.eax = R32(c.esp + 0x20u);  // 00164AA1 mov eax, [esp+0x20]
    Push(c, c.eax);  // 00164AA5 push eax
    c.ecx = c.esp + 0x8Cu;  // 00164AA6 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 00164AAD push ecx
    CallAt(c, 0x0011D8B0, 0x00164AB3);  // 00164AAE call 0x0011D8B0
    Push(c, 0x2Cu);  // 00164AB3 push 0x2C
    c.ebx = c.eax;  // 00164AB5 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x00164ABD);  // 00164AB7 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00164ABD add esp, 0x0C
    if (c.eax == 0) goto loc_001649EA;  // 00164AC2 jz 0x001649EA
    W32(c.eax, 0x824458u);  // 00164AC8 mov dword ptr [eax], 0x824458
    W32(c.eax + 0x4u, 0x15F720u);  // 00164ACE mov dword ptr [eax+0x04], 0x15F720
    W32(c.eax + 0x8u, c.ebp);  // 00164AD5 mov [eax+0x08], ebp
    c.edx = R32(c.ebx);  // 00164AD8 mov edx, [ebx]
    W32(c.eax + 0xCu, c.edx);  // 00164ADA mov [eax+0x0C], edx
    c.edx = R32(c.esp + 0x60u);  // 00164ADD mov edx, [esp+0x60]
    c.ecx = c.eax + 0x10u;  // 00164AE1 lea ecx, [eax+0x10]
    W32(c.ecx, c.edx);  // 00164AE4 mov [ecx], edx
    c.edx = R32(c.esp + 0x64u);  // 00164AE6 mov edx, [esp+0x64]
    W32(c.ecx + 0x4u, c.edx);  // 00164AEA mov [ecx+0x04], edx
    c.edx = R32(c.esp + 0x68u);  // 00164AED mov edx, [esp+0x68]
    W32(c.ecx + 0x8u, c.edx);  // 00164AF1 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x28u);  // 00164AF4 mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x58u);  // 00164AF8 mov edx, [esp+0x58]
    W32(c.eax + 0x1Cu, c.ecx);  // 00164AFC mov [eax+0x1C], ecx
    c.ecx = R32(c.esp + 0x24u);  // 00164AFF mov ecx, [esp+0x24]
    W32(c.eax + 0x20u, c.edx);  // 00164B03 mov [eax+0x20], edx
    c.edx = R32(c.esp + 0x4Cu);  // 00164B06 mov edx, [esp+0x4C]
    W32(c.eax + 0x24u, c.ecx);  // 00164B0A mov [eax+0x24], ecx
    W32(c.eax + 0x28u, c.edx);  // 00164B0D mov [eax+0x28], edx
    goto loc_001649EC;  // 00164B10 jmp 0x001649EC
loc_00164B15:
    if (c.ebx < c.eax) {  // 00164B17 jnb 0x00164B21
        c.eax = R32(c.esp + 0x10u);  // 00164B19 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00164B1D add eax, edi
        goto loc_00164B36;  // 00164B1F jmp 0x00164B36
    }
    c.ecx = c.esi + 0x3u;  // 00164B21 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00164B24 push ecx
    Push(c, c.esi);  // 00164B25 push esi
    c.ecx = c.esp + 0x18u;  // 00164B26 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164B2F);  // 00164B2A call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164B2F mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00164B33 lea eax, [edi+edx*1]
loc_00164B36:
    c.eax = R32(c.eax);  // 00164B36 mov eax, [eax]
    Push(c, c.ecx);  // 00164B38 push ecx
    c.ecx = c.esp;  // 00164B39 mov ecx, esp
    W32(c.ecx, c.eax);  // 00164B3B mov [ecx], eax
    c.ecx = c.esp + 0x37u;  // 00164B3D lea ecx, [esp+0x37]
    W32(c.esp + 0x24u, c.esp);  // 00164B41 mov [esp+0x24], esp
    Push(c, c.ecx);  // 00164B45 push ecx
    CallAt(c, 0x001917A0, 0x00164B4B);  // 00164B46 call 0x001917A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00164B4B mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00164B4D add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00164DCC;  // 00164B52 jz 0x00164DCC
    if (c.ebx < R32(c.esp + 0x18u)) {  // 00164B5C jnb 0x00164B67
        c.edx = R32(c.esp + 0x10u);  // 00164B5E mov edx, [esp+0x10]
        c.ecx = c.edi + c.edx * 1;  // 00164B62 lea ecx, [edi+edx*1]
        goto loc_00164B7B;  // 00164B65 jmp 0x00164B7B
    }
    c.eax = c.esi + 0x3u;  // 00164B67 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00164B6A push eax
    Push(c, c.esi);  // 00164B6B push esi
    c.ecx = c.esp + 0x18u;  // 00164B6C lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164B75);  // 00164B70 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 00164B75 mov ecx, [esp+0x10]
    c.ecx = c.ecx + c.edi;  // 00164B79 add ecx, edi
loc_00164B7B:
    c.edx = c.esp + 0x5Cu;  // 00164B7B lea edx, [esp+0x5C]
    Push(c, c.edx);  // 00164B7F push edx
    CallAt(c, 0x00119E50, 0x00164B85);  // 00164B80 call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x5Cu;  // 00164B87 lea ecx, [esp+0x5C]
    W8(c.esp + 0x1Fu, uint8_t((ua != ub) ? 1u : 0u));  // 00164B8B setnz byte ptr [esp+0x1F]
    CallAt(c, 0x0011D640, 0x00164B95);  // 00164B90 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Fu)));  // 00164B95 mov al, byte ptr [esp+0x1F]
    if ((c.eax & 0xFF) == 0) goto loc_00164CE1;  // 00164B9B jz 0x00164CE1
    if (c.ebx < R32(c.esp + 0x18u)) {  // 00164BA5 jnb 0x00164BB0
        c.eax = R32(c.esp + 0x10u);  // 00164BA7 mov eax, [esp+0x10]
        c.ecx = c.edi + c.eax * 1;  // 00164BAB lea ecx, [edi+eax*1]
        goto loc_00164BC5;  // 00164BAE jmp 0x00164BC5
    }
    c.ecx = c.esi + 0x3u;  // 00164BB0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00164BB3 push ecx
    Push(c, c.esi);  // 00164BB4 push esi
    c.ecx = c.esp + 0x18u;  // 00164BB5 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164BBE);  // 00164BB9 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164BBE mov edx, [esp+0x10]
    c.ecx = c.edi + c.edx * 1;  // 00164BC2 lea ecx, [edi+edx*1]
loc_00164BC5:
    c.eax = c.esp + 0x40u;  // 00164BC5 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00164BC9 push eax
    CallAt(c, 0x00119E50, 0x00164BCF);  // 00164BCA call 0x00119E50
    Push(c, c.ebp);  // 00164BCF push ebp
    Push(c, c.ebp);  // 00164BD0 push ebp
    Push(c, c.ebp);  // 00164BD1 push ebp
    Push(c, 0xD786B4Cu);  // 00164BD2 push 0xD786B4C
    Push(c, c.eax);  // 00164BD7 push eax
    W8(c.esp + 0xC8u, uint8_t(0x3u));  // 00164BD8 mov byte ptr [esp+0xC8], 0x03
    CallAt(c, R32(0x9221C4u), 0x00164BE6);  // 00164BE0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00164BE6 add esp, 0x14
    c.ecx = c.esp + 0x40u;  // 00164BE9 lea ecx, [esp+0x40]
    c.ebp = c.eax;  // 00164BED mov ebp, eax
    W8(c.esp + 0xB4u, uint8_t(0x0u));  // 00164BEF mov byte ptr [esp+0xB4], 0x00
    CallAt(c, 0x0011D640, 0x00164BFC);  // 00164BF7 call 0x0011D640
    c.ecx = c.esp + 0xA0u;  // 00164BFC lea ecx, [esp+0xA0]
    Push(c, c.ebp);  // 00164C03 push ebp
    Push(c, c.ecx);  // 00164C04 push ecx
    CallAt(c, R32(0x922B20u), 0x00164C0B);  // 00164C05 call [0x00922B20]
    c.edx = R32(c.eax);  // 00164C0B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 00164C0D mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00164C10 mov [esp+0x3C], edx
    c.edx = R32(c.eax + 0x8u);  // 00164C14 mov edx, [eax+0x08]
    Push(c, c.ebp);  // 00164C17 push ebp
    W32(c.esp + 0x44u, c.ecx);  // 00164C18 mov [esp+0x44], ecx
    W32(c.esp + 0x48u, c.edx);  // 00164C1C mov [esp+0x48], edx
    CallAt(c, R32(0x922540u), 0x00164C26);  // 00164C20 call [0x00922540]
    c.eax = R32(0x922EB4u);  // 00164C26 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x922EACu));  // 00164C2B movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x2Cu, c.eax);  // 00164C33 mov [esp+0x2C], eax
    W32(c.esp + 0x34u, c.eax);  // 00164C37 mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x24u);  // 00164C3B mov eax, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 00164C3F add esp, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00164C44 movss [esp+0x70], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00164C4A movss [esp+0x44], xmm0
    if (ua < ub) {  // 00164C50 jnb 0x00164C5A
        c.eax = R32(c.esp + 0x10u);  // 00164C52 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00164C56 add eax, edi
        goto loc_00164C6F;  // 00164C58 jmp 0x00164C6F
    }
    c.ecx = c.esi + 0x3u;  // 00164C5A lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00164C5D push ecx
    Push(c, c.esi);  // 00164C5E push esi
    c.ecx = c.esp + 0x18u;  // 00164C5F lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164C68);  // 00164C63 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00164C68 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00164C6C lea eax, [edi+edx*1]
loc_00164C6F:
    c.ecx = c.esp + 0x70u;  // 00164C6F lea ecx, [esp+0x70]
    Push(c, c.ecx);  // 00164C73 push ecx
    c.edx = c.esp + 0x24u;  // 00164C74 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00164C78 push edx
    c.ecx = c.esp + 0x4Cu;  // 00164C79 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00164C7D push ecx
    c.edx = c.esp + 0x34u;  // 00164C7E lea edx, [esp+0x34]
    Push(c, c.edx);  // 00164C82 push edx
    c.edx = R32(c.eax);  // 00164C83 mov edx, [eax]
    c.ecx = c.esp + 0x44u;  // 00164C85 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00164C89 push ecx
    Push(c, c.ecx);  // 00164C8A push ecx
    c.ecx = c.esp;  // 00164C8B mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00164C8D mov [esp+0x3C], esp
    W32(c.ecx, c.edx);  // 00164C91 mov [ecx], edx
    CallAt(c, 0x00191770, 0x00164C98);  // 00164C93 call 0x00191770
    c.ebp = c.eax;  // 00164C98 mov ebp, eax
    c.eax = R32(c.esp + 0x30u);  // 00164C9A mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00164C9E add esp, 0x04
    if (c.ebx < c.eax) {  // 00164CA3 jnb 0x00164CAE
        c.eax = R32(c.esp + 0x24u);  // 00164CA5 mov eax, [esp+0x24]
        c.ebx = c.edi + c.eax * 1;  // 00164CA9 lea ebx, [edi+eax*1]
        goto loc_00164CC3;  // 00164CAC jmp 0x00164CC3
    }
    c.ecx = c.esi + 0x3u;  // 00164CAE lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00164CB1 push ecx
    Push(c, c.esi);  // 00164CB2 push esi
    c.ecx = c.esp + 0x2Cu;  // 00164CB3 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00164CBC);  // 00164CB7 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00164CBC mov edx, [esp+0x24]
    c.ebx = c.edi + c.edx * 1;  // 00164CC0 lea ebx, [edi+edx*1]
loc_00164CC3:
    c.eax = c.esp + 0xA0u;  // 00164CC3 lea eax, [esp+0xA0]
    Push(c, c.ebp);  // 00164CCA push ebp
    Push(c, c.eax);  // 00164CCB push eax
    CallAt(c, 0x0011D8B0, 0x00164CD1);  // 00164CCC call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 00164CD1 add esp, 0x08
    Push(c, c.eax);  // 00164CD4 push eax
    Push(c, c.ecx);  // 00164CD5 push ecx
    c.ecx = R32(c.ebx);  // 00164CD6 mov ecx, [ebx]
    c.eax = c.esp;  // 00164CD8 mov eax, esp
    W32(c.eax, c.ecx);  // 00164CDA mov [eax], ecx
    goto loc_00164DB3;  // 00164CDC jmp 0x00164DB3
loc_00164CE1:
    c.eax = R32(0x922EB4u);  // 00164CE1 mov eax, [0x00922EB4]
    LoadSS(c, 0, R32(0x922EACu));  // 00164CE6 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x20u, c.eax);  // 00164CEE mov [esp+0x20], eax
    W32(c.esp + 0x28u, c.eax);  // 00164CF2 mov [esp+0x28], eax
    ua = c.ebx; ub = R32(c.esp + 0x18u);
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00164CFA movss [esp+0x48], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00164D00 movss [esp+0x50], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00164D06 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 00164D0E movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 00164D14 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00164D1A movss [esp+0x80], xmm0
    if (ua < ub) {  // 00164D23 jnb 0x00164D2E
        c.edx = R32(c.esp + 0x10u);  // 00164D25 mov edx, [esp+0x10]
        c.eax = c.edi + c.edx * 1;  // 00164D29 lea eax, [edi+edx*1]
        goto loc_00164D43;  // 00164D2C jmp 0x00164D43
    }
    c.eax = c.esi + 0x3u;  // 00164D2E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00164D31 push eax
    Push(c, c.esi);  // 00164D32 push esi
    c.ecx = c.esp + 0x18u;  // 00164D33 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00164D3C);  // 00164D37 call 0x00015A90
    c.ecx = R32(c.esp + 0x10u);  // 00164D3C mov ecx, [esp+0x10]
    c.eax = c.edi + c.ecx * 1;  // 00164D40 lea eax, [edi+ecx*1]
loc_00164D43:
    c.eax = R32(c.eax);  // 00164D43 mov eax, [eax]
    c.edx = c.esp + 0x48u;  // 00164D45 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00164D49 push edx
    c.ecx = c.esp + 0x24u;  // 00164D4A lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00164D4E push ecx
    c.edx = c.esp + 0x58u;  // 00164D4F lea edx, [esp+0x58]
    Push(c, c.edx);  // 00164D53 push edx
    c.ecx = c.esp + 0x34u;  // 00164D54 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00164D58 push ecx
    c.edx = c.esp + 0x88u;  // 00164D59 lea edx, [esp+0x88]
    Push(c, c.edx);  // 00164D60 push edx
    Push(c, c.ecx);  // 00164D61 push ecx
    c.ecx = c.esp;  // 00164D62 mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 00164D64 mov [esp+0x3C], esp
    W32(c.ecx, c.eax);  // 00164D68 mov [ecx], eax
    CallAt(c, 0x00191770, 0x00164D6F);  // 00164D6A call 0x00191770
    c.ebp = c.eax;  // 00164D6F mov ebp, eax
    c.eax = R32(c.esp + 0x30u);  // 00164D71 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 00164D75 add esp, 0x04
    if (c.ebx < c.eax) {  // 00164D7A jnb 0x00164D85
        c.ecx = R32(c.esp + 0x24u);  // 00164D7C mov ecx, [esp+0x24]
        c.ebx = c.edi + c.ecx * 1;  // 00164D80 lea ebx, [edi+ecx*1]
        goto loc_00164D9A;  // 00164D83 jmp 0x00164D9A
    }
    c.edx = c.esi + 0x3u;  // 00164D85 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00164D88 push edx
    Push(c, c.esi);  // 00164D89 push esi
    c.ecx = c.esp + 0x2Cu;  // 00164D8A lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00164D93);  // 00164D8E call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 00164D93 mov eax, [esp+0x24]
    c.ebx = c.edi + c.eax * 1;  // 00164D97 lea ebx, [edi+eax*1]
loc_00164D9A:
    c.ecx = c.esp + 0xA4u;  // 00164D9A lea ecx, [esp+0xA4]
    Push(c, c.ebp);  // 00164DA1 push ebp
    Push(c, c.ecx);  // 00164DA2 push ecx
    CallAt(c, 0x0011D8B0, 0x00164DA8);  // 00164DA3 call 0x0011D8B0
    c.edx = R32(c.ebx);  // 00164DA8 mov edx, [ebx]
    c.esp = c.esp + 0x8u;  // 00164DAA add esp, 0x08
    Push(c, c.eax);  // 00164DAD push eax
    Push(c, c.ecx);  // 00164DAE push ecx
    c.eax = c.esp;  // 00164DAF mov eax, esp
    W32(c.eax, c.edx);  // 00164DB1 mov [eax], edx
loc_00164DB3:
    W32(c.esp + 0x40u, c.esp);  // 00164DB3 mov [esp+0x40], esp
    Push(c, 0x15F720u);  // 00164DB7 push 0x15F720
    Push(c, 0x0u);  // 00164DBC push 0x00
    Push(c, 0x0u);  // 00164DBE push 0x00
    Push(c, 0x0u);  // 00164DC0 push 0x00
    Push(c, 0x0u);  // 00164DC2 push 0x00
    CallAt(c, 0x0017B050, 0x00164DC9);  // 00164DC4 call 0x0017B050
    c.esp = c.esp + 0x30u;  // 00164DC9 add esp, 0x30
loc_00164DCC:
    c.ecx = R32(c.esp + 0x18u);  // 00164DCC mov ecx, [esp+0x18]
    c.esi = c.esi + 1u;  // 00164DD0 inc esi
    c.edx = 0u;  // 00164DD1 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00164DD3 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 00164DD6 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00164DDB setl dl
    c.ebp = 0u;  // 00164DDE xor ebp, ebp
    c.eax = c.edx;  // 00164DE0 mov eax, edx
    if (c.eax != c.ebp) goto loc_001647E7;  // 00164DE4 jnz 0x001647E7
loc_00164DEA:
    c.eax = R32(c.esp + 0x10u);  // 00164DEA mov eax, [esp+0x10]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0xB4u, 0xFFFFFFFFu);  // 00164DF0 mov dword ptr [esp+0xB4], 0xFFFFFFFF
    if (ua != ub) {  // 00164DFB jz 0x00164E06
        Push(c, c.eax);  // 00164DFD push eax
        CallAt(c, 0x002F5E10, 0x00164E03);  // 00164DFE call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00164E03 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xACu);  // 00164E06 mov ecx, [esp+0xAC]
    c.edi = Pop(c);  // 00164E0D pop edi
    c.esi = Pop(c);  // 00164E0E pop esi
    c.ebp = Pop(c);  // 00164E0F pop ebp
    W32(c.fs_base, c.ecx);  // 00164E10 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00164E17 pop ebx
    c.esp = c.esp + 0xA8u;  // 00164E18 add esp, 0xA8
    return Ret(c);  // 00164E1E ret
}

// BroScr_SetupTreeBursts (00165960): the level's tree bursts set up: every entity named tree_burst or tree_burst_scripted gathered (Scr_GetArgStrings) and its thread started
void BroScr_SetupTreeBursts(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00165960 push 0xFFFFFFFF
    Push(c, 0x36E3BCu);  // 00165962 push 0x36E3BC
    c.eax = R32(c.fs_base);  // 00165967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016596D push eax
    W32(c.fs_base, c.esp);  // 0016596E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00165975 sub esp, 0x20
    Push(c, c.ebx);  // 00165978 push ebx
    Push(c, c.ebp);  // 00165979 push ebp
    Push(c, c.esi);  // 0016597A push esi
    c.esi = 0u;  // 0016597B xor esi, esi
    Push(c, c.edi);  // 0016597D push edi
    W32(c.esp + 0x24u, c.esi);  // 0016597E mov [esp+0x24], esi
    W32(c.esp + 0x28u, c.esi);  // 00165982 mov [esp+0x28], esi
    W32(c.esp + 0x2Cu, c.esi);  // 00165986 mov [esp+0x2C], esi
    Push(c, 0x825420u);  // 0016598A push 0x825420
    c.ecx = c.esp + 0x14u;  // 0016598F lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.esi);  // 00165993 mov [esp+0x3C], esi
    CallAt(c, 0x0011EB50, 0x0016599C);  // 00165997 call 0x0011EB50
    Push(c, c.esi);  // 0016599C push esi
    c.ecx = c.esp + 0x28u;  // 0016599D lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 001659A1 push ecx
    c.eax = 0xD786B4Cu;  // 001659A2 mov eax, 0xD786B4C
    Push(c, c.eax);  // 001659A7 push eax
    c.edx = c.esp + 0x1Cu;  // 001659A8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 001659AC push edx
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 001659AD mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011F5D0, 0x001659B7);  // 001659B2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 001659B7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 001659BA lea ecx, [esp+0x10]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 001659BE mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x001659C8);  // 001659C3 call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 001659C8 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 001659CC xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.esi)) ? 1u : 0u);  // 001659D0 setnle cl
    W32(c.esp + 0x10u, c.esi);  // 001659D3 mov [esp+0x10], esi
    if (c.ecx == c.esi) goto loc_00165B38;  // 001659D9 jz 0x00165B38
    c.edi = 0x1u;  // 001659DF mov edi, 0x01
    goto loc_001659F0;  // 001659E4 jmp 0x001659F0
loc_001659E6:
    c.esi = R32(c.esp + 0x10u);  // 001659E6 mov esi, [esp+0x10]
    // 001659EA lea ebx, [ebx] (filler)
loc_001659F0:
    if (c.esi < c.eax) {  // 001659F2 jnb 0x00165A03
        c.eax = R32(c.esp + 0x24u);  // 001659F4 mov eax, [esp+0x24]
        c.ebp = c.esi * 4;  // 001659F8 lea ebp, [esi*4]
        c.eax = c.eax + c.ebp;  // 001659FF add eax, ebp
        goto loc_00165A1F;  // 00165A01 jmp 0x00165A1F
    }
    c.ecx = c.edi + 0x3u;  // 00165A03 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00165A06 push ecx
    Push(c, c.edi);  // 00165A07 push edi
    c.ecx = c.esp + 0x2Cu;  // 00165A08 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00165A11);  // 00165A0C call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00165A11 mov edx, [esp+0x24]
    c.ebp = c.esi * 4;  // 00165A15 lea ebp, [esi*4]
    c.eax = c.edx + c.ebp * 1;  // 00165A1C lea eax, [edx+ebp*1]
loc_00165A1F:
    c.eax = R32(c.eax);  // 00165A1F mov eax, [eax]
    Push(c, c.eax);  // 00165A21 push eax
    CallAt(c, 0x0011DB20, 0x00165A27);  // 00165A22 call 0x0011DB20
    c.esi = c.eax;  // 00165A27 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00165A29 add esp, 0x04
    if (c.esi == 0) {  // 00165A2E jnz 0x00165A35
        c.esi = 0x922E94u;  // 00165A30 mov esi, 0x922E94
    }
    Push(c, 0x4C7E3571u);  // 00165A35 push 0x4C7E3571
    c.ecx = c.esi;  // 00165A3A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00165A41);  // 00165A3C call 0x0011DB70
    if (c.eax == 0) {  // 00165A43 jnz 0x00165A57
        c.eax = R32(0x922EC0u);  // 00165A45 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00165A4A push eax
        Push(c, 0x4C7E3571u);  // 00165A4B push 0x4C7E3571
        c.ecx = c.esi;  // 00165A50 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00165A57);  // 00165A52 call 0x0011EA10
    }
    c.ebx = R32(c.esp + 0x10u);  // 00165A57 mov ebx, [esp+0x10]
    W32(c.eax, c.ebx);  // 00165A5B mov [eax], ebx
    if (c.ebx < R32(c.esp + 0x2Cu)) {  // 00165A61 jnb 0x00165A6B
        c.eax = R32(c.esp + 0x24u);  // 00165A63 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00165A67 add eax, ebp
        goto loc_00165A80;  // 00165A69 jmp 0x00165A80
    }
    c.ecx = c.edi + 0x3u;  // 00165A6B lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00165A6E push ecx
    Push(c, c.edi);  // 00165A6F push edi
    c.ecx = c.esp + 0x2Cu;  // 00165A70 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00165A79);  // 00165A74 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00165A79 mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00165A7D lea eax, [edx+ebp*1]
loc_00165A80:
    c.esi = R32(c.eax);  // 00165A80 mov esi, [eax]
    Push(c, 0x10u);  // 00165A82 push 0x10
    CallAt(c, R32(0x922928u), 0x00165A8A);  // 00165A84 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00165A8A add esp, 0x04
    if (c.eax != 0) {  // 00165A8F jz 0x00165AA7
        W32(c.eax, 0x7F4ADCu);  // 00165A91 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x15D7B0u);  // 00165A97 mov dword ptr [eax+0x04], 0x15D7B0
        W32(c.eax + 0x8u, c.esi);  // 00165A9E mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00165AA1 mov byte ptr [eax+0x0C], 0x01
        goto loc_00165AA9;  // 00165AA5 jmp 0x00165AA9
    }
    c.eax = 0u;  // 00165AA7 xor eax, eax
loc_00165AA9:
    Push(c, 0x0u);  // 00165AA9 push 0x00
    Push(c, c.eax);  // 00165AAB push eax
    Push(c, c.esi);  // 00165AAC push esi
    Push(c, 0x0u);  // 00165AAD push 0x00
    Push(c, 0x0u);  // 00165AAF push 0x00
    Push(c, 0x0u);  // 00165AB1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00165AB9);  // 00165AB3 call [0x0092216C]
    c.eax = R32(c.esp + 0x44u);  // 00165AB9 mov eax, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00165ABD add esp, 0x18
    if (c.ebx < c.eax) {  // 00165AC2 jnb 0x00165ACC
        c.eax = R32(c.esp + 0x24u);  // 00165AC4 mov eax, [esp+0x24]
        c.eax = c.eax + c.ebp;  // 00165AC8 add eax, ebp
        goto loc_00165AE1;  // 00165ACA jmp 0x00165AE1
    }
    c.ecx = c.edi + 0x3u;  // 00165ACC lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00165ACF push ecx
    Push(c, c.edi);  // 00165AD0 push edi
    c.ecx = c.esp + 0x2Cu;  // 00165AD1 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x00165ADA);  // 00165AD5 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 00165ADA mov edx, [esp+0x24]
    c.eax = c.edx + c.ebp * 1;  // 00165ADE lea eax, [edx+ebp*1]
loc_00165AE1:
    c.esi = R32(c.eax);  // 00165AE1 mov esi, [eax]
    Push(c, 0x10u);  // 00165AE3 push 0x10
    CallAt(c, R32(0x922928u), 0x00165AEB);  // 00165AE5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00165AEB add esp, 0x04
    if (c.eax != 0) {  // 00165AF0 jz 0x00165B08
        W32(c.eax, 0x7F4ADCu);  // 00165AF2 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x1640C0u);  // 00165AF8 mov dword ptr [eax+0x04], 0x1640C0
        W32(c.eax + 0x8u, c.esi);  // 00165AFF mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 00165B02 mov byte ptr [eax+0x0C], 0x01
        goto loc_00165B0A;  // 00165B06 jmp 0x00165B0A
    }
    c.eax = 0u;  // 00165B08 xor eax, eax
loc_00165B0A:
    Push(c, 0x0u);  // 00165B0A push 0x00
    Push(c, c.eax);  // 00165B0C push eax
    Push(c, c.esi);  // 00165B0D push esi
    Push(c, 0x0u);  // 00165B0E push 0x00
    Push(c, 0x0u);  // 00165B10 push 0x00
    Push(c, 0x0u);  // 00165B12 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00165B1A);  // 00165B14 call [0x0092216C]
    c.eax = R32(c.esp + 0x44u);  // 00165B1A mov eax, [esp+0x44]
    c.esp = c.esp + 0x18u;  // 00165B1E add esp, 0x18
    c.ebx = c.ebx + 1u;  // 00165B21 inc ebx
    c.ecx = 0u;  // 00165B22 xor ecx, ecx
    c.edi = c.edi + 1u;  // 00165B24 inc edi
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 00165B27 setl cl
    W32(c.esp + 0x10u, c.ebx);  // 00165B2A mov [esp+0x10], ebx
    if (c.ecx != 0) goto loc_001659E6;  // 00165B30 jnz 0x001659E6
    c.esi = 0u;  // 00165B36 xor esi, esi
loc_00165B38:
    W32(c.esp + 0x18u, c.esi);  // 00165B38 mov [esp+0x18], esi
    W32(c.esp + 0x1Cu, c.esi);  // 00165B3C mov [esp+0x1C], esi
    W32(c.esp + 0x20u, c.esi);  // 00165B40 mov [esp+0x20], esi
    SetLow8(c.ebx, 0x2u);  // 00165B44 mov bl, 0x02
    Push(c, 0x82540Cu);  // 00165B46 push 0x82540C
    c.ecx = c.esp + 0x18u;  // 00165B4B lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00165B4F mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011EB50, 0x00165B58);  // 00165B53 call 0x0011EB50
    Push(c, c.esi);  // 00165B58 push esi
    c.ecx = c.esp + 0x1Cu;  // 00165B59 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00165B5D push ecx
    c.eax = 0xD786B4Cu;  // 00165B5E mov eax, 0xD786B4C
    Push(c, c.eax);  // 00165B63 push eax
    c.edx = c.esp + 0x20u;  // 00165B64 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00165B68 push edx
    W8(c.esp + 0x48u, uint8_t(0x3u));  // 00165B69 mov byte ptr [esp+0x48], 0x03
    CallAt(c, 0x0011F5D0, 0x00165B73);  // 00165B6E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00165B73 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 00165B76 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 00165B7A mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D640, 0x00165B83);  // 00165B7E call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 00165B83 mov ecx, [esp+0x20]
    c.eax = 0u;  // 00165B87 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 00165B8B setnle al
    if (c.eax == c.esi) goto loc_00165CE9;  // 00165B90 jz 0x00165CE9
    c.ebp = 0u;  // 00165B96 xor ebp, ebp
    c.edi = 0x1u;  // 00165B98 mov edi, 0x01
    // 00165B9D lea ecx, [ecx] (filler)
loc_00165BA0:
    c.ebx = c.edi - 0x1u;  // 00165BA0 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 00165BA5 jnb 0x00165BAF
        c.eax = R32(c.esp + 0x18u);  // 00165BA7 mov eax, [esp+0x18]
        c.eax = c.eax + c.ebp;  // 00165BAB add eax, ebp
        goto loc_00165BC4;  // 00165BAD jmp 0x00165BC4
    }
    c.ecx = c.edi + 0x3u;  // 00165BAF lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 00165BB2 push ecx
    Push(c, c.edi);  // 00165BB3 push edi
    c.ecx = c.esp + 0x20u;  // 00165BB4 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00165BBD);  // 00165BB8 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 00165BBD mov edx, [esp+0x18]
    c.eax = c.edx + c.ebp * 1;  // 00165BC1 lea eax, [edx+ebp*1]
loc_00165BC4:
    c.eax = R32(c.eax);  // 00165BC4 mov eax, [eax]
    Push(c, c.eax);  // 00165BC6 push eax
    CallAt(c, 0x0011DB20, 0x00165BCC);  // 00165BC7 call 0x0011DB20
    c.esi = c.eax;  // 00165BCC mov esi, eax
    c.esp = c.esp + 0x4u;  // 00165BCE add esp, 0x04
    if (c.esi == 0) {  // 00165BD3 jnz 0x00165BDA
        c.esi = 0x922E94u;  // 00165BD5 mov esi, 0x922E94
    }
    Push(c, 0x4C7E3571u);  // 00165BDA push 0x4C7E3571
    c.ecx = c.esi;  // 00165BDF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00165BE6);  // 00165BE1 call 0x0011DB70
    if (c.eax == 0) {  // 00165BE8 jnz 0x00165BFC
        c.eax = R32(0x922EC0u);  // 00165BEA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00165BEF push eax
        Push(c, 0x4C7E3571u);  // 00165BF0 push 0x4C7E3571
        c.ecx = c.esi;  // 00165BF5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00165BFC);  // 00165BF7 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x10u);  // 00165BFC mov ecx, [esp+0x10]
    W32(c.eax, c.ecx);  // 00165C00 mov [eax], ecx
    if (c.ebx < R32(c.esp + 0x20u)) {  // 00165C06 jnb 0x00165C11
        c.edx = R32(c.esp + 0x18u);  // 00165C08 mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 00165C0C lea eax, [edx+ebp*1]
        goto loc_00165C26;  // 00165C0F jmp 0x00165C26
    }
    c.eax = c.edi + 0x3u;  // 00165C11 lea eax, [edi+0x03]
    Push(c, c.eax);  // 00165C14 push eax
    Push(c, c.edi);  // 00165C15 push edi
    c.ecx = c.esp + 0x20u;  // 00165C16 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00165C1F);  // 00165C1A call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00165C1F mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 00165C23 lea eax, [ecx+ebp*1]
loc_00165C26:
    c.esi = R32(c.eax);  // 00165C26 mov esi, [eax]
    Push(c, 0x10u);  // 00165C28 push 0x10
    CallAt(c, R32(0x922928u), 0x00165C30);  // 00165C2A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00165C30 add esp, 0x04
    if (c.eax != 0) {  // 00165C35 jz 0x00165C4D
        W32(c.eax, 0x7F4ADCu);  // 00165C37 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x15D7B0u);  // 00165C3D mov dword ptr [eax+0x04], 0x15D7B0
        W32(c.eax + 0x8u, c.esi);  // 00165C44 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00165C47 mov byte ptr [eax+0x0C], 0x00
        goto loc_00165C4F;  // 00165C4B jmp 0x00165C4F
    }
    c.eax = 0u;  // 00165C4D xor eax, eax
loc_00165C4F:
    Push(c, 0x0u);  // 00165C4F push 0x00
    Push(c, c.eax);  // 00165C51 push eax
    Push(c, c.esi);  // 00165C52 push esi
    Push(c, 0x0u);  // 00165C53 push 0x00
    Push(c, 0x0u);  // 00165C55 push 0x00
    Push(c, 0x0u);  // 00165C57 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00165C5F);  // 00165C59 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 00165C5F mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 00165C63 add esp, 0x18
    if (c.ebx < c.eax) {  // 00165C68 jnb 0x00165C73
        c.edx = R32(c.esp + 0x18u);  // 00165C6A mov edx, [esp+0x18]
        c.eax = c.edx + c.ebp * 1;  // 00165C6E lea eax, [edx+ebp*1]
        goto loc_00165C88;  // 00165C71 jmp 0x00165C88
    }
    c.eax = c.edi + 0x3u;  // 00165C73 lea eax, [edi+0x03]
    Push(c, c.eax);  // 00165C76 push eax
    Push(c, c.edi);  // 00165C77 push edi
    c.ecx = c.esp + 0x20u;  // 00165C78 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00165C81);  // 00165C7C call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 00165C81 mov ecx, [esp+0x18]
    c.eax = c.ecx + c.ebp * 1;  // 00165C85 lea eax, [ecx+ebp*1]
loc_00165C88:
    c.esi = R32(c.eax);  // 00165C88 mov esi, [eax]
    Push(c, 0x10u);  // 00165C8A push 0x10
    CallAt(c, R32(0x922928u), 0x00165C92);  // 00165C8C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00165C92 add esp, 0x04
    if (c.eax != 0) {  // 00165C97 jz 0x00165CAF
        W32(c.eax, 0x7F4ADCu);  // 00165C99 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x1640C0u);  // 00165C9F mov dword ptr [eax+0x04], 0x1640C0
        W32(c.eax + 0x8u, c.esi);  // 00165CA6 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00165CA9 mov byte ptr [eax+0x0C], 0x00
        goto loc_00165CB1;  // 00165CAD jmp 0x00165CB1
    }
    c.eax = 0u;  // 00165CAF xor eax, eax
loc_00165CB1:
    Push(c, 0x0u);  // 00165CB1 push 0x00
    Push(c, c.eax);  // 00165CB3 push eax
    Push(c, c.esi);  // 00165CB4 push esi
    Push(c, 0x0u);  // 00165CB5 push 0x00
    Push(c, 0x0u);  // 00165CB7 push 0x00
    Push(c, 0x0u);  // 00165CB9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00165CC1);  // 00165CBB call [0x0092216C]
    c.ecx = R32(c.esp + 0x28u);  // 00165CC1 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x18u;  // 00165CC5 add esp, 0x18
    c.ecx = c.ecx + 1u;  // 00165CC8 inc ecx
    c.edi = c.edi + 1u;  // 00165CC9 inc edi
    W32(c.esp + 0x10u, c.ecx);  // 00165CCA mov [esp+0x10], ecx
    c.ecx = R32(c.esp + 0x20u);  // 00165CCE mov ecx, [esp+0x20]
    c.eax = 0u;  // 00165CD2 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 00165CD4 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 00165CD7 lea edx, [edi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00165CDC setl al
    if (c.eax != 0) goto loc_00165BA0;  // 00165CE1 jnz 0x00165BA0
    c.esi = 0u;  // 00165CE7 xor esi, esi
loc_00165CE9:
    c.eax = R32(c.esp + 0x18u);  // 00165CE9 mov eax, [esp+0x18]
    ua = c.eax; ub = c.esi;
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 00165CEF mov byte ptr [esp+0x38], 0x00
    if (ua != ub) {  // 00165CF4 jz 0x00165CFF
        Push(c, c.eax);  // 00165CF6 push eax
        CallAt(c, 0x002F5E10, 0x00165CFC);  // 00165CF7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00165CFC add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00165CFF mov eax, [esp+0x24]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 00165D05 mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 00165D0D jz 0x00165D18
        Push(c, c.eax);  // 00165D0F push eax
        CallAt(c, 0x002F5E10, 0x00165D15);  // 00165D10 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00165D15 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 00165D18 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 00165D1C pop edi
    c.esi = Pop(c);  // 00165D1D pop esi
    c.ebp = Pop(c);  // 00165D1E pop ebp
    W32(c.fs_base, c.ecx);  // 00165D1F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00165D26 pop ebx
    c.esp = c.esp + 0x2Cu;  // 00165D27 add esp, 0x2C
    return Ret(c);  // 00165D2A ret
}

// BroScr_DroneMain (00169E50): (a drone) a drone's end: its notify queued, taken out of the level's list, its gun (tag_weapon_right) taken away, and by chance and the shot's direction either thrown, or one of its death animations picked at random, played and waited for (Mission_WaitForMessage), laid on the ground by a trace, and deleted later (BroScr_DroneDeleteLater)
void BroScr_DroneMain(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 00169E50 push 0xFFFFFFFF
    Push(c, 0x36E6EBu);  // 00169E52 push 0x36E6EB
    c.eax = R32(c.fs_base);  // 00169E57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00169E5D push eax
    W32(c.fs_base, c.esp);  // 00169E5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x88u;  // 00169E65 sub esp, 0x88
    Push(c, c.ebx);  // 00169E6B push ebx
    Push(c, c.ebp);  // 00169E6C push ebp
    Push(c, c.esi);  // 00169E6D push esi
    c.esi = R32(c.esp + 0xA4u);  // 00169E6E mov esi, [esp+0xA4]
    Push(c, c.edi);  // 00169E75 push edi
    Push(c, 0xF9ED2681u);  // 00169E76 push 0xF9ED2681
    Push(c, c.esi);  // 00169E7B push esi
    CallAt(c, R32(0x9221A4u), 0x00169E82);  // 00169E7C call [0x009221A4]
    Push(c, c.esi);  // 00169E82 push esi
    CallAt(c, R32(0x92250Cu), 0x00169E89);  // 00169E83 call [0x0092250C]
    c.esp = c.esp + 0x8u;  // 00169E89 add esp, 0x08
    c.eax = c.esp;  // 00169E8C mov eax, esp
    W32(c.eax, c.esi);  // 00169E8E mov [eax], esi
    c.eax = R32(0x922EE0u);  // 00169E90 mov eax, [0x00922EE0]
    c.eax = c.eax + 0x770u;  // 00169E95 add eax, 0x770
    W32(c.esp + 0x44u, c.esp);  // 00169E9A mov [esp+0x44], esp
    Push(c, c.eax);  // 00169E9E push eax
    CallAt(c, 0x0019BA60, 0x00169EA4);  // 00169E9F call 0x0019BA60
    Push(c, c.esi);  // 00169EA4 push esi
    CallAt(c, R32(0x922358u), 0x00169EAB);  // 00169EA5 call [0x00922358]
    c.esp = c.esp + 0xCu;  // 00169EAB add esp, 0x0C
    ua = c.eax;
    SetLow8(c.eax, 0x1u);  // 00169EB0 mov al, 0x01
    if (ua != 0) {  // 00169EB2 jz 0x00169EBB
        SetLow8(c.eax, uint32_t(R8(c.esp + 0xACu)));  // 00169EB4 mov al, byte ptr [esp+0xAC]
    }
    if ((c.eax & 0xFF) == uint32_t(R8(0x922ED0u))) goto loc_00169F5D;  // 00169EC1 jz 0x00169F5D
    if ((c.eax & 0xFF) == 0) goto loc_00169F5D;  // 00169EC9 jz 0x00169F5D
    Push(c, 0x831E14u);  // 00169ECF push 0x831E14
    c.ecx = c.esp + 0x20u;  // 00169ED4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00169EDD);  // 00169ED8 call 0x0011EB50
    Push(c, c.esi);  // 00169EDD push esi
    W32(c.esp + 0xA4u, 0x0u);  // 00169EDE mov dword ptr [esp+0xA4], 0x00
    CallAt(c, 0x0011DB20, 0x00169EEE);  // 00169EE9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00169EEE add esp, 0x04
    if (c.eax == 0) {  // 00169EF3 jnz 0x00169EFA
        c.eax = 0x922E94u;  // 00169EF5 mov eax, 0x922E94
    }
    Push(c, 0x1A7E7545u);  // 00169EFA push 0x1A7E7545
    c.ecx = c.eax;  // 00169EFF mov ecx, eax
    CallAt(c, 0x00458DA0, 0x00169F06);  // 00169F01 call 0x00458DA0
    c.ecx = c.esp + 0x1Cu;  // 00169F06 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00169F0A push ecx
    Push(c, c.eax);  // 00169F0B push eax
    Push(c, c.esi);  // 00169F0C push esi
    CallAt(c, R32(0x9224D8u), 0x00169F13);  // 00169F0D call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 00169F13 add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 00169F16 lea ecx, [esp+0x1C]
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 00169F1A mov dword ptr [esp+0xA0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00169F2A);  // 00169F25 call 0x0011D640
    Push(c, c.esi);  // 00169F2A push esi
    CallAt(c, R32(0x922214u), 0x00169F31);  // 00169F2B call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00169F31 add esp, 0x04
    if (c.eax == 0) goto loc_0016A8F8;  // 00169F36 jz 0x0016A8F8
    Push(c, c.esi);  // 00169F3C push esi
    CallAt(c, R32(0x922540u), 0x00169F43);  // 00169F3D call [0x00922540]
    c.eax = R32(0x922EE0u);  // 00169F43 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x508u);  // 00169F48 mov ecx, [eax+0x508]
    c.esp = c.esp + 0x4u;  // 00169F4E add esp, 0x04
    c.ecx = c.ecx - 1u;  // 00169F51 dec ecx
    W32(c.eax + 0x508u, c.ecx);  // 00169F52 mov [eax+0x508], ecx
    goto loc_0016A8F8;  // 00169F58 jmp 0x0016A8F8
loc_00169F5D:
    c.edx = c.esp + 0x24u;  // 00169F5D lea edx, [esp+0x24]
    Push(c, c.edx);  // 00169F61 push edx
    c.ecx = c.esp + 0xACu;  // 00169F62 lea ecx, [esp+0xAC]
    CallAt(c, 0x0011A170, 0x00169F6E);  // 00169F69 call 0x0011A170
    Push(c, c.eax);  // 00169F6E push eax
    c.eax = c.esp + 0x48u;  // 00169F6F lea eax, [esp+0x48]
    Push(c, c.eax);  // 00169F73 push eax
    W32(c.esp + 0xA8u, 0x1u);  // 00169F74 mov dword ptr [esp+0xA8], 0x01
    CallAt(c, 0x0011D8B0, 0x00169F84);  // 00169F7F call 0x0011D8B0
    c.edi = c.edi | 0xFFFFFFFFu;  // 00169F84 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00169F87 add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 00169F8A lea ecx, [esp+0x24]
    W32(c.esp + 0xA0u, c.edi);  // 00169F8E mov [esp+0xA0], edi
    CallAt(c, 0x0011D640, 0x00169F9A);  // 00169F95 call 0x0011D640
    c.ecx = c.esp + 0x44u;  // 00169F9A lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 00169F9E push ecx
    c.ecx = R32(0x922EE0u);  // 00169F9F mov ecx, [0x00922EE0]
    c.ecx = c.ecx + 0x238u;  // 00169FA5 add ecx, 0x238
    CallAt(c, 0x00461120, 0x00169FB0);  // 00169FAB call 0x00461120
    Push(c, c.eax);  // 00169FB0 push eax
    Push(c, c.esi);  // 00169FB1 push esi
    CallAt(c, R32(0x9225F0u), 0x00169FB8);  // 00169FB2 call [0x009225F0]
    LoadSS(c, 0, R32(0x7F51CCu));  // 00169FB8 movss xmm0, dword ptr [0x007F51CC]
    c.edx = c.esp + 0x50u;  // 00169FC0 lea edx, [esp+0x50]
    Push(c, c.esi);  // 00169FC4 push esi
    Push(c, c.edx);  // 00169FC5 push edx
    SetLow8(c.ebx, 0x1u);  // 00169FC6 mov bl, 0x01
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00169FC8 movss [esp+0x34], xmm0
    CallAt(c, R32(0x922B20u), 0x00169FD4);  // 00169FCE call [0x00922B20]
    c.ecx = R32(c.eax);  // 00169FD4 mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 00169FD6 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 00169FDA mov edx, [eax+0x04]
    c.ecx = R32(0x922EECu);  // 00169FDD mov ecx, [0x00922EEC]
    W32(c.esp + 0x48u, c.edx);  // 00169FE3 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00169FE7 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 00169FEA push ecx
    c.edx = c.esp + 0x68u;  // 00169FEB lea edx, [esp+0x68]
    Push(c, c.edx);  // 00169FEF push edx
    W32(c.esp + 0x54u, c.eax);  // 00169FF0 mov [esp+0x54], eax
    CallAt(c, R32(0x922B20u), 0x00169FFA);  // 00169FF4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00169FFA mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 00169FFC mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 0016A000 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 0016A003 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0016A007 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x4Cu;  // 0016A00A lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0016A00E push ecx
    c.edx = c.esp + 0x2Cu;  // 0016A00F lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0016A013 push edx
    W32(c.esp + 0x38u, c.eax);  // 0016A014 mov [esp+0x38], eax
    CallAt(c, R32(0x92226Cu), 0x0016A01E);  // 0016A018 call [0x0092226C]
    c.eax = R32(c.esp + 0x44u);  // 0016A01E mov eax, [esp+0x44]
    FstpF(c, c.esp + 0x3Cu);  // 0016A022 fstp [esp+0x3C]
    c.ecx = R32(c.esp + 0x3Cu);  // 0016A026 mov ecx, [esp+0x3C]
    W32(c.esp + 0x44u, c.ecx);  // 0016A02A mov [esp+0x44], ecx
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0016A02E movss xmm0, dword ptr [esp+0x44]
    c.esp = c.esp + 0x20u;  // 0016A034 add esp, 0x20
    W32(c.esp + 0x20u, c.eax);  // 0016A037 mov [esp+0x20], eax
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0016A040 jbe 0x0016A049
        c.eax = 0x1u;  // 0016A042 mov eax, 0x01
        goto loc_0016A04B;  // 0016A047 jmp 0x0016A04B
    }
    c.eax = 0u;  // 0016A049 xor eax, eax
loc_0016A04B:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016A04B cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016A056 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016A05A jnp 0x0016A05E
        SetLow8(c.ebx, 0u);  // 0016A05C xor bl, bl
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016A05E movss xmm0, dword ptr [0x00922EB8]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xB0u)));  // 0016A066 mov al, byte ptr [esp+0xB0]
    ua = (c.eax & 0xFF); ub = uint32_t(R8(0x922ED0u));
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016A073 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0016A079 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0016A07F movss [esp+0x30], xmm0
    if (ua == ub) goto loc_0016A2D7;  // 0016A085 jz 0x0016A2D7
    if ((c.eax & 0xFF) == 0) goto loc_0016A2D7;  // 0016A08D jz 0x0016A2D7
    if ((c.ebx & 0xFF) == 0) goto loc_0016A1C2;  // 0016A095 jz 0x0016A1C2
    Push(c, 0x3Cu);  // 0016A09B push 0x3C
    CallAt(c, R32(0x92222Cu), 0x0016A0A3);  // 0016A09D call [0x0092222C]
    Push(c, 0x168u);  // 0016A0A3 push 0x168
    c.edi = c.eax;  // 0016A0A8 mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x0016A0B0);  // 0016A0AA call [0x0092222C]
    c.edx = 0xFFFFFFE2u;  // 0016A0B0 mov edx, 0xFFFFFFE2
    c.edx = c.edx - c.edi;  // 0016A0B5 sub edx, edi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016A0B7 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 0016A0BB cvtsi2ss xmm1, edx
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 0016A0BF movss [esp+0x18], xmm1
    c.eax = R32(c.esp + 0x18u);  // 0016A0C5 mov eax, [esp+0x18]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016A0C9 movss [esp+0x1C], xmm0
    c.ecx = R32(c.esp + 0x1Cu);  // 0016A0CF mov ecx, [esp+0x1C]
    c.xmm[0] = X86Xmm{};  // 0016A0D3 xorps xmm0, xmm0
    W32(c.esp + 0x30u, c.eax);  // 0016A0D6 mov [esp+0x30], eax
    c.eax = c.esp + 0x30u;  // 0016A0DA lea eax, [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0016A0DE mov [esp+0x34], ecx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0016A0E2 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0016A0E8 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0016A0EC push eax
    c.ecx = c.esp + 0x60u;  // 0016A0ED lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 0016A0F1 push ecx
    W32(c.esp + 0x40u, c.edx);  // 0016A0F2 mov [esp+0x40], edx
    CallAt(c, 0x0011A660, 0x0016A0FB);  // 0016A0F6 call 0x0011A660
    c.edx = R32(c.eax);  // 0016A0FB mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0016A0FD mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0016A101 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0016A104 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0016A108 mov edx, [eax+0x08]
    Push(c, 0x443B8000u);  // 0016A10B push 0x443B8000
    W32(c.esp + 0x44u, c.edx);  // 0016A110 mov [esp+0x44], edx
    CallAt(c, R32(0x922230u), 0x0016A11A);  // 0016A114 call [0x00922230]
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0016A11A movss xmm0, dword ptr [esp+0x44]
    LoadSS(c, 1, R32(c.esp + 0x40u));  // 0016A120 movss xmm1, dword ptr [esp+0x40]
    { uint32_t ea = (uint32_t)(0x83EF08u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0016A126 fadd [0x0083EF08]
    c.esp = c.esp + 0x14u;  // 0016A12C add esp, 0x14
    FstpF(c, c.esp + 0x1Cu);  // 0016A12F fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0016A133 fld [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0016A137 movss xmm2, dword ptr [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0016A13D fmul [esp+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0016A141 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0016A145 mulss xmm1, xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0016A149 movss [esp+0x14], xmm1
    c.ecx = R32(c.esp + 0x14u);  // 0016A14F mov ecx, [esp+0x14]
    FstpF(c, c.esp + 0x10u);  // 0016A153 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 0016A157 mov eax, [esp+0x10]
    W32(c.esp + 0x28u, c.eax);  // 0016A15B mov [esp+0x28], eax
    c.eax = R32(0x922EE0u);  // 0016A15F mov eax, [0x00922EE0]
    ua = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016A166 movss [esp+0x18], xmm0
    c.edx = R32(c.esp + 0x18u);  // 0016A16C mov edx, [esp+0x18]
    W32(c.esp + 0x2Cu, c.ecx);  // 0016A170 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 0016A174 mov [esp+0x30], edx
    if (ua != 0) {  // 0016A178 jz 0x0016A17F
        c.edi = c.eax + 0x4u;  // 0016A17A lea edi, [eax+0x04]
        goto loc_0016A181;  // 0016A17D jmp 0x0016A181
    }
    c.edi = 0u;  // 0016A17F xor edi, edi
loc_0016A181:
    c.eax = c.esp + 0x28u;  // 0016A181 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0016A185 push eax
    Push(c, c.ecx);  // 0016A186 push ecx
    c.eax = c.esp;  // 0016A187 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0016A189 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0016A18D mov [eax], esi
    CallAt(c, 0x0012B660, 0x0016A194);  // 0016A18F call 0x0012B660
    c.edx = R32(c.edi);  // 0016A194 mov edx, [edi]
    c.esp = c.esp + 0x4u;  // 0016A196 add esp, 0x04
    Push(c, c.eax);  // 0016A199 push eax
    c.ecx = c.esp + 0xB0u;  // 0016A19A lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0016A1A1 push ecx
    Push(c, c.ecx);  // 0016A1A2 push ecx
    c.eax = c.esp;  // 0016A1A3 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0016A1A5 mov [esp+0x50], esp
    Push(c, 0x12F6C0u);  // 0016A1A9 push 0x12F6C0
    Push(c, 0x0u);  // 0016A1AE push 0x00
    Push(c, 0x0u);  // 0016A1B0 push 0x00
    Push(c, 0x0u);  // 0016A1B2 push 0x00
    Push(c, 0x0u);  // 0016A1B4 push 0x00
    W32(c.eax, c.edx);  // 0016A1B6 mov [eax], edx
    CallAt(c, 0x0017AE80, 0x0016A1BD);  // 0016A1B8 call 0x0017AE80
    c.esp = c.esp + 0x24u;  // 0016A1BD add esp, 0x24
    goto loc_0016A209;  // 0016A1C0 jmp 0x0016A209
loc_0016A1C2:
    Push(c, 0x831E14u);  // 0016A1C2 push 0x831E14
    c.ecx = c.esp + 0x20u;  // 0016A1C7 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0016A1D0);  // 0016A1CB call 0x0011EB50
    Push(c, c.ecx);  // 0016A1D0 push ecx
    c.eax = c.esp;  // 0016A1D1 mov eax, esp
    W32(c.esp + 0xA4u, 0x2u);  // 0016A1D3 mov dword ptr [esp+0xA4], 0x02
    W32(c.esp + 0x44u, c.esp);  // 0016A1DE mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0016A1E2 mov [eax], esi
    CallAt(c, 0x0012B660, 0x0016A1E9);  // 0016A1E4 call 0x0012B660
    c.ecx = c.esp + 0x20u;  // 0016A1E9 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0016A1ED push ecx
    Push(c, c.eax);  // 0016A1EE push eax
    Push(c, c.esi);  // 0016A1EF push esi
    CallAt(c, R32(0x9224D8u), 0x0016A1F6);  // 0016A1F0 call [0x009224D8]
    c.esp = c.esp + 0x10u;  // 0016A1F6 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0016A1F9 lea ecx, [esp+0x1C]
    W32(c.esp + 0xA0u, c.edi);  // 0016A1FD mov [esp+0xA0], edi
    CallAt(c, 0x0011D640, 0x0016A209);  // 0016A204 call 0x0011D640
loc_0016A209:
    c.ecx = R32(0x922EE0u);  // 0016A209 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x20u;  // 0016A20F lea edx, [esp+0x20]
    Push(c, c.edx);  // 0016A213 push edx
    c.eax = c.esp + 0x48u;  // 0016A214 lea eax, [esp+0x48]
    c.ebx = 0xFC1193Cu;  // 0016A218 mov ebx, 0xFC1193C
    Push(c, c.eax);  // 0016A21D push eax
    c.ecx = c.ecx + 0x744u;  // 0016A21E add ecx, 0x744
    W32(c.esp + 0x28u, c.ebx);  // 0016A224 mov [esp+0x28], ebx
    CallAt(c, 0x00464380, 0x0016A22D);  // 0016A228 call 0x00464380
    c.ecx = c.eax;  // 0016A22D mov ecx, eax
    CallAt(c, 0x004612F0, 0x0016A234);  // 0016A22F call 0x004612F0
    c.eax = R32(c.eax + 0x8u);  // 0016A234 mov eax, [eax+0x08]
    Push(c, c.eax);  // 0016A237 push eax
    CallAt(c, R32(0x92222Cu), 0x0016A23E);  // 0016A238 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 0016A23E add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 0016A241 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0016A245 push ecx
    c.ecx = R32(0x922EE0u);  // 0016A246 mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x48u;  // 0016A24C lea edx, [esp+0x48]
    Push(c, c.edx);  // 0016A250 push edx
    c.ecx = c.ecx + 0x744u;  // 0016A251 add ecx, 0x744
    c.edi = c.eax;  // 0016A257 mov edi, eax
    W32(c.esp + 0x28u, c.ebx);  // 0016A259 mov [esp+0x28], ebx
    CallAt(c, 0x00464380, 0x0016A262);  // 0016A25D call 0x00464380
    c.ecx = c.eax;  // 0016A262 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0016A269);  // 0016A264 call 0x004612F0
    c.ebp = c.eax;  // 0016A269 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0016A26E jb 0x0016A27F
        c.ecx = c.edi + 0x4u;  // 0016A270 lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 0016A273 push ecx
        c.edx = c.edi + 0x1u;  // 0016A274 lea edx, [edi+0x01]
        Push(c, c.edx);  // 0016A277 push edx
        c.ecx = c.ebp;  // 0016A278 mov ecx, ebp
        CallAt(c, 0x0045D480, 0x0016A27F);  // 0016A27A call 0x0045D480
    }
    c.eax = R32(c.ebp);  // 0016A27F mov eax, [ebp]
    c.ecx = c.esp + 0x54u;  // 0016A282 lea ecx, [esp+0x54]
    c.eax = c.eax + c.edi * 4;  // 0016A286 lea eax, [eax+edi*4]
    c.edi = R32(c.eax);  // 0016A289 mov edi, [eax]
    Push(c, c.esi);  // 0016A28B push esi
    Push(c, c.ecx);  // 0016A28C push ecx
    CallAt(c, R32(0x922BA0u), 0x0016A293);  // 0016A28D call [0x00922BA0]
    c.edx = R32(c.eax);  // 0016A293 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0016A295 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0016A299 mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0016A29C mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0016A2A0 mov edx, [eax+0x08]
    c.eax = c.esp + 0x50u;  // 0016A2A3 lea eax, [esp+0x50]
    Push(c, c.esi);  // 0016A2A7 push esi
    Push(c, c.eax);  // 0016A2A8 push eax
    W32(c.esp + 0x4Cu, c.edx);  // 0016A2A9 mov [esp+0x4C], edx
    CallAt(c, R32(0x922B20u), 0x0016A2B3);  // 0016A2AD call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016A2B3 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0016A2B5 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0016A2B9 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0016A2BC push edi
    W32(c.esp + 0x28u, c.edx);  // 0016A2BD mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0016A2C1 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x48u;  // 0016A2C4 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0016A2C8 push ecx
    c.edx = c.esp + 0x28u;  // 0016A2C9 lea edx, [esp+0x28]
    W32(c.esp + 0x30u, c.eax);  // 0016A2CD mov [esp+0x30], eax
    Push(c, c.edx);  // 0016A2D1 push edx
    goto loc_0016A599;  // 0016A2D2 jmp 0x0016A599
loc_0016A2D7:
    if ((c.ebx & 0xFF) == 0) goto loc_0016A479;  // 0016A2D9 jz 0x0016A479
    Push(c, 0x3Cu);  // 0016A2DF push 0x3C
    CallAt(c, R32(0x92222Cu), 0x0016A2E7);  // 0016A2E1 call [0x0092222C]
    Push(c, 0x1Eu);  // 0016A2E7 push 0x1E
    c.edi = c.eax;  // 0016A2E9 mov edi, eax
    CallAt(c, R32(0x92222Cu), 0x0016A2F1);  // 0016A2EB call [0x0092222C]
    c.eax = c.eax - 0xFu;  // 0016A2F1 sub eax, 0x0F
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016A2F4 cvtsi2ss xmm0, eax
    c.eax = 0xFFFFFFE2u;  // 0016A2F8 mov eax, 0xFFFFFFE2
    c.eax = c.eax - c.edi;  // 0016A2FD sub eax, edi
    c.ecx = c.esp + 0x5Cu;  // 0016A2FF lea ecx, [esp+0x5C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016A303 movss [esp+0x28], xmm0
    Push(c, c.esi);  // 0016A309 push esi
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016A30A cvtsi2ss xmm0, eax
    Push(c, c.ecx);  // 0016A30E push ecx
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0016A30F movss [esp+0x58], xmm0
    CallAt(c, R32(0x922BA0u), 0x0016A31B);  // 0016A315 call [0x00922BA0]
    c.edx = R32(c.eax);  // 0016A31B mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0016A31D mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0016A320 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0016A324 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0016A327 movss xmm2, dword ptr [esp+0x20]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x58u));  // 0016A32D addss xmm2, [esp+0x58]
    W32(c.esp + 0x24u, c.ecx);  // 0016A333 mov [esp+0x24], ecx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0016A337 movss xmm0, dword ptr [esp+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 0016A33D addss xmm0, [esp+0x30]
    W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 0016A343 movss [esp+0x20], xmm2
    c.eax = R32(c.esp + 0x20u);  // 0016A349 mov eax, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0016A34D movss [esp+0x24], xmm0
    c.ecx = R32(c.esp + 0x24u);  // 0016A353 mov ecx, [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016A357 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x28u, c.edx);  // 0016A35F mov [esp+0x28], edx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0016A363 movss xmm1, dword ptr [esp+0x28]
    W32(c.esp + 0x38u, c.eax);  // 0016A369 mov [esp+0x38], eax
    c.eax = c.esp + 0x38u;  // 0016A36D lea eax, [esp+0x38]
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 0016A371 movss [esp+0x28], xmm1
    c.edx = R32(c.esp + 0x28u);  // 0016A377 mov edx, [esp+0x28]
    W32(c.esp + 0x3Cu, c.ecx);  // 0016A37B mov [esp+0x3C], ecx
    Push(c, c.eax);  // 0016A37F push eax
    c.ecx = c.esp + 0x24u;  // 0016A380 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0016A384 push ecx
    W32(c.esp + 0x48u, c.edx);  // 0016A385 mov [esp+0x48], edx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016A389 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0016A38F movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0016A395 movss [esp+0x30], xmm0
    CallAt(c, R32(0x922290u), 0x0016A3A1);  // 0016A39B call [0x00922290]
    c.edx = R32(c.esp + 0x28u);  // 0016A3A1 mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 0016A3A5 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 0016A3A9 mov ecx, [esp+0x30]
    Push(c, 0x43960000u);  // 0016A3AD push 0x43960000
    W32(c.esp + 0x44u, c.edx);  // 0016A3B2 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0016A3B6 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 0016A3BA mov [esp+0x4C], ecx
    CallAt(c, R32(0x922230u), 0x0016A3C4);  // 0016A3BE call [0x00922230]
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0016A3C4 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0016A3CA movss xmm0, dword ptr [esp+0x4C]
    { uint32_t ea = (uint32_t)(0x83EC30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0016A3D0 fadd [0x0083EC30]
    c.esp = c.esp + 0x1Cu;  // 0016A3D6 add esp, 0x1C
    FstpF(c, c.esp + 0x1Cu);  // 0016A3D9 fstp [esp+0x1C]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0016A3DD movss xmm2, dword ptr [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0016A3E3 fld [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0016A3E7 fmul [esp+0x28]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0016A3EB mulss xmm1, xmm2
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 0016A3EF movss [esp+0x14], xmm1
    c.eax = R32(c.esp + 0x14u);  // 0016A3F5 mov eax, [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0016A3F9 mulss xmm0, xmm2
    FstpF(c, c.esp + 0x10u);  // 0016A3FD fstp [esp+0x10]
    c.edx = R32(c.esp + 0x10u);  // 0016A401 mov edx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.eax);  // 0016A405 mov [esp+0x2C], eax
    c.eax = R32(0x922EE0u);  // 0016A409 mov eax, [0x00922EE0]
    ua = c.eax;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016A410 movss [esp+0x18], xmm0
    c.ecx = R32(c.esp + 0x18u);  // 0016A416 mov ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edx);  // 0016A41A mov [esp+0x28], edx
    W32(c.esp + 0x30u, c.ecx);  // 0016A41E mov [esp+0x30], ecx
    if (ua != 0) {  // 0016A422 jz 0x0016A429
        c.edi = c.eax + 0x4u;  // 0016A424 lea edi, [eax+0x04]
        goto loc_0016A42B;  // 0016A427 jmp 0x0016A42B
    }
    c.edi = 0u;  // 0016A429 xor edi, edi
loc_0016A42B:
    c.edx = c.esp + 0x28u;  // 0016A42B lea edx, [esp+0x28]
    Push(c, c.edx);  // 0016A42F push edx
    Push(c, c.esi);  // 0016A430 push esi
    CallAt(c, 0x0011DB20, 0x0016A436);  // 0016A431 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016A436 add esp, 0x04
    if (c.eax == 0) {  // 0016A43B jnz 0x0016A442
        c.eax = 0x922E94u;  // 0016A43D mov eax, 0x922E94
    }
    Push(c, 0x1A7E7545u);  // 0016A442 push 0x1A7E7545
    c.ecx = c.eax;  // 0016A447 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0016A44E);  // 0016A449 call 0x00458DA0
    Push(c, c.eax);  // 0016A44E push eax
    c.eax = c.esp + 0xB0u;  // 0016A44F lea eax, [esp+0xB0]
    Push(c, c.eax);  // 0016A456 push eax
    Push(c, c.ecx);  // 0016A457 push ecx
    c.ecx = R32(c.edi);  // 0016A458 mov ecx, [edi]
    c.eax = c.esp;  // 0016A45A mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0016A45C mov [esp+0x50], esp
    Push(c, 0x12F6C0u);  // 0016A460 push 0x12F6C0
    Push(c, 0x0u);  // 0016A465 push 0x00
    Push(c, 0x0u);  // 0016A467 push 0x00
    Push(c, 0x0u);  // 0016A469 push 0x00
    Push(c, 0x0u);  // 0016A46B push 0x00
    W32(c.eax, c.ecx);  // 0016A46D mov [eax], ecx
    CallAt(c, 0x0017AE80, 0x0016A474);  // 0016A46F call 0x0017AE80
    c.esp = c.esp + 0x24u;  // 0016A474 add esp, 0x24
    goto loc_0016A4D0;  // 0016A477 jmp 0x0016A4D0
loc_0016A479:
    Push(c, 0x831E14u);  // 0016A479 push 0x831E14
    c.ecx = c.esp + 0x20u;  // 0016A47E lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0016A487);  // 0016A482 call 0x0011EB50
    Push(c, c.esi);  // 0016A487 push esi
    W32(c.esp + 0xA4u, 0x3u);  // 0016A488 mov dword ptr [esp+0xA4], 0x03
    CallAt(c, 0x0011DB20, 0x0016A498);  // 0016A493 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016A498 add esp, 0x04
    if (c.eax == 0) {  // 0016A49D jnz 0x0016A4A4
        c.eax = 0x922E94u;  // 0016A49F mov eax, 0x922E94
    }
    Push(c, 0x1A7E7545u);  // 0016A4A4 push 0x1A7E7545
    c.ecx = c.eax;  // 0016A4A9 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0016A4B0);  // 0016A4AB call 0x00458DA0
    c.edx = c.esp + 0x1Cu;  // 0016A4B0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0016A4B4 push edx
    Push(c, c.eax);  // 0016A4B5 push eax
    Push(c, c.esi);  // 0016A4B6 push esi
    CallAt(c, R32(0x9224D8u), 0x0016A4BD);  // 0016A4B7 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 0016A4BD add esp, 0x0C
    c.ecx = c.esp + 0x1Cu;  // 0016A4C0 lea ecx, [esp+0x1C]
    W32(c.esp + 0xA0u, c.edi);  // 0016A4C4 mov [esp+0xA0], edi
    CallAt(c, 0x0011D640, 0x0016A4D0);  // 0016A4CB call 0x0011D640
loc_0016A4D0:
    c.eax = c.esp + 0x20u;  // 0016A4D0 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0016A4D4 push eax
    c.ecx = c.esp + 0x48u;  // 0016A4D5 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0016A4D9 push ecx
    c.ecx = R32(0x922EE0u);  // 0016A4DA mov ecx, [0x00922EE0]
    c.ebx = 0xD5CDD358u;  // 0016A4E0 mov ebx, 0xD5CDD358
    c.ecx = c.ecx + 0x744u;  // 0016A4E5 add ecx, 0x744
    W32(c.esp + 0x28u, c.ebx);  // 0016A4EB mov [esp+0x28], ebx
    CallAt(c, 0x00464380, 0x0016A4F4);  // 0016A4EF call 0x00464380
    c.ecx = c.eax;  // 0016A4F4 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0016A4FB);  // 0016A4F6 call 0x004612F0
    c.eax = R32(c.eax + 0x8u);  // 0016A4FB mov eax, [eax+0x08]
    Push(c, c.eax);  // 0016A4FE push eax
    CallAt(c, R32(0x92222Cu), 0x0016A505);  // 0016A4FF call [0x0092222C]
    c.ecx = R32(0x922EE0u);  // 0016A505 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x4u;  // 0016A50B add esp, 0x04
    c.edx = c.esp + 0x20u;  // 0016A50E lea edx, [esp+0x20]
    c.edi = c.eax;  // 0016A512 mov edi, eax
    Push(c, c.edx);  // 0016A514 push edx
    c.eax = c.esp + 0x48u;  // 0016A515 lea eax, [esp+0x48]
    Push(c, c.eax);  // 0016A519 push eax
    c.ecx = c.ecx + 0x744u;  // 0016A51A add ecx, 0x744
    W32(c.esp + 0x28u, c.ebx);  // 0016A520 mov [esp+0x28], ebx
    CallAt(c, 0x00464380, 0x0016A529);  // 0016A524 call 0x00464380
    c.ecx = c.eax;  // 0016A529 mov ecx, eax
    CallAt(c, 0x004612F0, 0x0016A530);  // 0016A52B call 0x004612F0
    c.ebp = c.eax;  // 0016A530 mov ebp, eax
    if (c.edi >= R32(c.ebp + 0x8u)) {  // 0016A535 jb 0x0016A546
        c.edx = c.edi + 0x4u;  // 0016A537 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0016A53A push edx
        c.eax = c.edi + 0x1u;  // 0016A53B lea eax, [edi+0x01]
        Push(c, c.eax);  // 0016A53E push eax
        c.ecx = c.ebp;  // 0016A53F mov ecx, ebp
        CallAt(c, 0x0045D480, 0x0016A546);  // 0016A541 call 0x0045D480
    }
    c.ecx = R32(c.ebp);  // 0016A546 mov ecx, [ebp]
    c.eax = c.ecx + c.edi * 4;  // 0016A549 lea eax, [ecx+edi*4]
    c.edi = R32(c.eax);  // 0016A54C mov edi, [eax]
    c.edx = c.esp + 0x54u;  // 0016A54E lea edx, [esp+0x54]
    Push(c, c.esi);  // 0016A552 push esi
    Push(c, c.edx);  // 0016A553 push edx
    CallAt(c, R32(0x922BA0u), 0x0016A55A);  // 0016A554 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 0016A55A mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0016A55C mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0016A560 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0016A563 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0016A567 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x50u;  // 0016A56A lea ecx, [esp+0x50]
    Push(c, c.esi);  // 0016A56E push esi
    Push(c, c.ecx);  // 0016A56F push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0016A570 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x0016A57A);  // 0016A574 call [0x00922B20]
    c.edx = R32(c.eax);  // 0016A57A mov edx, [eax]
    W32(c.esp + 0x20u, c.edx);  // 0016A57C mov [esp+0x20], edx
    c.ecx = R32(c.eax + 0x4u);  // 0016A580 mov ecx, [eax+0x04]
    W32(c.esp + 0x24u, c.ecx);  // 0016A583 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x8u);  // 0016A587 mov edx, [eax+0x08]
    Push(c, c.edi);  // 0016A58A push edi
    c.eax = c.esp + 0x48u;  // 0016A58B lea eax, [esp+0x48]
    Push(c, c.eax);  // 0016A58F push eax
    c.ecx = c.esp + 0x28u;  // 0016A590 lea ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.edx);  // 0016A594 mov [esp+0x30], edx
    Push(c, c.ecx);  // 0016A598 push ecx
loc_0016A599:
    Push(c, 0x632EF00u);  // 0016A599 push 0x632EF00
    Push(c, c.esi);  // 0016A59E push esi
    CallAt(c, R32(0x9224C0u), 0x0016A5A5);  // 0016A59F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0016A5A5 add esp, 0x24
    c.eax = 0x199A4u;  // 0016A5A8 mov eax, 0x199A4
    Push(c, c.eax);  // 0016A5AD push eax
    c.ecx = 0x632EF00u;  // 0016A5AE mov ecx, 0x632EF00
    Push(c, c.ecx);  // 0016A5B3 push ecx
    Push(c, c.ecx);  // 0016A5B4 push ecx
    c.eax = c.esp;  // 0016A5B5 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0016A5B7 mov [esp+0x4C], esp
    W32(c.eax, c.esi);  // 0016A5BB mov [eax], esi
    CallAt(c, 0x00135630, 0x0016A5C2);  // 0016A5BD call 0x00135630
    LoadSS(c, 0, R32(0x922EB8u));  // 0016A5C2 movss xmm0, dword ptr [0x00922EB8]
    c.esp = c.esp + 0xCu;  // 0016A5CA add esp, 0x0C
    Push(c, 0x0u);  // 0016A5CD push 0x00
    c.ecx = c.esp + 0x8Cu;  // 0016A5CF lea ecx, [esp+0x8C]
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0016A5D6 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0016A5DC movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0016A5E2 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, 0x0u);  // 0016A5E8 mov dword ptr [esp+0x7C], 0x00
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0016A5F0 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0016A5F9 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0016A602 movss [esp+0x88], xmm0
    CallAt(c, 0x0011D5D0, 0x0016A610);  // 0016A60B call 0x0011D5D0
    c.edx = c.esp + 0x54u;  // 0016A610 lea edx, [esp+0x54]
    Push(c, c.esi);  // 0016A614 push esi
    Push(c, c.edx);  // 0016A615 push edx
    W32(c.esp + 0xA8u, 0x4u);  // 0016A616 mov dword ptr [esp+0xA8], 0x04
    CallAt(c, R32(0x922B20u), 0x0016A627);  // 0016A621 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016A627 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0016A629 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0016A62C mov eax, [eax+0x08]
    W32(c.esp + 0x18u, c.ecx);  // 0016A62F mov [esp+0x18], ecx
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 0016A633 movss xmm2, dword ptr [esp+0x18]
    W32(c.esp + 0x20u, c.eax);  // 0016A639 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0016A63D movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EBECu);  // 0016A643 subss xmm0, [0x0083EBEC]
    c.ecx = c.esp + 0x94u;  // 0016A64B lea ecx, [esp+0x94]
    W32(c.esp + 0x1Cu, c.edx);  // 0016A652 mov [esp+0x1C], edx
    LoadSS(c, 1, R32(c.esp + 0x1Cu));  // 0016A656 movss xmm1, dword ptr [esp+0x1C]
    Push(c, c.esi);  // 0016A65C push esi
    Push(c, c.ecx);  // 0016A65D push ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0016A65E movss [esp+0x44], xmm2
    W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0016A664 movss [esp+0x48], xmm1
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0016A66A movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922B20u), 0x0016A676);  // 0016A670 call [0x00922B20]
    c.edx = R32(c.eax);  // 0016A676 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0016A678 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0016A67B mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0016A67F mov edx, [eax+0x08]
    c.eax = R32(0x922E84u);  // 0016A682 mov eax, [0x00922E84]
    LoadSS(c, 2, R32(c.esp + 0x20u));  // 0016A687 movss xmm2, dword ptr [esp+0x20]
    Push(c, c.eax);  // 0016A68D push eax
    W32(c.esp + 0x28u, c.ecx);  // 0016A68E mov [esp+0x28], ecx
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0016A692 movss xmm1, dword ptr [esp+0x28]
    Push(c, 0x0u);  // 0016A698 push 0x00
    W32(c.esp + 0x30u, c.edx);  // 0016A69A mov [esp+0x30], edx
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0016A69E movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83ED78u));  // 0016A6A4 addss xmm0, [0x0083ED78]
    c.ecx = c.esp + 0x4Cu;  // 0016A6AC lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0016A6B0 push ecx
    c.edx = c.esp + 0x64u;  // 0016A6B1 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0016A6B5 push edx
    c.eax = c.esp + 0x88u;  // 0016A6B6 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0016A6BD push eax
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0016A6BE movss [esp+0x6C], xmm2
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 0016A6C4 movss [esp+0x70], xmm1
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0016A6CA movss [esp+0x74], xmm0
    CallAt(c, R32(0x922414u), 0x0016A6D6);  // 0016A6D0 call [0x00922414]
    LoadSS(c, 0, R32(c.esp + 0x8Cu));  // 0016A6D6 movss xmm0, dword ptr [esp+0x8C]
    LoadSS(c, 1, R32(0x83EB20u));  // 0016A6DF movss xmm1, dword ptr [0x0083EB20]
    c.esp = c.esp + 0x24u;  // 0016A6E7 add esp, 0x24
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0016A8D0;  // 0016A6ED jbe 0x0016A8D0
    if (!(c.xmm[0].f[0] > F(0x83EAFCu))) goto loc_0016A8D0;  // 0016A6FA jbe 0x0016A8D0
    c.ecx = c.esp + 0x8Cu;  // 0016A700 lea ecx, [esp+0x8C]
    Push(c, c.esi);  // 0016A707 push esi
    Push(c, c.ecx);  // 0016A708 push ecx
    CallAt(c, R32(0x922B20u), 0x0016A70F);  // 0016A709 call [0x00922B20]
    c.edx = R32(c.eax);  // 0016A70F mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0016A711 mov ecx, [eax+0x04]
    W32(c.esp + 0x50u, c.edx);  // 0016A714 mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x8u);  // 0016A718 mov edx, [eax+0x08]
    W32(c.esp + 0x58u, c.edx);  // 0016A71B mov [esp+0x58], edx
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0016A71F movss xmm0, dword ptr [esp+0x58]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x7Cu);  // 0016A725 subss xmm0, [esp+0x7C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016A72B movss [esp+0x28], xmm0
    c.eax = R32(c.esp + 0x28u);  // 0016A731 mov eax, [esp+0x28]
    W32(c.esp + 0x28u, c.eax);  // 0016A735 mov [esp+0x28], eax
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0016A739 movss xmm1, dword ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 0016A73F add esp, 0x08
    fa = c.xmm[1].f[0]; fb = F(0x83ED78u);
    W32(c.esp + 0x4Cu, c.ecx);  // 0016A749 mov [esp+0x4C], ecx
    if (fa > fb) {  // 0016A74D jbe 0x0016A756
        c.eax = 0x1u;  // 0016A74F mov eax, 0x01
        goto loc_0016A758;  // 0016A754 jmp 0x0016A758
    }
    c.eax = 0u;  // 0016A756 xor eax, eax
loc_0016A758:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0016A758 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EAFCu)));  // 0016A763 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016A8D0;  // 0016A767 jnp 0x0016A8D0
    c.ecx = R32(c.esp + 0x6Cu);  // 0016A76D mov ecx, [esp+0x6C]
    c.edx = R32(c.esp + 0x70u);  // 0016A771 mov edx, [esp+0x70]
    c.eax = R32(c.esp + 0x74u);  // 0016A775 mov eax, [esp+0x74]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F0E4u));  // 0016A779 mulss xmm0, [0x0083F0E4]
    W32(c.esp + 0x34u, c.ecx);  // 0016A781 mov [esp+0x34], ecx
    c.ecx = c.esp + 0x10u;  // 0016A785 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0016A789 push ecx
    c.ecx = c.esp + 0xACu;  // 0016A78A lea ecx, [esp+0xAC]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016A791 movss [esp+0x28], xmm0
    W32(c.esp + 0x3Cu, c.edx);  // 0016A797 mov [esp+0x3C], edx
    W32(c.esp + 0x40u, c.eax);  // 0016A79B mov [esp+0x40], eax
    CallAt(c, 0x00119DA0, 0x0016A7A4);  // 0016A79F call 0x00119DA0
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0016A7A4 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x18u);  // 0016A7AA subss xmm0, [esp+0x18]
    c.edx = R32(c.esp + 0x24u);  // 0016A7B0 mov edx, [esp+0x24]
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0016A7B4 movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0016A7BA movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x14u);  // 0016A7C0 subss xmm0, [esp+0x14]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0016A7C6 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016A7CC movss xmm0, dword ptr [esp+0x34]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x10u);  // 0016A7D2 subss xmm0, [esp+0x10]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0016A7D8 movss [esp+0x48], xmm0
    c.xmm[0] = X86Xmm{};  // 0016A7DE xorps xmm0, xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0016A7E1 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0016A7E7 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x24u);  // 0016A7EF divss xmm0, [esp+0x24]
    c.edi = R32(c.esp + 0x1Cu);  // 0016A7F5 mov edi, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0016A7F9 movss [esp+0x20], xmm0
    c.ebx = R32(c.esp + 0x20u);  // 0016A7FF mov ebx, [esp+0x20]
    W32(c.esp + 0x24u, c.edx);  // 0016A803 mov [esp+0x24], edx
    goto loc_0016A810;  // 0016A807 jmp 0x0016A810
loc_0016A810:
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0016A810 movss xmm0, dword ptr [esp+0x24]
    W32(c.esp + 0x20u, c.edi);  // 0016A816 mov [esp+0x20], edi
    if (c.xmm[0].f[0] > F(c.esp + 0x20u)) {  // 0016A81F jbe 0x0016A828
        c.eax = 0x1u;  // 0016A821 mov eax, 0x01
        goto loc_0016A82A;  // 0016A826 jmp 0x0016A82A
    }
    c.eax = 0u;  // 0016A828 xor eax, eax
loc_0016A82A:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016A82A cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016A835 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016A8D0;  // 0016A839 jnp 0x0016A8D0
    Push(c, 0x0u);  // 0016A83F push 0x00
    CallAt(c, 0x0011E540, 0x0016A846);  // 0016A841 call 0x0011E540
    CallAt(c, R32(0x9223C8u), 0x0016A84C);  // 0016A846 call [0x009223C8]
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0016A84C fadd [esp+0x20]
    W32(c.esp + 0x24u, c.ebx);  // 0016A850 mov [esp+0x24], ebx
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 0016A854 movss xmm0, dword ptr [esp+0x24]
    FstpF(c, c.esp + 0x20u);  // 0016A85A fstp [esp+0x20]
    c.edi = R32(c.esp + 0x20u);  // 0016A85E mov edi, [esp+0x20]
    W32(c.esp + 0x68u, c.edi);  // 0016A862 mov [esp+0x68], edi
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x68u));  // 0016A866 mulss xmm0, [esp+0x68]
    c.xmm[1] = c.xmm[0];  // 0016A86C movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x4Cu));  // 0016A86F mulss xmm1, [esp+0x4C]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x14u));  // 0016A875 addss xmm1, [esp+0x14]
    c.xmm[2] = c.xmm[0];  // 0016A87B movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x64u));  // 0016A87E mulss xmm2, [esp+0x64]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.esp + 0x18u));  // 0016A884 addss xmm2, [esp+0x18]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x44u));  // 0016A88A mulss xmm0, [esp+0x44]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 0016A890 addss xmm0, [esp+0x1C]
    c.esp = c.esp - 0x8u;  // 0016A896 sub esp, 0x08
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 0016A899 movss [esp+0x40], xmm1
    c.ecx = R32(c.esp + 0x40u);  // 0016A89F mov ecx, [esp+0x40]
    c.eax = c.esp;  // 0016A8A3 mov eax, esp
    W32(c.eax, c.ecx);  // 0016A8A5 mov [eax], ecx
    W32(c.esp + 0x44u, c.xmm[2].u[0]);  // 0016A8A7 movss [esp+0x44], xmm2
    c.edx = R32(c.esp + 0x44u);  // 0016A8AD mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0016A8B1 movss [esp+0x48], xmm0
    c.ecx = R32(c.esp + 0x48u);  // 0016A8B7 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 0016A8BB mov [eax+0x04], edx
    Push(c, c.esi);  // 0016A8BE push esi
    W32(c.eax + 0x8u, c.ecx);  // 0016A8BF mov [eax+0x08], ecx
    CallAt(c, R32(0x922B24u), 0x0016A8C8);  // 0016A8C2 call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 0016A8C8 add esp, 0x10
    goto loc_0016A810;  // 0016A8CB jmp 0x0016A810
loc_0016A8D0:
    Push(c, c.ecx);  // 0016A8D0 push ecx
    c.eax = c.esp;  // 0016A8D1 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0016A8D3 mov [esp+0x44], esp
    W32(c.eax, c.esi);  // 0016A8D7 mov [eax], esi
    CallAt(c, 0x001250A0, 0x0016A8DE);  // 0016A8D9 call 0x001250A0
    c.esp = c.esp + 0x4u;  // 0016A8DE add esp, 0x04
    c.ecx = c.esp + 0x88u;  // 0016A8E1 lea ecx, [esp+0x88]
    W32(c.esp + 0xA0u, 0xFFFFFFFFu);  // 0016A8E8 mov dword ptr [esp+0xA0], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016A8F8);  // 0016A8F3 call 0x0011D640
loc_0016A8F8:
    c.ecx = R32(c.esp + 0x98u);  // 0016A8F8 mov ecx, [esp+0x98]
    c.edi = Pop(c);  // 0016A8FF pop edi
    c.esi = Pop(c);  // 0016A900 pop esi
    c.ebp = Pop(c);  // 0016A901 pop ebp
    W32(c.fs_base, c.ecx);  // 0016A902 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016A909 pop ebx
    c.esp = c.esp + 0x94u;  // 0016A90A add esp, 0x94
    return Ret(c);  // 0016A910 ret
}

// BroScr_VehicleRidersThink (0016ACE0): (a drone on a vehicle, the vehicle) the animations of a drone on a vehicle: by its seat (tag_gunner, tag_driver or a passenger) and the vehicle's speed the idle, driving, hit and shooting animations played at the tag's place one after another, the gunner's shots started (BroScr_DroneShoot), until the vehicle's or its own end
void BroScr_VehicleRidersThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    Push(c, 0xFFFFFFFFu);  // 0016ACE0 push 0xFFFFFFFF
    Push(c, 0x36E7C7u);  // 0016ACE2 push 0x36E7C7
    c.eax = R32(c.fs_base);  // 0016ACE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016ACED push eax
    W32(c.fs_base, c.esp);  // 0016ACEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x410u;  // 0016ACF5 sub esp, 0x410
    Push(c, c.ebx);  // 0016ACFB push ebx
    Push(c, c.ebp);  // 0016ACFC push ebp
    Push(c, c.esi);  // 0016ACFD push esi
    Push(c, c.edi);  // 0016ACFE push edi
    c.esi = R32(c.esp + 0x434u);  // 0016ACFF mov esi, [esp+0x434]
    Push(c, 0xD6E32CDu);  // 0016AD06 push 0xD6E32CD
    c.ebx = 0u;  // 0016AD0B xor ebx, ebx
    Push(c, c.esi);  // 0016AD0D push esi
    W32(c.esp + 0x430u, c.ebx);  // 0016AD0E mov [esp+0x430], ebx
    CallAt(c, R32(0x922188u), 0x0016AD1B);  // 0016AD15 call [0x00922188]
    Push(c, 0x78DBE561u);  // 0016AD1B push 0x78DBE561
    Push(c, c.esi);  // 0016AD20 push esi
    CallAt(c, R32(0x922188u), 0x0016AD27);  // 0016AD21 call [0x00922188]
    Push(c, 0x6730AE8u);  // 0016AD27 push 0x6730AE8
    Push(c, c.esi);  // 0016AD2C push esi
    CallAt(c, R32(0x922188u), 0x0016AD33);  // 0016AD2D call [0x00922188]
    c.edi = R32(c.esp + 0x448u);  // 0016AD33 mov edi, [esp+0x448]
    Push(c, 0x6730AE8u);  // 0016AD3A push 0x6730AE8
    Push(c, c.edi);  // 0016AD3F push edi
    CallAt(c, R32(0x922188u), 0x0016AD46);  // 0016AD40 call [0x00922188]
    Push(c, 0x78DBE561u);  // 0016AD46 push 0x78DBE561
    Push(c, c.edi);  // 0016AD4B push edi
    CallAt(c, R32(0x922188u), 0x0016AD52);  // 0016AD4C call [0x00922188]
    c.eax = R32(0x922EE0u);  // 0016AD52 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x7F8u);  // 0016AD57 mov ecx, [eax+0x7F8]
    c.esp = c.esp + 0x28u;  // 0016AD5D add esp, 0x28
    ua = c.esi; ub = c.ecx;
    c.ecx = c.esp + 0x438u;  // 0016AD62 lea ecx, [esp+0x438]
    if (ua == ub) {  // 0016AD69 jnz 0x0016AD94
        W32(c.esp + 0x428u, 0xFFFFFFFFu);  // 0016AD6B mov dword ptr [esp+0x428], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0016AD7B);  // 0016AD76 call 0x0011D640
        c.ecx = R32(c.esp + 0x420u);  // 0016AD7B mov ecx, [esp+0x420]
        c.edi = Pop(c);  // 0016AD82 pop edi
        c.esi = Pop(c);  // 0016AD83 pop esi
        c.ebp = Pop(c);  // 0016AD84 pop ebp
        W32(c.fs_base, c.ecx);  // 0016AD85 mov fs:[0x00000000], ecx
        c.ebx = Pop(c);  // 0016AD8C pop ebx
        c.esp = c.esp + 0x41Cu;  // 0016AD8D add esp, 0x41C
        return Ret(c);  // 0016AD93 ret
    }
    Push(c, 0x7FA47Cu);  // 0016AD94 push 0x7FA47C
    Push(c, c.ecx);  // 0016AD99 push ecx
    CallAt(c, 0x0011D7C0, 0x0016AD9F);  // 0016AD9A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016AD9F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016ADE9;  // 0016ADA4 jnz 0x0016ADE9
    c.edx = c.esp + 0x438u;  // 0016ADA6 lea edx, [esp+0x438]
    Push(c, 0x7F5C28u);  // 0016ADAD push 0x7F5C28
    Push(c, c.edx);  // 0016ADB2 push edx
    CallAt(c, 0x0011D7C0, 0x0016ADB8);  // 0016ADB3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016ADB8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016ADE9;  // 0016ADBD jnz 0x0016ADE9
    c.eax = c.esp + 0x438u;  // 0016ADBF lea eax, [esp+0x438]
    Push(c, c.eax);  // 0016ADC6 push eax
    c.ecx = c.esp + 0x438u;  // 0016ADC7 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016ADCE push ecx
    Push(c, c.ecx);  // 0016ADCF push ecx
    c.eax = c.esp;  // 0016ADD0 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0016ADD2 mov [esp+0x54], esp
    Push(c, 0x16AA90u);  // 0016ADD6 push 0x16AA90
    Push(c, c.ebx);  // 0016ADDB push ebx
    Push(c, c.ebx);  // 0016ADDC push ebx
    Push(c, c.ebx);  // 0016ADDD push ebx
    Push(c, c.ebx);  // 0016ADDE push ebx
    W32(c.eax, c.edi);  // 0016ADDF mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x0016ADE6);  // 0016ADE1 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 0016ADE6 add esp, 0x20
loc_0016ADE9:
    W8(c.esp + 0x18u, uint8_t(0x1u));  // 0016ADE9 mov byte ptr [esp+0x18], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 0016ADEE mov byte ptr [esp+0x14], 0x00
loc_0016ADF3:
    Push(c, c.edi);  // 0016ADF3 push edi
    CallAt(c, 0x0011DB20, 0x0016ADF9);  // 0016ADF4 call 0x0011DB20
    c.ebp = c.eax;  // 0016ADF9 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0016ADFB add esp, 0x04
    if (c.ebp == c.ebx) {  // 0016AE00 jnz 0x0016AE07
        c.ebp = 0x922E94u;  // 0016AE02 mov ebp, 0x922E94
    }
    Push(c, 0xB8826C68u);  // 0016AE07 push 0xB8826C68
    c.ecx = c.ebp;  // 0016AE0C mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0016AE13);  // 0016AE0E call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016AE15 jnz 0x0016AE29
        c.eax = R32(0x922EC0u);  // 0016AE17 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0016AE1C push eax
        Push(c, 0xB8826C68u);  // 0016AE1D push 0xB8826C68
        c.ecx = c.ebp;  // 0016AE22 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0016AE29);  // 0016AE24 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0016AE29 mov edx, [eax]
    if (c.edx == R32(0x922EF0u)) goto loc_0016B3EA;  // 0016AE31 jz 0x0016B3EA
    c.eax = c.esp + 0x438u;  // 0016AE37 lea eax, [esp+0x438]
    Push(c, 0x7FA47Cu);  // 0016AE3E push 0x7FA47C
    Push(c, c.eax);  // 0016AE43 push eax
    CallAt(c, 0x0011D7C0, 0x0016AE49);  // 0016AE44 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016AE49 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016B3EA;  // 0016AE4E jnz 0x0016B3EA
    c.ecx = c.esp + 0x438u;  // 0016AE54 lea ecx, [esp+0x438]
    Push(c, 0x7F5C28u);  // 0016AE5B push 0x7F5C28
    Push(c, c.ecx);  // 0016AE60 push ecx
    CallAt(c, 0x0011D7C0, 0x0016AE66);  // 0016AE61 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016AE66 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_0016B3EA;  // 0016AE6B jnz 0x0016B3EA
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0016AE71 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) != 0) {  // 0016AE77 jz 0x0016AFEC
        c.edx = c.esp + 0x180u;  // 0016AE7D lea edx, [esp+0x180]
        Push(c, c.edx);  // 0016AE84 push edx
        c.ecx = c.esp + 0x438u;  // 0016AE85 lea ecx, [esp+0x438]
        CallAt(c, 0x0011A170, 0x0016AE91);  // 0016AE8C call 0x0011A170
        c.ecx = c.esp + 0x10u;  // 0016AE91 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0016AE95 push ecx
        Push(c, c.eax);  // 0016AE96 push eax
        c.edx = c.esp + 0x368u;  // 0016AE97 lea edx, [esp+0x368]
        Push(c, c.edx);  // 0016AE9E push edx
        W8(c.esp + 0x434u, uint8_t(0xCu));  // 0016AE9F mov byte ptr [esp+0x434], 0x0C
        W32(c.esp + 0x1Cu, 0x8AF9A2F2u);  // 0016AEA7 mov dword ptr [esp+0x1C], 0x8AF9A2F2
        CallAt(c, 0x0011D8B0, 0x0016AEB4);  // 0016AEAF call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016AEB4 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016AEBA add esp, 0x08
        Push(c, c.eax);  // 0016AEBD push eax
        c.ecx = c.ecx + 0x19Cu;  // 0016AEBE add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0016AEC9);  // 0016AEC4 call 0x004641E0
        c.ecx = c.eax;  // 0016AEC9 mov ecx, eax
        CallAt(c, 0x00461030, 0x0016AED0);  // 0016AECB call 0x00461030
        c.ebp = R32(c.eax);  // 0016AED0 mov ebp, [eax]
        LoadSS(c, 0, R32(0x922EB8u));  // 0016AED2 movss xmm0, dword ptr [0x00922EB8]
        c.eax = c.esp + 0x438u;  // 0016AEDA lea eax, [esp+0x438]
        Push(c, c.eax);  // 0016AEE1 push eax
        c.ecx = c.esp + 0x128u;  // 0016AEE2 lea ecx, [esp+0x128]
        Push(c, c.ecx);  // 0016AEE9 push ecx
        Push(c, c.edi);  // 0016AEEA push edi
        W32(c.esp + 0x130u, c.xmm[0].u[0]);  // 0016AEEB movss [esp+0x130], xmm0
        W32(c.esp + 0x134u, c.xmm[0].u[0]);  // 0016AEF4 movss [esp+0x134], xmm0
        W32(c.esp + 0x138u, c.xmm[0].u[0]);  // 0016AEFD movss [esp+0x138], xmm0
        CallAt(c, R32(0x922620u), 0x0016AF0C);  // 0016AF06 call [0x00922620]
        c.edx = R32(c.esp + 0x130u);  // 0016AF0C mov edx, [esp+0x130]
        c.eax = R32(c.esp + 0x134u);  // 0016AF13 mov eax, [esp+0x134]
        LoadSS(c, 0, R32(0x922EB8u));  // 0016AF1A movss xmm0, dword ptr [0x00922EB8]
        c.ecx = R32(c.esp + 0x138u);  // 0016AF22 mov ecx, [esp+0x138]
        W32(c.esp + 0x2ECu, c.edx);  // 0016AF29 mov [esp+0x2EC], edx
        c.edx = c.esp + 0x444u;  // 0016AF30 lea edx, [esp+0x444]
        W32(c.esp + 0x2F0u, c.eax);  // 0016AF37 mov [esp+0x2F0], eax
        Push(c, c.edx);  // 0016AF3E push edx
        c.eax = c.esp + 0x8Cu;  // 0016AF3F lea eax, [esp+0x8C]
        Push(c, c.eax);  // 0016AF46 push eax
        Push(c, c.edi);  // 0016AF47 push edi
        W32(c.esp + 0x300u, c.ecx);  // 0016AF48 mov [esp+0x300], ecx
        W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0016AF4F movss [esp+0x94], xmm0
        W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0016AF58 movss [esp+0x98], xmm0
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0016AF61 movss [esp+0x9C], xmm0
        CallAt(c, R32(0x92261Cu), 0x0016AF70);  // 0016AF6A call [0x0092261C]
        c.ecx = R32(c.esp + 0x94u);  // 0016AF70 mov ecx, [esp+0x94]
        c.edx = R32(c.esp + 0x98u);  // 0016AF77 mov edx, [esp+0x98]
        c.eax = R32(c.esp + 0x9Cu);  // 0016AF7E mov eax, [esp+0x9C]
        Push(c, c.ebp);  // 0016AF85 push ebp
        W32(c.esp + 0x254u, c.ecx);  // 0016AF86 mov [esp+0x254], ecx
        c.ecx = c.esp + 0x2FCu;  // 0016AF8D lea ecx, [esp+0x2FC]
        Push(c, c.ecx);  // 0016AF94 push ecx
        W32(c.esp + 0x25Cu, c.edx);  // 0016AF95 mov [esp+0x25C], edx
        c.edx = c.esp + 0x258u;  // 0016AF9C lea edx, [esp+0x258]
        Push(c, c.edx);  // 0016AFA3 push edx
        Push(c, 0x54E3B2B6u);  // 0016AFA4 push 0x54E3B2B6
        Push(c, c.esi);  // 0016AFA9 push esi
        W32(c.esp + 0x26Cu, c.eax);  // 0016AFAA mov [esp+0x26C], eax
        CallAt(c, R32(0x9224C0u), 0x0016AFB7);  // 0016AFB1 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0016AFB7 add esp, 0x2C
        c.ecx = c.esp + 0x180u;  // 0016AFBA lea ecx, [esp+0x180]
        W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016AFC1 mov byte ptr [esp+0x428], 0x00
        CallAt(c, 0x0011D640, 0x0016AFCE);  // 0016AFC9 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0016AFCE mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0016AFD3 push eax
        Push(c, c.ecx);  // 0016AFD4 push ecx
        c.eax = c.esp;  // 0016AFD5 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0016AFD7 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0016AFDB mov [eax], esi
        CallAt(c, 0x0011E570, 0x0016AFE2);  // 0016AFDD call 0x0011E570
        W8(c.esp + 0x20u, uint8_t(0x0u));  // 0016AFE2 mov byte ptr [esp+0x20], 0x00
        goto loc_0016C7A0;  // 0016AFE7 jmp 0x0016C7A0
    }
    Push(c, c.ecx);  // 0016AFEC push ecx
    c.eax = c.esp;  // 0016AFED mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0016AFEF mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0016AFF3 mov [eax], edi
    CallAt(c, 0x0012B8D0, 0x0016AFFA);  // 0016AFF5 call 0x0012B8D0
    c.eax = R32(c.eax);  // 0016AFFA mov eax, [eax]
    c.ecx = R32(0x8CD188u);  // 0016AFFC mov ecx, [0x008CD188]
    c.esp = c.esp + 0x4u;  // 0016B002 add esp, 0x04
    if (c.eax != c.ecx) goto loc_0016B0EF;  // 0016B007 jnz 0x0016B0EF
    c.ecx = c.esp + 0x170u;  // 0016B00D lea ecx, [esp+0x170]
    Push(c, c.ecx);  // 0016B014 push ecx
    c.ecx = c.esp + 0x438u;  // 0016B015 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016B021);  // 0016B01C call 0x0011A170
    c.edx = c.esp + 0x10u;  // 0016B021 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0016B025 push edx
    Push(c, c.eax);  // 0016B026 push eax
    c.eax = c.esp + 0x330u;  // 0016B027 lea eax, [esp+0x330]
    Push(c, c.eax);  // 0016B02E push eax
    W8(c.esp + 0x434u, uint8_t(0xDu));  // 0016B02F mov byte ptr [esp+0x434], 0x0D
    W32(c.esp + 0x1Cu, 0xE0D0EEA0u);  // 0016B037 mov dword ptr [esp+0x1C], 0xE0D0EEA0
    CallAt(c, 0x0011D8B0, 0x0016B044);  // 0016B03F call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016B044 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016B04A add esp, 0x08
    Push(c, c.eax);  // 0016B04D push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016B04E add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016B059);  // 0016B054 call 0x004641E0
    c.ecx = c.eax;  // 0016B059 mov ecx, eax
    CallAt(c, 0x00461030, 0x0016B060);  // 0016B05B call 0x00461030
    c.ebp = R32(c.eax);  // 0016B060 mov ebp, [eax]
    c.ecx = c.esp + 0x438u;  // 0016B062 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016B069 push ecx
    c.edx = c.esp + 0x434u;  // 0016B06A lea edx, [esp+0x434]
    Push(c, c.edx);  // 0016B071 push edx
    c.eax = c.esp + 0x3C8u;  // 0016B072 lea eax, [esp+0x3C8]
    Push(c, c.eax);  // 0016B079 push eax
    CallAt(c, 0x0011A500, 0x0016B07F);  // 0016B07A call 0x0011A500
    c.ecx = c.esp + 0x444u;  // 0016B07F lea ecx, [esp+0x444]
    Push(c, c.ecx);  // 0016B086 push ecx
    c.edx = c.esp + 0x440u;  // 0016B087 lea edx, [esp+0x440]
    c.ebx = c.eax;  // 0016B08E mov ebx, eax
    Push(c, c.edx);  // 0016B090 push edx
    c.eax = c.esp + 0x3ECu;  // 0016B091 lea eax, [esp+0x3EC]
    Push(c, c.eax);  // 0016B098 push eax
    CallAt(c, 0x0011A4A0, 0x0016B09E);  // 0016B099 call 0x0011A4A0
    Push(c, c.ebp);  // 0016B09E push ebp
    Push(c, c.ebx);  // 0016B09F push ebx
    Push(c, c.eax);  // 0016B0A0 push eax
    Push(c, 0x54E3B2B6u);  // 0016B0A1 push 0x54E3B2B6
    Push(c, c.esi);  // 0016B0A6 push esi
    CallAt(c, R32(0x9224C0u), 0x0016B0AD);  // 0016B0A7 call [0x009224C0]
    c.ecx = c.esp + 0x19Cu;  // 0016B0AD lea ecx, [esp+0x19C]
loc_0016B0B4:
    c.esp = c.esp + 0x2Cu;  // 0016B0B4 add esp, 0x2C
    W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016B0B7 mov byte ptr [esp+0x428], 0x00
    CallAt(c, 0x0011D640, 0x0016B0C4);  // 0016B0BF call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0016B0C4 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0016B0C9 push eax
    Push(c, c.ecx);  // 0016B0CA push ecx
    c.eax = c.esp;  // 0016B0CB mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0016B0CD mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0016B0D1 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0016B0D8);  // 0016B0D3 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0016B0D8 add esp, 0x08
    Push(c, 0x3D4CCCCDu);  // 0016B0DB push 0x3D4CCCCD
    c.ebx = 0u;  // 0016B0E0 xor ebx, ebx
    CallAt(c, 0x0011E4F0, 0x0016B0E7);  // 0016B0E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016B0E7 add esp, 0x04
    goto loc_0016ADF3;  // 0016B0EA jmp 0x0016ADF3
loc_0016B0EF:
    Push(c, c.ecx);  // 0016B0EF push ecx
    c.eax = c.esp;  // 0016B0F0 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0016B0F2 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0016B0F6 mov [eax], edi
    CallAt(c, 0x0012B8D0, 0x0016B0FD);  // 0016B0F8 call 0x0012B8D0
    c.ecx = R32(c.eax);  // 0016B0FD mov ecx, [eax]
    c.eax = R32(0x8CD18Cu);  // 0016B0FF mov eax, [0x008CD18C]
    c.esp = c.esp + 0x4u;  // 0016B104 add esp, 0x04
    if (c.ecx != c.eax) goto loc_0016C7A3;  // 0016B109 jnz 0x0016C7A3
    Push(c, 0x64u);  // 0016B10F push 0x64
    CallAt(c, R32(0x92222Cu), 0x0016B117);  // 0016B111 call [0x0092222C]
    c.ecx = 0u;  // 0016B117 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0016B119 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x46u)) ? 1u : 0u);  // 0016B11F setl cl
    if (c.ecx != c.ebx) goto loc_0016B339;  // 0016B124 jnz 0x0016B339
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x14u)));  // 0016B12A mov cl, byte ptr [esp+0x14]
    if ((c.ecx & 0xFF) != 0) goto loc_0016B339;  // 0016B130 jnz 0x0016B339
    c.edx = 0u;  // 0016B136 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x55u)) ? 1u : 0u);  // 0016B13B setl dl
    W8(c.esp + 0x14u, uint8_t(0x1u));  // 0016B13E mov byte ptr [esp+0x14], 0x01
    c.eax = c.edx;  // 0016B143 mov eax, edx
    if (c.eax != c.ebx) {  // 0016B147 jz 0x0016B243
        c.eax = c.esp + 0x174u;  // 0016B14D lea eax, [esp+0x174]
        Push(c, c.eax);  // 0016B154 push eax
        c.ecx = c.esp + 0x438u;  // 0016B155 lea ecx, [esp+0x438]
        CallAt(c, 0x0011A170, 0x0016B161);  // 0016B15C call 0x0011A170
        c.ecx = c.esp + 0x10u;  // 0016B161 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 0016B165 push ecx
        Push(c, c.eax);  // 0016B166 push eax
        c.edx = c.esp + 0x350u;  // 0016B167 lea edx, [esp+0x350]
        Push(c, c.edx);  // 0016B16E push edx
        W8(c.esp + 0x434u, uint8_t(0xFu));  // 0016B16F mov byte ptr [esp+0x434], 0x0F
        W32(c.esp + 0x1Cu, 0x8A8B7C57u);  // 0016B177 mov dword ptr [esp+0x1C], 0x8A8B7C57
        CallAt(c, 0x0011D8B0, 0x0016B184);  // 0016B17F call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016B184 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016B18A add esp, 0x08
        Push(c, c.eax);  // 0016B18D push eax
        c.ecx = c.ecx + 0x19Cu;  // 0016B18E add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0016B199);  // 0016B194 call 0x004641E0
        c.ecx = c.eax;  // 0016B199 mov ecx, eax
        CallAt(c, 0x00461030, 0x0016B1A0);  // 0016B19B call 0x00461030
        c.ebp = R32(c.eax);  // 0016B1A0 mov ebp, [eax]
        c.eax = c.esp + 0x438u;  // 0016B1A2 lea eax, [esp+0x438]
        Push(c, c.eax);  // 0016B1A9 push eax
        c.ecx = c.esp + 0x434u;  // 0016B1AA lea ecx, [esp+0x434]
        Push(c, c.ecx);  // 0016B1B1 push ecx
        c.edx = c.esp + 0x410u;  // 0016B1B2 lea edx, [esp+0x410]
        Push(c, c.edx);  // 0016B1B9 push edx
        CallAt(c, 0x0011A500, 0x0016B1BF);  // 0016B1BA call 0x0011A500
        c.ebx = c.eax;  // 0016B1BF mov ebx, eax
        c.eax = c.esp + 0x444u;  // 0016B1C1 lea eax, [esp+0x444]
        Push(c, c.eax);  // 0016B1C8 push eax
        c.ecx = c.esp + 0x440u;  // 0016B1C9 lea ecx, [esp+0x440]
        Push(c, c.ecx);  // 0016B1D0 push ecx
        c.edx = c.esp + 0x404u;  // 0016B1D1 lea edx, [esp+0x404]
        Push(c, c.edx);  // 0016B1D8 push edx
        CallAt(c, 0x0011A4A0, 0x0016B1DE);  // 0016B1D9 call 0x0011A4A0
        Push(c, c.ebp);  // 0016B1DE push ebp
        Push(c, c.ebx);  // 0016B1DF push ebx
        Push(c, c.eax);  // 0016B1E0 push eax
        Push(c, 0x54E3B2B6u);  // 0016B1E1 push 0x54E3B2B6
        Push(c, c.esi);  // 0016B1E6 push esi
        CallAt(c, R32(0x9224C0u), 0x0016B1ED);  // 0016B1E7 call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0016B1ED add esp, 0x2C
        c.ecx = c.esp + 0x174u;  // 0016B1F0 lea ecx, [esp+0x174]
        W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016B1F7 mov byte ptr [esp+0x428], 0x00
        CallAt(c, 0x0011D640, 0x0016B204);  // 0016B1FF call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0016B204 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0016B209 push eax
        Push(c, c.ecx);  // 0016B20A push ecx
        c.eax = c.esp;  // 0016B20B mov eax, esp
        W32(c.eax, c.esi);  // 0016B20D mov [eax], esi
        c.eax = c.esp + 0x184u;  // 0016B20F lea eax, [esp+0x184]
        W32(c.esp + 0x18u, c.esp);  // 0016B216 mov [esp+0x18], esp
        Push(c, c.eax);  // 0016B21A push eax
        CallAt(c, 0x0013A250, 0x0016B220);  // 0016B21B call 0x0013A250
        c.esp = c.esp + 0xCu;  // 0016B220 add esp, 0x0C
        c.ecx = c.esp + 0x17Cu;  // 0016B223 lea ecx, [esp+0x17C]
        CallAt(c, 0x0011D640, 0x0016B22F);  // 0016B22A call 0x0011D640
        Push(c, 0x3D4CCCCDu);  // 0016B22F push 0x3D4CCCCD
        c.ebx = 0u;  // 0016B234 xor ebx, ebx
        CallAt(c, 0x0011E4F0, 0x0016B23B);  // 0016B236 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0016B23B add esp, 0x04
        goto loc_0016ADF3;  // 0016B23E jmp 0x0016ADF3
    }
    c.ecx = c.esp + 0x184u;  // 0016B243 lea ecx, [esp+0x184]
    Push(c, c.ecx);  // 0016B24A push ecx
    c.ecx = c.esp + 0x438u;  // 0016B24B lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016B257);  // 0016B252 call 0x0011A170
    c.edx = c.esp + 0x10u;  // 0016B257 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0016B25B push edx
    Push(c, c.eax);  // 0016B25C push eax
    c.eax = c.esp + 0x364u;  // 0016B25D lea eax, [esp+0x364]
    Push(c, c.eax);  // 0016B264 push eax
    W8(c.esp + 0x434u, uint8_t(0x10u));  // 0016B265 mov byte ptr [esp+0x434], 0x10
    W32(c.esp + 0x1Cu, 0x8A8B7C54u);  // 0016B26D mov dword ptr [esp+0x1C], 0x8A8B7C54
    CallAt(c, 0x0011D8B0, 0x0016B27A);  // 0016B275 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016B27A mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016B280 add esp, 0x08
    Push(c, c.eax);  // 0016B283 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016B284 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016B28F);  // 0016B28A call 0x004641E0
    c.ecx = c.eax;  // 0016B28F mov ecx, eax
    CallAt(c, 0x00461030, 0x0016B296);  // 0016B291 call 0x00461030
    c.ebp = R32(c.eax);  // 0016B296 mov ebp, [eax]
    c.ecx = c.esp + 0x438u;  // 0016B298 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016B29F push ecx
    c.edx = c.esp + 0x434u;  // 0016B2A0 lea edx, [esp+0x434]
    Push(c, c.edx);  // 0016B2A7 push edx
    c.eax = c.esp + 0x3D4u;  // 0016B2A8 lea eax, [esp+0x3D4]
    Push(c, c.eax);  // 0016B2AF push eax
    CallAt(c, 0x0011A500, 0x0016B2B5);  // 0016B2B0 call 0x0011A500
    c.ecx = c.esp + 0x444u;  // 0016B2B5 lea ecx, [esp+0x444]
    Push(c, c.ecx);  // 0016B2BC push ecx
    c.edx = c.esp + 0x440u;  // 0016B2BD lea edx, [esp+0x440]
    c.ebx = c.eax;  // 0016B2C4 mov ebx, eax
    Push(c, c.edx);  // 0016B2C6 push edx
    c.eax = c.esp + 0x3F8u;  // 0016B2C7 lea eax, [esp+0x3F8]
    Push(c, c.eax);  // 0016B2CE push eax
    CallAt(c, 0x0011A4A0, 0x0016B2D4);  // 0016B2CF call 0x0011A4A0
    Push(c, c.ebp);  // 0016B2D4 push ebp
    Push(c, c.ebx);  // 0016B2D5 push ebx
    Push(c, c.eax);  // 0016B2D6 push eax
    Push(c, 0x54E3B2B6u);  // 0016B2D7 push 0x54E3B2B6
    Push(c, c.esi);  // 0016B2DC push esi
    CallAt(c, R32(0x9224C0u), 0x0016B2E3);  // 0016B2DD call [0x009224C0]
    c.esp = c.esp + 0x2Cu;  // 0016B2E3 add esp, 0x2C
    c.ecx = c.esp + 0x184u;  // 0016B2E6 lea ecx, [esp+0x184]
    W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016B2ED mov byte ptr [esp+0x428], 0x00
    CallAt(c, 0x0011D640, 0x0016B2FA);  // 0016B2F5 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0016B2FA mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0016B2FF push eax
    Push(c, c.ecx);  // 0016B300 push ecx
    c.eax = c.esp;  // 0016B301 mov eax, esp
    c.ecx = c.esp + 0x194u;  // 0016B303 lea ecx, [esp+0x194]
    W32(c.esp + 0x18u, c.esp);  // 0016B30A mov [esp+0x18], esp
    Push(c, c.ecx);  // 0016B30E push ecx
    W32(c.eax, c.esi);  // 0016B30F mov [eax], esi
    CallAt(c, 0x0013A250, 0x0016B316);  // 0016B311 call 0x0013A250
    c.esp = c.esp + 0xCu;  // 0016B316 add esp, 0x0C
    c.ecx = c.esp + 0x18Cu;  // 0016B319 lea ecx, [esp+0x18C]
    CallAt(c, 0x0011D640, 0x0016B325);  // 0016B320 call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 0016B325 push 0x3D4CCCCD
    c.ebx = 0u;  // 0016B32A xor ebx, ebx
    CallAt(c, 0x0011E4F0, 0x0016B331);  // 0016B32C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016B331 add esp, 0x04
    goto loc_0016ADF3;  // 0016B334 jmp 0x0016ADF3
loc_0016B339:
    c.edx = c.esp + 0x194u;  // 0016B339 lea edx, [esp+0x194]
    Push(c, c.edx);  // 0016B340 push edx
    c.ecx = c.esp + 0x438u;  // 0016B341 lea ecx, [esp+0x438]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 0016B348 mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011A170, 0x0016B352);  // 0016B34D call 0x0011A170
    c.ecx = c.esp + 0x10u;  // 0016B352 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0016B356 push ecx
    Push(c, c.eax);  // 0016B357 push eax
    c.edx = c.esp + 0x36Cu;  // 0016B358 lea edx, [esp+0x36C]
    Push(c, c.edx);  // 0016B35F push edx
    W8(c.esp + 0x434u, uint8_t(0xEu));  // 0016B360 mov byte ptr [esp+0x434], 0x0E
    W32(c.esp + 0x1Cu, 0xE0D0EEA0u);  // 0016B368 mov dword ptr [esp+0x1C], 0xE0D0EEA0
    CallAt(c, 0x0011D8B0, 0x0016B375);  // 0016B370 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016B375 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016B37B add esp, 0x08
    Push(c, c.eax);  // 0016B37E push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016B37F add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016B38A);  // 0016B385 call 0x004641E0
    c.ecx = c.eax;  // 0016B38A mov ecx, eax
    CallAt(c, 0x00461030, 0x0016B391);  // 0016B38C call 0x00461030
    c.ebp = R32(c.eax);  // 0016B391 mov ebp, [eax]
    c.eax = c.esp + 0x438u;  // 0016B393 lea eax, [esp+0x438]
    Push(c, c.eax);  // 0016B39A push eax
    c.ecx = c.esp + 0x434u;  // 0016B39B lea ecx, [esp+0x434]
    Push(c, c.ecx);  // 0016B3A2 push ecx
    c.edx = c.esp + 0x404u;  // 0016B3A3 lea edx, [esp+0x404]
    Push(c, c.edx);  // 0016B3AA push edx
    CallAt(c, 0x0011A500, 0x0016B3B0);  // 0016B3AB call 0x0011A500
    c.ebx = c.eax;  // 0016B3B0 mov ebx, eax
    c.eax = c.esp + 0x444u;  // 0016B3B2 lea eax, [esp+0x444]
    Push(c, c.eax);  // 0016B3B9 push eax
    c.ecx = c.esp + 0x440u;  // 0016B3BA lea ecx, [esp+0x440]
    Push(c, c.ecx);  // 0016B3C1 push ecx
    c.edx = c.esp + 0x428u;  // 0016B3C2 lea edx, [esp+0x428]
    Push(c, c.edx);  // 0016B3C9 push edx
    CallAt(c, 0x0011A4A0, 0x0016B3CF);  // 0016B3CA call 0x0011A4A0
    Push(c, c.ebp);  // 0016B3CF push ebp
    Push(c, c.ebx);  // 0016B3D0 push ebx
    Push(c, c.eax);  // 0016B3D1 push eax
    Push(c, 0x54E3B2B6u);  // 0016B3D2 push 0x54E3B2B6
    Push(c, c.esi);  // 0016B3D7 push esi
    CallAt(c, R32(0x9224C0u), 0x0016B3DE);  // 0016B3D8 call [0x009224C0]
    c.ecx = c.esp + 0x1C0u;  // 0016B3DE lea ecx, [esp+0x1C0]
    goto loc_0016B0B4;  // 0016B3E5 jmp 0x0016B0B4
loc_0016B3EA:
    c.eax = c.esp + 0x438u;  // 0016B3EA lea eax, [esp+0x438]
    Push(c, 0x7FA47Cu);  // 0016B3F1 push 0x7FA47C
    Push(c, c.eax);  // 0016B3F6 push eax
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0016B3F7 mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D7C0, 0x0016B401);  // 0016B3FC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016B401 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0016B406 jz 0x0016B5A6
        c.ecx = c.esp + 0x19Cu;  // 0016B40C lea ecx, [esp+0x19C]
        Push(c, c.ecx);  // 0016B413 push ecx
        c.ecx = c.esp + 0x438u;  // 0016B414 lea ecx, [esp+0x438]
        CallAt(c, 0x0011A170, 0x0016B420);  // 0016B41B call 0x0011A170
        Push(c, c.eax);  // 0016B420 push eax
        c.edx = c.esp + 0x334u;  // 0016B421 lea edx, [esp+0x334]
        Push(c, c.edx);  // 0016B428 push edx
        W8(c.esp + 0x430u, uint8_t(0x1u));  // 0016B429 mov byte ptr [esp+0x430], 0x01
        W32(c.esp + 0x18u, 0x8AA69263u);  // 0016B431 mov dword ptr [esp+0x18], 0x8AA69263
        CallAt(c, 0x0011D8B0, 0x0016B43E);  // 0016B439 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016B43E mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016B444 add esp, 0x08
        Push(c, c.eax);  // 0016B447 push eax
        c.ecx = c.ecx + 0x19Cu;  // 0016B448 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0016B453);  // 0016B44E call 0x004641E0
        c.ebp = c.eax;  // 0016B453 mov ebp, eax
        c.eax = c.esp + 0x10u;  // 0016B455 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0016B459 push eax
        c.ecx = c.esp + 0x40u;  // 0016B45A lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0016B45E push ecx
        c.ecx = c.ebp;  // 0016B45F mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x0016B466);  // 0016B461 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 0016B466 mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x3Cu);  // 0016B469 mov eax, [esp+0x3C]
        if (c.eax == c.ecx) {  // 0016B46F jnz 0x0016B4A0
            c.edx = c.esp + 0x1E8u;  // 0016B471 lea edx, [esp+0x1E8]
            Push(c, c.edx);  // 0016B478 push edx
            c.eax = c.esp + 0x3B4u;  // 0016B479 lea eax, [esp+0x3B4]
            Push(c, c.eax);  // 0016B480 push eax
            c.ecx = c.ebp;  // 0016B481 mov ecx, ebp
            W32(c.esp + 0x1F0u, 0x8AA69263u);  // 0016B483 mov dword ptr [esp+0x1F0], 0x8AA69263
            W32(c.esp + 0x1F4u, c.ebx);  // 0016B48E mov [esp+0x1F4], ebx
            CallAt(c, 0x004608A0, 0x0016B49A);  // 0016B495 call 0x004608A0
            c.eax = R32(c.eax);  // 0016B49A mov eax, [eax]
            W32(c.esp + 0x3Cu, c.eax);  // 0016B49C mov [esp+0x3C], eax
        }
        LoadSS(c, 0, R32(0x922EB8u));  // 0016B4A0 movss xmm0, dword ptr [0x00922EB8]
        c.ebp = R32(c.eax + 0xCu);  // 0016B4A8 mov ebp, [eax+0x0C]
        c.ecx = c.esp + 0x438u;  // 0016B4AB lea ecx, [esp+0x438]
        Push(c, c.ecx);  // 0016B4B2 push ecx
        c.edx = c.esp + 0x50u;  // 0016B4B3 lea edx, [esp+0x50]
        Push(c, c.edx);  // 0016B4B7 push edx
        Push(c, c.edi);  // 0016B4B8 push edi
        W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0016B4B9 movss [esp+0x58], xmm0
        W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0016B4BF movss [esp+0x5C], xmm0
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0016B4C5 movss [esp+0x60], xmm0
        CallAt(c, R32(0x922620u), 0x0016B4D1);  // 0016B4CB call [0x00922620]
        c.eax = R32(c.esp + 0x58u);  // 0016B4D1 mov eax, [esp+0x58]
        c.ecx = R32(c.esp + 0x5Cu);  // 0016B4D5 mov ecx, [esp+0x5C]
        LoadSS(c, 0, R32(0x922EB8u));  // 0016B4D9 movss xmm0, dword ptr [0x00922EB8]
        c.edx = R32(c.esp + 0x60u);  // 0016B4E1 mov edx, [esp+0x60]
        W32(c.esp + 0x2BCu, c.eax);  // 0016B4E5 mov [esp+0x2BC], eax
        c.eax = c.esp + 0x444u;  // 0016B4EC lea eax, [esp+0x444]
        W32(c.esp + 0x2C0u, c.ecx);  // 0016B4F3 mov [esp+0x2C0], ecx
        Push(c, c.eax);  // 0016B4FA push eax
        c.ecx = c.esp + 0xA4u;  // 0016B4FB lea ecx, [esp+0xA4]
        Push(c, c.ecx);  // 0016B502 push ecx
        Push(c, c.edi);  // 0016B503 push edi
        W32(c.esp + 0x2D0u, c.edx);  // 0016B504 mov [esp+0x2D0], edx
        W32(c.esp + 0xACu, c.xmm[0].u[0]);  // 0016B50B movss [esp+0xAC], xmm0
        W32(c.esp + 0xB0u, c.xmm[0].u[0]);  // 0016B514 movss [esp+0xB0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0016B51D movss [esp+0xB4], xmm0
        CallAt(c, R32(0x92261Cu), 0x0016B52C);  // 0016B526 call [0x0092261C]
        c.edx = R32(c.esp + 0xACu);  // 0016B52C mov edx, [esp+0xAC]
        c.eax = R32(c.esp + 0xB0u);  // 0016B533 mov eax, [esp+0xB0]
        c.ecx = R32(c.esp + 0xB4u);  // 0016B53A mov ecx, [esp+0xB4]
        Push(c, c.ebp);  // 0016B541 push ebp
        W32(c.esp + 0x26Cu, c.edx);  // 0016B542 mov [esp+0x26C], edx
        c.edx = c.esp + 0x2CCu;  // 0016B549 lea edx, [esp+0x2CC]
        Push(c, c.edx);  // 0016B550 push edx
        W32(c.esp + 0x274u, c.eax);  // 0016B551 mov [esp+0x274], eax
        c.eax = c.esp + 0x270u;  // 0016B558 lea eax, [esp+0x270]
        Push(c, c.eax);  // 0016B55F push eax
        Push(c, 0x54E3B2B6u);  // 0016B560 push 0x54E3B2B6
        Push(c, c.esi);  // 0016B565 push esi
        W32(c.esp + 0x284u, c.ecx);  // 0016B566 mov [esp+0x284], ecx
        CallAt(c, R32(0x9224C0u), 0x0016B573);  // 0016B56D call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0016B573 add esp, 0x2C
        c.ecx = c.esp + 0x19Cu;  // 0016B576 lea ecx, [esp+0x19C]
        W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016B57D mov byte ptr [esp+0x428], 0x00
        CallAt(c, 0x0011D640, 0x0016B58A);  // 0016B585 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0016B58A mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0016B58F push eax
        Push(c, c.ecx);  // 0016B590 push ecx
        c.eax = c.esp;  // 0016B591 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0016B593 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0016B597 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0016B59E);  // 0016B599 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0016B59E add esp, 0x08
        goto loc_0016ADF3;  // 0016B5A1 jmp 0x0016ADF3
    }
    Push(c, c.edi);  // 0016B5A6 push edi
    CallAt(c, R32(0x922B38u), 0x0016B5AD);  // 0016B5A7 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0016B5AD fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 0016B5B3 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0016B5B6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0016B5B8 fstp st0
    if (da > db) {  // 0016B5BA jbe 0x0016B5C3
        c.eax = 0x1u;  // 0016B5BC mov eax, 0x01
        goto loc_0016B5C5;  // 0016B5C1 jmp 0x0016B5C5
    }
    c.eax = 0u;  // 0016B5C3 xor eax, eax
loc_0016B5C5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016B5C5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016B5D0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016B950;  // 0016B5D4 jnp 0x0016B950
    // 0016B5DA lea ebx, [ebx] (filler)
loc_0016B5E0:
    Push(c, c.edi);  // 0016B5E0 push edi
    CallAt(c, R32(0x922B38u), 0x0016B5E7);  // 0016B5E1 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0016B5E7 fld [0x0083EB94]
    c.esp = c.esp + 0x4u;  // 0016B5ED add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0016B5F0 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0016B5F2 fstp st0
    if (da > db) {  // 0016B5F4 jbe 0x0016B5FD
        c.eax = 0x1u;  // 0016B5F6 mov eax, 0x01
        goto loc_0016B5FF;  // 0016B5FB jmp 0x0016B5FF
    }
    c.eax = 0u;  // 0016B5FD xor eax, eax
loc_0016B5FF:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016B5FF cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016B60A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016B60E jnp 0x0016B7C3
        c.ecx = c.esp + 0x1A4u;  // 0016B614 lea ecx, [esp+0x1A4]
        Push(c, c.ecx);  // 0016B61B push ecx
        c.ecx = c.esp + 0x438u;  // 0016B61C lea ecx, [esp+0x438]
        CallAt(c, 0x0011A170, 0x0016B628);  // 0016B623 call 0x0011A170
        Push(c, c.eax);  // 0016B628 push eax
        c.edx = c.esp + 0x35Cu;  // 0016B629 lea edx, [esp+0x35C]
        Push(c, c.edx);  // 0016B630 push edx
        W8(c.esp + 0x430u, uint8_t(0x2u));  // 0016B631 mov byte ptr [esp+0x430], 0x02
        W32(c.esp + 0x18u, 0x3453EC23u);  // 0016B639 mov dword ptr [esp+0x18], 0x3453EC23
        CallAt(c, 0x0011D8B0, 0x0016B646);  // 0016B641 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016B646 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016B64C add esp, 0x08
        Push(c, c.eax);  // 0016B64F push eax
        c.ecx = c.ecx + 0x19Cu;  // 0016B650 add ecx, 0x19C
        CallAt(c, 0x004641E0, 0x0016B65B);  // 0016B656 call 0x004641E0
        c.ebp = c.eax;  // 0016B65B mov ebp, eax
        c.eax = c.esp + 0x10u;  // 0016B65D lea eax, [esp+0x10]
        Push(c, c.eax);  // 0016B661 push eax
        c.ecx = c.esp + 0x44u;  // 0016B662 lea ecx, [esp+0x44]
        Push(c, c.ecx);  // 0016B666 push ecx
        c.ecx = c.ebp;  // 0016B667 mov ecx, ebp
        CallAt(c, 0x0045E6D0, 0x0016B66E);  // 0016B669 call 0x0045E6D0
        c.ecx = R32(c.ebp + 0x8u);  // 0016B66E mov ecx, [ebp+0x08]
        c.eax = R32(c.esp + 0x40u);  // 0016B671 mov eax, [esp+0x40]
        if (c.eax == c.ecx) {  // 0016B677 jnz 0x0016B6A8
            c.edx = c.esp + 0x1D8u;  // 0016B679 lea edx, [esp+0x1D8]
            Push(c, c.edx);  // 0016B680 push edx
            c.eax = c.esp + 0x3BCu;  // 0016B681 lea eax, [esp+0x3BC]
            Push(c, c.eax);  // 0016B688 push eax
            c.ecx = c.ebp;  // 0016B689 mov ecx, ebp
            W32(c.esp + 0x1E0u, 0x3453EC23u);  // 0016B68B mov dword ptr [esp+0x1E0], 0x3453EC23
            W32(c.esp + 0x1E4u, c.ebx);  // 0016B696 mov [esp+0x1E4], ebx
            CallAt(c, 0x004608A0, 0x0016B6A2);  // 0016B69D call 0x004608A0
            c.eax = R32(c.eax);  // 0016B6A2 mov eax, [eax]
            W32(c.esp + 0x40u, c.eax);  // 0016B6A4 mov [esp+0x40], eax
        }
        LoadSS(c, 0, R32(0x922EB8u));  // 0016B6A8 movss xmm0, dword ptr [0x00922EB8]
        c.ebp = R32(c.eax + 0xCu);  // 0016B6B0 mov ebp, [eax+0x0C]
        c.ecx = c.esp + 0x438u;  // 0016B6B3 lea ecx, [esp+0x438]
        Push(c, c.ecx);  // 0016B6BA push ecx
        c.edx = c.esp + 0x158u;  // 0016B6BB lea edx, [esp+0x158]
        Push(c, c.edx);  // 0016B6C2 push edx
        Push(c, c.edi);  // 0016B6C3 push edi
        W32(c.esp + 0x160u, c.xmm[0].u[0]);  // 0016B6C4 movss [esp+0x160], xmm0
        W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 0016B6CD movss [esp+0x164], xmm0
        W32(c.esp + 0x168u, c.xmm[0].u[0]);  // 0016B6D6 movss [esp+0x168], xmm0
        CallAt(c, R32(0x922620u), 0x0016B6E5);  // 0016B6DF call [0x00922620]
        c.eax = R32(c.esp + 0x160u);  // 0016B6E5 mov eax, [esp+0x160]
        c.ecx = R32(c.esp + 0x164u);  // 0016B6EC mov ecx, [esp+0x164]
        LoadSS(c, 0, R32(0x922EB8u));  // 0016B6F3 movss xmm0, dword ptr [0x00922EB8]
        c.edx = R32(c.esp + 0x168u);  // 0016B6FB mov edx, [esp+0x168]
        W32(c.esp + 0x31Cu, c.eax);  // 0016B702 mov [esp+0x31C], eax
        c.eax = c.esp + 0x444u;  // 0016B709 lea eax, [esp+0x444]
        W32(c.esp + 0x320u, c.ecx);  // 0016B710 mov [esp+0x320], ecx
        Push(c, c.eax);  // 0016B717 push eax
        c.ecx = c.esp + 0xBCu;  // 0016B718 lea ecx, [esp+0xBC]
        Push(c, c.ecx);  // 0016B71F push ecx
        Push(c, c.edi);  // 0016B720 push edi
        W32(c.esp + 0x330u, c.edx);  // 0016B721 mov [esp+0x330], edx
        W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0016B728 movss [esp+0xC4], xmm0
        W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 0016B731 movss [esp+0xC8], xmm0
        W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0016B73A movss [esp+0xCC], xmm0
        CallAt(c, R32(0x92261Cu), 0x0016B749);  // 0016B743 call [0x0092261C]
        c.edx = R32(c.esp + 0xC4u);  // 0016B749 mov edx, [esp+0xC4]
        c.eax = R32(c.esp + 0xC8u);  // 0016B750 mov eax, [esp+0xC8]
        c.ecx = R32(c.esp + 0xCCu);  // 0016B757 mov ecx, [esp+0xCC]
        Push(c, c.ebp);  // 0016B75E push ebp
        W32(c.esp + 0x284u, c.edx);  // 0016B75F mov [esp+0x284], edx
        c.edx = c.esp + 0x32Cu;  // 0016B766 lea edx, [esp+0x32C]
        Push(c, c.edx);  // 0016B76D push edx
        W32(c.esp + 0x28Cu, c.eax);  // 0016B76E mov [esp+0x28C], eax
        c.eax = c.esp + 0x288u;  // 0016B775 lea eax, [esp+0x288]
        Push(c, c.eax);  // 0016B77C push eax
        Push(c, 0x54E3B2B6u);  // 0016B77D push 0x54E3B2B6
        Push(c, c.esi);  // 0016B782 push esi
        W32(c.esp + 0x29Cu, c.ecx);  // 0016B783 mov [esp+0x29C], ecx
        CallAt(c, R32(0x9224C0u), 0x0016B790);  // 0016B78A call [0x009224C0]
        c.esp = c.esp + 0x2Cu;  // 0016B790 add esp, 0x2C
        c.ecx = c.esp + 0x1A4u;  // 0016B793 lea ecx, [esp+0x1A4]
        W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016B79A mov byte ptr [esp+0x428], 0x00
        CallAt(c, 0x0011D640, 0x0016B7A7);  // 0016B7A2 call 0x0011D640
        c.eax = 0x54E3B2B6u;  // 0016B7A7 mov eax, 0x54E3B2B6
        Push(c, c.eax);  // 0016B7AC push eax
        Push(c, c.ecx);  // 0016B7AD push ecx
        c.eax = c.esp;  // 0016B7AE mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0016B7B0 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 0016B7B4 mov [eax], esi
        CallAt(c, 0x0011E570, 0x0016B7BB);  // 0016B7B6 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0016B7BB add esp, 0x08
        goto loc_0016B5E0;  // 0016B7BE jmp 0x0016B5E0
    }
    c.ecx = c.esp + 0x1ACu;  // 0016B7C3 lea ecx, [esp+0x1AC]
    Push(c, c.ecx);  // 0016B7CA push ecx
    c.ecx = c.esp + 0x438u;  // 0016B7CB lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016B7D7);  // 0016B7D2 call 0x0011A170
    Push(c, c.eax);  // 0016B7D7 push eax
    c.edx = c.esp + 0x33Cu;  // 0016B7D8 lea edx, [esp+0x33C]
    Push(c, c.edx);  // 0016B7DF push edx
    W8(c.esp + 0x430u, uint8_t(0x3u));  // 0016B7E0 mov byte ptr [esp+0x430], 0x03
    W32(c.esp + 0x18u, 0x8BD5B2F2u);  // 0016B7E8 mov dword ptr [esp+0x18], 0x8BD5B2F2
    CallAt(c, 0x0011D8B0, 0x0016B7F5);  // 0016B7F0 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016B7F5 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016B7FB add esp, 0x08
    Push(c, c.eax);  // 0016B7FE push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016B7FF add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016B80A);  // 0016B805 call 0x004641E0
    c.ebp = c.eax;  // 0016B80A mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016B80C lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016B810 push eax
    c.ecx = c.esp + 0x28u;  // 0016B811 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0016B815 push ecx
    c.ecx = c.ebp;  // 0016B816 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016B81D);  // 0016B818 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016B81D mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x24u);  // 0016B820 mov eax, [esp+0x24]
    if (c.eax == c.ecx) {  // 0016B826 jnz 0x0016B857
        c.edx = c.esp + 0x1E0u;  // 0016B828 lea edx, [esp+0x1E0]
        Push(c, c.edx);  // 0016B82F push edx
        c.eax = c.esp + 0x394u;  // 0016B830 lea eax, [esp+0x394]
        Push(c, c.eax);  // 0016B837 push eax
        c.ecx = c.ebp;  // 0016B838 mov ecx, ebp
        W32(c.esp + 0x1E8u, 0x8BD5B2F2u);  // 0016B83A mov dword ptr [esp+0x1E8], 0x8BD5B2F2
        W32(c.esp + 0x1ECu, c.ebx);  // 0016B845 mov [esp+0x1EC], ebx
        CallAt(c, 0x004608A0, 0x0016B851);  // 0016B84C call 0x004608A0
        c.eax = R32(c.eax);  // 0016B851 mov eax, [eax]
        W32(c.esp + 0x24u, c.eax);  // 0016B853 mov [esp+0x24], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016B857 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016B85F mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016B862 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016B869 push ecx
    c.edx = c.esp + 0x110u;  // 0016B86A lea edx, [esp+0x110]
    Push(c, c.edx);  // 0016B871 push edx
    Push(c, c.edi);  // 0016B872 push edi
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 0016B873 movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0016B87C movss [esp+0x11C], xmm0
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 0016B885 movss [esp+0x120], xmm0
    CallAt(c, R32(0x922620u), 0x0016B894);  // 0016B88E call [0x00922620]
    c.eax = R32(c.esp + 0x118u);  // 0016B894 mov eax, [esp+0x118]
    c.ecx = R32(c.esp + 0x11Cu);  // 0016B89B mov ecx, [esp+0x11C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016B8A2 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x120u);  // 0016B8AA mov edx, [esp+0x120]
    W32(c.esp + 0x214u, c.eax);  // 0016B8B1 mov [esp+0x214], eax
    c.eax = c.esp + 0x444u;  // 0016B8B8 lea eax, [esp+0x444]
    W32(c.esp + 0x218u, c.ecx);  // 0016B8BF mov [esp+0x218], ecx
    Push(c, c.eax);  // 0016B8C6 push eax
    c.ecx = c.esp + 0xD4u;  // 0016B8C7 lea ecx, [esp+0xD4]
    Push(c, c.ecx);  // 0016B8CE push ecx
    Push(c, c.edi);  // 0016B8CF push edi
    W32(c.esp + 0x228u, c.edx);  // 0016B8D0 mov [esp+0x228], edx
    W32(c.esp + 0xDCu, c.xmm[0].u[0]);  // 0016B8D7 movss [esp+0xDC], xmm0
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 0016B8E0 movss [esp+0xE0], xmm0
    W32(c.esp + 0xE4u, c.xmm[0].u[0]);  // 0016B8E9 movss [esp+0xE4], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016B8F8);  // 0016B8F2 call [0x0092261C]
    c.edx = R32(c.esp + 0xDCu);  // 0016B8F8 mov edx, [esp+0xDC]
    c.eax = R32(c.esp + 0xE0u);  // 0016B8FF mov eax, [esp+0xE0]
    c.ecx = R32(c.esp + 0xE4u);  // 0016B906 mov ecx, [esp+0xE4]
    Push(c, c.ebp);  // 0016B90D push ebp
    W32(c.esp + 0x29Cu, c.edx);  // 0016B90E mov [esp+0x29C], edx
    c.edx = c.esp + 0x224u;  // 0016B915 lea edx, [esp+0x224]
    Push(c, c.edx);  // 0016B91C push edx
    W32(c.esp + 0x2A4u, c.eax);  // 0016B91D mov [esp+0x2A4], eax
    c.eax = c.esp + 0x2A0u;  // 0016B924 lea eax, [esp+0x2A0]
    Push(c, c.eax);  // 0016B92B push eax
    Push(c, 0x54E3B2B6u);  // 0016B92C push 0x54E3B2B6
    Push(c, c.esi);  // 0016B931 push esi
    W32(c.esp + 0x2B4u, c.ecx);  // 0016B932 mov [esp+0x2B4], ecx
    CallAt(c, R32(0x9224C0u), 0x0016B93F);  // 0016B939 call [0x009224C0]
    c.ecx = c.esp + 0x1D8u;  // 0016B93F lea ecx, [esp+0x1D8]
    goto loc_0016C77C;  // 0016B946 jmp 0x0016C77C
loc_0016B950:
    Push(c, c.edi);  // 0016B950 push edi
    CallAt(c, R32(0x922B38u), 0x0016B957);  // 0016B951 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0016B957 fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0016B95D fxch st1
    c.esp = c.esp + 0x4u;  // 0016B95F add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0016B962 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0016B964 fstp st0
    if (da > db) {  // 0016B966 jbe 0x0016B96F
        c.eax = 0x1u;  // 0016B968 mov eax, 0x01
        goto loc_0016B971;  // 0016B96D jmp 0x0016B971
    }
    c.eax = 0u;  // 0016B96F xor eax, eax
loc_0016B971:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016B971 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016B97C lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016C608;  // 0016B980 jnp 0x0016C608
    Push(c, c.edi);  // 0016B986 push edi
    CallAt(c, 0x0011DB20, 0x0016B98C);  // 0016B987 call 0x0011DB20
    c.ebp = c.eax;  // 0016B98C mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0016B98E add esp, 0x04
    if (c.ebp == c.ebx) {  // 0016B993 jnz 0x0016B99A
        c.ebp = 0x922E94u;  // 0016B995 mov ebp, 0x922E94
    }
    Push(c, 0x59CB9DD1u);  // 0016B99A push 0x59CB9DD1
    c.ecx = c.ebp;  // 0016B99F mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0016B9A6);  // 0016B9A1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016B9A8 jnz 0x0016B9BC
        c.eax = R32(0x922EB4u);  // 0016B9AA mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0016B9AF push eax
        Push(c, 0x59CB9DD1u);  // 0016B9B0 push 0x59CB9DD1
        c.ecx = c.ebp;  // 0016B9B5 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0016B9BC);  // 0016B9B7 call 0x0011EA10
    }
    if (R32(c.eax) != 0x7151174u) goto loc_0016BEE5;  // 0016B9C2 jnz 0x0016BEE5
    c.ecx = c.esp + 0x190u;  // 0016B9C8 lea ecx, [esp+0x190]
    Push(c, c.ecx);  // 0016B9CF push ecx
    c.ecx = c.esp + 0x438u;  // 0016B9D0 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016B9DC);  // 0016B9D7 call 0x0011A170
    Push(c, c.eax);  // 0016B9DC push eax
    c.edx = c.esp + 0x354u;  // 0016B9DD lea edx, [esp+0x354]
    Push(c, c.edx);  // 0016B9E4 push edx
    W8(c.esp + 0x430u, uint8_t(0x4u));  // 0016B9E5 mov byte ptr [esp+0x430], 0x04
    W32(c.esp + 0x18u, 0x95F5DF60u);  // 0016B9ED mov dword ptr [esp+0x18], 0x95F5DF60
    CallAt(c, 0x0011D8B0, 0x0016B9FA);  // 0016B9F5 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016B9FA mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016BA00 add esp, 0x08
    Push(c, c.eax);  // 0016BA03 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016BA04 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016BA0F);  // 0016BA0A call 0x004641E0
    c.ebp = c.eax;  // 0016BA0F mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016BA11 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016BA15 push eax
    c.ecx = c.esp + 0x48u;  // 0016BA16 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0016BA1A push ecx
    c.ecx = c.ebp;  // 0016BA1B mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016BA22);  // 0016BA1D call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016BA22 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x44u);  // 0016BA25 mov eax, [esp+0x44]
    if (c.eax == c.ecx) {  // 0016BA2B jnz 0x0016BA5C
        c.edx = c.esp + 0x1F0u;  // 0016BA2D lea edx, [esp+0x1F0]
        Push(c, c.edx);  // 0016BA34 push edx
        c.eax = c.esp + 0x36Cu;  // 0016BA35 lea eax, [esp+0x36C]
        Push(c, c.eax);  // 0016BA3C push eax
        c.ecx = c.ebp;  // 0016BA3D mov ecx, ebp
        W32(c.esp + 0x1F8u, 0x95F5DF60u);  // 0016BA3F mov dword ptr [esp+0x1F8], 0x95F5DF60
        W32(c.esp + 0x1FCu, c.ebx);  // 0016BA4A mov [esp+0x1FC], ebx
        CallAt(c, 0x004608A0, 0x0016BA56);  // 0016BA51 call 0x004608A0
        c.eax = R32(c.eax);  // 0016BA56 mov eax, [eax]
        W32(c.esp + 0x44u, c.eax);  // 0016BA58 mov [esp+0x44], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BA5C movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016BA64 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016BA67 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016BA6E push ecx
    c.edx = c.esp + 0x140u;  // 0016BA6F lea edx, [esp+0x140]
    Push(c, c.edx);  // 0016BA76 push edx
    Push(c, c.edi);  // 0016BA77 push edi
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 0016BA78 movss [esp+0x148], xmm0
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 0016BA81 movss [esp+0x14C], xmm0
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 0016BA8A movss [esp+0x150], xmm0
    CallAt(c, R32(0x922620u), 0x0016BA99);  // 0016BA93 call [0x00922620]
    c.eax = R32(c.esp + 0x148u);  // 0016BA99 mov eax, [esp+0x148]
    c.ecx = R32(c.esp + 0x14Cu);  // 0016BAA0 mov ecx, [esp+0x14C]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BAA7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x150u);  // 0016BAAF mov edx, [esp+0x150]
    W32(c.esp + 0x304u, c.eax);  // 0016BAB6 mov [esp+0x304], eax
    c.eax = c.esp + 0x444u;  // 0016BABD lea eax, [esp+0x444]
    W32(c.esp + 0x308u, c.ecx);  // 0016BAC4 mov [esp+0x308], ecx
    Push(c, c.eax);  // 0016BACB push eax
    c.ecx = c.esp + 0xECu;  // 0016BACC lea ecx, [esp+0xEC]
    Push(c, c.ecx);  // 0016BAD3 push ecx
    Push(c, c.edi);  // 0016BAD4 push edi
    W32(c.esp + 0x318u, c.edx);  // 0016BAD5 mov [esp+0x318], edx
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 0016BADC movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 0016BAE5 movss [esp+0xF8], xmm0
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 0016BAEE movss [esp+0xFC], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016BAFD);  // 0016BAF7 call [0x0092261C]
    c.edx = R32(c.esp + 0xF4u);  // 0016BAFD mov edx, [esp+0xF4]
    c.eax = R32(c.esp + 0xF8u);  // 0016BB04 mov eax, [esp+0xF8]
    c.ecx = R32(c.esp + 0xFCu);  // 0016BB0B mov ecx, [esp+0xFC]
    Push(c, c.ebp);  // 0016BB12 push ebp
    W32(c.esp + 0x2B4u, c.edx);  // 0016BB13 mov [esp+0x2B4], edx
    c.edx = c.esp + 0x314u;  // 0016BB1A lea edx, [esp+0x314]
    Push(c, c.edx);  // 0016BB21 push edx
    W32(c.esp + 0x2BCu, c.eax);  // 0016BB22 mov [esp+0x2BC], eax
    c.eax = c.esp + 0x2B8u;  // 0016BB29 lea eax, [esp+0x2B8]
    Push(c, c.eax);  // 0016BB30 push eax
    Push(c, 0x54E3B2B6u);  // 0016BB31 push 0x54E3B2B6
    Push(c, c.esi);  // 0016BB36 push esi
    W32(c.esp + 0x2CCu, c.ecx);  // 0016BB37 mov [esp+0x2CC], ecx
    CallAt(c, R32(0x9224C0u), 0x0016BB44);  // 0016BB3E call [0x009224C0]
    c.ecx = c.esp + 0x1BCu;  // 0016BB44 lea ecx, [esp+0x1BC]
loc_0016BB4B:
    c.esp = c.esp + 0x2Cu;  // 0016BB4B add esp, 0x2C
    W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016BB4E mov byte ptr [esp+0x428], 0x00
    CallAt(c, 0x0011D640, 0x0016BB5B);  // 0016BB56 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0016BB5B mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0016BB60 push eax
    Push(c, c.ecx);  // 0016BB61 push ecx
    c.eax = c.esp;  // 0016BB62 mov eax, esp
    W32(c.eax, c.esi);  // 0016BB64 mov [eax], esi
    W32(c.esp + 0x18u, c.esp);  // 0016BB66 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x0016BB6F);  // 0016BB6A call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0016BB6F add esp, 0x08
    Push(c, c.edi);  // 0016BB72 push edi
    CallAt(c, 0x0011DB20, 0x0016BB78);  // 0016BB73 call 0x0011DB20
    c.ebp = c.eax;  // 0016BB78 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0016BB7A add esp, 0x04
    if (c.ebp == c.ebx) {  // 0016BB7F jnz 0x0016BB86
        c.ebp = 0x922E94u;  // 0016BB81 mov ebp, 0x922E94
    }
    Push(c, 0x59CB9DD1u);  // 0016BB86 push 0x59CB9DD1
    c.ecx = c.ebp;  // 0016BB8B mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0016BB92);  // 0016BB8D call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016BB94 jnz 0x0016BBA8
        c.eax = R32(0x922EB4u);  // 0016BB96 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0016BB9B push eax
        Push(c, 0x59CB9DD1u);  // 0016BB9C push 0x59CB9DD1
        c.ecx = c.ebp;  // 0016BBA1 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0016BBA8);  // 0016BBA3 call 0x0011EA10
    }
    if (R32(c.eax) != 0x7151174u) goto loc_0016BD5D;  // 0016BBAE jnz 0x0016BD5D
    Push(c, c.edi);  // 0016BBB4 push edi
    CallAt(c, R32(0x922B38u), 0x0016BBBB);  // 0016BBB5 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0016BBBB fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0016BBC1 fxch st1
    c.esp = c.esp + 0x4u;  // 0016BBC3 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0016BBC6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0016BBC8 fstp st0
    if (da > db) {  // 0016BBCA jbe 0x0016BBD3
        c.eax = 0x1u;  // 0016BBCC mov eax, 0x01
        goto loc_0016BBD5;  // 0016BBD1 jmp 0x0016BBD5
    }
    c.eax = 0u;  // 0016BBD3 xor eax, eax
loc_0016BBD5:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016BBD5 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016BBE0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016BD5D;  // 0016BBE4 jnp 0x0016BD5D
    c.ecx = c.esp + 0x178u;  // 0016BBEA lea ecx, [esp+0x178]
    Push(c, c.ecx);  // 0016BBF1 push ecx
    c.ecx = c.esp + 0x438u;  // 0016BBF2 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016BBFE);  // 0016BBF9 call 0x0011A170
    Push(c, c.eax);  // 0016BBFE push eax
    c.edx = c.esp + 0x344u;  // 0016BBFF lea edx, [esp+0x344]
    Push(c, c.edx);  // 0016BC06 push edx
    W8(c.esp + 0x430u, uint8_t(0x5u));  // 0016BC07 mov byte ptr [esp+0x430], 0x05
    W32(c.esp + 0x18u, 0x8BA57D74u);  // 0016BC0F mov dword ptr [esp+0x18], 0x8BA57D74
    CallAt(c, 0x0011D8B0, 0x0016BC1C);  // 0016BC17 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016BC1C mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016BC22 add esp, 0x08
    Push(c, c.eax);  // 0016BC25 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016BC26 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016BC31);  // 0016BC2C call 0x004641E0
    c.ebp = c.eax;  // 0016BC31 mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016BC33 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016BC37 push eax
    c.ecx = c.esp + 0x30u;  // 0016BC38 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0016BC3C push ecx
    c.ecx = c.ebp;  // 0016BC3D mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016BC44);  // 0016BC3F call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016BC44 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x2Cu);  // 0016BC47 mov eax, [esp+0x2C]
    if (c.eax == c.ecx) {  // 0016BC4D jnz 0x0016BC7E
        c.edx = c.esp + 0x200u;  // 0016BC4F lea edx, [esp+0x200]
        Push(c, c.edx);  // 0016BC56 push edx
        c.eax = c.esp + 0x3A4u;  // 0016BC57 lea eax, [esp+0x3A4]
        Push(c, c.eax);  // 0016BC5E push eax
        c.ecx = c.ebp;  // 0016BC5F mov ecx, ebp
        W32(c.esp + 0x208u, 0x8BA57D74u);  // 0016BC61 mov dword ptr [esp+0x208], 0x8BA57D74
        W32(c.esp + 0x20Cu, c.ebx);  // 0016BC6C mov [esp+0x20C], ebx
        CallAt(c, 0x004608A0, 0x0016BC78);  // 0016BC73 call 0x004608A0
        c.eax = R32(c.eax);  // 0016BC78 mov eax, [eax]
        W32(c.esp + 0x2Cu, c.eax);  // 0016BC7A mov [esp+0x2C], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BC7E movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016BC86 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016BC89 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016BC90 push ecx
    c.edx = c.esp + 0x5Cu;  // 0016BC91 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 0016BC95 push edx
    Push(c, c.edi);  // 0016BC96 push edi
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0016BC97 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0016BC9D movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0016BCA3 movss [esp+0x6C], xmm0
    CallAt(c, R32(0x922620u), 0x0016BCAF);  // 0016BCA9 call [0x00922620]
    c.eax = R32(c.esp + 0x64u);  // 0016BCAF mov eax, [esp+0x64]
    c.ecx = R32(c.esp + 0x68u);  // 0016BCB3 mov ecx, [esp+0x68]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BCB7 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x6Cu);  // 0016BCBF mov edx, [esp+0x6C]
    W32(c.esp + 0x220u, c.eax);  // 0016BCC3 mov [esp+0x220], eax
    c.eax = c.esp + 0x444u;  // 0016BCCA lea eax, [esp+0x444]
    W32(c.esp + 0x224u, c.ecx);  // 0016BCD1 mov [esp+0x224], ecx
    Push(c, c.eax);  // 0016BCD8 push eax
    c.ecx = c.esp + 0x80u;  // 0016BCD9 lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0016BCE0 push ecx
    Push(c, c.edi);  // 0016BCE1 push edi
    W32(c.esp + 0x234u, c.edx);  // 0016BCE2 mov [esp+0x234], edx
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0016BCE9 movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0016BCF2 movss [esp+0x8C], xmm0
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0016BCFB movss [esp+0x90], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016BD0A);  // 0016BD04 call [0x0092261C]
    c.edx = R32(c.esp + 0x88u);  // 0016BD0A mov edx, [esp+0x88]
    c.eax = R32(c.esp + 0x8Cu);  // 0016BD11 mov eax, [esp+0x8C]
    c.ecx = R32(c.esp + 0x90u);  // 0016BD18 mov ecx, [esp+0x90]
    Push(c, c.ebp);  // 0016BD1F push ebp
    W32(c.esp + 0x248u, c.edx);  // 0016BD20 mov [esp+0x248], edx
    c.edx = c.esp + 0x230u;  // 0016BD27 lea edx, [esp+0x230]
    Push(c, c.edx);  // 0016BD2E push edx
    W32(c.esp + 0x250u, c.eax);  // 0016BD2F mov [esp+0x250], eax
    c.eax = c.esp + 0x24Cu;  // 0016BD36 lea eax, [esp+0x24C]
    Push(c, c.eax);  // 0016BD3D push eax
    Push(c, 0x54E3B2B6u);  // 0016BD3E push 0x54E3B2B6
    Push(c, c.esi);  // 0016BD43 push esi
    W32(c.esp + 0x260u, c.ecx);  // 0016BD44 mov [esp+0x260], ecx
    CallAt(c, R32(0x9224C0u), 0x0016BD51);  // 0016BD4B call [0x009224C0]
    c.ecx = c.esp + 0x1A4u;  // 0016BD51 lea ecx, [esp+0x1A4]
    goto loc_0016BB4B;  // 0016BD58 jmp 0x0016BB4B
loc_0016BD5D:
    c.ecx = c.esp + 0x1A0u;  // 0016BD5D lea ecx, [esp+0x1A0]
    Push(c, c.ecx);  // 0016BD64 push ecx
    c.ecx = c.esp + 0x438u;  // 0016BD65 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016BD71);  // 0016BD6C call 0x0011A170
    Push(c, c.eax);  // 0016BD71 push eax
    c.edx = c.esp + 0x330u;  // 0016BD72 lea edx, [esp+0x330]
    Push(c, c.edx);  // 0016BD79 push edx
    W8(c.esp + 0x430u, uint8_t(0x6u));  // 0016BD7A mov byte ptr [esp+0x430], 0x06
    W32(c.esp + 0x18u, 0xBEBBF706u);  // 0016BD82 mov dword ptr [esp+0x18], 0xBEBBF706
    CallAt(c, 0x0011D8B0, 0x0016BD8F);  // 0016BD8A call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016BD8F mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016BD95 add esp, 0x08
    Push(c, c.eax);  // 0016BD98 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016BD99 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016BDA4);  // 0016BD9F call 0x004641E0
    c.ebp = c.eax;  // 0016BDA4 mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016BDA6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016BDAA push eax
    c.ecx = c.esp + 0x20u;  // 0016BDAB lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0016BDAF push ecx
    c.ecx = c.ebp;  // 0016BDB0 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016BDB7);  // 0016BDB2 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016BDB7 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 0016BDBA mov eax, [esp+0x1C]
    if (c.eax == c.ecx) {  // 0016BDC0 jnz 0x0016BDF1
        c.edx = c.esp + 0x1B0u;  // 0016BDC2 lea edx, [esp+0x1B0]
        Push(c, c.edx);  // 0016BDC9 push edx
        c.eax = c.esp + 0x38Cu;  // 0016BDCA lea eax, [esp+0x38C]
        Push(c, c.eax);  // 0016BDD1 push eax
        c.ecx = c.ebp;  // 0016BDD2 mov ecx, ebp
        W32(c.esp + 0x1B8u, 0xBEBBF706u);  // 0016BDD4 mov dword ptr [esp+0x1B8], 0xBEBBF706
        W32(c.esp + 0x1BCu, c.ebx);  // 0016BDDF mov [esp+0x1BC], ebx
        CallAt(c, 0x004608A0, 0x0016BDEB);  // 0016BDE6 call 0x004608A0
        c.eax = R32(c.eax);  // 0016BDEB mov eax, [eax]
        W32(c.esp + 0x1Cu, c.eax);  // 0016BDED mov [esp+0x1C], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BDF1 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016BDF9 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016BDFC lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016BE03 push ecx
    c.edx = c.esp + 0x8Cu;  // 0016BE04 lea edx, [esp+0x8C]
    Push(c, c.edx);  // 0016BE0B push edx
    Push(c, c.edi);  // 0016BE0C push edi
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0016BE0D movss [esp+0x94], xmm0
    W32(c.esp + 0x98u, c.xmm[0].u[0]);  // 0016BE16 movss [esp+0x98], xmm0
    W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0016BE1F movss [esp+0x9C], xmm0
    CallAt(c, R32(0x922620u), 0x0016BE2E);  // 0016BE28 call [0x00922620]
    c.eax = R32(c.esp + 0x94u);  // 0016BE2E mov eax, [esp+0x94]
    c.ecx = R32(c.esp + 0x98u);  // 0016BE35 mov ecx, [esp+0x98]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BE3C movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x9Cu);  // 0016BE44 mov edx, [esp+0x9C]
    W32(c.esp + 0x250u, c.eax);  // 0016BE4B mov [esp+0x250], eax
    c.eax = c.esp + 0x444u;  // 0016BE52 lea eax, [esp+0x444]
    W32(c.esp + 0x254u, c.ecx);  // 0016BE59 mov [esp+0x254], ecx
    Push(c, c.eax);  // 0016BE60 push eax
    c.ecx = c.esp + 0xB0u;  // 0016BE61 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0016BE68 push ecx
    Push(c, c.edi);  // 0016BE69 push edi
    W32(c.esp + 0x264u, c.edx);  // 0016BE6A mov [esp+0x264], edx
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0016BE71 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 0016BE7A movss [esp+0xBC], xmm0
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0016BE83 movss [esp+0xC0], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016BE92);  // 0016BE8C call [0x0092261C]
    c.edx = R32(c.esp + 0xB8u);  // 0016BE92 mov edx, [esp+0xB8]
    c.eax = R32(c.esp + 0xBCu);  // 0016BE99 mov eax, [esp+0xBC]
    c.ecx = R32(c.esp + 0xC0u);  // 0016BEA0 mov ecx, [esp+0xC0]
    Push(c, c.ebp);  // 0016BEA7 push ebp
    W32(c.esp + 0x278u, c.edx);  // 0016BEA8 mov [esp+0x278], edx
    c.edx = c.esp + 0x260u;  // 0016BEAF lea edx, [esp+0x260]
    Push(c, c.edx);  // 0016BEB6 push edx
    W32(c.esp + 0x280u, c.eax);  // 0016BEB7 mov [esp+0x280], eax
    c.eax = c.esp + 0x27Cu;  // 0016BEBE lea eax, [esp+0x27C]
    Push(c, c.eax);  // 0016BEC5 push eax
    Push(c, 0x54E3B2B6u);  // 0016BEC6 push 0x54E3B2B6
    Push(c, c.esi);  // 0016BECB push esi
    W32(c.esp + 0x290u, c.ecx);  // 0016BECC mov [esp+0x290], ecx
    CallAt(c, R32(0x9224C0u), 0x0016BED9);  // 0016BED3 call [0x009224C0]
    c.ecx = c.esp + 0x1CCu;  // 0016BED9 lea ecx, [esp+0x1CC]
    goto loc_0016C454;  // 0016BEE0 jmp 0x0016C454
loc_0016BEE5:
    Push(c, c.edi);  // 0016BEE5 push edi
    CallAt(c, 0x0011DB20, 0x0016BEEB);  // 0016BEE6 call 0x0011DB20
    c.ebp = c.eax;  // 0016BEEB mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0016BEED add esp, 0x04
    if (c.ebp == c.ebx) {  // 0016BEF2 jnz 0x0016BEF9
        c.ebp = 0x922E94u;  // 0016BEF4 mov ebp, 0x922E94
    }
    Push(c, 0x59CB9DD1u);  // 0016BEF9 push 0x59CB9DD1
    c.ecx = c.ebp;  // 0016BEFE mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0016BF05);  // 0016BF00 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016BF07 jnz 0x0016BF1B
        c.eax = R32(0x922EB4u);  // 0016BF09 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0016BF0E push eax
        Push(c, 0x59CB9DD1u);  // 0016BF0F push 0x59CB9DD1
        c.ecx = c.ebp;  // 0016BF14 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0016BF1B);  // 0016BF16 call 0x0011EA10
    }
    if (R32(c.eax) != 0x3798B4u) goto loc_0016C480;  // 0016BF21 jnz 0x0016C480
    c.ecx = c.esp + 0x16Cu;  // 0016BF27 lea ecx, [esp+0x16C]
    Push(c, c.ecx);  // 0016BF2E push ecx
    c.ecx = c.esp + 0x438u;  // 0016BF2F lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016BF3B);  // 0016BF36 call 0x0011A170
    Push(c, c.eax);  // 0016BF3B push eax
    c.edx = c.esp + 0x338u;  // 0016BF3C lea edx, [esp+0x338]
    Push(c, c.edx);  // 0016BF43 push edx
    W8(c.esp + 0x430u, uint8_t(0x7u));  // 0016BF44 mov byte ptr [esp+0x430], 0x07
    W32(c.esp + 0x18u, 0x95F5A760u);  // 0016BF4C mov dword ptr [esp+0x18], 0x95F5A760
    CallAt(c, 0x0011D8B0, 0x0016BF59);  // 0016BF54 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016BF59 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016BF5F add esp, 0x08
    Push(c, c.eax);  // 0016BF62 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016BF63 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016BF6E);  // 0016BF69 call 0x004641E0
    c.ebp = c.eax;  // 0016BF6E mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016BF70 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016BF74 push eax
    c.ecx = c.esp + 0x38u;  // 0016BF75 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0016BF79 push ecx
    c.ecx = c.ebp;  // 0016BF7A mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016BF81);  // 0016BF7C call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016BF81 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x34u);  // 0016BF84 mov eax, [esp+0x34]
    if (c.eax == c.ecx) {  // 0016BF8A jnz 0x0016BFBB
        c.edx = c.esp + 0x1B8u;  // 0016BF8C lea edx, [esp+0x1B8]
        Push(c, c.edx);  // 0016BF93 push edx
        c.eax = c.esp + 0x39Cu;  // 0016BF94 lea eax, [esp+0x39C]
        Push(c, c.eax);  // 0016BF9B push eax
        c.ecx = c.ebp;  // 0016BF9C mov ecx, ebp
        W32(c.esp + 0x1C0u, 0x95F5A760u);  // 0016BF9E mov dword ptr [esp+0x1C0], 0x95F5A760
        W32(c.esp + 0x1C4u, c.ebx);  // 0016BFA9 mov [esp+0x1C4], ebx
        CallAt(c, 0x004608A0, 0x0016BFB5);  // 0016BFB0 call 0x004608A0
        c.eax = R32(c.eax);  // 0016BFB5 mov eax, [eax]
        W32(c.esp + 0x34u, c.eax);  // 0016BFB7 mov [esp+0x34], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016BFBB movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016BFC3 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016BFC6 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016BFCD push ecx
    c.edx = c.esp + 0xBCu;  // 0016BFCE lea edx, [esp+0xBC]
    Push(c, c.edx);  // 0016BFD5 push edx
    Push(c, c.edi);  // 0016BFD6 push edi
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0016BFD7 movss [esp+0xC4], xmm0
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 0016BFE0 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 0016BFE9 movss [esp+0xCC], xmm0
    CallAt(c, R32(0x922620u), 0x0016BFF8);  // 0016BFF2 call [0x00922620]
    c.eax = R32(c.esp + 0xC4u);  // 0016BFF8 mov eax, [esp+0xC4]
    c.ecx = R32(c.esp + 0xC8u);  // 0016BFFF mov ecx, [esp+0xC8]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C006 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xCCu);  // 0016C00E mov edx, [esp+0xCC]
    W32(c.esp + 0x280u, c.eax);  // 0016C015 mov [esp+0x280], eax
    c.eax = c.esp + 0x444u;  // 0016C01C lea eax, [esp+0x444]
    W32(c.esp + 0x284u, c.ecx);  // 0016C023 mov [esp+0x284], ecx
    Push(c, c.eax);  // 0016C02A push eax
    c.ecx = c.esp + 0xE0u;  // 0016C02B lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 0016C032 push ecx
    Push(c, c.edi);  // 0016C033 push edi
    W32(c.esp + 0x294u, c.edx);  // 0016C034 mov [esp+0x294], edx
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 0016C03B movss [esp+0xE8], xmm0
    W32(c.esp + 0xECu, c.xmm[0].u[0]);  // 0016C044 movss [esp+0xEC], xmm0
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 0016C04D movss [esp+0xF0], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016C05C);  // 0016C056 call [0x0092261C]
    c.edx = R32(c.esp + 0xE8u);  // 0016C05C mov edx, [esp+0xE8]
    c.eax = R32(c.esp + 0xECu);  // 0016C063 mov eax, [esp+0xEC]
    c.ecx = R32(c.esp + 0xF0u);  // 0016C06A mov ecx, [esp+0xF0]
    Push(c, c.ebp);  // 0016C071 push ebp
    W32(c.esp + 0x2A8u, c.edx);  // 0016C072 mov [esp+0x2A8], edx
    c.edx = c.esp + 0x290u;  // 0016C079 lea edx, [esp+0x290]
    Push(c, c.edx);  // 0016C080 push edx
    W32(c.esp + 0x2B0u, c.eax);  // 0016C081 mov [esp+0x2B0], eax
    c.eax = c.esp + 0x2ACu;  // 0016C088 lea eax, [esp+0x2AC]
    Push(c, c.eax);  // 0016C08F push eax
    Push(c, 0x54E3B2B6u);  // 0016C090 push 0x54E3B2B6
    Push(c, c.esi);  // 0016C095 push esi
    W32(c.esp + 0x2C0u, c.ecx);  // 0016C096 mov [esp+0x2C0], ecx
    CallAt(c, R32(0x9224C0u), 0x0016C0A3);  // 0016C09D call [0x009224C0]
    c.ecx = c.esp + 0x198u;  // 0016C0A3 lea ecx, [esp+0x198]
loc_0016C0AA:
    c.esp = c.esp + 0x2Cu;  // 0016C0AA add esp, 0x2C
    W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016C0AD mov byte ptr [esp+0x428], 0x00
    CallAt(c, 0x0011D640, 0x0016C0BA);  // 0016C0B5 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0016C0BA mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0016C0BF push eax
    Push(c, c.ecx);  // 0016C0C0 push ecx
    c.eax = c.esp;  // 0016C0C1 mov eax, esp
    W32(c.eax, c.esi);  // 0016C0C3 mov [eax], esi
    W32(c.esp + 0x18u, c.esp);  // 0016C0C5 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x0016C0CE);  // 0016C0C9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0016C0CE add esp, 0x08
    Push(c, c.edi);  // 0016C0D1 push edi
    CallAt(c, 0x0011DB20, 0x0016C0D7);  // 0016C0D2 call 0x0011DB20
    c.ebp = c.eax;  // 0016C0D7 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 0016C0D9 add esp, 0x04
    if (c.ebp == c.ebx) {  // 0016C0DE jnz 0x0016C0E5
        c.ebp = 0x922E94u;  // 0016C0E0 mov ebp, 0x922E94
    }
    Push(c, 0x59CB9DD1u);  // 0016C0E5 push 0x59CB9DD1
    c.ecx = c.ebp;  // 0016C0EA mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x0016C0F1);  // 0016C0EC call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016C0F3 jnz 0x0016C107
        c.eax = R32(0x922EB4u);  // 0016C0F5 mov eax, [0x00922EB4]
        Push(c, c.eax);  // 0016C0FA push eax
        Push(c, 0x59CB9DD1u);  // 0016C0FB push 0x59CB9DD1
        c.ecx = c.ebp;  // 0016C100 mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x0016C107);  // 0016C102 call 0x0011EA10
    }
    if (R32(c.eax) != 0x3798B4u) goto loc_0016C2D1;  // 0016C10D jnz 0x0016C2D1
    Push(c, c.edi);  // 0016C113 push edi
    CallAt(c, R32(0x922B38u), 0x0016C11A);  // 0016C114 call [0x00922B38]
    x87_push(c, double(F(0x83EB94u)));  // 0016C11A fld [0x0083EB94]
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 0016C120 fxch st1
    c.esp = c.esp + 0x4u;  // 0016C122 add esp, 0x04
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0016C125 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0016C127 fstp st0
    if (da > db) {  // 0016C129 jbe 0x0016C132
        c.eax = 0x1u;  // 0016C12B mov eax, 0x01
        goto loc_0016C134;  // 0016C130 jmp 0x0016C134
    }
    c.eax = 0u;  // 0016C132 xor eax, eax
loc_0016C134:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016C134 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0016C13F lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016C2D1;  // 0016C143 jnp 0x0016C2D1
    c.ecx = c.esp + 0x198u;  // 0016C149 lea ecx, [esp+0x198]
    Push(c, c.ecx);  // 0016C150 push ecx
    c.ecx = c.esp + 0x438u;  // 0016C151 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016C15D);  // 0016C158 call 0x0011A170
    Push(c, c.eax);  // 0016C15D push eax
    c.edx = c.esp + 0x340u;  // 0016C15E lea edx, [esp+0x340]
    Push(c, c.edx);  // 0016C165 push edx
    W8(c.esp + 0x430u, uint8_t(0x8u));  // 0016C166 mov byte ptr [esp+0x430], 0x08
    W32(c.esp + 0x18u, 0x8BA57D6Au);  // 0016C16E mov dword ptr [esp+0x18], 0x8BA57D6A
    CallAt(c, 0x0011D8B0, 0x0016C17B);  // 0016C176 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016C17B mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016C181 add esp, 0x08
    Push(c, c.eax);  // 0016C184 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016C185 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016C190);  // 0016C18B call 0x004641E0
    c.ebp = c.eax;  // 0016C190 mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016C192 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016C196 push eax
    c.ecx = c.esp + 0x24u;  // 0016C197 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0016C19B push ecx
    c.ecx = c.ebp;  // 0016C19C mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016C1A3);  // 0016C19E call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016C1A3 mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x20u);  // 0016C1A6 mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 0016C1AC jnz 0x0016C1DD
        c.edx = c.esp + 0x1C0u;  // 0016C1AE lea edx, [esp+0x1C0]
        Push(c, c.edx);  // 0016C1B5 push edx
        c.eax = c.esp + 0x374u;  // 0016C1B6 lea eax, [esp+0x374]
        Push(c, c.eax);  // 0016C1BD push eax
        c.ecx = c.ebp;  // 0016C1BE mov ecx, ebp
        W32(c.esp + 0x1C8u, 0x8BA57D6Au);  // 0016C1C0 mov dword ptr [esp+0x1C8], 0x8BA57D6A
        W32(c.esp + 0x1CCu, c.ebx);  // 0016C1CB mov [esp+0x1CC], ebx
        CallAt(c, 0x004608A0, 0x0016C1D7);  // 0016C1D2 call 0x004608A0
        c.eax = R32(c.eax);  // 0016C1D7 mov eax, [eax]
        W32(c.esp + 0x20u, c.eax);  // 0016C1D9 mov [esp+0x20], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C1DD movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016C1E5 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016C1E8 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016C1EF push ecx
    c.edx = c.esp + 0xECu;  // 0016C1F0 lea edx, [esp+0xEC]
    Push(c, c.edx);  // 0016C1F7 push edx
    Push(c, c.edi);  // 0016C1F8 push edi
    W32(c.esp + 0xF4u, c.xmm[0].u[0]);  // 0016C1F9 movss [esp+0xF4], xmm0
    W32(c.esp + 0xF8u, c.xmm[0].u[0]);  // 0016C202 movss [esp+0xF8], xmm0
    W32(c.esp + 0xFCu, c.xmm[0].u[0]);  // 0016C20B movss [esp+0xFC], xmm0
    CallAt(c, R32(0x922620u), 0x0016C21A);  // 0016C214 call [0x00922620]
    c.eax = R32(c.esp + 0xF4u);  // 0016C21A mov eax, [esp+0xF4]
    c.ecx = R32(c.esp + 0xF8u);  // 0016C221 mov ecx, [esp+0xF8]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C228 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0xFCu);  // 0016C230 mov edx, [esp+0xFC]
    W32(c.esp + 0x2B0u, c.eax);  // 0016C237 mov [esp+0x2B0], eax
    c.eax = c.esp + 0x444u;  // 0016C23E lea eax, [esp+0x444]
    W32(c.esp + 0x2B4u, c.ecx);  // 0016C245 mov [esp+0x2B4], ecx
    Push(c, c.eax);  // 0016C24C push eax
    c.ecx = c.esp + 0x110u;  // 0016C24D lea ecx, [esp+0x110]
    Push(c, c.ecx);  // 0016C254 push ecx
    Push(c, c.edi);  // 0016C255 push edi
    W32(c.esp + 0x2C4u, c.edx);  // 0016C256 mov [esp+0x2C4], edx
    W32(c.esp + 0x118u, c.xmm[0].u[0]);  // 0016C25D movss [esp+0x118], xmm0
    W32(c.esp + 0x11Cu, c.xmm[0].u[0]);  // 0016C266 movss [esp+0x11C], xmm0
    W32(c.esp + 0x120u, c.xmm[0].u[0]);  // 0016C26F movss [esp+0x120], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016C27E);  // 0016C278 call [0x0092261C]
    c.edx = R32(c.esp + 0x118u);  // 0016C27E mov edx, [esp+0x118]
    c.eax = R32(c.esp + 0x11Cu);  // 0016C285 mov eax, [esp+0x11C]
    c.ecx = R32(c.esp + 0x120u);  // 0016C28C mov ecx, [esp+0x120]
    Push(c, c.ebp);  // 0016C293 push ebp
    W32(c.esp + 0x2D8u, c.edx);  // 0016C294 mov [esp+0x2D8], edx
    c.edx = c.esp + 0x2C0u;  // 0016C29B lea edx, [esp+0x2C0]
    Push(c, c.edx);  // 0016C2A2 push edx
    W32(c.esp + 0x2E0u, c.eax);  // 0016C2A3 mov [esp+0x2E0], eax
    c.eax = c.esp + 0x2DCu;  // 0016C2AA lea eax, [esp+0x2DC]
    Push(c, c.eax);  // 0016C2B1 push eax
    Push(c, 0x54E3B2B6u);  // 0016C2B2 push 0x54E3B2B6
    Push(c, c.esi);  // 0016C2B7 push esi
    W32(c.esp + 0x2F0u, c.ecx);  // 0016C2B8 mov [esp+0x2F0], ecx
    CallAt(c, R32(0x9224C0u), 0x0016C2C5);  // 0016C2BF call [0x009224C0]
    c.ecx = c.esp + 0x1C4u;  // 0016C2C5 lea ecx, [esp+0x1C4]
    goto loc_0016C0AA;  // 0016C2CC jmp 0x0016C0AA
loc_0016C2D1:
    c.ecx = c.esp + 0x188u;  // 0016C2D1 lea ecx, [esp+0x188]
    Push(c, c.ecx);  // 0016C2D8 push ecx
    c.ecx = c.esp + 0x438u;  // 0016C2D9 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016C2E5);  // 0016C2E0 call 0x0011A170
    Push(c, c.eax);  // 0016C2E5 push eax
    c.edx = c.esp + 0x348u;  // 0016C2E6 lea edx, [esp+0x348]
    Push(c, c.edx);  // 0016C2ED push edx
    W8(c.esp + 0x430u, uint8_t(0x9u));  // 0016C2EE mov byte ptr [esp+0x430], 0x09
    W32(c.esp + 0x18u, 0xBEB4F706u);  // 0016C2F6 mov dword ptr [esp+0x18], 0xBEB4F706
    CallAt(c, 0x0011D8B0, 0x0016C303);  // 0016C2FE call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016C303 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016C309 add esp, 0x08
    Push(c, c.eax);  // 0016C30C push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016C30D add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016C318);  // 0016C313 call 0x004641E0
    c.ebp = c.eax;  // 0016C318 mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016C31A lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016C31E push eax
    c.ecx = c.esp + 0x2Cu;  // 0016C31F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0016C323 push ecx
    c.ecx = c.ebp;  // 0016C324 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016C32B);  // 0016C326 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016C32B mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x28u);  // 0016C32E mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 0016C334 jnz 0x0016C365
        c.edx = c.esp + 0x1D0u;  // 0016C336 lea edx, [esp+0x1D0]
        Push(c, c.edx);  // 0016C33D push edx
        c.eax = c.esp + 0x37Cu;  // 0016C33E lea eax, [esp+0x37C]
        Push(c, c.eax);  // 0016C345 push eax
        c.ecx = c.ebp;  // 0016C346 mov ecx, ebp
        W32(c.esp + 0x1D8u, 0xBEB4F706u);  // 0016C348 mov dword ptr [esp+0x1D8], 0xBEB4F706
        W32(c.esp + 0x1DCu, c.ebx);  // 0016C353 mov [esp+0x1DC], ebx
        CallAt(c, 0x004608A0, 0x0016C35F);  // 0016C35A call 0x004608A0
        c.eax = R32(c.eax);  // 0016C35F mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 0016C361 mov [esp+0x28], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C365 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016C36D mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016C370 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016C377 push ecx
    c.edx = c.esp + 0x11Cu;  // 0016C378 lea edx, [esp+0x11C]
    Push(c, c.edx);  // 0016C37F push edx
    Push(c, c.edi);  // 0016C380 push edi
    W32(c.esp + 0x124u, c.xmm[0].u[0]);  // 0016C381 movss [esp+0x124], xmm0
    W32(c.esp + 0x128u, c.xmm[0].u[0]);  // 0016C38A movss [esp+0x128], xmm0
    W32(c.esp + 0x12Cu, c.xmm[0].u[0]);  // 0016C393 movss [esp+0x12C], xmm0
    CallAt(c, R32(0x922620u), 0x0016C3A2);  // 0016C39C call [0x00922620]
    c.eax = R32(c.esp + 0x124u);  // 0016C3A2 mov eax, [esp+0x124]
    c.ecx = R32(c.esp + 0x128u);  // 0016C3A9 mov ecx, [esp+0x128]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C3B0 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x12Cu);  // 0016C3B8 mov edx, [esp+0x12C]
    W32(c.esp + 0x2E0u, c.eax);  // 0016C3BF mov [esp+0x2E0], eax
    c.eax = c.esp + 0x444u;  // 0016C3C6 lea eax, [esp+0x444]
    W32(c.esp + 0x2E4u, c.ecx);  // 0016C3CD mov [esp+0x2E4], ecx
    Push(c, c.eax);  // 0016C3D4 push eax
    c.ecx = c.esp + 0x140u;  // 0016C3D5 lea ecx, [esp+0x140]
    Push(c, c.ecx);  // 0016C3DC push ecx
    Push(c, c.edi);  // 0016C3DD push edi
    W32(c.esp + 0x2F4u, c.edx);  // 0016C3DE mov [esp+0x2F4], edx
    W32(c.esp + 0x148u, c.xmm[0].u[0]);  // 0016C3E5 movss [esp+0x148], xmm0
    W32(c.esp + 0x14Cu, c.xmm[0].u[0]);  // 0016C3EE movss [esp+0x14C], xmm0
    W32(c.esp + 0x150u, c.xmm[0].u[0]);  // 0016C3F7 movss [esp+0x150], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016C406);  // 0016C400 call [0x0092261C]
    c.edx = R32(c.esp + 0x148u);  // 0016C406 mov edx, [esp+0x148]
    c.eax = R32(c.esp + 0x14Cu);  // 0016C40D mov eax, [esp+0x14C]
    c.ecx = R32(c.esp + 0x150u);  // 0016C414 mov ecx, [esp+0x150]
    Push(c, c.ebp);  // 0016C41B push ebp
    W32(c.esp + 0x308u, c.edx);  // 0016C41C mov [esp+0x308], edx
    c.edx = c.esp + 0x2F0u;  // 0016C423 lea edx, [esp+0x2F0]
    Push(c, c.edx);  // 0016C42A push edx
    W32(c.esp + 0x310u, c.eax);  // 0016C42B mov [esp+0x310], eax
    c.eax = c.esp + 0x30Cu;  // 0016C432 lea eax, [esp+0x30C]
    Push(c, c.eax);  // 0016C439 push eax
    Push(c, 0x54E3B2B6u);  // 0016C43A push 0x54E3B2B6
    Push(c, c.esi);  // 0016C43F push esi
    W32(c.esp + 0x320u, c.ecx);  // 0016C440 mov [esp+0x320], ecx
    CallAt(c, R32(0x9224C0u), 0x0016C44D);  // 0016C447 call [0x009224C0]
    c.ecx = c.esp + 0x1B4u;  // 0016C44D lea ecx, [esp+0x1B4]
loc_0016C454:
    c.esp = c.esp + 0x2Cu;  // 0016C454 add esp, 0x2C
    W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016C457 mov byte ptr [esp+0x428], 0x00
    CallAt(c, 0x0011D640, 0x0016C464);  // 0016C45F call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0016C464 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0016C469 push eax
    Push(c, c.ecx);  // 0016C46A push ecx
    c.eax = c.esp;  // 0016C46B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0016C46D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 0016C471 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0016C478);  // 0016C473 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0016C478 add esp, 0x08
    goto loc_0016B950;  // 0016C47B jmp 0x0016B950
loc_0016C480:
    c.ecx = c.esp + 0x1A8u;  // 0016C480 lea ecx, [esp+0x1A8]
    Push(c, c.ecx);  // 0016C487 push ecx
    c.ecx = c.esp + 0x438u;  // 0016C488 lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016C494);  // 0016C48F call 0x0011A170
    Push(c, c.eax);  // 0016C494 push eax
    c.edx = c.esp + 0x350u;  // 0016C495 lea edx, [esp+0x350]
    Push(c, c.edx);  // 0016C49C push edx
    W8(c.esp + 0x430u, uint8_t(0xAu));  // 0016C49D mov byte ptr [esp+0x430], 0x0A
    W32(c.esp + 0x18u, 0x8AA69263u);  // 0016C4A5 mov dword ptr [esp+0x18], 0x8AA69263
    CallAt(c, 0x0011D8B0, 0x0016C4B2);  // 0016C4AD call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016C4B2 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016C4B8 add esp, 0x08
    Push(c, c.eax);  // 0016C4BB push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016C4BC add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016C4C7);  // 0016C4C2 call 0x004641E0
    c.ebp = c.eax;  // 0016C4C7 mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016C4C9 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016C4CD push eax
    c.ecx = c.esp + 0x34u;  // 0016C4CE lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0016C4D2 push ecx
    c.ecx = c.ebp;  // 0016C4D3 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016C4DA);  // 0016C4D5 call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016C4DA mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x30u);  // 0016C4DD mov eax, [esp+0x30]
    if (c.eax == c.ecx) {  // 0016C4E3 jnz 0x0016C514
        c.edx = c.esp + 0x1F8u;  // 0016C4E5 lea edx, [esp+0x1F8]
        Push(c, c.edx);  // 0016C4EC push edx
        c.eax = c.esp + 0x3ACu;  // 0016C4ED lea eax, [esp+0x3AC]
        Push(c, c.eax);  // 0016C4F4 push eax
        c.ecx = c.ebp;  // 0016C4F5 mov ecx, ebp
        W32(c.esp + 0x200u, 0x8AA69263u);  // 0016C4F7 mov dword ptr [esp+0x200], 0x8AA69263
        W32(c.esp + 0x204u, c.ebx);  // 0016C502 mov [esp+0x204], ebx
        CallAt(c, 0x004608A0, 0x0016C50E);  // 0016C509 call 0x004608A0
        c.eax = R32(c.eax);  // 0016C50E mov eax, [eax]
        W32(c.esp + 0x30u, c.eax);  // 0016C510 mov [esp+0x30], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C514 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016C51C mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016C51F lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016C526 push ecx
    c.edx = c.esp + 0x14Cu;  // 0016C527 lea edx, [esp+0x14C]
    Push(c, c.edx);  // 0016C52E push edx
    Push(c, c.edi);  // 0016C52F push edi
    W32(c.esp + 0x154u, c.xmm[0].u[0]);  // 0016C530 movss [esp+0x154], xmm0
    W32(c.esp + 0x158u, c.xmm[0].u[0]);  // 0016C539 movss [esp+0x158], xmm0
    W32(c.esp + 0x15Cu, c.xmm[0].u[0]);  // 0016C542 movss [esp+0x15C], xmm0
    CallAt(c, R32(0x922620u), 0x0016C551);  // 0016C54B call [0x00922620]
    c.eax = R32(c.esp + 0x154u);  // 0016C551 mov eax, [esp+0x154]
    c.ecx = R32(c.esp + 0x158u);  // 0016C558 mov ecx, [esp+0x158]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C55F movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x15Cu);  // 0016C567 mov edx, [esp+0x15C]
    W32(c.esp + 0x310u, c.eax);  // 0016C56E mov [esp+0x310], eax
    c.eax = c.esp + 0x444u;  // 0016C575 lea eax, [esp+0x444]
    W32(c.esp + 0x314u, c.ecx);  // 0016C57C mov [esp+0x314], ecx
    Push(c, c.eax);  // 0016C583 push eax
    c.ecx = c.esp + 0x170u;  // 0016C584 lea ecx, [esp+0x170]
    Push(c, c.ecx);  // 0016C58B push ecx
    Push(c, c.edi);  // 0016C58C push edi
    W32(c.esp + 0x324u, c.edx);  // 0016C58D mov [esp+0x324], edx
    W32(c.esp + 0x178u, c.xmm[0].u[0]);  // 0016C594 movss [esp+0x178], xmm0
    W32(c.esp + 0x17Cu, c.xmm[0].u[0]);  // 0016C59D movss [esp+0x17C], xmm0
    W32(c.esp + 0x180u, c.xmm[0].u[0]);  // 0016C5A6 movss [esp+0x180], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016C5B5);  // 0016C5AF call [0x0092261C]
    c.edx = R32(c.esp + 0x178u);  // 0016C5B5 mov edx, [esp+0x178]
    c.eax = R32(c.esp + 0x17Cu);  // 0016C5BC mov eax, [esp+0x17C]
    c.ecx = R32(c.esp + 0x180u);  // 0016C5C3 mov ecx, [esp+0x180]
    Push(c, c.ebp);  // 0016C5CA push ebp
    W32(c.esp + 0x338u, c.edx);  // 0016C5CB mov [esp+0x338], edx
    c.edx = c.esp + 0x320u;  // 0016C5D2 lea edx, [esp+0x320]
    Push(c, c.edx);  // 0016C5D9 push edx
    W32(c.esp + 0x340u, c.eax);  // 0016C5DA mov [esp+0x340], eax
    c.eax = c.esp + 0x33Cu;  // 0016C5E1 lea eax, [esp+0x33C]
    Push(c, c.eax);  // 0016C5E8 push eax
    Push(c, 0x54E3B2B6u);  // 0016C5E9 push 0x54E3B2B6
    Push(c, c.esi);  // 0016C5EE push esi
    W32(c.esp + 0x350u, c.ecx);  // 0016C5EF mov [esp+0x350], ecx
    CallAt(c, R32(0x9224C0u), 0x0016C5FC);  // 0016C5F6 call [0x009224C0]
    c.ecx = c.esp + 0x1D4u;  // 0016C5FC lea ecx, [esp+0x1D4]
    goto loc_0016C454;  // 0016C603 jmp 0x0016C454
loc_0016C608:
    c.ecx = c.esp + 0x48u;  // 0016C608 lea ecx, [esp+0x48]
    Push(c, c.ecx);  // 0016C60C push ecx
    c.ecx = c.esp + 0x438u;  // 0016C60D lea ecx, [esp+0x438]
    CallAt(c, 0x0011A170, 0x0016C619);  // 0016C614 call 0x0011A170
    Push(c, c.eax);  // 0016C619 push eax
    c.edx = c.esp + 0x358u;  // 0016C61A lea edx, [esp+0x358]
    Push(c, c.edx);  // 0016C621 push edx
    W8(c.esp + 0x430u, uint8_t(0xBu));  // 0016C622 mov byte ptr [esp+0x430], 0x0B
    W32(c.esp + 0x18u, 0x345EAC56u);  // 0016C62A mov dword ptr [esp+0x18], 0x345EAC56
    CallAt(c, 0x0011D8B0, 0x0016C637);  // 0016C632 call 0x0011D8B0
    c.ecx = R32(0x922EE0u);  // 0016C637 mov ecx, [0x00922EE0]
    c.esp = c.esp + 0x8u;  // 0016C63D add esp, 0x08
    Push(c, c.eax);  // 0016C640 push eax
    c.ecx = c.ecx + 0x19Cu;  // 0016C641 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0016C64C);  // 0016C647 call 0x004641E0
    c.ebp = c.eax;  // 0016C64C mov ebp, eax
    c.eax = c.esp + 0x10u;  // 0016C64E lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016C652 push eax
    c.ecx = c.esp + 0x3Cu;  // 0016C653 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0016C657 push ecx
    c.ecx = c.ebp;  // 0016C658 mov ecx, ebp
    CallAt(c, 0x0045E6D0, 0x0016C65F);  // 0016C65A call 0x0045E6D0
    c.ecx = R32(c.ebp + 0x8u);  // 0016C65F mov ecx, [ebp+0x08]
    c.eax = R32(c.esp + 0x38u);  // 0016C662 mov eax, [esp+0x38]
    if (c.eax == c.ecx) {  // 0016C668 jnz 0x0016C699
        c.edx = c.esp + 0x1C8u;  // 0016C66A lea edx, [esp+0x1C8]
        Push(c, c.edx);  // 0016C671 push edx
        c.eax = c.esp + 0x384u;  // 0016C672 lea eax, [esp+0x384]
        Push(c, c.eax);  // 0016C679 push eax
        c.ecx = c.ebp;  // 0016C67A mov ecx, ebp
        W32(c.esp + 0x1D0u, 0x345EAC56u);  // 0016C67C mov dword ptr [esp+0x1D0], 0x345EAC56
        W32(c.esp + 0x1D4u, c.ebx);  // 0016C687 mov [esp+0x1D4], ebx
        CallAt(c, 0x004608A0, 0x0016C693);  // 0016C68E call 0x004608A0
        c.eax = R32(c.eax);  // 0016C693 mov eax, [eax]
        W32(c.esp + 0x38u, c.eax);  // 0016C695 mov [esp+0x38], eax
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C699 movss xmm0, dword ptr [0x00922EB8]
    c.ebp = R32(c.eax + 0xCu);  // 0016C6A1 mov ebp, [eax+0x0C]
    c.ecx = c.esp + 0x438u;  // 0016C6A4 lea ecx, [esp+0x438]
    Push(c, c.ecx);  // 0016C6AB push ecx
    c.edx = c.esp + 0xF8u;  // 0016C6AC lea edx, [esp+0xF8]
    Push(c, c.edx);  // 0016C6B3 push edx
    Push(c, c.edi);  // 0016C6B4 push edi
    W32(c.esp + 0x100u, c.xmm[0].u[0]);  // 0016C6B5 movss [esp+0x100], xmm0
    W32(c.esp + 0x104u, c.xmm[0].u[0]);  // 0016C6BE movss [esp+0x104], xmm0
    W32(c.esp + 0x108u, c.xmm[0].u[0]);  // 0016C6C7 movss [esp+0x108], xmm0
    CallAt(c, R32(0x922620u), 0x0016C6D6);  // 0016C6D0 call [0x00922620]
    c.eax = R32(c.esp + 0x100u);  // 0016C6D6 mov eax, [esp+0x100]
    c.ecx = R32(c.esp + 0x104u);  // 0016C6DD mov ecx, [esp+0x104]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016C6E4 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x108u);  // 0016C6EC mov edx, [esp+0x108]
    W32(c.esp + 0x2D4u, c.eax);  // 0016C6F3 mov [esp+0x2D4], eax
    c.eax = c.esp + 0x444u;  // 0016C6FA lea eax, [esp+0x444]
    W32(c.esp + 0x2D8u, c.ecx);  // 0016C701 mov [esp+0x2D8], ecx
    Push(c, c.eax);  // 0016C708 push eax
    c.ecx = c.esp + 0x74u;  // 0016C709 lea ecx, [esp+0x74]
    Push(c, c.ecx);  // 0016C70D push ecx
    Push(c, c.edi);  // 0016C70E push edi
    W32(c.esp + 0x2E8u, c.edx);  // 0016C70F mov [esp+0x2E8], edx
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0016C716 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0016C71C movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0016C725 movss [esp+0x84], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016C734);  // 0016C72E call [0x0092261C]
    c.edx = R32(c.esp + 0x7Cu);  // 0016C734 mov edx, [esp+0x7C]
    c.eax = R32(c.esp + 0x80u);  // 0016C738 mov eax, [esp+0x80]
    c.ecx = R32(c.esp + 0x84u);  // 0016C73F mov ecx, [esp+0x84]
    Push(c, c.ebp);  // 0016C746 push ebp
    W32(c.esp + 0x23Cu, c.edx);  // 0016C747 mov [esp+0x23C], edx
    c.edx = c.esp + 0x2E4u;  // 0016C74E lea edx, [esp+0x2E4]
    Push(c, c.edx);  // 0016C755 push edx
    W32(c.esp + 0x244u, c.eax);  // 0016C756 mov [esp+0x244], eax
    c.eax = c.esp + 0x240u;  // 0016C75D lea eax, [esp+0x240]
    Push(c, c.eax);  // 0016C764 push eax
    Push(c, 0x54E3B2B6u);  // 0016C765 push 0x54E3B2B6
    Push(c, c.esi);  // 0016C76A push esi
    W32(c.esp + 0x254u, c.ecx);  // 0016C76B mov [esp+0x254], ecx
    CallAt(c, R32(0x9224C0u), 0x0016C778);  // 0016C772 call [0x009224C0]
    c.ecx = c.esp + 0x74u;  // 0016C778 lea ecx, [esp+0x74]
loc_0016C77C:
    c.esp = c.esp + 0x2Cu;  // 0016C77C add esp, 0x2C
    W8(c.esp + 0x428u, uint8_t(0x0u));  // 0016C77F mov byte ptr [esp+0x428], 0x00
    CallAt(c, 0x0011D640, 0x0016C78C);  // 0016C787 call 0x0011D640
    c.eax = 0x54E3B2B6u;  // 0016C78C mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0016C791 push eax
    Push(c, c.ecx);  // 0016C792 push ecx
    c.eax = c.esp;  // 0016C793 mov eax, esp
    W32(c.eax, c.esi);  // 0016C795 mov [eax], esi
    W32(c.esp + 0x18u, c.esp);  // 0016C797 mov [esp+0x18], esp
    CallAt(c, 0x0011E570, 0x0016C7A0);  // 0016C79B call 0x0011E570
loc_0016C7A0:
    c.esp = c.esp + 0x8u;  // 0016C7A0 add esp, 0x08
loc_0016C7A3:
    Push(c, 0x3D4CCCCDu);  // 0016C7A3 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0016C7AD);  // 0016C7A8 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016C7AD add esp, 0x04
    goto loc_0016ADF3;  // 0016C7B0 jmp 0x0016ADF3
}

// BroScr_DroneFollowSpline (0016D3B0): (a drone, its path, the settings) a drone run along a path: at each piece an explosion on the way tested (its effect, the shaken view and the drone's death), its run's random stops, its speed (script_speed), the move and turn started in timed steps, and the next piece waited for
void BroScr_DroneFollowSpline(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x94u;  // 0016D3B0 sub esp, 0x94
    Push(c, c.ebx);  // 0016D3B6 push ebx
    Push(c, c.ebp);  // 0016D3B7 push ebp
    Push(c, c.esi);  // 0016D3B8 push esi
    c.esi = R32(c.esp + 0xA4u);  // 0016D3B9 mov esi, [esp+0xA4]
    Push(c, c.edi);  // 0016D3C0 push edi
    Push(c, 0xF9ED2681u);  // 0016D3C1 push 0xF9ED2681
    Push(c, c.esi);  // 0016D3C6 push esi
    CallAt(c, R32(0x922188u), 0x0016D3CD);  // 0016D3C7 call [0x00922188]
    c.ebp = R32(c.esp + 0xB4u);  // 0016D3CD mov ebp, [esp+0xB4]
    Push(c, 0x6730AE8u);  // 0016D3D4 push 0x6730AE8
    Push(c, c.ebp);  // 0016D3D9 push ebp
    CallAt(c, R32(0x922188u), 0x0016D3E0);  // 0016D3DA call [0x00922188]
    Push(c, c.esi);  // 0016D3E0 push esi
    CallAt(c, 0x0011DB20, 0x0016D3E6);  // 0016D3E1 call 0x0011DB20
    c.edi = c.eax;  // 0016D3E6 mov edi, eax
    c.ebx = 0u;  // 0016D3E8 xor ebx, ebx
    c.esp = c.esp + 0x14u;  // 0016D3EA add esp, 0x14
    if (c.edi == c.ebx) {  // 0016D3EF jnz 0x0016D3F6
        c.edi = 0x922E94u;  // 0016D3F1 mov edi, 0x922E94
    }
    Push(c, 0x88260B0Du);  // 0016D3F6 push 0x88260B0D
    c.ecx = c.edi;  // 0016D3FB mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D402);  // 0016D3FD call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D404 jnz 0x0016D420
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0016D406 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 0016D40B mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 0016D40F mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 0016D413 push ecx
        Push(c, 0x88260B0Du);  // 0016D414 push 0x88260B0D
        c.ecx = c.edi;  // 0016D419 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D420);  // 0016D41B call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x1u));  // 0016D420 mov byte ptr [eax], 0x01
    LoadSS(c, 0, R32(0x922EB8u));  // 0016D423 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ebp);  // 0016D42B push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0016D42C movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0016D432 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0016D438 movss [esp+0x40], xmm0
    CallAt(c, 0x0011DB20, 0x0016D443);  // 0016D43E call 0x0011DB20
    c.edi = c.eax;  // 0016D443 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0016D445 add esp, 0x04
    if (c.edi == c.ebx) {  // 0016D44A jnz 0x0016D451
        c.edi = 0x922E94u;  // 0016D44C mov edi, 0x922E94
    }
    Push(c, 0x6BD99ABBu);  // 0016D451 push 0x6BD99ABB
    c.ecx = c.edi;  // 0016D456 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D45D);  // 0016D458 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D45F jnz 0x0016D46E
        Push(c, c.ebx);  // 0016D461 push ebx
        Push(c, 0x6BD99ABBu);  // 0016D462 push 0x6BD99ABB
        c.ecx = c.edi;  // 0016D467 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D46E);  // 0016D469 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0016D46E mov edx, [eax]
    Push(c, c.ebp);  // 0016D470 push ebp
    W32(c.esp + 0x18u, c.edx);  // 0016D471 mov [esp+0x18], edx
    W32(c.esp + 0x24u, c.ebx);  // 0016D475 mov [esp+0x24], ebx
    CallAt(c, 0x0011DB20, 0x0016D47E);  // 0016D479 call 0x0011DB20
    c.edi = c.eax;  // 0016D47E mov edi, eax
    c.esp = c.esp + 0x4u;  // 0016D480 add esp, 0x04
    if (c.edi == c.ebx) {  // 0016D485 jnz 0x0016D48C
        c.edi = 0x922E94u;  // 0016D487 mov edi, 0x922E94
    }
    Push(c, 0x19738AF8u);  // 0016D48C push 0x19738AF8
    c.ecx = c.edi;  // 0016D491 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D498);  // 0016D493 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D49A jnz 0x0016D4B6
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0016D49C mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x1Cu, uint8_t((c.eax & 0xFF)));  // 0016D4A1 mov byte ptr [esp+0x1C], al
        c.ecx = R32(c.esp + 0x1Cu);  // 0016D4A5 mov ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0016D4A9 push ecx
        Push(c, 0x19738AF8u);  // 0016D4AA push 0x19738AF8
        c.ecx = c.edi;  // 0016D4AF mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D4B6);  // 0016D4B1 call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == (c.ebx & 0xFF)) goto loc_0016DAB5;  // 0016D4B8 jz 0x0016DAB5
    if (R32(c.esp + 0x14u) == c.ebx) goto loc_0016DAB5;  // 0016D4C2 jz 0x0016DAB5
    W32(c.esp + 0x28u, c.ebx);  // 0016D4C8 mov [esp+0x28], ebx
    // 0016D4CC lea esp, [esp] (filler)
loc_0016D4D0:
    c.edi = R32(c.esp + 0x14u);  // 0016D4D0 mov edi, [esp+0x14]
    c.ecx = R32(c.edi);  // 0016D4D4 mov ecx, [edi]
    c.eax = c.eax | 0xFFFFFFFFu;  // 0016D4D6 or eax, 0xFFFFFFFF
    if (c.ecx != c.eax) goto loc_0016D4EB;  // 0016D4DB jnz 0x0016D4EB
    if (R32(c.edi + 0x4u) != c.eax) goto loc_0016D4EB;  // 0016D4E0 jnz 0x0016D4EB
    if (R32(c.edi + 0x8u) == c.eax) goto loc_0016DAB5;  // 0016D4E5 jz 0x0016DAB5
loc_0016D4EB:
    c.edx = c.esp + 0x74u;  // 0016D4EB lea edx, [esp+0x74]
    Push(c, c.esi);  // 0016D4EF push esi
    Push(c, c.edx);  // 0016D4F0 push edx
    CallAt(c, R32(0x922B20u), 0x0016D4F7);  // 0016D4F1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016D4F7 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 0016D4F9 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0016D4FD mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 0016D500 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 0016D504 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 0016D507 lea ecx, [esp+0x3C]
    Push(c, c.edi);  // 0016D50B push edi
    Push(c, c.ecx);  // 0016D50C push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 0016D50D mov [esp+0x4C], eax
    CallAt(c, R32(0x922268u), 0x0016D517);  // 0016D511 call [0x00922268]
    FstpF(c, c.esp + 0x2Cu);  // 0016D517 fstp [esp+0x2C]
    Push(c, c.ebp);  // 0016D51B push ebp
    CallAt(c, 0x0011DB20, 0x0016D521);  // 0016D51C call 0x0011DB20
    c.edi = c.eax;  // 0016D521 mov edi, eax
    c.esp = c.esp + 0x14u;  // 0016D523 add esp, 0x14
    if (c.edi == c.ebx) {  // 0016D528 jnz 0x0016D52F
        c.edi = 0x922E94u;  // 0016D52A mov edi, 0x922E94
    }
    Push(c, 0x384AD510u);  // 0016D52F push 0x384AD510
    c.ecx = c.edi;  // 0016D534 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D53B);  // 0016D536 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D53D jnz 0x0016D54C
        Push(c, c.ebx);  // 0016D53F push ebx
        Push(c, 0x384AD510u);  // 0016D540 push 0x384AD510
        c.ecx = c.edi;  // 0016D545 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D54C);  // 0016D547 call 0x0011EA10
    }
    if (R32(c.eax) == c.ebx) goto loc_0016D8C5;  // 0016D54E jz 0x0016D8C5
    Push(c, c.ebp);  // 0016D554 push ebp
    CallAt(c, 0x0011DB20, 0x0016D55A);  // 0016D555 call 0x0011DB20
    c.edi = c.eax;  // 0016D55A mov edi, eax
    c.esp = c.esp + 0x4u;  // 0016D55C add esp, 0x04
    if (c.edi == c.ebx) {  // 0016D561 jnz 0x0016D568
        c.edi = 0x922E94u;  // 0016D563 mov edi, 0x922E94
    }
    Push(c, 0x384AD510u);  // 0016D568 push 0x384AD510
    c.ecx = c.edi;  // 0016D56D mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D574);  // 0016D56F call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D576 jnz 0x0016D585
        Push(c, c.ebx);  // 0016D578 push ebx
        Push(c, 0x384AD510u);  // 0016D579 push 0x384AD510
        c.ecx = c.edi;  // 0016D57E mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D585);  // 0016D580 call 0x0011EA10
    }
    c.edx = R32(c.eax);  // 0016D585 mov edx, [eax]
    if (R32(c.edx) == 0xFFFFFFFFu) goto loc_0016D8C5;  // 0016D58A jz 0x0016D8C5
    Push(c, c.ebp);  // 0016D590 push ebp
    CallAt(c, 0x0011DB20, 0x0016D596);  // 0016D591 call 0x0011DB20
    c.edi = c.eax;  // 0016D596 mov edi, eax
    c.esp = c.esp + 0x4u;  // 0016D598 add esp, 0x04
    if (c.edi == c.ebx) {  // 0016D59D jnz 0x0016D5A4
        c.edi = 0x922E94u;  // 0016D59F mov edi, 0x922E94
    }
    Push(c, 0x384AD510u);  // 0016D5A4 push 0x384AD510
    c.ecx = c.edi;  // 0016D5A9 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D5B0);  // 0016D5AB call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D5B2 jnz 0x0016D5C1
        Push(c, c.ebx);  // 0016D5B4 push ebx
        Push(c, 0x384AD510u);  // 0016D5B5 push 0x384AD510
        c.ecx = c.edi;  // 0016D5BA mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D5C1);  // 0016D5BC call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0016D5C1 mov eax, [eax]
    c.edx = R32(c.esp + 0x28u);  // 0016D5C3 mov edx, [esp+0x28]
    c.ecx = R32(c.esp + 0x20u);  // 0016D5C7 mov ecx, [esp+0x20]
    if (c.ecx != R32(c.edx + c.eax * 1)) goto loc_0016D8C5;  // 0016D5CE jnz 0x0016D8C5
    Push(c, c.ebp);  // 0016D5D4 push ebp
    CallAt(c, 0x0011DB20, 0x0016D5DA);  // 0016D5D5 call 0x0011DB20
    c.edi = c.eax;  // 0016D5DA mov edi, eax
    c.esp = c.esp + 0x4u;  // 0016D5DC add esp, 0x04
    if (c.edi == c.ebx) {  // 0016D5E1 jnz 0x0016D5E8
        c.edi = 0x922E94u;  // 0016D5E3 mov edi, 0x922E94
    }
    Push(c, 0x95A5675u);  // 0016D5E8 push 0x95A5675
    c.ecx = c.edi;  // 0016D5ED mov ecx, edi
    CallAt(c, 0x0011DB70, 0x0016D5F4);  // 0016D5EF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016D5F6 jnz 0x0016D605
        Push(c, c.ebx);  // 0016D5F8 push ebx
        Push(c, 0x95A5675u);  // 0016D5F9 push 0x95A5675
        c.ecx = c.edi;  // 0016D5FE mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0016D605);  // 0016D600 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0016D605 mov eax, [eax]
    c.edi = R32(c.esp + 0x28u);  // 0016D607 mov edi, [esp+0x28]
    if (R32(c.edi + c.eax * 1) != 0xDCC8DC52u) goto loc_0016D69E;  // 0016D612 jnz 0x0016D69E
    c.ecx = c.esp + 0x8Cu;  // 0016D618 lea ecx, [esp+0x8C]
    Push(c, c.ecx);  // 0016D61F push ecx
    c.ecx = c.esp + 0xACu;  // 0016D620 lea ecx, [esp+0xAC]
    CallAt(c, 0x00119DA0, 0x0016D62C);  // 0016D627 call 0x00119DA0
    Push(c, 0x42C80000u);  // 0016D62C push 0x42C80000
    Push(c, 0x42C80000u);  // 0016D631 push 0x42C80000
    Push(c, 0x43960000u);  // 0016D636 push 0x43960000
    Push(c, c.eax);  // 0016D63B push eax
    CallAt(c, R32(0x922428u), 0x0016D642);  // 0016D63C call [0x00922428]
    c.esp = c.esp + 0x10u;  // 0016D642 add esp, 0x10
    c.edx = c.esp + 0x50u;  // 0016D645 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0016D649 push edx
    c.ecx = c.esp + 0xACu;  // 0016D64A lea ecx, [esp+0xAC]
    CallAt(c, 0x00119DA0, 0x0016D656);  // 0016D651 call 0x00119DA0
    Push(c, 0x447A0000u);  // 0016D656 push 0x447A0000
    Push(c, c.eax);  // 0016D65B push eax
    Push(c, 0x40000000u);  // 0016D65C push 0x40000000
    Push(c, 0x3EE66666u);  // 0016D661 push 0x3EE66666
    CallAt(c, R32(0x922444u), 0x0016D66C);  // 0016D666 call [0x00922444]
    c.eax = R32(0x922EE0u);  // 0016D66C mov eax, [0x00922EE0]
    Push(c, c.ebx);  // 0016D671 push ebx
    Push(c, c.ebx);  // 0016D672 push ebx
    c.eax = c.eax + 0x6E8u;  // 0016D673 add eax, 0x6E8
    Push(c, c.ebx);  // 0016D678 push ebx
    Push(c, c.eax);  // 0016D679 push eax
    Push(c, c.esi);  // 0016D67A push esi
    CallAt(c, R32(0x9221DCu), 0x0016D681);  // 0016D67B call [0x009221DC]
    c.esp = c.esp + 0x20u;  // 0016D681 add esp, 0x20
loc_0016D684:
    c.eax = c.esp;  // 0016D684 mov eax, esp
    Push(c, 0x16C9D0u);  // 0016D686 push 0x16C9D0
    Push(c, c.ebx);  // 0016D68B push ebx
    Push(c, c.ebx);  // 0016D68C push ebx
    Push(c, c.ebx);  // 0016D68D push ebx
    Push(c, c.ebx);  // 0016D68E push ebx
    W32(c.eax, c.esi);  // 0016D68F mov [eax], esi
    CallAt(c, 0x0011A910, 0x0016D696);  // 0016D691 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0016D696 add esp, 0x18
    goto loc_0016D8BE;  // 0016D699 jmp 0x0016D8BE
loc_0016D69E:
    Push(c, c.ecx);  // 0016D69E push ecx
    c.eax = c.esp;  // 0016D69F mov eax, esp
    W32(c.eax, c.ebp);  // 0016D6A1 mov [eax], ebp
    CallAt(c, 0x0012EC30, 0x0016D6A8);  // 0016D6A3 call 0x0012EC30
    c.eax = R32(c.eax);  // 0016D6A8 mov eax, [eax]
    c.ecx = R32(c.edi + c.eax * 1);  // 0016D6AA mov ecx, [edi+eax*1]
    c.esp = c.esp + 0x4u;  // 0016D6AD add esp, 0x04
    if (c.ecx == 0xA07FA5BDu) {  // 0016D6B6 jnz 0x0016D74B
        c.ecx = c.esp + 0x5Cu;  // 0016D6BC lea ecx, [esp+0x5C]
        Push(c, c.ecx);  // 0016D6C0 push ecx
        c.ecx = c.esp + 0xACu;  // 0016D6C1 lea ecx, [esp+0xAC]
        CallAt(c, 0x00119DA0, 0x0016D6CD);  // 0016D6C8 call 0x00119DA0
        Push(c, 0x42C80000u);  // 0016D6CD push 0x42C80000
        Push(c, 0x42C80000u);  // 0016D6D2 push 0x42C80000
        Push(c, 0x43960000u);  // 0016D6D7 push 0x43960000
        Push(c, c.eax);  // 0016D6DC push eax
        CallAt(c, R32(0x922428u), 0x0016D6E3);  // 0016D6DD call [0x00922428]
        c.esp = c.esp + 0x10u;  // 0016D6E3 add esp, 0x10
        c.edx = c.esp + 0x68u;  // 0016D6E6 lea edx, [esp+0x68]
        Push(c, c.edx);  // 0016D6EA push edx
        c.ecx = c.esp + 0xACu;  // 0016D6EB lea ecx, [esp+0xAC]
        CallAt(c, 0x00119DA0, 0x0016D6F7);  // 0016D6F2 call 0x00119DA0
        Push(c, 0x447A0000u);  // 0016D6F7 push 0x447A0000
        Push(c, c.eax);  // 0016D6FC push eax
        Push(c, 0x40000000u);  // 0016D6FD push 0x40000000
        Push(c, 0x3EE66666u);  // 0016D702 push 0x3EE66666
        CallAt(c, R32(0x922444u), 0x0016D70D);  // 0016D707 call [0x00922444]
        c.eax = R32(0x922EE0u);  // 0016D70D mov eax, [0x00922EE0]
        Push(c, c.ebx);  // 0016D712 push ebx
        Push(c, c.ebx);  // 0016D713 push ebx
        c.eax = c.eax + 0x6E8u;  // 0016D714 add eax, 0x6E8
        Push(c, c.ebx);  // 0016D719 push ebx
        Push(c, c.eax);  // 0016D71A push eax
        Push(c, c.esi);  // 0016D71B push esi
        CallAt(c, R32(0x9221DCu), 0x0016D722);  // 0016D71C call [0x009221DC]
        c.esp = c.esp + 0x20u;  // 0016D722 add esp, 0x20
        c.eax = c.esp;  // 0016D725 mov eax, esp
        Push(c, 0x16C9D0u);  // 0016D727 push 0x16C9D0
        Push(c, c.ebx);  // 0016D72C push ebx
        Push(c, c.ebx);  // 0016D72D push ebx
        Push(c, c.ebx);  // 0016D72E push ebx
        Push(c, c.ebx);  // 0016D72F push ebx
        W32(c.eax, c.esi);  // 0016D730 mov [eax], esi
        CallAt(c, 0x0011A910, 0x0016D737);  // 0016D732 call 0x0011A910
        c.esp = c.esp + 0x14u;  // 0016D737 add esp, 0x14
        c.eax = c.esp;  // 0016D73A mov eax, esp
        W32(c.eax, c.ebp);  // 0016D73C mov [eax], ebp
        CallAt(c, 0x0012EC30, 0x0016D743);  // 0016D73E call 0x0012EC30
        c.esp = c.esp + 0x4u;  // 0016D743 add esp, 0x04
        goto loc_0016D8BE;  // 0016D746 jmp 0x0016D8BE
    }
    Push(c, c.ecx);  // 0016D74B push ecx
    c.eax = c.esp;  // 0016D74C mov eax, esp
    W32(c.eax, c.ebp);  // 0016D74E mov [eax], ebp
    CallAt(c, 0x0012EC30, 0x0016D755);  // 0016D750 call 0x0012EC30
    c.eax = R32(c.eax);  // 0016D755 mov eax, [eax]
    c.ecx = R32(c.edi + c.eax * 1);  // 0016D757 mov ecx, [edi+eax*1]
    c.esp = c.esp + 0x4u;  // 0016D75A add esp, 0x04
    if (c.ecx == 0x18147C6Eu) {  // 0016D763 jnz 0x0016D7F4
        Push(c, 0x64u);  // 0016D769 push 0x64
        CallAt(c, R32(0x92222Cu), 0x0016D771);  // 0016D76B call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0016D771 add esp, 0x04
        if (int32_t(c.eax) >= int32_t(0x32u)) goto loc_0016D8BE;  // 0016D777 jnl 0x0016D8BE
        c.ecx = c.esp + 0x80u;  // 0016D77D lea ecx, [esp+0x80]
        Push(c, c.ecx);  // 0016D784 push ecx
        c.ecx = c.esp + 0xACu;  // 0016D785 lea ecx, [esp+0xAC]
        CallAt(c, 0x00119DA0, 0x0016D791);  // 0016D78C call 0x00119DA0
        Push(c, 0x42C80000u);  // 0016D791 push 0x42C80000
        Push(c, 0x42C80000u);  // 0016D796 push 0x42C80000
        Push(c, 0x43960000u);  // 0016D79B push 0x43960000
        Push(c, c.eax);  // 0016D7A0 push eax
        CallAt(c, R32(0x922428u), 0x0016D7A7);  // 0016D7A1 call [0x00922428]
        c.esp = c.esp + 0x10u;  // 0016D7A7 add esp, 0x10
        c.edx = c.esp + 0x98u;  // 0016D7AA lea edx, [esp+0x98]
        Push(c, c.edx);  // 0016D7B1 push edx
        c.ecx = c.esp + 0xACu;  // 0016D7B2 lea ecx, [esp+0xAC]
        CallAt(c, 0x00119DA0, 0x0016D7BE);  // 0016D7B9 call 0x00119DA0
        Push(c, 0x447A0000u);  // 0016D7BE push 0x447A0000
        Push(c, c.eax);  // 0016D7C3 push eax
        Push(c, 0x40000000u);  // 0016D7C4 push 0x40000000
        Push(c, 0x3EE66666u);  // 0016D7C9 push 0x3EE66666
        CallAt(c, R32(0x922444u), 0x0016D7D4);  // 0016D7CE call [0x00922444]
        c.eax = R32(0x922EE0u);  // 0016D7D4 mov eax, [0x00922EE0]
        c.eax = c.eax + 0x6E8u;  // 0016D7D9 add eax, 0x6E8
        Push(c, c.eax);  // 0016D7DE push eax
        c.ecx = c.esp + 0xBCu;  // 0016D7DF lea ecx, [esp+0xBC]
        Push(c, c.ecx);  // 0016D7E6 push ecx
        CallAt(c, 0x0011A3C0, 0x0016D7EC);  // 0016D7E7 call 0x0011A3C0
        c.esp = c.esp + 0x14u;  // 0016D7EC add esp, 0x14
        goto loc_0016D684;  // 0016D7EF jmp 0x0016D684
    }
    Push(c, c.ecx);  // 0016D7F4 push ecx
    c.eax = c.esp;  // 0016D7F5 mov eax, esp
    W32(c.eax, c.ebp);  // 0016D7F7 mov [eax], ebp
    CallAt(c, 0x0012EC30, 0x0016D7FE);  // 0016D7F9 call 0x0012EC30
    c.edx = R32(c.eax);  // 0016D7FE mov edx, [eax]
    c.eax = R32(c.edi + c.edx * 1);  // 0016D800 mov eax, [edi+edx*1]
    c.esp = c.esp + 0x4u;  // 0016D803 add esp, 0x04
    if (c.eax == 0x19D45u) {  // 0016D80B jnz 0x0016D81E
        W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0016D80D mov byte ptr [esp+0x13], bl
        c.eax = c.esp + 0x13u;  // 0016D811 lea eax, [esp+0x13]
        c.ecx = c.esp + 0x12u;  // 0016D815 lea ecx, [esp+0x12]
        goto loc_0016D8A2;  // 0016D819 jmp 0x0016D8A2
    }
    Push(c, c.ecx);  // 0016D81E push ecx
    c.eax = c.esp;  // 0016D81F mov eax, esp
    W32(c.eax, c.ebp);  // 0016D821 mov [eax], ebp
    CallAt(c, 0x0012EC30, 0x0016D828);  // 0016D823 call 0x0012EC30
    c.edx = R32(c.eax);  // 0016D828 mov edx, [eax]
    c.eax = R32(c.edi + c.edx * 1);  // 0016D82A mov eax, [edi+edx*1]
    c.esp = c.esp + 0x4u;  // 0016D82D add esp, 0x04
    if (c.eax == 0xCEA3FA90u) {  // 0016D835 jnz 0x0016D84D
        Push(c, 0x64u);  // 0016D837 push 0x64
        CallAt(c, R32(0x92222Cu), 0x0016D83F);  // 0016D839 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0016D83F add esp, 0x04
        if (int32_t(c.eax) >= int32_t(0x32u)) goto loc_0016D8BE;  // 0016D845 jnl 0x0016D8BE
        W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0016D847 mov byte ptr [esp+0x13], bl
        goto loc_0016D89A;  // 0016D84B jmp 0x0016D89A
    }
    Push(c, c.ecx);  // 0016D84D push ecx
    c.eax = c.esp;  // 0016D84E mov eax, esp
    W32(c.eax, c.ebp);  // 0016D850 mov [eax], ebp
    CallAt(c, 0x0012EC30, 0x0016D857);  // 0016D852 call 0x0012EC30
    c.edx = R32(c.eax);  // 0016D857 mov edx, [eax]
    c.eax = R32(c.edi + c.edx * 1);  // 0016D859 mov eax, [edi+edx*1]
    c.esp = c.esp + 0x4u;  // 0016D85C add esp, 0x04
    if (c.eax == 0xCEA3FA75u) {  // 0016D864 jnz 0x0016D87C
        Push(c, 0x64u);  // 0016D866 push 0x64
        CallAt(c, R32(0x92222Cu), 0x0016D86E);  // 0016D868 call [0x0092222C]
        c.esp = c.esp + 0x4u;  // 0016D86E add esp, 0x04
        if (int32_t(c.eax) >= int32_t(0x32u)) goto loc_0016D8BE;  // 0016D874 jnl 0x0016D8BE
        W8(c.esp + 0x13u, uint8_t((c.ebx & 0xFF)));  // 0016D876 mov byte ptr [esp+0x13], bl
        goto loc_0016D89A;  // 0016D87A jmp 0x0016D89A
    }
    Push(c, c.ecx);  // 0016D87C push ecx
    c.eax = c.esp;  // 0016D87D mov eax, esp
    W32(c.eax, c.ebp);  // 0016D87F mov [eax], ebp
    CallAt(c, 0x0012EC30, 0x0016D886);  // 0016D881 call 0x0012EC30
    c.edx = R32(c.eax);  // 0016D886 mov edx, [eax]
    c.eax = R32(c.edi + c.edx * 1);  // 0016D888 mov eax, [edi+edx*1]
    c.esp = c.esp + 0x4u;  // 0016D88B add esp, 0x04
    if (c.eax != 0xFC14A52u) goto loc_0016D8BE;  // 0016D893 jnz 0x0016D8BE
    W8(c.esp + 0x13u, uint8_t(0x1u));  // 0016D895 mov byte ptr [esp+0x13], 0x01
loc_0016D89A:
    c.eax = c.esp + 0x12u;  // 0016D89A lea eax, [esp+0x12]
    c.ecx = c.esp + 0x13u;  // 0016D89E lea ecx, [esp+0x13]
loc_0016D8A2:
    Push(c, c.eax);  // 0016D8A2 push eax
    Push(c, c.ecx);  // 0016D8A3 push ecx
    Push(c, c.ecx);  // 0016D8A4 push ecx
    c.eax = c.esp;  // 0016D8A5 mov eax, esp
    Push(c, 0x169E50u);  // 0016D8A7 push 0x169E50
    Push(c, c.ebx);  // 0016D8AC push ebx
    Push(c, c.ebx);  // 0016D8AD push ebx
    Push(c, c.ebx);  // 0016D8AE push ebx
    Push(c, c.ebx);  // 0016D8AF push ebx
    W32(c.eax, c.esi);  // 0016D8B0 mov [eax], esi
    W8(c.esp + 0x32u, uint8_t((c.ebx & 0xFF)));  // 0016D8B2 mov byte ptr [esp+0x32], bl
    CallAt(c, 0x0045A970, 0x0016D8BB);  // 0016D8B6 call 0x0045A970
    c.esp = c.esp + 0x20u;  // 0016D8BB add esp, 0x20
loc_0016D8BE:
    c.edi = c.edi + 0x4u;  // 0016D8BE add edi, 0x04
    W32(c.esp + 0x28u, c.edi);  // 0016D8C1 mov [esp+0x28], edi
loc_0016D8C5:
    Push(c, c.ecx);  // 0016D8C5 push ecx
    c.eax = c.esp;  // 0016D8C6 mov eax, esp
    c.edx = c.esp + 0x2Bu;  // 0016D8C8 lea edx, [esp+0x2B]
    Push(c, c.edx);  // 0016D8CC push edx
    W32(c.eax, c.esi);  // 0016D8CD mov [eax], esi
    CallAt(c, 0x00129CF0, 0x0016D8D4);  // 0016D8CF call 0x00129CF0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0016D8D4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0016D8D6 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0016D8DB jz 0x0016D936
        Push(c, c.esi);  // 0016D8DD push esi
        CallAt(c, 0x0011DB20, 0x0016D8E3);  // 0016D8DE call 0x0011DB20
        c.edi = c.eax;  // 0016D8E3 mov edi, eax
        c.esp = c.esp + 0x4u;  // 0016D8E5 add esp, 0x04
        if (c.edi == c.ebx) {  // 0016D8EA jnz 0x0016D8F1
            c.edi = 0x922E94u;  // 0016D8EC mov edi, 0x922E94
        }
        Push(c, 0x2297B461u);  // 0016D8F1 push 0x2297B461
        c.ecx = c.edi;  // 0016D8F6 mov ecx, edi
        CallAt(c, 0x0011DB70, 0x0016D8FD);  // 0016D8F8 call 0x0011DB70
        if (c.eax == c.ebx) {  // 0016D8FF jnz 0x0016D920
            LoadSS(c, 0, R32(0x922EACu));  // 0016D901 movss xmm0, dword ptr [0x00922EAC]
            W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0016D909 movss [esp+0x40], xmm0
            c.eax = R32(c.esp + 0x40u);  // 0016D90F mov eax, [esp+0x40]
            Push(c, c.eax);  // 0016D913 push eax
            Push(c, 0x2297B461u);  // 0016D914 push 0x2297B461
            c.ecx = c.edi;  // 0016D919 mov ecx, edi
            CallAt(c, 0x0011EA10, 0x0016D920);  // 0016D91B call 0x0011EA10
        }
        LoadSS(c, 1, R32(c.eax));  // 0016D920 movss xmm1, dword ptr [eax]
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0016D924 movss xmm0, dword ptr [esp+0x1C]
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0016D92A divss xmm0, xmm1
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016D92E movss [esp+0x18], xmm0
        goto loc_0016D97F;  // 0016D934 jmp 0x0016D97F
    }
    Push(c, c.ecx);  // 0016D936 push ecx
    c.eax = c.esp;  // 0016D937 mov eax, esp
    c.ecx = c.esp + 0x33u;  // 0016D939 lea ecx, [esp+0x33]
    Push(c, c.ecx);  // 0016D93D push ecx
    W32(c.eax, c.ebp);  // 0016D93E mov [eax], ebp
    CallAt(c, 0x001942C0, 0x0016D945);  // 0016D940 call 0x001942C0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0016D945 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0016D947 add esp, 0x08
    if ((c.ecx & 0xFF) != (c.ebx & 0xFF)) {  // 0016D94C jz 0x0016D96B
        Push(c, c.ecx);  // 0016D94E push ecx
        c.eax = c.esp;  // 0016D94F mov eax, esp
        W32(c.eax, c.ebp);  // 0016D951 mov [eax], ebp
        CallAt(c, 0x00194280, 0x0016D958);  // 0016D953 call 0x00194280
        c.xmm[1].f[0] = float(int32_t(R32(c.eax)));  // 0016D958 cvtsi2ss xmm1, [eax]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0016D95C movss xmm0, dword ptr [esp+0x20]
        c.esp = c.esp + 0x4u;  // 0016D962 add esp, 0x04
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 0016D965 divss xmm0, xmm1
        goto loc_0016D979;  // 0016D969 jmp 0x0016D979
    }
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0016D96B movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x81C378u));  // 0016D971 mulss xmm0, [0x0081C378]
loc_0016D979:
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016D979 movss [esp+0x18], xmm0
loc_0016D97F:
    c.xmm[1] = X86Xmm{};  // 0016D97F xorps xmm1, xmm1
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 0016D985 jb 0x0016D991
        W32(c.esp + 0x14u, R32(c.esp + 0x14u) + 0xCu);  // 0016D987 add dword ptr [esp+0x14], 0x0C
        goto loc_0016D4D0;  // 0016D98C jmp 0x0016D4D0
    }
    c.edx = R32(c.esp + 0x14u);  // 0016D991 mov edx, [esp+0x14]
    c.eax = R32(c.edx);  // 0016D995 mov eax, [edx]
    c.ecx = R32(c.edx + 0x4u);  // 0016D997 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0016D99A mov edx, [edx+0x08]
    c.edi = R32(c.esp + 0x18u);  // 0016D99D mov edi, [esp+0x18]
    Push(c, 0xF9ED2681u);  // 0016D9A1 push 0xF9ED2681
    Push(c, c.esi);  // 0016D9A6 push esi
    W32(c.esp + 0x4Cu, c.eax);  // 0016D9A7 mov [esp+0x4C], eax
    W32(c.esp + 0x50u, c.ecx);  // 0016D9AB mov [esp+0x50], ecx
    W32(c.esp + 0x54u, c.edx);  // 0016D9AF mov [esp+0x54], edx
    CallAt(c, R32(0x922188u), 0x0016D9B9);  // 0016D9B3 call [0x00922188]
    Push(c, c.ebx);  // 0016D9B9 push ebx
    Push(c, c.ebx);  // 0016D9BA push ebx
    Push(c, c.edi);  // 0016D9BB push edi
    c.eax = c.esp + 0x58u;  // 0016D9BC lea eax, [esp+0x58]
    Push(c, c.eax);  // 0016D9C0 push eax
    Push(c, c.esi);  // 0016D9C1 push esi
    CallAt(c, R32(0x922794u), 0x0016D9C8);  // 0016D9C2 call [0x00922794]
    c.ecx = R32(c.esp + 0x30u);  // 0016D9C8 mov ecx, [esp+0x30]
    c.eax = R32(c.ecx);  // 0016D9CC mov eax, [ecx]
    c.esp = c.esp + 0x1Cu;  // 0016D9CE add esp, 0x1C
    Push(c, c.edi);  // 0016D9D1 push edi
    c.esp = c.esp - 0xCu;  // 0016D9D2 sub esp, 0x0C
    c.edx = c.esp;  // 0016D9D5 mov edx, esp
    W32(c.edx, c.eax);  // 0016D9D7 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0016D9D9 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0016D9DC mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0016D9DF mov [edx+0x04], eax
    c.eax = R32(c.esp + 0x44u);  // 0016D9E2 mov eax, [esp+0x44]
    W32(c.edx + 0x8u, c.ecx);  // 0016D9E6 mov [edx+0x08], ecx
    c.ecx = R32(c.esp + 0x48u);  // 0016D9E9 mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 0016D9ED sub esp, 0x0C
    c.edx = c.esp;  // 0016D9F0 mov edx, esp
    W32(c.edx, c.eax);  // 0016D9F2 mov [edx], eax
    c.eax = R32(c.esp + 0x58u);  // 0016D9F4 mov eax, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 0016D9F8 mov [edx+0x04], ecx
    Push(c, c.ecx);  // 0016D9FB push ecx
    W32(c.edx + 0x8u, c.eax);  // 0016D9FC mov [edx+0x08], eax
    c.eax = c.esp;  // 0016D9FF mov eax, esp
    W32(c.eax, c.esi);  // 0016DA01 mov [eax], esi
    CallAt(c, 0x00120220, 0x0016DA08);  // 0016DA03 call 0x00120220
    c.ecx = R32(c.esp + 0x34u);  // 0016DA08 mov ecx, [esp+0x34]
    c.eax = R32(c.esp + 0x40u);  // 0016DA0C mov eax, [esp+0x40]
    LoadSS(c, 1, R32(0x83ECA0u));  // 0016DA10 movss xmm1, dword ptr [0x0083ECA0]
    c.ecx = c.ecx + 0xCu;  // 0016DA18 add ecx, 0x0C
    c.esp = c.esp + 0x20u;  // 0016DA1B add esp, 0x20
    c.eax = c.eax + 1u;  // 0016DA1E inc eax
    W32(c.esp + 0x30u, c.edi);  // 0016DA1F mov [esp+0x30], edi
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 0016DA23 movss xmm0, dword ptr [esp+0x30]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.ecx);  // 0016DA2C mov [esp+0x14], ecx
    W32(c.esp + 0x20u, c.eax);  // 0016DA30 mov [esp+0x20], eax
    if (fa > fb) {  // 0016DA34 jbe 0x0016DA3D
        c.eax = 0x1u;  // 0016DA36 mov eax, 0x01
        goto loc_0016DA3F;  // 0016DA3B jmp 0x0016DA3F
    }
    c.eax = 0u;  // 0016DA3D xor eax, eax
loc_0016DA3F:
    c.xmm[0] = X86Xmm{};  // 0016DA3F xorps xmm0, xmm0
    c.xmm[2].f[0] = float(int32_t(c.eax));  // 0016DA42 cvtsi2ss xmm2, eax
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0016DA49 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016DA4D jnp 0x0016DA6C
        LoadSS(c, 0, R32(c.esp + 0x18u));  // 0016DA4F movss xmm0, dword ptr [esp+0x18]
        Push(c, c.ecx);  // 0016DA55 push ecx
        c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 0016DA56 subss xmm0, xmm1
        W32(c.esp, c.xmm[0].u[0]);  // 0016DA5A movss [esp], xmm0
        CallAt(c, 0x0011E4B0, 0x0016DA64);  // 0016DA5F call 0x0011E4B0
        c.esp = c.esp + 0x4u;  // 0016DA64 add esp, 0x04
        goto loc_0016D4D0;  // 0016DA67 jmp 0x0016D4D0
    }
    W32(c.esp + 0x30u, c.edi);  // 0016DA6C mov [esp+0x30], edi
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 0016DA70 movss xmm1, dword ptr [esp+0x30]
    if (c.xmm[1].f[0] > F(0x83EB4Cu)) {  // 0016DA7D jbe 0x0016DA86
        c.eax = 0x1u;  // 0016DA7F mov eax, 0x01
        goto loc_0016DA88;  // 0016DA84 jmp 0x0016DA88
    }
    c.eax = 0u;  // 0016DA86 xor eax, eax
loc_0016DA88:
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 0016DA88 cvtsi2ss xmm1, eax
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016DA8F lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016DA93 jnp 0x0016DAA3
        Push(c, c.edi);  // 0016DA95 push edi
        CallAt(c, 0x0011E4B0, 0x0016DA9B);  // 0016DA96 call 0x0011E4B0
        c.esp = c.esp + 0x4u;  // 0016DA9B add esp, 0x04
        goto loc_0016D4D0;  // 0016DA9E jmp 0x0016D4D0
    }
    Push(c, 0x3A83126Fu);  // 0016DAA3 push 0x3A83126F
    CallAt(c, 0x0011E4B0, 0x0016DAAD);  // 0016DAA8 call 0x0011E4B0
    c.esp = c.esp + 0x4u;  // 0016DAAD add esp, 0x04
    goto loc_0016D4D0;  // 0016DAB0 jmp 0x0016D4D0
loc_0016DAB5:
    c.ecx = c.esp + 0xB0u;  // 0016DAB5 lea ecx, [esp+0xB0]
    Push(c, c.ecx);  // 0016DABC push ecx
    Push(c, c.ecx);  // 0016DABD push ecx
    c.eax = c.esp;  // 0016DABE mov eax, esp
    Push(c, 0x16D390u);  // 0016DAC0 push 0x16D390
    Push(c, c.ebx);  // 0016DAC5 push ebx
    Push(c, c.ebx);  // 0016DAC6 push ebx
    Push(c, c.ebx);  // 0016DAC7 push ebx
    Push(c, c.ebx);  // 0016DAC8 push ebx
    W32(c.eax, c.esi);  // 0016DAC9 mov [eax], esi
    CallAt(c, 0x0045B810, 0x0016DAD0);  // 0016DACB call 0x0045B810
    c.esp = c.esp + 0x1Cu;  // 0016DAD0 add esp, 0x1C
    c.edi = Pop(c);  // 0016DAD3 pop edi
    c.esi = Pop(c);  // 0016DAD4 pop esi
    c.ebp = Pop(c);  // 0016DAD5 pop ebp
    c.ebx = Pop(c);  // 0016DAD6 pop ebx
    c.esp = c.esp + 0x94u;  // 0016DAD7 add esp, 0x94
    return Ret(c);  // 0016DADD ret
}

// BroScr_DroneVehicleRiders (0016DAE0): (a drone vehicle, a spawner) a drone put on a vehicle's seat: driver and gunner first, then the passengers by number (two kinds of halftrack, v_m3a1_halftrack_troop and v_m3a1_halftrack_75mm, have more), its animations set (drone_driver, drone_gunner, drone_passenger), named and linked to its tag (tag_driver, tag_gunner, tag_passenger), and its thread started
void BroScr_DroneVehicleRiders(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0016DAE0 push 0xFFFFFFFF
    Push(c, 0x36E957u);  // 0016DAE2 push 0x36E957
    c.eax = R32(c.fs_base);  // 0016DAE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016DAED push eax
    W32(c.fs_base, c.esp);  // 0016DAEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0016DAF5 sub esp, 0x1C
    Push(c, c.ebx);  // 0016DAF8 push ebx
    Push(c, c.esi);  // 0016DAF9 push esi
    Push(c, c.edi);  // 0016DAFA push edi
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 0016DAFB movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016DB01 movss xmm0, dword ptr [0x00922EB8]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.xmm[1] = X86Xmm{};  // 0016DB0C xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0016DB0F lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x30u, 0x0u);  // 0016DB13 mov dword ptr [esp+0x30], 0x00
    if (EvenParity(ua & ub)) goto loc_0016DB65;  // 0016DB1B jp 0x0016DB65
    LoadSS(c, 2, R32(c.esp + 0x4Cu));  // 0016DB1D movss xmm2, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0016DB26 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016DB65;  // 0016DB2A jp 0x0016DB65
    LoadSS(c, 2, R32(c.esp + 0x50u));  // 0016DB2C movss xmm2, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0016DB35 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016DB65;  // 0016DB39 jp 0x0016DB65
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0016DB3B movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 0016DB41 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0016DB45 movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 0016DB4B mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0016DB4F movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 0016DB55 mov edx, [esp+0x24]
    W32(c.esp + 0x48u, c.eax);  // 0016DB59 mov [esp+0x48], eax
    W32(c.esp + 0x4Cu, c.ecx);  // 0016DB5D mov [esp+0x4C], ecx
    W32(c.esp + 0x50u, c.edx);  // 0016DB61 mov [esp+0x50], edx
loc_0016DB65:
    LoadSS(c, 2, R32(c.esp + 0x54u));  // 0016DB65 movss xmm2, dword ptr [esp+0x54]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0016DB6E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016DBBC;  // 0016DB72 jp 0x0016DBBC
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 0016DB74 movss xmm2, dword ptr [esp+0x58]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0016DB7D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016DBBC;  // 0016DB81 jp 0x0016DBBC
    LoadSS(c, 2, R32(c.esp + 0x5Cu));  // 0016DB83 movss xmm2, dword ptr [esp+0x5C]
    SetHigh8(c.eax, LahfOf(c.xmm[2].f[0], c.xmm[0].f[0]));  // 0016DB8C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016DBBC;  // 0016DB90 jp 0x0016DBBC
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0016DB92 movss [esp+0x1C], xmm1
    c.eax = R32(c.esp + 0x1Cu);  // 0016DB98 mov eax, [esp+0x1C]
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 0016DB9C movss [esp+0x20], xmm1
    c.ecx = R32(c.esp + 0x20u);  // 0016DBA2 mov ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 0016DBA6 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 0016DBAC mov edx, [esp+0x24]
    W32(c.esp + 0x54u, c.eax);  // 0016DBB0 mov [esp+0x54], eax
    W32(c.esp + 0x58u, c.ecx);  // 0016DBB4 mov [esp+0x58], ecx
    W32(c.esp + 0x5Cu, c.edx);  // 0016DBB8 mov [esp+0x5C], edx
loc_0016DBBC:
    Push(c, 0x0u);  // 0016DBBC push 0x00
    c.ecx = c.esp + 0x14u;  // 0016DBBE lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x0016DBC7);  // 0016DBC2 call 0x0011D5D0
    c.eax = c.esp + 0x40u;  // 0016DBC7 lea eax, [esp+0x40]
    Push(c, 0x7FC068u);  // 0016DBCB push 0x7FC068
    SetLow8(c.ebx, 0x1u);  // 0016DBD0 mov bl, 0x01
    Push(c, c.eax);  // 0016DBD2 push eax
    W8(c.esp + 0x38u, uint8_t((c.ebx & 0xFF)));  // 0016DBD3 mov byte ptr [esp+0x38], bl
    CallAt(c, 0x0011D7C0, 0x0016DBDC);  // 0016DBD7 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DBDC add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0016DD90;  // 0016DBE1 jz 0x0016DD90
    c.ecx = c.esp + 0x14u;  // 0016DBE7 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0016DBEB push ecx
    c.ecx = c.esp + 0x40u;  // 0016DBEC lea ecx, [esp+0x40]
    CallAt(c, 0x00119D00, 0x0016DBF5);  // 0016DBF0 call 0x00119D00
    Push(c, 0x83AB98u);  // 0016DBF5 push 0x83AB98
    Push(c, c.eax);  // 0016DBFA push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 0016DBFB mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D7C0, 0x0016DC05);  // 0016DC00 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DC05 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0016DC08 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 0016DC0C mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DC10 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DC19);  // 0016DC14 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0016DC19 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 0016DC1F jz 0x0016DCA0
        Push(c, 0x7FC058u);  // 0016DC21 push 0x7FC058
        c.ecx = c.esp + 0x18u;  // 0016DC26 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0016DC2F);  // 0016DC2A call 0x0011EB50
        Push(c, c.ecx);  // 0016DC2F push ecx
        c.edx = c.esp + 0x18u;  // 0016DC30 lea edx, [esp+0x18]
        c.ecx = c.esp;  // 0016DC34 mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0016DC36 mov [esp+0x1C], esp
        Push(c, c.edx);  // 0016DC3A push edx
        W8(c.esp + 0x38u, uint8_t(0x3u));  // 0016DC3B mov byte ptr [esp+0x38], 0x03
        CallAt(c, 0x0011D5E0, 0x0016DC45);  // 0016DC40 call 0x0011D5E0
        c.esi = R32(c.esp + 0x40u);  // 0016DC45 mov esi, [esp+0x40]
        Push(c, c.esi);  // 0016DC49 push esi
        CallAt(c, R32(0x922C44u), 0x0016DC50);  // 0016DC4A call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 0016DC50 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 0016DC53 lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DC57 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0016DC60);  // 0016DC5B call 0x0011D640
        c.eax = c.esp + 0x14u;  // 0016DC60 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0016DC64 push eax
        c.ecx = c.esp + 0x40u;  // 0016DC65 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x0016DC6E);  // 0016DC69 call 0x0011A170
        Push(c, c.eax);  // 0016DC6E push eax
        c.ecx = c.esp + 0x1Cu;  // 0016DC6F lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0016DC73 push ecx
        W8(c.esp + 0x38u, uint8_t(0x4u));  // 0016DC74 mov byte ptr [esp+0x38], 0x04
        CallAt(c, 0x0011D8B0, 0x0016DC7E);  // 0016DC79 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016DC7E mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016DC84 add esp, 0x08
        Push(c, c.eax);  // 0016DC87 push eax
        c.ecx = c.ecx + 0x238u;  // 0016DC88 add ecx, 0x238
        CallAt(c, 0x00461120, 0x0016DC93);  // 0016DC8E call 0x00461120
        Push(c, c.eax);  // 0016DC93 push eax
        Push(c, c.esi);  // 0016DC94 push esi
        CallAt(c, R32(0x9225F0u), 0x0016DC9B);  // 0016DC95 call [0x009225F0]
        goto loc_0016DD43;  // 0016DC9B jmp 0x0016DD43
    }
    c.edx = R32(0x922EE0u);  // 0016DCA0 mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 0016DCA6 mov eax, [edx+0x7F8]
    c.esi = R32(c.esp + 0x3Cu);  // 0016DCAC mov esi, [esp+0x3C]
    if (c.esi == c.eax) goto loc_0016DD53;  // 0016DCB2 jz 0x0016DD53
    c.eax = c.esp + 0x14u;  // 0016DCB8 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0016DCBC push eax
    c.ecx = c.esp + 0x40u;  // 0016DCBD lea ecx, [esp+0x40]
    CallAt(c, 0x0011A170, 0x0016DCC6);  // 0016DCC1 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0016DCC9 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 0016DCCD setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x0016DCD7);  // 0016DCD2 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0016DCD7 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 0016DCDD jz 0x0016DD18
        c.ecx = c.esp + 0x14u;  // 0016DCDF lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0016DCE3 push ecx
        c.ecx = c.esp + 0x40u;  // 0016DCE4 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x0016DCED);  // 0016DCE8 call 0x0011A170
        Push(c, c.eax);  // 0016DCED push eax
        Push(c, c.ecx);  // 0016DCEE push ecx
        c.eax = c.esp;  // 0016DCEF mov eax, esp
        W8(c.esp + 0x38u, uint8_t(0x5u));  // 0016DCF1 mov byte ptr [esp+0x38], 0x05
        W32(c.esp + 0x20u, c.esp);  // 0016DCF6 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 0016DCFA mov [eax], esi
        CallAt(c, 0x00129610, 0x0016DD01);  // 0016DCFC call 0x00129610
        c.esp = c.esp + 0x4u;  // 0016DD01 add esp, 0x04
        c.ecx = c.eax;  // 0016DD04 mov ecx, eax
        CallAt(c, 0x0011D600, 0x0016DD0B);  // 0016DD06 call 0x0011D600
        c.ecx = c.esp + 0x14u;  // 0016DD0B lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DD0F mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0016DD18);  // 0016DD13 call 0x0011D640
    }
    Push(c, 0x7FC068u);  // 0016DD18 push 0x7FC068
    c.ecx = c.esp + 0x18u;  // 0016DD1D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0016DD26);  // 0016DD21 call 0x0011EB50
    Push(c, c.ecx);  // 0016DD26 push ecx
    c.edx = c.esp + 0x18u;  // 0016DD27 lea edx, [esp+0x18]
    c.ecx = c.esp;  // 0016DD2B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0016DD2D mov [esp+0x1C], esp
    Push(c, c.edx);  // 0016DD31 push edx
    W8(c.esp + 0x38u, uint8_t(0x6u));  // 0016DD32 mov byte ptr [esp+0x38], 0x06
    CallAt(c, 0x0011D5E0, 0x0016DD3C);  // 0016DD37 call 0x0011D5E0
    Push(c, c.esi);  // 0016DD3C push esi
    CallAt(c, R32(0x922C44u), 0x0016DD43);  // 0016DD3D call [0x00922C44]
loc_0016DD43:
    c.ecx = c.esp + 0x1Cu;  // 0016DD43 lea ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 0016DD47 add esp, 0x08
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DD4A mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DD53);  // 0016DD4E call 0x0011D640
loc_0016DD53:
    Push(c, 0x7F5C28u);  // 0016DD53 push 0x7F5C28
    Push(c, c.esi);  // 0016DD58 push esi
    CallAt(c, 0x0011DB20, 0x0016DD5E);  // 0016DD59 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016DD5E add esp, 0x04
    if (c.eax == 0) {  // 0016DD63 jnz 0x0016DD6A
        c.eax = 0x922E94u;  // 0016DD65 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0016DD6A push 0xD91E5C5B
    c.ecx = c.eax;  // 0016DD6F mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0016DD76);  // 0016DD71 call 0x00458DA0
    c.ecx = c.eax;  // 0016DD76 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0016DD7D);  // 0016DD78 call 0x0011DD20
    Push(c, 0x7F5C28u);  // 0016DD7D push 0x7F5C28
    c.ecx = c.esp + 0x14u;  // 0016DD82 lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0016DD8B);  // 0016DD86 call 0x0011DD20
    goto loc_0016E198;  // 0016DD8B jmp 0x0016E198
loc_0016DD90:
    c.eax = c.esp + 0x40u;  // 0016DD90 lea eax, [esp+0x40]
    Push(c, 0x7FC050u);  // 0016DD94 push 0x7FC050
    Push(c, c.eax);  // 0016DD99 push eax
    CallAt(c, 0x0011D7C0, 0x0016DD9F);  // 0016DD9A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DD9F add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0016DF4D;  // 0016DDA4 jz 0x0016DF4D
    c.ecx = c.esp + 0x14u;  // 0016DDAA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0016DDAE push ecx
    c.ecx = c.esp + 0x40u;  // 0016DDAF lea ecx, [esp+0x40]
    CallAt(c, 0x00119D00, 0x0016DDB8);  // 0016DDB3 call 0x00119D00
    Push(c, 0x83AB98u);  // 0016DDB8 push 0x83AB98
    Push(c, c.eax);  // 0016DDBD push eax
    W8(c.esp + 0x38u, uint8_t(0x7u));  // 0016DDBE mov byte ptr [esp+0x38], 0x07
    CallAt(c, 0x0011D7C0, 0x0016DDC8);  // 0016DDC3 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DDC8 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0016DDCB lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 0016DDCF mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DDD3 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DDDC);  // 0016DDD7 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0016DDDC mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 0016DDE2 jz 0x0016DE6A
        Push(c, 0x7FC038u);  // 0016DDE8 push 0x7FC038
        c.ecx = c.esp + 0x18u;  // 0016DDED lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0016DDF6);  // 0016DDF1 call 0x0011EB50
        Push(c, c.ecx);  // 0016DDF6 push ecx
        c.edx = c.esp + 0x18u;  // 0016DDF7 lea edx, [esp+0x18]
        c.ecx = c.esp;  // 0016DDFB mov ecx, esp
        W32(c.esp + 0x1Cu, c.esp);  // 0016DDFD mov [esp+0x1C], esp
        Push(c, c.edx);  // 0016DE01 push edx
        W8(c.esp + 0x38u, uint8_t(0x8u));  // 0016DE02 mov byte ptr [esp+0x38], 0x08
        CallAt(c, 0x0011D5E0, 0x0016DE0C);  // 0016DE07 call 0x0011D5E0
        c.esi = R32(c.esp + 0x40u);  // 0016DE0C mov esi, [esp+0x40]
        Push(c, c.esi);  // 0016DE10 push esi
        CallAt(c, R32(0x922C44u), 0x0016DE17);  // 0016DE11 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 0016DE17 add esp, 0x08
        c.ecx = c.esp + 0x14u;  // 0016DE1A lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DE1E mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0016DE27);  // 0016DE22 call 0x0011D640
        c.eax = c.esp + 0x14u;  // 0016DE27 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0016DE2B push eax
        c.ecx = c.esp + 0x40u;  // 0016DE2C lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x0016DE35);  // 0016DE30 call 0x0011A170
        Push(c, c.eax);  // 0016DE35 push eax
        c.ecx = c.esp + 0x1Cu;  // 0016DE36 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 0016DE3A push ecx
        W8(c.esp + 0x38u, uint8_t(0x9u));  // 0016DE3B mov byte ptr [esp+0x38], 0x09
        CallAt(c, 0x0011D8B0, 0x0016DE45);  // 0016DE40 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016DE45 mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016DE4B add esp, 0x08
        Push(c, c.eax);  // 0016DE4E push eax
        c.ecx = c.ecx + 0x238u;  // 0016DE4F add ecx, 0x238
        CallAt(c, 0x00461120, 0x0016DE5A);  // 0016DE55 call 0x00461120
        Push(c, c.eax);  // 0016DE5A push eax
        Push(c, c.esi);  // 0016DE5B push esi
        CallAt(c, R32(0x9225F0u), 0x0016DE62);  // 0016DE5C call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 0016DE62 add esp, 0x08
        goto loc_0016DF03;  // 0016DE65 jmp 0x0016DF03
    }
    c.edx = R32(0x922EE0u);  // 0016DE6A mov edx, [0x00922EE0]
    c.eax = R32(c.edx + 0x7F8u);  // 0016DE70 mov eax, [edx+0x7F8]
    c.esi = R32(c.esp + 0x3Cu);  // 0016DE76 mov esi, [esp+0x3C]
    if (c.esi == c.eax) goto loc_0016DF10;  // 0016DE7C jz 0x0016DF10
    c.eax = c.esp + 0x14u;  // 0016DE82 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0016DE86 push eax
    c.ecx = c.esp + 0x40u;  // 0016DE87 lea ecx, [esp+0x40]
    CallAt(c, 0x0011A170, 0x0016DE90);  // 0016DE8B call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0016DE93 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 0016DE97 setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x0016DEA1);  // 0016DE9C call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0016DEA1 mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 0016DEA7 jz 0x0016DEE2
        c.ecx = c.esp + 0x14u;  // 0016DEA9 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 0016DEAD push ecx
        c.ecx = c.esp + 0x40u;  // 0016DEAE lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x0016DEB7);  // 0016DEB2 call 0x0011A170
        Push(c, c.eax);  // 0016DEB7 push eax
        Push(c, c.ecx);  // 0016DEB8 push ecx
        c.eax = c.esp;  // 0016DEB9 mov eax, esp
        W8(c.esp + 0x38u, uint8_t(0xAu));  // 0016DEBB mov byte ptr [esp+0x38], 0x0A
        W32(c.esp + 0x20u, c.esp);  // 0016DEC0 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 0016DEC4 mov [eax], esi
        CallAt(c, 0x00129610, 0x0016DECB);  // 0016DEC6 call 0x00129610
        c.esp = c.esp + 0x4u;  // 0016DECB add esp, 0x04
        c.ecx = c.eax;  // 0016DECE mov ecx, eax
        CallAt(c, 0x0011D600, 0x0016DED5);  // 0016DED0 call 0x0011D600
        c.ecx = c.esp + 0x14u;  // 0016DED5 lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DED9 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0016DEE2);  // 0016DEDD call 0x0011D640
    }
    Push(c, 0x7FC050u);  // 0016DEE2 push 0x7FC050
    c.ecx = c.esp + 0x18u;  // 0016DEE7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0016DEF0);  // 0016DEEB call 0x0011EB50
    c.edx = c.esp + 0x14u;  // 0016DEF0 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0016DEF4 push edx
    c.ecx = c.esp + 0x40u;  // 0016DEF5 lea ecx, [esp+0x40]
    W8(c.esp + 0x34u, uint8_t(0xBu));  // 0016DEF9 mov byte ptr [esp+0x34], 0x0B
    CallAt(c, 0x0011A140, 0x0016DF03);  // 0016DEFE call 0x0011A140
loc_0016DF03:
    c.ecx = c.esp + 0x14u;  // 0016DF03 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DF07 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DF10);  // 0016DF0B call 0x0011D640
loc_0016DF10:
    Push(c, 0x7FA47Cu);  // 0016DF10 push 0x7FA47C
    Push(c, c.esi);  // 0016DF15 push esi
    CallAt(c, 0x0011DB20, 0x0016DF1B);  // 0016DF16 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016DF1B add esp, 0x04
    if (c.eax == 0) {  // 0016DF20 jnz 0x0016DF27
        c.eax = 0x922E94u;  // 0016DF22 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0016DF27 push 0xD91E5C5B
    c.ecx = c.eax;  // 0016DF2C mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0016DF33);  // 0016DF2E call 0x00458DA0
    c.ecx = c.eax;  // 0016DF33 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x0016DF3A);  // 0016DF35 call 0x0011DD20
    Push(c, 0x7FA47Cu);  // 0016DF3A push 0x7FA47C
    c.ecx = c.esp + 0x14u;  // 0016DF3F lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x0016DF48);  // 0016DF43 call 0x0011DD20
    goto loc_0016E198;  // 0016DF48 jmp 0x0016E198
loc_0016DF4D:
    c.eax = c.esp + 0x40u;  // 0016DF4D lea eax, [esp+0x40]
    Push(c, 0x7FB8B4u);  // 0016DF51 push 0x7FB8B4
    Push(c, c.eax);  // 0016DF56 push eax
    CallAt(c, 0x0011D7C0, 0x0016DF5C);  // 0016DF57 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DF5C add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0016E238;  // 0016DF61 jz 0x0016E238
    c.ecx = c.esp + 0x14u;  // 0016DF67 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0016DF6B push ecx
    c.ecx = c.esp + 0x3Cu;  // 0016DF6C lea ecx, [esp+0x3C]
    CallAt(c, 0x00119DE0, 0x0016DF75);  // 0016DF70 call 0x00119DE0
    Push(c, 0x82542Cu);  // 0016DF75 push 0x82542C
    Push(c, c.eax);  // 0016DF7A push eax
    W8(c.esp + 0x38u, uint8_t(0xCu));  // 0016DF7B mov byte ptr [esp+0x38], 0x0C
    CallAt(c, 0x0011D7C0, 0x0016DF85);  // 0016DF80 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DF85 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0016DF88 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DF8C mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DF95);  // 0016DF90 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0016DF95 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0016DF99 push edx
    c.ecx = c.esp + 0x3Cu;  // 0016DF9A lea ecx, [esp+0x3C]
    CallAt(c, 0x00119DE0, 0x0016DFA3);  // 0016DF9E call 0x00119DE0
    Push(c, 0x7FA288u);  // 0016DFA3 push 0x7FA288
    Push(c, c.eax);  // 0016DFA8 push eax
    W8(c.esp + 0x38u, uint8_t(0xDu));  // 0016DFA9 mov byte ptr [esp+0x38], 0x0D
    CallAt(c, 0x0011D7C0, 0x0016DFB3);  // 0016DFAE call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DFB3 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0016DFB6 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DFBA mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DFC3);  // 0016DFBE call 0x0011D640
    c.eax = c.esp + 0x14u;  // 0016DFC3 lea eax, [esp+0x14]
    Push(c, c.eax);  // 0016DFC7 push eax
    c.ecx = c.esp + 0x40u;  // 0016DFC8 lea ecx, [esp+0x40]
    CallAt(c, 0x00119D00, 0x0016DFD1);  // 0016DFCC call 0x00119D00
    Push(c, 0x83AB98u);  // 0016DFD1 push 0x83AB98
    Push(c, c.eax);  // 0016DFD6 push eax
    W8(c.esp + 0x38u, uint8_t(0xEu));  // 0016DFD7 mov byte ptr [esp+0x38], 0x0E
    CallAt(c, 0x0011D7C0, 0x0016DFE1);  // 0016DFDC call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016DFE1 add esp, 0x08
    c.ecx = c.esp + 0x14u;  // 0016DFE4 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((c.eax & 0xFF)));  // 0016DFE8 mov byte ptr [esp+0x0F], al
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016DFEC mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016DFF5);  // 0016DFF0 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0016DFF5 mov al, byte ptr [esp+0x0F]
    ua = (c.eax & 0xFF);
    c.edi = R32(c.esp + 0x44u);  // 0016DFFB mov edi, [esp+0x44]
    if (ua != 0) {  // 0016DFFF jz 0x0016E077
        Push(c, c.edi);  // 0016E001 push edi
        c.ecx = c.esp + 0x18u;  // 0016E002 lea ecx, [esp+0x18]
        Push(c, 0x7FC028u);  // 0016E006 push 0x7FC028
        Push(c, c.ecx);  // 0016E00B push ecx
        CallAt(c, 0x0011A7D0, 0x0016E011);  // 0016E00C call 0x0011A7D0
        c.esp = c.esp + 0xCu;  // 0016E011 add esp, 0x0C
        Push(c, c.eax);  // 0016E014 push eax
        c.ecx = c.esp + 0x40u;  // 0016E015 lea ecx, [esp+0x40]
        W8(c.esp + 0x34u, uint8_t(0xFu));  // 0016E019 mov byte ptr [esp+0x34], 0x0F
        CallAt(c, 0x0011A140, 0x0016E023);  // 0016E01E call 0x0011A140
        c.ecx = c.esp + 0x14u;  // 0016E023 lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016E027 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0016E030);  // 0016E02B call 0x0011D640
        c.edx = c.esp + 0x14u;  // 0016E030 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0016E034 push edx
        c.ecx = c.esp + 0x40u;  // 0016E035 lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x0016E03E);  // 0016E039 call 0x0011A170
        Push(c, c.eax);  // 0016E03E push eax
        c.eax = c.esp + 0x1Cu;  // 0016E03F lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0016E043 push eax
        W8(c.esp + 0x38u, uint8_t(0x10u));  // 0016E044 mov byte ptr [esp+0x38], 0x10
        CallAt(c, 0x0011D8B0, 0x0016E04E);  // 0016E049 call 0x0011D8B0
        c.ecx = R32(0x922EE0u);  // 0016E04E mov ecx, [0x00922EE0]
        c.esp = c.esp + 0x8u;  // 0016E054 add esp, 0x08
        Push(c, c.eax);  // 0016E057 push eax
        c.ecx = c.ecx + 0x238u;  // 0016E058 add ecx, 0x238
        CallAt(c, 0x00461120, 0x0016E063);  // 0016E05E call 0x00461120
        c.esi = R32(c.esp + 0x3Cu);  // 0016E063 mov esi, [esp+0x3C]
        Push(c, c.eax);  // 0016E067 push eax
        Push(c, c.esi);  // 0016E068 push esi
        CallAt(c, R32(0x9225F0u), 0x0016E06F);  // 0016E069 call [0x009225F0]
        c.esp = c.esp + 0x8u;  // 0016E06F add esp, 0x08
        goto loc_0016E111;  // 0016E072 jmp 0x0016E111
    }
    c.ecx = R32(0x922EE0u);  // 0016E077 mov ecx, [0x00922EE0]
    c.eax = R32(c.ecx + 0x7F8u);  // 0016E07D mov eax, [ecx+0x7F8]
    c.esi = R32(c.esp + 0x3Cu);  // 0016E083 mov esi, [esp+0x3C]
    if (c.esi == c.eax) goto loc_0016E11E;  // 0016E089 jz 0x0016E11E
    c.edx = c.esp + 0x14u;  // 0016E08F lea edx, [esp+0x14]
    Push(c, c.edx);  // 0016E093 push edx
    c.ecx = c.esp + 0x40u;  // 0016E094 lea ecx, [esp+0x40]
    CallAt(c, 0x0011A170, 0x0016E09D);  // 0016E098 call 0x0011A170
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x14u;  // 0016E0A0 lea ecx, [esp+0x14]
    W8(c.esp + 0xFu, uint8_t((ua != ub) ? 1u : 0u));  // 0016E0A4 setnz byte ptr [esp+0x0F]
    CallAt(c, 0x0011D640, 0x0016E0AE);  // 0016E0A9 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0xFu)));  // 0016E0AE mov al, byte ptr [esp+0x0F]
    if ((c.eax & 0xFF) != 0) {  // 0016E0B4 jz 0x0016E0EF
        c.eax = c.esp + 0x14u;  // 0016E0B6 lea eax, [esp+0x14]
        Push(c, c.eax);  // 0016E0BA push eax
        c.ecx = c.esp + 0x40u;  // 0016E0BB lea ecx, [esp+0x40]
        CallAt(c, 0x0011A170, 0x0016E0C4);  // 0016E0BF call 0x0011A170
        Push(c, c.eax);  // 0016E0C4 push eax
        Push(c, c.ecx);  // 0016E0C5 push ecx
        c.eax = c.esp;  // 0016E0C6 mov eax, esp
        W8(c.esp + 0x38u, uint8_t(0x11u));  // 0016E0C8 mov byte ptr [esp+0x38], 0x11
        W32(c.esp + 0x20u, c.esp);  // 0016E0CD mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 0016E0D1 mov [eax], esi
        CallAt(c, 0x00129610, 0x0016E0D8);  // 0016E0D3 call 0x00129610
        c.esp = c.esp + 0x4u;  // 0016E0D8 add esp, 0x04
        c.ecx = c.eax;  // 0016E0DB mov ecx, eax
        CallAt(c, 0x0011D600, 0x0016E0E2);  // 0016E0DD call 0x0011D600
        c.ecx = c.esp + 0x14u;  // 0016E0E2 lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016E0E6 mov byte ptr [esp+0x30], bl
        CallAt(c, 0x0011D640, 0x0016E0EF);  // 0016E0EA call 0x0011D640
    }
    Push(c, c.edi);  // 0016E0EF push edi
    c.ecx = c.esp + 0x18u;  // 0016E0F0 lea ecx, [esp+0x18]
    Push(c, 0x7FB8B4u);  // 0016E0F4 push 0x7FB8B4
    Push(c, c.ecx);  // 0016E0F9 push ecx
    CallAt(c, 0x0011A7D0, 0x0016E0FF);  // 0016E0FA call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0016E0FF add esp, 0x0C
    Push(c, c.eax);  // 0016E102 push eax
    c.ecx = c.esp + 0x40u;  // 0016E103 lea ecx, [esp+0x40]
    W8(c.esp + 0x34u, uint8_t(0x12u));  // 0016E107 mov byte ptr [esp+0x34], 0x12
    CallAt(c, 0x0011A140, 0x0016E111);  // 0016E10C call 0x0011A140
loc_0016E111:
    c.ecx = c.esp + 0x14u;  // 0016E111 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016E115 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016E11E);  // 0016E119 call 0x0011D640
loc_0016E11E:
    Push(c, c.edi);  // 0016E11E push edi
    c.edx = c.esp + 0x18u;  // 0016E11F lea edx, [esp+0x18]
    Push(c, 0x7F5C18u);  // 0016E123 push 0x7F5C18
    Push(c, c.edx);  // 0016E128 push edx
    CallAt(c, 0x0011A7D0, 0x0016E12E);  // 0016E129 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0016E12E add esp, 0x0C
    Push(c, c.eax);  // 0016E131 push eax
    Push(c, c.esi);  // 0016E132 push esi
    W8(c.esp + 0x38u, uint8_t(0x13u));  // 0016E133 mov byte ptr [esp+0x38], 0x13
    CallAt(c, 0x0011DB20, 0x0016E13D);  // 0016E138 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016E13D add esp, 0x04
    if (c.eax == 0) {  // 0016E142 jnz 0x0016E149
        c.eax = 0x922E94u;  // 0016E144 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0016E149 push 0xD91E5C5B
    c.ecx = c.eax;  // 0016E14E mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0016E155);  // 0016E150 call 0x00458DA0
    c.ecx = c.eax;  // 0016E155 mov ecx, eax
    CallAt(c, 0x0011D600, 0x0016E15C);  // 0016E157 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0016E15C lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016E160 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016E169);  // 0016E164 call 0x0011D640
    Push(c, c.edi);  // 0016E169 push edi
    c.eax = c.esp + 0x18u;  // 0016E16A lea eax, [esp+0x18]
    Push(c, 0x7F5C18u);  // 0016E16E push 0x7F5C18
    Push(c, c.eax);  // 0016E173 push eax
    CallAt(c, 0x0011A7D0, 0x0016E179);  // 0016E174 call 0x0011A7D0
    c.esp = c.esp + 0xCu;  // 0016E179 add esp, 0x0C
    Push(c, c.eax);  // 0016E17C push eax
    c.ecx = c.esp + 0x14u;  // 0016E17D lea ecx, [esp+0x14]
    W8(c.esp + 0x34u, uint8_t(0x14u));  // 0016E181 mov byte ptr [esp+0x34], 0x14
    CallAt(c, 0x0011D600, 0x0016E18B);  // 0016E186 call 0x0011D600
    c.ecx = c.esp + 0x14u;  // 0016E18B lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 0016E18F mov byte ptr [esp+0x30], bl
    CallAt(c, 0x0011D640, 0x0016E198);  // 0016E193 call 0x0011D640
loc_0016E198:
    c.edi = R32(c.esp + 0x38u);  // 0016E198 mov edi, [esp+0x38]
    c.ecx = c.esp + 0x3Cu;  // 0016E19C lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0016E1A0 push ecx
    Push(c, c.edi);  // 0016E1A1 push edi
    CallAt(c, 0x0011DB20, 0x0016E1A7);  // 0016E1A2 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016E1A7 add esp, 0x04
    if (c.eax == 0) {  // 0016E1AC jnz 0x0016E1B3
        c.eax = 0x922E94u;  // 0016E1AE mov eax, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 0016E1B3 push 0xE2A39A33
    c.ecx = c.eax;  // 0016E1B8 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016E1BF);  // 0016E1BA call 0x0045CD50
    c.ecx = c.eax;  // 0016E1BF mov ecx, eax
    CallAt(c, 0x00015B50, 0x0016E1C6);  // 0016E1C1 call 0x00015B50
    Push(c, 0x0u);  // 0016E1C6 push 0x00
    c.edx = c.esp + 0x58u;  // 0016E1C8 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0016E1CC push edx
    c.eax = c.esp + 0x50u;  // 0016E1CD lea eax, [esp+0x50]
    Push(c, c.eax);  // 0016E1D1 push eax
    c.ecx = c.esp + 0x1Cu;  // 0016E1D2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0016E1D6 push ecx
    Push(c, c.edi);  // 0016E1D7 push edi
    Push(c, c.esi);  // 0016E1D8 push esi
    CallAt(c, R32(0x9224F4u), 0x0016E1DF);  // 0016E1D9 call [0x009224F4]
    c.esp = c.esp + 0x18u;  // 0016E1DF add esp, 0x18
    c.edx = c.esp + 0x14u;  // 0016E1E2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0016E1E6 push edx
    Push(c, c.edi);  // 0016E1E7 push edi
    W32(c.esp + 0x1Cu, c.esi);  // 0016E1E8 mov [esp+0x1C], esi
    CallAt(c, 0x0011DB20, 0x0016E1F1);  // 0016E1EC call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016E1F1 add esp, 0x04
    if (c.eax == 0) {  // 0016E1F6 jnz 0x0016E1FD
        c.eax = 0x922E94u;  // 0016E1F8 mov eax, 0x922E94
    }
    Push(c, 0xE104FD5Cu);  // 0016E1FD push 0xE104FD5C
    c.ecx = c.eax;  // 0016E202 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016E209);  // 0016E204 call 0x0045CD50
    c.ecx = c.eax;  // 0016E209 mov ecx, eax
    CallAt(c, 0x00015B50, 0x0016E210);  // 0016E20B call 0x00015B50
    c.eax = c.esp + 0x10u;  // 0016E210 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0016E214 push eax
    c.ecx = c.esp + 0x40u;  // 0016E215 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0016E219 push ecx
    Push(c, c.ecx);  // 0016E21A push ecx
    c.eax = c.esp;  // 0016E21B mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0016E21D mov [esp+0x24], esp
    Push(c, 0x16ACE0u);  // 0016E221 push 0x16ACE0
    Push(c, 0x0u);  // 0016E226 push 0x00
    Push(c, 0x0u);  // 0016E228 push 0x00
    Push(c, 0x0u);  // 0016E22A push 0x00
    Push(c, 0x0u);  // 0016E22C push 0x00
    W32(c.eax, c.edi);  // 0016E22E mov [eax], edi
    CallAt(c, 0x0045B3B0, 0x0016E235);  // 0016E230 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 0016E235 add esp, 0x20
loc_0016E238:
    c.ecx = c.esp + 0x10u;  // 0016E238 lea ecx, [esp+0x10]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 0016E23C mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x0016E246);  // 0016E241 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 0016E246 lea ecx, [esp+0x40]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 0016E24A mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016E257);  // 0016E252 call 0x0011D640
    c.ecx = R32(c.esp + 0x28u);  // 0016E257 mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 0016E25B pop edi
    c.esi = Pop(c);  // 0016E25C pop esi
    W32(c.fs_base, c.ecx);  // 0016E25D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016E264 pop ebx
    c.esp = c.esp + 0x28u;  // 0016E265 add esp, 0x28
    return Ret(c);  // 0016E268 ret
}

// BroScr_ReplaceRiderAtTag (0016E270): (a vehicle, an AI, a tag) a vehicle's drone rider replaced by an AI: the rider with the tag found in the vehicle's list and the level's, the AI put at the tag's place and angles and seated (BroScr_VehicleGetPassengers), and the drone deleted and taken out of both lists
void BroScr_ReplaceRiderAtTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0016E270 push 0xFFFFFFFF
    Push(c, 0x36E991u);  // 0016E272 push 0x36E991
    c.eax = R32(c.fs_base);  // 0016E277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016E27D push eax
    W32(c.fs_base, c.esp);  // 0016E27E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 0016E285 sub esp, 0x34
    Push(c, c.ebx);  // 0016E288 push ebx
    Push(c, c.ebp);  // 0016E289 push ebp
    Push(c, c.esi);  // 0016E28A push esi
    Push(c, c.edi);  // 0016E28B push edi
    c.ebp = R32(0x922EC0u);  // 0016E28C mov ebp, [0x00922EC0]
    c.ebx = 0u;  // 0016E292 xor ebx, ebx
    c.edi = 0u;  // 0016E294 xor edi, edi
    W32(c.esp + 0x4Cu, c.ebx);  // 0016E296 mov [esp+0x4C], ebx
    W32(c.esp + 0x10u, c.edi);  // 0016E29A mov [esp+0x10], edi
    // 0016E29E mov edi, edi (filler)
loc_0016E2A0:
    c.eax = R32(c.esp + 0x54u);  // 0016E2A0 mov eax, [esp+0x54]
    Push(c, c.eax);  // 0016E2A4 push eax
    CallAt(c, 0x0011DB20, 0x0016E2AA);  // 0016E2A5 call 0x0011DB20
    c.esi = c.eax;  // 0016E2AA mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016E2AC add esp, 0x04
    if (c.esi == c.ebx) {  // 0016E2B1 jnz 0x0016E2B8
        c.esi = 0x922E94u;  // 0016E2B3 mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 0016E2B8 push 0xE2A39A33
    c.ecx = c.esi;  // 0016E2BD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016E2C4);  // 0016E2BF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016E2C6 jnz 0x0016E2F0
        W32(c.esp + 0x20u, c.ebx);  // 0016E2C8 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebx);  // 0016E2CC mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 0016E2D0 mov [esp+0x28], ebx
        c.ecx = c.esp + 0x20u;  // 0016E2D4 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0016E2D8 push ecx
        Push(c, 0xE2A39A33u);  // 0016E2D9 push 0xE2A39A33
        c.ecx = c.esi;  // 0016E2DE mov ecx, esi
        W8(c.esp + 0x54u, uint8_t(0x1u));  // 0016E2E0 mov byte ptr [esp+0x54], 0x01
        CallAt(c, 0x0045CC80, 0x0016E2EA);  // 0016E2E5 call 0x0045CC80
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0016E2EA mov byte ptr [esp+0x4C], bl
        // 0016E2EE mov edi, edi (filler)
    }
    c.eax = R32(c.eax);  // 0016E2F0 mov eax, [eax]
    c.eax = R32(c.eax + 0x8u);  // 0016E2F2 mov eax, [eax+0x08]
    c.edx = 0u;  // 0016E2F5 xor edx, edx
    SetLow8(c.edx, (int32_t(c.edi) < int32_t(c.eax)) ? 1u : 0u);  // 0016E2F9 setl dl
    c.eax = c.edx;  // 0016E2FC mov eax, edx
    if (c.eax == c.ebx) goto loc_0016E4A7;  // 0016E300 jz 0x0016E4A7
    c.ecx = R32(c.esp + 0x54u);  // 0016E306 mov ecx, [esp+0x54]
    c.eax = c.esp + 0x5Cu;  // 0016E30A lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0016E30E push eax
    Push(c, c.ecx);  // 0016E30F push ecx
    CallAt(c, 0x0011DB20, 0x0016E315);  // 0016E310 call 0x0011DB20
    c.esi = c.eax;  // 0016E315 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016E317 add esp, 0x04
    if (c.esi == c.ebx) {  // 0016E31C jnz 0x0016E323
        c.esi = 0x922E94u;  // 0016E31E mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 0016E323 push 0xE2A39A33
    c.ecx = c.esi;  // 0016E328 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016E32F);  // 0016E32A call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016E331 jnz 0x0016E360
        W32(c.esp + 0x18u, c.ebx);  // 0016E333 mov [esp+0x18], ebx
        W32(c.esp + 0x1Cu, c.ebx);  // 0016E337 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, c.ebx);  // 0016E33B mov [esp+0x20], ebx
        c.edx = c.esp + 0x18u;  // 0016E33F lea edx, [esp+0x18]
        Push(c, c.edx);  // 0016E343 push edx
        Push(c, 0xE2A39A33u);  // 0016E344 push 0xE2A39A33
        c.ecx = c.esi;  // 0016E349 mov ecx, esi
        W8(c.esp + 0x58u, uint8_t(0x2u));  // 0016E34B mov byte ptr [esp+0x58], 0x02
        CallAt(c, 0x0045CC80, 0x0016E355);  // 0016E350 call 0x0045CC80
        W8(c.esp + 0x50u, uint8_t((c.ebx & 0xFF)));  // 0016E355 mov byte ptr [esp+0x50], bl
        // 0016E359 lea esp, [esp] (filler)
    }
    c.esi = R32(c.eax);  // 0016E360 mov esi, [eax]
    if (c.edi < R32(c.esi + 0x8u)) {  // 0016E365 jnb 0x0016E36E
        c.eax = R32(c.esi);  // 0016E367 mov eax, [esi]
        c.eax = c.eax + c.edi * 4;  // 0016E369 lea eax, [eax+edi*4]
        goto loc_0016E382;  // 0016E36C jmp 0x0016E382
    }
    c.eax = c.edi + 0x1u;  // 0016E36E lea eax, [edi+0x01]
    c.ecx = c.eax + 0x3u;  // 0016E371 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0016E374 push ecx
    Push(c, c.eax);  // 0016E375 push eax
    c.ecx = c.esi;  // 0016E376 mov ecx, esi
    CallAt(c, 0x00015A90, 0x0016E37D);  // 0016E378 call 0x00015A90
    c.edx = R32(c.esi);  // 0016E37D mov edx, [esi]
    c.eax = c.edx + c.edi * 4;  // 0016E37F lea eax, [edx+edi*4]
loc_0016E382:
    c.eax = R32(c.eax);  // 0016E382 mov eax, [eax]
    Push(c, c.eax);  // 0016E384 push eax
    CallAt(c, 0x0011DB20, 0x0016E38A);  // 0016E385 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016E38A add esp, 0x04
    if (c.eax == c.ebx) {  // 0016E38F jnz 0x0016E396
        c.eax = 0x922E94u;  // 0016E391 mov eax, 0x922E94
    }
    Push(c, 0xD91E5C5Bu);  // 0016E396 push 0xD91E5C5B
    c.ecx = c.eax;  // 0016E39B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x0016E3A2);  // 0016E39D call 0x00458DA0
    Push(c, c.eax);  // 0016E3A2 push eax
    CallAt(c, 0x0011D820, 0x0016E3A8);  // 0016E3A3 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0016E3A8 add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0016E3AD jnz 0x0016E3B5
        c.edi = c.edi + 1u;  // 0016E3AF inc edi
        goto loc_0016E2A0;  // 0016E3B0 jmp 0x0016E2A0
    }
    c.ecx = R32(0x922EE0u);  // 0016E3B5 mov ecx, [0x00922EE0]
    c.eax = R32(c.ecx + 0x4F4u);  // 0016E3BB mov eax, [ecx+0x4F4]
    c.edx = 0u;  // 0016E3C1 xor edx, edx
    c.ebp = 0u;  // 0016E3C3 xor ebp, ebp
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0016E3C7 setnle dl
    W32(c.esp + 0x10u, c.edi);  // 0016E3CA mov [esp+0x10], edi
    c.eax = c.edx;  // 0016E3CE mov eax, edx
    if (c.eax == c.ebx) goto loc_0016E4AB;  // 0016E3D2 jz 0x0016E4AB
    goto loc_0016E3E0;  // 0016E3D8 jmp 0x0016E3E0
loc_0016E3DA:
    c.edi = R32(c.esp + 0x10u);  // 0016E3DA mov edi, [esp+0x10]
    // 0016E3DE mov edi, edi (filler)
loc_0016E3E0:
    c.eax = R32(c.esp + 0x54u);  // 0016E3E0 mov eax, [esp+0x54]
    Push(c, c.eax);  // 0016E3E4 push eax
    CallAt(c, 0x0011DB20, 0x0016E3EA);  // 0016E3E5 call 0x0011DB20
    c.esi = c.eax;  // 0016E3EA mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016E3EC add esp, 0x04
    if (c.esi == c.ebx) {  // 0016E3F1 jnz 0x0016E3F8
        c.esi = 0x922E94u;  // 0016E3F3 mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 0016E3F8 push 0xE2A39A33
    c.ecx = c.esi;  // 0016E3FD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016E404);  // 0016E3FF call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016E406 jnz 0x0016E430
        W32(c.esp + 0x20u, c.ebx);  // 0016E408 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebx);  // 0016E40C mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 0016E410 mov [esp+0x28], ebx
        c.ecx = c.esp + 0x20u;  // 0016E414 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0016E418 push ecx
        Push(c, 0xE2A39A33u);  // 0016E419 push 0xE2A39A33
        c.ecx = c.esi;  // 0016E41E mov ecx, esi
        W8(c.esp + 0x54u, uint8_t(0x3u));  // 0016E420 mov byte ptr [esp+0x54], 0x03
        CallAt(c, 0x0045CC80, 0x0016E42A);  // 0016E425 call 0x0045CC80
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0016E42A mov byte ptr [esp+0x4C], bl
        // 0016E42E mov edi, edi (filler)
    }
    c.esi = R32(c.eax);  // 0016E430 mov esi, [eax]
    if (c.edi >= R32(c.esi + 0x8u)) {  // 0016E435 jb 0x0016E446
        c.edx = c.edi + 0x4u;  // 0016E437 lea edx, [edi+0x04]
        Push(c, c.edx);  // 0016E43A push edx
        c.eax = c.edi + 0x1u;  // 0016E43B lea eax, [edi+0x01]
        Push(c, c.eax);  // 0016E43E push eax
        c.ecx = c.esi;  // 0016E43F mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016E446);  // 0016E441 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0016E446 mov esi, [esi]
    c.eax = c.edi * 4;  // 0016E448 lea eax, [edi*4]
    c.edi = R32(0x922EE0u);  // 0016E44F mov edi, [0x00922EE0]
    c.edi = c.edi + 0x4ECu;  // 0016E455 add edi, 0x4EC
    c.esi = c.esi + c.eax;  // 0016E45B add esi, eax
    if (c.ebp < R32(c.edi + 0x8u)) {  // 0016E460 jnb 0x0016E469
        c.ecx = R32(c.edi);  // 0016E462 mov ecx, [edi]
        c.eax = c.ecx + c.ebp * 4;  // 0016E464 lea eax, [ecx+ebp*4]
        goto loc_0016E47D;  // 0016E467 jmp 0x0016E47D
    }
    c.eax = c.ebp + 0x1u;  // 0016E469 lea eax, [ebp+0x01]
    c.edx = c.eax + 0x3u;  // 0016E46C lea edx, [eax+0x03]
    Push(c, c.edx);  // 0016E46F push edx
    Push(c, c.eax);  // 0016E470 push eax
    c.ecx = c.edi;  // 0016E471 mov ecx, edi
    CallAt(c, 0x00015A90, 0x0016E478);  // 0016E473 call 0x00015A90
    c.eax = R32(c.edi);  // 0016E478 mov eax, [edi]
    c.eax = c.eax + c.ebp * 4;  // 0016E47A lea eax, [eax+ebp*4]
loc_0016E47D:
    c.eax = R32(c.eax);  // 0016E47D mov eax, [eax]
    if (c.eax != R32(c.esi)) {  // 0016E481 jz 0x0016E4A1
        c.ecx = R32(0x922EE0u);  // 0016E483 mov ecx, [0x00922EE0]
        c.eax = R32(c.ecx + 0x4F4u);  // 0016E489 mov eax, [ecx+0x4F4]
        c.edx = 0u;  // 0016E48F xor edx, edx
        c.ebp = c.ebp + 1u;  // 0016E491 inc ebp
        SetLow8(c.edx, (int32_t(c.ebp) < int32_t(c.eax)) ? 1u : 0u);  // 0016E494 setl dl
        c.eax = c.edx;  // 0016E497 mov eax, edx
        if (c.eax != c.ebx) goto loc_0016E3DA;  // 0016E49B jnz 0x0016E3DA
    }
    c.edi = R32(c.esp + 0x10u);  // 0016E4A1 mov edi, [esp+0x10]
    goto loc_0016E4AB;  // 0016E4A5 jmp 0x0016E4AB
loc_0016E4A7:
    W32(c.esp + 0x10u, c.edi);  // 0016E4A7 mov [esp+0x10], edi
loc_0016E4AB:
    c.eax = R32(c.esp + 0x54u);  // 0016E4AB mov eax, [esp+0x54]
    Push(c, c.eax);  // 0016E4AF push eax
    CallAt(c, 0x0011DB20, 0x0016E4B5);  // 0016E4B0 call 0x0011DB20
    c.esi = c.eax;  // 0016E4B5 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016E4B7 add esp, 0x04
    if (c.esi == c.ebx) {  // 0016E4BC jnz 0x0016E4C3
        c.esi = 0x922E94u;  // 0016E4BE mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 0016E4C3 push 0xE2A39A33
    c.ecx = c.esi;  // 0016E4C8 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016E4CF);  // 0016E4CA call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016E4D1 jnz 0x0016E500
        W32(c.esp + 0x20u, c.ebx);  // 0016E4D3 mov [esp+0x20], ebx
        W32(c.esp + 0x24u, c.ebx);  // 0016E4D7 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 0016E4DB mov [esp+0x28], ebx
        c.ecx = c.esp + 0x20u;  // 0016E4DF lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0016E4E3 push ecx
        Push(c, 0xE2A39A33u);  // 0016E4E4 push 0xE2A39A33
        c.ecx = c.esi;  // 0016E4E9 mov ecx, esi
        W8(c.esp + 0x54u, uint8_t(0x4u));  // 0016E4EB mov byte ptr [esp+0x54], 0x04
        CallAt(c, 0x0045CC80, 0x0016E4F5);  // 0016E4F0 call 0x0045CC80
        W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0016E4F5 mov byte ptr [esp+0x4C], bl
        // 0016E4F9 lea esp, [esp] (filler)
    }
    c.eax = R32(c.eax);  // 0016E500 mov eax, [eax]
    if (c.edi == R32(c.eax + 0x8u)) {  // 0016E505 jnz 0x0016E513
        c.edx = R32(0x922EBCu);  // 0016E507 mov edx, [0x00922EBC]
        W32(c.esp + 0x10u, c.edx);  // 0016E50D mov [esp+0x10], edx
        c.edi = c.edx;  // 0016E511 mov edi, edx
    }
    LoadSS(c, 0, R32(0x922EB8u));  // 0016E513 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x54u);  // 0016E51B mov esi, [esp+0x54]
    c.eax = c.esp + 0x5Cu;  // 0016E51F lea eax, [esp+0x5C]
    Push(c, c.eax);  // 0016E523 push eax
    c.ecx = c.esp + 0x18u;  // 0016E524 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0016E528 push ecx
    Push(c, c.esi);  // 0016E529 push esi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0016E52A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0016E530 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016E536 movss [esp+0x28], xmm0
    CallAt(c, R32(0x922620u), 0x0016E542);  // 0016E53C call [0x00922620]
    c.edx = R32(c.esp + 0x20u);  // 0016E542 mov edx, [esp+0x20]
    c.eax = R32(c.esp + 0x24u);  // 0016E546 mov eax, [esp+0x24]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016E54A movss xmm0, dword ptr [0x00922EB8]
    c.ecx = R32(c.esp + 0x28u);  // 0016E552 mov ecx, [esp+0x28]
    W32(c.esp + 0x38u, c.edx);  // 0016E556 mov [esp+0x38], edx
    c.edx = c.esp + 0x68u;  // 0016E55A lea edx, [esp+0x68]
    W32(c.esp + 0x3Cu, c.eax);  // 0016E55E mov [esp+0x3C], eax
    Push(c, c.edx);  // 0016E562 push edx
    c.eax = c.esp + 0x30u;  // 0016E563 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0016E567 push eax
    Push(c, c.esi);  // 0016E568 push esi
    W32(c.esp + 0x4Cu, c.ecx);  // 0016E569 mov [esp+0x4C], ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0016E56D movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0016E573 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0016E579 movss [esp+0x40], xmm0
    CallAt(c, R32(0x92261Cu), 0x0016E585);  // 0016E57F call [0x0092261C]
    c.ecx = R32(c.esp + 0x38u);  // 0016E585 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x3Cu);  // 0016E589 mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0016E58D mov eax, [esp+0x40]
    c.esi = R32(c.esp + 0x70u);  // 0016E591 mov esi, [esp+0x70]
    W32(c.esp + 0x50u, c.ecx);  // 0016E595 mov [esp+0x50], ecx
    Push(c, 0x1u);  // 0016E599 push 0x01
    c.ecx = c.esp + 0x48u;  // 0016E59B lea ecx, [esp+0x48]
    W32(c.esp + 0x58u, c.edx);  // 0016E59F mov [esp+0x58], edx
    Push(c, c.ecx);  // 0016E5A3 push ecx
    c.edx = c.esp + 0x58u;  // 0016E5A4 lea edx, [esp+0x58]
    Push(c, c.edx);  // 0016E5A8 push edx
    Push(c, c.esi);  // 0016E5A9 push esi
    W32(c.esp + 0x68u, c.eax);  // 0016E5AA mov [esp+0x68], eax
    CallAt(c, R32(0x9226F8u), 0x0016E5B4);  // 0016E5AE call [0x009226F8]
    c.eax = R32(c.esp + 0x88u);  // 0016E5B4 mov eax, [esp+0x88]
    c.esp = c.esp + 0x28u;  // 0016E5BB add esp, 0x28
    Push(c, c.eax);  // 0016E5BE push eax
    Push(c, c.ecx);  // 0016E5BF push ecx
    c.edx = c.esp + 0x64u;  // 0016E5C0 lea edx, [esp+0x64]
    c.ecx = c.esp;  // 0016E5C4 mov ecx, esp
    W32(c.esp + 0x60u, c.esp);  // 0016E5C6 mov [esp+0x60], esp
    Push(c, c.edx);  // 0016E5CA push edx
    CallAt(c, 0x0011D5E0, 0x0016E5D0);  // 0016E5CB call 0x0011D5E0
    Push(c, c.ecx);  // 0016E5D0 push ecx
    c.eax = c.esp;  // 0016E5D1 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 0016E5D3 mov [esp+0x64], esp
    Push(c, c.ecx);  // 0016E5D7 push ecx
    c.ecx = R32(c.esp + 0x64u);  // 0016E5D8 mov ecx, [esp+0x64]
    W32(c.eax, c.esi);  // 0016E5DC mov [eax], esi
    c.eax = c.esp;  // 0016E5DE mov eax, esp
    W32(c.esp + 0x68u, c.esp);  // 0016E5E0 mov [esp+0x68], esp
    W32(c.eax, c.ecx);  // 0016E5E4 mov [eax], ecx
    CallAt(c, 0x0016C7C0, 0x0016E5EB);  // 0016E5E6 call 0x0016C7C0
    Push(c, c.esi);  // 0016E5EB push esi
    CallAt(c, R32(0x922564u), 0x0016E5F2);  // 0016E5EC call [0x00922564]
    Push(c, c.ebx);  // 0016E5F2 push ebx
    CallAt(c, 0x0011E540, 0x0016E5F8);  // 0016E5F3 call 0x0011E540
    c.eax = R32(0x922EC0u);  // 0016E5F8 mov eax, [0x00922EC0]
    c.esp = c.esp + 0x18u;  // 0016E5FD add esp, 0x18
    if (c.ebp == c.eax) goto loc_0016E68E;  // 0016E602 jz 0x0016E68E
    c.eax = R32(0x922EE0u);  // 0016E608 mov eax, [0x00922EE0]
    if (c.ebp == R32(c.eax + 0x4F4u)) goto loc_0016E68E;  // 0016E613 jz 0x0016E68E
    c.esi = c.eax + 0x4ECu;  // 0016E615 lea esi, [eax+0x4EC]
    if (c.ebp >= R32(c.esi + 0x8u)) {  // 0016E61E jb 0x0016E62F
        c.eax = c.ebp + 0x4u;  // 0016E620 lea eax, [ebp+0x04]
        Push(c, c.eax);  // 0016E623 push eax
        c.ecx = c.ebp + 0x1u;  // 0016E624 lea ecx, [ebp+0x01]
        Push(c, c.ecx);  // 0016E627 push ecx
        c.ecx = c.esi;  // 0016E628 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016E62F);  // 0016E62A call 0x00015A90
    }
    c.edx = R32(c.esi);  // 0016E62F mov edx, [esi]
    c.eax = c.edx + c.ebp * 4;  // 0016E631 lea eax, [edx+ebp*4]
    c.eax = R32(c.eax);  // 0016E634 mov eax, [eax]
    Push(c, c.eax);  // 0016E636 push eax
    CallAt(c, R32(0x922540u), 0x0016E63D);  // 0016E637 call [0x00922540]
    c.eax = R32(0x922EE0u);  // 0016E63D mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x4F4u);  // 0016E642 mov ecx, [eax+0x4F4]
    c.esi = c.eax + 0x4F4u;  // 0016E648 lea esi, [eax+0x4F4]
    c.esp = c.esp + 0x4u;  // 0016E64E add esp, 0x04
    ua = c.ebp; ub = c.ecx;
    c.edx = c.ebp;  // 0016E653 mov edx, ebp
    if (ua >= ub) goto loc_0016E68E;  // 0016E655 jnb 0x0016E68E
    c.eax = R32(c.eax + 0x4ECu);  // 0016E657 mov eax, [eax+0x4EC]
    c.ecx = c.eax + c.ecx * 4;  // 0016E65D lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_0016E68E;  // 0016E662 jz 0x0016E68E
loc_0016E664:
    if (c.edx != c.ebx) {  // 0016E666 jz 0x0016E672
        c.eax = c.eax + 0x4u;  // 0016E668 add eax, 0x04
        c.edx = c.edx - 1u;  // 0016E66B dec edx
        if (c.eax != c.ecx) goto loc_0016E664;  // 0016E66E jnz 0x0016E664
        goto loc_0016E68E;  // 0016E670 jmp 0x0016E68E
    }
    if (c.eax == c.ecx) goto loc_0016E68E;  // 0016E674 jz 0x0016E68E
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0016E676 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_0016E68C;  // 0016E67B jz 0x0016E68C
    // 0016E67D lea ecx, [ecx] (filler)
loc_0016E680:
    c.edx = R32(c.eax + 0x4u);  // 0016E680 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 0016E683 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0016E685 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0016E680;  // 0016E68A jnz 0x0016E680
loc_0016E68C:
    W32(c.esi, R32(c.esi) - 1u);  // 0016E68C dec [esi]
loc_0016E68E:
    if (c.edi == R32(0x922EC0u)) goto loc_0016E72F;  // 0016E694 jz 0x0016E72F
    if (c.edi == c.ebx) goto loc_0016E72F;  // 0016E69C jz 0x0016E72F
    c.eax = R32(c.esp + 0x54u);  // 0016E6A2 mov eax, [esp+0x54]
    Push(c, c.eax);  // 0016E6A6 push eax
    CallAt(c, 0x0011DB20, 0x0016E6AC);  // 0016E6A7 call 0x0011DB20
    c.esi = c.eax;  // 0016E6AC mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016E6AE add esp, 0x04
    if (c.esi == c.ebx) {  // 0016E6B3 jnz 0x0016E6BA
        c.esi = 0x922E94u;  // 0016E6B5 mov esi, 0x922E94
    }
    Push(c, 0xE2A39A33u);  // 0016E6BA push 0xE2A39A33
    c.ecx = c.esi;  // 0016E6BF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016E6C6);  // 0016E6C1 call 0x0011DB70
    if (c.eax == c.ebx) {  // 0016E6C8 jnz 0x0016E6F0
        W32(c.esp + 0x38u, c.ebx);  // 0016E6CA mov [esp+0x38], ebx
        W32(c.esp + 0x3Cu, c.ebx);  // 0016E6CE mov [esp+0x3C], ebx
        W32(c.esp + 0x40u, c.ebx);  // 0016E6D2 mov [esp+0x40], ebx
        c.ecx = c.esp + 0x38u;  // 0016E6D6 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0016E6DA push ecx
        Push(c, 0xE2A39A33u);  // 0016E6DB push 0xE2A39A33
        c.ecx = c.esi;  // 0016E6E0 mov ecx, esi
        W8(c.esp + 0x54u, uint8_t(0x5u));  // 0016E6E2 mov byte ptr [esp+0x54], 0x05
        CallAt(c, 0x0045CC80, 0x0016E6EC);  // 0016E6E7 call 0x0045CC80
        // 0016E6EC lea esp, [esp] (filler)
    }
    c.esi = R32(c.eax);  // 0016E6F0 mov esi, [eax]
    c.ecx = R32(c.esi + 0x8u);  // 0016E6F2 mov ecx, [esi+0x08]
    ua = c.edi; ub = c.ecx;
    c.edx = c.edi;  // 0016E6F7 mov edx, edi
    if (ua >= ub) goto loc_0016E72F;  // 0016E6F9 jnb 0x0016E72F
    c.eax = R32(c.esi);  // 0016E6FB mov eax, [esi]
    c.ecx = c.eax + c.ecx * 4;  // 0016E6FD lea ecx, [eax+ecx*4]
    if (c.eax == c.ecx) goto loc_0016E72F;  // 0016E702 jz 0x0016E72F
loc_0016E704:
    if (c.edx != c.ebx) {  // 0016E706 jz 0x0016E712
        c.eax = c.eax + 0x4u;  // 0016E708 add eax, 0x04
        c.edx = c.edx - 1u;  // 0016E70B dec edx
        if (c.eax != c.ecx) goto loc_0016E704;  // 0016E70E jnz 0x0016E704
        goto loc_0016E72F;  // 0016E710 jmp 0x0016E72F
    }
    if (c.eax == c.ecx) goto loc_0016E72F;  // 0016E714 jz 0x0016E72F
    c.ecx = c.ecx + 0xFFFFFFFCu;  // 0016E716 add ecx, 0xFFFFFFFC
    if (c.eax == c.ecx) goto loc_0016E72C;  // 0016E71B jz 0x0016E72C
    // 0016E71D lea ecx, [ecx] (filler)
loc_0016E720:
    c.edx = R32(c.eax + 0x4u);  // 0016E720 mov edx, [eax+0x04]
    W32(c.eax, c.edx);  // 0016E723 mov [eax], edx
    c.eax = c.eax + 0x4u;  // 0016E725 add eax, 0x04
    if (c.eax != c.ecx) goto loc_0016E720;  // 0016E72A jnz 0x0016E720
loc_0016E72C:
    W32(c.esi + 0x8u, R32(c.esi + 0x8u) - 1u);  // 0016E72C dec [esi+0x08]
loc_0016E72F:
    c.ecx = c.esp + 0x5Cu;  // 0016E72F lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 0016E733 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016E740);  // 0016E73B call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 0016E740 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 0016E744 pop edi
    c.esi = Pop(c);  // 0016E745 pop esi
    c.ebp = Pop(c);  // 0016E746 pop ebp
    W32(c.fs_base, c.ecx);  // 0016E747 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016E74E pop ebx
    c.esp = c.esp + 0x40u;  // 0016E74F add esp, 0x40
    return Ret(c);  // 0016E752 ret
}

// BroScr_MortarThink (0016E760): (a mortar's entity, its settings) one mortar's shell: its settings taken from the level's tables or the defaults, its place or its target's, its effect played (script_fxid; "No FX!" when it has none), "Boom!" drawn there with debug_mortars, the damage, the sound and the shaken view, its exploder set off, and the entity deleted when it is used once only
void BroScr_MortarThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, 0xFFFFFFFFu);  // 0016E760 push 0xFFFFFFFF
    Push(c, 0x36E9D3u);  // 0016E762 push 0x36E9D3
    c.eax = R32(c.fs_base);  // 0016E767 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016E76D push eax
    W32(c.fs_base, c.esp);  // 0016E76E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x5Cu;  // 0016E775 sub esp, 0x5C
    c.edx = R32(0x922EE0u);  // 0016E778 mov edx, [0x00922EE0]
    c.ecx = R32(c.edx + 0x29Cu);  // 0016E77E mov ecx, [edx+0x29C]
    LoadSS(c, 0, R32(0x922EACu));  // 0016E784 movss xmm0, dword ptr [0x00922EAC]
    Push(c, c.ebx);  // 0016E78C push ebx
    W32(c.esp + 0x8u, c.ecx);  // 0016E78D mov [esp+0x08], ecx
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 0016E791 movss xmm1, dword ptr [esp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    Push(c, c.ebp);  // 0016E79A push ebp
    SetHigh8(c.eax, LahfOf(fa, fb));  // 0016E79B lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    Push(c, c.esi);  // 0016E79F push esi
    Push(c, c.edi);  // 0016E7A0 push edi
    if (EvenParity(ua & ub)) {  // 0016E7A1 jnp 0x0016E7AF
        W32(c.esp + 0x8Cu, c.ecx);  // 0016E7A3 mov [esp+0x8C], ecx
        goto loc_0016E836;  // 0016E7AA jmp 0x0016E836
    }
    c.eax = R32(c.esp + 0x8Cu);  // 0016E7AF mov eax, [esp+0x8C]
    W32(c.esp + 0x14u, c.eax);  // 0016E7B6 mov [esp+0x14], eax
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0016E7BA movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016E7C3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016E836;  // 0016E7C7 jp 0x0016E836
    c.ecx = c.esp + 0x98u;  // 0016E7C9 lea ecx, [esp+0x98]
    Push(c, c.ecx);  // 0016E7D0 push ecx
    c.ecx = c.edx + 0x3E0u;  // 0016E7D1 lea ecx, [edx+0x3E0]
    CallAt(c, 0x004B2AC0, 0x0016E7DC);  // 0016E7D7 call 0x004B2AC0
    c.edx = R32(c.eax);  // 0016E7DC mov edx, [eax]
    LoadSS(c, 0, R32(0x922EACu));  // 0016E7DE movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x18u, c.edx);  // 0016E7E6 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0016E7EA movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016E7F3 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016E7F7 jnp 0x0016E825
        c.ecx = R32(0x922EE0u);  // 0016E7F9 mov ecx, [0x00922EE0]
        c.eax = c.esp + 0x98u;  // 0016E7FF lea eax, [esp+0x98]
        Push(c, c.eax);  // 0016E806 push eax
        c.ecx = c.ecx + 0x3E0u;  // 0016E807 add ecx, 0x3E0
        CallAt(c, 0x004B2AC0, 0x0016E812);  // 0016E80D call 0x004B2AC0
        c.ecx = R32(c.eax);  // 0016E812 mov ecx, [eax]
        LoadSS(c, 0, R32(0x922EACu));  // 0016E814 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x8Cu, c.ecx);  // 0016E81C mov [esp+0x8C], ecx
        goto loc_0016E836;  // 0016E823 jmp 0x0016E836
    }
    LoadSS(c, 1, R32(0x83F034u));  // 0016E825 movss xmm1, dword ptr [0x0083F034]
    W32(c.esp + 0x8Cu, c.xmm[1].u[0]);  // 0016E82D movss [esp+0x8C], xmm1
loc_0016E836:
    c.edx = R32(c.esp + 0x90u);  // 0016E836 mov edx, [esp+0x90]
    W32(c.esp + 0x18u, c.edx);  // 0016E83D mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0016E841 movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016E84A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016E8C3;  // 0016E84E jp 0x0016E8C3
    c.ecx = R32(0x922EE0u);  // 0016E850 mov ecx, [0x00922EE0]
    c.eax = c.esp + 0x98u;  // 0016E856 lea eax, [esp+0x98]
    Push(c, c.eax);  // 0016E85D push eax
    c.ecx = c.ecx + 0x554u;  // 0016E85E add ecx, 0x554
    CallAt(c, 0x004B2AC0, 0x0016E869);  // 0016E864 call 0x004B2AC0
    c.ecx = R32(c.eax);  // 0016E869 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EACu));  // 0016E86B movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x18u, c.ecx);  // 0016E873 mov [esp+0x18], ecx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0016E877 movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016E880 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016E884 jnp 0x0016E8B2
        c.ecx = R32(0x922EE0u);  // 0016E886 mov ecx, [0x00922EE0]
        c.edx = c.esp + 0x98u;  // 0016E88C lea edx, [esp+0x98]
        Push(c, c.edx);  // 0016E893 push edx
        c.ecx = c.ecx + 0x554u;  // 0016E894 add ecx, 0x554
        CallAt(c, 0x004B2AC0, 0x0016E89F);  // 0016E89A call 0x004B2AC0
        c.eax = R32(c.eax);  // 0016E89F mov eax, [eax]
        LoadSS(c, 0, R32(0x922EACu));  // 0016E8A1 movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x90u, c.eax);  // 0016E8A9 mov [esp+0x90], eax
        goto loc_0016E8C3;  // 0016E8B0 jmp 0x0016E8C3
    }
    LoadSS(c, 1, R32(0x83EBA8u));  // 0016E8B2 movss xmm1, dword ptr [0x0083EBA8]
    W32(c.esp + 0x90u, c.xmm[1].u[0]);  // 0016E8BA movss [esp+0x90], xmm1
loc_0016E8C3:
    c.ecx = R32(c.esp + 0x94u);  // 0016E8C3 mov ecx, [esp+0x94]
    W32(c.esp + 0x18u, c.ecx);  // 0016E8CA mov [esp+0x18], ecx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 0016E8CE movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016E8D7 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016E944;  // 0016E8DB jp 0x0016E944
    c.ecx = R32(0x922EE0u);  // 0016E8DD mov ecx, [0x00922EE0]
    c.edx = c.esp + 0x98u;  // 0016E8E3 lea edx, [esp+0x98]
    Push(c, c.edx);  // 0016E8EA push edx
    c.ecx = c.ecx + 0x51Cu;  // 0016E8EB add ecx, 0x51C
    CallAt(c, 0x004B2AC0, 0x0016E8F6);  // 0016E8F1 call 0x004B2AC0
    c.eax = R32(c.eax);  // 0016E8F6 mov eax, [eax]
    W32(c.esp + 0x18u, c.eax);  // 0016E8F8 mov [esp+0x18], eax
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 0016E8FC movss xmm0, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016E909 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016E90D jnp 0x0016E933
        c.ecx = c.esp + 0x98u;  // 0016E90F lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 0016E916 push ecx
        c.ecx = R32(0x922EE0u);  // 0016E917 mov ecx, [0x00922EE0]
        c.ecx = c.ecx + 0x51Cu;  // 0016E91D add ecx, 0x51C
        CallAt(c, 0x004B2AC0, 0x0016E928);  // 0016E923 call 0x004B2AC0
        c.edx = R32(c.eax);  // 0016E928 mov edx, [eax]
        W32(c.esp + 0x94u, c.edx);  // 0016E92A mov [esp+0x94], edx
        goto loc_0016E944;  // 0016E931 jmp 0x0016E944
    }
    LoadSS(c, 0, R32(0x81DDD0u));  // 0016E933 movss xmm0, dword ptr [0x0081DDD0]
    W32(c.esp + 0x94u, c.xmm[0].u[0]);  // 0016E93B movss [esp+0x94], xmm0
loc_0016E944:
    c.ebp = 0u;  // 0016E944 xor ebp, ebp
    Push(c, c.ebp);  // 0016E946 push ebp
    c.ecx = c.esp + 0x18u;  // 0016E947 lea ecx, [esp+0x18]
    c.esi = 0u;  // 0016E94B xor esi, esi
    CallAt(c, 0x0011D5D0, 0x0016E952);  // 0016E94D call 0x0011D5D0
    c.eax = c.esp + 0x18u;  // 0016E952 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0016E956 push eax
    c.ecx = c.esp + 0x80u;  // 0016E957 lea ecx, [esp+0x80]
    W32(c.esp + 0x78u, c.ebp);  // 0016E95E mov [esp+0x78], ebp
    CallAt(c, 0x00119E50, 0x0016E967);  // 0016E962 call 0x00119E50
    ua = R32(c.eax); ub = c.ebp;
    c.ecx = c.esp + 0x18u;  // 0016E969 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0016E96D setnz bl
    CallAt(c, 0x0011D640, 0x0016E975);  // 0016E970 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 0016E977 jz 0x0016E9B4
        c.ecx = c.esp + 0x18u;  // 0016E979 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 0016E97D push ecx
        c.ecx = c.esp + 0x80u;  // 0016E97E lea ecx, [esp+0x80]
        CallAt(c, 0x00119E50, 0x0016E98A);  // 0016E985 call 0x00119E50
        Push(c, c.ebp);  // 0016E98A push ebp
        Push(c, c.ebp);  // 0016E98B push ebp
        Push(c, c.ebp);  // 0016E98C push ebp
        Push(c, 0xD786B4Cu);  // 0016E98D push 0xD786B4C
        Push(c, c.eax);  // 0016E992 push eax
        W8(c.esp + 0x88u, uint8_t(0x1u));  // 0016E993 mov byte ptr [esp+0x88], 0x01
        CallAt(c, R32(0x9221C4u), 0x0016E9A1);  // 0016E99B call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0016E9A1 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 0016E9A4 lea ecx, [esp+0x18]
        c.esi = c.eax;  // 0016E9A8 mov esi, eax
        W8(c.esp + 0x74u, uint8_t(0x0u));  // 0016E9AA mov byte ptr [esp+0x74], 0x00
        CallAt(c, 0x0011D640, 0x0016E9B4);  // 0016E9AF call 0x0011D640
    }
    c.edi = R32(c.esp + 0x7Cu);  // 0016E9B4 mov edi, [esp+0x7C]
    Push(c, c.ecx);  // 0016E9B8 push ecx
    c.eax = c.esp;  // 0016E9B9 mov eax, esp
    c.edx = c.esp + 0x17u;  // 0016E9BB lea edx, [esp+0x17]
    W32(c.esp + 0x20u, c.esp);  // 0016E9BF mov [esp+0x20], esp
    Push(c, c.edx);  // 0016E9C3 push edx
    W32(c.eax, c.edi);  // 0016E9C4 mov [eax], edi
    CallAt(c, 0x001917A0, 0x0016E9CB);  // 0016E9C6 call 0x001917A0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0016E9CB mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0016E9CD add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 0016E9D2 jz 0x0016E9E7
        Push(c, c.ecx);  // 0016E9D4 push ecx
        c.eax = c.esp;  // 0016E9D5 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 0016E9D7 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 0016E9DB mov [eax], edi
        CallAt(c, 0x00191770, 0x0016E9E2);  // 0016E9DD call 0x00191770
        c.esp = c.esp + 0x4u;  // 0016E9E2 add esp, 0x04
        goto loc_0016EA25;  // 0016E9E5 jmp 0x0016EA25
    }
    c.eax = R32(c.esp + 0x98u);  // 0016E9E7 mov eax, [esp+0x98]
    if (c.eax != R32(0x922EB4u)) {  // 0016E9F4 jz 0x0016EA11
        c.ecx = c.esp + 0x98u;  // 0016E9F6 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 0016E9FD push ecx
        c.ecx = R32(0x922EE0u);  // 0016E9FE mov ecx, [0x00922EE0]
        c.ecx = c.ecx + 0x488u;  // 0016EA04 add ecx, 0x488
        CallAt(c, 0x00461120, 0x0016EA0F);  // 0016EA0A call 0x00461120
        goto loc_0016EA25;  // 0016EA0F jmp 0x0016EA25
    }
    c.eax = R32(0x922EE0u);  // 0016EA11 mov eax, [0x00922EE0]
    c.ecx = R32(c.eax + 0x6E8u);  // 0016EA16 mov ecx, [eax+0x6E8]
    c.eax = c.eax + 0x6E8u;  // 0016EA1C add eax, 0x6E8
    if (c.ecx == c.ebp) goto loc_0016EA2F;  // 0016EA23 jz 0x0016EA2F
loc_0016EA25:
    c.ecx = c.esp + 0x14u;  // 0016EA25 lea ecx, [esp+0x14]
    Push(c, c.eax);  // 0016EA29 push eax
    CallAt(c, 0x0011D600, 0x0016EA2F);  // 0016EA2A call 0x0011D600
loc_0016EA2F:
    if (R32(c.esp + 0x14u) == c.ebp) goto loc_0016ED00;  // 0016EA33 jz 0x0016ED00
    Push(c, c.esi);  // 0016EA39 push esi
    CallAt(c, R32(0x922214u), 0x0016EA40);  // 0016EA3A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016EA40 add esp, 0x04
    if (c.eax == 0) goto loc_0016EC12;  // 0016EA45 jz 0x0016EC12
    c.edx = c.esp + 0x54u;  // 0016EA4B lea edx, [esp+0x54]
    Push(c, c.edi);  // 0016EA4F push edi
    Push(c, c.edx);  // 0016EA50 push edx
    CallAt(c, R32(0x922B20u), 0x0016EA57);  // 0016EA51 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0016EA57 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0016EA59 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0016EA5C mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 0016EA5F mov [esp+0x38], ecx
    c.ecx = c.esp + 0x68u;  // 0016EA63 lea ecx, [esp+0x68]
    Push(c, c.esi);  // 0016EA67 push esi
    Push(c, c.ecx);  // 0016EA68 push ecx
    W32(c.esp + 0x44u, c.edx);  // 0016EA69 mov [esp+0x44], edx
    W32(c.esp + 0x48u, c.eax);  // 0016EA6D mov [esp+0x48], eax
    CallAt(c, R32(0x922B20u), 0x0016EA77);  // 0016EA71 call [0x00922B20]
    c.edx = R32(c.eax);  // 0016EA77 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0016EA79 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0016EA7C mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0016EA80 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 0016EA83 movss xmm2, dword ptr [esp+0x34]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x40u);  // 0016EA89 subss xmm2, [esp+0x40]
    W32(c.esp + 0x38u, c.ecx);  // 0016EA8F mov [esp+0x38], ecx
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0016EA93 movss xmm1, dword ptr [esp+0x38]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x44u);  // 0016EA99 subss xmm1, [esp+0x44]
    W32(c.esp + 0x3Cu, c.edx);  // 0016EA9F mov [esp+0x3C], edx
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0016EAA3 movss xmm0, dword ptr [esp+0x3C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 0016EAA9 subss xmm0, [esp+0x48]
    c.eax = c.esp + 0x4Cu;  // 0016EAAF lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0016EAB3 push eax
    c.ecx = c.esp + 0x38u;  // 0016EAB4 lea ecx, [esp+0x38]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0016EAB8 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0016EABE movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 0016EAC6 push ecx
    W32(c.esp + 0x54u, c.xmm[2].u[0]);  // 0016EAC7 movss [esp+0x54], xmm2
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0016EACD movss [esp+0x58], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0016EAD3 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0016EAD9 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0016EADF movss [esp+0x44], xmm0
    CallAt(c, R32(0x922284u), 0x0016EAEB);  // 0016EAE5 call [0x00922284]
    c.edx = R32(c.esp + 0x3Cu);  // 0016EAEB mov edx, [esp+0x3C]
    c.eax = R32(c.esp + 0x40u);  // 0016EAEF mov eax, [esp+0x40]
    c.ecx = R32(c.esp + 0x44u);  // 0016EAF3 mov ecx, [esp+0x44]
    LoadSS(c, 0, R32(0x922EB8u));  // 0016EAF7 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x60u, c.edx);  // 0016EAFF mov [esp+0x60], edx
    c.edx = c.esp + 0x60u;  // 0016EB03 lea edx, [esp+0x60]
    W32(c.esp + 0x64u, c.eax);  // 0016EB07 mov [esp+0x64], eax
    Push(c, c.edx);  // 0016EB0B push edx
    c.eax = c.esp + 0x40u;  // 0016EB0C lea eax, [esp+0x40]
    Push(c, c.eax);  // 0016EB10 push eax
    W32(c.esp + 0x70u, c.ecx);  // 0016EB11 mov [esp+0x70], ecx
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0016EB15 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0016EB1B movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0016EB21 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922290u), 0x0016EB2D);  // 0016EB27 call [0x00922290]
    c.ecx = c.esp + 0x38u;  // 0016EB2D lea ecx, [esp+0x38]
    Push(c, 0x818B94u);  // 0016EB31 push 0x818B94
    Push(c, c.ecx);  // 0016EB36 push ecx
    CallAt(c, 0x0011A6B0, 0x0016EB3C);  // 0016EB37 call 0x0011A6B0
    Push(c, 0x1u);  // 0016EB3C push 0x01
    Push(c, c.eax);  // 0016EB3E push eax
    W8(c.esp + 0xA4u, uint8_t(0x2u));  // 0016EB3F mov byte ptr [esp+0xA4], 0x02
    CallAt(c, 0x00119A20, 0x0016EB4C);  // 0016EB47 call 0x00119A20
    c.esp = c.esp + 0x30u;  // 0016EB4C add esp, 0x30
    c.ecx = c.esp + 0x18u;  // 0016EB4F lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0016EB53 mov bl, al
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0016EB55 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0016EB5F);  // 0016EB5A call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0016EBDF;  // 0016EB61 jz 0x0016EBDF
    c.esi = R32(0x922EE0u);  // 0016EB63 mov esi, [0x00922EE0]
    if (c.esi != c.ebp) {  // 0016EB6B jz 0x0016EB72
        c.esi = c.esi + 0x4u;  // 0016EB6D add esi, 0x04
        goto loc_0016EB74;  // 0016EB70 jmp 0x0016EB74
    }
    c.esi = 0u;  // 0016EB72 xor esi, esi
loc_0016EB74:
    Push(c, 0x818B8Cu);  // 0016EB74 push 0x818B8C
    c.ecx = c.esp + 0x1Cu;  // 0016EB79 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0016EB82);  // 0016EB7D call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0016EB82 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x3Cu;  // 0016EB8A lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0016EB8E push edx
    Push(c, c.eax);  // 0016EB8F push eax
    c.eax = c.esp + 0x88u;  // 0016EB90 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0016EB97 push eax
    Push(c, c.ecx);  // 0016EB98 push ecx
    c.ecx = R32(c.esi);  // 0016EB99 mov ecx, [esi]
    c.eax = c.esp;  // 0016EB9B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0016EB9D mov [esp+0x2C], esp
    Push(c, 0x130EE0u);  // 0016EBA1 push 0x130EE0
    Push(c, c.ebp);  // 0016EBA6 push ebp
    Push(c, c.ebp);  // 0016EBA7 push ebp
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0016EBA8 movss [esp+0x58], xmm0
    c.xmm[0] = X86Xmm{};  // 0016EBAE xorps xmm0, xmm0
    Push(c, c.ebp);  // 0016EBB1 push ebp
    Push(c, c.ebp);  // 0016EBB2 push ebp
    W8(c.esp + 0x98u, uint8_t(0x3u));  // 0016EBB3 mov byte ptr [esp+0x98], 0x03
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0016EBBB movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0016EBC1 movss [esp+0x68], xmm0
    W32(c.eax, c.ecx);  // 0016EBC7 mov [eax], ecx
    CallAt(c, 0x006D1370, 0x0016EBCE);  // 0016EBC9 call 0x006D1370
    c.esp = c.esp + 0x24u;  // 0016EBCE add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0016EBD1 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0016EBD5 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0016EBDF);  // 0016EBDA call 0x0011D640
loc_0016EBDF:
    c.edx = R32(c.esp + 0x24u);  // 0016EBDF mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x28u);  // 0016EBE3 mov eax, [esp+0x28]
    c.ecx = R32(c.esp + 0x2Cu);  // 0016EBE7 mov ecx, [esp+0x2C]
    Push(c, c.ebp);  // 0016EBEB push ebp
    W32(c.esp + 0x40u, c.edx);  // 0016EBEC mov [esp+0x40], edx
    Push(c, c.ebp);  // 0016EBF0 push ebp
    c.edx = c.esp + 0x44u;  // 0016EBF1 lea edx, [esp+0x44]
    W32(c.esp + 0x48u, c.eax);  // 0016EBF5 mov [esp+0x48], eax
    Push(c, c.edx);  // 0016EBF9 push edx
    c.eax = c.esp + 0x20u;  // 0016EBFA lea eax, [esp+0x20]
    Push(c, c.eax);  // 0016EBFE push eax
    Push(c, c.edi);  // 0016EBFF push edi
    W32(c.esp + 0x58u, c.ecx);  // 0016EC00 mov [esp+0x58], ecx
    CallAt(c, R32(0x9221E0u), 0x0016EC0A);  // 0016EC04 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 0016EC0A add esp, 0x14
    goto loc_0016ED8F;  // 0016EC0D jmp 0x0016ED8F
loc_0016EC12:
    c.ecx = c.esp + 0x18u;  // 0016EC12 lea ecx, [esp+0x18]
    Push(c, 0x818B94u);  // 0016EC16 push 0x818B94
    Push(c, c.ecx);  // 0016EC1B push ecx
    CallAt(c, 0x0011A6B0, 0x0016EC21);  // 0016EC1C call 0x0011A6B0
    Push(c, 0x1u);  // 0016EC21 push 0x01
    Push(c, c.eax);  // 0016EC23 push eax
    W8(c.esp + 0x84u, uint8_t(0x4u));  // 0016EC24 mov byte ptr [esp+0x84], 0x04
    CallAt(c, 0x00119A20, 0x0016EC31);  // 0016EC2C call 0x00119A20
    c.esp = c.esp + 0x10u;  // 0016EC31 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0016EC34 lea ecx, [esp+0x18]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0016EC38 mov bl, al
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0016EC3A mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0016EC44);  // 0016EC3F call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0016ECC4;  // 0016EC46 jz 0x0016ECC4
    c.esi = R32(0x922EE0u);  // 0016EC48 mov esi, [0x00922EE0]
    if (c.esi != c.ebp) {  // 0016EC50 jz 0x0016EC57
        c.esi = c.esi + 0x4u;  // 0016EC52 add esi, 0x04
        goto loc_0016EC59;  // 0016EC55 jmp 0x0016EC59
    }
    c.esi = 0u;  // 0016EC57 xor esi, esi
loc_0016EC59:
    Push(c, 0x818B8Cu);  // 0016EC59 push 0x818B8C
    c.ecx = c.esp + 0x1Cu;  // 0016EC5E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0016EC67);  // 0016EC62 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EB20u));  // 0016EC67 movss xmm0, dword ptr [0x0083EB20]
    c.edx = c.esp + 0x48u;  // 0016EC6F lea edx, [esp+0x48]
    Push(c, c.edx);  // 0016EC73 push edx
    Push(c, c.eax);  // 0016EC74 push eax
    c.eax = c.esp + 0x88u;  // 0016EC75 lea eax, [esp+0x88]
    Push(c, c.eax);  // 0016EC7C push eax
    Push(c, c.ecx);  // 0016EC7D push ecx
    c.ecx = R32(c.esi);  // 0016EC7E mov ecx, [esi]
    c.eax = c.esp;  // 0016EC80 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0016EC82 mov [esp+0x2C], esp
    Push(c, 0x130EE0u);  // 0016EC86 push 0x130EE0
    Push(c, c.ebp);  // 0016EC8B push ebp
    Push(c, c.ebp);  // 0016EC8C push ebp
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0016EC8D movss [esp+0x64], xmm0
    c.xmm[0] = X86Xmm{};  // 0016EC93 xorps xmm0, xmm0
    Push(c, c.ebp);  // 0016EC96 push ebp
    Push(c, c.ebp);  // 0016EC97 push ebp
    W8(c.esp + 0x98u, uint8_t(0x5u));  // 0016EC98 mov byte ptr [esp+0x98], 0x05
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 0016ECA0 movss [esp+0x70], xmm0
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0016ECA6 movss [esp+0x74], xmm0
    W32(c.eax, c.ecx);  // 0016ECAC mov [eax], ecx
    CallAt(c, 0x006D1370, 0x0016ECB3);  // 0016ECAE call 0x006D1370
    c.esp = c.esp + 0x24u;  // 0016ECB3 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 0016ECB6 lea ecx, [esp+0x18]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0016ECBA mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0016ECC4);  // 0016ECBF call 0x0011D640
loc_0016ECC4:
    Push(c, c.ebp);  // 0016ECC4 push ebp
    Push(c, c.ebp);  // 0016ECC5 push ebp
    Push(c, 0xBD1FE198u);  // 0016ECC6 push 0xBD1FE198
    c.edx = c.esp + 0x20u;  // 0016ECCB lea edx, [esp+0x20]
    Push(c, c.edx);  // 0016ECCF push edx
    Push(c, c.edi);  // 0016ECD0 push edi
    CallAt(c, R32(0x9221DCu), 0x0016ECD7);  // 0016ECD1 call [0x009221DC]
    c.eax = R32(0x922EE0u);  // 0016ECD7 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x14u;  // 0016ECDC add esp, 0x14
    if (c.eax != c.ebp) {  // 0016ECE1 jz 0x0016ECE8
        c.eax = c.eax + 0x4u;  // 0016ECE3 add eax, 0x04
        goto loc_0016ECEA;  // 0016ECE6 jmp 0x0016ECEA
    }
    c.eax = 0u;  // 0016ECE8 xor eax, eax
loc_0016ECEA:
    c.eax = R32(c.eax);  // 0016ECEA mov eax, [eax]
    Push(c, 0x7652BC7Cu);  // 0016ECEC push 0x7652BC7C
    Push(c, c.eax);  // 0016ECF1 push eax
    CallAt(c, R32(0x9221A4u), 0x0016ECF8);  // 0016ECF2 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0016ECF8 add esp, 0x08
    goto loc_0016ED8F;  // 0016ECFB jmp 0x0016ED8F
loc_0016ED00:
    c.esi = R32(0x922EE0u);  // 0016ED00 mov esi, [0x00922EE0]
    if (c.esi != c.ebp) {  // 0016ED08 jz 0x0016ED0F
        c.esi = c.esi + 0x4u;  // 0016ED0A add esi, 0x04
        goto loc_0016ED11;  // 0016ED0D jmp 0x0016ED11
    }
    c.esi = 0u;  // 0016ED0F xor esi, esi
loc_0016ED11:
    Push(c, 0x818B84u);  // 0016ED11 push 0x818B84
    c.ecx = c.esp + 0x20u;  // 0016ED16 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0016ED1F);  // 0016ED1A call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 0016ED1F movss xmm0, dword ptr [0x0083EC9C]
    c.ecx = c.esp + 0x18u;  // 0016ED27 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0016ED2B push ecx
    c.edx = c.esp + 0x4Cu;  // 0016ED2C lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0016ED30 push edx
    Push(c, c.eax);  // 0016ED31 push eax
    c.eax = c.esp + 0x8Cu;  // 0016ED32 lea eax, [esp+0x8C]
    Push(c, c.eax);  // 0016ED39 push eax
    Push(c, c.ecx);  // 0016ED3A push ecx
    c.ecx = R32(c.esi);  // 0016ED3B mov ecx, [esi]
    c.eax = c.esp;  // 0016ED3D mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0016ED3F mov [esp+0x34], esp
    Push(c, 0x1310B0u);  // 0016ED43 push 0x1310B0
    Push(c, c.ebp);  // 0016ED48 push ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0016ED49 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0016ED4F movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebp);  // 0016ED57 push ebp
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0016ED58 movss [esp+0x68], xmm0
    c.xmm[0] = X86Xmm{};  // 0016ED5E xorps xmm0, xmm0
    Push(c, c.ebp);  // 0016ED61 push ebp
    Push(c, c.ebp);  // 0016ED62 push ebp
    W8(c.esp + 0x9Cu, uint8_t(0x6u));  // 0016ED63 mov byte ptr [esp+0x9C], 0x06
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 0016ED6B movss [esp+0x74], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0016ED71 movss [esp+0x78], xmm0
    W32(c.eax, c.ecx);  // 0016ED77 mov [eax], ecx
    CallAt(c, 0x0017B1E0, 0x0016ED7E);  // 0016ED79 call 0x0017B1E0
    c.esp = c.esp + 0x28u;  // 0016ED7E add esp, 0x28
    c.ecx = c.esp + 0x1Cu;  // 0016ED81 lea ecx, [esp+0x1C]
    W8(c.esp + 0x74u, uint8_t(0x0u));  // 0016ED85 mov byte ptr [esp+0x74], 0x00
    CallAt(c, 0x0011D640, 0x0016ED8F);  // 0016ED8A call 0x0011D640
loc_0016ED8F:
    Push(c, c.ecx);  // 0016ED8F push ecx
    c.eax = c.esp;  // 0016ED90 mov eax, esp
    c.edx = c.esp + 0x17u;  // 0016ED92 lea edx, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 0016ED96 mov [esp+0x24], esp
    Push(c, c.edx);  // 0016ED9A push edx
    W32(c.eax, c.edi);  // 0016ED9B mov [eax], edi
    CallAt(c, 0x0012EBD0, 0x0016EDA2);  // 0016ED9D call 0x0012EBD0
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 0016EDA2 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0016EDA4 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0016EECB;  // 0016EDA9 jz 0x0016EECB
    Push(c, c.ecx);  // 0016EDAF push ecx
    c.eax = c.esp;  // 0016EDB0 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0016EDB2 mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 0016EDB6 mov [eax], edi
    CallAt(c, 0x0012EB80, 0x0016EDBD);  // 0016EDB8 call 0x0012EB80
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0016EDBD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 0016EDBF add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0016EECB;  // 0016EDC4 jz 0x0016EECB
    Push(c, c.ecx);  // 0016EDCA push ecx
    c.eax = c.esp;  // 0016EDCB mov eax, esp
    W32(c.eax, c.edi);  // 0016EDCD mov [eax], edi
    c.eax = c.esp + 0x17u;  // 0016EDCF lea eax, [esp+0x17]
    W32(c.esp + 0x24u, c.esp);  // 0016EDD3 mov [esp+0x24], esp
    Push(c, c.eax);  // 0016EDD7 push eax
    CallAt(c, 0x00146DB0, 0x0016EDDD);  // 0016EDD8 call 0x00146DB0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0016EDDD mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0016EDDF add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0016EECB;  // 0016EDE4 jz 0x0016EECB
    c.edi = 0x1u;  // 0016EDEA mov edi, 0x01
loc_0016EDF0:
    c.ecx = R32(c.esp + 0x7Cu);  // 0016EDF0 mov ecx, [esp+0x7C]
    Push(c, c.ecx);  // 0016EDF4 push ecx
    CallAt(c, 0x0011DB20, 0x0016EDFA);  // 0016EDF5 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016EDFA add esp, 0x04
    if (c.eax == 0) {  // 0016EDFF jnz 0x0016EE06
        c.eax = 0x922E94u;  // 0016EE01 mov eax, 0x922E94
    }
    Push(c, 0x5C4CEB7u);  // 0016EE06 push 0x5C4CEB7
    c.ecx = c.eax;  // 0016EE0B mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016EE12);  // 0016EE0D call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0016EE12 mov eax, [eax+0x08]
    c.ecx = 0u;  // 0016EE15 xor ecx, ecx
    c.edx = c.edi - 0x1u;  // 0016EE17 lea edx, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0016EE1C setl cl
    c.eax = c.ecx;  // 0016EE1F mov eax, ecx
    if (c.eax != 0) {  // 0016EE23 jz 0x0016EEC7
        c.edx = R32(c.esp + 0x7Cu);  // 0016EE29 mov edx, [esp+0x7C]
        Push(c, c.edx);  // 0016EE2D push edx
        CallAt(c, 0x0011DB20, 0x0016EE33);  // 0016EE2E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 0016EE33 add esp, 0x04
        if (c.eax == 0) {  // 0016EE38 jnz 0x0016EE3F
            c.eax = 0x922E94u;  // 0016EE3A mov eax, 0x922E94
        }
        Push(c, 0x5C4CEB7u);  // 0016EE3F push 0x5C4CEB7
        c.ecx = c.eax;  // 0016EE44 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x0016EE4B);  // 0016EE46 call 0x0045CD50
        c.esi = c.eax;  // 0016EE4B mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 0016EE4D mov eax, [esi+0x08]
        c.ebx = c.edi - 0x1u;  // 0016EE50 lea ebx, [edi-0x01]
        if (c.ebx >= c.eax) {  // 0016EE55 jb 0x0016EE63
            c.eax = c.edi + 0x3u;  // 0016EE57 lea eax, [edi+0x03]
            Push(c, c.eax);  // 0016EE5A push eax
            Push(c, c.edi);  // 0016EE5B push edi
            c.ecx = c.esi;  // 0016EE5C mov ecx, esi
            CallAt(c, 0x00015A90, 0x0016EE63);  // 0016EE5E call 0x00015A90
        }
        c.eax = R32(c.esi);  // 0016EE63 mov eax, [esi]
        c.ecx = R32(c.eax + c.ebp * 1);  // 0016EE65 mov ecx, [eax+ebp*1]
        c.eax = c.eax + c.ebp;  // 0016EE68 add eax, ebp
        Push(c, c.ecx);  // 0016EE6A push ecx
        CallAt(c, R32(0x922214u), 0x0016EE71);  // 0016EE6B call [0x00922214]
        c.esp = c.esp + 0x4u;  // 0016EE71 add esp, 0x04
        if (c.eax != 0) {  // 0016EE76 jz 0x0016EEBE
            c.edx = R32(c.esp + 0x7Cu);  // 0016EE78 mov edx, [esp+0x7C]
            Push(c, c.edx);  // 0016EE7C push edx
            CallAt(c, 0x0011DB20, 0x0016EE82);  // 0016EE7D call 0x0011DB20
            c.esp = c.esp + 0x4u;  // 0016EE82 add esp, 0x04
            if (c.eax == 0) {  // 0016EE87 jnz 0x0016EE8E
                c.eax = 0x922E94u;  // 0016EE89 mov eax, 0x922E94
            }
            Push(c, 0x5C4CEB7u);  // 0016EE8E push 0x5C4CEB7
            c.ecx = c.eax;  // 0016EE93 mov ecx, eax
            CallAt(c, 0x0045CD50, 0x0016EE9A);  // 0016EE95 call 0x0045CD50
            c.esi = c.eax;  // 0016EE9A mov esi, eax
            if (c.ebx >= R32(c.esi + 0x8u)) {  // 0016EE9F jb 0x0016EEAD
                c.eax = c.edi + 0x3u;  // 0016EEA1 lea eax, [edi+0x03]
                Push(c, c.eax);  // 0016EEA4 push eax
                Push(c, c.edi);  // 0016EEA5 push edi
                c.ecx = c.esi;  // 0016EEA6 mov ecx, esi
                CallAt(c, 0x00015A90, 0x0016EEAD);  // 0016EEA8 call 0x00015A90
            }
            c.eax = R32(c.esi);  // 0016EEAD mov eax, [esi]
            c.ecx = R32(c.eax + c.ebp * 1);  // 0016EEAF mov ecx, [eax+ebp*1]
            c.eax = c.eax + c.ebp;  // 0016EEB2 add eax, ebp
            Push(c, c.ecx);  // 0016EEB4 push ecx
            CallAt(c, R32(0x922540u), 0x0016EEBB);  // 0016EEB5 call [0x00922540]
            c.esp = c.esp + 0x4u;  // 0016EEBB add esp, 0x04
        }
        c.edi = c.edi + 1u;  // 0016EEBE inc edi
        c.ebp = c.ebp + 0x4u;  // 0016EEBF add ebp, 0x04
        goto loc_0016EDF0;  // 0016EEC2 jmp 0x0016EDF0
    }
    c.edi = R32(c.esp + 0x7Cu);  // 0016EEC7 mov edi, [esp+0x7C]
loc_0016EECB:
    Push(c, c.edi);  // 0016EECB push edi
    CallAt(c, R32(0x922214u), 0x0016EED2);  // 0016EECC call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016EED2 add esp, 0x04
    if (c.eax == 0) goto loc_0016EF54;  // 0016EED7 jz 0x0016EF54
    Push(c, c.edi);  // 0016EED9 push edi
    CallAt(c, 0x0011DB20, 0x0016EEDF);  // 0016EEDA call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016EEDF add esp, 0x04
    if (c.eax == 0) goto loc_0016EF54;  // 0016EEE4 jz 0x0016EF54
    Push(c, 0x28667A5Bu);  // 0016EEE6 push 0x28667A5B
    c.ecx = c.eax;  // 0016EEEB mov ecx, eax
    CallAt(c, 0x0011DB70, 0x0016EEF2);  // 0016EEED call 0x0011DB70
    if (c.eax != 0) {  // 0016EEF4 jz 0x0016EEFA
        c.eax = R32(c.eax);  // 0016EEF6 mov eax, [eax]
        goto loc_0016EEFC;  // 0016EEF8 jmp 0x0016EEFC
    }
    c.eax = 0u;  // 0016EEFA xor eax, eax
loc_0016EEFC:
    Push(c, c.eax);  // 0016EEFC push eax
    CallAt(c, R32(0x922214u), 0x0016EF03);  // 0016EEFD call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016EF03 add esp, 0x04
    SetLow8(c.edx, (c.eax != 0) ? 1u : 0u);  // 0016EF08 setnz dl
    c.eax = (c.edx & 0xFF);  // 0016EF0B movzx eax, dl
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0016EF10 setnz al
    if ((c.eax & 0xFF) == 0) goto loc_0016EF54;  // 0016EF15 jz 0x0016EF54
    Push(c, c.edi);  // 0016EF17 push edi
    CallAt(c, 0x0011DB20, 0x0016EF1D);  // 0016EF18 call 0x0011DB20
    c.esi = c.eax;  // 0016EF1D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016EF1F add esp, 0x04
    if (c.esi == 0) {  // 0016EF24 jnz 0x0016EF2B
        c.esi = 0x922E94u;  // 0016EF26 mov esi, 0x922E94
    }
    Push(c, 0x28667A5Bu);  // 0016EF2B push 0x28667A5B
    c.ecx = c.esi;  // 0016EF30 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016EF37);  // 0016EF32 call 0x0011DB70
    if (c.eax == 0) {  // 0016EF39 jnz 0x0016EF48
        Push(c, c.eax);  // 0016EF3B push eax
        Push(c, 0x28667A5Bu);  // 0016EF3C push 0x28667A5B
        c.ecx = c.esi;  // 0016EF41 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0016EF48);  // 0016EF43 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0016EF48 mov eax, [eax]
    Push(c, c.eax);  // 0016EF4A push eax
    CallAt(c, R32(0x922564u), 0x0016EF51);  // 0016EF4B call [0x00922564]
    c.esp = c.esp + 0x4u;  // 0016EF51 add esp, 0x04
loc_0016EF54:
    Push(c, c.ecx);  // 0016EF54 push ecx
    c.eax = c.esp;  // 0016EF55 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0016EF57 mov [esp+0x80], esp
    W32(c.eax, c.edi);  // 0016EF5E mov [eax], edi
    c.eax = c.esp + 0x80u;  // 0016EF60 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0016EF67 push eax
    CallAt(c, 0x0018F450, 0x0016EF6D);  // 0016EF68 call 0x0018F450
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0016EF6D mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0016EF6F add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_0016EFB4;  // 0016EF74 jz 0x0016EFB4
    c.esi = R32(0x922EE0u);  // 0016EF76 mov esi, [0x00922EE0]
    if (c.esi != 0) {  // 0016EF7E jz 0x0016EF85
        c.esi = c.esi + 0x4u;  // 0016EF80 add esi, 0x04
        goto loc_0016EF87;  // 0016EF83 jmp 0x0016EF87
    }
    c.esi = 0u;  // 0016EF85 xor esi, esi
loc_0016EF87:
    Push(c, c.ecx);  // 0016EF87 push ecx
    c.eax = c.esp;  // 0016EF88 mov eax, esp
    W32(c.esp + 0x80u, c.esp);  // 0016EF8A mov [esp+0x80], esp
    W32(c.eax, c.edi);  // 0016EF91 mov [eax], edi
    CallAt(c, 0x0018F410, 0x0016EF98);  // 0016EF93 call 0x0018F410
    c.ecx = R32(c.eax);  // 0016EF98 mov ecx, [eax]
    c.edx = R32(c.esi);  // 0016EF9A mov edx, [esi]
    c.esp = c.esp + 0x4u;  // 0016EF9C add esp, 0x04
    Push(c, c.ecx);  // 0016EF9F push ecx
    Push(c, c.ecx);  // 0016EFA0 push ecx
    c.eax = c.esp;  // 0016EFA1 mov eax, esp
    W32(c.esp + 0x84u, c.esp);  // 0016EFA3 mov [esp+0x84], esp
    W32(c.eax, c.edx);  // 0016EFAA mov [eax], edx
    CallAt(c, 0x001A9BF0, 0x0016EFB1);  // 0016EFAC call 0x001A9BF0
    c.esp = c.esp + 0x8u;  // 0016EFB1 add esp, 0x08
loc_0016EFB4:
    Push(c, 0xCu);  // 0016EFB4 push 0x0C
    CallAt(c, R32(0x922928u), 0x0016EFBC);  // 0016EFB6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0016EFBC add esp, 0x04
    if (c.eax != 0) {  // 0016EFC1 jz 0x0016EFD5
        W32(c.eax, 0x7F5BA0u);  // 0016EFC3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x16C9D0u);  // 0016EFC9 mov dword ptr [eax+0x04], 0x16C9D0
        W32(c.eax + 0x8u, c.edi);  // 0016EFD0 mov [eax+0x08], edi
        goto loc_0016EFD7;  // 0016EFD3 jmp 0x0016EFD7
    }
    c.eax = 0u;  // 0016EFD5 xor eax, eax
loc_0016EFD7:
    Push(c, 0x0u);  // 0016EFD7 push 0x00
    Push(c, c.eax);  // 0016EFD9 push eax
    Push(c, c.edi);  // 0016EFDA push edi
    Push(c, 0x0u);  // 0016EFDB push 0x00
    Push(c, 0x0u);  // 0016EFDD push 0x00
    Push(c, 0x0u);  // 0016EFDF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0016EFE7);  // 0016EFE1 call [0x0092216C]
    c.eax = R32(c.esp + 0xACu);  // 0016EFE7 mov eax, [esp+0xAC]
    c.edx = R32(c.esp + 0xA8u);  // 0016EFEE mov edx, [esp+0xA8]
    Push(c, c.eax);  // 0016EFF5 push eax
    c.eax = R32(c.esp + 0xA8u);  // 0016EFF6 mov eax, [esp+0xA8]
    c.ecx = c.esp + 0x9Cu;  // 0016EFFD lea ecx, [esp+0x9C]
    Push(c, c.ecx);  // 0016F004 push ecx
    Push(c, c.edx);  // 0016F005 push edx
    Push(c, c.eax);  // 0016F006 push eax
    CallAt(c, R32(0x922444u), 0x0016F00D);  // 0016F007 call [0x00922444]
    c.esp = c.esp + 0x28u;  // 0016F00D add esp, 0x28
    c.ecx = c.esp + 0x14u;  // 0016F010 lea ecx, [esp+0x14]
    W32(c.esp + 0x74u, 0xFFFFFFFFu);  // 0016F014 mov dword ptr [esp+0x74], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016F021);  // 0016F01C call 0x0011D640
    c.ecx = R32(c.esp + 0x6Cu);  // 0016F021 mov ecx, [esp+0x6C]
    c.edi = Pop(c);  // 0016F025 pop edi
    c.esi = Pop(c);  // 0016F026 pop esi
    c.ebp = Pop(c);  // 0016F027 pop ebp
    W32(c.fs_base, c.ecx);  // 0016F028 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016F02F pop ebx
    c.esp = c.esp + 0x68u;  // 0016F030 add esp, 0x68
    return Ret(c);  // 0016F033 ret
}

// BroScr_StukaBombImpact (0016F040): (a bomb, its settings) a Stuka's bomb that falls: its name set (_stuka_bomb), the ground under it traced each step, the explosion's effect name made from the surface's or default (bomb with a number, _explosion), its notifies queued when it touches, and BroScr_StukaBombExplode started
void BroScr_StukaBombImpact(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0016F040 push 0xFFFFFFFF
    Push(c, 0x36EA10u);  // 0016F042 push 0x36EA10
    c.eax = R32(c.fs_base);  // 0016F047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0016F04D push eax
    W32(c.fs_base, c.esp);  // 0016F04E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 0016F055 sub esp, 0x84
    Push(c, c.ebx);  // 0016F05B push ebx
    Push(c, c.esi);  // 0016F05C push esi
    Push(c, c.edi);  // 0016F05D push edi
    c.edi = R32(c.esp + 0xA0u);  // 0016F05E mov edi, [esp+0xA0]
    Push(c, 0x6730AE8u);  // 0016F065 push 0x6730AE8
    Push(c, c.edi);  // 0016F06A push edi
    W32(c.esp + 0x28u, 0x0u);  // 0016F06B mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x922188u), 0x0016F079);  // 0016F073 call [0x00922188]
    c.ecx = R32(c.esp + 0xB0u);  // 0016F079 mov ecx, [esp+0xB0]
    c.esp = c.esp + 0x8u;  // 0016F080 add esp, 0x08
    W32(c.esp + 0x10u, c.ecx);  // 0016F083 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0016F087 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016F094 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016F098 jp 0x0016F0A1
        Push(c, 0x3F000000u);  // 0016F09A push 0x3F000000
        goto loc_0016F0A2;  // 0016F09F jmp 0x0016F0A2
    }
    Push(c, c.ecx);  // 0016F0A1 push ecx
loc_0016F0A2:
    CallAt(c, 0x0011E4F0, 0x0016F0A7);  // 0016F0A2 call 0x0011E4F0
    c.ecx = R32(c.esp + 0xBCu);  // 0016F0A7 mov ecx, [esp+0xBC]
    c.esp = c.esp + 0x4u;  // 0016F0AE add esp, 0x04
    W32(c.esp + 0x10u, c.ecx);  // 0016F0B1 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0016F0B5 movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0016F0C2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0016F0C6 jp 0x0016F0D2
        LoadSS(c, 0, R32(0x82545Cu));  // 0016F0C8 movss xmm0, dword ptr [0x0082545C]
        goto loc_0016F0E4;  // 0016F0D0 jmp 0x0016F0E4
    }
    W32(c.esp + 0x10u, c.ecx);  // 0016F0D2 mov [esp+0x10], ecx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0016F0D6 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED50u));  // 0016F0DC mulss xmm0, [0x0083ED50]
loc_0016F0E4:
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 0016F0E4 movss [esp+0xB8], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 0016F0ED movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x0u);  // 0016F0F5 push 0x00
    c.ecx = c.esp + 0x58u;  // 0016F0F7 lea ecx, [esp+0x58]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0016F0FB movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0016F101 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0016F107 movss [esp+0x34], xmm0
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 0016F10D movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 0016F113 movss [esp+0x60], xmm0
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0016F119 movss [esp+0x64], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0016F11F movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0016F125 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0016F12B movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, 0x0u);  // 0016F131 mov dword ptr [esp+0x48], 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0016F139 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0016F13F movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0016F145 movss [esp+0x54], xmm0
    CallAt(c, 0x0011D5D0, 0x0016F150);  // 0016F14B call 0x0011D5D0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0016F150 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, 0x0u);  // 0016F158 push 0x00
    c.ecx = c.esp + 0x20u;  // 0016F15A lea ecx, [esp+0x20]
    W32(c.esp + 0x9Cu, 0x0u);  // 0016F15E mov dword ptr [esp+0x9C], 0x00
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0016F169 movss [esp+0x14], xmm0
    CallAt(c, 0x0011D5D0, 0x0016F174);  // 0016F16F call 0x0011D5D0
    Push(c, 0x825450u);  // 0016F174 push 0x825450
    c.ecx = c.esp + 0x28u;  // 0016F179 lea ecx, [esp+0x28]
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 0016F17D mov byte ptr [esp+0x9C], 0x01
    CallAt(c, 0x0011EB50, 0x0016F18A);  // 0016F185 call 0x0011EB50
    Push(c, c.ecx);  // 0016F18A push ecx
    c.eax = c.esp + 0x28u;  // 0016F18B lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0016F18F mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0016F191 mov [esp+0x18], esp
    Push(c, c.eax);  // 0016F195 push eax
    W8(c.esp + 0xA0u, uint8_t(0x2u));  // 0016F196 mov byte ptr [esp+0xA0], 0x02
    CallAt(c, 0x0011D5E0, 0x0016F1A3);  // 0016F19E call 0x0011D5E0
    Push(c, c.edi);  // 0016F1A3 push edi
    CallAt(c, R32(0x922B54u), 0x0016F1AA);  // 0016F1A4 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0016F1AA add esp, 0x08
    c.ecx = c.esp + 0x24u;  // 0016F1AD lea ecx, [esp+0x24]
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0016F1B1 mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x0016F1BE);  // 0016F1B9 call 0x0011D640
    Push(c, c.edi);  // 0016F1BE push edi
    CallAt(c, 0x0011DB20, 0x0016F1C4);  // 0016F1BF call 0x0011DB20
    c.esi = c.eax;  // 0016F1C4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016F1C6 add esp, 0x04
    if (c.esi == 0) {  // 0016F1CB jnz 0x0016F1D2
        c.esi = 0x922E94u;  // 0016F1CD mov esi, 0x922E94
    }
    Push(c, 0x380A75C4u);  // 0016F1D2 push 0x380A75C4
    c.ecx = c.esi;  // 0016F1D7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016F1DE);  // 0016F1D9 call 0x0011DB70
    if (c.eax == 0) {  // 0016F1E0 jnz 0x0016F1F4
        c.eax = R32(0x922EC0u);  // 0016F1E2 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0016F1E7 push eax
        Push(c, 0x380A75C4u);  // 0016F1E8 push 0x380A75C4
        c.ecx = c.esi;  // 0016F1ED mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0016F1F4);  // 0016F1EF call 0x0011EA10
    }
    c.ecx = R32(c.eax);  // 0016F1F4 mov ecx, [eax]
    Push(c, c.ecx);  // 0016F1F6 push ecx
    c.edx = c.esp + 0x28u;  // 0016F1F7 lea edx, [esp+0x28]
    Push(c, 0x8079D4u);  // 0016F1FB push 0x8079D4
    Push(c, c.edx);  // 0016F200 push edx
    CallAt(c, 0x0011A7D0, 0x0016F206);  // 0016F201 call 0x0011A7D0
    Push(c, 0x825444u);  // 0016F206 push 0x825444
    Push(c, c.eax);  // 0016F20B push eax
    c.eax = c.esp + 0x2Cu;  // 0016F20C lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0016F210 push eax
    W8(c.esp + 0xB0u, uint8_t(0x3u));  // 0016F211 mov byte ptr [esp+0xB0], 0x03
    CallAt(c, 0x0011EEC0, 0x0016F21E);  // 0016F219 call 0x0011EEC0
    c.esp = c.esp + 0x18u;  // 0016F21E add esp, 0x18
    c.ecx = c.esp + 0x24u;  // 0016F221 lea ecx, [esp+0x24]
    W8(c.esp + 0x98u, uint8_t(0x5u));  // 0016F225 mov byte ptr [esp+0x98], 0x05
    CallAt(c, 0x0011D640, 0x0016F232);  // 0016F22D call 0x0011D640
loc_0016F232:
    c.ecx = c.esp + 0x84u;  // 0016F232 lea ecx, [esp+0x84]
    Push(c, c.edi);  // 0016F239 push edi
    Push(c, c.ecx);  // 0016F23A push ecx
    CallAt(c, R32(0x922B20u), 0x0016F241);  // 0016F23B call [0x00922B20]
    c.edx = R32(c.eax);  // 0016F241 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0016F243 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0016F247 mov ecx, [eax+0x04]
    LoadSS(c, 2, R32(c.esp + 0x30u));  // 0016F24A movss xmm2, dword ptr [esp+0x30]
    W32(c.esp + 0x34u, c.ecx);  // 0016F250 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0016F254 mov edx, [eax+0x08]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0016F257 movss xmm1, dword ptr [esp+0x34]
    W32(c.esp + 0x38u, c.edx);  // 0016F25D mov [esp+0x38], edx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 0016F261 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83F010u);  // 0016F267 subss xmm0, [0x0083F010]
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 0016F26F movss [esp+0x6C], xmm2
    c.eax = R32(c.esp + 0x6Cu);  // 0016F275 mov eax, [esp+0x6C]
    Push(c, c.edi);  // 0016F279 push edi
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0016F27A movss [esp+0x74], xmm1
    c.ecx = R32(c.esp + 0x74u);  // 0016F280 mov ecx, [esp+0x74]
    W32(c.esp + 0x64u, c.eax);  // 0016F284 mov [esp+0x64], eax
    Push(c, 0x0u);  // 0016F288 push 0x00
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0016F28A movss [esp+0x7C], xmm0
    c.edx = R32(c.esp + 0x7Cu);  // 0016F290 mov edx, [esp+0x7C]
    c.eax = c.esp + 0x68u;  // 0016F294 lea eax, [esp+0x68]
    W32(c.esp + 0x6Cu, c.ecx);  // 0016F298 mov [esp+0x6C], ecx
    Push(c, c.eax);  // 0016F29C push eax
    c.ecx = c.esp + 0x3Cu;  // 0016F29D lea ecx, [esp+0x3C]
    W32(c.esp + 0x74u, c.edx);  // 0016F2A1 mov [esp+0x74], edx
    Push(c, c.ecx);  // 0016F2A5 push ecx
    c.edx = c.esp + 0x4Cu;  // 0016F2A6 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 0016F2AA push edx
    CallAt(c, R32(0x922414u), 0x0016F2B1);  // 0016F2AB call [0x00922414]
    Push(c, c.edi);  // 0016F2B1 push edi
    CallAt(c, 0x0011DB20, 0x0016F2B7);  // 0016F2B2 call 0x0011DB20
    c.esi = c.eax;  // 0016F2B7 mov esi, eax
    c.esp = c.esp + 0x20u;  // 0016F2B9 add esp, 0x20
    if (c.esi == 0) {  // 0016F2BE jnz 0x0016F2C5
        c.esi = 0x922E94u;  // 0016F2C0 mov esi, 0x922E94
    }
    Push(c, 0xB9766E80u);  // 0016F2C5 push 0xB9766E80
    c.ecx = c.esi;  // 0016F2CA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016F2D1);  // 0016F2CC call 0x0011DB70
    if (c.eax != 0) goto loc_0016F329;  // 0016F2D3 jnz 0x0016F329
    LoadSS(c, 0, R32(0x922EB8u));  // 0016F2D5 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 0016F2DD push 0x04
    Push(c, 0xCu);  // 0016F2DF push 0x0C
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0016F2E1 movss [esp+0x78], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0016F2E7 movss [esp+0x7C], xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0016F2ED movss [esp+0x80], xmm0
    CallAt(c, 0x002FB3D0, 0x0016F2FB);  // 0016F2F6 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 0016F2FB add esp, 0x08
    if (c.eax != 0) {  // 0016F300 jz 0x0016F31A
        c.edx = R32(c.esp + 0x70u);  // 0016F302 mov edx, [esp+0x70]
        c.ecx = c.eax;  // 0016F306 mov ecx, eax
        W32(c.ecx, c.edx);  // 0016F308 mov [ecx], edx
        c.edx = R32(c.esp + 0x74u);  // 0016F30A mov edx, [esp+0x74]
        W32(c.ecx + 0x4u, c.edx);  // 0016F30E mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x78u);  // 0016F311 mov edx, [esp+0x78]
        W32(c.ecx + 0x8u, c.edx);  // 0016F315 mov [ecx+0x08], edx
        goto loc_0016F31C;  // 0016F318 jmp 0x0016F31C
    }
    c.eax = 0u;  // 0016F31A xor eax, eax
loc_0016F31C:
    Push(c, c.eax);  // 0016F31C push eax
    Push(c, 0xB9766E80u);  // 0016F31D push 0xB9766E80
    c.ecx = c.esi;  // 0016F322 mov ecx, esi
    CallAt(c, 0x0011EA10, 0x0016F329);  // 0016F324 call 0x0011EA10
loc_0016F329:
    c.ecx = R32(c.esp + 0x38u);  // 0016F329 mov ecx, [esp+0x38]
    c.eax = R32(c.eax);  // 0016F32D mov eax, [eax]
    c.esi = R32(c.esp + 0xA4u);  // 0016F32F mov esi, [esp+0xA4]
    W32(c.eax, c.ecx);  // 0016F336 mov [eax], ecx
    c.edx = R32(c.esp + 0x3Cu);  // 0016F338 mov edx, [esp+0x3C]
    W32(c.eax + 0x4u, c.edx);  // 0016F33C mov [eax+0x04], edx
    c.ecx = R32(c.esp + 0x40u);  // 0016F33F mov ecx, [esp+0x40]
    Push(c, c.esi);  // 0016F343 push esi
    W32(c.eax + 0x8u, c.ecx);  // 0016F344 mov [eax+0x08], ecx
    CallAt(c, R32(0x922214u), 0x0016F34D);  // 0016F347 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016F34D add esp, 0x04
    ua = c.eax;
    c.eax = R32(c.esp + 0x44u);  // 0016F352 mov eax, [esp+0x44]
    if (ua == 0) goto loc_0016F36E;  // 0016F356 jz 0x0016F36E
    if (c.eax != c.esi) goto loc_0016F36E;  // 0016F35A jnz 0x0016F36E
    Push(c, 0x3D4CCCCDu);  // 0016F35C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0016F366);  // 0016F361 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016F366 add esp, 0x04
    goto loc_0016F232;  // 0016F369 jmp 0x0016F232
loc_0016F36E:
    Push(c, c.eax);  // 0016F36E push eax
    CallAt(c, R32(0x922214u), 0x0016F375);  // 0016F36F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016F375 add esp, 0x04
    if (c.eax == 0) goto loc_0016F39F;  // 0016F37A jz 0x0016F39F
    c.edx = c.esp + 0x7Cu;  // 0016F37C lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0016F380 push edx
    c.ecx = c.esp + 0x48u;  // 0016F381 lea ecx, [esp+0x48]
    CallAt(c, 0x00119EF0, 0x0016F38A);  // 0016F385 call 0x00119EF0
    c.edx = R32(c.esp + 0x20u);  // 0016F38A mov edx, [esp+0x20]
    c.ecx = R32(c.eax);  // 0016F38E mov ecx, [eax]
    c.edx = c.edx | 0x1u;  // 0016F390 or edx, 0x01
    ua = c.ecx;
    W32(c.esp + 0x20u, c.edx);  // 0016F395 mov [esp+0x20], edx
    if (ua == 0) goto loc_0016F39F;  // 0016F399 jz 0x0016F39F
    SetLow8(c.ebx, 0x1u);  // 0016F39B mov bl, 0x01
    goto loc_0016F3A1;  // 0016F39D jmp 0x0016F3A1
loc_0016F39F:
    SetLow8(c.ebx, 0u);  // 0016F39F xor bl, bl
loc_0016F3A1:
    if ((uint32_t(R8(c.esp + 0x20u)) & 0x1u) != 0) {  // 0016F3A6 jz 0x0016F3BC
        c.eax = R32(c.esp + 0x20u);  // 0016F3A8 mov eax, [esp+0x20]
        c.eax = c.eax & 0xFFFFFFFEu;  // 0016F3AC and eax, 0xFFFFFFFE
        c.ecx = c.esp + 0x7Cu;  // 0016F3AF lea ecx, [esp+0x7C]
        W32(c.esp + 0x20u, c.eax);  // 0016F3B3 mov [esp+0x20], eax
        CallAt(c, 0x0011D640, 0x0016F3BC);  // 0016F3B7 call 0x0011D640
    }
    if ((c.ebx & 0xFF) == 0) goto loc_0016F41C;  // 0016F3BE jz 0x0016F41C
    c.eax = c.esp + 0x80u;  // 0016F3C0 lea eax, [esp+0x80]
    Push(c, c.eax);  // 0016F3C7 push eax
    c.ecx = c.esp + 0x48u;  // 0016F3C8 lea ecx, [esp+0x48]
    CallAt(c, 0x00119EF0, 0x0016F3D1);  // 0016F3CC call 0x00119EF0
    Push(c, c.eax);  // 0016F3D1 push eax
    c.ecx = c.esp + 0x10u;  // 0016F3D2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0016F3D6 push ecx
    W8(c.esp + 0xA0u, uint8_t(0x6u));  // 0016F3D7 mov byte ptr [esp+0xA0], 0x06
    CallAt(c, 0x0011D8B0, 0x0016F3E4);  // 0016F3DF call 0x0011D8B0
    c.ecx = R32(c.eax);  // 0016F3E4 mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0016F3E6 add esp, 0x08
    ua = c.ecx; ub = 0x6B2A670u;
    c.ecx = c.esp + 0x80u;  // 0016F3EF lea ecx, [esp+0x80]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 0016F3F6 setz bl
    W8(c.esp + 0x98u, uint8_t(0x5u));  // 0016F3F9 mov byte ptr [esp+0x98], 0x05
    CallAt(c, 0x0011D640, 0x0016F406);  // 0016F401 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0016F41C;  // 0016F408 jz 0x0016F41C
    Push(c, 0x3D4CCCCDu);  // 0016F40A push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x0016F414);  // 0016F40F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016F414 add esp, 0x04
    goto loc_0016F232;  // 0016F417 jmp 0x0016F232
loc_0016F41C:
    c.edx = R32(c.esp + 0xB8u);  // 0016F41C mov edx, [esp+0xB8]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 0016F423 movss xmm1, dword ptr [esp+0x34]
    W32(c.esp + 0x14u, c.edx);  // 0016F429 mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0016F42D movss xmm0, dword ptr [esp+0x14]
    if (c.xmm[0].f[0] > c.xmm[1].f[0]) {  // 0016F436 jbe 0x0016F43F
        c.eax = 0x1u;  // 0016F438 mov eax, 0x01
        goto loc_0016F441;  // 0016F43D jmp 0x0016F441
    }
    c.eax = 0u;  // 0016F43F xor eax, eax
loc_0016F441:
    c.xmm[2] = X86Xmm{};  // 0016F441 xorps xmm2, xmm2
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016F444 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0016F44B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016F53B;  // 0016F44F jp 0x0016F53B
    c.ecx = R32(c.esp + 0x10u);  // 0016F455 mov ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 0016F459 mov [esp+0x14], ecx
    if (c.xmm[1].f[0] > F(c.esp + 0x14u)) {  // 0016F462 jbe 0x0016F46B
        c.eax = 0x1u;  // 0016F464 mov eax, 0x01
        goto loc_0016F46D;  // 0016F469 jmp 0x0016F46D
    }
    c.eax = 0u;  // 0016F46B xor eax, eax
loc_0016F46D:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016F46D cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0016F474 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016F51C;  // 0016F478 jnp 0x0016F51C
    W32(c.esp + 0x14u, c.ecx);  // 0016F47E mov [esp+0x14], ecx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0016F482 movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB24u));  // 0016F488 addss xmm0, [0x0083EB24]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0016F493 jbe 0x0016F49C
        c.eax = 0x1u;  // 0016F495 mov eax, 0x01
        goto loc_0016F49E;  // 0016F49A jmp 0x0016F49E
    }
    c.eax = 0u;  // 0016F49C xor eax, eax
loc_0016F49E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0016F49E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 0016F4A5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016F5C3;  // 0016F4A9 jp 0x0016F5C3
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 0016F4B6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016F5C3;  // 0016F4BA jnp 0x0016F5C3
    c.eax = c.esp + 0x54u;  // 0016F4C0 lea eax, [esp+0x54]
    Push(c, 0x831F70u);  // 0016F4C4 push 0x831F70
    Push(c, c.eax);  // 0016F4C9 push eax
    CallAt(c, 0x0011D7C0, 0x0016F4CF);  // 0016F4CA call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0016F4CF add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0016F4F0;  // 0016F4D4 jz 0x0016F4F0
    c.ecx = c.esp + 0x1Cu;  // 0016F4D6 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0016F4DA push ecx
    c.edx = c.esp + 0x58u;  // 0016F4DB lea edx, [esp+0x58]
    Push(c, c.edx);  // 0016F4DF push edx
    CallAt(c, 0x0011D820, 0x0016F4E5);  // 0016F4E0 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 0016F4E5 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0016F599;  // 0016F4EA jz 0x0016F599
loc_0016F4F0:
    c.eax = c.esp + 0x54u;  // 0016F4F0 lea eax, [esp+0x54]
    Push(c, c.eax);  // 0016F4F4 push eax
    c.ecx = c.esp + 0x20u;  // 0016F4F5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011D600, 0x0016F4FE);  // 0016F4F9 call 0x0011D600
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 0016F4FE movss xmm0, dword ptr [esp+0x34]
    Push(c, 0x3D4CCCCDu);  // 0016F504 push 0x3D4CCCCD
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0016F509 movss [esp+0x14], xmm0
    CallAt(c, 0x0011E4F0, 0x0016F514);  // 0016F50F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016F514 add esp, 0x04
    goto loc_0016F232;  // 0016F517 jmp 0x0016F232
loc_0016F51C:
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], F(0x83EB20u)));  // 0016F523 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0016F4F0;  // 0016F527 jp 0x0016F4F0
    Push(c, 0x3E800000u);  // 0016F529 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0016F533);  // 0016F52E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0016F533 add esp, 0x04
    goto loc_0016F232;  // 0016F536 jmp 0x0016F232
loc_0016F53B:
    c.ecx = c.esp + 0x18u;  // 0016F53B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0016F53F push ecx
    c.edx = c.esp + 0x10u;  // 0016F540 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0016F544 push edx
    CallAt(c, 0x0011D8B0, 0x0016F54A);  // 0016F545 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0016F54A mov eax, [eax]
    Push(c, c.eax);  // 0016F54C push eax
    Push(c, c.esi);  // 0016F54D push esi
    CallAt(c, R32(0x9221A4u), 0x0016F554);  // 0016F54E call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 0016F554 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0016F559 add esp, 0x10
    if (c.eax != 0) {  // 0016F55E jz 0x0016F57D
        c.edx = R32(c.esp + 0xB0u);  // 0016F560 mov edx, [esp+0xB0]
        c.ecx = c.eax + 0x4u;  // 0016F567 lea ecx, [eax+0x04]
        c.eax = R32(c.esp + 0xB4u);  // 0016F56A mov eax, [esp+0xB4]
        Push(c, c.eax);  // 0016F571 push eax
        c.eax = R32(c.esp + 0xB0u);  // 0016F572 mov eax, [esp+0xB0]
        Push(c, c.edx);  // 0016F579 push edx
        Push(c, c.eax);  // 0016F57A push eax
        goto loc_0016F5E3;  // 0016F57B jmp 0x0016F5E3
    }
    c.eax = R32(c.esp + 0xB4u);  // 0016F57D mov eax, [esp+0xB4]
    c.edx = R32(c.esp + 0xB0u);  // 0016F584 mov edx, [esp+0xB0]
    Push(c, c.eax);  // 0016F58B push eax
    c.eax = R32(c.esp + 0xB0u);  // 0016F58C mov eax, [esp+0xB0]
    Push(c, c.edx);  // 0016F593 push edx
    c.ecx = 0u;  // 0016F594 xor ecx, ecx
    Push(c, c.eax);  // 0016F596 push eax
    goto loc_0016F5E3;  // 0016F597 jmp 0x0016F5E3
loc_0016F599:
    c.eax = c.esp + 0x14u;  // 0016F599 lea eax, [esp+0x14]
loc_0016F59D:
    c.edx = c.esp + 0x18u;  // 0016F59D lea edx, [esp+0x18]
    Push(c, c.edx);  // 0016F5A1 push edx
    Push(c, c.eax);  // 0016F5A2 push eax
    CallAt(c, 0x0011D8B0, 0x0016F5A8);  // 0016F5A3 call 0x0011D8B0
    c.eax = R32(c.eax);  // 0016F5A8 mov eax, [eax]
    Push(c, c.eax);  // 0016F5AA push eax
    Push(c, c.esi);  // 0016F5AB push esi
    CallAt(c, R32(0x9221A4u), 0x0016F5B2);  // 0016F5AC call [0x009221A4]
    c.eax = R32(0x922EE0u);  // 0016F5B2 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 0016F5B7 add esp, 0x10
    if (c.eax == 0) goto loc_0016F5C9;  // 0016F5BC jz 0x0016F5C9
    c.ecx = c.eax + 0x4u;  // 0016F5BE lea ecx, [eax+0x04]
    goto loc_0016F5CB;  // 0016F5C1 jmp 0x0016F5CB
loc_0016F5C3:
    c.eax = c.esp + 0xCu;  // 0016F5C3 lea eax, [esp+0x0C]
    goto loc_0016F59D;  // 0016F5C7 jmp 0x0016F59D
loc_0016F5C9:
    c.ecx = 0u;  // 0016F5C9 xor ecx, ecx
loc_0016F5CB:
    c.edx = R32(c.esp + 0xB4u);  // 0016F5CB mov edx, [esp+0xB4]
    c.eax = R32(c.esp + 0xB0u);  // 0016F5D2 mov eax, [esp+0xB0]
    Push(c, c.edx);  // 0016F5D9 push edx
    c.edx = R32(c.esp + 0xB0u);  // 0016F5DA mov edx, [esp+0xB0]
    Push(c, c.eax);  // 0016F5E1 push eax
    Push(c, c.edx);  // 0016F5E2 push edx
loc_0016F5E3:
    Push(c, c.ecx);  // 0016F5E3 push ecx
    c.eax = c.esp;  // 0016F5E4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0016F5E6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0016F5EA push ecx
    W32(c.eax, c.edi);  // 0016F5EB mov [eax], edi
    c.ecx = R32(c.ecx);  // 0016F5ED mov ecx, [ecx]
    c.eax = c.esp;  // 0016F5EF mov eax, esp
    W32(c.eax, c.ecx);  // 0016F5F1 mov [eax], ecx
    W32(c.esp + 0x20u, c.esp);  // 0016F5F3 mov [esp+0x20], esp
    CallAt(c, 0x0016CB40, 0x0016F5FC);  // 0016F5F7 call 0x0016CB40
    c.ecx = c.esp + 0x2Cu;  // 0016F5FC lea ecx, [esp+0x2C]
    c.esp = c.esp + 0x14u;  // 0016F600 add esp, 0x14
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0016F603 mov byte ptr [esp+0x98], 0x01
    CallAt(c, 0x0011D640, 0x0016F610);  // 0016F60B call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0016F610 lea ecx, [esp+0x1C]
    W8(c.esp + 0x98u, uint8_t(0x0u));  // 0016F614 mov byte ptr [esp+0x98], 0x00
    CallAt(c, 0x0011D640, 0x0016F621);  // 0016F61C call 0x0011D640
    c.ecx = c.esp + 0x54u;  // 0016F621 lea ecx, [esp+0x54]
    W32(c.esp + 0x98u, 0xFFFFFFFFu);  // 0016F625 mov dword ptr [esp+0x98], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0016F635);  // 0016F630 call 0x0011D640
    c.ecx = R32(c.esp + 0x90u);  // 0016F635 mov ecx, [esp+0x90]
    c.edi = Pop(c);  // 0016F63C pop edi
    c.esi = Pop(c);  // 0016F63D pop esi
    W32(c.fs_base, c.ecx);  // 0016F63E mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0016F645 pop ebx
    c.esp = c.esp + 0x90u;  // 0016F646 add esp, 0x90
    return Ret(c);  // 0016F64C ret
}

// BroScr_PlaneDropBomb (0016FC30): (a plane, the settings) a plane's bombs dropped: for each of its bomb_count bombs the plane's speed and a random part taken, the bomb thrown with it, marked as dropped, Bomb_Whistle played, its impact's thread started, and a wait
void BroScr_PlaneDropBomb(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0016FC30 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0016FC36 push 0xFFFFFFFF
    Push(c, 0x36EA6Au);  // 0016FC38 push 0x36EA6A
    Push(c, c.eax);  // 0016FC3D push eax
    W32(c.fs_base, c.esp);  // 0016FC3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 0016FC45 sub esp, 0x48
    Push(c, c.ebx);  // 0016FC48 push ebx
    Push(c, c.ebp);  // 0016FC49 push ebp
    c.ebp = R32(c.esp + 0x60u);  // 0016FC4A mov ebp, [esp+0x60]
    Push(c, c.esi);  // 0016FC4E push esi
    Push(c, c.edi);  // 0016FC4F push edi
    Push(c, c.ebp);  // 0016FC50 push ebp
    CallAt(c, 0x0011DB20, 0x0016FC56);  // 0016FC51 call 0x0011DB20
    c.esi = c.eax;  // 0016FC56 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0016FC58 add esp, 0x04
    if (c.esi == 0) {  // 0016FC5D jnz 0x0016FC64
        c.esi = 0x922E94u;  // 0016FC5F mov esi, 0x922E94
    }
    Push(c, 0x380A75C4u);  // 0016FC64 push 0x380A75C4
    c.ecx = c.esi;  // 0016FC69 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0016FC70);  // 0016FC6B call 0x0011DB70
    if (c.eax == 0) {  // 0016FC72 jnz 0x0016FC86
        c.eax = R32(0x922EC0u);  // 0016FC74 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0016FC79 push eax
        Push(c, 0x380A75C4u);  // 0016FC7A push 0x380A75C4
        c.ecx = c.esi;  // 0016FC7F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0016FC86);  // 0016FC81 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_001701E0;  // 0016FC89 jz 0x001701E0
    c.ecx = R32(c.esp + 0x70u);  // 0016FC8F mov ecx, [esp+0x70]
    LoadSS(c, 0, R32(0x922EACu));  // 0016FC93 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x14u, c.ecx);  // 0016FC9B mov [esp+0x14], ecx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0016FC9F movss xmm1, dword ptr [esp+0x14]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0016FCA8 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0016FCAC movss [esp+0x18], xmm0
    if (EvenParity(ua & ub)) {  // 0016FCB2 jnp 0x0016FCB8
        W32(c.esp + 0x18u, c.ecx);  // 0016FCB4 mov [esp+0x18], ecx
    }
    c.eax = R32(0x922EC0u);  // 0016FCB8 mov eax, [0x00922EC0]
    c.esi = R32(c.esp + 0x6Cu);  // 0016FCBD mov esi, [esp+0x6C]
    Push(c, c.ecx);  // 0016FCC1 push ecx
    ua = c.esi; ub = c.eax;
    c.eax = c.esp;  // 0016FCC4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0016FCC6 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 0016FCCA mov [eax], ebp
    if (ua == ub) {  // 0016FCCC jnz 0x0016FCDE
        CallAt(c, 0x0012BE10, 0x0016FCD3);  // 0016FCCE call 0x0012BE10
        c.eax = R32(c.eax);  // 0016FCD3 mov eax, [eax]
        c.esp = c.esp + 0x4u;  // 0016FCD5 add esp, 0x04
        W32(c.esp + 0x6Cu, c.eax);  // 0016FCD8 mov [esp+0x6C], eax
        goto loc_0016FD16;  // 0016FCDC jmp 0x0016FD16
    }
    CallAt(c, 0x0012BE10, 0x0016FCE3);  // 0016FCDE call 0x0012BE10
    c.eax = R32(c.eax);  // 0016FCE3 mov eax, [eax]
    c.ecx = 0u;  // 0016FCE5 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 0016FCE7 add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.eax)) ? 1u : 0u);  // 0016FCEC setnle cl
    c.eax = c.ecx;  // 0016FCEF mov eax, ecx
    if (c.eax != 0) {  // 0016FCF3 jz 0x0016FD0E
        Push(c, c.ecx);  // 0016FCF5 push ecx
        c.eax = c.esp;  // 0016FCF6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 0016FCF8 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 0016FCFC mov [eax], ebp
        CallAt(c, 0x0012BE10, 0x0016FD03);  // 0016FCFE call 0x0012BE10
        c.edx = R32(c.eax);  // 0016FD03 mov edx, [eax]
        c.esp = c.esp + 0x4u;  // 0016FD05 add esp, 0x04
        W32(c.esp + 0x6Cu, c.edx);  // 0016FD08 mov [esp+0x6C], edx
        goto loc_0016FD16;  // 0016FD0C jmp 0x0016FD16
    }
    if (int32_t(c.esi) <= 0) goto loc_001701E0;  // 0016FD10 jle 0x001701E0
loc_0016FD16:
    c.ebx = 0u;  // 0016FD16 xor ebx, ebx
    c.edi = 0x1u;  // 0016FD18 mov edi, 0x01
    // 0016FD1D lea ecx, [ecx] (filler)
loc_0016FD20:
    Push(c, c.ebp);  // 0016FD20 push ebp
    CallAt(c, 0x0011DB20, 0x0016FD26);  // 0016FD21 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016FD26 add esp, 0x04
    if (c.eax == 0) {  // 0016FD2B jnz 0x0016FD32
        c.eax = 0x922E94u;  // 0016FD2D mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FD32 push 0x30B1C2
    c.ecx = c.eax;  // 0016FD37 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016FD3E);  // 0016FD39 call 0x0045CD50
    c.eax = R32(c.eax + 0x8u);  // 0016FD3E mov eax, [eax+0x08]
    c.edx = 0u;  // 0016FD41 xor edx, edx
    c.ecx = c.edi - 0x1u;  // 0016FD43 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 0016FD48 setl dl
    c.eax = c.edx;  // 0016FD4B mov eax, edx
    if (c.eax == 0) goto loc_001701E0;  // 0016FD4F jz 0x001701E0
    c.eax = R32(c.esp + 0x6Cu);  // 0016FD55 mov eax, [esp+0x6C]
    if (int32_t(c.eax) <= 0) goto loc_001701E0;  // 0016FD5B jle 0x001701E0
    Push(c, c.ebp);  // 0016FD61 push ebp
    CallAt(c, 0x0011DB20, 0x0016FD67);  // 0016FD62 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016FD67 add esp, 0x04
    if (c.eax == 0) {  // 0016FD6C jnz 0x0016FD73
        c.eax = 0x922E94u;  // 0016FD6E mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FD73 push 0x30B1C2
    c.ecx = c.eax;  // 0016FD78 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016FD7F);  // 0016FD7A call 0x0045CD50
    c.esi = c.eax;  // 0016FD7F mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0016FD81 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0016FD84 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0016FD89 jb 0x0016FD97
        c.eax = c.edi + 0x3u;  // 0016FD8B lea eax, [edi+0x03]
        Push(c, c.eax);  // 0016FD8E push eax
        Push(c, c.edi);  // 0016FD8F push edi
        c.ecx = c.esi;  // 0016FD90 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016FD97);  // 0016FD92 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0016FD97 mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0016FD99 mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0016FD9C add eax, ebx
    Push(c, c.ecx);  // 0016FD9E push ecx
    CallAt(c, R32(0x922214u), 0x0016FDA5);  // 0016FD9F call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0016FDA5 add esp, 0x04
    if (c.eax == 0) goto loc_001701D7;  // 0016FDAA jz 0x001701D7
    Push(c, c.ebp);  // 0016FDB0 push ebp
    CallAt(c, 0x0011DB20, 0x0016FDB6);  // 0016FDB1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016FDB6 add esp, 0x04
    if (c.eax == 0) {  // 0016FDBB jnz 0x0016FDC2
        c.eax = 0x922E94u;  // 0016FDBD mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FDC2 push 0x30B1C2
    c.ecx = c.eax;  // 0016FDC7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016FDCE);  // 0016FDC9 call 0x0045CD50
    c.esi = c.eax;  // 0016FDCE mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0016FDD0 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0016FDD3 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0016FDD8 jb 0x0016FDE6
        c.edx = c.edi + 0x3u;  // 0016FDDA lea edx, [edi+0x03]
        Push(c, c.edx);  // 0016FDDD push edx
        Push(c, c.edi);  // 0016FDDE push edi
        c.ecx = c.esi;  // 0016FDDF mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016FDE6);  // 0016FDE1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0016FDE6 mov eax, [esi]
    Push(c, c.ecx);  // 0016FDE8 push ecx
    c.eax = c.eax + c.ebx;  // 0016FDE9 add eax, ebx
    c.eax = R32(c.eax);  // 0016FDEB mov eax, [eax]
    c.ecx = c.esp;  // 0016FDED mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0016FDEF mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 0016FDF3 mov [ecx], eax
    CallAt(c, 0x00129210, 0x0016FDFA);  // 0016FDF5 call 0x00129210
    c.ecx = R32(c.eax);  // 0016FDFA mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 0016FDFC add esp, 0x04
    if (c.ecx != 0) goto loc_001701D7;  // 0016FE01 jnz 0x001701D7
    LoadSS(c, 0, R32(0x922EB8u));  // 0016FE07 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x40u;  // 0016FE0F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0016FE13 push ecx
    c.ecx = c.esp + 0x6Cu;  // 0016FE14 lea ecx, [esp+0x6C]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0016FE18 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0016FE1E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0016FE24 movss [esp+0x28], xmm0
    CallAt(c, 0x00119FF0, 0x0016FE2F);  // 0016FE2A call 0x00119FF0
    Push(c, c.eax);  // 0016FE2F push eax
    c.edx = c.esp + 0x50u;  // 0016FE30 lea edx, [esp+0x50]
    Push(c, c.edx);  // 0016FE34 push edx
    CallAt(c, 0x0011A660, 0x0016FE3A);  // 0016FE35 call 0x0011A660
    c.ecx = R32(c.eax);  // 0016FE3A mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 0016FE3C mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0016FE3F mov eax, [eax+0x08]
    Push(c, c.ebp);  // 0016FE42 push ebp
    W32(c.esp + 0x34u, c.ecx);  // 0016FE43 mov [esp+0x34], ecx
    W32(c.esp + 0x38u, c.edx);  // 0016FE47 mov [esp+0x38], edx
    W32(c.esp + 0x3Cu, c.eax);  // 0016FE4B mov [esp+0x3C], eax
    CallAt(c, R32(0x922B38u), 0x0016FE55);  // 0016FE4F call [0x00922B38]
    FstpF(c, c.esp + 0x1Cu);  // 0016FE55 fstp [esp+0x1C]
    x87_push(c, double(F(c.esp + 0x34u)));  // 0016FE59 fld [esp+0x34]
    LoadSS(c, 2, R32(c.esp + 0x1Cu));  // 0016FE5D movss xmm2, dword ptr [esp+0x1C]
    { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0016FE63 fmul [esp+0x1C]
    LoadSS(c, 0, R32(c.esp + 0x3Cu));  // 0016FE67 movss xmm0, dword ptr [esp+0x3C]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 0016FE6D movss xmm1, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0016FE73 mulss xmm0, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0016FE77 mulss xmm1, xmm2
    FstpF(c, c.esp + 0x40u);  // 0016FE7B fstp [esp+0x40]
    c.ecx = R32(c.esp + 0x40u);  // 0016FE7F mov ecx, [esp+0x40]
    W32(c.esp + 0x44u, c.xmm[1].u[0]);  // 0016FE83 movss [esp+0x44], xmm1
    c.edx = R32(c.esp + 0x44u);  // 0016FE89 mov edx, [esp+0x44]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0016FE8D movss [esp+0x48], xmm0
    c.eax = R32(c.esp + 0x48u);  // 0016FE93 mov eax, [esp+0x48]
    Push(c, c.ebp);  // 0016FE97 push ebp
    W32(c.esp + 0x2Cu, c.ecx);  // 0016FE98 mov [esp+0x2C], ecx
    W32(c.esp + 0x30u, c.edx);  // 0016FE9C mov [esp+0x30], edx
    W32(c.esp + 0x34u, c.eax);  // 0016FEA0 mov [esp+0x34], eax
    CallAt(c, 0x0011DB20, 0x0016FEA9);  // 0016FEA4 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0016FEA9 add esp, 0x10
    if (c.eax == 0) {  // 0016FEAE jnz 0x0016FEB5
        c.eax = 0x922E94u;  // 0016FEB0 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FEB5 push 0x30B1C2
    c.ecx = c.eax;  // 0016FEBA mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016FEC1);  // 0016FEBC call 0x0045CD50
    c.esi = c.eax;  // 0016FEC1 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0016FEC3 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0016FEC6 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0016FECB jb 0x0016FED9
        c.ecx = c.edi + 0x3u;  // 0016FECD lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0016FED0 push ecx
        Push(c, c.edi);  // 0016FED1 push edi
        c.ecx = c.esi;  // 0016FED2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016FED9);  // 0016FED4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0016FED9 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 0016FEDB mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 0016FEDE push ecx
    c.eax = c.eax + c.ebx;  // 0016FEDF add eax, ebx
    c.ecx = c.esp;  // 0016FEE1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0016FEE3 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 0016FEE7 mov [ecx], edx
    CallAt(c, 0x0012BE10, 0x0016FEEE);  // 0016FEE9 call 0x0012BE10
    Push(c, c.ebp);  // 0016FEEE push ebp
    W32(c.eax, c.edi);  // 0016FEEF mov [eax], edi
    CallAt(c, 0x0011DB20, 0x0016FEF6);  // 0016FEF1 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 0016FEF6 add esp, 0x08
    if (c.eax == 0) {  // 0016FEFB jnz 0x0016FF02
        c.eax = 0x922E94u;  // 0016FEFD mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FF02 push 0x30B1C2
    c.ecx = c.eax;  // 0016FF07 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016FF0E);  // 0016FF09 call 0x0045CD50
    c.esi = c.eax;  // 0016FF0E mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0016FF10 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0016FF13 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0016FF18 jb 0x0016FF26
        c.eax = c.edi + 0x3u;  // 0016FF1A lea eax, [edi+0x03]
        Push(c, c.eax);  // 0016FF1D push eax
        Push(c, c.edi);  // 0016FF1E push edi
        c.ecx = c.esi;  // 0016FF1F mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016FF26);  // 0016FF21 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0016FF26 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0016FF28 add eax, ebx
    c.eax = R32(c.eax);  // 0016FF2A mov eax, [eax]
    Push(c, c.eax);  // 0016FF2C push eax
    CallAt(c, R32(0x92250Cu), 0x0016FF33);  // 0016FF2D call [0x0092250C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x8Cu)));  // 0016FF33 mov al, byte ptr [esp+0x8C]
    c.esp = c.esp + 0x4u;  // 0016FF3A add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0016FF3F jz 0x0016FF9B
        Push(c, 0x7F765Cu);  // 0016FF41 push 0x7F765C
        c.ecx = c.esp + 0x18u;  // 0016FF46 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0016FF4F);  // 0016FF4A call 0x0011EB50
        c.eax = c.edi - 0x1u;  // 0016FF4F lea eax, [edi-0x01]
        Push(c, c.eax);  // 0016FF52 push eax
        Push(c, c.ecx);  // 0016FF53 push ecx
        c.eax = c.esp;  // 0016FF54 mov eax, esp
        W32(c.esp + 0x68u, 0x0u);  // 0016FF56 mov dword ptr [esp+0x68], 0x00
        W32(c.esp + 0x18u, c.esp);  // 0016FF5E mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 0016FF62 mov [eax], ebp
        CallAt(c, 0x001469C0, 0x0016FF69);  // 0016FF64 call 0x001469C0
        c.esp = c.esp + 0x4u;  // 0016FF69 add esp, 0x04
        c.ecx = c.eax;  // 0016FF6C mov ecx, eax
        CallAt(c, 0x0045CB70, 0x0016FF73);  // 0016FF6E call 0x0045CB70
        c.eax = R32(c.eax);  // 0016FF73 mov eax, [eax]
        Push(c, 0x0u);  // 0016FF75 push 0x00
        Push(c, 0x0u);  // 0016FF77 push 0x00
        Push(c, 0x0u);  // 0016FF79 push 0x00
        c.ecx = c.esp + 0x20u;  // 0016FF7B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 0016FF7F push ecx
        Push(c, c.eax);  // 0016FF80 push eax
        CallAt(c, R32(0x9221DCu), 0x0016FF87);  // 0016FF81 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 0016FF87 add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 0016FF8A lea ecx, [esp+0x14]
        W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 0016FF8E mov dword ptr [esp+0x60], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x0016FF9B);  // 0016FF96 call 0x0011D640
    }
    Push(c, c.ebp);  // 0016FF9B push ebp
    CallAt(c, 0x0011DB20, 0x0016FFA1);  // 0016FF9C call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0016FFA1 add esp, 0x04
    if (c.eax == 0) {  // 0016FFA6 jnz 0x0016FFAD
        c.eax = 0x922E94u;  // 0016FFA8 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FFAD push 0x30B1C2
    c.ecx = c.eax;  // 0016FFB2 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0016FFB9);  // 0016FFB4 call 0x0045CD50
    c.esi = c.eax;  // 0016FFB9 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0016FFBB mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0016FFBE lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0016FFC3 jb 0x0016FFD1
        c.edx = c.edi + 0x3u;  // 0016FFC5 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0016FFC8 push edx
        Push(c, c.edi);  // 0016FFC9 push edi
        c.ecx = c.esi;  // 0016FFCA mov ecx, esi
        CallAt(c, 0x00015A90, 0x0016FFD1);  // 0016FFCC call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0016FFD1 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 0016FFD3 add eax, ebx
    c.eax = R32(c.eax);  // 0016FFD5 mov eax, [eax]
    Push(c, 0x40A00000u);  // 0016FFD7 push 0x40A00000
    c.ecx = c.esp + 0x20u;  // 0016FFDC lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0016FFE0 push ecx
    Push(c, c.eax);  // 0016FFE1 push eax
    CallAt(c, R32(0x9227A4u), 0x0016FFE8);  // 0016FFE2 call [0x009227A4]
    Push(c, c.ebp);  // 0016FFE8 push ebp
    CallAt(c, 0x0011DB20, 0x0016FFEE);  // 0016FFE9 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 0016FFEE add esp, 0x10
    if (c.eax == 0) {  // 0016FFF3 jnz 0x0016FFFA
        c.eax = 0x922E94u;  // 0016FFF5 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0016FFFA push 0x30B1C2
    c.ecx = c.eax;  // 0016FFFF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00170006);  // 00170001 call 0x0045CD50
    c.esi = c.eax;  // 00170006 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 00170008 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0017000B lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00170010 jb 0x0017001E
        c.edx = c.edi + 0x3u;  // 00170012 lea edx, [edi+0x03]
        Push(c, c.edx);  // 00170015 push edx
        Push(c, c.edi);  // 00170016 push edi
        c.ecx = c.esi;  // 00170017 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0017001E);  // 00170019 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0017001E mov eax, [esi]
    Push(c, c.ecx);  // 00170020 push ecx
    c.ecx = c.esp;  // 00170021 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00170023 mov [esp+0x14], esp
    Push(c, 0x121EA0u);  // 00170027 push 0x121EA0
    Push(c, 0x0u);  // 0017002C push 0x00
    Push(c, 0x0u);  // 0017002E push 0x00
    c.eax = c.eax + c.ebx;  // 00170030 add eax, ebx
    c.eax = R32(c.eax);  // 00170032 mov eax, [eax]
    Push(c, 0x0u);  // 00170034 push 0x00
    Push(c, 0x0u);  // 00170036 push 0x00
    W32(c.ecx, c.eax);  // 00170038 mov [ecx], eax
    CallAt(c, 0x0011A910, 0x0017003F);  // 0017003A call 0x0011A910
    Push(c, c.ebp);  // 0017003F push ebp
    CallAt(c, 0x0011DB20, 0x00170045);  // 00170040 call 0x0011DB20
    c.esp = c.esp + 0x1Cu;  // 00170045 add esp, 0x1C
    if (c.eax == 0) {  // 0017004A jnz 0x00170051
        c.eax = 0x922E94u;  // 0017004C mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 00170051 push 0x30B1C2
    c.ecx = c.eax;  // 00170056 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0017005D);  // 00170058 call 0x0045CD50
    c.esi = c.eax;  // 0017005D mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 0017005F mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 00170062 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 00170067 jb 0x00170075
        c.ecx = c.edi + 0x3u;  // 00170069 lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0017006C push ecx
        Push(c, c.edi);  // 0017006D push edi
        c.ecx = c.esi;  // 0017006E mov ecx, esi
        CallAt(c, 0x00015A90, 0x00170075);  // 00170070 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00170075 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 00170077 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 0017007A push ecx
    c.ecx = c.esp;  // 0017007B mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0017007D mov [esp+0x14], esp
    Push(c, 0x13B400u);  // 00170081 push 0x13B400
    Push(c, 0x0u);  // 00170086 push 0x00
    Push(c, 0x0u);  // 00170088 push 0x00
    c.eax = c.eax + c.ebx;  // 0017008A add eax, ebx
    Push(c, 0x0u);  // 0017008C push 0x00
    Push(c, 0x0u);  // 0017008E push 0x00
    W32(c.ecx, c.edx);  // 00170090 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x00170097);  // 00170092 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00170097 add esp, 0x18
    c.eax = c.esp + 0x84u;  // 0017009A lea eax, [esp+0x84]
    Push(c, c.eax);  // 001700A1 push eax
    c.ecx = c.esp + 0x84u;  // 001700A2 lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 001700A9 push ecx
    c.edx = c.esp + 0x84u;  // 001700AA lea edx, [esp+0x84]
    Push(c, c.edx);  // 001700B1 push edx
    c.eax = c.esp + 0x84u;  // 001700B2 lea eax, [esp+0x84]
    Push(c, c.eax);  // 001700B9 push eax
    c.ecx = c.esp + 0x84u;  // 001700BA lea ecx, [esp+0x84]
    Push(c, c.ecx);  // 001700C1 push ecx
    c.edx = c.esp + 0x7Cu;  // 001700C2 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 001700C6 push edx
    Push(c, c.ebp);  // 001700C7 push ebp
    CallAt(c, 0x0011DB20, 0x001700CD);  // 001700C8 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 001700CD add esp, 0x04
    if (c.eax == 0) {  // 001700D2 jnz 0x001700D9
        c.eax = 0x922E94u;  // 001700D4 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 001700D9 push 0x30B1C2
    c.ecx = c.eax;  // 001700DE mov ecx, eax
    CallAt(c, 0x0045CD50, 0x001700E5);  // 001700E0 call 0x0045CD50
    c.esi = c.eax;  // 001700E5 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 001700E7 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 001700EA lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 001700EF jb 0x001700FD
        c.eax = c.edi + 0x3u;  // 001700F1 lea eax, [edi+0x03]
        Push(c, c.eax);  // 001700F4 push eax
        Push(c, c.edi);  // 001700F5 push edi
        c.ecx = c.esi;  // 001700F6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001700FD);  // 001700F8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001700FD mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001700FF mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 00170102 push ecx
    c.ecx = c.esp;  // 00170103 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00170105 mov [esp+0x2C], esp
    Push(c, 0x16F040u);  // 00170109 push 0x16F040
    Push(c, 0x0u);  // 0017010E push 0x00
    Push(c, 0x0u);  // 00170110 push 0x00
    c.eax = c.eax + c.ebx;  // 00170112 add eax, ebx
    Push(c, 0x0u);  // 00170114 push 0x00
    Push(c, 0x0u);  // 00170116 push 0x00
    W32(c.ecx, c.edx);  // 00170118 mov [ecx], edx
    CallAt(c, 0x0017B2F0, 0x0017011F);  // 0017011A call 0x0017B2F0
    c.ebp = R32(c.esp + 0x48u);  // 0017011F mov ebp, [esp+0x48]
    c.esp = c.esp + 0x30u;  // 00170123 add esp, 0x30
    W32(c.esp + 0x10u, c.ebp);  // 00170126 mov [esp+0x10], ebp
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0017012A movss xmm0, dword ptr [esp+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00170137 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0017013B jp 0x00170159
        Push(c, 0x3F000000u);  // 0017013D push 0x3F000000
        CallAt(c, R32(0x922230u), 0x00170148);  // 00170142 call [0x00922230]
        { uint32_t ea = (uint32_t)(0x83EC24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00170148 fadd [0x0083EC24]
        c.esp = c.esp + 0x4u;  // 0017014E add esp, 0x04
        FstpF(c, c.esp + 0x70u);  // 00170151 fstp [esp+0x70]
        c.ebp = R32(c.esp + 0x70u);  // 00170155 mov ebp, [esp+0x70]
    }
    c.eax = R32(c.esp + 0x6Cu);  // 00170159 mov eax, [esp+0x6C]
    c.esi = R32(c.esp + 0x68u);  // 0017015D mov esi, [esp+0x68]
    c.eax = c.eax - 1u;  // 00170161 dec eax
    Push(c, c.ecx);  // 00170162 push ecx
    W32(c.esp + 0x70u, c.eax);  // 00170163 mov [esp+0x70], eax
    c.eax = c.esp;  // 00170167 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00170169 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0017016D mov [eax], esi
    CallAt(c, 0x0012BE10, 0x00170174);  // 0017016F call 0x0012BE10
    c.ecx = R32(c.eax);  // 00170174 mov ecx, [eax]
    c.ecx = c.ecx - 1u;  // 00170176 dec ecx
    Push(c, c.esi);  // 00170177 push esi
    W32(c.eax, c.ecx);  // 00170178 mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x0017017F);  // 0017017A call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 0017017F add esp, 0x08
    if (c.eax == 0) {  // 00170184 jnz 0x0017018B
        c.eax = 0x922E94u;  // 00170186 mov eax, 0x922E94
    }
    Push(c, 0x30B1C2u);  // 0017018B push 0x30B1C2
    c.ecx = c.eax;  // 00170190 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00170197);  // 00170192 call 0x0045CD50
    c.esi = c.eax;  // 00170197 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 00170199 mov ecx, [esi+0x08]
    c.eax = c.edi - 0x1u;  // 0017019C lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 001701A1 jb 0x001701AF
        c.eax = c.edi + 0x3u;  // 001701A3 lea eax, [edi+0x03]
        Push(c, c.eax);  // 001701A6 push eax
        Push(c, c.edi);  // 001701A7 push edi
        c.ecx = c.esi;  // 001701A8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x001701AF);  // 001701AA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 001701AF mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 001701B1 mov edx, [eax+ebx*1]
    Push(c, c.ecx);  // 001701B4 push ecx
    c.eax = c.eax + c.ebx;  // 001701B5 add eax, ebx
    c.ecx = c.esp;  // 001701B7 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 001701B9 mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 001701BD mov [ecx], edx
    CallAt(c, 0x00129210, 0x001701C4);  // 001701BF call 0x00129210
    Push(c, c.ebp);  // 001701C4 push ebp
    W32(c.eax, 0x1u);  // 001701C5 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011E4F0, 0x001701D0);  // 001701CB call 0x0011E4F0
    c.ebp = R32(c.esp + 0x70u);  // 001701D0 mov ebp, [esp+0x70]
    c.esp = c.esp + 0x8u;  // 001701D4 add esp, 0x08
loc_001701D7:
    c.edi = c.edi + 1u;  // 001701D7 inc edi
    c.ebx = c.ebx + 0x4u;  // 001701D8 add ebx, 0x04
    goto loc_0016FD20;  // 001701DB jmp 0x0016FD20
loc_001701E0:
    c.ecx = R32(c.esp + 0x58u);  // 001701E0 mov ecx, [esp+0x58]
    c.edi = Pop(c);  // 001701E4 pop edi
    c.esi = Pop(c);  // 001701E5 pop esi
    c.ebp = Pop(c);  // 001701E6 pop ebp
    W32(c.fs_base, c.ecx);  // 001701E7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 001701EE pop ebx
    c.esp = c.esp + 0x54u;  // 001701EF add esp, 0x54
    return Ret(c);  // 001701F2 ret
}

// BroScr_MortarGroupShuffledLoop (00170A90): (the mortars, the notify that ends it, the waits) a group of mortars that goes off over and over: their order shuffled (IntArray_SwapPairs), and each one set off by its thread with a random wait after it
void BroScr_MortarGroupShuffledLoop(X86Context& c) {
    bool f_170B49 = false;
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00170A90 push 0xFFFFFFFF
    Push(c, 0x36EAD3u);  // 00170A92 push 0x36EAD3
    c.eax = R32(c.fs_base);  // 00170A97 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00170A9D push eax
    W32(c.fs_base, c.esp);  // 00170A9E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x9Cu;  // 00170AA5 sub esp, 0x9C
    Push(c, c.ebx);  // 00170AAB push ebx
    Push(c, c.ebp);  // 00170AAC push ebp
    Push(c, c.esi);  // 00170AAD push esi
    Push(c, c.edi);  // 00170AAE push edi
    c.edi = 0u;  // 00170AAF xor edi, edi
    W32(c.esp + 0xB4u, c.edi);  // 00170AB1 mov [esp+0xB4], edi
    W32(c.esp + 0x10u, c.edi);  // 00170AB8 mov [esp+0x10], edi
    W32(c.esp + 0x14u, c.edi);  // 00170ABC mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 00170AC0 mov [esp+0x18], edi
    W32(c.esp + 0x78u, c.edi);  // 00170AC4 mov [esp+0x78], edi
    W32(c.esp + 0x7Cu, c.edi);  // 00170AC8 mov [esp+0x7C], edi
    W32(c.esp + 0x80u, c.edi);  // 00170ACC mov [esp+0x80], edi
    LoadSS(c, 0, R32(0x922EACu));  // 00170AD3 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0xCCu);  // 00170ADB mov ecx, [esp+0xCC]
    ua = c.ecx; ub = R32(0x922EB4u);
    W8(c.esp + 0xB4u, uint8_t(0x2u));  // 00170AE8 mov byte ptr [esp+0xB4], 0x02
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00170AF0 movss [esp+0x48], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00170AF6 movss [esp+0x30], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00170AFC movss [esp+0x40], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00170B02 movss [esp+0x38], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00170B08 movss [esp+0x24], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00170B0E movss [esp+0x2C], xmm0
    if (ua == ub) goto loc_00170B33;  // 00170B14 jz 0x00170B33
    c.eax = R32(0x922EE0u);  // 00170B16 mov eax, [0x00922EE0]
    if (c.eax != c.edi) {  // 00170B1D jz 0x00170B24
        c.eax = c.eax + 0x4u;  // 00170B1F add eax, 0x04
        goto loc_00170B26;  // 00170B22 jmp 0x00170B26
    }
    c.eax = 0u;  // 00170B24 xor eax, eax
loc_00170B26:
    c.eax = R32(c.eax);  // 00170B26 mov eax, [eax]
    Push(c, c.ecx);  // 00170B28 push ecx
    Push(c, c.eax);  // 00170B29 push eax
    CallAt(c, R32(0x922188u), 0x00170B30);  // 00170B2A call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00170B30 add esp, 0x08
loc_00170B33:
    c.ebx = R32(c.esp + 0xC8u);  // 00170B33 mov ebx, [esp+0xC8]
    c.esi = 0u;  // 00170B3A xor esi, esi
    if (int32_t(c.ebx) <= int32_t(c.edi)) goto loc_00170BAE;  // 00170B3E jle 0x00170BAE
    c.ebp = R32(c.esp + 0xC0u);  // 00170B40 mov ebp, [esp+0xC0]
    f_170B49 = c.esi < c.ebx;  // 00170B47 cmp esi, ebx (the flags 00170B49 uses)
loc_00170B49:
    if (!(f_170B49)) {  // 00170B49 jb 0x00170B6D
        c.eax = c.esi + 0x1u;  // 00170B4B lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 00170B4E lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 00170B51 push ecx
        Push(c, c.eax);  // 00170B52 push eax
        c.ecx = c.esp + 0xC8u;  // 00170B53 lea ecx, [esp+0xC8]
        CallAt(c, 0x00015A90, 0x00170B5F);  // 00170B5A call 0x00015A90
        c.ebp = R32(c.esp + 0xC0u);  // 00170B5F mov ebp, [esp+0xC0]
        c.ebx = R32(c.esp + 0xC8u);  // 00170B66 mov ebx, [esp+0xC8]
    }
    c.edi = R32(c.ebp + c.esi * 4);  // 00170B6D mov edi, [ebp+esi*4]
    Push(c, 0xCu);  // 00170B71 push 0x0C
    CallAt(c, R32(0x922928u), 0x00170B79);  // 00170B73 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00170B79 add esp, 0x04
    if (c.eax != 0) {  // 00170B7E jz 0x00170B92
        W32(c.eax, 0x7F5BA0u);  // 00170B80 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x149F60u);  // 00170B86 mov dword ptr [eax+0x04], 0x149F60
        W32(c.eax + 0x8u, c.edi);  // 00170B8D mov [eax+0x08], edi
        goto loc_00170B94;  // 00170B90 jmp 0x00170B94
    }
    c.eax = 0u;  // 00170B92 xor eax, eax
loc_00170B94:
    Push(c, 0x0u);  // 00170B94 push 0x00
    Push(c, c.eax);  // 00170B96 push eax
    Push(c, c.edi);  // 00170B97 push edi
    Push(c, 0x0u);  // 00170B98 push 0x00
    Push(c, 0x0u);  // 00170B9A push 0x00
    Push(c, 0x0u);  // 00170B9C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00170BA4);  // 00170B9E call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00170BA4 add esp, 0x18
    c.esi = c.esi + 1u;  // 00170BA7 inc esi
    f_170B49 = c.esi < c.ebx;  // 00170BA8 cmp esi, ebx (the flags 00170B49 uses)
    if (int32_t(c.esi) < int32_t(c.ebx)) goto loc_00170B49;  // 00170BAA jl 0x00170B49
    c.edi = 0u;  // 00170BAC xor edi, edi
loc_00170BAE:
    c.ebp = R32(c.esp + 0xD0u);  // 00170BAE mov ebp, [esp+0xD0]
loc_00170BB5:
    Push(c, 0x3DCCCCCDu);  // 00170BB5 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00170BBF);  // 00170BBA call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00170BBF add esp, 0x04
    c.edx = c.esp + 0xC0u;  // 00170BC2 lea edx, [esp+0xC0]
    Push(c, c.edx);  // 00170BC9 push edx
    c.ecx = c.esp + 0x14u;  // 00170BCA lea ecx, [esp+0x14]
    CallAt(c, 0x0045C270, 0x00170BD3);  // 00170BCE call 0x0045C270
    c.esi = R32(0x922EE0u);  // 00170BD3 mov esi, [0x00922EE0]
    c.eax = c.esp + 0xD0u;  // 00170BD9 lea eax, [esp+0xD0]
    Push(c, c.eax);  // 00170BE0 push eax
    c.ecx = c.esp + 0x48u;  // 00170BE1 lea ecx, [esp+0x48]
    c.esi = c.esi + 0x71Cu;  // 00170BE5 add esi, 0x71C
    Push(c, c.ecx);  // 00170BEB push ecx
    c.ecx = c.esi;  // 00170BEC mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170BF3);  // 00170BEE call 0x0045E6D0
    c.eax = R32(c.esp + 0x44u);  // 00170BF3 mov eax, [esp+0x44]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170BFA jnz 0x00170C24
        c.edx = R32(0x922EC0u);  // 00170BFC mov edx, [0x00922EC0]
        c.eax = c.esp + 0x50u;  // 00170C02 lea eax, [esp+0x50]
        Push(c, c.eax);  // 00170C06 push eax
        c.ecx = c.esp + 0x98u;  // 00170C07 lea ecx, [esp+0x98]
        Push(c, c.ecx);  // 00170C0E push ecx
        c.ecx = c.esi;  // 00170C0F mov ecx, esi
        W32(c.esp + 0x58u, c.ebp);  // 00170C11 mov [esp+0x58], ebp
        W32(c.esp + 0x5Cu, c.edx);  // 00170C15 mov [esp+0x5C], edx
        CallAt(c, 0x004608A0, 0x00170C1E);  // 00170C19 call 0x004608A0
        c.eax = R32(c.eax);  // 00170C1E mov eax, [eax]
        W32(c.esp + 0x44u, c.eax);  // 00170C20 mov [esp+0x44], eax
    }
    if (int32_t(R32(c.eax + 0xCu)) <= int32_t(c.edi)) goto loc_00170DD3;  // 00170C27 jle 0x00170DD3
    c.esi = R32(0x922EE0u);  // 00170C2D mov esi, [0x00922EE0]
    c.edx = c.esp + 0xD0u;  // 00170C33 lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00170C3A push edx
    c.eax = c.esp + 0x2Cu;  // 00170C3B lea eax, [esp+0x2C]
    c.esi = c.esi + 0x71Cu;  // 00170C3F add esi, 0x71C
    Push(c, c.eax);  // 00170C45 push eax
    c.ecx = c.esi;  // 00170C46 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170C4D);  // 00170C48 call 0x0045E6D0
    c.eax = R32(c.esp + 0x28u);  // 00170C4D mov eax, [esp+0x28]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170C54 jnz 0x00170C7E
        c.ecx = R32(0x922EC0u);  // 00170C56 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x68u;  // 00170C5C lea edx, [esp+0x68]
        Push(c, c.edx);  // 00170C60 push edx
        c.eax = c.esp + 0x88u;  // 00170C61 lea eax, [esp+0x88]
        W32(c.esp + 0x70u, c.ecx);  // 00170C68 mov [esp+0x70], ecx
        Push(c, c.eax);  // 00170C6C push eax
        c.ecx = c.esi;  // 00170C6D mov ecx, esi
        W32(c.esp + 0x70u, c.ebp);  // 00170C6F mov [esp+0x70], ebp
        CallAt(c, 0x004608A0, 0x00170C78);  // 00170C73 call 0x004608A0
        c.eax = R32(c.eax);  // 00170C78 mov eax, [eax]
        W32(c.esp + 0x28u, c.eax);  // 00170C7A mov [esp+0x28], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00170C7E mov eax, [eax+0x0C]
    Push(c, c.eax);  // 00170C81 push eax
    CallAt(c, R32(0x92222Cu), 0x00170C88);  // 00170C82 call [0x0092222C]
    c.esp = c.esp + 0x4u;  // 00170C88 add esp, 0x04
    c.eax = c.eax + 1u;  // 00170C8B inc eax
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_00170DD3;  // 00170C8E jle 0x00170DD3
    c.ecx = c.esp + 0x10u;  // 00170C94 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00170C98 push ecx
    CallAt(c, 0x001A95E0, 0x00170C9E);  // 00170C99 call 0x001A95E0
    c.esp = c.esp + 0x4u;  // 00170C9E add esp, 0x04
loc_00170CA1:
    c.esi = R32(0x922EE0u);  // 00170CA1 mov esi, [0x00922EE0]
    c.edx = c.esp + 0xD0u;  // 00170CA7 lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00170CAE push edx
    c.eax = c.esp + 0x50u;  // 00170CAF lea eax, [esp+0x50]
    c.esi = c.esi + 0x71Cu;  // 00170CB3 add esi, 0x71C
    Push(c, c.eax);  // 00170CB9 push eax
    c.ecx = c.esi;  // 00170CBA mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170CC1);  // 00170CBC call 0x0045E6D0
    c.eax = R32(c.esp + 0x4Cu);  // 00170CC1 mov eax, [esp+0x4C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170CC8 jnz 0x00170CF2
        c.ecx = R32(0x922EC0u);  // 00170CCA mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x70u;  // 00170CD0 lea edx, [esp+0x70]
        Push(c, c.edx);  // 00170CD4 push edx
        c.eax = c.esp + 0xA8u;  // 00170CD5 lea eax, [esp+0xA8]
        W32(c.esp + 0x78u, c.ecx);  // 00170CDC mov [esp+0x78], ecx
        Push(c, c.eax);  // 00170CE0 push eax
        c.ecx = c.esi;  // 00170CE1 mov ecx, esi
        W32(c.esp + 0x78u, c.ebp);  // 00170CE3 mov [esp+0x78], ebp
        CallAt(c, 0x004608A0, 0x00170CEC);  // 00170CE7 call 0x004608A0
        c.eax = R32(c.eax);  // 00170CEC mov eax, [eax]
        W32(c.esp + 0x4Cu, c.eax);  // 00170CEE mov [esp+0x4C], eax
    }
    if (int32_t(c.edi) >= int32_t(R32(c.eax + 0xCu))) goto loc_00170DAB;  // 00170CF5 jnl 0x00170DAB
    if (c.edi < R32(c.esp + 0x18u)) {  // 00170CFF jnb 0x00170D0A
        c.ecx = R32(c.esp + 0x10u);  // 00170D01 mov ecx, [esp+0x10]
        c.eax = c.ecx + c.edi * 4;  // 00170D05 lea eax, [ecx+edi*4]
        goto loc_00170D22;  // 00170D08 jmp 0x00170D22
    }
    c.eax = c.edi + 0x1u;  // 00170D0A lea eax, [edi+0x01]
    c.edx = c.eax + 0x3u;  // 00170D0D lea edx, [eax+0x03]
    Push(c, c.edx);  // 00170D10 push edx
    Push(c, c.eax);  // 00170D11 push eax
    c.ecx = c.esp + 0x18u;  // 00170D12 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00170D1B);  // 00170D16 call 0x00015A90
    c.eax = R32(c.esp + 0x10u);  // 00170D1B mov eax, [esp+0x10]
    c.eax = c.eax + c.edi * 4;  // 00170D1F lea eax, [eax+edi*4]
loc_00170D22:
    c.esi = R32(c.eax);  // 00170D22 mov esi, [eax]
    Push(c, 0x28u);  // 00170D24 push 0x28
    CallAt(c, R32(0x922928u), 0x00170D2C);  // 00170D26 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00170D2C add esp, 0x04
    if (c.eax != 0) {  // 00170D31 jz 0x00170D72
        c.ecx = R32(c.esp + 0x48u);  // 00170D33 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x30u);  // 00170D37 mov edx, [esp+0x30]
        W32(c.eax, 0x7F4B18u);  // 00170D3B mov dword ptr [eax], 0x7F4B18
        W32(c.eax + 0x4u, 0x1705A0u);  // 00170D41 mov dword ptr [eax+0x04], 0x1705A0
        W32(c.eax + 0x8u, c.esi);  // 00170D48 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00170D4B mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 00170D4E mov ecx, [esp+0x40]
        W32(c.eax + 0x10u, c.edx);  // 00170D52 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x38u);  // 00170D55 mov edx, [esp+0x38]
        W32(c.eax + 0x14u, c.ecx);  // 00170D59 mov [eax+0x14], ecx
        c.ecx = R32(c.esp + 0x24u);  // 00170D5C mov ecx, [esp+0x24]
        W32(c.eax + 0x18u, c.edx);  // 00170D60 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 00170D63 mov edx, [esp+0x2C]
        W32(c.eax + 0x1Cu, c.ecx);  // 00170D67 mov [eax+0x1C], ecx
        W32(c.eax + 0x20u, c.edx);  // 00170D6A mov [eax+0x20], edx
        W32(c.eax + 0x24u, c.ebp);  // 00170D6D mov [eax+0x24], ebp
        goto loc_00170D74;  // 00170D70 jmp 0x00170D74
    }
    c.eax = 0u;  // 00170D72 xor eax, eax
loc_00170D74:
    Push(c, 0x0u);  // 00170D74 push 0x00
    Push(c, c.eax);  // 00170D76 push eax
    Push(c, c.esi);  // 00170D77 push esi
    Push(c, 0x0u);  // 00170D78 push 0x00
    Push(c, 0x0u);  // 00170D7A push 0x00
    Push(c, 0x0u);  // 00170D7C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00170D84);  // 00170D7E call [0x0092216C]
    Push(c, 0x3F000000u);  // 00170D84 push 0x3F000000
    Push(c, 0x3D4CCCCDu);  // 00170D89 push 0x3D4CCCCD
    CallAt(c, R32(0x922238u), 0x00170D94);  // 00170D8E call [0x00922238]
    FstpF(c, c.esp + 0x3Cu);  // 00170D94 fstp [esp+0x3C]
    c.eax = R32(c.esp + 0x3Cu);  // 00170D98 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 00170D9C push eax
    CallAt(c, 0x0011E4F0, 0x00170DA2);  // 00170D9D call 0x0011E4F0
    c.esp = c.esp + 0x24u;  // 00170DA2 add esp, 0x24
    c.edi = c.edi + 1u;  // 00170DA5 inc edi
    goto loc_00170CA1;  // 00170DA6 jmp 0x00170CA1
loc_00170DAB:
    Push(c, 0x3F000000u);  // 00170DAB push 0x3F000000
    Push(c, 0x3DCCCCCDu);  // 00170DB0 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00170DBB);  // 00170DB5 call [0x00922238]
    FstpF(c, c.esp + 0x24u);  // 00170DBB fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 00170DBF mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00170DC3 push ecx
    CallAt(c, 0x0011E4F0, 0x00170DC9);  // 00170DC4 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 00170DC9 add esp, 0x0C
    c.edi = 0u;  // 00170DCC xor edi, edi
    goto loc_00170BB5;  // 00170DCE jmp 0x00170BB5
loc_00170DD3:
    c.edx = c.esp + 0x10u;  // 00170DD3 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00170DD7 push edx
    CallAt(c, 0x001A95E0, 0x00170DDD);  // 00170DD8 call 0x001A95E0
    c.eax = R32(c.esp + 0x1Cu);  // 00170DDD mov eax, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00170DE1 add esp, 0x04
    if (int32_t(c.eax) <= int32_t(c.edi)) goto loc_00170BB5;  // 00170DE6 jle 0x00170BB5
    W32(c.esp + 0x20u, c.edi);  // 00170DEC mov [esp+0x20], edi
    c.ebx = 0x1u;  // 00170DF0 mov ebx, 0x01
loc_00170DF5:
    c.esi = c.ebx - 0x1u;  // 00170DF5 lea esi, [ebx-0x01]
    if (c.esi < c.eax) {  // 00170DFA jnb 0x00170E04
        c.eax = R32(c.esp + 0x10u);  // 00170DFC mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00170E00 add eax, edi
        goto loc_00170E19;  // 00170E02 jmp 0x00170E19
    }
    c.ecx = c.ebx + 0x3u;  // 00170E04 lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 00170E07 push ecx
    Push(c, c.ebx);  // 00170E08 push ebx
    c.ecx = c.esp + 0x18u;  // 00170E09 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00170E12);  // 00170E0D call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00170E12 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00170E16 lea eax, [edi+edx*1]
loc_00170E19:
    c.eax = R32(c.eax);  // 00170E19 mov eax, [eax]
    Push(c, c.eax);  // 00170E1B push eax
    CallAt(c, R32(0x922214u), 0x00170E22);  // 00170E1C call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00170E22 add esp, 0x04
    if (c.eax == 0) goto loc_00170F8E;  // 00170E27 jz 0x00170F8E
    if (c.esi < R32(c.esp + 0x18u)) {  // 00170E31 jnb 0x00170E3B
        c.eax = R32(c.esp + 0x10u);  // 00170E33 mov eax, [esp+0x10]
        c.eax = c.eax + c.edi;  // 00170E37 add eax, edi
        goto loc_00170E50;  // 00170E39 jmp 0x00170E50
    }
    c.ecx = c.ebx + 0x3u;  // 00170E3B lea ecx, [ebx+0x03]
    Push(c, c.ecx);  // 00170E3E push ecx
    Push(c, c.ebx);  // 00170E3F push ebx
    c.ecx = c.esp + 0x18u;  // 00170E40 lea ecx, [esp+0x18]
    CallAt(c, 0x00015A90, 0x00170E49);  // 00170E44 call 0x00015A90
    c.edx = R32(c.esp + 0x10u);  // 00170E49 mov edx, [esp+0x10]
    c.eax = c.edi + c.edx * 1;  // 00170E4D lea eax, [edi+edx*1]
loc_00170E50:
    c.esi = R32(c.eax);  // 00170E50 mov esi, [eax]
    Push(c, 0x28u);  // 00170E52 push 0x28
    CallAt(c, R32(0x922928u), 0x00170E5A);  // 00170E54 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00170E5A add esp, 0x04
    if (c.eax != 0) {  // 00170E5F jz 0x00170EA0
        c.ecx = R32(c.esp + 0x48u);  // 00170E61 mov ecx, [esp+0x48]
        c.edx = R32(c.esp + 0x30u);  // 00170E65 mov edx, [esp+0x30]
        W32(c.eax, 0x7F4B18u);  // 00170E69 mov dword ptr [eax], 0x7F4B18
        W32(c.eax + 0x4u, 0x1705A0u);  // 00170E6F mov dword ptr [eax+0x04], 0x1705A0
        W32(c.eax + 0x8u, c.esi);  // 00170E76 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00170E79 mov [eax+0x0C], ecx
        c.ecx = R32(c.esp + 0x40u);  // 00170E7C mov ecx, [esp+0x40]
        W32(c.eax + 0x10u, c.edx);  // 00170E80 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x38u);  // 00170E83 mov edx, [esp+0x38]
        W32(c.eax + 0x14u, c.ecx);  // 00170E87 mov [eax+0x14], ecx
        c.ecx = R32(c.esp + 0x24u);  // 00170E8A mov ecx, [esp+0x24]
        W32(c.eax + 0x18u, c.edx);  // 00170E8E mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 00170E91 mov edx, [esp+0x2C]
        W32(c.eax + 0x1Cu, c.ecx);  // 00170E95 mov [eax+0x1C], ecx
        W32(c.eax + 0x20u, c.edx);  // 00170E98 mov [eax+0x20], edx
        W32(c.eax + 0x24u, c.ebp);  // 00170E9B mov [eax+0x24], ebp
        goto loc_00170EA2;  // 00170E9E jmp 0x00170EA2
    }
    c.eax = 0u;  // 00170EA0 xor eax, eax
loc_00170EA2:
    Push(c, 0x0u);  // 00170EA2 push 0x00
    Push(c, c.eax);  // 00170EA4 push eax
    Push(c, c.esi);  // 00170EA5 push esi
    Push(c, 0x0u);  // 00170EA6 push 0x00
    Push(c, 0x0u);  // 00170EA8 push 0x00
    Push(c, 0x0u);  // 00170EAA push 0x00
    CallAt(c, R32(0x92216Cu), 0x00170EB2);  // 00170EAC call [0x0092216C]
    c.esi = R32(0x922EE0u);  // 00170EB2 mov esi, [0x00922EE0]
    c.esp = c.esp + 0x18u;  // 00170EB8 add esp, 0x18
    c.eax = c.esp + 0xD0u;  // 00170EBB lea eax, [esp+0xD0]
    Push(c, c.eax);  // 00170EC2 push eax
    c.ecx = c.esp + 0x38u;  // 00170EC3 lea ecx, [esp+0x38]
    c.esi = c.esi + 0x208u;  // 00170EC7 add esi, 0x208
    Push(c, c.ecx);  // 00170ECD push ecx
    c.ecx = c.esi;  // 00170ECE mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170ED5);  // 00170ED0 call 0x0045E6D0
    c.eax = R32(c.esp + 0x34u);  // 00170ED5 mov eax, [esp+0x34]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170EDC jnz 0x00170F06
        c.edx = R32(0x922EC0u);  // 00170EDE mov edx, [0x00922EC0]
        c.eax = c.esp + 0x60u;  // 00170EE4 lea eax, [esp+0x60]
        Push(c, c.eax);  // 00170EE8 push eax
        c.ecx = c.esp + 0xA0u;  // 00170EE9 lea ecx, [esp+0xA0]
        Push(c, c.ecx);  // 00170EF0 push ecx
        c.ecx = c.esi;  // 00170EF1 mov ecx, esi
        W32(c.esp + 0x68u, c.ebp);  // 00170EF3 mov [esp+0x68], ebp
        W32(c.esp + 0x6Cu, c.edx);  // 00170EF7 mov [esp+0x6C], edx
        CallAt(c, 0x004608A0, 0x00170F00);  // 00170EFB call 0x004608A0
        c.eax = R32(c.eax);  // 00170F00 mov eax, [eax]
        W32(c.esp + 0x34u, c.eax);  // 00170F02 mov [esp+0x34], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 00170F06 mov edi, [eax+0x0C]
    c.esi = R32(0x922EE0u);  // 00170F09 mov esi, [0x00922EE0]
    c.edx = c.esp + 0xD0u;  // 00170F0F lea edx, [esp+0xD0]
    Push(c, c.edx);  // 00170F16 push edx
    c.eax = c.esp + 0x40u;  // 00170F17 lea eax, [esp+0x40]
    c.esi = c.esi + 0x2E8u;  // 00170F1B add esi, 0x2E8
    Push(c, c.eax);  // 00170F21 push eax
    c.ecx = c.esi;  // 00170F22 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x00170F29);  // 00170F24 call 0x0045E6D0
    c.eax = R32(c.esp + 0x3Cu);  // 00170F29 mov eax, [esp+0x3C]
    if (c.eax == R32(c.esi + 0x8u)) {  // 00170F30 jnz 0x00170F5A
        c.ecx = R32(0x922EC0u);  // 00170F32 mov ecx, [0x00922EC0]
        c.edx = c.esp + 0x58u;  // 00170F38 lea edx, [esp+0x58]
        Push(c, c.edx);  // 00170F3C push edx
        c.eax = c.esp + 0x90u;  // 00170F3D lea eax, [esp+0x90]
        W32(c.esp + 0x60u, c.ecx);  // 00170F44 mov [esp+0x60], ecx
        Push(c, c.eax);  // 00170F48 push eax
        c.ecx = c.esi;  // 00170F49 mov ecx, esi
        W32(c.esp + 0x60u, c.ebp);  // 00170F4B mov [esp+0x60], ebp
        CallAt(c, 0x004608A0, 0x00170F54);  // 00170F4F call 0x004608A0
        c.eax = R32(c.eax);  // 00170F54 mov eax, [eax]
        W32(c.esp + 0x3Cu, c.eax);  // 00170F56 mov [esp+0x3C], eax
    }
    c.eax = R32(c.eax + 0xCu);  // 00170F5A mov eax, [eax+0x0C]
    c.esp = c.esp - 0x8u;  // 00170F5D sub esp, 0x08
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 00170F60 cvtsi2ss xmm0, edi
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00170F64 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00170F6A cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 00170F6E movss [esp], xmm0
    CallAt(c, R32(0x922238u), 0x00170F79);  // 00170F73 call [0x00922238]
    FstpF(c, c.esp + 0x24u);  // 00170F79 fstp [esp+0x24]
    c.ecx = R32(c.esp + 0x24u);  // 00170F7D mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 00170F81 push ecx
    CallAt(c, 0x0011E4F0, 0x00170F87);  // 00170F82 call 0x0011E4F0
    c.edi = R32(c.esp + 0x2Cu);  // 00170F87 mov edi, [esp+0x2C]
    c.esp = c.esp + 0xCu;  // 00170F8B add esp, 0x0C
loc_00170F8E:
    c.eax = R32(c.esp + 0x18u);  // 00170F8E mov eax, [esp+0x18]
    c.ebx = c.ebx + 1u;  // 00170F92 inc ebx
    c.edi = c.edi + 0x4u;  // 00170F93 add edi, 0x04
    c.edx = c.ebx - 0x1u;  // 00170F96 lea edx, [ebx-0x01]
    ua = c.edx; ub = c.eax;
    W32(c.esp + 0x20u, c.edi);  // 00170F9B mov [esp+0x20], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_00170DF5;  // 00170F9F jl 0x00170DF5
    c.edi = 0u;  // 00170FA5 xor edi, edi
    goto loc_00170BB5;  // 00170FA7 jmp 0x00170BB5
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
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 0017113C mulss xmm0, [esp+0x18]
    c.eax = R32(c.ebp + 0x10u);  // 00171142 mov eax, [ebp+0x10]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00171145 movss [esp+0x1C], xmm0
    W32(c.esp + 0x14u, c.eax);  // 0017114B mov [esp+0x14], eax
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 0017114F movss xmm0, dword ptr [esp+0x14]
    W32(c.esp + 0x18u, c.eax);  // 00171155 mov [esp+0x18], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00171159 mov eax, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x18u);  // 0017115D mulss xmm0, [esp+0x18]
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

// BroScr_DroneDeathThink (00171970): (a trigger, its settings) a group of drones spawned again and again: its spawners gathered (Scr_GetArgStrings), some left out by no_shrimps and using_shrimps, and for each a drone's thread started with the settings max_death_delay, min_death_delay, max_delay and min_delay, with waits, until just_delete is set
void BroScr_DroneDeathThink(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00171970 push 0xFFFFFFFF
    Push(c, 0x36EB1Fu);  // 00171972 push 0x36EB1F
    c.eax = R32(c.fs_base);  // 00171977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017197D push eax
    W32(c.fs_base, c.esp);  // 0017197E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00171985 sub esp, 0x28
    Push(c, c.ebx);  // 00171988 push ebx
    Push(c, c.ebp);  // 00171989 push ebp
    Push(c, c.esi);  // 0017198A push esi
    Push(c, c.edi);  // 0017198B push edi
    c.edi = 0u;  // 0017198C xor edi, edi
    W32(c.esp + 0x40u, c.edi);  // 0017198E mov [esp+0x40], edi
    W32(c.esp + 0x2Cu, c.edi);  // 00171992 mov [esp+0x2C], edi
    W32(c.esp + 0x30u, c.edi);  // 00171996 mov [esp+0x30], edi
    W32(c.esp + 0x34u, c.edi);  // 0017199A mov [esp+0x34], edi
    Push(c, c.edi);  // 0017199E push edi
    c.ecx = c.esp + 0x30u;  // 0017199F lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 001719A3 push ecx
    c.eax = 0xD786B4Cu;  // 001719A4 mov eax, 0xD786B4C
    Push(c, c.eax);  // 001719A9 push eax
    c.edx = c.esp + 0x58u;  // 001719AA lea edx, [esp+0x58]
    Push(c, c.edx);  // 001719AE push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 001719AF mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011F5D0, 0x001719B9);  // 001719B4 call 0x0011F5D0
    c.eax = R32(c.esp + 0x40u);  // 001719B9 mov eax, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 001719BD add esp, 0x10
    if (c.eax == c.edi) goto loc_00171EB9;  // 001719C2 jz 0x00171EB9
    if (int32_t(R32(c.esp + 0x34u)) < int32_t(0x1u)) goto loc_00171EB9;  // 001719CD jl 0x00171EB9
    c.eax = R32(0x922EC0u);  // 001719D3 mov eax, [0x00922EC0]
    Push(c, 0x7F4CA4u);  // 001719D8 push 0x7F4CA4
    W32(c.esp + 0x18u, c.eax);  // 001719DD mov [esp+0x18], eax
    CallAt(c, R32(0x9222DCu), 0x001719E7);  // 001719E1 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 001719E7 add esp, 0x04
    if (int32_t(c.eax) > 0) {  // 001719EC jle 0x00171A22
        if (R32(c.esp + 0x34u) <= c.edi) {  // 001719F2 jnbe 0x00171A01
            Push(c, 0x4u);  // 001719F4 push 0x04
            Push(c, 0x1u);  // 001719F6 push 0x01
            c.ecx = c.esp + 0x34u;  // 001719F8 lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x00171A01);  // 001719FC call 0x00015A90
        }
        Push(c, c.ecx);  // 00171A01 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00171A02 mov ecx, [esp+0x30]
        c.edx = R32(c.ecx);  // 00171A06 mov edx, [ecx]
        c.eax = c.esp;  // 00171A08 mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00171A0A mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 00171A0E mov [eax], edx
        CallAt(c, 0x001292B0, 0x00171A15);  // 00171A10 call 0x001292B0
        c.ecx = R32(c.eax);  // 00171A15 mov ecx, [eax]
        c.esp = c.esp + 0x4u;  // 00171A17 add esp, 0x04
        if (c.ecx == c.edi) goto loc_00171EB9;  // 00171A1C jz 0x00171EB9
    }
    if (R32(c.esp + 0x34u) <= c.edi) {  // 00171A26 jnbe 0x00171A35
        Push(c, 0x4u);  // 00171A28 push 0x04
        Push(c, 0x1u);  // 00171A2A push 0x01
        c.ecx = c.esp + 0x34u;  // 00171A2C lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00171A35);  // 00171A30 call 0x00015A90
    }
    Push(c, c.ecx);  // 00171A35 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00171A36 mov ecx, [esp+0x30]
    c.edx = R32(c.ecx);  // 00171A3A mov edx, [ecx]
    c.eax = c.esp;  // 00171A3C mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00171A3E mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 00171A42 mov [eax], edx
    CallAt(c, 0x001292B0, 0x00171A49);  // 00171A44 call 0x001292B0
    c.ecx = R32(c.eax);  // 00171A49 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 00171A4B add esp, 0x04
    if (c.ecx != c.edi) {  // 00171A50 jz 0x00171A87
        if (R32(c.esp + 0x34u) <= c.edi) {  // 00171A56 jnbe 0x00171A65
            Push(c, 0x4u);  // 00171A58 push 0x04
            Push(c, 0x1u);  // 00171A5A push 0x01
            c.ecx = c.esp + 0x34u;  // 00171A5C lea ecx, [esp+0x34]
            CallAt(c, 0x00015A90, 0x00171A65);  // 00171A60 call 0x00015A90
        }
        Push(c, c.ecx);  // 00171A65 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 00171A66 mov ecx, [esp+0x30]
        c.edx = R32(c.ecx);  // 00171A6A mov edx, [ecx]
        c.eax = c.esp;  // 00171A6C mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 00171A6E mov [esp+0x2C], esp
        W32(c.eax, c.edx);  // 00171A72 mov [eax], edx
        CallAt(c, 0x0012DF40, 0x00171A79);  // 00171A74 call 0x0012DF40
        c.eax = R32(c.eax);  // 00171A79 mov eax, [eax]
        Push(c, c.eax);  // 00171A7B push eax
        CallAt(c, R32(0x9221F4u), 0x00171A82);  // 00171A7C call [0x009221F4]
        c.esp = c.esp + 0x8u;  // 00171A82 add esp, 0x08
        goto loc_00171ADF;  // 00171A85 jmp 0x00171ADF
    }
    c.eax = R32(0x922EE0u);  // 00171A87 mov eax, [0x00922EE0]
    if (c.eax != c.edi) {  // 00171A8E jz 0x00171A95
        c.esi = c.eax + 0x4u;  // 00171A90 lea esi, [eax+0x04]
        goto loc_00171A97;  // 00171A93 jmp 0x00171A97
    }
    c.esi = 0u;  // 00171A95 xor esi, esi
loc_00171A97:
    if (R32(c.esp + 0x34u) <= c.edi) {  // 00171A9B jnbe 0x00171AAA
        Push(c, 0x4u);  // 00171A9D push 0x04
        Push(c, 0x1u);  // 00171A9F push 0x01
        c.ecx = c.esp + 0x34u;  // 00171AA1 lea ecx, [esp+0x34]
        CallAt(c, 0x00015A90, 0x00171AAA);  // 00171AA5 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00171AAA mov ecx, [esp+0x2C]
    c.eax = c.esp + 0x10u;  // 00171AAE lea eax, [esp+0x10]
    Push(c, c.eax);  // 00171AB2 push eax
    CallAt(c, 0x00119EF0, 0x00171AB8);  // 00171AB3 call 0x00119EF0
    c.ecx = R32(c.esi);  // 00171AB8 mov ecx, [esi]
    Push(c, c.edi);  // 00171ABA push edi
    Push(c, c.edi);  // 00171ABB push edi
    Push(c, c.edi);  // 00171ABC push edi
    Push(c, c.eax);  // 00171ABD push eax
    Push(c, c.ecx);  // 00171ABE push ecx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00171ABF mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221DCu), 0x00171ACA);  // 00171AC4 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00171ACA add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00171ACD lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 00171AD1 mov [esp+0x14], eax
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00171AD5 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00171ADF);  // 00171ADA call 0x0011D640
loc_00171ADF:
    c.ecx = R32(c.esp + 0x34u);  // 00171ADF mov ecx, [esp+0x34]
    c.eax = 0u;  // 00171AE3 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 00171AE7 setnle al
    if (c.eax == c.edi) goto loc_00171EB9;  // 00171AEC jz 0x00171EB9
    c.esi = 0x1u;  // 00171AF2 mov esi, 0x01
loc_00171AF7:
    c.ebx = c.esi - 0x1u;  // 00171AF7 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 00171AFC jnb 0x00171B07
        c.ecx = R32(c.esp + 0x2Cu);  // 00171AFE mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 00171B02 lea eax, [edi+ecx*1]
        goto loc_00171B1B;  // 00171B05 jmp 0x00171B1B
    }
    c.edx = c.esi + 0x3u;  // 00171B07 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00171B0A push edx
    Push(c, c.esi);  // 00171B0B push esi
    c.ecx = c.esp + 0x34u;  // 00171B0C lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171B15);  // 00171B10 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00171B15 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 00171B19 add eax, edi
loc_00171B1B:
    c.eax = R32(c.eax);  // 00171B1B mov eax, [eax]
    Push(c, c.eax);  // 00171B1D push eax
    CallAt(c, 0x0011DB20, 0x00171B23);  // 00171B1E call 0x0011DB20
    c.ebp = c.eax;  // 00171B23 mov ebp, eax
    c.esp = c.esp + 0x4u;  // 00171B25 add esp, 0x04
    if (c.ebp == 0) {  // 00171B2A jnz 0x00171B31
        c.ebp = 0x922E94u;  // 00171B2C mov ebp, 0x922E94
    }
    Push(c, 0x7F3C9F90u);  // 00171B31 push 0x7F3C9F90
    c.ecx = c.ebp;  // 00171B36 mov ecx, ebp
    CallAt(c, 0x0011DB70, 0x00171B3D);  // 00171B38 call 0x0011DB70
    if (c.eax == 0) {  // 00171B3F jnz 0x00171B53
        c.eax = R32(0x922EC0u);  // 00171B41 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00171B46 push eax
        Push(c, 0x7F3C9F90u);  // 00171B47 push 0x7F3C9F90
        c.ecx = c.ebp;  // 00171B4C mov ecx, ebp
        CallAt(c, 0x0011EA10, 0x00171B53);  // 00171B4E call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) goto loc_00171DEC;  // 00171B56 jz 0x00171DEC
    c.eax = R32(0x922EE0u);  // 00171B5C mov eax, [0x00922EE0]
    if (c.eax != 0) {  // 00171B63 jz 0x00171B6E
        c.eax = c.eax + 0x4u;  // 00171B65 add eax, 0x04
        W32(c.esp + 0x10u, c.eax);  // 00171B68 mov [esp+0x10], eax
        goto loc_00171B76;  // 00171B6C jmp 0x00171B76
    }
    W32(c.esp + 0x10u, 0x0u);  // 00171B6E mov dword ptr [esp+0x10], 0x00
loc_00171B76:
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00171B7A jnb 0x00171B84
        c.ecx = R32(c.esp + 0x2Cu);  // 00171B7C mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.edi;  // 00171B80 add ecx, edi
        goto loc_00171B99;  // 00171B82 jmp 0x00171B99
    }
    c.edx = c.esi + 0x3u;  // 00171B84 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00171B87 push edx
    Push(c, c.esi);  // 00171B88 push esi
    c.ecx = c.esp + 0x34u;  // 00171B89 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171B92);  // 00171B8D call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00171B92 mov eax, [esp+0x2C]
    c.ecx = c.edi + c.eax * 1;  // 00171B96 lea ecx, [edi+eax*1]
loc_00171B99:
    c.edx = c.esp + 0x20u;  // 00171B99 lea edx, [esp+0x20]
    Push(c, c.edx);  // 00171B9D push edx
    CallAt(c, 0x0011A170, 0x00171BA3);  // 00171B9E call 0x0011A170
    W32(c.esp + 0x1Cu, c.eax);  // 00171BA3 mov [esp+0x1C], eax
    ua = c.ebx; ub = R32(c.esp + 0x34u);
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00171BAB mov byte ptr [esp+0x40], 0x03
    if (ua < ub) {  // 00171BB0 jnb 0x00171BBA
        c.eax = R32(c.esp + 0x2Cu);  // 00171BB2 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 00171BB6 add eax, edi
        goto loc_00171BCF;  // 00171BB8 jmp 0x00171BCF
    }
    c.ecx = c.esi + 0x3u;  // 00171BBA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171BBD push ecx
    Push(c, c.esi);  // 00171BBE push esi
    c.ecx = c.esp + 0x34u;  // 00171BBF lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171BC8);  // 00171BC3 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00171BC8 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 00171BCC lea eax, [edi+edx*1]
loc_00171BCF:
    c.eax = R32(c.eax);  // 00171BCF mov eax, [eax]
    Push(c, c.ecx);  // 00171BD1 push ecx
    c.ecx = c.esp;  // 00171BD2 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00171BD4 mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 00171BD8 mov [ecx], eax
    CallAt(c, 0x0012DC90, 0x00171BDF);  // 00171BDA call 0x0012DC90
    c.ebp = c.eax;  // 00171BDF mov ebp, eax
    c.eax = R32(c.esp + 0x38u);  // 00171BE1 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00171BE5 add esp, 0x04
    if (c.ebx < c.eax) {  // 00171BEA jnb 0x00171BF5
        c.ecx = R32(c.esp + 0x2Cu);  // 00171BEC mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 00171BF0 lea eax, [edi+ecx*1]
        goto loc_00171C09;  // 00171BF3 jmp 0x00171C09
    }
    c.edx = c.esi + 0x3u;  // 00171BF5 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00171BF8 push edx
    Push(c, c.esi);  // 00171BF9 push esi
    c.ecx = c.esp + 0x34u;  // 00171BFA lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171C03);  // 00171BFE call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00171C03 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 00171C07 add eax, edi
loc_00171C09:
    c.edx = R32(c.eax);  // 00171C09 mov edx, [eax]
    Push(c, c.ebp);  // 00171C0B push ebp
    Push(c, c.ecx);  // 00171C0C push ecx
    c.ecx = c.esp;  // 00171C0D mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00171C0F mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00171C13 mov [ecx], edx
    CallAt(c, 0x0012DFE0, 0x00171C1A);  // 00171C15 call 0x0012DFE0
    c.ebp = c.eax;  // 00171C1A mov ebp, eax
    c.eax = R32(c.esp + 0x3Cu);  // 00171C1C mov eax, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 00171C20 add esp, 0x04
    if (c.ebx < c.eax) {  // 00171C25 jnb 0x00171C2F
        c.eax = R32(c.esp + 0x30u);  // 00171C27 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 00171C2B add eax, edi
        goto loc_00171C44;  // 00171C2D jmp 0x00171C44
    }
    c.ecx = c.esi + 0x3u;  // 00171C2F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171C32 push ecx
    Push(c, c.esi);  // 00171C33 push esi
    c.ecx = c.esp + 0x38u;  // 00171C34 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x00171C3D);  // 00171C38 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 00171C3D mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 00171C41 lea eax, [edi+edx*1]
loc_00171C44:
    c.eax = R32(c.eax);  // 00171C44 mov eax, [eax]
    Push(c, c.ebp);  // 00171C46 push ebp
    Push(c, c.ecx);  // 00171C47 push ecx
    c.ecx = c.esp;  // 00171C48 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00171C4A mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 00171C4E mov [ecx], eax
    CallAt(c, 0x0012C980, 0x00171C55);  // 00171C50 call 0x0012C980
    c.ebp = c.eax;  // 00171C55 mov ebp, eax
    c.eax = R32(c.esp + 0x40u);  // 00171C57 mov eax, [esp+0x40]
    c.esp = c.esp + 0x4u;  // 00171C5B add esp, 0x04
    if (c.ebx < c.eax) {  // 00171C60 jnb 0x00171C6B
        c.ecx = R32(c.esp + 0x34u);  // 00171C62 mov ecx, [esp+0x34]
        c.eax = c.edi + c.ecx * 1;  // 00171C66 lea eax, [edi+ecx*1]
        goto loc_00171C7F;  // 00171C69 jmp 0x00171C7F
    }
    c.edx = c.esi + 0x3u;  // 00171C6B lea edx, [esi+0x03]
    Push(c, c.edx);  // 00171C6E push edx
    Push(c, c.esi);  // 00171C6F push esi
    c.ecx = c.esp + 0x3Cu;  // 00171C70 lea ecx, [esp+0x3C]
    CallAt(c, 0x00015A90, 0x00171C79);  // 00171C74 call 0x00015A90
    c.eax = R32(c.esp + 0x34u);  // 00171C79 mov eax, [esp+0x34]
    c.eax = c.eax + c.edi;  // 00171C7D add eax, edi
loc_00171C7F:
    c.edx = R32(c.eax);  // 00171C7F mov edx, [eax]
    Push(c, c.ebp);  // 00171C81 push ebp
    Push(c, c.ecx);  // 00171C82 push ecx
    c.ecx = c.esp;  // 00171C83 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 00171C85 mov [esp+0x28], esp
    W32(c.ecx, c.edx);  // 00171C89 mov [ecx], edx
    CallAt(c, 0x0012C010, 0x00171C90);  // 00171C8B call 0x0012C010
    c.ebp = c.eax;  // 00171C90 mov ebp, eax
    c.eax = R32(c.esp + 0x44u);  // 00171C92 mov eax, [esp+0x44]
    c.esp = c.esp + 0x4u;  // 00171C96 add esp, 0x04
    if (c.ebx < c.eax) {  // 00171C9B jnb 0x00171CA5
        c.eax = R32(c.esp + 0x38u);  // 00171C9D mov eax, [esp+0x38]
        c.eax = c.eax + c.edi;  // 00171CA1 add eax, edi
        goto loc_00171CBA;  // 00171CA3 jmp 0x00171CBA
    }
    c.ecx = c.esi + 0x3u;  // 00171CA5 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171CA8 push ecx
    Push(c, c.esi);  // 00171CA9 push esi
    c.ecx = c.esp + 0x40u;  // 00171CAA lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x00171CB3);  // 00171CAE call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 00171CB3 mov edx, [esp+0x38]
    c.eax = c.edi + c.edx * 1;  // 00171CB7 lea eax, [edi+edx*1]
loc_00171CBA:
    c.eax = R32(c.eax);  // 00171CBA mov eax, [eax]
    Push(c, c.ebp);  // 00171CBC push ebp
    Push(c, c.ecx);  // 00171CBD push ecx
    c.ecx = c.esp;  // 00171CBE mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00171CC0 mov [esp+0x2C], esp
    W32(c.ecx, c.eax);  // 00171CC4 mov [ecx], eax
    CallAt(c, 0x0012B580, 0x00171CCB);  // 00171CC6 call 0x0012B580
    c.ebp = c.eax;  // 00171CCB mov ebp, eax
    c.eax = R32(c.esp + 0x48u);  // 00171CCD mov eax, [esp+0x48]
    c.esp = c.esp + 0x4u;  // 00171CD1 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 00171CD6 mov dword ptr [esp+0x28], 0x00
    if (ua < ub) {  // 00171CDE jnb 0x00171CE9
        c.ecx = R32(c.esp + 0x3Cu);  // 00171CE0 mov ecx, [esp+0x3C]
        c.eax = c.edi + c.ecx * 1;  // 00171CE4 lea eax, [edi+ecx*1]
        goto loc_00171CFD;  // 00171CE7 jmp 0x00171CFD
    }
    c.edx = c.esi + 0x3u;  // 00171CE9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00171CEC push edx
    Push(c, c.esi);  // 00171CED push esi
    c.ecx = c.esp + 0x44u;  // 00171CEE lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x00171CF7);  // 00171CF2 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 00171CF7 mov eax, [esp+0x3C]
    c.eax = c.eax + c.edi;  // 00171CFB add eax, edi
loc_00171CFD:
    c.edx = R32(c.esp + 0x2Cu);  // 00171CFD mov edx, [esp+0x2C]
    Push(c, c.ebp);  // 00171D01 push ebp
    c.ecx = c.esp + 0x2Cu;  // 00171D02 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00171D06 push ecx
    Push(c, c.edx);  // 00171D07 push edx
    Push(c, c.eax);  // 00171D08 push eax
    Push(c, c.ecx);  // 00171D09 push ecx
    c.ecx = R32(c.esp + 0x34u);  // 00171D0A mov ecx, [esp+0x34]
    c.edx = R32(c.ecx);  // 00171D0E mov edx, [ecx]
    c.eax = c.esp;  // 00171D10 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00171D12 mov [esp+0x40], esp
    Push(c, 0x1706B0u);  // 00171D16 push 0x1706B0
    Push(c, 0x0u);  // 00171D1B push 0x00
    Push(c, 0x0u);  // 00171D1D push 0x00
    Push(c, 0x0u);  // 00171D1F push 0x00
    Push(c, 0x0u);  // 00171D21 push 0x00
    W32(c.eax, c.edx);  // 00171D23 mov [eax], edx
    CallAt(c, 0x0052C7F0, 0x00171D2A);  // 00171D25 call 0x0052C7F0
    c.esp = c.esp + 0x38u;  // 00171D2A add esp, 0x38
    c.ecx = c.esp + 0x20u;  // 00171D2D lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00171D31 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0011D640, 0x00171D3B);  // 00171D36 call 0x0011D640
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00171D3F jnb 0x00171D49
        c.eax = R32(c.esp + 0x2Cu);  // 00171D41 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 00171D45 add eax, edi
        goto loc_00171D5E;  // 00171D47 jmp 0x00171D5E
    }
    c.ecx = c.esi + 0x3u;  // 00171D49 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171D4C push ecx
    Push(c, c.esi);  // 00171D4D push esi
    c.ecx = c.esp + 0x34u;  // 00171D4E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171D57);  // 00171D52 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00171D57 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 00171D5B lea eax, [edi+edx*1]
loc_00171D5E:
    c.eax = R32(c.eax);  // 00171D5E mov eax, [eax]
    Push(c, c.ecx);  // 00171D60 push ecx
    c.ecx = c.esp;  // 00171D61 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00171D63 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00171D67 mov [ecx], eax
    CallAt(c, 0x0012B580, 0x00171D6E);  // 00171D69 call 0x0012B580
    LoadSS(c, 0, R32(c.eax));  // 00171D6E movss xmm0, dword ptr [eax]
    c.eax = R32(c.esp + 0x38u);  // 00171D72 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00171D76 add esp, 0x04
    ua = c.ebx; ub = c.eax;
    c.xmm[1].f[0] = float(int32_t(c.eax));  // 00171D7B cvtsi2ss xmm1, eax
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00171D7F divss xmm0, xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00171D83 movss [esp+0x24], xmm0
    if (ua < ub) {  // 00171D89 jnb 0x00171D94
        c.ecx = R32(c.esp + 0x2Cu);  // 00171D8B mov ecx, [esp+0x2C]
        c.eax = c.edi + c.ecx * 1;  // 00171D8F lea eax, [edi+ecx*1]
        goto loc_00171DA8;  // 00171D92 jmp 0x00171DA8
    }
    c.edx = c.esi + 0x3u;  // 00171D94 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00171D97 push edx
    Push(c, c.esi);  // 00171D98 push esi
    c.ecx = c.esp + 0x34u;  // 00171D99 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171DA2);  // 00171D9D call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 00171DA2 mov eax, [esp+0x2C]
    c.eax = c.eax + c.edi;  // 00171DA6 add eax, edi
loc_00171DA8:
    c.edx = R32(c.eax);  // 00171DA8 mov edx, [eax]
    Push(c, c.ecx);  // 00171DAA push ecx
    c.ecx = c.esp;  // 00171DAB mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00171DAD mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00171DB1 mov [ecx], edx
    CallAt(c, 0x0012C010, 0x00171DB8);  // 00171DB3 call 0x0012C010
    LoadSS(c, 0, R32(c.eax));  // 00171DB8 movss xmm0, dword ptr [eax]
    c.eax = R32(c.esp + 0x28u);  // 00171DBC mov eax, [esp+0x28]
    c.xmm[1].f[0] = float(int32_t(R32(c.esp + 0x38u)));  // 00171DC0 cvtsi2ss xmm1, [esp+0x38]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 00171DC6 divss xmm0, xmm1
    W32(c.esp + 0x20u, c.eax);  // 00171DCA mov [esp+0x20], eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 00171DCE addss xmm0, [esp+0x20]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00171DD4 movss [esp+0x2C], xmm0
    c.ecx = R32(c.esp + 0x2Cu);  // 00171DDA mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00171DDE push ecx
    CallAt(c, 0x0011E4F0, 0x00171DE4);  // 00171DDF call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00171DE4 add esp, 0x08
    goto loc_00171E9D;  // 00171DE7 jmp 0x00171E9D
loc_00171DEC:
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00171DF0 jnb 0x00171DFB
        c.edx = R32(c.esp + 0x2Cu);  // 00171DF2 mov edx, [esp+0x2C]
        c.eax = c.edi + c.edx * 1;  // 00171DF6 lea eax, [edi+edx*1]
        goto loc_00171E10;  // 00171DF9 jmp 0x00171E10
    }
    c.eax = c.esi + 0x3u;  // 00171DFB lea eax, [esi+0x03]
    Push(c, c.eax);  // 00171DFE push eax
    Push(c, c.esi);  // 00171DFF push esi
    c.ecx = c.esp + 0x34u;  // 00171E00 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171E09);  // 00171E04 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00171E09 mov ecx, [esp+0x2C]
    c.eax = c.edi + c.ecx * 1;  // 00171E0D lea eax, [edi+ecx*1]
loc_00171E10:
    c.edx = R32(c.eax);  // 00171E10 mov edx, [eax]
    Push(c, c.ecx);  // 00171E12 push ecx
    c.ecx = c.esp;  // 00171E13 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00171E15 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 00171E19 mov [ecx], edx
    CallAt(c, 0x001292B0, 0x00171E20);  // 00171E1B call 0x001292B0
    W32(c.eax, 0x1u);  // 00171E20 mov dword ptr [eax], 0x01
    c.eax = R32(c.esp + 0x38u);  // 00171E26 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00171E2A add esp, 0x04
    if (c.ebx < c.eax) {  // 00171E2F jnb 0x00171E39
        c.eax = R32(c.esp + 0x2Cu);  // 00171E31 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 00171E35 add eax, edi
        goto loc_00171E4E;  // 00171E37 jmp 0x00171E4E
    }
    c.ecx = c.esi + 0x3u;  // 00171E39 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171E3C push ecx
    Push(c, c.esi);  // 00171E3D push esi
    c.ecx = c.esp + 0x34u;  // 00171E3E lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171E47);  // 00171E42 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00171E47 mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 00171E4B lea eax, [edi+edx*1]
loc_00171E4E:
    c.eax = R32(c.eax);  // 00171E4E mov eax, [eax]
    Push(c, 0x78B19DE2u);  // 00171E50 push 0x78B19DE2
    Push(c, c.eax);  // 00171E55 push eax
    CallAt(c, R32(0x9221A4u), 0x00171E5C);  // 00171E56 call [0x009221A4]
    c.eax = R32(c.esp + 0x3Cu);  // 00171E5C mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00171E60 add esp, 0x08
    if (c.ebx < c.eax) {  // 00171E65 jnb 0x00171E6F
        c.eax = R32(c.esp + 0x2Cu);  // 00171E67 mov eax, [esp+0x2C]
        c.eax = c.eax + c.edi;  // 00171E6B add eax, edi
        goto loc_00171E84;  // 00171E6D jmp 0x00171E84
    }
    c.ecx = c.esi + 0x3u;  // 00171E6F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 00171E72 push ecx
    Push(c, c.esi);  // 00171E73 push esi
    c.ecx = c.esp + 0x34u;  // 00171E74 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00171E7D);  // 00171E78 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 00171E7D mov edx, [esp+0x2C]
    c.eax = c.edi + c.edx * 1;  // 00171E81 lea eax, [edi+edx*1]
loc_00171E84:
    c.eax = R32(c.eax);  // 00171E84 mov eax, [eax]
    Push(c, c.ecx);  // 00171E86 push ecx
    c.ecx = c.esp;  // 00171E87 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00171E89 mov [esp+0x20], esp
    W32(c.ecx, c.eax);  // 00171E8D mov [ecx], eax
    CallAt(c, 0x0012DF40, 0x00171E94);  // 00171E8F call 0x0012DF40
    c.ecx = R32(c.esp + 0x18u);  // 00171E94 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 00171E98 add esp, 0x04
    W32(c.eax, c.ecx);  // 00171E9B mov [eax], ecx
loc_00171E9D:
    c.ecx = R32(c.esp + 0x34u);  // 00171E9D mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 00171EA1 inc esi
    c.eax = 0u;  // 00171EA2 xor eax, eax
    c.edi = c.edi + 0x4u;  // 00171EA4 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 00171EA7 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00171EAC setl al
    if (c.eax != 0) goto loc_00171AF7;  // 00171EB1 jnz 0x00171AF7
    c.edi = 0u;  // 00171EB7 xor edi, edi
loc_00171EB9:
    c.eax = R32(c.esp + 0x2Cu);  // 00171EB9 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00171EBF mov byte ptr [esp+0x40], 0x00
    if (ua != ub) {  // 00171EC4 jz 0x00171ECF
        Push(c, c.eax);  // 00171EC6 push eax
        CallAt(c, 0x002F5E10, 0x00171ECC);  // 00171EC7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00171ECC add esp, 0x04
    }
    c.ecx = c.esp + 0x4Cu;  // 00171ECF lea ecx, [esp+0x4C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00171ED3 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00171EE0);  // 00171EDB call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 00171EE0 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 00171EE4 pop edi
    c.esi = Pop(c);  // 00171EE5 pop esi
    c.ebp = Pop(c);  // 00171EE6 pop ebp
    W32(c.fs_base, c.ecx);  // 00171EE7 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00171EEE pop ebx
    c.esp = c.esp + 0x34u;  // 00171EEF add esp, 0x34
    return Ret(c);  // 00171EF2 ret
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
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(0x83EB34u);  // 00172AB6 mulss xmm0, [0x0083EB34]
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
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00172B94 mulss xmm1, xmm0
        W32(c.esp + 0xBCu, c.xmm[1].u[0]);  // 00172B98 movss [esp+0xBC], xmm1
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 00172BA1 movss xmm1, dword ptr [esp+0x20]
        c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00172BA7 mulss xmm1, xmm0
        c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00172BAB mulss xmm0, [esp+0x1C]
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
        c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0xF0u);  // 00172BEA addss xmm2, [esp+0xF0]
        W32(c.esp + 0x98u, c.ecx);  // 00172BF3 mov [esp+0x98], ecx
        LoadSS(c, 1, R32(c.esp + 0x98u));  // 00172BFA movss xmm1, dword ptr [esp+0x98]
        c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0xACu);  // 00172C03 addss xmm1, [esp+0xAC]
        W32(c.esp + 0x9Cu, c.edx);  // 00172C0C mov [esp+0x9C], edx
        LoadSS(c, 0, R32(c.esp + 0x9Cu));  // 00172C13 movss xmm0, dword ptr [esp+0x9C]
        c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xC4u);  // 00172C1C addss xmm0, [esp+0xC4]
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
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00172C7D mulss xmm1, xmm0
    W32(c.esp + 0xACu, c.xmm[1].u[0]);  // 00172C81 movss [esp+0xAC], xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00172C8A movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00172C90 mulss xmm1, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x1Cu);  // 00172C94 mulss xmm0, [esp+0x1C]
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
    c.xmm[2].f[0] = c.xmm[2].f[0] + F(c.esp + 0xFCu);  // 00172CCD addss xmm2, [esp+0xFC]
    W32(c.esp + 0x68u, c.edx);  // 00172CD6 mov [esp+0x68], edx
    LoadSS(c, 1, R32(c.esp + 0x68u));  // 00172CDA movss xmm1, dword ptr [esp+0x68]
    c.xmm[1].f[0] = c.xmm[1].f[0] + F(c.esp + 0x8Cu);  // 00172CE0 addss xmm1, [esp+0x8C]
    W32(c.esp + 0x6Cu, c.eax);  // 00172CE9 mov [esp+0x6C], eax
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00172CED movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0xB4u);  // 00172CF3 addss xmm0, [esp+0xB4]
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
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(0x83EB60u);  // 00172D54 addss xmm0, [0x0083EB60]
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
    c.xmm[1].f[0] = c.xmm[1].f[0] * c.xmm[0].f[0];  // 00172DFE mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] * c.xmm[0].f[0];  // 00172E02 mulss xmm2, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] * F(c.esp + 0x2Cu);  // 00172E06 mulss xmm0, [esp+0x2C]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esp + 0x48u);  // 00172E0C addss xmm0, [esp+0x48]
    c.xmm[3].f[0] = c.xmm[3].f[0] + c.xmm[1].f[0];  // 00172E12 addss xmm3, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00172E16 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = c.xmm[1].f[0] + c.xmm[2].f[0];  // 00172E1C addss xmm1, xmm2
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
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, (d + s)); }  // 00173007 fadd st0, st1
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

// BroScr_PathMoverRun (00173C50): (an entity, its path, the settings) an entity moved along a path: its places taken one after another from the path's list, its direction and the turn into the curve worked out and kept, turned (Ent_RotateTo) and moved in the time the distance gives, each move waited for, and a notify at the end
void BroScr_PathMoverRun(X86Context& c) {
    c.esp = c.esp - 0xB0u;  // 00173C50 sub esp, 0xB0
    Push(c, c.ebx);  // 00173C56 push ebx
    Push(c, c.ebp);  // 00173C57 push ebp
    Push(c, c.esi);  // 00173C58 push esi
    Push(c, c.edi);  // 00173C59 push edi
    c.edi = R32(c.esp + 0xC8u);  // 00173C5A mov edi, [esp+0xC8]
    Push(c, 0x8FF01D8Du);  // 00173C61 push 0x8FF01D8D
    Push(c, c.edi);  // 00173C66 push edi
    CallAt(c, R32(0x922188u), 0x00173C6D);  // 00173C67 call [0x00922188]
    c.xmm[0].f[0] = float(int32_t(R32(c.esp + 0xDCu)));  // 00173C6D cvtsi2ss xmm0, [esp+0xDC]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB24u));  // 00173C76 mulss xmm0, [0x0083EB24]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00173C7E movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00173C84 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.ecx);  // 00173C8C push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00173C8D movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00173C93 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00173C99 movss [esp+0x2C], xmm0
    c.xmm[0] = X86Xmm{};  // 00173C9F xorps xmm0, xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00173CA2 movss [esp+0x30], xmm0
    c.ecx = R32(c.esp + 0x30u);  // 00173CA8 mov ecx, [esp+0x30]
    c.eax = c.esp;  // 00173CAC mov eax, esp
    W32(c.eax, c.ecx);  // 00173CAE mov [eax], ecx
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00173CB0 movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00173CB6 mov edx, [esp+0x34]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00173CBA movss [esp+0x38], xmm0
    c.ecx = R32(c.esp + 0x38u);  // 00173CC0 mov ecx, [esp+0x38]
    W32(c.eax + 0x4u, c.edx);  // 00173CC4 mov [eax+0x04], edx
    Push(c, c.edi);  // 00173CC7 push edi
    W32(c.eax + 0x8u, c.ecx);  // 00173CC8 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x00173CD1);  // 00173CCB call [0x00922BA4]
    Push(c, c.edi);  // 00173CD1 push edi
    CallAt(c, 0x0011DB20, 0x00173CD7);  // 00173CD2 call 0x0011DB20
    c.esi = c.eax;  // 00173CD7 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00173CD9 add esp, 0x14
    if (c.esi == 0) {  // 00173CDE jnz 0x00173CE5
        c.esi = 0x922E94u;  // 00173CE0 mov esi, 0x922E94
    }
    Push(c, 0xAC835695u);  // 00173CE5 push 0xAC835695
    c.ecx = c.esi;  // 00173CEA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00173CF1);  // 00173CEC call 0x0011DB70
    if (c.eax == 0) {  // 00173CF3 jnz 0x00173D10
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00173CF5 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x10u, uint8_t((c.edx & 0xFF)));  // 00173CFB mov byte ptr [esp+0x10], dl
        c.eax = R32(c.esp + 0x10u);  // 00173CFF mov eax, [esp+0x10]
        Push(c, c.eax);  // 00173D03 push eax
        Push(c, 0xAC835695u);  // 00173D04 push 0xAC835695
        c.ecx = c.esi;  // 00173D09 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00173D10);  // 00173D0B call 0x0011EA10
    }
    c.ecx = c.esp + 0xE0u;  // 00173D10 lea ecx, [esp+0xE0]
    Push(c, c.ecx);  // 00173D17 push ecx
    W8(c.eax, uint8_t(0x0u));  // 00173D18 mov byte ptr [eax], 0x00
    c.edx = c.esp + 0xE0u;  // 00173D1B lea edx, [esp+0xE0]
    Push(c, c.edx);  // 00173D22 push edx
    c.eax = c.esp + 0xE0u;  // 00173D23 lea eax, [esp+0xE0]
    Push(c, c.eax);  // 00173D2A push eax
    c.ecx = c.esp + 0x20u;  // 00173D2B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00173D2F push ecx
    c.edx = c.esp + 0xDCu;  // 00173D30 lea edx, [esp+0xDC]
    Push(c, c.edx);  // 00173D37 push edx
    Push(c, c.ecx);  // 00173D38 push ecx
    c.eax = c.esp;  // 00173D39 mov eax, esp
    Push(c, 0x172A10u);  // 00173D3B push 0x172A10
    Push(c, 0x0u);  // 00173D40 push 0x00
    Push(c, 0x0u);  // 00173D42 push 0x00
    Push(c, 0x0u);  // 00173D44 push 0x00
    Push(c, 0x0u);  // 00173D46 push 0x00
    W32(c.eax, c.edi);  // 00173D48 mov [eax], edi
    CallAt(c, 0x0017B270, 0x00173D4F);  // 00173D4A call 0x0017B270
    c.ebp = 0xCu;  // 00173D4F mov ebp, 0x0C
    c.esp = c.esp + 0x2Cu;  // 00173D54 add esp, 0x2C
    W32(c.esp + 0x10u, c.ebp);  // 00173D57 mov [esp+0x10], ebp
    c.ebx = 0x1u;  // 00173D5B mov ebx, 0x01
loc_00173D60:
    Push(c, c.edi);  // 00173D60 push edi
    CallAt(c, 0x0011DB20, 0x00173D66);  // 00173D61 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00173D66 add esp, 0x04
    if (c.eax == 0) {  // 00173D6B jnz 0x00173D72
        c.eax = 0x922E94u;  // 00173D6D mov eax, 0x922E94
    }
    Push(c, 0x85644AAAu);  // 00173D72 push 0x85644AAA
    c.ecx = c.eax;  // 00173D77 mov ecx, eax
    CallAt(c, 0x00602A40, 0x00173D7E);  // 00173D79 call 0x00602A40
    c.eax = R32(c.eax + 0x8u);  // 00173D7E mov eax, [eax+0x08]
    c.ecx = 0u;  // 00173D81 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.ebx) < int32_t(c.eax)) ? 1u : 0u);  // 00173D85 setl cl
    Push(c, c.edi);  // 00173D88 push edi
    c.eax = c.ecx;  // 00173D89 mov eax, ecx
    if (c.eax == 0) goto loc_001741F2;  // 00173D8D jz 0x001741F2
    CallAt(c, 0x0011DB20, 0x00173D98);  // 00173D93 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00173D98 add esp, 0x04
    if (c.eax == 0) {  // 00173D9D jnz 0x00173DA4
        c.eax = 0x922E94u;  // 00173D9F mov eax, 0x922E94
    }
    Push(c, 0x85644AAAu);  // 00173DA4 push 0x85644AAA
    c.ecx = c.eax;  // 00173DA9 mov ecx, eax
    CallAt(c, 0x00602A40, 0x00173DB0);  // 00173DAB call 0x00602A40
    c.esi = c.eax;  // 00173DB0 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 00173DB2 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 00173DB5 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 00173DBA jb 0x00173DC8
        c.edx = c.ebx + 0x3u;  // 00173DBC lea edx, [ebx+0x03]
        Push(c, c.edx);  // 00173DBF push edx
        Push(c, c.ebx);  // 00173DC0 push ebx
        c.ecx = c.esi;  // 00173DC1 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x00173DC8);  // 00173DC3 call 0x0045CDE0
    }
    c.esi = R32(c.esi);  // 00173DC8 mov esi, [esi]
    c.eax = c.ebp - 0xCu;  // 00173DCA lea eax, [ebp-0x0C]
    Push(c, c.edi);  // 00173DCD push edi
    c.esi = c.esi + c.eax;  // 00173DCE add esi, eax
    CallAt(c, 0x0011DB20, 0x00173DD5);  // 00173DD0 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00173DD5 add esp, 0x04
    if (c.eax == 0) {  // 00173DDA jnz 0x00173DE1
        c.eax = 0x922E94u;  // 00173DDC mov eax, 0x922E94
    }
    Push(c, 0x85644AAAu);  // 00173DE1 push 0x85644AAA
    c.ecx = c.eax;  // 00173DE6 mov ecx, eax
    CallAt(c, 0x00602A40, 0x00173DED);  // 00173DE8 call 0x00602A40
    c.ebp = c.eax;  // 00173DED mov ebp, eax
    if (c.ebx >= R32(c.ebp + 0x8u)) {  // 00173DF2 jb 0x00173E03
        c.eax = c.ebx + 0x4u;  // 00173DF4 lea eax, [ebx+0x04]
        Push(c, c.eax);  // 00173DF7 push eax
        c.ecx = c.ebx + 0x1u;  // 00173DF8 lea ecx, [ebx+0x01]
        Push(c, c.ecx);  // 00173DFB push ecx
        c.ecx = c.ebp;  // 00173DFC mov ecx, ebp
        CallAt(c, 0x0045CDE0, 0x00173E03);  // 00173DFE call 0x0045CDE0
    }
    c.eax = R32(c.ebp);  // 00173E03 mov eax, [ebp]
    c.edx = R32(c.esi);  // 00173E06 mov edx, [esi]
    c.eax = c.eax + R32(c.esp + 0x10u);  // 00173E08 add eax, [esp+0x10]
    c.ecx = R32(c.esi + 0x4u);  // 00173E0C mov ecx, [esi+0x04]
    W32(c.esp + 0x48u, c.edx);  // 00173E0F mov [esp+0x48], edx
    c.edx = R32(c.esi + 0x8u);  // 00173E13 mov edx, [esi+0x08]
    W32(c.esp + 0x4Cu, c.ecx);  // 00173E16 mov [esp+0x4C], ecx
    c.ecx = R32(c.eax);  // 00173E1A mov ecx, [eax]
    W32(c.esp + 0x50u, c.edx);  // 00173E1C mov [esp+0x50], edx
    c.edx = R32(c.eax + 0x4u);  // 00173E20 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00173E23 mov eax, [eax+0x08]
    W32(c.esp + 0x6Cu, c.ecx);  // 00173E26 mov [esp+0x6C], ecx
    LoadSS(c, 0, R32(c.esp + 0x6Cu));  // 00173E2A movss xmm0, dword ptr [esp+0x6C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x48u);  // 00173E30 subss xmm0, [esp+0x48]
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 00173E36 movss [esp+0x54], xmm0
    c.ecx = R32(c.esp + 0x54u);  // 00173E3C mov ecx, [esp+0x54]
    W32(c.esp + 0x70u, c.edx);  // 00173E40 mov [esp+0x70], edx
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 00173E44 movss xmm0, dword ptr [esp+0x70]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x4Cu);  // 00173E4A subss xmm0, [esp+0x4C]
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00173E50 movss [esp+0x58], xmm0
    c.edx = R32(c.esp + 0x58u);  // 00173E56 mov edx, [esp+0x58]
    W32(c.esp + 0x74u, c.eax);  // 00173E5A mov [esp+0x74], eax
    LoadSS(c, 0, R32(c.esp + 0x74u));  // 00173E5E movss xmm0, dword ptr [esp+0x74]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x50u);  // 00173E64 subss xmm0, [esp+0x50]
    W32(c.esp + 0x18u, c.ecx);  // 00173E6A mov [esp+0x18], ecx
    c.ecx = c.esp + 0x18u;  // 00173E6E lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00173E72 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 00173E78 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x5Cu);  // 00173E80 mov eax, [esp+0x5C]
    W32(c.esp + 0x1Cu, c.edx);  // 00173E84 mov [esp+0x1C], edx
    Push(c, c.ecx);  // 00173E88 push ecx
    c.edx = c.esp + 0x40u;  // 00173E89 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00173E8D push edx
    W32(c.esp + 0x28u, c.eax);  // 00173E8E mov [esp+0x28], eax
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00173E92 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00173E98 movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00173E9E movss [esp+0x4C], xmm0
    CallAt(c, R32(0x922284u), 0x00173EAA);  // 00173EA4 call [0x00922284]
    c.eax = R32(c.esp + 0x44u);  // 00173EAA mov eax, [esp+0x44]
    c.ecx = R32(c.esp + 0x48u);  // 00173EAE mov ecx, [esp+0x48]
    c.edx = R32(c.esp + 0x4Cu);  // 00173EB2 mov edx, [esp+0x4C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00173EB6 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x20u, c.eax);  // 00173EBE mov [esp+0x20], eax
    W32(c.esp + 0x8Cu, c.eax);  // 00173EC2 mov [esp+0x8C], eax
    c.eax = c.esp + 0x8Cu;  // 00173EC9 lea eax, [esp+0x8C]
    W32(c.esp + 0x24u, c.ecx);  // 00173ED0 mov [esp+0x24], ecx
    W32(c.esp + 0x90u, c.ecx);  // 00173ED4 mov [esp+0x90], ecx
    Push(c, c.eax);  // 00173EDB push eax
    c.ecx = c.esp + 0x3Cu;  // 00173EDC lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00173EE0 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00173EE1 mov [esp+0x30], edx
    W32(c.esp + 0x9Cu, c.edx);  // 00173EE5 mov [esp+0x9C], edx
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00173EEC movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00173EF2 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00173EF8 movss [esp+0x48], xmm0
    CallAt(c, R32(0x922290u), 0x00173F04);  // 00173EFE call [0x00922290]
    c.edx = R32(c.esp + 0x44u);  // 00173F04 mov edx, [esp+0x44]
    c.eax = R32(c.esp + 0x48u);  // 00173F08 mov eax, [esp+0x48]
    c.ebp = R32(c.esp + 0x40u);  // 00173F0C mov ebp, [esp+0x40]
    Push(c, c.edi);  // 00173F10 push edi
    W32(c.esp + 0xC0u, c.edx);  // 00173F11 mov [esp+0xC0], edx
    W32(c.esp + 0xC4u, c.eax);  // 00173F18 mov [esp+0xC4], eax
    CallAt(c, 0x0011DB20, 0x00173F24);  // 00173F1F call 0x0011DB20
    c.esi = c.eax;  // 00173F24 mov esi, eax
    c.esp = c.esp + 0x14u;  // 00173F26 add esp, 0x14
    if (c.esi == 0) {  // 00173F2B jnz 0x00173F32
        c.esi = 0x922E94u;  // 00173F2D mov esi, 0x922E94
    }
    Push(c, 0x6FF72745u);  // 00173F32 push 0x6FF72745
    c.ecx = c.esi;  // 00173F37 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00173F3E);  // 00173F39 call 0x0011DB70
    if (c.eax != 0) goto loc_00173F93;  // 00173F40 jnz 0x00173F93
    LoadSS(c, 0, R32(0x922EB8u));  // 00173F42 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 00173F4A push 0x04
    Push(c, 0xCu);  // 00173F4C push 0x0C
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 00173F4E movss [esp+0x68], xmm0
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 00173F54 movss [esp+0x6C], xmm0
    W32(c.esp + 0x70u, c.xmm[0].u[0]);  // 00173F5A movss [esp+0x70], xmm0
    CallAt(c, 0x002FB3D0, 0x00173F65);  // 00173F60 call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00173F65 add esp, 0x08
    if (c.eax != 0) {  // 00173F6A jz 0x00173F84
        c.edx = R32(c.esp + 0x60u);  // 00173F6C mov edx, [esp+0x60]
        c.ecx = c.eax;  // 00173F70 mov ecx, eax
        W32(c.ecx, c.edx);  // 00173F72 mov [ecx], edx
        c.edx = R32(c.esp + 0x64u);  // 00173F74 mov edx, [esp+0x64]
        W32(c.ecx + 0x4u, c.edx);  // 00173F78 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x68u);  // 00173F7B mov edx, [esp+0x68]
        W32(c.ecx + 0x8u, c.edx);  // 00173F7F mov [ecx+0x08], edx
        goto loc_00173F86;  // 00173F82 jmp 0x00173F86
    }
    c.eax = 0u;  // 00173F84 xor eax, eax
loc_00173F86:
    Push(c, c.eax);  // 00173F86 push eax
    Push(c, 0x6FF72745u);  // 00173F87 push 0x6FF72745
    c.ecx = c.esi;  // 00173F8C mov ecx, esi
    CallAt(c, 0x0011EA10, 0x00173F93);  // 00173F8E call 0x0011EA10
loc_00173F93:
    c.eax = R32(c.eax);  // 00173F93 mov eax, [eax]
    c.ecx = R32(c.esp + 0xACu);  // 00173F95 mov ecx, [esp+0xAC]
    c.edx = R32(c.esp + 0xB0u);  // 00173F9C mov edx, [esp+0xB0]
    W32(c.eax, c.ebp);  // 00173FA3 mov [eax], ebp
    W32(c.eax + 0x4u, c.ecx);  // 00173FA5 mov [eax+0x04], ecx
    W32(c.eax + 0x8u, c.edx);  // 00173FA8 mov [eax+0x08], edx
    c.eax = R32(c.esp + 0x18u);  // 00173FAB mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x1Cu);  // 00173FAF mov ecx, [esp+0x1C]
    LoadSS(c, 0, R32(0x922EB8u));  // 00173FB3 movss xmm0, dword ptr [0x00922EB8]
    c.edx = R32(c.esp + 0x20u);  // 00173FBB mov edx, [esp+0x20]
    W32(c.esp + 0x90u, c.eax);  // 00173FBF mov [esp+0x90], eax
    c.eax = c.esp + 0x90u;  // 00173FC6 lea eax, [esp+0x90]
    W32(c.esp + 0x94u, c.ecx);  // 00173FCD mov [esp+0x94], ecx
    Push(c, c.eax);  // 00173FD4 push eax
    c.ecx = c.esp + 0x28u;  // 00173FD5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00173FD9 push ecx
    W32(c.esp + 0xA0u, c.edx);  // 00173FDA mov [esp+0xA0], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00173FE1 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00173FE7 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00173FED movss [esp+0x34], xmm0
    CallAt(c, R32(0x92228Cu), 0x00173FF9);  // 00173FF3 call [0x0092228C]
    c.edx = R32(c.esp + 0x30u);  // 00173FF9 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00173FFD mov eax, [esp+0x34]
    c.ebp = R32(c.esp + 0x2Cu);  // 00174001 mov ebp, [esp+0x2C]
    Push(c, c.edi);  // 00174005 push edi
    W32(c.esp + 0xACu, c.edx);  // 00174006 mov [esp+0xAC], edx
    W32(c.esp + 0xB0u, c.eax);  // 0017400D mov [esp+0xB0], eax
    CallAt(c, 0x0011DB20, 0x00174019);  // 00174014 call 0x0011DB20
    c.esi = c.eax;  // 00174019 mov esi, eax
    c.esp = c.esp + 0xCu;  // 0017401B add esp, 0x0C
    if (c.esi == 0) {  // 00174020 jnz 0x00174027
        c.esi = 0x922E94u;  // 00174022 mov esi, 0x922E94
    }
    Push(c, 0xE2E8D8A5u);  // 00174027 push 0xE2E8D8A5
    c.ecx = c.esi;  // 0017402C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00174033);  // 0017402E call 0x0011DB70
    if (c.eax != 0) goto loc_00174094;  // 00174035 jnz 0x00174094
    LoadSS(c, 0, R32(0x922EB8u));  // 00174037 movss xmm0, dword ptr [0x00922EB8]
    Push(c, 0x4u);  // 0017403F push 0x04
    Push(c, 0xCu);  // 00174041 push 0x0C
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 00174043 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0017404C movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 00174055 movss [esp+0x88], xmm0
    CallAt(c, 0x002FB3D0, 0x00174063);  // 0017405E call 0x002FB3D0
    c.esp = c.esp + 0x8u;  // 00174063 add esp, 0x08
    if (c.eax != 0) {  // 00174068 jz 0x00174085
        c.edx = R32(c.esp + 0x78u);  // 0017406A mov edx, [esp+0x78]
        c.ecx = c.eax;  // 0017406E mov ecx, eax
        W32(c.ecx, c.edx);  // 00174070 mov [ecx], edx
        c.edx = R32(c.esp + 0x7Cu);  // 00174072 mov edx, [esp+0x7C]
        W32(c.ecx + 0x4u, c.edx);  // 00174076 mov [ecx+0x04], edx
        c.edx = R32(c.esp + 0x80u);  // 00174079 mov edx, [esp+0x80]
        W32(c.ecx + 0x8u, c.edx);  // 00174080 mov [ecx+0x08], edx
        goto loc_00174087;  // 00174083 jmp 0x00174087
    }
    c.eax = 0u;  // 00174085 xor eax, eax
loc_00174087:
    Push(c, c.eax);  // 00174087 push eax
    Push(c, 0xE2E8D8A5u);  // 00174088 push 0xE2E8D8A5
    c.ecx = c.esi;  // 0017408D mov ecx, esi
    CallAt(c, 0x0011EA10, 0x00174094);  // 0017408F call 0x0011EA10
loc_00174094:
    c.eax = R32(c.eax);  // 00174094 mov eax, [eax]
    c.ecx = R32(c.esp + 0xA0u);  // 00174096 mov ecx, [esp+0xA0]
    c.edx = R32(c.esp + 0xA4u);  // 0017409D mov edx, [esp+0xA4]
    c.xmm[0] = X86Xmm{};  // 001740A4 xorps xmm0, xmm0
    W32(c.eax, c.ebp);  // 001740A7 mov [eax], ebp
    Push(c, 0x0u);  // 001740A9 push 0x00
    W32(c.eax + 0x4u, c.ecx);  // 001740AB mov [eax+0x04], ecx
    Push(c, 0x0u);  // 001740AE push 0x00
    W32(c.eax + 0x8u, c.edx);  // 001740B0 mov [eax+0x08], edx
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 001740B3 movss xmm1, dword ptr [esp+0x24]
    Push(c, 0x3E800000u);  // 001740B9 push 0x3E800000
    c.eax = c.esp + 0xC0u;  // 001740BE lea eax, [esp+0xC0]
    Push(c, c.eax);  // 001740C5 push eax
    Push(c, c.edi);  // 001740C6 push edi
    W32(c.esp + 0xC8u, c.xmm[0].u[0]);  // 001740C7 movss [esp+0xC8], xmm0
    W32(c.esp + 0xCCu, c.xmm[1].u[0]);  // 001740D0 movss [esp+0xCC], xmm1
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 001740D9 movss [esp+0xD0], xmm0
    CallAt(c, R32(0x9227A8u), 0x001740E8);  // 001740E2 call [0x009227A8]
    Push(c, c.edi);  // 001740E8 push edi
    CallAt(c, 0x0011DB20, 0x001740EE);  // 001740E9 call 0x0011DB20
    c.esp = c.esp + 0x18u;  // 001740EE add esp, 0x18
    if (c.eax == 0) {  // 001740F3 jnz 0x001740FA
        c.eax = 0x922E94u;  // 001740F5 mov eax, 0x922E94
    }
    Push(c, 0x85644AAAu);  // 001740FA push 0x85644AAA
    c.ecx = c.eax;  // 001740FF mov ecx, eax
    CallAt(c, 0x00602A40, 0x00174106);  // 00174101 call 0x00602A40
    c.esi = c.eax;  // 00174106 mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0017410B jb 0x0017411C
        c.ecx = c.ebx + 0x4u;  // 0017410D lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 00174110 push ecx
        c.edx = c.ebx + 0x1u;  // 00174111 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 00174114 push edx
        c.ecx = c.esi;  // 00174115 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x0017411C);  // 00174117 call 0x0045CDE0
    }
    c.ebp = R32(c.esi);  // 0017411C mov ebp, [esi]
    c.eax = R32(c.esp + 0x10u);  // 0017411E mov eax, [esp+0x10]
    Push(c, c.edi);  // 00174122 push edi
    c.ebp = c.ebp + c.eax;  // 00174123 add ebp, eax
    CallAt(c, 0x0011DB20, 0x0017412A);  // 00174125 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0017412A add esp, 0x04
    if (c.eax == 0) {  // 0017412F jnz 0x00174136
        c.eax = 0x922E94u;  // 00174131 mov eax, 0x922E94
    }
    Push(c, 0x85644AAAu);  // 00174136 push 0x85644AAA
    c.ecx = c.eax;  // 0017413B mov ecx, eax
    CallAt(c, 0x00602A40, 0x00174142);  // 0017413D call 0x00602A40
    c.esi = c.eax;  // 00174142 mov esi, eax
    c.ecx = R32(c.esi + 0x8u);  // 00174144 mov ecx, [esi+0x08]
    c.eax = c.ebx - 0x1u;  // 00174147 lea eax, [ebx-0x01]
    if (c.eax >= c.ecx) {  // 0017414C jb 0x0017415A
        c.eax = c.ebx + 0x3u;  // 0017414E lea eax, [ebx+0x03]
        Push(c, c.eax);  // 00174151 push eax
        Push(c, c.ebx);  // 00174152 push ebx
        c.ecx = c.esi;  // 00174153 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x0017415A);  // 00174155 call 0x0045CDE0
    }
    c.ecx = R32(c.esp + 0x10u);  // 0017415A mov ecx, [esp+0x10]
    c.eax = R32(c.esi);  // 0017415E mov eax, [esi]
    c.ecx = c.ecx + 0xFFFFFFF4u;  // 00174160 add ecx, 0xFFFFFFF4
    c.eax = c.eax + c.ecx;  // 00174163 add eax, ecx
    Push(c, c.ebp);  // 00174165 push ebp
    Push(c, c.eax);  // 00174166 push eax
    CallAt(c, R32(0x922268u), 0x0017416D);  // 00174167 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0xD8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0017416D fild [esp+0xD8]
    Push(c, c.edi);  // 00174174 push edi
    { double s = ST(c, 1); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87DivR(d, s)); }  // 00174175 fdivr st0, st1
    FstpF(c, c.esp + 0x20u);  // 00174177 fstp [esp+0x20]
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0017417B fstp st0
    CallAt(c, 0x0011DB20, 0x00174182);  // 0017417D call 0x0011DB20
    c.esp = c.esp + 0xCu;  // 00174182 add esp, 0x0C
    if (c.eax == 0) {  // 00174187 jnz 0x0017418E
        c.eax = 0x922E94u;  // 00174189 mov eax, 0x922E94
    }
    Push(c, 0x85644AAAu);  // 0017418E push 0x85644AAA
    c.ecx = c.eax;  // 00174193 mov ecx, eax
    CallAt(c, 0x00602A40, 0x0017419A);  // 00174195 call 0x00602A40
    c.esi = c.eax;  // 0017419A mov esi, eax
    if (c.ebx >= R32(c.esi + 0x8u)) {  // 0017419F jb 0x001741B0
        c.ecx = c.ebx + 0x4u;  // 001741A1 lea ecx, [ebx+0x04]
        Push(c, c.ecx);  // 001741A4 push ecx
        c.edx = c.ebx + 0x1u;  // 001741A5 lea edx, [ebx+0x01]
        Push(c, c.edx);  // 001741A8 push edx
        c.ecx = c.esi;  // 001741A9 mov ecx, esi
        CallAt(c, 0x0045CDE0, 0x001741B0);  // 001741AB call 0x0045CDE0
    }
    c.eax = R32(c.esi);  // 001741B0 mov eax, [esi]
    c.ecx = R32(c.esp + 0x10u);  // 001741B2 mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 001741B6 push 0x00
    c.eax = c.eax + c.ecx;  // 001741B8 add eax, ecx
    c.ecx = R32(c.esp + 0x18u);  // 001741BA mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 001741BE push 0x00
    Push(c, c.ecx);  // 001741C0 push ecx
    Push(c, c.eax);  // 001741C1 push eax
    Push(c, c.edi);  // 001741C2 push edi
    CallAt(c, R32(0x922794u), 0x001741C9);  // 001741C3 call [0x00922794]
    c.esp = c.esp + 0x14u;  // 001741C9 add esp, 0x14
    c.eax = 0x2A63B2D6u;  // 001741CC mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 001741D1 push eax
    Push(c, c.ecx);  // 001741D2 push ecx
    c.eax = c.esp;  // 001741D3 mov eax, esp
    W32(c.eax, c.edi);  // 001741D5 mov [eax], edi
    CallAt(c, 0x0011E570, 0x001741DC);  // 001741D7 call 0x0011E570
    c.eax = R32(c.esp + 0x18u);  // 001741DC mov eax, [esp+0x18]
    c.esp = c.esp + 0x8u;  // 001741E0 add esp, 0x08
    c.ebx = c.ebx + 1u;  // 001741E3 inc ebx
    c.eax = c.eax + 0xCu;  // 001741E4 add eax, 0x0C
    W32(c.esp + 0x10u, c.eax);  // 001741E7 mov [esp+0x10], eax
    c.ebp = c.eax;  // 001741EB mov ebp, eax
    goto loc_00173D60;  // 001741ED jmp 0x00173D60
loc_001741F2:
    CallAt(c, 0x0011DB20, 0x001741F7);  // 001741F2 call 0x0011DB20
    c.esi = c.eax;  // 001741F7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 001741F9 add esp, 0x04
    if (c.esi == 0) {  // 001741FE jnz 0x00174205
        c.esi = 0x922E94u;  // 00174200 mov esi, 0x922E94
    }
    Push(c, 0xAC835695u);  // 00174205 push 0xAC835695
    c.ecx = c.esi;  // 0017420A mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00174211);  // 0017420C call 0x0011DB70
    if (c.eax == 0) {  // 00174213 jnz 0x00174230
        SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 00174215 mov dl, byte ptr [0x00922ED0]
        W8(c.esp + 0x14u, uint8_t((c.edx & 0xFF)));  // 0017421B mov byte ptr [esp+0x14], dl
        c.eax = R32(c.esp + 0x14u);  // 0017421F mov eax, [esp+0x14]
        Push(c, c.eax);  // 00174223 push eax
        Push(c, 0xAC835695u);  // 00174224 push 0xAC835695
        c.ecx = c.esi;  // 00174229 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00174230);  // 0017422B call 0x0011EA10
    }
    Push(c, 0x596979D8u);  // 00174230 push 0x596979D8
    Push(c, c.edi);  // 00174235 push edi
    W8(c.eax, uint8_t(0x1u));  // 00174236 mov byte ptr [eax], 0x01
    CallAt(c, R32(0x9221A4u), 0x0017423F);  // 00174239 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0017423F add esp, 0x08
    c.edi = Pop(c);  // 00174242 pop edi
    c.esi = Pop(c);  // 00174243 pop esi
    c.ebp = Pop(c);  // 00174244 pop ebp
    c.ebx = Pop(c);  // 00174245 pop ebx
    c.esp = c.esp + 0xB0u;  // 00174246 add esp, 0xB0
    return Ret(c);  // 0017424C ret
}

// BroScr_SpawnEventDrones (00174810): (the event's settings) an event's drones spawned: the spawners of its name (event1_drones) gathered, some left out by no_shrimps, and a drone started from each (Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE) with its sound and settings
void BroScr_SpawnEventDrones(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00174810 push 0xFFFFFFFF
    Push(c, 0x36EECCu);  // 00174812 push 0x36EECC
    c.eax = R32(c.fs_base);  // 00174817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0017481D push eax
    W32(c.fs_base, c.esp);  // 0017481E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00174825 sub esp, 0x34
    Push(c, c.ebx);  // 00174828 push ebx
    Push(c, c.ebp);  // 00174829 push ebp
    Push(c, c.esi);  // 0017482A push esi
    Push(c, c.edi);  // 0017482B push edi
    c.ebp = 0u;  // 0017482C xor ebp, ebp
    c.esi = 0x1u;  // 0017482E mov esi, 0x01
    Push(c, c.ebp);  // 00174833 push ebp
    W32(c.esp + 0x50u, c.esi);  // 00174834 mov [esp+0x50], esi
    CallAt(c, 0x0011E540, 0x0017483D);  // 00174838 call 0x0011E540
    W32(c.esp + 0x30u, c.ebp);  // 0017483D mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 00174841 mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 00174845 mov [esp+0x38], ebp
    Push(c, c.ebp);  // 00174849 push ebp
    c.ecx = c.esp + 0x34u;  // 0017484A lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0017484E push ecx
    c.eax = 0xD786B4Cu;  // 0017484F mov eax, 0xD786B4C
    Push(c, c.eax);  // 00174854 push eax
    c.edx = c.esp + 0x68u;  // 00174855 lea edx, [esp+0x68]
    SetLow8(c.ebx, 0x2u);  // 00174859 mov bl, 0x02
    Push(c, c.edx);  // 0017485B push edx
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0017485C mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011F5D0, 0x00174865);  // 00174860 call 0x0011F5D0
    c.eax = R32(0x922EC0u);  // 00174865 mov eax, [0x00922EC0]
    Push(c, 0x7F4CA4u);  // 0017486A push 0x7F4CA4
    W32(c.esp + 0x2Cu, c.eax);  // 0017486F mov [esp+0x2C], eax
    CallAt(c, R32(0x9222DCu), 0x00174879);  // 00174873 call [0x009222DC]
    c.esp = c.esp + 0x18u;  // 00174879 add esp, 0x18
    if (int32_t(c.eax) <= 0) goto loc_0017497E;  // 0017487E jle 0x0017497E
    c.ecx = R32(c.esp + 0x60u);  // 00174884 mov ecx, [esp+0x60]
    LoadSS(c, 0, R32(0x922EACu));  // 00174888 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0x18u, c.ecx);  // 00174890 mov [esp+0x18], ecx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 00174894 movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0017489D lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001748A1 jp 0x001748B1
        LoadSS(c, 1, R32(0x83ECE8u));  // 001748A3 movss xmm1, dword ptr [0x0083ECE8]
        W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 001748AB movss [esp+0x60], xmm1
    }
    c.edx = R32(c.esp + 0x64u);  // 001748B1 mov edx, [esp+0x64]
    W32(c.esp + 0x18u, c.edx);  // 001748B5 mov [esp+0x18], edx
    LoadSS(c, 1, R32(c.esp + 0x18u));  // 001748B9 movss xmm1, dword ptr [esp+0x18]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 001748C2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 001748C6 jp 0x001748D6
        LoadSS(c, 0, R32(0x83F1F8u));  // 001748C8 movss xmm0, dword ptr [0x0083F1F8]
        W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 001748D0 movss [esp+0x60], xmm0
    }
    if (R32(c.esp + 0x5Cu) == c.ebp) {  // 001748DA jnz 0x001748EA
        Push(c, 0x7F6644u);  // 001748DC push 0x7F6644
        c.ecx = c.esp + 0x60u;  // 001748E1 lea ecx, [esp+0x60]
        CallAt(c, 0x0011DD20, 0x001748EA);  // 001748E5 call 0x0011DD20
    }
    W32(c.esp + 0x38u, c.ebp);  // 001748EA mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 001748EE mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 001748F2 mov [esp+0x40], ebp
    Push(c, c.ebp);  // 001748F6 push ebp
    c.ecx = c.esp + 0x3Cu;  // 001748F7 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 001748FB push ecx
    c.eax = 0xD786B4Cu;  // 001748FC mov eax, 0xD786B4C
    Push(c, c.eax);  // 00174901 push eax
    c.edx = c.esp + 0x64u;  // 00174902 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00174906 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 00174907 mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011F5D0, 0x00174911);  // 0017490C call 0x0011F5D0
    c.eax = R32(0x922EE0u);  // 00174911 mov eax, [0x00922EE0]
    c.esp = c.esp + 0x10u;  // 00174916 add esp, 0x10
    if (c.eax != c.ebp) {  // 0017491B jz 0x00174922
        c.ecx = c.eax + 0x4u;  // 0017491D lea ecx, [eax+0x04]
        goto loc_00174924;  // 00174920 jmp 0x00174924
    }
    c.ecx = 0u;  // 00174922 xor ecx, ecx
loc_00174924:
    c.eax = c.esp + 0x13u;  // 00174924 lea eax, [esp+0x13]
    Push(c, c.eax);  // 00174928 push eax
    c.edx = c.esp + 0x68u;  // 00174929 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0017492D push edx
    c.eax = c.esp + 0x68u;  // 0017492E lea eax, [esp+0x68]
    Push(c, c.eax);  // 00174932 push eax
    c.edx = c.esp + 0x24u;  // 00174933 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00174937 push edx
    c.eax = c.esp + 0x6Cu;  // 00174938 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 0017493C push eax
    c.edx = c.esp + 0x4Cu;  // 0017493D lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00174941 push edx
    Push(c, c.ecx);  // 00174942 push ecx
    c.ecx = R32(c.ecx);  // 00174943 mov ecx, [ecx]
    c.eax = c.esp;  // 00174945 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 00174947 mov [esp+0x40], esp
    Push(c, 0x173710u);  // 0017494B push 0x173710
    Push(c, c.ebp);  // 00174950 push ebp
    Push(c, c.ebp);  // 00174951 push ebp
    Push(c, c.ebp);  // 00174952 push ebp
    Push(c, c.ebp);  // 00174953 push ebp
    W8(c.esp + 0x43u, uint8_t(0x1u));  // 00174954 mov byte ptr [esp+0x43], 0x01
    W32(c.esp + 0x48u, c.ebp);  // 00174959 mov [esp+0x48], ebp
    W32(c.eax, c.ecx);  // 0017495D mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x00174964);  // 0017495F call 0x0045DDC0
    c.eax = R32(c.esp + 0x68u);  // 00174964 mov eax, [esp+0x68]
    c.esp = c.esp + 0x30u;  // 00174968 add esp, 0x30
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0017496D mov byte ptr [esp+0x4C], bl
    if (ua == ub) goto loc_001749A6;  // 00174971 jz 0x001749A6
    Push(c, c.eax);  // 00174973 push eax
    CallAt(c, 0x002F5E10, 0x00174979);  // 00174974 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 00174979 add esp, 0x04
    goto loc_001749A6;  // 0017497C jmp 0x001749A6
loc_0017497E:
    c.eax = R32(0x922EE0u);  // 0017497E mov eax, [0x00922EE0]
    if (c.eax != c.ebp) {  // 00174985 jz 0x0017498C
        c.eax = c.eax + 0x4u;  // 00174987 add eax, 0x04
        goto loc_0017498E;  // 0017498A jmp 0x0017498E
    }
    c.eax = 0u;  // 0017498C xor eax, eax
loc_0017498E:
    c.eax = R32(c.eax);  // 0017498E mov eax, [eax]
    Push(c, c.ebp);  // 00174990 push ebp
    Push(c, c.ebp);  // 00174991 push ebp
    Push(c, c.ebp);  // 00174992 push ebp
    c.edx = c.esp + 0x64u;  // 00174993 lea edx, [esp+0x64]
    Push(c, c.edx);  // 00174997 push edx
    Push(c, c.eax);  // 00174998 push eax
    CallAt(c, R32(0x9221DCu), 0x0017499F);  // 00174999 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0017499F add esp, 0x14
    W32(c.esp + 0x14u, c.eax);  // 001749A2 mov [esp+0x14], eax
loc_001749A6:
    if (R32(c.esp + 0x30u) == c.ebp) goto loc_00174CF1;  // 001749AA jz 0x00174CF1
    c.ecx = R32(c.esp + 0x34u);  // 001749B0 mov ecx, [esp+0x34]
    if (int32_t(c.ecx) < int32_t(c.esi)) goto loc_00174CF1;  // 001749B6 jl 0x00174CF1
    c.eax = 0u;  // 001749BC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 001749C0 setnle al
    if (c.eax == c.ebp) goto loc_00174CF1;  // 001749C5 jz 0x00174CF1
    goto loc_001749D0;  // 001749CB jmp 0x001749D0
loc_001749D0:
    c.ebx = c.esi - 0x1u;  // 001749D0 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 001749D5 jnb 0x001749E0
        c.eax = R32(c.esp + 0x2Cu);  // 001749D7 mov eax, [esp+0x2C]
        c.edi = c.eax + c.ebp * 1;  // 001749DB lea edi, [eax+ebp*1]
        goto loc_001749F5;  // 001749DE jmp 0x001749F5
    }
    c.ecx = c.esi + 0x3u;  // 001749E0 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 001749E3 push ecx
    Push(c, c.esi);  // 001749E4 push esi
    c.ecx = c.esp + 0x34u;  // 001749E5 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x001749EE);  // 001749E9 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 001749EE mov edx, [esp+0x2C]
    c.edi = c.edx + c.ebp * 1;  // 001749F2 lea edi, [edx+ebp*1]
loc_001749F5:
    Push(c, c.ecx);  // 001749F5 push ecx
    c.eax = c.esp + 0x60u;  // 001749F6 lea eax, [esp+0x60]
    c.ecx = c.esp;  // 001749FA mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 001749FC mov [esp+0x2C], esp
    Push(c, c.eax);  // 00174A00 push eax
    CallAt(c, 0x0011D5E0, 0x00174A06);  // 00174A01 call 0x0011D5E0
    c.ecx = R32(c.edi);  // 00174A06 mov ecx, [edi]
    Push(c, c.ecx);  // 00174A08 push ecx
    CallAt(c, R32(0x922C44u), 0x00174A0F);  // 00174A09 call [0x00922C44]
    c.eax = R32(c.esp + 0x3Cu);  // 00174A0F mov eax, [esp+0x3C]
    c.esp = c.esp + 0x8u;  // 00174A13 add esp, 0x08
    if (c.ebx < c.eax) {  // 00174A18 jnb 0x00174A23
        c.edx = R32(c.esp + 0x2Cu);  // 00174A1A mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174A1E lea eax, [edx+ebp*1]
        goto loc_00174A38;  // 00174A21 jmp 0x00174A38
    }
    c.eax = c.esi + 0x3u;  // 00174A23 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174A26 push eax
    Push(c, c.esi);  // 00174A27 push esi
    c.ecx = c.esp + 0x34u;  // 00174A28 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174A31);  // 00174A2C call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174A31 mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174A35 lea eax, [ecx+ebp*1]
loc_00174A38:
    c.eax = R32(c.eax);  // 00174A38 mov eax, [eax]
    Push(c, c.eax);  // 00174A3A push eax
    CallAt(c, 0x0011DB20, 0x00174A40);  // 00174A3B call 0x0011DB20
    c.edi = c.eax;  // 00174A40 mov edi, eax
    c.esp = c.esp + 0x4u;  // 00174A42 add esp, 0x04
    if (c.edi == 0) {  // 00174A47 jnz 0x00174A4E
        c.edi = 0x922E94u;  // 00174A49 mov edi, 0x922E94
    }
    Push(c, 0x3873520Au);  // 00174A4E push 0x3873520A
    c.ecx = c.edi;  // 00174A53 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00174A5A);  // 00174A55 call 0x0011DB70
    if (c.eax == 0) {  // 00174A5C jnz 0x00174A7D
        LoadSS(c, 0, R32(0x922EACu));  // 00174A5E movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00174A66 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 00174A6C mov edx, [esp+0x18]
        Push(c, c.edx);  // 00174A70 push edx
        Push(c, 0x3873520Au);  // 00174A71 push 0x3873520A
        c.ecx = c.edi;  // 00174A76 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00174A7D);  // 00174A78 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x60u);  // 00174A7D mov ecx, [esp+0x60]
    W32(c.eax, c.ecx);  // 00174A81 mov [eax], ecx
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00174A87 jnb 0x00174A92
        c.edx = R32(c.esp + 0x2Cu);  // 00174A89 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174A8D lea eax, [edx+ebp*1]
        goto loc_00174AA7;  // 00174A90 jmp 0x00174AA7
    }
    c.eax = c.esi + 0x3u;  // 00174A92 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174A95 push eax
    Push(c, c.esi);  // 00174A96 push esi
    c.ecx = c.esp + 0x34u;  // 00174A97 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174AA0);  // 00174A9B call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174AA0 mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174AA4 lea eax, [ecx+ebp*1]
loc_00174AA7:
    c.eax = R32(c.eax);  // 00174AA7 mov eax, [eax]
    Push(c, c.eax);  // 00174AA9 push eax
    CallAt(c, 0x0011DB20, 0x00174AAF);  // 00174AAA call 0x0011DB20
    c.edi = c.eax;  // 00174AAF mov edi, eax
    c.esp = c.esp + 0x4u;  // 00174AB1 add esp, 0x04
    if (c.edi == 0) {  // 00174AB6 jnz 0x00174ABD
        c.edi = 0x922E94u;  // 00174AB8 mov edi, 0x922E94
    }
    Push(c, 0xB873524Fu);  // 00174ABD push 0xB873524F
    c.ecx = c.edi;  // 00174AC2 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00174AC9);  // 00174AC4 call 0x0011DB70
    if (c.eax == 0) {  // 00174ACB jnz 0x00174AEC
        LoadSS(c, 0, R32(0x922EACu));  // 00174ACD movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00174AD5 movss [esp+0x1C], xmm0
        c.edx = R32(c.esp + 0x1Cu);  // 00174ADB mov edx, [esp+0x1C]
        Push(c, c.edx);  // 00174ADF push edx
        Push(c, 0xB873524Fu);  // 00174AE0 push 0xB873524F
        c.ecx = c.edi;  // 00174AE5 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00174AEC);  // 00174AE7 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x64u);  // 00174AEC mov ecx, [esp+0x64]
    W32(c.eax, c.ecx);  // 00174AF0 mov [eax], ecx
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00174AF6 jnb 0x00174B01
        c.edx = R32(c.esp + 0x2Cu);  // 00174AF8 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174AFC lea eax, [edx+ebp*1]
        goto loc_00174B16;  // 00174AFF jmp 0x00174B16
    }
    c.eax = c.esi + 0x3u;  // 00174B01 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174B04 push eax
    Push(c, c.esi);  // 00174B05 push esi
    c.ecx = c.esp + 0x34u;  // 00174B06 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174B0F);  // 00174B0A call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174B0F mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174B13 lea eax, [ecx+ebp*1]
loc_00174B16:
    c.eax = R32(c.eax);  // 00174B16 mov eax, [eax]
    Push(c, c.eax);  // 00174B18 push eax
    CallAt(c, 0x0011DB20, 0x00174B1E);  // 00174B19 call 0x0011DB20
    c.edi = c.eax;  // 00174B1E mov edi, eax
    c.esp = c.esp + 0x4u;  // 00174B20 add esp, 0x04
    if (c.edi == 0) {  // 00174B25 jnz 0x00174B2C
        c.edi = 0x922E94u;  // 00174B27 mov edi, 0x922E94
    }
    Push(c, 0x766FE577u);  // 00174B2C push 0x766FE577
    c.ecx = c.edi;  // 00174B31 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00174B38);  // 00174B33 call 0x0011DB70
    if (c.eax == 0) {  // 00174B3A jnz 0x00174B5B
        LoadSS(c, 0, R32(0x922EACu));  // 00174B3C movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00174B44 movss [esp+0x20], xmm0
        c.edx = R32(c.esp + 0x20u);  // 00174B4A mov edx, [esp+0x20]
        Push(c, c.edx);  // 00174B4E push edx
        Push(c, 0x766FE577u);  // 00174B4F push 0x766FE577
        c.ecx = c.edi;  // 00174B54 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00174B5B);  // 00174B56 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x68u);  // 00174B5B mov ecx, [esp+0x68]
    W32(c.eax, c.ecx);  // 00174B5F mov [eax], ecx
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00174B65 jnb 0x00174B70
        c.edx = R32(c.esp + 0x2Cu);  // 00174B67 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174B6B lea eax, [edx+ebp*1]
        goto loc_00174B85;  // 00174B6E jmp 0x00174B85
    }
    c.eax = c.esi + 0x3u;  // 00174B70 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174B73 push eax
    Push(c, c.esi);  // 00174B74 push esi
    c.ecx = c.esp + 0x34u;  // 00174B75 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174B7E);  // 00174B79 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174B7E mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174B82 lea eax, [ecx+ebp*1]
loc_00174B85:
    c.eax = R32(c.eax);  // 00174B85 mov eax, [eax]
    Push(c, c.eax);  // 00174B87 push eax
    CallAt(c, 0x0011DB20, 0x00174B8D);  // 00174B88 call 0x0011DB20
    c.edi = c.eax;  // 00174B8D mov edi, eax
    c.esp = c.esp + 0x4u;  // 00174B8F add esp, 0x04
    if (c.edi == 0) {  // 00174B94 jnz 0x00174B9B
        c.edi = 0x922E94u;  // 00174B96 mov edi, 0x922E94
    }
    Push(c, 0x166FE566u);  // 00174B9B push 0x166FE566
    c.ecx = c.edi;  // 00174BA0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00174BA7);  // 00174BA2 call 0x0011DB70
    if (c.eax == 0) {  // 00174BA9 jnz 0x00174BCA
        LoadSS(c, 0, R32(0x922EACu));  // 00174BAB movss xmm0, dword ptr [0x00922EAC]
        W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00174BB3 movss [esp+0x24], xmm0
        c.edx = R32(c.esp + 0x24u);  // 00174BB9 mov edx, [esp+0x24]
        Push(c, c.edx);  // 00174BBD push edx
        Push(c, 0x166FE566u);  // 00174BBE push 0x166FE566
        c.ecx = c.edi;  // 00174BC3 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00174BCA);  // 00174BC5 call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0x6Cu);  // 00174BCA mov ecx, [esp+0x6C]
    W32(c.eax, c.ecx);  // 00174BCE mov [eax], ecx
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00174BD4 jnb 0x00174BDF
        c.edx = R32(c.esp + 0x2Cu);  // 00174BD6 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174BDA lea eax, [edx+ebp*1]
        goto loc_00174BF4;  // 00174BDD jmp 0x00174BF4
    }
    c.eax = c.esi + 0x3u;  // 00174BDF lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174BE2 push eax
    Push(c, c.esi);  // 00174BE3 push esi
    c.ecx = c.esp + 0x34u;  // 00174BE4 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174BED);  // 00174BE8 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174BED mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174BF1 lea eax, [ecx+ebp*1]
loc_00174BF4:
    c.edx = R32(c.eax);  // 00174BF4 mov edx, [eax]
    Push(c, c.ecx);  // 00174BF6 push ecx
    c.ecx = c.esp;  // 00174BF7 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00174BF9 mov [esp+0x2C], esp
    W32(c.ecx, c.edx);  // 00174BFD mov [ecx], edx
    CallAt(c, 0x0012DC90, 0x00174C04);  // 00174BFF call 0x0012DC90
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x74u)));  // 00174C04 mov cl, byte ptr [esp+0x74]
    W8(c.eax, uint8_t((c.ecx & 0xFF)));  // 00174C08 mov byte ptr [eax], cl
    c.eax = R32(c.esp + 0x38u);  // 00174C0A mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 00174C0E add esp, 0x04
    if (c.ebx < c.eax) {  // 00174C13 jnb 0x00174C1E
        c.edx = R32(c.esp + 0x2Cu);  // 00174C15 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174C19 lea eax, [edx+ebp*1]
        goto loc_00174C33;  // 00174C1C jmp 0x00174C33
    }
    c.eax = c.esi + 0x3u;  // 00174C1E lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174C21 push eax
    Push(c, c.esi);  // 00174C22 push esi
    c.ecx = c.esp + 0x34u;  // 00174C23 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174C2C);  // 00174C27 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174C2C mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174C30 lea eax, [ecx+ebp*1]
loc_00174C33:
    c.eax = R32(c.eax);  // 00174C33 mov eax, [eax]
    Push(c, c.eax);  // 00174C35 push eax
    CallAt(c, 0x0011DB20, 0x00174C3B);  // 00174C36 call 0x0011DB20
    c.edi = c.eax;  // 00174C3B mov edi, eax
    c.esp = c.esp + 0x4u;  // 00174C3D add esp, 0x04
    if (c.edi == 0) {  // 00174C42 jnz 0x00174C49
        c.edi = 0x922E94u;  // 00174C44 mov edi, 0x922E94
    }
    Push(c, 0x7F3C9F90u);  // 00174C49 push 0x7F3C9F90
    c.ecx = c.edi;  // 00174C4E mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00174C55);  // 00174C50 call 0x0011DB70
    if (c.eax == 0) {  // 00174C57 jnz 0x00174C6B
        c.eax = R32(0x922EC0u);  // 00174C59 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00174C5E push eax
        Push(c, 0x7F3C9F90u);  // 00174C5F push 0x7F3C9F90
        c.ecx = c.edi;  // 00174C64 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00174C6B);  // 00174C66 call 0x0011EA10
    }
    W32(c.eax, 0x1u);  // 00174C6B mov dword ptr [eax], 0x01
    if (c.ebx < R32(c.esp + 0x34u)) {  // 00174C75 jnb 0x00174C80
        c.edx = R32(c.esp + 0x2Cu);  // 00174C77 mov edx, [esp+0x2C]
        c.eax = c.edx + c.ebp * 1;  // 00174C7B lea eax, [edx+ebp*1]
        goto loc_00174C95;  // 00174C7E jmp 0x00174C95
    }
    c.eax = c.esi + 0x3u;  // 00174C80 lea eax, [esi+0x03]
    Push(c, c.eax);  // 00174C83 push eax
    Push(c, c.esi);  // 00174C84 push esi
    c.ecx = c.esp + 0x34u;  // 00174C85 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x00174C8E);  // 00174C89 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 00174C8E mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 00174C92 lea eax, [ecx+ebp*1]
loc_00174C95:
    c.eax = R32(c.eax);  // 00174C95 mov eax, [eax]
    Push(c, c.eax);  // 00174C97 push eax
    CallAt(c, 0x0011DB20, 0x00174C9D);  // 00174C98 call 0x0011DB20
    c.edi = c.eax;  // 00174C9D mov edi, eax
    c.esp = c.esp + 0x4u;  // 00174C9F add esp, 0x04
    if (c.edi == 0) {  // 00174CA4 jnz 0x00174CAB
        c.edi = 0x922E94u;  // 00174CA6 mov edi, 0x922E94
    }
    Push(c, 0x54E90118u);  // 00174CAB push 0x54E90118
    c.ecx = c.edi;  // 00174CB0 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00174CB7);  // 00174CB2 call 0x0011DB70
    if (c.eax == 0) {  // 00174CB9 jnz 0x00174CCD
        c.eax = R32(0x922EC0u);  // 00174CBB mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00174CC0 push eax
        Push(c, 0x54E90118u);  // 00174CC1 push 0x54E90118
        c.ecx = c.edi;  // 00174CC6 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00174CCD);  // 00174CC8 call 0x0011EA10
    }
    c.edx = R32(c.esp + 0x14u);  // 00174CCD mov edx, [esp+0x14]
    W32(c.eax, c.edx);  // 00174CD1 mov [eax], edx
    c.ecx = R32(c.esp + 0x34u);  // 00174CD3 mov ecx, [esp+0x34]
    c.esi = c.esi + 1u;  // 00174CD7 inc esi
    c.edx = 0u;  // 00174CD8 xor edx, edx
    c.eax = c.esi - 0x1u;  // 00174CDA lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 00174CDD add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 00174CE2 setl dl
    c.eax = c.edx;  // 00174CE5 mov eax, edx
    if (c.eax != 0) goto loc_001749D0;  // 00174CE9 jnz 0x001749D0
    c.ebp = 0u;  // 00174CEF xor ebp, ebp
loc_00174CF1:
    c.eax = R32(c.esp + 0x2Cu);  // 00174CF1 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00174CF7 mov byte ptr [esp+0x4C], 0x01
    if (ua != ub) {  // 00174CFC jz 0x00174D07
        Push(c, c.eax);  // 00174CFE push eax
        CallAt(c, 0x002F5E10, 0x00174D04);  // 00174CFF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00174D04 add esp, 0x04
    }
    c.ecx = c.esp + 0x58u;  // 00174D07 lea ecx, [esp+0x58]
    W8(c.esp + 0x4Cu, uint8_t(0x0u));  // 00174D0B mov byte ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D640, 0x00174D15);  // 00174D10 call 0x0011D640
    c.ecx = c.esp + 0x5Cu;  // 00174D15 lea ecx, [esp+0x5C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 00174D19 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00174D26);  // 00174D21 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 00174D26 mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00174D2A pop edi
    c.esi = Pop(c);  // 00174D2B pop esi
    c.ebp = Pop(c);  // 00174D2C pop ebp
    W32(c.fs_base, c.ecx);  // 00174D2D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00174D34 pop ebx
    c.esp = c.esp + 0x40u;  // 00174D35 add esp, 0x40
    return Ret(c);  // 00174D38 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00153420) { decomp::BroScr_TankHullGunnerThink(ctx); }
DECOMP_FUNC(001542B0) { decomp::BroScr_VehicleMountRiders(ctx); }
DECOMP_FUNC(0015D7B0) { decomp::BroScr_TreeBurstSetup(ctx); }
DECOMP_FUNC(0015DEF0) { decomp::Bro__treeburst_gmi__tree_burst_playBurst(ctx); }
DECOMP_FUNC(0015EED0) { decomp::BroScr_TankShellReadyHud_2(ctx); }
DECOMP_FUNC(0015F720) { decomp::BroScr_FxCreationSoundThink(ctx); }
DECOMP_FUNC(00163B40) { decomp::BroScr_TreadFx(ctx); }
DECOMP_FUNC(001642B0) { decomp::BroScr_WindowBreakThink(ctx); }
DECOMP_FUNC(00164750) { decomp::BroScr_StartLoopingFx(ctx); }
DECOMP_FUNC(00165960) { decomp::BroScr_SetupTreeBursts(ctx); }
DECOMP_FUNC(00169E50) { decomp::BroScr_DroneMain(ctx); }
DECOMP_FUNC(0016ACE0) { decomp::BroScr_VehicleRidersThink(ctx); }
DECOMP_FUNC(0016D3B0) { decomp::BroScr_DroneFollowSpline(ctx); }
DECOMP_FUNC(0016DAE0) { decomp::BroScr_DroneVehicleRiders(ctx); }
DECOMP_FUNC(0016E270) { decomp::BroScr_ReplaceRiderAtTag(ctx); }
DECOMP_FUNC(0016E760) { decomp::BroScr_MortarThink(ctx); }
DECOMP_FUNC(0016F040) { decomp::BroScr_StukaBombImpact(ctx); }
DECOMP_FUNC(0016FC30) { decomp::BroScr_PlaneDropBomb(ctx); }
DECOMP_FUNC(00171970) { decomp::BroScr_DroneDeathThink(ctx); }
DECOMP_FUNC(00173C50) { decomp::BroScr_PathMoverRun(ctx); }
DECOMP_FUNC(00174810) { decomp::BroScr_SpawnEventDrones(ctx); }
