// game/g_main: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/fpu.h"
#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

inline void SubPs(X86Xmm& a, X86Xmm b) { for (int i = 0; i < 4; i++) a.f[i] = a.f[i] - b.f[i]; }

inline X86Xmm& M128(uint32_t a) { return kernel::G<X86Xmm>(a); }

// G_NotifyWithEntity (000265A0)
// the same with an entity argument: the value {0x007f964c, 0, 0, *number}, and the handlers get the 16-byte argument
// {*number, 0, f, f} (f the script's 0x00922eb8) in the game's own frame
void G_NotifyWithEntity(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(0x95F56Cu);  // 000265A0 mov ecx, [0x0095F56C]
    c.esp = c.esp - 0x10u;  // 000265A6 sub esp, 0x10
    Push(c, c.ebx);  // 000265A9 push ebx
    Push(c, c.ebp);  // 000265AA push ebp
    c.ebp = R32(c.esp + 0x20u);  // 000265AB mov ebp, [esp+0x20]
    Push(c, c.esi);  // 000265AF push esi
    c.ebx = 0u;  // 000265B0 xor ebx, ebx
    Push(c, c.ebx);  // 000265B2 push ebx
    Push(c, 0x14u);  // 000265B3 push 0x14
    CallAt(c, 0x00044850, 0x000265BA);  // 000265B5 call 0x00044850
    c.esi = c.eax;  // 000265BA mov esi, eax
    if (c.esi == c.ebx) goto loc_00026602;  // 000265BE jz 0x00026602
    c.ecx = R32(0x95F574u);  // 000265C0 mov ecx, [0x0095F574]
    Push(c, c.ebx);  // 000265C6 push ebx
    Push(c, 0x10u);  // 000265C7 push 0x10
    CallAt(c, 0x00044850, 0x000265CE);  // 000265C9 call 0x00044850
    if (c.eax != c.ebx) {  // 000265D0 jz 0x000265E6
        W32(c.eax + 0x4u, c.ebx);  // 000265D2 mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.ebx);  // 000265D5 mov [eax+0x08], ebx
        W32(c.eax, 0x7F964Cu);  // 000265D8 mov dword ptr [eax], 0x7F964C
        c.ecx = R32(c.ebp);  // 000265DE mov ecx, [ebp]
        W32(c.eax + 0xCu, c.ecx);  // 000265E1 mov [eax+0x0C], ecx
        goto loc_000265E8;  // 000265E4 jmp 0x000265E8
    }
    c.eax = 0u;  // 000265E6 xor eax, eax
loc_000265E8:
    c.ecx = R32(c.edi + 0x224u);  // 000265E8 mov ecx, [edi+0x224]
    c.edx = R32(c.esp + 0x20u);  // 000265EE mov edx, [esp+0x20]
    W32(c.esi, c.ebx);  // 000265F2 mov [esi], ebx
    W32(c.esi + 0x4u, c.ebx);  // 000265F4 mov [esi+0x04], ebx
    W32(c.esi + 0x8u, c.edx);  // 000265F7 mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.ecx);  // 000265FA mov [esi+0x0C], ecx
    W32(c.esi + 0x10u, c.eax);  // 000265FD mov [esi+0x10], eax
    goto loc_00026604;  // 00026600 jmp 0x00026604
loc_00026602:
    c.esi = 0u;  // 00026602 xor esi, esi
loc_00026604:
    LoadSS(c, 0, R32(0x922EB8u));  // 00026604 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esi, 0x8DD200u);  // 0002660C mov dword ptr [esi], 0x8DD200
    c.eax = R32(0x8DD204u);  // 00026612 mov eax, [0x008DD204]
    W32(c.esi + 0x4u, c.eax);  // 00026617 mov [esi+0x04], eax
    W32(c.eax, c.esi);  // 0002661A mov [eax], esi
    c.ecx = R32(0x8DD1F8u);  // 0002661C mov ecx, [0x008DD1F8]
    c.ecx = c.ecx + 1u;  // 00026622 inc ecx
    W32(0x8DD204u, c.esi);  // 00026623 mov [0x008DD204], esi
    W32(0x8DD1F8u, c.ecx);  // 00026629 mov [0x008DD1F8], ecx
    c.eax = R32(c.ebp);  // 0002662F mov eax, [ebp]
    c.ecx = R32(c.edi + 0x234u);  // 00026632 mov ecx, [edi+0x234]
    c.esi = Pop(c);  // 00026638 pop esi
    c.ebp = Pop(c);  // 00026639 pop ebp
    W32(c.esp + 0x8u, c.ebx);  // 0002663A mov [esp+0x08], ebx
    ua = c.ecx; ub = c.ebx;
    W32(c.esp + 0xCu, c.xmm[0].u[0]);  // 00026640 movss [esp+0x0C], xmm0
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00026646 movss [esp+0x10], xmm0
    W32(c.esp + 0x4u, c.eax);  // 0002664C mov [esp+0x04], eax
    c.ebx = Pop(c);  // 00026650 pop ebx
    if (ua != ub) {  // 00026651 jz 0x00026662
        c.eax = R32(c.esp + 0x14u);  // 00026653 mov eax, [esp+0x14]
        c.edx = c.esp;  // 00026657 lea edx, [esp]
        Push(c, c.edx);  // 0002665A push edx
        Push(c, c.eax);  // 0002665B push eax
        Push(c, c.edi);  // 0002665C push edi
        CallAt(c, 0x002B6DE0, 0x00026662);  // 0002665D call 0x002B6DE0
    }
    c.esp = c.esp + 0x10u;  // 00026662 add esp, 0x10
    return Ret(c, 0x8);  // 00026665 ret 0x08
}

// G_RunThink (0024AC50)
// Q3's G_RunThink: unless +0x2a4 has 0x4000000, a think time (+0x328) that is due (above 0, not past level.time) is
// cleared and the think (+0x32c, table 0x008da788; G_Error when there is none) runs with the entity and word
void G_RunThink(X86Context& c) {
    uint32_t ua = 0;
    if ((R32(c.esi + 0x2A4u) & 0x4000000u) != 0) goto loc_0024ACA5;  // 0024AC5A jnz 0x0024ACA5
    c.eax = R32(c.esi + 0x328u);  // 0024AC5C mov eax, [esi+0x328]
    if (int32_t(c.eax) <= 0) goto loc_0024ACA5;  // 0024AC64 jle 0x0024ACA5
    if (int32_t(c.eax) > int32_t(R32(0x98540Cu))) goto loc_0024ACA5;  // 0024AC6C jnle 0x0024ACA5
    c.eax = R32(c.esi + 0x32Cu);  // 0024AC6E mov eax, [esi+0x32C]
    ua = c.eax;
    W32(c.esi + 0x328u, 0x0u);  // 0024AC76 mov dword ptr [esi+0x328], 0x00
    if (ua == 0) {  // 0024AC80 jnz 0x0024AC8F
        Push(c, 0x83B31Cu);  // 0024AC82 push 0x83B31C
        CallAt(c, 0x00248AF0, 0x0024AC8C);  // 0024AC87 call 0x00248AF0
        c.esp = c.esp + 0x4u;  // 0024AC8C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 0024AC8F mov ecx, [esp+0x04]
    c.eax = R32(c.esi + 0x32Cu);  // 0024AC93 mov eax, [esi+0x32C]
    Push(c, c.ecx);  // 0024AC99 push ecx
    Push(c, c.esi);  // 0024AC9A push esi
    CallAt(c, R32(c.eax * 4 + 0x8DA788u), 0x0024ACA2);  // 0024AC9B call [eax*4+0x8DA788]
    c.esp = c.esp + 0x8u;  // 0024ACA2 add esp, 0x08
loc_0024ACA5:
    return Ret(c);  // 0024ACA5 ret
}

// G_ClientInOpenVehicle (0024BA60)
// G_ClientInOpenVehicle: 1 when the player rides a vehicle whose def has an open seat (+0x3c set); ecx (the def) and
// edx (its +0x3c) as the game leaves them
void G_ClientInOpenVehicle(X86Context& c) {
    c.eax = R32(c.ecx + 0x23Cu);  // 0024BA60 mov eax, [ecx+0x23C]
    if (c.eax == 0) goto loc_0024BABF;  // 0024BA68 jz 0x0024BABF
    c.eax = R32(c.eax + 0xC0u);  // 0024BA6A mov eax, [eax+0xC0]
    if ((c.eax & 0x100000u) == 0) goto loc_0024BABF;  // 0024BA75 jz 0x0024BABF
    if ((c.eax & 0x400000u) != 0) goto loc_0024BABF;  // 0024BA7C jnz 0x0024BABF
    Push(c, c.esi);  // 0024BA7E push esi
    c.esi = c.ecx + 0x1A0u;  // 0024BA7F lea esi, [ecx+0x1A0]
    c.eax = c.esi;  // 0024BA85 mov eax, esi
    CallAt(c, 0x00013860, 0x0024BA8C);  // 0024BA87 call 0x00013860
    if (c.eax != 0) goto loc_0024BA94;  // 0024BA8E jnz 0x0024BA94
loc_0024BA90:
    c.eax = 0u;  // 0024BA90 xor eax, eax
    c.esi = Pop(c);  // 0024BA92 pop esi
    return Ret(c);  // 0024BA93 ret
loc_0024BA94:
    c.eax = c.esi;  // 0024BA94 mov eax, esi
    CallAt(c, 0x00013860, 0x0024BA9B);  // 0024BA96 call 0x00013860
    c.eax = R32(c.eax + 0x248u);  // 0024BA9B mov eax, [eax+0x248]
    if (c.eax == 0) goto loc_0024BA90;  // 0024BAA3 jz 0x0024BA90
    c.eax = uint32_t(int32_t(int16_t(uint32_t(R16(c.eax + 0x178u)))));  // 0024BAA5 movsx eax, word ptr [eax+0x178]
    c.ecx = R32(c.eax * 4 + 0x950A28u);  // 0024BAAC mov ecx, [eax*4+0x950A28]
    c.edx = R32(c.ecx + 0x3Cu);  // 0024BAB3 mov edx, [ecx+0x3C]
    c.eax = 0u;  // 0024BAB6 xor eax, eax
    SetLow8(c.eax, (c.edx != 0) ? 1u : 0u);  // 0024BABA setnz al
    c.esi = Pop(c);  // 0024BABD pop esi
    return Ret(c);  // 0024BABE ret
loc_0024BABF:
    c.eax = 0u;  // 0024BABF xor eax, eax
    return Ret(c);  // 0024BAC1 ret
}

// G_GetPlayerTurret (0024BB30)
// G_GetPlayerTurret: the turret a player uses: the entity its handle +0x1a0 names when the client has the vehicle
// flag (0x100000 in +0xc0) and that entity is a turret (0x200000 in +0x134), else 0; ecx the entity, edx as the
// handle call leaves it
void G_GetPlayerTurret(X86Context& c) {
    c.eax = R32(c.ecx + 0x23Cu);  // 0024BB30 mov eax, [ecx+0x23C]
    if (c.eax != 0) goto loc_0024BB3D;  // 0024BB38 jnz 0x0024BB3D
loc_0024BB3A:
    c.eax = 0u;  // 0024BB3A xor eax, eax
    return Ret(c);  // 0024BB3C ret
loc_0024BB3D:
    if ((R32(c.eax + 0xC0u) & 0x100000u) == 0) goto loc_0024BB3A;  // 0024BB47 jz 0x0024BB3A
    c.eax = c.ecx + 0x1A0u;  // 0024BB49 lea eax, [ecx+0x1A0]
    if (R32(c.eax) == 0x0u) goto loc_0024BB3A;  // 0024BB52 jz 0x0024BB3A
    CallAt(c, 0x00013860, 0x0024BB59);  // 0024BB54 call 0x00013860
    c.ecx = c.eax;  // 0024BB59 mov ecx, eax
    c.eax = R32(c.ecx + 0x134u);  // 0024BB5B mov eax, [ecx+0x134]
    c.eax = c.eax & 0x200000u;  // 0024BB61 and eax, 0x200000
    c.eax = 0u - c.eax;  // 0024BB66 neg eax
    c.eax = (c.eax != 0) ? 0xFFFFFFFFu : 0u;  // 0024BB68 sbb eax, eax
    c.eax = c.eax & c.ecx;  // 0024BB6A and eax, ecx
    return Ret(c);  // 0024BB6C ret
}

// Vehicle_ClearEntityRefs (0024BC00)
// clears every live vehicle slot's references to the entity's number (+0x204, +0x208, +0x1cc; live: +0x170 set)
void Vehicle_ClearEntityRefs(X86Context& c) {
    Push(c, c.esi);  // 0024BC00 push esi
    Push(c, c.edi);  // 0024BC01 push edi
    c.edi = 0u;  // 0024BC02 xor edi, edi
    c.esi = 0u;  // 0024BC04 xor esi, esi
    if (uint32_t(R16(0x986000u)) <= (c.edi & 0xFFFF)) goto loc_0024BC61;  // 0024BC0D jbe 0x0024BC61
    c.eax = R32(0x95F694u);  // 0024BC0F mov eax, [0x0095F694]
    c.eax = c.eax + 0x204u;  // 0024BC14 add eax, 0x204
    // 0024BC19 lea esp, [esp] (filler)
loc_0024BC20:
    if (R32(c.eax - 0x94u) == c.edi) goto loc_0024BC50;  // 0024BC26 jz 0x0024BC50
    c.ecx = R32(c.edx + 0x224u);  // 0024BC28 mov ecx, [edx+0x224]
    if (R32(c.eax) == c.ecx) {  // 0024BC30 jnz 0x0024BC34
        W32(c.eax, c.edi);  // 0024BC32 mov [eax], edi
    }
    c.ecx = R32(c.edx + 0x224u);  // 0024BC34 mov ecx, [edx+0x224]
    if (R32(c.eax + 0x4u) == c.ecx) {  // 0024BC3D jnz 0x0024BC42
        W32(c.eax + 0x4u, c.edi);  // 0024BC3F mov [eax+0x04], edi
    }
    c.ecx = R32(c.edx + 0x224u);  // 0024BC42 mov ecx, [edx+0x224]
    if (R32(c.eax - 0x38u) != c.ecx) goto loc_0024BC50;  // 0024BC4B jnz 0x0024BC50
    W32(c.eax - 0x38u, c.edi);  // 0024BC4D mov [eax-0x38], edi
loc_0024BC50:
    c.ecx = uint32_t(R16(0x986000u));  // 0024BC50 movzx ecx, word ptr [0x00986000]
    c.esi = c.esi + 1u;  // 0024BC57 inc esi
    c.eax = c.eax + 0x340u;  // 0024BC58 add eax, 0x340
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0024BC20;  // 0024BC5F jl 0x0024BC20
loc_0024BC61:
    c.edi = Pop(c);  // 0024BC61 pop edi
    c.esi = Pop(c);  // 0024BC62 pop esi
    return Ret(c);  // 0024BC63 ret
}

// Vehicle_ResetPool (0024BC70)
// clears every vehicle slot's physics body (PhysBody_Clear) and in-use word (+0x170); 0x0098537c = the slots
void Vehicle_ResetPool(X86Context& c) {
    Push(c, c.ebx);  // 0024BC70 push ebx
    c.ebx = 0u;  // 0024BC71 xor ebx, ebx
    if (uint32_t(R16(0x986000u)) <= (c.ebx & 0xFFFF)) goto loc_0024BCC6;  // 0024BC7A jbe 0x0024BCC6
    c.eax = R32(0x95F694u);  // 0024BC7C mov eax, [0x0095F694]
    Push(c, c.esi);  // 0024BC81 push esi
    Push(c, c.edi);  // 0024BC82 push edi
    c.esi = 0u;  // 0024BC83 xor esi, esi
    goto loc_0024BC90;  // 0024BC85 jmp 0x0024BC90
loc_0024BC90:
    c.esi = uint32_t(uint32_t(c.esi) * uint32_t(0x340u));  // 0024BC90 imul esi, esi, 0x340
    c.edi = c.esi + c.eax * 1;  // 0024BC96 lea edi, [esi+eax*1]
    CallAt(c, 0x002492F0, 0x0024BC9E);  // 0024BC99 call 0x002492F0
    c.eax = R32(0x95F694u);  // 0024BC9E mov eax, [0x0095F694]
    c.ebx = c.ebx + 1u;  // 0024BCA3 inc ebx
    W32(c.esi + c.eax * 1 + 0x170u, 0x0u);  // 0024BCA4 mov dword ptr [esi+eax*1+0x170], 0x00
    c.ecx = uint32_t(R16(0x986000u));  // 0024BCAF movzx ecx, word ptr [0x00986000]
    c.esi = uint32_t(int32_t(int16_t((c.ebx & 0xFFFF))));  // 0024BCB6 movsx esi, bx
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0024BC90;  // 0024BCBB jl 0x0024BC90
    c.edi = Pop(c);  // 0024BCBD pop edi
    c.esi = Pop(c);  // 0024BCBE pop esi
    W32(0x98537Cu, c.eax);  // 0024BCBF mov [0x0098537C], eax
    c.ebx = Pop(c);  // 0024BCC4 pop ebx
    return Ret(c);  // 0024BCC5 ret
loc_0024BCC6:
    c.edx = R32(0x95F694u);  // 0024BCC6 mov edx, [0x0095F694]
    W32(0x98537Cu, c.edx);  // 0024BCCC mov [0x0098537C], edx
    c.ebx = Pop(c);  // 0024BCD2 pop ebx
    return Ret(c);  // 0024BCD3 ret
}

// Vehicle_FindCollmap (0024C2C0)
// the script_vehicle_collmap entity (classname +0x260 = 0x0097a798) whose targetname (+0x264, its text at +6) is name,
// case ignored; 0 when none is
void Vehicle_FindCollmap(X86Context& c) {
    Push(c, c.ebx);  // 0024C2C0 push ebx
    c.ebx = R32(0x97D36Cu);  // 0024C2C1 mov ebx, [0x0097D36C]
    Push(c, c.ebp);  // 0024C2C7 push ebp
    c.ebp = R32(c.esp + 0xCu);  // 0024C2C8 mov ebp, [esp+0x0C]
    Push(c, c.esi);  // 0024C2CC push esi
    Push(c, c.edi);  // 0024C2CD push edi
    c.edi = 0x97D370u;  // 0024C2CE mov edi, 0x97D370
    c.ebx = c.ebx * 4 + 0x97D370u;  // 0024C2D3 lea ebx, [ebx*4+0x97D370]
    if (c.ebx == c.edi) goto loc_0024C31A;  // 0024C2DC jz 0x0024C31A
    // 0024C2DE mov edi, edi (filler)
loc_0024C2E0:
    c.esi = R32(c.edi);  // 0024C2E0 mov esi, [edi]
    if (c.esi == 0) goto loc_0024C313;  // 0024C2E4 jz 0x0024C313
    c.eax = R32(c.esi + 0x260u);  // 0024C2E6 mov eax, [esi+0x260]
    if (c.eax != R32(0x97A798u)) goto loc_0024C313;  // 0024C2F2 jnz 0x0024C313
    c.eax = R32(c.esi + 0x264u);  // 0024C2F4 mov eax, [esi+0x264]
    if (c.eax != 0) {  // 0024C2FC jz 0x0024C303
        c.eax = c.eax + 0x6u;  // 0024C2FE add eax, 0x06
        goto loc_0024C305;  // 0024C301 jmp 0x0024C305
    }
    c.eax = 0u;  // 0024C303 xor eax, eax
loc_0024C305:
    Push(c, c.ebp);  // 0024C305 push ebp
    Push(c, c.eax);  // 0024C306 push eax
    CallAt(c, 0x001F1443, 0x0024C30C);  // 0024C307 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 0024C30C add esp, 0x08
    if (c.eax == 0) goto loc_0024C321;  // 0024C311 jz 0x0024C321
loc_0024C313:
    c.edi = c.edi + 0x4u;  // 0024C313 add edi, 0x04
    if (c.edi != c.ebx) goto loc_0024C2E0;  // 0024C318 jnz 0x0024C2E0
loc_0024C31A:
    c.edi = Pop(c);  // 0024C31A pop edi
    c.esi = Pop(c);  // 0024C31B pop esi
    c.ebp = Pop(c);  // 0024C31C pop ebp
    c.eax = 0u;  // 0024C31D xor eax, eax
    c.ebx = Pop(c);  // 0024C31F pop ebx
    return Ret(c);  // 0024C320 ret
loc_0024C321:
    c.edi = Pop(c);  // 0024C321 pop edi
    c.eax = c.esi;  // 0024C322 mov eax, esi
    c.esi = Pop(c);  // 0024C324 pop esi
    c.ebp = Pop(c);  // 0024C325 pop ebp
    c.ebx = Pop(c);  // 0024C326 pop ebx
    return Ret(c);  // 0024C327 ret
}

// Vehicle_FromEntityHandle (0024C330)
// the script_vehicle entity a handle names (0 when none); the error texts are only formatted (va), as in the game
void Vehicle_FromEntityHandle(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 0024C330 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 0024C334 mov eax, ecx
    Push(c, c.esi);  // 0024C336 push esi
    c.eax = c.eax & 0xFFFu;  // 0024C337 and eax, 0xFFF
    c.esi = 0u;  // 0024C33C xor esi, esi
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0024C394;  // 0024C343 jnl 0x0024C394
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0024C345 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0024C34C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0024C394;  // 0024C351 jnz 0x0024C394
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0024C353 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_0024C394;  // 0024C35C jz 0x0024C394
    c.eax = R32(c.esi + 0x260u);  // 0024C35E mov eax, [esi+0x260]
    if (c.eax != R32(0x97A790u)) {  // 0024C36A jz 0x0024C379
        Push(c, 0x83A158u);  // 0024C36C push 0x83A158
        CallAt(c, 0x002A93D0, 0x0024C376);  // 0024C371 call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 0024C376 add esp, 0x04
    }
    c.eax = R32(c.esi + 0x248u);  // 0024C379 mov eax, [esi+0x248]
    if (c.eax != 0) goto loc_0024C3A1;  // 0024C381 jnz 0x0024C3A1
    Push(c, 0x83A130u);  // 0024C383 push 0x83A130
    CallAt(c, 0x002A93D0, 0x0024C38D);  // 0024C388 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 0024C38D add esp, 0x04
    c.eax = c.esi;  // 0024C390 mov eax, esi
    c.esi = Pop(c);  // 0024C392 pop esi
    return Ret(c);  // 0024C393 ret
loc_0024C394:
    Push(c, 0x83A110u);  // 0024C394 push 0x83A110
    CallAt(c, 0x002A93D0, 0x0024C39E);  // 0024C399 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 0024C39E add esp, 0x04
loc_0024C3A1:
    c.eax = c.esi;  // 0024C3A1 mov eax, esi
    c.esi = Pop(c);  // 0024C3A3 pop esi
    return Ret(c);  // 0024C3A4 ret
}

// EntityList_Remove (0024CAB0)
// EntityList_Remove (value): the value taken out of the list at 0x987a78 (its count at 0x987a80; the last value moved
// into its place) with 0x97a648 counted down when it is not 0 (the list's count itself left as it is); a value not in
// the list goes through 0x280f0 (esi the list, its address on the stack)
void EntityList_Remove(X86Context& c) {
    c.edx = R32(0x987A80u);  // 0024CAB0 mov edx, [0x00987A80]
    Push(c, c.esi);  // 0024CAB6 push esi
    c.eax = 0u;  // 0024CAB7 xor eax, eax
    if (int32_t(c.edx) <= 0) goto loc_0024CAD1;  // 0024CABB jle 0x0024CAD1
    c.esi = R32(c.esp + 0x8u);  // 0024CABD mov esi, [esp+0x08]
    c.ecx = R32(0x987A78u);  // 0024CAC1 mov ecx, [0x00987A78]
loc_0024CAC7:
    if (R32(c.ecx + c.eax * 4) == c.esi) goto loc_0024CAE2;  // 0024CACA jz 0x0024CAE2
    c.eax = c.eax + 1u;  // 0024CACC inc eax
    if (int32_t(c.eax) < int32_t(c.edx)) goto loc_0024CAC7;  // 0024CACF jl 0x0024CAC7
loc_0024CAD1:
    c.eax = c.esp + 0x8u;  // 0024CAD1 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0024CAD5 push eax
    c.esi = 0x987A78u;  // 0024CAD6 mov esi, 0x987A78
    CallAt(c, 0x000280F0, 0x0024CAE0);  // 0024CADB call 0x000280F0
loc_0024CAE0:
    c.esi = Pop(c);  // 0024CAE0 pop esi
    return Ret(c);  // 0024CAE1 ret
loc_0024CAE2:
    c.esi = c.eax + 0x1u;  // 0024CAE2 lea esi, [eax+0x01]
    if (int32_t(c.esi) < int32_t(c.edx)) {  // 0024CAE7 jnl 0x0024CAF0
        c.edx = R32(c.ecx + c.edx * 4 - 0x4u);  // 0024CAE9 mov edx, [ecx+edx*4-0x04]
        W32(c.ecx + c.eax * 4, c.edx);  // 0024CAED mov [ecx+eax*4], edx
    }
    c.eax = R32(0x97A648u);  // 0024CAF0 mov eax, [0x0097A648]
    if (c.eax == 0) goto loc_0024CAE0;  // 0024CAF7 jz 0x0024CAE0
    c.eax = c.eax - 1u;  // 0024CAF9 dec eax
    W32(0x97A648u, c.eax);  // 0024CAFA mov [0x0097A648], eax
    c.esi = Pop(c);  // 0024CAFF pop esi
    return Ret(c);  // 0024CB00 ret
}

// G_LocationalTrace (002600C0)
// a point trace (bounds {0, 0, 0, 1}, kept 16-byte aligned on the game's stack) from start to end through SV_Trace,
// with the two arguments a5 and a6 that tell it how to treat hit locations
void G_LocationalTrace(X86Context& c) {
    Push(c, c.ebp);  // 002600C0 push ebp
    c.ebp = c.esp;  // 002600C1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 002600C3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x28u;  // 002600C6 sub esp, 0x28
    c.eax = R32(0x82E290u);  // 002600C9 mov eax, [0x0082E290]
    c.ecx = R32(0x82E294u);  // 002600CE mov ecx, [0x0082E294]
    c.edx = R32(0x82E298u);  // 002600D4 mov edx, [0x0082E298]
    Push(c, c.ebx);  // 002600DA push ebx
    Push(c, c.esi);  // 002600DB push esi
    c.esi = R32(0x82E29Cu);  // 002600DC mov esi, [0x0082E29C]
    c.ebx = R32(c.ebp + 0xCu);  // 002600E2 mov ebx, [ebp+0x0C]
    W32(c.esp + 0x10u, c.eax);  // 002600E5 mov [esp+0x10], eax
    W32(c.esp + 0x20u, c.eax);  // 002600E9 mov [esp+0x20], eax
    c.eax = R32(c.ebp + 0x20u);  // 002600ED mov eax, [ebp+0x20]
    Push(c, c.eax);  // 002600F0 push eax
    c.eax = R32(c.ebp + 0x14u);  // 002600F1 mov eax, [ebp+0x14]
    Push(c, 0x1u);  // 002600F4 push 0x01
    W32(c.esp + 0x1Cu, c.ecx);  // 002600F6 mov [esp+0x1C], ecx
    W32(c.esp + 0x2Cu, c.ecx);  // 002600FA mov [esp+0x2C], ecx
    c.ecx = R32(c.ebp + 0x1Cu);  // 002600FE mov ecx, [ebp+0x1C]
    Push(c, c.ecx);  // 00260101 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00260102 mov ecx, [ebp+0x10]
    Push(c, 0x1u);  // 00260105 push 0x01
    Push(c, 0x0u);  // 00260107 push 0x00
    W32(c.esp + 0x2Cu, c.edx);  // 00260109 mov [esp+0x2C], edx
    W32(c.esp + 0x3Cu, c.edx);  // 0026010D mov [esp+0x3C], edx
    c.edx = R32(c.ebp + 0x18u);  // 00260111 mov edx, [ebp+0x18]
    Push(c, c.edx);  // 00260114 push edx
    Push(c, c.eax);  // 00260115 push eax
    Push(c, c.ecx);  // 00260116 push ecx
    c.ecx = R32(c.ebp + 0x8u);  // 00260117 mov ecx, [ebp+0x08]
    c.edx = c.esp + 0x30u;  // 0026011A lea edx, [esp+0x30]
    Push(c, c.edx);  // 0026011E push edx
    c.eax = c.esp + 0x44u;  // 0026011F lea eax, [esp+0x44]
    Push(c, c.eax);  // 00260123 push eax
    Push(c, c.ecx);  // 00260124 push ecx
    W32(c.esp + 0x48u, c.esi);  // 00260125 mov [esp+0x48], esi
    W32(c.esp + 0x58u, c.esi);  // 00260129 mov [esp+0x58], esi
    CallAt(c, 0x002E9AF0, 0x00260132);  // 0026012D call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 00260132 add esp, 0x2C
    c.esi = Pop(c);  // 00260135 pop esi
    c.ebx = Pop(c);  // 00260136 pop ebx
    c.esp = c.ebp;  // 00260137 mov esp, ebp
    c.ebp = Pop(c);  // 00260139 pop ebp
    return Ret(c);  // 0026013A ret
}

// G_TraceCapsule (002601A0)
void G_TraceCapsule(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 002601A0 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 002601A4 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 002601A8 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 002601AC push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002601AD mov ebx, [esp+0x0C]
    Push(c, 0x0u);  // 002601B1 push 0x00
    Push(c, 0x0u);  // 002601B3 push 0x00
    Push(c, 0x0u);  // 002601B5 push 0x00
    Push(c, 0x0u);  // 002601B7 push 0x00
    Push(c, 0x1u);  // 002601B9 push 0x01
    Push(c, c.eax);  // 002601BB push eax
    c.eax = R32(c.esp + 0x2Cu);  // 002601BC mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 002601C0 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 002601C1 mov ecx, [esp+0x2C]
    Push(c, c.edx);  // 002601C5 push edx
    c.edx = R32(c.esp + 0x28u);  // 002601C6 mov edx, [esp+0x28]
    Push(c, c.eax);  // 002601CA push eax
    Push(c, c.ecx);  // 002601CB push ecx
    Push(c, c.edx);  // 002601CC push edx
    CallAt(c, 0x002E9AF0, 0x002601D2);  // 002601CD call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 002601D2 add esp, 0x2C
    c.ebx = Pop(c);  // 002601D5 pop ebx
    return Ret(c);  // 002601D6 ret
}

// G_Trace (002601E0)
// a trace of a box (mins, maxs) from start to end, skipping pass, through the contents of mask; and the same with
// the box as a capsule
void G_Trace(X86Context& c) {
    c.eax = R32(c.esp + 0x1Cu);  // 002601E0 mov eax, [esp+0x1C]
    c.ecx = R32(c.esp + 0x18u);  // 002601E4 mov ecx, [esp+0x18]
    c.edx = R32(c.esp + 0x14u);  // 002601E8 mov edx, [esp+0x14]
    Push(c, c.ebx);  // 002601EC push ebx
    c.ebx = R32(c.esp + 0xCu);  // 002601ED mov ebx, [esp+0x0C]
    Push(c, 0x0u);  // 002601F1 push 0x00
    Push(c, 0x0u);  // 002601F3 push 0x00
    Push(c, 0x0u);  // 002601F5 push 0x00
    Push(c, 0x0u);  // 002601F7 push 0x00
    Push(c, 0x0u);  // 002601F9 push 0x00
    Push(c, c.eax);  // 002601FB push eax
    c.eax = R32(c.esp + 0x2Cu);  // 002601FC mov eax, [esp+0x2C]
    Push(c, c.ecx);  // 00260200 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 00260201 mov ecx, [esp+0x2C]
    Push(c, c.edx);  // 00260205 push edx
    c.edx = R32(c.esp + 0x28u);  // 00260206 mov edx, [esp+0x28]
    Push(c, c.eax);  // 0026020A push eax
    Push(c, c.ecx);  // 0026020B push ecx
    Push(c, c.edx);  // 0026020C push edx
    CallAt(c, 0x002E9AF0, 0x00260212);  // 0026020D call 0x002E9AF0
    c.esp = c.esp + 0x2Cu;  // 00260212 add esp, 0x2C
    c.ebx = Pop(c);  // 00260215 pop ebx
    return Ret(c);  // 00260216 ret
}

// G_TestEntityPosition (00262BE0)
// the entity that blocks ent at origin: a trace of its box from origin to 16 above (as a capsule for type 1, past
// its owner +0x1a0 for type 3, else past itself) through its clip mask (+0x2a8, 0x11 when none), the entity hit
// when it starts solid; 0 when nothing does or the entity's contents are 0x4000000
void G_TestEntityPosition(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00262BE0 push ebp
    c.ebp = c.esp;  // 00262BE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00262BE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x58u;  // 00262BE6 sub esp, 0x58
    Push(c, c.ebx);  // 00262BE9 push ebx
    c.ebx = R32(c.ebp + 0x8u);  // 00262BEA mov ebx, [ebp+0x08]
    Push(c, c.esi);  // 00262BED push esi
    c.esi = R32(c.eax + 0x2A8u);  // 00262BEE mov esi, [eax+0x2A8]
    ua = c.esi;
    W32(c.esp + 0x50u, 0x0u);  // 00262BF6 mov dword ptr [esp+0x50], 0x00
    if (ua == 0) goto loc_00262C14;  // 00262BFE jz 0x00262C14
    if (R32(c.eax + 0x134u) != 0x4000000u) goto loc_00262C19;  // 00262C0A jnz 0x00262C19
loc_00262C0C:
    c.eax = 0u;  // 00262C0C xor eax, eax
loc_00262C0E:
    c.esi = Pop(c);  // 00262C0E pop esi
    c.ebx = Pop(c);  // 00262C0F pop ebx
    c.esp = c.ebp;  // 00262C10 mov esp, ebp
    c.ebp = Pop(c);  // 00262C12 pop ebp
    return Ret(c);  // 00262C13 ret
loc_00262C14:
    c.esi = 0x11u;  // 00262C14 mov esi, 0x11
loc_00262C19:
    LoadSS(c, 0, R32(c.ebx));  // 00262C19 movss xmm0, dword ptr [ebx]
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00262C1D mov cl, byte ptr [eax]
    ua = (c.ecx & 0xFF); ub = 0x3u;
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00262C22 movss [esp+0x10], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x4u));  // 00262C28 movss xmm0, dword ptr [ebx+0x04]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00262C2D movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(c.ebx + 0x8u));  // 00262C33 movss xmm0, dword ptr [ebx+0x08]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EBB8u));  // 00262C38 addss xmm0, [0x0083EBB8]
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 00262C40 movss [esp+0x18], xmm0
    if (ua != ub) goto loc_00262CBD;  // 00262C46 jnz 0x00262CBD
    c.ecx = R32(c.eax + 0x1A0u);  // 00262C48 mov ecx, [eax+0x1A0]
loc_00262C4E:
    Push(c, 0x0u);  // 00262C4E push 0x00
    Push(c, 0x0u);  // 00262C50 push 0x00
    Push(c, 0x0u);  // 00262C52 push 0x00
    Push(c, 0x0u);  // 00262C54 push 0x00
    Push(c, 0x0u);  // 00262C56 push 0x00
loc_00262C58:
    Push(c, c.esi);  // 00262C58 push esi
    Push(c, c.ecx);  // 00262C59 push ecx
    c.ecx = c.esp + 0x2Cu;  // 00262C5A lea ecx, [esp+0x2C]
    c.edx = c.eax + 0xF0u;  // 00262C5E lea edx, [eax+0xF0]
    Push(c, c.ecx);  // 00262C64 push ecx
    c.eax = c.eax + 0xE0u;  // 00262C65 add eax, 0xE0
    Push(c, c.edx);  // 00262C6A push edx
    Push(c, c.eax);  // 00262C6B push eax
    c.eax = c.esp + 0x48u;  // 00262C6C lea eax, [esp+0x48]
    Push(c, c.eax);  // 00262C70 push eax
    CallAt(c, 0x002E9AF0, 0x00262C76);  // 00262C71 call 0x002E9AF0
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x89u)));  // 00262C76 mov al, byte ptr [esp+0x89]
    c.esp = c.esp + 0x2Cu;  // 00262C7D add esp, 0x2C
    if ((c.eax & 0xFF) == 0) goto loc_00262C0C;  // 00262C82 jz 0x00262C0C
    c.edx = R32(c.esp + 0x50u);  // 00262C84 mov edx, [esp+0x50]
    c.ecx = c.edx;  // 00262C88 mov ecx, edx
    c.ecx = c.ecx & 0xFFFu;  // 00262C8A and ecx, 0xFFF
    c.eax = 0u;  // 00262C90 xor eax, eax
    if (int32_t(c.ecx) >= int32_t(0x540u)) goto loc_00262C0E;  // 00262C98 jnl 0x00262C0E
    c.esi = R32(c.ecx * 8 + 0x97A96Cu);  // 00262C9E mov esi, [ecx*8+0x97A96C]
    c.edx = c.edx >> 12u;  // 00262CA5 shr edx, 0x0C
    if (c.edx != c.esi) goto loc_00262C0E;  // 00262CAA jnz 0x00262C0E
    c.eax = R32(c.ecx * 8 + 0x97A968u);  // 00262CB0 mov eax, [ecx*8+0x97A968]
    c.esi = Pop(c);  // 00262CB7 pop esi
    c.ebx = Pop(c);  // 00262CB8 pop ebx
    c.esp = c.ebp;  // 00262CB9 mov esp, ebp
    c.ebp = Pop(c);  // 00262CBB pop ebp
    return Ret(c);  // 00262CBC ret
loc_00262CBD:
    ua = (c.ecx & 0xFF); ub = 0x1u;
    c.ecx = R32(c.eax + 0x224u);  // 00262CC0 mov ecx, [eax+0x224]
    if (ua != ub) goto loc_00262C4E;  // 00262CC6 jnz 0x00262C4E
    Push(c, 0x0u);  // 00262CC8 push 0x00
    Push(c, 0x0u);  // 00262CCA push 0x00
    Push(c, 0x0u);  // 00262CCC push 0x00
    Push(c, 0x0u);  // 00262CCE push 0x00
    Push(c, 0x1u);  // 00262CD0 push 0x01
    goto loc_00262C58;  // 00262CD2 jmp 0x00262C58
}

// G_MissileTrace (00262CE0)
// a missile's trace (G_LocationalTrace); when it starts solid: inside a surface with flag 0x800 it counts as no hit
// (fraction 1), otherwise fraction 0 and the 4 floats at +0x10 = start - end
void G_MissileTrace(X86Context& c) {
    Push(c, c.ebp);  // 00262CE0 push ebp
    c.ebp = c.esp;  // 00262CE1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00262CE3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00262CE6 sub esp, 0x18
    c.edx = R32(c.ebp + 0x10u);  // 00262CE9 mov edx, [ebp+0x10]
    Push(c, c.ebx);  // 00262CEC push ebx
    c.ebx = R32(c.ebp + 0xCu);  // 00262CED mov ebx, [ebp+0x0C]
    Push(c, c.esi);  // 00262CF0 push esi
    c.esi = R32(c.ebp + 0x8u);  // 00262CF1 mov esi, [ebp+0x08]
    Push(c, 0x0u);  // 00262CF4 push 0x00
    Push(c, c.eax);  // 00262CF6 push eax
    Push(c, c.ecx);  // 00262CF7 push ecx
    Push(c, c.edx);  // 00262CF8 push edx
    Push(c, c.edi);  // 00262CF9 push edi
    Push(c, c.ebx);  // 00262CFA push ebx
    Push(c, c.esi);  // 00262CFB push esi
    CallAt(c, 0x002600C0, 0x00262D01);  // 00262CFC call 0x002600C0
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x3Du)));  // 00262D01 mov al, byte ptr [esi+0x3D]
    c.esp = c.esp + 0x1Cu;  // 00262D04 add esp, 0x1C
    if ((c.eax & 0xFF) == 0) goto loc_00262D62;  // 00262D09 jz 0x00262D62
    c.ecx = R32(c.esi + 0x28u);  // 00262D0B mov ecx, [esi+0x28]
    if ((((c.ecx >> 8) & 0xFF) & 0x8u) != 0) {  // 00262D11 jz 0x00262D2A
        LoadSS(c, 0, R32(0x83EB20u));  // 00262D13 movss xmm0, dword ptr [0x0083EB20]
        W8(c.esi + 0x3Du, uint8_t(0x0u));  // 00262D1B mov byte ptr [esi+0x3D], 0x00
        W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00262D1F movss [esi+0x20], xmm0
        c.esi = Pop(c);  // 00262D24 pop esi
        c.ebx = Pop(c);  // 00262D25 pop ebx
        c.esp = c.ebp;  // 00262D26 mov esp, ebp
        c.ebp = Pop(c);  // 00262D28 pop ebp
        return Ret(c);  // 00262D29 ret
    }
    if ((c.eax & 0xFF) == 0) goto loc_00262D62;  // 00262D2C jz 0x00262D62
    c.xmm[0] = X86Xmm{};  // 00262D2E xorps xmm0, xmm0
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00262D31 movss [esi+0x20], xmm0
    c.xmm[0] = M128(c.edi);  // 00262D36 movaps xmm0, [edi]
    c.xmm[1] = M128(c.ebx);  // 00262D39 movaps xmm1, [ebx]
    SubPs(c.xmm[1], c.xmm[0]);  // 00262D3C subps xmm1, xmm0
    M128(c.esp + 0x10u) = c.xmm[1];  // 00262D3F movaps [esp+0x10], xmm1
    c.eax = R32(c.esp + 0x10u);  // 00262D44 mov eax, [esp+0x10]
    c.ecx = R32(c.esp + 0x14u);  // 00262D48 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x18u);  // 00262D4C mov edx, [esp+0x18]
    c.esi = c.esi + 0x10u;  // 00262D50 add esi, 0x10
    W32(c.esi, c.eax);  // 00262D53 mov [esi], eax
    c.eax = R32(c.esp + 0x1Cu);  // 00262D55 mov eax, [esp+0x1C]
    W32(c.esi + 0x4u, c.ecx);  // 00262D59 mov [esi+0x04], ecx
    W32(c.esi + 0x8u, c.edx);  // 00262D5C mov [esi+0x08], edx
    W32(c.esi + 0xCu, c.eax);  // 00262D5F mov [esi+0x0C], eax
loc_00262D62:
    c.esi = Pop(c);  // 00262D62 pop esi
    c.ebx = Pop(c);  // 00262D63 pop ebx
    c.esp = c.ebp;  // 00262D64 mov esp, ebp
    c.ebp = Pop(c);  // 00262D66 pop ebp
    return Ret(c);  // 00262D67 ret
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(000265A0) { decomp::exact::G_NotifyWithEntity(ctx); }
DECOMP_FUNC(0024AC50) { decomp::exact::G_RunThink(ctx); }
DECOMP_FUNC(0024BA60) { decomp::exact::G_ClientInOpenVehicle(ctx); }
DECOMP_FUNC(0024BB30) { decomp::exact::G_GetPlayerTurret(ctx); }
DECOMP_FUNC(0024BC00) { decomp::exact::Vehicle_ClearEntityRefs(ctx); }
DECOMP_FUNC(0024BC70) { decomp::exact::Vehicle_ResetPool(ctx); }
DECOMP_FUNC(0024C2C0) { decomp::exact::Vehicle_FindCollmap(ctx); }
DECOMP_FUNC(0024C330) { decomp::exact::Vehicle_FromEntityHandle(ctx); }
DECOMP_FUNC(0024CAB0) { decomp::exact::EntityList_Remove(ctx); }
DECOMP_FUNC(002600C0) { decomp::exact::G_LocationalTrace(ctx); }
DECOMP_FUNC(002601A0) { decomp::exact::G_TraceCapsule(ctx); }
DECOMP_FUNC(002601E0) { decomp::exact::G_Trace(ctx); }
DECOMP_FUNC(00262BE0) { decomp::exact::G_TestEntityPosition(ctx); }
DECOMP_FUNC(00262CE0) { decomp::exact::G_MissileTrace(ctx); }
