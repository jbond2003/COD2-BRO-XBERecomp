// qcommon / stream, agent 1 round 18: the zone managers' deleting destructors and small methods, drafted by tools/decomp/draft.py and reviewed line by line against the
// game's listing (each line keeps the instruction it comes from): the same registers, pushes and return addresses
// as the game. Named from their vtables, callees and data.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// ZoneManager_ClearBusyA (00025540): (ecx the manager; three arguments, ret 0xC) while it is busy (+0xA) or loading (+8): busy cleared and the second argument set to 2 before the shared tail (0x67390); 1 either way
void ZoneManager_ClearBusyA(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 00025540 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025556;  // 00025545 jnz 0x00025556
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 00025547 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025556;  // 0002554C jnz 0x00025556
    c.eax = 0x1u;  // 0002554E mov eax, 0x01
    return Ret(c, 0xC);  // 00025553 ret 0x0C
loc_00025556:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025556 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002555A mov dword ptr [esp+0x08], 0x02
    goto loc_00067390;  // 00025562 jmp 0x00067390
loc_00067390:
    c.eax = 0x1u;  // 00067390 mov eax, 0x01
    return Ret(c, 0xC);  // 00067395 ret 0x0C
}

// ZoneManager_ClearBusyB (00025670): (ecx the manager; three arguments, ret 0xC) while it is busy (+0xA) or loading (+8): busy cleared and the second argument set to 2 before the shared tail (0x8D940); 1 either way
void ZoneManager_ClearBusyB(X86Context& c) {
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xAu)));  // 00025670 mov al, byte ptr [ecx+0x0A]
    if ((c.eax & 0xFF) != 0) goto loc_00025686;  // 00025675 jnz 0x00025686
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8u)));  // 00025677 mov al, byte ptr [ecx+0x08]
    if ((c.eax & 0xFF) != 0) goto loc_00025686;  // 0002567C jnz 0x00025686
    c.eax = 0x1u;  // 0002567E mov eax, 0x01
    return Ret(c, 0xC);  // 00025683 ret 0x0C
loc_00025686:
    W8(c.ecx + 0xAu, uint8_t(0x0u));  // 00025686 mov byte ptr [ecx+0x0A], 0x00
    W32(c.esp + 0x8u, 0x2u);  // 0002568A mov dword ptr [esp+0x08], 0x02
    goto loc_0008D940;  // 00025692 jmp 0x0008D940
loc_0008D940:
    c.eax = 0x1u;  // 0008D940 mov eax, 0x01
    return Ret(c, 0xC);  // 0008D945 ret 0x0C
}

// nglTextureManager_GetClassName (00025740): eax 0x838314 (the class record)
void nglTextureManager_GetClassName(X86Context& c) {
    c.eax = 0x838314u;  // 00025740 mov eax, 0x838314
    return Ret(c);  // 00025745 ret
}

// ZoneManager_DeletingDtor838294 (000258B0): (ecx the manager; flags, ret 4) the vtable set to 0x838294 and, with bit 0 of flags, the manager freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtor838294(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 000258B5 push esi
    c.esi = c.ecx;  // 000258B6 mov esi, ecx
    W32(c.esi, 0x838294u);  // 000258B8 mov dword ptr [esi], 0x838294
    if ((ua & ub) != 0) {  // 000258BE jz 0x000258C9
        Push(c, c.esi);  // 000258C0 push esi
        CallAt(c, 0x000939B0, 0x000258C6);  // 000258C1 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000258C6 add esp, 0x04
    }
    c.eax = c.esi;  // 000258C9 mov eax, esi
    c.esi = Pop(c);  // 000258CB pop esi
    return Ret(c, 0x4);  // 000258CC ret 0x04
}

// ZoneManager_DeletingDtor8381CC (00025910): (ecx the manager; flags, ret 4) the vtable set to 0x8381CC and, with bit 0 of flags, freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtor8381CC(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00025915 push esi
    c.esi = c.ecx;  // 00025916 mov esi, ecx
    W32(c.esi, 0x8381CCu);  // 00025918 mov dword ptr [esi], 0x8381CC
    if ((ua & ub) != 0) {  // 0002591E jz 0x00025929
        Push(c, c.esi);  // 00025920 push esi
        CallAt(c, 0x000939B0, 0x00025926);  // 00025921 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025926 add esp, 0x04
    }
    c.eax = c.esi;  // 00025929 mov eax, esi
    c.esi = Pop(c);  // 0002592B pop esi
    return Ret(c, 0x4);  // 0002592C ret 0x04
}

// ZoneManager_DeletingDtor838270 (00025970): (ecx the manager; flags, ret 4) the vtable set to 0x838270 and, with bit 0 of flags, freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtor838270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00025975 push esi
    c.esi = c.ecx;  // 00025976 mov esi, ecx
    W32(c.esi, 0x838270u);  // 00025978 mov dword ptr [esi], 0x838270
    if ((ua & ub) != 0) {  // 0002597E jz 0x00025989
        Push(c, c.esi);  // 00025980 push esi
        CallAt(c, 0x000939B0, 0x00025986);  // 00025981 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025986 add esp, 0x04
    }
    c.eax = c.esi;  // 00025989 mov eax, esi
    c.esi = Pop(c);  // 0002598B pop esi
    return Ret(c, 0x4);  // 0002598C ret 0x04
}

// ZoneManager_DeletingDtor838228 (000259D0): (ecx the manager; flags, ret 4) the vtable set to 0x838228 and, with bit 0 of flags, freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtor838228(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 000259D5 push esi
    c.esi = c.ecx;  // 000259D6 mov esi, ecx
    W32(c.esi, 0x838228u);  // 000259D8 mov dword ptr [esi], 0x838228
    if ((ua & ub) != 0) {  // 000259DE jz 0x000259E9
        Push(c, c.esi);  // 000259E0 push esi
        CallAt(c, 0x000939B0, 0x000259E6);  // 000259E1 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 000259E6 add esp, 0x04
    }
    c.eax = c.esi;  // 000259E9 mov eax, esi
    c.esi = Pop(c);  // 000259EB pop esi
    return Ret(c, 0x4);  // 000259EC ret 0x04
}

// ZoneManager_DeletingDtor838160 (00025A20): (ecx the manager; flags, ret 4) the vtable set to 0x838160 and, with bit 0 of flags, freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtor838160(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00025A25 push esi
    c.esi = c.ecx;  // 00025A26 mov esi, ecx
    W32(c.esi, 0x838160u);  // 00025A28 mov dword ptr [esi], 0x838160
    if ((ua & ub) != 0) {  // 00025A2E jz 0x00025A39
        Push(c, c.esi);  // 00025A30 push esi
        CallAt(c, 0x000939B0, 0x00025A36);  // 00025A31 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025A36 add esp, 0x04
    }
    c.eax = c.esi;  // 00025A39 mov eax, esi
    c.esi = Pop(c);  // 00025A3B pop esi
    return Ret(c, 0x4);  // 00025A3C ret 0x04
}

// ZoneManager_DeletingDtorBase (00025A70): (ecx the manager; flags, ret 4) the vtable set to the base 0x8380F4 and, with bit 0 of flags, freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtorBase(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00025A75 push esi
    c.esi = c.ecx;  // 00025A76 mov esi, ecx
    W32(c.esi, 0x8380F4u);  // 00025A78 mov dword ptr [esi], 0x8380F4
    if ((ua & ub) != 0) {  // 00025A7E jz 0x00025A89
        Push(c, c.esi);  // 00025A80 push esi
        CallAt(c, 0x000939B0, 0x00025A86);  // 00025A81 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025A86 add esp, 0x04
    }
    c.eax = c.esi;  // 00025A89 mov eax, esi
    c.esi = Pop(c);  // 00025A8B pop esi
    return Ret(c, 0x4);  // 00025A8C ret 0x04
}

// ZoneManager_DeletingDtor8381F0 (00025AC0): (ecx the manager; flags, ret 4) the vtable set to 0x8381F0 and, with bit 0 of flags, freed (Mem_AlignedFree); returns it
void ZoneManager_DeletingDtor8381F0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    ua = uint32_t(R8(c.esp + 0x4u)); ub = 0x1u;
    Push(c, c.esi);  // 00025AC5 push esi
    c.esi = c.ecx;  // 00025AC6 mov esi, ecx
    W32(c.esi, 0x8381F0u);  // 00025AC8 mov dword ptr [esi], 0x8381F0
    if ((ua & ub) != 0) {  // 00025ACE jz 0x00025AD9
        Push(c, c.esi);  // 00025AD0 push esi
        CallAt(c, 0x000939B0, 0x00025AD6);  // 00025AD1 call 0x000939B0
        c.esp = c.esp + 0x4u;  // 00025AD6 add esp, 0x04
    }
    c.eax = c.esi;  // 00025AD9 mov eax, esi
    c.esi = Pop(c);  // 00025ADB pop esi
    return Ret(c, 0x4);  // 00025ADC ret 0x04
}

// ZoneManager_FindOrStream (00025D90): (ecx the manager; a key, ret 4) its index (+4, its vtable +8) asked for the key; when it has none or the answer is 0, the stream's +0xA8 map searched instead (Stream_FindMapA8 with 0x95F630, -1, 1 and the key's low byte cleared)
void ZoneManager_FindOrStream(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.ecx + 0x4u);  // 00025D90 mov eax, [ecx+0x04]
    ua = c.eax;
    Push(c, c.ebx);  // 00025D95 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 00025D96 mov ebx, [esp+0x08]
    if (ua != 0) {  // 00025D9A jz 0x00025DA8
        c.ecx = c.eax;  // 00025D9C mov ecx, eax
        c.eax = R32(c.ecx);  // 00025D9E mov eax, [ecx]
        Push(c, c.ebx);  // 00025DA0 push ebx
        CallAt(c, R32(c.eax + 0x8u), 0x00025DA4);  // 00025DA1 call [eax+0x08]
        if (c.eax != 0) goto loc_00025DC2;  // 00025DA6 jnz 0x00025DC2
    }
    c.edx = R32(0x95F630u);  // 00025DA8 mov edx, [0x0095F630]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 00025DAE mov byte ptr [esp+0x08], 0x00
    c.ecx = R32(c.esp + 0x8u);  // 00025DB3 mov ecx, [esp+0x08]
    Push(c, c.ecx);  // 00025DB7 push ecx
    Push(c, 0x1u);  // 00025DB8 push 0x01
    Push(c, 0xFFFFFFFFu);  // 00025DBA push 0xFFFFFFFF
    Push(c, c.edx);  // 00025DBC push edx
    CallAt(c, 0x00290350, 0x00025DC2);  // 00025DBD call 0x00290350
loc_00025DC2:
    c.ebx = Pop(c);  // 00025DC2 pop ebx
    return Ret(c, 0x4);  // 00025DC3 ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00025540) { decomp::ZoneManager_ClearBusyA(ctx); }
DECOMP_FUNC(00025670) { decomp::ZoneManager_ClearBusyB(ctx); }
DECOMP_FUNC(00025740) { decomp::nglTextureManager_GetClassName(ctx); }
DECOMP_FUNC(000258B0) { decomp::ZoneManager_DeletingDtor838294(ctx); }
DECOMP_FUNC(00025910) { decomp::ZoneManager_DeletingDtor8381CC(ctx); }
DECOMP_FUNC(00025970) { decomp::ZoneManager_DeletingDtor838270(ctx); }
DECOMP_FUNC(000259D0) { decomp::ZoneManager_DeletingDtor838228(ctx); }
DECOMP_FUNC(00025A20) { decomp::ZoneManager_DeletingDtor838160(ctx); }
DECOMP_FUNC(00025A70) { decomp::ZoneManager_DeletingDtorBase(ctx); }
DECOMP_FUNC(00025AC0) { decomp::ZoneManager_DeletingDtor8381F0(ctx); }
DECOMP_FUNC(00025D90) { decomp::ZoneManager_FindOrStream(ctx); }
