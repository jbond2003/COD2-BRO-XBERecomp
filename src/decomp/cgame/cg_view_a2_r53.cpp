// cgame / cg_view, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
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

// CG_PlayViewWeaponAnim (002808B0): (an anim number, a rate) the view weapon's anim tree set so that this anim has the weight and the others none, with the blend time and rate of the weapon's own reload, raise or fire times
void CG_PlayViewWeaponAnim(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x34u;  // 002808B0 sub esp, 0x34
    c.ecx = R32(c.esp + 0x38u);  // 002808B3 mov ecx, [esp+0x38]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC4u));  // 002808B7 imul eax, eax, 0xC4
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x2Eu)));  // 002808BD mov dl, byte ptr [ecx+0x2E]
    c.eax = c.eax + 0x975FA8u;  // 002808C0 add eax, 0x975FA8
    Push(c, c.ebp);  // 002808C5 push ebp
    c.ebp = c.eax;  // 002808C6 mov ebp, eax
    c.eax = 0u;  // 002808C8 xor eax, eax
    ua = (c.edx & 0xFF);
    W32(c.esp + 0x10u, c.eax);  // 002808CC mov [esp+0x10], eax
    if (int8_t(ua) == 0) goto loc_00280EC8;  // 002808D0 jbe 0x00280EC8
    Push(c, c.esi);  // 002808D6 push esi
    Push(c, c.edi);  // 002808D7 push edi
    goto loc_002808E0;  // 002808D8 jmp 0x002808E0
loc_002808E0:
    c.edi = R32(c.ecx + c.eax * 4);  // 002808E0 mov edi, [ecx+eax*4]
    if (c.edi == 0) goto loc_00280EAD;  // 002808E5 jz 0x00280EAD
    c.esi = 0x1u;  // 002808EB mov esi, 0x01
loc_002808F0:
    ua = c.ebx; ub = c.esi;
    SetLow16(c.eax, uint32_t(R16(c.edi + c.esi * 2 + 0x18u)));  // 002808F2 mov ax, word ptr [edi+esi*2+0x18]
    LoadSS(c, 0, R32(c.ebp + c.esi * 4 + 0x4u));  // 002808F7 movss xmm0, dword ptr [ebp+esi*4+0x04]
    W32(0x928588u, c.edi);  // 002808FD mov [0x00928588], edi
    if (ua != ub) goto loc_002809C8;  // 00280903 jnz 0x002809C8
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 0028090C movss [esp+0x0C], xmm0
    if (ua == 0) {  // 00280912 jnz 0x00280923
        Push(c, c.edi);  // 00280914 push edi
        c.eax = c.esi;  // 00280915 mov eax, esi
        CallAt(c, 0x002C3ED0, 0x0028091C);  // 00280917 call 0x002C3ED0
        c.esp = c.esp + 0x4u;  // 0028091C add esp, 0x04
        c.ecx = c.eax;  // 0028091F mov ecx, eax
        goto loc_00280932;  // 00280921 jmp 0x00280932
    }
    c.eax = (c.eax & 0xFFFF);  // 00280923 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280926 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280929 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 0028092C add ecx, 0x965CF0
loc_00280932:
    ua = c.esi;
    LoadSS(c, 1, R32(0x83EB20u));  // 00280934 movss xmm1, dword ptr [0x0083EB20]
    if (ua == 0) {  // 0028093C jnz 0x00280944
        W32(c.esp + 0xCu, c.xmm[1].u[0]);  // 0028093E movss [esp+0x0C], xmm1
    }
    c.xmm[2] = X86Xmm{};  // 00280944 xorps xmm2, xmm2
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280947 movss xmm3, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[1];  // 0028094F movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00280952 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00280957 movss [esp+0x1C], xmm0
    c.eax = R32(c.esp + 0x1Cu);  // 0028095D mov eax, [esp+0x1C]
    c.eax = c.eax & 0x7FFFFFFFu;  // 00280961 and eax, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.eax);  // 00280966 mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0028096A movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00280970 mulss xmm0, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00280977 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 0028097C movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00280981 jbe 0x0028098F
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00280983 movss [ecx+0x1C], xmm2
        W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00280988 movss [ecx+0x24], xmm1
        goto loc_002809A2;  // 0028098D jmp 0x002809A2
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 0028098F movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00280997 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002809A2;  // 0028099B jp 0x002809A2
    W32(c.ecx + 0x24u, c.xmm[3].u[0]);  // 0028099D movss [ecx+0x24], xmm3
loc_002809A2:
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002809A2 movss xmm0, dword ptr [esp+0x0C]
    Push(c, 0x0u);  // 002809A8 push 0x00
    c.eax = c.esi;  // 002809AA mov eax, esi
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 002809AC movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 002809B1 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 002809B7 mov word ptr [ecx], 0x00
    CallAt(c, 0x002CF220, 0x002809C1);  // 002809BC call 0x002CF220
    Push(c, 0x1u);  // 002809C1 push 0x01
    goto loc_00280A7A;  // 002809C3 jmp 0x00280A7A
loc_002809C8:
    ua = (c.eax & 0xFFFF);
    c.xmm[3] = X86Xmm{};  // 002809CB xorps xmm3, xmm3
    LoadSS(c, 2, R32(c.esp + 0x48u));  // 002809CE movss xmm2, dword ptr [esp+0x48]
    c.xmm[4] = c.xmm[0];  // 002809D4 movaps xmm4, xmm0
    c.xmm[0] = c.xmm[3];  // 002809D7 movaps xmm0, xmm3
    if (ua == 0) goto loc_00280A6C;  // 002809DA jz 0x00280A6C
    c.eax = (c.eax & 0xFFFF);  // 002809E0 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002809E3 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002809E6 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 002809E9 add ecx, 0x965CF0
    if (c.esi == 0) {  // 002809F1 jnz 0x00280A01
        LoadSS(c, 0, R32(0x83EB20u));  // 002809F3 movss xmm0, dword ptr [0x0083EB20]
        c.xmm[2] = c.xmm[3];  // 002809FB movaps xmm2, xmm3
        c.xmm[4] = c.xmm[0];  // 002809FE movaps xmm4, xmm0
    }
    c.xmm[1] = c.xmm[0];  // 00280A01 movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 00280A04 subss xmm1, [ecx+0x24]
    W32(c.esp + 0x24u, c.xmm[1].u[0]);  // 00280A09 movss [esp+0x24], xmm1
    c.edx = R32(c.esp + 0x24u);  // 00280A0F mov edx, [esp+0x24]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00280A13 and edx, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.edx);  // 00280A19 mov [esp+0x20], edx
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00280A1D movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00280A23 mulss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 00280A27 movss xmm2, dword ptr [0x0083EB4C]
    fa = c.xmm[2].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 00280A32 movss [ecx+0x20], xmm0
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 00280A37 movss [ecx+0x1C], xmm1
    if (fa > fb) {  // 00280A3C jbe 0x00280A45
        W32(c.ecx + 0x1Cu, c.xmm[3].u[0]);  // 00280A3E movss [ecx+0x1C], xmm3
        goto loc_00280A57;  // 00280A43 jmp 0x00280A57
    }
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00280A45 movss xmm1, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[3].f[0]));  // 00280A4D lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280A5C;  // 00280A51 jp 0x00280A5C
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00280A53 mulss xmm0, xmm2
loc_00280A57:
    W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 00280A57 movss [ecx+0x24], xmm0
loc_00280A5C:
    W32(c.ecx + 0x28u, c.xmm[4].u[0]);  // 00280A5C movss [ecx+0x28], xmm4
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 00280A61 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 00280A67 mov word ptr [ecx], 0x00
loc_00280A6C:
    c.eax = R32(c.esp + 0x48u);  // 00280A6C mov eax, [esp+0x48]
    Push(c, c.eax);  // 00280A70 push eax
    c.eax = c.esi;  // 00280A71 mov eax, esi
    CallAt(c, 0x002CF220, 0x00280A78);  // 00280A73 call 0x002CF220
    Push(c, 0x0u);  // 00280A78 push 0x00
loc_00280A7A:
    Push(c, c.esi);  // 00280A7A push esi
    CallAt(c, 0x002BE5A0, 0x00280A80);  // 00280A7B call 0x002BE5A0
    c.edx = c.esi;  // 00280A80 mov edx, esi
    c.esp = c.esp + 0xCu;  // 00280A82 add esp, 0x0C
    CallAt(c, 0x002AEBF0, 0x00280A8A);  // 00280A85 call 0x002AEBF0
    c.esi = c.esi + 1u;  // 00280A8A inc esi
    if (int32_t(c.esi) < int32_t(0x19u)) goto loc_002808F0;  // 00280A8E jl 0x002808F0
    LoadSS(c, 0, R32(0x9725D8u));  // 00280A94 movss xmm0, dword ptr [0x009725D8]
    c.xmm[2] = X86Xmm{};  // 00280A9C xorps xmm2, xmm2
    if (!(c.xmm[0].f[0] > c.xmm[2].f[0])) goto loc_00280EAD;  // 00280AA2 jbe 0x00280EAD
    if (c.ebx == 0xAu) goto loc_00280ABB;  // 00280AAB jz 0x00280ABB
    if (c.ebx == 0x9u) goto loc_00280ABB;  // 00280AB0 jz 0x00280ABB
    if (c.ebx != 0xBu) goto loc_00280EAD;  // 00280AB5 jnz 0x00280EAD
loc_00280ABB:
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x48u)));  // 00280ABB mov ax, word ptr [edi+0x48]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(c.ebp + 0x64u));  // 00280AC2 movss xmm0, dword ptr [ebp+0x64]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00280AC7 movss [esp+0x2C], xmm0
    W32(0x928588u, c.edi);  // 00280ACD mov [0x00928588], edi
    if (ua == 0) {  // 00280AD3 jnz 0x00280AEA
        Push(c, c.edi);  // 00280AD5 push edi
        c.eax = 0x18u;  // 00280AD6 mov eax, 0x18
        CallAt(c, 0x002C3ED0, 0x00280AE0);  // 00280ADB call 0x002C3ED0
        c.xmm[2] = X86Xmm{};  // 00280AE0 xorps xmm2, xmm2
        c.esp = c.esp + 0x4u;  // 00280AE3 add esp, 0x04
        c.ecx = c.eax;  // 00280AE6 mov ecx, eax
        goto loc_00280AF9;  // 00280AE8 jmp 0x00280AF9
    }
    c.eax = (c.eax & 0xFFFF);  // 00280AEA movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280AED lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280AF0 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00280AF3 add ecx, 0x965CF0
loc_00280AF9:
    LoadSS(c, 1, R32(0x83EB20u));  // 00280AF9 movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280B01 movss xmm3, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[1];  // 00280B09 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00280B0C subss xmm0, [ecx+0x24]
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00280B11 movss [esp+0x28], xmm0
    c.edx = R32(c.esp + 0x28u);  // 00280B17 mov edx, [esp+0x28]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00280B1B and edx, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.edx);  // 00280B21 mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00280B25 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00280B2B mulss xmm0, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00280B32 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00280B37 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00280B3C jbe 0x00280B4A
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00280B3E movss [ecx+0x1C], xmm2
        W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00280B43 movss [ecx+0x24], xmm1
        goto loc_00280B5D;  // 00280B48 jmp 0x00280B5D
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00280B4A movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00280B52 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280B5D;  // 00280B56 jp 0x00280B5D
    W32(c.ecx + 0x24u, c.xmm[3].u[0]);  // 00280B58 movss [ecx+0x24], xmm3
loc_00280B5D:
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 00280B5D movss xmm0, dword ptr [esp+0x2C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00280B63 or esi, 0xFFFFFFFF
    Push(c, 0x0u);  // 00280B66 push 0x00
    c.eax = 0x18u;  // 00280B68 mov eax, 0x18
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00280B6D movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 00280B72 mov word ptr [ecx+0x02], si
    W16(c.ecx, uint16_t(0x0u));  // 00280B76 mov word ptr [ecx], 0x00
    CallAt(c, 0x002CF220, 0x00280B80);  // 00280B7B call 0x002CF220
    Push(c, 0x1u);  // 00280B80 push 0x01
    Push(c, 0x18u);  // 00280B82 push 0x18
    CallAt(c, 0x002BE5A0, 0x00280B89);  // 00280B84 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00280B89 add esp, 0x0C
    c.edx = 0x18u;  // 00280B8C mov edx, 0x18
    CallAt(c, 0x002AEBF0, 0x00280B96);  // 00280B91 call 0x002AEBF0
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x48u)));  // 00280B96 mov ax, word ptr [edi+0x48]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 2, R32(c.ebp + 0x64u));  // 00280B9D movss xmm2, dword ptr [ebp+0x64]
    W32(0x928588u, c.edi);  // 00280BA2 mov [0x00928588], edi
    if (ua == 0) goto loc_00280C24;  // 00280BA8 jz 0x00280C24
    c.xmm[1] = X86Xmm{};  // 00280BAA xorps xmm1, xmm1
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280BAD movss xmm3, dword ptr [0x0083EB4C]
    c.eax = (c.eax & 0xFFFF);  // 00280BB5 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280BB8 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280BBB shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00280BBE add ecx, 0x965CF0
    c.xmm[0] = c.xmm[1];  // 00280BC4 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00280BC7 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00280BCC movss [esp+0x30], xmm0
    c.eax = R32(c.esp + 0x30u);  // 00280BD2 mov eax, [esp+0x30]
    c.eax = c.eax & 0x7FFFFFFFu;  // 00280BD6 and eax, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.eax);  // 00280BDB mov [esp+0x20], eax
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00280BDF movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83066Cu));  // 00280BE5 mulss xmm0, [0x0083066C]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00280BF0 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00280BF5 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00280BFA jbe 0x00280C03
        W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 00280BFC movss [ecx+0x1C], xmm1
        goto loc_00280C11;  // 00280C01 jmp 0x00280C11
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00280C03 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00280C0B lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280C16;  // 00280C0F jp 0x00280C16
loc_00280C11:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00280C11 movss [ecx+0x24], xmm1
loc_00280C16:
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);  // 00280C16 movss [ecx+0x28], xmm2
    W16(c.ecx + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 00280C1B mov word ptr [ecx+0x02], si
    W16(c.ecx, uint16_t(0x0u));  // 00280C1F mov word ptr [ecx], 0x00
loc_00280C24:
    Push(c, 0x3E99999Au);  // 00280C24 push 0x3E99999A
    c.eax = 0x18u;  // 00280C29 mov eax, 0x18
    CallAt(c, 0x002CF220, 0x00280C33);  // 00280C2E call 0x002CF220
    Push(c, 0x0u);  // 00280C33 push 0x00
    Push(c, 0x18u);  // 00280C35 push 0x18
    CallAt(c, 0x002BE5A0, 0x00280C3C);  // 00280C37 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00280C3C add esp, 0x0C
    c.edx = 0x18u;  // 00280C3F mov edx, 0x18
    CallAt(c, 0x002AEBF0, 0x00280C49);  // 00280C44 call 0x002AEBF0
    SetLow16(c.eax, uint32_t(R16(c.edi + 0x46u)));  // 00280C49 mov ax, word ptr [edi+0x46]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 2, R32(c.ebp + 0x60u));  // 00280C50 movss xmm2, dword ptr [ebp+0x60]
    W32(0x928588u, c.edi);  // 00280C55 mov [0x00928588], edi
    if (ua == 0) goto loc_00280CD4;  // 00280C5B jz 0x00280CD4
    c.xmm[1] = X86Xmm{};  // 00280C5D xorps xmm1, xmm1
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280C60 movss xmm3, dword ptr [0x0083EB4C]
    c.eax = (c.eax & 0xFFFF);  // 00280C68 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280C6B lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280C6E shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00280C71 add ecx, 0x965CF0
    c.xmm[0] = c.xmm[1];  // 00280C77 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00280C7A subss xmm0, [ecx+0x24]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00280C7F movss [esp+0x34], xmm0
    c.edx = R32(c.esp + 0x34u);  // 00280C85 mov edx, [esp+0x34]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00280C89 and edx, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.edx);  // 00280C8F mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00280C93 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00280C99 mulss xmm0, xmm1
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00280CA0 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00280CA5 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00280CAA jbe 0x00280CB3
        W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 00280CAC movss [ecx+0x1C], xmm1
        goto loc_00280CC1;  // 00280CB1 jmp 0x00280CC1
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00280CB3 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 00280CBB lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280CC6;  // 00280CBF jp 0x00280CC6
loc_00280CC1:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00280CC1 movss [ecx+0x24], xmm1
loc_00280CC6:
    W32(c.ecx + 0x28u, c.xmm[2].u[0]);  // 00280CC6 movss [ecx+0x28], xmm2
    W16(c.ecx + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 00280CCB mov word ptr [ecx+0x02], si
    W16(c.ecx, uint16_t(0x0u));  // 00280CCF mov word ptr [ecx], 0x00
loc_00280CD4:
    Push(c, 0x0u);  // 00280CD4 push 0x00
    c.eax = 0x17u;  // 00280CD6 mov eax, 0x17
    CallAt(c, 0x002CF220, 0x00280CE0);  // 00280CDB call 0x002CF220
    Push(c, 0x1u);  // 00280CE0 push 0x01
    Push(c, 0x17u);  // 00280CE2 push 0x17
    CallAt(c, 0x002BE5A0, 0x00280CE9);  // 00280CE4 call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00280CE9 add esp, 0x0C
    c.edx = 0x17u;  // 00280CEC mov edx, 0x17
    CallAt(c, 0x002AEBF0, 0x00280CF6);  // 00280CF1 call 0x002AEBF0
    LoadSS(c, 0, R32(c.ebp + c.ebx * 4 + 0x4u));  // 00280CF6 movss xmm0, dword ptr [ebp+ebx*4+0x04]
    SetLow16(c.eax, uint32_t(R16(c.edi + c.ebx * 2 + 0x18u)));  // 00280CFC mov ax, word ptr [edi+ebx*2+0x18]
    ua = (c.eax & 0xFFFF);
    c.xmm[2] = X86Xmm{};  // 00280D04 xorps xmm2, xmm2
    c.xmm[4] = c.xmm[0];  // 00280D07 movaps xmm4, xmm0
    W32(0x928588u, c.edi);  // 00280D0A mov [0x00928588], edi
    c.xmm[0] = c.xmm[2];  // 00280D10 movaps xmm0, xmm2
    if (ua == 0) goto loc_00280D9F;  // 00280D13 jz 0x00280D9F
    c.eax = (c.eax & 0xFFFF);  // 00280D19 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280D1C lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280D1F shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00280D22 add ecx, 0x965CF0
    if (c.ebx == 0) {  // 00280D2A jnz 0x00280D37
        LoadSS(c, 0, R32(0x83EB20u));  // 00280D2C movss xmm0, dword ptr [0x0083EB20]
        c.xmm[4] = c.xmm[0];  // 00280D34 movaps xmm4, xmm0
    }
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280D37 movss xmm3, dword ptr [0x0083EB4C]
    c.xmm[1] = c.xmm[0];  // 00280D3F movaps xmm1, xmm0
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.ecx + 0x24u);  // 00280D42 subss xmm1, [ecx+0x24]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00280D47 movss [esp+0x38], xmm1
    c.eax = R32(c.esp + 0x38u);  // 00280D4D mov eax, [esp+0x38]
    c.eax = c.eax & 0x7FFFFFFFu;  // 00280D51 and eax, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.eax);  // 00280D56 mov [esp+0x20], eax
    LoadSS(c, 1, R32(c.esp + 0x20u));  // 00280D5A movss xmm1, dword ptr [esp+0x20]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00280D60 mulss xmm1, xmm2
    fa = c.xmm[3].f[0]; fb = c.xmm[1].f[0];
    W32(c.ecx + 0x20u, c.xmm[0].u[0]);  // 00280D67 movss [ecx+0x20], xmm0
    W32(c.ecx + 0x1Cu, c.xmm[1].u[0]);  // 00280D6C movss [ecx+0x1C], xmm1
    if (fa > fb) {  // 00280D71 jbe 0x00280D7A
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00280D73 movss [ecx+0x1C], xmm2
        goto loc_00280D8C;  // 00280D78 jmp 0x00280D8C
    }
    LoadSS(c, 1, R32(c.ecx + 0x24u));  // 00280D7A movss xmm1, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[2].f[0]));  // 00280D82 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280D91;  // 00280D86 jp 0x00280D91
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00280D88 mulss xmm0, xmm3
loc_00280D8C:
    W32(c.ecx + 0x24u, c.xmm[0].u[0]);  // 00280D8C movss [ecx+0x24], xmm0
loc_00280D91:
    W32(c.ecx + 0x28u, c.xmm[4].u[0]);  // 00280D91 movss [ecx+0x28], xmm4
    W16(c.ecx + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 00280D96 mov word ptr [ecx+0x02], si
    W16(c.ecx, uint16_t(0x0u));  // 00280D9A mov word ptr [ecx], 0x00
loc_00280D9F:
    Push(c, 0x0u);  // 00280D9F push 0x00
    c.eax = c.ebx;  // 00280DA1 mov eax, ebx
    CallAt(c, 0x002CF220, 0x00280DA8);  // 00280DA3 call 0x002CF220
    Push(c, 0x1u);  // 00280DA8 push 0x01
    Push(c, c.ebx);  // 00280DAA push ebx
    CallAt(c, 0x002BE5A0, 0x00280DB0);  // 00280DAB call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00280DB0 add esp, 0x0C
    c.edx = c.ebx;  // 00280DB3 mov edx, ebx
    CallAt(c, 0x002AEBF0, 0x00280DBA);  // 00280DB5 call 0x002AEBF0
    LoadSS(c, 0, R32(c.ebp + c.ebx * 4 + 0x4u));  // 00280DBA movss xmm0, dword ptr [ebp+ebx*4+0x04]
    SetLow16(c.eax, uint32_t(R16(c.edi + c.ebx * 2 + 0x18u)));  // 00280DC0 mov ax, word ptr [edi+ebx*2+0x18]
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00280DC8 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83066Cu));  // 00280DCE movss xmm0, dword ptr [0x0083066C]
    W32(0x928588u, c.edi);  // 00280DD6 mov [0x00928588], edi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00280DDC movss [esp+0x10], xmm0
    if (ua == 0) {  // 00280DE2 jnz 0x00280DF3
        Push(c, c.edi);  // 00280DE4 push edi
        c.eax = c.ebx;  // 00280DE5 mov eax, ebx
        CallAt(c, 0x002C3ED0, 0x00280DEC);  // 00280DE7 call 0x002C3ED0
        c.esp = c.esp + 0x4u;  // 00280DEC add esp, 0x04
        c.ecx = c.eax;  // 00280DEF mov ecx, eax
        goto loc_00280E02;  // 00280DF1 jmp 0x00280E02
    }
    c.eax = (c.eax & 0xFFFF);  // 00280DF3 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 00280DF6 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 00280DF9 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 00280DFC add ecx, 0x965CF0
loc_00280E02:
    ua = c.ebx;
    LoadSS(c, 1, R32(0x83EB20u));  // 00280E04 movss xmm1, dword ptr [0x0083EB20]
    c.xmm[2] = X86Xmm{};  // 00280E0C xorps xmm2, xmm2
    if (ua == 0) {  // 00280E0F jnz 0x00280E1D
        W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00280E11 movss [esp+0x10], xmm2
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00280E17 movss [esp+0x14], xmm1
    }
    LoadSS(c, 3, R32(0x83EB4Cu));  // 00280E1D movss xmm3, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[1];  // 00280E25 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 00280E28 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00280E2D movss [esp+0x3C], xmm0
    c.edx = R32(c.esp + 0x3Cu);  // 00280E33 mov edx, [esp+0x3C]
    c.edx = c.edx & 0x7FFFFFFFu;  // 00280E37 and edx, 0x7FFFFFFF
    W32(c.esp + 0x20u, c.edx);  // 00280E3D mov [esp+0x20], edx
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00280E41 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x10u));  // 00280E47 mulss xmm0, [esp+0x10]
    fa = c.xmm[3].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 00280E50 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 00280E55 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 00280E5A jbe 0x00280E68
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 00280E5C movss [ecx+0x1C], xmm2
        W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 00280E61 movss [ecx+0x24], xmm1
        goto loc_00280E7B;  // 00280E66 jmp 0x00280E7B
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 00280E68 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 00280E70 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00280E7B;  // 00280E74 jp 0x00280E7B
    W32(c.ecx + 0x24u, c.xmm[3].u[0]);  // 00280E76 movss [ecx+0x24], xmm3
loc_00280E7B:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00280E7B movss xmm0, dword ptr [esp+0x14]
    Push(c, 0x3E99999Au);  // 00280E81 push 0x3E99999A
    c.eax = c.ebx;  // 00280E86 mov eax, ebx
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 00280E88 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 00280E8D mov word ptr [ecx+0x02], si
    W16(c.ecx, uint16_t(0x0u));  // 00280E91 mov word ptr [ecx], 0x00
    CallAt(c, 0x002CF220, 0x00280E9B);  // 00280E96 call 0x002CF220
    Push(c, 0x1u);  // 00280E9B push 0x01
    Push(c, c.ebx);  // 00280E9D push ebx
    CallAt(c, 0x002BE5A0, 0x00280EA3);  // 00280E9E call 0x002BE5A0
    c.esp = c.esp + 0xCu;  // 00280EA3 add esp, 0x0C
    c.edx = c.ebx;  // 00280EA6 mov edx, ebx
    CallAt(c, 0x002AEBF0, 0x00280EAD);  // 00280EA8 call 0x002AEBF0
loc_00280EAD:
    c.ecx = R32(c.esp + 0x44u);  // 00280EAD mov ecx, [esp+0x44]
    c.eax = R32(c.esp + 0x18u);  // 00280EB1 mov eax, [esp+0x18]
    c.edx = uint32_t(R8(c.ecx + 0x2Eu));  // 00280EB5 movzx edx, byte ptr [ecx+0x2E]
    c.eax = c.eax + 1u;  // 00280EB9 inc eax
    ua = c.eax; ub = c.edx;
    W32(c.esp + 0x18u, c.eax);  // 00280EBC mov [esp+0x18], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002808E0;  // 00280EC0 jl 0x002808E0
    c.edi = Pop(c);  // 00280EC6 pop edi
    c.esi = Pop(c);  // 00280EC7 pop esi
loc_00280EC8:
    c.ebp = Pop(c);  // 00280EC8 pop ebp
    c.esp = c.esp + 0x34u;  // 00280EC9 add esp, 0x34
    return Ret(c);  // 00280ECC ret
}

// CG_DrawAdsOverlay (00282620): the scope's picture drawn over the view when aiming through it: the picture placed at the aim point, black bars beside it, and one of five kinds of cross lines
void CG_DrawAdsOverlay(X86Context& c) {
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x34u;  // 00282620 sub esp, 0x34
    LoadSS(c, 3, R32(0x83EB20u));  // 00282623 movss xmm3, dword ptr [0x0083EB20]
    c.ecx = c.esp + 0x20u;  // 0028262B lea ecx, [esp+0x20]
    W32(c.esp + 0x24u, c.xmm[3].u[0]);  // 0028262F movss [esp+0x24], xmm3
    W32(c.esp + 0x28u, c.xmm[3].u[0]);  // 00282635 movss [esp+0x28], xmm3
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 0028263B movss [esp+0x2C], xmm3
    W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 00282641 movss [esp+0x30], xmm3
    CallAt(c, 0x002765F0, 0x0028264C);  // 00282647 call 0x002765F0
    if (c.eax == 0) {  // 0028264E jnz 0x0028266E
        SetLow8(c.eax, uint32_t(R8(0x98AD58u)));  // 00282650 mov al, byte ptr [0x0098AD58]
        if ((c.eax & 0xFF) != 0) {  // 00282657 jz 0x00282667
            W8(0x95F91Fu, uint8_t(0x0u));  // 00282659 mov byte ptr [0x0095F91F], 0x00
            W8(0x98AD58u, uint8_t(0x0u));  // 00282660 mov byte ptr [0x0098AD58], 0x00
        }
        c.xmm[0] = c.xmm[3];  // 00282667 movaps xmm0, xmm3
        c.esp = c.esp + 0x34u;  // 0028266A add esp, 0x34
        return Ret(c);  // 0028266D ret
    }
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 0028266E movss xmm0, dword ptr [esp+0x20]
    Push(c, c.ebx);  // 00282674 push ebx
    Push(c, c.ebp);  // 00282675 push ebp
    c.ebp = R32(0x972ACCu);  // 00282676 mov ebp, [0x00972ACC]
    Push(c, c.esi);  // 0028267C push esi
    Push(c, c.edi);  // 0028267D push edi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0028267E movss [esp+0x40], xmm0
    c.ebx = R32(c.ebp);  // 00282684 mov ebx, [ebp]
    c.esi = c.esp + 0x28u;  // 00282687 lea esi, [esp+0x28]
    c.edi = c.esp + 0x2Cu;  // 0028268B lea edi, [esp+0x2C]
    CallAt(c, 0x0027FF20, 0x00282694);  // 0028268F call 0x0027FF20
    LoadSS(c, 0, R32(0x9758B8u));  // 00282694 movss xmm0, dword ptr [0x009758B8]
    LoadSS(c, 1, R32(c.ebp + 0x63Cu));  // 0028269C movss xmm1, dword ptr [ebp+0x63C]
    LoadSS(c, 2, R32(c.ebp + 0x640u));  // 002826A4 movss xmm2, dword ptr [ebp+0x640]
    c.xmm[3].f[0] = float(int32_t(R32(0x972B98u)));  // 002826AC cvtsi2ss xmm3, [0x00972B98]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002826B4 mulss xmm1, xmm0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x2Cu));  // 002826B8 mulss xmm0, [esp+0x2C]
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 002826BE movss [esp+0x10], xmm1
    LoadSS(c, 1, R32(0x9758BCu));  // 002826C4 movss xmm1, dword ptr [0x009758BC]
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002826CC mulss xmm2, xmm1
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + 0x28u));  // 002826D0 mulss xmm1, [esp+0x28]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002826D6 movss [esp+0x1C], xmm2
    LoadSS(c, 2, R32(0x83EB24u));  // 002826DC movss xmm2, dword ptr [0x0083EB24]
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002826E4 mulss xmm3, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002826E8 addss xmm0, xmm3
    c.xmm[3].f[0] = float(int32_t(R32(0x972B90u)));  // 002826EC cvtsi2ss xmm3, [0x00972B90]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002826F4 addss xmm0, xmm3
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002826F8 movss [esp+0x14], xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x972B9Cu)));  // 002826FE cvtsi2ss xmm0, [0x00972B9C]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00282706 mulss xmm0, xmm2
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0028270A addss xmm1, xmm0
    c.xmm[0].f[0] = float(int32_t(R32(0x972B94u)));  // 0028270E cvtsi2ss xmm0, [0x00972B94]
    c.eax = c.esp + 0x34u;  // 00282716 lea eax, [esp+0x34]
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 0028271A addss xmm1, xmm0
    Push(c, c.eax);  // 0028271E push eax
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0028271F movss [esp+0x1C], xmm1
    CallAt(c, R32(0x92852Cu), 0x0028272B);  // 00282725 call [0x0092852C]
    c.ecx = R32(0x972ACCu);  // 0028272B mov ecx, [0x00972ACC]
    c.edx = R32(c.ecx + 0x634u);  // 00282731 mov edx, [ecx+0x634]
    SetLow8(c.eax, uint32_t(R8(c.edx)));  // 00282737 mov al, byte ptr [edx]
    c.esp = c.esp + 0x4u;  // 00282739 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 0028273E jz 0x002828B8
        x87_push(c, double(F(c.esp + 0x10u)));  // 00282744 fld [esp+0x10]
        c.ecx = R32(c.esp + 0x1Cu);  // 00282748 mov ecx, [esp+0x1C]
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028274C fmul [0x0083EB24]
        c.ebp = R32(c.esp + 0x10u);  // 00282752 mov ebp, [esp+0x10]
        c.eax = c.ebx;  // 00282756 mov eax, ebx
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0xC4u));  // 00282758 imul eax, eax, 0xC4
        c.esi = R32(c.eax + 0x976068u);  // 0028275E mov esi, [eax+0x976068]
        Push(c, c.esi);  // 00282764 push esi
        { uint32_t ea = (uint32_t)(c.esp + 0x18u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00282765 fsubr [esp+0x18]
        Push(c, 0x3F800000u);  // 00282769 push 0x3F800000
        Push(c, 0x3F800000u);  // 0028276E push 0x3F800000
        Push(c, 0x0u);  // 00282773 push 0x00
        FstpF(c, c.esp + 0x34u);  // 00282775 fstp [esp+0x34]
        c.edi = R32(c.esp + 0x34u);  // 00282779 mov edi, [esp+0x34]
        x87_push(c, double(F(c.esp + 0x2Cu)));  // 0028277D fld [esp+0x2C]
        Push(c, 0x0u);  // 00282781 push 0x00
        { uint32_t ea = (uint32_t)(0x83EB24u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00282783 fmul [0x0083EB24]
        Push(c, c.ecx);  // 00282789 push ecx
        Push(c, c.ebp);  // 0028278A push ebp
        { uint32_t ea = (uint32_t)(c.esp + 0x34u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87SubR(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0028278B fsubr [esp+0x34]
        W8(0x98AD58u, uint8_t(0x1u));  // 0028278F mov byte ptr [0x0098AD58], 0x01
        W8(0x95F91Fu, uint8_t(0x1u));  // 00282796 mov byte ptr [0x0095F91F], 0x01
        FstpF(c, c.esp + 0x3Cu);  // 0028279D fstp [esp+0x3C]
        c.edx = R32(c.esp + 0x3Cu);  // 002827A1 mov edx, [esp+0x3C]
        Push(c, c.edx);  // 002827A5 push edx
        Push(c, c.edi);  // 002827A6 push edi
        CallAt(c, R32(0x928530u), 0x002827AD);  // 002827A7 call [0x00928530]
        LoadSS(c, 1, R32(c.esp + 0x48u));  // 002827AD movss xmm1, dword ptr [esp+0x48]
        c.xmm[0] = X86Xmm{};  // 002827B3 xorps xmm0, xmm0
        c.esp = c.esp + 0x24u;  // 002827B6 add esp, 0x24
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002827BC jbe 0x002827EF
            c.xmm[0].f[0] = float(int32_t(R32(0x972B9Cu)));  // 002827BE cvtsi2ss xmm0, [0x00972B9C]
            Push(c, c.esi);  // 002827C6 push esi
            Push(c, 0x3F800000u);  // 002827C7 push 0x3F800000
            Push(c, 0x0u);  // 002827CC push 0x00
            Push(c, 0x0u);  // 002827CE push 0x00
            Push(c, 0x0u);  // 002827D0 push 0x00
            Push(c, c.ecx);  // 002827D2 push ecx
            W32(c.esp, c.xmm[0].u[0]);  // 002827D3 movss [esp], xmm0
            Push(c, c.edi);  // 002827D8 push edi
            Push(c, 0x0u);  // 002827D9 push 0x00
            Push(c, 0x0u);  // 002827DB push 0x00
            CallAt(c, R32(0x928530u), 0x002827E3);  // 002827DD call [0x00928530]
            LoadSS(c, 1, R32(c.esp + 0x48u));  // 002827E3 movss xmm1, dword ptr [esp+0x48]
            c.xmm[0] = X86Xmm{};  // 002827E9 xorps xmm0, xmm0
            c.esp = c.esp + 0x24u;  // 002827EC add esp, 0x24
        }
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x10u));  // 002827EF addss xmm1, [esp+0x10]
        c.xmm[2] = c.xmm[1];  // 002827F5 movaps xmm2, xmm1
        c.xmm[1].f[0] = float(int32_t(R32(0x972B98u)));  // 002827F8 cvtsi2ss xmm1, [0x00972B98]
        fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
        W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 00282803 movss [esp+0x24], xmm2
        if (fa > fb) {  // 00282809 jbe 0x00282844
            c.xmm[0].f[0] = float(int32_t(R32(0x972B9Cu)));  // 0028280B cvtsi2ss xmm0, [0x00972B9C]
            c.eax = R32(c.esp + 0x24u);  // 00282813 mov eax, [esp+0x24]
            Push(c, c.esi);  // 00282817 push esi
            Push(c, 0x3F800000u);  // 00282818 push 0x3F800000
            Push(c, 0x0u);  // 0028281D push 0x00
            Push(c, 0x0u);  // 0028281F push 0x00
            Push(c, 0x0u);  // 00282821 push 0x00
            c.esp = c.esp - 0x8u;  // 00282823 sub esp, 0x08
            W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00282826 movss [esp+0x04], xmm0
            c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 0028282C subss xmm1, xmm2
            W32(c.esp, c.xmm[1].u[0]);  // 00282830 movss [esp], xmm1
            Push(c, 0x0u);  // 00282835 push 0x00
            Push(c, c.eax);  // 00282837 push eax
            CallAt(c, R32(0x928530u), 0x0028283E);  // 00282838 call [0x00928530]
            c.xmm[0] = X86Xmm{};  // 0028283E xorps xmm0, xmm0
            c.esp = c.esp + 0x24u;  // 00282841 add esp, 0x24
        }
        LoadSS(c, 1, R32(c.esp + 0x20u));  // 00282844 movss xmm1, dword ptr [esp+0x20]
        if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 0028284D jbe 0x00282876
            c.ecx = R32(c.esp + 0x20u);  // 0028284F mov ecx, [esp+0x20]
            Push(c, c.esi);  // 00282853 push esi
            Push(c, 0x0u);  // 00282854 push 0x00
            Push(c, 0x3F800000u);  // 00282856 push 0x3F800000
            Push(c, 0x0u);  // 0028285B push 0x00
            Push(c, 0x0u);  // 0028285D push 0x00
            Push(c, c.ecx);  // 0028285F push ecx
            Push(c, c.ebp);  // 00282860 push ebp
            Push(c, 0x0u);  // 00282861 push 0x00
            Push(c, c.edi);  // 00282863 push edi
            CallAt(c, R32(0x928530u), 0x0028286A);  // 00282864 call [0x00928530]
            LoadSS(c, 1, R32(c.esp + 0x44u));  // 0028286A movss xmm1, dword ptr [esp+0x44]
            c.xmm[0] = X86Xmm{};  // 00282870 xorps xmm0, xmm0
            c.esp = c.esp + 0x24u;  // 00282873 add esp, 0x24
        }
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(c.esp + 0x1Cu));  // 00282876 addss xmm1, [esp+0x1C]
        c.xmm[2] = c.xmm[1];  // 0028287C movaps xmm2, xmm1
        c.xmm[1].f[0] = float(int32_t(R32(0x972B9Cu)));  // 0028287F cvtsi2ss xmm1, [0x00972B9C]
        fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
        W32(c.esp + 0x24u, c.xmm[2].u[0]);  // 0028288A movss [esp+0x24], xmm2
        if (!(fa > fb)) goto loc_002828BB;  // 00282890 jbe 0x002828BB
        c.edx = R32(c.esp + 0x24u);  // 00282892 mov edx, [esp+0x24]
        Push(c, c.esi);  // 00282896 push esi
        Push(c, 0x0u);  // 00282897 push 0x00
        Push(c, 0x3F800000u);  // 00282899 push 0x3F800000
        Push(c, 0x0u);  // 0028289E push 0x00
        Push(c, 0x0u);  // 002828A0 push 0x00
        Push(c, c.ecx);  // 002828A2 push ecx
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 002828A3 subss xmm1, xmm2
        W32(c.esp, c.xmm[1].u[0]);  // 002828A7 movss [esp], xmm1
        Push(c, c.ebp);  // 002828AC push ebp
        Push(c, c.edx);  // 002828AD push edx
        Push(c, c.edi);  // 002828AE push edi
        CallAt(c, R32(0x928530u), 0x002828B5);  // 002828AF call [0x00928530]
        c.esp = c.esp + 0x24u;  // 002828B5 add esp, 0x24
    }
    c.xmm[0] = X86Xmm{};  // 002828B8 xorps xmm0, xmm0
loc_002828BB:
    c.ecx = R32(0x972ACCu);  // 002828BB mov ecx, [0x00972ACC]
    c.eax = R32(c.ecx + 0x638u);  // 002828C1 mov eax, [ecx+0x638]
    if (c.eax == 0) goto loc_00282CC6;  // 002828C9 jz 0x00282CC6
    if (c.eax == 0x1u) {  // 002828D2 jnz 0x002829A2
        c.xmm[2].f[0] = float(int32_t(R32(c.ecx + 0x4C4u)));  // 002828D8 cvtsi2ss xmm2, [ecx+0x4C4]
        c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0xC4u));  // 002828E0 imul ebx, ebx, 0xC4
        LoadSS(c, 0, R32(0x9758B8u));  // 002828E6 movss xmm0, dword ptr [0x009758B8]
        c.eax = R32(c.ebx + 0x976060u);  // 002828EE mov eax, [ebx+0x976060]
        c.xmm[4] = c.xmm[2];  // 002828F4 movaps xmm4, xmm2
        Push(c, c.eax);  // 002828F7 push eax
        c.xmm[1] = c.xmm[0];  // 002828F8 movaps xmm1, xmm0
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x30u));  // 002828FB mulss xmm0, [esp+0x30]
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 00282901 mulss xmm1, xmm2
        LoadSS(c, 2, R32(0x9758BCu));  // 00282905 movss xmm2, dword ptr [0x009758BC]
        c.xmm[3] = c.xmm[2];  // 0028290D movaps xmm3, xmm2
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + 0x2Cu));  // 00282910 mulss xmm2, [esp+0x2C]
        c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[4].f[0]);  // 00282916 mulss xmm3, xmm4
        c.xmm[4].f[0] = float(int32_t(R32(0x972B9Cu)));  // 0028291A cvtsi2ss xmm4, [0x00972B9C]
        Push(c, 0x3F800000u);  // 00282922 push 0x3F800000
        Push(c, 0x3F800000u);  // 00282927 push 0x3F800000
        c.xmm[4].f[0] = c.xmm[4].f[0] - c.xmm[3].f[0];  // 0028292C subss xmm4, xmm3
        W32(c.esp + 0x30u, c.xmm[3].u[0]);  // 00282930 movss [esp+0x30], xmm3
        LoadSS(c, 3, R32(0x83EB24u));  // 00282936 movss xmm3, dword ptr [0x0083EB24]
        c.ecx = R32(c.esp + 0x30u);  // 0028293E mov ecx, [esp+0x30]
        Push(c, 0x0u);  // 00282942 push 0x00
        c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[3].f[0]);  // 00282944 mulss xmm4, xmm3
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00282948 addss xmm4, xmm2
        c.xmm[2].f[0] = float(int32_t(R32(0x972B94u)));  // 0028294C cvtsi2ss xmm2, [0x00972B94]
        c.xmm[4].f[0] = AddSS(c.xmm[4].f[0], c.xmm[2].f[0]);  // 00282954 addss xmm4, xmm2
        c.xmm[2].f[0] = float(int32_t(R32(0x972B98u)));  // 00282958 cvtsi2ss xmm2, [0x00972B98]
        Push(c, 0x0u);  // 00282960 push 0x00
        W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 00282962 movss [esp+0x34], xmm1
        c.edx = R32(c.esp + 0x34u);  // 00282968 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0028296C push ecx
        c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 0028296D subss xmm2, xmm1
        Push(c, c.edx);  // 00282971 push edx
        c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[3].f[0]);  // 00282972 mulss xmm2, xmm3
        c.esp = c.esp - 0x8u;  // 00282976 sub esp, 0x08
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 00282979 addss xmm2, xmm0
        c.xmm[0].f[0] = float(int32_t(R32(0x972B90u)));  // 0028297D cvtsi2ss xmm0, [0x00972B90]
        W32(c.esp + 0x4u, c.xmm[4].u[0]);  // 00282985 movss [esp+0x04], xmm4
        c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 0028298B addss xmm2, xmm0
        W32(c.esp, c.xmm[2].u[0]);  // 0028298F movss [esp], xmm2
        CallAt(c, R32(0x928530u), 0x0028299A);  // 00282994 call [0x00928530]
        c.esp = c.esp + 0x24u;  // 0028299A add esp, 0x24
        goto loc_00282CC6;  // 0028299D jmp 0x00282CC6
    }
    if (c.eax == 0x2u) {  // 002829A5 jnz 0x00282AC5
        c.eax = c.esp + 0x34u;  // 002829AB lea eax, [esp+0x34]
        Push(c, c.eax);  // 002829AF push eax
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002829B0 movss [esp+0x40], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002829B6 movss [esp+0x3C], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 002829BC movss [esp+0x38], xmm0
        CallAt(c, R32(0x92852Cu), 0x002829C8);  // 002829C2 call [0x0092852C]
        c.ecx = R32(0x975C40u);  // 002829C8 mov ecx, [0x00975C40]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 002829CE movss xmm0, dword ptr [esp+0x20]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 002829D4 mulss xmm0, [0x0083EC18]
        c.edx = R32(c.esp + 0x1Cu);  // 002829DC mov edx, [esp+0x1C]
        c.esp = c.esp + 0x4u;  // 002829E0 add esp, 0x04
        Push(c, c.ecx);  // 002829E3 push ecx
        Push(c, 0x3F800000u);  // 002829E4 push 0x3F800000
        Push(c, 0x3F800000u);  // 002829E9 push 0x3F800000
        Push(c, 0x0u);  // 002829EE push 0x00
        Push(c, 0x0u);  // 002829F0 push 0x00
        Push(c, c.ecx);  // 002829F2 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 002829F3 movss [esp], xmm0
        LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002829F8 movss xmm0, dword ptr [esp+0x2C]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 002829FE subss xmm0, [0x0083EB20]
        Push(c, 0x40400000u);  // 00282A06 push 0x40400000
        Push(c, c.edx);  // 00282A0B push edx
        Push(c, c.ecx);  // 00282A0C push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00282A0D movss [esp], xmm0
        CallAt(c, R32(0x928530u), 0x00282A18);  // 00282A12 call [0x00928530]
        x87_push(c, double(F(c.esp + 0x34u)));  // 00282A18 fld [esp+0x34]
        { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00282A1C fmul [0x0083EB58]
        c.eax = R32(0x975C44u);  // 00282A22 mov eax, [0x00975C44]
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 00282A27 movss xmm0, dword ptr [esp+0x34]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 00282A2D mulss xmm0, [0x0083EC18]
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 00282A35 movss xmm1, dword ptr [esp+0x38]
        FstpF(c, c.esp + 0x48u);  // 00282A3B fstp [esp+0x48]
        x87_push(c, double(F(c.esp + 0x3Cu)));  // 00282A3F fld [esp+0x3C]
        c.esi = R32(c.esp + 0x48u);  // 00282A43 mov esi, [esp+0x48]
        { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00282A47 fsub [0x0083EB20]
        c.esp = c.esp + 0x24u;  // 00282A4D add esp, 0x24
        Push(c, c.eax);  // 00282A50 push eax
        Push(c, 0x3F800000u);  // 00282A51 push 0x3F800000
        Push(c, 0x3F800000u);  // 00282A56 push 0x3F800000
        FstpF(c, c.esp + 0x2Cu);  // 00282A5B fstp [esp+0x2C]
        c.edi = R32(c.esp + 0x2Cu);  // 00282A5F mov edi, [esp+0x2C]
        Push(c, 0x0u);  // 00282A63 push 0x00
        Push(c, 0x0u);  // 00282A65 push 0x00
        Push(c, 0x40400000u);  // 00282A67 push 0x40400000
        Push(c, c.esi);  // 00282A6C push esi
        Push(c, c.edi);  // 00282A6D push edi
        Push(c, c.ecx);  // 00282A6E push ecx
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00282A6F subss xmm1, xmm0
        W32(c.esp, c.xmm[1].u[0]);  // 00282A73 movss [esp], xmm1
        CallAt(c, R32(0x928530u), 0x00282A7E);  // 00282A78 call [0x00928530]
        c.ecx = R32(0x975C44u);  // 00282A7E mov ecx, [0x00975C44]
        LoadSS(c, 0, R32(c.esp + 0x34u));  // 00282A84 movss xmm0, dword ptr [esp+0x34]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00282A8A mulss xmm0, [0x0083ED2C]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 00282A92 addss xmm0, [esp+0x38]
        c.esp = c.esp + 0x24u;  // 00282A98 add esp, 0x24
        Push(c, c.ecx);  // 00282A9B push ecx
        Push(c, 0x3F800000u);  // 00282A9C push 0x3F800000
        Push(c, 0x3F800000u);  // 00282AA1 push 0x3F800000
        Push(c, 0x0u);  // 00282AA6 push 0x00
        Push(c, 0x0u);  // 00282AA8 push 0x00
        Push(c, 0x40400000u);  // 00282AAA push 0x40400000
        Push(c, c.esi);  // 00282AAF push esi
        Push(c, c.edi);  // 00282AB0 push edi
        Push(c, c.ecx);  // 00282AB1 push ecx
        W32(c.esp, c.xmm[0].u[0]);  // 00282AB2 movss [esp], xmm0
        CallAt(c, R32(0x928530u), 0x00282ABD);  // 00282AB7 call [0x00928530]
        c.esp = c.esp + 0x24u;  // 00282ABD add esp, 0x24
        goto loc_00282CC6;  // 00282AC0 jmp 0x00282CC6
    }
    if (c.eax == 0x3u) {  // 00282AC8 jnz 0x00282BB0
        c.edx = c.esp + 0x34u;  // 00282ACE lea edx, [esp+0x34]
        Push(c, c.edx);  // 00282AD2 push edx
        W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00282AD3 movss [esp+0x40], xmm0
        W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00282AD9 movss [esp+0x3C], xmm0
        W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00282ADF movss [esp+0x38], xmm0
        CallAt(c, R32(0x92852Cu), 0x00282AEB);  // 00282AE5 call [0x0092852C]
        LoadSS(c, 0, R32(c.esp + 0x20u));  // 00282AEB movss xmm0, dword ptr [esp+0x20]
        c.eax = R32(0x975C40u);  // 00282AF1 mov eax, [0x00975C40]
        c.esp = c.esp + 0x4u;  // 00282AF6 add esp, 0x04
        Push(c, 0x3F800000u);  // 00282AF9 push 0x3F800000
        Push(c, 0x3F800000u);  // 00282AFE push 0x3F800000
        Push(c, 0x0u);  // 00282B03 push 0x00
        Push(c, 0x0u);  // 00282B05 push 0x00
        c.xmm[1] = c.xmm[0];  // 00282B07 movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F0E8u));  // 00282B0A mulss xmm1, [0x0083F0E8]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 00282B12 mulss xmm0, [0x0083EC18]
        Push(c, c.ecx);  // 00282B1A push ecx
        W32(c.esp, c.xmm[1].u[0]);  // 00282B1B movss [esp], xmm1
        LoadSS(c, 1, R32(c.esp + 0x2Cu));  // 00282B20 movss xmm1, dword ptr [esp+0x2C]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00282B26 subss xmm1, xmm0
        LoadSS(c, 0, R32(c.esp + 0x28u));  // 00282B2A movss xmm0, dword ptr [esp+0x28]
        c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00282B30 subss xmm0, [0x0083EB20]
        Push(c, 0x40400000u);  // 00282B38 push 0x40400000
        c.esp = c.esp - 0x8u;  // 00282B3D sub esp, 0x08
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00282B40 movss [esp+0x04], xmm1
        W32(c.esp, c.xmm[0].u[0]);  // 00282B46 movss [esp], xmm0
        CallAt(c, 0x00234B50, 0x00282B50);  // 00282B4B call 0x00234B50
        LoadSS(c, 0, R32(c.esp + 0x30u));  // 00282B50 movss xmm0, dword ptr [esp+0x30]
        c.esp = c.esp + 0x20u;  // 00282B56 add esp, 0x20
        Push(c, 0x3F800000u);  // 00282B59 push 0x3F800000
        Push(c, 0x3F800000u);  // 00282B5E push 0x3F800000
        Push(c, 0x0u);  // 00282B63 push 0x00
        Push(c, 0x0u);  // 00282B65 push 0x00
        Push(c, 0x40400000u);  // 00282B67 push 0x40400000
        c.esp = c.esp - 0xCu;  // 00282B6C sub esp, 0x0C
        c.xmm[1] = c.xmm[0];  // 00282B6F movaps xmm1, xmm0
        c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(0x83F0E8u));  // 00282B72 mulss xmm1, [0x0083F0E8]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 00282B7A mulss xmm0, [0x0083EC18]
        W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00282B82 movss [esp+0x08], xmm1
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 00282B88 movss xmm1, dword ptr [esp+0x38]
        c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB20u);  // 00282B8E subss xmm1, [0x0083EB20]
        W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00282B96 movss [esp+0x04], xmm1
        LoadSS(c, 1, R32(c.esp + 0x34u));  // 00282B9C movss xmm1, dword ptr [esp+0x34]
        c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00282BA2 subss xmm1, xmm0
        W32(c.esp, c.xmm[1].u[0]);  // 00282BA6 movss [esp], xmm1
        goto loc_00282CB9;  // 00282BAB jmp 0x00282CB9
    }
    if (c.eax != 0x4u) goto loc_00282CC6;  // 00282BB3 jnz 0x00282CC6
    c.eax = c.esp + 0x34u;  // 00282BB9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00282BBD push eax
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00282BBE movss [esp+0x40], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00282BC4 movss [esp+0x3C], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00282BCA movss [esp+0x38], xmm0
    CallAt(c, R32(0x92852Cu), 0x00282BD6);  // 00282BD0 call [0x0092852C]
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 00282BD6 movss xmm0, dword ptr [esp+0x20]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 00282BDC mulss xmm0, [0x0083EC18]
    c.eax = R32(0x975C40u);  // 00282BE4 mov eax, [0x00975C40]
    c.esp = c.esp + 0x4u;  // 00282BE9 add esp, 0x04
    Push(c, 0x3F800000u);  // 00282BEC push 0x3F800000
    Push(c, 0x3F800000u);  // 00282BF1 push 0x3F800000
    Push(c, 0x0u);  // 00282BF6 push 0x00
    Push(c, 0x0u);  // 00282BF8 push 0x00
    Push(c, c.ecx);  // 00282BFA push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00282BFB mov ecx, [esp+0x2C]
    W32(c.esp, c.xmm[0].u[0]);  // 00282BFF movss [esp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 00282C04 movss xmm0, dword ptr [esp+0x28]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB20u);  // 00282C0A subss xmm0, [0x0083EB20]
    Push(c, 0x40400000u);  // 00282C12 push 0x40400000
    Push(c, c.ecx);  // 00282C17 push ecx
    Push(c, c.ecx);  // 00282C18 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00282C19 movss [esp], xmm0
    CallAt(c, 0x00234B50, 0x00282C23);  // 00282C1E call 0x00234B50
    x87_push(c, double(F(c.esp + 0x30u)));  // 00282C23 fld [esp+0x30]
    { uint32_t ea = (uint32_t)(0x83EB58u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Mul(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00282C27 fmul [0x0083EB58]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00282C2D movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EC18u));  // 00282C33 mulss xmm0, [0x0083EC18]
    LoadSS(c, 1, R32(c.esp + 0x34u));  // 00282C3B movss xmm1, dword ptr [esp+0x34]
    c.eax = R32(0x975C44u);  // 00282C41 mov eax, [0x00975C44]
    FstpF(c, c.esp + 0x44u);  // 00282C46 fstp [esp+0x44]
    x87_push(c, double(F(c.esp + 0x38u)));  // 00282C4A fld [esp+0x38]
    c.esi = R32(c.esp + 0x44u);  // 00282C4E mov esi, [esp+0x44]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Sub(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 00282C52 fsub [0x0083EB20]
    c.esp = c.esp + 0x20u;  // 00282C58 add esp, 0x20
    Push(c, 0x3F800000u);  // 00282C5B push 0x3F800000
    Push(c, 0x3F800000u);  // 00282C60 push 0x3F800000
    Push(c, 0x0u);  // 00282C65 push 0x00
    FstpF(c, c.esp + 0x2Cu);  // 00282C67 fstp [esp+0x2C]
    c.edi = R32(c.esp + 0x2Cu);  // 00282C6B mov edi, [esp+0x2C]
    Push(c, 0x0u);  // 00282C6F push 0x00
    Push(c, 0x40400000u);  // 00282C71 push 0x40400000
    Push(c, c.esi);  // 00282C76 push esi
    Push(c, c.edi);  // 00282C77 push edi
    Push(c, c.ecx);  // 00282C78 push ecx
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 00282C79 subss xmm1, xmm0
    W32(c.esp, c.xmm[1].u[0]);  // 00282C7D movss [esp], xmm1
    CallAt(c, 0x00234B50, 0x00282C87);  // 00282C82 call 0x00234B50
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 00282C87 movss xmm0, dword ptr [esp+0x30]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83ED2Cu));  // 00282C8D mulss xmm0, [0x0083ED2C]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x34u));  // 00282C95 addss xmm0, [esp+0x34]
    c.esp = c.esp + 0x20u;  // 00282C9B add esp, 0x20
    Push(c, 0x3F800000u);  // 00282C9E push 0x3F800000
    Push(c, 0x3F800000u);  // 00282CA3 push 0x3F800000
    Push(c, 0x0u);  // 00282CA8 push 0x00
    Push(c, 0x0u);  // 00282CAA push 0x00
    Push(c, 0x40400000u);  // 00282CAC push 0x40400000
    Push(c, c.esi);  // 00282CB1 push esi
    Push(c, c.edi);  // 00282CB2 push edi
    Push(c, c.ecx);  // 00282CB3 push ecx
    W32(c.esp, c.xmm[0].u[0]);  // 00282CB4 movss [esp], xmm0
loc_00282CB9:
    c.eax = R32(0x975C44u);  // 00282CB9 mov eax, [0x00975C44]
    CallAt(c, 0x00234B50, 0x00282CC3);  // 00282CBE call 0x00234B50
    c.esp = c.esp + 0x20u;  // 00282CC3 add esp, 0x20
loc_00282CC6:
    Push(c, 0x0u);  // 00282CC6 push 0x00
    CallAt(c, R32(0x92852Cu), 0x00282CCE);  // 00282CC8 call [0x0092852C]
    LoadSS(c, 0, R32(0x83EB20u));  // 00282CCE movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x34u);  // 00282CD6 subss xmm0, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 00282CDC add esp, 0x04
    c.edi = Pop(c);  // 00282CDF pop edi
    c.esi = Pop(c);  // 00282CE0 pop esi
    c.ebp = Pop(c);  // 00282CE1 pop ebp
    c.ebx = Pop(c);  // 00282CE2 pop ebx
    c.esp = c.esp + 0x34u;  // 00282CE3 add esp, 0x34
    return Ret(c);  // 00282CE6 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002808B0) { decomp::CG_PlayViewWeaponAnim(ctx); }
DECOMP_FUNC(00282620) { decomp::CG_DrawAdsOverlay(ctx); }
