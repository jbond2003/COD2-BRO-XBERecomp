// script / BUCHHOLZ mission section, agent 2 round 37: buchholz level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_buchholz_SetCutsceneModels (007603C0): calls the script interface's GScr_FindZone ("buchholz_Cutscene"), the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, the script interface's GScr_SetModel ("c_delaneur2_lod0"), the script interface's GScr_SetModel ("c_schmiteur3_lod0"), the script interface's GScr_SetModel ("c_kellyeur2_lod0"), the script interface's GScr_SetModel ("c_brookeur2_lod0"), Scr_WaitFrames; in an SEH frame, its script strings released
void BroLvl_buchholz_SetCutsceneModels(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007603C0 push 0xFFFFFFFF
    Push(c, 0x3679F8u);  // 007603C2 push 0x3679F8
    c.eax = R32(c.fs_base);  // 007603C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007603CD push eax
    W32(c.fs_base, c.esp);  // 007603CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007603D5 sub esp, 0x08
    Push(c, c.esi);  // 007603D8 push esi
    Push(c, c.edi);  // 007603D9 push edi
    Push(c, 0x820644u);  // 007603DA push 0x820644
    c.ecx = c.esp + 0xCu;  // 007603DF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007603E8);  // 007603E3 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007603E8 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007603EC push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 007603ED mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x922494u), 0x007603FB);  // 007603F5 call [0x00922494]
    c.edi = c.edi | 0xFFFFFFFFu;  // 007603FB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x4u;  // 007603FE add esp, 0x04
    c.ecx = c.esp + 0x8u;  // 00760401 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00760405 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 00760407 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00760410);  // 0076040B call 0x0011D640
    Push(c, 0x0u);  // 00760410 push 0x00
    Push(c, c.esi);  // 00760412 push esi
    CallAt(c, R32(0x9224A4u), 0x00760419);  // 00760413 call [0x009224A4]
    Push(c, c.esi);  // 00760419 push esi
    CallAt(c, 0x0011E780, 0x0076041F);  // 0076041A call 0x0011E780
    c.esp = c.esp + 0xCu;  // 0076041F add esp, 0x0C
    Push(c, 0x820630u);  // 00760422 push 0x820630
    c.ecx = c.esp + 0xCu;  // 00760427 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00760430);  // 0076042B call 0x0011EB50
    c.ecx = R32(0x922078u);  // 00760430 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x870u);  // 00760436 mov eax, [ecx+0x870]
    Push(c, c.esi);  // 0076043C push esi
    c.edx = c.esp + 0xCu;  // 0076043D lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00760441 push edx
    Push(c, c.eax);  // 00760442 push eax
    W32(c.esp + 0x24u, 0x1u);  // 00760443 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x922548u), 0x00760451);  // 0076044B call [0x00922548]
    c.esp = c.esp + 0xCu;  // 00760451 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00760454 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00760458 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x00760461);  // 0076045C call 0x0011D640
    Push(c, 0x82061Cu);  // 00760461 push 0x82061C
    c.ecx = c.esp + 0xCu;  // 00760466 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0076046F);  // 0076046A call 0x0011EB50
    c.eax = R32(0x922078u);  // 0076046F mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x8D0u);  // 00760474 mov eax, [eax+0x8D0]
    Push(c, c.esi);  // 0076047A push esi
    c.ecx = c.esp + 0xCu;  // 0076047B lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0076047F push ecx
    Push(c, c.eax);  // 00760480 push eax
    W32(c.esp + 0x24u, 0x2u);  // 00760481 mov dword ptr [esp+0x24], 0x02
    CallAt(c, R32(0x922548u), 0x0076048F);  // 00760489 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076048F add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 00760492 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 00760496 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0076049F);  // 0076049A call 0x0011D640
    Push(c, 0x820608u);  // 0076049F push 0x820608
    c.ecx = c.esp + 0xCu;  // 007604A4 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x007604AD);  // 007604A8 call 0x0011EB50
    c.edx = R32(0x922078u);  // 007604AD mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x868u);  // 007604B3 mov eax, [edx+0x868]
    Push(c, c.esi);  // 007604B9 push esi
    c.ecx = c.esp + 0xCu;  // 007604BA lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 007604BE push ecx
    Push(c, c.eax);  // 007604BF push eax
    W32(c.esp + 0x24u, 0x3u);  // 007604C0 mov dword ptr [esp+0x24], 0x03
    CallAt(c, R32(0x922548u), 0x007604CE);  // 007604C8 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 007604CE add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 007604D1 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 007604D5 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x007604DE);  // 007604D9 call 0x0011D640
    Push(c, 0x8205F4u);  // 007604DE push 0x8205F4
    c.ecx = c.esp + 0x10u;  // 007604E3 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007604EC);  // 007604E7 call 0x0011EB50
    c.edx = R32(0x922078u);  // 007604EC mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x874u);  // 007604F2 mov eax, [edx+0x874]
    Push(c, c.esi);  // 007604F8 push esi
    c.ecx = c.esp + 0x10u;  // 007604F9 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007604FD push ecx
    W32(c.esp + 0x20u, 0x4u);  // 007604FE mov dword ptr [esp+0x20], 0x04
    Push(c, c.eax);  // 00760506 push eax
    CallAt(c, R32(0x922548u), 0x0076050D);  // 00760507 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076050D add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00760510 lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.edi);  // 00760514 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0076051D);  // 00760518 call 0x0011D640
    Push(c, 0x0u);  // 0076051D push 0x00
    CallAt(c, 0x0011E540, 0x00760524);  // 0076051F call 0x0011E540
    c.ecx = R32(c.esp + 0x14u);  // 00760524 mov ecx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 00760528 add esp, 0x04
    c.edi = Pop(c);  // 0076052B pop edi
    c.esi = Pop(c);  // 0076052C pop esi
    W32(c.fs_base, c.ecx);  // 0076052D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00760534 add esp, 0x14
    return Ret(c);  // 00760537 ret
}

// BroLvl_buchholz_EndOn_QueueNotify (00762E20): calls the script interface's Scr_EndOn, the script interface's Scr_QueueNotify, the script interface's Scr_EndOn, the script interface's GScr_GetTime (2 times), Scr_Wait (2 times) (notify hash 0xFFFFFFFF); in an SEH frame, its script strings released
void BroLvl_buchholz_EndOn_QueueNotify(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00762E20 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00762E26 push 0xFFFFFFFF
    Push(c, 0x367C16u);  // 00762E28 push 0x367C16
    Push(c, c.eax);  // 00762E2D push eax
    W32(c.fs_base, c.esp);  // 00762E2E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00762E35 push esi
    c.ecx = R32(c.esp + 0x38u);  // 00762E36 mov ecx, [esp+0x38]
    ua = c.ecx; ub = R32(0x922EB4u);
    W32(c.esp + 0xCu, 0x0u);  // 00762E40 mov dword ptr [esp+0x0C], 0x00
    if (ua == ub) goto loc_00762E67;  // 00762E48 jz 0x00762E67
    c.eax = R32(0x922078u);  // 00762E4A mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762E51 jz 0x00762E58
        c.eax = c.eax + 0x4u;  // 00762E53 add eax, 0x04
        goto loc_00762E5A;  // 00762E56 jmp 0x00762E5A
    }
    c.eax = 0u;  // 00762E58 xor eax, eax
loc_00762E5A:
    c.eax = R32(c.eax);  // 00762E5A mov eax, [eax]
    Push(c, c.ecx);  // 00762E5C push ecx
    Push(c, c.eax);  // 00762E5D push eax
    CallAt(c, R32(0x922188u), 0x00762E64);  // 00762E5E call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762E64 add esp, 0x08
loc_00762E67:
    c.esi = R32(c.esp + 0x34u);  // 00762E67 mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_00762EAD;  // 00762E71 jz 0x00762EAD
    c.eax = R32(0x922078u);  // 00762E73 mov eax, [0x00922078]
    if (c.eax != 0) {  // 00762E7A jz 0x00762E81
        c.eax = c.eax + 0x4u;  // 00762E7C add eax, 0x04
        goto loc_00762E83;  // 00762E7F jmp 0x00762E83
    }
    c.eax = 0u;  // 00762E81 xor eax, eax
loc_00762E83:
    c.eax = R32(c.eax);  // 00762E83 mov eax, [eax]
    Push(c, c.esi);  // 00762E85 push esi
    Push(c, c.eax);  // 00762E86 push eax
    CallAt(c, R32(0x9221A4u), 0x00762E8D);  // 00762E87 call [0x009221A4]
    c.eax = R32(0x922078u);  // 00762E8D mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00762E92 add esp, 0x08
    if (c.eax != 0) {  // 00762E97 jz 0x00762E9E
        c.eax = c.eax + 0x4u;  // 00762E99 add eax, 0x04
        goto loc_00762EA0;  // 00762E9C jmp 0x00762EA0
    }
    c.eax = 0u;  // 00762E9E xor eax, eax
loc_00762EA0:
    c.eax = R32(c.eax);  // 00762EA0 mov eax, [eax]
    Push(c, c.esi);  // 00762EA2 push esi
    Push(c, c.eax);  // 00762EA3 push eax
    CallAt(c, R32(0x922188u), 0x00762EAA);  // 00762EA4 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00762EAA add esp, 0x08
loc_00762EAD:
    c.ecx = R32(c.esp + 0x3Cu);  // 00762EAD mov ecx, [esp+0x3C]
    W32(c.esp + 0x38u, c.ecx);  // 00762EB1 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00762EB5 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 00762EC2 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00762F70;  // 00762EC6 jnp 0x00762F70
    W32(c.esp + 0x38u, c.ecx);  // 00762ECC mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 00762ED0 movss xmm0, dword ptr [esp+0x38]
    c.xmm[0].f[0] = MulSS(c.xmm[0].f[0], F(0x83EB9Cu));  // 00762ED6 mulss xmm0, [0x0083EB9C]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00762EDE movss [esp+0x38], xmm0
    CallAt(c, R32(0x9223C4u), 0x00762EEA);  // 00762EE4 call [0x009223C4]
    c.ecx = R32(c.esp + 0x38u);  // 00762EEA mov ecx, [esp+0x38]
    W32(c.esp + 0x38u, c.ecx);  // 00762EEE mov [esp+0x38], ecx
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00762EF2 cvtsi2ss xmm0, eax
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(c.esp + 0x38u));  // 00762EF6 addss xmm0, [esp+0x38]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00762EFC movss [esp+0x38], xmm0
    c.edx = R32(c.esp + 0x38u);  // 00762F02 mov edx, [esp+0x38]
    W32(c.esp + 0x38u, c.edx);  // 00762F06 mov [esp+0x38], edx
    c.ebx = c.ebx;  // 00762F0A lea ebx, [ebx]
loc_00762F10:
    CallAt(c, R32(0x9223C4u), 0x00762F16);  // 00762F10 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0x38u));  // 00762F16 movss xmm1, dword ptr [esp+0x38]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00762F1C cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 00762F23 jbe 0x00762F2C
        c.eax = 0x1u;  // 00762F25 mov eax, 0x01
        goto loc_00762F2E;  // 00762F2A jmp 0x00762F2E
    }
    c.eax = 0u;  // 00762F2C xor eax, eax
loc_00762F2E:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00762F2E cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 00762F39 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 00762F3D jnp 0x00762F4B
        Push(c, 0x0u);  // 00762F3F push 0x00
        CallAt(c, 0x0011E4F0, 0x00762F46);  // 00762F41 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00762F46 add esp, 0x04
        goto loc_00762F10;  // 00762F49 jmp 0x00762F10
    }
    c.ecx = c.esp + 0x24u;  // 00762F4B lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00762F4F mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00762F5C);  // 00762F57 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00762F5C mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00762F60 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00762F67 pop esi
    c.esp = c.esp + 0xCu;  // 00762F68 add esp, 0x0C
    return Ret(c);  // 00762F6B ret
loc_00762F70:
    Push(c, 0x0u);  // 00762F70 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762F77);  // 00762F72 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762F77 add esp, 0x04
    goto loc_00762F70;  // 00762F7A jmp 0x00762F70
}

// BroLvl_buchholz_WaitTill_IsSet_2F68C7A5 (00764880): calls Scr_WaitTill, ScrField_IsSet_2F68C7A5, ScrField_mgturret, the script interface's GScr_Delete, PtrArray_RemoveValue, ScrField_Slot_D70ABFB1, the script interface's GScr_PlaySound, the script interface's Scr_QueueNotify, the script interface's GScr_Vehicle_ClearTurretTarget, ScrField_Slot_CC2BACA1, the script interface's GScr_PlaySound, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, Scr_Wait, ScrField_Slot_D6EAFAD9, the script interface's GScr_SetModel, Scr_Wait, Scr_WaitTill, the script interface's GScr_DisconnectPaths, the script interface's GScr_Vehicle_Kill (notify hashes 0x10A95EAE, 0x44834000, 0x40400000, 0x3E800000, 0x3DCCCCCD, 0x3E99999A)
void BroLvl_buchholz_WaitTill_IsSet_2F68C7A5(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00764880 sub esp, 0x18
    Push(c, c.esi);  // 00764883 push esi
    c.esi = R32(c.esp + 0x20u);  // 00764884 mov esi, [esp+0x20]
    c.eax = 0x6730AE8u;  // 00764888 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0076488D push eax
    Push(c, c.ecx);  // 0076488E push ecx
    c.eax = c.esp;  // 0076488F mov eax, esp
    W32(c.eax, c.esi);  // 00764891 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00764898);  // 00764893 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00764898 add esp, 0x04
    c.eax = c.esp;  // 0076489B mov eax, esp
    W32(c.eax, c.esi);  // 0076489D mov [eax], esi
    c.eax = c.esp + 0x24u;  // 0076489F lea eax, [esp+0x24]
    Push(c, c.eax);  // 007648A3 push eax
    CallAt(c, 0x0012D900, 0x007648A9);  // 007648A4 call 0x0012D900
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 007648A9 mov al, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 007648AB add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 007648B0 jz 0x007648C8
        Push(c, c.ecx);  // 007648B2 push ecx
        c.eax = c.esp;  // 007648B3 mov eax, esp
        W32(c.eax, c.esi);  // 007648B5 mov [eax], esi
        CallAt(c, 0x0012D8B0, 0x007648BC);  // 007648B7 call 0x0012D8B0
        c.eax = R32(c.eax);  // 007648BC mov eax, [eax]
        Push(c, c.eax);  // 007648BE push eax
        CallAt(c, R32(0x922540u), 0x007648C5);  // 007648BF call [0x00922540]
        c.esp = c.esp + 0x8u;  // 007648C5 add esp, 0x08
    }
    c.ecx = R32(0x922078u);  // 007648C8 mov ecx, [0x00922078]
    c.eax = R32(c.ecx + 0x4E4u);  // 007648CE mov eax, [ecx+0x4E4]
    if (c.eax != 0) {  // 007648D6 jz 0x007648F2
        Push(c, c.ecx);  // 007648D8 push ecx
        c.eax = c.esp;  // 007648D9 mov eax, esp
        W32(c.eax, c.esi);  // 007648DB mov [eax], esi
        c.edx = R32(0x922078u);  // 007648DD mov edx, [0x00922078]
        c.edx = c.edx + 0x4E0u;  // 007648E3 add edx, 0x4E0
        Push(c, c.edx);  // 007648E9 push edx
        CallAt(c, 0x0019BA60, 0x007648EF);  // 007648EA call 0x0019BA60
        c.esp = c.esp + 0x8u;  // 007648EF add esp, 0x08
    }
    Push(c, c.ecx);  // 007648F2 push ecx
    c.eax = c.esp;  // 007648F3 mov eax, esp
    W32(c.eax, c.esi);  // 007648F5 mov [eax], esi
    CallAt(c, 0x0012E570, 0x007648FC);  // 007648F7 call 0x0012E570
    Push(c, 0x0u);  // 007648FC push 0x00
    Push(c, 0x0u);  // 007648FE push 0x00
    Push(c, 0x0u);  // 00764900 push 0x00
    Push(c, c.eax);  // 00764902 push eax
    Push(c, c.esi);  // 00764903 push esi
    CallAt(c, R32(0x9221DCu), 0x0076490A);  // 00764904 call [0x009221DC]
    Push(c, 0x10A95EAEu);  // 0076490A push 0x10A95EAE
    Push(c, c.esi);  // 0076490F push esi
    CallAt(c, R32(0x9221A4u), 0x00764916);  // 00764910 call [0x009221A4]
    Push(c, c.esi);  // 00764916 push esi
    CallAt(c, R32(0x9228D0u), 0x0076491D);  // 00764917 call [0x009228D0]
    c.esp = c.esp + 0x20u;  // 0076491D add esp, 0x20
    c.eax = c.esp;  // 00764920 mov eax, esp
    W32(c.eax, c.esi);  // 00764922 mov [eax], esi
    CallAt(c, 0x0012BC60, 0x00764929);  // 00764924 call 0x0012BC60
    Push(c, 0x0u);  // 00764929 push 0x00
    Push(c, 0x0u);  // 0076492B push 0x00
    Push(c, 0x0u);  // 0076492D push 0x00
    Push(c, c.eax);  // 0076492F push eax
    Push(c, c.esi);  // 00764930 push esi
    CallAt(c, R32(0x9221DCu), 0x00764937);  // 00764931 call [0x009221DC]
    c.eax = c.esp + 0x28u;  // 00764937 lea eax, [esp+0x28]
    Push(c, c.esi);  // 0076493B push esi
    Push(c, c.eax);  // 0076493C push eax
    CallAt(c, R32(0x922B20u), 0x00764943);  // 0076493D call [0x00922B20]
    c.ecx = R32(c.eax);  // 00764943 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 00764945 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 00764949 mov edx, [eax+0x04]
    Push(c, 0x44834000u);  // 0076494C push 0x44834000
    c.ecx = c.esp + 0x28u;  // 00764951 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00764955 push ecx
    W32(c.esp + 0x30u, c.edx);  // 00764956 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 0076495A mov eax, [eax+0x08]
    Push(c, 0x40400000u);  // 0076495D push 0x40400000
    Push(c, 0x3E800000u);  // 00764962 push 0x3E800000
    W32(c.esp + 0x3Cu, c.eax);  // 00764967 mov [esp+0x3C], eax
    CallAt(c, R32(0x922444u), 0x00764971);  // 0076496B call [0x00922444]
    Push(c, 0x3DCCCCCDu);  // 00764971 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0076497B);  // 00764976 call 0x0011E4F0
    c.esp = c.esp + 0x30u;  // 0076497B add esp, 0x30
    c.eax = c.esp;  // 0076497E mov eax, esp
    W32(c.eax, c.esi);  // 00764980 mov [eax], esi
    CallAt(c, 0x0012CF80, 0x00764987);  // 00764982 call 0x0012CF80
    Push(c, 0x0u);  // 00764987 push 0x00
    Push(c, c.eax);  // 00764989 push eax
    Push(c, c.esi);  // 0076498A push esi
    CallAt(c, R32(0x922548u), 0x00764991);  // 0076498B call [0x00922548]
    Push(c, 0x3E99999Au);  // 00764991 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x0076499B);  // 00764996 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 0076499B add esp, 0x14
    c.eax = 0x485DE552u;  // 0076499E mov eax, 0x485DE552
    Push(c, c.eax);  // 007649A3 push eax
    Push(c, c.ecx);  // 007649A4 push ecx
    c.eax = c.esp;  // 007649A5 mov eax, esp
    W32(c.eax, c.esi);  // 007649A7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x007649AE);  // 007649A9 call 0x0011E570
    Push(c, c.esi);  // 007649AE push esi
    CallAt(c, R32(0x922570u), 0x007649B5);  // 007649AF call [0x00922570]
    Push(c, c.esi);  // 007649B5 push esi
    CallAt(c, R32(0x92289Cu), 0x007649BC);  // 007649B6 call [0x0092289C]
    c.esp = c.esp + 0x10u;  // 007649BC add esp, 0x10
    c.esi = Pop(c);  // 007649BF pop esi
    c.esp = c.esp + 0x18u;  // 007649C0 add esp, 0x18
    return Ret(c);  // 007649C3 ret
}

// BroLvl_buchholz_PlayerSetInt_58c_SpawnScriptOrigin_BUC_E12L01_TAN_ThatsItFor (00766C00): calls the script interface's GScr_PlayerSetInt_58c, BroLvl_buchholz_SpawnScriptOrigin, the script interface's GScr_PlaySoundWithNotify ("BUC_E12L01_TAN_ThatsItFor"), Scr_WaitTill, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; in an SEH frame, its script strings released
void BroLvl_buchholz_PlayerSetInt_58c_SpawnScriptOrigin_BUC_E12L01_TAN_ThatsItFor(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00766C00 push 0xFFFFFFFF
    Push(c, 0x367EFAu);  // 00766C02 push 0x367EFA
    c.eax = R32(c.fs_base);  // 00766C07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00766C0D push eax
    W32(c.fs_base, c.esp);  // 00766C0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00766C15 push ecx
    c.eax = R32(0x92208Cu);  // 00766C16 mov eax, [0x0092208C]
    Push(c, c.esi);  // 00766C1B push esi
    Push(c, 0x1u);  // 00766C1C push 0x01
    Push(c, c.eax);  // 00766C1E push eax
    CallAt(c, R32(0x922844u), 0x00766C25);  // 00766C1F call [0x00922844]
    c.eax = R32(0x922078u);  // 00766C25 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00766C2A add esp, 0x08
    if (c.eax != 0) {  // 00766C2F jz 0x00766C36
        c.ecx = c.eax + 0x4u;  // 00766C31 lea ecx, [eax+0x04]
        goto loc_00766C38;  // 00766C34 jmp 0x00766C38
    }
    c.ecx = 0u;  // 00766C36 xor ecx, ecx
loc_00766C38:
    LoadSS(c, 0, R32(0x83EB24u));  // 00766C38 movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 00766C40 push ecx
    c.eax = c.esp;  // 00766C41 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00766C43 mov [esp+0x08], esp
    Push(c, c.ecx);  // 00766C47 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00766C48 movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00766C4C mov ecx, [ecx]
    c.eax = c.esp;  // 00766C4E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00766C50 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00766C54 mov [eax], ecx
    CallAt(c, 0x00765510, 0x00766C5B);  // 00766C56 call 0x00765510
    c.esp = c.esp + 0x8u;  // 00766C5B add esp, 0x08
    Push(c, 0x8207D4u);  // 00766C5E push 0x8207D4
    c.ecx = c.esp + 0x8u;  // 00766C63 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00766C6C);  // 00766C67 call 0x0011EB50
    c.eax = R32(0x92208Cu);  // 00766C6C mov eax, [0x0092208C]
    Push(c, 0x0u);  // 00766C71 push 0x00
    Push(c, 0xF7458E42u);  // 00766C73 push 0xF7458E42
    c.edx = c.esp + 0xCu;  // 00766C78 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00766C7C push edx
    Push(c, c.eax);  // 00766C7D push eax
    W32(c.esp + 0x20u, 0x0u);  // 00766C7E mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x00766C8C);  // 00766C86 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00766C8C add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00766C8F lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00766C93 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00766CA0);  // 00766C9B call 0x0011D640
    c.eax = 0xF7458E42u;  // 00766CA0 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00766CA5 push eax
    Push(c, c.ecx);  // 00766CA6 push ecx
    c.ecx = R32(0x92208Cu);  // 00766CA7 mov ecx, [0x0092208C]
    c.eax = c.esp;  // 00766CAD mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00766CAF mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00766CB3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00766CBA);  // 00766CB5 call 0x0011E570
    Push(c, 0x40000000u);  // 00766CBA push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00766CC4);  // 00766CBF call 0x0011E4F0
    c.eax = R32(0x922078u);  // 00766CC4 mov eax, [0x00922078]
    c.esp = c.esp + 0xCu;  // 00766CC9 add esp, 0x0C
    if (c.eax != 0) {  // 00766CCE jz 0x00766CD5
        c.eax = c.eax + 0x4u;  // 00766CD0 add eax, 0x04
        goto loc_00766CD7;  // 00766CD3 jmp 0x00766CD7
    }
    c.eax = 0u;  // 00766CD5 xor eax, eax
loc_00766CD7:
    c.esi = R32(c.eax);  // 00766CD7 mov esi, [eax]
    Push(c, 0xCu);  // 00766CD9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00766CE1);  // 00766CDB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00766CE1 add esp, 0x04
    if (c.eax != 0) {  // 00766CE6 jz 0x00766CFA
        W32(c.eax, 0x7F5BA0u);  // 00766CE8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x760950u);  // 00766CEE mov dword ptr [eax+0x04], 0x760950
        W32(c.eax + 0x8u, c.esi);  // 00766CF5 mov [eax+0x08], esi
        goto loc_00766CFC;  // 00766CF8 jmp 0x00766CFC
    }
    c.eax = 0u;  // 00766CFA xor eax, eax
loc_00766CFC:
    Push(c, 0x0u);  // 00766CFC push 0x00
    Push(c, c.eax);  // 00766CFE push eax
    Push(c, c.esi);  // 00766CFF push esi
    Push(c, 0x0u);  // 00766D00 push 0x00
    Push(c, 0x0u);  // 00766D02 push 0x00
    Push(c, 0x0u);  // 00766D04 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00766D0C);  // 00766D06 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 00766D0C mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 00766D10 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00766D13 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00766D1A pop esi
    c.esp = c.esp + 0x10u;  // 00766D1B add esp, 0x10
    return Ret(c);  // 00766D1E ret
}

// BroLvl_buchholz_Ev3CoWaitForTank (00768A00): calls the script interface's Scr_QueueNotify, BroLvl_buchholz_SetObjectiveDone, BroLvl_buchholz_GetNodeByTargetname ("ev3_co_wait_for_tank"), BroLvl_buchholz_SetSightFlagsAndFloat18, BroLvl_buchholz_GetEntArrayFirst ("event3_flak1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("BUC_ADDL06_DEL_Sergeantt") (notify hashes 0xFFFFFFFF, 0xEF373E06, 0x40000000, 0xF7458E42); sets to 1 the byte +0x990 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev3CoWaitForTank(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00768A00 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00768A06 push 0xFFFFFFFF
    Push(c, 0x368084u);  // 00768A08 push 0x368084
    Push(c, c.eax);  // 00768A0D push eax
    c.eax = R32(0x922078u);  // 00768A0E mov eax, [0x00922078]
    W32(c.fs_base, c.esp);  // 00768A13 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00768A1A sub esp, 0x0C
    W8(c.eax + 0x990u, uint8_t(0x1u));  // 00768A1D mov byte ptr [eax+0x990], 0x01
    c.eax = R32(0x922078u);  // 00768A24 mov eax, [0x00922078]
    ua = c.eax;
    Push(c, c.esi);  // 00768A2B push esi
    Push(c, c.edi);  // 00768A2C push edi
    if (ua != 0) {  // 00768A2D jz 0x00768A34
        c.eax = c.eax + 0x4u;  // 00768A2F add eax, 0x04
        goto loc_00768A36;  // 00768A32 jmp 0x00768A36
    }
    c.eax = 0u;  // 00768A34 xor eax, eax
loc_00768A36:
    c.eax = R32(c.eax);  // 00768A36 mov eax, [eax]
    Push(c, 0xEF373E06u);  // 00768A38 push 0xEF373E06
    Push(c, c.eax);  // 00768A3D push eax
    CallAt(c, R32(0x9221A4u), 0x00768A44);  // 00768A3E call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 00768A44 add esp, 0x04
    c.eax = c.esp;  // 00768A47 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00768A49 mov [esp+0x10], esp
    W32(c.eax, 0x2u);  // 00768A4D mov dword ptr [eax], 0x02
    CallAt(c, 0x00760280, 0x00768A58);  // 00768A53 call 0x00760280
    c.ecx = c.esp;  // 00768A58 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00768A5A mov [esp+0x10], esp
    Push(c, 0x8209F8u);  // 00768A5E push 0x8209F8
    CallAt(c, 0x0011EB50, 0x00768A68);  // 00768A63 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 00768A68 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00768A6C push ecx
    CallAt(c, 0x00764EB0, 0x00768A72);  // 00768A6D call 0x00764EB0
    c.edx = R32(c.eax);  // 00768A72 mov edx, [eax]
    c.esp = c.esp + 0x8u;  // 00768A74 add esp, 0x08
    Push(c, c.edx);  // 00768A77 push edx
    Push(c, c.ecx);  // 00768A78 push ecx
    c.ecx = R32(0x922078u);  // 00768A79 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x870u);  // 00768A7F mov edx, [ecx+0x870]
    c.eax = c.esp;  // 00768A85 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00768A87 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00768A8B mov [eax], edx
    CallAt(c, 0x00766BA0, 0x00768A92);  // 00768A8D call 0x00766BA0
    c.xmm[0] = X86Xmm{};  // 00768A92 xorps xmm0, xmm0
    c.esp = c.esp + 0x4u;  // 00768A95 add esp, 0x04
    c.ecx = c.esp;  // 00768A98 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00768A9A mov [esp+0x14], esp
    Push(c, 0x7FF624u);  // 00768A9E push 0x7FF624
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00768AA3 movss [esp+0x14], xmm0
    CallAt(c, 0x0011EB50, 0x00768AAE);  // 00768AA9 call 0x0011EB50
    c.eax = c.esp + 0x14u;  // 00768AAE lea eax, [esp+0x14]
    Push(c, c.eax);  // 00768AB2 push eax
    CallAt(c, 0x00764E40, 0x00768AB8);  // 00768AB3 call 0x00764E40
    c.esi = R32(0x92208Cu);  // 00768AB8 mov esi, [0x0092208C]
    Push(c, 0x1Cu);  // 00768ABE push 0x1C
    c.edi = c.eax;  // 00768AC0 mov edi, eax
    CallAt(c, R32(0x922928u), 0x00768AC8);  // 00768AC2 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 00768AC8 add esp, 0x0C
    if (c.eax != 0) {  // 00768ACD jz 0x00768AF8
        c.edx = R32(c.esp + 0xCu);  // 00768ACF mov edx, [esp+0x0C]
        W32(c.eax, 0x8205A8u);  // 00768AD3 mov dword ptr [eax], 0x8205A8
        W32(c.eax + 0x4u, 0x765320u);  // 00768AD9 mov dword ptr [eax+0x04], 0x765320
        W32(c.eax + 0x8u, c.esi);  // 00768AE0 mov [eax+0x08], esi
        c.ecx = R32(c.edi);  // 00768AE3 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 00768AE5 mov [eax+0x0C], ecx
        c.ecx = 0x32404550u;  // 00768AE8 mov ecx, 0x32404550
        W32(c.eax + 0x10u, c.ecx);  // 00768AED mov [eax+0x10], ecx
        W32(c.eax + 0x14u, c.ecx);  // 00768AF0 mov [eax+0x14], ecx
        W32(c.eax + 0x18u, c.edx);  // 00768AF3 mov [eax+0x18], edx
        goto loc_00768AFA;  // 00768AF6 jmp 0x00768AFA
    }
    c.eax = 0u;  // 00768AF8 xor eax, eax
loc_00768AFA:
    Push(c, 0x0u);  // 00768AFA push 0x00
    Push(c, c.eax);  // 00768AFC push eax
    Push(c, c.esi);  // 00768AFD push esi
    Push(c, 0x0u);  // 00768AFE push 0x00
    Push(c, 0x0u);  // 00768B00 push 0x00
    Push(c, 0x0u);  // 00768B02 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00768B0A);  // 00768B04 call [0x0092216C]
    Push(c, 0x40000000u);  // 00768B0A push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00768B14);  // 00768B0F call 0x0011E4F0
    c.eax = R32(0x922078u);  // 00768B14 mov eax, [0x00922078]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x991u)));  // 00768B19 mov cl, byte ptr [eax+0x991]
    c.esp = c.esp + 0x1Cu;  // 00768B1F add esp, 0x1C
    if ((c.ecx & 0xFF) == 0) {  // 00768B24 jnz 0x00768B6F
        Push(c, 0x8209DCu);  // 00768B26 push 0x8209DC
        c.ecx = c.esp + 0xCu;  // 00768B2B lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x00768B34);  // 00768B2F call 0x0011EB50
        c.ecx = R32(0x922078u);  // 00768B34 mov ecx, [0x00922078]
        c.eax = R32(c.ecx + 0x870u);  // 00768B3A mov eax, [ecx+0x870]
        Push(c, 0x0u);  // 00768B40 push 0x00
        Push(c, 0xF7458E42u);  // 00768B42 push 0xF7458E42
        c.edx = c.esp + 0x10u;  // 00768B47 lea edx, [esp+0x10]
        Push(c, c.edx);  // 00768B4B push edx
        Push(c, c.eax);  // 00768B4C push eax
        W32(c.esp + 0x2Cu, 0x0u);  // 00768B4D mov dword ptr [esp+0x2C], 0x00
        CallAt(c, R32(0x92220Cu), 0x00768B5B);  // 00768B55 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 00768B5B add esp, 0x10
        c.ecx = c.esp + 0x8u;  // 00768B5E lea ecx, [esp+0x08]
        W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00768B62 mov dword ptr [esp+0x1C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00768B6F);  // 00768B6A call 0x0011D640
    }
    c.eax = R32(c.esp + 0x24u);  // 00768B6F mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x14u);  // 00768B73 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 00768B77 pop edi
    W32(c.eax, 0x0u);  // 00768B78 mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00768B7E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00768B85 pop esi
    c.esp = c.esp + 0x18u;  // 00768B86 add esp, 0x18
    return Ret(c);  // 00768B89 ret
}

// BroLvl_buchholz_Ev4Mg42Nest2 (0076E470): calls BroLvl_buchholz_SpawnedEntsLoop ("ev4_mg42_guy2"), BroLvl_buchholz_GetEntArrayFirst ("ev4_mg42nest2"), BroLvl_buchholz_ShermanFireAtTarget, BroLvl_buchholz_GetEntArrayFirst ("ev4_mg42nest2_gun"), the script interface's GScr_Delete, BroLvl_buchholz_GetEntArrayFirst ("ev4_mg42nest2_sandbags"), the script interface's GScr_SetModel ("p_mil_sandbags_curved01_snow_d"), the script interface's Scr_QueueNotify (2 times) (notify hashes 0xFFFFFFFF, 0x7F0521E6, 0x80FD56D5); sets to 1 the byte +0x8A6 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev4Mg42Nest2(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0076E470 push 0xFFFFFFFF
    Push(c, 0x3685C3u);  // 0076E472 push 0x3685C3
    c.eax = R32(c.fs_base);  // 0076E477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076E47D push eax
    W32(c.fs_base, c.esp);  // 0076E47E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0076E485 sub esp, 0x0C
    Push(c, c.ecx);  // 0076E488 push ecx
    c.ecx = c.esp;  // 0076E489 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076E48B mov [esp+0x08], esp
    Push(c, 0x820DD0u);  // 0076E48F push 0x820DD0
    CallAt(c, 0x0011EB50, 0x0076E499);  // 0076E494 call 0x0011EB50
    CallAt(c, 0x0076DCC0, 0x0076E49E);  // 0076E499 call 0x0076DCC0
    c.ecx = c.esp;  // 0076E49E mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0076E4A0 mov [esp+0x08], esp
    Push(c, 0x820DC0u);  // 0076E4A4 push 0x820DC0
    CallAt(c, 0x0011EB50, 0x0076E4AE);  // 0076E4A9 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 0076E4AE lea eax, [esp+0x08]
    Push(c, c.eax);  // 0076E4B2 push eax
    CallAt(c, 0x00764E40, 0x0076E4B8);  // 0076E4B3 call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0076E4B8 add esp, 0x04
    c.eax = c.esp;  // 0076E4BB mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076E4BD mov byte ptr [eax], 0x01
    W32(c.esp + 0xCu, c.esp);  // 0076E4C0 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 0076E4C4 push ecx
    c.eax = c.esp;  // 0076E4C5 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076E4C7 mov byte ptr [eax], 0x01
    W32(c.esp + 0x10u, c.esp);  // 0076E4CA mov [esp+0x10], esp
    Push(c, c.ecx);  // 0076E4CE push ecx
    c.eax = c.esp;  // 0076E4CF mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0076E4D1 mov byte ptr [eax], 0x01
    W32(c.esp + 0x14u, c.esp);  // 0076E4D4 mov [esp+0x14], esp
    Push(c, c.ecx);  // 0076E4D8 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0076E4D9 mov ecx, [esp+0x14]
    c.eax = c.esp;  // 0076E4DD mov eax, esp
    W32(c.eax, c.ecx);  // 0076E4DF mov [eax], ecx
    c.edx = R32(0x922078u);  // 0076E4E1 mov edx, [0x00922078]
    W32(c.esp + 0x18u, c.esp);  // 0076E4E7 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0076E4EB push ecx
    c.ecx = R32(c.edx + 0x878u);  // 0076E4EC mov ecx, [edx+0x878]
    c.eax = c.esp;  // 0076E4F2 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0076E4F4 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0076E4F8 mov [eax], ecx
    CallAt(c, 0x00762230, 0x0076E4FF);  // 0076E4FA call 0x00762230
    c.esp = c.esp + 0x10u;  // 0076E4FF add esp, 0x10
    c.ecx = c.esp;  // 0076E502 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0076E504 mov [esp+0x0C], esp
    Push(c, 0x820DACu);  // 0076E508 push 0x820DAC
    CallAt(c, 0x0011EB50, 0x0076E512);  // 0076E50D call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 0076E512 lea edx, [esp+0x08]
    Push(c, c.edx);  // 0076E516 push edx
    CallAt(c, 0x00764E40, 0x0076E51C);  // 0076E517 call 0x00764E40
    c.eax = R32(c.esp + 0xCu);  // 0076E51C mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0076E520 push eax
    CallAt(c, R32(0x922540u), 0x0076E527);  // 0076E521 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0076E527 add esp, 0x08
    c.ecx = c.esp;  // 0076E52A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0076E52C mov [esp+0x0C], esp
    Push(c, 0x820D94u);  // 0076E530 push 0x820D94
    CallAt(c, 0x0011EB50, 0x0076E53A);  // 0076E535 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0076E53A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0076E53E push ecx
    CallAt(c, 0x00764E40, 0x0076E544);  // 0076E53F call 0x00764E40
    c.esp = c.esp + 0x8u;  // 0076E544 add esp, 0x08
    Push(c, 0x820D74u);  // 0076E547 push 0x820D74
    c.ecx = c.esp + 0x4u;  // 0076E54C lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0076E555);  // 0076E550 call 0x0011EB50
    c.eax = R32(c.esp + 0x4u);  // 0076E555 mov eax, [esp+0x04]
    Push(c, 0x0u);  // 0076E559 push 0x00
    c.edx = c.esp + 0x4u;  // 0076E55B lea edx, [esp+0x04]
    Push(c, c.edx);  // 0076E55F push edx
    Push(c, c.eax);  // 0076E560 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0076E561 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922548u), 0x0076E56F);  // 0076E569 call [0x00922548]
    c.esp = c.esp + 0xCu;  // 0076E56F add esp, 0x0C
    c.ecx = c.esp;  // 0076E572 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0076E575 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0076E582);  // 0076E57D call 0x0011D640
    c.ecx = R32(0x922078u);  // 0076E582 mov ecx, [0x00922078]
    W8(c.ecx + 0x8A6u, uint8_t(0x1u));  // 0076E588 mov byte ptr [ecx+0x8A6], 0x01
    c.edx = R32(0x922078u);  // 0076E58F mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x4u);  // 0076E595 mov eax, [edx+0x04]
    Push(c, 0x7F0521E6u);  // 0076E598 push 0x7F0521E6
    Push(c, c.eax);  // 0076E59D push eax
    CallAt(c, R32(0x9221A4u), 0x0076E5A4);  // 0076E59E call [0x009221A4]
    c.ecx = R32(0x922078u);  // 0076E5A4 mov ecx, [0x00922078]
    Push(c, 0x80FD56D5u);  // 0076E5AA push 0x80FD56D5
    c.edx = R32(c.ecx + 0x878u);  // 0076E5AF mov edx, [ecx+0x878]
    Push(c, c.edx);  // 0076E5B5 push edx
    CallAt(c, R32(0x9221A4u), 0x0076E5BC);  // 0076E5B6 call [0x009221A4]
    c.ecx = R32(c.esp + 0x1Cu);  // 0076E5BC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0076E5C0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0076E5C7 add esp, 0x28
    return Ret(c);  // 0076E5CA ret
}

// BroLvl_buchholz_Event4Chain6 (00774AC0): calls BroLvl_buchholz_GetEntArrayFirst ("player_tank"), the script interface's ScrEnt_GetOrigin, BroLvl_buchholz_AddObjective, the script interface's GScr_PlaySoundWithNotify ("BUC_E04L04_BLO_ComeOnCome"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, Scr_Wait, BroLvl_buchholz_SetSightFlagsLoop ("event4_chain6") (notify hashes 0xFFFFFFFF, 0xF7458E42, 0x80FD56D5, 0x41200000); threads of BroScr_TurretStutterCall; in an SEH frame, its script strings released
void BroLvl_buchholz_Event4Chain6(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00774AC0 push 0xFFFFFFFF
    Push(c, 0x3689CDu);  // 00774AC2 push 0x3689CD
    c.eax = R32(c.fs_base);  // 00774AC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00774ACD push eax
    W32(c.fs_base, c.esp);  // 00774ACE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00774AD5 sub esp, 0x14
    Push(c, c.esi);  // 00774AD8 push esi
    Push(c, c.ecx);  // 00774AD9 push ecx
    c.ecx = c.esp;  // 00774ADA mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00774ADC mov [esp+0x0C], esp
    Push(c, 0x82DD9Cu);  // 00774AE0 push 0x82DD9C
    CallAt(c, 0x0011EB50, 0x00774AEA);  // 00774AE5 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 00774AEA lea eax, [esp+0x08]
    Push(c, c.eax);  // 00774AEE push eax
    CallAt(c, 0x00764E40, 0x00774AF4);  // 00774AEF call 0x00764E40
    c.ecx = R32(c.esp + 0xCu);  // 00774AF4 mov ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00774AF8 push ecx
    c.edx = c.esp + 0x18u;  // 00774AF9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00774AFD push edx
    CallAt(c, R32(0x922B20u), 0x00774B04);  // 00774AFE call [0x00922B20]
    c.edx = R32(c.eax);  // 00774B04 mov edx, [eax]
    c.esp = c.esp + 0x4u;  // 00774B06 add esp, 0x04
    c.ecx = c.esp;  // 00774B09 mov ecx, esp
    W32(c.ecx, c.edx);  // 00774B0B mov [ecx], edx
    c.edx = R32(c.eax + 0x4u);  // 00774B0D mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00774B10 mov eax, [eax+0x08]
    W32(c.ecx + 0x4u, c.edx);  // 00774B13 mov [ecx+0x04], edx
    Push(c, c.ecx);  // 00774B16 push ecx
    W32(c.ecx + 0x8u, c.eax);  // 00774B17 mov [ecx+0x08], eax
    c.eax = c.esp;  // 00774B1A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00774B1C mov [esp+0x18], esp
    W32(c.eax, 0x6u);  // 00774B20 mov dword ptr [eax], 0x06
    CallAt(c, 0x007748B0, 0x00774B2B);  // 00774B26 call 0x007748B0
    c.esp = c.esp + 0x10u;  // 00774B2B add esp, 0x10
    Push(c, 0x821000u);  // 00774B2E push 0x821000
    c.ecx = c.esp + 0x8u;  // 00774B33 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00774B3C);  // 00774B37 call 0x0011EB50
    c.edx = R32(0x92208Cu);  // 00774B3C mov edx, [0x0092208C]
    Push(c, 0x0u);  // 00774B42 push 0x00
    Push(c, 0xF7458E42u);  // 00774B44 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 00774B49 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00774B4D push ecx
    Push(c, c.edx);  // 00774B4E push edx
    W32(c.esp + 0x30u, 0x0u);  // 00774B4F mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x92220Cu), 0x00774B5D);  // 00774B57 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00774B5D add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00774B60 lea ecx, [esp+0x04]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00774B64 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00774B71);  // 00774B6C call 0x0011D640
    LoadSS(c, 0, R32(0x83EC9Cu));  // 00774B71 movss xmm0, dword ptr [0x0083EC9C]
    c.eax = R32(0x922078u);  // 00774B79 mov eax, [0x00922078]
    c.esi = R32(c.eax + 0x878u);  // 00774B7E mov esi, [eax+0x878]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00774B84 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00774B8A movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x14u);  // 00774B92 push 0x14
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00774B94 movss [esp+0x08], xmm0
    CallAt(c, R32(0x922928u), 0x00774BA0);  // 00774B9A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00774BA0 add esp, 0x04
    if (c.eax != 0) {  // 00774BA5 jz 0x00774BC7
        c.ecx = R32(c.esp + 0x4u);  // 00774BA7 mov ecx, [esp+0x04]
        c.edx = R32(c.esp + 0x8u);  // 00774BAB mov edx, [esp+0x08]
        W32(c.eax, 0x7F4A64u);  // 00774BAF mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 00774BB5 mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.esi);  // 00774BBC mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 00774BBF mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 00774BC2 mov [eax+0x10], edx
        goto loc_00774BC9;  // 00774BC5 jmp 0x00774BC9
    }
    c.eax = 0u;  // 00774BC7 xor eax, eax
loc_00774BC9:
    Push(c, 0x0u);  // 00774BC9 push 0x00
    Push(c, c.eax);  // 00774BCB push eax
    Push(c, c.esi);  // 00774BCC push esi
    Push(c, 0x0u);  // 00774BCD push 0x00
    Push(c, 0x0u);  // 00774BCF push 0x00
    Push(c, 0x0u);  // 00774BD1 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00774BD9);  // 00774BD3 call [0x0092216C]
    c.eax = R32(0x922078u);  // 00774BD9 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 00774BDE mov ecx, [eax+0x878]
    Push(c, 0x80FD56D5u);  // 00774BE4 push 0x80FD56D5
    Push(c, c.ecx);  // 00774BE9 push ecx
    CallAt(c, R32(0x9221A4u), 0x00774BF0);  // 00774BEA call [0x009221A4]
    Push(c, 0x41200000u);  // 00774BF0 push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00774BFA);  // 00774BF5 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00774BFA add esp, 0x20
    c.ecx = c.esp;  // 00774BFD mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00774BFF mov [esp+0x0C], esp
    Push(c, 0x820FF0u);  // 00774C03 push 0x820FF0
    CallAt(c, 0x0011EB50, 0x00774C0D);  // 00774C08 call 0x0011EB50
    CallAt(c, 0x007669E0, 0x00774C12);  // 00774C0D call 0x007669E0
    c.eax = R32(c.esp + 0x2Cu);  // 00774C12 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x1Cu);  // 00774C16 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 00774C1A add esp, 0x04
    W32(c.eax, 0x0u);  // 00774C1D mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 00774C23 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00774C2A pop esi
    c.esp = c.esp + 0x20u;  // 00774C2B add esp, 0x20
    return Ret(c);  // 00774C2E ret
}

// BroLvl_buchholz_Ev3BarnAttackers (0077E260): calls BroLvl_buchholz_HashString ("ev3_barn_attackers"), Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_FRF_02_CeaseFirin"), Scr_Wait, BroLvl_buchholz_AllowedStancesLoopA, BroLvl_buchholz_GetEntArrayFirst ("ev3_mortar_targets2"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's GScr_PlaySoundWithNotify ("SQD_BLO_INA_02_Incoming"); in an SEH frame, its script strings released
void BroLvl_buchholz_Ev3BarnAttackers(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077E260 push 0xFFFFFFFF
    Push(c, 0x368E72u);  // 0077E262 push 0x368E72
    c.eax = R32(c.fs_base);  // 0077E267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077E26D push eax
    W32(c.fs_base, c.esp);  // 0077E26E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0077E275 sub esp, 0x08
    Push(c, 0x0u);  // 0077E278 push 0x00
    c.eax = 0xB9E1265Cu;  // 0077E27A mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077E27F push eax
    Push(c, c.ecx);  // 0077E280 push ecx
    c.ecx = c.esp;  // 0077E281 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077E283 mov [esp+0x0C], esp
    Push(c, 0x821678u);  // 0077E287 push 0x821678
    CallAt(c, 0x0011EB50, 0x0077E291);  // 0077E28C call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077E296);  // 0077E291 call 0x0077D260
    Push(c, 0x40000000u);  // 0077E296 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0077E2A0);  // 0077E29B call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 0077E2A0 add esp, 0x10
    Push(c, 0x7F5A04u);  // 0077E2A3 push 0x7F5A04
    c.ecx = c.esp + 0x4u;  // 0077E2A8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0077E2B1);  // 0077E2AC call 0x0011EB50
    c.eax = R32(0x922078u);  // 0077E2B1 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x870u);  // 0077E2B6 mov eax, [eax+0x870]
    Push(c, 0x0u);  // 0077E2BC push 0x00
    Push(c, 0xF7458E42u);  // 0077E2BE push 0xF7458E42
    c.ecx = c.esp + 0x8u;  // 0077E2C3 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077E2C7 push ecx
    Push(c, c.eax);  // 0077E2C8 push eax
    W32(c.esp + 0x20u, 0x0u);  // 0077E2C9 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x92220Cu), 0x0077E2D7);  // 0077E2D1 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0077E2D7 add esp, 0x10
    c.ecx = c.esp;  // 0077E2DA lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0077E2DD mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077E2EA);  // 0077E2E5 call 0x0011D640
    Push(c, 0x40800000u);  // 0077E2EA push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0077E2F4);  // 0077E2EF call 0x0011E4F0
    c.eax = 0xC1165808u;  // 0077E2F4 mov eax, 0xC1165808
    Push(c, c.eax);  // 0077E2F9 push eax
    CallAt(c, 0x0076A930, 0x0077E2FF);  // 0077E2FA call 0x0076A930
    c.esp = c.esp + 0x4u;  // 0077E2FF add esp, 0x04
    c.ecx = c.esp;  // 0077E302 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0077E304 mov [esp+0x04], esp
    Push(c, 0x821664u);  // 0077E308 push 0x821664
    CallAt(c, 0x0011EB50, 0x0077E312);  // 0077E30D call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0077E312 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0077E316 push edx
    CallAt(c, 0x00764E40, 0x0077E31C);  // 0077E317 call 0x00764E40
    Push(c, 0x10u);  // 0077E31C push 0x10
    CallAt(c, R32(0x922928u), 0x0077E324);  // 0077E31E call [0x00922928]
    c.ecx = R32(c.esp + 0xCu);  // 0077E324 mov ecx, [esp+0x0C]
    c.esp = c.esp + 0xCu;  // 0077E328 add esp, 0x0C
    if (c.eax != 0) {  // 0077E32D jz 0x0077E348
        W32(c.eax, 0x7F4B00u);  // 0077E32F mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x77BB20u);  // 0077E335 mov dword ptr [eax+0x04], 0x77BB20
        W32(c.eax + 0x8u, c.ecx);  // 0077E33C mov [eax+0x08], ecx
        W32(c.eax + 0xCu, 0x23714521u);  // 0077E33F mov dword ptr [eax+0x0C], 0x23714521
        goto loc_0077E34A;  // 0077E346 jmp 0x0077E34A
    }
    c.eax = 0u;  // 0077E348 xor eax, eax
loc_0077E34A:
    Push(c, 0x0u);  // 0077E34A push 0x00
    Push(c, c.eax);  // 0077E34C push eax
    Push(c, c.ecx);  // 0077E34D push ecx
    Push(c, 0x0u);  // 0077E34E push 0x00
    Push(c, 0x0u);  // 0077E350 push 0x00
    Push(c, 0x0u);  // 0077E352 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077E35A);  // 0077E354 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0077E35A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0077E364);  // 0077E35F call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 0077E364 add esp, 0x1C
    Push(c, 0x7F599Cu);  // 0077E367 push 0x7F599C
    c.ecx = c.esp + 0x8u;  // 0077E36C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0077E375);  // 0077E370 call 0x0011EB50
    c.eax = R32(0x922078u);  // 0077E375 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x874u);  // 0077E37A mov eax, [eax+0x874]
    Push(c, 0x0u);  // 0077E380 push 0x00
    Push(c, 0xF7458E42u);  // 0077E382 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 0077E387 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0077E38B push ecx
    Push(c, c.eax);  // 0077E38C push eax
    W32(c.esp + 0x20u, 0x1u);  // 0077E38D mov dword ptr [esp+0x20], 0x01
    CallAt(c, R32(0x92220Cu), 0x0077E39B);  // 0077E395 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0077E39B add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 0077E39E lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0077E3A2 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077E3AF);  // 0077E3AA call 0x0011D640
    c.eax = R32(c.esp + 0x18u);  // 0077E3AF mov eax, [esp+0x18]
    c.ecx = R32(c.esp + 0x8u);  // 0077E3B3 mov ecx, [esp+0x08]
    W32(c.eax, 0x0u);  // 0077E3B7 mov dword ptr [eax], 0x00
    W32(c.fs_base, c.ecx);  // 0077E3BD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0077E3C4 add esp, 0x14
    return Ret(c);  // 0077E3C7 ret
}

// BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a (0077ECB0): calls BroLvl_buchholz_HashString ("ev2_group4a"), BroLvl_buchholz_SpawnPathFollowers ("ev2_group4a"), Scr_Free, BroLvl_buchholz_HashString ("ev2_group4b"), BroLvl_buchholz_SpawnPathFollowers ("ev2_group4b"), PtrVector_Assign_PROLOGUE_45C270, 0x7753C0, Scr_Free; in an SEH frame, its script strings released
void BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0077ECB0 push 0xFFFFFFFF
    Push(c, 0x368EECu);  // 0077ECB2 push 0x368EEC
    c.eax = R32(c.fs_base);  // 0077ECB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077ECBD push eax
    W32(c.fs_base, c.esp);  // 0077ECBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 0077ECC5 sub esp, 0x1C
    Push(c, c.esi);  // 0077ECC8 push esi
    Push(c, 0x77DFF0u);  // 0077ECC9 push 0x77DFF0
    c.eax = 0xB9E1265Cu;  // 0077ECCE mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077ECD3 push eax
    Push(c, c.ecx);  // 0077ECD4 push ecx
    c.ecx = c.esp;  // 0077ECD5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077ECD7 mov [esp+0x10], esp
    Push(c, 0x821714u);  // 0077ECDB push 0x821714
    CallAt(c, 0x0011EB50, 0x0077ECE5);  // 0077ECE0 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077ECEA);  // 0077ECE5 call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 0077ECEA movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 0077ECF2 add esp, 0x08
    c.eax = c.esp;  // 0077ECF5 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0077ECF7 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0077ECFB push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077ECFC movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 0077ED00 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0077ED04 mov eax, esp
    Push(c, c.ecx);  // 0077ED06 push ecx
    c.ecx = c.esp;  // 0077ED07 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077ED09 mov [esp+0x10], esp
    Push(c, 0x821714u);  // 0077ED0D push 0x821714
    W32(c.eax, 0x20u);  // 0077ED12 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077ED1D);  // 0077ED18 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0077ED1D lea eax, [esp+0x20]
    Push(c, c.eax);  // 0077ED21 push eax
    CallAt(c, 0x0077E8F0, 0x0077ED27);  // 0077ED22 call 0x0077E8F0
    c.eax = R32(c.esp + 0x24u);  // 0077ED27 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0077ED2B add esp, 0x10
    if (c.eax != 0) {  // 0077ED30 jz 0x0077ED3B
        Push(c, c.eax);  // 0077ED32 push eax
        CallAt(c, 0x002F5E10, 0x0077ED38);  // 0077ED33 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077ED38 add esp, 0x04
    }
    Push(c, 0x760F30u);  // 0077ED3B push 0x760F30
    c.eax = 0xB9E1265Cu;  // 0077ED40 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077ED45 push eax
    Push(c, c.ecx);  // 0077ED46 push ecx
    c.ecx = c.esp;  // 0077ED47 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077ED49 mov [esp+0x10], esp
    Push(c, 0x821708u);  // 0077ED4D push 0x821708
    CallAt(c, 0x0011EB50, 0x0077ED57);  // 0077ED52 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077ED5C);  // 0077ED57 call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 0077ED5C movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 0077ED64 add esp, 0x08
    c.eax = c.esp;  // 0077ED67 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0077ED69 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0077ED6D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077ED6E movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 0077ED72 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0077ED76 mov eax, esp
    Push(c, c.ecx);  // 0077ED78 push ecx
    c.ecx = c.esp;  // 0077ED79 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077ED7B mov [esp+0x10], esp
    Push(c, 0x821708u);  // 0077ED7F push 0x821708
    W32(c.eax, 0x20u);  // 0077ED84 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077ED8F);  // 0077ED8A call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0077ED8F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0077ED93 push ecx
    CallAt(c, 0x0077E8F0, 0x0077ED99);  // 0077ED94 call 0x0077E8F0
    c.esp = c.esp + 0x10u;  // 0077ED99 add esp, 0x10
    c.eax = R32(0x922078u);  // 0077ED9C mov eax, [0x00922078]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 0077EDA3 mov dword ptr [esp+0x28], 0x00
    if (ua != 0) {  // 0077EDAB jz 0x0077EDB2
        c.esi = c.eax + 0x4u;  // 0077EDAD lea esi, [eax+0x04]
        goto loc_0077EDB4;  // 0077EDB0 jmp 0x0077EDB4
    }
    c.esi = 0u;  // 0077EDB2 xor esi, esi
loc_0077EDB4:
    c.esp = c.esp - 0xCu;  // 0077EDB4 sub esp, 0x0C
    c.ecx = c.esp;  // 0077EDB7 mov ecx, esp
    c.edx = c.esp + 0x14u;  // 0077EDB9 lea edx, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 0077EDBD mov [esp+0x10], esp
    Push(c, c.edx);  // 0077EDC1 push edx
    W32(c.ecx, 0x0u);  // 0077EDC2 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 0077EDC8 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 0077EDCF mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x0077EDDB);  // 0077EDD6 call 0x0045C270
    Push(c, c.ecx);  // 0077EDDB push ecx
    c.ecx = R32(c.esi);  // 0077EDDC mov ecx, [esi]
    c.eax = c.esp;  // 0077EDDE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0077EDE0 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0077EDE4 mov [eax], ecx
    CallAt(c, 0x007753C0, 0x0077EDEB);  // 0077EDE6 call 0x007753C0
    c.eax = R32(c.esp + 0x18u);  // 0077EDEB mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 0077EDEF add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0077EDF4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 0077EDFC jz 0x0077EE07
        Push(c, c.eax);  // 0077EDFE push eax
        CallAt(c, 0x002F5E10, 0x0077EE04);  // 0077EDFF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077EE04 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 0077EE07 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 0077EE0B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077EE12 pop esi
    c.esp = c.esp + 0x28u;  // 0077EE13 add esp, 0x28
    return Ret(c);  // 0077EE16 ret
}

// BroLvl_buchholz_QueueNotify_Wait_allies_group2 (0077FB40): calls the script interface's Scr_QueueNotify, Scr_Wait, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, BroLvl_buchholz_SpawnPathFollowersCall_1 ("allies_group2"), PtrVector_Assign_PROLOGUE_45C270, Scr_Free, DynArray_Resize, the script interface's GScr_SetGoalEntity (notify hashes 0xFFFFFFFF, 0x7CFBE451, 0x3E800000, 0x3F800000, 0x44FA0000, 0x43C00000); in an SEH frame, its script strings released
void BroLvl_buchholz_QueueNotify_Wait_allies_group2(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0077FB40 push 0xFFFFFFFF
    Push(c, 0x368F95u);  // 0077FB42 push 0x368F95
    c.eax = R32(c.fs_base);  // 0077FB47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077FB4D push eax
    W32(c.fs_base, c.esp);  // 0077FB4E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0077FB55 sub esp, 0x28
    c.eax = R32(0x922078u);  // 0077FB58 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x918u);  // 0077FB5D mov eax, [eax+0x918]
    Push(c, c.esi);  // 0077FB63 push esi
    Push(c, c.edi);  // 0077FB64 push edi
    Push(c, 0x7CFBE451u);  // 0077FB65 push 0x7CFBE451
    Push(c, c.eax);  // 0077FB6A push eax
    CallAt(c, R32(0x9221A4u), 0x0077FB71);  // 0077FB6B call [0x009221A4]
    Push(c, 0x3E800000u);  // 0077FB71 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0077FB7B);  // 0077FB76 call 0x0011E4F0
    c.ecx = R32(0x922078u);  // 0077FB7B mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x878u);  // 0077FB81 mov edx, [ecx+0x878]
    Push(c, c.edx);  // 0077FB87 push edx
    c.eax = c.esp + 0x34u;  // 0077FB88 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0077FB8C push eax
    CallAt(c, R32(0x922B20u), 0x0077FB93);  // 0077FB8D call [0x00922B20]
    c.ecx = R32(c.eax);  // 0077FB93 mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0077FB95 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 0077FB99 mov edx, [eax+0x04]
    Push(c, 0x3F800000u);  // 0077FB9C push 0x3F800000
    Push(c, 0x44FA0000u);  // 0077FBA1 push 0x44FA0000
    W32(c.esp + 0x2Cu, c.edx);  // 0077FBA6 mov [esp+0x2C], edx
    c.eax = R32(c.eax + 0x8u);  // 0077FBAA mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 0077FBAD lea ecx, [esp+0x28]
    Push(c, 0x43C00000u);  // 0077FBB1 push 0x43C00000
    Push(c, c.ecx);  // 0077FBB6 push ecx
    W32(c.esp + 0x38u, c.eax);  // 0077FBB7 mov [esp+0x38], eax
    CallAt(c, R32(0x922428u), 0x0077FBC1);  // 0077FBBB call [0x00922428]
    c.esp = c.esp + 0x20u;  // 0077FBC1 add esp, 0x20
    W32(c.esp + 0xCu, c.esp);  // 0077FBC4 mov [esp+0x0C], esp
    c.eax = c.esp;  // 0077FBC8 mov eax, esp
    Push(c, c.ecx);  // 0077FBCA push ecx
    c.ecx = c.esp;  // 0077FBCB mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0077FBCD mov [esp+0x10], esp
    Push(c, 0x82182Cu);  // 0077FBD1 push 0x82182C
    W32(c.eax, 0x20u);  // 0077FBD6 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0077FBE1);  // 0077FBDC call 0x0011EB50
    c.edx = c.esp + 0x20u;  // 0077FBE1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0077FBE5 push edx
    CallAt(c, 0x0077F700, 0x0077FBEB);  // 0077FBE6 call 0x0077F700
    c.esp = c.esp + 0xCu;  // 0077FBEB add esp, 0x0C
    c.ecx = R32(0x922078u);  // 0077FBEE mov ecx, [0x00922078]
    c.esi = 0u;  // 0077FBF4 xor esi, esi
    Push(c, c.eax);  // 0077FBF6 push eax
    c.ecx = c.ecx + 0x91Cu;  // 0077FBF7 add ecx, 0x91C
    W32(c.esp + 0x3Cu, c.esi);  // 0077FBFD mov [esp+0x3C], esi
    CallAt(c, 0x0045C270, 0x0077FC06);  // 0077FC01 call 0x0045C270
    c.eax = R32(c.esp + 0x18u);  // 0077FC06 mov eax, [esp+0x18]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0077FC0C mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 0077FC14 jz 0x0077FC1F
        Push(c, c.eax);  // 0077FC16 push eax
        CallAt(c, 0x002F5E10, 0x0077FC1C);  // 0077FC17 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077FC1C add esp, 0x04
    }
    c.eax = R32(0x922078u);  // 0077FC1F mov eax, [0x00922078]
    if (int32_t(R32(c.eax + 0x924u)) <= int32_t(c.esi)) goto loc_0077FC79;  // 0077FC2A jle 0x0077FC79
    c.esp = c.esp;  // 0077FC2C lea esp, [esp]
loc_0077FC30:
    c.edi = c.eax + 0x91Cu;  // 0077FC30 lea edi, [eax+0x91C]
    if (c.esi < R32(c.edi + 0x8u)) {  // 0077FC39 jnb 0x0077FC42
        c.eax = R32(c.edi);  // 0077FC3B mov eax, [edi]
        c.eax = c.eax + c.esi * 4;  // 0077FC3D lea eax, [eax+esi*4]
        goto loc_0077FC56;  // 0077FC40 jmp 0x0077FC56
    }
    c.eax = c.esi + 0x1u;  // 0077FC42 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0077FC45 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0077FC48 push ecx
    Push(c, c.eax);  // 0077FC49 push eax
    c.ecx = c.edi;  // 0077FC4A mov ecx, edi
    CallAt(c, 0x00015A90, 0x0077FC51);  // 0077FC4C call 0x00015A90
    c.edx = R32(c.edi);  // 0077FC51 mov edx, [edi]
    c.eax = c.edx + c.esi * 4;  // 0077FC53 lea eax, [edx+esi*4]
loc_0077FC56:
    c.ecx = R32(0x92208Cu);  // 0077FC56 mov ecx, [0x0092208C]
    c.edx = R32(c.eax);  // 0077FC5C mov edx, [eax]
    Push(c, c.ecx);  // 0077FC5E push ecx
    Push(c, c.edx);  // 0077FC5F push edx
    CallAt(c, R32(0x92268Cu), 0x0077FC66);  // 0077FC60 call [0x0092268C]
    c.eax = R32(0x922078u);  // 0077FC66 mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x924u);  // 0077FC6B mov ecx, [eax+0x924]
    c.esp = c.esp + 0x8u;  // 0077FC71 add esp, 0x08
    c.esi = c.esi + 1u;  // 0077FC74 inc esi
    if (int32_t(c.esi) < int32_t(c.ecx)) goto loc_0077FC30;  // 0077FC77 jl 0x0077FC30
loc_0077FC79:
    c.ecx = R32(c.esp + 0x30u);  // 0077FC79 mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0077FC7D pop edi
    W32(c.fs_base, c.ecx);  // 0077FC7E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077FC85 pop esi
    c.esp = c.esp + 0x34u;  // 0077FC86 add esp, 0x34
    return Ret(c);  // 0077FC89 ret
}

// BroLvl_buchholz_Ev2Barn2Doors (0077FCF0): calls BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_door_right"), BroLvl_buchholz_GetEntArrayFirst ("ev2_barn2_door_left"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_StartThread_ent_vec_f_str_f_BUCHHOLZ ("ev2_barn2_clear"), Scr_WaitTill, Scr_Wait, the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F000000, 0x9BB5A808); sets to 1 the byte +0x90C of an object it holds (the level object for a notify); threads of BroLvl_buchholz_BarnDoorsOpen; in an SEH frame, its script strings released
void BroLvl_buchholz_Ev2Barn2Doors(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0077FCF0 push 0xFFFFFFFF
    Push(c, 0x368FA7u);  // 0077FCF2 push 0x368FA7
    c.eax = R32(c.fs_base);  // 0077FCF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0077FCFD push eax
    W32(c.fs_base, c.esp);  // 0077FCFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0077FD05 sub esp, 0x10
    Push(c, c.esi);  // 0077FD08 push esi
    Push(c, c.ecx);  // 0077FD09 push ecx
    c.ecx = c.esp;  // 0077FD0A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077FD0C mov [esp+0x0C], esp
    Push(c, 0x821860u);  // 0077FD10 push 0x821860
    CallAt(c, 0x0011EB50, 0x0077FD1A);  // 0077FD15 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0077FD1A lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0077FD1E push eax
    CallAt(c, 0x00764E40, 0x0077FD24);  // 0077FD1F call 0x00764E40
    c.esp = c.esp + 0x4u;  // 0077FD24 add esp, 0x04
    c.ecx = c.esp;  // 0077FD27 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0077FD29 mov [esp+0x08], esp
    Push(c, 0x82184Cu);  // 0077FD2D push 0x82184C
    CallAt(c, 0x0011EB50, 0x0077FD37);  // 0077FD32 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 0077FD37 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0077FD3B push ecx
    CallAt(c, 0x00764E40, 0x0077FD41);  // 0077FD3C call 0x00764E40
    c.eax = R32(0x922078u);  // 0077FD41 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0077FD46 add esp, 0x08
    if (c.eax != 0) {  // 0077FD4B jz 0x0077FD52
        c.eax = c.eax + 0x4u;  // 0077FD4D add eax, 0x04
        goto loc_0077FD54;  // 0077FD50 jmp 0x0077FD54
    }
    c.eax = 0u;  // 0077FD52 xor eax, eax
loc_0077FD54:
    c.esi = R32(c.eax);  // 0077FD54 mov esi, [eax]
    Push(c, 0xCu);  // 0077FD56 push 0x0C
    CallAt(c, R32(0x922928u), 0x0077FD5E);  // 0077FD58 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0077FD5E add esp, 0x04
    if (c.eax != 0) {  // 0077FD63 jz 0x0077FD77
        W32(c.eax, 0x7F5BA0u);  // 0077FD65 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77ECB0u);  // 0077FD6B mov dword ptr [eax+0x04], 0x77ECB0
        W32(c.eax + 0x8u, c.esi);  // 0077FD72 mov [eax+0x08], esi
        goto loc_0077FD79;  // 0077FD75 jmp 0x0077FD79
    }
    c.eax = 0u;  // 0077FD77 xor eax, eax
loc_0077FD79:
    Push(c, 0x0u);  // 0077FD79 push 0x00
    Push(c, c.eax);  // 0077FD7B push eax
    Push(c, c.esi);  // 0077FD7C push esi
    Push(c, 0x0u);  // 0077FD7D push 0x00
    Push(c, 0x0u);  // 0077FD7F push 0x00
    Push(c, 0x0u);  // 0077FD81 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0077FD89);  // 0077FD83 call [0x0092216C]
    c.eax = R32(0x922078u);  // 0077FD89 mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0077FD8E add esp, 0x18
    if (c.eax != 0) {  // 0077FD93 jz 0x0077FD9A
        c.esi = c.eax + 0x4u;  // 0077FD95 lea esi, [eax+0x04]
        goto loc_0077FD9C;  // 0077FD98 jmp 0x0077FD9C
    }
    c.esi = 0u;  // 0077FD9A xor esi, esi
loc_0077FD9C:
    Push(c, 0x82183Cu);  // 0077FD9C push 0x82183C
    c.ecx = c.esp + 0x10u;  // 0077FDA1 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0077FDAA);  // 0077FDA5 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0077FDAA lea edx, [esp+0x04]
    Push(c, c.edx);  // 0077FDAE push edx
    c.edx = R32(0x922078u);  // 0077FDAF mov edx, [0x00922078]
    c.ecx = c.esp + 0xCu;  // 0077FDB5 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0077FDB9 push ecx
    Push(c, c.eax);  // 0077FDBA push eax
    c.edx = c.edx + 0x91Cu;  // 0077FDBB add edx, 0x91C
    Push(c, c.edx);  // 0077FDC1 push edx
    Push(c, c.ecx);  // 0077FDC2 push ecx
    c.ecx = R32(c.esi);  // 0077FDC3 mov ecx, [esi]
    c.eax = c.esp;  // 0077FDC5 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0077FDC7 mov [esp+0x24], esp
    Push(c, 0x773040u);  // 0077FDCB push 0x773040
    Push(c, 0x0u);  // 0077FDD0 push 0x00
    Push(c, 0x0u);  // 0077FDD2 push 0x00
    Push(c, 0x0u);  // 0077FDD4 push 0x00
    Push(c, 0x0u);  // 0077FDD6 push 0x00
    W32(c.esp + 0x44u, 0x0u);  // 0077FDD8 mov dword ptr [esp+0x44], 0x00
    W32(c.eax, c.ecx);  // 0077FDE0 mov [eax], ecx
    CallAt(c, 0x0078B770, 0x0077FDE7);  // 0077FDE2 call 0x0078B770
    c.esp = c.esp + 0x28u;  // 0077FDE7 add esp, 0x28
    c.ecx = c.esp + 0xCu;  // 0077FDEA lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0077FDEE mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0077FDFB);  // 0077FDF6 call 0x0011D640
    c.eax = R32(0x922078u);  // 0077FDFB mov eax, [0x00922078]
    if (c.eax != 0) {  // 0077FE02 jz 0x0077FE09
        c.ecx = c.eax + 0x4u;  // 0077FE04 lea ecx, [eax+0x04]
        goto loc_0077FE0B;  // 0077FE07 jmp 0x0077FE0B
    }
    c.ecx = 0u;  // 0077FE09 xor ecx, ecx
loc_0077FE0B:
    c.edx = R32(c.ecx);  // 0077FE0B mov edx, [ecx]
    c.eax = 0x7FEBB9C1u;  // 0077FE0D mov eax, 0x7FEBB9C1
    Push(c, c.eax);  // 0077FE12 push eax
    Push(c, c.ecx);  // 0077FE13 push ecx
    c.eax = c.esp;  // 0077FE14 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0077FE16 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0077FE1A mov [eax], edx
    CallAt(c, 0x0011E570, 0x0077FE21);  // 0077FE1C call 0x0011E570
    Push(c, 0x3F000000u);  // 0077FE21 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0077FE2B);  // 0077FE26 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0077FE2B mov eax, [0x00922078]
    W8(c.eax + 0x90Cu, uint8_t(0x1u));  // 0077FE30 mov byte ptr [eax+0x90C], 0x01
    c.ecx = R32(0x922078u);  // 0077FE37 mov ecx, [0x00922078]
    c.edx = R32(c.ecx + 0x4u);  // 0077FE3D mov edx, [ecx+0x04]
    Push(c, 0x9BB5A808u);  // 0077FE40 push 0x9BB5A808
    Push(c, c.edx);  // 0077FE45 push edx
    CallAt(c, R32(0x9221A4u), 0x0077FE4C);  // 0077FE46 call [0x009221A4]
    c.ecx = R32(c.esp + 0x28u);  // 0077FE4C mov ecx, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 0077FE50 add esp, 0x14
    W32(c.fs_base, c.ecx);  // 0077FE53 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0077FE5A pop esi
    c.esp = c.esp + 0x1Cu;  // 0077FE5B add esp, 0x1C
    return Ret(c);  // 0077FE5E ret
}

// BroLvl_buchholz_GetEntArrayFirst_ScrIface_Alloc_event3_flak1 (007801A0): calls BroLvl_buchholz_GetEntArrayFirst ("event3_flak1"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_QueueNotify, Scr_Wait, Scr_StartThread_ent_ent_vec_LIBEATOR, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x8E6EEAAF, 0x40800000)
void BroLvl_buchholz_GetEntArrayFirst_ScrIface_Alloc_event3_flak1(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 007801A0 sub esp, 0x10
    Push(c, c.esi);  // 007801A3 push esi
    Push(c, c.ecx);  // 007801A4 push ecx
    c.ecx = c.esp;  // 007801A5 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007801A7 mov [esp+0x08], esp
    Push(c, 0x7FF624u);  // 007801AB push 0x7FF624
    CallAt(c, 0x0011EB50, 0x007801B5);  // 007801B0 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 007801B5 lea eax, [esp+0x08]
    Push(c, c.eax);  // 007801B9 push eax
    CallAt(c, 0x00764E40, 0x007801BF);  // 007801BA call 0x00764E40
    Push(c, 0x18u);  // 007801BF push 0x18
    CallAt(c, R32(0x922928u), 0x007801C7);  // 007801C1 call [0x00922928]
    c.esi = R32(c.esp + 0x10u);  // 007801C7 mov esi, [esp+0x10]
    c.esp = c.esp + 0xCu;  // 007801CB add esp, 0x0C
    if (c.eax != 0) {  // 007801D0 jz 0x007801F8
        W32(c.eax, 0x82059Cu);  // 007801D2 mov dword ptr [eax], 0x82059C
        W32(c.eax + 0x4u, 0x77A330u);  // 007801D8 mov dword ptr [eax+0x04], 0x77A330
        W32(c.eax + 0x8u, c.esi);  // 007801DF mov [eax+0x08], esi
        c.ecx = R32(0x92208Cu);  // 007801E2 mov ecx, [0x0092208C]
        W32(c.eax + 0xCu, c.ecx);  // 007801E8 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, 0x8E6EEAAFu);  // 007801EB mov dword ptr [eax+0x10], 0x8E6EEAAF
        W8(c.eax + 0x14u, uint8_t(0x0u));  // 007801F2 mov byte ptr [eax+0x14], 0x00
        goto loc_007801FA;  // 007801F6 jmp 0x007801FA
    }
    c.eax = 0u;  // 007801F8 xor eax, eax
loc_007801FA:
    Push(c, 0x0u);  // 007801FA push 0x00
    Push(c, c.eax);  // 007801FC push eax
    Push(c, c.esi);  // 007801FD push esi
    Push(c, 0x0u);  // 007801FE push 0x00
    Push(c, 0x0u);  // 00780200 push 0x00
    Push(c, 0x0u);  // 00780202 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0078020A);  // 00780204 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0078020A add esp, 0x18
    c.eax = 0x32404550u;  // 0078020D mov eax, 0x32404550
    Push(c, c.eax);  // 00780212 push eax
    Push(c, c.ecx);  // 00780213 push ecx
    c.eax = c.esp;  // 00780214 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00780216 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 0078021A mov [eax], esi
    CallAt(c, 0x0011E570, 0x00780221);  // 0078021C call 0x0011E570
    c.eax = R32(0x922078u);  // 00780221 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00780226 add esp, 0x08
    if (c.eax != 0) {  // 0078022B jz 0x00780232
        c.eax = c.eax + 0x4u;  // 0078022D add eax, 0x04
        goto loc_00780234;  // 00780230 jmp 0x00780234
    }
    c.eax = 0u;  // 00780232 xor eax, eax
loc_00780234:
    c.eax = R32(c.eax);  // 00780234 mov eax, [eax]
    Push(c, 0x8E6EEAAFu);  // 00780236 push 0x8E6EEAAF
    Push(c, c.eax);  // 0078023B push eax
    CallAt(c, R32(0x9221A4u), 0x00780242);  // 0078023C call [0x009221A4]
    Push(c, 0x40800000u);  // 00780242 push 0x40800000
    CallAt(c, 0x0011E4F0, 0x0078024C);  // 00780247 call 0x0011E4F0
    c.xmm[0] = X86Xmm{};  // 0078024C xorps xmm0, xmm0
    c.esp = c.esp + 0xCu;  // 0078024F add esp, 0x0C
    c.edx = c.esp + 0x8u;  // 00780252 lea edx, [esp+0x08]
    Push(c, c.edx);  // 00780256 push edx
    Push(c, 0x92208Cu);  // 00780257 push 0x92208C
    Push(c, c.ecx);  // 0078025C push ecx
    c.eax = c.esp;  // 0078025D mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0078025F mov [esp+0x10], esp
    Push(c, 0x77A050u);  // 00780263 push 0x77A050
    Push(c, 0x0u);  // 00780268 push 0x00
    Push(c, 0x0u);  // 0078026A push 0x00
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0078026C movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00780272 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 00780278 movss xmm0, dword ptr [0x0083EC30]
    Push(c, 0x0u);  // 00780280 push 0x00
    Push(c, 0x0u);  // 00780282 push 0x00
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00780284 movss [esp+0x30], xmm0
    W32(c.eax, c.esi);  // 0078028A mov [eax], esi
    CallAt(c, 0x005B4860, 0x00780291);  // 0078028C call 0x005B4860
    Push(c, 0xCu);  // 00780291 push 0x0C
    CallAt(c, R32(0x922928u), 0x00780299);  // 00780293 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00780299 add esp, 0x24
    if (c.eax != 0) {  // 0078029E jz 0x007802B2
        W32(c.eax, 0x7F5BA0u);  // 007802A0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x77F010u);  // 007802A6 mov dword ptr [eax+0x04], 0x77F010
        W32(c.eax + 0x8u, c.esi);  // 007802AD mov [eax+0x08], esi
        goto loc_007802B4;  // 007802B0 jmp 0x007802B4
    }
    c.eax = 0u;  // 007802B2 xor eax, eax
loc_007802B4:
    Push(c, 0x0u);  // 007802B4 push 0x00
    Push(c, c.eax);  // 007802B6 push eax
    Push(c, c.esi);  // 007802B7 push esi
    Push(c, 0x0u);  // 007802B8 push 0x00
    Push(c, 0x0u);  // 007802BA push 0x00
    Push(c, 0x0u);  // 007802BC push 0x00
    CallAt(c, R32(0x92216Cu), 0x007802C4);  // 007802BE call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007802C4 add esp, 0x18
    c.esi = Pop(c);  // 007802C7 pop esi
    c.esp = c.esp + 0x10u;  // 007802C8 add esp, 0x10
    return Ret(c);  // 007802CB ret
}

// BroLvl_buchholz_Start_Ev2Barn1 (007834B0): calls Scr_StartThreadFunctor1, Scr_WaitTill, Scr_StartThreadFunctor1, Scr_WaitTill, BroLvl_buchholz_HashMapAssignString, the script interface's Scr_QueueNotify, Scr_StartThread_ent_b_PROLOGUE (notify hash 0x80FD56D5); threads of BroLvl_buchholz_Ev2Barn1
void BroLvl_buchholz_Start_Ev2Barn1(X86Context& c) {
    Push(c, c.ecx);  // 007834B0 push ecx
    c.eax = R32(0x922078u);  // 007834B1 mov eax, [0x00922078]
    if (c.eax != 0) {  // 007834B8 jz 0x007834BF
        c.ecx = c.eax + 0x4u;  // 007834BA lea ecx, [eax+0x04]
        goto loc_007834C1;  // 007834BD jmp 0x007834C1
    }
    c.ecx = 0u;  // 007834BF xor ecx, ecx
loc_007834C1:
    Push(c, c.ecx);  // 007834C1 push ecx
    c.ecx = R32(c.ecx);  // 007834C2 mov ecx, [ecx]
    c.eax = c.esp;  // 007834C4 mov eax, esp
    Push(c, 0x77EF40u);  // 007834C6 push 0x77EF40
    Push(c, 0x0u);  // 007834CB push 0x00
    Push(c, 0x0u);  // 007834CD push 0x00
    Push(c, 0x0u);  // 007834CF push 0x00
    Push(c, 0x0u);  // 007834D1 push 0x00
    W32(c.eax, c.ecx);  // 007834D3 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007834DA);  // 007834D5 call 0x0011A910
    c.eax = R32(0x922078u);  // 007834DA mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 007834DF add esp, 0x18
    if (c.eax != 0) {  // 007834E4 jz 0x007834EB
        c.ecx = c.eax + 0x4u;  // 007834E6 lea ecx, [eax+0x04]
        goto loc_007834ED;  // 007834E9 jmp 0x007834ED
    }
    c.ecx = 0u;  // 007834EB xor ecx, ecx
loc_007834ED:
    c.edx = R32(c.ecx);  // 007834ED mov edx, [ecx]
    c.eax = 0x1B439266u;  // 007834EF mov eax, 0x1B439266
    Push(c, c.eax);  // 007834F4 push eax
    Push(c, c.ecx);  // 007834F5 push ecx
    c.eax = c.esp;  // 007834F6 mov eax, esp
    W32(c.eax, c.edx);  // 007834F8 mov [eax], edx
    CallAt(c, 0x0011E570, 0x007834FF);  // 007834FA call 0x0011E570
    c.eax = R32(0x922078u);  // 007834FF mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 00783504 add esp, 0x08
    if (c.eax != 0) {  // 00783509 jz 0x00783510
        c.ecx = c.eax + 0x4u;  // 0078350B lea ecx, [eax+0x04]
        goto loc_00783512;  // 0078350E jmp 0x00783512
    }
    c.ecx = 0u;  // 00783510 xor ecx, ecx
loc_00783512:
    Push(c, c.ecx);  // 00783512 push ecx
    c.ecx = R32(c.ecx);  // 00783513 mov ecx, [ecx]
    c.eax = c.esp;  // 00783515 mov eax, esp
    Push(c, 0x782CA0u);  // 00783517 push 0x782CA0
    Push(c, 0x0u);  // 0078351C push 0x00
    Push(c, 0x0u);  // 0078351E push 0x00
    Push(c, 0x0u);  // 00783520 push 0x00
    Push(c, 0x0u);  // 00783522 push 0x00
    W32(c.eax, c.ecx);  // 00783524 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0078352B);  // 00783526 call 0x0011A910
    c.eax = R32(0x922078u);  // 0078352B mov eax, [0x00922078]
    c.esp = c.esp + 0x18u;  // 00783530 add esp, 0x18
    if (c.eax != 0) {  // 00783535 jz 0x0078353C
        c.ecx = c.eax + 0x4u;  // 00783537 lea ecx, [eax+0x04]
        goto loc_0078353E;  // 0078353A jmp 0x0078353E
    }
    c.ecx = 0u;  // 0078353C xor ecx, ecx
loc_0078353E:
    c.edx = R32(c.ecx);  // 0078353E mov edx, [ecx]
    c.eax = 0x6051B4F0u;  // 00783540 mov eax, 0x6051B4F0
    Push(c, c.eax);  // 00783545 push eax
    Push(c, c.ecx);  // 00783546 push ecx
    c.eax = c.esp;  // 00783547 mov eax, esp
    W32(c.eax, c.edx);  // 00783549 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00783550);  // 0078354B call 0x0011E570
    c.eax = 0xE3C75D90u;  // 00783550 mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 00783555 mov ecx, 0x1C593687
    Push(c, c.eax);  // 0078355A push eax
    Push(c, c.ecx);  // 0078355B push ecx
    CallAt(c, 0x0077CB10, 0x00783561);  // 0078355C call 0x0077CB10
    c.eax = R32(0x922078u);  // 00783561 mov eax, [0x00922078]
    c.eax = R32(c.eax + 0x918u);  // 00783566 mov eax, [eax+0x918]
    Push(c, 0x80FD56D5u);  // 0078356C push 0x80FD56D5
    Push(c, c.eax);  // 00783571 push eax
    CallAt(c, R32(0x9221A4u), 0x00783578);  // 00783572 call [0x009221A4]
    c.edx = R32(0x922078u);  // 00783578 mov edx, [0x00922078]
    c.esp = c.esp + 0x18u;  // 0078357E add esp, 0x18
    c.ecx = c.esp + 0x3u;  // 00783581 lea ecx, [esp+0x03]
    Push(c, c.ecx);  // 00783585 push ecx
    Push(c, c.ecx);  // 00783586 push ecx
    c.ecx = R32(c.edx + 0x918u);  // 00783587 mov ecx, [edx+0x918]
    c.eax = c.esp;  // 0078358D mov eax, esp
    Push(c, 0x7685C0u);  // 0078358F push 0x7685C0
    Push(c, 0x0u);  // 00783594 push 0x00
    Push(c, 0x0u);  // 00783596 push 0x00
    Push(c, 0x0u);  // 00783598 push 0x00
    Push(c, 0x0u);  // 0078359A push 0x00
    W8(c.esp + 0x1Fu, uint8_t(0x0u));  // 0078359C mov byte ptr [esp+0x1F], 0x00
    W32(c.eax, c.ecx);  // 007835A1 mov [eax], ecx
    CallAt(c, 0x0045B810, 0x007835A8);  // 007835A3 call 0x0045B810
    c.esp = c.esp + 0x20u;  // 007835A8 add esp, 0x20
    return Ret(c);  // 007835AB ret
}

// BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a_7848B0 (007848B0): calls BroLvl_buchholz_HashString ("ev2_group6a"), BroLvl_buchholz_SpawnPathFollowers ("ev2_group6a"), Scr_Free, BroLvl_buchholz_HashString ("ev2_group6b"), BroLvl_buchholz_SpawnPathFollowers ("ev2_group6b"), PtrVector_Assign_PROLOGUE_45C270, 0x7753C0, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a, 0x0077ECB0, of BUCHHOLZ)
void BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a_7848B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007848B0 push 0xFFFFFFFF
    Push(c, 0x3692A7u);  // 007848B2 push 0x3692A7
    c.eax = R32(c.fs_base);  // 007848B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007848BD push eax
    W32(c.fs_base, c.esp);  // 007848BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 007848C5 sub esp, 0x1C
    Push(c, c.esi);  // 007848C8 push esi
    Push(c, 0x784340u);  // 007848C9 push 0x784340
    c.eax = 0xB9E1265Cu;  // 007848CE mov eax, 0xB9E1265C
    Push(c, c.eax);  // 007848D3 push eax
    Push(c, c.ecx);  // 007848D4 push ecx
    c.ecx = c.esp;  // 007848D5 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007848D7 mov [esp+0x10], esp
    Push(c, 0x821E00u);  // 007848DB push 0x821E00
    CallAt(c, 0x0011EB50, 0x007848E5);  // 007848E0 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x007848EA);  // 007848E5 call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 007848EA movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 007848F2 add esp, 0x08
    c.eax = c.esp;  // 007848F5 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007848F7 mov [esp+0x08], esp
    Push(c, c.ecx);  // 007848FB push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007848FC movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 00784900 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00784904 mov eax, esp
    Push(c, c.ecx);  // 00784906 push ecx
    c.ecx = c.esp;  // 00784907 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00784909 mov [esp+0x10], esp
    Push(c, 0x821E00u);  // 0078490D push 0x821E00
    W32(c.eax, 0x20u);  // 00784912 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0078491D);  // 00784918 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0078491D lea eax, [esp+0x20]
    Push(c, c.eax);  // 00784921 push eax
    CallAt(c, 0x0077E8F0, 0x00784927);  // 00784922 call 0x0077E8F0
    c.eax = R32(c.esp + 0x24u);  // 00784927 mov eax, [esp+0x24]
    c.esp = c.esp + 0x10u;  // 0078492B add esp, 0x10
    if (c.eax != 0) {  // 00784930 jz 0x0078493B
        Push(c, c.eax);  // 00784932 push eax
        CallAt(c, 0x002F5E10, 0x00784938);  // 00784933 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784938 add esp, 0x04
    }
    Push(c, 0x760F60u);  // 0078493B push 0x760F60
    c.eax = 0xB9E1265Cu;  // 00784940 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 00784945 push eax
    Push(c, c.ecx);  // 00784946 push ecx
    c.ecx = c.esp;  // 00784947 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00784949 mov [esp+0x10], esp
    Push(c, 0x821DF4u);  // 0078494D push 0x821DF4
    CallAt(c, 0x0011EB50, 0x00784957);  // 00784952 call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0078495C);  // 00784957 call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 0078495C movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 00784964 add esp, 0x08
    c.eax = c.esp;  // 00784967 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00784969 mov [esp+0x08], esp
    Push(c, c.ecx);  // 0078496D push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0078496E movss [eax], xmm0
    W32(c.esp + 0xCu, c.esp);  // 00784972 mov [esp+0x0C], esp
    c.eax = c.esp;  // 00784976 mov eax, esp
    Push(c, c.ecx);  // 00784978 push ecx
    c.ecx = c.esp;  // 00784979 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0078497B mov [esp+0x10], esp
    Push(c, 0x821DF4u);  // 0078497F push 0x821DF4
    W32(c.eax, 0x20u);  // 00784984 mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x0078498F);  // 0078498A call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 0078498F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00784993 push ecx
    CallAt(c, 0x0077E8F0, 0x00784999);  // 00784994 call 0x0077E8F0
    c.esp = c.esp + 0x10u;  // 00784999 add esp, 0x10
    c.eax = R32(0x922078u);  // 0078499C mov eax, [0x00922078]
    ua = c.eax;
    W32(c.esp + 0x28u, 0x0u);  // 007849A3 mov dword ptr [esp+0x28], 0x00
    if (ua != 0) {  // 007849AB jz 0x007849B2
        c.esi = c.eax + 0x4u;  // 007849AD lea esi, [eax+0x04]
        goto loc_007849B4;  // 007849B0 jmp 0x007849B4
    }
    c.esi = 0u;  // 007849B2 xor esi, esi
loc_007849B4:
    c.esp = c.esp - 0xCu;  // 007849B4 sub esp, 0x0C
    c.ecx = c.esp;  // 007849B7 mov ecx, esp
    c.edx = c.esp + 0x14u;  // 007849B9 lea edx, [esp+0x14]
    W32(c.esp + 0x10u, c.esp);  // 007849BD mov [esp+0x10], esp
    Push(c, c.edx);  // 007849C1 push edx
    W32(c.ecx, 0x0u);  // 007849C2 mov dword ptr [ecx], 0x00
    W32(c.ecx + 0x4u, 0x0u);  // 007849C8 mov dword ptr [ecx+0x04], 0x00
    W32(c.ecx + 0x8u, 0x0u);  // 007849CF mov dword ptr [ecx+0x08], 0x00
    CallAt(c, 0x0045C270, 0x007849DB);  // 007849D6 call 0x0045C270
    Push(c, c.ecx);  // 007849DB push ecx
    c.ecx = R32(c.esi);  // 007849DC mov ecx, [esi]
    c.eax = c.esp;  // 007849DE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007849E0 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 007849E4 mov [eax], ecx
    CallAt(c, 0x007753C0, 0x007849EB);  // 007849E6 call 0x007753C0
    c.eax = R32(c.esp + 0x18u);  // 007849EB mov eax, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 007849EF add esp, 0x10
    ua = c.eax;
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 007849F4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    if (ua != 0) {  // 007849FC jz 0x00784A07
        Push(c, c.eax);  // 007849FE push eax
        CallAt(c, 0x002F5E10, 0x00784A04);  // 007849FF call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784A04 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x20u);  // 00784A07 mov ecx, [esp+0x20]
    W32(c.fs_base, c.ecx);  // 00784A0B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00784A12 pop esi
    c.esp = c.esp + 0x28u;  // 00784A13 add esp, 0x28
    return Ret(c);  // 00784A16 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007603C0) { decomp::BroLvl_buchholz_SetCutsceneModels(ctx); }
DECOMP_FUNC(00762E20) { decomp::BroLvl_buchholz_EndOn_QueueNotify(ctx); }
DECOMP_FUNC(00764880) { decomp::BroLvl_buchholz_WaitTill_IsSet_2F68C7A5(ctx); }
DECOMP_FUNC(00766C00) { decomp::BroLvl_buchholz_PlayerSetInt_58c_SpawnScriptOrigin_BUC_E12L01_TAN_ThatsItFor(ctx); }
DECOMP_FUNC(00768A00) { decomp::BroLvl_buchholz_Ev3CoWaitForTank(ctx); }
DECOMP_FUNC(0076E470) { decomp::BroLvl_buchholz_Ev4Mg42Nest2(ctx); }
DECOMP_FUNC(00774AC0) { decomp::BroLvl_buchholz_Event4Chain6(ctx); }
DECOMP_FUNC(0077E260) { decomp::BroLvl_buchholz_Ev3BarnAttackers(ctx); }
DECOMP_FUNC(0077ECB0) { decomp::BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a(ctx); }
DECOMP_FUNC(0077FB40) { decomp::BroLvl_buchholz_QueueNotify_Wait_allies_group2(ctx); }
DECOMP_FUNC(0077FCF0) { decomp::BroLvl_buchholz_Ev2Barn2Doors(ctx); }
DECOMP_FUNC(007801A0) { decomp::BroLvl_buchholz_GetEntArrayFirst_ScrIface_Alloc_event3_flak1(ctx); }
DECOMP_FUNC(007834B0) { decomp::BroLvl_buchholz_Start_Ev2Barn1(ctx); }
DECOMP_FUNC(007848B0) { decomp::BroLvl_buchholz_HashString_SpawnPathFollowers_ev2_group4a_7848B0(ctx); }
