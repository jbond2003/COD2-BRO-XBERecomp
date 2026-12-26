// game / bg_pmove, agent 2 round 54: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// PmoveSingle (002F1590): the player's move for one step: flags from the buttons, the time step, the view, then by the kind of move (noclip, fly, dead, ladder, walk, air) the movers called, with stance, aim down sight, weapon, footsteps and stamina; the true speed at the end
void PmoveSingle(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.edx = R32(0x95F4D0u);  // 002F1590 mov edx, [0x0095F4D0]
    c.eax = R32(0x929C2Cu);  // 002F1596 mov eax, [0x00929C2C]
    Push(c, c.ebx);  // 002F159B push ebx
    Push(c, c.ebp);  // 002F159C push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002F159D mov ebp, [esp+0x0C]
    W8(c.ebp + 0x120u, uint8_t(0x0u));  // 002F15A1 mov byte ptr [ebp+0x120], 0x00
    W8(c.ebp + 0x121u, uint8_t(0x0u));  // 002F15A8 mov byte ptr [ebp+0x121], 0x00
    c.ecx = R32(c.eax + 0x20u);  // 002F15AF mov ecx, [eax+0x20]
    c.edx = c.edx + 1u;  // 002F15B2 inc edx
    ua = c.ecx;
    Push(c, c.esi);  // 002F15B5 push esi
    Push(c, c.edi);  // 002F15B6 push edi
    W32(0x92EFF4u, c.ebp);  // 002F15B7 mov [0x0092EFF4], ebp
    W32(0x95F4D0u, c.edx);  // 002F15BD mov [0x0095F4D0], edx
    if (ua == 0) goto loc_002F15F6;  // 002F15C3 jz 0x002F15F6
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebp + 0x19u)))));  // 002F15C5 movsx ecx, byte ptr [ebp+0x19]
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002F15C9 cvtsi2ss xmm0, ecx
    if (c.xmm[0].f[0] > F(0x83EB24u)) {  // 002F15D4 jbe 0x002F15DD
        SetLow8(c.eax, uint32_t(R8(c.ebp + 0x9u)));  // 002F15D6 mov al, byte ptr [ebp+0x09]
        SetLow8(c.eax, (c.eax & 0xFF) | 0x20u);  // 002F15D9 or al, 0x20
        goto loc_002F15EF;  // 002F15DB jmp 0x002F15EF
    }
    LoadSS(c, 1, R32(0x83EB28u));  // 002F15DD movss xmm1, dword ptr [0x0083EB28]
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_002F15F2;  // 002F15E8 jbe 0x002F15F2
    SetLow8(c.eax, uint32_t(R8(c.ebp + 0x9u)));  // 002F15EA mov al, byte ptr [ebp+0x09]
    SetLow8(c.eax, (c.eax & 0xFF) | 0x10u);  // 002F15ED or al, 0x10
loc_002F15EF:
    W8(c.ebp + 0x9u, uint8_t((c.eax & 0xFF)));  // 002F15EF mov byte ptr [ebp+0x09], al
loc_002F15F2:
    W8(c.ebp + 0x19u, uint8_t(0x0u));  // 002F15F2 mov byte ptr [ebp+0x19], 0x00
loc_002F15F6:
    c.eax = R32(c.ebp);  // 002F15F6 mov eax, [ebp]
    c.ecx = R32(c.eax + 0x2Cu);  // 002F15F9 mov ecx, [eax+0x2C]
    if ((((c.ecx >> 8) & 0xFF) & 0x40u) == 0) {  // 002F15FF jnz 0x002F160D
        c.edx = R32(0x93FCD8u);  // 002F1601 mov edx, [0x0093FCD8]
        if (R32(c.edx + 0x20u) != 0x1u) goto loc_002F1626;  // 002F160B jnz 0x002F1626
    }
    SetLow8(c.ecx, uint32_t(R8(c.ebp + 0x9u)));  // 002F160D mov cl, byte ptr [ebp+0x09]
    SetLow8(c.ecx, (c.ecx & 0xFF) & 0xC2u);  // 002F1610 and cl, 0xC2
    W8(c.ebp + 0x8u, uint8_t(0x0u));  // 002F1613 mov byte ptr [ebp+0x08], 0x00
    W8(c.ebp + 0x9u, uint8_t((c.ecx & 0xFF)));  // 002F1617 mov byte ptr [ebp+0x09], cl
    W8(c.ebp + 0x18u, uint8_t(0x0u));  // 002F161A mov byte ptr [ebp+0x18], 0x00
    W8(c.ebp + 0x19u, uint8_t(0x0u));  // 002F161E mov byte ptr [ebp+0x19], 0x00
    W8(c.ebp + 0x1Au, uint8_t(0x0u));  // 002F1622 mov byte ptr [ebp+0x1A], 0x00
loc_002F1626:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFF7FFFu);  // 002F1626 and dword ptr [eax+0x2C], 0xFFFF7FFF
    c.eax = R32(c.ebp);  // 002F162D mov eax, [ebp]
    c.ecx = R32(c.eax + 0x24u);  // 002F1630 mov ecx, [eax+0x24]
    c.esi = 0x4u;  // 002F1633 mov esi, 0x04
    if (int32_t(c.ecx) >= int32_t(c.esi)) {  // 002F163A jl 0x002F1643
        W32(c.ebp + 0x5Cu, R32(c.ebp + 0x5Cu) & 0xFDFF3FFFu);  // 002F163C and dword ptr [ebp+0x5C], 0xFDFF3FFF
    }
    c.eax = R32(c.eax + 0x80u);  // 002F1643 mov eax, [eax+0x80]
    c.ecx = R32(0x95F4D8u);  // 002F1649 mov ecx, [0x0095F4D8]
    c.edx = R32(c.ecx + c.eax * 4);  // 002F164F mov edx, [ecx+eax*4]
    W32(0x960020u, c.edx);  // 002F1652 mov [0x00960020], edx
    c.eax = R32(c.ebp);  // 002F1658 mov eax, [ebp]
    c.ecx = R32(c.eax + 0x2Cu);  // 002F165B mov ecx, [eax+0x2C]
    if (((c.ecx & 0xFF) & 0x1u) == 0) goto loc_002F1708;  // 002F1661 jz 0x002F1708
    if (R32(c.edx + 0x94u) == 0x1u) goto loc_002F1708;  // 002F166E jz 0x002F1708
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0x18u)));  // 002F1674 mov dl, byte ptr [ebp+0x18]
    SetLow8(c.ebx, uint32_t(R8(c.ebp + 0x44u)));  // 002F1677 mov bl, byte ptr [ebp+0x44]
    if ((c.edx & 0xFF) != (c.ebx & 0xFF)) {  // 002F167C jz 0x002F16A0
        c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 002F167E movsx edx, dl
        W32(c.esp + 0x14u, c.edx);  // 002F1681 mov [esp+0x14], edx
        c.edx = uint32_t(int32_t(int8_t((c.ebx & 0xFF))));  // 002F1685 movsx edx, bl
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F1688 fild [esp+0x14]
        W32(c.esp + 0x14u, c.edx);  // 002F168C mov [esp+0x14], edx
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002F1690 fabs
        { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F1692 fild [esp+0x14]
        { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002F1696 fabs
        { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002F1698 fxch st1
        da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002F169A fcomip st0, st1
        { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002F169C fstp st0
        if (da > db) goto loc_002F16CC;  // 002F169E jnbe 0x002F16CC
    }
    SetLow8(c.edx, uint32_t(R8(c.ebp + 0x19u)));  // 002F16A0 mov dl, byte ptr [ebp+0x19]
    SetLow8(c.ebx, uint32_t(R8(c.ebp + 0x45u)));  // 002F16A3 mov bl, byte ptr [ebp+0x45]
    if ((c.edx & 0xFF) == (c.ebx & 0xFF)) goto loc_002F16EA;  // 002F16A8 jz 0x002F16EA
    c.edx = uint32_t(int32_t(int8_t((c.edx & 0xFF))));  // 002F16AA movsx edx, dl
    W32(c.esp + 0x14u, c.edx);  // 002F16AD mov [esp+0x14], edx
    c.edx = uint32_t(int32_t(int8_t((c.ebx & 0xFF))));  // 002F16B1 movsx edx, bl
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F16B4 fild [esp+0x14]
    W32(c.esp + 0x14u, c.edx);  // 002F16B8 mov [esp+0x14], edx
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002F16BC fabs
    { uint32_t ea = (uint32_t)(c.esp + 0x14u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002F16BE fild [esp+0x14]
    { ST(c, 0) = std::fabs(ST(c, 0)); }  // 002F16C2 fabs
    { double t = ST(c, 0); ST(c, 0) = ST(c, 1); ST(c, 1) = t; }  // 002F16C4 fxch st1
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002F16C6 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002F16C8 fstp st0
    if (!(da > db)) goto loc_002F16EA;  // 002F16CA jbe 0x002F16EA
loc_002F16CC:
    CallAt(c, 0x002B4CB0, 0x002F16D1);  // 002F16CC call 0x002B4CB0
    if (c.eax == 0) goto loc_002F1714;  // 002F16D3 jz 0x002F1714
    c.eax = R32(c.ebp);  // 002F16D5 mov eax, [ebp]
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFBFFu);  // 002F16D8 and dword ptr [eax+0x2C], 0xFFFFFBFF
    c.eax = R32(c.ebp);  // 002F16DF mov eax, [ebp]
    c.ecx = R32(c.eax + 0x2Cu);  // 002F16E2 mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFFDFu;  // 002F16E5 and ecx, 0xFFFFFFDF
    goto loc_002F1711;  // 002F16E8 jmp 0x002F1711
loc_002F16EA:
    if (((c.ecx & 0xFF) & 0x20u) != 0) goto loc_002F1714;  // 002F16ED jnz 0x002F1714
    c.ecx = R32(c.eax + 0x84u);  // 002F16EF mov ecx, [eax+0x84]
    if (c.ecx == 0) goto loc_002F1708;  // 002F16F7 jz 0x002F1708
    if (c.ecx == 0x1u) goto loc_002F1708;  // 002F16FC jz 0x002F1708
    if (c.ecx == 0x2u) goto loc_002F1708;  // 002F1701 jz 0x002F1708
    if (c.ecx != 0x5u) goto loc_002F1714;  // 002F1706 jnz 0x002F1714
loc_002F1708:
    c.ecx = R32(c.eax + 0x2Cu);  // 002F1708 mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFBFFu;  // 002F170B and ecx, 0xFFFFFBFF
loc_002F1711:
    W32(c.eax + 0x2Cu, c.ecx);  // 002F1711 mov [eax+0x2C], ecx
loc_002F1714:
    c.eax = R32(c.ebp);  // 002F1714 mov eax, [ebp]
    if ((R32(c.eax + 0x2Cu) & 0x10000u) != 0) {  // 002F171E jz 0x002F1725
        CallAt(c, 0x002B4C20, 0x002F1725);  // 002F1720 call 0x002B4C20
    }
    c.eax = R32(c.ebp);  // 002F1725 mov eax, [ebp]
    c.ecx = R32(c.eax + 0xA8u);  // 002F1728 mov ecx, [eax+0xA8]
    if (c.ecx == R32(c.eax + 0x424u)) {  // 002F1734 jnz 0x002F173D
        c.ecx = 0x2u;  // 002F1736 mov ecx, 0x02
        goto loc_002F174C;  // 002F173B jmp 0x002F174C
    }
    c.edi = R32(c.eax + 0x420u);  // 002F173D mov edi, [eax+0x420]
    c.edx = 0u;  // 002F1743 xor edx, edx
    SetLow8(c.edx, (c.ecx == c.edi) ? 1u : 0u);  // 002F1747 setz dl
    c.ecx = c.edx;  // 002F174A mov ecx, edx
loc_002F174C:
    SetLow8(c.ebx, uint32_t(R8(c.eax + 0x2Cu)));  // 002F174C mov bl, byte ptr [eax+0x2C]
    SetLow8(c.edx, 0x20u);  // 002F174F mov dl, 0x20
    ua = (c.edx & 0xFF); ub = (c.ebx & 0xFF);
    W32(c.esp + 0x14u, c.ecx);  // 002F1753 mov [esp+0x14], ecx
    if ((ua & ub) == 0) goto loc_002F1766;  // 002F1757 jz 0x002F1766
    if (c.ecx != 0x1u) goto loc_002F1766;  // 002F175C jnz 0x002F1766
    W8(c.ebp + 0x18u, uint8_t(0x0u));  // 002F175E mov byte ptr [ebp+0x18], 0x00
    W8(c.ebp + 0x19u, uint8_t(0x0u));  // 002F1762 mov byte ptr [ebp+0x19], 0x00
loc_002F1766:
    c.eax = R32(c.ebp);  // 002F1766 mov eax, [ebp]
    ua = uint32_t(R8(c.eax + 0x2Cu)); ub = (c.edx & 0xFF);
    c.ebx = R32(0x95F4D8u);  // 002F176C mov ebx, [0x0095F4D8]
    if ((ua & ub) == 0) goto loc_002F178E;  // 002F1772 jz 0x002F178E
    c.eax = R32(c.eax + 0x80u);  // 002F1774 mov eax, [eax+0x80]
    c.ecx = R32(c.ebx + c.eax * 4);  // 002F177A mov ecx, [ebx+eax*4]
    if (R32(c.ecx + 0x98u) != 0x3u) goto loc_002F178E;  // 002F1784 jnz 0x002F178E
    W8(c.ebp + 0x18u, uint8_t(0x0u));  // 002F1786 mov byte ptr [ebp+0x18], 0x00
    W8(c.ebp + 0x19u, uint8_t(0x0u));  // 002F178A mov byte ptr [ebp+0x19], 0x00
loc_002F178E:
    c.eax = R32(c.ebp);  // 002F178E mov eax, [ebp]
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) & 0xFFFFFDFFu);  // 002F1791 and dword ptr [eax+0xC0], 0xFFFFFDFF
    c.eax = R32(c.ebp);  // 002F179B mov eax, [ebp]
    c.edx = R32(c.eax + 0x2Cu);  // 002F179E mov edx, [eax+0x2C]
    if ((((c.edx >> 8) & 0xFF) & 0x8u) != 0) goto loc_002F17F2;  // 002F17A4 jnz 0x002F17F2
    c.ecx = R32(c.eax + 0x84u);  // 002F17A6 mov ecx, [eax+0x84]
    if (c.ecx != 0) {  // 002F17AE jz 0x002F17B5
        if (c.ecx != 0x3u) goto loc_002F17F2;  // 002F17B3 jnz 0x002F17F2
    }
    c.ecx = R32(c.eax + 0x80u);  // 002F17B5 mov ecx, [eax+0x80]
    c.ecx = R32(c.ebx + c.ecx * 4);  // 002F17BB mov ecx, [ebx+ecx*4]
    c.ecx = R32(c.ecx + 0x5A0u);  // 002F17BE mov ecx, [ecx+0x5A0]
    c.edi = R32(c.eax + c.ecx * 4 + 0x280u);  // 002F17C4 mov edi, [eax+ecx*4+0x280]
    if (c.edi == 0) {  // 002F17CD jnz 0x002F17DA
        c.ecx = R32(c.eax + 0xC0u);  // 002F17CF mov ecx, [eax+0xC0]
        if ((((c.ecx >> 8) & 0xFF) & 0x60u) == 0) goto loc_002F17F2;  // 002F17D8 jz 0x002F17F2
    }
    if ((c.edx & 0x10000u) != 0) goto loc_002F17F2;  // 002F17E0 jnz 0x002F17F2
    if ((uint32_t(R8(c.ebp + 0x8u)) & 0x1u) == 0) goto loc_002F17F2;  // 002F17E6 jz 0x002F17F2
    W32(c.eax + 0xC0u, R32(c.eax + 0xC0u) | 0x200u);  // 002F17E8 or dword ptr [eax+0xC0], 0x200
loc_002F17F2:
    c.eax = R32(c.ebp);  // 002F17F2 mov eax, [ebp]
    if (int32_t(R32(c.eax + 0x24u)) >= int32_t(c.esi)) goto loc_002F1807;  // 002F17F8 jnl 0x002F1807
    if ((uint32_t(R8(c.ebp + 0x8u)) & 0x1u) != 0) goto loc_002F1807;  // 002F17FE jnz 0x002F1807
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFF7FFu);  // 002F1800 and dword ptr [eax+0x2C], 0xFFFFF7FF
loc_002F1807:
    c.eax = 0u;  // 002F1807 xor eax, eax
    c.ecx = 0x2Cu;  // 002F1809 mov ecx, 0x2C
    c.edi = 0x95FF80u;  // 002F180E mov edi, 0x95FF80
    x86_rep_stos(c, kernel::g_base, 4);  // 002F1813 rep stosd
    c.edx = R32(c.ebp);  // 002F1815 mov edx, [ebp]
    c.eax = R32(c.ebp + 0x4u);  // 002F1818 mov eax, [ebp+0x04]
    c.edi = R32(c.edx + 0x20u);  // 002F181B mov edi, [edx+0x20]
    c.esi = c.ebp + 0x4u;  // 002F181E lea esi, [ebp+0x04]
    c.eax = c.eax - c.edi;  // 002F1821 sub eax, edi
    ua = c.eax; ub = 0x1u;
    W32(0x95FFA8u, c.eax);  // 002F1826 mov [0x0095FFA8], eax
    if (int32_t(ua) < int32_t(ub)) {  // 002F182B jnl 0x002F1839
        W32(0x95FFA8u, 0x1u);  // 002F182D mov dword ptr [0x0095FFA8], 0x01
        goto loc_002F184A;  // 002F1837 jmp 0x002F184A
    }
    if (int32_t(c.eax) <= int32_t(0xC8u)) goto loc_002F184A;  // 002F183E jle 0x002F184A
    W32(0x95FFA8u, 0xC8u);  // 002F1840 mov dword ptr [0x0095FFA8], 0xC8
loc_002F184A:
    c.eax = R32(c.ebp);  // 002F184A mov eax, [ebp]
    c.ecx = R32(c.esi);  // 002F184D mov ecx, [esi]
    W32(c.eax + 0x20u, c.ecx);  // 002F184F mov [eax+0x20], ecx
    c.edx = R32(c.ebp);  // 002F1852 mov edx, [ebp]
    LoadSS(c, 0, R32(c.edx));  // 002F1855 movss xmm0, dword ptr [edx]
    W32(0x960004u, c.xmm[0].u[0]);  // 002F1859 movss [0x00960004], xmm0
    c.eax = R32(c.ebp);  // 002F1861 mov eax, [ebp]
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 002F1864 movss xmm0, dword ptr [eax+0x04]
    W32(0x960008u, c.xmm[0].u[0]);  // 002F1869 movss [0x00960008], xmm0
    c.ecx = R32(c.ebp);  // 002F1871 mov ecx, [ebp]
    LoadSS(c, 0, R32(c.ecx + 0x8u));  // 002F1874 movss xmm0, dword ptr [ecx+0x08]
    W32(0x96000Cu, c.xmm[0].u[0]);  // 002F1879 movss [0x0096000C], xmm0
    c.edx = R32(c.ebp);  // 002F1881 mov edx, [ebp]
    LoadSS(c, 0, R32(c.edx + 0x10u));  // 002F1884 movss xmm0, dword ptr [edx+0x10]
    W32(0x960010u, c.xmm[0].u[0]);  // 002F1889 movss [0x00960010], xmm0
    c.eax = R32(c.ebp);  // 002F1891 mov eax, [ebp]
    LoadSS(c, 0, R32(c.eax + 0x14u));  // 002F1894 movss xmm0, dword ptr [eax+0x14]
    W32(0x960014u, c.xmm[0].u[0]);  // 002F1899 movss [0x00960014], xmm0
    c.ecx = R32(c.ebp);  // 002F18A1 mov ecx, [ebp]
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002F18A4 movss xmm0, dword ptr [ecx+0x18]
    W32(0x960018u, c.xmm[0].u[0]);  // 002F18A9 movss [0x00960018], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x95FFA8u)));  // 002F18B1 cvtsi2ss xmm0, [0x0095FFA8]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB4Cu));  // 002F18B9 mulss xmm0, [0x0083EB4C]
    W32(0x95FFA4u, c.xmm[0].u[0]);  // 002F18C1 movss [0x0095FFA4], xmm0
    c.edx = R32(c.ebp);  // 002F18C9 mov edx, [ebp]
    c.eax = R32(c.edx + 0x80u);  // 002F18CC mov eax, [edx+0x80]
    c.ecx = R32(c.ebx + c.eax * 4);  // 002F18D2 mov ecx, [ebx+eax*4]
    W32(0x960020u, c.ecx);  // 002F18D5 mov [0x00960020], ecx
    CallAt(c, 0x002BBA50, 0x002F18E0);  // 002F18DB call 0x002BBA50
    c.edx = R32(c.ebp + 0x138u);  // 002F18E0 mov edx, [ebp+0x138]
    Push(c, c.edx);  // 002F18E6 push edx
    c.eax = c.ebp + 0x30u;  // 002F18E7 lea eax, [ebp+0x30]
    Push(c, c.eax);  // 002F18EA push eax
    c.eax = R32(c.ebp);  // 002F18EB mov eax, [ebp]
    Push(c, c.esi);  // 002F18EE push esi
    CallAt(c, 0x002E5530, 0x002F18F4);  // 002F18EF call 0x002E5530
    c.ebx = R32(0x92EFF4u);  // 002F18F4 mov ebx, [0x0092EFF4]
    c.ecx = R32(c.ebx);  // 002F18FA mov ecx, [ebx]
    c.ecx = c.ecx + 0x9Cu;  // 002F18FC add ecx, 0x9C
    Push(c, 0x95FF80u);  // 002F1902 push 0x95FF80
    Push(c, c.ecx);  // 002F1907 push ecx
    c.esi = 0x95FF98u;  // 002F1908 mov esi, 0x95FF98
    c.edi = 0x95FF8Cu;  // 002F190D mov edi, 0x95FF8C
    CallAt(c, 0x002A2AF0, 0x002F1917);  // 002F1912 call 0x002A2AF0
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x1Au)));  // 002F1917 mov al, byte ptr [ebx+0x1A]
    c.esp = c.esp + 0x14u;  // 002F191A add esp, 0x14
    if (int8_t((c.eax & 0xFF)) < int8_t(0xAu)) {  // 002F191F jnl 0x002F1927
        c.eax = R32(c.ebx);  // 002F1921 mov eax, [ebx]
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFF7u);  // 002F1923 and dword ptr [eax+0x2C], 0xFFFFFFF7
    }
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x18u)));  // 002F1927 mov al, byte ptr [ebx+0x18]
    if (int8_t((c.eax & 0xFF)) < 0) {  // 002F192C jnl 0x002F1938
        c.eax = R32(c.ebx);  // 002F192E mov eax, [ebx]
        c.ecx = R32(c.eax + 0x2Cu);  // 002F1930 mov ecx, [eax+0x2C]
        c.ecx = c.ecx | 0x40u;  // 002F1933 or ecx, 0x40
        goto loc_002F194D;  // 002F1936 jmp 0x002F194D
    }
    if (int8_t(c.eax & 0xFF) > 0) goto loc_002F1945;  // 002F1938 jnle 0x002F1945
    if ((c.eax & 0xFF) != 0) goto loc_002F1950;  // 002F193C jnz 0x002F1950
    SetLow8(c.eax, uint32_t(R8(c.ebx + 0x19u)));  // 002F193E mov al, byte ptr [ebx+0x19]
    if ((c.eax & 0xFF) == 0) goto loc_002F1950;  // 002F1943 jz 0x002F1950
loc_002F1945:
    c.eax = R32(c.ebx);  // 002F1945 mov eax, [ebx]
    c.ecx = R32(c.eax + 0x2Cu);  // 002F1947 mov ecx, [eax+0x2C]
    c.ecx = c.ecx & 0xFFFFFFBFu;  // 002F194A and ecx, 0xFFFFFFBF
loc_002F194D:
    W32(c.eax + 0x2Cu, c.ecx);  // 002F194D mov [eax+0x2C], ecx
loc_002F1950:
    c.eax = R32(c.ebx);  // 002F1950 mov eax, [ebx]
    c.ecx = R32(c.eax + 0x24u);  // 002F1952 mov ecx, [eax+0x24]
    c.esi = 0x4u;  // 002F1955 mov esi, 0x04
    if (int32_t(c.ecx) >= int32_t(c.esi)) {  // 002F195C jl 0x002F196A
        W8(c.ebx + 0x18u, uint8_t(0x0u));  // 002F195E mov byte ptr [ebx+0x18], 0x00
        W8(c.ebx + 0x19u, uint8_t(0x0u));  // 002F1962 mov byte ptr [ebx+0x19], 0x00
        W8(c.ebx + 0x1Au, uint8_t(0x0u));  // 002F1966 mov byte ptr [ebx+0x1A], 0x00
    }
    if (R32(c.esp + 0x14u) != 0x1u) goto loc_002F1981;  // 002F196F jnz 0x002F1981
    c.ecx = R32(c.eax + 0x2Cu);  // 002F1971 mov ecx, [eax+0x2C]
    if ((((c.ecx >> 8) & 0xFF) & 0x4u) == 0) goto loc_002F1981;  // 002F1977 jz 0x002F1981
    W8(c.ebx + 0x18u, uint8_t(0x0u));  // 002F1979 mov byte ptr [ebx+0x18], 0x00
    W8(c.ebx + 0x19u, uint8_t(0x0u));  // 002F197D mov byte ptr [ebx+0x19], 0x00
loc_002F1981:
    c.ecx = R32(c.eax + 0x24u);  // 002F1981 mov ecx, [eax+0x24]
    c.ecx = c.ecx - 1u;  // 002F1984 dec ecx
    if (c.ecx > c.esi) goto loc_002F1A2A;  // 002F1987 jnbe 0x002F1A2A
    switch (R32(c.ecx * 4 + 0x2F1C60u)) {  // 002F198D jmp [ecx*4+0x2F1C60]
    case 0x2F19E1u: goto loc_002F19E1;
    case 0x2F1994u: goto loc_002F1994;
    case 0x2F19AEu: goto loc_002F19AE;
    case 0x2F1A2Au: goto loc_002F1A2A;
    default: return Jump(c, R32(c.ecx * 4 + 0x2F1C60u));
    }
loc_002F1994:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFEFu);  // 002F1994 and dword ptr [eax+0x2C], 0xFFFFFFEF
    CallAt(c, 0x002E27D0, 0x002F199D);  // 002F1998 call 0x002E27D0
    CallAt(c, 0x002AD520, 0x002F19A2);  // 002F199D call 0x002AD520
    CallAt(c, 0x002AD430, 0x002F19A7);  // 002F19A2 call 0x002AD430
    CallAt(c, 0x002C84E0, 0x002F19AC);  // 002F19A7 call 0x002C84E0
    goto loc_002F19C6;  // 002F19AC jmp 0x002F19C6
loc_002F19AE:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFEFu);  // 002F19AE and dword ptr [eax+0x2C], 0xFFFFFFEF
    CallAt(c, 0x002E27D0, 0x002F19B7);  // 002F19B2 call 0x002E27D0
    CallAt(c, 0x002AD520, 0x002F19BC);  // 002F19B7 call 0x002AD520
    CallAt(c, 0x002AD430, 0x002F19C1);  // 002F19BC call 0x002AD430
    CallAt(c, 0x002C8110, 0x002F19C6);  // 002F19C1 call 0x002C8110
loc_002F19C6:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 002F19C6 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) {  // 002F19CC jnz 0x002F19D3
        CallAt(c, 0x002F1220, 0x002F19D3);  // 002F19CE call 0x002F1220
    }
    CallAt(c, 0x002AD5A0, 0x002F19D8);  // 002F19D3 call 0x002AD5A0
    c.edi = Pop(c);  // 002F19D8 pop edi
    c.esi = Pop(c);  // 002F19D9 pop esi
    c.ebp = Pop(c);  // 002F19DA pop ebp
    c.ebx = Pop(c);  // 002F19DB pop ebx
    return Jump(c, 0x002C2B40);  // 002F19DC jmp 0x002C2B40
loc_002F19E1:
    W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFEFu);  // 002F19E1 and dword ptr [eax+0x2C], 0xFFFFFFEF
    c.edx = R32(c.ebx);  // 002F19E5 mov edx, [ebx]
    c.eax = 0u;  // 002F19E7 xor eax, eax
    W32(c.edx + 0x60u, c.eax);  // 002F19E9 mov [edx+0x60], eax
    W32(0x95FFB0u, c.eax);  // 002F19EC mov [0x0095FFB0], eax
    W32(0x95FFACu, c.eax);  // 002F19F1 mov [0x0095FFAC], eax
    CallAt(c, 0x002E27D0, 0x002F19FB);  // 002F19F6 call 0x002E27D0
    CallAt(c, 0x002AD520, 0x002F1A00);  // 002F19FB call 0x002AD520
    CallAt(c, 0x002AD430, 0x002F1A05);  // 002F1A00 call 0x002AD430
    CallAt(c, 0x002EF090, 0x002F1A0A);  // 002F1A05 call 0x002EF090
    CallAt(c, 0x002AD5A0, 0x002F1A0F);  // 002F1A0A call 0x002AD5A0
    CallAt(c, 0x002C2B40, 0x002F1A14);  // 002F1A0F call 0x002C2B40
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 002F1A14 mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) {  // 002F1A1A jnz 0x002F1A21
        CallAt(c, 0x002F1220, 0x002F1A21);  // 002F1A1C call 0x002F1220
    }
    c.edi = Pop(c);  // 002F1A21 pop edi
    c.esi = Pop(c);  // 002F1A22 pop esi
    c.ebp = Pop(c);  // 002F1A23 pop ebp
    c.ebx = Pop(c);  // 002F1A24 pop ebx
    return Jump(c, 0x002ECC80);  // 002F1A25 jmp 0x002ECC80
loc_002F1A2A:
    if ((R32(c.eax + 0xC0u) & 0x106000u) != 0) {  // 002F1A34 jz 0x002F1AAF
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFFFFEFu);  // 002F1A36 and dword ptr [eax+0x2C], 0xFFFFFFEF
        c.eax = R32(c.ebx);  // 002F1A3A mov eax, [ebx]
        c.esi = 0u;  // 002F1A3C xor esi, esi
        W32(c.eax + 0x60u, c.esi);  // 002F1A3E mov [eax+0x60], esi
        W32(0x95FFB0u, c.esi);  // 002F1A41 mov [0x0095FFB0], esi
        W32(0x95FFACu, c.esi);  // 002F1A47 mov [0x0095FFAC], esi
        CallAt(c, 0x002E27D0, 0x002F1A52);  // 002F1A4D call 0x002E27D0
        CallAt(c, 0x002AD520, 0x002F1A57);  // 002F1A52 call 0x002AD520
        CallAt(c, 0x002AD430, 0x002F1A5C);  // 002F1A57 call 0x002AD430
        CallAt(c, 0x002EF090, 0x002F1A61);  // 002F1A5C call 0x002EF090
        c.edx = R32(0x92EFF4u);  // 002F1A61 mov edx, [0x0092EFF4]
        c.eax = R32(c.edx);  // 002F1A67 mov eax, [edx]
        c.ecx = R32(c.eax + 0x30u);  // 002F1A69 mov ecx, [eax+0x30]
        if (c.ecx != c.esi) {  // 002F1A6E jz 0x002F1A9C
            c.edi = R32(0x95FFA8u);  // 002F1A70 mov edi, [0x0095FFA8]
            if (int32_t(c.edi) >= int32_t(c.ecx)) {  // 002F1A78 jl 0x002F1A99
                W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFBDCFFu);  // 002F1A7A and dword ptr [eax+0x2C], 0xFFFBDCFF
                c.ecx = R32(c.edx);  // 002F1A81 mov ecx, [edx]
                W32(c.ecx + 0x30u, c.esi);  // 002F1A83 mov [ecx+0x30], esi
                CallAt(c, 0x002C2B40, 0x002F1A8B);  // 002F1A86 call 0x002C2B40
                CallAt(c, 0x002AC840, 0x002F1A90);  // 002F1A8B call 0x002AC840
                c.edi = Pop(c);  // 002F1A90 pop edi
                c.esi = Pop(c);  // 002F1A91 pop esi
                c.ebp = Pop(c);  // 002F1A92 pop ebp
                c.ebx = Pop(c);  // 002F1A93 pop ebx
                return Jump(c, 0x002ECC80);  // 002F1A94 jmp 0x002ECC80
            }
            W32(c.eax + 0x30u, R32(c.eax + 0x30u) - c.edi);  // 002F1A99 sub [eax+0x30], edi
        }
        CallAt(c, 0x002C2B40, 0x002F1AA1);  // 002F1A9C call 0x002C2B40
        CallAt(c, 0x002AC840, 0x002F1AA6);  // 002F1AA1 call 0x002AC840
        c.edi = Pop(c);  // 002F1AA6 pop edi
        c.esi = Pop(c);  // 002F1AA7 pop esi
        c.ebp = Pop(c);  // 002F1AA8 pop ebp
        c.ebx = Pop(c);  // 002F1AA9 pop ebx
        return Jump(c, 0x002ECC80);  // 002F1AAA jmp 0x002ECC80
    }
    c.edx = uint32_t(R8(c.ebp + 0x121u));  // 002F1AAF movzx edx, byte ptr [ebp+0x121]
    W32(0x96001Cu, c.edx);  // 002F1AB6 mov [0x0096001C], edx
    CallAt(c, 0x002EF090, 0x002F1AC1);  // 002F1ABC call 0x002EF090
    CallAt(c, 0x002EBEF0, 0x002F1AC6);  // 002F1AC1 call 0x002EBEF0
    CallAt(c, 0x002E27D0, 0x002F1ACB);  // 002F1AC6 call 0x002E27D0
    CallAt(c, 0x002AD520, 0x002F1AD0);  // 002F1ACB call 0x002AD520
    CallAt(c, 0x002AD430, 0x002F1AD5);  // 002F1AD0 call 0x002AD430
    CallAt(c, 0x002E2AC0, 0x002F1ADA);  // 002F1AD5 call 0x002E2AC0
    c.eax = R32(0x92EFF4u);  // 002F1ADA mov eax, [0x0092EFF4]
    c.ecx = R32(c.eax);  // 002F1ADF mov ecx, [eax]
    if (R32(c.ecx + 0x24u) == c.esi) {  // 002F1AE4 jnz 0x002F1AEB
        CallAt(c, 0x002CDFF0, 0x002F1AEB);  // 002F1AE6 call 0x002CDFF0
    }
    CallAt(c, 0x002EB610, 0x002F1AF0);  // 002F1AEB call 0x002EB610
    c.esi = R32(0x92EFF4u);  // 002F1AF0 mov esi, [0x0092EFF4]
    c.eax = R32(c.esi);  // 002F1AF6 mov eax, [esi]
    c.ecx = R32(c.eax + 0x30u);  // 002F1AF8 mov ecx, [eax+0x30]
    if (c.ecx == 0) goto loc_002F1B1E;  // 002F1AFD jz 0x002F1B1E
    c.edx = R32(0x95FFA8u);  // 002F1AFF mov edx, [0x0095FFA8]
    if (int32_t(c.edx) >= int32_t(c.ecx)) {  // 002F1B07 jl 0x002F1B1B
        W32(c.eax + 0x2Cu, R32(c.eax + 0x2Cu) & 0xFFFBDCFFu);  // 002F1B09 and dword ptr [eax+0x2C], 0xFFFBDCFF
        c.edx = R32(c.esi);  // 002F1B10 mov edx, [esi]
        W32(c.edx + 0x30u, 0x0u);  // 002F1B12 mov dword ptr [edx+0x30], 0x00
        goto loc_002F1B1E;  // 002F1B19 jmp 0x002F1B1E
    }
    W32(c.eax + 0x30u, R32(c.eax + 0x30u) - c.edx);  // 002F1B1B sub [eax+0x30], edx
loc_002F1B1E:
    CallAt(c, 0x002C2B40, 0x002F1B23);  // 002F1B1E call 0x002C2B40
    c.eax = R32(c.esi);  // 002F1B23 mov eax, [esi]
    if ((uint32_t(R8(c.eax + 0x2Cu)) & 0x10u) != 0) {  // 002F1B29 jz 0x002F1B32
        CallAt(c, 0x002EEA00, 0x002F1B30);  // 002F1B2B call 0x002EEA00
        goto loc_002F1B50;  // 002F1B30 jmp 0x002F1B50
    }
    c.eax = R32(0x95FFACu);  // 002F1B32 mov eax, [0x0095FFAC]
    if (c.eax != 0) {  // 002F1B39 jz 0x002F1B42
        CallAt(c, 0x002EFBE0, 0x002F1B40);  // 002F1B3B call 0x002EFBE0
        goto loc_002F1B50;  // 002F1B40 jmp 0x002F1B50
    }
    SetLow8(c.eax, uint32_t(R8(0x8FEF48u)));  // 002F1B42 mov al, byte ptr [0x008FEF48]
    if ((c.eax & 0xFF) == 0) goto loc_002F1B50;  // 002F1B49 jz 0x002F1B50
    CallAt(c, 0x002ED650, 0x002F1B50);  // 002F1B4B call 0x002ED650
loc_002F1B50:
    CallAt(c, 0x002EBEF0, 0x002F1B55);  // 002F1B50 call 0x002EBEF0
    CallAt(c, 0x002ECC80, 0x002F1B5A);  // 002F1B55 call 0x002ECC80
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 002F1B5A mov al, byte ptr [esp+0x18]
    if ((c.eax & 0xFF) == 0) {  // 002F1B60 jnz 0x002F1B6C
        CallAt(c, 0x002F1220, 0x002F1B67);  // 002F1B62 call 0x002F1220
        CallAt(c, 0x002EBAF0, 0x002F1B6C);  // 002F1B67 call 0x002EBAF0
    }
    CallAt(c, 0x002BC8E0, 0x002F1B71);  // 002F1B6C call 0x002BC8E0
    c.ecx = R32(0x92EFF4u);  // 002F1B71 mov ecx, [0x0092EFF4]
    c.eax = R32(c.ecx);  // 002F1B77 mov eax, [ecx]
    LoadSS(c, 5, R32(c.eax + 0x10u));  // 002F1B79 movss xmm5, dword ptr [eax+0x10]
    LoadSS(c, 1, R32(c.eax + 0x4u));  // 002F1B7E movss xmm1, dword ptr [eax+0x04]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x960008u);  // 002F1B83 subss xmm1, [0x00960008]
    LoadSS(c, 2, R32(c.eax + 0x8u));  // 002F1B8B movss xmm2, dword ptr [eax+0x08]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x96000Cu);  // 002F1B90 subss xmm2, [0x0096000C]
    LoadSS(c, 0, R32(c.eax));  // 002F1B98 movss xmm0, dword ptr [eax]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x960004u);  // 002F1B9C subss xmm0, [0x00960004]
    LoadSS(c, 4, R32(c.eax + 0x14u));  // 002F1BA4 movss xmm4, dword ptr [eax+0x14]
    LoadSS(c, 3, R32(c.eax + 0x18u));  // 002F1BA9 movss xmm3, dword ptr [eax+0x18]
    W32(c.esp + 0x14u, c.xmm[5].u[0]);  // 002F1BAE movss [esp+0x14], xmm5
    c.xmm[6] = c.xmm[2];  // 002F1BB4 movaps xmm6, xmm2
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[2].f[0]);  // 002F1BB7 mulss xmm6, xmm2
    c.xmm[5] = c.xmm[1];  // 002F1BBB movaps xmm5, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 002F1BBE mulss xmm5, xmm1
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 002F1BC2 addss xmm6, xmm5
    c.xmm[5] = c.xmm[0];  // 002F1BC6 movaps xmm5, xmm0
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[0].f[0]);  // 002F1BC9 mulss xmm5, xmm0
    c.xmm[6].f[0] = AddSS(c.xmm[6].f[0], c.xmm[5].f[0]);  // 002F1BCD addss xmm6, xmm5
    LoadSS(c, 5, R32(0x95FFA4u));  // 002F1BD1 movss xmm5, dword ptr [0x0095FFA4]
    c.xmm[7] = c.xmm[5];  // 002F1BD9 movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002F1BDC mulss xmm7, xmm5
    LoadSS(c, 5, R32(c.esp + 0x14u));  // 002F1BE0 movss xmm5, dword ptr [esp+0x14]
    c.xmm[6].f[0] = c.xmm[6].f[0] / c.xmm[7].f[0];  // 002F1BE6 divss xmm6, xmm7
    c.xmm[7] = c.xmm[5];  // 002F1BEA movaps xmm7, xmm5
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002F1BED mulss xmm7, xmm5
    c.xmm[5] = c.xmm[4];  // 002F1BF1 movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[4].f[0]);  // 002F1BF4 mulss xmm5, xmm4
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[5].f[0]);  // 002F1BF8 addss xmm7, xmm5
    c.xmm[4] = c.xmm[3];  // 002F1BFC movaps xmm4, xmm3
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002F1BFF mulss xmm4, xmm3
    c.xmm[7].f[0] = AddSS(c.xmm[7].f[0], c.xmm[4].f[0]);  // 002F1C03 addss xmm7, xmm4
    c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], F(0x83EC24u));  // 002F1C07 mulss xmm7, [0x0083EC24]
    if (c.xmm[7].f[0] > c.xmm[6].f[0]) {  // 002F1C12 jbe 0x002F1C59
        LoadSS(c, 3, R32(0x83EB20u));  // 002F1C14 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[4] = c.xmm[3];  // 002F1C1C movaps xmm4, xmm3
        c.xmm[4].f[0] = c.xmm[4].f[0] / F(0x95FFA4u);  // 002F1C1F divss xmm4, [0x0095FFA4]
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002F1C27 mulss xmm4, xmm0
        W32(c.eax + 0x10u, c.xmm[4].u[0]);  // 002F1C2B movss [eax+0x10], xmm4
        c.edx = R32(c.ecx);  // 002F1C30 mov edx, [ecx]
        c.xmm[0] = c.xmm[3];  // 002F1C32 movaps xmm0, xmm3
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x95FFA4u);  // 002F1C35 divss xmm0, [0x0095FFA4]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002F1C3D mulss xmm0, xmm1
        W32(c.edx + 0x14u, c.xmm[0].u[0]);  // 002F1C41 movss [edx+0x14], xmm0
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(0x95FFA4u);  // 002F1C46 divss xmm3, [0x0095FFA4]
        c.eax = R32(c.ecx);  // 002F1C4E mov eax, [ecx]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002F1C50 mulss xmm3, xmm2
        W32(c.eax + 0x18u, c.xmm[3].u[0]);  // 002F1C54 movss [eax+0x18], xmm3
    }
    c.edi = Pop(c);  // 002F1C59 pop edi
    c.esi = Pop(c);  // 002F1C5A pop esi
    c.ebp = Pop(c);  // 002F1C5B pop ebp
    c.ebx = Pop(c);  // 002F1C5C pop ebx
    return Ret(c);  // 002F1C5D ret
}

// PM_WalkMove (002EFBE0): the player's walk on the ground: slow down after a jump, the jump itself, friction, the wish direction laid on the ground's plane, acceleration (by stance and slick ground), the speed kept along the slope, the slide move
void PM_WalkMove(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    double da = 0, db = 0;
    Push(c, c.ebp);  // 002EFBE0 push ebp
    c.ebp = c.esp;  // 002EFBE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002EFBE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x64u;  // 002EFBE6 sub esp, 0x64
    Push(c, c.ebx);  // 002EFBE9 push ebx
    c.ebx = R32(0x92EFF4u);  // 002EFBEA mov ebx, [0x0092EFF4]
    c.eax = R32(c.ebx);  // 002EFBF0 mov eax, [ebx]
    c.ecx = R32(c.eax + 0x2Cu);  // 002EFBF2 mov ecx, [eax+0x2C]
    ua = ((c.ecx >> 8) & 0xFF); ub = 0x20u;
    Push(c, c.esi);  // 002EFBF8 push esi
    Push(c, c.edi);  // 002EFBF9 push edi
    if ((ua & ub) == 0) goto loc_002EFC92;  // 002EFBFA jz 0x002EFC92
    c.ecx = R32(c.eax + 0x30u);  // 002EFC00 mov ecx, [eax+0x30]
    if (int32_t(c.ecx) > int32_t(0x708u)) {  // 002EFC09 jle 0x002EFC2B
        c.ecx = R32(c.eax + 0x2Cu);  // 002EFC0B mov ecx, [eax+0x2C]
        c.xmm[0] = X86Xmm{};  // 002EFC0E xorps xmm0, xmm0
        c.ecx = c.ecx & 0xFFFFDFFFu;  // 002EFC11 and ecx, 0xFFFFDFFF
        W32(c.eax + 0x2Cu, c.ecx);  // 002EFC17 mov [eax+0x2C], ecx
        c.eax = R32(c.ebx);  // 002EFC1A mov eax, [ebx]
        W32(c.eax + 0x74u, c.xmm[0].u[0]);  // 002EFC1C movss [eax+0x74], xmm0
        LoadSS(c, 0, R32(0x83F08Cu));  // 002EFC21 movss xmm0, dword ptr [0x0083F08C]
        goto loc_002EFC62;  // 002EFC29 jmp 0x002EFC62
    }
    if (c.ecx != 0) goto loc_002EFC92;  // 002EFC2D jnz 0x002EFC92
    LoadSS(c, 0, R32(c.eax + 0x74u));  // 002EFC2F movss xmm0, dword ptr [eax+0x74]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB00u));  // 002EFC34 addss xmm0, [0x0083EB00]
    if (c.xmm[0].f[0] > F(c.eax + 0x8u)) {  // 002EFC40 jbe 0x002EFC53
        LoadSS(c, 0, R32(0x83F08Cu));  // 002EFC42 movss xmm0, dword ptr [0x0083F08C]
        W32(c.eax + 0x30u, 0x708u);  // 002EFC4A mov dword ptr [eax+0x30], 0x708
        goto loc_002EFC62;  // 002EFC51 jmp 0x002EFC62
    }
    LoadSS(c, 0, R32(0x83EB24u));  // 002EFC53 movss xmm0, dword ptr [0x0083EB24]
    W32(c.eax + 0x30u, 0x4B0u);  // 002EFC5B mov dword ptr [eax+0x30], 0x4B0
loc_002EFC62:
    c.eax = R32(c.ebx);  // 002EFC62 mov eax, [ebx]
    LoadSS(c, 1, R32(c.eax + 0x10u));  // 002EFC64 movss xmm1, dword ptr [eax+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EFC69 mulss xmm1, xmm0
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002EFC6D movss [eax+0x10], xmm1
    c.eax = R32(c.ebx);  // 002EFC72 mov eax, [ebx]
    LoadSS(c, 1, R32(c.eax + 0x14u));  // 002EFC74 movss xmm1, dword ptr [eax+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EFC79 mulss xmm1, xmm0
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002EFC7D movss [eax+0x14], xmm1
    c.eax = R32(c.ebx);  // 002EFC82 mov eax, [ebx]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002EFC84 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EFC89 mulss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002EFC8D movss [eax+0x18], xmm1
loc_002EFC92:
    CallAt(c, 0x002C2C80, 0x002EFC97);  // 002EFC92 call 0x002C2C80
    if (c.eax != 0) {  // 002EFC99 jz 0x002EFCB4
        CallAt(c, 0x002ED650, 0x002EFCA0);  // 002EFC9B call 0x002ED650
        c.eax = R32(0x92EFF4u);  // 002EFCA0 mov eax, [0x0092EFF4]
        c.ecx = R32(c.eax);  // 002EFCA5 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 002EFCA7 mov edx, [eax+0x04]
        W32(c.ecx + 0x70u, c.edx);  // 002EFCAA mov [ecx+0x70], edx
        c.edi = Pop(c);  // 002EFCAD pop edi
        c.esi = Pop(c);  // 002EFCAE pop esi
        c.ebx = Pop(c);  // 002EFCAF pop ebx
        c.esp = c.ebp;  // 002EFCB0 mov esp, ebp
        c.ebp = Pop(c);  // 002EFCB2 pop ebp
        return Ret(c);  // 002EFCB3 ret
    }
    CallAt(c, 0x002C2F60, 0x002EFCB9);  // 002EFCB4 call 0x002C2F60
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x18u)))));  // 002EFCB9 movsx eax, byte ptr [ebx+0x18]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ebx + 0x19u)))));  // 002EFCBD movsx ecx, byte ptr [ebx+0x19]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 002EFCC1 cvtsi2ss xmm0, eax
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EFCC5 movss [esp+0x18], xmm0
    c.xmm[0].f[0] = float(int32_t(c.ecx));  // 002EFCCB cvtsi2ss xmm0, ecx
    c.edx = c.esp + 0x44u;  // 002EFCCF lea edx, [esp+0x44]
    c.esi = c.ebx + 0x4u;  // 002EFCD3 lea esi, [ebx+0x04]
    c.ecx = 0xBu;  // 002EFCD6 mov ecx, 0x0B
    c.edi = c.esp + 0x44u;  // 002EFCDB lea edi, [esp+0x44]
    Push(c, c.edx);  // 002EFCDF push edx
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002EFCE0 movss [esp+0x18], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002EFCE6 rep movsd
    CallAt(c, 0x002B60A0, 0x002EFCED);  // 002EFCE8 call 0x002B60A0
    c.xmm[1] = X86Xmm{};  // 002EFCED xorps xmm1, xmm1
    LoadSS(c, 7, R32(0x95FFD4u));  // 002EFCF0 movss xmm7, dword ptr [0x0095FFD4]
    LoadSS(c, 6, R32(0x95FFD8u));  // 002EFCF8 movss xmm6, dword ptr [0x0095FFD8]
    LoadSS(c, 5, R32(0x95FFD0u));  // 002EFD00 movss xmm5, dword ptr [0x0095FFD0]
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 002EFD08 movss [esp+0x3C], xmm1
    LoadSS(c, 1, R32(0x95FF84u));  // 002EFD0E movss xmm1, dword ptr [0x0095FF84]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002EFD16 movss [esp+0x20], xmm0
    LoadSS(c, 0, R32(0x95FF80u));  // 002EFD1C movss xmm0, dword ptr [0x0095FF80]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002EFD24 movss [esp+0x38], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002EFD2A movss [esp+0x40], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002EFD30 movss [esp+0x34], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EFD36 movaps xmm0, [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002EFD3B movaps [esp+0x34], xmm0
    LoadSS(c, 2, R32(c.esp + 0x38u));  // 002EFD40 movss xmm2, dword ptr [esp+0x38]
    LoadSS(c, 3, R32(c.esp + 0x3Cu));  // 002EFD46 movss xmm3, dword ptr [esp+0x3C]
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 002EFD4C movss xmm4, dword ptr [esp+0x34]
    c.xmm[0] = c.xmm[7];  // 002EFD52 movaps xmm0, xmm7
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002EFD55 mulss xmm0, xmm2
    c.xmm[1] = c.xmm[6];  // 002EFD59 movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002EFD5C mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EFD60 addss xmm0, xmm1
    c.xmm[1] = c.xmm[5];  // 002EFD64 movaps xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002EFD67 mulss xmm1, xmm4
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EFD6B addss xmm0, xmm1
    c.xmm[1] = X86Xmm{};  // 002EFD6F xorps xmm1, xmm1
    c.esp = c.esp + 0x4u;  // 002EFD72 add esp, 0x04
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002EFD78 jbe 0x002EFD84
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EFD7A mulss xmm0, [0x0083F1BC]
        goto loc_002EFD8C;  // 002EFD82 jmp 0x002EFD8C
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83F1BCu);  // 002EFD84 divss xmm0, [0x0083F1BC]
loc_002EFD8C:
    c.xmm[1] = c.xmm[5];  // 002EFD8C movaps xmm1, xmm5
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EFD8F mulss xmm1, xmm0
    c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[1].f[0];  // 002EFD93 subss xmm4, xmm1
    c.xmm[1] = c.xmm[7];  // 002EFD97 movaps xmm1, xmm7
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EFD9A mulss xmm1, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002EFD9E subss xmm2, xmm1
    c.xmm[1] = c.xmm[6];  // 002EFDA2 movaps xmm1, xmm6
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002EFDA5 mulss xmm1, xmm0
    LoadSS(c, 0, R32(0x95FF8Cu));  // 002EFDA9 movss xmm0, dword ptr [0x0095FF8C]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[1].f[0];  // 002EFDB1 subss xmm3, xmm1
    c.xmm[1] = X86Xmm{};  // 002EFDB5 xorps xmm1, xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002EFDB8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002EFDBE movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x95FF90u));  // 002EFDC4 movss xmm1, dword ptr [0x0095FF90]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002EFDCC movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002EFDD2 movss [esp+0x34], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002EFDD8 movaps xmm0, [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002EFDDD movaps [esp+0x30], xmm0
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 002EFDE2 movss xmm1, dword ptr [esp+0x38]
    W32(0x95FF88u, c.xmm[3].u[0]);  // 002EFDE8 movss [0x0095FF88], xmm3
    W32(0x95FF84u, c.xmm[2].u[0]);  // 002EFDF0 movss [0x0095FF84], xmm2
    LoadSS(c, 2, R32(c.esp + 0x34u));  // 002EFDF8 movss xmm2, dword ptr [esp+0x34]
    W32(0x95FF80u, c.xmm[4].u[0]);  // 002EFDFE movss [0x0095FF80], xmm4
    c.xmm[0] = c.xmm[6];  // 002EFE06 movaps xmm0, xmm6
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002EFE09 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[7];  // 002EFE0D movaps xmm3, xmm7
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002EFE10 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002EFE14 addss xmm0, xmm3
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 002EFE18 movss xmm3, dword ptr [esp+0x30]
    c.xmm[4] = c.xmm[5];  // 002EFE1E movaps xmm4, xmm5
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 002EFE21 mulss xmm4, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002EFE25 addss xmm0, xmm4
    c.xmm[4] = X86Xmm{};  // 002EFE29 xorps xmm4, xmm4
    if (c.xmm[4].f[0] > c.xmm[0].f[0]) {  // 002EFE2F jbe 0x002EFE3B
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002EFE31 mulss xmm0, [0x0083F1BC]
        goto loc_002EFE43;  // 002EFE39 jmp 0x002EFE43
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83F1BCu);  // 002EFE3B divss xmm0, [0x0083F1BC]
loc_002EFE43:
    x87_push(c, double(F(0x95FF84u)));  // 002EFE43 fld [0x0095FF84]
    c.xmm[4] = c.xmm[5];  // 002EFE49 movaps xmm4, xmm5
    { uint32_t ea = (uint32_t)(0x95FF84u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EFE4C fmul [0x0095FF84]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EFE52 mulss xmm4, xmm0
    x87_push(c, double(F(0x95FF80u)));  // 002EFE56 fld [0x0095FF80]
    c.xmm[3].f[0] = c.xmm[3].f[0] - c.xmm[4].f[0];  // 002EFE5C subss xmm3, xmm4
    { uint32_t ea = (uint32_t)(0x95FF80u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EFE60 fmul [0x0095FF80]
    c.xmm[4] = c.xmm[7];  // 002EFE66 movaps xmm4, xmm7
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EFE69 mulss xmm4, xmm0
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[4].f[0];  // 002EFE6D subss xmm2, xmm4
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EFE71 faddp st1, st0
    c.xmm[4] = c.xmm[6];  // 002EFE73 movaps xmm4, xmm6
    x87_push(c, double(F(0x95FF88u)));  // 002EFE76 fld [0x0095FF88]
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[0].f[0]);  // 002EFE7C mulss xmm4, xmm0
    { uint32_t ea = (uint32_t)(0x95FF88u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EFE80 fmul [0x0095FF88]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[4].f[0];  // 002EFE86 subss xmm1, xmm4
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 002EFE8A movss [esp+0x30], xmm3
    W32(c.esp + 0x34u, c.xmm[2].u[0]);  // 002EFE90 movss [esp+0x34], xmm2
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EFE96 faddp st1, st0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002EFE98 movss [esp+0x38], xmm1
    W32(0x95FF8Cu, c.xmm[3].u[0]);  // 002EFE9E movss [0x0095FF8C], xmm3
    W32(0x95FF90u, c.xmm[2].u[0]);  // 002EFEA6 movss [0x0095FF90], xmm2
    FstpF(c, c.esp + 0x10u);  // 002EFEAE fstp [esp+0x10]
    W32(0x95FF94u, c.xmm[1].u[0]);  // 002EFEB2 movss [0x0095FF94], xmm1
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EFEBA fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002EFEC3);  // 002EFEBE call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002EFEC3 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EFEC7 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002EFECB fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002EFECF fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EFED5 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EFED9 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EFEDB fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002EFEDD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EFEE1 jnp 0x002EFF27
        LoadSS(c, 0, R32(0x83EB20u));  // 002EFEE3 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[0].f[0] = c.xmm[0].f[0] / F(c.esp + 0x10u);  // 002EFEEB divss xmm0, [esp+0x10]
        c.xmm[1] = c.xmm[0];  // 002EFEF1 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95FF80u));  // 002EFEF4 mulss xmm1, [0x0095FF80]
        W32(0x95FF80u, c.xmm[1].u[0]);  // 002EFEFC movss [0x0095FF80], xmm1
        c.xmm[1] = c.xmm[0];  // 002EFF04 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95FF84u));  // 002EFF07 mulss xmm1, [0x0095FF84]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FF88u));  // 002EFF0F mulss xmm0, [0x0095FF88]
        W32(0x95FF84u, c.xmm[1].u[0]);  // 002EFF17 movss [0x0095FF84], xmm1
        W32(0x95FF88u, c.xmm[0].u[0]);  // 002EFF1F movss [0x0095FF88], xmm0
    }
    x87_push(c, double(F(c.esp + 0x38u)));  // 002EFF27 fld [esp+0x38]
    { uint32_t ea = (uint32_t)(c.esp + 0x38u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EFF2B fmul [esp+0x38]
    x87_push(c, double(F(c.esp + 0x34u)));  // 002EFF2F fld [esp+0x34]
    { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EFF33 fmul [esp+0x34]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EFF37 faddp st1, st0
    x87_push(c, double(F(c.esp + 0x30u)));  // 002EFF39 fld [esp+0x30]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002EFF3D fmul [esp+0x30]
    { double s = ST(c, 0); double d = ST(c, 1); ST(c, 1) = x87_prec(c, X87Add(d, s)); x87_pop(c); }  // 002EFF41 faddp st1, st0
    FstpF(c, c.esp + 0x10u);  // 002EFF43 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EFF47 fld [esp+0x10]
    CallAt(c, 0x0033ACF4, 0x002EFF50);  // 002EFF4B call 0x0033ACF4
    FstpF(c, c.esp + 0x10u);  // 002EFF50 fstp [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EFF54 fld [esp+0x10]
    FstpF(c, c.esp + 0x10u);  // 002EFF58 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002EFF5C fld [0x0083EAFC]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002EFF62 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002EFF66 fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002EFF68 fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002EFF6A lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002EFF6E jnp 0x002EFFB6
        LoadSS(c, 3, R32(0x83EB20u));  // 002EFF70 movss xmm3, dword ptr [0x0083EB20]
        c.xmm[3].f[0] = c.xmm[3].f[0] / F(c.esp + 0x10u);  // 002EFF78 divss xmm3, [esp+0x10]
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 002EFF7E movss xmm0, dword ptr [esp+0x30]
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 002EFF84 movss xmm1, dword ptr [esp+0x34]
        LoadSS(c, 2, R32(c.esp + 0x38u));  // 002EFF8A movss xmm2, dword ptr [esp+0x38]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002EFF90 mulss xmm0, xmm3
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002EFF94 mulss xmm1, xmm3
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002EFF98 mulss xmm2, xmm3
        W32(0x95FF8Cu, c.xmm[0].u[0]);  // 002EFF9C movss [0x0095FF8C], xmm0
        W32(0x95FF90u, c.xmm[1].u[0]);  // 002EFFA4 movss [0x0095FF90], xmm1
        W32(0x95FF94u, c.xmm[2].u[0]);  // 002EFFAC movss [0x0095FF94], xmm2
        goto loc_002EFFCE;  // 002EFFB4 jmp 0x002EFFCE
    }
    LoadSS(c, 0, R32(0x95FF8Cu));  // 002EFFB6 movss xmm0, dword ptr [0x0095FF8C]
    LoadSS(c, 1, R32(0x95FF90u));  // 002EFFBE movss xmm1, dword ptr [0x0095FF90]
    LoadSS(c, 2, R32(0x95FF94u));  // 002EFFC6 movss xmm2, dword ptr [0x0095FF94]
loc_002EFFCE:
    LoadSS(c, 5, R32(c.esp + 0x14u));  // 002EFFCE movss xmm5, dword ptr [esp+0x14]
    LoadSS(c, 4, R32(c.esp + 0x18u));  // 002EFFD4 movss xmm4, dword ptr [esp+0x18]
    LoadSS(c, 3, R32(0x95FF80u));  // 002EFFDA movss xmm3, dword ptr [0x0095FF80]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002EFFE2 mulss xmm3, xmm4
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002EFFE6 mulss xmm0, xmm5
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002EFFEA addss xmm0, xmm3
    LoadSS(c, 3, R32(0x95FF84u));  // 002EFFEE movss xmm3, dword ptr [0x0095FF84]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002EFFF6 mulss xmm3, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[5].f[0]);  // 002EFFFA mulss xmm1, xmm5
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002EFFFE addss xmm1, xmm3
    LoadSS(c, 3, R32(0x95FF88u));  // 002F0002 movss xmm3, dword ptr [0x0095FF88]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 002F000A mulss xmm3, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002F000E mulss xmm2, xmm5
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002F0012 addss xmm2, xmm3
    c.xmm[3] = c.xmm[2];  // 002F0016 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002F0019 mulss xmm3, xmm2
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002F001D movss [esp+0x28], xmm2
    W32(c.esp + 0x38u, c.xmm[2].u[0]);  // 002F0023 movss [esp+0x38], xmm2
    c.xmm[2] = c.xmm[1];  // 002F0029 movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002F002C mulss xmm2, xmm1
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 002F0030 movss [esp+0x24], xmm1
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 002F0036 movss [esp+0x34], xmm1
    c.xmm[1] = c.xmm[0];  // 002F003C movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002F003F addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F0043 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002F0047 addss xmm3, xmm1
    W32(c.esp + 0x10u, c.xmm[3].u[0]);  // 002F004B movss [esp+0x10], xmm3
    x87_push(c, double(F(c.esp + 0x10u)));  // 002F0051 fld [esp+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002F0055 movss [esp+0x20], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002F005B movss [esp+0x30], xmm0
    CallAt(c, 0x0033ACF4, 0x002F0066);  // 002F0061 call 0x0033ACF4
    FstpF(c, c.esp + 0x18u);  // 002F0066 fstp [esp+0x18]
    x87_push(c, double(F(c.esp + 0x18u)));  // 002F006A fld [esp+0x18]
    LoadSS(c, 7, R32(0x83EB20u));  // 002F006E movss xmm7, dword ptr [0x0083EB20]
    FstpF(c, c.esp + 0x10u);  // 002F0076 fstp [esp+0x10]
    x87_push(c, double(F(0x83EAFCu)));  // 002F007A fld [0x0083EAFC]
    LoadSS(c, 1, R32(c.esp + 0x10u));  // 002F0080 movss xmm1, dword ptr [esp+0x10]
    x87_push(c, double(F(c.esp + 0x10u)));  // 002F0086 fld [esp+0x10]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002F008A fucomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002F008C fstp st0
    SetHigh8(c.eax, LahfOf(da, db));  // 002F008E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002F0092 jnp 0x002F00B5
        c.xmm[0] = c.xmm[7];  // 002F0094 movaps xmm0, xmm7
        c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002F0097 divss xmm0, xmm1
        c.xmm[3] = c.xmm[0];  // 002F009B movaps xmm3, xmm0
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], F(c.esp + 0x20u));  // 002F009E mulss xmm3, [esp+0x20]
        c.xmm[4] = c.xmm[0];  // 002F00A4 movaps xmm4, xmm0
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], F(c.esp + 0x24u));  // 002F00A7 mulss xmm4, [esp+0x24]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x28u));  // 002F00AD mulss xmm0, [esp+0x28]
        goto loc_002F00C7;  // 002F00B3 jmp 0x002F00C7
    }
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 002F00B5 movss xmm4, dword ptr [esp+0x34]
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 002F00BB movss xmm0, dword ptr [esp+0x38]
    LoadSS(c, 3, R32(c.esp + 0x30u));  // 002F00C1 movss xmm3, dword ptr [esp+0x30]
loc_002F00C7:
    c.eax = R32(c.ebx);  // 002F00C7 mov eax, [ebx]
    c.esi = R32(c.eax + 0xA8u);  // 002F00C9 mov esi, [eax+0xA8]
    ua = c.esi; ub = R32(c.eax + 0x424u);
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 002F00D5 mulss xmm1, [esp+0x1C]
    c.xmm[5] = c.xmm[1];  // 002F00DB movaps xmm5, xmm1
    c.ecx = 0x2u;  // 002F00DE mov ecx, 0x02
    if (ua == ub) {  // 002F00E3 jnz 0x002F00E9
        c.esi = c.ecx;  // 002F00E5 mov esi, ecx
        goto loc_002F00F8;  // 002F00E7 jmp 0x002F00F8
    }
    c.edi = R32(c.eax + 0x420u);  // 002F00E9 mov edi, [eax+0x420]
    c.edx = 0u;  // 002F00EF xor edx, edx
    SetLow8(c.edx, (c.esi == c.edi) ? 1u : 0u);  // 002F00F3 setz dl
    c.esi = c.edx;  // 002F00F6 mov esi, edx
loc_002F00F8:
    ua = uint32_t(R8(0x95FFE4u)); ub = (c.ecx & 0xFF);
    c.edi = 0x200u;  // 002F00FE mov edi, 0x200
    if ((ua & ub) != 0) goto loc_002F0131;  // 002F0103 jnz 0x002F0131
    if ((R32(c.eax + 0x2Cu) & c.edi) != 0) goto loc_002F0131;  // 002F0108 jnz 0x002F0131
    if (c.esi == 0x1u) {  // 002F010D jnz 0x002F0119
        LoadSS(c, 6, R32(0x82E8E8u));  // 002F010F movss xmm6, dword ptr [0x0082E8E8]
        goto loc_002F0134;  // 002F0117 jmp 0x002F0134
    }
    if (c.esi == c.ecx) {  // 002F011B jnz 0x002F0127
        LoadSS(c, 6, R32(0x83ECCCu));  // 002F011D movss xmm6, dword ptr [0x0083ECCC]
        goto loc_002F0134;  // 002F0125 jmp 0x002F0134
    }
    LoadSS(c, 6, R32(0x83EEF8u));  // 002F0127 movss xmm6, dword ptr [0x0083EEF8]
    goto loc_002F0134;  // 002F012F jmp 0x002F0134
loc_002F0131:
    c.xmm[6] = c.xmm[7];  // 002F0131 movaps xmm6, xmm7
loc_002F0134:
    c.edx = R32(c.eax + 0x2Cu);  // 002F0134 mov edx, [eax+0x2C]
    if ((((c.edx >> 8) & 0xFF) & 0x1u) != 0) {  // 002F013A jz 0x002F0144
        c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], F(0x83EC24u));  // 002F013C mulss xmm6, [0x0083EC24]
    }
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002F0144 movss xmm1, dword ptr [eax+0x18]
    LoadSS(c, 2, R32(c.eax + 0x14u));  // 002F0149 movss xmm2, dword ptr [eax+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002F014E mulss xmm2, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F0152 mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002F0156 addss xmm1, xmm2
    c.xmm[2] = c.xmm[3];  // 002F015A movaps xmm2, xmm3
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 002F015D mulss xmm2, [eax+0x10]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002F0162 addss xmm1, xmm2
    c.xmm[2] = c.xmm[5];  // 002F0166 movaps xmm2, xmm5
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002F0169 subss xmm2, xmm1
    c.xmm[1] = X86Xmm{};  // 002F016D xorps xmm1, xmm1
    if (!(c.xmm[1].f[0] >= c.xmm[2].f[0])) {  // 002F0173 jnb 0x002F01EB
        LoadSS(c, 1, R32(0x83EB90u));  // 002F0175 movss xmm1, dword ptr [0x0083EB90]
        if (!(c.xmm[1].f[0] > c.xmm[5].f[0])) {  // 002F0180 jnbe 0x002F0185
            c.xmm[1] = c.xmm[5];  // 002F0182 movaps xmm1, xmm5
        }
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x95FFA4u));  // 002F0185 mulss xmm1, [0x0095FFA4]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[6].f[0]);  // 002F018D mulss xmm1, xmm6
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002F0194 jbe 0x002F0199
            c.xmm[1] = c.xmm[2];  // 002F0196 movaps xmm1, xmm2
        }
        c.edx = R32(c.eax + 0x60u);  // 002F0199 mov edx, [eax+0x60]
        if (c.edx != 0) {  // 002F019E jz 0x002F01AF
            c.xmm[7].f[0] = c.xmm[7].f[0] / F(c.eax + 0x478u);  // 002F01A0 divss xmm7, [eax+0x478]
            c.xmm[7].f[0] = MulSS(c.xmm[7].f[0], c.xmm[1].f[0]);  // 002F01A8 mulss xmm7, xmm1
            c.xmm[1] = c.xmm[7];  // 002F01AC movaps xmm1, xmm7
        }
        if (c.xmm[1].f[0] > c.xmm[2].f[0]) {  // 002F01B2 jbe 0x002F01B7
            c.xmm[1] = c.xmm[2];  // 002F01B4 movaps xmm1, xmm2
        }
        c.xmm[2] = c.xmm[1];  // 002F01B7 movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 002F01BA mulss xmm2, xmm3
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x10u));  // 002F01BE addss xmm2, [eax+0x10]
        W32(c.eax + 0x10u, c.xmm[2].u[0]);  // 002F01C3 movss [eax+0x10], xmm2
        c.eax = R32(c.ebx);  // 002F01C8 mov eax, [ebx]
        c.xmm[2] = c.xmm[1];  // 002F01CA movaps xmm2, xmm1
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[4].f[0]);  // 002F01CD mulss xmm2, xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], F(c.eax + 0x14u));  // 002F01D1 addss xmm2, [eax+0x14]
        W32(c.eax + 0x14u, c.xmm[2].u[0]);  // 002F01D6 movss [eax+0x14], xmm2
        c.eax = R32(c.ebx);  // 002F01DB mov eax, [ebx]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F01DD mulss xmm1, xmm0
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.eax + 0x18u));  // 002F01E1 addss xmm1, [eax+0x18]
        W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002F01E6 movss [eax+0x18], xmm1
    }
    if ((uint32_t(R8(0x95FFE4u)) & (c.ecx & 0xFF)) == 0) {  // 002F01F1 jnz 0x002F01FA
        c.eax = R32(c.ebx);  // 002F01F3 mov eax, [ebx]
        if ((R32(c.eax + 0x2Cu) & c.edi) == 0) goto loc_002F0217;  // 002F01F8 jz 0x002F0217
    }
    c.eax = R32(c.ebx);  // 002F01FA mov eax, [ebx]
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x48u)));  // 002F01FC cvtsi2ss xmm0, [eax+0x48]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x95FFA4u));  // 002F0201 mulss xmm0, [0x0095FFA4]
    LoadSS(c, 1, R32(c.eax + 0x18u));  // 002F0209 movss xmm1, dword ptr [eax+0x18]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002F020E subss xmm1, xmm0
    W32(c.eax + 0x18u, c.xmm[1].u[0]);  // 002F0212 movss [eax+0x18], xmm1
loc_002F0217:
    c.esi = R32(c.ebx);  // 002F0217 mov esi, [ebx]
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002F0219 movss xmm2, dword ptr [esi+0x10]
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 002F021E movss xmm1, dword ptr [esi+0x14]
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002F0223 movss xmm0, dword ptr [esi+0x18]
    c.xmm[3] = c.xmm[2];  // 002F0228 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002F022B mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002F022F movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002F0232 mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002F0236 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002F0239 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F023D mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002F0241 addss xmm3, xmm1
    W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002F0245 movss [esp+0x1C], xmm3
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002F024B fld [esp+0x1C]
    CallAt(c, 0x0033ACF4, 0x002F0254);  // 002F024F call 0x0033ACF4
    FstpF(c, c.esp + 0x1Cu);  // 002F0254 fstp [esp+0x1C]
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002F0258 movss xmm2, dword ptr [esi+0x10]
    x87_push(c, double(F(c.esp + 0x1Cu)));  // 002F025D fld [esp+0x1C]
    LoadSS(c, 4, R32(c.esi + 0x18u));  // 002F0261 movss xmm4, dword ptr [esi+0x18]
    LoadSS(c, 1, R32(0x95FFD0u));  // 002F0266 movss xmm1, dword ptr [0x0095FFD0]
    LoadSS(c, 3, R32(c.esi + 0x14u));  // 002F026E movss xmm3, dword ptr [esi+0x14]
    c.xmm[0] = c.xmm[2];  // 002F0273 movaps xmm0, xmm2
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002F0276 mulss xmm0, xmm1
    c.xmm[5] = c.xmm[4];  // 002F027A movaps xmm5, xmm4
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x95FFD8u));  // 002F027D mulss xmm5, [0x0095FFD8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002F0285 addss xmm0, xmm5
    c.xmm[5] = c.xmm[3];  // 002F0289 movaps xmm5, xmm3
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], F(0x95FFD4u));  // 002F028C mulss xmm5, [0x0095FFD4]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[5].f[0]);  // 002F0294 addss xmm0, xmm5
    c.xmm[5] = X86Xmm{};  // 002F0298 xorps xmm5, xmm5
    fa = c.xmm[5].f[0]; fb = c.xmm[0].f[0];
    FstpF(c, c.esp + 0x1Cu);  // 002F029E fstp [esp+0x1C]
    if (fa > fb) {  // 002F02A2 jbe 0x002F02AE
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83F1BCu));  // 002F02A4 mulss xmm0, [0x0083F1BC]
        goto loc_002F02B6;  // 002F02AC jmp 0x002F02B6
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83F1BCu);  // 002F02AE divss xmm0, [0x0083F1BC]
loc_002F02B6:
    LoadSS(c, 6, R32(c.esi + 0x10u));  // 002F02B6 movss xmm6, dword ptr [esi+0x10]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F02BB mulss xmm1, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002F02BF subss xmm6, xmm1
    W32(c.esi + 0x10u, c.xmm[6].u[0]);  // 002F02C3 movss [esi+0x10], xmm6
    LoadSS(c, 1, R32(0x95FFD4u));  // 002F02C8 movss xmm1, dword ptr [0x0095FFD4]
    LoadSS(c, 6, R32(c.esi + 0x14u));  // 002F02D0 movss xmm6, dword ptr [esi+0x14]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F02D5 mulss xmm1, xmm0
    c.xmm[6].f[0] = c.xmm[6].f[0] - c.xmm[1].f[0];  // 002F02D9 subss xmm6, xmm1
    W32(c.esi + 0x14u, c.xmm[6].u[0]);  // 002F02DD movss [esi+0x14], xmm6
    LoadSS(c, 1, R32(0x95FFD8u));  // 002F02E2 movss xmm1, dword ptr [0x0095FFD8]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F02EA mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esi + 0x18u));  // 002F02EE movss xmm0, dword ptr [esi+0x18]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002F02F3 subss xmm0, xmm1
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 002F02F7 movss [esi+0x18], xmm0
    c.ecx = R32(c.ebx);  // 002F02FC mov ecx, [ebx]
    LoadSS(c, 0, R32(c.ecx + 0x18u));  // 002F02FE movss xmm0, dword ptr [ecx+0x18]
    LoadSS(c, 1, R32(c.ecx + 0x14u));  // 002F0303 movss xmm1, dword ptr [ecx+0x14]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.ecx + 0x10u));  // 002F0308 mulss xmm2, [ecx+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[4].f[0]);  // 002F030D mulss xmm0, xmm4
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[3].f[0]);  // 002F0311 mulss xmm1, xmm3
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002F0315 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002F0319 addss xmm0, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[5].f[0])) goto loc_002F040D;  // 002F0320 jbe 0x002F040D
    { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002F0326 movaps xmm0, [ecx+0x10]
    MulPS(c.xmm[0], c.xmm[0]);  // 002F032A mulps xmm0, xmm0
    c.xmm[1] = c.xmm[0];  // 002F032D movaps xmm1, xmm0
    c.xmm[2] = c.xmm[0];  // 002F0330 movaps xmm2, xmm0
    { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[2]; c.xmm[1].u[1] = a.u[2]; c.xmm[1].u[2] = b.u[2]; c.xmm[1].u[3] = b.u[2]; }  // 002F0333 shufps xmm1, xmm0, 0xAA
    { X86Xmm a = c.xmm[2], b = c.xmm[0]; c.xmm[2].u[0] = a.u[1]; c.xmm[2].u[1] = a.u[1]; c.xmm[2].u[2] = b.u[1]; c.xmm[2].u[3] = b.u[1]; }  // 002F0337 shufps xmm2, xmm0, 0x55
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002F033B addss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002F033F addss xmm0, xmm1
    { uint32_t ea = (uint32_t)(0x82E680u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002F0343 movaps xmm1, [0x0082E680]
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    { uint32_t ea = (uint32_t)(c.esp + 0x20u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002F034D movaps [esp+0x20], xmm0
    if (!((fa < fb || fa > fb))) {  // 002F0352 jnz 0x002F0376
        c.edx = R32(c.esp + 0x20u);  // 002F0354 mov edx, [esp+0x20]
        c.eax = R32(c.esp + 0x24u);  // 002F0358 mov eax, [esp+0x24]
        W32(c.esp + 0x30u, c.edx);  // 002F035C mov [esp+0x30], edx
        c.edx = R32(c.esp + 0x28u);  // 002F0360 mov edx, [esp+0x28]
        W32(c.esp + 0x34u, c.eax);  // 002F0364 mov [esp+0x34], eax
        c.eax = R32(c.esp + 0x2Cu);  // 002F0368 mov eax, [esp+0x2C]
        W32(c.esp + 0x38u, c.edx);  // 002F036C mov [esp+0x38], edx
        W32(c.esp + 0x3Cu, c.eax);  // 002F0370 mov [esp+0x3C], eax
        goto loc_002F03B4;  // 002F0374 jmp 0x002F03B4
    }
    { uint32_t ea = (uint32_t)(0x82E670u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002F0376 movaps xmm2, [0x0082E670]
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002F037D movaps [esp+0x30], xmm0
    { float a = c.xmm[1].f[0], b = c.xmm[0].f[0]; (void)a; c.xmm[1].f[0] = 1.0f / std::sqrt(b); }  // 002F0382 rsqrtss xmm1, xmm0
    W32(c.esp + 0x30u, c.xmm[1].u[0]);  // 002F0386 movss [esp+0x30], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002F038C movaps xmm1, [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002F0391 mulss xmm0, xmm1
    c.xmm[3] = c.xmm[0];  // 002F0395 movaps xmm3, xmm0
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002F0398 mulss xmm3, xmm1
    { uint32_t ea = (uint32_t)(0x82E660u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002F039C movaps xmm1, [0x0082E660]
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[3].f[0];  // 002F03A3 subss xmm1, xmm3
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002F03A7 mulss xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002F03AB mulss xmm1, xmm2
    { uint32_t ea = (uint32_t)(c.esp + 0x30u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002F03AF movaps [esp+0x30], xmm1
loc_002F03B4:
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002F03B4 movss xmm0, dword ptr [esp+0x30]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 002F03BD lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002F03C1 jnp 0x002F03DD
        c.xmm[0].u[0] = c.xmm[0].u[0];  // 002F03C3 movss xmm0, xmm0
        { X86Xmm a = c.xmm[0], b = c.xmm[0]; c.xmm[0].u[0] = a.u[0]; c.xmm[0].u[1] = a.u[0]; c.xmm[0].u[2] = b.u[0]; c.xmm[0].u[3] = b.u[0]; }  // 002F03C7 shufps xmm0, xmm0, 0x00
        c.xmm[1] = c.xmm[0];  // 002F03CB movaps xmm1, xmm0
        { X86Xmm a = c.xmm[1], b = c.xmm[0]; c.xmm[1].u[0] = a.u[0]; c.xmm[1].u[1] = a.u[0]; c.xmm[1].u[2] = b.u[0]; c.xmm[1].u[3] = b.u[0]; }  // 002F03CE shufps xmm1, xmm0, 0x00
        { uint32_t ea = (uint32_t)(c.ecx + 0x10u); c.xmm[0] = kernel::G<X86Xmm>(ea); }  // 002F03D2 movaps xmm0, [ecx+0x10]
        { X86Xmm v = c.xmm[1]; for (int i = 0; i < 4; i++) { float a = c.xmm[0].f[i], b = v.f[i]; (void)a; c.xmm[0].f[i] = a / b; } }  // 002F03D6 divps xmm0, xmm1
        { uint32_t ea = (uint32_t)(c.ecx + 0x10u); kernel::G<X86Xmm>(ea) = c.xmm[0]; }  // 002F03D9 movaps [ecx+0x10], xmm0
    }
    c.eax = R32(c.ebx);  // 002F03DD mov eax, [ebx]
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002F03DF movss xmm0, dword ptr [esp+0x1C]
    c.xmm[1] = c.xmm[0];  // 002F03E5 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x10u));  // 002F03E8 mulss xmm1, [eax+0x10]
    W32(c.eax + 0x10u, c.xmm[1].u[0]);  // 002F03ED movss [eax+0x10], xmm1
    c.eax = R32(c.ebx);  // 002F03F2 mov eax, [ebx]
    c.xmm[1] = c.xmm[0];  // 002F03F4 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.eax + 0x14u));  // 002F03F7 mulss xmm1, [eax+0x14]
    W32(c.eax + 0x14u, c.xmm[1].u[0]);  // 002F03FC movss [eax+0x14], xmm1
    c.eax = R32(c.ebx);  // 002F0401 mov eax, [ebx]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.eax + 0x18u));  // 002F0403 mulss xmm0, [eax+0x18]
    W32(c.eax + 0x18u, c.xmm[0].u[0]);  // 002F0408 movss [eax+0x18], xmm0
loc_002F040D:
    c.ebx = R32(c.ebx);  // 002F040D mov ebx, [ebx]
    LoadSS(c, 0, R32(c.ebx + 0x10u));  // 002F040F movss xmm0, dword ptr [ebx+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 002F0417 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002F041B jp 0x002F042B
        LoadSS(c, 0, R32(c.ebx + 0x14u));  // 002F041D movss xmm0, dword ptr [ebx+0x14]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[5].f[0]));  // 002F0425 lahf
        if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002F0435;  // 002F0429 jnp 0x002F0435
    }
    Push(c, 0x0u);  // 002F042B push 0x00
    CallAt(c, 0x002EC330, 0x002F0432);  // 002F042D call 0x002EC330
    c.esp = c.esp + 0x4u;  // 002F0432 add esp, 0x04
loc_002F0435:
    CallAt(c, 0x002CE160, 0x002F043A);  // 002F0435 call 0x002CE160
    CallAt(c, 0x002E6260, 0x002F043F);  // 002F043A call 0x002E6260
    c.edi = Pop(c);  // 002F043F pop edi
    c.esi = Pop(c);  // 002F0440 pop esi
    c.ebx = Pop(c);  // 002F0441 pop ebx
    c.esp = c.ebp;  // 002F0442 mov esp, ebp
    c.ebp = Pop(c);  // 002F0444 pop ebp
    return Ret(c);  // 002F0445 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002F1590) { decomp::PmoveSingle(ctx); }
DECOMP_FUNC(002EFBE0) { decomp::PM_WalkMove(ctx); }
