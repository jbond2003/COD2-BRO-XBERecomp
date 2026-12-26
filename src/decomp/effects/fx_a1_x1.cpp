// effects/fx: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// FX_PruneComponents (00296C90)
// a component list (esi: count +0, from +4) pruned: each component that says it is done (its table's +0x20) and
// is not kept (flag 1 of +0x10) deleted (its table's +0, flags 1) and replaced by the last one; eax the count
void FX_PruneComponents(X86Context& c) {
    c.eax = R32(c.esi);  // 00296C90 mov eax, [esi]
    Push(c, c.ebp);  // 00296C92 push ebp
    c.ebp = 0u;  // 00296C93 xor ebp, ebp
    if (int32_t(c.eax) == 0) goto loc_00296CDC;  // 00296C97 jbe 0x00296CDC
    Push(c, c.edi);  // 00296C99 push edi
    c.edi = c.esi + 0x4u;  // 00296C9A lea edi, [esi+0x04]
    // 00296C9D lea ecx, [ecx] (filler)
loc_00296CA0:
    c.ecx = R32(c.edi);  // 00296CA0 mov ecx, [edi]
    c.eax = R32(c.ecx);  // 00296CA2 mov eax, [ecx]
    CallAt(c, R32(c.eax + 0x20u), 0x00296CA7);  // 00296CA4 call [eax+0x20]
    if ((c.eax & 0xFF) == 0) goto loc_00296CD1;  // 00296CA9 jz 0x00296CD1
    c.ecx = R32(c.edi);  // 00296CAB mov ecx, [edi]
    if ((uint32_t(R8(c.ecx + 0x10u)) & 0x1u) != 0) goto loc_00296CD1;  // 00296CB1 jnz 0x00296CD1
    if (c.ecx != 0) {  // 00296CB5 jz 0x00296CBD
        c.edx = R32(c.ecx);  // 00296CB7 mov edx, [ecx]
        Push(c, 0x1u);  // 00296CB9 push 0x01
        CallAt(c, R32(c.edx), 0x00296CBD);  // 00296CBB call [edx]
    }
    c.eax = R32(c.esi);  // 00296CBD mov eax, [esi]
    c.ecx = R32(c.esi + c.eax * 4);  // 00296CBF mov ecx, [esi+eax*4]
    W32(c.edi, c.ecx);  // 00296CC2 mov [edi], ecx
    c.eax = R32(c.esi);  // 00296CC4 mov eax, [esi]
    if (c.eax != 0) {  // 00296CC8 jz 0x00296CCD
        c.eax = c.eax - 1u;  // 00296CCA dec eax
        W32(c.esi, c.eax);  // 00296CCB mov [esi], eax
    }
    c.ebp = c.ebp - 1u;  // 00296CCD dec ebp
    c.edi = c.edi - 0x4u;  // 00296CCE sub edi, 0x04
loc_00296CD1:
    c.eax = R32(c.esi);  // 00296CD1 mov eax, [esi]
    c.ebp = c.ebp + 1u;  // 00296CD3 inc ebp
    c.edi = c.edi + 0x4u;  // 00296CD4 add edi, 0x04
    if (c.ebp < c.eax) goto loc_00296CA0;  // 00296CD9 jb 0x00296CA0
    c.edi = Pop(c);  // 00296CDB pop edi
loc_00296CDC:
    c.ebp = Pop(c);  // 00296CDC pop ebp
    return Ret(c);  // 00296CDD ret
}

// FX_IsEffectActive (00299150)
// whether an effect with serial `id` is in a list (esi: count, then the effects) and still playing (its +0 set or
// flag 2 of +0x50); the answer in al, eax's other bits as the game leaves them
void FX_IsEffectActive(X86Context& c) {
    c.ecx = R32(c.esi);  // 00299150 mov ecx, [esi]
    Push(c, c.ebx);  // 00299152 push ebx
    c.eax = 0u;  // 00299153 xor eax, eax
    if (int32_t(c.ecx) == 0) goto loc_0029916F;  // 00299157 jbe 0x0029916F
    c.edx = c.esi + 0x4u;  // 00299159 lea edx, [esi+0x04]
    // 0029915C lea esp, [esp] (filler)
loc_00299160:
    c.ebx = R32(c.edx);  // 00299160 mov ebx, [edx]
    if (R32(c.ebx + 0x4Cu) == c.edi) goto loc_00299173;  // 00299165 jz 0x00299173
    c.eax = c.eax + 1u;  // 00299167 inc eax
    c.edx = c.edx + 0x4u;  // 00299168 add edx, 0x04
    if (c.eax < c.ecx) goto loc_00299160;  // 0029916D jb 0x00299160
loc_0029916F:
    SetLow8(c.eax, 0u);  // 0029916F xor al, al
    c.ebx = Pop(c);  // 00299171 pop ebx
    return Ret(c);  // 00299172 ret
loc_00299173:
    c.eax = R32(c.esi + c.eax * 4 + 0x4u);  // 00299173 mov eax, [esi+eax*4+0x04]
    c.ecx = R32(c.eax + 0x50u);  // 00299177 mov ecx, [eax+0x50]
    c.ecx = c.ecx >> 1u;  // 0029917A shr ecx, 0x01
    if (((c.ecx & 0xFF) & 0x1u) == 0) {  // 0029917F jnz 0x00299186
        if (R32(c.eax) == 0x0u) goto loc_0029916F;  // 00299184 jz 0x0029916F
    }
    SetLow8(c.eax, 0x1u);  // 00299186 mov al, 0x01
    c.ebx = Pop(c);  // 00299188 pop ebx
    return Ret(c);  // 00299189 ret
}

// FxShakeRumbleComponent_Stop (0029AE90)
// a shake/rumble component (ecx) stopped: its shake (+0x60) ended (0x298ca0, eax 0x95f5c4) and its rumble (+0x64)
// let go; eax the rumble
void FxShakeRumbleComponent_Stop(X86Context& c) {
    Push(c, c.esi);  // 0029AE90 push esi
    c.esi = c.ecx;  // 0029AE91 mov esi, ecx
    c.eax = R32(c.esi + 0x60u);  // 0029AE93 mov eax, [esi+0x60]
    if (c.eax != 0) {  // 0029AE98 jz 0x0029AEAC
        Push(c, c.eax);  // 0029AE9A push eax
        c.eax = R32(0x95F5C4u);  // 0029AE9B mov eax, [0x0095F5C4]
        CallAt(c, 0x00298CA0, 0x0029AEA5);  // 0029AEA0 call 0x00298CA0
        W32(c.esi + 0x60u, 0x0u);  // 0029AEA5 mov dword ptr [esi+0x60], 0x00
    }
    c.eax = R32(c.esi + 0x64u);  // 0029AEAC mov eax, [esi+0x64]
    if (c.eax != 0) {  // 0029AEB1 jz 0x0029AEC1
        W32(c.eax + 0x3Cu, 0x0u);  // 0029AEB3 mov dword ptr [eax+0x3C], 0x00
        W32(c.esi + 0x64u, 0x0u);  // 0029AEBA mov dword ptr [esi+0x64], 0x00
    }
    c.esi = Pop(c);  // 0029AEC1 pop esi
    return Ret(c);  // 0029AEC2 ret
}

// FxComponent_OwnerGone (0029B0B0)
// whether a component's (ecx) owner entity is gone: its handle (+0xc) no longer naming a live entity of the table
// 0x97a968, and the component not kept (bit 0 of +0x10); the answer in al, eax's other bits the handle's slot
void FxComponent_OwnerGone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0xCu);  // 0029B0B0 mov edx, [ecx+0x0C]
    c.eax = c.edx;  // 0029B0B3 mov eax, edx
    c.eax = c.eax & 0xFFFu;  // 0029B0B5 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0029B0DC;  // 0029B0BF jnl 0x0029B0DC
    Push(c, c.esi);  // 0029B0C1 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 0029B0C2 mov esi, [eax*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 0029B0C9 shr edx, 0x0C
    ua = c.edx; ub = c.esi;
    c.esi = Pop(c);  // 0029B0CE pop esi
    if (ua != ub) goto loc_0029B0DC;  // 0029B0CF jnz 0x0029B0DC
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 0029B0D1 mov edx, [eax*8+0x97A968]
    if (c.edx != 0) goto loc_0029B0E5;  // 0029B0DA jnz 0x0029B0E5
loc_0029B0DC:
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0x10u)));  // 0029B0DC mov dl, byte ptr [ecx+0x10]
    SetLow8(c.eax, 0x1u);  // 0029B0DF mov al, 0x01
    if (((c.eax & 0xFF) & (c.edx & 0xFF)) == 0) goto loc_0029B0E7;  // 0029B0E3 jz 0x0029B0E7
loc_0029B0E5:
    SetLow8(c.eax, 0u);  // 0029B0E5 xor al, al
loc_0029B0E7:
    return Ret(c);  // 0029B0E7 ret
}

// FX_FreeAllEffects (0029B860)
// every effect in a list (esi: count +0, from +4) freed (0x296d10, then the small heap 0x95f5bc), every recycled
// component (+0x808, count +0x804) deleted, then all effects cleared (0x23b6d0)
void FX_FreeAllEffects(X86Context& c) {
    if (R32(c.esi) <= 0x0u) goto loc_0029B896;  // 0029B863 jbe 0x0029B896
    Push(c, c.edi);  // 0029B865 push edi
loc_0029B866:
    c.edi = R32(c.esi + 0x4u);  // 0029B866 mov edi, [esi+0x04]
    if (c.edi != 0) {  // 0029B86B jz 0x0029B87F
        Push(c, c.edi);  // 0029B86D push edi
        CallAt(c, 0x00296D10, 0x0029B873);  // 0029B86E call 0x00296D10
        c.ecx = R32(0x95F5BCu);  // 0029B873 mov ecx, [0x0095F5BC]
        Push(c, c.edi);  // 0029B879 push edi
        CallAt(c, 0x00044910, 0x0029B87F);  // 0029B87A call 0x00044910
    }
    c.eax = R32(c.esi);  // 0029B87F mov eax, [esi]
    c.ecx = R32(c.esi + c.eax * 4);  // 0029B881 mov ecx, [esi+eax*4]
    W32(c.esi + 0x4u, c.ecx);  // 0029B884 mov [esi+0x04], ecx
    c.eax = R32(c.esi);  // 0029B887 mov eax, [esi]
    if (c.eax != 0) {  // 0029B88B jz 0x0029B890
        c.eax = c.eax - 1u;  // 0029B88D dec eax
        W32(c.esi, c.eax);  // 0029B88E mov [esi], eax
    }
    if (R32(c.esi) > 0x0u) goto loc_0029B866;  // 0029B893 jnbe 0x0029B866
    c.edi = Pop(c);  // 0029B895 pop edi
loc_0029B896:
    c.eax = R32(c.esi + 0x804u);  // 0029B896 mov eax, [esi+0x804]
    if (int32_t(c.eax) == 0) goto loc_0029B8DE;  // 0029B89E jbe 0x0029B8DE
loc_0029B8A0:
    c.ecx = R32(c.esi + 0x808u);  // 0029B8A0 mov ecx, [esi+0x808]
    if (c.ecx != 0) {  // 0029B8A8 jz 0x0029B8B0
        c.edx = R32(c.ecx);  // 0029B8AA mov edx, [ecx]
        Push(c, 0x1u);  // 0029B8AC push 0x01
        CallAt(c, R32(c.edx), 0x0029B8B0);  // 0029B8AE call [edx]
    }
    c.eax = R32(c.esi + 0x804u);  // 0029B8B0 mov eax, [esi+0x804]
    c.ecx = R32(c.esi + c.eax * 4 + 0x804u);  // 0029B8B6 mov ecx, [esi+eax*4+0x804]
    W32(c.esi + 0x808u, c.ecx);  // 0029B8BD mov [esi+0x808], ecx
    c.eax = R32(c.esi + 0x804u);  // 0029B8C3 mov eax, [esi+0x804]
    if (c.eax != 0) {  // 0029B8CB jz 0x0029B8D4
        c.eax = c.eax - 1u;  // 0029B8CD dec eax
        W32(c.esi + 0x804u, c.eax);  // 0029B8CE mov [esi+0x804], eax
    }
    c.eax = R32(c.esi + 0x804u);  // 0029B8D4 mov eax, [esi+0x804]
    if (int32_t(c.eax) != 0) goto loc_0029B8A0;  // 0029B8DC jnbe 0x0029B8A0
loc_0029B8DE:
    return Jump(c, 0x0023B6D0);  // 0029B8DE jmp 0x0023B6D0
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00296C90) { decomp::exact::FX_PruneComponents(ctx); }
DECOMP_FUNC(00299150) { decomp::exact::FX_IsEffectActive(ctx); }
DECOMP_FUNC(0029AE90) { decomp::exact::FxShakeRumbleComponent_Stop(ctx); }
DECOMP_FUNC(0029B0B0) { decomp::exact::FxComponent_OwnerGone(ctx); }
DECOMP_FUNC(0029B860) { decomp::exact::FX_FreeAllEffects(ctx); }
