// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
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

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// FX_FreeEffect (00238540)
// an effect (esi) freed: its handle released (0x29560) and its slot put on the free list (0x988814, count 0x988810,
// at most 0xf0), the slot's first word the free count; the count in eax
void FX_FreeEffect(X86Context& c) {
    if (c.esi == 0) goto loc_0023856F;  // 00238542 jz 0x0023856F
    c.ecx = c.esi;  // 00238544 mov ecx, esi
    CallAt(c, 0x00029560, 0x0023854B);  // 00238546 call 0x00029560
    SetLow16(c.eax, uint32_t(R16(0x988810u)));  // 0023854B mov ax, word ptr [0x00988810]
    W16(c.esi, uint16_t((c.eax & 0xFFFF)));  // 00238551 mov word ptr [esi], ax
    c.eax = R32(0x988810u);  // 00238554 mov eax, [0x00988810]
    if (int32_t(c.eax) >= int32_t(0xF0u)) goto loc_0023856F;  // 0023855E jnl 0x0023856F
    c.ecx = R32(c.esi);  // 00238560 mov ecx, [esi]
    W32(c.eax * 4 + 0x988814u, c.ecx);  // 00238562 mov [eax*4+0x988814], ecx
    W32(0x988810u, R32(0x988810u) + 1u);  // 00238569 inc [0x00988810]
loc_0023856F:
    return Ret(c);  // 0023856F ret
}

// FX_KillEffectsOnEntity (0023B5C0)
// every effect on an entity let go: its effect handles (0x988ce8 whose +0x18 is the entity) released (0x29560),
// put back on the free list and cleared, and its global systems (0x9099ac, count 0x909b8c, +0x64 the entity) freed
// (0x95210) with the random numbers reset around it and replaced by the last; eax the system count
void FX_KillEffectsOnEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x988CF0u);  // 0023B5C0 mov eax, [0x00988CF0]
    Push(c, c.esi);  // 0023B5C5 push esi
    Push(c, c.edi);  // 0023B5C6 push edi
    c.edi = 0u;  // 0023B5C7 xor edi, edi
    if (int32_t(c.eax) <= 0) goto loc_0023B628;  // 0023B5CB jle 0x0023B628
    // 0023B5CD lea ecx, [ecx] (filler)
loc_0023B5D0:
    c.eax = R32(0x988CE8u);  // 0023B5D0 mov eax, [0x00988CE8]
    c.esi = R32(c.eax + c.edi * 4);  // 0023B5D5 mov esi, [eax+edi*4]
    if (c.esi == 0) goto loc_0023B61E;  // 0023B5DA jz 0x0023B61E
    c.ecx = R32(c.esp + 0xCu);  // 0023B5DC mov ecx, [esp+0x0C]
    if (R32(c.esi + 0x18u) != c.ecx) goto loc_0023B61E;  // 0023B5E3 jnz 0x0023B61E
    c.ecx = c.esi;  // 0023B5E5 mov ecx, esi
    CallAt(c, 0x00029560, 0x0023B5EC);  // 0023B5E7 call 0x00029560
    SetLow16(c.edx, uint32_t(R16(0x988810u)));  // 0023B5EC mov dx, word ptr [0x00988810]
    W16(c.esi, uint16_t((c.edx & 0xFFFF)));  // 0023B5F3 mov word ptr [esi], dx
    c.eax = R32(0x988810u);  // 0023B5F6 mov eax, [0x00988810]
    if (int32_t(c.eax) < int32_t(0xF0u)) {  // 0023B600 jnl 0x0023B611
        c.ecx = R32(c.esi);  // 0023B602 mov ecx, [esi]
        W32(c.eax * 4 + 0x988814u, c.ecx);  // 0023B604 mov [eax*4+0x988814], ecx
        W32(0x988810u, R32(0x988810u) + 1u);  // 0023B60B inc [0x00988810]
    }
    c.edx = R32(0x988CE8u);  // 0023B611 mov edx, [0x00988CE8]
    W32(c.edx + c.edi * 4, 0x0u);  // 0023B617 mov dword ptr [edx+edi*4], 0x00
loc_0023B61E:
    c.eax = R32(0x988CF0u);  // 0023B61E mov eax, [0x00988CF0]
    c.edi = c.edi + 1u;  // 0023B623 inc edi
    if (int32_t(c.edi) < int32_t(c.eax)) goto loc_0023B5D0;  // 0023B626 jl 0x0023B5D0
loc_0023B628:
    c.eax = R32(0x909B8Cu);  // 0023B628 mov eax, [0x00909B8C]
    c.esi = 0u;  // 0023B62D xor esi, esi
    if (int32_t(c.eax) <= 0) goto loc_0023B6B1;  // 0023B631 jle 0x0023B6B1
    goto loc_0023B640;  // 0023B633 jmp 0x0023B640
loc_0023B640:
    c.edi = R32(c.esi * 4 + 0x9099ACu);  // 0023B640 mov edi, [esi*4+0x9099AC]
    c.ecx = R32(c.edi + 0x64u);  // 0023B647 mov ecx, [edi+0x64]
    if (c.ecx == R32(c.esp + 0xCu)) {  // 0023B64E jnz 0x0023B6AC
        W32(0x8BB764u, c.ecx);  // 0023B650 mov [0x008BB764], ecx
        W32(0x909948u, 0x1u);  // 0023B656 mov dword ptr [0x00909948], 0x01
        CallAt(c, 0x0009B9C0, 0x0023B665);  // 0023B660 call 0x0009B9C0
        Push(c, 0x1u);  // 0023B665 push 0x01
        Push(c, c.edi);  // 0023B667 push edi
        CallAt(c, 0x00095210, 0x0023B66D);  // 0023B668 call 0x00095210
        c.esp = c.esp + 0x8u;  // 0023B66D add esp, 0x08
        CallAt(c, 0x0009BEC0, 0x0023B675);  // 0023B670 call 0x0009BEC0
        c.eax = R32(0x909B8Cu);  // 0023B675 mov eax, [0x00909B8C]
        c.eax = c.eax - 1u;  // 0023B67A dec eax
        ua = c.esi; ub = c.eax;
        W32(0x8BB764u, 0xFFFFFFFFu);  // 0023B67D mov dword ptr [0x008BB764], 0xFFFFFFFF
        W32(0x909948u, 0x0u);  // 0023B687 mov dword ptr [0x00909948], 0x00
        W32(0x909B8Cu, c.eax);  // 0023B691 mov [0x00909B8C], eax
        if (ua != ub) {  // 0023B696 jz 0x0023B6AB
            c.eax = R32(c.eax * 4 + 0x9099ACu);  // 0023B698 mov eax, [eax*4+0x9099AC]
            W32(c.esi * 4 + 0x9099ACu, c.eax);  // 0023B69F mov [esi*4+0x9099AC], eax
            c.eax = R32(0x909B8Cu);  // 0023B6A6 mov eax, [0x00909B8C]
        }
        c.esi = c.esi - 1u;  // 0023B6AB dec esi
    }
    c.esi = c.esi + 1u;  // 0023B6AC inc esi
    if (int32_t(c.esi) < int32_t(c.eax)) goto loc_0023B640;  // 0023B6AF jl 0x0023B640
loc_0023B6B1:
    c.edi = Pop(c);  // 0023B6B1 pop edi
    c.esi = Pop(c);  // 0023B6B2 pop esi
    return Ret(c);  // 0023B6B3 ret
}

// FX_FreeEffectList (0023B7B0): each effect of a list released and the list freed
void FX_FreeEffectList(X86Context& c) {
    c.ecx = R32(0x95F6E4u);  // 0023B7B0 mov ecx, [0x0095F6E4]
    if (c.ecx == 0) goto loc_0023B7F3;  // 0023B7B8 jz 0x0023B7F3
    c.eax = R32(c.ecx - 0x4u);  // 0023B7BA mov eax, [ecx-0x04]
    Push(c, c.ebx);  // 0023B7BD push ebx
    c.ebx = c.ecx - 0x4u;  // 0023B7BE lea ebx, [ecx-0x04]
    Push(c, c.esi);  // 0023B7C1 push esi
    c.esi = c.eax;  // 0023B7C2 mov esi, eax
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x1Cu));  // 0023B7C4 imul esi, esi, 0x1C
    c.esi = c.esi + c.ecx;  // 0023B7C7 add esi, ecx
    c.eax = c.eax - 1u;  // 0023B7C9 dec eax
    if (int32_t(c.eax) < 0) goto loc_0023B7DE;  // 0023B7CA js 0x0023B7DE
    Push(c, c.edi);  // 0023B7CC push edi
    c.edi = c.eax + 0x1u;  // 0023B7CD lea edi, [eax+0x01]
loc_0023B7D0:
    c.esi = c.esi - 0x1Cu;  // 0023B7D0 sub esi, 0x1C
    c.ecx = c.esi;  // 0023B7D3 mov ecx, esi
    CallAt(c, 0x00029560, 0x0023B7DA);  // 0023B7D5 call 0x00029560
    c.edi = c.edi - 1u;  // 0023B7DA dec edi
    if (c.edi != 0) goto loc_0023B7D0;  // 0023B7DB jnz 0x0023B7D0
    c.edi = Pop(c);  // 0023B7DD pop edi
loc_0023B7DE:
    Push(c, c.ebx);  // 0023B7DE push ebx
    CallAt(c, 0x000428D0, 0x0023B7E4);  // 0023B7DF call 0x000428D0
    c.esp = c.esp + 0x4u;  // 0023B7E4 add esp, 0x04
    c.esi = Pop(c);  // 0023B7E7 pop esi
    W32(0x95F6E4u, 0x0u);  // 0023B7E8 mov dword ptr [0x0095F6E4], 0x00
    c.ebx = Pop(c);  // 0023B7F2 pop ebx
loc_0023B7F3:
    return Ret(c);  // 0023B7F3 ret
}

// FX_PlayEffectAt (00241200)
// an effect played at a position (esi) with no direction: an identity axis (0x1c140) and the position made a
// matrix in a 16-byte aligned local, then 0x23c040(effect, matrix, 0, 0, -1, 0); eax what that leaves
void FX_PlayEffectAt(X86Context& c) {
    Push(c, c.ebp);  // 00241200 push ebp
    c.ebp = c.esp;  // 00241201 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00241203 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x50u;  // 00241206 sub esp, 0x50
    c.eax = c.esp + 0x10u;  // 00241209 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0024120D push eax
    CallAt(c, 0x0001C140, 0x00241213);  // 0024120E call 0x0001C140
    LoadSS(c, 0, R32(c.esi));  // 00241213 movss xmm0, dword ptr [esi]
    LoadSS(c, 1, R32(c.esi + 0x8u));  // 00241217 movss xmm1, dword ptr [esi+0x08]
    LoadSS(c, 2, R32(c.esi + 0x4u));  // 0024121C movss xmm2, dword ptr [esi+0x04]
    c.edx = R32(c.ebp + 0x8u);  // 00241221 mov edx, [ebp+0x08]
    c.esp = c.esp + 0x4u;  // 00241224 add esp, 0x04
    Push(c, 0x0u);  // 00241227 push 0x00
    Push(c, 0xFFFFFFFFu);  // 00241229 push 0xFFFFFFFF
    Push(c, c.ecx);  // 0024122B push ecx
    c.eax = c.esp;  // 0024122C mov eax, esp
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0024122E movss [esp+0x18], xmm0
    W32(c.esp + 0x14u, c.xmm[1].u[0]);  // 00241234 movss [esp+0x14], xmm1
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 0024123A movss [esp+0x10], xmm2
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00241240 movss [esp+0x0C], xmm0
    c.xmm[0] = M128(c.esp + 0xCu);  // 00241246 movaps xmm0, [esp+0x0C]
    Push(c, c.ecx);  // 0024124B push ecx
    M128(c.esp + 0x50u) = c.xmm[0];  // 0024124C movaps [esp+0x50], xmm0
    W32(c.eax, 0x0u);  // 00241251 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 00241257 mov eax, esp
    c.ecx = c.esp + 0x20u;  // 00241259 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0024125D push ecx
    Push(c, c.edx);  // 0024125E push edx
    W32(c.eax, 0x0u);  // 0024125F mov dword ptr [eax], 0x00
    CallAt(c, 0x0023C040, 0x0024126A);  // 00241265 call 0x0023C040
    c.esp = c.esp + 0x18u;  // 0024126A add esp, 0x18
    c.esp = c.ebp;  // 0024126D mov esp, ebp
    c.ebp = Pop(c);  // 0024126F pop ebp
    return Ret(c);  // 00241270 ret
}

// ShakeRumbleDesc_Init (000146A0)
// a shake/rumble description (esi) set up: its two names (+0x18, +0x38) emptied (0x11d5d0), flags cleared and its
// two ranges 0 to 0x83eb20; xmm0 0 and xmm1 the constant after
void ShakeRumbleDesc_Init(X86Context& c) {
    Push(c, c.ebp);  // 000146A0 push ebp
    Push(c, c.edi);  // 000146A1 push edi
    c.edi = c.esi + 0x18u;  // 000146A2 lea edi, [esi+0x18]
    c.ebp = 0x2u;  // 000146A5 mov ebp, 0x02
    // 000146AA lea ebx, [ebx] (filler)
loc_000146B0:
    Push(c, 0x0u);  // 000146B0 push 0x00
    c.ecx = c.edi;  // 000146B2 mov ecx, edi
    CallAt(c, 0x0011D5D0, 0x000146B9);  // 000146B4 call 0x0011D5D0
    c.edi = c.edi + 0x20u;  // 000146B9 add edi, 0x20
    c.ebp = c.ebp - 1u;  // 000146BC dec ebp
    if (c.ebp != 0) goto loc_000146B0;  // 000146BD jnz 0x000146B0
    c.xmm[0] = X86Xmm{};  // 000146BF xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB20u));  // 000146C2 movss xmm1, dword ptr [0x0083EB20]
    c.edi = Pop(c);  // 000146CA pop edi
    W8(c.esi, uint8_t(0x0u));  // 000146CB mov byte ptr [esi], 0x00
    W32(c.esi + 0x4u, c.xmm[0].u[0]);  // 000146CE movss [esi+0x04], xmm0
    W32(c.esi + 0x8u, c.xmm[1].u[0]);  // 000146D3 movss [esi+0x08], xmm1
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 000146D8 movss [esi+0x0C], xmm0
    W32(c.esi + 0x10u, c.xmm[1].u[0]);  // 000146DD movss [esi+0x10], xmm1
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 000146E2 movss [esi+0x14], xmm0
    W8(c.esi + 0x1Cu, uint8_t(0x0u));  // 000146E7 mov byte ptr [esi+0x1C], 0x00
    W8(c.esi + 0x20u, uint8_t(0x0u));  // 000146EB mov byte ptr [esi+0x20], 0x00
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 000146EF movss [esi+0x24], xmm0
    W32(c.esi + 0x28u, c.xmm[1].u[0]);  // 000146F4 movss [esi+0x28], xmm1
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 000146F9 movss [esi+0x2C], xmm0
    W32(c.esi + 0x30u, c.xmm[1].u[0]);  // 000146FE movss [esi+0x30], xmm1
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00014703 movss [esi+0x34], xmm0
    W8(c.esi + 0x3Cu, uint8_t(0x0u));  // 00014708 mov byte ptr [esi+0x3C], 0x00
    c.eax = c.esi;  // 0001470C mov eax, esi
    c.ebp = Pop(c);  // 0001470E pop ebp
    return Ret(c);  // 0001470F ret
}

// ShakeRumbleDesc_Destroy (00014710)
// a shake/rumble description (eax) destroyed: its two names (+0x38, +0x18) freed (0x11d640, thiscall); eax as the
// last of those leaves it
void ShakeRumbleDesc_Destroy(X86Context& c) {
    Push(c, c.esi);  // 00014710 push esi
    c.esi = c.eax;  // 00014711 mov esi, eax
    Push(c, c.edi);  // 00014713 push edi
    c.esi = c.esi + 0x58u;  // 00014714 add esi, 0x58
    c.edi = 0x2u;  // 00014717 mov edi, 0x02
    // 0001471C lea esp, [esp] (filler)
loc_00014720:
    c.esi = c.esi - 0x20u;  // 00014720 sub esi, 0x20
    c.ecx = c.esi;  // 00014723 mov ecx, esi
    CallAt(c, 0x0011D640, 0x0001472A);  // 00014725 call 0x0011D640
    c.edi = c.edi - 1u;  // 0001472A dec edi
    if (c.edi != 0) goto loc_00014720;  // 0001472B jnz 0x00014720
    c.edi = Pop(c);  // 0001472D pop edi
    c.esi = Pop(c);  // 0001472E pop esi
    return Ret(c);  // 0001472F ret
}

// FXTriggerTable_Find (00023640)
// a trigger table's (esi: entries +0x20 of 0x34 bytes, count +0x24) entry by name (strcmp 0x1f1443); 0 when none
void FXTriggerTable_Find(X86Context& c) {
    c.eax = R32(c.esi + 0x24u);  // 00023640 mov eax, [esi+0x24]
    Push(c, c.ebx);  // 00023643 push ebx
    Push(c, c.ebp);  // 00023644 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 00023645 mov ebp, [esp+0x0C]
    Push(c, c.edi);  // 00023649 push edi
    c.edi = 0u;  // 0002364A xor edi, edi
    if (int32_t(c.eax) == 0) goto loc_00023670;  // 0002364E jbe 0x00023670
    c.ebx = 0u;  // 00023650 xor ebx, ebx
loc_00023652:
    c.eax = R32(c.esi + 0x20u);  // 00023652 mov eax, [esi+0x20]
    c.eax = c.eax + c.ebx;  // 00023655 add eax, ebx
    Push(c, c.ebp);  // 00023657 push ebp
    Push(c, c.eax);  // 00023658 push eax
    CallAt(c, 0x001F1443, 0x0002365E);  // 00023659 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0002365E add esp, 0x08
    if (c.eax == 0) goto loc_00023678;  // 00023663 jz 0x00023678
    c.eax = R32(c.esi + 0x24u);  // 00023665 mov eax, [esi+0x24]
    c.edi = c.edi + 1u;  // 00023668 inc edi
    c.ebx = c.ebx + 0x34u;  // 00023669 add ebx, 0x34
    if (c.edi < c.eax) goto loc_00023652;  // 0002366E jb 0x00023652
loc_00023670:
    c.edi = Pop(c);  // 00023670 pop edi
    c.ebp = Pop(c);  // 00023671 pop ebp
    c.eax = 0u;  // 00023672 xor eax, eax
    c.ebx = Pop(c);  // 00023674 pop ebx
    return Ret(c, 0x4);  // 00023675 ret 0x04
loc_00023678:
    c.ecx = R32(c.esi + 0x20u);  // 00023678 mov ecx, [esi+0x20]
    c.eax = c.edi;  // 0002367B mov eax, edi
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x34u));  // 0002367D imul eax, eax, 0x34
    c.edi = Pop(c);  // 00023680 pop edi
    c.ebp = Pop(c);  // 00023681 pop ebp
    c.eax = c.eax + c.ecx;  // 00023682 add eax, ecx
    c.ebx = Pop(c);  // 00023684 pop ebx
    return Ret(c, 0x4);  // 00023685 ret 0x04
}

// FxSystem_Prewarm (000240B0)
// a system (esi) run ahead by `time` (its age +0x40 set back first) in steps of 0x83066c through 0x94c60; ecx
// left with the last step's time (the slot it was pushed from), eax, xmm0 and xmm1 as the game leaves them
void FxSystem_Prewarm(X86Context& c) {
    Push(c, c.ecx);  // 000240B0 push ecx
    LoadSS(c, 0, R32(c.esi + 0x40u));  // 000240B1 movss xmm0, dword ptr [esi+0x40]
    LoadSS(c, 1, R32(c.esp + 0x8u));  // 000240B6 movss xmm1, dword ptr [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 000240BC subss xmm0, xmm1
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 000240C0 movss [esi+0x40], xmm0
    c.xmm[0] = X86Xmm{};  // 000240C5 xorps xmm0, xmm0
    if (!(c.xmm[1].f[0] > c.xmm[0].f[0])) goto loc_0002410C;  // 000240CB jbe 0x0002410C
    goto loc_000240E0;  // 000240CD jmp 0x000240E0
loc_000240CF:
    LoadSS(c, 0, R32(c.esp));  // 000240CF movss xmm0, dword ptr [esp]
    goto loc_000240E0;  // 000240D4 jmp 0x000240E0
loc_000240E0:
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83066Cu));  // 000240E0 addss xmm0, [0x0083066C]
    Push(c, c.ecx);  // 000240E8 push ecx
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 000240E9 movss [esp+0x04], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esi + 0x40u));  // 000240EF addss xmm0, [esi+0x40]
    c.ecx = c.esi;  // 000240F4 mov ecx, esi
    W32(c.esp, c.xmm[0].u[0]);  // 000240F6 movss [esp], xmm0
    CallAt(c, 0x00094C60, 0x00024100);  // 000240FB call 0x00094C60
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 00024100 movss xmm0, dword ptr [esp+0x08]
    if (c.xmm[0].f[0] > F(c.esp)) goto loc_000240CF;  // 0002410A jnbe 0x000240CF
loc_0002410C:
    c.ecx = Pop(c);  // 0002410C pop ecx
    return Ret(c, 0x4);  // 0002410D ret 0x04
}

// ShakeRumbleRecord_Init (00024110)
// a shake/rumble record (esi) set up from seven stack arguments (`args` their address): its id (the first), the
// second negated, three more, the fifth plus the fade (xmm1) and that plus the sixth, the fade itself, and its name
// (the seventh, a script string passed by value: copied with 0x11d5e0, let go with 0x11d640); +0x2c says whether
// the name is not empty
void ShakeRumbleRecord_Init(X86Context& c) {
    c.xmm[0] = X86Xmm{};  // 00024110 xorps xmm0, xmm0
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x8u);  // 00024113 subss xmm0, [esp+0x08]
    c.eax = R32(c.esp + 0x4u);  // 00024119 mov eax, [esp+0x04]
    W32(c.esi + 0xCu, c.xmm[0].u[0]);  // 0002411D movss [esi+0x0C], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00024122 movss xmm0, dword ptr [esp+0x0C]
    W32(c.esi + 0x10u, c.xmm[0].u[0]);  // 00024128 movss [esi+0x10], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0002412D movss xmm0, dword ptr [esp+0x10]
    W32(c.esi + 0x14u, c.xmm[0].u[0]);  // 00024133 movss [esi+0x14], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 00024138 movss xmm0, dword ptr [esp+0x14]
    Push(c, c.edi);  // 0002413E push edi
    W32(c.esi + 0x18u, c.xmm[0].u[0]);  // 0002413F movss [esi+0x18], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00024144 addss xmm0, xmm1
    c.ecx = c.esp + 0x20u;  // 00024148 lea ecx, [esp+0x20]
    W32(c.esi + 0x1Cu, c.xmm[0].u[0]);  // 0002414C movss [esi+0x1C], xmm0
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x1Cu));  // 00024151 addss xmm0, [esp+0x1C]
    c.edi = c.esi + 0x28u;  // 00024157 lea edi, [esi+0x28]
    Push(c, c.ecx);  // 0002415A push ecx
    c.ecx = c.edi;  // 0002415B mov ecx, edi
    W32(c.esi, 0x0u);  // 0002415D mov dword ptr [esi], 0x00
    W32(c.esi + 0x4u, 0x0u);  // 00024163 mov dword ptr [esi+0x04], 0x00
    W32(c.esi + 0x8u, c.eax);  // 0002416A mov [esi+0x08], eax
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 0002416D movss [esi+0x20], xmm0
    W32(c.esi + 0x24u, c.xmm[1].u[0]);  // 00024172 movss [esi+0x24], xmm1
    CallAt(c, 0x0011D5E0, 0x0002417C);  // 00024177 call 0x0011D5E0
    c.edi = R32(c.edi);  // 0002417C mov edi, [edi]
    if (c.edi == 0) goto loc_0002418E;  // 00024180 jz 0x0002418E
    c.eax = c.edi + 0x6u;  // 00024182 lea eax, [edi+0x06]
    if (c.eax == 0) goto loc_0002418E;  // 00024187 jz 0x0002418E
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_000241A1;  // 0002418C jnz 0x000241A1
loc_0002418E:
    c.ecx = c.esp + 0x20u;  // 0002418E lea ecx, [esp+0x20]
    W8(c.esi + 0x2Cu, uint8_t(0x0u));  // 00024192 mov byte ptr [esi+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x0002419B);  // 00024196 call 0x0011D640
    c.eax = c.esi;  // 0002419B mov eax, esi
    c.edi = Pop(c);  // 0002419D pop edi
    return Ret(c, 0x1C);  // 0002419E ret 0x1C
loc_000241A1:
    c.ecx = c.esp + 0x20u;  // 000241A1 lea ecx, [esp+0x20]
    W8(c.esi + 0x2Cu, uint8_t(0x1u));  // 000241A5 mov byte ptr [esi+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x000241AE);  // 000241A9 call 0x0011D640
    c.eax = c.esi;  // 000241AE mov eax, esi
    c.edi = Pop(c);  // 000241B0 pop edi
    return Ret(c, 0x1C);  // 000241B1 ret 0x1C
}

// FxComponent_GetEntity (000241D0)
// a component's (eax) entity: its handle (+0xc) checked against the entity table (0x97a968, 0x540 entries)
void FxComponent_GetEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax + 0xCu);  // 000241D0 mov edx, [eax+0x0C]
    c.ecx = c.edx;  // 000241D3 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 000241D5 and ecx, 0xFFF
    c.eax = 0u;  // 000241DB xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_000241FC;  // 000241E3 jnl 0x000241FC
    Push(c, c.esi);  // 000241E5 push esi
    c.esi = R32(c.ecx * 8 + 0x97A96Cu);  // 000241E6 mov esi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 000241ED shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000241F2 pop esi
    if (ua != ub) goto loc_000241FC;  // 000241F3 jnz 0x000241FC
    c.eax = R32(c.ecx * 8 + 0x97A968u);  // 000241F5 mov eax, [ecx*8+0x97A968]
loc_000241FC:
    return Ret(c);  // 000241FC ret
}

// FxSoundComponent_DeletingDtor (00024320)
// a sound component's deleting destructor (ecx, the flags on the stack)
void FxSoundComponent_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 00024320 push esi
    c.esi = c.ecx;  // 00024321 mov esi, ecx
    CallAt(c, 0x0029EE30, 0x00024328);  // 00024323 call 0x0029EE30
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0002432D jz 0x0002433B
        c.ecx = R32(0x95F5CCu);  // 0002432F mov ecx, [0x0095F5CC]
        Push(c, c.esi);  // 00024335 push esi
        CallAt(c, 0x00044910, 0x0002433B);  // 00024336 call 0x00044910
    }
    c.eax = c.esi;  // 0002433B mov eax, esi
    c.esi = Pop(c);  // 0002433D pop esi
    return Ret(c, 0x4);  // 0002433E ret 0x04
}

// FxParticleComponent_DeletingDtor (00024350)
// a particle component's deleting destructor (ecx, the flags on the stack): its system (+0x2c → +4) told to stop,
// or the reference cleared when it has none
void FxParticleComponent_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00024350 push esi
    c.esi = c.ecx;  // 00024351 mov esi, ecx
    c.eax = R32(c.esi + 0x2Cu);  // 00024353 mov eax, [esi+0x2C]
    ua = c.eax;
    W32(c.esi, 0x8375E0u);  // 00024358 mov dword ptr [esi], 0x8375E0
    if (ua == 0) goto loc_00024377;  // 0002435E jz 0x00024377
    c.eax = R32(c.eax + 0x4u);  // 00024360 mov eax, [eax+0x04]
    if (c.eax != 0) {  // 00024365 jz 0x00024370
        c.ecx = c.eax;  // 00024367 mov ecx, eax
        CallAt(c, 0x00094800, 0x0002436E);  // 00024369 call 0x00094800
        goto loc_00024377;  // 0002436E jmp 0x00024377
    }
    W32(c.esi + 0x2Cu, 0x0u);  // 00024370 mov dword ptr [esi+0x2C], 0x00
loc_00024377:
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x837624u);  // 0002437C mov dword ptr [esi], 0x837624
    W32(c.esi + 0x4u, 0x0u);  // 00024382 mov dword ptr [esi+0x04], 0x00
    if ((ua & ub) != 0) {  // 00024389 jz 0x00024397
        c.ecx = R32(0x95F5CCu);  // 0002438B mov ecx, [0x0095F5CC]
        Push(c, c.esi);  // 00024391 push esi
        CallAt(c, 0x00044910, 0x00024397);  // 00024392 call 0x00044910
    }
    c.eax = c.esi;  // 00024397 mov eax, esi
    c.esi = Pop(c);  // 00024399 pop esi
    return Ret(c, 0x4);  // 0002439A ret 0x04
}

// FxShakeRumbleComponent_DeletingDtor (000243A0)
// a shake/rumble component's deleting destructor (ecx, the flags on the stack): its shake ended and rumble let go
void FxShakeRumbleComponent_DeletingDtor(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000243A0 push esi
    c.esi = c.ecx;  // 000243A1 mov esi, ecx
    c.eax = R32(c.esi + 0x60u);  // 000243A3 mov eax, [esi+0x60]
    Push(c, c.edi);  // 000243A6 push edi
    c.edi = 0u;  // 000243A7 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esi, 0x8376D0u);  // 000243AB mov dword ptr [esi], 0x8376D0
    if (ua != ub) {  // 000243B1 jz 0x000243C1
        Push(c, c.eax);  // 000243B3 push eax
        c.eax = R32(0x95F5C4u);  // 000243B4 mov eax, [0x0095F5C4]
        CallAt(c, 0x00298CA0, 0x000243BE);  // 000243B9 call 0x00298CA0
        W32(c.esi + 0x60u, c.edi);  // 000243BE mov [esi+0x60], edi
    }
    c.eax = R32(c.esi + 0x64u);  // 000243C1 mov eax, [esi+0x64]
    if (c.eax != c.edi) {  // 000243C6 jz 0x000243CE
        W32(c.eax + 0x3Cu, c.edi);  // 000243C8 mov [eax+0x3C], edi
        W32(c.esi + 0x64u, c.edi);  // 000243CB mov [esi+0x64], edi
    }
    ua = uint32_t(R8(c.esp + 0xCu)); ub = 0x1u;
    W32(c.esi, 0x837624u);  // 000243D3 mov dword ptr [esi], 0x837624
    W32(c.esi + 0x4u, c.edi);  // 000243D9 mov [esi+0x04], edi
    if ((ua & ub) != 0) {  // 000243DC jz 0x000243EA
        c.ecx = R32(0x95F5CCu);  // 000243DE mov ecx, [0x0095F5CC]
        Push(c, c.esi);  // 000243E4 push esi
        CallAt(c, 0x00044910, 0x000243EA);  // 000243E5 call 0x00044910
    }
    c.edi = Pop(c);  // 000243EA pop edi
    c.eax = c.esi;  // 000243EB mov eax, esi
    c.esi = Pop(c);  // 000243ED pop esi
    return Ret(c, 0x4);  // 000243EE ret 0x04
}

// DObjHandle_Resolve (000244C0)
// a DObj handle (at eax) resolved through the table 0x981418 (0x540 entries); 0 when stale
void DObjHandle_Resolve(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.eax);  // 000244C0 mov edx, [eax]
    c.ecx = c.edx;  // 000244C2 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 000244C4 and ecx, 0xFFF
    c.eax = 0u;  // 000244CA xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_000244EB;  // 000244D2 jnl 0x000244EB
    Push(c, c.esi);  // 000244D4 push esi
    c.esi = R32(c.ecx * 8 + 0x98141Cu);  // 000244D5 mov esi, [ecx*8+0x98141C]
    c.edx = c.edx >> 12u;  // 000244DC shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 000244E1 pop esi
    if (ua != ub) goto loc_000244EB;  // 000244E2 jnz 0x000244EB
    c.eax = R32(c.ecx * 8 + 0x981418u);  // 000244E4 mov eax, [ecx*8+0x981418]
loc_000244EB:
    return Ret(c);  // 000244EB ret
}

// apsMemoryPool_Free (0009B770)
// an item freed back to a memory pool (ecx): its slot (from the base +0x18, size +0x14) pushed on the free list
// (+0x20, the entries +0x1c of 8 bytes), the use count (+4) down; eax the slot
void apsMemoryPool_Free(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0009B770 mov eax, [esp+0x04]
    if (c.eax != 0) {  // 0009B776 jz 0x0009B7A2
        c.eax = c.eax - R32(c.ecx + 0x18u);  // 0009B778 sub eax, [ecx+0x18]
        c.edx = int32_t(c.eax) < 0 ? 0xFFFFFFFFu : 0u;  // 0009B77B cdq
        { uint32_t ea = (uint32_t)(c.ecx + 0x14u); int64_t n = (int64_t)(((uint64_t)c.edx << 32) | c.eax); int32_t d = (int32_t)kernel::G<uint32_t>(ea); if (!d) x86_trap(c, 0x9B77C, "divide error"); if (n == INT64_MIN && d == -1) x86_trap(c, 0x9B77C, "divide error"); int64_t q = n / d; if (q != (int32_t)q) x86_trap(c, 0x9B77C, "divide error"); c.eax = (uint32_t)q; c.edx = (uint32_t)(n % d); }  // 0009B77C idiv [ecx+0x14]
        c.edx = R32(c.ecx + 0x1Cu);  // 0009B77F mov edx, [ecx+0x1C]
        Push(c, c.esi);  // 0009B782 push esi
        SetLow16(c.esi, uint32_t(R16(c.ecx + 0x20u)));  // 0009B783 mov si, word ptr [ecx+0x20]
        W16(c.edx + c.eax * 8 + 0x2u, uint16_t((c.esi & 0xFFFF)));  // 0009B787 mov word ptr [edx+eax*8+0x02], si
        c.edx = c.edx + c.eax * 8;  // 0009B78C lea edx, [edx+eax*8]
        W16(c.ecx + 0x20u, uint16_t((c.eax & 0xFFFF)));  // 0009B78F mov word ptr [ecx+0x20], ax
        W32(c.edx + 0x4u, R32(c.edx + 0x4u) & 0xFF000000u);  // 0009B793 and dword ptr [edx+0x04], 0xFF000000
        W8(c.edx + 0x7u, uint8_t(0x0u));  // 0009B79A mov byte ptr [edx+0x07], 0x00
        W32(c.ecx + 0x4u, R32(c.ecx + 0x4u) - 1u);  // 0009B79E dec [ecx+0x04]
        c.esi = Pop(c);  // 0009B7A1 pop esi
    }
    return Ret(c, 0x4);  // 0009B7A2 ret 0x04
}

// FxRandom_Reset (0009B9C0)
// the effects' random number index (0x90993c) back to 0, or to the saved one (0x909f04)
void FxRandom_Reset(X86Context& c) {
    W32(0x90993Cu, 0x0u);  // 0009B9C0 mov dword ptr [0x0090993C], 0x00
    return Ret(c);  // 0009B9CA ret
}

// apsMemoryPool_Init (0009B9D0)
// a memory pool (ecx) set up for `count` slots of `size` bytes at `base`: its slot table (0x9c210, 4-aligned) made
// when it has none, the slots chained in order (the last one's next none) and the free list at 0; eax the table,
// or 0 for no slots
void apsMemoryPool_Init(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.esp + 0x4u);  // 0009B9D0 mov eax, [esp+0x04]
    ua = c.eax;
    c.edx = R32(c.esp + 0xCu);  // 0009B9D6 mov edx, [esp+0x0C]
    Push(c, c.esi);  // 0009B9DA push esi
    c.esi = c.ecx;  // 0009B9DB mov esi, ecx
    c.ecx = R32(c.esp + 0xCu);  // 0009B9DD mov ecx, [esp+0x0C]
    W32(c.esi, c.eax);  // 0009B9E1 mov [esi], eax
    W32(c.esi + 0x14u, c.ecx);  // 0009B9E3 mov [esi+0x14], ecx
    W32(c.esi + 0x18u, c.edx);  // 0009B9E6 mov [esi+0x18], edx
    if (ua == 0) goto loc_0009BA50;  // 0009B9E9 jz 0x0009BA50
    c.ecx = R32(c.esi + 0x1Cu);  // 0009B9EB mov ecx, [esi+0x1C]
    if (c.ecx == 0) {  // 0009B9F0 jnz 0x0009BA00
        Push(c, 0x4u);  // 0009B9F2 push 0x04
        Push(c, c.eax);  // 0009B9F4 push eax
        CallAt(c, 0x0009C210, 0x0009B9FA);  // 0009B9F5 call 0x0009C210
        c.esp = c.esp + 0x8u;  // 0009B9FA add esp, 0x08
        W32(c.esi + 0x1Cu, c.eax);  // 0009B9FD mov [esi+0x1C], eax
    }
    c.ecx = R32(c.esi);  // 0009BA00 mov ecx, [esi]
    c.eax = 0u;  // 0009BA02 xor eax, eax
    if (int32_t(c.ecx) <= 0) goto loc_0009BA3E;  // 0009BA06 jle 0x0009BA3E
    goto loc_0009BA10;  // 0009BA08 jmp 0x0009BA10
loc_0009BA10:
    c.ecx = R32(c.esi + 0x1Cu);  // 0009BA10 mov ecx, [esi+0x1C]
    W16(c.ecx + c.eax * 8, uint16_t((c.eax & 0xFFFF)));  // 0009BA13 mov word ptr [ecx+eax*8], ax
    c.ecx = R32(c.esi + 0x1Cu);  // 0009BA17 mov ecx, [esi+0x1C]
    c.edx = c.eax + 0x1u;  // 0009BA1A lea edx, [eax+0x01]
    W16(c.ecx + c.eax * 8 + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 0009BA1D mov word ptr [ecx+eax*8+0x02], dx
    c.edx = R32(c.esi + 0x1Cu);  // 0009BA22 mov edx, [esi+0x1C]
    c.ecx = c.edx + c.eax * 8 + 0x4u;  // 0009BA25 lea ecx, [edx+eax*8+0x04]
    W32(c.ecx, R32(c.ecx) & 0xFF000000u);  // 0009BA29 and dword ptr [ecx], 0xFF000000
    c.ecx = R32(c.esi + 0x1Cu);  // 0009BA2F mov ecx, [esi+0x1C]
    W8(c.ecx + c.eax * 8 + 0x7u, uint8_t(0x0u));  // 0009BA32 mov byte ptr [ecx+eax*8+0x07], 0x00
    c.ecx = R32(c.esi);  // 0009BA37 mov ecx, [esi]
    c.eax = c.eax + 1u;  // 0009BA39 inc eax
    if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_0009BA10;  // 0009BA3C jl 0x0009BA10
loc_0009BA3E:
    c.edx = R32(c.esi);  // 0009BA3E mov edx, [esi]
    c.eax = R32(c.esi + 0x1Cu);  // 0009BA40 mov eax, [esi+0x1C]
    W16(c.eax + c.edx * 8 - 0x6u, uint16_t(0xFFFFu));  // 0009BA43 mov word ptr [eax+edx*8-0x06], 0xFFFF
    W16(c.esi + 0x20u, uint16_t(0x0u));  // 0009BA4A mov word ptr [esi+0x20], 0x00
loc_0009BA50:
    c.esi = Pop(c);  // 0009BA50 pop esi
    return Ret(c, 0xC);  // 0009BA51 ret 0x0C
}

// apsMemoryPool_Alloc (0009BA90)
// a slot from a memory pool (ecx): the head of its free list (+0x20; a log line through 0x9d000 and 0 when there
// is none) taken, marked in use with the owner's low 24 bits, the use counts (+4, peak +8) and the owner range
// (+0xc, +0x10) updated; eax its address (base +0x18 plus index times the size +0x14)
void apsMemoryPool_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 0009BA90 push esi
    c.esi = uint32_t(int32_t(int16_t(uint32_t(R16(c.ecx + 0x20u)))));  // 0009BA91 movsx esi, word ptr [ecx+0x20]
    if (c.esi == 0xFFFFFFFFu) {  // 0009BA98 jnz 0x0009BABD
        c.eax = R32(c.ecx);  // 0009BA9A mov eax, [ecx]
        c.ecx = R32(c.ecx + 0x14u);  // 0009BA9C mov ecx, [ecx+0x14]
        c.edx = R32(0x909908u);  // 0009BA9F mov edx, [0x00909908]
        Push(c, c.eax);  // 0009BAA5 push eax
        Push(c, c.ecx);  // 0009BAA6 push ecx
        Push(c, 0x7C5F90u);  // 0009BAA7 push 0x7C5F90
        Push(c, 0x1u);  // 0009BAAC push 0x01
        Push(c, c.edx);  // 0009BAAE push edx
        CallAt(c, 0x0009D000, 0x0009BAB4);  // 0009BAAF call 0x0009D000
        c.esp = c.esp + 0x14u;  // 0009BAB4 add esp, 0x14
        c.eax = 0u;  // 0009BAB7 xor eax, eax
        c.esi = Pop(c);  // 0009BAB9 pop esi
        return Ret(c, 0x4);  // 0009BABA ret 0x04
    }
    c.eax = R32(c.ecx + 0x1Cu);  // 0009BABD mov eax, [ecx+0x1C]
    SetLow16(c.edx, uint32_t(R16(c.eax + c.esi * 8 + 0x2u)));  // 0009BAC0 mov dx, word ptr [eax+esi*8+0x02]
    c.eax = c.eax + c.esi * 8;  // 0009BAC5 lea eax, [eax+esi*8]
    Push(c, c.ebx);  // 0009BAC8 push ebx
    Push(c, c.edi);  // 0009BAC9 push edi
    W16(c.ecx + 0x20u, uint16_t((c.edx & 0xFFFF)));  // 0009BACA mov word ptr [ecx+0x20], dx
    c.edi = R32(c.eax + 0x4u);  // 0009BACE mov edi, [eax+0x04]
    c.ebx = R32(c.eax + 0x4u);  // 0009BAD1 mov ebx, [eax+0x04]
    c.edx = R32(c.esp + 0x10u);  // 0009BAD4 mov edx, [esp+0x10]
    c.edi = c.edi ^ c.edx;  // 0009BAD8 xor edi, edx
    c.edi = c.edi & 0xFFFFFFu;  // 0009BADA and edi, 0xFFFFFF
    c.ebx = c.ebx ^ c.edi;  // 0009BAE0 xor ebx, edi
    W32(c.eax + 0x4u, c.ebx);  // 0009BAE2 mov [eax+0x04], ebx
    W16(c.eax + 0x2u, uint16_t(0xFFFFu));  // 0009BAE5 mov word ptr [eax+0x02], 0xFFFF
    W8(c.eax + 0x7u, uint8_t(0x1u));  // 0009BAEB mov byte ptr [eax+0x07], 0x01
    c.eax = R32(c.ecx + 0x4u);  // 0009BAEF mov eax, [ecx+0x04]
    c.edi = R32(c.ecx + 0x8u);  // 0009BAF2 mov edi, [ecx+0x08]
    c.eax = c.eax + 1u;  // 0009BAF5 inc eax
    ua = c.eax; ub = c.edi;
    c.edi = Pop(c);  // 0009BAF8 pop edi
    W32(c.ecx + 0x4u, c.eax);  // 0009BAF9 mov [ecx+0x04], eax
    c.ebx = Pop(c);  // 0009BAFC pop ebx
    if (int32_t(ua) > int32_t(ub)) {  // 0009BAFD jle 0x0009BB02
        W32(c.ecx + 0x8u, c.eax);  // 0009BAFF mov [ecx+0x08], eax
    }
    if (int32_t(c.edx) < int32_t(R32(c.ecx + 0xCu))) {  // 0009BB05 jnl 0x0009BB0A
        W32(c.ecx + 0xCu, c.edx);  // 0009BB07 mov [ecx+0x0C], edx
    }
    if (int32_t(R32(c.ecx + 0x10u)) < int32_t(c.edx)) {  // 0009BB0D jnl 0x0009BB12
        W32(c.ecx + 0x10u, c.edx);  // 0009BB0F mov [ecx+0x10], edx
    }
    c.eax = R32(c.ecx + 0x14u);  // 0009BB12 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x18u);  // 0009BB15 mov edx, [ecx+0x18]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(c.esi));  // 0009BB18 imul eax, esi
    c.eax = c.eax + c.edx;  // 0009BB1B add eax, edx
    c.esi = Pop(c);  // 0009BB1D pop esi
    return Ret(c, 0x4);  // 0009BB1E ret 0x04
}

// apsPoolSet_Alloc (0009BBA0)
// apsPoolSet_Alloc: a block of size (none for 0) from the pool set's pools (+0 the pools, +6 their count; a pool's
// +0x14 is its block size): the pool of exactly that size (a later one only while the chosen one has nothing free,
// its +0 equal to its +4), else the smallest larger one; the largest size asked kept in +0x18. The pool's allocation
// (0x9BA90) counted in +0x10 and +8 (bytes), a failure in +0x14 and +0xc. eax the block or 0
void apsPoolSet_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x4u);  // 0009BBA0 mov eax, [esp+0x04]
    ua = c.eax;
    Push(c, c.edi);  // 0009BBA6 push edi
    c.edi = c.ecx;  // 0009BBA7 mov edi, ecx
    if (ua == 0) {  // 0009BBA9 jnz 0x0009BBAF
        c.edi = Pop(c);  // 0009BBAB pop edi
        return Ret(c, 0x8);  // 0009BBAC ret 0x08
    }
    if (int32_t(c.eax) > int32_t(R32(c.edi + 0x18u))) {  // 0009BBB2 jle 0x0009BBB7
        W32(c.edi + 0x18u, c.eax);  // 0009BBB4 mov [edi+0x18], eax
    }
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.edi + 0x6u)))));  // 0009BBB7 movsx eax, word ptr [edi+0x06]
    c.edx = R32(c.edi);  // 0009BBBB mov edx, [edi]
    Push(c, c.ebx);  // 0009BBBD push ebx
    Push(c, c.ebp);  // 0009BBBE push ebp
    c.ebp = c.edx + c.eax * 4;  // 0009BBBF lea ebp, [edx+eax*4]
    c.ecx = 0u;  // 0009BBC2 xor ecx, ecx
    ua = c.edx; ub = c.ebp;
    Push(c, c.esi);  // 0009BBC6 push esi
    c.ebx = 0x40000000u;  // 0009BBC7 mov ebx, 0x40000000
    if (ua == ub) goto loc_0009BBFF;  // 0009BBCC jz 0x0009BBFF
    // 0009BBCE mov edi, edi (filler)
loc_0009BBD0:
    c.esi = R32(c.edx);  // 0009BBD0 mov esi, [edx]
    c.eax = R32(c.esi + 0x14u);  // 0009BBD2 mov eax, [esi+0x14]
    ua = c.eax; ub = R32(c.esp + 0x14u);
    c.eax = c.eax - R32(c.esp + 0x14u);  // 0009BBD5 sub eax, [esp+0x14]
    if (ua == ub) {  // 0009BBD9 jnz 0x0009BBE8
        if (c.ecx == 0) goto loc_0009BBF2;  // 0009BBDD jz 0x0009BBF2
        c.eax = R32(c.ecx);  // 0009BBDF mov eax, [ecx]
        ua = c.eax; ub = R32(c.ecx + 0x4u);
        c.eax = c.eax - R32(c.ecx + 0x4u);  // 0009BBE1 sub eax, [ecx+0x04]
        if (ua != ub) goto loc_0009BBF4;  // 0009BBE4 jnz 0x0009BBF4
        goto loc_0009BBF2;  // 0009BBE6 jmp 0x0009BBF2
    }
    if (int32_t(c.eax) < 0) goto loc_0009BBF4;  // 0009BBEA jl 0x0009BBF4
    if (int32_t(c.eax) >= int32_t(c.ebx)) goto loc_0009BBF4;  // 0009BBEE jnl 0x0009BBF4
    c.ebx = c.eax;  // 0009BBF0 mov ebx, eax
loc_0009BBF2:
    c.ecx = c.esi;  // 0009BBF2 mov ecx, esi
loc_0009BBF4:
    c.edx = c.edx + 0x4u;  // 0009BBF4 add edx, 0x04
    if (c.edx != c.ebp) goto loc_0009BBD0;  // 0009BBF9 jnz 0x0009BBD0
    if (c.ecx != 0) goto loc_0009BC08;  // 0009BBFD jnz 0x0009BC08
loc_0009BBFF:
    c.esi = Pop(c);  // 0009BBFF pop esi
    c.ebp = Pop(c);  // 0009BC00 pop ebp
    c.ebx = Pop(c);  // 0009BC01 pop ebx
    c.eax = 0u;  // 0009BC02 xor eax, eax
    c.edi = Pop(c);  // 0009BC04 pop edi
    return Ret(c, 0x8);  // 0009BC05 ret 0x08
loc_0009BC08:
    c.esi = R32(c.esp + 0x14u);  // 0009BC08 mov esi, [esp+0x14]
    Push(c, c.esi);  // 0009BC0C push esi
    CallAt(c, 0x0009BA90, 0x0009BC12);  // 0009BC0D call 0x0009BA90
    if (c.eax == 0) {  // 0009BC14 jnz 0x0009BC2C
        c.edx = R32(c.edi + 0x14u);  // 0009BC16 mov edx, [edi+0x14]
        c.ecx = R32(c.edi + 0xCu);  // 0009BC19 mov ecx, [edi+0x0C]
        c.edx = c.edx + 1u;  // 0009BC1C inc edx
        c.ecx = c.ecx + c.esi;  // 0009BC1D add ecx, esi
        c.esi = Pop(c);  // 0009BC1F pop esi
        c.ebp = Pop(c);  // 0009BC20 pop ebp
        c.ebx = Pop(c);  // 0009BC21 pop ebx
        W32(c.edi + 0x14u, c.edx);  // 0009BC22 mov [edi+0x14], edx
        W32(c.edi + 0xCu, c.ecx);  // 0009BC25 mov [edi+0x0C], ecx
        c.edi = Pop(c);  // 0009BC28 pop edi
        return Ret(c, 0x8);  // 0009BC29 ret 0x08
    }
    c.ecx = R32(c.edi + 0x8u);  // 0009BC2C mov ecx, [edi+0x08]
    c.edx = R32(c.edi + 0x10u);  // 0009BC2F mov edx, [edi+0x10]
    c.ecx = c.ecx + c.esi;  // 0009BC32 add ecx, esi
    c.esi = Pop(c);  // 0009BC34 pop esi
    c.ebp = Pop(c);  // 0009BC35 pop ebp
    c.edx = c.edx + 1u;  // 0009BC36 inc edx
    c.ebx = Pop(c);  // 0009BC37 pop ebx
    W32(c.edi + 0x10u, c.edx);  // 0009BC38 mov [edi+0x10], edx
    W32(c.edi + 0x8u, c.ecx);  // 0009BC3B mov [edi+0x08], ecx
    c.edi = Pop(c);  // 0009BC3E pop edi
    return Ret(c, 0x8);  // 0009BC3F ret 0x08
}

// apsAlloc (0009BE80)
// the global aps memory manager's (0x909f08) allocation and pool registration (thiscall, two arguments)
void apsAlloc(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0009BE80 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0009BE84 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0009BE88 push eax
    Push(c, c.ecx);  // 0009BE89 push ecx
    c.ecx = R32(0x909F08u);  // 0009BE8A mov ecx, [0x00909F08]
    CallAt(c, 0x0009BBA0, 0x0009BE95);  // 0009BE90 call 0x0009BBA0
    return Ret(c);  // 0009BE95 ret
}

// FxRandom_Restore (0009BEC0)
void FxRandom_Restore(X86Context& c) {
    c.eax = R32(0x909F04u);  // 0009BEC0 mov eax, [0x00909F04]
    W32(0x90993Cu, c.eax);  // 0009BEC5 mov [0x0090993C], eax
    return Ret(c);  // 0009BECA ret
}

// apsAddPool (0009C050)
void apsAddPool(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 0009C050 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 0009C054 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 0009C058 push eax
    Push(c, c.ecx);  // 0009C059 push ecx
    c.ecx = R32(0x909F08u);  // 0009C05A mov ecx, [0x00909F08]
    CallAt(c, 0x0009BF50, 0x0009C065);  // 0009C060 call 0x0009BF50
    return Ret(c);  // 0009C065 ret
}

// FX_GetStats (00234B20): the effects' counts into a 16-byte record (esi): two counters and the two words at
// 0x909EC0 (in: ESI)
void FX_GetStats(X86Context& c) {
    c.eax = 0u;  // 00234B20 xor eax, eax
    c.ecx = c.esi;  // 00234B22 mov ecx, esi
    W32(c.ecx, c.eax);  // 00234B24 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 00234B26 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 00234B29 mov [ecx+0x08], eax
    W32(c.ecx + 0xCu, c.eax);  // 00234B2C mov [ecx+0x0C], eax
    CallAt(c, 0x000948C0, 0x00234B34);  // 00234B2F call 0x000948C0
    W32(c.esi, c.eax);  // 00234B34 mov [esi], eax
    CallAt(c, 0x0009BDF0, 0x00234B3B);  // 00234B36 call 0x0009BDF0
    c.edx = R32(0x909EC0u);  // 00234B3B mov edx, [0x00909EC0]
    W32(c.esi + 0x4u, c.eax);  // 00234B41 mov [esi+0x04], eax
    c.eax = R32(0x909EC4u);  // 00234B44 mov eax, [0x00909EC4]
    W32(c.esi + 0x8u, c.edx);  // 00234B49 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.eax);  // 00234B4C mov [esi+0x0C], eax
    return Ret(c);  // 00234B4F ret
}

// FX_EmptyUnused_234BB0 (00234BB0)
void FX_EmptyUnused_234BB0(X86Context& c) {
    return Ret(c);  // 00234BB0 ret
}

// FX_GetEntityTagOrigin (002462B0)
// FX_GetEntityTagOrigin: where an effect on an entity (a handle: the index in its low 12 bits into the entity table
// 0x0097a968, eight bytes an entry, the serial above them checked against the entry's) starts: its "tag_flash"-like
// tag (the script string 0x008389c0 looked up once by 0x292fe0, kept at 0x0098e954, bit 0 of 0x0098e958 the guard)
// on the entity's model, through the player's view model (0x27f920 with the client's DObj, client info 0x00975fa8
// by byte +3 of the entity, 0xc4 bytes each) for the player's entity (0x0095f534 +4), else the entity's DObj
// (+0x22c, 0x284d00); without the tag the entity's origin (+0x140). +0xc of `out` set to 1 either way. Every call
// gets the registers the game has at it and is made at the game's depth, the tag's matrix in the game's frame (`e`
// the game's stack pointer at entry). Returns what the game leaves in eax; xmm0 the origin's z when the tag is found
void FX_GetEntityTagOrigin(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x8u);  // 002462B0 mov ecx, [esp+0x08]
    c.esp = c.esp - 0x40u;  // 002462B4 sub esp, 0x40
    Push(c, c.ebx);  // 002462B7 push ebx
    Push(c, c.ebp);  // 002462B8 push ebp
    c.ebp = R32(c.esp + 0x4Cu);  // 002462B9 mov ebp, [esp+0x4C]
    c.eax = c.ecx;  // 002462BD mov eax, ecx
    Push(c, c.esi);  // 002462BF push esi
    c.eax = c.eax & 0xFFFu;  // 002462C0 and eax, 0xFFF
    c.esi = 0u;  // 002462C5 xor esi, esi
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002462CC push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002462E4;  // 002462CD jnl 0x002462E4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002462CF mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002462D6 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002462E4;  // 002462DB jnz 0x002462E4
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002462DD mov esi, [eax*8+0x97A968]
loc_002462E4:
    c.edi = uint32_t(R8(c.esi + 0x3u));  // 002462E4 movzx edi, byte ptr [esi+0x03]
    SetLow8(c.eax, uint32_t(R8(0x98E958u)));  // 002462E8 mov al, byte ptr [0x0098E958]
    c.edi = uint32_t(uint32_t(c.edi) * uint32_t(0xC4u));  // 002462ED imul edi, edi, 0xC4
    c.ebx = 0x1u;  // 002462F3 mov ebx, 0x01
    c.edi = c.edi + 0x975FA8u;  // 002462F8 add edi, 0x975FA8
    if (((c.ebx & 0xFF) & (c.eax & 0xFF)) == 0) {  // 00246300 jnz 0x0024631F
        c.eax = R32(0x98E958u);  // 00246302 mov eax, [0x0098E958]
        c.eax = c.eax | c.ebx;  // 00246307 or eax, ebx
        c.edx = 0x8389C0u;  // 00246309 mov edx, 0x8389C0
        W32(0x98E958u, c.eax);  // 0024630E mov [0x0098E958], eax
        CallAt(c, 0x00292FE0, 0x00246318);  // 00246313 call 0x00292FE0
        W32(0x98E954u, c.eax);  // 00246318 mov [0x0098E954], eax
        goto loc_00246324;  // 0024631D jmp 0x00246324
    }
    c.eax = R32(0x98E954u);  // 0024631F mov eax, [0x0098E954]
loc_00246324:
    c.ecx = R32(0x95F534u);  // 00246324 mov ecx, [0x0095F534]
    if (R32(c.ecx + 0x4u) == c.esi) {  // 0024632D jnz 0x00246344
        c.edi = R32(c.edi);  // 0024632F mov edi, [edi]
        if (c.edi == 0) goto loc_0024638E;  // 00246333 jz 0x0024638E
        c.edx = c.esp + 0x10u;  // 00246335 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00246339 push edx
        CallAt(c, 0x0027F920, 0x0024633F);  // 0024633A call 0x0027F920
        c.esp = c.esp + 0x4u;  // 0024633F add esp, 0x04
        goto loc_0024635C;  // 00246342 jmp 0x0024635C
    }
    c.ecx = R32(c.esi + 0x22Cu);  // 00246344 mov ecx, [esi+0x22C]
    if (c.ecx == 0) goto loc_0024638E;  // 0024634C jz 0x0024638E
    c.edx = c.esp + 0x10u;  // 0024634E lea edx, [esp+0x10]
    Push(c, c.edx);  // 00246352 push edx
    Push(c, c.esi);  // 00246353 push esi
    CallAt(c, 0x00284D00, 0x00246359);  // 00246354 call 0x00284D00
    c.esp = c.esp + 0x8u;  // 00246359 add esp, 0x08
loc_0024635C:
    if (c.eax == 0) goto loc_0024638E;  // 0024635E jz 0x0024638E
    LoadSS(c, 0, R32(c.esp + 0x40u));  // 00246360 movss xmm0, dword ptr [esp+0x40]
    W32(c.ebp, c.xmm[0].u[0]);  // 00246366 movss [ebp], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 0024636B movss xmm0, dword ptr [esp+0x44]
    c.edi = Pop(c);  // 00246371 pop edi
    W32(c.ebp + 0x4u, c.xmm[0].u[0]);  // 00246372 movss [ebp+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x44u));  // 00246377 movss xmm0, dword ptr [esp+0x44]
    c.esi = Pop(c);  // 0024637D pop esi
    W8(c.ebp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0024637E mov byte ptr [ebp+0x0C], bl
    W32(c.ebp + 0x8u, c.xmm[0].u[0]);  // 00246381 movss [ebp+0x08], xmm0
    c.ebp = Pop(c);  // 00246386 pop ebp
    c.ebx = Pop(c);  // 00246387 pop ebx
    c.esp = c.esp + 0x40u;  // 00246388 add esp, 0x40
    return Ret(c, 0x8);  // 0024638B ret 0x08
loc_0024638E:
    c.eax = R32(c.esi + 0x140u);  // 0024638E mov eax, [esi+0x140]
    W32(c.ebp, c.eax);  // 00246394 mov [ebp], eax
    c.ecx = R32(c.esi + 0x144u);  // 00246397 mov ecx, [esi+0x144]
    c.edi = Pop(c);  // 0024639D pop edi
    W32(c.ebp + 0x4u, c.ecx);  // 0024639E mov [ebp+0x04], ecx
    c.edx = R32(c.esi + 0x148u);  // 002463A1 mov edx, [esi+0x148]
    c.esi = Pop(c);  // 002463A7 pop esi
    W8(c.ebp + 0xCu, uint8_t((c.ebx & 0xFF)));  // 002463A8 mov byte ptr [ebp+0x0C], bl
    W32(c.ebp + 0x8u, c.edx);  // 002463AB mov [ebp+0x08], edx
    c.ebp = Pop(c);  // 002463AE pop ebp
    c.ebx = Pop(c);  // 002463AF pop ebx
    c.esp = c.esp + 0x40u;  // 002463B0 add esp, 0x40
    return Ret(c, 0x8);  // 002463B3 ret 0x08
}

// FX_NewTagOrigin (00247150): a 16-byte tag origin record allocated (or none), filled (FX_GetEntityTagOrigin) and
// pushed on the list at 0x988714; returned
void FX_NewTagOrigin(X86Context& c) {
    Push(c, c.ecx);  // 00247150 push ecx
    Push(c, c.esi);  // 00247151 push esi
    Push(c, c.edi);  // 00247152 push edi
    Push(c, 0x10u);  // 00247153 push 0x10
    CallAt(c, 0x00042C10, 0x0024715A);  // 00247155 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 0024715A add esp, 0x04
    if (c.eax != 0) {  // 0024715F jz 0x00247169
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 00247161 mov byte ptr [eax+0x0C], 0x00
        c.edi = c.eax;  // 00247165 mov edi, eax
        goto loc_0024716B;  // 00247167 jmp 0x0024716B
    }
    c.edi = 0u;  // 00247169 xor edi, edi
loc_0024716B:
    c.eax = R32(c.esp + 0x10u);  // 0024716B mov eax, [esp+0x10]
    Push(c, c.eax);  // 0024716F push eax
    Push(c, c.edi);  // 00247170 push edi
    W32(c.esp + 0x10u, c.edi);  // 00247171 mov [esp+0x10], edi
    CallAt(c, 0x002462B0, 0x0024717A);  // 00247175 call 0x002462B0
    c.ecx = c.esp + 0x8u;  // 0024717A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0024717E push ecx
    c.esi = 0x988714u;  // 0024717F mov esi, 0x988714
    CallAt(c, 0x000138C0, 0x00247189);  // 00247184 call 0x000138C0
    c.eax = c.edi;  // 00247189 mov eax, edi
    c.edi = Pop(c);  // 0024718B pop edi
    c.esi = Pop(c);  // 0024718C pop esi
    c.ecx = Pop(c);  // 0024718D pop ecx
    return Ret(c);  // 0024718E ret
}

// FX_PlayBoltedEffect (00247190)
// FX_PlayBoltedEffect: an effect played at an origin (eax), or at an entity's bone: the bolt (the origin then three
// axes, zero) filled in by FX_GetBoltMatrix (0x2463c0: edi the bolt; entity, bone) when there is an entity, nothing
// played when that fails; then the effect spawned (FX_SpawnEffect 0x23c040) with a matrix of the three axes and the
// origin, each row's w its x, the entity, owner and bone, and whether there is a bone (the low byte of the word the
// game pushes, its upper bytes eax's). Returns the effect, or 0
void FX_PlayBoltedEffect(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.ebp);  // 00247190 push ebp
    c.ebp = c.esp;  // 00247191 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00247193 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x84u;  // 00247196 sub esp, 0x84
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 0024719C movss xmm0, dword ptr [eax+0x04]
    LoadSS(c, 3, R32(c.eax));  // 002471A1 movss xmm3, dword ptr [eax]
    Push(c, c.ebx);  // 002471A5 push ebx
    c.ebx = R32(c.ebp + 0x14u);  // 002471A6 mov ebx, [ebp+0x14]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002471A9 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 002471AF movss xmm0, dword ptr [eax+0x08]
    Push(c, c.esi);  // 002471B4 push esi
    c.esi = R32(c.ebp + 0xCu);  // 002471B5 mov esi, [ebp+0x0C]
    ua = c.esi;
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002471BA movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 002471C0 xorps xmm0, xmm0
    c.xmm[2] = c.xmm[0];  // 002471C3 movaps xmm2, xmm0
    c.xmm[1] = c.xmm[0];  // 002471C6 movaps xmm1, xmm0
    Push(c, c.edi);  // 002471C9 push edi
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 002471CA movss [esp+0x20], xmm3
    W32(c.esp + 0x2Cu, c.xmm[2].u[0]);  // 002471D0 movss [esp+0x2C], xmm2
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002471D6 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 002471DC movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 002471E2 movss [esp+0x38], xmm1
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 002471E8 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 002471EE movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 002471F4 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 002471FA movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00247200 movss [esp+0x4C], xmm0
    if (ua != 0) {  // 00247206 jz 0x0024723B
        Push(c, c.ebx);  // 00247208 push ebx
        Push(c, c.esi);  // 00247209 push esi
        c.edi = c.esp + 0x28u;  // 0024720A lea edi, [esp+0x28]
        CallAt(c, 0x002463C0, 0x00247213);  // 0024720E call 0x002463C0
        c.esp = c.esp + 0x8u;  // 00247213 add esp, 0x08
        if ((c.eax & 0xFF) == 0) {  // 00247218 jnz 0x00247223
            c.eax = 0u;  // 0024721A xor eax, eax
            c.edi = Pop(c);  // 0024721C pop edi
            c.esi = Pop(c);  // 0024721D pop esi
            c.ebx = Pop(c);  // 0024721E pop ebx
            c.esp = c.ebp;  // 0024721F mov esp, ebp
            c.ebp = Pop(c);  // 00247221 pop ebp
            return Ret(c);  // 00247222 ret
        }
        LoadSS(c, 0, R32(c.esp + 0x44u));  // 00247223 movss xmm0, dword ptr [esp+0x44]
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 00247229 movss xmm1, dword ptr [esp+0x38]
        LoadSS(c, 2, R32(c.esp + 0x2Cu));  // 0024722F movss xmm2, dword ptr [esp+0x2C]
        LoadSS(c, 3, R32(c.esp + 0x20u));  // 00247235 movss xmm3, dword ptr [esp+0x20]
    }
    LoadSS(c, 4, R32(c.esp + 0x34u));  // 0024723B movss xmm4, dword ptr [esp+0x34]
    c.ecx = R32(c.ebp + 0x10u);  // 00247241 mov ecx, [ebp+0x10]
    W32(c.esp + 0x18u, c.xmm[4].u[0]);  // 00247244 movss [esp+0x18], xmm4
    LoadSS(c, 4, R32(c.esp + 0x30u));  // 0024724A movss xmm4, dword ptr [esp+0x30]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 00247250 movss [esp+0x1C], xmm2
    W32(c.esp + 0x10u, c.xmm[2].u[0]);  // 00247256 movss [esp+0x10], xmm2
    W32(c.esp + 0x14u, c.xmm[4].u[0]);  // 0024725C movss [esp+0x14], xmm4
    c.xmm[2] = M128(c.esp + 0x10u);  // 00247262 movaps xmm2, [esp+0x10]
    M128(c.esp + 0x50u) = c.xmm[2];  // 00247267 movaps [esp+0x50], xmm2
    LoadSS(c, 2, R32(c.esp + 0x40u));  // 0024726C movss xmm2, dword ptr [esp+0x40]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 00247272 movss [esp+0x18], xmm2
    LoadSS(c, 2, R32(c.esp + 0x3Cu));  // 00247278 movss xmm2, dword ptr [esp+0x3C]
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0024727E movss [esp+0x1C], xmm1
    W32(c.esp + 0x10u, c.xmm[1].u[0]);  // 00247284 movss [esp+0x10], xmm1
    W32(c.esp + 0x14u, c.xmm[2].u[0]);  // 0024728A movss [esp+0x14], xmm2
    c.xmm[1] = M128(c.esp + 0x10u);  // 00247290 movaps xmm1, [esp+0x10]
    SetLow8(c.eax, (c.ebx != 0) ? 1u : 0u);  // 00247297 setnz al
    M128(c.esp + 0x60u) = c.xmm[1];  // 0024729A movaps [esp+0x60], xmm1
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 0024729F movss xmm1, dword ptr [esp+0x4C]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002472A5 movss [esp+0x18], xmm1
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 002472AB movss xmm1, dword ptr [esp+0x48]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 002472B1 movss [esp+0x1C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 002472B7 movss [esp+0x10], xmm0
    Push(c, c.eax);  // 002472BD push eax
    c.eax = R32(c.ebp + 0x8u);  // 002472BE mov eax, [ebp+0x08]
    W32(c.esp + 0x18u, c.xmm[1].u[0]);  // 002472C1 movss [esp+0x18], xmm1
    c.xmm[0] = M128(c.esp + 0x14u);  // 002472C7 movaps xmm0, [esp+0x14]
    Push(c, c.ebx);  // 002472CC push ebx
    M128(c.esp + 0x78u) = c.xmm[0];  // 002472CD movaps [esp+0x78], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002472D2 movss xmm0, dword ptr [esp+0x30]
    Push(c, c.ecx);  // 002472D8 push ecx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002472D9 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002472DF movss xmm0, dword ptr [esp+0x30]
    Push(c, c.esi);  // 002472E5 push esi
    c.edx = c.esp + 0x60u;  // 002472E6 lea edx, [esp+0x60]
    W32(c.esp + 0x2Cu, c.xmm[3].u[0]);  // 002472EA movss [esp+0x2C], xmm3
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002472F0 movss [esp+0x24], xmm0
    W32(c.esp + 0x20u, c.xmm[3].u[0]);  // 002472F6 movss [esp+0x20], xmm3
    c.xmm[0] = M128(c.esp + 0x20u);  // 002472FC movaps xmm0, [esp+0x20]
    Push(c, c.edx);  // 00247301 push edx
    Push(c, c.eax);  // 00247302 push eax
    M128(c.esp + 0x98u) = c.xmm[0];  // 00247303 movaps [esp+0x98], xmm0
    CallAt(c, 0x0023C040, 0x00247310);  // 0024730B call 0x0023C040
    c.esp = c.esp + 0x18u;  // 00247310 add esp, 0x18
    c.edi = Pop(c);  // 00247313 pop edi
    c.esi = Pop(c);  // 00247314 pop esi
    c.ebx = Pop(c);  // 00247315 pop ebx
    c.esp = c.ebp;  // 00247316 mov esp, ebp
    c.ebp = Pop(c);  // 00247318 pop ebp
    return Ret(c);  // 00247319 ret
}

// FX_FadeByDistance (00247B30): a fade in xmm0: xmm3 inside the near distance (eax) less the argument percent,
// blended to the far distance (ecx), xmm3 times the argument percent beyond, never below 0 (in: ECX, XMM1, XMM3,
// EAX)
void FX_FadeByDistance(X86Context& c) {
    float fa = 0, fb = 0;
    c.xmm[2].f[0] = float(int32_t(c.ecx));  // 00247B30 cvtsi2ss xmm2, ecx
    fa = c.xmm[1].f[0]; fb = c.xmm[2].f[0];
    c.xmm[0] = c.xmm[3];  // 00247B37 movaps xmm0, xmm3
    if (!(fa > fb)) goto loc_00247B99;  // 00247B3A jbe 0x00247B99
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00247B3C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00247B43 jbe 0x00247B59
        LoadSS(c, 0, R32(c.esp + 0x4u));  // 00247B45 movss xmm0, dword ptr [esp+0x04]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB94u));  // 00247B4B mulss xmm0, [0x0083EB94]
        c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00247B53 mulss xmm0, xmm3
        goto loc_00247B99;  // 00247B57 jmp 0x00247B99
    }
    c.xmm[1].f[0] = c.xmm[1].f[0] - c.xmm[2].f[0];  // 00247B59 subss xmm1, xmm2
    LoadSS(c, 2, R32(0x83EB90u));  // 00247B5D movss xmm2, dword ptr [0x0083EB90]
    c.eax = c.eax - c.ecx;  // 00247B65 sub eax, ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00247B67 cvtsi2ss xmm0, eax
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[0].f[0];  // 00247B6B divss xmm1, xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00247B6F movss xmm0, dword ptr [0x0083EB20]
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 00247B77 subss xmm0, xmm1
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 00247B7B movss xmm1, dword ptr [esp+0x04]
    c.xmm[2].f[0] = c.xmm[2].f[0] - c.xmm[1].f[0];  // 00247B81 subss xmm2, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[2].f[0]);  // 00247B85 mulss xmm0, xmm2
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00247B89 addss xmm0, xmm1
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[3].f[0]);  // 00247B8D mulss xmm0, xmm3
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB94u));  // 00247B91 mulss xmm0, [0x0083EB94]
loc_00247B99:
    c.xmm[1] = X86Xmm{};  // 00247B99 xorps xmm1, xmm1
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00247B9F jbe 0x00247BA4
        c.xmm[0] = c.xmm[1];  // 00247BA1 movaps xmm0, xmm1
    }
    return Ret(c);  // 00247BA4 ret
}

// FX_EmptyUnused_247BB0 (00247BB0)
void FX_EmptyUnused_247BB0(X86Context& c) {
    return Ret(c);  // 00247BB0 ret
}

// Pack_RelocateIntoSlot (002966A0): the pack (esi): table (+0x18) relocated and stored in slot (second argument) of
// the first (ret 8) (in: ESI)
void Pack_RelocateIntoSlot(X86Context& c) {
    c.ecx = R32(c.esi + 0x18u);  // 002966A0 mov ecx, [esi+0x18]
    c.ecx = c.ecx + c.esi;  // 002966A3 add ecx, esi
    Push(c, c.esi);  // 002966A5 push esi
    W32(c.esi + 0x18u, c.ecx);  // 002966A6 mov [esi+0x18], ecx
    CallAt(c, 0x00055B00, 0x002966AE);  // 002966A9 call 0x00055B00
    c.eax = R32(c.esp + 0x4u);  // 002966AE mov eax, [esp+0x04]
    c.ecx = R32(c.esp + 0x8u);  // 002966B2 mov ecx, [esp+0x08]
    W32(c.eax + c.ecx * 4 + 0x4u, c.esi);  // 002966B6 mov [eax+ecx*4+0x04], esi
    return Ret(c, 0x8);  // 002966BA ret 0x08
}

// Res_Destruct_2966C0 (002966C0): the vtable set to 0x837618, then on to ResourceManager_Destruct (in: ECX)
void Res_Destruct_2966C0(X86Context& c) {
    W32(c.ecx, 0x837618u);  // 002966C0 mov dword ptr [ecx], 0x837618
    return Jump(c, 0x0028D7D0);  // 002966C6 jmp 0x0028D7D0
}

// Res_Construct_2966D0 (002966D0): a resource (edx) registered in the list at 0x9719F8 when it has room (20), its
// 0x63 words cleared and its vtable set to 0x837650; returned (in: EDX)
void Res_Construct_2966D0(X86Context& c) {
    W32(c.edx, 0x838220u);  // 002966D0 mov dword ptr [edx], 0x838220
    c.eax = R32(0x9719F8u);  // 002966D6 mov eax, [0x009719F8]
    if (int32_t(c.eax) < int32_t(0x14u)) {  // 002966DE jnl 0x002966ED
        W32(c.eax * 4 + 0x9719FCu, c.edx);  // 002966E0 mov [eax*4+0x9719FC], edx
        W32(0x9719F8u, R32(0x9719F8u) + 1u);  // 002966E7 inc [0x009719F8]
    }
    Push(c, c.edi);  // 002966ED push edi
    c.eax = 0u;  // 002966EE xor eax, eax
    c.edi = c.edx + 0x4u;  // 002966F0 lea edi, [edx+0x04]
    c.ecx = 0x63u;  // 002966F3 mov ecx, 0x63
    x86_rep_stos(c, kernel::g_base, 4);  // 002966F8 rep stosd
    W32(c.edx, 0x837650u);  // 002966FA mov dword ptr [edx], 0x837650
    c.eax = c.edx;  // 00296700 mov eax, edx
    c.edi = Pop(c);  // 00296702 pop edi
    return Ret(c);  // 00296703 ret
}

// HeapRes_Destruct (00296710): the block of a heap resource (+4) freed, vtables 0x8376C4 then 0x83760C set (in: ECX)
void HeapRes_Destruct(X86Context& c) {
    Push(c, c.esi);  // 00296710 push esi
    c.esi = c.ecx;  // 00296711 mov esi, ecx
    c.eax = R32(c.esi + 0x4u);  // 00296713 mov eax, [esi+0x04]
    Push(c, c.eax);  // 00296716 push eax
    W32(c.esi, 0x8376C4u);  // 00296717 mov dword ptr [esi], 0x8376C4
    CallAt(c, 0x000428D0, 0x00296722);  // 0029671D call 0x000428D0
    c.esp = c.esp + 0x4u;  // 00296722 add esp, 0x04
    W32(c.esi, 0x83760Cu);  // 00296725 mov dword ptr [esi], 0x83760C
    c.esi = Pop(c);  // 0029672B pop esi
    return Ret(c);  // 0029672C ret
}

// HeapRes_Construct (00296730): a heap resource (esi, vtable 0x8376C4) given a 1 MB block (0x42C10) and its heap set
// up over it (Heap_Init); returned (in: ESI)
void HeapRes_Construct(X86Context& c) {
    Push(c, 0x100000u);  // 00296730 push 0x100000
    W32(c.esi, 0x8376C4u);  // 00296735 mov dword ptr [esi], 0x8376C4
    CallAt(c, 0x00042C10, 0x00296740);  // 0029673B call 0x00042C10
    Push(c, 0x0u);  // 00296740 push 0x00
    c.ecx = c.eax + 0x100000u;  // 00296742 lea ecx, [eax+0x100000]
    Push(c, c.ecx);  // 00296748 push ecx
    Push(c, c.eax);  // 00296749 push eax
    c.edx = c.esi + 0x8u;  // 0029674A lea edx, [esi+0x08]
    Push(c, c.edx);  // 0029674D push edx
    W32(c.esi + 0x4u, c.eax);  // 0029674E mov [esi+0x04], eax
    CallAt(c, 0x00042470, 0x00296756);  // 00296751 call 0x00042470
    c.esp = c.esp + 0x14u;  // 00296756 add esp, 0x14
    c.eax = c.esi;  // 00296759 mov eax, esi
    return Ret(c);  // 0029675B ret
}

// MemHook_FreeIndirect (002968E0)
void MemHook_FreeIndirect(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 002968E0 mov eax, [esp+0x04]
    c.ecx = R32(c.eax);  // 002968E4 mov ecx, [eax]
    W32(c.esp + 0x4u, c.ecx);  // 002968E6 mov [esp+0x04], ecx
    return Jump(c, 0x000428D0);  // 002968EA jmp 0x000428D0
}

// Object837624_InitEax (00296930): the object (eax) given the vtable 0x837624 and a cleared +4 (in: EAX)
void Object837624_InitEax(X86Context& c) {
    W32(c.eax, 0x837624u);  // 00296930 mov dword ptr [eax], 0x837624
    W32(c.eax + 0x4u, 0x0u);  // 00296936 mov dword ptr [eax+0x04], 0x00
    return Ret(c);  // 0029693D ret
}

// FxParticleComponent_SetValue (00296940): (FxParticleComponent vtable slot 9): +0x14 = value, also +8 of the
// object at +0x2c when set.
void FxParticleComponent_SetValue(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 00296940 mov eax, [esp+0x04]
    W32(c.ecx + 0x14u, c.eax);  // 00296944 mov [ecx+0x14], eax
    c.ecx = R32(c.ecx + 0x2Cu);  // 00296947 mov ecx, [ecx+0x2C]
    if (c.ecx != 0) {  // 0029694C jz 0x00296951
        W32(c.ecx + 0x8u, c.eax);  // 0029694E mov [ecx+0x08], eax
    }
    return Ret(c, 0x4);  // 00296951 ret 0x04
}

// FxComponent_Destruct (00296960): the component (esi) given the vtable 0x8375E0, its effect system stopped when it
// has one (+0x2C, its +4), then the base vtable 0x837624 and +4 cleared (in: ESI)
void FxComponent_Destruct(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esi + 0x2Cu);  // 00296960 mov eax, [esi+0x2C]
    Push(c, c.edi);  // 00296963 push edi
    c.edi = 0u;  // 00296964 xor edi, edi
    ua = c.eax; ub = c.edi;
    W32(c.esi, 0x8375E0u);  // 00296968 mov dword ptr [esi], 0x8375E0
    if (ua != ub) {  // 0029696E jz 0x0029698A
        c.ecx = R32(c.eax + 0x4u);  // 00296970 mov ecx, [eax+0x04]
        if (c.ecx != c.edi) {  // 00296975 jz 0x00296987
            CallAt(c, 0x00094800, 0x0029697C);  // 00296977 call 0x00094800
            W32(c.esi + 0x4u, c.edi);  // 0029697C mov [esi+0x04], edi
            W32(c.esi, 0x837624u);  // 0029697F mov dword ptr [esi], 0x837624
            c.edi = Pop(c);  // 00296985 pop edi
            return Ret(c);  // 00296986 ret
        }
        W32(c.esi + 0x2Cu, c.edi);  // 00296987 mov [esi+0x2C], edi
    }
    W32(c.esi + 0x4u, c.edi);  // 0029698A mov [esi+0x04], edi
    W32(c.esi, 0x837624u);  // 0029698D mov dword ptr [esi], 0x837624
    c.edi = Pop(c);  // 00296993 pop edi
    return Ret(c);  // 00296994 ret
}

// FX_RandomInOctaves (002969A0)
// a random value around `base` over 2^octaves (pow through the C library on the x87 stack, the game's own random
// seed 0x8d5a70): base / s + (base * s - base / s) * r / 32768; the second argument's slot reused for the
// intermediate values; the result in xmm0
void FX_RandomInOctaves(X86Context& c) {
    uint32_t ua = 0;
    { uint32_t ea = (uint32_t)(0x83ED38u); x87_push(c, kernel::G<double>(ea)); }  // 002969A0 fld [0x0083ED38]
    x87_push(c, double(F(c.esp + 0x8u)));  // 002969A6 fld [esp+0x08]
    CallAt(c, 0x001F1A6C, 0x002969AF);  // 002969AA call 0x001F1A6C
    FstpF(c, c.esp + 0x8u);  // 002969AF fstp [esp+0x08]
    c.eax = R32(0x8D5A70u);  // 002969B3 mov eax, [0x008D5A70]
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002969B8 movss xmm0, dword ptr [esp+0x08]
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x343FDu));  // 002969BE imul eax, eax, 0x343FD
    LoadSS(c, 1, R32(c.esp + 0x4u));  // 002969C4 movss xmm1, dword ptr [esp+0x04]
    c.eax = c.eax + 0x269EC3u;  // 002969CA add eax, 0x269EC3
    W32(0x8D5A70u, c.eax);  // 002969CF mov [0x008D5A70], eax
    c.eax = c.eax >> 17u;  // 002969D4 shr eax, 0x11
    ua = c.eax;
    c.xmm[2] = c.xmm[0];  // 002969D9 movaps xmm2, xmm0
    W32(c.esp + 0x8u, c.eax);  // 002969DC mov [esp+0x08], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 002969E0 fild [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 002969E4 mulss xmm0, xmm1
    c.xmm[1].f[0] = c.xmm[1].f[0] / c.xmm[2].f[0];  // 002969E8 divss xmm1, xmm2
    if (int32_t(ua) < 0) {  // 002969EC jnl 0x002969F4
        { uint32_t ea = (uint32_t)(0x83EB2Cu); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 002969EE fadd [0x0083EB2C]
    }
    c.xmm[0].f[0] = c.xmm[0].f[0] - c.xmm[1].f[0];  // 002969F4 subss xmm0, xmm1
    FstpF(c, c.esp + 0x8u);  // 002969F8 fstp [esp+0x08]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(c.esp + 0x8u));  // 002969FC mulss xmm0, [esp+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] / F(0x83EBC8u);  // 00296A02 divss xmm0, [0x0083EBC8]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], c.xmm[1].f[0]);  // 00296A0A addss xmm0, xmm1
    return Ret(c);  // 00296A0E ret
}

// PostIncrement (00296A10): the counter at edx raised and its old value stored at eax (in: EDX, EAX)
void PostIncrement(X86Context& c) {
    c.ecx = R32(c.edx);  // 00296A10 mov ecx, [edx]
    Push(c, c.esi);  // 00296A12 push esi
    c.esi = c.ecx + 0x1u;  // 00296A13 lea esi, [ecx+0x01]
    W32(c.edx, c.esi);  // 00296A16 mov [edx], esi
    W32(c.eax, c.ecx);  // 00296A18 mov [eax], ecx
    c.esi = Pop(c);  // 00296A1A pop esi
    return Ret(c);  // 00296A1B ret
}

// Shake_Construct (002A3730): a shake or rumble component (esi, vtable 0x8376D0) filled from its many arguments
// (delay, times, scales, the squared radii and flags) and its first update run (0x2A3570) (ret 0x40) (in: ESI, XMM0,
// ECX)
void Shake_Construct(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 002A3730 mov edx, [esp+0x04]
    c.eax = 0u;  // 002A3734 xor eax, eax
    W32(c.esi + 0xCu, c.eax);  // 002A3736 mov [esi+0x0C], eax
    W16(c.esi + 0x2Au, uint16_t((c.eax & 0xFFFF)));  // 002A3739 mov word ptr [esi+0x2A], ax
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002A373D movss [esi+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 002A3742 xorps xmm0, xmm0
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002A3745 movss [esi+0x24], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002A374A movss xmm0, dword ptr [esp+0x0C]
    W32(c.esi + 0x2Cu, c.xmm[0].u[0]);  // 002A3750 movss [esi+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 002A3755 movss xmm0, dword ptr [esp+0x10]
    W32(c.esi + 0x30u, c.xmm[0].u[0]);  // 002A375B movss [esi+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x14u));  // 002A3760 movss xmm0, dword ptr [esp+0x14]
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 002A3766 movss [esi+0x34], xmm0
    LoadSS(c, 0, R32(c.esp + 0x18u));  // 002A376B movss xmm0, dword ptr [esp+0x18]
    W32(c.esi + 0x38u, c.xmm[0].u[0]);  // 002A3771 movss [esi+0x38], xmm0
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 002A3776 movss xmm0, dword ptr [esp+0x1C]
    W32(c.esi + 0x3Cu, c.xmm[0].u[0]);  // 002A377C movss [esi+0x3C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x20u));  // 002A3781 movss xmm0, dword ptr [esp+0x20]
    W32(c.esi + 0x40u, c.xmm[0].u[0]);  // 002A3787 movss [esi+0x40], xmm0
    LoadSS(c, 0, R32(c.esp + 0x24u));  // 002A378C movss xmm0, dword ptr [esp+0x24]
    c.xmm[1] = c.xmm[0];  // 002A3792 movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A3795 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x28u));  // 002A3799 movss xmm0, dword ptr [esp+0x28]
    W32(c.esi + 0x44u, c.xmm[1].u[0]);  // 002A379F movss [esi+0x44], xmm1
    c.xmm[1] = c.xmm[0];  // 002A37A4 movaps xmm1, xmm0
    W32(c.esi + 0x8u, c.ecx);  // 002A37A7 mov [esi+0x08], ecx
    c.ecx = R32(c.esp + 0x8u);  // 002A37AA mov ecx, [esp+0x08]
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A37AE mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.esp + 0x2Cu));  // 002A37B2 movss xmm0, dword ptr [esp+0x2C]
    W32(c.esi + 0xCu, c.edx);  // 002A37B8 mov [esi+0x0C], edx
    SetLow8(c.edx, uint32_t(R8(c.esp + 0x38u)));  // 002A37BB mov dl, byte ptr [esp+0x38]
    W32(c.esi + 0x4Cu, c.xmm[0].u[0]);  // 002A37BF movss [esi+0x4C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x30u));  // 002A37C4 movss xmm0, dword ptr [esp+0x30]
    W32(c.esi + 0x10u, c.ecx);  // 002A37CA mov [esi+0x10], ecx
    SetLow8(c.ecx, uint32_t(R8(c.esp + 0x3Cu)));  // 002A37CD mov cl, byte ptr [esp+0x3C]
    W8(c.esi + 0x58u, uint8_t((c.edx & 0xFF)));  // 002A37D1 mov byte ptr [esi+0x58], dl
    c.edx = R32(c.esp + 0x40u);  // 002A37D4 mov edx, [esp+0x40]
    W32(c.esi + 0x50u, c.xmm[0].u[0]);  // 002A37D8 movss [esi+0x50], xmm0
    LoadSS(c, 0, R32(c.esp + 0x34u));  // 002A37DD movss xmm0, dword ptr [esp+0x34]
    W8(c.esi + 0x59u, uint8_t((c.ecx & 0xFF)));  // 002A37E3 mov byte ptr [esi+0x59], cl
    W32(c.esi + 0x14u, c.eax);  // 002A37E6 mov [esi+0x14], eax
    W16(c.esi + 0x28u, uint16_t((c.eax & 0xFFFF)));  // 002A37E9 mov word ptr [esi+0x28], ax
    W32(c.esi + 0x4u, c.eax);  // 002A37ED mov [esi+0x04], eax
    W16(c.esi + 0x2Au, uint16_t((c.eax & 0xFFFF)));  // 002A37F0 mov word ptr [esi+0x2A], ax
    W32(c.esi, 0x8376D0u);  // 002A37F4 mov dword ptr [esi], 0x8376D0
    W32(c.esi + 0x48u, c.xmm[1].u[0]);  // 002A37FA movss [esi+0x48], xmm1
    W32(c.esi + 0x54u, c.xmm[0].u[0]);  // 002A37FF movss [esi+0x54], xmm0
    W32(c.esi + 0x5Cu, c.edx);  // 002A3804 mov [esi+0x5C], edx
    W32(c.esi + 0x60u, c.eax);  // 002A3807 mov [esi+0x60], eax
    Push(c, c.eax);  // 002A380A push eax
    c.ecx = c.esi;  // 002A380B mov ecx, esi
    W32(c.esi + 0x64u, c.eax);  // 002A380D mov [esi+0x64], eax
    CallAt(c, 0x002A3570, 0x002A3815);  // 002A3810 call 0x002A3570
    c.eax = c.esi;  // 002A3815 mov eax, esi
    return Ret(c, 0x40);  // 002A3817 ret 0x40
}

// FX_InitEmitter (002A4660): an emitter (edi, vtable 0x8376FC) filled from eax, ecx, xmm0 and the argument and given
// a tag origin record (FX_GetEntityTagOrigin) pushed on the list at 0x988714 (in: EDI, XMM0, EAX, ECX)
void FX_InitEmitter(X86Context& c) {
    Push(c, c.ebx);  // 002A4660 push ebx
    c.ebx = 0u;  // 002A4661 xor ebx, ebx
    W32(c.edi + 0xCu, c.ebx);  // 002A4663 mov [edi+0x0C], ebx
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 002A4666 mov word ptr [edi+0x2A], bx
    Push(c, c.esi);  // 002A466A push esi
    c.esi = R32(c.esp + 0xCu);  // 002A466B mov esi, [esp+0x0C]
    W32(c.edi + 0x20u, c.xmm[0].u[0]);  // 002A466F movss [edi+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 002A4674 xorps xmm0, xmm0
    Push(c, 0x10u);  // 002A4677 push 0x10
    W32(c.edi + 0x8u, c.eax);  // 002A4679 mov [edi+0x08], eax
    W32(c.edi + 0xCu, c.esi);  // 002A467C mov [edi+0x0C], esi
    W32(c.edi + 0x10u, c.ecx);  // 002A467F mov [edi+0x10], ecx
    W32(c.edi + 0x14u, c.ebx);  // 002A4682 mov [edi+0x14], ebx
    W32(c.edi + 0x24u, c.xmm[0].u[0]);  // 002A4685 movss [edi+0x24], xmm0
    W16(c.edi + 0x28u, uint16_t((c.ebx & 0xFFFF)));  // 002A468A mov word ptr [edi+0x28], bx
    W32(c.edi + 0x4u, c.ebx);  // 002A468E mov [edi+0x04], ebx
    W16(c.edi + 0x2Au, uint16_t((c.ebx & 0xFFFF)));  // 002A4691 mov word ptr [edi+0x2A], bx
    W32(c.edi, 0x8376FCu);  // 002A4695 mov dword ptr [edi], 0x8376FC
    CallAt(c, 0x00042C10, 0x002A46A0);  // 002A469B call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002A46A0 add esp, 0x04
    if (c.eax != c.ebx) {  // 002A46A5 jz 0x002A46AC
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 002A46A7 mov byte ptr [eax+0x0C], bl
        c.ebx = c.eax;  // 002A46AA mov ebx, eax
    }
    Push(c, c.esi);  // 002A46AC push esi
    Push(c, c.ebx);  // 002A46AD push ebx
    W32(c.esp + 0x14u, c.ebx);  // 002A46AE mov [esp+0x14], ebx
    CallAt(c, 0x002462B0, 0x002A46B7);  // 002A46B2 call 0x002462B0
    c.edx = c.esp + 0xCu;  // 002A46B7 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002A46BB push edx
    c.esi = 0x988714u;  // 002A46BC mov esi, 0x988714
    CallAt(c, 0x000138C0, 0x002A46C6);  // 002A46C1 call 0x000138C0
    c.esi = Pop(c);  // 002A46C6 pop esi
    W32(c.edi + 0x2Cu, c.ebx);  // 002A46C7 mov [edi+0x2C], ebx
    c.eax = c.edi;  // 002A46CA mov eax, edi
    c.ebx = Pop(c);  // 002A46CC pop ebx
    return Ret(c, 0x4);  // 002A46CD ret 0x04
}

// FxParticleComponent_Init (002A4B50): the particle component (esi) set up from the defaults at 0x9717F0, its name
// hashed (0x971800), then updated (in: ESI)
void FxParticleComponent_Init(X86Context& c) {
    LoadSS(c, 0, R32(0x9717FCu));  // 002A4B50 movss xmm0, dword ptr [0x009717FC]
    c.eax = R32(0x9717F8u);  // 002A4B58 mov eax, [0x009717F8]
    c.ecx = R32(0x9717F4u);  // 002A4B5D mov ecx, [0x009717F4]
    c.edx = R32(0x9717F0u);  // 002A4B63 mov edx, [0x009717F0]
    Push(c, c.edi);  // 002A4B69 push edi
    c.edi = 0u;  // 002A4B6A xor edi, edi
    W32(c.esi + 0xCu, c.edi);  // 002A4B6C mov [esi+0x0C], edi
    W16(c.esi + 0x2Au, uint16_t((c.edi & 0xFFFF)));  // 002A4B6F mov word ptr [esi+0x2A], di
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 002A4B73 movss [esi+0x20], xmm0
    c.xmm[0] = X86Xmm{};  // 002A4B78 xorps xmm0, xmm0
    W32(c.esi + 0x8u, c.edx);  // 002A4B7B mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 002A4B7E mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 002A4B81 mov [esi+0x10], eax
    W32(c.esi + 0x14u, c.edi);  // 002A4B84 mov [esi+0x14], edi
    W32(c.esi + 0x24u, c.xmm[0].u[0]);  // 002A4B87 movss [esi+0x24], xmm0
    W16(c.esi + 0x28u, uint16_t((c.edi & 0xFFFF)));  // 002A4B8C mov word ptr [esi+0x28], di
    W32(c.esi + 0x4u, c.edi);  // 002A4B90 mov [esi+0x04], edi
    W16(c.esi + 0x2Au, uint16_t((c.edi & 0xFFFF)));  // 002A4B93 mov word ptr [esi+0x2A], di
    W32(c.esi, 0x8375E0u);  // 002A4B97 mov dword ptr [esi], 0x8375E0
    c.edx = R32(0x971800u);  // 002A4B9D mov edx, [0x00971800]
    CallAt(c, 0x00292FE0, 0x002A4BA8);  // 002A4BA3 call 0x00292FE0
    Push(c, c.edi);  // 002A4BA8 push edi
    c.ecx = c.esi;  // 002A4BA9 mov ecx, esi
    W32(c.esi + 0x4u, c.eax);  // 002A4BAB mov [esi+0x04], eax
    W32(c.esi + 0x2Cu, c.edi);  // 002A4BAE mov [esi+0x2C], edi
    CallAt(c, 0x002A46D0, 0x002A4BB6);  // 002A4BB1 call 0x002A46D0
    c.eax = c.esi;  // 002A4BB6 mov eax, esi
    c.edi = Pop(c);  // 002A4BB8 pop edi
    return Ret(c);  // 002A4BB9 ret
}

// FX_SpawnQueuedEffect (002A5810): a queued effect spawned (in: ECX, EDI)
void FX_SpawnQueuedEffect(X86Context& c) {
    Push(c, c.ecx);  // 002A5810 push ecx
    c.edx = R32(c.edi);  // 002A5811 mov edx, [edi]
    c.eax = 0u;  // 002A5813 xor eax, eax
    if (int32_t(c.edx) == 0) goto loc_002A5934;  // 002A5817 jbe 0x002A5934
    Push(c, c.ebx);  // 002A581D push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002A581E mov ebx, [esp+0x0C]
    Push(c, c.esi);  // 002A5822 push esi
    c.esi = R32(c.ebx + 0x1F8u);  // 002A5823 mov esi, [ebx+0x1F8]
    c.ecx = c.edi + 0x4u;  // 002A5829 lea ecx, [edi+0x04]
    Push(c, c.ebp);  // 002A582C push ebp
    // 002A582D lea ecx, [ecx] (filler)
loc_002A5830:
    c.ebp = R32(c.ecx);  // 002A5830 mov ebp, [ecx]
    if (R32(c.ebp + 0x4Cu) != c.esi) {  // 002A5835 jz 0x002A5846
        c.eax = c.eax + 1u;  // 002A5837 inc eax
        c.ecx = c.ecx + 0x4u;  // 002A5838 add ecx, 0x04
        if (c.eax < c.edx) goto loc_002A5830;  // 002A583D jb 0x002A5830
        c.ebp = Pop(c);  // 002A583F pop ebp
        c.esi = Pop(c);  // 002A5840 pop esi
        c.ebx = Pop(c);  // 002A5841 pop ebx
        c.ecx = Pop(c);  // 002A5842 pop ecx
        return Ret(c, 0x4);  // 002A5843 ret 0x04
    }
    c.esi = R32(c.edi + c.eax * 4 + 0x4u);  // 002A5846 mov esi, [edi+eax*4+0x04]
    if (c.esi == 0) goto loc_002A5931;  // 002A584C jz 0x002A5931
    c.ecx = R32(c.ebx + 0x1F0u);  // 002A5852 mov ecx, [ebx+0x1F0]
    c.eax = c.ecx;  // 002A5858 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002A585A and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002A592D;  // 002A5864 jnl 0x002A592D
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002A586A mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002A5871 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002A592D;  // 002A5876 jnz 0x002A592D
    c.ebp = R32(c.eax * 8 + 0x97A968u);  // 002A587C mov ebp, [eax*8+0x97A968]
    if (c.ebp == 0) goto loc_002A592D;  // 002A5885 jz 0x002A592D
    c.eax = R32(0x95F534u);  // 002A588B mov eax, [0x0095F534]
    c.eax = R32(c.eax + 0x4u);  // 002A5890 mov eax, [eax+0x04]
    LoadSS(c, 2, R32(c.ebp + 0x148u));  // 002A5893 movss xmm2, dword ptr [ebp+0x148]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.eax + 0x148u);  // 002A589B subss xmm2, [eax+0x148]
    LoadSS(c, 1, R32(c.ebp + 0x144u));  // 002A58A3 movss xmm1, dword ptr [ebp+0x144]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.eax + 0x144u);  // 002A58AB subss xmm1, [eax+0x144]
    LoadSS(c, 0, R32(c.ebp + 0x140u));  // 002A58B3 movss xmm0, dword ptr [ebp+0x140]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.eax + 0x140u);  // 002A58BB subss xmm0, [eax+0x140]
    c.xmm[3] = c.xmm[2];  // 002A58C3 movaps xmm3, xmm2
    c.xmm[3].f[0] = MulSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A58C6 mulss xmm3, xmm2
    c.xmm[2] = c.xmm[1];  // 002A58CA movaps xmm2, xmm1
    c.xmm[2].f[0] = MulSS(c.xmm[2].f[0], c.xmm[1].f[0]);  // 002A58CD mulss xmm2, xmm1
    c.xmm[1] = c.xmm[0];  // 002A58D1 movaps xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[2].f[0]);  // 002A58D4 addss xmm3, xmm2
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 002A58D8 mulss xmm1, xmm0
    c.xmm[3].f[0] = AddSS(c.xmm[3].f[0], c.xmm[1].f[0]);  // 002A58DC addss xmm3, xmm1
    W32(c.esp + 0xCu, c.xmm[3].u[0]);  // 002A58E0 movss [esp+0x0C], xmm3
    c.ecx = R32(c.esp + 0xCu);  // 002A58E6 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 002A58EA push ecx
    Push(c, c.esi);  // 002A58EB push esi
    Push(c, c.ebx);  // 002A58EC push ebx
    Push(c, c.edi);  // 002A58ED push edi
    CallAt(c, 0x0029EEA0, 0x002A58F3);  // 002A58EE call 0x0029EEA0
    c.edx = R32(c.esp + 0xCu);  // 002A58F3 mov edx, [esp+0x0C]
    Push(c, c.edx);  // 002A58F7 push edx
    c.ebx = c.eax;  // 002A58F8 mov ebx, eax
    c.eax = R32(c.esp + 0x18u);  // 002A58FA mov eax, [esp+0x18]
    Push(c, c.esi);  // 002A58FE push esi
    Push(c, c.eax);  // 002A58FF push eax
    Push(c, c.edi);  // 002A5900 push edi
    CallAt(c, 0x002A4EC0, 0x002A5906);  // 002A5901 call 0x002A4EC0
    c.ecx = R32(c.esp + 0x14u);  // 002A5906 mov ecx, [esp+0x14]
    Push(c, c.esi);  // 002A590A push esi
    Push(c, c.ecx);  // 002A590B push ecx
    Push(c, c.edi);  // 002A590C push edi
    c.ebx = c.ebx + c.eax;  // 002A590D add ebx, eax
    CallAt(c, 0x002A4BC0, 0x002A5914);  // 002A590F call 0x002A4BC0
    c.edx = R32(c.esp + 0x14u);  // 002A5914 mov edx, [esp+0x14]
    Push(c, c.esi);  // 002A5918 push esi
    Push(c, c.edx);  // 002A5919 push edx
    Push(c, c.edi);  // 002A591A push edi
    c.ebx = c.ebx + c.eax;  // 002A591B add ebx, eax
    CallAt(c, 0x002A3820, 0x002A5922);  // 002A591D call 0x002A3820
    c.eax = c.eax + c.ebx;  // 002A5922 add eax, ebx
    if (c.eax != 0) goto loc_002A592D;  // 002A5924 jnz 0x002A592D
    c.eax = c.ebp;  // 002A5926 mov eax, ebp
    CallAt(c, 0x0029B7F0, 0x002A592D);  // 002A5928 call 0x0029B7F0
loc_002A592D:
    W32(c.esi + 0x50u, R32(c.esi + 0x50u) & 0xFFFFFFFDu);  // 002A592D and dword ptr [esi+0x50], 0xFFFFFFFD
loc_002A5931:
    c.ebp = Pop(c);  // 002A5931 pop ebp
    c.esi = Pop(c);  // 002A5932 pop esi
    c.ebx = Pop(c);  // 002A5933 pop ebx
loc_002A5934:
    c.ecx = Pop(c);  // 002A5934 pop ecx
    return Ret(c, 0x4);  // 002A5935 ret 0x04
}

// FXCmd_Alloc (002A5A40): an effect command allocated from its pool (in: ESI)
void FXCmd_Alloc(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esi + 0x910u);  // 002A5A40 mov ecx, [esi+0x910]
    Push(c, c.ebp);  // 002A5A46 push ebp
    c.ebp = R32(c.esp + 0x8u);  // 002A5A47 mov ebp, [esp+0x08]
    Push(c, c.edi);  // 002A5A4B push edi
    c.edi = 0u;  // 002A5A4C xor edi, edi
    ua = c.ecx; ub = 0x40u;
    W32(c.esi + 0x8D20u, c.edi);  // 002A5A51 mov [esi+0x8D20], edi
    if (int32_t(ua) < int32_t(ub)) goto loc_002A5AC9;  // 002A5A57 jl 0x002A5AC9
    c.eax = 0u;  // 002A5A59 xor eax, eax
    if (int32_t(c.ecx) <= int32_t(c.edi)) goto loc_002A5AC9;  // 002A5A5D jle 0x002A5AC9
    c.ecx = c.esi + 0xAD4u;  // 002A5A5F lea ecx, [esi+0xAD4]
loc_002A5A65:
    if (R32(c.ecx) != c.edi) {  // 002A5A67 jz 0x002A5A7C
        c.edx = R32(c.esi + 0x910u);  // 002A5A69 mov edx, [esi+0x910]
        c.eax = c.eax + 1u;  // 002A5A6F inc eax
        c.ecx = c.ecx + 0x210u;  // 002A5A70 add ecx, 0x210
        if (int32_t(c.eax) < int32_t(c.edx)) goto loc_002A5A65;  // 002A5A78 jl 0x002A5A65
        goto loc_002A5AC9;  // 002A5A7A jmp 0x002A5AC9
    }
    c.ecx = R32(c.esi + 0x910u);  // 002A5A7C mov ecx, [esi+0x910]
    if (int32_t(c.ecx) <= int32_t(0x1u)) goto loc_002A5AB8;  // 002A5A85 jle 0x002A5AB8
    if (int32_t(c.eax) >= int32_t(c.ecx)) goto loc_002A5AB8;  // 002A5A89 jnl 0x002A5AB8
    c.ecx = c.ecx - 1u;  // 002A5A8B dec ecx
    c.edx = 0u;  // 002A5A8C xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) <= int32_t(c.edi)) ? 1u : 0u);  // 002A5A90 setle dl
    c.eax = uint32_t(uint32_t(c.eax) * uint32_t(0x210u));  // 002A5A93 imul eax, eax, 0x210
    c.edx = c.edx - 1u;  // 002A5A99 dec edx
    c.ecx = c.ecx & c.edx;  // 002A5A9A and ecx, edx
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x210u));  // 002A5A9C imul ecx, ecx, 0x210
    Push(c, c.ebx);  // 002A5AA2 push ebx
    c.ecx = c.ecx + c.esi * 1 + 0x920u;  // 002A5AA3 lea ecx, [ecx+esi*1+0x920]
    Push(c, c.ecx);  // 002A5AAA push ecx
    c.ebx = c.eax + c.esi * 1 + 0x920u;  // 002A5AAB lea ebx, [eax+esi*1+0x920]
    CallAt(c, 0x00024520, 0x002A5AB7);  // 002A5AB2 call 0x00024520
    c.ebx = Pop(c);  // 002A5AB7 pop ebx
loc_002A5AB8:
    c.eax = R32(c.esi + 0x910u);  // 002A5AB8 mov eax, [esi+0x910]
    if (c.eax == c.edi) goto loc_002A5AC9;  // 002A5AC0 jz 0x002A5AC9
    c.eax = c.eax - 1u;  // 002A5AC2 dec eax
    W32(c.esi + 0x910u, c.eax);  // 002A5AC3 mov [esi+0x910], eax
loc_002A5AC9:
    if (int32_t(R32(c.esi + 0x910u)) >= int32_t(0x40u)) {  // 002A5AD0 jl 0x002A5AD9
        c.eax = c.esi;  // 002A5AD2 mov eax, esi
        CallAt(c, 0x002A5940, 0x002A5AD9);  // 002A5AD4 call 0x002A5940
    }
    c.edx = R32(c.esi + 0x910u);  // 002A5AD9 mov edx, [esi+0x910]
    c.edx = uint32_t(uint32_t(c.edx) * uint32_t(0x210u));  // 002A5ADF imul edx, edx, 0x210
    c.eax = c.edx + c.esi * 1 + 0x920u;  // 002A5AE5 lea eax, [edx+esi*1+0x920]
    W32(c.eax + 0x8u, c.edi);  // 002A5AEC mov [eax+0x08], edi
    W32(c.eax + 0x4u, c.edi);  // 002A5AEF mov [eax+0x04], edi
    W32(c.eax, c.edi);  // 002A5AF2 mov [eax], edi
    W32(c.eax + 0x14u, c.edi);  // 002A5AF4 mov [eax+0x14], edi
    W32(c.eax + 0x10u, c.edi);  // 002A5AF7 mov [eax+0x10], edi
    W32(c.eax + 0xCu, c.edi);  // 002A5AFA mov [eax+0x0C], edi
    W32(c.eax + 0x1F0u, c.edi);  // 002A5AFD mov [eax+0x1F0], edi
    W32(c.eax + 0x1F8u, c.edi);  // 002A5B03 mov [eax+0x1F8], edi
    c.edx = c.edx | 0xFFFFFFFFu;  // 002A5B09 or edx, 0xFFFFFFFF
    W32(c.eax + 0x204u, c.edx);  // 002A5B0C mov [eax+0x204], edx
    W16(c.eax + 0x20Eu, uint16_t((c.edx & 0xFFFF)));  // 002A5B12 mov word ptr [eax+0x20E], dx
    W32(c.eax + 0x208u, c.edx);  // 002A5B19 mov [eax+0x208], edx
    W16(c.eax + 0x20Cu, uint16_t((c.edi & 0xFFFF)));  // 002A5B1F mov word ptr [eax+0x20C], di
    W32(c.eax + 0x200u, c.edi);  // 002A5B26 mov [eax+0x200], edi
    c.eax = R32(c.esi + 0x910u);  // 002A5B2C mov eax, [esi+0x910]
    c.ecx = c.eax;  // 002A5B32 mov ecx, eax
    c.ecx = uint32_t(uint32_t(c.ecx) * uint32_t(0x210u));  // 002A5B34 imul ecx, ecx, 0x210
    c.eax = c.eax + 1u;  // 002A5B3A inc eax
    W32(c.esi + 0x910u, c.eax);  // 002A5B3B mov [esi+0x910], eax
    c.ecx = c.ecx + c.esi * 1 + 0x920u;  // 002A5B41 lea ecx, [ecx+esi*1+0x920]
    W32(c.esi + 0x8D20u, c.ecx);  // 002A5B48 mov [esi+0x8D20], ecx
    c.eax = R32(c.ebp + 0x224u);  // 002A5B4E mov eax, [ebp+0x224]
    W32(c.ecx + 0x1F0u, c.eax);  // 002A5B54 mov [ecx+0x1F0], eax
    c.eax = R32(c.esp + 0x10u);  // 002A5B5A mov eax, [esp+0x10]
    if (c.eax != c.edx) goto loc_002A5B75;  // 002A5B60 jnz 0x002A5B75
    c.eax = R32(c.ebp + 0x220u);  // 002A5B62 mov eax, [ebp+0x220]
    if (c.eax != c.edx) goto loc_002A5B75;  // 002A5B6A jnz 0x002A5B75
    c.ecx = R32(0x95F638u);  // 002A5B6C mov ecx, [0x0095F638]
    c.eax = R32(c.ecx + 0x34u);  // 002A5B72 mov eax, [ecx+0x34]
loc_002A5B75:
    c.edx = R32(c.esi + 0x8D20u);  // 002A5B75 mov edx, [esi+0x8D20]
    W32(c.edx + 0x1F4u, c.eax);  // 002A5B7B mov [edx+0x1F4], eax
    c.eax = R32(c.esi + 0x8D20u);  // 002A5B81 mov eax, [esi+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) & 0xFBu));  // 002A5B87 and byte ptr [eax+0x20C], 0xFB
    c.eax = c.eax + 0x20Cu;  // 002A5B8E add eax, 0x20C
    c.eax = R32(c.esi + 0x8D20u);  // 002A5B93 mov eax, [esi+0x8D20]
    W32(c.eax + 0x1F8u, c.edi);  // 002A5B99 mov [eax+0x1F8], edi
    c.edi = Pop(c);  // 002A5B9F pop edi
    c.ebp = Pop(c);  // 002A5BA0 pop ebp
    return Ret(c, 0x8);  // 002A5BA1 ret 0x08
}

// FXCmd_Type9 (002A5BB0)
// an effect command of type 9 (eax, the name a script string in the argument slot): the effect started (0x2a5a40 with
// -1, the effects 0x95f5b4 in esi throughout), its flags set (bit 0 on, +0xc bit 0 off, kind 9 at +0x1b4; bit 9 on, +0xc bit 9 off), the argument kept at
// +0x128, the name 0x971908 copied into the argument slot, assigned to the effect's +0x1fc and released there, +0x208
// set to -1 and 0x298e90 called. eax as that leaves it
void FXCmd_Type9(X86Context& c) {
    Push(c, c.esi);  // 002A5BB0 push esi
    c.esi = R32(0x95F5B4u);  // 002A5BB1 mov esi, [0x0095F5B4]
    Push(c, 0xFFFFFFFFu);  // 002A5BB7 push 0xFFFFFFFF
    Push(c, c.eax);  // 002A5BB9 push eax
    CallAt(c, 0x002A5A40, 0x002A5BBF);  // 002A5BBA call 0x002A5A40
    c.eax = R32(c.esi + 0x8D20u);  // 002A5BBF mov eax, [esi+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A5BC5 or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A5BC8 and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x9u);  // 002A5BCC mov dword ptr [eax+0x1B4], 0x09
    c.eax = R32(c.esi + 0x8D20u);  // 002A5BD6 mov eax, [esi+0x8D20]
    W32(c.eax, R32(c.eax) | 0x200u);  // 002A5BDC or dword ptr [eax], 0x200
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);  // 002A5BE2 and dword ptr [eax+0x0C], 0xFFFFFDFF
    c.ecx = R32(c.esp + 0x8u);  // 002A5BE9 mov ecx, [esp+0x08]
    W32(c.eax + 0x128u, c.ecx);  // 002A5BED mov [eax+0x128], ecx
    Push(c, 0x971908u);  // 002A5BF3 push 0x971908
    c.ecx = c.esp + 0xCu;  // 002A5BF8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5E0, 0x002A5C01);  // 002A5BFC call 0x0011D5E0
    c.ecx = R32(c.esi + 0x8D20u);  // 002A5C01 mov ecx, [esi+0x8D20]
    c.edx = c.esp + 0x8u;  // 002A5C07 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002A5C0B push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A5C0C add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A5C17);  // 002A5C12 call 0x0011D600
    c.ecx = c.esp + 0x8u;  // 002A5C17 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D640, 0x002A5C20);  // 002A5C1B call 0x0011D640
    c.eax = R32(c.esi + 0x8D20u);  // 002A5C20 mov eax, [esi+0x8D20]
    W32(c.eax + 0x208u, 0xFFFFFFFFu);  // 002A5C26 mov dword ptr [eax+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A5C35);  // 002A5C30 call 0x00298E90
    c.esi = Pop(c);  // 002A5C35 pop esi
    return Ret(c);  // 002A5C36 ret
}

// FXCmd_Type8AtTag (002A5C40): an effects command of kind 8 at the entity's (eax) model tag (ecx, its index at
// +0x204) with the name, value and transform arguments; nothing without a model or tag (in: EAX, ECX)
void FXCmd_Type8AtTag(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x84u;  // 002A5C40 sub esp, 0x84
    Push(c, c.ebp);  // 002A5C46 push ebp
    c.ebp = R32(c.esp + 0x94u);  // 002A5C47 mov ebp, [esp+0x94]
    Push(c, c.esi);  // 002A5C4E push esi
    Push(c, c.edi);  // 002A5C4F push edi
    c.edi = c.eax;  // 002A5C50 mov edi, eax
    c.eax = R32(c.edi + 0x22Cu);  // 002A5C52 mov eax, [edi+0x22C]
    if (c.eax != 0) {  // 002A5C5A jz 0x002A5C6C
        c.esi = c.ecx;  // 002A5C5C mov esi, ecx
        CallAt(c, 0x0023AEA0, 0x002A5C63);  // 002A5C5E call 0x0023AEA0
        ua = c.eax; ub = 0xFFFFFFFFu;
        W32(c.esp + 0xCu, c.eax);  // 002A5C66 mov [esp+0x0C], eax
        if (ua != ub) goto loc_002A5C78;  // 002A5C6A jnz 0x002A5C78
    }
    c.edi = Pop(c);  // 002A5C6C pop edi
    c.esi = Pop(c);  // 002A5C6D pop esi
    c.eax = 0u;  // 002A5C6E xor eax, eax
    c.ebp = Pop(c);  // 002A5C70 pop ebp
    c.esp = c.esp + 0x84u;  // 002A5C71 add esp, 0x84
    return Ret(c);  // 002A5C77 ret
loc_002A5C78:
    Push(c, c.ebx);  // 002A5C78 push ebx
    c.ebx = R32(0x95F5B4u);  // 002A5C79 mov ebx, [0x0095F5B4]
    Push(c, 0xFFFFFFFFu);  // 002A5C7F push 0xFFFFFFFF
    Push(c, c.edi);  // 002A5C81 push edi
    c.esi = c.ebx;  // 002A5C82 mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A5C89);  // 002A5C84 call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5C89 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A5C8F or dword ptr [eax], 0x01
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFFFEu);  // 002A5C92 and dword ptr [eax+0x0C], 0xFFFFFFFE
    W32(c.eax + 0x1B4u, 0x8u);  // 002A5C96 mov dword ptr [eax+0x1B4], 0x08
    c.eax = R32(c.esp + 0x98u);  // 002A5CA0 mov eax, [esp+0x98]
    Push(c, 0x7Fu);  // 002A5CA7 push 0x7F
    Push(c, c.eax);  // 002A5CA9 push eax
    c.ecx = c.esp + 0x1Cu;  // 002A5CAA lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 002A5CAE push ecx
    CallAt(c, 0x001EED80, 0x002A5CB4);  // 002A5CAF call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5CB4 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Fu, uint8_t(0x0u));  // 002A5CBA mov byte ptr [esp+0x9F], 0x00
    W32(c.eax, R32(c.eax) | 0x100u);  // 002A5CC2 or dword ptr [eax], 0x100
    c.ecx = R32(c.eax + 0xCu);  // 002A5CC8 mov ecx, [eax+0x0C]
    c.edx = R32(c.esp + 0xA8u);  // 002A5CCB mov edx, [esp+0xA8]
    c.ecx = c.ecx & 0xFFFFFEFFu;  // 002A5CD2 and ecx, 0xFFFFFEFF
    W32(c.eax + 0xCu, c.ecx);  // 002A5CD8 mov [eax+0x0C], ecx
    c.edi = c.eax + 0xA8u;  // 002A5CDB lea edi, [eax+0xA8]
    c.ecx = 0x20u;  // 002A5CE1 mov ecx, 0x20
    c.esi = c.esp + 0x20u;  // 002A5CE6 lea esi, [esp+0x20]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5CEA rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5CEC mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x200u);  // 002A5CF2 or dword ptr [eax], 0x200
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);  // 002A5CF8 and dword ptr [eax+0x0C], 0xFFFFFDFF
    W32(c.eax + 0x128u, c.edx);  // 002A5CFF mov [eax+0x128], edx
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5D05 mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A5D0B or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A5D12 mov edi, [ebx+0x8D20]
    c.eax = c.eax + 0x20Cu;  // 002A5D18 add eax, 0x20C
    c.edi = c.edi + 0x1C0u;  // 002A5D1D add edi, 0x1C0
    c.ecx = 0xCu;  // 002A5D23 mov ecx, 0x0C
    c.esi = c.ebp;  // 002A5D28 mov esi, ebp
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5D2A rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5D2C mov eax, [ebx+0x8D20]
    c.edi = R32(c.eax);  // 002A5D32 mov edi, [eax]
    c.ecx = R32(c.ebp + 0x20u);  // 002A5D34 mov ecx, [ebp+0x20]
    c.edi = c.edi | 0x8u;  // 002A5D37 or edi, 0x08
    W32(c.eax, c.edi);  // 002A5D3A mov [eax], edi
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) | 0x8u);  // 002A5D3C or dword ptr [eax+0x0C], 0x08
    W32(c.eax + 0x1B8u, c.ecx);  // 002A5D40 mov [eax+0x1B8], ecx
    c.ecx = R32(c.esp + 0x1Cu);  // 002A5D46 mov ecx, [esp+0x1C]
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5D4A mov eax, [ebx+0x8D20]
    c.esp = c.esp + 0xCu;  // 002A5D50 add esp, 0x0C
    W32(c.eax + 0x204u, c.ecx);  // 002A5D53 mov [eax+0x204], ecx
    Push(c, 0x971908u);  // 002A5D59 push 0x971908
    c.ecx = c.esp + 0x14u;  // 002A5D5E lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5E0, 0x002A5D67);  // 002A5D62 call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A5D67 mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0x10u;  // 002A5D6D lea edx, [esp+0x10]
    Push(c, c.edx);  // 002A5D71 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A5D72 add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A5D7D);  // 002A5D78 call 0x0011D600
    c.ecx = c.esp + 0x10u;  // 002A5D7D lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x002A5D86);  // 002A5D81 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5D86 mov eax, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A5D8C mov esi, ebx
    W32(c.eax + 0x208u, 0xFFFFFFFFu);  // 002A5D8E mov dword ptr [eax+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A5D9D);  // 002A5D98 call 0x00298E90
    c.ebx = Pop(c);  // 002A5D9D pop ebx
    c.edi = Pop(c);  // 002A5D9E pop edi
    c.esi = Pop(c);  // 002A5D9F pop esi
    c.ebp = Pop(c);  // 002A5DA0 pop ebp
    c.esp = c.esp + 0x84u;  // 002A5DA1 add esp, 0x84
    return Ret(c);  // 002A5DA7 ret
}

// FXCmd_Type8WithName (002A5DB0): an effects command of kind 8 with its name (copied, 0x7F at most) and transform,
// unless effects are off (0x96D958)
void FXCmd_Type8WithName(X86Context& c) {
    c.eax = R32(0x96D958u);  // 002A5DB0 mov eax, [0x0096D958]
    c.esp = c.esp - 0x84u;  // 002A5DB5 sub esp, 0x84
    if (c.eax != 0) {  // 002A5DBD jz 0x002A5DC8
        c.eax = 0u;  // 002A5DBF xor eax, eax
        c.esp = c.esp + 0x84u;  // 002A5DC1 add esp, 0x84
        return Ret(c);  // 002A5DC7 ret
    }
    c.eax = R32(c.esp + 0x88u);  // 002A5DC8 mov eax, [esp+0x88]
    Push(c, c.ebx);  // 002A5DCF push ebx
    c.ebx = R32(0x95F5B4u);  // 002A5DD0 mov ebx, [0x0095F5B4]
    Push(c, c.esi);  // 002A5DD6 push esi
    Push(c, c.edi);  // 002A5DD7 push edi
    Push(c, 0xFFFFFFFFu);  // 002A5DD8 push 0xFFFFFFFF
    Push(c, c.eax);  // 002A5DDA push eax
    c.esi = c.ebx;  // 002A5DDB mov esi, ebx
    CallAt(c, 0x002A5A40, 0x002A5DE2);  // 002A5DDD call 0x002A5A40
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5DE2 mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x1u);  // 002A5DE8 or dword ptr [eax], 0x01
    c.edi = R32(c.eax + 0xCu);  // 002A5DEB mov edi, [eax+0x0C]
    c.ecx = R32(c.esp + 0x98u);  // 002A5DEE mov ecx, [esp+0x98]
    Push(c, 0x7Fu);  // 002A5DF5 push 0x7F
    Push(c, c.ecx);  // 002A5DF7 push ecx
    c.edx = c.esp + 0x18u;  // 002A5DF8 lea edx, [esp+0x18]
    c.edi = c.edi & 0xFFFFFFFEu;  // 002A5DFC and edi, 0xFFFFFFFE
    W32(c.eax + 0xCu, c.edi);  // 002A5DFF mov [eax+0x0C], edi
    Push(c, c.edx);  // 002A5E02 push edx
    W32(c.eax + 0x1B4u, 0x8u);  // 002A5E03 mov dword ptr [eax+0x1B4], 0x08
    CallAt(c, 0x001EED80, 0x002A5E12);  // 002A5E0D call 0x001EED80
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5E12 mov eax, [ebx+0x8D20]
    W8(c.esp + 0x9Bu, uint8_t(0x0u));  // 002A5E18 mov byte ptr [esp+0x9B], 0x00
    W32(c.eax, R32(c.eax) | 0x100u);  // 002A5E20 or dword ptr [eax], 0x100
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFEFFu);  // 002A5E26 and dword ptr [eax+0x0C], 0xFFFFFEFF
    c.edi = c.eax + 0xA8u;  // 002A5E2D lea edi, [eax+0xA8]
    c.ecx = 0x20u;  // 002A5E33 mov ecx, 0x20
    c.esi = c.esp + 0x1Cu;  // 002A5E38 lea esi, [esp+0x1C]
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5E3C rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5E3E mov eax, [ebx+0x8D20]
    W32(c.eax, R32(c.eax) | 0x200u);  // 002A5E44 or dword ptr [eax], 0x200
    W32(c.eax + 0xCu, R32(c.eax + 0xCu) & 0xFFFFFDFFu);  // 002A5E4A and dword ptr [eax+0x0C], 0xFFFFFDFF
    c.ecx = R32(c.esp + 0xA8u);  // 002A5E51 mov ecx, [esp+0xA8]
    c.esp = c.esp + 0xCu;  // 002A5E58 add esp, 0x0C
    W32(c.eax + 0x128u, c.ecx);  // 002A5E5B mov [eax+0x128], ecx
    Push(c, 0x971908u);  // 002A5E61 push 0x971908
    c.ecx = c.esp + 0x10u;  // 002A5E66 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5E0, 0x002A5E6F);  // 002A5E6A call 0x0011D5E0
    c.ecx = R32(c.ebx + 0x8D20u);  // 002A5E6F mov ecx, [ebx+0x8D20]
    c.edx = c.esp + 0xCu;  // 002A5E75 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 002A5E79 push edx
    c.ecx = c.ecx + 0x1FCu;  // 002A5E7A add ecx, 0x1FC
    CallAt(c, 0x0011D600, 0x002A5E85);  // 002A5E80 call 0x0011D600
    c.ecx = c.esp + 0xCu;  // 002A5E85 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x002A5E8E);  // 002A5E89 call 0x0011D640
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5E8E mov eax, [ebx+0x8D20]
    W8(c.eax + 0x20Cu, uint8_t(uint32_t(R8(c.eax + 0x20Cu)) | 0x4u));  // 002A5E94 or byte ptr [eax+0x20C], 0x04
    c.edi = R32(c.ebx + 0x8D20u);  // 002A5E9B mov edi, [ebx+0x8D20]
    c.esi = R32(c.esp + 0xA0u);  // 002A5EA1 mov esi, [esp+0xA0]
    c.eax = c.eax + 0x20Cu;  // 002A5EA8 add eax, 0x20C
    c.edi = c.edi + 0x1C0u;  // 002A5EAD add edi, 0x1C0
    c.ecx = 0xCu;  // 002A5EB3 mov ecx, 0x0C
    x86_rep_movs(c, kernel::g_base, 4);  // 002A5EB8 rep movsd
    c.eax = R32(c.ebx + 0x8D20u);  // 002A5EBA mov eax, [ebx+0x8D20]
    c.esi = c.ebx;  // 002A5EC0 mov esi, ebx
    W32(c.eax + 0x208u, 0xFFFFFFFFu);  // 002A5EC2 mov dword ptr [eax+0x208], 0xFFFFFFFF
    CallAt(c, 0x00298E90, 0x002A5ED1);  // 002A5ECC call 0x00298E90
    c.edi = Pop(c);  // 002A5ED1 pop edi
    c.esi = Pop(c);  // 002A5ED2 pop esi
    c.ebx = Pop(c);  // 002A5ED3 pop ebx
    c.esp = c.esp + 0x84u;  // 002A5ED4 add esp, 0x84
    return Ret(c);  // 002A5EDA ret
}

// Vec4Copy (002A7EE0): the four words at ecx copied to eax (in: ECX, EAX)
void Vec4Copy(X86Context& c) {
    c.edx = R32(c.ecx);  // 002A7EE0 mov edx, [ecx]
    W32(c.eax, c.edx);  // 002A7EE2 mov [eax], edx
    c.edx = R32(c.ecx + 0x4u);  // 002A7EE4 mov edx, [ecx+0x04]
    W32(c.eax + 0x4u, c.edx);  // 002A7EE7 mov [eax+0x04], edx
    c.edx = R32(c.ecx + 0x8u);  // 002A7EEA mov edx, [ecx+0x08]
    W32(c.eax + 0x8u, c.edx);  // 002A7EED mov [eax+0x08], edx
    c.ecx = R32(c.ecx + 0xCu);  // 002A7EF0 mov ecx, [ecx+0x0C]
    W32(c.eax + 0xCu, c.ecx);  // 002A7EF3 mov [eax+0x0C], ecx
    return Ret(c);  // 002A7EF6 ret
}

// Vec4Set (002A7F00): the four floats xmm0 and the three arguments stored at eax (ret 0xC) (in: EAX, XMM0)
void Vec4Set(X86Context& c) {
    W32(c.eax, c.xmm[0].u[0]);  // 002A7F00 movss [eax], xmm0
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 002A7F04 movss xmm0, dword ptr [esp+0x04]
    W32(c.eax + 0x4u, c.xmm[0].u[0]);  // 002A7F0A movss [eax+0x04], xmm0
    LoadSS(c, 0, R32(c.esp + 0x8u));  // 002A7F0F movss xmm0, dword ptr [esp+0x08]
    W32(c.eax + 0x8u, c.xmm[0].u[0]);  // 002A7F15 movss [eax+0x08], xmm0
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 002A7F1A movss xmm0, dword ptr [esp+0x0C]
    W32(c.eax + 0xCu, c.xmm[0].u[0]);  // 002A7F20 movss [eax+0x0C], xmm0
    return Ret(c, 0xC);  // 002A7F25 ret 0x0C
}

// FX_SetField30 (002A7F30): xmm0 stored at eax+0x30 (in: EAX, XMM0)
void FX_SetField30(X86Context& c) {
    W32(c.eax + 0x30u, c.xmm[0].u[0]);  // 002A7F30 movss [eax+0x30], xmm0
    return Ret(c);  // 002A7F35 ret
}

// FX_ClearField3C (002A7F60): the word at eax+0x3C cleared (in: EAX)
void FX_ClearField3C(X86Context& c) {
    W32(c.eax + 0x3Cu, 0x0u);  // 002A7F60 mov dword ptr [eax+0x3C], 0x00
    return Ret(c);  // 002A7F67 ret
}

// FX_EmptyUnused_2A7FB0 (002A7FB0)
void FX_EmptyUnused_2A7FB0(X86Context& c) {
    return Ret(c);  // 002A7FB0 ret
}

// FX_EmptyUnused_2A7FE0 (002A7FE0)
void FX_EmptyUnused_2A7FE0(X86Context& c) {
    return Ret(c);  // 002A7FE0 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00238540) { decomp::exact::FX_FreeEffect(ctx); }
DECOMP_FUNC(0023B5C0) { decomp::exact::FX_KillEffectsOnEntity(ctx); }
DECOMP_FUNC(0023B7B0) { decomp::exact::FX_FreeEffectList(ctx); }
DECOMP_FUNC(00241200) { decomp::exact::FX_PlayEffectAt(ctx); }
DECOMP_FUNC(000146A0) { decomp::exact::ShakeRumbleDesc_Init(ctx); }
DECOMP_FUNC(00014710) { decomp::exact::ShakeRumbleDesc_Destroy(ctx); }
DECOMP_FUNC(00023640) { decomp::exact::FXTriggerTable_Find(ctx); }
DECOMP_FUNC(000240B0) { decomp::exact::FxSystem_Prewarm(ctx); }
DECOMP_FUNC(00024110) { decomp::exact::ShakeRumbleRecord_Init(ctx); }
DECOMP_FUNC(000241D0) { decomp::exact::FxComponent_GetEntity(ctx); }
DECOMP_FUNC(00024320) { decomp::exact::FxSoundComponent_DeletingDtor(ctx); }
DECOMP_FUNC(00024350) { decomp::exact::FxParticleComponent_DeletingDtor(ctx); }
DECOMP_FUNC(000243A0) { decomp::exact::FxShakeRumbleComponent_DeletingDtor(ctx); }
DECOMP_FUNC(000244C0) { decomp::exact::DObjHandle_Resolve(ctx); }
DECOMP_FUNC(0009B770) { decomp::exact::apsMemoryPool_Free(ctx); }
DECOMP_FUNC(0009B9C0) { decomp::exact::FxRandom_Reset(ctx); }
DECOMP_FUNC(0009B9D0) { decomp::exact::apsMemoryPool_Init(ctx); }
DECOMP_FUNC(0009BA90) { decomp::exact::apsMemoryPool_Alloc(ctx); }
DECOMP_FUNC(0009BBA0) { decomp::exact::apsPoolSet_Alloc(ctx); }
DECOMP_FUNC(0009BE80) { decomp::exact::apsAlloc(ctx); }
DECOMP_FUNC(0009BEC0) { decomp::exact::FxRandom_Restore(ctx); }
DECOMP_FUNC(0009C050) { decomp::exact::apsAddPool(ctx); }
DECOMP_FUNC(00234B20) { decomp::exact::FX_GetStats(ctx); }
DECOMP_FUNC(00234BB0) { decomp::exact::FX_EmptyUnused_234BB0(ctx); }
DECOMP_FUNC(002462B0) { decomp::exact::FX_GetEntityTagOrigin(ctx); }
DECOMP_FUNC(00247150) { decomp::exact::FX_NewTagOrigin(ctx); }
DECOMP_FUNC(00247190) { decomp::exact::FX_PlayBoltedEffect(ctx); }
DECOMP_FUNC(00247B30) { decomp::exact::FX_FadeByDistance(ctx); }
DECOMP_FUNC(00247BB0) { decomp::exact::FX_EmptyUnused_247BB0(ctx); }
DECOMP_FUNC(002966A0) { decomp::exact::Pack_RelocateIntoSlot(ctx); }
DECOMP_FUNC(002966C0) { decomp::exact::Res_Destruct_2966C0(ctx); }
DECOMP_FUNC(002966D0) { decomp::exact::Res_Construct_2966D0(ctx); }
DECOMP_FUNC(00296710) { decomp::exact::HeapRes_Destruct(ctx); }
DECOMP_FUNC(00296730) { decomp::exact::HeapRes_Construct(ctx); }
DECOMP_FUNC(002968E0) { decomp::exact::MemHook_FreeIndirect(ctx); }
DECOMP_FUNC(00296930) { decomp::exact::Object837624_InitEax(ctx); }
DECOMP_FUNC(00296940) { decomp::exact::FxParticleComponent_SetValue(ctx); }
DECOMP_FUNC(00296960) { decomp::exact::FxComponent_Destruct(ctx); }
DECOMP_FUNC(002969A0) { decomp::exact::FX_RandomInOctaves(ctx); }
DECOMP_FUNC(00296A10) { decomp::exact::PostIncrement(ctx); }
DECOMP_FUNC(002A3730) { decomp::exact::Shake_Construct(ctx); }
DECOMP_FUNC(002A4660) { decomp::exact::FX_InitEmitter(ctx); }
DECOMP_FUNC(002A4B50) { decomp::exact::FxParticleComponent_Init(ctx); }
DECOMP_FUNC(002A5810) { decomp::exact::FX_SpawnQueuedEffect(ctx); }
DECOMP_FUNC(002A5A40) { decomp::exact::FXCmd_Alloc(ctx); }
DECOMP_FUNC(002A5BB0) { decomp::exact::FXCmd_Type9(ctx); }
DECOMP_FUNC(002A5C40) { decomp::exact::FXCmd_Type8AtTag(ctx); }
DECOMP_FUNC(002A5DB0) { decomp::exact::FXCmd_Type8WithName(ctx); }
DECOMP_FUNC(002A7EE0) { decomp::exact::Vec4Copy(ctx); }
DECOMP_FUNC(002A7F00) { decomp::exact::Vec4Set(ctx); }
DECOMP_FUNC(002A7F30) { decomp::exact::FX_SetField30(ctx); }
DECOMP_FUNC(002A7F60) { decomp::exact::FX_ClearField3C(ctx); }
DECOMP_FUNC(002A7FB0) { decomp::exact::FX_EmptyUnused_2A7FB0(ctx); }
DECOMP_FUNC(002A7FE0) { decomp::exact::FX_EmptyUnused_2A7FE0(ctx); }
