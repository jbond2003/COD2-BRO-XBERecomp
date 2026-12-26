// anim/dobj: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// AnimTree_IsActive (002B7B70): 1 when the node's parents are active and it has an active leaf, else 0 (in: EAX,
// EDI)
void AnimTree_IsActive(X86Context& c) {
    Push(c, c.esi);  // 002B7B70 push esi
    c.esi = c.eax;  // 002B7B71 mov esi, eax
    c.ecx = c.edi;  // 002B7B73 mov ecx, edi
    CallAt(c, 0x002AEEF0, 0x002B7B7A);  // 002B7B75 call 0x002AEEF0
    if ((c.eax & 0xFF) == 0) goto loc_002B7B93;  // 002B7B7C jz 0x002B7B93
    Push(c, c.edi);  // 002B7B7E push edi
    Push(c, c.esi);  // 002B7B7F push esi
    CallAt(c, 0x002AEE60, 0x002B7B85);  // 002B7B80 call 0x002AEE60
    c.esp = c.esp + 0x8u;  // 002B7B85 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_002B7B93;  // 002B7B8A jz 0x002B7B93
    c.eax = 0x1u;  // 002B7B8C mov eax, 0x01
    c.esi = Pop(c);  // 002B7B91 pop esi
    return Ret(c);  // 002B7B92 ret
loc_002B7B93:
    c.eax = 0u;  // 002B7B93 xor eax, eax
    c.esi = Pop(c);  // 002B7B95 pop esi
    return Ret(c);  // 002B7B96 ret
}

// DObj_GetAnimRootTransform (002B7BA0)
// DObj_GetAnimRootTransform (cdecl: the 8-float out, the model): out set to the identity rotation (0, 0, 0, 1) and no
// move, its last float the word the game's frame never wrote (its copy reads one word past its locals); then when
// the model has an animation tree (+0x20) whose first used part's (+0x38, slots from +0x24) model (+8, +0x38) and
// the tree's own (+0x68) are both of the root type 0x903fdc, the tree's root transform copied (0x86d30, the tree in ecx). eax as the
// game's code leaves it
void DObj_GetAnimRootTransform(X86Context& c) {
    Push(c, c.ebp);  // 002B7BA0 push ebp
    c.ebp = c.esp;  // 002B7BA1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002B7BA3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x24u;  // 002B7BA6 sub esp, 0x24
    LoadSS(c, 0, R32(0x83EB20u));  // 002B7BA9 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 002B7BB1 push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 002B7BB2 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002B7BB5 movss [esp+0x14], xmm0
    c.xmm[0] = X86Xmm{};  // 002B7BBB xorps xmm0, xmm0
    Push(c, c.esi);  // 002B7BBE push esi
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 002B7BBF movss [esp+0x14], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002B7BC5 movss [esp+0x10], xmm0
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 002B7BCB movss [esp+0x0C], xmm0
    c.xmm[1] = M128(c.esp + 0xCu);  // 002B7BD1 movaps xmm1, [esp+0x0C]
    Push(c, c.edi);  // 002B7BD6 push edi
    c.edi = R32(c.ebp + 0x8u);  // 002B7BD7 mov edi, [ebp+0x08]
    c.ecx = 0x8u;  // 002B7BDA mov ecx, 0x08
    c.esi = c.esp + 0x10u;  // 002B7BDF lea esi, [esp+0x10]
    M128(c.esp + 0x10u) = c.xmm[1];  // 002B7BE3 movaps [esp+0x10], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002B7BE8 movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002B7BEE movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 002B7BF4 movss [esp+0x28], xmm0
    x86_rep_movs(c, kernel::g_base, 4);  // 002B7BFA rep movsd
    c.eax = R32(c.ebx + 0x20u);  // 002B7BFC mov eax, [ebx+0x20]
    if (c.eax == 0) goto loc_002B7C50;  // 002B7C01 jz 0x002B7C50
    c.edx = R32(c.ebx + 0x38u);  // 002B7C03 mov edx, [ebx+0x38]
    c.esi = R32(c.edx + 0x24u);  // 002B7C06 mov esi, [edx+0x24]
    c.eax = c.edx + 0x24u;  // 002B7C09 lea eax, [edx+0x24]
    c.ecx = 0u;  // 002B7C0C xor ecx, ecx
    if (c.esi != 0) goto loc_002B7C1D;  // 002B7C10 jnz 0x002B7C1D
loc_002B7C12:
    c.esi = R32(c.eax + 0x4u);  // 002B7C12 mov esi, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 002B7C15 add eax, 0x04
    c.ecx = c.ecx + 1u;  // 002B7C18 inc ecx
    if (c.esi == 0) goto loc_002B7C12;  // 002B7C1B jz 0x002B7C12
loc_002B7C1D:
    c.eax = R32(c.edx + c.ecx * 4 + 0x24u);  // 002B7C1D mov eax, [edx+ecx*4+0x24]
    c.ecx = R32(c.eax + 0x8u);  // 002B7C21 mov ecx, [eax+0x08]
    c.eax = R32(c.ecx + 0x38u);  // 002B7C24 mov eax, [ecx+0x38]
    if (c.eax == 0) goto loc_002B7C50;  // 002B7C29 jz 0x002B7C50
    c.edx = R32(0x903FDCu);  // 002B7C2B mov edx, [0x00903FDC]
    if (R32(c.eax) != c.edx) goto loc_002B7C50;  // 002B7C33 jnz 0x002B7C50
    c.eax = R32(c.ebx + 0x68u);  // 002B7C35 mov eax, [ebx+0x68]
    if (c.eax == 0) goto loc_002B7C50;  // 002B7C3A jz 0x002B7C50
    c.ecx = R32(c.eax);  // 002B7C3C mov ecx, [eax]
    if (c.ecx == 0) goto loc_002B7C50;  // 002B7C40 jz 0x002B7C50
    if (R32(c.ecx) != c.edx) goto loc_002B7C50;  // 002B7C44 jnz 0x002B7C50
    c.edx = R32(c.ebp + 0x8u);  // 002B7C46 mov edx, [ebp+0x08]
    Push(c, c.edx);  // 002B7C49 push edx
    Push(c, c.eax);  // 002B7C4A push eax
    CallAt(c, 0x00086D30, 0x002B7C50);  // 002B7C4B call 0x00086D30
loc_002B7C50:
    c.edi = Pop(c);  // 002B7C50 pop edi
    c.esi = Pop(c);  // 002B7C51 pop esi
    c.ebx = Pop(c);  // 002B7C52 pop ebx
    c.esp = c.ebp;  // 002B7C53 mov esp, ebp
    c.ebp = Pop(c);  // 002B7C55 pop ebp
    return Ret(c);  // 002B7C56 ret
}

// AnimTree_CheckNotes_r (002B7C60)
// AnimTree_CheckNotes_r (cdecl: anim, node; the tree info at 0x928588): xmm0 the smallest time to the next note over
// the node's children with an anim of weight (+0x24) and goal weight (+0x20) other than 0, from 1 (kept in the node's
// argument slot). eax as the game's lahf, loads and calls leave it
void AnimTree_CheckNotes_r(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(0x95F51Cu);  // 002B7C60 mov eax, [0x0095F51C]
    c.esp = c.esp - 0x8u;  // 002B7C65 sub esp, 0x08
    ua = c.eax;
    Push(c, c.ebx);  // 002B7C6A push ebx
    c.ebx = R32(c.esp + 0x14u);  // 002B7C6B mov ebx, [esp+0x14]
    Push(c, c.edi);  // 002B7C6F push edi
    if (ua != 0) {  // 002B7C70 jz 0x002B7C79
        c.eax = R32(c.esp + 0x14u);  // 002B7C72 mov eax, [esp+0x14]
        c.ecx = R32(c.eax + 0x4u);  // 002B7C76 mov ecx, [eax+0x04]
    }
    LoadSS(c, 0, R32(0x83EB20u));  // 002B7C79 movss xmm0, dword ptr [0x0083EB20]
    c.edi = 0u;  // 002B7C81 xor edi, edi
    ua = uint32_t(R16(c.ebx + 0x20u)); ub = (c.edi & 0xFFFF);
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 002B7C87 movss [esp+0x18], xmm0
    if (ua <= ub) goto loc_002B7D3E;  // 002B7C8D jbe 0x002B7D3E
    Push(c, c.ebp);  // 002B7C93 push ebp
    Push(c, c.esi);  // 002B7C94 push esi
    goto loc_002B7CA0;  // 002B7C95 jmp 0x002B7CA0
loc_002B7CA0:
    c.ecx = uint32_t(R16(c.ebx + 0x36u));  // 002B7CA0 movzx ecx, word ptr [ebx+0x36]
    c.esi = R32(0x928588u);  // 002B7CA4 mov esi, [0x00928588]
    c.ecx = c.ecx + c.edi;  // 002B7CAA add ecx, edi
    SetLow16(c.eax, uint32_t(R16(c.esi + c.ecx * 2 + 0x18u)));  // 002B7CAC mov ax, word ptr [esi+ecx*2+0x18]
    if ((c.eax & 0xFFFF) == 0) goto loc_002B7D2F;  // 002B7CB4 jz 0x002B7D2F
    c.xmm[0] = X86Xmm{};  // 002B7CB6 xorps xmm0, xmm0
    c.eax = (c.eax & 0xFFFF);  // 002B7CB9 movzx eax, ax
    c.edx = c.eax + c.eax * 2;  // 002B7CBC lea edx, [eax+eax*2]
    c.edx = c.edx << 4u;  // 002B7CBF shl edx, 0x04
    c.edx = c.edx + 0x965CF0u;  // 002B7CC2 add edx, 0x965CF0
    LoadSS(c, 1, R32(c.edx + 0x24u));  // 002B7CC8 movss xmm1, dword ptr [edx+0x24]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002B7CD0 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B7D2F;  // 002B7CD4 jnp 0x002B7D2F
    LoadSS(c, 1, R32(c.edx + 0x20u));  // 002B7CD6 movss xmm1, dword ptr [edx+0x20]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 002B7CDE lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_002B7D2F;  // 002B7CE2 jnp 0x002B7D2F
    c.esi = R32(c.esi + 0x8u);  // 002B7CE4 mov esi, [esi+0x08]
    c.ebp = R32(c.esi + 0x4u);  // 002B7CE7 mov ebp, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 002B7CEA add esi, 0x04
    ua = c.ecx; ub = c.ebp;
    c.eax = c.ecx;  // 002B7CEF mov eax, ecx
    if (ua >= ub) {  // 002B7CF1 jb 0x002B7CF5
        c.eax = 0u;  // 002B7CF3 xor eax, eax
    }
    c.ebp = R32(c.esi + 0x4u);  // 002B7CF5 mov ebp, [esi+0x04]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x38u));  // 002B7CF8 imul eax, eax, 0x38
    c.eax = c.eax + c.ebp;  // 002B7CFB add eax, ebp
    Push(c, c.eax);  // 002B7CFD push eax
    Push(c, c.edx);  // 002B7CFE push edx
    CallAt(c, 0x002B7C60, 0x002B7D04);  // 002B7CFF call 0x002B7C60
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002B7D04 movss [esp+0x1C], xmm0
    c.esp = c.esp + 0x8u;  // 002B7D0A add esp, 0x08
    c.eax = R32(c.esp + 0x14u);  // 002B7D0D mov eax, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 002B7D11 mov [esp+0x10], eax
    x87_push(c, double(F(c.esp + 0x10u)));  // 002B7D15 fld [esp+0x10]
    x87_push(c, double(F(c.esp + 0x20u)));  // 002B7D19 fld [esp+0x20]
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 002B7D1D fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 002B7D1F fstp st0
    if (!(da > db)) goto loc_002B7D2F;  // 002B7D21 jbe 0x002B7D2F
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002B7D23 movss xmm0, dword ptr [esp+0x10]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 002B7D29 movss [esp+0x20], xmm0
loc_002B7D2F:
    c.ecx = uint32_t(R16(c.ebx + 0x20u));  // 002B7D2F movzx ecx, word ptr [ebx+0x20]
    c.edi = c.edi + 1u;  // 002B7D33 inc edi
    if (int32_t(c.edi) < int32_t(c.ecx)) goto loc_002B7CA0;  // 002B7D36 jl 0x002B7CA0
    c.esi = Pop(c);  // 002B7D3C pop esi
    c.ebp = Pop(c);  // 002B7D3D pop ebp
loc_002B7D3E:
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002B7D3E movss xmm0, dword ptr [esp+0x18]
    c.edi = Pop(c);  // 002B7D44 pop edi
    c.ebx = Pop(c);  // 002B7D45 pop ebx
    c.esp = c.esp + 0x8u;  // 002B7D46 add esp, 0x08
    return Ret(c);  // 002B7D49 ret
}

// AnimTree_ClearGoalWeightAt (002C9B00): the time (the argument, 0 when below 0x83EB4C) passed to
// AnimTree_ClearGoalWeight_r with edx and ecx
void AnimTree_ClearGoalWeightAt(X86Context& c) {
    LoadSS(c, 0, R32(0x83EB4Cu));  // 002C9B00 movss xmm0, dword ptr [0x0083EB4C]
    if (c.xmm[0].f[0] > F(c.esp + 0x4u)) {  // 002C9B0D jbe 0x002C9B18
        c.xmm[0] = X86Xmm{};  // 002C9B0F xorps xmm0, xmm0
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 002C9B12 movss [esp+0x04], xmm0
    }
    c.eax = R32(c.esp + 0x4u);  // 002C9B18 mov eax, [esp+0x04]
    Push(c, c.eax);  // 002C9B1C push eax
    Push(c, c.ecx);  // 002C9B1D push ecx
    Push(c, c.edx);  // 002C9B1E push edx
    CallAt(c, 0x002C3E60, 0x002C9B24);  // 002C9B1F call 0x002C3E60
    c.esp = c.esp + 0xCu;  // 002C9B24 add esp, 0x0C
    return Ret(c);  // 002C9B27 ret
}

// DObj_DebugDrawIfModel (002CA180): the model's (eax +0x22C) animation trees drawn (DObj_DebugDrawAnimTrees) when it
// has one (in: EAX)
void DObj_DebugDrawIfModel(X86Context& c) {
    Push(c, c.edi);  // 002CA180 push edi
    c.edi = R32(c.eax + 0x22Cu);  // 002CA181 mov edi, [eax+0x22C]
    if (c.edi != 0) {  // 002CA189 jz 0x002CA190
        CallAt(c, 0x002C9B30, 0x002CA190);  // 002CA18B call 0x002C9B30
    }
    c.edi = Pop(c);  // 002CA190 pop edi
    return Ret(c);  // 002CA191 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(002B7B70) { decomp::exact::AnimTree_IsActive(ctx); }
DECOMP_FUNC(002B7BA0) { decomp::exact::DObj_GetAnimRootTransform(ctx); }
DECOMP_FUNC(002B7C60) { decomp::exact::AnimTree_CheckNotes_r(ctx); }
DECOMP_FUNC(002C9B00) { decomp::exact::AnimTree_ClearGoalWeightAt(ctx); }
DECOMP_FUNC(002CA180) { decomp::exact::DObj_DebugDrawIfModel(ctx); }
