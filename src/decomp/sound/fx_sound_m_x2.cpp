// sound/fx_sound: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

// FxSoundComponent_Update (0029D7C0)
void FxSoundComponent_Update(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 0029D7C0 push ebp
    c.ebp = c.esp;  // 0029D7C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0029D7C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x34u;  // 0029D7C6 sub esp, 0x34
    LoadSS(c, 0, R32(c.ebp + 0x8u));  // 0029D7C9 movss xmm0, dword ptr [ebp+0x08]
    Push(c, c.ebx);  // 0029D7CE push ebx
    Push(c, c.esi);  // 0029D7CF push esi
    Push(c, c.edi);  // 0029D7D0 push edi
    c.edi = c.ecx;  // 0029D7D1 mov edi, ecx
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.edi + 0x24u));  // 0029D7D3 addss xmm0, [edi+0x24]
    W16(c.edi + 0x28u, uint16_t(uint32_t(R16(c.edi + 0x28u)) + 1u));  // 0029D7D8 inc word ptr [edi+0x28]
    LoadSS(c, 1, R32(c.edi + 0x20u));  // 0029D7DC movss xmm1, dword ptr [edi+0x20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 0029D7E4 movss [edi+0x24], xmm0
    if (fa > fb) goto loc_0029DF4A;  // 0029D7E9 jnbe 0x0029DF4A
    c.esi = R32(c.edi + 0xCu);  // 0029D7EF mov esi, [edi+0x0C]
    c.eax = c.esi;  // 0029D7F2 mov eax, esi
    c.eax = c.eax & 0xFFFu;  // 0029D7F4 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029DF4A;  // 0029D7FE jnl 0x0029DF4A
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0029D804 mov edx, [eax*8+0x97A96C]
    c.ecx = c.esi;  // 0029D80B mov ecx, esi
    c.ecx = c.ecx >> 12u;  // 0029D80D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0029DF4A;  // 0029D812 jnz 0x0029DF4A
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 0029D818 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_0029DF4A;  // 0029D821 jz 0x0029DF4A
    SetLow16(c.ebx, uint32_t(R16(c.edi + 0x2Au)));  // 0029D827 mov bx, word ptr [edi+0x2A]
    SetLow8(c.edx, (c.ebx & 0xFF));  // 0029D82B mov dl, bl
    SetLow8(c.edx, (c.edx & 0xFF) >> 5u);  // 0029D82D shr dl, 0x05
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0029D9A8;  // 0029D833 jz 0x0029D9A8
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0029D839 mov al, bl
    SetLow8(c.eax, (c.eax & 0xFF) >> 1u);  // 0029D83B shr al, 0x01
    if (((c.eax & 0xFF) & 0x1u) == 0) goto loc_0029D9A8;  // 0029D83F jz 0x0029D9A8
    c.eax = c.edi + 0x64u;  // 0029D845 lea eax, [edi+0x64]
    CallAt(c, 0x00013890, 0x0029D84D);  // 0029D848 call 0x00013890
    if (c.eax != 0) goto loc_0029D9A8;  // 0029D84F jnz 0x0029D9A8
    c.ecx = R32(0x95F534u);  // 0029D855 mov ecx, [0x0095F534]
    c.edx = R32(c.ecx + 0x4u);  // 0029D85B mov edx, [ecx+0x04]
    c.eax = c.edi;  // 0029D85E mov eax, edi
    W32(c.esp + 0x1Cu, c.edx);  // 0029D860 mov [esp+0x1C], edx
    CallAt(c, 0x000241D0, 0x0029D869);  // 0029D864 call 0x000241D0
    LoadSS(c, 0, R32(c.eax + 0x140u));  // 0029D869 movss xmm0, dword ptr [eax+0x140]
    c.eax = R32(c.esp + 0x1Cu);  // 0029D871 mov eax, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 0029D875 subss xmm0, [eax+0x140]
    c.eax = c.edi;  // 0029D87D mov eax, edi
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0029D87F movss [esp+0x20], xmm0
    CallAt(c, 0x000241D0, 0x0029D88A);  // 0029D885 call 0x000241D0
    LoadSS(c, 0, R32(c.eax + 0x144u));  // 0029D88A movss xmm0, dword ptr [eax+0x144]
    c.ecx = R32(c.esp + 0x1Cu);  // 0029D892 mov ecx, [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x144u);  // 0029D896 subss xmm0, [ecx+0x144]
    c.eax = c.edi;  // 0029D89E mov eax, edi
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0029D8A0 movss [esp+0x24], xmm0
    CallAt(c, 0x000241D0, 0x0029D8AB);  // 0029D8A6 call 0x000241D0
    LoadSS(c, 1, R32(c.esp + 0x24u));  // 0029D8AB movss xmm1, dword ptr [esp+0x24]
    c.edx = R32(c.esp + 0x1Cu);  // 0029D8B1 mov edx, [esp+0x1C]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 0029D8B5 movss xmm0, dword ptr [eax+0x148]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.edx + 0x148u);  // 0029D8BD subss xmm0, [edx+0x148]
    c.xmm[2] = c.xmm[1];  // 0029D8C5 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029D8C8 mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 0029D8CC movss xmm1, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[0].f[0]);  // 0029D8D2 mulss xmm0, xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029D8D6 addss xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 0029D8DA movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029D8DD mulss xmm2, xmm1
    LoadSS(c, 1, R32(c.edi + 0x50u));  // 0029D8E1 movss xmm1, dword ptr [edi+0x50]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0029D8E6 addss xmm0, xmm2
    c.xmm[2] = c.xmm[1];  // 0029D8EA movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0029D8ED mulss xmm2, xmm1
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_0029D9A8;  // 0029D8F4 jbe 0x0029D9A8
    SetLow8(c.ecx, (c.ebx & 0xFF));  // 0029D8FA mov cl, bl
    SetLow8(c.ecx, (c.ecx & 0xFF) >> 6u);  // 0029D8FC shr cl, 0x06
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 0029D8FF and cl, 0x01
    ua = (c.ecx & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.ecx & 0xFF)));  // 0029D902 mov byte ptr [esp+0x1B], cl
    if (ua != 0) {  // 0029D906 jz 0x0029D90D
        c.eax = c.edi + 0x30u;  // 0029D908 lea eax, [edi+0x30]
        goto loc_0029D91C;  // 0029D90B jmp 0x0029D91C
    }
    c.eax = c.esp + 0x20u;  // 0029D90D lea eax, [esp+0x20]
    c.edx = c.edi;  // 0029D911 mov edx, edi
    CallAt(c, 0x0029B0F0, 0x0029D918);  // 0029D913 call 0x0029B0F0
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Bu)));  // 0029D918 mov cl, byte ptr [esp+0x1B]
loc_0029D91C:
    c.edx = R32(c.eax);  // 0029D91C mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0029D91E mov [esp+0x30], edx
    c.edx = R32(c.eax + 0x4u);  // 0029D922 mov edx, [eax+0x04]
    W32(c.esp + 0x34u, c.edx);  // 0029D925 mov [esp+0x34], edx
    c.edx = R32(c.eax + 0x8u);  // 0029D929 mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0029D92C mov eax, [eax+0x0C]
    W32(c.esp + 0x3Cu, c.eax);  // 0029D92F mov [esp+0x3C], eax
    c.eax = 0u;  // 0029D933 xor eax, eax
    ua = (c.ecx & 0xFF);
    c.ecx = R32(0x82E110u);  // 0029D937 mov ecx, [0x0082E110]
    W32(c.esp + 0x38u, c.edx);  // 0029D93D mov [esp+0x38], edx
    c.edx = R32(0x82E114u);  // 0029D941 mov edx, [0x0082E114]
    W32(c.esp + 0x20u, c.ecx);  // 0029D947 mov [esp+0x20], ecx
    c.ecx = R32(0x82E118u);  // 0029D94B mov ecx, [0x0082E118]
    W32(c.esp + 0x24u, c.edx);  // 0029D951 mov [esp+0x24], edx
    c.edx = R32(0x82E11Cu);  // 0029D955 mov edx, [0x0082E11C]
    W32(c.esp + 0x28u, c.ecx);  // 0029D95B mov [esp+0x28], ecx
    c.ecx = R32(c.edi + 0x50u);  // 0029D95F mov ecx, [edi+0x50]
    Push(c, c.ecx);  // 0029D962 push ecx
    c.ecx = R32(c.edi + 0x58u);  // 0029D963 mov ecx, [edi+0x58]
    W32(c.esp + 0x30u, c.edx);  // 0029D966 mov [esp+0x30], edx
    c.edx = R32(c.edi + 0x4Cu);  // 0029D96A mov edx, [edi+0x4C]
    Push(c, c.edx);  // 0029D96D push edx
    c.edx = R32(c.edi + 0x40u);  // 0029D96E mov edx, [edi+0x40]
    Push(c, c.ecx);  // 0029D971 push ecx
    SetLow8(c.eax, (ua != 0) ? 1u : 0u);  // 0029D972 setnz al
    Push(c, c.edx);  // 0029D975 push edx
    SetLow8(c.ebx, (c.ebx & 0xFF) >> 3u);  // 0029D976 shr bl, 0x03
    c.ecx = c.esp + 0x30u;  // 0029D979 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0029D97D push ecx
    c.ecx = R32(0x95F4C4u);  // 0029D97E mov ecx, [0x0095F4C4]
    c.edx = c.esp + 0x44u;  // 0029D984 lea edx, [esp+0x44]
    Push(c, c.edx);  // 0029D988 push edx
    c.eax = c.eax - 1u;  // 0029D989 dec eax
    Push(c, 0x0u);  // 0029D98A push 0x00
    c.eax = c.eax & c.esi;  // 0029D98C and eax, esi
    c.ebx = c.ebx & 0xFFFFFF01u;  // 0029D98E and ebx, 0xFFFFFF01
    Push(c, c.ebx);  // 0029D994 push ebx
    Push(c, c.eax);  // 0029D995 push eax
    c.eax = c.esp + 0x40u;  // 0029D996 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0029D99A push eax
    c.eax = R32(c.edi + 0x68u);  // 0029D99B mov eax, [edi+0x68]
    CallAt(c, 0x002C30A0, 0x0029D9A3);  // 0029D99E call 0x002C30A0
    c.ecx = R32(c.eax);  // 0029D9A3 mov ecx, [eax]
    W32(c.edi + 0x64u, c.ecx);  // 0029D9A5 mov [edi+0x64], ecx
loc_0029D9A8:
    SetLow8(c.edx, uint32_t(R8(c.edi + 0x2Au)));  // 0029D9A8 mov dl, byte ptr [edi+0x2A]
    SetLow8(c.edx, (c.edx & 0xFF) >> 1u);  // 0029D9AB shr dl, 0x01
    if (((c.edx & 0xFF) & 0x1u) != 0) goto loc_0029DDD4;  // 0029D9B0 jnz 0x0029DDD4
    LoadSS(c, 0, R32(c.edi + 0x44u));  // 0029D9B6 movss xmm0, dword ptr [edi+0x44]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB34u)));  // 0029D9C2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0029D9C6 jp 0x0029D9CA
        goto loc_0029D9DA;  // 0029D9C8 jmp 0x0029D9DA
    }
    c.eax = R32(c.edi + 0x48u);  // 0029D9CA mov eax, [edi+0x48]
    c.ecx = R32(c.edi + 0x44u);  // 0029D9CD mov ecx, [edi+0x44]
    Push(c, c.eax);  // 0029D9D0 push eax
    Push(c, c.ecx);  // 0029D9D1 push ecx
    CallAt(c, 0x002969A0, 0x0029D9D7);  // 0029D9D2 call 0x002969A0
    c.esp = c.esp + 0x8u;  // 0029D9D7 add esp, 0x08
loc_0029D9DA:
    c.eax = R32(c.edi + 0x68u);  // 0029D9DA mov eax, [edi+0x68]
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.edi + 0x58u, c.xmm[0].u[0]);  // 0029D9E0 movss [edi+0x58], xmm0
    if (ua == ub) goto loc_0029DEBB;  // 0029D9E5 jz 0x0029DEBB
    Push(c, 0x3F800000u);  // 0029D9EB push 0x3F800000
    Push(c, 0x0u);  // 0029D9F0 push 0x00
    Push(c, c.eax);  // 0029D9F2 push eax
    CallAt(c, 0x000C59B0, 0x0029D9F8);  // 0029D9F3 call 0x000C59B0
    x87_push(c, double(F(0x83EAFCu)));  // 0029D9F8 fld [0x0083EAFC]
    c.esp = c.esp + 0xCu;  // 0029D9FE add esp, 0x0C
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0029DA01 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0029DA03 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 0029DA05 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0029DEBB;  // 0029DA09 jnp 0x0029DEBB
    SetLow16(c.ebx, uint32_t(R16(c.edi + 0x2Au)));  // 0029DA0F mov bx, word ptr [edi+0x2A]
    SetLow8(c.edx, (c.ebx & 0xFF));  // 0029DA13 mov dl, bl
    SetLow8(c.edx, (c.edx & 0xFF) >> 4u);  // 0029DA15 shr dl, 0x04
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0029DB8B;  // 0029DA1B jz 0x0029DB8B
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0029DA21 mov al, bl
    SetLow8(c.eax, (c.eax & 0xFF) >> 6u);  // 0029DA23 shr al, 0x06
    if (((c.eax & 0xFF) & 0x1u) != 0) {  // 0029DA28 jz 0x0029DA2F
        c.eax = c.edi + 0x30u;  // 0029DA2A lea eax, [edi+0x30]
        goto loc_0029DA73;  // 0029DA2D jmp 0x0029DA73
    }
    c.eax = c.edi;  // 0029DA2F mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DA36);  // 0029DA31 call 0x000241D0
    if (c.eax != 0) {  // 0029DA38 jz 0x0029DA48
        c.eax = c.edi;  // 0029DA3A mov eax, edi
        CallAt(c, 0x000241D0, 0x0029DA41);  // 0029DA3C call 0x000241D0
        c.eax = c.eax + 0x140u;  // 0029DA41 add eax, 0x140
        goto loc_0029DA73;  // 0029DA46 jmp 0x0029DA73
    }
    c.ecx = R32(0x82E290u);  // 0029DA48 mov ecx, [0x0082E290]
    c.eax = R32(0x82E298u);  // 0029DA4E mov eax, [0x0082E298]
    c.edx = R32(0x82E294u);  // 0029DA53 mov edx, [0x0082E294]
    W32(c.esp + 0x30u, c.ecx);  // 0029DA59 mov [esp+0x30], ecx
    c.ecx = R32(0x82E29Cu);  // 0029DA5D mov ecx, [0x0082E29C]
    W32(c.esp + 0x38u, c.eax);  // 0029DA63 mov [esp+0x38], eax
    W32(c.esp + 0x34u, c.edx);  // 0029DA67 mov [esp+0x34], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0029DA6B mov [esp+0x3C], ecx
    c.eax = c.esp + 0x30u;  // 0029DA6F lea eax, [esp+0x30]
loc_0029DA73:
    c.edx = R32(c.eax);  // 0029DA73 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0029DA75 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.edx);  // 0029DA78 mov [esp+0x20], edx
    c.edx = R32(c.eax + 0x8u);  // 0029DA7C mov edx, [eax+0x08]
    c.eax = R32(c.eax + 0xCu);  // 0029DA7F mov eax, [eax+0x0C]
    W32(c.esp + 0x24u, c.ecx);  // 0029DA82 mov [esp+0x24], ecx
    c.ecx = R32(0x82E110u);  // 0029DA86 mov ecx, [0x0082E110]
    W32(c.esp + 0x28u, c.edx);  // 0029DA8C mov [esp+0x28], edx
    c.edx = R32(0x82E114u);  // 0029DA90 mov edx, [0x0082E114]
    W32(c.esp + 0x2Cu, c.eax);  // 0029DA96 mov [esp+0x2C], eax
    c.eax = R32(0x82E118u);  // 0029DA9A mov eax, [0x0082E118]
    W32(c.esp + 0x30u, c.ecx);  // 0029DA9F mov [esp+0x30], ecx
    c.ecx = R32(0x82E11Cu);  // 0029DAA3 mov ecx, [0x0082E11C]
    W32(c.esp + 0x34u, c.edx);  // 0029DAA9 mov [esp+0x34], edx
    c.edx = R32(c.edi + 0x50u);  // 0029DAAD mov edx, [edi+0x50]
    Push(c, c.edx);  // 0029DAB0 push edx
    c.edx = R32(c.edi + 0x40u);  // 0029DAB1 mov edx, [edi+0x40]
    W32(c.esp + 0x3Cu, c.eax);  // 0029DAB4 mov [esp+0x3C], eax
    c.eax = R32(c.edi + 0x4Cu);  // 0029DAB8 mov eax, [edi+0x4C]
    Push(c, c.eax);  // 0029DABB push eax
    W32(c.esp + 0x44u, c.ecx);  // 0029DABC mov [esp+0x44], ecx
    c.ecx = R32(c.edi + 0x58u);  // 0029DAC0 mov ecx, [edi+0x58]
    Push(c, c.ecx);  // 0029DAC3 push ecx
    Push(c, c.edx);  // 0029DAC4 push edx
    c.edx = R32(c.edi + 0xCu);  // 0029DAC5 mov edx, [edi+0x0C]
    SetLow8(c.ebx, (c.ebx & 0xFF) >> 3u);  // 0029DAC8 shr bl, 0x03
    c.eax = c.esp + 0x40u;  // 0029DACB lea eax, [esp+0x40]
    Push(c, c.eax);  // 0029DACF push eax
    c.ecx = c.esp + 0x34u;  // 0029DAD0 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0029DAD4 push ecx
    c.ecx = R32(0x95F4C4u);  // 0029DAD5 mov ecx, [0x0095F4C4]
    Push(c, 0x0u);  // 0029DADB push 0x00
    c.ebx = c.ebx & 0xFFFFFF01u;  // 0029DADD and ebx, 0xFFFFFF01
    Push(c, c.ebx);  // 0029DAE3 push ebx
    Push(c, c.edx);  // 0029DAE4 push edx
    c.eax = c.esp + 0x40u;  // 0029DAE5 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0029DAE9 push eax
    c.eax = R32(c.edi + 0x68u);  // 0029DAEA mov eax, [edi+0x68]
    CallAt(c, 0x002C3120, 0x0029DAF2);  // 0029DAED call 0x002C3120
    c.ecx = R32(c.eax);  // 0029DAF2 mov ecx, [eax]
    c.ebx = c.edi + 0x64u;  // 0029DAF4 lea ebx, [edi+0x64]
    c.eax = c.ebx;  // 0029DAF7 mov eax, ebx
    W32(c.ebx, c.ecx);  // 0029DAF9 mov [ebx], ecx
    CallAt(c, 0x00013890, 0x0029DB00);  // 0029DAFB call 0x00013890
    if (c.eax == 0) goto loc_0029DEBB;  // 0029DB02 jz 0x0029DEBB
    c.eax = c.ebx;  // 0029DB08 mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DB0F);  // 0029DB0A call 0x00013890
    if (R32(c.eax) != 0xFFFFFFFFu) goto loc_0029DD56;  // 0029DB12 jnz 0x0029DD56
    SetLow8(c.edx, uint32_t(R8(c.edi + 0x2Au)));  // 0029DB18 mov dl, byte ptr [edi+0x2A]
    SetLow8(c.edx, (c.edx & 0xFF) >> 3u);  // 0029DB1B shr dl, 0x03
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0029DD56;  // 0029DB21 jz 0x0029DD56
    c.ecx = R32(0x82E114u);  // 0029DB27 mov ecx, [0x0082E114]
    c.eax = R32(0x82E110u);  // 0029DB2D mov eax, [0x0082E110]
    c.edx = R32(0x82E118u);  // 0029DB32 mov edx, [0x0082E118]
    W32(c.esp + 0x34u, c.ecx);  // 0029DB38 mov [esp+0x34], ecx
    c.ecx = R32(c.edi + 0x50u);  // 0029DB3C mov ecx, [edi+0x50]
    Push(c, c.ecx);  // 0029DB3F push ecx
    c.ecx = R32(c.edi + 0x40u);  // 0029DB40 mov ecx, [edi+0x40]
    W32(c.esp + 0x34u, c.eax);  // 0029DB43 mov [esp+0x34], eax
    c.eax = R32(0x82E11Cu);  // 0029DB47 mov eax, [0x0082E11C]
    W32(c.esp + 0x3Cu, c.edx);  // 0029DB4C mov [esp+0x3C], edx
    c.edx = R32(c.edi + 0x4Cu);  // 0029DB50 mov edx, [edi+0x4C]
    Push(c, c.edx);  // 0029DB53 push edx
    W32(c.esp + 0x44u, c.eax);  // 0029DB54 mov [esp+0x44], eax
    c.eax = R32(c.edi + 0x58u);  // 0029DB58 mov eax, [edi+0x58]
    Push(c, c.eax);  // 0029DB5B push eax
    Push(c, c.ecx);  // 0029DB5C push ecx
    c.ecx = R32(c.edi + 0xCu);  // 0029DB5D mov ecx, [edi+0x0C]
    c.edx = c.esp + 0x40u;  // 0029DB60 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0029DB64 push edx
    c.eax = c.esp + 0x34u;  // 0029DB65 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0029DB69 push eax
    c.eax = R32(c.edi + 0x68u);  // 0029DB6A mov eax, [edi+0x68]
    Push(c, 0x0u);  // 0029DB6D push 0x00
    Push(c, 0x0u);  // 0029DB6F push 0x00
    Push(c, c.ecx);  // 0029DB71 push ecx
    c.ecx = R32(0x95F4C4u);  // 0029DB72 mov ecx, [0x0095F4C4]
    c.edx = c.esp + 0x40u;  // 0029DB78 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0029DB7C push edx
    CallAt(c, 0x002C3120, 0x0029DB82);  // 0029DB7D call 0x002C3120
    c.eax = R32(c.eax);  // 0029DB82 mov eax, [eax]
    W32(c.ebx, c.eax);  // 0029DB84 mov [ebx], eax
    goto loc_0029DD21;  // 0029DB86 jmp 0x0029DD21
loc_0029DB8B:
    c.ecx = uint32_t(R16(c.edi + 0x5Eu));  // 0029DB8B movzx ecx, word ptr [edi+0x5E]
    c.esi = c.edi + 0xCu;  // 0029DB8F lea esi, [edi+0x0C]
    Push(c, c.ecx);  // 0029DB92 push ecx
    c.eax = c.esi;  // 0029DB93 mov eax, esi
    CallAt(c, 0x00013860, 0x0029DB9A);  // 0029DB95 call 0x00013860
    c.edx = R32(c.edi + 0x4u);  // 0029DB9A mov edx, [edi+0x04]
    Push(c, c.eax);  // 0029DB9D push eax
    c.eax = R32(0x95F5B4u);  // 0029DB9E mov eax, [0x0095F5B4]
    Push(c, c.edx);  // 0029DBA3 push edx
    Push(c, c.eax);  // 0029DBA4 push eax
    CallAt(c, 0x0029B680, 0x0029DBAA);  // 0029DBA5 call 0x0029B680
    SetLow16(c.ebx, uint32_t(R16(c.edi + 0x2Au)));  // 0029DBAA mov bx, word ptr [edi+0x2A]
    SetLow8(c.eax, (c.ebx & 0xFF));  // 0029DBAE mov al, bl
    SetLow8(c.eax, (c.eax & 0xFF) >> 6u);  // 0029DBB0 shr al, 0x06
    SetLow8(c.eax, (c.eax & 0xFF) & 0x1u);  // 0029DBB3 and al, 0x01
    ua = (c.eax & 0xFF);
    W8(c.esp + 0x1Bu, uint8_t((c.eax & 0xFF)));  // 0029DBB5 mov byte ptr [esp+0x1B], al
    if (ua != 0) {  // 0029DBB9 jz 0x0029DBC0
        c.ecx = c.edi + 0x30u;  // 0029DBBB lea ecx, [edi+0x30]
        goto loc_0029DC0A;  // 0029DBBE jmp 0x0029DC0A
    }
    c.eax = c.edi;  // 0029DBC0 mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DBC7);  // 0029DBC2 call 0x000241D0
    if (c.eax != 0) {  // 0029DBC9 jz 0x0029DBD9
        c.eax = c.edi;  // 0029DBCB mov eax, edi
        CallAt(c, 0x000241D0, 0x0029DBD2);  // 0029DBCD call 0x000241D0
        c.eax = c.eax + 0x140u;  // 0029DBD2 add eax, 0x140
        goto loc_0029DC04;  // 0029DBD7 jmp 0x0029DC04
    }
    c.ecx = R32(0x82E290u);  // 0029DBD9 mov ecx, [0x0082E290]
    c.eax = R32(0x82E298u);  // 0029DBDF mov eax, [0x0082E298]
    c.edx = R32(0x82E294u);  // 0029DBE4 mov edx, [0x0082E294]
    W32(c.esp + 0x30u, c.ecx);  // 0029DBEA mov [esp+0x30], ecx
    c.ecx = R32(0x82E29Cu);  // 0029DBEE mov ecx, [0x0082E29C]
    W32(c.esp + 0x38u, c.eax);  // 0029DBF4 mov [esp+0x38], eax
    W32(c.esp + 0x34u, c.edx);  // 0029DBF8 mov [esp+0x34], edx
    W32(c.esp + 0x3Cu, c.ecx);  // 0029DBFC mov [esp+0x3C], ecx
    c.eax = c.esp + 0x30u;  // 0029DC00 lea eax, [esp+0x30]
loc_0029DC04:
    c.ecx = c.eax;  // 0029DC04 mov ecx, eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 0029DC06 mov al, byte ptr [esp+0x1B]
loc_0029DC0A:
    ua = (c.eax & 0xFF);
    c.edx = R32(c.ecx);  // 0029DC0C mov edx, [ecx]
    W32(c.esp + 0x20u, c.edx);  // 0029DC0E mov [esp+0x20], edx
    c.edx = R32(c.ecx + 0x4u);  // 0029DC12 mov edx, [ecx+0x04]
    W32(c.esp + 0x24u, c.edx);  // 0029DC15 mov [esp+0x24], edx
    c.edx = R32(c.ecx + 0x8u);  // 0029DC19 mov edx, [ecx+0x08]
    c.ecx = R32(c.ecx + 0xCu);  // 0029DC1C mov ecx, [ecx+0x0C]
    W32(c.esp + 0x28u, c.edx);  // 0029DC1F mov [esp+0x28], edx
    W32(c.esp + 0x2Cu, c.ecx);  // 0029DC23 mov [esp+0x2C], ecx
    if (ua != 0) {  // 0029DC27 jz 0x0029DC2D
        c.esi = 0u;  // 0029DC29 xor esi, esi
        goto loc_0029DC2F;  // 0029DC2B jmp 0x0029DC2F
    }
    c.esi = R32(c.esi);  // 0029DC2D mov esi, [esi]
loc_0029DC2F:
    c.eax = R32(0x82E114u);  // 0029DC2F mov eax, [0x0082E114]
    c.edx = R32(0x82E110u);  // 0029DC34 mov edx, [0x0082E110]
    c.ecx = R32(0x82E118u);  // 0029DC3A mov ecx, [0x0082E118]
    W32(c.esp + 0x34u, c.eax);  // 0029DC40 mov [esp+0x34], eax
    c.eax = R32(c.edi + 0x50u);  // 0029DC44 mov eax, [edi+0x50]
    Push(c, c.eax);  // 0029DC47 push eax
    c.eax = R32(c.edi + 0x40u);  // 0029DC48 mov eax, [edi+0x40]
    W32(c.esp + 0x34u, c.edx);  // 0029DC4B mov [esp+0x34], edx
    c.edx = R32(0x82E11Cu);  // 0029DC4F mov edx, [0x0082E11C]
    W32(c.esp + 0x3Cu, c.ecx);  // 0029DC55 mov [esp+0x3C], ecx
    c.ecx = R32(c.edi + 0x4Cu);  // 0029DC59 mov ecx, [edi+0x4C]
    Push(c, c.ecx);  // 0029DC5C push ecx
    W32(c.esp + 0x44u, c.edx);  // 0029DC5D mov [esp+0x44], edx
    c.edx = R32(c.edi + 0x58u);  // 0029DC61 mov edx, [edi+0x58]
    Push(c, c.edx);  // 0029DC64 push edx
    Push(c, c.eax);  // 0029DC65 push eax
    SetLow8(c.ebx, (c.ebx & 0xFF) >> 3u);  // 0029DC66 shr bl, 0x03
    c.ecx = c.esp + 0x40u;  // 0029DC69 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0029DC6D push ecx
    c.ecx = R32(0x95F4C4u);  // 0029DC6E mov ecx, [0x0095F4C4]
    c.edx = c.esp + 0x34u;  // 0029DC74 lea edx, [esp+0x34]
    Push(c, c.edx);  // 0029DC78 push edx
    Push(c, 0x0u);  // 0029DC79 push 0x00
    c.ebx = c.ebx & 0xFFFFFF01u;  // 0029DC7B and ebx, 0xFFFFFF01
    Push(c, c.ebx);  // 0029DC81 push ebx
    Push(c, c.esi);  // 0029DC82 push esi
    c.eax = c.esp + 0x40u;  // 0029DC83 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0029DC87 push eax
    c.eax = R32(c.edi + 0x68u);  // 0029DC88 mov eax, [edi+0x68]
    CallAt(c, 0x002C30A0, 0x0029DC90);  // 0029DC8B call 0x002C30A0
    c.ecx = R32(c.eax);  // 0029DC90 mov ecx, [eax]
    c.ebx = c.edi + 0x64u;  // 0029DC92 lea ebx, [edi+0x64]
    c.eax = c.ebx;  // 0029DC95 mov eax, ebx
    W32(c.ebx, c.ecx);  // 0029DC97 mov [ebx], ecx
    CallAt(c, 0x00013890, 0x0029DC9E);  // 0029DC99 call 0x00013890
    if (c.eax == 0) goto loc_0029DEBB;  // 0029DCA0 jz 0x0029DEBB
    c.eax = c.ebx;  // 0029DCA6 mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DCAD);  // 0029DCA8 call 0x00013890
    if (R32(c.eax) != 0xFFFFFFFFu) goto loc_0029DD56;  // 0029DCB0 jnz 0x0029DD56
    SetLow8(c.edx, uint32_t(R8(c.edi + 0x2Au)));  // 0029DCB6 mov dl, byte ptr [edi+0x2A]
    SetLow8(c.edx, (c.edx & 0xFF) >> 3u);  // 0029DCB9 shr dl, 0x03
    if (((c.edx & 0xFF) & 0x1u) == 0) goto loc_0029DD56;  // 0029DCBF jz 0x0029DD56
    c.ecx = R32(0x82E114u);  // 0029DCC5 mov ecx, [0x0082E114]
    c.eax = R32(0x82E110u);  // 0029DCCB mov eax, [0x0082E110]
    c.edx = R32(0x82E118u);  // 0029DCD0 mov edx, [0x0082E118]
    W32(c.esp + 0x34u, c.ecx);  // 0029DCD6 mov [esp+0x34], ecx
    c.ecx = R32(c.edi + 0x50u);  // 0029DCDA mov ecx, [edi+0x50]
    Push(c, c.ecx);  // 0029DCDD push ecx
    c.ecx = R32(c.edi + 0x40u);  // 0029DCDE mov ecx, [edi+0x40]
    W32(c.esp + 0x34u, c.eax);  // 0029DCE1 mov [esp+0x34], eax
    c.eax = R32(0x82E11Cu);  // 0029DCE5 mov eax, [0x0082E11C]
    W32(c.esp + 0x3Cu, c.edx);  // 0029DCEA mov [esp+0x3C], edx
    c.edx = R32(c.edi + 0x4Cu);  // 0029DCEE mov edx, [edi+0x4C]
    Push(c, c.edx);  // 0029DCF1 push edx
    W32(c.esp + 0x44u, c.eax);  // 0029DCF2 mov [esp+0x44], eax
    c.eax = R32(c.edi + 0x58u);  // 0029DCF6 mov eax, [edi+0x58]
    Push(c, c.eax);  // 0029DCF9 push eax
    Push(c, c.ecx);  // 0029DCFA push ecx
    c.edx = c.esp + 0x40u;  // 0029DCFB lea edx, [esp+0x40]
    Push(c, c.edx);  // 0029DCFF push edx
    c.eax = c.esp + 0x34u;  // 0029DD00 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0029DD04 push eax
    c.eax = R32(c.edi + 0x68u);  // 0029DD05 mov eax, [edi+0x68]
    Push(c, 0x0u);  // 0029DD08 push 0x00
    Push(c, 0x0u);  // 0029DD0A push 0x00
    Push(c, c.esi);  // 0029DD0C push esi
    c.ecx = c.esp + 0x40u;  // 0029DD0D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0029DD11 push ecx
    c.ecx = R32(0x95F4C4u);  // 0029DD12 mov ecx, [0x0095F4C4]
    CallAt(c, 0x002C30A0, 0x0029DD1D);  // 0029DD18 call 0x002C30A0
    c.edx = R32(c.eax);  // 0029DD1D mov edx, [eax]
    W32(c.ebx, c.edx);  // 0029DD1F mov [ebx], edx
loc_0029DD21:
    c.eax = c.ebx;  // 0029DD21 mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DD28);  // 0029DD23 call 0x00013890
    if (R32(c.eax) != 0xFFFFFFFFu) goto loc_0029DD56;  // 0029DD2B jnz 0x0029DD56
    c.eax = c.edi;  // 0029DD2D mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DD34);  // 0029DD2F call 0x000241D0
    CallAt(c, 0x0029B7F0, 0x0029DD39);  // 0029DD34 call 0x0029B7F0
    c.ecx = R32(0x96D928u);  // 0029DD39 mov ecx, [0x0096D928]
    if (c.ecx == 0) goto loc_0029DD6A;  // 0029DD41 jz 0x0029DD6A
    Push(c, c.ecx);  // 0029DD43 push ecx
    c.eax = c.esp;  // 0029DD44 mov eax, esp
    W32(c.eax, c.ecx);  // 0029DD46 mov [eax], ecx
    c.eax = c.edi;  // 0029DD48 mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DD4F);  // 0029DD4A call 0x000241D0
    c.esi = c.eax;  // 0029DD4F mov esi, eax
    CallAt(c, 0x002B75C0, 0x0029DD56);  // 0029DD51 call 0x002B75C0
loc_0029DD56:
    c.esi = R32(0x96D928u);  // 0029DD56 mov esi, [0x0096D928]
    if (c.esi == 0) goto loc_0029DD6A;  // 0029DD5E jz 0x0029DD6A
    c.eax = c.ebx;  // 0029DD60 mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DD67);  // 0029DD62 call 0x00013890
    W32(c.eax + 0x2Cu, c.esi);  // 0029DD67 mov [eax+0x2C], esi
loc_0029DD6A:
    c.eax = c.ebx;  // 0029DD6A mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DD71);  // 0029DD6C call 0x00013890
    c.esi = c.eax;  // 0029DD71 mov esi, eax
    CallAt(c, 0x002B6C80, 0x0029DD78);  // 0029DD73 call 0x002B6C80
    if ((c.eax & 0xFF) != 0) {  // 0029DD7A jz 0x0029DD80
        W8(c.edi + 0x2Au, uint8_t(uint32_t(R8(c.edi + 0x2Au)) | 0x20u));  // 0029DD7C or byte ptr [edi+0x2A], 0x20
    }
    c.eax = c.ebx;  // 0029DD80 mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DD87);  // 0029DD82 call 0x00013890
    CallAt(c, 0x00023E50, 0x0029DD8C);  // 0029DD87 call 0x00023E50
    FstpF(c, c.edi + 0x50u);  // 0029DD8C fstp [edi+0x50]
    c.eax = c.ebx;  // 0029DD8F mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DD96);  // 0029DD91 call 0x00013890
    if (c.eax != 0) {  // 0029DD98 jz 0x0029DDD0
        c.eax = R32(0x95F4C4u);  // 0029DD9A mov eax, [0x0095F4C4]
        c.ecx = R32(c.eax + 0x6018u);  // 0029DD9F mov ecx, [eax+0x6018]
        c.eax = c.ebx;  // 0029DDA5 mov eax, ebx
        W32(c.esp + 0x1Cu, c.ecx);  // 0029DDA7 mov [esp+0x1C], ecx
        CallAt(c, 0x00013890, 0x0029DDB0);  // 0029DDAB call 0x00013890
        CallAt(c, 0x0001C340, 0x0029DDB5);  // 0029DDB0 call 0x0001C340
        { uint32_t ea = (uint32_t)(c.esp + 0x1Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029DDB5 fmul [esp+0x1C]
        c.eax = c.ebx;  // 0029DDB9 mov eax, ebx
        FstpF(c, c.esp + 0x1Cu);  // 0029DDBB fstp [esp+0x1C]
        c.edx = R32(c.esp + 0x1Cu);  // 0029DDBF mov edx, [esp+0x1C]
        Push(c, c.edx);  // 0029DDC3 push edx
        CallAt(c, 0x00013890, 0x0029DDC9);  // 0029DDC4 call 0x00013890
        c.esi = c.eax;  // 0029DDC9 mov esi, eax
        CallAt(c, 0x002ADEA0, 0x0029DDD0);  // 0029DDCB call 0x002ADEA0
    }
    W8(c.edi + 0x2Au, uint8_t(uint32_t(R8(c.edi + 0x2Au)) | 0x2u));  // 0029DDD0 or byte ptr [edi+0x2A], 0x02
loc_0029DDD4:
    LoadSS(c, 0, R32(c.edi + 0x54u));  // 0029DDD4 movss xmm0, dword ptr [edi+0x54]
    c.xmm[1] = X86Xmm{};  // 0029DDD9 xorps xmm1, xmm1
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_0029DE09;  // 0029DDDF jb 0x0029DE09
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x8u);  // 0029DDE1 subss xmm0, [ebp+0x08]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 0029DDE9 movss [edi+0x54], xmm0
    if (!(fa > fb)) goto loc_0029DE09;  // 0029DDEE jbe 0x0029DE09
    LoadSS(c, 0, R32(0x83EB34u));  // 0029DDF0 movss xmm0, dword ptr [0x0083EB34]
    c.eax = R32(c.edi);  // 0029DDF8 mov eax, [edi]
    Push(c, 0x40000000u);  // 0029DDFA push 0x40000000
    c.ecx = c.edi;  // 0029DDFF mov ecx, edi
    W32(c.edi + 0x54u, c.xmm[0].u[0]);  // 0029DE01 movss [edi+0x54], xmm0
    CallAt(c, R32(c.eax + 0x1Cu), 0x0029DE09);  // 0029DE06 call [eax+0x1C]
loc_0029DE09:
    c.ebx = c.edi + 0x64u;  // 0029DE09 lea ebx, [edi+0x64]
    c.eax = c.ebx;  // 0029DE0C mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DE13);  // 0029DE0E call 0x00013890
    if (c.eax == 0) goto loc_0029DF4A;  // 0029DE15 jz 0x0029DF4A
    c.eax = c.ebx;  // 0029DE1B mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DE22);  // 0029DE1D call 0x00013890
    CallAt(c, 0x002B6CD0, 0x0029DE27);  // 0029DE22 call 0x002B6CD0
    if ((c.eax & 0xFF) != 0) goto loc_0029DF4A;  // 0029DE29 jnz 0x0029DF4A
    c.eax = c.ebx;  // 0029DE2F mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DE36);  // 0029DE31 call 0x00013890
    CallAt(c, 0x002ADD40, 0x0029DE3B);  // 0029DE36 call 0x002ADD40
    if ((c.eax & 0xFF) == 0) goto loc_0029DE72;  // 0029DE3D jz 0x0029DE72
    c.eax = c.edi;  // 0029DE3F mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DE46);  // 0029DE41 call 0x000241D0
    CallAt(c, 0x0029B7F0, 0x0029DE4B);  // 0029DE46 call 0x0029B7F0
    c.eax = c.ebx;  // 0029DE4B mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DE52);  // 0029DE4D call 0x00013890
    c.ecx = R32(c.eax + 0x2Cu);  // 0029DE52 mov ecx, [eax+0x2C]
    if (c.ecx == 0) goto loc_0029DE72;  // 0029DE57 jz 0x0029DE72
    c.eax = c.ebx;  // 0029DE59 mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DE60);  // 0029DE5B call 0x00013890
    c.ecx = R32(c.eax + 0x2Cu);  // 0029DE60 mov ecx, [eax+0x2C]
    Push(c, c.ecx);  // 0029DE63 push ecx
    c.eax = c.edi;  // 0029DE64 mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DE6B);  // 0029DE66 call 0x000241D0
    c.esi = c.eax;  // 0029DE6B mov esi, eax
    CallAt(c, 0x002B75C0, 0x0029DE72);  // 0029DE6D call 0x002B75C0
loc_0029DE72:
    if ((uint32_t(R8(c.edi + 0x2Au)) & 0x1u) == 0) goto loc_0029DF28;  // 0029DE76 jz 0x0029DF28
    LoadSS(c, 0, R32(c.edi + 0x1Cu));  // 0029DE7C movss xmm0, dword ptr [edi+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ebp + 0x8u);  // 0029DE81 subss xmm0, [ebp+0x08]
    c.eax = c.ebx;  // 0029DE86 mov eax, ebx
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029DE88 movss [esp+0x1C], xmm0
    W32(c.edi + 0x1Cu, c.xmm[0].u[0]);  // 0029DE8E movss [edi+0x1C], xmm0
    CallAt(c, 0x00013890, 0x0029DE98);  // 0029DE93 call 0x00013890
    if (c.eax == 0) goto loc_0029DF28;  // 0029DE9A jz 0x0029DF28
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0029DEA0 movss xmm0, dword ptr [esp+0x1C]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.edi + 0x18u);  // 0029DEA6 divss xmm0, [edi+0x18]
    c.xmm[1] = X86Xmm{};  // 0029DEAB xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0029DEF1;  // 0029DEB1 jbe 0x0029DEF1
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0029DEB3 movss [esp+0x1C], xmm1
    goto loc_0029DF0A;  // 0029DEB9 jmp 0x0029DF0A
loc_0029DEBB:
    W8(c.edi + 0x2Au, uint8_t(uint32_t(R8(c.edi + 0x2Au)) | 0x2u));  // 0029DEBB or byte ptr [edi+0x2A], 0x02
    c.eax = c.edi;  // 0029DEBF mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DEC6);  // 0029DEC1 call 0x000241D0
    CallAt(c, 0x0029B7F0, 0x0029DECB);  // 0029DEC6 call 0x0029B7F0
    c.ecx = R32(0x96D928u);  // 0029DECB mov ecx, [0x0096D928]
    if (c.ecx == 0) goto loc_0029DF4A;  // 0029DED3 jz 0x0029DF4A
    Push(c, c.ecx);  // 0029DED5 push ecx
    c.eax = c.esp;  // 0029DED6 mov eax, esp
    W32(c.eax, c.ecx);  // 0029DED8 mov [eax], ecx
    c.eax = c.edi;  // 0029DEDA mov eax, edi
    CallAt(c, 0x000241D0, 0x0029DEE1);  // 0029DEDC call 0x000241D0
    c.esi = c.eax;  // 0029DEE1 mov esi, eax
    CallAt(c, 0x002B75C0, 0x0029DEE8);  // 0029DEE3 call 0x002B75C0
    c.edi = Pop(c);  // 0029DEE8 pop edi
    c.esi = Pop(c);  // 0029DEE9 pop esi
    c.ebx = Pop(c);  // 0029DEEA pop ebx
    c.esp = c.ebp;  // 0029DEEB mov esp, ebp
    c.ebp = Pop(c);  // 0029DEED pop ebp
    return Ret(c, 0x4);  // 0029DEEE ret 0x04
loc_0029DEF1:
    LoadSS(c, 1, R32(0x83EB20u));  // 0029DEF1 movss xmm1, dword ptr [0x0083EB20]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0029DEFC movss [esp+0x1C], xmm1
    if (fa > fb) goto loc_0029DF0A;  // 0029DF02 jnbe 0x0029DF0A
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0029DF04 movss [esp+0x1C], xmm0
loc_0029DF0A:
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 0029DF0A fld [esp+0x1C]
    c.eax = c.ebx;  // 0029DF0E mov eax, ebx
    { uint32_t ea = (uint32_t)(c.edi + 0x40u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0029DF10 fmul [edi+0x40]
    FstpF(c, c.esp + 0x1Cu);  // 0029DF13 fstp [esp+0x1C]
    c.edx = R32(c.esp + 0x1Cu);  // 0029DF17 mov edx, [esp+0x1C]
    Push(c, c.edx);  // 0029DF1B push edx
    CallAt(c, 0x00013890, 0x0029DF21);  // 0029DF1C call 0x00013890
    c.esi = c.eax;  // 0029DF21 mov esi, eax
    CallAt(c, 0x002ADEA0, 0x0029DF28);  // 0029DF23 call 0x002ADEA0
loc_0029DF28:
    c.edi = R32(c.edi + 0x14u);  // 0029DF28 mov edi, [edi+0x14]
    if (c.edi == 0) goto loc_0029DF4A;  // 0029DF2D jz 0x0029DF4A
    c.eax = c.ebx;  // 0029DF2F mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DF36);  // 0029DF31 call 0x00013890
    if (c.eax == 0) goto loc_0029DF4A;  // 0029DF38 jz 0x0029DF4A
    c.eax = c.ebx;  // 0029DF3A mov eax, ebx
    CallAt(c, 0x00013890, 0x0029DF41);  // 0029DF3C call 0x00013890
    c.ecx = c.eax;  // 0029DF41 mov ecx, eax
    c.eax = c.edi;  // 0029DF43 mov eax, edi
    CallAt(c, 0x002BD4E0, 0x0029DF4A);  // 0029DF45 call 0x002BD4E0
loc_0029DF4A:
    c.edi = Pop(c);  // 0029DF4A pop edi
    c.esi = Pop(c);  // 0029DF4B pop esi
    c.ebx = Pop(c);  // 0029DF4C pop ebx
    c.esp = c.ebp;  // 0029DF4D mov esp, ebp
    c.ebp = Pop(c);  // 0029DF4F pop ebp
    return Ret(c, 0x4);  // 0029DF50 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(0029D7C0) { decomp::exact::FxSoundComponent_Update(ctx); }
