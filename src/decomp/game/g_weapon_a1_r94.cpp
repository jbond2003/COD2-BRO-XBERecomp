// game / g_weapon, agent 1 round 94: the scripted animations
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
// packed SSE: a op= b lane by lane
inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// G_AnimScripted (0026D680): (the entity, an origin, angles, the animation and its settings on the stack) a scripted animation started on an entity: its script animation record (+0x3D4) made, the origin dropped to the ground by a trace, the place and angles that the root's delta gives, the ground's tilt, and the knobs of its tree set
void G_AnimScripted(X86Context& c) {
    bool f_26E176 = false;
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ebp);  // 0026D680 push ebp
    c.ebp = c.esp;  // 0026D681 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 0026D683 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x154u;  // 0026D686 sub esp, 0x154
    Push(c, c.ebx);  // 0026D68C push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 0026D68D mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 0026D690 push esi
    c.esi = R32(c.ebx + 0x240u);  // 0026D691 mov esi, [ebx+0x240]
    Push(c, c.edi);  // 0026D697 push edi
    c.edi = 0u;  // 0026D698 xor edi, edi
    ua = c.esi; ub = c.edi;
    W32(c.esp + 0x150u, c.edi);  // 0026D69C mov [esp+0x150], edi
    W32(c.esp + 0x154u, c.edi);  // 0026D6A3 mov [esp+0x154], edi
    W32(c.esp + 0xA8u, c.esi);  // 0026D6AA mov [esp+0xA8], esi
    if (ua == ub) goto loc_0026D6D8;  // 0026D6B1 jz 0x0026D6D8
    LoadSS(c, 0, R32(c.esi + 0x1F8u));  // 0026D6B3 movss xmm0, dword ptr [esi+0x1F8]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 0026D6C2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_0026D6D8;  // 0026D6C6 jnp 0x0026D6D8
    ua = R32(c.esi + 0x204u); ub = c.edi;
    W32(c.esp + 0x3Cu, 0x1u);  // 0026D6CE mov dword ptr [esp+0x3C], 0x01
    if (ua != ub) goto loc_0026D6DC;  // 0026D6D6 jnz 0x0026D6DC
loc_0026D6D8:
    W32(c.esp + 0x3Cu, c.edi);  // 0026D6D8 mov [esp+0x3C], edi
loc_0026D6DC:
    c.eax = uint32_t(R8(c.ebx));  // 0026D6DC movzx eax, byte ptr [ebx]
    ua = c.eax; ub = 0xBu;
    c.eax = c.eax - 0xBu;  // 0026D6DF sub eax, 0x0B
    if (ua != ub) {  // 0026D6E2 jz 0x0026D6FD
        ua = c.eax; ub = 0x2u;
        c.eax = c.eax - 0x2u;  // 0026D6E4 sub eax, 0x02
        if (ua != ub) {  // 0026D6E7 jz 0x0026D6F1
            c.eax = R32(c.ebx + 0x254u);  // 0026D6E9 mov eax, [ebx+0x254]
            goto loc_0026D727;  // 0026D6EF jmp 0x0026D727
        }
        c.ecx = R32(c.ebx + 0x254u);  // 0026D6F1 mov ecx, [ebx+0x254]
        W32(c.esp + 0x38u, c.ecx);  // 0026D6F7 mov [esp+0x38], ecx
        goto loc_0026D72B;  // 0026D6FB jmp 0x0026D72B
    }
    c.eax = R32(c.esi);  // 0026D6FD mov eax, [esi]
    if (R32(c.eax + 0x254u) == c.edi) {  // 0026D705 jnz 0x0026D71F
        c.edx = R32(0x987A90u);  // 0026D707 mov edx, [0x00987A90]
        Push(c, c.edx);  // 0026D70D push edx
        Push(c, c.eax);  // 0026D70E push eax
        CallAt(c, 0x002C4A00, 0x0026D714);  // 0026D70F call 0x002C4A00
        c.ecx = R32(c.esi);  // 0026D714 mov ecx, [esi]
        c.esp = c.esp + 0x8u;  // 0026D716 add esp, 0x08
        W32(c.ecx + 0x254u, c.eax);  // 0026D719 mov [ecx+0x254], eax
    }
    c.edx = R32(c.esi);  // 0026D71F mov edx, [esi]
    c.eax = R32(c.edx + 0x254u);  // 0026D721 mov eax, [edx+0x254]
loc_0026D727:
    W32(c.esp + 0x38u, c.eax);  // 0026D727 mov [esp+0x38], eax
loc_0026D72B:
    c.eax = R32(c.ebx + 0x3D4u);  // 0026D72B mov eax, [ebx+0x3D4]
    if (c.eax == c.edi) {  // 0026D733 jnz 0x0026D74D
        Push(c, 0x60u);  // 0026D735 push 0x60
        Push(c, 0x10u);  // 0026D737 push 0x10
        CallAt(c, 0x00042C50, 0x0026D73E);  // 0026D739 call 0x00042C50
        c.esp = c.esp + 0x8u;  // 0026D73E add esp, 0x08
        W32(c.esp + 0x1Cu, c.eax);  // 0026D741 mov [esp+0x1C], eax
        W32(c.ebx + 0x3D4u, c.eax);  // 0026D745 mov [ebx+0x3D4], eax
        goto loc_0026D751;  // 0026D74B jmp 0x0026D751
    }
    W32(c.esp + 0x1Cu, c.eax);  // 0026D74D mov [esp+0x1C], eax
loc_0026D751:
    c.ecx = R32(c.ebp + 0x14u);  // 0026D751 mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x18u);  // 0026D754 mov edx, [ebp+0x18]
    c.esi = R32(c.ebp + 0x20u);  // 0026D757 mov esi, [ebp+0x20]
    W32(c.eax + 0x48u, c.edi);  // 0026D75A mov [eax+0x48], edi
    W32(c.eax + 0x40u, c.ecx);  // 0026D75D mov [eax+0x40], ecx
    W32(c.eax + 0x44u, c.edx);  // 0026D760 mov [eax+0x44], edx
    W32(c.eax + 0x4Cu, c.esi);  // 0026D763 mov [eax+0x4C], esi
    if (R32(0x95BF0Cu) != c.edi) {  // 0026D76C jz 0x0026D775
        W8(c.esp + 0x1Bu, uint8_t(0x1u));  // 0026D76E mov byte ptr [esp+0x1B], 0x01
        goto loc_0026D7A4;  // 0026D773 jmp 0x0026D7A4
    }
    c.ecx = R32(c.ebx + 0x458u);  // 0026D775 mov ecx, [ebx+0x458]
    if (int32_t(c.ecx) >= int32_t(c.edi)) {  // 0026D77D jl 0x0026D79F
        c.edx = R32(0x95F6B8u);  // 0026D77F mov edx, [0x0095F6B8]
        ua = c.ecx; ub = R32(c.edx + 0x18u);
        c.edx = R32(c.edx + 0x1Cu);  // 0026D788 mov edx, [edx+0x1C]
        if (ua >= ub) c.ecx = c.edi;  // 0026D78B cmovnb ecx, edi
        c.ecx = c.ecx + c.ecx * 4;  // 0026D78E lea ecx, [ecx+ecx*4]
        c.ecx = c.ecx << 4u;  // 0026D791 shl ecx, 0x04
        W8(c.esp + 0x1Bu, uint8_t((R32(c.ecx + c.edx * 1 + 0x3Cu) != c.edi) ? 1u : 0u));  // 0026D798 setnz byte ptr [esp+0x1B]
        goto loc_0026D7A4;  // 0026D79D jmp 0x0026D7A4
    }
    W8(c.esp + 0x1Bu, uint8_t(0x0u));  // 0026D79F mov byte ptr [esp+0x1B], 0x00
loc_0026D7A4:
    if (c.esi != 0x1u) goto loc_0026DE84;  // 0026D7A7 jnz 0x0026DE84
    c.esi = R32(c.ebp + 0xCu);  // 0026D7AD mov esi, [ebp+0x0C]
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Bu)));  // 0026D7B0 mov cl, byte ptr [esp+0x1B]
    ua = (c.ecx & 0xFF);
    LoadSS(c, 2, R32(c.esi));  // 0026D7B6 movss xmm2, dword ptr [esi]
    LoadSS(c, 4, R32(c.esi + 0x4u));  // 0026D7BA movss xmm4, dword ptr [esi+0x04]
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0026D7BF movss xmm0, dword ptr [esi+0x08]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 0026D7C4 movss xmm1, dword ptr [esi+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F01Cu));  // 0026D7C9 addss xmm0, [0x0083F01C]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB00u);  // 0026D7D1 subss xmm1, [0x0083EB00]
    c.xmm[3] = c.xmm[2];  // 0026D7D9 movaps xmm3, xmm2
    c.xmm[5] = c.xmm[4];  // 0026D7DC movaps xmm5, xmm4
    if (ua != 0) {  // 0026D7DF jz 0x0026D889
        c.ebx = R32(c.ebx + 0x224u);  // 0026D7E5 mov ebx, [ebx+0x224]
        Push(c, c.edi);  // 0026D7EB push edi
        Push(c, c.edi);  // 0026D7EC push edi
        Push(c, c.edi);  // 0026D7ED push edi
        Push(c, c.edi);  // 0026D7EE push edi
        Push(c, 0x1u);  // 0026D7EF push 0x01
        Push(c, 0x820011u);  // 0026D7F1 push 0x820011
        Push(c, c.ebx);  // 0026D7F6 push ebx
        c.eax = c.esp + 0x3Cu;  // 0026D7F7 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 0026D7FB push eax
        W32(c.esp + 0x9Cu, c.xmm[3].u[0]);  // 0026D7FC movss [esp+0x9C], xmm3
        W32(c.esp + 0x98u, c.xmm[1].u[0]);  // 0026D805 movss [esp+0x98], xmm1
        W32(c.esp + 0x94u, c.xmm[5].u[0]);  // 0026D80E movss [esp+0x94], xmm5
        W32(c.esp + 0x90u, c.xmm[3].u[0]);  // 0026D817 movss [esp+0x90], xmm3
        c.xmm[1] = M128(c.esp + 0x90u);  // 0026D820 movaps xmm1, [esp+0x90]
        Push(c, 0x98A550u);  // 0026D828 push 0x98A550
        W32(c.esp + 0xA0u, c.xmm[2].u[0]);  // 0026D82D movss [esp+0xA0], xmm2
        W32(c.esp + 0x9Cu, c.xmm[0].u[0]);  // 0026D836 movss [esp+0x9C], xmm0
        W32(c.esp + 0x98u, c.xmm[4].u[0]);  // 0026D83F movss [esp+0x98], xmm4
        W32(c.esp + 0x94u, c.xmm[2].u[0]);  // 0026D848 movss [esp+0x94], xmm2
        c.xmm[0] = M128(c.esp + 0x94u);  // 0026D851 movaps xmm0, [esp+0x94]
        c.ecx = c.esp + 0x144u;  // 0026D859 lea ecx, [esp+0x144]
        Push(c, 0x98A560u);  // 0026D860 push 0x98A560
        Push(c, c.ecx);  // 0026D865 push ecx
        c.ebx = c.esp + 0x9Cu;  // 0026D866 lea ebx, [esp+0x9C]
        M128(c.esp + 0x4Cu) = c.xmm[1];  // 0026D86D movaps [esp+0x4C], xmm1
        M128(c.esp + 0x9Cu) = c.xmm[0];  // 0026D872 movaps [esp+0x9C], xmm0
        CallAt(c, 0x002E9AF0, 0x0026D87F);  // 0026D87A call 0x002E9AF0
        c.ebx = R32(c.ebp + 0x8u);  // 0026D87F mov ebx, [ebp+0x08]
        c.eax = R32(c.esp + 0x48u);  // 0026D882 mov eax, [esp+0x48]
        c.esp = c.esp + 0x2Cu;  // 0026D886 add esp, 0x2C
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0026D889 movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x140u))) goto loc_0026D8CC;  // 0026D899 jbe 0x0026D8CC
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Bu)));  // 0026D89B mov cl, byte ptr [esp+0x1B]
    if ((c.ecx & 0xFF) == 0) goto loc_0026D8CC;  // 0026D8A1 jz 0x0026D8CC
    LoadSS(c, 0, R32(c.esp + 0x120u));  // 0026D8A3 movss xmm0, dword ptr [esp+0x120]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0026D8AC movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esp + 0x124u));  // 0026D8B2 movss xmm0, dword ptr [esp+0x124]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0026D8BB movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.esp + 0x128u));  // 0026D8C1 movss xmm0, dword ptr [esp+0x128]
    goto loc_0026D8E6;  // 0026D8CA jmp 0x0026D8E6
loc_0026D8CC:
    LoadSS(c, 0, R32(c.esi));  // 0026D8CC movss xmm0, dword ptr [esi]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 0026D8D0 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(c.esi + 0x4u));  // 0026D8D6 movss xmm0, dword ptr [esi+0x04]
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 0026D8DB movss [esp+0x68], xmm0
    LoadSS(c, 0, R32(c.esi + 0x8u));  // 0026D8E1 movss xmm0, dword ptr [esi+0x08]
loc_0026D8E6:
    W32(c.esp + 0x6Cu, c.xmm[0].u[0]);  // 0026D8E6 movss [esp+0x6C], xmm0
    c.xmm[0] = X86Xmm{};  // 0026D8EC xorps xmm0, xmm0
    W32(c.eax + 0x50u, c.xmm[0].u[0]);  // 0026D8EF movss [eax+0x50], xmm0
    c.eax = R32(c.ebp + 0x10u);  // 0026D8F4 mov eax, [ebp+0x10]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 0026D8F7 movss xmm1, dword ptr [eax+0x04]
    W32(c.esp + 0x74u, c.xmm[1].u[0]);  // 0026D8FC movss [esp+0x74], xmm1
    LoadSS(c, 1, R32(c.eax + 0x8u));  // 0026D902 movss xmm1, dword ptr [eax+0x08]
    c.edx = c.esp + 0x40u;  // 0026D907 lea edx, [esp+0x40]
    Push(c, c.edx);  // 0026D90B push edx
    c.eax = c.esp + 0x74u;  // 0026D90C lea eax, [esp+0x74]
    Push(c, c.eax);  // 0026D910 push eax
    c.esi = c.esp + 0x60u;  // 0026D911 lea esi, [esp+0x60]
    c.edi = c.esp + 0x28u;  // 0026D915 lea edi, [esp+0x28]
    W32(c.esp + 0x80u, c.xmm[1].u[0]);  // 0026D919 movss [esp+0x80], xmm1
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0026D922 movss [esp+0x78], xmm0
    CallAt(c, 0x002A2AF0, 0x0026D92D);  // 0026D928 call 0x002A2AF0
    c.xmm[0] = X86Xmm{};  // 0026D92D xorps xmm0, xmm0
    LoadSS(c, 2, R32(c.esp + 0x70u));  // 0026D930 movss xmm2, dword ptr [esp+0x70]
    LoadSS(c, 3, R32(c.esp + 0x74u));  // 0026D936 movss xmm3, dword ptr [esp+0x74]
    c.ecx = R32(0x95F524u);  // 0026D93C mov ecx, [0x0095F524]
    c.xmm[1] = c.xmm[0];  // 0026D942 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x28u);  // 0026D945 subss xmm1, [esp+0x28]
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 0026D94B movss [esp+0x54], xmm1
    c.eax = 0u;  // 0026D951 xor eax, eax
    W32(c.ebx + 0x24u, c.xmm[2].u[0]);  // 0026D953 movss [ebx+0x24], xmm2
    W32(c.ebx + 0x14u, c.eax);  // 0026D958 mov [ebx+0x14], eax
    W32(c.ebx + 0x18u, c.eax);  // 0026D95B mov [ebx+0x18], eax
    W32(c.ebx + 0x1Cu, c.eax);  // 0026D95E mov [ebx+0x1C], eax
    W32(c.ebx + 0x28u, c.xmm[3].u[0]);  // 0026D961 movss [ebx+0x28], xmm3
    W32(c.ebx + 0x34u, c.xmm[0].u[0]);  // 0026D966 movss [ebx+0x34], xmm0
    W32(c.ebx + 0x30u, c.xmm[0].u[0]);  // 0026D96B movss [ebx+0x30], xmm0
    W32(c.ebx + 0x2Cu, c.xmm[0].u[0]);  // 0026D970 movss [ebx+0x2C], xmm0
    c.xmm[1] = c.xmm[0];  // 0026D975 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x2Cu);  // 0026D978 subss xmm1, [esp+0x2C]
    W32(c.esp + 0x58u, c.xmm[1].u[0]);  // 0026D97E movss [esp+0x58], xmm1
    c.xmm[1] = c.xmm[0];  // 0026D984 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x30u);  // 0026D987 subss xmm1, [esp+0x30]
    W32(c.esp + 0x5Cu, c.xmm[1].u[0]);  // 0026D98D movss [esp+0x5C], xmm1
    LoadSS(c, 1, R32(c.esp + 0x6Cu));  // 0026D993 movss xmm1, dword ptr [esp+0x6C]
    W32(c.ebx + 0x20u, c.xmm[1].u[0]);  // 0026D999 movss [ebx+0x20], xmm1
    W32(c.ebx + 0x140u, c.xmm[1].u[0]);  // 0026D99E movss [ebx+0x140], xmm1
    LoadSS(c, 1, R32(c.esp + 0x7Cu));  // 0026D9A6 movss xmm1, dword ptr [esp+0x7C]
    W32(c.ebx + 0x144u, c.xmm[2].u[0]);  // 0026D9AC movss [ebx+0x144], xmm2
    LoadSS(c, 2, R32(c.esp + 0x80u));  // 0026D9B4 movss xmm2, dword ptr [esp+0x80]
    W32(c.ebx + 0x148u, c.xmm[3].u[0]);  // 0026D9BD movss [ebx+0x148], xmm3
    W32(c.ebx + 0x38u, c.eax);  // 0026D9C5 mov [ebx+0x38], eax
    W32(c.ebx + 0x3Cu, c.eax);  // 0026D9C8 mov [ebx+0x3C], eax
    W32(c.ebx + 0x40u, c.eax);  // 0026D9CB mov [ebx+0x40], eax
    W32(c.ebx + 0x44u, c.xmm[0].u[0]);  // 0026D9CE movss [ebx+0x44], xmm0
    W32(c.ebx + 0x48u, c.xmm[1].u[0]);  // 0026D9D3 movss [ebx+0x48], xmm1
    W32(c.ebx + 0x4Cu, c.xmm[2].u[0]);  // 0026D9D8 movss [ebx+0x4C], xmm2
    W32(c.ebx + 0x58u, c.xmm[0].u[0]);  // 0026D9DD movss [ebx+0x58], xmm0
    W32(c.ebx + 0x54u, c.xmm[0].u[0]);  // 0026D9E2 movss [ebx+0x54], xmm0
    W32(c.ebx + 0x50u, c.xmm[0].u[0]);  // 0026D9E7 movss [ebx+0x50], xmm0
    W32(c.ebx + 0x150u, c.xmm[0].u[0]);  // 0026D9EC movss [ebx+0x150], xmm0
    W32(c.ebx + 0x154u, c.xmm[1].u[0]);  // 0026D9F4 movss [ebx+0x154], xmm1
    W32(c.ebx + 0x158u, c.xmm[2].u[0]);  // 0026D9FC movss [ebx+0x158], xmm2
    c.edx = R32(c.ecx + 0x4u);  // 0026DA04 mov edx, [ecx+0x04]
    c.ecx = uint32_t(R16(c.ebp + 0x16u));  // 0026DA07 movzx ecx, word ptr [ebp+0x16]
    c.esi = R32(c.edx);  // 0026DA0B mov esi, [edx]
    c.edx = R32(c.edx + 0x4u);  // 0026DA0D mov edx, [edx+0x04]
    c.esp = c.esp + 0x8u;  // 0026DA10 add esp, 0x08
    if (c.ecx >= c.esi) c.ecx = c.eax;  // 0026DA15 cmovnb ecx, eax
    c.eax = uint32_t(R16(c.ebp + 0x14u));  // 0026DA18 movzx eax, word ptr [ebp+0x14]
    c.ecx = c.ecx + c.ecx * 2;  // 0026DA1C lea ecx, [ecx+ecx*2]
    Push(c, 0x3F800000u);  // 0026DA1F push 0x3F800000
    c.ecx = c.edx + c.ecx * 4;  // 0026DA24 lea ecx, [edx+ecx*4]
    c.esi = c.esp + 0x24u;  // 0026DA27 lea esi, [esp+0x24]
    c.edi = c.esp + 0x94u;  // 0026DA2B lea edi, [esp+0x94]
    CallAt(c, 0x002E6650, 0x0026DA37);  // 0026DA32 call 0x002E6650
    x87_push(c, double(F(c.esp + 0x2Cu)));  // 0026DA37 fld [esp+0x2C]
    { uint32_t ea = (uint32_t)(c.esp + 0x2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026DA3B fmul [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x28u)));  // 0026DA3F fld [esp+0x28]
    { uint32_t ea = (uint32_t)(c.esp + 0x28u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026DA43 fmul [esp+0x28]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0026DA47 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x24u)));  // 0026DA49 fld [esp+0x24]
    { uint32_t ea = (uint32_t)(c.esp + 0x24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0026DA4D fmul [esp+0x24]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 0026DA51 faddp st1, st0
    FstpF(c, c.esp + 0x38u);  // 0026DA53 fstp [esp+0x38]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0026DA57 fld [esp+0x38]
    CallAt(c, 0x0033ACF4, 0x0026DA60);  // 0026DA5B call 0x0033ACF4
    FstpF(c, c.esp + 0x38u);  // 0026DA60 fstp [esp+0x38]
    LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 0026DA64 movss xmm1, dword ptr [esp+0x2C]
    x87_push(c, double(F(c.esp + 0x38u)));  // 0026DA6A fld [esp+0x38]
    LoadSS(c, 2, R32(c.esp + 0x28u));  // 0026DA6E movss xmm2, dword ptr [esp+0x28]
    LoadSS(c, 3, R32(c.esp + 0x50u));  // 0026DA74 movss xmm3, dword ptr [esp+0x50]
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0026DA7A movss xmm0, dword ptr [esp+0x5C]
    LoadSS(c, 4, R32(c.esp + 0x44u));  // 0026DA80 movss xmm4, dword ptr [esp+0x44]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DA86 mulss xmm0, xmm1
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 0026DA8A mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 0026DA8E addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x24u));  // 0026DA92 movss xmm3, dword ptr [esp+0x24]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0026DA98 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026DA9C addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x68u));  // 0026DAA0 addss xmm0, [esp+0x68]
    LoadSS(c, 4, R32(c.esp + 0x54u));  // 0026DAA6 movss xmm4, dword ptr [esp+0x54]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0026DAAC movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0026DAB2 movss xmm0, dword ptr [esp+0x60]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DAB8 mulss xmm0, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0026DABC mulss xmm4, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026DAC0 addss xmm0, xmm4
    LoadSS(c, 4, R32(c.esp + 0x48u));  // 0026DAC4 movss xmm4, dword ptr [esp+0x48]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 0026DACA mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 0026DACE addss xmm0, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x6Cu));  // 0026DAD2 addss xmm0, [esp+0x6C]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 0026DAD8 movss [esp+0x28], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0026DADE movss xmm0, dword ptr [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DAE4 mulss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x58u));  // 0026DAE8 movss xmm1, dword ptr [esp+0x58]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 0026DAEE mulss xmm1, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DAF2 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0026DAF6 movss xmm1, dword ptr [esp+0x4C]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 0026DAFC mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DB00 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x70u));  // 0026DB04 addss xmm0, [esp+0x70]
    FstpF(c, c.esp + 0xB0u);  // 0026DB0A fstp [esp+0xB0]
    c.ecx = c.edi;  // 0026DB11 mov ecx, edi
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 0026DB13 movss [esp+0x2C], xmm0
    CallAt(c, 0x002A1540, 0x0026DB1E);  // 0026DB19 call 0x002A1540
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0026DB1E movss [esp+0x38], xmm0
    c.eax = R32(c.esp + 0x38u);  // 0026DB24 mov eax, [esp+0x38]
    Push(c, c.eax);  // 0026DB28 push eax
    c.esi = c.esp + 0x104u;  // 0026DB29 lea esi, [esp+0x104]
    CallAt(c, 0x002A4520, 0x0026DB35);  // 0026DB30 call 0x002A4520
    LoadSS(c, 0, R32(c.esp + 0x10Cu));  // 0026DB35 movss xmm0, dword ptr [esp+0x10C]
    LoadSS(c, 1, R32(c.esp + 0x108u));  // 0026DB3E movss xmm1, dword ptr [esp+0x108]
    LoadSS(c, 3, R32(c.esp + 0x54u));  // 0026DB47 movss xmm3, dword ptr [esp+0x54]
    c.xmm[4] = c.xmm[0];  // 0026DB4D movaps xmm4, xmm0
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x60u));  // 0026DB50 mulss xmm4, [esp+0x60]
    c.xmm[2] = c.xmm[1];  // 0026DB56 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0026DB59 mulss xmm2, xmm3
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 0026DB5D addss xmm4, xmm2
    LoadSS(c, 2, R32(c.esp + 0x104u));  // 0026DB61 movss xmm2, dword ptr [esp+0x104]
    c.xmm[5] = c.xmm[2];  // 0026DB6A movaps xmm5, xmm2
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x48u));  // 0026DB6D mulss xmm5, [esp+0x48]
    c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[5].f[0]);  // 0026DB73 addss xmm4, xmm5
    c.xmm[5] = c.xmm[0];  // 0026DB77 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x64u));  // 0026DB7A mulss xmm5, [esp+0x64]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x68u));  // 0026DB80 mulss xmm0, [esp+0x68]
    c.xmm[6] = c.xmm[1];  // 0026DB86 movaps xmm6, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x5Cu));  // 0026DB89 mulss xmm1, [esp+0x5C]
    W32(c.esp + 0xB8u, c.xmm[4].u[0]);  // 0026DB8F movss [esp+0xB8], xmm4
    LoadSS(c, 4, R32(c.esp + 0x58u));  // 0026DB98 movss xmm4, dword ptr [esp+0x58]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0026DB9E mulss xmm6, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0026DBA2 addss xmm5, xmm6
    c.xmm[6] = c.xmm[2];  // 0026DBA6 movaps xmm6, xmm2
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x50u));  // 0026DBA9 mulss xmm2, [esp+0x50]
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x4Cu));  // 0026DBAF mulss xmm6, [esp+0x4C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DBB5 addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x114u));  // 0026DBB9 movss xmm1, dword ptr [esp+0x114]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0026DBC2 addss xmm5, xmm6
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026DBC6 addss xmm0, xmm2
    W32(c.esp + 0xBCu, c.xmm[5].u[0]);  // 0026DBCA movss [esp+0xBC], xmm5
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0026DBD3 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x118u));  // 0026DBDC movss xmm0, dword ptr [esp+0x118]
    c.xmm[5] = c.xmm[0];  // 0026DBE5 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x60u));  // 0026DBE8 mulss xmm5, [esp+0x60]
    c.esp = c.esp + 0x8u;  // 0026DBEE add esp, 0x08
    c.xmm[2] = c.xmm[1];  // 0026DBF1 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0026DBF4 mulss xmm2, xmm3
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[2].f[0]);  // 0026DBF8 addss xmm5, xmm2
    LoadSS(c, 2, R32(c.esp + 0x108u));  // 0026DBFC movss xmm2, dword ptr [esp+0x108]
    c.xmm[6] = c.xmm[2];  // 0026DC05 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x40u));  // 0026DC08 mulss xmm6, [esp+0x40]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0026DC0E addss xmm5, xmm6
    W32(c.esp + 0xBCu, c.xmm[5].u[0]);  // 0026DC12 movss [esp+0xBC], xmm5
    c.xmm[5] = c.xmm[0];  // 0026DC1B movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(c.esp + 0x5Cu));  // 0026DC1E mulss xmm5, [esp+0x5C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 0026DC24 mulss xmm0, [esp+0x60]
    c.xmm[6] = c.xmm[1];  // 0026DC2A movaps xmm6, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[4].f[0]);  // 0026DC2D mulss xmm6, xmm4
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0026DC31 addss xmm5, xmm6
    c.xmm[6] = c.xmm[2];  // 0026DC35 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(c.esp + 0x44u));  // 0026DC38 mulss xmm6, [esp+0x44]
    c.xmm[5].f[0] = AddSS(c.xmm[5].f[0], c.xmm[6].f[0]);  // 0026DC3E addss xmm5, xmm6
    LoadSS(c, 6, R32(c.esp + 0x48u));  // 0026DC42 movss xmm6, dword ptr [esp+0x48]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0026DC48 mulss xmm2, xmm6
    W32(c.esp + 0xC0u, c.xmm[5].u[0]);  // 0026DC4C movss [esp+0xC0], xmm5
    LoadSS(c, 5, R32(c.esp + 0x54u));  // 0026DC55 movss xmm5, dword ptr [esp+0x54]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0026DC5B mulss xmm1, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DC5F addss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x118u));  // 0026DC63 movss xmm1, dword ptr [esp+0x118]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026DC6C addss xmm0, xmm2
    W32(c.esp + 0xC4u, c.xmm[0].u[0]);  // 0026DC70 movss [esp+0xC4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x11Cu));  // 0026DC79 movss xmm0, dword ptr [esp+0x11C]
    c.xmm[7] = c.xmm[0];  // 0026DC82 movaps xmm7, xmm0
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(c.esp + 0x58u));  // 0026DC85 mulss xmm7, [esp+0x58]
    c.xmm[2] = c.xmm[1];  // 0026DC8B movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 0026DC8E mulss xmm2, xmm3
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[2].f[0]);  // 0026DC92 addss xmm7, xmm2
    LoadSS(c, 2, R32(c.esp + 0x114u));  // 0026DC96 movss xmm2, dword ptr [esp+0x114]
    c.xmm[3] = c.xmm[2];  // 0026DC9F movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x40u));  // 0026DCA2 mulss xmm3, [esp+0x40]
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[3].f[0]);  // 0026DCA8 addss xmm7, xmm3
    W32(c.esp + 0xC8u, c.xmm[7].u[0]);  // 0026DCAC movss [esp+0xC8], xmm7
    c.xmm[3] = c.xmm[0];  // 0026DCB5 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x5Cu));  // 0026DCB8 mulss xmm3, [esp+0x5C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x60u));  // 0026DCBE mulss xmm0, [esp+0x60]
    c.xmm[7] = c.xmm[1];  // 0026DCC4 movaps xmm7, xmm1
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 0026DCC7 mulss xmm7, xmm4
    c.xmm[4] = c.xmm[2];  // 0026DCCB movaps xmm4, xmm2
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x44u));  // 0026DCCE mulss xmm4, [esp+0x44]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 0026DCD4 mulss xmm1, xmm5
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[7].f[0]);  // 0026DCD8 addss xmm3, xmm7
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 0026DCDC addss xmm0, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[6].f[0]);  // 0026DCE0 mulss xmm2, xmm6
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 0026DCE4 addss xmm3, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 0026DCE8 addss xmm0, xmm2
    c.eax = c.esp + 0x70u;  // 0026DCEC lea eax, [esp+0x70]
    c.ecx = c.esp + 0xB0u;  // 0026DCF0 lea ecx, [esp+0xB0]
    W32(c.esp + 0xCCu, c.xmm[3].u[0]);  // 0026DCF7 movss [esp+0xCC], xmm3
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0026DD00 movss [esp+0xD0], xmm0
    CallAt(c, 0x002A27F0, 0x0026DD0E);  // 0026DD09 call 0x002A27F0
    LoadSS(c, 0, R32(c.esp + 0xACu));  // 0026DD0E movss xmm0, dword ptr [esp+0xAC]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBE8u));  // 0026DD17 addss xmm0, [0x0083EBE8]
    LoadSS(c, 1, R32(c.esp + 0x28u));  // 0026DD1F movss xmm1, dword ptr [esp+0x28]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 0026DD25 mov al, byte ptr [esp+0x1B]
    ua = (c.eax & 0xFF);
    c.xmm[2] = c.xmm[0];  // 0026DD2B movaps xmm2, xmm0
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 0026DD2E addss xmm2, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 0026DD32 subss xmm1, xmm0
    if (ua != 0) {  // 0026DD36 jz 0x0026DDDD
        c.ebx = R32(c.ebx + 0x224u);  // 0026DD3C mov ebx, [ebx+0x224]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 0026DD42 movss xmm0, dword ptr [esp+0x20]
        Push(c, 0x0u);  // 0026DD48 push 0x00
        Push(c, 0x0u);  // 0026DD4A push 0x00
        Push(c, 0x0u);  // 0026DD4C push 0x00
        Push(c, 0x0u);  // 0026DD4E push 0x00
        Push(c, 0x1u);  // 0026DD50 push 0x01
        Push(c, 0x820011u);  // 0026DD52 push 0x820011
        Push(c, c.ebx);  // 0026DD57 push ebx
        c.ecx = c.esp + 0xACu;  // 0026DD58 lea ecx, [esp+0xAC]
        Push(c, c.ecx);  // 0026DD5F push ecx
        W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 0026DD60 movss [esp+0xB8], xmm1
        LoadSS(c, 1, R32(c.esp + 0x44u));  // 0026DD69 movss xmm1, dword ptr [esp+0x44]
        Push(c, 0x98A550u);  // 0026DD6F push 0x98A550
        W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0026DD74 movss [esp+0xC0], xmm0
        W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 0026DD7D movss [esp+0xB4], xmm0
        W32(c.esp + 0xB8u, c.xmm[1].u[0]);  // 0026DD86 movss [esp+0xB8], xmm1
        c.xmm[3] = M128(c.esp + 0xB4u);  // 0026DD8F movaps xmm3, [esp+0xB4]
        W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0026DD97 movss [esp+0x50], xmm0
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 0026DD9D movss [esp+0x4C], xmm2
        W32(c.esp + 0x48u, c.xmm[1].u[0]);  // 0026DDA3 movss [esp+0x48], xmm1
        W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0026DDA9 movss [esp+0x44], xmm0
        c.xmm[0] = M128(c.esp + 0x44u);  // 0026DDAF movaps xmm0, [esp+0x44]
        c.edx = c.esp + 0x144u;  // 0026DDB4 lea edx, [esp+0x144]
        Push(c, 0x98A560u);  // 0026DDBB push 0x98A560
        Push(c, c.edx);  // 0026DDC0 push edx
        c.ebx = c.esp + 0x4Cu;  // 0026DDC1 lea ebx, [esp+0x4C]
        M128(c.esp + 0xBCu) = c.xmm[3];  // 0026DDC5 movaps [esp+0xBC], xmm3
        M128(c.esp + 0x4Cu) = c.xmm[0];  // 0026DDCD movaps [esp+0x4C], xmm0
        CallAt(c, 0x002E9AF0, 0x0026DDD7);  // 0026DDD2 call 0x002E9AF0
        c.ebx = R32(c.ebp + 0x8u);  // 0026DDD7 mov ebx, [ebp+0x08]
        c.esp = c.esp + 0x2Cu;  // 0026DDDA add esp, 0x2C
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 0026DDDD movss xmm0, dword ptr [0x0083EB20]
    if (!(c.xmm[0].f[0] > F(c.esp + 0x140u))) goto loc_0026DE27;  // 0026DDED jbe 0x0026DE27
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x1Bu)));  // 0026DDEF mov al, byte ptr [esp+0x1B]
    if ((c.eax & 0xFF) == 0) goto loc_0026DE27;  // 0026DDF5 jz 0x0026DE27
    c.edi = R32(c.esp + 0x1Cu);  // 0026DDF7 mov edi, [esp+0x1C]
    c.eax = R32(c.ebx + 0x224u);  // 0026DDFB mov eax, [ebx+0x224]
    Push(c, 0x0u);  // 0026DE01 push 0x00
    c.ecx = c.edi + 0x58u;  // 0026DE03 lea ecx, [edi+0x58]
    Push(c, c.ecx);  // 0026DE06 push ecx
    c.ecx = R32(c.esp + 0x7Cu);  // 0026DE07 mov ecx, [esp+0x7C]
    c.edx = c.edi + 0x54u;  // 0026DE0B lea edx, [edi+0x54]
    Push(c, c.edx);  // 0026DE0E push edx
    Push(c, c.ecx);  // 0026DE0F push ecx
    Push(c, 0x820011u);  // 0026DE10 push 0x820011
    Push(c, c.eax);  // 0026DE15 push eax
    c.esi = c.esp + 0x138u;  // 0026DE16 lea esi, [esp+0x138]
    CallAt(c, 0x00210150, 0x0026DE22);  // 0026DE1D call 0x00210150
    c.esp = c.esp + 0x18u;  // 0026DE22 add esp, 0x18
    goto loc_0026DE3A;  // 0026DE25 jmp 0x0026DE3A
loc_0026DE27:
    c.eax = R32(c.esp + 0x1Cu);  // 0026DE27 mov eax, [esp+0x1C]
    c.xmm[0] = X86Xmm{};  // 0026DE2B xorps xmm0, xmm0
    W32(c.eax + 0x54u, c.xmm[0].u[0]);  // 0026DE2E movss [eax+0x54], xmm0
    W32(c.eax + 0x58u, c.xmm[0].u[0]);  // 0026DE33 movss [eax+0x58], xmm0
    c.edi = c.eax;  // 0026DE38 mov edi, eax
loc_0026DE3A:
    c.edx = R32(c.ebp + 0x14u);  // 0026DE3A mov edx, [ebp+0x14]
    Push(c, c.edx);  // 0026DE3D push edx
    CallAt(c, 0x00250E70, 0x0026DE43);  // 0026DE3E call 0x00250E70
    LoadSS(c, 1, R32(0x83EB20u));  // 0026DE43 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(c.esp + 0x58u));  // 0026DE4B movss xmm2, dword ptr [esp+0x58]
    c.xmm[3] = X86Xmm{};  // 0026DE51 xorps xmm3, xmm3
    c.esp = c.esp + 0x4u;  // 0026DE54 add esp, 0x04
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 0026DE5A movss xmm1, dword ptr [esp+0x50]
    if (fa > fb) {  // 0026DE60 jbe 0x0026DE77
        LoadSS(c, 0, R32(0x83EB34u));  // 0026DE62 movss xmm0, dword ptr [0x0083EB34]
        W32(c.edi + 0x5Cu, c.xmm[0].u[0]);  // 0026DE6A movss [edi+0x5C], xmm0
        LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0026DE6F movss xmm0, dword ptr [esp+0x4C]
        goto loc_0026DEE5;  // 0026DE75 jmp 0x0026DEE5
    }
    LoadSS(c, 0, R32(c.esp + 0x4Cu));  // 0026DE77 movss xmm0, dword ptr [esp+0x4C]
    W32(c.edi + 0x5Cu, c.xmm[3].u[0]);  // 0026DE7D movss [edi+0x5C], xmm3
    goto loc_0026DEE5;  // 0026DE82 jmp 0x0026DEE5
loc_0026DE84:
    c.ecx = R32(c.ebp + 0x10u);  // 0026DE84 mov ecx, [ebp+0x10]
    c.eax = c.esp + 0x40u;  // 0026DE87 lea eax, [esp+0x40]
    Push(c, c.eax);  // 0026DE8B push eax
    Push(c, c.ecx);  // 0026DE8C push ecx
    c.esi = c.esp + 0x60u;  // 0026DE8D lea esi, [esp+0x60]
    c.edi = c.esp + 0x78u;  // 0026DE91 lea edi, [esp+0x78]
    CallAt(c, 0x002A2AF0, 0x0026DE9A);  // 0026DE95 call 0x002A2AF0
    c.eax = R32(c.ebp + 0xCu);  // 0026DE9A mov eax, [ebp+0x0C]
    LoadSS(c, 3, R32(c.eax));  // 0026DE9D movss xmm3, dword ptr [eax]
    c.xmm[2] = X86Xmm{};  // 0026DEA1 xorps xmm2, xmm2
    c.edi = R32(c.esp + 0x24u);  // 0026DEA4 mov edi, [esp+0x24]
    W32(c.esp + 0x6Cu, c.xmm[3].u[0]);  // 0026DEA8 movss [esp+0x6C], xmm3
    LoadSS(c, 3, R32(c.eax + 0x4u));  // 0026DEAE movss xmm3, dword ptr [eax+0x04]
    W32(c.esp + 0x70u, c.xmm[3].u[0]);  // 0026DEB3 movss [esp+0x70], xmm3
    LoadSS(c, 3, R32(c.eax + 0x8u));  // 0026DEB9 movss xmm3, dword ptr [eax+0x08]
    c.xmm[0] = c.xmm[2];  // 0026DEBE movaps xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x78u);  // 0026DEC1 subss xmm0, [esp+0x78]
    c.xmm[1] = c.xmm[2];  // 0026DEC7 movaps xmm1, xmm2
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x7Cu);  // 0026DECA subss xmm1, [esp+0x7C]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x80u);  // 0026DED0 subss xmm2, [esp+0x80]
    W32(c.esp + 0x74u, c.xmm[3].u[0]);  // 0026DED9 movss [esp+0x74], xmm3
    c.xmm[3] = X86Xmm{};  // 0026DEDF xorps xmm3, xmm3
    c.esp = c.esp + 0x8u;  // 0026DEE2 add esp, 0x08
loc_0026DEE5:
    W32(c.esp + 0xC0u, c.xmm[0].u[0]);  // 0026DEE5 movss [esp+0xC0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 0026DEEE movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 0026DEF4 movss [esp+0xD0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x5Cu));  // 0026DEFD movss xmm0, dword ptr [esp+0x5C]
    W32(c.esp + 0xDCu, c.xmm[3].u[0]);  // 0026DF03 movss [esp+0xDC], xmm3
    W32(c.esp + 0xCCu, c.xmm[3].u[0]);  // 0026DF0C movss [esp+0xCC], xmm3
    W32(c.esp + 0xBCu, c.xmm[3].u[0]);  // 0026DF15 movss [esp+0xBC], xmm3
    LoadSS(c, 3, R32(0x83EB20u));  // 0026DF1E movss xmm3, dword ptr [0x0083EB20]
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 0026DF26 movss [esp+0xD4], xmm0
    LoadSS(c, 0, R32(c.esp + 0x60u));  // 0026DF2F movss xmm0, dword ptr [esp+0x60]
    W32(c.esp + 0xECu, c.xmm[3].u[0]);  // 0026DF35 movss [esp+0xEC], xmm3
    LoadSS(c, 3, R32(c.esp + 0x40u));  // 0026DF3E movss xmm3, dword ptr [esp+0x40]
    W32(c.esp + 0xD8u, c.xmm[0].u[0]);  // 0026DF44 movss [esp+0xD8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x64u));  // 0026DF4D movss xmm0, dword ptr [esp+0x64]
    W32(c.esp + 0xB0u, c.xmm[3].u[0]);  // 0026DF53 movss [esp+0xB0], xmm3
    LoadSS(c, 3, R32(c.esp + 0x44u));  // 0026DF5C movss xmm3, dword ptr [esp+0x44]
    W32(c.esp + 0xE0u, c.xmm[0].u[0]);  // 0026DF62 movss [esp+0xE0], xmm0
    LoadSS(c, 0, R32(c.esp + 0x68u));  // 0026DF6B movss xmm0, dword ptr [esp+0x68]
    c.edx = c.esp + 0xB0u;  // 0026DF71 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 0026DF78 push edx
    c.eax = c.esp + 0x74u;  // 0026DF79 lea eax, [esp+0x74]
    W32(c.esp + 0xB8u, c.xmm[3].u[0]);  // 0026DF7D movss [esp+0xB8], xmm3
    LoadSS(c, 3, R32(c.esp + 0x4Cu));  // 0026DF86 movss xmm3, dword ptr [esp+0x4C]
    W32(c.esp + 0xE8u, c.xmm[0].u[0]);  // 0026DF8C movss [esp+0xE8], xmm0
    LoadSS(c, 0, R32(c.esp + 0x70u));  // 0026DF95 movss xmm0, dword ptr [esp+0x70]
    Push(c, c.eax);  // 0026DF9B push eax
    W32(c.esp + 0xC0u, c.xmm[3].u[0]);  // 0026DF9C movss [esp+0xC0], xmm3
    W32(c.esp + 0xCCu, c.xmm[1].u[0]);  // 0026DFA5 movss [esp+0xCC], xmm1
    W32(c.esp + 0xD0u, c.xmm[2].u[0]);  // 0026DFAE movss [esp+0xD0], xmm2
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 0026DFB7 movss [esp+0xF0], xmm0
    CallAt(c, 0x000262A0, 0x0026DFC5);  // 0026DFC0 call 0x000262A0
    LoadSS(c, 0, R32(c.esp + 0xE8u));  // 0026DFC5 movss xmm0, dword ptr [esp+0xE8]
    c.eax = R32(c.esp + 0x44u);  // 0026DFCE mov eax, [esp+0x44]
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0026DFD2 movss [esp+0x88], xmm0
    LoadSS(c, 0, R32(c.esp + 0xECu));  // 0026DFDB movss xmm0, dword ptr [esp+0xEC]
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 0026DFE4 movss [esp+0x8C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xF0u));  // 0026DFED movss xmm0, dword ptr [esp+0xF0]
    W32(c.esp + 0x90u, c.xmm[0].u[0]);  // 0026DFF6 movss [esp+0x90], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0026DFFF movss xmm0, dword ptr [0x0083EB20]
    c.ecx = 0x8u;  // 0026E007 mov ecx, 0x08
    c.esi = c.esp + 0x78u;  // 0026E00C lea esi, [esp+0x78]
    x86_rep_movs(c, kernel::g_base, 4);  // 0026E010 rep movsd
    c.edi = R32(c.esp + 0x24u);  // 0026E012 mov edi, [esp+0x24]
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0026E016 movss [esp+0x84], xmm0
    c.xmm[0] = X86Xmm{};  // 0026E01F xorps xmm0, xmm0
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0026E022 movss [esp+0x80], xmm0
    W32(c.esp + 0x7Cu, c.xmm[0].u[0]);  // 0026E02B movss [esp+0x7C], xmm0
    W32(c.esp + 0x78u, c.xmm[0].u[0]);  // 0026E031 movss [esp+0x78], xmm0
    c.xmm[1] = M128(c.esp + 0x78u);  // 0026E037 movaps xmm1, [esp+0x78]
    c.edi = c.edi + 0x20u;  // 0026E03C add edi, 0x20
    c.esp = c.esp + 0x8u;  // 0026E03F add esp, 0x08
    ua = c.eax;
    c.ecx = 0x8u;  // 0026E044 mov ecx, 0x08
    c.esi = c.esp + 0x70u;  // 0026E049 lea esi, [esp+0x70]
    M128(c.esp + 0x70u) = c.xmm[1];  // 0026E04D movaps [esp+0x70], xmm1
    W32(c.esp + 0x80u, c.xmm[0].u[0]);  // 0026E052 movss [esp+0x80], xmm0
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 0026E05B movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 0026E064 movss [esp+0x88], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 0026E06D rep movsd
    if (ua == 0) goto loc_0026E151;  // 0026E06F jz 0x0026E151
    c.edi = R32(c.esp + 0xA8u);  // 0026E075 mov edi, [esp+0xA8]
    c.eax = uint32_t(R16(c.edi + 0x210u));  // 0026E07C movzx eax, word ptr [edi+0x210]
    c.esi = R32(c.esp + 0x38u);  // 0026E083 mov esi, [esp+0x38]
    SetLow16(c.eax, uint32_t(R16(c.esi + c.eax * 2 + 0x18u)));  // 0026E087 mov ax, word ptr [esi+eax*2+0x18]
    if ((c.eax & 0xFFFF) != 0) {  // 0026E08F jz 0x0026E0AA
        c.eax = (c.eax & 0xFFFF);  // 0026E091 movzx eax, ax
        c.ecx = c.eax + c.eax * 2;  // 0026E094 lea ecx, [eax+eax*2]
        c.ecx = c.ecx << 4u;  // 0026E097 shl ecx, 0x04
        LoadSS(c, 1, R32(c.ecx + 0x965D14u));  // 0026E09A movss xmm1, dword ptr [ecx+0x965D14]
        W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 0026E0A2 movss [esp+0x3C], xmm1
        goto loc_0026E0B0;  // 0026E0A8 jmp 0x0026E0B0
    }
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0026E0AA movss [esp+0x3C], xmm0
loc_0026E0B0:
    c.eax = uint32_t(R16(c.edi + 0x214u));  // 0026E0B0 movzx eax, word ptr [edi+0x214]
    SetLow16(c.ecx, uint32_t(R16(c.esi + c.eax * 2 + 0x18u)));  // 0026E0B7 mov cx, word ptr [esi+eax*2+0x18]
    if ((c.ecx & 0xFFFF) != 0) {  // 0026E0BF jz 0x0026E0D7
        c.ecx = (c.ecx & 0xFFFF);  // 0026E0C1 movzx ecx, cx
        c.edx = c.ecx + c.ecx * 2;  // 0026E0C4 lea edx, [ecx+ecx*2]
        c.edx = c.edx << 4u;  // 0026E0C7 shl edx, 0x04
        LoadSS(c, 5, R32(c.edx + 0x965D14u));  // 0026E0CA movss xmm5, dword ptr [edx+0x965D14]
        if (c.xmm[5].f[0] > c.xmm[0].f[0]) goto loc_0026E0FE;  // 0026E0D5 jnbe 0x0026E0FE
    }
    c.eax = uint32_t(R16(c.edi + 0x218u));  // 0026E0D7 movzx eax, word ptr [edi+0x218]
    SetLow16(c.ecx, uint32_t(R16(c.esi + c.eax * 2 + 0x18u)));  // 0026E0DE mov cx, word ptr [esi+eax*2+0x18]
    if ((c.ecx & 0xFFFF) == 0) goto loc_0026E117;  // 0026E0E6 jz 0x0026E117
    c.ecx = (c.ecx & 0xFFFF);  // 0026E0E8 movzx ecx, cx
    c.ecx = c.ecx + c.ecx * 2;  // 0026E0EB lea ecx, [ecx+ecx*2]
    c.ecx = c.ecx << 4u;  // 0026E0EE shl ecx, 0x04
    LoadSS(c, 5, R32(c.ecx + 0x965D14u));  // 0026E0F1 movss xmm5, dword ptr [ecx+0x965D14]
    if (!(c.xmm[5].f[0] > c.xmm[0].f[0])) goto loc_0026E117;  // 0026E0FC jbe 0x0026E117
loc_0026E0FE:
    Push(c, 0x0u);  // 0026E0FE push 0x00
    Push(c, 0x0u);  // 0026E100 push 0x00
    Push(c, 0x0u);  // 0026E102 push 0x00
    Push(c, 0x3F800000u);  // 0026E104 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0026E109 push 0x3E4CCCCD
    Push(c, c.esi);  // 0026E10E push esi
    CallAt(c, 0x002D7DB0, 0x0026E114);  // 0026E10F call 0x002D7DB0
    c.esp = c.esp + 0x18u;  // 0026E114 add esp, 0x18
loc_0026E117:
    c.edx = R32(c.esp + 0x3Cu);  // 0026E117 mov edx, [esp+0x3C]
    c.eax = uint32_t(R16(c.edi + 0x210u));  // 0026E11B movzx eax, word ptr [edi+0x210]
    Push(c, 0x0u);  // 0026E122 push 0x00
    Push(c, 0x0u);  // 0026E124 push 0x00
    Push(c, 0x0u);  // 0026E126 push 0x00
    Push(c, 0x3F800000u);  // 0026E128 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0026E12D push 0x3E4CCCCD
    Push(c, c.edx);  // 0026E132 push edx
    Push(c, c.esi);  // 0026E133 push esi
    CallAt(c, 0x002CF090, 0x0026E139);  // 0026E134 call 0x002CF090
    c.eax = R32(c.ebp + 0x18u);  // 0026E139 mov eax, [ebp+0x18]
    c.esp = c.esp + 0x1Cu;  // 0026E13C add esp, 0x1C
    if ((c.eax & 0xFFFF) == 0) goto loc_0026E168;  // 0026E142 jz 0x0026E168
    Push(c, 0x0u);  // 0026E144 push 0x00
    c.eax = (c.eax & 0xFFFF);  // 0026E146 movzx eax, ax
    Push(c, c.esi);  // 0026E149 push esi
    CallAt(c, 0x002C9A90, 0x0026E14F);  // 0026E14A call 0x002C9A90
    goto loc_0026E165;  // 0026E14F jmp 0x0026E165
loc_0026E151:
    c.ecx = R32(c.esp + 0x38u);  // 0026E151 mov ecx, [esp+0x38]
    c.eax = uint32_t(R16(c.ebp + 0x18u));  // 0026E155 movzx eax, word ptr [ebp+0x18]
    Push(c, 0x0u);  // 0026E159 push 0x00
    Push(c, c.ecx);  // 0026E15B push ecx
    CallAt(c, 0x002C9A90, 0x0026E161);  // 0026E15C call 0x002C9A90
    c.esi = R32(c.esp + 0x40u);  // 0026E161 mov esi, [esp+0x40]
loc_0026E165:
    c.esp = c.esp + 0x8u;  // 0026E165 add esp, 0x08
loc_0026E168:
    c.edi = R32(c.ebp + 0x14u);  // 0026E168 mov edi, [ebp+0x14]
    Push(c, c.edi);  // 0026E16B push edi
    CallAt(c, 0x00250E00, 0x0026E171);  // 0026E16C call 0x00250E00
    c.edx = R32(c.ebp + 0x1Cu);  // 0026E171 mov edx, [ebp+0x1C]
    f_26E176 = c.eax != 0;  // 0026E174 neg eax (the flags 0026E176 uses)
    c.eax = 0u - c.eax;  // 0026E174 neg eax
    c.eax = c.eax - c.eax - ((f_26E176) ? 1u : 0u);  // 0026E176 sbb eax, eax
    c.eax = c.eax + 1u;  // 0026E178 inc eax
    Push(c, c.eax);  // 0026E179 push eax
    Push(c, 0x0u);  // 0026E17A push 0x00
    Push(c, c.edx);  // 0026E17C push edx
    Push(c, 0x3F800000u);  // 0026E17D push 0x3F800000
    Push(c, 0x0u);  // 0026E182 push 0x00
    Push(c, 0x3F800000u);  // 0026E184 push 0x3F800000
    c.eax = (c.edi & 0xFFFF);  // 0026E189 movzx eax, di
    Push(c, c.esi);  // 0026E18C push esi
    CallAt(c, 0x002CF090, 0x0026E192);  // 0026E18D call 0x002CF090
    c.eax = R32(c.ebx + 0x2A4u);  // 0026E192 mov eax, [ebx+0x2A4]
    c.esp = c.esp + 0x20u;  // 0026E198 add esp, 0x20
    c.edi = Pop(c);  // 0026E19B pop edi
    c.eax = c.eax | 0x1000000u;  // 0026E19C or eax, 0x1000000
    c.esi = Pop(c);  // 0026E1A1 pop esi
    W32(c.ebx + 0x2A4u, c.eax);  // 0026E1A2 mov [ebx+0x2A4], eax
    c.ebx = Pop(c);  // 0026E1A8 pop ebx
    c.esp = c.ebp;  // 0026E1A9 mov esp, ebp
    c.ebp = Pop(c);  // 0026E1AB pop ebp
    return Ret(c);  // 0026E1AC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0026D680) { decomp::G_AnimScripted(ctx); }
