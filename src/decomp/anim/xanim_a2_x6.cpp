// anim/xanim: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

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

// AnimTree_UpdateNoteIndex (002AEBF0)
// AnimTree_UpdateNoteIndex (node in edx; the tree info at 0x928588): for a playing anim (+4 of the 0x965cf0 entry)
// its next notetrack's index (+2): -1 at weight (+0x10) 1, else from the node's (or for a parent, its first anim's
// (+0)) notetracks at that time
void AnimTree_UpdateNoteIndex(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x928588u);  // 002AEBF0 mov ecx, [0x00928588]
    c.eax = uint32_t(R16(c.ecx + c.edx * 2 + 0x18u));  // 002AEBF6 movzx eax, word ptr [ecx+edx*2+0x18]
    Push(c, c.esi);  // 002AEBFB push esi
    c.esi = c.eax + c.eax * 2;  // 002AEBFC lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 002AEBFF shl esi, 0x04
    c.esi = c.esi + 0x965CF0u;  // 002AEC02 add esi, 0x965CF0
    c.eax = R32(c.esi + 0x4u);  // 002AEC08 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_002AEC70;  // 002AEC0D jz 0x002AEC70
    LoadSS(c, 0, R32(c.esi + 0x10u));  // 002AEC0F movss xmm0, dword ptr [esi+0x10]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EB20u)));  // 002AEC1B lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002AEC1F jp 0x002AEC29
        W16(c.esi + 0x2u, uint16_t(0xFFFFu));  // 002AEC21 mov word ptr [esi+0x02], 0xFFFF
        c.esi = Pop(c);  // 002AEC27 pop esi
        return Ret(c);  // 002AEC28 ret
    }
    c.ecx = R32(c.ecx + 0x8u);  // 002AEC29 mov ecx, [ecx+0x08]
    Push(c, c.edi);  // 002AEC2C push edi
    ua = c.edx; ub = R32(c.ecx + 0x4u);
    c.eax = c.edx;  // 002AEC30 mov eax, edx
    if (ua >= ub) {  // 002AEC32 jb 0x002AEC36
        c.eax = 0u;  // 002AEC34 xor eax, eax
    }
    c.edi = R32(c.ecx + 0x8u);  // 002AEC36 mov edi, [ecx+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AEC39 imul eax, eax, 0x38
    c.eax = c.eax + c.edi;  // 002AEC3C add eax, edi
    ua = uint32_t(R16(c.eax + 0x20u)); ub = 0x0u;
    c.edi = Pop(c);  // 002AEC43 pop edi
    if (ua != ub) {  // 002AEC44 jz 0x002AEC62
        SetLow16(c.eax, uint32_t(R16(c.esi)));  // 002AEC46 mov ax, word ptr [esi]
        if ((c.eax & 0xFFFF) == 0) goto loc_002AEC70;  // 002AEC4C jz 0x002AEC70
        c.edx = R32(c.ecx + 0x4u);  // 002AEC4E mov edx, [ecx+0x04]
        c.eax = (c.eax & 0xFFFF);  // 002AEC51 movzx eax, ax
        if (c.eax >= c.edx) {  // 002AEC56 jb 0x002AEC5A
            c.eax = 0u;  // 002AEC58 xor eax, eax
        }
        c.edx = R32(c.ecx + 0x8u);  // 002AEC5A mov edx, [ecx+0x08]
        c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002AEC5D imul eax, eax, 0x38
        c.eax = c.eax + c.edx;  // 002AEC60 add eax, edx
    }
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002AEC62 movss xmm2, dword ptr [esi+0x10]
    CallAt(c, 0x002A8330, 0x002AEC6C);  // 002AEC67 call 0x002A8330
    W16(c.esi + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 002AEC6C mov word ptr [esi+0x02], ax
loc_002AEC70:
    c.esi = Pop(c);  // 002AEC70 pop esi
    return Ret(c);  // 002AEC71 ret
}

// AnimTree_ResetTime (002BE5A0)
// AnimTree_ResetTime (cdecl: node, restart; the tree info at 0x928588): under a synced parent (+0x34 bit 2) the
// parent's times are reset (unless it plays on without restart) and synced down to the node and up its chain; else a
// leaf's anim times (+0, +4, +8, +0xa of the 0x965d00 entry) are reset unless it plays on without restart. eax as
// the game's calls leave it
void AnimTree_ResetTime(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002BE5A0 push ebx
    Push(c, c.ebp);  // 002BE5A1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002BE5A2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002BE5A6 push esi
    c.esi = R32(0x928588u);  // 002BE5A7 mov esi, [0x00928588]
    c.edx = 0u;  // 002BE5AD xor edx, edx
    ua = c.ebp; ub = c.edx;
    Push(c, c.edi);  // 002BE5B1 push edi
    c.ebx = c.ebp;  // 002BE5B2 mov ebx, ebp
    if (ua == ub) goto loc_002BE600;  // 002BE5B4 jz 0x002BE600
    c.ecx = R32(c.esi + 0x8u);  // 002BE5B6 mov ecx, [esi+0x08]
    // 002BE5B9 lea esp, [esp] (filler)
loc_002BE5C0:
    c.edi = uint32_t(R16(c.esi + c.ebx * 2 + 0x18u));  // 002BE5C0 movzx edi, word ptr [esi+ebx*2+0x18]
    c.edi = c.edi + c.edi * 2;  // 002BE5C5 lea edi, [edi+edi*2]
    c.edi = c.edi << 4u;  // 002BE5C8 shl edi, 0x04
    c.edi = c.edi + 0x965CF0u;  // 002BE5CB add edi, 0x965CF0
    ua = c.ebx; ub = R32(c.ecx + 0x4u);
    c.eax = c.ebx;  // 002BE5D4 mov eax, ebx
    if (ua >= ub) c.eax = c.edx;  // 002BE5D6 cmovnb eax, edx
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002BE5D9 imul eax, eax, 0x38
    c.eax = c.eax + R32(c.ecx + 0x8u);  // 002BE5DC add eax, [ecx+0x08]
    if (uint32_t(R16(c.eax + 0x20u)) != (c.edx & 0xFFFF)) {  // 002BE5E3 jz 0x002BE5EB
        if ((uint32_t(R8(c.eax + 0x34u)) & 0x4u) != 0) goto loc_002BE667;  // 002BE5E9 jnz 0x002BE667
    }
    ua = c.ebx; ub = R32(c.ecx + 0x4u);
    c.eax = R32(c.ecx + 0x8u);  // 002BE5EE mov eax, [ecx+0x08]
    if (ua >= ub) c.ebx = c.edx;  // 002BE5F1 cmovnb ebx, edx
    c.ebx = uint32_t(uint32_t(c.ebx) * uint32_t(0x38u));  // 002BE5F4 imul ebx, ebx, 0x38
    c.ebx = uint32_t(R16(c.ebx + c.eax * 1 + 0x22u));  // 002BE5F7 movzx ebx, word ptr [ebx+eax*1+0x22]
    if (c.ebx != c.edx) goto loc_002BE5C0;  // 002BE5FE jnz 0x002BE5C0
loc_002BE600:
    c.eax = R32(c.esi + 0x8u);  // 002BE600 mov eax, [esi+0x08]
    c.edi = R32(c.eax + 0x4u);  // 002BE603 mov edi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002BE606 add eax, 0x04
    c.eax = R32(c.eax + 0x4u);  // 002BE609 mov eax, [eax+0x04]
    ua = c.ebp; ub = c.edi;
    c.ecx = c.ebp;  // 002BE60E mov ecx, ebp
    if (ua >= ub) c.ecx = c.edx;  // 002BE610 cmovnb ecx, edx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002BE613 imul ecx, ecx, 0x38
    if (uint32_t(R16(c.ecx + c.eax * 1 + 0x20u)) != (c.edx & 0xFFFF)) goto loc_002BE662;  // 002BE61B jnz 0x002BE662
    if (R32(c.esp + 0x18u) == c.edx) {  // 002BE621 jnz 0x002BE63E
        c.ecx = c.ebp;  // 002BE623 mov ecx, ebp
        CallAt(c, 0x002AEEF0, 0x002BE62A);  // 002BE625 call 0x002AEEF0
        if ((c.eax & 0xFF) != 0) {  // 002BE62C jz 0x002BE63C
            Push(c, c.ebp);  // 002BE62E push ebp
            Push(c, c.esi);  // 002BE62F push esi
            CallAt(c, 0x002AEE60, 0x002BE635);  // 002BE630 call 0x002AEE60
            c.esp = c.esp + 0x8u;  // 002BE635 add esp, 0x08
            if ((c.eax & 0xFF) != 0) goto loc_002BE662;  // 002BE63A jnz 0x002BE662
        }
        c.edx = 0u;  // 002BE63C xor edx, edx
    }
    c.eax = uint32_t(R16(c.esi + c.ebp * 2 + 0x18u));  // 002BE63E movzx eax, word ptr [esi+ebp*2+0x18]
    c.xmm[0] = X86Xmm{};  // 002BE643 xorps xmm0, xmm0
    c.eax = c.eax + c.eax * 2;  // 002BE646 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BE649 shl eax, 0x04
    c.eax = c.eax + 0x965D00u;  // 002BE64C add eax, 0x965D00
    W32(c.eax, c.xmm[0].u[0]);  // 002BE651 movss [eax], xmm0
    W16(c.eax + 0x8u, uint16_t((c.edx & 0xFFFF)));  // 002BE655 mov word ptr [eax+0x08], dx
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002BE659 movss [eax+0x04], xmm0
    W16(c.eax + 0xAu, uint16_t((c.edx & 0xFFFF)));  // 002BE65E mov word ptr [eax+0x0A], dx
loc_002BE662:
    c.edi = Pop(c);  // 002BE662 pop edi
    c.esi = Pop(c);  // 002BE663 pop esi
    c.ebp = Pop(c);  // 002BE664 pop ebp
    c.ebx = Pop(c);  // 002BE665 pop ebx
    return Ret(c);  // 002BE666 ret
loc_002BE667:
    if (R32(c.esp + 0x18u) == c.edx) {  // 002BE66B jnz 0x002BE688
        c.ecx = c.ebx;  // 002BE66D mov ecx, ebx
        CallAt(c, 0x002AEEF0, 0x002BE674);  // 002BE66F call 0x002AEEF0
        if ((c.eax & 0xFF) != 0) {  // 002BE676 jz 0x002BE686
            Push(c, c.ebx);  // 002BE678 push ebx
            Push(c, c.esi);  // 002BE679 push esi
            CallAt(c, 0x002AEE60, 0x002BE67F);  // 002BE67A call 0x002AEE60
            c.esp = c.esp + 0x8u;  // 002BE67F add esp, 0x08
            if ((c.eax & 0xFF) != 0) goto loc_002BE69D;  // 002BE684 jnz 0x002BE69D
        }
        c.edx = 0u;  // 002BE686 xor edx, edx
    }
    c.xmm[0] = X86Xmm{};  // 002BE688 xorps xmm0, xmm0
    W32(c.edi + 0x10u, c.xmm[0].u[0]);  // 002BE68B movss [edi+0x10], xmm0
    W16(c.edi + 0x18u, uint16_t((c.edx & 0xFFFF)));  // 002BE690 mov word ptr [edi+0x18], dx
    W32(c.edi + 0x14u, c.xmm[0].u[0]);  // 002BE694 movss [edi+0x14], xmm0
    W16(c.edi + 0x1Au, uint16_t((c.edx & 0xFFFF)));  // 002BE699 mov word ptr [edi+0x1A], dx
loc_002BE69D:
    Push(c, c.edi);  // 002BE69D push edi
    Push(c, c.ebp);  // 002BE69E push ebp
    CallAt(c, 0x002B7A30, 0x002BE6A4);  // 002BE69F call 0x002B7A30
    c.esp = c.esp + 0x8u;  // 002BE6A4 add esp, 0x08
    if (c.ebp == c.ebx) goto loc_002BE662;  // 002BE6A9 jz 0x002BE662
    goto loc_002BE6B0;  // 002BE6AB jmp 0x002BE6B0
loc_002BE6B0:
    c.eax = uint32_t(R16(c.esi + c.ebp * 2 + 0x18u));  // 002BE6B0 movzx eax, word ptr [esi+ebp*2+0x18]
    c.ecx = R32(c.edi + 0x10u);  // 002BE6B5 mov ecx, [edi+0x10]
    c.eax = c.eax + c.eax * 2;  // 002BE6B8 lea eax, [eax+eax*2]
    c.eax = c.eax << 4u;  // 002BE6BB shl eax, 0x04
    c.eax = c.eax + 0x965CF0u;  // 002BE6BE add eax, 0x965CF0
    W32(c.eax + 0x10u, c.ecx);  // 002BE6C3 mov [eax+0x10], ecx
    SetLow16(c.edx, uint32_t(R16(c.edi + 0x18u)));  // 002BE6C6 mov dx, word ptr [edi+0x18]
    W16(c.eax + 0x18u, uint16_t((c.edx & 0xFFFF)));  // 002BE6CA mov word ptr [eax+0x18], dx
    c.ecx = R32(c.edi + 0x14u);  // 002BE6CE mov ecx, [edi+0x14]
    W32(c.eax + 0x14u, c.ecx);  // 002BE6D1 mov [eax+0x14], ecx
    SetLow16(c.edx, uint32_t(R16(c.edi + 0x1Au)));  // 002BE6D4 mov dx, word ptr [edi+0x1A]
    W16(c.eax + 0x1Au, uint16_t((c.edx & 0xFFFF)));  // 002BE6D8 mov word ptr [eax+0x1A], dx
    c.edx = c.ebp;  // 002BE6DC mov edx, ebp
    CallAt(c, 0x002AEBF0, 0x002BE6E3);  // 002BE6DE call 0x002AEBF0
    c.eax = R32(c.esi + 0x8u);  // 002BE6E3 mov eax, [esi+0x08]
    c.ecx = R32(c.eax + 0x4u);  // 002BE6E6 mov ecx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002BE6E9 add eax, 0x04
    if (c.ebp >= c.ecx) {  // 002BE6EE jb 0x002BE6F2
        c.ebp = 0u;  // 002BE6F0 xor ebp, ebp
    }
    c.eax = R32(c.eax + 0x4u);  // 002BE6F2 mov eax, [eax+0x04]
    c.ebp = uint32_t(uint32_t(c.ebp) * uint32_t(0x38u));  // 002BE6F5 imul ebp, ebp, 0x38
    c.ebp = uint32_t(R16(c.eax + c.ebp * 1 + 0x22u));  // 002BE6F8 movzx ebp, word ptr [eax+ebp*1+0x22]
    if (c.ebp != c.ebx) goto loc_002BE6B0;  // 002BE6FF jnz 0x002BE6B0
    c.edi = Pop(c);  // 002BE701 pop edi
    c.esi = Pop(c);  // 002BE702 pop esi
    c.ebp = Pop(c);  // 002BE703 pop ebp
    c.ebx = Pop(c);  // 002BE704 pop ebx
    return Ret(c);  // 002BE705 ret
}

// AnimTree_FlushClearLists (002CED30)
// AnimTree_FlushClearLists: the trees queued at 0x987074 (count 0x987070) cleared and freed, those at 0x987878
// (count 0x987874) cleared; both counts to 0. eax the second count as last read
void AnimTree_FlushClearLists(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x987070u);  // 002CED30 mov eax, [0x00987070]
    Push(c, c.esi);  // 002CED35 push esi
    Push(c, c.edi);  // 002CED36 push edi
    c.edi = 0u;  // 002CED37 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_002CED61;  // 002CED3B jle 0x002CED61
    // 002CED3D lea ecx, [ecx] (filler)
loc_002CED40:
    c.esi = R32(c.edi * 4 + 0x987074u);  // 002CED40 mov esi, [edi*4+0x987074]
    Push(c, 0x0u);  // 002CED47 push 0x00
    Push(c, c.esi);  // 002CED49 push esi
    CallAt(c, 0x002C3AE0, 0x002CED4F);  // 002CED4A call 0x002C3AE0
    c.esp = c.esp + 0x8u;  // 002CED4F add esp, 0x08
    CallAt(c, 0x002AF200, 0x002CED57);  // 002CED52 call 0x002AF200
    c.eax = R32(0x987070u);  // 002CED57 mov eax, [0x00987070]
    c.edi = c.edi + 1u;  // 002CED5C inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_002CED40;  // 002CED5F jl 0x002CED40
loc_002CED61:
    c.eax = R32(0x987874u);  // 002CED61 mov eax, [0x00987874]
    c.esi = 0u;  // 002CED66 xor esi, esi
    ua = c.eax;
    W32(0x987070u, 0x0u);  // 002CED6A mov dword ptr [0x00987070], 0x00
    if (int32_t(ua) <= 0) goto loc_002CED92;  // 002CED74 jle 0x002CED92
loc_002CED76:
    c.eax = R32(c.esi * 4 + 0x987878u);  // 002CED76 mov eax, [esi*4+0x987878]
    Push(c, 0x0u);  // 002CED7D push 0x00
    Push(c, c.eax);  // 002CED7F push eax
    CallAt(c, 0x002C3AE0, 0x002CED85);  // 002CED80 call 0x002C3AE0
    c.eax = R32(0x987874u);  // 002CED85 mov eax, [0x00987874]
    c.esp = c.esp + 0x8u;  // 002CED8A add esp, 0x08
    c.esi = c.esi + 1u;  // 002CED8D inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002CED76;  // 002CED90 jl 0x002CED76
loc_002CED92:
    c.edi = Pop(c);  // 002CED92 pop edi
    W32(0x987874u, 0x0u);  // 002CED93 mov dword ptr [0x00987874], 0x00
    c.esi = Pop(c);  // 002CED9D pop esi
    return Ret(c);  // 002CED9E ret
}

// AnimTree_SetGoalWeight (002CF090)
// AnimTree_SetGoalWeight (node in eax; cdecl: tree info (to 0x928588), goal (0 below 0x83eb4c), blend time, rate, the
// anim's +4, -, restart): the goal set (0x2c9940), then each parent up without an active anim heading for weight 1
// over the blend time (the root at once; the goal argument keeps the time, the info's the last difference), the time
// reset (0x2be5a0) and the note index updated. eax UpdateNoteIndex's
void AnimTree_SetGoalWeight(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    Push(c, c.ecx);  // 002CF090 push ecx
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002CF091 movss xmm0, dword ptr [0x0083EB4C]
    fa = c.xmm[0].f[0]; fb = F(c.esp + 0xCu);
    Push(c, c.ebx);  // 002CF09E push ebx
    Push(c, c.ebp);  // 002CF09F push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002CF0A0 mov ebp, [esp+0x10]
    Push(c, c.esi);  // 002CF0A4 push esi
    Push(c, c.edi);  // 002CF0A5 push edi
    c.edi = c.eax;  // 002CF0A6 mov edi, eax
    W32(0x928588u, c.ebp);  // 002CF0A8 mov [0x00928588], ebp
    if (fa > fb) {  // 002CF0AE jbe 0x002CF0B9
        c.xmm[0] = X86Xmm{};  // 002CF0B0 xorps xmm0, xmm0
        W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002CF0B3 movss [esp+0x1C], xmm0
    }
    c.eax = R32(c.esp + 0x24u);  // 002CF0B9 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x20u);  // 002CF0BD mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 002CF0C1 mov edx, [esp+0x1C]
    c.ebx = R32(c.esp + 0x28u);  // 002CF0C5 mov ebx, [esp+0x28]
    Push(c, 0x0u);  // 002CF0C9 push 0x00
    Push(c, c.eax);  // 002CF0CB push eax
    Push(c, c.ecx);  // 002CF0CC push ecx
    Push(c, c.edx);  // 002CF0CD push edx
    CallAt(c, 0x002C9940, 0x002CF0D3);  // 002CF0CE call 0x002C9940
    c.esp = c.esp + 0x10u;  // 002CF0D3 add esp, 0x10
    ua = c.edi;
    c.esi = c.edi;  // 002CF0D8 mov esi, edi
    if (ua == 0) goto loc_002CF1F6;  // 002CF0DA jz 0x002CF1F6
    c.edx = R32(0x928588u);  // 002CF0E0 mov edx, [0x00928588]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 002CF0E6 or ebx, 0xFFFFFFFF
    // 002CF0E9 lea esp, [esp] (filler)
loc_002CF0F0:
    c.ecx = R32(c.ebp + 0x8u);  // 002CF0F0 mov ecx, [ebp+0x08]
    c.ecx = c.ecx + 0x4u;  // 002CF0F3 add ecx, 0x04
    ua = c.esi; ub = R32(c.ecx);
    c.eax = c.esi;  // 002CF0F8 mov eax, esi
    if (ua >= ub) {  // 002CF0FA jb 0x002CF0FE
        c.eax = 0u;  // 002CF0FC xor eax, eax
    }
    c.ecx = R32(c.ecx + 0x4u);  // 002CF0FE mov ecx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002CF101 imul eax, eax, 0x38
    c.esi = uint32_t(R16(c.eax + c.ecx * 1 + 0x22u));  // 002CF104 movzx esi, word ptr [eax+ecx*1+0x22]
    SetLow16(c.eax, uint32_t(R16(c.ebp + c.esi * 2 + 0x18u)));  // 002CF109 mov ax, word ptr [ebp+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    c.xmm[3] = X86Xmm{};  // 002CF111 xorps xmm3, xmm3
    if (ua != 0) {  // 002CF114 jz 0x002CF134
        c.eax = (c.eax & 0xFFFF);  // 002CF116 movzx eax, ax
        c.eax = c.eax + c.eax * 2;  // 002CF119 lea eax, [eax+eax*2]
        c.eax = c.eax << 4u;  // 002CF11C shl eax, 0x04
        LoadSS(c, 0, R32(c.eax + 0x965D10u));  // 002CF11F movss xmm0, dword ptr [eax+0x965D10]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002CF12A lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002CF1EE;  // 002CF12E jp 0x002CF1EE
    }
    SetLow16(c.eax, uint32_t(R16(c.edx + c.esi * 2 + 0x18u)));  // 002CF134 mov ax, word ptr [edx+esi*2+0x18]
    ua = (c.eax & 0xFFFF);
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002CF13C movss xmm0, dword ptr [esp+0x20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002CF142 movss [esp+0x1C], xmm0
    if (ua == 0) {  // 002CF148 jnz 0x002CF162
        Push(c, c.edx);  // 002CF14A push edx
        c.eax = c.esi;  // 002CF14B mov eax, esi
        CallAt(c, 0x002C3ED0, 0x002CF152);  // 002CF14D call 0x002C3ED0
        c.edx = R32(0x928588u);  // 002CF152 mov edx, [0x00928588]
        c.xmm[3] = X86Xmm{};  // 002CF158 xorps xmm3, xmm3
        c.esp = c.esp + 0x4u;  // 002CF15B add esp, 0x04
        c.ecx = c.eax;  // 002CF15E mov ecx, eax
        goto loc_002CF171;  // 002CF160 jmp 0x002CF171
    }
    c.eax = (c.eax & 0xFFFF);  // 002CF162 movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002CF165 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002CF168 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 002CF16B add ecx, 0x965CF0
loc_002CF171:
    if (c.esi == 0) {  // 002CF173 jnz 0x002CF17B
        W32(c.esp + 0x1Cu, c.xmm[3].u[0]);  // 002CF175 movss [esp+0x1C], xmm3
    }
    LoadSS(c, 1, R32(0x83EB20u));  // 002CF17B movss xmm1, dword ptr [0x0083EB20]
    LoadSS(c, 2, R32(0x83EB4Cu));  // 002CF183 movss xmm2, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[1];  // 002CF18B movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 002CF18E subss xmm0, [ecx+0x24]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002CF193 movss [esp+0x18], xmm0
    c.eax = R32(c.esp + 0x18u);  // 002CF199 mov eax, [esp+0x18]
    c.eax = c.eax & 0x7FFFFFFFu;  // 002CF19D and eax, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.eax);  // 002CF1A2 mov [esp+0x10], eax
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002CF1A6 movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 002CF1AC mulss xmm0, [esp+0x1C]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 002CF1B5 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002CF1BA movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 002CF1BF jbe 0x002CF1CD
        W32(c.ecx + 0x1Cu, c.xmm[3].u[0]);  // 002CF1C1 movss [ecx+0x1C], xmm3
        W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 002CF1C6 movss [ecx+0x24], xmm1
        goto loc_002CF1E0;  // 002CF1CB jmp 0x002CF1E0
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002CF1CD movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002CF1D5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002CF1E0;  // 002CF1D9 jp 0x002CF1E0
    W32(c.ecx + 0x24u, c.xmm[2].u[0]);  // 002CF1DB movss [ecx+0x24], xmm2
loc_002CF1E0:
    W32(c.ecx + 0x28u, c.xmm[1].u[0]);  // 002CF1E0 movss [ecx+0x28], xmm1
    W16(c.ecx + 0x2u, uint16_t((c.ebx & 0xFFFF)));  // 002CF1E5 mov word ptr [ecx+0x02], bx
    W16(c.ecx, uint16_t(0x0u));  // 002CF1E9 mov word ptr [ecx], 0x00
loc_002CF1EE:
    if (c.esi != 0) goto loc_002CF0F0;  // 002CF1F0 jnz 0x002CF0F0
loc_002CF1F6:
    c.ecx = R32(c.esp + 0x30u);  // 002CF1F6 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 002CF1FA push ecx
    Push(c, c.edi);  // 002CF1FB push edi
    CallAt(c, 0x002BE5A0, 0x002CF201);  // 002CF1FC call 0x002BE5A0
    c.esp = c.esp + 0x8u;  // 002CF201 add esp, 0x08
    c.edx = c.edi;  // 002CF204 mov edx, edi
    c.edi = Pop(c);  // 002CF206 pop edi
    c.esi = Pop(c);  // 002CF207 pop esi
    c.ebp = Pop(c);  // 002CF208 pop ebp
    c.ebx = Pop(c);  // 002CF209 pop ebx
    c.esp = c.esp + 0x4u;  // 002CF20A add esp, 0x04
    return Jump(c, 0x002AEBF0);  // 002CF20D jmp 0x002AEBF0
}

// AnimTree_ActivateParents (002CF220)
// AnimTree_ActivateParents (node in eax; cdecl: weight): up from the node, each parent without an anim (+0x18 of the
// info) gets one (0x2c3ed0) heading for weight 1 (the root) or 0 with the blend time from the weight; stops at a
// parent that has one. eax the last anim, or the nodes
void AnimTree_ActivateParents(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.esp = c.esp - 0x10u;  // 002CF220 sub esp, 0x10
    Push(c, c.esi);  // 002CF223 push esi
    c.esi = c.eax;  // 002CF224 mov esi, eax
    if (c.esi == 0) goto loc_002CF31C;  // 002CF228 jz 0x002CF31C
    Push(c, c.ebx);  // 002CF22E push ebx
loc_002CF230:
    c.edx = R32(0x928588u);  // 002CF230 mov edx, [0x00928588]
    c.eax = R32(c.edx + 0x8u);  // 002CF236 mov eax, [edx+0x08]
    c.ebx = R32(c.eax + 0x4u);  // 002CF239 mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002CF23C add eax, 0x04
    ua = c.esi; ub = c.ebx;
    c.ecx = c.esi;  // 002CF241 mov ecx, esi
    if (ua >= ub) {  // 002CF243 jb 0x002CF247
        c.ecx = 0u;  // 002CF245 xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 002CF247 mov eax, [eax+0x04]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002CF24A imul ecx, ecx, 0x38
    c.esi = uint32_t(R16(c.ecx + c.eax * 1 + 0x22u));  // 002CF24D movzx esi, word ptr [ecx+eax*1+0x22]
    if (uint32_t(R16(c.edx + c.esi * 2 + 0x18u)) != 0x0u) goto loc_002CF31B;  // 002CF258 jnz 0x002CF31B
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002CF25E movss xmm0, dword ptr [esp+0x1C]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002CF264 movss [esp+0x08], xmm0
    c.xmm[0] = X86Xmm{};  // 002CF26A xorps xmm0, xmm0
    Push(c, c.edx);  // 002CF26D push edx
    c.eax = c.esi;  // 002CF26E mov eax, esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CF270 movss [esp+0x10], xmm0
    CallAt(c, 0x002C3ED0, 0x002CF27B);  // 002CF276 call 0x002C3ED0
    c.xmm[3] = X86Xmm{};  // 002CF27B xorps xmm3, xmm3
    c.esp = c.esp + 0x4u;  // 002CF27E add esp, 0x04
    ua = c.esi;
    c.ecx = c.eax;  // 002CF283 mov ecx, eax
    if (ua == 0) {  // 002CF285 jnz 0x002CF294
        LoadSS(c, 1, R32(0x83EB20u));  // 002CF287 movss xmm1, dword ptr [0x0083EB20]
        c.xmm[2] = c.xmm[3];  // 002CF28F movaps xmm2, xmm3
        goto loc_002CF2A0;  // 002CF292 jmp 0x002CF2A0
    }
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002CF294 movss xmm2, dword ptr [esp+0x08]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 002CF29A movss xmm1, dword ptr [esp+0x0C]
loc_002CF2A0:
    c.xmm[0] = c.xmm[1];  // 002CF2A0 movaps xmm0, xmm1
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 002CF2A3 subss xmm0, [ecx+0x24]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002CF2A8 movss [esp+0x10], xmm0
    c.edx = R32(c.esp + 0x10u);  // 002CF2AE mov edx, [esp+0x10]
    c.edx = c.edx & 0x7FFFFFFFu;  // 002CF2B2 and edx, 0x7FFFFFFF
    W32(c.esp + 0x14u, c.edx);  // 002CF2B8 mov [esp+0x14], edx
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002CF2BC movss xmm0, dword ptr [esp+0x14]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 002CF2C2 mulss xmm0, xmm2
    LoadSS(c, 2, R32(0x83EB4Cu));  // 002CF2C6 movss xmm2, dword ptr [0x0083EB4C]
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[1].u[0]);  // 002CF2D1 movss [ecx+0x20], xmm1
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002CF2D6 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 002CF2DB jbe 0x002CF2E4
        W32(c.ecx + 0x1Cu, c.xmm[3].u[0]);  // 002CF2DD movss [ecx+0x1C], xmm3
        goto loc_002CF2F6;  // 002CF2E2 jmp 0x002CF2F6
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002CF2E4 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[3].f[0]));  // 002CF2EC lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002CF2FB;  // 002CF2F0 jp 0x002CF2FB
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[2].f[0]);  // 002CF2F2 mulss xmm1, xmm2
loc_002CF2F6:
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 002CF2F6 movss [ecx+0x24], xmm1
loc_002CF2FB:
    ua = c.esi;
    LoadSS(c, 0, R32(0x83EB20u));  // 002CF2FD movss xmm0, dword ptr [0x0083EB20]
    W32(c.ecx + 0x28u, c.xmm[0].u[0]);  // 002CF305 movss [ecx+0x28], xmm0
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 002CF30A mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 002CF310 mov word ptr [ecx], 0x00
    if (ua != 0) goto loc_002CF230;  // 002CF315 jnz 0x002CF230
loc_002CF31B:
    c.ebx = Pop(c);  // 002CF31B pop ebx
loc_002CF31C:
    c.esi = Pop(c);  // 002CF31C pop esi
    c.esp = c.esp + 0x10u;  // 002CF31D add esp, 0x10
    return Ret(c);  // 002CF320 ret
}

// AnimTree_SetKnobAll (002CF330)
// AnimTree_SetKnobAll (node in eax, tree info in esi (to 0x928588); cdecl: stop node, goal (0 below 0x83eb4c),
// blend time, rate, the anim's +4, -, restart): the node's siblings cleared and its goal set as AnimTree_SetKnob,
// then each parent up to the stop node the same toward weight 1 (allocated by 0x2c3ed0 when missing; the goal
// argument keeps the time). eax SetGoalWeightInternal's at the stop node, else 1
void AnimTree_SetKnobAll(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    LoadSS(c, 2, R32(c.esp + 0x8u));  // 002CF330 movss xmm2, dword ptr [esp+0x08]
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002CF336 movss xmm0, dword ptr [0x0083EB4C]
    c.esp = c.esp - 0xCu;  // 002CF33E sub esp, 0x0C
    fa = c.xmm[0].f[0]; fb = c.xmm[2].f[0];
    Push(c, c.ebx);  // 002CF344 push ebx
    Push(c, c.ebp);  // 002CF345 push ebp
    Push(c, c.edi);  // 002CF346 push edi
    c.edi = c.eax;  // 002CF347 mov edi, eax
    W32(0x928588u, c.esi);  // 002CF349 mov [0x00928588], esi
    if (fa > fb) {  // 002CF34F jbe 0x002CF35A
        c.xmm[2] = X86Xmm{};  // 002CF351 xorps xmm2, xmm2
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002CF354 movss [esp+0x20], xmm2
    }
    c.ebp = R32(c.esp + 0x24u);  // 002CF35A mov ebp, [esp+0x24]
    Push(c, c.ebp);  // 002CF35E push ebp
    Push(c, c.edi);  // 002CF35F push edi
    Push(c, c.esi);  // 002CF360 push esi
    CallAt(c, 0x002C3BD0, 0x002CF366);  // 002CF361 call 0x002C3BD0
    c.eax = R32(c.esp + 0x34u);  // 002CF366 mov eax, [esp+0x34]
    c.ecx = R32(c.esp + 0x2Cu);  // 002CF36A mov ecx, [esp+0x2C]
    c.ebx = R32(c.esp + 0x38u);  // 002CF36E mov ebx, [esp+0x38]
    Push(c, 0x0u);  // 002CF372 push 0x00
    Push(c, c.eax);  // 002CF374 push eax
    Push(c, c.ebp);  // 002CF375 push ebp
    Push(c, c.ecx);  // 002CF376 push ecx
    CallAt(c, 0x002C9940, 0x002CF37C);  // 002CF377 call 0x002C9940
    W32(c.esp + 0x30u, c.eax);  // 002CF37C mov [esp+0x30], eax
    Push(c, c.ebp);  // 002CF380 push ebp
    c.eax = c.edi;  // 002CF381 mov eax, edi
    CallAt(c, 0x002CF220, 0x002CF388);  // 002CF383 call 0x002CF220
    c.edx = R32(c.esp + 0x54u);  // 002CF388 mov edx, [esp+0x54]
    Push(c, c.edx);  // 002CF38C push edx
    Push(c, c.edi);  // 002CF38D push edi
    CallAt(c, 0x002BE5A0, 0x002CF393);  // 002CF38E call 0x002BE5A0
    c.esp = c.esp + 0x28u;  // 002CF393 add esp, 0x28
    c.edx = c.edi;  // 002CF396 mov edx, edi
    CallAt(c, 0x002AEBF0, 0x002CF39D);  // 002CF398 call 0x002AEBF0
    if (c.edi == 0) goto loc_002CF4C6;  // 002CF39F jz 0x002CF4C6
    c.ebx = R32(0x928588u);  // 002CF3A5 mov ebx, [0x00928588]
    goto loc_002CF3B0;  // 002CF3AB jmp 0x002CF3B0
loc_002CF3B0:
    c.eax = R32(c.esi + 0x8u);  // 002CF3B0 mov eax, [esi+0x08]
    c.edx = R32(c.eax + 0x4u);  // 002CF3B3 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002CF3B6 add eax, 0x04
    ua = c.edi; ub = c.edx;
    c.ecx = c.edi;  // 002CF3BB mov ecx, edi
    if (ua >= ub) {  // 002CF3BD jb 0x002CF3C1
        c.ecx = 0u;  // 002CF3BF xor ecx, ecx
    }
    c.eax = R32(c.eax + 0x4u);  // 002CF3C1 mov eax, [eax+0x04]
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x38u));  // 002CF3C4 imul ecx, ecx, 0x38
    c.edi = uint32_t(R16(c.ecx + c.eax * 1 + 0x22u));  // 002CF3C7 movzx edi, word ptr [ecx+eax*1+0x22]
    if (c.edi == R32(c.esp + 0x1Cu)) goto loc_002CF4D2;  // 002CF3D0 jz 0x002CF4D2
    LoadSS(c, 5, R32(0x83EB20u));  // 002CF3D6 movss xmm5, dword ptr [0x0083EB20]
    Push(c, c.ebp);  // 002CF3DE push ebp
    Push(c, c.edi);  // 002CF3DF push edi
    Push(c, c.esi);  // 002CF3E0 push esi
    c.xmm[2] = c.xmm[5];  // 002CF3E1 movaps xmm2, xmm5
    CallAt(c, 0x002C3BD0, 0x002CF3E9);  // 002CF3E4 call 0x002C3BD0
    SetLow16(c.eax, uint32_t(R16(c.ebx + c.edi * 2 + 0x18u)));  // 002CF3E9 mov ax, word ptr [ebx+edi*2+0x18]
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002CF3EE movss xmm0, dword ptr [esp+0x30]
    c.esp = c.esp + 0xCu;  // 002CF3F4 add esp, 0x0C
    ua = (c.eax & 0xFFFF);
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002CF3FA movss [esp+0x20], xmm0
    if (ua == 0) {  // 002CF400 jnz 0x002CF41F
        Push(c, c.ebx);  // 002CF402 push ebx
        c.eax = c.edi;  // 002CF403 mov eax, edi
        CallAt(c, 0x002C3ED0, 0x002CF40A);  // 002CF405 call 0x002C3ED0
        c.ebx = R32(0x928588u);  // 002CF40A mov ebx, [0x00928588]
        LoadSS(c, 5, R32(0x83EB20u));  // 002CF410 movss xmm5, dword ptr [0x0083EB20]
        c.esp = c.esp + 0x4u;  // 002CF418 add esp, 0x04
        c.ecx = c.eax;  // 002CF41B mov ecx, eax
        goto loc_002CF42E;  // 002CF41D jmp 0x002CF42E
    }
    c.eax = (c.eax & 0xFFFF);  // 002CF41F movzx eax, ax
    c.ecx = c.eax + c.eax * 2;  // 002CF422 lea ecx, [eax+eax*2]
    c.ecx = c.ecx << 4u;  // 002CF425 shl ecx, 0x04
    c.ecx = c.ecx + 0x965CF0u;  // 002CF428 add ecx, 0x965CF0
loc_002CF42E:
    ua = c.edi;
    c.xmm[2] = X86Xmm{};  // 002CF430 xorps xmm2, xmm2
    if (ua == 0) {  // 002CF433 jnz 0x002CF43B
        W32(c.esp + 0x20u, c.xmm[2].u[0]);  // 002CF435 movss [esp+0x20], xmm2
    }
    LoadSS(c, 1, R32(0x83EB4Cu));  // 002CF43B movss xmm1, dword ptr [0x0083EB4C]
    c.xmm[0] = c.xmm[5];  // 002CF443 movaps xmm0, xmm5
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.ecx + 0x24u);  // 002CF446 subss xmm0, [ecx+0x24]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002CF44B movss [esp+0x0C], xmm0
    c.edx = R32(c.esp + 0xCu);  // 002CF451 mov edx, [esp+0x0C]
    c.edx = c.edx & 0x7FFFFFFFu;  // 002CF455 and edx, 0x7FFFFFFF
    W32(c.esp + 0x10u, c.edx);  // 002CF45B mov [esp+0x10], edx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002CF45F movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x20u));  // 002CF465 mulss xmm0, [esp+0x20]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    W32(c.ecx + 0x20u, c.xmm[5].u[0]);  // 002CF46E movss [ecx+0x20], xmm5
    W32(c.ecx + 0x1Cu, c.xmm[0].u[0]);  // 002CF473 movss [ecx+0x1C], xmm0
    if (fa > fb) {  // 002CF478 jbe 0x002CF486
        W32(c.ecx + 0x1Cu, c.xmm[2].u[0]);  // 002CF47A movss [ecx+0x1C], xmm2
        W32(c.ecx + 0x24u, c.xmm[5].u[0]);  // 002CF47F movss [ecx+0x24], xmm5
        goto loc_002CF499;  // 002CF484 jmp 0x002CF499
    }
    LoadSS(c, 0, R32(c.ecx + 0x24u));  // 002CF486 movss xmm0, dword ptr [ecx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002CF48E lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002CF499;  // 002CF492 jp 0x002CF499
    W32(c.ecx + 0x24u, c.xmm[1].u[0]);  // 002CF494 movss [ecx+0x24], xmm1
loc_002CF499:
    c.eax = R32(c.esp + 0x34u);  // 002CF499 mov eax, [esp+0x34]
    Push(c, c.eax);  // 002CF49D push eax
    Push(c, c.edi);  // 002CF49E push edi
    W32(c.ecx + 0x28u, c.xmm[5].u[0]);  // 002CF49F movss [ecx+0x28], xmm5
    W16(c.ecx + 0x2u, uint16_t(0xFFFFu));  // 002CF4A4 mov word ptr [ecx+0x02], 0xFFFF
    W16(c.ecx, uint16_t(0x0u));  // 002CF4AA mov word ptr [ecx], 0x00
    CallAt(c, 0x002BE5A0, 0x002CF4B4);  // 002CF4AF call 0x002BE5A0
    c.esp = c.esp + 0x8u;  // 002CF4B4 add esp, 0x08
    c.edx = c.edi;  // 002CF4B7 mov edx, edi
    CallAt(c, 0x002AEBF0, 0x002CF4BE);  // 002CF4B9 call 0x002AEBF0
    if (c.edi != 0) goto loc_002CF3B0;  // 002CF4C0 jnz 0x002CF3B0
loc_002CF4C6:
    c.edi = Pop(c);  // 002CF4C6 pop edi
    c.ebp = Pop(c);  // 002CF4C7 pop ebp
    c.eax = 0x1u;  // 002CF4C8 mov eax, 0x01
    c.ebx = Pop(c);  // 002CF4CD pop ebx
    c.esp = c.esp + 0xCu;  // 002CF4CE add esp, 0x0C
    return Ret(c);  // 002CF4D1 ret
loc_002CF4D2:
    c.eax = R32(c.esp + 0x14u);  // 002CF4D2 mov eax, [esp+0x14]
    c.edi = Pop(c);  // 002CF4D6 pop edi
    c.ebp = Pop(c);  // 002CF4D7 pop ebp
    c.ebx = Pop(c);  // 002CF4D8 pop ebx
    c.esp = c.esp + 0xCu;  // 002CF4D9 add esp, 0x0C
    return Ret(c);  // 002CF4DC ret
}

// AnimTree_BlendWeightsForModel (002CF530)
// AnimTree_BlendWeightsForModel (object in edi, blend time in xmm0 to 0x92f550): each of the object's trees (+0,
// count +0x2e) through 0x2c9c20 from the root
void AnimTree_BlendWeightsForModel(X86Context& c) {
    uint32_t ua = 0;
    if (R32(c.edi) == 0x0u) goto loc_002CF570;  // 002CF533 jz 0x002CF570
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x2Eu)));  // 002CF535 mov al, byte ptr [edi+0x2E]
    Push(c, c.esi);  // 002CF538 push esi
    c.esi = 0u;  // 002CF539 xor esi, esi
    ua = (c.eax & 0xFF);
    W32(0x92F550u, c.xmm[0].u[0]);  // 002CF53D movss [0x0092F550], xmm0
    if (int8_t(ua) == 0) goto loc_002CF56F;  // 002CF545 jbe 0x002CF56F
    goto loc_002CF550;  // 002CF547 jmp 0x002CF550
loc_002CF550:
    c.eax = R32(c.edi + c.esi * 4);  // 002CF550 mov eax, [edi+esi*4]
    ua = c.eax;
    W32(0x928588u, c.eax);  // 002CF555 mov [0x00928588], eax
    if (ua != 0) {  // 002CF55A jz 0x002CF566
        Push(c, 0x0u);  // 002CF55C push 0x00
        CallAt(c, 0x002C9C20, 0x002CF563);  // 002CF55E call 0x002C9C20
        c.esp = c.esp + 0x4u;  // 002CF563 add esp, 0x04
    }
    c.eax = uint32_t(R8(c.edi + 0x2Eu));  // 002CF566 movzx eax, byte ptr [edi+0x2E]
    c.esi = c.esi + 1u;  // 002CF56A inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_002CF550;  // 002CF56D jl 0x002CF550
loc_002CF56F:
    c.esi = Pop(c);  // 002CF56F pop esi
loc_002CF570:
    return Ret(c);  // 002CF570 ret
}

// AnimTree_AdvanceTime_r (002CF580)
// AnimTree_AdvanceTime_r (cdecl: index, dt, notify; the tree info at 0x928588): node `index`'s anim (+0x18, the
// 0x965cf0 entry; none, or weight +0x24 at 0, does nothing) steps by rate (+0x28) times dt. A leaf (its data loaded
// by 0x2bfb90) steps over its data's length (+0x38) from its time (+0x14), wrapping by whole loops (+0x1a) when the
// data loops (+0x34 & 1), else stopping at 1 (or doing nothing at 0); past its next note (+0x10 at loop +0x18) the
// notetracks run (0x2c45f0) when notifying, then the time (+0x10) and loop (+0x18) are kept. A synced node (+0x34 &
// 3) steps times its average frequency (0x2af0a0), notes through 0x2c9b80, the sync through 0x2aefe0. Others step
// their children with the scaled dt (kept in dt's slot). Notify is cleared (its slot) when weight +0x20 is 0; the
// leaf keeps its new time in index's slot. eax as the game leaves it
void AnimTree_AdvanceTime_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(0x928588u);  // 002CF580 mov ecx, [0x00928588]
    Push(c, c.ebx);  // 002CF586 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002CF587 mov ebx, [esp+0x08]
    SetLow16(c.eax, uint32_t(R16(c.ecx + c.ebx * 2 + 0x18u)));  // 002CF58B mov ax, word ptr [ecx+ebx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002CF822;  // 002CF593 jz 0x002CF822
    c.xmm[2] = X86Xmm{};  // 002CF599 xorps xmm2, xmm2
    c.eax = (c.eax & 0xFFFF);  // 002CF59C movzx eax, ax
    Push(c, c.esi);  // 002CF59F push esi
    c.esi = c.eax + c.eax * 2;  // 002CF5A0 lea esi, [eax+eax*2]
    c.esi = c.esi << 4u;  // 002CF5A3 shl esi, 0x04
    c.esi = c.esi + 0x965CF0u;  // 002CF5A6 add esi, 0x965CF0
    LoadSS(c, 0, R32(c.esi + 0x24u));  // 002CF5AC movss xmm0, dword ptr [esi+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002CF5B4 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002CF821;  // 002CF5B8 jnp 0x002CF821
    LoadSS(c, 0, R32(c.esi + 0x20u));  // 002CF5BE movss xmm0, dword ptr [esi+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002CF5C6 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CF5CA jp 0x002CF5D1
        W8(c.esp + 0x14u, uint8_t(0x0u));  // 002CF5CC mov byte ptr [esp+0x14], 0x00
    }
    c.ecx = R32(c.ecx + 0x8u);  // 002CF5D1 mov ecx, [ecx+0x08]
    c.edx = R32(c.ecx + 0x4u);  // 002CF5D4 mov edx, [ecx+0x04]
    c.ecx = c.ecx + 0x4u;  // 002CF5D7 add ecx, 0x04
    ua = c.ebx; ub = c.edx;
    c.eax = c.ebx;  // 002CF5DC mov eax, ebx
    if (ua >= ub) {  // 002CF5DE jb 0x002CF5E2
        c.eax = 0u;  // 002CF5E0 xor eax, eax
    }
    c.edx = R32(c.ecx + 0x4u);  // 002CF5E2 mov edx, [ecx+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002CF5E5 imul eax, eax, 0x38
    Push(c, c.ebp);  // 002CF5E8 push ebp
    c.eax = c.eax + c.edx;  // 002CF5E9 add eax, edx
    Push(c, c.edi);  // 002CF5EB push edi
    c.edi = c.eax;  // 002CF5EC mov edi, eax
    c.ebp = uint32_t(R16(c.edi + 0x20u));  // 002CF5EE movzx ebp, word ptr [edi+0x20]
    if (c.ebp != 0) goto loc_002CF719;  // 002CF5F4 jnz 0x002CF719
    c.eax = R32(c.edi + 0x24u);  // 002CF5FA mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002CF5FF jnz 0x002CF609
        CallAt(c, 0x002BFB90, 0x002CF606);  // 002CF601 call 0x002BFB90
        c.xmm[2] = X86Xmm{};  // 002CF606 xorps xmm2, xmm2
    }
    c.ecx = R32(c.edi + 0x24u);  // 002CF609 mov ecx, [edi+0x24]
    ua = c.ecx;
    LoadSS(c, 1, R32(0x83EB20u));  // 002CF60E movss xmm1, dword ptr [0x0083EB20]
    if (ua != 0) {  // 002CF616 jz 0x002CF634
        LoadSS(c, 0, R32(c.ecx + 0x38u));  // 002CF618 movss xmm0, dword ptr [ecx+0x38]
        SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], c.xmm[2].f[0]));  // 002CF620 lahf
        if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 002CF624 jnp 0x002CF62F
            c.xmm[3] = c.xmm[1];  // 002CF626 movaps xmm3, xmm1
            c.xmm[3].f[0] = c.xmm[3].f[0] / c.xmm[0].f[0];  // 002CF629 divss xmm3, xmm0
            goto loc_002CF637;  // 002CF62D jmp 0x002CF637
        }
        c.xmm[3] = c.xmm[2];  // 002CF62F movaps xmm3, xmm2
        goto loc_002CF637;  // 002CF632 jmp 0x002CF637
    }
    c.xmm[3] = c.xmm[1];  // 002CF634 movaps xmm3, xmm1
loc_002CF637:
    ua = c.ecx;
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 002CF639 movss xmm0, dword ptr [esi+0x28]
    SetLow16(c.ebp, uint32_t(R16(c.esi + 0x1Au)));  // 002CF63E mov bp, word ptr [esi+0x1A]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 002CF642 mulss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 002CF646 mulss xmm0, [esp+0x18]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x14u));  // 002CF64C addss xmm0, [esi+0x14]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CF651 movss [esp+0x14], xmm0
    if (ua != 0) {  // 002CF657 jz 0x002CF661
        SetLow8(c.ecx, uint32_t(R8(c.ecx + 0x34u)));  // 002CF659 mov cl, byte ptr [ecx+0x34]
        SetLow8(c.ecx, (c.ecx & 0xFF) & 0x1u);  // 002CF65C and cl, 0x01
        if ((c.ecx & 0xFF) != 0) goto loc_002CF679;  // 002CF65F jnz 0x002CF679
    }
    if (c.xmm[0].f[0] >= c.xmm[1].f[0]) {  // 002CF664 jb 0x002CF66E
        W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 002CF666 movss [esp+0x14], xmm1
        goto loc_002CF6B0;  // 002CF66C jmp 0x002CF6B0
    }
    if (c.xmm[2].f[0] >= c.xmm[0].f[0]) goto loc_002CF81F;  // 002CF671 jnb 0x002CF81F
    goto loc_002CF6B6;  // 002CF677 jmp 0x002CF6B6
loc_002CF679:
    if (!(c.xmm[2].f[0] > c.xmm[0].f[0])) goto loc_002CF690;  // 002CF67C jbe 0x002CF690
    // 002CF67E mov edi, edi (filler)
loc_002CF680:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002CF680 addss xmm0, xmm1
    c.ebp = c.ebp - 1u;  // 002CF684 dec ebp
    fa = c.xmm[2].f[0]; fb = c.xmm[0].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CF688 movss [esp+0x14], xmm0
    if (fa > fb) goto loc_002CF680;  // 002CF68E jnbe 0x002CF680
loc_002CF690:
    if (!(c.xmm[0].f[0] >= c.xmm[1].f[0])) goto loc_002CF6B6;  // 002CF693 jb 0x002CF6B6
    goto loc_002CF6A0;  // 002CF695 jmp 0x002CF6A0
loc_002CF697:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002CF697 movss xmm0, dword ptr [esp+0x14]
    // 002CF69D lea ecx, [ecx] (filler)
loc_002CF6A0:
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002CF6A0 subss xmm0, xmm1
    c.ebp = c.ebp + 1u;  // 002CF6A4 inc ebp
    fa = c.xmm[0].f[0]; fb = c.xmm[1].f[0];
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002CF6A8 movss [esp+0x14], xmm0
    if (fa >= fb) goto loc_002CF697;  // 002CF6AE jnb 0x002CF697
loc_002CF6B0:
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002CF6B0 movss xmm0, dword ptr [esp+0x14]
loc_002CF6B6:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x18u)));  // 002CF6B6 mov ax, word ptr [esi+0x18]
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002CF6BA movss xmm2, dword ptr [esi+0x10]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002CF6BF movsx ecx, ax
    c.edx = uint32_t(int32_t(int16_t((c.ebp & 0xFFFF))));  // 002CF6C2 movsx edx, bp
    c.edx = c.edx - c.ecx;  // 002CF6C5 sub edx, ecx
    c.xmm[1].f[0] = float(int32_t(c.edx));  // 002CF6C7 cvtsi2ss xmm1, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[0].f[0];  // 002CF6CB subss xmm2, xmm0
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_002CF81F;  // 002CF6D2 jnbe 0x002CF81F
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 002CF6D8 mov cl, byte ptr [esp+0x1C]
    if ((c.ecx & 0xFF) != 0) {  // 002CF6DE jz 0x002CF70B
        W32(0x927F58u, c.xmm[0].u[0]);  // 002CF6E0 movss [0x00927F58], xmm0
        LoadSS(c, 0, R32(c.esi + 0x10u));  // 002CF6E8 movss xmm0, dword ptr [esi+0x10]
        Push(c, c.edi);  // 002CF6ED push edi
        Push(c, c.esi);  // 002CF6EE push esi
        W32(0x93E754u, c.xmm[0].u[0]);  // 002CF6EF movss [0x0093E754], xmm0
        W16(0x935114u, uint16_t((c.eax & 0xFFFF)));  // 002CF6F7 mov word ptr [0x00935114], ax
        CallAt(c, 0x002C45F0, 0x002CF702);  // 002CF6FD call 0x002C45F0
        LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002CF702 movss xmm0, dword ptr [esp+0x1C]
        c.esp = c.esp + 0x8u;  // 002CF708 add esp, 0x08
    }
    c.edi = Pop(c);  // 002CF70B pop edi
    W16(c.esi + 0x18u, uint16_t((c.ebp & 0xFFFF)));  // 002CF70C mov word ptr [esi+0x18], bp
    c.ebp = Pop(c);  // 002CF710 pop ebp
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 002CF711 movss [esi+0x10], xmm0
    c.esi = Pop(c);  // 002CF716 pop esi
    c.ebx = Pop(c);  // 002CF717 pop ebx
    return Ret(c);  // 002CF718 ret
loc_002CF719:
    if ((uint32_t(R8(c.edi + 0x34u)) & 0x3u) == 0) goto loc_002CF7EA;  // 002CF71D jz 0x002CF7EA
    Push(c, c.ebx);  // 002CF723 push ebx
    CallAt(c, 0x002AF0A0, 0x002CF729);  // 002CF724 call 0x002AF0A0
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esi + 0x28u));  // 002CF729 mulss xmm0, [esi+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 002CF72E mulss xmm0, [esp+0x1C]
    SetLow8(c.eax, uint32_t(R8(c.edi + 0x34u)));  // 002CF734 mov al, byte ptr [edi+0x34]
    LoadSS(c, 1, R32(c.esi + 0x14u));  // 002CF737 movss xmm1, dword ptr [esi+0x14]
    SetLow16(c.ebp, uint32_t(R16(c.esi + 0x1Au)));  // 002CF73C mov bp, word ptr [esi+0x1A]
    c.esp = c.esp + 0x4u;  // 002CF740 add esp, 0x04
    ua = (c.eax & 0xFF); ub = 0x2u;
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CF745 addss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 002CF749 movss xmm0, dword ptr [0x0083EB20]
    if ((ua & ub) != 0) {  // 002CF751 jz 0x002CF768
        if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002CF756 jb 0x002CF75D
            c.xmm[1] = c.xmm[0];  // 002CF758 movaps xmm1, xmm0
            goto loc_002CF78A;  // 002CF75B jmp 0x002CF78A
        }
        if (c.xmm[2].f[0] >= c.xmm[1].f[0]) goto loc_002CF81F;  // 002CF760 jnb 0x002CF81F
        goto loc_002CF78A;  // 002CF766 jmp 0x002CF78A
    }
    if (!(c.xmm[2].f[0] > c.xmm[1].f[0])) goto loc_002CF77A;  // 002CF76B jbe 0x002CF77A
    // 002CF76D lea ecx, [ecx] (filler)
loc_002CF770:
    c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002CF770 addss xmm1, xmm0
    c.ebp = c.ebp - 1u;  // 002CF774 dec ebp
    if (c.xmm[2].f[0] > c.xmm[1].f[0]) goto loc_002CF770;  // 002CF778 jnbe 0x002CF770
loc_002CF77A:
    if (!(c.xmm[1].f[0] >= c.xmm[0].f[0])) goto loc_002CF78A;  // 002CF77D jb 0x002CF78A
loc_002CF780:
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[0].f[0];  // 002CF780 subss xmm1, xmm0
    c.ebp = c.ebp + 1u;  // 002CF784 inc ebp
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) goto loc_002CF780;  // 002CF788 jnb 0x002CF780
loc_002CF78A:
    SetLow16(c.eax, uint32_t(R16(c.esi + 0x18u)));  // 002CF78A mov ax, word ptr [esi+0x18]
    LoadSS(c, 2, R32(c.esi + 0x10u));  // 002CF78E movss xmm2, dword ptr [esi+0x10]
    c.ecx = uint32_t(int32_t(int16_t((c.eax & 0xFFFF))));  // 002CF793 movsx ecx, ax
    c.edx = uint32_t(int32_t(int16_t((c.ebp & 0xFFFF))));  // 002CF796 movsx edx, bp
    c.edx = c.edx - c.ecx;  // 002CF799 sub edx, ecx
    c.xmm[0].f[0] = float(int32_t(c.edx));  // 002CF79B cvtsi2ss xmm0, edx
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 002CF79F subss xmm2, xmm1
    if (c.xmm[2].f[0] > c.xmm[0].f[0]) goto loc_002CF81F;  // 002CF7A6 jnbe 0x002CF81F
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x1Cu)));  // 002CF7A8 mov cl, byte ptr [esp+0x1C]
    ua = (c.ecx & 0xFF);
    W32(0x927F58u, c.xmm[1].u[0]);  // 002CF7AE movss [0x00927F58], xmm1
    if (ua != 0) {  // 002CF7B6 jz 0x002CF7D5
        LoadSS(c, 0, R32(c.esi + 0x10u));  // 002CF7B8 movss xmm0, dword ptr [esi+0x10]
        Push(c, c.edi);  // 002CF7BD push edi
        Push(c, c.esi);  // 002CF7BE push esi
        W32(0x93E754u, c.xmm[0].u[0]);  // 002CF7BF movss [0x0093E754], xmm0
        W16(0x935114u, uint16_t((c.eax & 0xFFFF)));  // 002CF7C7 mov word ptr [0x00935114], ax
        CallAt(c, 0x002C9B80, 0x002CF7D2);  // 002CF7CD call 0x002C9B80
        c.esp = c.esp + 0x8u;  // 002CF7D2 add esp, 0x08
    }
    Push(c, c.ebx);  // 002CF7D5 push ebx
    W16(0x93EF64u, uint16_t((c.ebp & 0xFFFF)));  // 002CF7D6 mov word ptr [0x0093EF64], bp
    CallAt(c, 0x002AEFE0, 0x002CF7E2);  // 002CF7DD call 0x002AEFE0
    c.esp = c.esp + 0x4u;  // 002CF7E2 add esp, 0x04
    c.edi = Pop(c);  // 002CF7E5 pop edi
    c.ebp = Pop(c);  // 002CF7E6 pop ebp
    c.esi = Pop(c);  // 002CF7E7 pop esi
    c.ebx = Pop(c);  // 002CF7E8 pop ebx
    return Ret(c);  // 002CF7E9 ret
loc_002CF7EA:
    LoadSS(c, 0, R32(c.esi + 0x28u));  // 002CF7EA movss xmm0, dword ptr [esi+0x28]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x18u));  // 002CF7EF mulss xmm0, [esp+0x18]
    c.esi = 0u;  // 002CF7F5 xor esi, esi
    ua = c.ebp;
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002CF7F9 movss [esp+0x18], xmm0
    if (int32_t(ua) <= 0) goto loc_002CF81F;  // 002CF7FF jle 0x002CF81F
    c.ebx = R32(c.esp + 0x18u);  // 002CF801 mov ebx, [esp+0x18]
loc_002CF805:
    c.eax = R32(c.esp + 0x1Cu);  // 002CF805 mov eax, [esp+0x1C]
    c.ecx = uint32_t(R16(c.edi + 0x36u));  // 002CF809 movzx ecx, word ptr [edi+0x36]
    Push(c, c.eax);  // 002CF80D push eax
    c.ecx = c.ecx + c.esi;  // 002CF80E add ecx, esi
    Push(c, c.ebx);  // 002CF810 push ebx
    Push(c, c.ecx);  // 002CF811 push ecx
    CallAt(c, 0x002CF580, 0x002CF817);  // 002CF812 call 0x002CF580
    c.esp = c.esp + 0xCu;  // 002CF817 add esp, 0x0C
    c.esi = c.esi + 1u;  // 002CF81A inc esi
    if (int32_t(c.esi) < int32_t(c.ebp)) goto loc_002CF805;  // 002CF81D jl 0x002CF805
loc_002CF81F:
    c.edi = Pop(c);  // 002CF81F pop edi
    c.ebp = Pop(c);  // 002CF820 pop ebp
loc_002CF821:
    c.esi = Pop(c);  // 002CF821 pop esi
loc_002CF822:
    c.ebx = Pop(c);  // 002CF822 pop ebx
    return Ret(c);  // 002CF823 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002AEBF0) { decomp::exact::AnimTree_UpdateNoteIndex(ctx); }
DECOMP_FUNC(002BE5A0) { decomp::exact::AnimTree_ResetTime(ctx); }
DECOMP_FUNC(002CED30) { decomp::exact::AnimTree_FlushClearLists(ctx); }
DECOMP_FUNC(002CF090) { decomp::exact::AnimTree_SetGoalWeight(ctx); }
DECOMP_FUNC(002CF220) { decomp::exact::AnimTree_ActivateParents(ctx); }
DECOMP_FUNC(002CF330) { decomp::exact::AnimTree_SetKnobAll(ctx); }
DECOMP_FUNC(002CF530) { decomp::exact::AnimTree_BlendWeightsForModel(ctx); }
DECOMP_FUNC(002CF580) { decomp::exact::AnimTree_AdvanceTime_r(ctx); }
