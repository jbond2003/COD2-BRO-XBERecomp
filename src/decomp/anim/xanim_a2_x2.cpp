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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// AnimTree_SetKnob (002D7DB0)
// AnimTree_SetKnob (node in eax, goal in xmm5 (0 below 0x83eb4c); cdecl: tree info, blend time, rate, the anim's +4,
// -, restart): the siblings' goals cleared (0x2c3bd0), then as AnimTree_SetGoalWeightClamped with the goal written to
// the info's argument. eax UpdateNoteIndex's
void AnimTree_SetKnob(X86Context& c) {
    float fa = 0, fb = 0;
    LoadSS(c, 6, R32(0x83EB4Cu));  // 002D7DB0 movss xmm6, dword ptr [0x0083EB4C]
    fa = c.xmm[6].f[0]; fb = c.xmm[5].f[0];
    c.xmm[7] = X86Xmm{};  // 002D7DBB xorps xmm7, xmm7
    Push(c, c.ebx);  // 002D7DBE push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002D7DBF mov ebx, [esp+0x08]
    Push(c, c.esi);  // 002D7DC3 push esi
    Push(c, c.edi);  // 002D7DC4 push edi
    c.edi = c.eax;  // 002D7DC5 mov edi, eax
    if (fa > fb) {  // 002D7DC7 jbe 0x002D7DCC
        c.xmm[5] = c.xmm[7];  // 002D7DC9 movaps xmm5, xmm7
    }
    c.esi = R32(c.esp + 0x14u);  // 002D7DCC mov esi, [esp+0x14]
    Push(c, c.esi);  // 002D7DD0 push esi
    Push(c, c.edi);  // 002D7DD1 push edi
    Push(c, c.ebx);  // 002D7DD2 push ebx
    c.xmm[2] = c.xmm[5];  // 002D7DD3 movaps xmm2, xmm5
    CallAt(c, 0x002C3BD0, 0x002D7DDB);  // 002D7DD6 call 0x002C3BD0
    c.esp = c.esp + 0xCu;  // 002D7DDB add esp, 0x0C
    fa = c.xmm[6].f[0]; fb = c.xmm[5].f[0];
    W32(c.esp + 0x10u, c.xmm[5].u[0]);  // 002D7DE1 movss [esp+0x10], xmm5
    W32(0x928588u, c.ebx);  // 002D7DE7 mov [0x00928588], ebx
    if (fa > fb) {  // 002D7DED jbe 0x002D7DF5
        W32(c.esp + 0x10u, c.xmm[7].u[0]);  // 002D7DEF movss [esp+0x10], xmm7
    }
    c.eax = R32(c.esp + 0x18u);  // 002D7DF5 mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x10u);  // 002D7DF9 mov ecx, [esp+0x10]
    c.ebx = R32(c.esp + 0x1Cu);  // 002D7DFD mov ebx, [esp+0x1C]
    Push(c, 0x0u);  // 002D7E01 push 0x00
    Push(c, c.eax);  // 002D7E03 push eax
    Push(c, c.esi);  // 002D7E04 push esi
    Push(c, c.ecx);  // 002D7E05 push ecx
    CallAt(c, 0x002C9940, 0x002D7E0B);  // 002D7E06 call 0x002C9940
    Push(c, c.esi);  // 002D7E0B push esi
    c.eax = c.edi;  // 002D7E0C mov eax, edi
    CallAt(c, 0x002CF220, 0x002D7E13);  // 002D7E0E call 0x002CF220
    c.edx = R32(c.esp + 0x38u);  // 002D7E13 mov edx, [esp+0x38]
    Push(c, c.edx);  // 002D7E17 push edx
    Push(c, c.edi);  // 002D7E18 push edi
    CallAt(c, 0x002BE5A0, 0x002D7E1E);  // 002D7E19 call 0x002BE5A0
    c.esp = c.esp + 0x1Cu;  // 002D7E1E add esp, 0x1C
    c.edx = c.edi;  // 002D7E21 mov edx, edi
    c.edi = Pop(c);  // 002D7E23 pop edi
    c.esi = Pop(c);  // 002D7E24 pop esi
    c.ebx = Pop(c);  // 002D7E25 pop ebx
    return Jump(c, 0x002AEBF0);  // 002D7E26 jmp 0x002AEBF0
}

// AnimTree_SampleRoot (002E4650)
// AnimTree_SampleRootTransform / AnimTree_SampleRootTransformBetween (node in eax; cdecl: out, time / out, from, to):
// the node's anim data (+0x24, loaded by AnimData_EnsureLoaded when missing) opened as a clip player (0x93950: 0x30
// bytes; 0x87dd0 with the data and its +0x30), whose skeleton (+0xc, kept only with the type 0x903fdc) starts a pose
// object on the stack (0x87ad0); the player samples the root (0x881c0: the time, or from and to, with to + 1
// (0x83eb20) when it wrapped, written back to its argument), the root's transform (0x86d30) goes through 0x1cae0
// into 32 bytes at out, then the player and the pose object are freed. esp the function's entry esp; eax as the
// game leaves it
void AnimTree_SampleRoot(X86Context& c) {
    Push(c, c.ebp);  // 002E4650 push ebp
    c.ebp = c.esp;  // 002E4651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E4653 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x54u;  // 002E4656 sub esp, 0x54
    Push(c, c.ebx);  // 002E4659 push ebx
    Push(c, c.esi);  // 002E465A push esi
    Push(c, c.edi);  // 002E465B push edi
    c.edi = c.eax;  // 002E465C mov edi, eax
    c.eax = R32(c.edi + 0x24u);  // 002E465E mov eax, [edi+0x24]
    if (c.eax == 0) {  // 002E4663 jnz 0x002E466A
        CallAt(c, 0x002BFB90, 0x002E466A);  // 002E4665 call 0x002BFB90
    }
    c.esi = R32(c.edi + 0x24u);  // 002E466A mov esi, [edi+0x24]
    if (c.esi == 0) goto loc_002E4741;  // 002E466F jz 0x002E4741
    c.edi = R32(c.esi + 0x30u);  // 002E4675 mov edi, [esi+0x30]
    Push(c, 0x0u);  // 002E4678 push 0x00
    Push(c, 0x4u);  // 002E467A push 0x04
    Push(c, 0x30u);  // 002E467C push 0x30
    CallAt(c, 0x00093950, 0x002E4683);  // 002E467E call 0x00093950
    c.esp = c.esp + 0xCu;  // 002E4683 add esp, 0x0C
    if (c.eax == 0) goto loc_002E4741;  // 002E4688 jz 0x002E4741
    Push(c, c.edi);  // 002E468E push edi
    Push(c, c.esi);  // 002E468F push esi
    c.ecx = c.eax;  // 002E4690 mov ecx, eax
    CallAt(c, 0x00087DD0, 0x002E4697);  // 002E4692 call 0x00087DD0
    c.ebx = c.eax;  // 002E4697 mov ebx, eax
    if (c.ebx == 0) goto loc_002E4741;  // 002E469B jz 0x002E4741
    c.esi = R32(c.ebx + 0xCu);  // 002E46A1 mov esi, [ebx+0x0C]
    if (c.esi != 0) {  // 002E46A6 jz 0x002E46B2
        c.eax = R32(c.esi);  // 002E46A8 mov eax, [esi]
        if (c.eax == R32(0x903FDCu)) goto loc_002E46B4;  // 002E46B0 jz 0x002E46B4
    }
    c.esi = 0u;  // 002E46B2 xor esi, esi
loc_002E46B4:
    Push(c, 0x0u);  // 002E46B4 push 0x00
    Push(c, c.esi);  // 002E46B6 push esi
    c.ecx = c.esp + 0x18u;  // 002E46B7 lea ecx, [esp+0x18]
    CallAt(c, 0x00087AD0, 0x002E46C0);  // 002E46BB call 0x00087AD0
    LoadSS(c, 1, R32(c.ebp + 0xCu));  // 002E46C0 movss xmm1, dword ptr [ebp+0x0C]
    LoadSS(c, 0, R32(c.ebp + 0x10u));  // 002E46C5 movss xmm0, dword ptr [ebp+0x10]
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 002E46CD jbe 0x002E46DC
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB20u));  // 002E46CF addss xmm0, [0x0083EB20]
        W32(c.ebp + 0x10u, c.xmm[0].u[0]);  // 002E46D7 movss [ebp+0x10], xmm0
    }
    c.ecx = R32(c.esi + 0x60u);  // 002E46DC mov ecx, [esi+0x60]
    c.eax = R32(c.ebp + 0xCu);  // 002E46DF mov eax, [ebp+0x0C]
    Push(c, 0x0u);  // 002E46E2 push 0x00
    c.ecx = c.ecx - 1u;  // 002E46E4 dec ecx
    Push(c, c.ecx);  // 002E46E5 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 002E46E6 mov ecx, [ebp+0x10]
    c.esi = c.esi + 0xC8u;  // 002E46E9 add esi, 0xC8
    Push(c, c.esi);  // 002E46EF push esi
    c.edx = c.esp + 0x1Cu;  // 002E46F0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002E46F4 push edx
    Push(c, c.eax);  // 002E46F5 push eax
    Push(c, c.ecx);  // 002E46F6 push ecx
    c.ecx = c.ebx;  // 002E46F7 mov ecx, ebx
    CallAt(c, 0x000881C0, 0x002E46FE);  // 002E46F9 call 0x000881C0
    c.ecx = R32(c.esp + 0x10u);  // 002E46FE mov ecx, [esp+0x10]
    c.edx = c.esp + 0x20u;  // 002E4702 lea edx, [esp+0x20]
    Push(c, c.edx);  // 002E4706 push edx
    c.eax = c.esp + 0x14u;  // 002E4707 lea eax, [esp+0x14]
    Push(c, c.eax);  // 002E470B push eax
    CallAt(c, 0x00086D30, 0x002E4711);  // 002E470C call 0x00086D30
    c.edi = R32(c.ebp + 0x8u);  // 002E4711 mov edi, [ebp+0x08]
    c.ecx = c.esp + 0x20u;  // 002E4714 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 002E4718 push ecx
    c.edx = c.esp + 0x44u;  // 002E4719 lea edx, [esp+0x44]
    Push(c, c.edi);  // 002E471D push edi
    Push(c, c.edx);  // 002E471E push edx
    CallAt(c, 0x0001CAE0, 0x002E4724);  // 002E471F call 0x0001CAE0
    c.esi = c.eax;  // 002E4724 mov esi, eax
    c.esp = c.esp + 0xCu;  // 002E4726 add esp, 0x0C
    c.ecx = 0x8u;  // 002E4729 mov ecx, 0x08
    x86_rep_movs(c, kernel::g_base, 4);  // 002E472E rep movsd
    c.eax = R32(c.ebx);  // 002E4730 mov eax, [ebx]
    Push(c, 0x1u);  // 002E4732 push 0x01
    c.ecx = c.ebx;  // 002E4734 mov ecx, ebx
    CallAt(c, R32(c.eax), 0x002E4738);  // 002E4736 call [eax]
    c.ecx = c.esp + 0x10u;  // 002E4738 lea ecx, [esp+0x10]
    CallAt(c, 0x00086DA0, 0x002E4741);  // 002E473C call 0x00086DA0
loc_002E4741:
    c.edi = Pop(c);  // 002E4741 pop edi
    c.esi = Pop(c);  // 002E4742 pop esi
    c.ebx = Pop(c);  // 002E4743 pop ebx
    c.esp = c.ebp;  // 002E4744 mov esp, ebp
    c.ebp = Pop(c);  // 002E4746 pop ebp
    return Ret(c);  // 002E4747 ret
}

// AnimTree_GetRootDelta (002E6650)
// AnimTree_GetRootDelta: the root motion of the anim (eax) of the tree entry (ecx) from its start to time (a stack
// argument; 0x002e4570), its direction to dir (edi) and its translation to pos (esi)
void AnimTree_GetRootDelta(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E6650 push ebp
    c.ebp = c.esp;  // 002E6651 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E6653 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x60u;  // 002E6656 sub esp, 0x60
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002E665C jb 0x002E6660
        c.eax = 0u;  // 002E665E xor eax, eax
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002E6660 movss xmm0, dword ptr [0x0083EB20]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002E6668 imul eax, eax, 0x38
    c.edx = R32(c.ecx + 0x8u);  // 002E666B mov edx, [ecx+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E666E movss [esp+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002E6674 xorps xmm0, xmm0
    c.eax = c.eax + c.edx;  // 002E6677 add eax, edx
    ua = uint32_t(R16(c.eax + 0x20u)); ub = 0x0u;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002E667E movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002E6684 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 002E668A movss [esp], xmm0
    c.xmm[1] = M128(c.esp);  // 002E668F movaps xmm1, [esp]
    M128(c.esp) = c.xmm[1];  // 002E6693 movaps [esp], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E6697 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E669D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E66A3 movss [esp+0x18], xmm0
    if (ua == ub) {  // 002E66A9 jnz 0x002E66BC
        c.ecx = R32(c.ebp + 0x8u);  // 002E66AB mov ecx, [ebp+0x08]
        Push(c, c.ecx);  // 002E66AE push ecx
        c.edx = c.esp + 0x4u;  // 002E66AF lea edx, [esp+0x04]
        Push(c, c.edx);  // 002E66B3 push edx
        CallAt(c, 0x002E4570, 0x002E66B9);  // 002E66B4 call 0x002E4570
        c.esp = c.esp + 0x8u;  // 002E66B9 add esp, 0x08
    }
    c.eax = c.esp;  // 002E66BC lea eax, [esp]
    Push(c, c.eax);  // 002E66BF push eax
    c.ecx = c.esp + 0x24u;  // 002E66C0 lea ecx, [esp+0x24]
    CallAt(c, 0x0001C890, 0x002E66C9);  // 002E66C4 call 0x0001C890
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002E66C9 movss xmm0, dword ptr [esp+0x20]
    W32(c.edi, c.xmm[0].u[0]);  // 002E66CF movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002E66D3 movss xmm0, dword ptr [esp+0x24]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002E66D9 movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E66DE movss xmm0, dword ptr [esp+0x10]
    W32(c.esi, c.xmm[0].u[0]);  // 002E66E4 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002E66E8 movss xmm0, dword ptr [esp+0x14]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002E66EE movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E66F3 movss xmm0, dword ptr [esp+0x18]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002E66F9 movss [esi+0x08], xmm0
    c.esp = c.ebp;  // 002E66FE mov esp, ebp
    c.ebp = Pop(c);  // 002E6700 pop ebp
    return Ret(c);  // 002E6701 ret
}

// AnimTree_GetRootDeltaBetween (002E6710)
// AnimTree_GetRootDeltaBetween: the same between two times (stack arguments; 0x002e4650)
void AnimTree_GetRootDeltaBetween(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 002E6710 push ebp
    c.ebp = c.esp;  // 002E6711 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002E6713 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x60u;  // 002E6716 sub esp, 0x60
    if (c.eax >= R32(c.ecx + 0x4u)) {  // 002E671C jb 0x002E6720
        c.eax = 0u;  // 002E671E xor eax, eax
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002E6720 movss xmm0, dword ptr [0x0083EB20]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002E6728 imul eax, eax, 0x38
    c.edx = R32(c.ecx + 0x8u);  // 002E672B mov edx, [ecx+0x08]
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002E672E movss [esp+0x0C], xmm0
    c.xmm[0] = X86Xmm{};  // 002E6734 xorps xmm0, xmm0
    c.eax = c.eax + c.edx;  // 002E6737 add eax, edx
    ua = uint32_t(R16(c.eax + 0x20u)); ub = 0x0u;
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 002E673E movss [esp+0x08], xmm0
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002E6744 movss [esp+0x04], xmm0
    W32(c.esp, c.xmm[0].u[0]);  // 002E674A movss [esp], xmm0
    c.xmm[1] = M128(c.esp);  // 002E674F movaps xmm1, [esp]
    M128(c.esp) = c.xmm[1];  // 002E6753 movaps [esp], xmm1
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002E6757 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002E675D movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002E6763 movss [esp+0x18], xmm0
    if (ua == ub) {  // 002E6769 jnz 0x002E6780
        c.ecx = R32(c.ebp + 0xCu);  // 002E676B mov ecx, [ebp+0x0C]
        c.edx = R32(c.ebp + 0x8u);  // 002E676E mov edx, [ebp+0x08]
        Push(c, c.ecx);  // 002E6771 push ecx
        Push(c, c.edx);  // 002E6772 push edx
        c.ecx = c.esp + 0x8u;  // 002E6773 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 002E6777 push ecx
        CallAt(c, 0x002E4650, 0x002E677D);  // 002E6778 call 0x002E4650
        c.esp = c.esp + 0xCu;  // 002E677D add esp, 0x0C
    }
    c.edx = c.esp;  // 002E6780 lea edx, [esp]
    Push(c, c.edx);  // 002E6783 push edx
    c.ecx = c.esp + 0x24u;  // 002E6784 lea ecx, [esp+0x24]
    CallAt(c, 0x0001C890, 0x002E678D);  // 002E6788 call 0x0001C890
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002E678D movss xmm0, dword ptr [esp+0x20]
    W32(c.edi, c.xmm[0].u[0]);  // 002E6793 movss [edi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002E6797 movss xmm0, dword ptr [esp+0x24]
    W32(c.edi + 0x4u, c.xmm[0].u[0]);  // 002E679D movss [edi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002E67A2 movss xmm0, dword ptr [esp+0x10]
    W32(c.esi, c.xmm[0].u[0]);  // 002E67A8 movss [esi], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002E67AC movss xmm0, dword ptr [esp+0x14]
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 002E67B2 movss [esi+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002E67B7 movss xmm0, dword ptr [esp+0x18]
    W32(c.esi + 0x8u, c.xmm[0].u[0]);  // 002E67BD movss [esi+0x08], xmm0
    c.esp = c.ebp;  // 002E67C2 mov esp, ebp
    c.ebp = Pop(c);  // 002E67C4 pop ebp
    return Ret(c);  // 002E67C5 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002D7DB0) { decomp::exact::AnimTree_SetKnob(ctx); }
DECOMP_FUNC(002E4650) { decomp::exact::AnimTree_SampleRoot(ctx); }
DECOMP_FUNC(002E6650) { decomp::exact::AnimTree_GetRootDelta(ctx); }
DECOMP_FUNC(002E6710) { decomp::exact::AnimTree_GetRootDeltaBetween(ctx); }
