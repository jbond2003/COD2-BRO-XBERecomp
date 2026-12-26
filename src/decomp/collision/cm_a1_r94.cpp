// collision / cm, agent 1 round 94: windings clipped
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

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

// ClipWindingEpsilon (002C1690): (the winding, the plane's normal and distance, where the front and the back part go; xmm1 the epsilon) Q3's ClipWindingEpsilon: each point put in front, behind or on the plane, the whole winding copied when it lies on one side, else both parts built with the crossing points between
void ClipWindingEpsilon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x23Cu;  // 002C1690 sub esp, 0x23C
    Push(c, c.ebx);  // 002C1696 push ebx
    Push(c, c.ebp);  // 002C1697 push ebp
    c.ebp = R32(c.esp + 0x248u);  // 002C1698 mov ebp, [esp+0x248]
    c.ebx = 0u;  // 002C169F xor ebx, ebx
    Push(c, c.esi);  // 002C16A1 push esi
    c.esi = R32(c.ebp);  // 002C16A2 mov esi, [ebp]
    c.eax = 0u;  // 002C16A5 xor eax, eax
    ua = c.esi; ub = c.ebx;
    Push(c, c.edi);  // 002C16A9 push edi
    W32(c.esp + 0x18u, c.ebx);  // 002C16AA mov [esp+0x18], ebx
    W32(c.esp + 0x14u, c.ebx);  // 002C16AE mov [esp+0x14], ebx
    W32(c.esp + 0x10u, c.ebx);  // 002C16B2 mov [esp+0x10], ebx
    if (int32_t(ua) <= int32_t(ub)) goto loc_002C1749;  // 002C16B6 jle 0x002C1749
    c.edx = c.ebp + 0x8u;  // 002C16BC lea edx, [ebp+0x08]
loc_002C16C0:
    c.ecx = R32(c.esp + 0x254u);  // 002C16C0 mov ecx, [esp+0x254]
    LoadSS(c, 0, R32(c.edx + 0x4u));  // 002C16C7 movss xmm0, dword ptr [edx+0x04]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.ecx + 0x8u));  // 002C16CC mulss xmm0, [ecx+0x08]
    LoadSS(c, 2, R32(c.edx - 0x4u));  // 002C16D1 movss xmm2, dword ptr [edx-0x04]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx));  // 002C16D6 mulss xmm2, [ecx]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C16DA addss xmm0, xmm2
    LoadSS(c, 2, R32(c.edx));  // 002C16DE movss xmm2, dword ptr [edx]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x4u));  // 002C16E2 mulss xmm2, [ecx+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002C16E7 addss xmm0, xmm2
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x258u);  // 002C16EB subss xmm0, [esp+0x258]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(0x98BC48u, c.xmm[0].u[0]);  // 002C16F7 movss [0x0098BC48], xmm0
    W32(c.esp + c.eax * 4 + 0x13Cu, c.xmm[0].u[0]);  // 002C16FF movss [esp+eax*4+0x13C], xmm0
    if (fa > fb) {  // 002C1708 jbe 0x002C1710
        W32(c.esp + c.eax * 4 + 0x2Cu, c.ebx);  // 002C170A mov [esp+eax*4+0x2C], ebx
        goto loc_002C172E;  // 002C170E jmp 0x002C172E
    }
    c.xmm[2] = X86Xmm{};  // 002C1710 xorps xmm2, xmm2
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002C1713 subss xmm2, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) {  // 002C171A jbe 0x002C1726
        W32(c.esp + c.eax * 4 + 0x2Cu, 0x1u);  // 002C171C mov dword ptr [esp+eax*4+0x2C], 0x01
        goto loc_002C172E;  // 002C1724 jmp 0x002C172E
    }
    W32(c.esp + c.eax * 4 + 0x2Cu, 0x2u);  // 002C1726 mov dword ptr [esp+eax*4+0x2C], 0x02
loc_002C172E:
    c.ecx = R32(c.esp + c.eax * 4 + 0x2Cu);  // 002C172E mov ecx, [esp+eax*4+0x2C]
    c.edi = R32(c.esp + c.ecx * 4 + 0x10u);  // 002C1732 mov edi, [esp+ecx*4+0x10]
    c.ecx = c.esp + c.ecx * 4 + 0x10u;  // 002C1736 lea ecx, [esp+ecx*4+0x10]
    c.edi = c.edi + 1u;  // 002C173A inc edi
    c.eax = c.eax + 1u;  // 002C173B inc eax
    c.edx = c.edx + 0xCu;  // 002C173C add edx, 0x0C
    ua = c.eax; ub = c.esi;
    W32(c.ecx, c.edi);  // 002C1741 mov [ecx], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002C16C0;  // 002C1743 jl 0x002C16C0
loc_002C1749:
    c.ecx = R32(c.esp + 0x2Cu);  // 002C1749 mov ecx, [esp+0x2C]
    LoadSS(c, 0, R32(c.esp + 0x13Cu));  // 002C174D movss xmm0, dword ptr [esp+0x13C]
    c.edi = R32(c.esp + 0x260u);  // 002C1756 mov edi, [esp+0x260]
    c.esi = R32(c.esp + 0x25Cu);  // 002C175D mov esi, [esp+0x25C]
    W32(c.esp + c.eax * 4 + 0x2Cu, c.ecx);  // 002C1764 mov [esp+eax*4+0x2C], ecx
    W32(c.esp + c.eax * 4 + 0x13Cu, c.xmm[0].u[0]);  // 002C1768 movss [esp+eax*4+0x13C], xmm0
    ua = R32(c.esp + 0x10u); ub = c.ebx;
    W32(c.edi, c.ebx);  // 002C1775 mov [edi], ebx
    W32(c.esi, c.ebx);  // 002C1777 mov [esi], ebx
    if (ua == ub) {  // 002C1779 jnz 0x002C17DB
        c.ecx = R32(0x927B28u);  // 002C177B mov ecx, [0x00927B28]
        c.edx = R32(0x929B00u);  // 002C1781 mov edx, [0x00929B00]
        c.eax = R32(c.ebp);  // 002C1787 mov eax, [ebp]
        c.ecx = c.ecx + 1u;  // 002C178A inc ecx
        ua = c.ecx; ub = c.edx;
        W32(0x927B28u, c.ecx);  // 002C178D mov [0x00927B28], ecx
        if (int32_t(ua) > int32_t(ub)) {  // 002C1793 jle 0x002C179B
            W32(0x929B00u, c.ecx);  // 002C1795 mov [0x00929B00], ecx
        }
        c.ebx = c.eax + c.eax * 2;  // 002C179B lea ebx, [eax+eax*2]
        c.ebx = c.ebx * 4 + 0x4u;  // 002C179E lea ebx, [ebx*4+0x04]
        Push(c, c.ebx);  // 002C17A5 push ebx
        CallAt(c, 0x00042C10, 0x002C17AB);  // 002C17A6 call 0x00042C10
        Push(c, c.ebx);  // 002C17AB push ebx
        c.esi = c.eax;  // 002C17AC mov esi, eax
        Push(c, 0x0u);  // 002C17AE push 0x00
        Push(c, c.esi);  // 002C17B0 push esi
        CallAt(c, 0x002971A0, 0x002C17B6);  // 002C17B1 call 0x002971A0
        c.eax = R32(c.ebp);  // 002C17B6 mov eax, [ebp]
        c.edx = c.eax + c.eax * 2;  // 002C17B9 lea edx, [eax+eax*2]
        c.eax = c.edx * 4 + 0x4u;  // 002C17BC lea eax, [edx*4+0x04]
        Push(c, c.eax);  // 002C17C3 push eax
        Push(c, c.ebp);  // 002C17C4 push ebp
        Push(c, c.esi);  // 002C17C5 push esi
        CallAt(c, 0x00293AB0, 0x002C17CB);  // 002C17C6 call 0x00293AB0
        c.esp = c.esp + 0x1Cu;  // 002C17CB add esp, 0x1C
        W32(c.edi, c.esi);  // 002C17CE mov [edi], esi
        c.edi = Pop(c);  // 002C17D0 pop edi
        c.esi = Pop(c);  // 002C17D1 pop esi
        c.ebp = Pop(c);  // 002C17D2 pop ebp
        c.ebx = Pop(c);  // 002C17D3 pop ebx
        c.esp = c.esp + 0x23Cu;  // 002C17D4 add esp, 0x23C
        return Ret(c);  // 002C17DA ret
    }
    if (R32(c.esp + 0x14u) == c.ebx) {  // 002C17DF jnz 0x002C17F5
        c.ebx = c.ebp;  // 002C17E1 mov ebx, ebp
        CallAt(c, 0x002BB370, 0x002C17E8);  // 002C17E3 call 0x002BB370
        c.edi = Pop(c);  // 002C17E8 pop edi
        W32(c.esi, c.eax);  // 002C17E9 mov [esi], eax
        c.esi = Pop(c);  // 002C17EB pop esi
        c.ebp = Pop(c);  // 002C17EC pop ebp
        c.ebx = Pop(c);  // 002C17ED pop ebx
        c.esp = c.esp + 0x23Cu;  // 002C17EE add esp, 0x23C
        return Ret(c);  // 002C17F4 ret
    }
    c.eax = R32(c.ebp);  // 002C17F5 mov eax, [ebp]
    c.ecx = R32(0x927B28u);  // 002C17F8 mov ecx, [0x00927B28]
    c.edx = R32(0x929B00u);  // 002C17FE mov edx, [0x00929B00]
    c.eax = c.eax + 0x4u;  // 002C1804 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002C1807 inc ecx
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x24u, c.eax);  // 002C180A mov [esp+0x24], eax
    W32(0x927B28u, c.ecx);  // 002C180E mov [0x00927B28], ecx
    if (int32_t(ua) > int32_t(ub)) {  // 002C1814 jle 0x002C181C
        W32(0x929B00u, c.ecx);  // 002C1816 mov [0x00929B00], ecx
    }
    c.eax = c.eax + c.eax * 2;  // 002C181C lea eax, [eax+eax*2]
    c.ebx = c.eax * 4 + 0x4u;  // 002C181F lea ebx, [eax*4+0x04]
    Push(c, c.ebx);  // 002C1826 push ebx
    CallAt(c, 0x00042C10, 0x002C182C);  // 002C1827 call 0x00042C10
    Push(c, c.ebx);  // 002C182C push ebx
    c.esi = c.eax;  // 002C182D mov esi, eax
    Push(c, 0x0u);  // 002C182F push 0x00
    Push(c, c.esi);  // 002C1831 push esi
    CallAt(c, 0x002971A0, 0x002C1837);  // 002C1832 call 0x002971A0
    c.ecx = R32(c.esp + 0x26Cu);  // 002C1837 mov ecx, [esp+0x26C]
    c.eax = R32(0x927B28u);  // 002C183E mov eax, [0x00927B28]
    c.esp = c.esp + 0x10u;  // 002C1843 add esp, 0x10
    W32(c.ecx, c.esi);  // 002C1846 mov [ecx], esi
    c.ecx = R32(0x929B00u);  // 002C1848 mov ecx, [0x00929B00]
    c.eax = c.eax + 1u;  // 002C184E inc eax
    ua = c.eax; ub = c.ecx;
    W32(0x927B28u, c.eax);  // 002C1851 mov [0x00927B28], eax
    if (int32_t(ua) > int32_t(ub)) {  // 002C1856 jle 0x002C185D
        W32(0x929B00u, c.eax);  // 002C1858 mov [0x00929B00], eax
    }
    Push(c, c.ebx);  // 002C185D push ebx
    CallAt(c, 0x00042C10, 0x002C1863);  // 002C185E call 0x00042C10
    Push(c, c.ebx);  // 002C1863 push ebx
    c.edi = c.eax;  // 002C1864 mov edi, eax
    Push(c, 0x0u);  // 002C1866 push 0x00
    Push(c, c.edi);  // 002C1868 push edi
    CallAt(c, 0x002971A0, 0x002C186E);  // 002C1869 call 0x002971A0
    c.edx = R32(c.esp + 0x270u);  // 002C186E mov edx, [esp+0x270]
    W32(c.edx, c.edi);  // 002C1875 mov [edx], edi
    c.eax = R32(c.ebp);  // 002C1877 mov eax, [ebp]
    c.ebx = 0u;  // 002C187A xor ebx, ebx
    c.esp = c.esp + 0x10u;  // 002C187C add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x1Cu, c.ebx);  // 002C1881 mov [esp+0x1C], ebx
    if (int32_t(ua) <= 0) goto loc_002C1A95;  // 002C1885 jle 0x002C1A95
    c.edx = R32(c.esp + 0x254u);  // 002C188B mov edx, [esp+0x254]
    LoadSS(c, 3, R32(0x83EB20u));  // 002C1892 movss xmm3, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(0x83EB34u));  // 002C189A movss xmm4, dword ptr [0x0083EB34]
    c.eax = 0xFFFFFFF8u;  // 002C18A2 mov eax, 0xFFFFFFF8
    c.eax = c.eax - c.edx;  // 002C18A7 sub eax, edx
    c.ecx = c.ebp + 0xCu;  // 002C18A9 lea ecx, [ebp+0x0C]
    W32(c.esp + 0x28u, c.eax);  // 002C18AC mov [esp+0x28], eax
loc_002C18B0:
    c.eax = R32(c.esp + c.ebx * 4 + 0x2Cu);  // 002C18B0 mov eax, [esp+ebx*4+0x2C]
    if (c.eax == 0x2u) {  // 002C18B7 jnz 0x002C1906
        c.eax = R32(c.esi);  // 002C18B9 mov eax, [esi]
        c.edx = R32(c.ecx - 0x8u);  // 002C18BB mov edx, [ecx-0x08]
        c.eax = c.eax + c.eax * 2;  // 002C18BE lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x4u, c.edx);  // 002C18C1 mov [esi+eax*4+0x04], edx
        c.eax = R32(c.esi);  // 002C18C5 mov eax, [esi]
        c.edx = R32(c.ecx - 0x4u);  // 002C18C7 mov edx, [ecx-0x04]
        c.eax = c.eax + c.eax * 2;  // 002C18CA lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x8u, c.edx);  // 002C18CD mov [esi+eax*4+0x08], edx
        c.eax = R32(c.esi);  // 002C18D1 mov eax, [esi]
        c.edx = R32(c.ecx);  // 002C18D3 mov edx, [ecx]
        c.eax = c.eax + 1u;  // 002C18D5 inc eax
        c.eax = c.eax + c.eax * 2;  // 002C18D6 lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4, c.edx);  // 002C18D9 mov [esi+eax*4], edx
        W32(c.esi, R32(c.esi) + 1u);  // 002C18DC inc [esi]
        c.eax = R32(c.edi);  // 002C18DE mov eax, [edi]
        c.edx = R32(c.ecx - 0x8u);  // 002C18E0 mov edx, [ecx-0x08]
        c.eax = c.eax + c.eax * 2;  // 002C18E3 lea eax, [eax+eax*2]
        W32(c.edi + c.eax * 4 + 0x4u, c.edx);  // 002C18E6 mov [edi+eax*4+0x04], edx
        c.eax = R32(c.edi);  // 002C18EA mov eax, [edi]
        c.edx = R32(c.ecx - 0x4u);  // 002C18EC mov edx, [ecx-0x04]
        c.eax = c.eax + c.eax * 2;  // 002C18EF lea eax, [eax+eax*2]
        W32(c.edi + c.eax * 4 + 0x8u, c.edx);  // 002C18F2 mov [edi+eax*4+0x08], edx
        c.eax = R32(c.edi);  // 002C18F6 mov eax, [edi]
        c.edx = R32(c.ecx);  // 002C18F8 mov edx, [ecx]
        c.eax = c.eax + 1u;  // 002C18FA inc eax
        c.eax = c.eax + c.eax * 2;  // 002C18FB lea eax, [eax+eax*2]
        W32(c.edi + c.eax * 4, c.edx);  // 002C18FE mov [edi+eax*4], edx
        goto loc_002C1A80;  // 002C1901 jmp 0x002C1A80
    }
    if (c.eax == 0) {  // 002C1908 jnz 0x002C192F
        c.eax = R32(c.esi);  // 002C190A mov eax, [esi]
        c.edx = R32(c.ecx - 0x8u);  // 002C190C mov edx, [ecx-0x08]
        c.eax = c.eax + c.eax * 2;  // 002C190F lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x4u, c.edx);  // 002C1912 mov [esi+eax*4+0x04], edx
        c.eax = R32(c.esi);  // 002C1916 mov eax, [esi]
        c.edx = R32(c.ecx - 0x4u);  // 002C1918 mov edx, [ecx-0x04]
        c.eax = c.eax + c.eax * 2;  // 002C191B lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4 + 0x8u, c.edx);  // 002C191E mov [esi+eax*4+0x08], edx
        c.eax = R32(c.esi);  // 002C1922 mov eax, [esi]
        c.edx = R32(c.ecx);  // 002C1924 mov edx, [ecx]
        c.eax = c.eax + 1u;  // 002C1926 inc eax
        c.eax = c.eax + c.eax * 2;  // 002C1927 lea eax, [eax+eax*2]
        W32(c.esi + c.eax * 4, c.edx);  // 002C192A mov [esi+eax*4], edx
        W32(c.esi, R32(c.esi) + 1u);  // 002C192D inc [esi]
    }
    if (R32(c.esp + c.ebx * 4 + 0x2Cu) == 0x1u) {  // 002C1934 jnz 0x002C195B
        c.eax = R32(c.edi);  // 002C1936 mov eax, [edi]
        c.edx = R32(c.ecx - 0x8u);  // 002C1938 mov edx, [ecx-0x08]
        c.eax = c.eax + c.eax * 2;  // 002C193B lea eax, [eax+eax*2]
        W32(c.edi + c.eax * 4 + 0x4u, c.edx);  // 002C193E mov [edi+eax*4+0x04], edx
        c.eax = R32(c.edi);  // 002C1942 mov eax, [edi]
        c.edx = R32(c.ecx - 0x4u);  // 002C1944 mov edx, [ecx-0x04]
        c.eax = c.eax + c.eax * 2;  // 002C1947 lea eax, [eax+eax*2]
        W32(c.edi + c.eax * 4 + 0x8u, c.edx);  // 002C194A mov [edi+eax*4+0x08], edx
        c.eax = R32(c.edi);  // 002C194E mov eax, [edi]
        c.edx = R32(c.ecx);  // 002C1950 mov edx, [ecx]
        c.eax = c.eax + 1u;  // 002C1952 inc eax
        c.eax = c.eax + c.eax * 2;  // 002C1953 lea eax, [eax+eax*2]
        W32(c.edi + c.eax * 4, c.edx);  // 002C1956 mov [edi+eax*4], edx
        W32(c.edi, R32(c.edi) + 1u);  // 002C1959 inc [edi]
    }
    c.eax = R32(c.esp + c.ebx * 4 + 0x30u);  // 002C195B mov eax, [esp+ebx*4+0x30]
    if (c.eax == 0x2u) goto loc_002C1A82;  // 002C1962 jz 0x002C1A82
    if (c.eax == R32(c.esp + c.ebx * 4 + 0x2Cu)) goto loc_002C1A82;  // 002C196C jz 0x002C1A82
    c.eax = c.ebx + 0x1u;  // 002C1972 lea eax, [ebx+0x01]
    c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 002C1975 cdq
    { uint32_t ea = (uint32_t)(c.ebp); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x2C1976, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x2C1976, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x2C1976, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 002C1976 idiv [ebp]
    LoadSS(c, 0, R32(c.esp + c.ebx * 4 + 0x13Cu));  // 002C1979 movss xmm0, dword ptr [esp+ebx*4+0x13C]
    c.xmm[1] = c.xmm[0];  // 002C1982 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + c.ebx * 4 + 0x140u);  // 002C1985 subss xmm1, [esp+ebx*4+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002C198E divss xmm0, xmm1
    W32(0x98BC48u, c.xmm[0].u[0]);  // 002C1992 movss [0x0098BC48], xmm0
    W32(c.esp + 0x20u, 0x3u);  // 002C199A mov dword ptr [esp+0x20], 0x03
    c.eax = c.edx + c.edx * 2;  // 002C19A2 lea eax, [edx+edx*2]
    c.edx = R32(c.esp + 0x254u);  // 002C19A5 mov edx, [esp+0x254]
    c.eax = c.ebp + c.eax * 4 + 0x4u;  // 002C19AC lea eax, [ebp+eax*4+0x04]
    c.ebx = c.eax;  // 002C19B0 mov ebx, eax
    c.ebp = c.esp + 0x10u;  // 002C19B2 lea ebp, [esp+0x10]
    c.eax = c.edx;  // 002C19B6 mov eax, edx
    c.ebx = c.ebx - c.edx;  // 002C19B8 sub ebx, edx
    c.ebp = c.ebp - c.eax;  // 002C19BA sub ebp, eax
    // 002C19BC lea esp, [esp] (filler)
loc_002C19C0:
    LoadSS(c, 1, R32(c.edx));  // 002C19C0 movss xmm1, dword ptr [edx]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 002C19C7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C19CB jp 0x002C19D8
        LoadSS(c, 1, R32(c.esp + 0x258u));  // 002C19CD movss xmm1, dword ptr [esp+0x258]
        goto loc_002C1A0C;  // 002C19D6 jmp 0x002C1A0C
    }
    LoadSS(c, 1, R32(c.edx));  // 002C19D8 movss xmm1, dword ptr [edx]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[4].f[0]));  // 002C19DF lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002C19E3 jp 0x002C19F3
        c.xmm[1] = X86Xmm{};  // 002C19E5 xorps xmm1, xmm1
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x258u);  // 002C19E8 subss xmm1, [esp+0x258]
        goto loc_002C1A0C;  // 002C19F1 jmp 0x002C1A0C
    }
    c.eax = R32(c.esp + 0x28u);  // 002C19F3 mov eax, [esp+0x28]
    LoadSS(c, 1, R32(c.ebx + c.edx * 1));  // 002C19F7 movss xmm1, dword ptr [ebx+edx*1]
    c.eax = c.eax + c.ecx;  // 002C19FC add eax, ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + c.edx * 1);  // 002C19FE subss xmm1, [eax+edx*1]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002C1A03 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + c.edx * 1));  // 002C1A07 addss xmm1, [eax+edx*1]
loc_002C1A0C:
    c.eax = R32(c.esp + 0x20u);  // 002C1A0C mov eax, [esp+0x20]
    W32(c.edx + c.ebp * 1, c.xmm[1].u[0]);  // 002C1A10 movss [edx+ebp*1], xmm1
    c.edx = c.edx + 0x4u;  // 002C1A15 add edx, 0x04
    c.eax = c.eax - 1u;  // 002C1A18 dec eax
    ua = c.eax;
    W32(c.esp + 0x20u, c.eax);  // 002C1A19 mov [esp+0x20], eax
    if (ua != 0) goto loc_002C19C0;  // 002C1A1D jnz 0x002C19C0
    c.eax = R32(c.esi);  // 002C1A1F mov eax, [esi]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002C1A21 movss xmm0, dword ptr [esp+0x10]
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 002C1A27 movss xmm1, dword ptr [esp+0x14]
    LoadSS(c, 2, R32(c.esp + 0x18u));  // 002C1A2D movss xmm2, dword ptr [esp+0x18]
    c.edx = c.eax + c.eax * 2;  // 002C1A33 lea edx, [eax+eax*2]
    W32(c.esi + c.edx * 4 + 0x4u, c.xmm[0].u[0]);  // 002C1A36 movss [esi+edx*4+0x04], xmm0
    c.eax = R32(c.esi);  // 002C1A3C mov eax, [esi]
    c.eax = c.eax + c.eax * 2;  // 002C1A3E lea eax, [eax+eax*2]
    W32(c.esi + c.eax * 4 + 0x8u, c.xmm[1].u[0]);  // 002C1A41 movss [esi+eax*4+0x08], xmm1
    c.eax = R32(c.esi);  // 002C1A47 mov eax, [esi]
    c.eax = c.eax + 1u;  // 002C1A49 inc eax
    c.ebp = R32(c.esp + 0x250u);  // 002C1A4A mov ebp, [esp+0x250]
    c.edx = c.eax + c.eax * 2;  // 002C1A51 lea edx, [eax+eax*2]
    W32(c.esi + c.edx * 4, c.xmm[2].u[0]);  // 002C1A54 movss [esi+edx*4], xmm2
    W32(c.esi, R32(c.esi) + 1u);  // 002C1A59 inc [esi]
    c.eax = R32(c.edi);  // 002C1A5B mov eax, [edi]
    c.ebx = R32(c.esp + 0x1Cu);  // 002C1A5D mov ebx, [esp+0x1C]
    c.eax = c.eax + c.eax * 2;  // 002C1A61 lea eax, [eax+eax*2]
    W32(c.edi + c.eax * 4 + 0x4u, c.xmm[0].u[0]);  // 002C1A64 movss [edi+eax*4+0x04], xmm0
    c.eax = R32(c.edi);  // 002C1A6A mov eax, [edi]
    c.edx = c.eax + c.eax * 2;  // 002C1A6C lea edx, [eax+eax*2]
    W32(c.edi + c.edx * 4 + 0x8u, c.xmm[1].u[0]);  // 002C1A6F movss [edi+edx*4+0x08], xmm1
    c.eax = R32(c.edi);  // 002C1A75 mov eax, [edi]
    c.eax = c.eax + 1u;  // 002C1A77 inc eax
    c.eax = c.eax + c.eax * 2;  // 002C1A78 lea eax, [eax+eax*2]
    W32(c.edi + c.eax * 4, c.xmm[2].u[0]);  // 002C1A7B movss [edi+eax*4], xmm2
loc_002C1A80:
    W32(c.edi, R32(c.edi) + 1u);  // 002C1A80 inc [edi]
loc_002C1A82:
    c.eax = R32(c.ebp);  // 002C1A82 mov eax, [ebp]
    c.ebx = c.ebx + 1u;  // 002C1A85 inc ebx
    c.ecx = c.ecx + 0xCu;  // 002C1A86 add ecx, 0x0C
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x1Cu, c.ebx);  // 002C1A8B mov [esp+0x1C], ebx
    if (int32_t(ua) < int32_t(ub)) goto loc_002C18B0;  // 002C1A8F jl 0x002C18B0
loc_002C1A95:
    c.eax = R32(c.esp + 0x24u);  // 002C1A95 mov eax, [esp+0x24]
    if (int32_t(R32(c.esi)) <= int32_t(c.eax)) {  // 002C1A9B jnle 0x002C1AA1
        if (int32_t(R32(c.edi)) <= int32_t(c.eax)) goto loc_002C1AB0;  // 002C1A9F jle 0x002C1AB0
    }
    Push(c, 0x833E84u);  // 002C1AA1 push 0x833E84
    Push(c, 0x1u);  // 002C1AA6 push 0x01
    CallAt(c, 0x002938F0, 0x002C1AAD);  // 002C1AA8 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002C1AAD add esp, 0x08
loc_002C1AB0:
    if (int32_t(R32(c.esi)) <= int32_t(0x40u)) {  // 002C1AB3 jnle 0x002C1ABA
        if (int32_t(R32(c.edi)) <= int32_t(0x40u)) goto loc_002C1AC9;  // 002C1AB8 jle 0x002C1AC9
    }
    Push(c, 0x833E60u);  // 002C1ABA push 0x833E60
    Push(c, 0x1u);  // 002C1ABF push 0x01
    CallAt(c, 0x002938F0, 0x002C1AC6);  // 002C1AC1 call 0x002938F0
    c.esp = c.esp + 0x8u;  // 002C1AC6 add esp, 0x08
loc_002C1AC9:
    c.edi = Pop(c);  // 002C1AC9 pop edi
    c.esi = Pop(c);  // 002C1ACA pop esi
    c.ebp = Pop(c);  // 002C1ACB pop ebp
    c.ebx = Pop(c);  // 002C1ACC pop ebx
    c.esp = c.esp + 0x23Cu;  // 002C1ACD add esp, 0x23C
    return Ret(c);  // 002C1AD3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002C1690) { decomp::ClipWindingEpsilon(ctx); }
