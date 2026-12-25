// client / cl, agent 1 round 95: an edit field's key
// Drafted by tools/decomp/draft.py from the game's listing (each line keeps the instruction it comes
// from): the same registers, pushes, frames and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Field_KeyDown (002C78D0): (eax the field, the key on the stack) an edit field's key: delete, left and right by letters or words, home and end, and the scroll kept with the cursor
void Field_KeyDown(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebx);  // 002C78D0 push ebx
    Push(c, c.ebp);  // 002C78D1 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 002C78D2 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 002C78D6 push esi
    c.esi = c.eax;  // 002C78D7 mov esi, eax
    c.eax = c.esi + 0x1Cu;  // 002C78D9 lea eax, [esi+0x1C]
    Push(c, c.edi);  // 002C78DC push edi
    c.edx = c.eax + 0x1u;  // 002C78DD lea edx, [eax+0x01]
loc_002C78E0:
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 002C78E0 mov cl, byte ptr [eax]
    c.eax = c.eax + 1u;  // 002C78E2 inc eax
    if ((c.ecx & 0xFF) != 0) goto loc_002C78E0;  // 002C78E5 jnz 0x002C78E0
    c.eax = c.eax - c.edx;  // 002C78E7 sub eax, edx
    ua = c.ebp; ub = 0xA1u;
    c.edi = c.eax;  // 002C78EF mov edi, eax
    SetLow8(c.ebx, 0x3u);  // 002C78F1 mov bl, 0x03
    if (ua != ub) {  // 002C78F3 jz 0x002C78FD
        if (c.ebp != 0xC0u) goto loc_002C7909;  // 002C78FB jnz 0x002C7909
    }
    if ((uint32_t(R8(0x934758u)) & (c.ebx & 0xFF)) != 0) goto loc_002C7A7B;  // 002C7903 jnz 0x002C7A7B
loc_002C7909:
    if (c.ebp == 0xA2u) {  // 002C790F jnz 0x002C793A
        c.eax = R32(c.esi);  // 002C7911 mov eax, [esi]
        if (int32_t(c.eax) >= int32_t(c.edi)) goto loc_002C7A7B;  // 002C7915 jnl 0x002C7A7B
        c.edi = c.edi - c.eax;  // 002C791B sub edi, eax
        Push(c, c.edi);  // 002C791D push edi
        c.ecx = c.eax + c.esi * 1 + 0x1Du;  // 002C791E lea ecx, [eax+esi*1+0x1D]
        Push(c, c.ecx);  // 002C7922 push ecx
        c.edx = c.eax + c.esi * 1 + 0x1Cu;  // 002C7923 lea edx, [eax+esi*1+0x1C]
        Push(c, c.edx);  // 002C7927 push edx
        CallAt(c, 0x001EF0C0, 0x002C792D);  // 002C7928 call 0x001EF0C0
        c.esp = c.esp + 0xCu;  // 002C792D add esp, 0x0C
        CallAt(c, 0x002C1E00, 0x002C7935);  // 002C7930 call 0x002C1E00
        c.edi = Pop(c);  // 002C7935 pop edi
        c.esi = Pop(c);  // 002C7936 pop esi
        c.ebp = Pop(c);  // 002C7937 pop ebp
        c.ebx = Pop(c);  // 002C7938 pop ebx
        return Ret(c);  // 002C7939 ret
    }
    if (c.ebp != 0x9Du) goto loc_002C79B4;  // 002C7940 jnz 0x002C79B4
    c.eax = R32(c.esi);  // 002C7942 mov eax, [esi]
    if (int32_t(c.eax) < int32_t(c.edi)) {  // 002C7946 jnl 0x002C794B
        c.eax = c.eax + 1u;  // 002C7948 inc eax
        W32(c.esi, c.eax);  // 002C7949 mov [esi], eax
    }
    if ((uint32_t(R8(0x934750u)) & (c.ebx & 0xFF)) == 0) goto loc_002C7A7B;  // 002C7951 jz 0x002C7A7B
    if (int32_t(R32(c.esi)) >= int32_t(c.edi)) goto loc_002C7A7B;  // 002C7959 jnl 0x002C7A7B
loc_002C7960:
    c.eax = R32(c.esi);  // 002C7960 mov eax, [esi]
    c.ecx = uint32_t(int32_t(int8_t(uint32_t(R8(c.eax + c.esi * 1 + 0x1Cu)))));  // 002C7962 movsx ecx, byte ptr [eax+esi*1+0x1C]
    Push(c, c.ecx);  // 002C7967 push ecx
    CallAt(c, 0x001EEFC9, 0x002C796D);  // 002C7968 call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002C796D add esp, 0x04
    if (c.eax != 0) {  // 002C7972 jz 0x002C797F
        c.ecx = R32(c.esi);  // 002C7974 mov ecx, [esi]
        c.ecx = c.ecx + 1u;  // 002C7976 inc ecx
        c.eax = c.ecx;  // 002C7977 mov eax, ecx
        ua = c.eax; ub = c.edi;
        W32(c.esi, c.ecx);  // 002C797B mov [esi], ecx
        if (int32_t(ua) < int32_t(ub)) goto loc_002C7960;  // 002C797D jl 0x002C7960
    }
    if (int32_t(R32(c.esi)) >= int32_t(c.edi)) goto loc_002C7A7B;  // 002C7981 jnl 0x002C7A7B
loc_002C7987:
    c.edx = R32(c.esi);  // 002C7987 mov edx, [esi]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edx + c.esi * 1 + 0x1Cu)))));  // 002C7989 movsx eax, byte ptr [edx+esi*1+0x1C]
    Push(c, c.eax);  // 002C798E push eax
    CallAt(c, 0x001EEFC9, 0x002C7994);  // 002C798F call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002C7994 add esp, 0x04
    if (c.eax != 0) goto loc_002C7A7B;  // 002C7999 jnz 0x002C7A7B
    c.ecx = R32(c.esi);  // 002C799F mov ecx, [esi]
    c.ecx = c.ecx + 1u;  // 002C79A1 inc ecx
    c.eax = c.ecx;  // 002C79A2 mov eax, ecx
    ua = c.eax; ub = c.edi;
    W32(c.esi, c.ecx);  // 002C79A6 mov [esi], ecx
    if (int32_t(ua) < int32_t(ub)) goto loc_002C7987;  // 002C79A8 jl 0x002C7987
    CallAt(c, 0x002C1E00, 0x002C79AF);  // 002C79AA call 0x002C1E00
    c.edi = Pop(c);  // 002C79AF pop edi
    c.esi = Pop(c);  // 002C79B0 pop esi
    c.ebp = Pop(c);  // 002C79B1 pop ebp
    c.ebx = Pop(c);  // 002C79B2 pop ebx
    return Ret(c);  // 002C79B3 ret
loc_002C79B4:
    if (c.ebp != 0x9Cu) goto loc_002C7A09;  // 002C79BA jnz 0x002C7A09
    c.eax = R32(c.esi);  // 002C79BC mov eax, [esi]
    if (int32_t(c.eax) > 0) {  // 002C79C0 jle 0x002C79C5
        c.eax = c.eax - 1u;  // 002C79C2 dec eax
        W32(c.esi, c.eax);  // 002C79C3 mov [esi], eax
    }
    if ((uint32_t(R8(0x934750u)) & (c.ebx & 0xFF)) == 0) goto loc_002C79F1;  // 002C79CB jz 0x002C79F1
    if (int32_t(R32(c.esi)) <= int32_t(0x0u)) goto loc_002C79F1;  // 002C79D0 jle 0x002C79F1
loc_002C79D2:
    c.ecx = R32(c.esi);  // 002C79D2 mov ecx, [esi]
    c.edx = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x1Bu)))));  // 002C79D4 movsx edx, byte ptr [ecx+esi*1+0x1B]
    Push(c, c.edx);  // 002C79D9 push edx
    CallAt(c, 0x001EEFC9, 0x002C79DF);  // 002C79DA call 0x001EEFC9
    c.esp = c.esp + 0x4u;  // 002C79DF add esp, 0x04
    if (c.eax == 0) goto loc_002C79F1;  // 002C79E4 jz 0x002C79F1
    c.ecx = R32(c.esi);  // 002C79E6 mov ecx, [esi]
    c.ecx = c.ecx - 1u;  // 002C79E8 dec ecx
    c.eax = c.ecx;  // 002C79E9 mov eax, ecx
    ua = c.eax;
    W32(c.esi, c.ecx);  // 002C79ED mov [esi], ecx
    if (int32_t(ua) > 0) goto loc_002C79D2;  // 002C79EF jnle 0x002C79D2
loc_002C79F1:
    c.eax = R32(c.esi);  // 002C79F1 mov eax, [esi]
    if (int32_t(c.eax) >= int32_t(R32(c.esi + 0x4u))) goto loc_002C7A7B;  // 002C79F6 jnl 0x002C7A7B
    W32(c.esi + 0x4u, c.eax);  // 002C79FC mov [esi+0x04], eax
    CallAt(c, 0x002C1E00, 0x002C7A04);  // 002C79FF call 0x002C1E00
    c.edi = Pop(c);  // 002C7A04 pop edi
    c.esi = Pop(c);  // 002C7A05 pop esi
    c.ebp = Pop(c);  // 002C7A06 pop ebp
    c.ebx = Pop(c);  // 002C7A07 pop ebx
    return Ret(c);  // 002C7A08 ret
loc_002C7A09:
    if (c.ebp == 0xA5u) goto loc_002C7A75;  // 002C7A0F jz 0x002C7A75
    Push(c, c.ebp);  // 002C7A11 push ebp
    CallAt(c, 0x001EED48, 0x002C7A17);  // 002C7A12 call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002C7A17 add esp, 0x04
    if (c.eax == 0x61u) {  // 002C7A1D jnz 0x002C7A27
        if ((uint32_t(R8(0x934750u)) & (c.ebx & 0xFF)) != 0) goto loc_002C7A75;  // 002C7A25 jnz 0x002C7A75
    }
    if (c.ebp == 0xA6u) goto loc_002C7A69;  // 002C7A2D jz 0x002C7A69
    Push(c, c.ebp);  // 002C7A2F push ebp
    CallAt(c, 0x001EED48, 0x002C7A35);  // 002C7A30 call 0x001EED48
    c.esp = c.esp + 0x4u;  // 002C7A35 add esp, 0x04
    if (c.eax == 0x65u) {  // 002C7A3B jnz 0x002C7A45
        if ((uint32_t(R8(0x934750u)) & (c.ebx & 0xFF)) != 0) goto loc_002C7A69;  // 002C7A43 jnz 0x002C7A69
    }
    if (c.ebp != 0xA1u) goto loc_002C7A7B;  // 002C7A4B jnz 0x002C7A7B
    c.ecx = R32(0x92858Cu);  // 002C7A4D mov ecx, [0x0092858C]
    c.eax = 0u;  // 002C7A53 xor eax, eax
    SetLow8(c.eax, (c.ecx == 0) ? 1u : 0u);  // 002C7A57 setz al
    W32(0x92858Cu, c.eax);  // 002C7A5A mov [0x0092858C], eax
    CallAt(c, 0x002C1E00, 0x002C7A64);  // 002C7A5F call 0x002C1E00
    c.edi = Pop(c);  // 002C7A64 pop edi
    c.esi = Pop(c);  // 002C7A65 pop esi
    c.ebp = Pop(c);  // 002C7A66 pop ebp
    c.ebx = Pop(c);  // 002C7A67 pop ebx
    return Ret(c);  // 002C7A68 ret
loc_002C7A69:
    W32(c.esi, c.edi);  // 002C7A69 mov [esi], edi
    CallAt(c, 0x002C1E00, 0x002C7A70);  // 002C7A6B call 0x002C1E00
    c.edi = Pop(c);  // 002C7A70 pop edi
    c.esi = Pop(c);  // 002C7A71 pop esi
    c.ebp = Pop(c);  // 002C7A72 pop ebp
    c.ebx = Pop(c);  // 002C7A73 pop ebx
    return Ret(c);  // 002C7A74 ret
loc_002C7A75:
    W32(c.esi, 0x0u);  // 002C7A75 mov dword ptr [esi], 0x00
loc_002C7A7B:
    CallAt(c, 0x002C1E00, 0x002C7A80);  // 002C7A7B call 0x002C1E00
    c.edi = Pop(c);  // 002C7A80 pop edi
    c.esi = Pop(c);  // 002C7A81 pop esi
    c.ebp = Pop(c);  // 002C7A82 pop ebp
    c.ebx = Pop(c);  // 002C7A83 pop ebx
    return Ret(c);  // 002C7A84 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(002C78D0) { decomp::Field_KeyDown(ctx); }
