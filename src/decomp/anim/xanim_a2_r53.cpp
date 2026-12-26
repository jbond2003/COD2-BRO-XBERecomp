// anim / xanim, agent 2 round 53: large functions of docs/decomp/LARGE.md, instruction by instruction, drafted by
// tools/decomp/draft.py (each line keeps the instruction it comes from): the same registers, pushes and return addresses as
// the game. How each was checked is in its row of the batch table.
#include <cmath>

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

// AnimTree_CalcRootDelta_r (002E67D0): (an anim node, a time span, the result) how far a node moves the root: a leaf from its key frames, a group as the weighted blend of its children's turn and move (Quat_Slerp), itself again for each child
void AnimTree_CalcRootDelta_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E67D0 push ebp
    c.ebp = c.esp;  // 002E67D1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E67D3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0xB4u;  // 002E67D6 sub esp, 0xB4
    c.eax = R32(c.ebp + 0x8u);  // 002E67DC mov eax, [ebp+0x08]
    c.edx = R32(c.eax + 0x8u);  // 002E67DF mov edx, [eax+0x08]
    c.ecx = R32(c.edx + 0x4u);  // 002E67E2 mov ecx, [edx+0x04]
    c.edx = c.edx + 0x4u;  // 002E67E5 add edx, 0x04
    Push(c, c.ebx);  // 002E67E8 push ebx
    Push(c, c.esi);  // 002E67E9 push esi
    c.esi = R32(0x92980Cu);  // 002E67EA mov esi, [0x0092980C]
    W32(c.esp + 0x18u, c.ecx);  // 002E67F0 mov [esp+0x18], ecx
    c.ecx = R32(c.ebp + 0xCu);  // 002E67F4 mov ecx, [ebp+0x0C]
    Push(c, c.edi);  // 002E67F7 push edi
    W32(c.esp + 0x5Cu, c.edx);  // 002E67F8 mov [esp+0x5C], edx
    c.esp = c.esp;  // 002E67FC lea esp, [esp]
loc_002E6800:
    ua = c.ecx; ub = R32(c.esp + 0x1Cu);
    c.eax = c.ecx;  // 002E6804 mov eax, ecx
    if (ua >= ub) {  // 002E6806 jb 0x002E680A
        c.eax = 0u;  // 002E6808 xor eax, eax
    }
    c.edi = R32(c.edx + 0x4u);  // 002E680A mov edi, [edx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002E680D imul eax, eax, 0x38
    c.eax = c.eax + c.edi;  // 002E6810 add eax, edi
    c.ebx = c.eax;  // 002E6812 mov ebx, eax
    c.edx = uint32_t(R16(c.ebx + 0x20u));  // 002E6814 movzx edx, word ptr [ebx+0x20]
    ua = c.edx;
    W32(c.esp + 0x18u, c.ebx);  // 002E681A mov [esp+0x18], ebx
    if (ua == 0) goto loc_002E68DA;  // 002E681E jz 0x002E68DA
    c.edi = 0u;  // 002E6824 xor edi, edi
loc_002E6826:
    if (int32_t(c.edi) >= int32_t(c.edx)) goto loc_002E6D6D;  // 002E6828 jnl 0x002E6D6D
    c.eax = uint32_t(R16(c.ebx + 0x36u));  // 002E682E movzx eax, word ptr [ebx+0x36]
    c.ecx = R32(c.ebp + 0x8u);  // 002E6832 mov ecx, [ebp+0x08]
    c.eax = c.eax + c.edi;  // 002E6835 add eax, edi
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.eax * 2 + 0x18u)));  // 002E6837 mov ax, word ptr [ecx+eax*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E686B;  // 002E683F jz 0x002E686B
    c.eax = (c.eax & 0xFFFF);  // 002E6841 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E6844 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E6847 shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E684A add eax, 0x965D00
    if (c.esi == 0) {  // 002E6851 jnz 0x002E685A
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E6853 movss xmm0, dword ptr [eax+0x14]
        goto loc_002E685F;  // 002E6858 jmp 0x002E685F
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E685A movss xmm0, dword ptr [eax+0x10]
loc_002E685F:
    c.xmm[1] = X86Xmm{};  // 002E685F xorps xmm1, xmm1
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E6865 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E686E;  // 002E6869 jp 0x002E686E
loc_002E686B:
    c.edi = c.edi + 1u;  // 002E686B inc edi
    goto loc_002E6826;  // 002E686C jmp 0x002E6826
loc_002E686E:
    c.ecx = c.edi + 0x1u;  // 002E686E lea ecx, [edi+0x01]
    ua = c.ecx; ub = c.edx;
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002E6873 movss [esp+0x20], xmm0
    W32(c.esp + 0x80u, c.edi);  // 002E6879 mov [esp+0x80], edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002E68CB;  // 002E6880 jnl 0x002E68CB
    c.edx = uint32_t(R16(c.ebx + 0x36u));  // 002E6882 movzx edx, word ptr [ebx+0x36]
    c.eax = R32(c.ebp + 0x8u);  // 002E6886 mov eax, [ebp+0x08]
    c.edx = c.edx + c.ecx;  // 002E6889 add edx, ecx
    c.edx = c.eax + c.edx * 2 + 0x18u;  // 002E688B lea edx, [eax+edx*2+0x18]
loc_002E6890:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002E6890 mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E68BF;  // 002E6896 jz 0x002E68BF
    c.eax = (c.eax & 0xFFFF);  // 002E6898 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E689B lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E689E shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E68A1 add eax, 0x965D00
    if (c.esi == 0) {  // 002E68A8 jnz 0x002E68B1
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E68AA movss xmm0, dword ptr [eax+0x14]
        goto loc_002E68B6;  // 002E68AF jmp 0x002E68B6
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E68B1 movss xmm0, dword ptr [eax+0x10]
loc_002E68B6:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E68B9 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6934;  // 002E68BD jp 0x002E6934
loc_002E68BF:
    c.eax = uint32_t(R16(c.ebx + 0x20u));  // 002E68BF movzx eax, word ptr [ebx+0x20]
    c.ecx = c.ecx + 1u;  // 002E68C3 inc ecx
    c.edx = c.edx + 0x2u;  // 002E68C4 add edx, 0x02
    if (int32_t(c.ecx) < int32_t(c.eax)) goto loc_002E6890;  // 002E68C9 jl 0x002E6890
loc_002E68CB:
    c.ecx = uint32_t(R16(c.ebx + 0x36u));  // 002E68CB movzx ecx, word ptr [ebx+0x36]
    c.edx = R32(c.esp + 0x5Cu);  // 002E68CF mov edx, [esp+0x5C]
    c.ecx = c.ecx + c.edi;  // 002E68D3 add ecx, edi
    goto loc_002E6800;  // 002E68D5 jmp 0x002E6800
loc_002E68DA:
    c.edx = R32(c.ebp + 0x8u);  // 002E68DA mov edx, [ebp+0x08]
    SetLow16(c.ecx, uint32_t(R16(c.edx + c.ecx * 2 + 0x18u)));  // 002E68DD mov cx, word ptr [edx+ecx*2+0x18]
    if ((c.ecx & 0xFFFF) == 0) goto loc_002E6D6D;  // 002E68E5 jz 0x002E6D6D
    c.eax = (c.ecx & 0xFFFF);  // 002E68EB movzx eax, cx
    SetLow8(c.ecx, uint32_t(R8(0x929CC8u)));  // 002E68EE mov cl, byte ptr [0x00929CC8]
    c.eax = c.eax + c.eax * 2;  // 002E68F4 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E68F7 shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E68FA add eax, 0x965D00
    ua = (c.ecx & 0xFF);
    c.ecx = R32(c.ebp + 0x10u);  // 002E6901 mov ecx, [ebp+0x10]
    if (ua != 0) {  // 002E6904 jz 0x002E691B
        c.eax = R32(c.eax);  // 002E6906 mov eax, [eax]
        Push(c, c.eax);  // 002E6908 push eax
        Push(c, c.ecx);  // 002E6909 push ecx
        c.eax = c.ebx;  // 002E690A mov eax, ebx
        CallAt(c, 0x002E4570, 0x002E6911);  // 002E690C call 0x002E4570
        c.esp = c.esp + 0x8u;  // 002E6911 add esp, 0x08
        c.edi = Pop(c);  // 002E6914 pop edi
        c.esi = Pop(c);  // 002E6915 pop esi
        c.ebx = Pop(c);  // 002E6916 pop ebx
        c.esp = c.ebp;  // 002E6917 mov esp, ebp
        c.ebp = Pop(c);  // 002E6919 pop ebp
        return Ret(c);  // 002E691A ret
    }
    c.edx = R32(c.eax);  // 002E691B mov edx, [eax]
    c.eax = R32(c.eax + 0x4u);  // 002E691D mov eax, [eax+0x04]
    Push(c, c.edx);  // 002E6920 push edx
    Push(c, c.eax);  // 002E6921 push eax
    Push(c, c.ecx);  // 002E6922 push ecx
    c.eax = c.ebx;  // 002E6923 mov eax, ebx
    CallAt(c, 0x002E4650, 0x002E692A);  // 002E6925 call 0x002E4650
    c.esp = c.esp + 0xCu;  // 002E692A add esp, 0x0C
    c.edi = Pop(c);  // 002E692D pop edi
    c.esi = Pop(c);  // 002E692E pop esi
    c.ebx = Pop(c);  // 002E692F pop ebx
    c.esp = c.ebp;  // 002E6930 mov esp, ebp
    c.ebp = Pop(c);  // 002E6932 pop ebp
    return Ret(c);  // 002E6933 ret
loc_002E6934:
    c.edx = R32(c.esp + 0x18u);  // 002E6934 mov edx, [esp+0x18]
    c.eax = uint32_t(R16(c.edx + 0x20u));  // 002E6938 movzx eax, word ptr [edx+0x20]
    W32(c.esp + 0x84u, c.ecx);  // 002E693C mov [esp+0x84], ecx
    c.ecx = c.ecx + 1u;  // 002E6943 inc ecx
    c.edx = c.eax;  // 002E6944 mov edx, eax
    c.edx = c.edx - c.ecx;  // 002E6946 sub edx, ecx
    ua = c.edx; ub = 0x4u;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002E694B movss [esp+0x24], xmm0
    c.ebx = 0x2u;  // 002E6951 mov ebx, 0x02
    if (int32_t(ua) < int32_t(ub)) goto loc_002E6A7E;  // 002E6956 jl 0x002E6A7E
    c.edi = c.eax - 0x3u;  // 002E695C lea edi, [eax-0x03]
    c.eax = R32(c.esp + 0x18u);  // 002E695F mov eax, [esp+0x18]
    c.edx = uint32_t(R16(c.eax + 0x36u));  // 002E6963 movzx edx, word ptr [eax+0x36]
    c.eax = R32(c.ebp + 0x8u);  // 002E6967 mov eax, [ebp+0x08]
    c.edx = c.edx + c.ecx;  // 002E696A add edx, ecx
    c.edx = c.eax + c.edx * 2 + 0x1Au;  // 002E696C lea edx, [eax+edx*2+0x1A]
loc_002E6970:
    SetLow16(c.eax, uint32_t(R16(c.edx - 0x2u)));  // 002E6970 mov ax, word ptr [edx-0x02]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E69AE;  // 002E6977 jz 0x002E69AE
    c.eax = (c.eax & 0xFFFF);  // 002E6979 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E697C lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E697F shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E6982 add eax, 0x965D00
    if (c.esi == 0) {  // 002E6989 jnz 0x002E6992
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E698B movss xmm0, dword ptr [eax+0x14]
        goto loc_002E6997;  // 002E6990 jmp 0x002E6997
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E6992 movss xmm0, dword ptr [eax+0x10]
loc_002E6997:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E699A lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E69AE;  // 002E699E jnp 0x002E69AE
    W32(c.esp + c.ebx * 4 + 0x20u, c.xmm[0].u[0]);  // 002E69A0 movss [esp+ebx*4+0x20], xmm0
    W32(c.esp + c.ebx * 4 + 0x80u, c.ecx);  // 002E69A6 mov [esp+ebx*4+0x80], ecx
    c.ebx = c.ebx + 1u;  // 002E69AD inc ebx
loc_002E69AE:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002E69AE mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E69EE;  // 002E69B4 jz 0x002E69EE
    c.eax = (c.eax & 0xFFFF);  // 002E69B6 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E69B9 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E69BC shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E69BF add eax, 0x965D00
    if (c.esi == 0) {  // 002E69C6 jnz 0x002E69CF
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E69C8 movss xmm0, dword ptr [eax+0x14]
        goto loc_002E69D4;  // 002E69CD jmp 0x002E69D4
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E69CF movss xmm0, dword ptr [eax+0x10]
loc_002E69D4:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E69D7 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E69EE;  // 002E69DB jnp 0x002E69EE
    c.eax = c.ecx + 0x1u;  // 002E69DD lea eax, [ecx+0x01]
    W32(c.esp + c.ebx * 4 + 0x20u, c.xmm[0].u[0]);  // 002E69E0 movss [esp+ebx*4+0x20], xmm0
    W32(c.esp + c.ebx * 4 + 0x80u, c.eax);  // 002E69E6 mov [esp+ebx*4+0x80], eax
    c.ebx = c.ebx + 1u;  // 002E69ED inc ebx
loc_002E69EE:
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x2u)));  // 002E69EE mov ax, word ptr [edx+0x02]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E6A2F;  // 002E69F5 jz 0x002E6A2F
    c.eax = (c.eax & 0xFFFF);  // 002E69F7 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E69FA lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E69FD shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E6A00 add eax, 0x965D00
    if (c.esi == 0) {  // 002E6A07 jnz 0x002E6A10
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E6A09 movss xmm0, dword ptr [eax+0x14]
        goto loc_002E6A15;  // 002E6A0E jmp 0x002E6A15
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E6A10 movss xmm0, dword ptr [eax+0x10]
loc_002E6A15:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E6A18 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6A2F;  // 002E6A1C jnp 0x002E6A2F
    c.eax = c.ecx + 0x2u;  // 002E6A1E lea eax, [ecx+0x02]
    W32(c.esp + c.ebx * 4 + 0x20u, c.xmm[0].u[0]);  // 002E6A21 movss [esp+ebx*4+0x20], xmm0
    W32(c.esp + c.ebx * 4 + 0x80u, c.eax);  // 002E6A27 mov [esp+ebx*4+0x80], eax
    c.ebx = c.ebx + 1u;  // 002E6A2E inc ebx
loc_002E6A2F:
    SetLow16(c.eax, uint32_t(R16(c.edx + 0x4u)));  // 002E6A2F mov ax, word ptr [edx+0x04]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E6A70;  // 002E6A36 jz 0x002E6A70
    c.eax = (c.eax & 0xFFFF);  // 002E6A38 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E6A3B lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E6A3E shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E6A41 add eax, 0x965D00
    if (c.esi == 0) {  // 002E6A48 jnz 0x002E6A51
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E6A4A movss xmm0, dword ptr [eax+0x14]
        goto loc_002E6A56;  // 002E6A4F jmp 0x002E6A56
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E6A51 movss xmm0, dword ptr [eax+0x10]
loc_002E6A56:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E6A59 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6A70;  // 002E6A5D jnp 0x002E6A70
    c.eax = c.ecx + 0x3u;  // 002E6A5F lea eax, [ecx+0x03]
    W32(c.esp + c.ebx * 4 + 0x20u, c.xmm[0].u[0]);  // 002E6A62 movss [esp+ebx*4+0x20], xmm0
    W32(c.esp + c.ebx * 4 + 0x80u, c.eax);  // 002E6A68 mov [esp+ebx*4+0x80], eax
    c.ebx = c.ebx + 1u;  // 002E6A6F inc ebx
loc_002E6A70:
    c.ecx = c.ecx + 0x4u;  // 002E6A70 add ecx, 0x04
    c.edx = c.edx + 0x8u;  // 002E6A73 add edx, 0x08
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002E6970;  // 002E6A78 jl 0x002E6970
loc_002E6A7E:
    c.edx = R32(c.esp + 0x18u);  // 002E6A7E mov edx, [esp+0x18]
    c.edi = uint32_t(R16(c.edx + 0x20u));  // 002E6A82 movzx edi, word ptr [edx+0x20]
    if (int32_t(c.ecx) >= int32_t(c.edi)) goto loc_002E6AE5;  // 002E6A88 jnl 0x002E6AE5
    c.eax = c.edx;  // 002E6A8A mov eax, edx
    c.edx = uint32_t(R16(c.eax + 0x36u));  // 002E6A8C movzx edx, word ptr [eax+0x36]
    c.eax = R32(c.ebp + 0x8u);  // 002E6A90 mov eax, [ebp+0x08]
    c.edx = c.edx + c.ecx;  // 002E6A93 add edx, ecx
    c.edx = c.eax + c.edx * 2 + 0x18u;  // 002E6A95 lea edx, [eax+edx*2+0x18]
    c.esp = c.esp;  // 002E6A99 lea esp, [esp]
loc_002E6AA0:
    SetLow16(c.eax, uint32_t(R16(c.edx)));  // 002E6AA0 mov ax, word ptr [edx]
    if ((c.eax & 0xFFFF) == 0) goto loc_002E6ADD;  // 002E6AA6 jz 0x002E6ADD
    c.eax = (c.eax & 0xFFFF);  // 002E6AA8 movzx eax, ax
    c.eax = c.eax + c.eax * 2;  // 002E6AAB lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002E6AAE shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002E6AB1 add eax, 0x965D00
    if (c.esi == 0) {  // 002E6AB8 jnz 0x002E6AC1
        LoadSS(c, 0, R32(c.eax + 0x14u));  // 002E6ABA movss xmm0, dword ptr [eax+0x14]
        goto loc_002E6AC6;  // 002E6ABF jmp 0x002E6AC6
    }
    LoadSS(c, 0, R32(c.eax + 0x10u));  // 002E6AC1 movss xmm0, dword ptr [eax+0x10]
loc_002E6AC6:
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[1].f[0]));  // 002E6AC9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002E6ADD;  // 002E6ACD jnp 0x002E6ADD
    W32(c.esp + c.ebx * 4 + 0x20u, c.xmm[0].u[0]);  // 002E6ACF movss [esp+ebx*4+0x20], xmm0
    W32(c.esp + c.ebx * 4 + 0x80u, c.ecx);  // 002E6AD5 mov [esp+ebx*4+0x80], ecx
    c.ebx = c.ebx + 1u;  // 002E6ADC inc ebx
loc_002E6ADD:
    c.ecx = c.ecx + 1u;  // 002E6ADD inc ecx
    c.edx = c.edx + 0x2u;  // 002E6ADE add edx, 0x02
    if (int32_t(c.ecx) < int32_t(c.edi)) goto loc_002E6AA0;  // 002E6AE3 jl 0x002E6AA0
loc_002E6AE5:
    c.eax = 0u;  // 002E6AE5 xor eax, eax
    if (int32_t(c.ebx) < int32_t(0x4u)) goto loc_002E6B16;  // 002E6AEA jl 0x002E6B16
    c.ecx = c.ebx - 0x3u;  // 002E6AEC lea ecx, [ebx-0x03]
loc_002E6AF0:
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x20u));  // 002E6AF0 movss xmm0, dword ptr [esp+eax*4+0x20]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E6AF6 addss xmm0, xmm1
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.eax * 4 + 0x24u));  // 002E6AFA addss xmm0, [esp+eax*4+0x24]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.eax * 4 + 0x28u));  // 002E6B00 addss xmm0, [esp+eax*4+0x28]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + c.eax * 4 + 0x2Cu));  // 002E6B06 addss xmm0, [esp+eax*4+0x2C]
    c.eax = c.eax + 0x4u;  // 002E6B0C add eax, 0x04
    ua = c.eax; ub = c.ecx;
    c.xmm[1] = c.xmm[0];  // 002E6B11 movaps xmm1, xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002E6AF0;  // 002E6B14 jl 0x002E6AF0
loc_002E6B16:
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_002E6B32;  // 002E6B18 jnl 0x002E6B32
    c.ebx = c.ebx;  // 002E6B1A lea ebx, [ebx]
loc_002E6B20:
    LoadSS(c, 0, R32(c.esp + c.eax * 4 + 0x20u));  // 002E6B20 movss xmm0, dword ptr [esp+eax*4+0x20]
    c.eax = c.eax + 1u;  // 002E6B26 inc eax
    ua = c.eax; ub = c.ebx;
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002E6B29 addss xmm0, xmm1
    c.xmm[1] = c.xmm[0];  // 002E6B2D movaps xmm1, xmm0
    if (int32_t(ua) < int32_t(ub)) goto loc_002E6B20;  // 002E6B30 jl 0x002E6B20
loc_002E6B32:
    c.eax = 0u;  // 002E6B32 xor eax, eax
    if (int32_t(c.ebx) < int32_t(0x4u)) goto loc_002E6B93;  // 002E6B37 jl 0x002E6B93
    LoadSS(c, 0, R32(0x83EB20u));  // 002E6B39 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002E6B41 divss xmm0, xmm1
    c.ecx = c.ebx - 0x3u;  // 002E6B45 lea ecx, [ebx-0x03]
    goto loc_002E6B50;  // 002E6B48 jmp 0x002E6B50
loc_002E6B50:
    c.xmm[2] = c.xmm[0];  // 002E6B50 movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + c.eax * 4 + 0x20u));  // 002E6B53 mulss xmm2, [esp+eax*4+0x20]
    W32(c.esp + c.eax * 4 + 0x20u, c.xmm[2].u[0]);  // 002E6B59 movss [esp+eax*4+0x20], xmm2
    c.xmm[2] = c.xmm[0];  // 002E6B5F movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + c.eax * 4 + 0x24u));  // 002E6B62 mulss xmm2, [esp+eax*4+0x24]
    W32(c.esp + c.eax * 4 + 0x24u, c.xmm[2].u[0]);  // 002E6B68 movss [esp+eax*4+0x24], xmm2
    c.xmm[2] = c.xmm[0];  // 002E6B6E movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + c.eax * 4 + 0x28u));  // 002E6B71 mulss xmm2, [esp+eax*4+0x28]
    W32(c.esp + c.eax * 4 + 0x28u, c.xmm[2].u[0]);  // 002E6B77 movss [esp+eax*4+0x28], xmm2
    c.xmm[2] = c.xmm[0];  // 002E6B7D movaps xmm2, xmm0
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], F(c.esp + c.eax * 4 + 0x2Cu));  // 002E6B80 mulss xmm2, [esp+eax*4+0x2C]
    W32(c.esp + c.eax * 4 + 0x2Cu, c.xmm[2].u[0]);  // 002E6B86 movss [esp+eax*4+0x2C], xmm2
    c.eax = c.eax + 0x4u;  // 002E6B8C add eax, 0x04
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002E6B50;  // 002E6B91 jl 0x002E6B50
loc_002E6B93:
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_002E6BC4;  // 002E6B95 jnl 0x002E6BC4
    LoadSS(c, 0, R32(0x83EB20u));  // 002E6B97 movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] / c.xmm[1].f[0];  // 002E6B9F divss xmm0, xmm1
    goto loc_002E6BB0;  // 002E6BA3 jmp 0x002E6BB0
loc_002E6BB0:
    c.xmm[1] = c.xmm[0];  // 002E6BB0 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], F(c.esp + c.eax * 4 + 0x20u));  // 002E6BB3 mulss xmm1, [esp+eax*4+0x20]
    W32(c.esp + c.eax * 4 + 0x20u, c.xmm[1].u[0]);  // 002E6BB9 movss [esp+eax*4+0x20], xmm1
    c.eax = c.eax + 1u;  // 002E6BBF inc eax
    if (int32_t(c.eax) < int32_t(c.ebx)) goto loc_002E6BB0;  // 002E6BC2 jl 0x002E6BB0
loc_002E6BC4:
    c.ecx = R32(c.esp + 0x18u);  // 002E6BC4 mov ecx, [esp+0x18]
    c.edx = uint32_t(R16(c.ecx + 0x36u));  // 002E6BC8 movzx edx, word ptr [ecx+0x36]
    c.eax = R32(c.esp + 0x80u);  // 002E6BCC mov eax, [esp+0x80]
    c.edi = R32(c.ebp + 0x10u);  // 002E6BD3 mov edi, [ebp+0x10]
    Push(c, 0x1u);  // 002E6BD6 push 0x01
    Push(c, 0x1u);  // 002E6BD8 push 0x01
    c.edx = c.edx + c.eax;  // 002E6BDA add edx, eax
    c.eax = R32(c.ebp + 0x8u);  // 002E6BDC mov eax, [ebp+0x08]
    Push(c, c.edi);  // 002E6BDF push edi
    Push(c, c.edx);  // 002E6BE0 push edx
    Push(c, c.eax);  // 002E6BE1 push eax
    CallAt(c, 0x002E67D0, 0x002E6BE7);  // 002E6BE2 call 0x002E67D0
    c.esi = 0x1u;  // 002E6BE7 mov esi, 0x01
    c.esp = c.esp + 0x14u;  // 002E6BEC add esp, 0x14
    if (int32_t(c.ebx) <= int32_t(c.esi)) goto loc_002E6D6D;  // 002E6BF1 jle 0x002E6D6D
    c.xmm[0] = X86Xmm{};  // 002E6BF7 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 002E6BFA movss xmm1, dword ptr [0x0083EB20]
    W32(c.esp + 0x4Cu, c.xmm[1].u[0]);  // 002E6C02 movss [esp+0x4C], xmm1
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002E6C08 movss [esp+0x48], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002E6C0E movss [esp+0x44], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002E6C14 movss [esp+0x40], xmm0
    { uint32_t ea = (uint32_t)(c.esp + 0x40u); c.xmm[2] = kernel::G<X86Xmm>(ea); }  // 002E6C1A movaps xmm2, [esp+0x40]
    { uint32_t ea = (uint32_t)(c.esp + 0xA0u); kernel::G<X86Xmm>(ea) = c.xmm[2]; }  // 002E6C1F movaps [esp+0xA0], xmm2
    c.edi = c.edi + 0x10u;  // 002E6C27 add edi, 0x10
    goto loc_002E6C40;  // 002E6C2A jmp 0x002E6C40
loc_002E6C2C:
    LoadSS(c, 1, R32(0x83EB20u));  // 002E6C2C movss xmm1, dword ptr [0x0083EB20]
    c.xmm[0] = X86Xmm{};  // 002E6C34 xorps xmm0, xmm0
    goto loc_002E6C40;  // 002E6C37 jmp 0x002E6C40
loc_002E6C40:
    c.edx = R32(c.esp + 0x18u);  // 002E6C40 mov edx, [esp+0x18]
    c.eax = uint32_t(R16(c.edx + 0x36u));  // 002E6C44 movzx eax, word ptr [edx+0x36]
    c.edx = R32(c.esp + c.esi * 4 + 0x80u);  // 002E6C48 mov edx, [esp+esi*4+0x80]
    LoadSS(c, 2, R32(c.esp + c.esi * 4 + 0x1Cu));  // 002E6C4F movss xmm2, dword ptr [esp+esi*4+0x1C]
    c.xmm[2].f[0] = c.xmm[2].f[0] / F(c.esp + c.esi * 4 + 0x20u);  // 002E6C55 divss xmm2, [esp+esi*4+0x20]
    Push(c, 0x1u);  // 002E6C5B push 0x01
    Push(c, 0x0u);  // 002E6C5D push 0x00
    c.ecx = c.esp + 0x68u;  // 002E6C5F lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 002E6C63 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 002E6C64 mov ecx, [ebp+0x08]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002E6C67 addss xmm2, xmm1
    c.eax = c.eax + c.edx;  // 002E6C6B add eax, edx
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002E6C6D divss xmm1, xmm2
    Push(c, c.eax);  // 002E6C71 push eax
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002E6C72 movss [esp+0x2C], xmm1
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); c.xmm[1] = kernel::G<X86Xmm>(ea); }  // 002E6C78 movaps xmm1, [esp+0xB0]
    Push(c, c.ecx);  // 002E6C80 push ecx
    { uint32_t ea = (uint32_t)(c.esp + 0x74u); kernel::G<X86Xmm>(ea) = c.xmm[1]; }  // 002E6C81 movaps [esp+0x74], xmm1
    W32(c.esp + 0x84u, c.xmm[0].u[0]);  // 002E6C86 movss [esp+0x84], xmm0
    W32(c.esp + 0x88u, c.xmm[0].u[0]);  // 002E6C8F movss [esp+0x88], xmm0
    W32(c.esp + 0x8Cu, c.xmm[0].u[0]);  // 002E6C98 movss [esp+0x8C], xmm0
    CallAt(c, 0x002E67D0, 0x002E6CA6);  // 002E6CA1 call 0x002E67D0
    LoadSS(c, 1, R32(c.esp + 0x30u));  // 002E6CA6 movss xmm1, dword ptr [esp+0x30]
    LoadSS(c, 0, R32(0x83EB20u));  // 002E6CAC movss xmm0, dword ptr [0x0083EB20]
    LoadSS(c, 4, R32(c.esp + 0x84u));  // 002E6CB4 movss xmm4, dword ptr [esp+0x84]
    LoadSS(c, 5, R32(c.esp + 0x88u));  // 002E6CBD movss xmm5, dword ptr [esp+0x88]
    LoadSS(c, 6, R32(c.esp + 0x8Cu));  // 002E6CC6 movss xmm6, dword ptr [esp+0x8C]
    LoadSS(c, 2, R32(c.edi + 0x4u));  // 002E6CCF movss xmm2, dword ptr [edi+0x04]
    LoadSS(c, 3, R32(c.edi + 0x8u));  // 002E6CD4 movss xmm3, dword ptr [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002E6CD9 subss xmm0, xmm1
    c.xmm[5].f[0] = MulSS(c.xmm[5].f[0], c.xmm[1].f[0]);  // 002E6CDD mulss xmm5, xmm1
    c.xmm[6].f[0] = MulSS(c.xmm[6].f[0], c.xmm[1].f[0]);  // 002E6CE1 mulss xmm6, xmm1
    c.xmm[4].f[0] = MulSS(c.xmm[4].f[0], c.xmm[1].f[0]);  // 002E6CE5 mulss xmm4, xmm1
    LoadSS(c, 1, R32(c.edi));  // 002E6CE9 movss xmm1, dword ptr [edi]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002E6CED mulss xmm1, xmm0
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[4].f[0]);  // 002E6CF1 addss xmm1, xmm4
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[0].f[0]);  // 002E6CF5 mulss xmm2, xmm0
    W32(c.esp + 0x54u, c.xmm[1].u[0]);  // 002E6CF9 movss [esp+0x54], xmm1
    c.eax = R32(c.esp + 0x54u);  // 002E6CFF mov eax, [esp+0x54]
    c.xmm[2].f[0] = AddSS(c.xmm[2].f[0], c.xmm[5].f[0]);  // 002E6D03 addss xmm2, xmm5
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[0].f[0]);  // 002E6D07 mulss xmm3, xmm0
    W32(c.esp + 0x58u, c.xmm[2].u[0]);  // 002E6D0B movss [esp+0x58], xmm2
    c.ecx = R32(c.esp + 0x58u);  // 002E6D11 mov ecx, [esp+0x58]
    c.edx = c.edi;  // 002E6D15 mov edx, edi
    W32(c.edx, c.eax);  // 002E6D17 mov [edx], eax
    W32(c.edx + 0x4u, c.ecx);  // 002E6D19 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x30u);  // 002E6D1C mov ecx, [esp+0x30]
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[6].f[0]);  // 002E6D20 addss xmm3, xmm6
    W32(c.esp + 0x5Cu, c.xmm[3].u[0]);  // 002E6D24 movss [esp+0x5C], xmm3
    c.eax = R32(c.esp + 0x5Cu);  // 002E6D2A mov eax, [esp+0x5C]
    Push(c, c.ecx);  // 002E6D2E push ecx
    W32(c.edx + 0x8u, c.eax);  // 002E6D2F mov [edx+0x08], eax
    c.eax = R32(c.ebp + 0x10u);  // 002E6D32 mov eax, [ebp+0x10]
    c.edx = c.esp + 0x78u;  // 002E6D35 lea edx, [esp+0x78]
    Push(c, c.edx);  // 002E6D39 push edx
    Push(c, c.eax);  // 002E6D3A push eax
    c.ecx = c.esp + 0xD0u;  // 002E6D3B lea ecx, [esp+0xD0]
    Push(c, c.ecx);  // 002E6D42 push ecx
    CallAt(c, 0x0001C3B0, 0x002E6D48);  // 002E6D43 call 0x0001C3B0
    c.ecx = R32(c.eax);  // 002E6D48 mov ecx, [eax]
    c.edx = R32(c.ebp + 0x10u);  // 002E6D4A mov edx, [ebp+0x10]
    W32(c.edx, c.ecx);  // 002E6D4D mov [edx], ecx
    c.ecx = R32(c.eax + 0x4u);  // 002E6D4F mov ecx, [eax+0x04]
    W32(c.edx + 0x4u, c.ecx);  // 002E6D52 mov [edx+0x04], ecx
    c.ecx = R32(c.eax + 0x8u);  // 002E6D55 mov ecx, [eax+0x08]
    c.esp = c.esp + 0x24u;  // 002E6D58 add esp, 0x24
    W32(c.edx + 0x8u, c.ecx);  // 002E6D5B mov [edx+0x08], ecx
    c.eax = R32(c.eax + 0xCu);  // 002E6D5E mov eax, [eax+0x0C]
    c.esi = c.esi + 1u;  // 002E6D61 inc esi
    ua = c.esi; ub = c.ebx;
    W32(c.edx + 0xCu, c.eax);  // 002E6D64 mov [edx+0x0C], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002E6C2C;  // 002E6D67 jl 0x002E6C2C
loc_002E6D6D:
    c.edi = Pop(c);  // 002E6D6D pop edi
    c.esi = Pop(c);  // 002E6D6E pop esi
    c.ebx = Pop(c);  // 002E6D6F pop ebx
    c.esp = c.ebp;  // 002E6D70 mov esp, ebp
    c.ebp = Pop(c);  // 002E6D72 pop ebp
    return Ret(c);  // 002E6D73 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002E67D0) { decomp::AnimTree_CalcRootDelta_r(ctx); }
