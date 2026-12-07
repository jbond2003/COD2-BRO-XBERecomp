// Small game functions, second batch: the server frame, weapons and inventory script methods, movers, links, models,
// sounds and anim trees of entities, script waits and threads, the script heaps.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
//
// Written instruction for instruction (each line has the instruction it comes from): every register the game's code
// sets is set the same way, pushes land where the game's do, calls are made with the game's return addresses, and the
// branches are the game's (a goto to the label of each instruction it jumps to).
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// SV_Frame: the server frame: an error when the server is not running, the time limits checked (0x93fcf0, 0x93fcd8), frames run (0x2f3de0) and the game time advanced, a restart when the time would wrap (0x2aabb0)
void SV_Frame(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(0x929B5Cu);  // 002F4400 mov eax, [0x00929B5C]
    c.ecx = R32(c.eax + 0x20u);  // 002F4405 mov ecx, [eax+0x20]
    Push(c, c.edi);  // 002F4408 push edi
    c.edi = 0u;  // 002F4409 xor edi, edi
    if (c.ecx != c.edi) {  // 002F440D jz 0x002F442A
        CallAt(c, 0x002A6E00, 0x002F4414);  // 002F440F call 0x002A6E00
        Push(c, 0x1u);  // 002F4414 push 0x01
        Push(c, 0x82E098u);  // 002F4416 push 0x82E098
        Push(c, 0x832BF0u);  // 002F441B push 0x832BF0
        CallAt(c, 0x0029C030, 0x002F4425);  // 002F4420 call 0x0029C030
        c.esp = c.esp + 0xCu;  // 002F4425 add esp, 0x0C
        c.edi = Pop(c);  // 002F4428 pop edi
        return Ret(c);  // 002F4429 ret
    }
    c.ecx = R32(0x93FCF0u);  // 002F442A mov ecx, [0x0093FCF0]
    if (R32(c.ecx + 0x20u) == c.edi) goto loc_002F44F9;  // 002F4433 jz 0x002F44F9
    c.edx = R32(0x93FCD8u);  // 002F4439 mov edx, [0x0093FCD8]
    if (R32(c.edx + 0x20u) != c.edi) goto loc_002F4461;  // 002F4442 jnz 0x002F4461
    if (R32(0x92BDF0u) == 0x2u) goto loc_002F4461;  // 002F444B jz 0x002F4461
    Push(c, 0x1u);  // 002F444D push 0x01
    Push(c, 0x82E058u);  // 002F444F push 0x82E058
    Push(c, 0x82CA00u);  // 002F4454 push 0x82CA00
    CallAt(c, 0x0029C030, 0x002F445E);  // 002F4459 call 0x0029C030
    c.esp = c.esp + 0xCu;  // 002F445E add esp, 0x0C
loc_002F4461:
    c.eax = R32(0x93FCD8u);  // 002F4461 mov eax, [0x0093FCD8]
    if (R32(c.eax + 0x20u) != c.edi) {  // 002F4469 jz 0x002F4477
        if (R32(0x92F548u) == c.edi) goto loc_002F44F9;  // 002F4471 jz 0x002F44F9
    }
    CallAt(c, 0x002F3DE0, 0x002F447C);  // 002F4477 call 0x002F3DE0
    if (c.eax != 0) {  // 002F447E jz 0x002F448E
        W32(0x92BE90u, c.edi);  // 002F4480 mov [0x0092BE90], edi
        W32(0x92BE94u, c.edi);  // 002F4486 mov [0x0092BE94], edi
        c.edi = Pop(c);  // 002F448C pop edi
        return Ret(c);  // 002F448D ret
    }
    if (R32(0x92F548u) == c.edi) {  // 002F4494 jnz 0x002F44A9
        Push(c, c.esi);  // 002F4496 push esi
        CallAt(c, 0x002C4E50, 0x002F449C);  // 002F4497 call 0x002C4E50
        c.esp = c.esp + 0x4u;  // 002F449C add esp, 0x04
        W32(0x92F548u, 0x1u);  // 002F449F mov dword ptr [0x0092F548], 0x01
    }
    c.edx = R32(0x95F50Cu);  // 002F44A9 mov edx, [0x0095F50C]
    Push(c, 0x13u);  // 002F44AF push 0x13
    CallAt(c, 0x002A84E0, 0x002F44B6);  // 002F44B1 call 0x002A84E0
    c.esp = c.esp + 0x4u;  // 002F44B6 add esp, 0x04
    ua = c.eax; ub = 0x70000000u;
    W32(0x92F094u, c.eax);  // 002F44BE mov [0x0092F094], eax
    if (int32_t(ua) <= int32_t(ub)) {  // 002F44C3 jnle 0x002F44DB
        c.edx = R32(0x927E90u);  // 002F44C5 mov edx, [0x00927E90]
        c.eax = R32(0x927E94u);  // 002F44CB mov eax, [0x00927E94]
        c.ecx = 0x7FFFFFFEu;  // 002F44D0 mov ecx, 0x7FFFFFFE
        c.ecx = c.ecx - c.edx;  // 002F44D5 sub ecx, edx
        if (int32_t(c.eax) < int32_t(c.ecx)) goto loc_002F44EB;  // 002F44D9 jl 0x002F44EB
    }
    CallAt(c, 0x002A6E00, 0x002F44E0);  // 002F44DB call 0x002A6E00
    c.eax = 0x832B88u;  // 002F44E0 mov eax, 0x832B88
    c.edi = Pop(c);  // 002F44E5 pop edi
    return Jump(c, 0x002AABB0);  // 002F44E6 jmp 0x002AABB0
loc_002F44EB:
    Push(c, c.esi);  // 002F44EB push esi
    CallAt(c, 0x002F2E40, 0x002F44F1);  // 002F44EC call 0x002F2E40
    c.esp = c.esp + 0x4u;  // 002F44F1 add esp, 0x04
    CallAt(c, 0x002E6D80, 0x002F44F9);  // 002F44F4 call 0x002E6D80
loc_002F44F9:
    W32(0x92BE94u, c.edi);  // 002F44F9 mov [0x0092BE94], edi
    W32(0x92BE90u, c.esi);  // 002F44FF mov [0x0092BE90], esi
    c.edi = Pop(c);  // 002F4505 pop edi
    return Ret(c);  // 002F4506 ret
}

// AnimJob_IsDone: whether an anim job (ecx) has ended: its entity's context (0x95f638 slot +0x38, +0xdc) or its flag +0x18; when done its result +0x10 is returned and +0xc set (ret 4)
void AnimJob_IsDone(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.edx = R32(c.ecx + 0x18u);  // 002F6450 mov edx, [ecx+0x18]
    ua = c.edx; ub = 0x1u;
    Push(c, c.esi);  // 002F6456 push esi
    c.esi = R32(0x95F638u);  // 002F6457 mov esi, [0x0095F638]
    if (ua != ub) goto loc_002F6483;  // 002F645D jnz 0x002F6483
    c.eax = R32(c.ecx + 0x14u);  // 002F645F mov eax, [ecx+0x14]
    c.eax = R32(c.eax + 0x28u);  // 002F6462 mov eax, [eax+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_002F6483;  // 002F6468 jz 0x002F6483
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);  // 002F646A mov eax, [esi+eax*4+0x38]
    if (c.eax == 0) goto loc_002F6483;  // 002F6470 jz 0x002F6483
    Push(c, c.edi);  // 002F6472 push edi
    c.edi = R32(c.eax + 0xDCu);  // 002F6473 mov edi, [eax+0xDC]
    SetLow8(c.eax, (c.edi == 0) ? 1u : 0u);  // 002F647B setz al
    ua = (c.eax & 0xFF);
    c.edi = Pop(c);  // 002F6480 pop edi
    if (ua != 0) goto loc_002F64A8;  // 002F6481 jnz 0x002F64A8
loc_002F6483:
    if (c.edx != 0) goto loc_002F64B3;  // 002F6485 jnz 0x002F64B3
    c.edx = R32(c.ecx + 0x14u);  // 002F6487 mov edx, [ecx+0x14]
    c.eax = R32(c.edx + 0x28u);  // 002F648A mov eax, [edx+0x28]
    if (c.eax == 0xFFFFFFFFu) goto loc_002F64A8;  // 002F6490 jz 0x002F64A8
    c.eax = R32(c.esi + c.eax * 4 + 0x38u);  // 002F6492 mov eax, [esi+eax*4+0x38]
    if (c.eax == 0) goto loc_002F64A8;  // 002F6498 jz 0x002F64A8
    SetLow8(c.eax, (R32(c.eax + 0xDCu) == 0x3u) ? 1u : 0u);  // 002F64A1 setz al
    if ((c.eax & 0xFF) == 0) goto loc_002F64B3;  // 002F64A6 jz 0x002F64B3
loc_002F64A8:
    c.eax = R32(c.ecx + 0x10u);  // 002F64A8 mov eax, [ecx+0x10]
    W8(c.ecx + 0xCu, uint8_t(0x1u));  // 002F64AB mov byte ptr [ecx+0x0C], 0x01
    c.esi = Pop(c);  // 002F64AF pop esi
    return Ret(c, 0x4);  // 002F64B0 ret 0x04
loc_002F64B3:
    c.eax = 0u;  // 002F64B3 xor eax, eax
    c.esi = Pop(c);  // 002F64B5 pop esi
    return Ret(c, 0x4);  // 002F64B6 ret 0x04
}

// SmallHeap_Create: the small-block heap (sizes 0x100 of 0x40, 0x4b0 bytes) made (0x3c bytes, 0x44770) and kept at 0x95f490
void SmallHeap_Create(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 002F67A0 sub esp, 0xC4
    Push(c, c.edi);  // 002F67A6 push edi
    c.edi = 0u;  // 002F67A7 xor edi, edi
    W32(c.esp + 0x4u, c.edi);  // 002F67A9 mov [esp+0x04], edi
    c.eax = c.esp + 0x10u;  // 002F67AD lea eax, [esp+0x10]
    c.ecx = 0x10u;  // 002F67B1 mov ecx, 0x10
    c.edx = 0x4u;  // 002F67B6 mov edx, 0x04
    goto loc_002F67C0;  // 002F67BB jmp 0x002F67C0
loc_002F67C0:
    W32(c.eax - 0x8u, c.edi);  // 002F67C0 mov [eax-0x08], edi
    W32(c.eax - 0x4u, c.edx);  // 002F67C3 mov [eax-0x04], edx
    W32(c.eax, c.edi);  // 002F67C6 mov [eax], edi
    c.eax = c.eax + 0xCu;  // 002F67C8 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 002F67CB dec ecx
    if (c.ecx != 0) goto loc_002F67C0;  // 002F67CC jnz 0x002F67C0
    c.eax = R32(c.esp + 0x4u);  // 002F67CE mov eax, [esp+0x04]
    ua = c.eax; ub = 0x10u;
    Push(c, c.esi);  // 002F67D5 push esi
    c.ecx = 0x100u;  // 002F67D6 mov ecx, 0x100
    c.edx = 0x40u;  // 002F67DB mov edx, 0x40
    c.esi = 0x4B0u;  // 002F67E0 mov esi, 0x4B0
    if (int32_t(ua) < int32_t(ub)) {  // 002F67E5 jnl 0x002F67FA
        c.eax = c.eax + c.eax * 2;  // 002F67E7 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002F67EA lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002F67EE mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002F67F0 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002F67F3 mov [eax+0x08], esi
        W32(c.esp + 0x8u, R32(c.esp + 0x8u) + 1u);  // 002F67F6 inc [esp+0x08]
    }
    Push(c, 0x3Cu);  // 002F67FA push 0x3C
    CallAt(c, 0x00042C10, 0x002F6801);  // 002F67FC call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002F6801 add esp, 0x04
    ua = c.eax; ub = c.edi;
    c.esi = Pop(c);  // 002F6806 pop esi
    if (ua != ub) {  // 002F6807 jz 0x002F6825
        Push(c, c.edi);  // 002F6809 push edi
        Push(c, 0x1u);  // 002F680A push 0x01
        c.ecx = c.esp + 0xCu;  // 002F680C lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002F6810 push ecx
        c.ecx = c.eax;  // 002F6811 mov ecx, eax
        CallAt(c, 0x00044770, 0x002F6818);  // 002F6813 call 0x00044770
        W32(0x95F490u, c.eax);  // 002F6818 mov [0x0095F490], eax
        c.edi = Pop(c);  // 002F681D pop edi
        c.esp = c.esp + 0xC4u;  // 002F681E add esp, 0xC4
        return Ret(c);  // 002F6824 ret
    }
    W32(0x95F490u, c.edi);  // 002F6825 mov [0x0095F490], edi
    c.edi = Pop(c);  // 002F682B pop edi
    c.esp = c.esp + 0xC4u;  // 002F682C add esp, 0xC4
    return Ret(c);  // 002F6832 ret
}

// Ent_SetLookTarget: an entity's look target (handle checked in the table 0x97a968): its actor (+0x248) gets the flag +0x1c8, the target's number +0x1cc and the offset vector (zero when the argument's is zero); an error when the actor has no head (+0x350)
void Ent_SetLookTarget(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F69D0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F69D4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F69D6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6ABE;  // 002F69E0 jnl 0x002F6ABE
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F69E6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F69ED shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6ABE;  // 002F69F2 jnz 0x002F6ABE
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F69F8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6ABE;  // 002F6A01 jz 0x002F6ABE
    Push(c, c.esi);  // 002F6A07 push esi
    c.esi = R32(c.eax + 0x248u);  // 002F6A08 mov esi, [eax+0x248]
    if (c.esi == 0) goto loc_002F6ABD;  // 002F6A10 jz 0x002F6ABD
    c.xmm[0].f[0] = float(int32_t(R32(c.eax + 0x350u)));  // 002F6A16 cvtsi2ss xmm0, [eax+0x350]
    c.xmm[1] = X86Xmm{};  // 002F6A1E xorps xmm1, xmm1
    if (c.xmm[1].f[0] >= c.xmm[0].f[0]) {  // 002F6A24 jb 0x002F6A33
        Push(c, 0x831938u);  // 002F6A26 push 0x831938
        CallAt(c, 0x002A93D0, 0x002F6A30);  // 002F6A2B call 0x002A93D0
        c.esp = c.esp + 0x4u;  // 002F6A30 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0xCu);  // 002F6A33 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 002F6A37 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F6A39 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F6ABD;  // 002F6A43 jnl 0x002F6ABD
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F6A45 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F6A4C shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F6ABD;  // 002F6A51 jnz 0x002F6ABD
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F6A53 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F6ABD;  // 002F6A5C jz 0x002F6ABD
    Push(c, c.edi);  // 002F6A5E push edi
    c.edi = R32(c.esp + 0x14u);  // 002F6A5F mov edi, [esp+0x14]
    W32(c.esi + 0x1C8u, 0x1u);  // 002F6A63 mov dword ptr [esi+0x1C8], 0x01
    c.eax = R32(c.eax + 0x224u);  // 002F6A6D mov eax, [eax+0x224]
    c.ecx = c.edi;  // 002F6A73 mov ecx, edi
    W32(c.esi + 0x1CCu, c.eax);  // 002F6A75 mov [esi+0x1CC], eax
    CallAt(c, 0x00013E30, 0x002F6A80);  // 002F6A7B call 0x00013E30
    if ((c.eax & 0xFF) != 0) {  // 002F6A82 jz 0x002F6AA1
        c.eax = R32(c.edi);  // 002F6A84 mov eax, [edi]
        W32(c.esi + 0x1DCu, c.eax);  // 002F6A86 mov [esi+0x1DC], eax
        c.ecx = R32(c.edi + 0x4u);  // 002F6A8C mov ecx, [edi+0x04]
        W32(c.esi + 0x1E0u, c.ecx);  // 002F6A8F mov [esi+0x1E0], ecx
        c.edx = R32(c.edi + 0x8u);  // 002F6A95 mov edx, [edi+0x08]
        c.edi = Pop(c);  // 002F6A98 pop edi
        W32(c.esi + 0x1E4u, c.edx);  // 002F6A99 mov [esi+0x1E4], edx
        c.esi = Pop(c);  // 002F6A9F pop esi
        return Ret(c);  // 002F6AA0 ret
    }
    c.xmm[0] = X86Xmm{};  // 002F6AA1 xorps xmm0, xmm0
    W32(c.esi + 0x1DCu, c.xmm[0].u[0]);  // 002F6AA4 movss [esi+0x1DC], xmm0
    W32(c.esi + 0x1E0u, c.xmm[0].u[0]);  // 002F6AAC movss [esi+0x1E0], xmm0
    W32(c.esi + 0x1E4u, c.xmm[0].u[0]);  // 002F6AB4 movss [esi+0x1E4], xmm0
    c.edi = Pop(c);  // 002F6ABC pop edi
loc_002F6ABD:
    c.esi = Pop(c);  // 002F6ABD pop esi
loc_002F6ABE:
    return Ret(c);  // 002F6ABE ret
}

// Ent_GetWeaponAmmo: the ammo of a weapon (by name, 0x1f1443 against the names at 0x8d23a8) of an entity's inventory (+0x23c): its clip count (+0x280) by the weapon's slot (0x95f4d8 +0x5a0); 0 for a bad entity or weapon
void Ent_GetWeaponAmmo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F73C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F73C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F73C6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F73D0 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7487;  // 002F73D1 jnl 0x002F7487
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F73D7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F73DE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7487;  // 002F73E3 jnz 0x002F7487
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F73E9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F7487;  // 002F73F2 jz 0x002F7487
    c.eax = R32(c.ebx + 0x23Cu);  // 002F73F8 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F7487;  // 002F7400 jz 0x002F7487
    Push(c, c.ebp);  // 002F7406 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F7407 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F740B mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7410 push esi
    Push(c, c.edi);  // 002F7411 push edi
    if (ua != 0) {  // 002F7412 jz 0x002F7419
        c.edi = c.eax + 0x6u;  // 002F7414 lea edi, [eax+0x06]
        goto loc_002F741B;  // 002F7417 jmp 0x002F741B
    }
    c.edi = 0u;  // 002F7419 xor edi, edi
loc_002F741B:
    c.esi = 0u;  // 002F741B xor esi, esi
    c.ecx = c.ecx;  // 002F741D lea ecx, [ecx]
loc_002F7420:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7420 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7427 push eax
    Push(c, c.edi);  // 002F7428 push edi
    CallAt(c, 0x001F1443, 0x002F742E);  // 002F7429 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F742E add esp, 0x08
    if (c.eax != 0) {  // 002F7433 jz 0x002F743F
        c.esi = c.esi + 1u;  // 002F7435 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7420;  // 002F7439 jl 0x002F7420
        c.esi = 0u;  // 002F743B xor esi, esi
        goto loc_002F7443;  // 002F743D jmp 0x002F7443
    }
    if (c.esi != 0) goto loc_002F745F;  // 002F7441 jnz 0x002F745F
loc_002F7443:
    c.eax = R32(c.ebp);  // 002F7443 mov eax, [ebp]
    if (c.eax != 0) {  // 002F7448 jz 0x002F744F
        c.eax = c.eax + 0x6u;  // 002F744A add eax, 0x06
        goto loc_002F7451;  // 002F744D jmp 0x002F7451
    }
    c.eax = 0u;  // 002F744F xor eax, eax
loc_002F7451:
    Push(c, c.eax);  // 002F7451 push eax
    Push(c, 0x831CB0u);  // 002F7452 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F745C);  // 002F7457 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F745C add esp, 0x08
loc_002F745F:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F745F mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F7465 movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F746F pop edi
    c.esi = Pop(c);  // 002F7470 pop esi
    c.ebp = Pop(c);  // 002F7471 pop ebp
    if (ua == 0) goto loc_002F7487;  // 002F7472 jz 0x002F7487
    c.edx = R32(0x95F4D8u);  // 002F7474 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F747A mov eax, [edx+eax*4]
    c.eax = R32(c.eax + 0x5A0u);  // 002F747D mov eax, [eax+0x5A0]
    if (c.eax != 0) goto loc_002F748B;  // 002F7485 jnz 0x002F748B
loc_002F7487:
    c.eax = 0u;  // 002F7487 xor eax, eax
    c.ebx = Pop(c);  // 002F7489 pop ebx
    return Ret(c);  // 002F748A ret
loc_002F748B:
    c.eax = R32(c.ecx + c.eax * 4 + 0x280u);  // 002F748B mov eax, [ecx+eax*4+0x280]
    c.ebx = Pop(c);  // 002F7492 pop ebx
    return Ret(c);  // 002F7493 ret
}

// Ent_SetWeaponAmmo: the clip (+0x280, at most 0x935338) or reserve (+0x110, at most 0x929818) ammo of a named weapon of an entity's inventory set, clamped at 0
void Ent_SetWeaponAmmo(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F74A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F74A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F74A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F75D9;  // 002F74B0 jnl 0x002F75D9
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F74B6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F74BD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F75D9;  // 002F74C2 jnz 0x002F75D9
    Push(c, c.ebx);  // 002F74C8 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F74C9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F75D8;  // 002F74D2 jz 0x002F75D8
    c.eax = R32(c.ebx + 0x23Cu);  // 002F74D8 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F75D8;  // 002F74E0 jz 0x002F75D8
    Push(c, c.ebp);  // 002F74E6 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F74E7 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F74EB mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F74F0 push esi
    Push(c, c.edi);  // 002F74F1 push edi
    if (ua != 0) {  // 002F74F2 jz 0x002F74F9
        c.edi = c.eax + 0x6u;  // 002F74F4 lea edi, [eax+0x06]
        goto loc_002F74FB;  // 002F74F7 jmp 0x002F74FB
    }
    c.edi = 0u;  // 002F74F9 xor edi, edi
loc_002F74FB:
    c.esi = 0u;  // 002F74FB xor esi, esi
    c.ecx = c.ecx;  // 002F74FD lea ecx, [ecx]
loc_002F7500:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7500 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7507 push eax
    Push(c, c.edi);  // 002F7508 push edi
    CallAt(c, 0x001F1443, 0x002F750E);  // 002F7509 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F750E add esp, 0x08
    if (c.eax != 0) {  // 002F7513 jz 0x002F751F
        c.esi = c.esi + 1u;  // 002F7515 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7500;  // 002F7519 jl 0x002F7500
        c.esi = 0u;  // 002F751B xor esi, esi
        goto loc_002F7523;  // 002F751D jmp 0x002F7523
    }
    if (c.esi != 0) goto loc_002F753F;  // 002F7521 jnz 0x002F753F
loc_002F7523:
    c.eax = R32(c.ebp);  // 002F7523 mov eax, [ebp]
    if (c.eax != 0) {  // 002F7528 jz 0x002F752F
        c.eax = c.eax + 0x6u;  // 002F752A add eax, 0x06
        goto loc_002F7531;  // 002F752D jmp 0x002F7531
    }
    c.eax = 0u;  // 002F752F xor eax, eax
loc_002F7531:
    Push(c, c.eax);  // 002F7531 push eax
    Push(c, 0x831CB0u);  // 002F7532 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F753C);  // 002F7537 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F753C add esp, 0x08
loc_002F753F:
    c.edi = R32(c.ebx + 0x23Cu);  // 002F753F mov edi, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.edi + c.esi * 1 + 0x3F8u)))));  // 002F7545 movsx eax, byte ptr [edi+esi*1+0x3F8]
    if (c.eax == 0) goto loc_002F75D5;  // 002F754F jz 0x002F75D5
    c.ecx = R32(0x95F4D8u);  // 002F7555 mov ecx, [0x0095F4D8]
    c.eax = R32(c.ecx + c.eax * 4);  // 002F755B mov eax, [ecx+eax*4]
    c.ecx = R32(c.eax + 0x6ECu);  // 002F755E mov ecx, [eax+0x6EC]
    if (c.ecx != 0) {  // 002F7566 jz 0x002F75A1
        c.ecx = R32(c.eax + 0x5A0u);  // 002F7568 mov ecx, [eax+0x5A0]
        if (c.ecx == 0) goto loc_002F75D5;  // 002F7570 jz 0x002F75D5
        c.eax = R32(c.esp + 0x1Cu);  // 002F7572 mov eax, [esp+0x1C]
        if (int32_t(c.eax) < 0) {  // 002F7578 jnl 0x002F7588
            c.eax = 0u;  // 002F757A xor eax, eax
            W32(c.edi + c.ecx * 4 + 0x280u, c.eax);  // 002F757C mov [edi+ecx*4+0x280], eax
            c.edi = Pop(c);  // 002F7583 pop edi
            c.esi = Pop(c);  // 002F7584 pop esi
            c.ebp = Pop(c);  // 002F7585 pop ebp
            c.ebx = Pop(c);  // 002F7586 pop ebx
            return Ret(c);  // 002F7587 ret
        }
        c.edx = R32(c.ecx * 4 + 0x935338u);  // 002F7588 mov edx, [ecx*4+0x935338]
        if (int32_t(c.eax) > int32_t(c.edx)) {  // 002F7591 jle 0x002F7595
            c.eax = c.edx;  // 002F7593 mov eax, edx
        }
        W32(c.edi + c.ecx * 4 + 0x280u, c.eax);  // 002F7595 mov [edi+ecx*4+0x280], eax
        c.edi = Pop(c);  // 002F759C pop edi
        c.esi = Pop(c);  // 002F759D pop esi
        c.ebp = Pop(c);  // 002F759E pop ebp
        c.ebx = Pop(c);  // 002F759F pop ebx
        return Ret(c);  // 002F75A0 ret
    }
    c.ecx = R32(c.eax + 0x598u);  // 002F75A1 mov ecx, [eax+0x598]
    if (c.ecx == 0) goto loc_002F75D5;  // 002F75A9 jz 0x002F75D5
    c.eax = R32(c.esp + 0x1Cu);  // 002F75AB mov eax, [esp+0x1C]
    if (int32_t(c.eax) < 0) {  // 002F75B1 jnl 0x002F75C1
        c.eax = 0u;  // 002F75B3 xor eax, eax
        W32(c.edi + c.ecx * 4 + 0x110u, c.eax);  // 002F75B5 mov [edi+ecx*4+0x110], eax
        c.edi = Pop(c);  // 002F75BC pop edi
        c.esi = Pop(c);  // 002F75BD pop esi
        c.ebp = Pop(c);  // 002F75BE pop ebp
        c.ebx = Pop(c);  // 002F75BF pop ebx
        return Ret(c);  // 002F75C0 ret
    }
    c.edx = R32(c.ecx * 4 + 0x929818u);  // 002F75C1 mov edx, [ecx*4+0x929818]
    if (int32_t(c.eax) > int32_t(c.edx)) {  // 002F75CA jle 0x002F75CE
        c.eax = c.edx;  // 002F75CC mov eax, edx
    }
    W32(c.edi + c.ecx * 4 + 0x110u, c.eax);  // 002F75CE mov [edi+ecx*4+0x110], eax
loc_002F75D5:
    c.edi = Pop(c);  // 002F75D5 pop edi
    c.esi = Pop(c);  // 002F75D6 pop esi
    c.ebp = Pop(c);  // 002F75D7 pop ebp
loc_002F75D8:
    c.ebx = Pop(c);  // 002F75D8 pop ebx
loc_002F75D9:
    return Ret(c);  // 002F75D9 ret
}

// Ent_GetWeaponAmmoAny: the clip (+0x280) or reserve (+0x110) ammo of a named weapon of an entity's inventory, by whether the weapon uses a clip (+0x6ec)
void Ent_GetWeaponAmmoAny(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F75E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F75E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F75E6 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.ebx);  // 002F75F0 push ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F7689;  // 002F75F1 jnl 0x002F7689
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F75F7 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F75FE shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F7689;  // 002F7603 jnz 0x002F7689
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F7609 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F7689;  // 002F7612 jz 0x002F7689
    c.eax = R32(c.ebx + 0x23Cu);  // 002F7614 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F7689;  // 002F761C jz 0x002F7689
    Push(c, c.ebp);  // 002F761E push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F761F mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F7623 mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F7628 push esi
    Push(c, c.edi);  // 002F7629 push edi
    if (ua != 0) {  // 002F762A jz 0x002F7631
        c.edi = c.eax + 0x6u;  // 002F762C lea edi, [eax+0x06]
        goto loc_002F7633;  // 002F762F jmp 0x002F7633
    }
    c.edi = 0u;  // 002F7631 xor edi, edi
loc_002F7633:
    c.esi = 0u;  // 002F7633 xor esi, esi
loc_002F7635:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7635 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F763C push eax
    Push(c, c.edi);  // 002F763D push edi
    CallAt(c, 0x001F1443, 0x002F7643);  // 002F763E call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F7643 add esp, 0x08
    if (c.eax != 0) {  // 002F7648 jz 0x002F7654
        c.esi = c.esi + 1u;  // 002F764A inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7635;  // 002F764E jl 0x002F7635
        c.esi = 0u;  // 002F7650 xor esi, esi
        goto loc_002F7658;  // 002F7652 jmp 0x002F7658
    }
    if (c.esi != 0) goto loc_002F7674;  // 002F7656 jnz 0x002F7674
loc_002F7658:
    c.eax = R32(c.ebp);  // 002F7658 mov eax, [ebp]
    if (c.eax != 0) {  // 002F765D jz 0x002F7664
        c.eax = c.eax + 0x6u;  // 002F765F add eax, 0x06
        goto loc_002F7666;  // 002F7662 jmp 0x002F7666
    }
    c.eax = 0u;  // 002F7664 xor eax, eax
loc_002F7666:
    Push(c, c.eax);  // 002F7666 push eax
    Push(c, 0x831CB0u);  // 002F7667 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F7671);  // 002F766C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F7671 add esp, 0x08
loc_002F7674:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F7674 mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F767A movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F7684 pop edi
    c.esi = Pop(c);  // 002F7685 pop esi
    c.ebp = Pop(c);  // 002F7686 pop ebp
    if (ua != 0) goto loc_002F768D;  // 002F7687 jnz 0x002F768D
loc_002F7689:
    c.eax = 0u;  // 002F7689 xor eax, eax
    c.ebx = Pop(c);  // 002F768B pop ebx
    return Ret(c);  // 002F768C ret
loc_002F768D:
    c.edx = R32(0x95F4D8u);  // 002F768D mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F7693 mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x6ECu);  // 002F7696 mov edx, [eax+0x6EC]
    if (c.edx != 0) {  // 002F769E jz 0x002F76AF
        c.eax = R32(c.eax + 0x5A0u);  // 002F76A0 mov eax, [eax+0x5A0]
        c.eax = R32(c.ecx + c.eax * 4 + 0x280u);  // 002F76A6 mov eax, [ecx+eax*4+0x280]
        c.ebx = Pop(c);  // 002F76AD pop ebx
        return Ret(c);  // 002F76AE ret
    }
    c.edx = R32(c.eax + 0x598u);  // 002F76AF mov edx, [eax+0x598]
    c.eax = R32(c.ecx + c.edx * 4 + 0x110u);  // 002F76B5 mov eax, [ecx+edx*4+0x110]
    c.ebx = Pop(c);  // 002F76BC pop ebx
    return Ret(c);  // 002F76BD ret
}

// Ent_GetWeaponName: the script string of a named weapon of an entity's inventory written to the second argument, the empty string (0x984cb0) when it has none
void Ent_GetWeaponName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F78A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F78A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F78A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F797B;  // 002F78B0 jnl 0x002F797B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F78B6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F78BD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F797B;  // 002F78C2 jnz 0x002F797B
    Push(c, c.ebx);  // 002F78C8 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 002F78C9 mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_002F797A;  // 002F78D2 jz 0x002F797A
    c.eax = R32(c.ebx + 0x23Cu);  // 002F78D8 mov eax, [ebx+0x23C]
    if (c.eax == 0) goto loc_002F797A;  // 002F78E0 jz 0x002F797A
    Push(c, c.ebp);  // 002F78E6 push ebp
    c.ebp = R32(c.esp + 0x10u);  // 002F78E7 mov ebp, [esp+0x10]
    c.eax = R32(c.ebp);  // 002F78EB mov eax, [ebp]
    ua = c.eax;
    Push(c, c.esi);  // 002F78F0 push esi
    Push(c, c.edi);  // 002F78F1 push edi
    if (ua != 0) {  // 002F78F2 jz 0x002F78F9
        c.edi = c.eax + 0x6u;  // 002F78F4 lea edi, [eax+0x06]
        goto loc_002F78FB;  // 002F78F7 jmp 0x002F78FB
    }
    c.edi = 0u;  // 002F78F9 xor edi, edi
loc_002F78FB:
    c.esi = 0u;  // 002F78FB xor esi, esi
    c.ecx = c.ecx;  // 002F78FD lea ecx, [ecx]
loc_002F7900:
    c.eax = R32(c.esi * 4 + 0x8D23A8u);  // 002F7900 mov eax, [esi*4+0x8D23A8]
    Push(c, c.eax);  // 002F7907 push eax
    Push(c, c.edi);  // 002F7908 push edi
    CallAt(c, 0x001F1443, 0x002F790E);  // 002F7909 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002F790E add esp, 0x08
    if (c.eax != 0) {  // 002F7913 jz 0x002F791F
        c.esi = c.esi + 1u;  // 002F7915 inc esi
        if (int32_t(c.esi) < int32_t(0x7u)) goto loc_002F7900;  // 002F7919 jl 0x002F7900
        c.esi = 0u;  // 002F791B xor esi, esi
        goto loc_002F7923;  // 002F791D jmp 0x002F7923
    }
    if (c.esi != 0) goto loc_002F793F;  // 002F7921 jnz 0x002F793F
loc_002F7923:
    c.eax = R32(c.ebp);  // 002F7923 mov eax, [ebp]
    if (c.eax != 0) {  // 002F7928 jz 0x002F792F
        c.eax = c.eax + 0x6u;  // 002F792A add eax, 0x06
        goto loc_002F7931;  // 002F792D jmp 0x002F7931
    }
    c.eax = 0u;  // 002F792F xor eax, eax
loc_002F7931:
    Push(c, c.eax);  // 002F7931 push eax
    Push(c, 0x831CB0u);  // 002F7932 push 0x831CB0
    CallAt(c, 0x002A93D0, 0x002F793C);  // 002F7937 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002F793C add esp, 0x08
loc_002F793F:
    c.ecx = R32(c.ebx + 0x23Cu);  // 002F793F mov ecx, [ebx+0x23C]
    c.eax = uint32_t(int32_t(int8_t(uint32_t(R8(c.ecx + c.esi * 1 + 0x3F8u)))));  // 002F7945 movsx eax, byte ptr [ecx+esi*1+0x3F8]
    ua = c.eax;
    c.edi = Pop(c);  // 002F794F pop edi
    c.esi = Pop(c);  // 002F7950 pop esi
    c.ebp = Pop(c);  // 002F7951 pop ebp
    if (ua == 0) {  // 002F7952 jnz 0x002F7964
        c.ecx = R32(c.esp + 0x10u);  // 002F7954 mov ecx, [esp+0x10]
        Push(c, 0x984CB0u);  // 002F7958 push 0x984CB0
        CallAt(c, 0x0011D600, 0x002F7962);  // 002F795D call 0x0011D600
        c.ebx = Pop(c);  // 002F7962 pop ebx
        return Ret(c);  // 002F7963 ret
    }
    c.edx = R32(0x95F4D8u);  // 002F7964 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F796A mov eax, [edx+eax*4]
    c.ecx = R32(c.eax + 0x8u);  // 002F796D mov ecx, [eax+0x08]
    Push(c, c.ecx);  // 002F7970 push ecx
    c.ecx = R32(c.esp + 0x14u);  // 002F7971 mov ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x002F797A);  // 002F7975 call 0x0011DD20
loc_002F797A:
    c.ebx = Pop(c);  // 002F797A pop ebx
loc_002F797B:
    return Ret(c);  // 002F797B ret
}

// Ent_GetWeaponTotalAmmo: whether an entity holds a weapon (by name hash, 0x292fe0, 0x2acb00, in its bit mask): its clip plus reserve ammo written to the third argument
void Ent_GetWeaponTotalAmmo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F8160 mov ecx, [esp+0x04]
    Push(c, c.ebx);  // 002F8164 push ebx
    c.eax = c.ecx;  // 002F8165 mov eax, ecx
    Push(c, c.ebp);  // 002F8167 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002F8168 mov ebp, [esp+0x14]
    c.eax = c.eax & 0xFFFu;  // 002F816C and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002F8176 push edi
    W32(c.ebp, 0x0u);  // 002F8177 mov dword ptr [ebp], 0x00
    if (int32_t(ua) >= int32_t(ub)) goto loc_002F81A3;  // 002F817E jnl 0x002F81A3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8180 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8187 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F81A3;  // 002F818C jnz 0x002F81A3
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F818E mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002F81A3;  // 002F8197 jz 0x002F81A3
    c.ebx = R32(c.edi + 0x23Cu);  // 002F8199 mov ebx, [edi+0x23C]
    if (c.ebx != 0) goto loc_002F81A9;  // 002F81A1 jnz 0x002F81A9
loc_002F81A3:
    c.edi = Pop(c);  // 002F81A3 pop edi
    c.ebp = Pop(c);  // 002F81A4 pop ebp
    SetLow8(c.eax, 0u);  // 002F81A5 xor al, al
    c.ebx = Pop(c);  // 002F81A7 pop ebx
    return Ret(c);  // 002F81A8 ret
loc_002F81A9:
    c.eax = R32(c.esp + 0x14u);  // 002F81A9 mov eax, [esp+0x14]
    c.eax = R32(c.eax);  // 002F81AD mov eax, [eax]
    ua = c.eax;
    Push(c, c.esi);  // 002F81B1 push esi
    if (ua == 0) goto loc_002F81CE;  // 002F81B2 jz 0x002F81CE
    c.edx = c.eax + 0x6u;  // 002F81B4 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002F81CE;  // 002F81B9 jz 0x002F81CE
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002F81CE;  // 002F81BE jz 0x002F81CE
    CallAt(c, 0x00292FE0, 0x002F81C5);  // 002F81C0 call 0x00292FE0
    c.esi = c.eax;  // 002F81C5 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002F81CC);  // 002F81C7 call 0x002ACB00
    goto loc_002F81D0;  // 002F81CC jmp 0x002F81D0
loc_002F81CE:
    SetLow8(c.eax, 0u);  // 002F81CE xor al, al
loc_002F81D0:
    c.eax = (c.eax & 0xFF);  // 002F81D0 movzx eax, al
    c.ecx = c.eax;  // 002F81D3 mov ecx, eax
    c.ecx = c.ecx & 0x1Fu;  // 002F81D5 and ecx, 0x1F
    c.edx = 0x1u;  // 002F81D8 mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002F81DD shl edx, cl
    c.ecx = c.eax;  // 002F81DF mov ecx, eax
    c.ecx = uint32_t(int32_t(c.ecx) >> 5u);  // 002F81E1 sar ecx, 0x05
    if ((R32(c.ebx + c.ecx * 4 + 0x3F0u) & c.edx) == 0) {  // 002F81EB jnz 0x002F81F4
        c.esi = Pop(c);  // 002F81ED pop esi
        c.edi = Pop(c);  // 002F81EE pop edi
        c.ebp = Pop(c);  // 002F81EF pop ebp
        SetLow8(c.eax, 0u);  // 002F81F0 xor al, al
        c.ebx = Pop(c);  // 002F81F2 pop ebx
        return Ret(c);  // 002F81F3 ret
    }
    c.edx = R32(0x95F4D8u);  // 002F81F4 mov edx, [0x0095F4D8]
    c.eax = R32(c.edx + c.eax * 4);  // 002F81FA mov eax, [edx+eax*4]
    c.edx = R32(c.eax + 0x5A0u);  // 002F81FD mov edx, [eax+0x5A0]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F8203 mov ecx, [edi+0x23C]
    c.eax = R32(c.eax + 0x598u);  // 002F8209 mov eax, [eax+0x598]
    c.esi = R32(c.ecx + c.eax * 4 + 0x110u);  // 002F820F mov esi, [ecx+eax*4+0x110]
    c.edx = R32(c.ecx + c.edx * 4 + 0x280u);  // 002F8216 mov edx, [ecx+edx*4+0x280]
    c.edx = c.edx + c.esi;  // 002F821D add edx, esi
    c.esi = Pop(c);  // 002F821F pop esi
    c.edi = Pop(c);  // 002F8220 pop edi
    W32(c.ebp, c.edx);  // 002F8221 mov [ebp], edx
    c.ebp = Pop(c);  // 002F8224 pop ebp
    SetLow8(c.eax, 0x1u);  // 002F8225 mov al, 0x01
    c.ebx = Pop(c);  // 002F8227 pop ebx
    return Ret(c);  // 002F8228 ret
}

// Ent_ClearWeapons: every weapon of an entity's inventory (0x95f4d4 of them) loses its ammo and is taken out of its slot (0x2b5530); +0x80 cleared
void Ent_ClearWeapons(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002F82A0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F82A4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F82A6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8352;  // 002F82B0 jnl 0x002F8352
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F82B6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F82BD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8352;  // 002F82C2 jnz 0x002F8352
    Push(c, c.edi);  // 002F82C8 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002F82C9 mov edi, [eax*8+0x97A968]
    c.eax = 0u;  // 002F82D0 xor eax, eax
    if (c.edi == c.eax) goto loc_002F8351;  // 002F82D4 jz 0x002F8351
    c.ecx = R32(c.edi + 0x23Cu);  // 002F82D6 mov ecx, [edi+0x23C]
    if (c.ecx == c.eax) goto loc_002F8351;  // 002F82DE jz 0x002F8351
    Push(c, c.ebp);  // 002F82E0 push ebp
    c.ebp = R32(0x95F4D4u);  // 002F82E1 mov ebp, [0x0095F4D4]
    Push(c, c.esi);  // 002F82E7 push esi
    c.esi = 0x1u;  // 002F82E8 mov esi, 0x01
    ua = c.ebp; ub = c.esi;
    W32(c.ecx + 0x80u, c.eax);  // 002F82EF mov [ecx+0x80], eax
    if (int32_t(ua) < int32_t(ub)) goto loc_002F834F;  // 002F82F5 jl 0x002F834F
    Push(c, c.ebx);  // 002F82F7 push ebx
    c.ebx = R32(0x95F4D8u);  // 002F82F8 mov ebx, [0x0095F4D8]
    goto loc_002F8310;  // 002F82FE jmp 0x002F8310
loc_002F8300:
    c.eax = 0u;  // 002F8300 xor eax, eax
    goto loc_002F8310;  // 002F8302 jmp 0x002F8310
loc_002F8310:
    c.ecx = R32(c.ebx + c.esi * 4);  // 002F8310 mov ecx, [ebx+esi*4]
    c.edx = R32(c.ecx + 0x598u);  // 002F8313 mov edx, [ecx+0x598]
    c.ecx = R32(c.edi + 0x23Cu);  // 002F8319 mov ecx, [edi+0x23C]
    W32(c.ecx + c.edx * 4 + 0x110u, c.eax);  // 002F831F mov [ecx+edx*4+0x110], eax
    c.edx = R32(c.ebx + c.esi * 4);  // 002F8326 mov edx, [ebx+esi*4]
    c.ecx = R32(c.edx + 0x5A0u);  // 002F8329 mov ecx, [edx+0x5A0]
    c.edx = R32(c.edi + 0x23Cu);  // 002F832F mov edx, [edi+0x23C]
    W32(c.edx + c.ecx * 4 + 0x280u, c.eax);  // 002F8335 mov [edx+ecx*4+0x280], eax
    c.ecx = R32(c.edi + 0x23Cu);  // 002F833C mov ecx, [edi+0x23C]
    c.eax = c.esi;  // 002F8342 mov eax, esi
    CallAt(c, 0x002B5530, 0x002F8349);  // 002F8344 call 0x002B5530
    c.esi = c.esi + 1u;  // 002F8349 inc esi
    if (int32_t(c.esi) <= int32_t(c.ebp)) goto loc_002F8300;  // 002F834C jle 0x002F8300
    c.ebx = Pop(c);  // 002F834E pop ebx
loc_002F834F:
    c.esi = Pop(c);  // 002F834F pop esi
    c.ebp = Pop(c);  // 002F8350 pop ebp
loc_002F8351:
    c.edi = Pop(c);  // 002F8351 pop edi
loc_002F8352:
    return Ret(c);  // 002F8352 ret
}

// Ent_HasAnyWeaponSlot: whether any of an entity's inventory slots (+0xa4 .. +0xbc count) is not empty
void Ent_HasAnyWeaponSlot(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8E00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8E04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8E06 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8E35;  // 002F8E10 jnl 0x002F8E35
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8E12 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8E19 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8E35;  // 002F8E1E jnz 0x002F8E35
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8E20 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8E35;  // 002F8E29 jz 0x002F8E35
    c.ecx = R32(c.eax + 0x240u);  // 002F8E2B mov ecx, [eax+0x240]
    if (c.ecx != 0) goto loc_002F8E38;  // 002F8E33 jnz 0x002F8E38
loc_002F8E35:
    c.eax = 0u;  // 002F8E35 xor eax, eax
    return Ret(c);  // 002F8E37 ret
loc_002F8E38:
    c.edx = R32(c.ecx + 0xBCu);  // 002F8E38 mov edx, [ecx+0xBC]
    c.eax = 0u;  // 002F8E3E xor eax, eax
    if (int32_t(c.edx) < 0) goto loc_002F8E5D;  // 002F8E42 jl 0x002F8E5D
    c.ecx = c.ecx + 0xA4u;  // 002F8E44 add ecx, 0xA4
    c.ebx = c.ebx;  // 002F8E4A lea ebx, [ebx]
loc_002F8E50:
    if (R32(c.ecx) == 0x9u) goto loc_002F8E60;  // 002F8E53 jz 0x002F8E60
    c.eax = c.eax + 1u;  // 002F8E55 inc eax
    c.ecx = c.ecx + 0x4u;  // 002F8E56 add ecx, 0x04
    if (int32_t(c.eax) <= int32_t(c.edx)) goto loc_002F8E50;  // 002F8E5B jle 0x002F8E50
loc_002F8E5D:
    c.eax = 0u;  // 002F8E5D xor eax, eax
    return Ret(c);  // 002F8E5F ret
loc_002F8E60:
    c.eax = 0x1u;  // 002F8E60 mov eax, 0x01
    return Ret(c);  // 002F8E65 ret
}

// Ent_PopActorState: an entity's actor state popped (0x2000e0) when it has an inventory with a state (+0xbc) and the setting 0x94cbb4 allows
void Ent_PopActorState(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002F8E70 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002F8E74 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002F8E76 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002F8EC4;  // 002F8E80 jnl 0x002F8EC4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002F8E82 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002F8E89 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002F8EC4;  // 002F8E8E jnz 0x002F8EC4
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002F8E90 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002F8EC4;  // 002F8E99 jz 0x002F8EC4
    c.eax = R32(c.eax + 0x240u);  // 002F8E9B mov eax, [eax+0x240]
    if (c.eax == 0) goto loc_002F8EC4;  // 002F8EA3 jz 0x002F8EC4
    c.ecx = R32(0x94CBB4u);  // 002F8EA5 mov ecx, [0x0094CBB4]
    if (int32_t(c.ecx) > 0) goto loc_002F8EC4;  // 002F8EAD jnle 0x002F8EC4
    c.ecx = R32(c.eax + 0xBCu);  // 002F8EAF mov ecx, [eax+0xBC]
    if (R32(c.eax + c.ecx * 4 + 0xA4u) != 0x9u) goto loc_002F8EC4;  // 002F8EBD jnz 0x002F8EC4
    return Jump(c, 0x002000E0);  // 002F8EBF jmp 0x002000E0
loc_002F8EC4:
    return Ret(c);  // 002F8EC4 ret
}

// Ent_SetActorAlertMode: an entity's actor (+0x24c) set to mode 1 or 2 by the name given (0x83208c, 0x832084); errors for an entity with no actor or a bad name
void Ent_SetActorAlertMode(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA2C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA2C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA2C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA360;  // 002FA2D0 jnl 0x002FA360
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA2D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA2DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA360;  // 002FA2E2 jnz 0x002FA360
    Push(c, c.esi);  // 002FA2E4 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 002FA2E5 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_002FA35F;  // 002FA2EE jz 0x002FA35F
    c.eax = R32(c.esi + 0x24Cu);  // 002FA2F0 mov eax, [esi+0x24C]
    if (c.eax == 0) {  // 002FA2F8 jnz 0x002FA32D
        c.eax = R32(c.esi + 0x25Cu);  // 002FA2FA mov eax, [esi+0x25C]
        if (c.eax != 0) {  // 002FA302 jz 0x002FA319
            c.eax = c.eax + 0x6u;  // 002FA304 add eax, 0x06
            c.esi = Pop(c);  // 002FA307 pop esi
            W32(c.esp + 0x8u, c.eax);  // 002FA308 mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA30C mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA314 jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA319 xor eax, eax
        c.esi = Pop(c);  // 002FA31B pop esi
        W32(c.esp + 0x8u, c.eax);  // 002FA31C mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA320 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA328 jmp 0x002A93D0
    }
    Push(c, c.edi);  // 002FA32D push edi
    c.edi = R32(c.esp + 0x10u);  // 002FA32E mov edi, [esp+0x10]
    c.eax = R32(c.edi);  // 002FA332 mov eax, [edi]
    if (c.eax != 0) {  // 002FA336 jz 0x002FA33D
        c.eax = c.eax + 0x6u;  // 002FA338 add eax, 0x06
        goto loc_002FA33F;  // 002FA33B jmp 0x002FA33F
    }
    c.eax = 0u;  // 002FA33D xor eax, eax
loc_002FA33F:
    Push(c, 0x83208Cu);  // 002FA33F push 0x83208C
    Push(c, c.eax);  // 002FA344 push eax
    CallAt(c, 0x001F1443, 0x002FA34A);  // 002FA345 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002FA34A add esp, 0x08
    if (c.eax != 0) goto loc_002FA361;  // 002FA34F jnz 0x002FA361
    c.eax = R32(c.esi + 0x24Cu);  // 002FA351 mov eax, [esi+0x24C]
    W32(c.eax + 0x64u, 0x1u);  // 002FA357 mov dword ptr [eax+0x64], 0x01
    c.edi = Pop(c);  // 002FA35E pop edi
loc_002FA35F:
    c.esi = Pop(c);  // 002FA35F pop esi
loc_002FA360:
    return Ret(c);  // 002FA360 ret
loc_002FA361:
    c.eax = R32(c.edi);  // 002FA361 mov eax, [edi]
    if (c.eax != 0) {  // 002FA365 jz 0x002FA36C
        c.eax = c.eax + 0x6u;  // 002FA367 add eax, 0x06
        goto loc_002FA36E;  // 002FA36A jmp 0x002FA36E
    }
    c.eax = 0u;  // 002FA36C xor eax, eax
loc_002FA36E:
    Push(c, 0x832084u);  // 002FA36E push 0x832084
    Push(c, c.eax);  // 002FA373 push eax
    CallAt(c, 0x001F1443, 0x002FA379);  // 002FA374 call 0x001F1443
    c.esp = c.esp + 0x8u;  // 002FA379 add esp, 0x08
    if (c.eax == 0) {  // 002FA37E jnz 0x002FA390
        c.ecx = R32(c.esi + 0x24Cu);  // 002FA380 mov ecx, [esi+0x24C]
        c.edi = Pop(c);  // 002FA386 pop edi
        W32(c.ecx + 0x64u, 0x2u);  // 002FA387 mov dword ptr [ecx+0x64], 0x02
        c.esi = Pop(c);  // 002FA38E pop esi
        return Ret(c);  // 002FA38F ret
    }
    c.edx = R32(c.edi);  // 002FA390 mov edx, [edi]
    c.edi = Pop(c);  // 002FA392 pop edi
    c.esi = Pop(c);  // 002FA393 pop esi
    W32(c.esp + 0x8u, c.edx);  // 002FA394 mov [esp+0x08], edx
    W32(c.esp + 0x4u, 0x832050u);  // 002FA398 mov dword ptr [esp+0x04], 0x832050
    return Jump(c, 0x002A93D0);  // 002FA3A0 jmp 0x002A93D0
}

// Ent_SetActorFlags: the two low bits of the actor's word +2 set by the mode argument (both, none, only bit 0, only bit 1); an error for an entity with no actor
void Ent_SetActorFlags(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 002FA580 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FA584 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FA586 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FA646;  // 002FA590 jnl 0x002FA646
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FA596 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FA59D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FA646;  // 002FA5A2 jnz 0x002FA646
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FA5A8 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FA646;  // 002FA5B1 jz 0x002FA646
    c.ecx = R32(c.eax + 0x24Cu);  // 002FA5B7 mov ecx, [eax+0x24C]
    if (c.ecx == 0) {  // 002FA5BF jnz 0x002FA5F2
        c.eax = R32(c.eax + 0x25Cu);  // 002FA5C1 mov eax, [eax+0x25C]
        if (c.eax != 0) {  // 002FA5C9 jz 0x002FA5DF
            c.eax = c.eax + 0x6u;  // 002FA5CB add eax, 0x06
            W32(c.esp + 0x8u, c.eax);  // 002FA5CE mov [esp+0x08], eax
            W32(c.esp + 0x4u, 0x832094u);  // 002FA5D2 mov dword ptr [esp+0x04], 0x832094
            return Jump(c, 0x002A93D0);  // 002FA5DA jmp 0x002A93D0
        }
        c.eax = 0u;  // 002FA5DF xor eax, eax
        W32(c.esp + 0x8u, c.eax);  // 002FA5E1 mov [esp+0x08], eax
        W32(c.esp + 0x4u, 0x832094u);  // 002FA5E5 mov dword ptr [esp+0x04], 0x832094
        return Jump(c, 0x002A93D0);  // 002FA5ED jmp 0x002A93D0
    }
    c.eax = R32(c.esp + 0x8u);  // 002FA5F2 mov eax, [esp+0x08]
    if (c.eax == R32(0x97A850u)) {  // 002FA5FC jnz 0x002FA603
        W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) | 0x3u));  // 002FA5FE or byte ptr [ecx+0x02], 0x03
        return Ret(c);  // 002FA602 ret
    }
    if (c.eax == R32(0x97A858u)) {  // 002FA609 jnz 0x002FA610
        W8(c.ecx + 0x2u, uint8_t(uint32_t(R8(c.ecx + 0x2u)) & 0xFCu));  // 002FA60B and byte ptr [ecx+0x02], 0xFC
        return Ret(c);  // 002FA60F ret
    }
    if (c.eax == R32(0x97A85Cu)) {  // 002FA616 jnz 0x002FA62B
        c.eax = 0u;  // 002FA618 xor eax, eax
        SetLow16(c.eax, uint32_t(R16(c.ecx + 0x2u)));  // 002FA61A mov ax, word ptr [ecx+0x02]
        c.eax = c.eax & 0xFFFDu;  // 002FA61E and eax, 0xFFFD
        c.eax = c.eax | 0x1u;  // 002FA623 or eax, 0x01
        W16(c.ecx + 0x2u, uint16_t((c.eax & 0xFFFF)));  // 002FA626 mov word ptr [ecx+0x02], ax
        return Ret(c);  // 002FA62A ret
    }
    if (c.eax != R32(0x97A854u)) goto loc_002FA646;  // 002FA631 jnz 0x002FA646
    c.edx = 0u;  // 002FA633 xor edx, edx
    SetLow16(c.edx, uint32_t(R16(c.ecx + 0x2u)));  // 002FA635 mov dx, word ptr [ecx+0x02]
    c.edx = c.edx & 0xFFFEu;  // 002FA639 and edx, 0xFFFE
    c.edx = c.edx | 0x2u;  // 002FA63F or edx, 0x02
    W16(c.ecx + 0x2u, uint16_t((c.edx & 0xFFFF)));  // 002FA642 mov word ptr [ecx+0x02], dx
loc_002FA646:
    return Ret(c);  // 002FA646 ret
}

// ScrWaitList_Clear: a wait list's queued waits marked done (bits 0x40 and 8 of +0x10), its nodes erased and freed (0x1b5c0) and the list emptied (ret 4)
void ScrWaitList_Clear(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0x8u;  // 002FC2A0 sub esp, 0x08
    Push(c, c.ebx);  // 002FC2A3 push ebx
    Push(c, c.ebp);  // 002FC2A4 push ebp
    c.ebp = R32(c.esp + 0x14u);  // 002FC2A5 mov ebp, [esp+0x14]
    Push(c, c.esi);  // 002FC2A9 push esi
    c.esi = R32(c.ebp + 0x4u);  // 002FC2AA mov esi, [ebp+0x04]
    ua = c.esi;
    Push(c, c.edi);  // 002FC2AF push edi
    if (ua != 0) {  // 002FC2B0 jz 0x002FC2B6
        c.ecx = R32(c.esi);  // 002FC2B2 mov ecx, [esi]
        goto loc_002FC2B8;  // 002FC2B4 jmp 0x002FC2B8
    }
    c.ecx = 0u;  // 002FC2B6 xor ecx, ecx
loc_002FC2B8:
    c.eax = c.ebp + 0x8u;  // 002FC2B8 lea eax, [ebp+0x08]
    if (c.esi == c.eax) goto loc_002FC2F1;  // 002FC2BD jz 0x002FC2F1
    if (c.ecx == 0) goto loc_002FC2F1;  // 002FC2C1 jz 0x002FC2F1
    c.ebx = 0x40u;  // 002FC2C3 mov ebx, 0x40
    c.edi = 0x8u;  // 002FC2C8 mov edi, 0x08
    c.ecx = c.ecx;  // 002FC2CD lea ecx, [ecx]
loc_002FC2D0:
    ua = c.ecx;
    c.eax = c.esi;  // 002FC2D2 mov eax, esi
    c.edx = c.ecx;  // 002FC2D4 mov edx, ecx
    if (ua != 0) {  // 002FC2D6 jz 0x002FC2DC
        c.esi = c.ecx;  // 002FC2D8 mov esi, ecx
        c.ecx = R32(c.ecx);  // 002FC2DA mov ecx, [ecx]
    }
    W32(c.esp + 0x14u, c.edx);  // 002FC2DC mov [esp+0x14], edx
    c.edx = R32(c.eax + 0x10u);  // 002FC2E0 mov edx, [eax+0x10]
    c.edx = c.edx | c.ebx;  // 002FC2E3 or edx, ebx
    W32(c.eax + 0x10u, c.edx);  // 002FC2E5 mov [eax+0x10], edx
    c.edx = c.edx | c.edi;  // 002FC2E8 or edx, edi
    ua = c.ecx;
    W32(c.eax + 0x10u, c.edx);  // 002FC2EC mov [eax+0x10], edx
    if (ua != 0) goto loc_002FC2D0;  // 002FC2EF jnz 0x002FC2D0
loc_002FC2F1:
    c.eax = R32(c.ebp + 0x24u);  // 002FC2F1 mov eax, [ebp+0x24]
    c.esi = c.ebp + 0x24u;  // 002FC2F4 lea esi, [ebp+0x24]
    c.edx = 0u;  // 002FC2F7 xor edx, edx
    ua = c.eax;
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 002FC2FB mov byte ptr [esp+0x1C], 0x00
    c.edi = c.ebp + 0x28u;  // 002FC300 lea edi, [ebp+0x28]
    if (ua != 0) {  // 002FC303 jz 0x002FC309
        c.ecx = R32(c.eax);  // 002FC305 mov ecx, [eax]
        goto loc_002FC30B;  // 002FC307 jmp 0x002FC30B
    }
    c.ecx = 0u;  // 002FC309 xor ecx, ecx
loc_002FC30B:
    if (c.eax == c.edi) {  // 002FC30D jnz 0x002FC313
        c.ecx = 0u;  // 002FC30F xor ecx, ecx
        c.eax = 0u;  // 002FC311 xor eax, eax
    }
    c.ebx = R32(c.esp + 0x1Cu);  // 002FC313 mov ebx, [esp+0x1C]
    Push(c, c.ebx);  // 002FC317 push ebx
    Push(c, c.edx);  // 002FC318 push edx
    Push(c, c.edi);  // 002FC319 push edi
    Push(c, c.ecx);  // 002FC31A push ecx
    Push(c, c.eax);  // 002FC31B push eax
    CallAt(c, 0x0001B5C0, 0x002FC321);  // 002FC31C call 0x0001B5C0
    c.esp = c.esp + 0x14u;  // 002FC321 add esp, 0x14
    W32(c.esi, c.edi);  // 002FC324 mov [esi], edi
    c.edi = Pop(c);  // 002FC326 pop edi
    W32(c.ebp + 0x2Cu, c.esi);  // 002FC327 mov [ebp+0x2C], esi
    c.esi = Pop(c);  // 002FC32A pop esi
    W32(c.ebp + 0x20u, 0x0u);  // 002FC32B mov dword ptr [ebp+0x20], 0x00
    c.ebp = Pop(c);  // 002FC332 pop ebp
    c.ebx = Pop(c);  // 002FC333 pop ebx
    c.esp = c.esp + 0x8u;  // 002FC334 add esp, 0x08
    return Ret(c, 0x4);  // 002FC337 ret 0x04
}

// G_CheckGameModeChange: whether the level may change now: the mode name compared with the names at 0x984ac4.. (0x11d820); a server command (0x2bffd0) for a level that cannot, the next check time set 100 ms ahead (0x985e2c)
void G_CheckGameModeChange(X86Context& c) {
    c.eax = R32(0x985E2Cu);  // 002FC920 mov eax, [0x00985E2C]
    if (int32_t(c.eax) > int32_t(R32(0x98540Cu))) goto loc_002FC983;  // 002FC92B jnle 0x002FC983
    Push(c, c.esi);  // 002FC92D push esi
    Push(c, 0x984AC4u);  // 002FC92E push 0x984AC4
    CallAt(c, 0x0011D820, 0x002FC938);  // 002FC933 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC938 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_002FC986;  // 002FC93D jz 0x002FC986
    Push(c, c.esi);  // 002FC93F push esi
    Push(c, 0x984AE0u);  // 002FC940 push 0x984AE0
    CallAt(c, 0x0011D820, 0x002FC94A);  // 002FC945 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC94A add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_002FC986;  // 002FC94F jz 0x002FC986
    Push(c, c.esi);  // 002FC951 push esi
    Push(c, 0x984B04u);  // 002FC952 push 0x984B04
    CallAt(c, 0x0011D820, 0x002FC95C);  // 002FC957 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC95C add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 002FC961 jnz 0x002FC96A
        Push(c, 0x831C0Cu);  // 002FC963 push 0x831C0C
        goto loc_002FC9AA;  // 002FC968 jmp 0x002FC9AA
    }
    Push(c, c.esi);  // 002FC96A push esi
    Push(c, 0x984B48u);  // 002FC96B push 0x984B48
    CallAt(c, 0x0011D820, 0x002FC975);  // 002FC970 call 0x0011D820
    c.esp = c.esp + 0x8u;  // 002FC975 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_002FC983;  // 002FC97A jnz 0x002FC983
    Push(c, 0x831BE4u);  // 002FC97C push 0x831BE4
    goto loc_002FC9AA;  // 002FC981 jmp 0x002FC9AA
loc_002FC983:
    SetLow8(c.eax, 0u);  // 002FC983 xor al, al
    return Ret(c);  // 002FC985 ret
loc_002FC986:
    c.ecx = R32(0x95F8F0u);  // 002FC986 mov ecx, [0x0095F8F0]
    c.eax = R32(c.ecx + 0x4u);  // 002FC98C mov eax, [ecx+0x04]
    c.ecx = R32(c.eax + 0x13D4u);  // 002FC98F mov ecx, [eax+0x13D4]
    if (c.ecx != 0) {  // 002FC997 jz 0x002FC9A5
        c.edx = R32(c.eax + 0x13D8u);  // 002FC999 mov edx, [eax+0x13D8]
        if (c.edx == R32(c.esp + 0x4u)) goto loc_002FC9BF;  // 002FC9A3 jz 0x002FC9BF
    }
    Push(c, 0x831C38u);  // 002FC9A5 push 0x831C38
loc_002FC9AA:
    CallAt(c, 0x002A93D0, 0x002FC9AF);  // 002FC9AA call 0x002A93D0
    c.ecx = c.esp;  // 002FC9AF mov ecx, esp
    W32(c.ecx, 0x0u);  // 002FC9B1 mov dword ptr [ecx], 0x00
    CallAt(c, 0x002BFFD0, 0x002FC9BC);  // 002FC9B7 call 0x002BFFD0
    c.esp = c.esp + 0x4u;  // 002FC9BC add esp, 0x04
loc_002FC9BF:
    c.eax = R32(0x98540Cu);  // 002FC9BF mov eax, [0x0098540C]
    c.eax = c.eax + 0x64u;  // 002FC9C4 add eax, 0x64
    W32(0x985E2Cu, c.eax);  // 002FC9C7 mov [0x00985E2C], eax
    SetLow8(c.eax, 0x1u);  // 002FC9CC mov al, 0x01
    return Ret(c);  // 002FC9CE ret
}

// Ent_SetActorStateName: an entity's actor state name (+0xc8) set from the argument, or from the state table (0x2f6320) when none is given; the actor's state pushed (0x202770) first when it has a state
void Ent_SetActorStateName(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FD100 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FD104 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FD106 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_002FD1D5;  // 002FD110 jnl 0x002FD1D5
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FD116 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FD11D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FD1D5;  // 002FD122 jnz 0x002FD1D5
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 002FD128 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_002FD1D5;  // 002FD131 jz 0x002FD1D5
    Push(c, c.esi);  // 002FD137 push esi
    c.esi = R32(c.eax + 0x240u);  // 002FD138 mov esi, [eax+0x240]
    if (c.esi == 0) goto loc_002FD1D4;  // 002FD140 jz 0x002FD1D4
    c.eax = R32(0x94CBB4u);  // 002FD146 mov eax, [0x0094CBB4]
    if (int32_t(c.eax) > 0) goto loc_002FD1D4;  // 002FD14D jnle 0x002FD1D4
    c.ecx = R32(c.esi + 0xBCu);  // 002FD153 mov ecx, [esi+0xBC]
    c.eax = 0u;  // 002FD159 xor eax, eax
    ua = c.ecx;
    Push(c, c.edi);  // 002FD15D push edi
    if (int32_t(ua) < 0) goto loc_002FD194;  // 002FD15E jl 0x002FD194
    c.edx = c.esi + 0xA4u;  // 002FD160 lea edx, [esi+0xA4]
loc_002FD166:
    if (R32(c.edx) != 0x9u) {  // 002FD169 jz 0x002FD175
        c.eax = c.eax + 1u;  // 002FD16B inc eax
        c.edx = c.edx + 0x4u;  // 002FD16C add edx, 0x04
        if (int32_t(c.eax) <= int32_t(c.ecx)) goto loc_002FD166;  // 002FD171 jle 0x002FD166
        goto loc_002FD194;  // 002FD173 jmp 0x002FD194
    }
    c.eax = R32(c.esi + 0xC8u);  // 002FD175 mov eax, [esi+0xC8]
    if (c.eax != 0) {  // 002FD17D jz 0x002FD184
        c.eax = c.eax + 0x6u;  // 002FD17F add eax, 0x06
        goto loc_002FD186;  // 002FD182 jmp 0x002FD186
    }
    c.eax = 0u;  // 002FD184 xor eax, eax
loc_002FD186:
    Push(c, c.eax);  // 002FD186 push eax
    Push(c, 0x831DD0u);  // 002FD187 push 0x831DD0
    CallAt(c, 0x002A93D0, 0x002FD191);  // 002FD18C call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 002FD191 add esp, 0x08
loc_002FD194:
    c.edi = 0x9u;  // 002FD194 mov edi, 0x09
    CallAt(c, 0x00202770, 0x002FD19E);  // 002FD199 call 0x00202770
    c.eax = R32(c.esp + 0x10u);  // 002FD19E mov eax, [esp+0x10]
    ua = c.eax;
    c.edi = Pop(c);  // 002FD1A4 pop edi
    if (ua != 0) {  // 002FD1A5 jz 0x002FD1B5
        Push(c, c.eax);  // 002FD1A7 push eax
        c.ecx = c.esi + 0xC8u;  // 002FD1A8 lea ecx, [esi+0xC8]
        CallAt(c, 0x0011D600, 0x002FD1B3);  // 002FD1AE call 0x0011D600
        c.esi = Pop(c);  // 002FD1B3 pop esi
        return Ret(c);  // 002FD1B4 ret
    }
    c.eax = R32(c.esi + 0x250u);  // 002FD1B5 mov eax, [esi+0x250]
    c.ecx = uint32_t(R16(c.eax + 0x4u));  // 002FD1BB movzx ecx, word ptr [eax+0x04]
    Push(c, c.ecx);  // 002FD1BF push ecx
    CallAt(c, 0x002F6320, 0x002FD1C5);  // 002FD1C0 call 0x002F6320
    c.esp = c.esp + 0x4u;  // 002FD1C5 add esp, 0x04
    Push(c, c.eax);  // 002FD1C8 push eax
    c.ecx = c.esi + 0xC8u;  // 002FD1C9 lea ecx, [esi+0xC8]
    CallAt(c, 0x0011DD20, 0x002FD1D4);  // 002FD1CF call 0x0011DD20
loc_002FD1D4:
    c.esi = Pop(c);  // 002FD1D4 pop esi
loc_002FD1D5:
    return Ret(c);  // 002FD1D5 ret
}

// Scr_GetTeamEntities: a script array (first argument) filled with the entity numbers (+0x224) of every actor of a team (0x2f5250 from the name; all teams when empty)
void Scr_GetTeamEntities(X86Context& c) {
    Push(c, c.ebx);  // 002FD9B0 push ebx
    c.ebx = R32(c.esp + 0x8u);  // 002FD9B1 mov ebx, [esp+0x08]
    Push(c, c.esi);  // 002FD9B5 push esi
    Push(c, c.edi);  // 002FD9B6 push edi
    Push(c, 0x0u);  // 002FD9B7 push 0x00
    Push(c, 0x0u);  // 002FD9B9 push 0x00
    c.ecx = c.ebx;  // 002FD9BB mov ecx, ebx
    CallAt(c, 0x00015A90, 0x002FD9C2);  // 002FD9BD call 0x00015A90
    c.esi = R32(c.esp + 0x14u);  // 002FD9C2 mov esi, [esp+0x14]
    c.eax = R32(c.esi);  // 002FD9C6 mov eax, [esi]
    if (c.eax == 0) goto loc_002FD9F6;  // 002FD9CA jz 0x002FD9F6
    c.eax = c.eax + 0x6u;  // 002FD9CC add eax, 0x06
    if (c.eax == 0) goto loc_002FD9F6;  // 002FD9CF jz 0x002FD9F6
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_002FD9F6;  // 002FD9D4 jz 0x002FD9F6
    Push(c, 0x83258Cu);  // 002FD9D6 push 0x83258C
    c.ecx = c.esp + 0x18u;  // 002FD9DB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x002FD9E4);  // 002FD9DF call 0x0011EB50
    CallAt(c, 0x002F5250, 0x002FD9E9);  // 002FD9E4 call 0x002F5250
    c.ecx = c.esp + 0x14u;  // 002FD9E9 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 002FD9ED mov esi, eax
    CallAt(c, 0x0011D640, 0x002FD9F4);  // 002FD9EF call 0x0011D640
    goto loc_002FD9FB;  // 002FD9F4 jmp 0x002FD9FB
loc_002FD9F6:
    c.esi = 0xEu;  // 002FD9F6 mov esi, 0x0E
loc_002FD9FB:
    CallAt(c, 0x001FC0C0, 0x002FDA00);  // 002FD9FB call 0x001FC0C0
    c.edi = c.eax;  // 002FDA00 mov edi, eax
    if (c.edi == 0) goto loc_002FDA59;  // 002FDA04 jz 0x002FDA59
    c.eax = R32(c.edi);  // 002FDA06 mov eax, [edi]
    if (c.eax == 0) goto loc_002FDA59;  // 002FDA0A jz 0x002FDA59
    c.eax = R32(c.eax + 0x224u);  // 002FDA0C mov eax, [eax+0x224]
    c.ecx = c.esp + 0x14u;  // 002FDA12 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 002FDA16 push ecx
    c.ecx = c.ebx;  // 002FDA17 mov ecx, ebx
    W32(c.esp + 0x18u, c.eax);  // 002FDA19 mov [esp+0x18], eax
    CallAt(c, 0x00015B50, 0x002FDA22);  // 002FDA1D call 0x00015B50
    c.eax = c.edi;  // 002FDA22 mov eax, edi
    CallAt(c, 0x001FC060, 0x002FDA29);  // 002FDA24 call 0x001FC060
    c.edi = c.eax;  // 002FDA29 mov edi, eax
    if (c.edi == 0) goto loc_002FDA59;  // 002FDA2D jz 0x002FDA59
loc_002FDA30:
    c.eax = R32(c.edi);  // 002FDA30 mov eax, [edi]
    if (c.eax == 0) goto loc_002FDA59;  // 002FDA34 jz 0x002FDA59
    c.edx = R32(c.eax + 0x224u);  // 002FDA36 mov edx, [eax+0x224]
    c.eax = c.esp + 0x14u;  // 002FDA3C lea eax, [esp+0x14]
    Push(c, c.eax);  // 002FDA40 push eax
    c.ecx = c.ebx;  // 002FDA41 mov ecx, ebx
    W32(c.esp + 0x18u, c.edx);  // 002FDA43 mov [esp+0x18], edx
    CallAt(c, 0x00015B50, 0x002FDA4C);  // 002FDA47 call 0x00015B50
    c.eax = c.edi;  // 002FDA4C mov eax, edi
    CallAt(c, 0x001FC060, 0x002FDA53);  // 002FDA4E call 0x001FC060
    c.edi = c.eax;  // 002FDA53 mov edi, eax
    if (c.edi != 0) goto loc_002FDA30;  // 002FDA57 jnz 0x002FDA30
loc_002FDA59:
    c.edi = Pop(c);  // 002FDA59 pop edi
    c.esi = Pop(c);  // 002FDA5A pop esi
    c.ebx = Pop(c);  // 002FDA5B pop ebx
    return Ret(c);  // 002FDA5C ret
}

// G_SetObjectiveStrings: the 16 objective strings (0x964d20) written into the server's info string (0x2b8f50, 0x2aff40) and sent as config strings (0x2bfd80); the level's mode name reset (0x2fc920); an error for a bad index
void G_SetObjectiveStrings(X86Context& c) {
    c.esp = c.esp - 0x104u;  // 002FE250 sub esp, 0x104
    Push(c, c.ebx);  // 002FE256 push ebx
    c.ebx = R32(c.esp + 0x10Cu);  // 002FE257 mov ebx, [esp+0x10C]
    if (int32_t(c.ebx) < 0) goto loc_002FE38D;  // 002FE260 jl 0x002FE38D
    if (int32_t(c.ebx) >= int32_t(0x10u)) goto loc_002FE38D;  // 002FE269 jnl 0x002FE38D
    Push(c, c.ebp);  // 002FE26F push ebp
    Push(c, c.esi);  // 002FE270 push esi
    Push(c, c.edi);  // 002FE271 push edi
    c.esi = 0x10u;  // 002FE272 mov esi, 0x10
    c.ebp = 0x964D20u;  // 002FE277 mov ebp, 0x964D20
    c.esp = c.esp;  // 002FE27C lea esp, [esp]
loc_002FE280:
    if (int32_t(c.esi) >= 0) {  // 002FE282 jl 0x002FE28C
        if (int32_t(c.esi) < int32_t(0x400u)) goto loc_002FE29C;  // 002FE28A jl 0x002FE29C
    }
    Push(c, c.esi);  // 002FE28C push esi
    Push(c, 0x832D34u);  // 002FE28D push 0x832D34
    Push(c, 0x1u);  // 002FE292 push 0x01
    CallAt(c, 0x002938F0, 0x002FE299);  // 002FE294 call 0x002938F0
    c.esp = c.esp + 0xCu;  // 002FE299 add esp, 0x0C
loc_002FE29C:
    c.eax = R32(c.ebp);  // 002FE29C mov eax, [ebp]
    if (c.eax != 0) {  // 002FE2A1 jz 0x002FE2A8
        c.eax = c.eax + 0x6u;  // 002FE2A3 add eax, 0x06
        goto loc_002FE2AA;  // 002FE2A6 jmp 0x002FE2AA
    }
    c.eax = 0u;  // 002FE2A8 xor eax, eax
loc_002FE2AA:
    Push(c, 0xFFu);  // 002FE2AA push 0xFF
    Push(c, c.eax);  // 002FE2AF push eax
    c.eax = c.esp + 0x1Cu;  // 002FE2B0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 002FE2B4 push eax
    CallAt(c, 0x001EED80, 0x002FE2BA);  // 002FE2B5 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002FE2BA add esp, 0x0C
    c.edi = 0x831B30u;  // 002FE2BD mov edi, 0x831B30
    c.ecx = c.esp + 0x14u;  // 002FE2C2 lea ecx, [esp+0x14]
    W8(c.esp + 0x113u, uint8_t(0x0u));  // 002FE2C6 mov byte ptr [esp+0x113], 0x00
    CallAt(c, 0x002B8F50, 0x002FE2D3);  // 002FE2CE call 0x002B8F50
    if (uint32_t(R8(c.eax)) == 0x0u) {  // 002FE2D6 jnz 0x002FE2DC
        c.eax = 0u;  // 002FE2D8 xor eax, eax
        goto loc_002FE2E5;  // 002FE2DA jmp 0x002FE2E5
    }
    Push(c, c.eax);  // 002FE2DC push eax
    CallAt(c, 0x001EEB81, 0x002FE2E2);  // 002FE2DD call 0x001EEB81
    c.esp = c.esp + 0x4u;  // 002FE2E2 add esp, 0x04
loc_002FE2E5:
    c.ecx = c.esi - 0x10u;  // 002FE2E5 lea ecx, [esi-0x10]
    if (c.ecx == c.ebx) {  // 002FE2EA jnz 0x002FE317
        if (c.eax == 0x4u) goto loc_002FE345;  // 002FE2EF jz 0x002FE345
        Push(c, 0x4u);  // 002FE2F1 push 0x04
        Push(c, 0x82DED4u);  // 002FE2F3 push 0x82DED4
        CallAt(c, 0x002A93D0, 0x002FE2FD);  // 002FE2F8 call 0x002A93D0
        c.edx = c.esp + 0x1Cu;  // 002FE2FD lea edx, [esp+0x1C]
        Push(c, c.edx);  // 002FE301 push edx
        c.ecx = 0x831B30u;  // 002FE302 mov ecx, 0x831B30
        CallAt(c, 0x002AFF40, 0x002FE30C);  // 002FE307 call 0x002AFF40
        c.eax = c.esp + 0x20u;  // 002FE30C lea eax, [esp+0x20]
        Push(c, c.eax);  // 002FE310 push eax
        c.ecx = c.ebx + 0x10u;  // 002FE311 lea ecx, [ebx+0x10]
        Push(c, c.ecx);  // 002FE314 push ecx
        goto loc_002FE33D;  // 002FE315 jmp 0x002FE33D
    }
    if (c.eax != 0x4u) goto loc_002FE345;  // 002FE31A jnz 0x002FE345
    Push(c, 0x1u);  // 002FE31C push 0x01
    Push(c, 0x82DED4u);  // 002FE31E push 0x82DED4
    CallAt(c, 0x002A93D0, 0x002FE328);  // 002FE323 call 0x002A93D0
    c.edx = c.esp + 0x1Cu;  // 002FE328 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 002FE32C push edx
    c.ecx = 0x831B30u;  // 002FE32D mov ecx, 0x831B30
    CallAt(c, 0x002AFF40, 0x002FE337);  // 002FE332 call 0x002AFF40
    c.eax = c.esp + 0x20u;  // 002FE337 lea eax, [esp+0x20]
    Push(c, c.eax);  // 002FE33B push eax
    Push(c, c.esi);  // 002FE33C push esi
loc_002FE33D:
    CallAt(c, 0x002BFD80, 0x002FE342);  // 002FE33D call 0x002BFD80
    c.esp = c.esp + 0x14u;  // 002FE342 add esp, 0x14
loc_002FE345:
    c.ebp = c.ebp + 0x4u;  // 002FE345 add ebp, 0x04
    c.esi = c.esi + 1u;  // 002FE348 inc esi
    c.ecx = c.esi - 0x10u;  // 002FE349 lea ecx, [esi-0x10]
    if (int32_t(c.ecx) < int32_t(0x10u)) goto loc_002FE280;  // 002FE34F jl 0x002FE280
    Push(c, 0x0u);  // 002FE355 push 0x00
    c.ecx = c.esp + 0x14u;  // 002FE357 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x002FE360);  // 002FE35B call 0x0011D5D0
    Push(c, 0x984AE0u);  // 002FE360 push 0x984AE0
    c.ecx = c.esp + 0x14u;  // 002FE365 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D600, 0x002FE36E);  // 002FE369 call 0x0011D600
    Push(c, c.ebx);  // 002FE36E push ebx
    c.esi = c.esp + 0x14u;  // 002FE36F lea esi, [esp+0x14]
    CallAt(c, 0x002FC920, 0x002FE378);  // 002FE373 call 0x002FC920
    c.esp = c.esp + 0x4u;  // 002FE378 add esp, 0x04
    c.ecx = c.esi;  // 002FE37B mov ecx, esi
    CallAt(c, 0x0011D640, 0x002FE382);  // 002FE37D call 0x0011D640
    c.edi = Pop(c);  // 002FE382 pop edi
    c.esi = Pop(c);  // 002FE383 pop esi
    c.ebp = Pop(c);  // 002FE384 pop ebp
    c.ebx = Pop(c);  // 002FE385 pop ebx
    c.esp = c.esp + 0x104u;  // 002FE386 add esp, 0x104
    return Ret(c);  // 002FE38C ret
loc_002FE38D:
    Push(c, 0xFu);  // 002FE38D push 0x0F
    Push(c, c.ebx);  // 002FE38F push ebx
    Push(c, 0x831B38u);  // 002FE390 push 0x831B38
    CallAt(c, 0x002A93D0, 0x002FE39A);  // 002FE395 call 0x002A93D0
    c.esp = c.esp + 0xCu;  // 002FE39A add esp, 0x0C
    c.ebx = Pop(c);  // 002FE39D pop ebx
    c.esp = c.esp + 0x104u;  // 002FE39E add esp, 0x104
    return Ret(c);  // 002FE3A4 ret
}

// Scr_PlaySoundAlias: a sound alias looked up (0x2984f0, its second or third name) and played on the entity (0x2fe6f0)
void Scr_PlaySoundAlias(X86Context& c) {
    Push(c, c.ecx);  // 002FEAF0 push ecx
    c.eax = R32(c.esp + 0x10u);  // 002FEAF1 mov eax, [esp+0x10]
    Push(c, c.esi);  // 002FEAF5 push esi
    Push(c, c.eax);  // 002FEAF6 push eax
    c.eax = R32(0x95F5D8u);  // 002FEAF7 mov eax, [0x0095F5D8]
    c.esi = 0u;  // 002FEAFC xor esi, esi
    CallAt(c, 0x002984F0, 0x002FEB03);  // 002FEAFE call 0x002984F0
    if (c.eax == 0) goto loc_002FEB11;  // 002FEB05 jz 0x002FEB11
    c.esi = R32(c.eax + 0x8u);  // 002FEB07 mov esi, [eax+0x08]
    if (c.esi != 0) goto loc_002FEB11;  // 002FEB0C jnz 0x002FEB11
    c.esi = R32(c.eax + 0xCu);  // 002FEB0E mov esi, [eax+0x0C]
loc_002FEB11:
    Push(c, c.esi);  // 002FEB11 push esi
    c.ecx = c.esp + 0x8u;  // 002FEB12 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x002FEB1B);  // 002FEB16 call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 002FEB1B mov ecx, [esp+0x18]
    c.eax = R32(c.esp + 0x10u);  // 002FEB1F mov eax, [esp+0x10]
    Push(c, c.ecx);  // 002FEB23 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 002FEB24 mov ecx, [esp+0x10]
    c.edx = c.esp + 0x8u;  // 002FEB28 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FEB2C push edx
    Push(c, c.eax);  // 002FEB2D push eax
    Push(c, c.ecx);  // 002FEB2E push ecx
    CallAt(c, 0x002FE6F0, 0x002FEB34);  // 002FEB2F call 0x002FE6F0
    c.esp = c.esp + 0x10u;  // 002FEB34 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 002FEB37 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D640, 0x002FEB40);  // 002FEB3B call 0x0011D640
    c.esi = Pop(c);  // 002FEB40 pop esi
    c.ecx = Pop(c);  // 002FEB41 pop ecx
    return Ret(c);  // 002FEB42 ret
}

// G_InitScriptHeaps: the script heaps made: the small-block heap (0x20 of 0x7530, 0x40 of 0x7d0, 0x80 of 0x64 bytes) kept at 0x95f4a4 and a 0x4b000-byte zone heap at 0x95f4a0; 0x2fd6e0 added to the frame callbacks (0x988780)
void G_InitScriptHeaps(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0xC4u;  // 002FF3E0 sub esp, 0xC4
    Push(c, c.edi);  // 002FF3E6 push edi
    c.edi = 0u;  // 002FF3E7 xor edi, edi
    W32(c.esp + 0x4u, c.edi);  // 002FF3E9 mov [esp+0x04], edi
    c.eax = c.esp + 0x10u;  // 002FF3ED lea eax, [esp+0x10]
    c.ecx = 0x10u;  // 002FF3F1 mov ecx, 0x10
    c.edx = 0x4u;  // 002FF3F6 mov edx, 0x04
    goto loc_002FF400;  // 002FF3FB jmp 0x002FF400
loc_002FF400:
    W32(c.eax - 0x8u, c.edi);  // 002FF400 mov [eax-0x08], edi
    W32(c.eax - 0x4u, c.edx);  // 002FF403 mov [eax-0x04], edx
    W32(c.eax, c.edi);  // 002FF406 mov [eax], edi
    c.eax = c.eax + 0xCu;  // 002FF408 add eax, 0x0C
    c.ecx = c.ecx - 1u;  // 002FF40B dec ecx
    if (c.ecx != 0) goto loc_002FF400;  // 002FF40C jnz 0x002FF400
    c.eax = R32(c.esp + 0x4u);  // 002FF40E mov eax, [esp+0x04]
    ua = c.eax; ub = 0x10u;
    Push(c, c.esi);  // 002FF415 push esi
    c.ecx = 0x20u;  // 002FF416 mov ecx, 0x20
    c.esi = 0x7530u;  // 002FF41B mov esi, 0x7530
    if (int32_t(ua) < int32_t(ub)) {  // 002FF420 jnl 0x002FF43A
        c.eax = c.eax + c.eax * 2;  // 002FF422 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002FF425 lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002FF429 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002FF42B mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002FF42E mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x8u);  // 002FF431 mov eax, [esp+0x08]
        c.eax = c.eax + 1u;  // 002FF435 inc eax
        W32(c.esp + 0x8u, c.eax);  // 002FF436 mov [esp+0x08], eax
    }
    ua = c.eax; ub = 0x10u;
    c.ecx = 0x40u;  // 002FF43D mov ecx, 0x40
    c.esi = 0x7D0u;  // 002FF442 mov esi, 0x7D0
    if (int32_t(ua) < int32_t(ub)) {  // 002FF447 jnl 0x002FF461
        c.eax = c.eax + c.eax * 2;  // 002FF449 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002FF44C lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002FF450 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002FF452 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002FF455 mov [eax+0x08], esi
        c.eax = R32(c.esp + 0x8u);  // 002FF458 mov eax, [esp+0x08]
        c.eax = c.eax + 1u;  // 002FF45C inc eax
        W32(c.esp + 0x8u, c.eax);  // 002FF45D mov [esp+0x08], eax
    }
    ua = c.eax; ub = 0x10u;
    c.ecx = 0x80u;  // 002FF464 mov ecx, 0x80
    c.esi = 0x64u;  // 002FF469 mov esi, 0x64
    if (int32_t(ua) < int32_t(ub)) {  // 002FF46E jnl 0x002FF483
        c.eax = c.eax + c.eax * 2;  // 002FF470 lea eax, [eax+eax*2]
        c.eax = c.esp + c.eax * 4 + 0xCu;  // 002FF473 lea eax, [esp+eax*4+0x0C]
        W32(c.eax, c.ecx);  // 002FF477 mov [eax], ecx
        W32(c.eax + 0x4u, c.edx);  // 002FF479 mov [eax+0x04], edx
        W32(c.eax + 0x8u, c.esi);  // 002FF47C mov [eax+0x08], esi
        W32(c.esp + 0x8u, R32(c.esp + 0x8u) + 1u);  // 002FF47F inc [esp+0x08]
    }
    Push(c, 0x3Cu);  // 002FF483 push 0x3C
    CallAt(c, 0x00042C10, 0x002FF48A);  // 002FF485 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002FF48A add esp, 0x04
    ua = c.eax; ub = c.edi;
    c.esi = Pop(c);  // 002FF48F pop esi
    if (ua != ub) {  // 002FF490 jz 0x002FF4A8
        Push(c, 0x1u);  // 002FF492 push 0x01
        Push(c, c.edi);  // 002FF494 push edi
        c.ecx = c.esp + 0xCu;  // 002FF495 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 002FF499 push ecx
        c.ecx = c.eax;  // 002FF49A mov ecx, eax
        CallAt(c, 0x00044770, 0x002FF4A1);  // 002FF49C call 0x00044770
        W32(0x95F4A4u, c.eax);  // 002FF4A1 mov [0x0095F4A4], eax
        goto loc_002FF4AE;  // 002FF4A6 jmp 0x002FF4AE
    }
    W32(0x95F4A4u, c.edi);  // 002FF4A8 mov [0x0095F4A4], edi
loc_002FF4AE:
    Push(c, 0x494u);  // 002FF4AE push 0x494
    CallAt(c, 0x00042C10, 0x002FF4B8);  // 002FF4B3 call 0x00042C10
    c.esp = c.esp + 0x4u;  // 002FF4B8 add esp, 0x04
    if (c.eax != c.edi) {  // 002FF4BD jz 0x002FF4D2
        Push(c, 0x4B000u);  // 002FF4BF push 0x4B000
        c.ecx = c.eax;  // 002FF4C4 mov ecx, eax
        CallAt(c, 0x00042DA0, 0x002FF4CB);  // 002FF4C6 call 0x00042DA0
        W32(0x95F4A0u, c.eax);  // 002FF4CB mov [0x0095F4A0], eax
        goto loc_002FF4D8;  // 002FF4D0 jmp 0x002FF4D8
    }
    W32(0x95F4A0u, c.edi);  // 002FF4D2 mov [0x0095F4A0], edi
loc_002FF4D8:
    c.eax = R32(0x988780u);  // 002FF4D8 mov eax, [0x00988780]
    ua = c.eax; ub = 0x20u;
    c.edi = Pop(c);  // 002FF4E0 pop edi
    if (int32_t(ua) < int32_t(ub)) {  // 002FF4E1 jnl 0x002FF4F4
        W32(c.eax * 4 + 0x988784u, 0x2FD6E0u);  // 002FF4E3 mov dword ptr [eax*4+0x988784], 0x2FD6E0
        W32(0x988780u, R32(0x988780u) + 1u);  // 002FF4EE inc [0x00988780]
    }
    c.esp = c.esp + 0xC4u;  // 002FF4F4 add esp, 0xC4
    return Ret(c);  // 002FF4FA ret
}

// Cvar_SetQuoted: a cvar set (0x29c2d0, 0x29c030) to the formatted argument with its quotes turned into apostrophes
void Cvar_SetQuoted(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 002FF8D0 mov eax, [esp+0x08]
    c.esp = c.esp - 0x800u;  // 002FF8D4 sub esp, 0x800
    Push(c, c.eax);  // 002FF8DA push eax
    c.ecx = c.esp + 0x4u;  // 002FF8DB lea ecx, [esp+0x04]
    Push(c, 0x8325B8u);  // 002FF8DF push 0x8325B8
    Push(c, c.ecx);  // 002FF8E4 push ecx
    CallAt(c, 0x001EE901, 0x002FF8EA);  // 002FF8E5 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 002FF8EA add esp, 0x0C
    c.ecx = 0u;  // 002FF8ED xor ecx, ecx
loc_002FF8F0:
    SetLow8(c.eax, uint32_t(R8(c.esp + c.ecx * 1)));  // 002FF8F0 mov al, byte ptr [esp+ecx*1]
    if ((c.eax & 0xFF) != 0) {  // 002FF8F5 jz 0x002FF913
        ua = (c.eax & 0xFF); ub = 0x22u;
        W8(c.esp + c.ecx * 1 + 0x400u, uint8_t((c.eax & 0xFF)));  // 002FF8F9 mov byte ptr [esp+ecx*1+0x400], al
        if (ua == ub) {  // 002FF900 jnz 0x002FF90A
            W8(c.esp + c.ecx * 1 + 0x400u, uint8_t(0x27u));  // 002FF902 mov byte ptr [esp+ecx*1+0x400], 0x27
        }
        c.ecx = c.ecx + 1u;  // 002FF90A inc ecx
        if (int32_t(c.ecx) < int32_t(0x400u)) goto loc_002FF8F0;  // 002FF911 jl 0x002FF8F0
    }
    Push(c, c.esi);  // 002FF913 push esi
    c.esi = R32(c.esp + 0x808u);  // 002FF914 mov esi, [esp+0x808]
    Push(c, 0x1000u);  // 002FF91B push 0x1000
    c.edx = c.esp + 0x8u;  // 002FF920 lea edx, [esp+0x08]
    Push(c, c.edx);  // 002FF924 push edx
    Push(c, c.esi);  // 002FF925 push esi
    CallAt(c, 0x0029C2D0, 0x002FF92B);  // 002FF926 call 0x0029C2D0
    Push(c, 0x1u);  // 002FF92B push 0x01
    c.eax = c.esp + 0x14u;  // 002FF92D lea eax, [esp+0x14]
    Push(c, c.eax);  // 002FF931 push eax
    Push(c, c.esi);  // 002FF932 push esi
    CallAt(c, 0x0029C030, 0x002FF938);  // 002FF933 call 0x0029C030
    c.esp = c.esp + 0x18u;  // 002FF938 add esp, 0x18
    c.esi = Pop(c);  // 002FF93B pop esi
    c.esp = c.esp + 0x800u;  // 002FF93C add esp, 0x800
    return Ret(c);  // 002FF942 ret
}

// Ent_SelectWeapon: an entity's weapon selected (0x2cde20) by name (0x292fe0, 0x2acb00) when it holds it; an error for an unknown name
void Ent_SelectWeapon(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 002FFC00 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 002FFC04 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 002FFC06 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.edi);  // 002FFC10 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_002FFC36;  // 002FFC11 jnl 0x002FFC36
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002FFC13 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002FFC1A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002FFC36;  // 002FFC1F jnz 0x002FFC36
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 002FFC21 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_002FFC36;  // 002FFC2A jz 0x002FFC36
    c.eax = R32(c.edi + 0x23Cu);  // 002FFC2C mov eax, [edi+0x23C]
    if (c.eax != 0) goto loc_002FFC3A;  // 002FFC34 jnz 0x002FFC3A
loc_002FFC36:
    SetLow8(c.eax, 0u);  // 002FFC36 xor al, al
    c.edi = Pop(c);  // 002FFC38 pop edi
    return Ret(c);  // 002FFC39 ret
loc_002FFC3A:
    Push(c, c.ebx);  // 002FFC3A push ebx
    c.ebx = R32(c.esp + 0x10u);  // 002FFC3B mov ebx, [esp+0x10]
    c.eax = R32(c.ebx);  // 002FFC3F mov eax, [ebx]
    ua = c.eax;
    Push(c, c.esi);  // 002FFC43 push esi
    if (ua == 0) goto loc_002FFC60;  // 002FFC44 jz 0x002FFC60
    c.edx = c.eax + 0x6u;  // 002FFC46 lea edx, [eax+0x06]
    if (c.edx == 0) goto loc_002FFC60;  // 002FFC4B jz 0x002FFC60
    if (uint32_t(R8(c.edx)) == 0x0u) goto loc_002FFC60;  // 002FFC50 jz 0x002FFC60
    CallAt(c, 0x00292FE0, 0x002FFC57);  // 002FFC52 call 0x00292FE0
    c.esi = c.eax;  // 002FFC57 mov esi, eax
    CallAt(c, 0x002ACB00, 0x002FFC5E);  // 002FFC59 call 0x002ACB00
    goto loc_002FFC62;  // 002FFC5E jmp 0x002FFC62
loc_002FFC60:
    SetLow8(c.eax, 0u);  // 002FFC60 xor al, al
loc_002FFC62:
    c.esi = (c.eax & 0xFF);  // 002FFC62 movzx esi, al
    if (c.esi == 0) {  // 002FFC67 jnz 0x002FFC79
        c.eax = R32(c.ebx);  // 002FFC69 mov eax, [ebx]
        Push(c, c.eax);  // 002FFC6B push eax
        Push(c, 0x831D94u);  // 002FFC6C push 0x831D94
        CallAt(c, 0x002A93D0, 0x002FFC76);  // 002FFC71 call 0x002A93D0
        c.esp = c.esp + 0x8u;  // 002FFC76 add esp, 0x08
    }
    c.ecx = c.esi;  // 002FFC79 mov ecx, esi
    c.ecx = c.ecx & 0x1Fu;  // 002FFC7B and ecx, 0x1F
    c.edx = 0x1u;  // 002FFC7E mov edx, 0x01
    c.edx = c.edx << (c.ecx & 31);  // 002FFC83 shl edx, cl
    c.ecx = R32(c.edi + 0x23Cu);  // 002FFC85 mov ecx, [edi+0x23C]
    c.eax = c.esi;  // 002FFC8B mov eax, esi
    c.eax = uint32_t(int32_t(c.eax) >> 5u);  // 002FFC8D sar eax, 0x05
    if ((R32(c.ecx + c.eax * 4 + 0x3F0u) & c.edx) != 0) {  // 002FFC97 jz 0x002FFCA4
        CallAt(c, 0x002CDE20, 0x002FFC9E);  // 002FFC99 call 0x002CDE20
        c.esi = Pop(c);  // 002FFC9E pop esi
        c.ebx = Pop(c);  // 002FFC9F pop ebx
        SetLow8(c.eax, 0x1u);  // 002FFCA0 mov al, 0x01
        c.edi = Pop(c);  // 002FFCA2 pop edi
        return Ret(c);  // 002FFCA3 ret
    }
    c.esi = Pop(c);  // 002FFCA4 pop esi
    c.ebx = Pop(c);  // 002FFCA5 pop ebx
    SetLow8(c.eax, 0u);  // 002FFCA6 xor al, al
    c.edi = Pop(c);  // 002FFCA8 pop edi
    return Ret(c);  // 002FFCA9 ret
}

// Ent_PlayVehicleSound: a vehicle entity's sound (made from 0x987a90 when it has none, 0x2c4a00) played (0x2c3e60) with the volume argument clamped at 0x83eb4c
void Ent_PlayVehicleSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    float fa = 0, fb = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00301AF0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301AF4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301AF6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301B9B;  // 00301B00 jnl 0x00301B9B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301B06 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301B0D shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301B9B;  // 00301B12 jnz 0x00301B9B
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00301B18 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00301B9B;  // 00301B21 jz 0x00301B9B
    c.ecx = uint32_t(R8(c.eax));  // 00301B23 movzx ecx, byte ptr [eax]
    ua = c.ecx; ub = 0xBu;
    c.ecx = c.ecx - 0xBu;  // 00301B26 sub ecx, 0x0B
    if (ua == ub) {  // 00301B29 jnz 0x00301B59
        Push(c, c.esi);  // 00301B2B push esi
        c.esi = R32(c.eax + 0x240u);  // 00301B2C mov esi, [eax+0x240]
        c.eax = R32(c.esi);  // 00301B32 mov eax, [esi]
        c.ecx = R32(c.eax + 0x254u);  // 00301B34 mov ecx, [eax+0x254]
        if (c.ecx == 0) {  // 00301B3C jnz 0x00301B56
            c.ecx = R32(0x987A90u);  // 00301B3E mov ecx, [0x00987A90]
            Push(c, c.ecx);  // 00301B44 push ecx
            Push(c, c.eax);  // 00301B45 push eax
            CallAt(c, 0x002C4A00, 0x00301B4B);  // 00301B46 call 0x002C4A00
            c.edx = R32(c.esi);  // 00301B4B mov edx, [esi]
            c.esp = c.esp + 0x8u;  // 00301B4D add esp, 0x08
            W32(c.edx + 0x254u, c.eax);  // 00301B50 mov [edx+0x254], eax
        }
        c.eax = R32(c.esi);  // 00301B56 mov eax, [esi]
        c.esi = Pop(c);  // 00301B58 pop esi
    }
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 00301B59 movss xmm0, dword ptr [esp+0x0C]
    LoadSS(c, 1, R32(0x83EB4Cu));  // 00301B5F movss xmm1, dword ptr [0x0083EB4C]
    fa = c.xmm[1].f[0]; fb = c.xmm[0].f[0];
    c.eax = R32(c.eax + 0x254u);  // 00301B6A mov eax, [eax+0x254]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00301B70 movss [esp+0x04], xmm0
    if (fa > fb) {  // 00301B76 jbe 0x00301B81
        c.xmm[0] = X86Xmm{};  // 00301B78 xorps xmm0, xmm0
        W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00301B7B movss [esp+0x04], xmm0
    }
    c.edx = uint32_t(R16(c.esp + 0x8u));  // 00301B81 movzx edx, word ptr [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 00301B86 mov ecx, [esp+0x04]
    W32(c.esp + 0xCu, c.ecx);  // 00301B8A mov [esp+0x0C], ecx
    W32(c.esp + 0x8u, c.edx);  // 00301B8E mov [esp+0x08], edx
    W32(c.esp + 0x4u, c.eax);  // 00301B92 mov [esp+0x04], eax
    return Jump(c, 0x002C3E60);  // 00301B96 jmp 0x002C3E60
loc_00301B9B:
    return Ret(c);  // 00301B9B ret
}

// Ent_SetHeadModel: an entity's head model (+0x23c +0x98) set from the model name (0x241f40, the model list of its client or the level)
void Ent_SetHeadModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00301EE0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00301EE4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00301EE6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00301F5E;  // 00301EF0 jnl 0x00301F5E
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00301EF2 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00301EF9 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00301F5E;  // 00301EFE jnz 0x00301F5E
    Push(c, c.esi);  // 00301F00 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00301F01 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00301F5D;  // 00301F0A jz 0x00301F5D
    c.eax = R32(c.esi + 0x23Cu);  // 00301F0C mov eax, [esi+0x23C]
    if (c.eax == 0) goto loc_00301F5D;  // 00301F14 jz 0x00301F5D
    c.eax = R32(c.esp + 0xCu);  // 00301F16 mov eax, [esp+0x0C]
    c.eax = R32(c.eax);  // 00301F1A mov eax, [eax]
    if (c.eax != 0) {  // 00301F1E jz 0x00301F25
        c.eax = c.eax + 0x6u;  // 00301F20 add eax, 0x06
        goto loc_00301F27;  // 00301F23 jmp 0x00301F27
    }
    c.eax = 0u;  // 00301F25 xor eax, eax
loc_00301F27:
    c.ecx = R32(c.esi + 0x220u);  // 00301F27 mov ecx, [esi+0x220]
    if (c.ecx == 0xFFFFFFFFu) {  // 00301F30 jnz 0x00301F3B
        c.ecx = R32(0x95F638u);  // 00301F32 mov ecx, [0x0095F638]
        c.ecx = R32(c.ecx + 0x34u);  // 00301F38 mov ecx, [ecx+0x34]
    }
    Push(c, c.ecx);  // 00301F3B push ecx
    c.ecx = R32(0x95F6ACu);  // 00301F3C mov ecx, [0x0095F6AC]
    c.edx = c.esp + 0xCu;  // 00301F42 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00301F46 push edx
    Push(c, c.ecx);  // 00301F47 push ecx
    CallAt(c, 0x00241F40, 0x00301F4D);  // 00301F48 call 0x00241F40
    c.edx = R32(c.esi + 0x23Cu);  // 00301F4D mov edx, [esi+0x23C]
    c.eax = R32(c.esp + 0x8u);  // 00301F53 mov eax, [esp+0x08]
    W32(c.edx + 0x98u, c.eax);  // 00301F57 mov [edx+0x98], eax
loc_00301F5D:
    c.esi = Pop(c);  // 00301F5D pop esi
loc_00301F5E:
    return Ret(c);  // 00301F5E ret
}

// Scr_RegisterEntityMethods: the entity method table at 0x95f49c (+0x684..+0x738) filled with the method functions
void Scr_RegisterEntityMethods(X86Context& c) {
    c.eax = R32(0x95F49Cu);  // 00302360 mov eax, [0x0095F49C]
    W32(c.eax + 0x684u, 0x2FCDA0u);  // 00302365 mov dword ptr [eax+0x684], 0x2FCDA0
    c.ecx = R32(0x95F49Cu);  // 0030236F mov ecx, [0x0095F49C]
    W32(c.ecx + 0x688u, 0x2FCCE0u);  // 00302375 mov dword ptr [ecx+0x688], 0x2FCCE0
    c.edx = R32(0x95F49Cu);  // 0030237F mov edx, [0x0095F49C]
    W32(c.edx + 0x68Cu, 0x2F8360u);  // 00302385 mov dword ptr [edx+0x68C], 0x2F8360
    c.eax = R32(0x95F49Cu);  // 0030238F mov eax, [0x0095F49C]
    W32(c.eax + 0x690u, 0x2F82A0u);  // 00302394 mov dword ptr [eax+0x690], 0x2F82A0
    c.ecx = R32(0x95F49Cu);  // 0030239E mov ecx, [0x0095F49C]
    W32(c.ecx + 0x694u, 0x2F8230u);  // 003023A4 mov dword ptr [ecx+0x694], 0x2F8230
    c.edx = R32(0x95F49Cu);  // 003023AE mov edx, [0x0095F49C]
    W32(c.edx + 0x698u, 0x2F80D0u);  // 003023B4 mov dword ptr [edx+0x698], 0x2F80D0
    c.eax = R32(0x95F49Cu);  // 003023BE mov eax, [0x0095F49C]
    W32(c.eax + 0x69Cu, 0x2F8160u);  // 003023C3 mov dword ptr [eax+0x69C], 0x2F8160
    c.ecx = R32(0x95F49Cu);  // 003023CD mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6A0u, 0x2FFC00u);  // 003023D3 mov dword ptr [ecx+0x6A0], 0x2FFC00
    c.edx = R32(0x95F49Cu);  // 003023DD mov edx, [0x0095F49C]
    W32(c.edx + 0x6A4u, 0x2FCC20u);  // 003023E3 mov dword ptr [edx+0x6A4], 0x2FCC20
    c.eax = R32(0x95F49Cu);  // 003023ED mov eax, [0x0095F49C]
    W32(c.eax + 0x6A8u, 0x2FCB60u);  // 003023F2 mov dword ptr [eax+0x6A8], 0x2FCB60
    c.ecx = R32(0x95F49Cu);  // 003023FC mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6ACu, 0x2F8000u);  // 00302402 mov dword ptr [ecx+0x6AC], 0x2F8000
    c.edx = R32(0x95F49Cu);  // 0030240C mov edx, [0x0095F49C]
    W32(c.edx + 0x6B0u, 0x2F7EF0u);  // 00302412 mov dword ptr [edx+0x6B0], 0x2F7EF0
    c.eax = R32(0x95F49Cu);  // 0030241C mov eax, [0x0095F49C]
    W32(c.eax + 0x6B4u, 0x2FCB20u);  // 00302421 mov dword ptr [eax+0x6B4], 0x2FCB20
    c.ecx = R32(0x95F49Cu);  // 0030242B mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6B8u, 0x2F7E90u);  // 00302431 mov dword ptr [ecx+0x6B8], 0x2F7E90
    c.edx = R32(0x95F49Cu);  // 0030243B mov edx, [0x0095F49C]
    W32(c.edx + 0x6BCu, 0x2FCAE0u);  // 00302441 mov dword ptr [edx+0x6BC], 0x2FCAE0
    c.eax = R32(0x95F49Cu);  // 0030244B mov eax, [0x0095F49C]
    W32(c.eax + 0x6C0u, 0x2F7E20u);  // 00302450 mov dword ptr [eax+0x6C0], 0x2F7E20
    c.ecx = R32(0x95F49Cu);  // 0030245A mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6C4u, 0x2F7DD0u);  // 00302460 mov dword ptr [ecx+0x6C4], 0x2F7DD0
    c.edx = R32(0x95F49Cu);  // 0030246A mov edx, [0x0095F49C]
    W32(c.edx + 0x6C8u, 0x2F7D80u);  // 00302470 mov dword ptr [edx+0x6C8], 0x2F7D80
    c.eax = R32(0x95F49Cu);  // 0030247A mov eax, [0x0095F49C]
    W32(c.eax + 0x6CCu, 0x2F7D30u);  // 0030247F mov dword ptr [eax+0x6CC], 0x2F7D30
    c.ecx = R32(0x95F49Cu);  // 00302489 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6D0u, 0x2F7CE0u);  // 0030248F mov dword ptr [ecx+0x6D0], 0x2F7CE0
    c.edx = R32(0x95F49Cu);  // 00302499 mov edx, [0x0095F49C]
    W32(c.edx + 0x6D4u, 0x2FCA90u);  // 0030249F mov dword ptr [edx+0x6D4], 0x2FCA90
    c.eax = R32(0x95F49Cu);  // 003024A9 mov eax, [0x0095F49C]
    W32(c.eax + 0x6D8u, 0x301EE0u);  // 003024AE mov dword ptr [eax+0x6D8], 0x301EE0
    c.ecx = R32(0x95F49Cu);  // 003024B8 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6DCu, 0x2F7C80u);  // 003024BE mov dword ptr [ecx+0x6DC], 0x2F7C80
    c.edx = R32(0x95F49Cu);  // 003024C8 mov edx, [0x0095F49C]
    W32(c.edx + 0x6E0u, 0x2F7C20u);  // 003024CE mov dword ptr [edx+0x6E0], 0x2F7C20
    c.eax = R32(0x95F49Cu);  // 003024D8 mov eax, [0x0095F49C]
    W32(c.eax + 0x6E4u, 0x2F7BC0u);  // 003024DD mov dword ptr [eax+0x6E4], 0x2F7BC0
    c.ecx = R32(0x95F49Cu);  // 003024E7 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6E8u, 0x2F7B60u);  // 003024ED mov dword ptr [ecx+0x6E8], 0x2F7B60
    c.edx = R32(0x95F49Cu);  // 003024F7 mov edx, [0x0095F49C]
    W32(c.edx + 0x6ECu, 0x2F7B00u);  // 003024FD mov dword ptr [edx+0x6EC], 0x2F7B00
    c.eax = R32(0x95F49Cu);  // 00302507 mov eax, [0x0095F49C]
    W32(c.eax + 0x6F0u, 0x2F7AA0u);  // 0030250C mov dword ptr [eax+0x6F0], 0x2F7AA0
    c.ecx = R32(0x95F49Cu);  // 00302516 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x6F4u, 0x2F4B30u);  // 0030251C mov dword ptr [ecx+0x6F4], 0x2F4B30
    c.edx = R32(0x95F49Cu);  // 00302526 mov edx, [0x0095F49C]
    W32(c.edx + 0x6F8u, 0x2F4B20u);  // 0030252C mov dword ptr [edx+0x6F8], 0x2F4B20
    c.eax = R32(0x95F49Cu);  // 00302536 mov eax, [0x0095F49C]
    W32(c.eax + 0x6FCu, 0x2FCA80u);  // 0030253B mov dword ptr [eax+0x6FC], 0x2FCA80
    c.ecx = R32(0x95F49Cu);  // 00302545 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x700u, 0x2F4B10u);  // 0030254B mov dword ptr [ecx+0x700], 0x2F4B10
    c.edx = R32(0x95F49Cu);  // 00302555 mov edx, [0x0095F49C]
    W32(c.edx + 0x704u, 0x2F7A50u);  // 0030255B mov dword ptr [edx+0x704], 0x2F7A50
    c.eax = R32(0x95F49Cu);  // 00302565 mov eax, [0x0095F49C]
    W32(c.eax + 0x708u, 0x2F4B00u);  // 0030256A mov dword ptr [eax+0x708], 0x2F4B00
    c.ecx = R32(0x95F49Cu);  // 00302574 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x70Cu, 0x2FCA10u);  // 0030257A mov dword ptr [ecx+0x70C], 0x2FCA10
    c.edx = R32(0x95F49Cu);  // 00302584 mov edx, [0x0095F49C]
    W32(c.edx + 0x710u, 0x2FC9D0u);  // 0030258A mov dword ptr [edx+0x710], 0x2FC9D0
    c.eax = R32(0x95F49Cu);  // 00302594 mov eax, [0x0095F49C]
    W32(c.eax + 0x714u, 0x2F79D0u);  // 00302599 mov dword ptr [eax+0x714], 0x2F79D0
    c.ecx = R32(0x95F49Cu);  // 003025A3 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x718u, 0x2FFB90u);  // 003025A9 mov dword ptr [ecx+0x718], 0x2FFB90
    c.edx = R32(0x95F49Cu);  // 003025B3 mov edx, [0x0095F49C]
    W32(c.edx + 0x71Cu, 0x2F7980u);  // 003025B9 mov dword ptr [edx+0x71C], 0x2F7980
    c.eax = R32(0x95F49Cu);  // 003025C3 mov eax, [0x0095F49C]
    W32(c.eax + 0x720u, 0x2F78A0u);  // 003025C8 mov dword ptr [eax+0x720], 0x2F78A0
    c.ecx = R32(0x95F49Cu);  // 003025D2 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x724u, 0x2F76C0u);  // 003025D8 mov dword ptr [ecx+0x724], 0x2F76C0
    c.edx = R32(0x95F49Cu);  // 003025E2 mov edx, [0x0095F49C]
    W32(c.edx + 0x728u, 0x2F75E0u);  // 003025E8 mov dword ptr [edx+0x728], 0x2F75E0
    c.eax = R32(0x95F49Cu);  // 003025F2 mov eax, [0x0095F49C]
    W32(c.eax + 0x72Cu, 0x2F74A0u);  // 003025F7 mov dword ptr [eax+0x72C], 0x2F74A0
    c.ecx = R32(0x95F49Cu);  // 00302601 mov ecx, [0x0095F49C]
    W32(c.ecx + 0x730u, 0x2F73C0u);  // 00302607 mov dword ptr [ecx+0x730], 0x2F73C0
    c.edx = R32(0x95F49Cu);  // 00302611 mov edx, [0x0095F49C]
    W32(c.edx + 0x734u, 0x2F72D0u);  // 00302617 mov dword ptr [edx+0x734], 0x2F72D0
    c.eax = R32(0x95F49Cu);  // 00302621 mov eax, [0x0095F49C]
    W32(c.eax + 0x738u, 0x2F7210u);  // 00302626 mov dword ptr [eax+0x738], 0x2F7210
    return Ret(c);  // 00302630 ret
}

// Ent_RotateTo: a mover entity's rotation set up (0x3027a0) toward its angles plus the argument's, each wrapped (0x2974a0); an error when it is not a mover
void Ent_RotateTo(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ebp);  // 00302D60 push ebp
    c.ebp = c.esp;  // 00302D61 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302D63 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x18u;  // 00302D66 sub esp, 0x18
    c.ecx = R32(c.ebp + 0x8u);  // 00302D69 mov ecx, [ebp+0x08]
    c.eax = c.ecx;  // 00302D6C mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302D6E and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00302D78 push esi
    Push(c, c.edi);  // 00302D79 push edi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00302E52;  // 00302D7A jnl 0x00302E52
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302D80 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302D87 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302E52;  // 00302D8C jnz 0x00302E52
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00302D92 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00302E52;  // 00302D9B jz 0x00302E52
    c.eax = R32(c.esi + 0x260u);  // 00302DA1 mov eax, [esi+0x260]
    if (c.eax == R32(0x97A784u)) goto loc_00302DD2;  // 00302DAD jz 0x00302DD2
    if (c.eax == R32(0x97A788u)) goto loc_00302DD2;  // 00302DB5 jz 0x00302DD2
    if (c.eax == R32(0x97A78Cu)) goto loc_00302DD2;  // 00302DBD jz 0x00302DD2
    Push(c, 0x831E60u);  // 00302DBF push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302DC9);  // 00302DC4 call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302DC9 add esp, 0x04
    c.edi = Pop(c);  // 00302DCC pop edi
    c.esi = Pop(c);  // 00302DCD pop esi
    c.esp = c.ebp;  // 00302DCE mov esp, ebp
    c.ebp = Pop(c);  // 00302DD0 pop ebp
    return Ret(c);  // 00302DD1 ret
loc_00302DD2:
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_00302E52;  // 00302DD9 jnz 0x00302E52
    c.eax = R32(c.esi + 0x150u);  // 00302DDB mov eax, [esi+0x150]
    c.edi = R32(c.ebp + 0xCu);  // 00302DE1 mov edi, [ebp+0x0C]
    c.ecx = R32(c.edi);  // 00302DE4 mov ecx, [edi]
    Push(c, c.eax);  // 00302DE6 push eax
    Push(c, c.ecx);  // 00302DE7 push ecx
    CallAt(c, 0x002974A0, 0x00302DED);  // 00302DE8 call 0x002974A0
    c.edx = R32(c.esi + 0x154u);  // 00302DED mov edx, [esi+0x154]
    c.eax = R32(c.edi + 0x4u);  // 00302DF3 mov eax, [edi+0x04]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x150u);  // 00302DF6 addss xmm0, [esi+0x150]
    Push(c, c.edx);  // 00302DFE push edx
    Push(c, c.eax);  // 00302DFF push eax
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00302E00 movss [esp+0x20], xmm0
    CallAt(c, 0x002974A0, 0x00302E0B);  // 00302E06 call 0x002974A0
    c.ecx = R32(c.esi + 0x158u);  // 00302E0B mov ecx, [esi+0x158]
    c.edx = R32(c.edi + 0x8u);  // 00302E11 mov edx, [edi+0x08]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x154u);  // 00302E14 addss xmm0, [esi+0x154]
    Push(c, c.ecx);  // 00302E1C push ecx
    Push(c, c.edx);  // 00302E1D push edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00302E1E movss [esp+0x2C], xmm0
    CallAt(c, 0x002974A0, 0x00302E29);  // 00302E24 call 0x002974A0
    c.eax = R32(c.ebp + 0x18u);  // 00302E29 mov eax, [ebp+0x18]
    c.ecx = R32(c.ebp + 0x14u);  // 00302E2C mov ecx, [ebp+0x14]
    c.edx = R32(c.ebp + 0x10u);  // 00302E2F mov edx, [ebp+0x10]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.esi + 0x158u);  // 00302E32 addss xmm0, [esi+0x158]
    Push(c, c.eax);  // 00302E3A push eax
    Push(c, c.ecx);  // 00302E3B push ecx
    Push(c, c.edx);  // 00302E3C push edx
    c.eax = c.esp + 0x34u;  // 00302E3D lea eax, [esp+0x34]
    Push(c, c.eax);  // 00302E41 push eax
    c.eax = c.esi;  // 00302E42 mov eax, esi
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00302E44 movss [esp+0x40], xmm0
    CallAt(c, 0x003027A0, 0x00302E4F);  // 00302E4A call 0x003027A0
    c.esp = c.esp + 0x28u;  // 00302E4F add esp, 0x28
loc_00302E52:
    c.edi = Pop(c);  // 00302E52 pop edi
    c.esi = Pop(c);  // 00302E53 pop esi
    c.esp = c.ebp;  // 00302E54 mov esp, ebp
    c.ebp = Pop(c);  // 00302E56 pop ebp
    return Ret(c);  // 00302E57 ret
}

// Ent_FadeOver: a mover entity's fade started (0x302800); an error when it is not a mover
void Ent_FadeOver(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00302E60 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00302E64 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302E66 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00302ED2;  // 00302E70 jnl 0x00302ED2
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302E72 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302E79 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00302ED2;  // 00302E7E jnz 0x00302ED2
    Push(c, c.esi);  // 00302E80 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00302E81 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00302ED1;  // 00302E8A jz 0x00302ED1
    c.eax = R32(c.esi + 0x260u);  // 00302E8C mov eax, [esi+0x260]
    if (c.eax == R32(0x97A784u)) goto loc_00302EB9;  // 00302E98 jz 0x00302EB9
    if (c.eax == R32(0x97A788u)) goto loc_00302EB9;  // 00302EA0 jz 0x00302EB9
    if (c.eax == R32(0x97A78Cu)) goto loc_00302EB9;  // 00302EA8 jz 0x00302EB9
    Push(c, 0x831E60u);  // 00302EAA push 0x831E60
    CallAt(c, 0x002A93D0, 0x00302EB4);  // 00302EAF call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00302EB4 add esp, 0x04
    c.esi = Pop(c);  // 00302EB7 pop esi
    return Ret(c);  // 00302EB8 ret
loc_00302EB9:
    if ((uint32_t(R8(c.esi + 0x2A4u)) & 0x10u) != 0) goto loc_00302ED1;  // 00302EC0 jnz 0x00302ED1
    c.eax = R32(c.esp + 0xCu);  // 00302EC2 mov eax, [esp+0x0C]
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 00302EC6 movss xmm0, dword ptr [esp+0x10]
    CallAt(c, 0x00302800, 0x00302ED1);  // 00302ECC call 0x00302800
loc_00302ED1:
    c.esi = Pop(c);  // 00302ED1 pop esi
loc_00302ED2:
    return Ret(c);  // 00302ED2 ret
}

// Ent_RotateAxis: a mover entity's rotation about one axis (the first argument's index) by the angle given set up (0x3027a0); an error when it is not a mover
void Ent_RotateAxis(X86Context& c) {
    Push(c, c.ebp);  // 00302FB0 push ebp
    c.ebp = c.esp;  // 00302FB1 mov ebp, esp
    c.esp = c.esp & 0xFFFFFFF0u;  // 00302FB3 and esp, 0xFFFFFFF0
    c.esp = c.esp - 0x10u;  // 00302FB6 sub esp, 0x10
    c.eax = c.ecx;  // 00302FB9 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00302FBB and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00303079;  // 00302FC5 jnl 0x00303079
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00302FCB mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00302FD2 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00303079;  // 00302FD7 jnz 0x00303079
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00302FDD mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00303079;  // 00302FE6 jz 0x00303079
    c.ecx = R32(c.eax + 0x260u);  // 00302FEC mov ecx, [eax+0x260]
    if (c.ecx == R32(0x97A784u)) goto loc_0030301B;  // 00302FF8 jz 0x0030301B
    if (c.ecx == R32(0x97A788u)) goto loc_0030301B;  // 00303000 jz 0x0030301B
    if (c.ecx == R32(0x97A78Cu)) goto loc_0030301B;  // 00303008 jz 0x0030301B
    Push(c, 0x831E60u);  // 0030300A push 0x831E60
    CallAt(c, 0x002A93D0, 0x00303014);  // 0030300F call 0x002A93D0
    c.esp = c.esp + 0x4u;  // 00303014 add esp, 0x04
    c.esp = c.ebp;  // 00303017 mov esp, ebp
    c.ebp = Pop(c);  // 00303019 pop ebp
    return Ret(c);  // 0030301A ret
loc_0030301B:
    if ((uint32_t(R8(c.eax + 0x2A4u)) & 0x10u) != 0) goto loc_00303079;  // 00303022 jnz 0x00303079
    LoadSS(c, 0, R32(c.eax + 0x150u));  // 00303024 movss xmm0, dword ptr [eax+0x150]
    c.ecx = R32(c.ebp + 0x8u);  // 0030302C mov ecx, [ebp+0x08]
    c.edx = R32(c.ebp + 0x14u);  // 0030302F mov edx, [ebp+0x14]
    W32(c.esp, c.xmm[0].u[0]);  // 00303032 movss [esp], xmm0
    LoadSS(c, 0, R32(c.eax + 0x154u));  // 00303037 movss xmm0, dword ptr [eax+0x154]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0030303F movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(c.eax + 0x158u));  // 00303045 movss xmm0, dword ptr [eax+0x158]
    c.ecx = c.esp + c.ecx * 4;  // 0030304D lea ecx, [esp+ecx*4]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 00303050 movss [esp+0x08], xmm0
    LoadSS(c, 0, R32(c.ecx));  // 00303056 movss xmm0, dword ptr [ecx]
    c.xmm[0].f[0] = c.xmm[0].f[0] + F(c.ebp + 0xCu);  // 0030305A addss xmm0, [ebp+0x0C]
    W32(c.ecx, c.xmm[0].u[0]);  // 0030305F movss [ecx], xmm0
    c.ecx = R32(c.ebp + 0x18u);  // 00303063 mov ecx, [ebp+0x18]
    Push(c, c.ecx);  // 00303066 push ecx
    c.ecx = R32(c.ebp + 0x10u);  // 00303067 mov ecx, [ebp+0x10]
    Push(c, c.edx);  // 0030306A push edx
    Push(c, c.ecx);  // 0030306B push ecx
    c.edx = c.esp + 0xCu;  // 0030306C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00303070 push edx
    CallAt(c, 0x003027A0, 0x00303076);  // 00303071 call 0x003027A0
    c.esp = c.esp + 0x10u;  // 00303076 add esp, 0x10
loc_00303079:
    c.esp = c.ebp;  // 00303079 mov esp, ebp
    c.ebp = Pop(c);  // 0030307B pop ebp
    return Ret(c);  // 0030307C ret
}

// Ent_LinkTo: an entity linked to another (0x2df740, 0x2e3f10), with the class name used in the error message
void Ent_LinkTo(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00303330 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00303334 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303336 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 0030333B sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003033F4;  // 00303346 jnl 0x003033F4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 0030334C mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303353 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003033F4;  // 00303358 jnz 0x003033F4
    Push(c, c.esi);  // 0030335E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0030335F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003033F3;  // 00303368 jz 0x003033F3
    c.ecx = R32(c.esp + 0x10Cu);  // 0030336E mov ecx, [esp+0x10C]
    c.eax = c.ecx;  // 00303375 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303377 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003033F3;  // 00303381 jnl 0x003033F3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303383 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030338A shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003033F3;  // 0030338F jnz 0x003033F3
    Push(c, c.edi);  // 00303391 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00303392 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003033F2;  // 0030339B jz 0x003033F2
    c.eax = R32(c.esi + 0x2A4u);  // 0030339D mov eax, [esi+0x2A4]
    if (int8_t(((c.eax >> 8) & 0xFF)) < 0) goto loc_003033D1;  // 003033A5 js 0x003033D1
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 003033A7 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 003033AB jnb 0x003033B9
        c.eax = (c.eax & 0xFF);  // 003033AD movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 003033B0 mov eax, [eax*4+0x8D5090]
        goto loc_003033BE;  // 003033B7 jmp 0x003033BE
    }
    c.eax = 0x832838u;  // 003033B9 mov eax, 0x832838
loc_003033BE:
    Push(c, c.eax);  // 003033BE push eax
    c.ecx = c.esp + 0xCu;  // 003033BF lea ecx, [esp+0x0C]
    Push(c, 0x832284u);  // 003033C3 push 0x832284
    Push(c, c.ecx);  // 003033C8 push ecx
    CallAt(c, 0x001EE901, 0x003033CE);  // 003033C9 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 003033CE add esp, 0x0C
loc_003033D1:
    Push(c, 0x0u);  // 003033D1 push 0x00
    Push(c, 0x82DFEBu);  // 003033D3 push 0x82DFEB
    Push(c, c.esi);  // 003033D8 push esi
    c.eax = c.edi;  // 003033D9 mov eax, edi
    CallAt(c, 0x002DF740, 0x003033E0);  // 003033DB call 0x002DF740
    c.esp = c.esp + 0xCu;  // 003033E0 add esp, 0x0C
    if (c.eax == 0) goto loc_003033F2;  // 003033E5 jz 0x003033F2
    Push(c, 0x0u);  // 003033E7 push 0x00
    Push(c, c.esi);  // 003033E9 push esi
    CallAt(c, 0x002E3F10, 0x003033EF);  // 003033EA call 0x002E3F10
    c.esp = c.esp + 0x8u;  // 003033EF add esp, 0x08
loc_003033F2:
    c.edi = Pop(c);  // 003033F2 pop edi
loc_003033F3:
    c.esi = Pop(c);  // 003033F3 pop esi
loc_003033F4:
    c.esp = c.esp + 0x100u;  // 003033F4 add esp, 0x100
    return Ret(c);  // 003033FA ret
}

// Ent_LinkToTag: an entity linked to another's tag (0x2e44b0, 0x2b8420), with the class name used in the error message
void Ent_LinkToTag(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 003034E0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003034E4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003034E6 and eax, 0xFFF
    c.esp = c.esp - 0x100u;  // 003034EB sub esp, 0x100
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003035F4;  // 003034F6 jnl 0x003035F4
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003034FC mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00303503 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003035F4;  // 00303508 jnz 0x003035F4
    Push(c, c.esi);  // 0030350E push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 0030350F mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_003035F3;  // 00303518 jz 0x003035F3
    c.ecx = R32(c.esp + 0x10Cu);  // 0030351E mov ecx, [esp+0x10C]
    c.eax = c.ecx;  // 00303525 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00303527 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003035F3;  // 00303531 jnl 0x003035F3
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00303537 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 0030353E shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003035F3;  // 00303543 jnz 0x003035F3
    Push(c, c.ebx);  // 00303549 push ebx
    c.ebx = R32(c.eax * 8 + 0x97A968u);  // 0030354A mov ebx, [eax*8+0x97A968]
    if (c.ebx == 0) goto loc_003035F2;  // 00303553 jz 0x003035F2
    c.eax = R32(c.esi + 0x2A4u);  // 00303559 mov eax, [esi+0x2A4]
    if (int8_t(((c.eax >> 8) & 0xFF)) < 0) goto loc_0030358D;  // 00303561 js 0x0030358D
    SetLow8(c.eax, uint32_t(R8(c.esi)));  // 00303563 mov al, byte ptr [esi]
    if ((c.eax & 0xFF) < 0x11u) {  // 00303567 jnb 0x00303575
        c.eax = (c.eax & 0xFF);  // 00303569 movzx eax, al
        c.eax = R32(c.eax * 4 + 0x8D5090u);  // 0030356C mov eax, [eax*4+0x8D5090]
        goto loc_0030357A;  // 00303573 jmp 0x0030357A
    }
    c.eax = 0x832838u;  // 00303575 mov eax, 0x832838
loc_0030357A:
    Push(c, c.eax);  // 0030357A push eax
    c.ecx = c.esp + 0xCu;  // 0030357B lea ecx, [esp+0x0C]
    Push(c, 0x832284u);  // 0030357F push 0x832284
    Push(c, c.ecx);  // 00303584 push ecx
    CallAt(c, 0x001EE901, 0x0030358A);  // 00303585 call 0x001EE901
    c.esp = c.esp + 0xCu;  // 0030358A add esp, 0x0C
loc_0030358D:
    Push(c, c.edi);  // 0030358D push edi
    c.edi = R32(c.esp + 0x118u);  // 0030358E mov edi, [esp+0x118]
    c.eax = R32(c.edi);  // 00303595 mov eax, [edi]
    if (c.eax != 0) {  // 00303599 jz 0x003035A0
        c.ecx = c.eax + 0x6u;  // 0030359B lea ecx, [eax+0x06]
        goto loc_003035A2;  // 0030359E jmp 0x003035A2
    }
    c.ecx = 0u;  // 003035A0 xor ecx, ecx
loc_003035A2:
    c.edx = R32(c.esp + 0x120u);  // 003035A2 mov edx, [esp+0x120]
    c.eax = R32(c.esp + 0x11Cu);  // 003035A9 mov eax, [esp+0x11C]
    Push(c, c.edx);  // 003035B0 push edx
    Push(c, c.eax);  // 003035B1 push eax
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x12Cu)));  // 003035B2 mov al, byte ptr [esp+0x12C]
    Push(c, c.ebx);  // 003035B9 push ebx
    c.edx = c.esi;  // 003035BA mov edx, esi
    CallAt(c, 0x002E44B0, 0x003035C1);  // 003035BC call 0x002E44B0
    c.esp = c.esp + 0xCu;  // 003035C1 add esp, 0x0C
    if (c.eax != 0) goto loc_003035F1;  // 003035C6 jnz 0x003035F1
    c.eax = R32(c.ebx + 0x22Cu);  // 003035C8 mov eax, [ebx+0x22C]
    if (c.eax == 0) goto loc_003035F1;  // 003035D0 jz 0x003035F1
    c.edi = R32(c.edi);  // 003035D2 mov edi, [edi]
    if (c.edi != 0) {  // 003035D6 jz 0x003035DD
        c.edx = c.edi + 0x6u;  // 003035D8 lea edx, [edi+0x06]
        goto loc_003035DF;  // 003035DB jmp 0x003035DF
    }
    c.edx = 0u;  // 003035DD xor edx, edx
loc_003035DF:
    CallAt(c, 0x00292FE0, 0x003035E4);  // 003035DF call 0x00292FE0
    if (c.edi == 0) goto loc_003035F1;  // 003035E6 jz 0x003035F1
    c.esi = c.eax;  // 003035E8 mov esi, eax
    c.eax = c.ebx;  // 003035EA mov eax, ebx
    CallAt(c, 0x002B8420, 0x003035F1);  // 003035EC call 0x002B8420
loc_003035F1:
    c.edi = Pop(c);  // 003035F1 pop edi
loc_003035F2:
    c.ebx = Pop(c);  // 003035F2 pop ebx
loc_003035F3:
    c.esi = Pop(c);  // 003035F3 pop esi
loc_003035F4:
    c.esp = c.esp + 0x100u;  // 003035F4 add esp, 0x100
    return Ret(c);  // 003035FA ret
}

// Ent_SetModel: an entity's model set (0x2d7c60) from a name and model list (the argument's, the entity's client's or the level's), its link and bounds updated (0x2e8be0, 0x2d7fe0)
void Ent_SetModel(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00304570 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304574 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304576 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_003045E0;  // 00304580 jnl 0x003045E0
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00304582 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304589 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_003045E0;  // 0030458E jnz 0x003045E0
    Push(c, c.edi);  // 00304590 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00304591 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_003045DF;  // 0030459A jz 0x003045DF
    c.eax = R32(c.esp + 0xCu);  // 0030459C mov eax, [esp+0x0C]
    c.ecx = R32(c.eax);  // 003045A0 mov ecx, [eax]
    if (c.ecx == 0) goto loc_003045DF;  // 003045A4 jz 0x003045DF
    c.eax = R32(c.esp + 0x10u);  // 003045A6 mov eax, [esp+0x10]
    if (c.eax != 0) {  // 003045AC jz 0x003045B3
        c.eax = R32(c.eax + 0x28u);  // 003045AE mov eax, [eax+0x28]
        goto loc_003045C7;  // 003045B1 jmp 0x003045C7
    }
    c.eax = R32(c.edi + 0x220u);  // 003045B3 mov eax, [edi+0x220]
    if (c.eax != 0xFFFFFFFFu) goto loc_003045C7;  // 003045BC jnz 0x003045C7
    c.edx = R32(0x95F638u);  // 003045BE mov edx, [0x0095F638]
    c.eax = R32(c.edx + 0x34u);  // 003045C4 mov eax, [edx+0x34]
loc_003045C7:
    c.ecx = c.ecx + 0x6u;  // 003045C7 add ecx, 0x06
    c.edx = c.edi;  // 003045CA mov edx, edi
    CallAt(c, 0x002D7C60, 0x003045D1);  // 003045CC call 0x002D7C60
    Push(c, c.edi);  // 003045D1 push edi
    CallAt(c, 0x002E8BE0, 0x003045D7);  // 003045D2 call 0x002E8BE0
    c.esp = c.esp + 0x4u;  // 003045D7 add esp, 0x04
    CallAt(c, 0x002D7FE0, 0x003045DF);  // 003045DA call 0x002D7FE0
loc_003045DF:
    c.edi = Pop(c);  // 003045DF pop edi
loc_003045E0:
    return Ret(c);  // 003045E0 ret
}

// Ent_UseAnimTree: an entity's anim tree set (0x25df60) from a named tree (0x2f5790); an error when the entity already has one
void Ent_UseAnimTree(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00304F50 mov eax, [esp+0x08]
    c.edx = R32(c.eax);  // 00304F54 mov edx, [eax]
    if (c.edx == 0) goto loc_00304FE3;  // 00304F58 jz 0x00304FE3
    c.eax = uint32_t(R16(c.edx + 0x2u));  // 00304F5E movzx eax, word ptr [edx+0x02]
    if (c.eax == 0) goto loc_00304FE3;  // 00304F64 jz 0x00304FE3
    c.ecx = R32(c.esp + 0x4u);  // 00304F66 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00304F6A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00304F6C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00304FE3;  // 00304F76 jnl 0x00304FE3
    Push(c, c.esi);  // 00304F78 push esi
    c.esi = R32(c.eax * 8 + 0x97A96Cu);  // 00304F79 mov esi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00304F80 shr ecx, 0x0C
    if (c.ecx != c.esi) goto loc_00304FE2;  // 00304F85 jnz 0x00304FE2
    Push(c, c.edi);  // 00304F87 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 00304F88 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_00304FE1;  // 00304F91 jz 0x00304FE1
    c.edx = c.edx + 0x6u;  // 00304F93 add edx, 0x06
    Push(c, c.edx);  // 00304F96 push edx
    CallAt(c, 0x002F5790, 0x00304F9C);  // 00304F97 call 0x002F5790
    c.esi = c.eax;  // 00304F9C mov esi, eax
    c.esp = c.esp + 0x4u;  // 00304F9E add esp, 0x04
    if (c.esi == 0) goto loc_00304FE1;  // 00304FA3 jz 0x00304FE1
    c.eax = R32(c.esi + 0x4u);  // 00304FA5 mov eax, [esi+0x04]
    if (c.eax == 0) goto loc_00304FE1;  // 00304FAA jz 0x00304FE1
    c.eax = c.edi;  // 00304FAC mov eax, edi
    CallAt(c, 0x002C9780, 0x00304FB3);  // 00304FAE call 0x002C9780
    if (c.eax == R32(c.edi + 0x254u)) goto loc_00304FDA;  // 00304FB9 jz 0x00304FDA
    c.eax = R32(c.edi + 0x25Cu);  // 00304FBB mov eax, [edi+0x25C]
    if (c.eax != 0) {  // 00304FC3 jz 0x00304FCA
        c.eax = c.eax + 0x6u;  // 00304FC5 add eax, 0x06
        goto loc_00304FCC;  // 00304FC8 jmp 0x00304FCC
    }
    c.eax = 0u;  // 00304FCA xor eax, eax
loc_00304FCC:
    Push(c, c.eax);  // 00304FCC push eax
    Push(c, 0x831F78u);  // 00304FCD push 0x831F78
    CallAt(c, 0x002A93D0, 0x00304FD7);  // 00304FD2 call 0x002A93D0
    c.esp = c.esp + 0x8u;  // 00304FD7 add esp, 0x08
loc_00304FDA:
    c.eax = c.esi;  // 00304FDA mov eax, esi
    CallAt(c, 0x0025DF60, 0x00304FE1);  // 00304FDC call 0x0025DF60
loc_00304FE1:
    c.edi = Pop(c);  // 00304FE1 pop edi
loc_00304FE2:
    c.esi = Pop(c);  // 00304FE2 pop esi
loc_00304FE3:
    return Ret(c);  // 00304FE3 ret
}

// Ent_SetAnimRate: an anim of an entity's tree by name set (0x2e9230, 0x2e9370) in the model list (the argument's, its client's or the level's)
void Ent_SetAnimRate(X86Context& c) {
    uint32_t ua = 0;
    c.ecx = R32(c.esp + 0x4u);  // 003051C0 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 003051C4 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 003051C6 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00305270;  // 003051D0 jnl 0x00305270
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 003051D6 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 003051DD shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305270;  // 003051E2 jnz 0x00305270
    Push(c, c.edi);  // 003051E8 push edi
    c.edi = R32(c.eax * 8 + 0x97A968u);  // 003051E9 mov edi, [eax*8+0x97A968]
    if (c.edi == 0) goto loc_0030526F;  // 003051F2 jz 0x0030526F
    c.eax = R32(c.esp + 0x18u);  // 003051F4 mov eax, [esp+0x18]
    ua = c.eax;
    Push(c, c.ebp);  // 003051FA push ebp
    if (ua != 0) {  // 003051FB jz 0x00305202
        c.ebp = R32(c.eax + 0x28u);  // 003051FD mov ebp, [eax+0x28]
        goto loc_00305219;  // 00305200 jmp 0x00305219
    }
    c.eax = R32(c.edi + 0x220u);  // 00305202 mov eax, [edi+0x220]
    if (c.eax != 0xFFFFFFFFu) {  // 0030520B jz 0x00305211
        c.ebp = c.eax;  // 0030520D mov ebp, eax
        goto loc_00305219;  // 0030520F jmp 0x00305219
    }
    c.eax = R32(0x95F638u);  // 00305211 mov eax, [0x0095F638]
    c.ebp = R32(c.eax + 0x34u);  // 00305216 mov ebp, [eax+0x34]
loc_00305219:
    Push(c, c.ebx);  // 00305219 push ebx
    c.ebx = R32(c.esp + 0x14u);  // 0030521A mov ebx, [esp+0x14]
    c.ecx = R32(c.ebx);  // 0030521E mov ecx, [ebx]
    if (c.ecx == 0) goto loc_0030526D;  // 00305222 jz 0x0030526D
    Push(c, c.esi);  // 00305224 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00305225 mov esi, [esp+0x1C]
    c.eax = R32(c.esi);  // 00305229 mov eax, [esi]
    if (c.eax == 0) goto loc_0030526C;  // 0030522D jz 0x0030526C
    c.eax = c.eax + 0x6u;  // 0030522F add eax, 0x06
    Push(c, c.eax);  // 00305232 push eax
    c.ecx = c.ecx + 0x6u;  // 00305233 add ecx, 0x06
    Push(c, c.ecx);  // 00305236 push ecx
    Push(c, c.edi);  // 00305237 push edi
    CallAt(c, 0x002E9230, 0x0030523D);  // 00305238 call 0x002E9230
    c.eax = R32(c.esi);  // 0030523D mov eax, [esi]
    c.esp = c.esp + 0xCu;  // 0030523F add esp, 0x0C
    if (c.eax != 0) {  // 00305244 jz 0x0030524B
        c.ecx = c.eax + 0x6u;  // 00305246 lea ecx, [eax+0x06]
        goto loc_0030524D;  // 00305249 jmp 0x0030524D
    }
    c.ecx = 0u;  // 0030524B xor ecx, ecx
loc_0030524D:
    c.eax = R32(c.ebx);  // 0030524D mov eax, [ebx]
    if (c.eax != 0) {  // 00305251 jz 0x00305258
        c.eax = c.eax + 0x6u;  // 00305253 add eax, 0x06
        goto loc_0030525A;  // 00305256 jmp 0x0030525A
    }
    c.eax = 0u;  // 00305258 xor eax, eax
loc_0030525A:
    c.edx = uint32_t(R8(c.esp + 0x20u));  // 0030525A movzx edx, byte ptr [esp+0x20]
    Push(c, c.edx);  // 0030525F push edx
    Push(c, c.ecx);  // 00305260 push ecx
    Push(c, c.eax);  // 00305261 push eax
    c.ecx = c.ebp;  // 00305262 mov ecx, ebp
    CallAt(c, 0x002E9370, 0x00305269);  // 00305264 call 0x002E9370
    c.esp = c.esp + 0xCu;  // 00305269 add esp, 0x0C
loc_0030526C:
    c.esi = Pop(c);  // 0030526C pop esi
loc_0030526D:
    c.ebx = Pop(c);  // 0030526D pop ebx
    c.ebp = Pop(c);  // 0030526E pop ebp
loc_0030526F:
    c.edi = Pop(c);  // 0030526F pop edi
loc_00305270:
    return Ret(c);  // 00305270 ret
}

// Ent_PlaySound: a sound played on an entity (0x2a6990, looping off), its done notify set (0x2be3e0) when asked; -1 for a bad entity or name
void Ent_PlaySound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00305DE0 push edi
    c.edi = R32(c.esp + 0xCu);  // 00305DE1 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00305DE5 mov eax, [edi]
    if (c.eax == 0) goto loc_00305DF5;  // 00305DE9 jz 0x00305DF5
    c.eax = c.eax + 0x6u;  // 00305DEB add eax, 0x06
    if (c.eax == 0) goto loc_00305DF5;  // 00305DEE jz 0x00305DF5
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00305DFA;  // 00305DF3 jnz 0x00305DFA
loc_00305DF5:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305DF5 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305DF8 pop edi
    return Ret(c);  // 00305DF9 ret
loc_00305DFA:
    c.ecx = R32(c.esp + 0x8u);  // 00305DFA mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00305DFE mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305E00 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305E0A push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00305E5B;  // 00305E0B jnl 0x00305E5B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305E0D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305E14 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305E5B;  // 00305E19 jnz 0x00305E5B
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00305E1B mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00305E5B;  // 00305E24 jz 0x00305E5B
    Push(c, c.ebx);  // 00305E26 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00305E27 mov ebx, [esp+0x18]
    if (c.ebx != 0) {  // 00305E2D jz 0x00305E36
        c.eax = c.esi;  // 00305E2F mov eax, esi
        CallAt(c, 0x002BE3E0, 0x00305E36);  // 00305E31 call 0x002BE3E0
    }
    c.eax = R32(c.edi);  // 00305E36 mov eax, [edi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00305E3A pop ebx
    if (ua != 0) {  // 00305E3B jz 0x00305E42
        c.eax = c.eax + 0x6u;  // 00305E3D add eax, 0x06
        goto loc_00305E44;  // 00305E40 jmp 0x00305E44
    }
    c.eax = 0u;  // 00305E42 xor eax, eax
loc_00305E44:
    c.ecx = R32(c.esp + 0x1Cu);  // 00305E44 mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00305E48 push ecx
    Push(c, 0xFFFFFFFFu);  // 00305E49 push 0xFFFFFFFF
    Push(c, 0x1u);  // 00305E4B push 0x01
    Push(c, c.eax);  // 00305E4D push eax
    c.ecx = c.esi;  // 00305E4E mov ecx, esi
    CallAt(c, 0x002A6990, 0x00305E55);  // 00305E50 call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00305E55 add esp, 0x10
    c.esi = Pop(c);  // 00305E58 pop esi
    c.edi = Pop(c);  // 00305E59 pop edi
    return Ret(c);  // 00305E5A ret
loc_00305E5B:
    c.esi = Pop(c);  // 00305E5B pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305E5C or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305E5F pop edi
    return Ret(c);  // 00305E60 ret
}

// Ent_PlayLoopSound: the same with looping on for an entity with sound (+0x3c4)
void Ent_PlayLoopSound(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.edi);  // 00305F00 push edi
    c.edi = R32(c.esp + 0xCu);  // 00305F01 mov edi, [esp+0x0C]
    c.eax = R32(c.edi);  // 00305F05 mov eax, [edi]
    if (c.eax == 0) goto loc_00305F15;  // 00305F09 jz 0x00305F15
    c.eax = c.eax + 0x6u;  // 00305F0B add eax, 0x06
    if (c.eax == 0) goto loc_00305F15;  // 00305F0E jz 0x00305F15
    if (uint32_t(R8(c.eax)) != 0x0u) goto loc_00305F1A;  // 00305F13 jnz 0x00305F1A
loc_00305F15:
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305F15 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305F18 pop edi
    return Ret(c);  // 00305F19 ret
loc_00305F1A:
    c.ecx = R32(c.esp + 0x8u);  // 00305F1A mov ecx, [esp+0x08]
    c.eax = c.ecx;  // 00305F1E mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00305F20 and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    Push(c, c.esi);  // 00305F2A push esi
    if (int32_t(ua) >= int32_t(ub)) goto loc_00305F85;  // 00305F2B jnl 0x00305F85
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00305F2D mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00305F34 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00305F85;  // 00305F39 jnz 0x00305F85
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00305F3B mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_00305F85;  // 00305F44 jz 0x00305F85
    c.eax = R32(c.esi + 0x3C4u);  // 00305F46 mov eax, [esi+0x3C4]
    if (c.eax != 0) goto loc_00305F85;  // 00305F4E jnz 0x00305F85
    Push(c, c.ebx);  // 00305F50 push ebx
    c.ebx = R32(c.esp + 0x18u);  // 00305F51 mov ebx, [esp+0x18]
    if (c.ebx != 0) {  // 00305F57 jz 0x00305F60
        c.eax = c.esi;  // 00305F59 mov eax, esi
        CallAt(c, 0x002BE3E0, 0x00305F60);  // 00305F5B call 0x002BE3E0
    }
    c.eax = R32(c.edi);  // 00305F60 mov eax, [edi]
    ua = c.eax;
    c.ebx = Pop(c);  // 00305F64 pop ebx
    if (ua != 0) {  // 00305F65 jz 0x00305F6C
        c.eax = c.eax + 0x6u;  // 00305F67 add eax, 0x06
        goto loc_00305F6E;  // 00305F6A jmp 0x00305F6E
    }
    c.eax = 0u;  // 00305F6C xor eax, eax
loc_00305F6E:
    c.ecx = R32(c.esp + 0x1Cu);  // 00305F6E mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00305F72 push ecx
    Push(c, 0xFFFFFFFFu);  // 00305F73 push 0xFFFFFFFF
    Push(c, 0x0u);  // 00305F75 push 0x00
    Push(c, c.eax);  // 00305F77 push eax
    c.ecx = c.esi;  // 00305F78 mov ecx, esi
    CallAt(c, 0x002A6990, 0x00305F7F);  // 00305F7A call 0x002A6990
    c.esp = c.esp + 0x10u;  // 00305F7F add esp, 0x10
    c.esi = Pop(c);  // 00305F82 pop esi
    c.edi = Pop(c);  // 00305F83 pop edi
    return Ret(c);  // 00305F84 ret
loc_00305F85:
    c.esi = Pop(c);  // 00305F85 pop esi
    c.eax = c.eax | 0xFFFFFFFFu;  // 00305F86 or eax, 0xFFFFFFFF
    c.edi = Pop(c);  // 00305F89 pop edi
    return Ret(c);  // 00305F8A ret
}

// Ent_BecomeCorpse: an actor entity turned into a corpse: its actor freed (0x26a230), its class set to 0xf and class name to 0x984c04 (hash +0x260), the string hashes updated (0x2fb310) and the death notify sent (0x2b75c0)
void Ent_BecomeCorpse(X86Context& c) {
    c.ecx = R32(c.esp + 0x4u);  // 00307010 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307014 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307016 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_0030708B;  // 00307020 jnl 0x0030708B
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307022 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307029 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_0030708B;  // 0030702E jnz 0x0030708B
    Push(c, c.esi);  // 00307030 push esi
    c.esi = R32(c.eax * 8 + 0x97A968u);  // 00307031 mov esi, [eax*8+0x97A968]
    if (c.esi == 0) goto loc_0030708A;  // 0030703A jz 0x0030708A
    c.eax = R32(c.esi + 0x248u);  // 0030703C mov eax, [esi+0x248]
    if (c.eax == 0) goto loc_0030708A;  // 00307044 jz 0x0030708A
    Push(c, c.edi);  // 00307046 push edi
    CallAt(c, 0x0026A230, 0x0030704C);  // 00307047 call 0x0026A230
    c.edi = c.esi + 0x25Cu;  // 0030704C lea edi, [esi+0x25C]
    Push(c, 0x984C04u);  // 00307052 push 0x984C04
    c.ecx = c.edi;  // 00307057 mov ecx, edi
    W8(c.esi, uint8_t(0xFu));  // 00307059 mov byte ptr [esi], 0x0F
    CallAt(c, 0x0011D600, 0x00307061);  // 0030705C call 0x0011D600
    c.edi = R32(c.edi);  // 00307061 mov edi, [edi]
    if (c.edi != 0) {  // 00307065 jz 0x0030706C
        c.edx = c.edi + 0x6u;  // 00307067 lea edx, [edi+0x06]
        goto loc_0030706E;  // 0030706A jmp 0x0030706E
    }
    c.edx = 0u;  // 0030706C xor edx, edx
loc_0030706E:
    CallAt(c, 0x00292FE0, 0x00307073);  // 0030706E call 0x00292FE0
    W32(c.esi + 0x260u, c.eax);  // 00307073 mov [esi+0x260], eax
    CallAt(c, 0x002FB310, 0x0030707E);  // 00307079 call 0x002FB310
    c.eax = R32(0x97A684u);  // 0030707E mov eax, [0x0097A684]
    Push(c, c.eax);  // 00307083 push eax
    CallAt(c, 0x002B75C0, 0x00307089);  // 00307084 call 0x002B75C0
    c.edi = Pop(c);  // 00307089 pop edi
loc_0030708A:
    c.esi = Pop(c);  // 0030708A pop esi
loc_0030708B:
    return Ret(c);  // 0030708B ret
}

// Ent_AttachTurret: an actor's turret (+0x244) set to another entity (0x210c00) with the user kept at 0x95f704 during the call, its yaw speed (+0x20) set from 0x83eb34
void Ent_AttachTurret(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x4u);  // 00307C10 mov ecx, [esp+0x04]
    c.eax = c.ecx;  // 00307C14 mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307C16 and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307C98;  // 00307C20 jnl 0x00307C98
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 00307C22 mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307C29 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_00307C98;  // 00307C2E jnz 0x00307C98
    c.edx = R32(c.eax * 8 + 0x97A968u);  // 00307C30 mov edx, [eax*8+0x97A968]
    if (c.edx == 0) goto loc_00307C98;  // 00307C39 jz 0x00307C98
    Push(c, c.esi);  // 00307C3B push esi
    c.esi = R32(c.edx + 0x244u);  // 00307C3C mov esi, [edx+0x244]
    if (c.esi == 0) goto loc_00307C97;  // 00307C44 jz 0x00307C97
    c.ecx = R32(c.esp + 0xCu);  // 00307C46 mov ecx, [esp+0x0C]
    c.eax = c.ecx;  // 00307C4A mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 00307C4C and eax, 0xFFF
    if (int32_t(c.eax) >= int32_t(0x540u)) goto loc_00307C97;  // 00307C56 jnl 0x00307C97
    Push(c, c.edi);  // 00307C58 push edi
    c.edi = R32(c.eax * 8 + 0x97A96Cu);  // 00307C59 mov edi, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 00307C60 shr ecx, 0x0C
    ua = c.ecx; ub = c.edi;
    c.edi = Pop(c);  // 00307C65 pop edi
    if (ua != ub) goto loc_00307C97;  // 00307C66 jnz 0x00307C97
    c.eax = R32(c.eax * 8 + 0x97A968u);  // 00307C68 mov eax, [eax*8+0x97A968]
    if (c.eax == 0) goto loc_00307C97;  // 00307C71 jz 0x00307C97
    Push(c, c.eax);  // 00307C73 push eax
    Push(c, c.esi);  // 00307C74 push esi
    W32(0x95F704u, c.edx);  // 00307C75 mov [0x0095F704], edx
    CallAt(c, 0x00210C00, 0x00307C80);  // 00307C7B call 0x00210C00
    LoadSS(c, 0, R32(0x83EB34u));  // 00307C80 movss xmm0, dword ptr [0x0083EB34]
    W32(c.esi + 0x20u, c.xmm[0].u[0]);  // 00307C88 movss [esi+0x20], xmm0
    W32(0x95F704u, 0x0u);  // 00307C8D mov dword ptr [0x0095F704], 0x00
loc_00307C97:
    c.esi = Pop(c);  // 00307C97 pop esi
loc_00307C98:
    return Ret(c);  // 00307C98 ret
}

// AnimTree_ResetJobs: an anim tree's jobs reset: the generation 0x8d9d38 advanced, +0x34 cleared and each job of its context (0x95f638) restarted (0x292c20) until one is busy
void AnimTree_ResetJobs(X86Context& c) {
    Push(c, c.esi);  // 00307FA0 push esi
    c.esi = R32(c.esp + 0x8u);  // 00307FA1 mov esi, [esp+0x08]
    if (c.esi == 0) goto loc_00308008;  // 00307FA7 jz 0x00308008
    c.eax = R32(0x8D9D38u);  // 00307FA9 mov eax, [0x008D9D38]
    c.xmm[0] = X86Xmm{};  // 00307FAE xorps xmm0, xmm0
    c.ecx = R32(c.esi + 0x28u);  // 00307FB1 mov ecx, [esi+0x28]
    c.eax = c.eax + 1u;  // 00307FB4 inc eax
    Push(c, c.edi);  // 00307FB5 push edi
    W32(0x8D9D38u, c.eax);  // 00307FB6 mov [0x008D9D38], eax
    c.eax = R32(0x95F638u);  // 00307FBB mov eax, [0x0095F638]
    W32(c.esi + 0x34u, c.xmm[0].u[0]);  // 00307FC0 movss [esi+0x34], xmm0
    c.edi = 0u;  // 00307FC5 xor edi, edi
loc_00307FC7:
    if (c.ecx == 0xFFFFFFFFu) goto loc_00307FE3;  // 00307FCA jz 0x00307FE3
    c.ecx = R32(c.eax + c.ecx * 4 + 0x38u);  // 00307FCC mov ecx, [eax+ecx*4+0x38]
    if (c.ecx == 0) goto loc_00307FE3;  // 00307FD2 jz 0x00307FE3
    c.edx = R32(c.ecx + 0xDCu);  // 00307FD4 mov edx, [ecx+0xDC]
    SetLow8(c.ecx, (c.edx == 0) ? 1u : 0u);  // 00307FDC setz cl
    if ((c.ecx & 0xFF) != 0) goto loc_00308007;  // 00307FE1 jnz 0x00308007
loc_00307FE3:
    CallAt(c, 0x00292C20, 0x00307FE8);  // 00307FE3 call 0x00292C20
    c.eax = R32(0x95F638u);  // 00307FE8 mov eax, [0x0095F638]
    c.ecx = R32(c.esi + 0x28u);  // 00307FED mov ecx, [esi+0x28]
    if (R32(c.eax + 0x20u) == c.ecx) {  // 00307FF3 jnz 0x00307FFC
        c.edx = R32(c.eax + 0x10u);  // 00307FF5 mov edx, [eax+0x10]
        if (c.edx == 0) goto loc_00307FC7;  // 00307FFA jz 0x00307FC7
    }
    c.edx = c.edi;  // 00307FFC mov edx, edi
    c.edi = c.edi + 1u;  // 00307FFE inc edi
    if (int32_t(c.edx) <= int32_t(0x2710u)) goto loc_00307FC7;  // 00308005 jle 0x00307FC7
loc_00308007:
    c.edi = Pop(c);  // 00308007 pop edi
loc_00308008:
    c.esi = Pop(c);  // 00308008 pop esi
    return Ret(c);  // 00308009 ret
}

}  // namespace
}  // namespace decomp

using namespace decomp;

DECOMP_FUNC(002F4400) { SV_Frame(ctx); }
DECOMP_FUNC(002F6450) { AnimJob_IsDone(ctx); }
DECOMP_FUNC(002F67A0) { SmallHeap_Create(ctx); }
DECOMP_FUNC(002F69D0) { Ent_SetLookTarget(ctx); }
DECOMP_FUNC(002F73C0) { Ent_GetWeaponAmmo(ctx); }
DECOMP_FUNC(002F74A0) { Ent_SetWeaponAmmo(ctx); }
DECOMP_FUNC(002F75E0) { Ent_GetWeaponAmmoAny(ctx); }
DECOMP_FUNC(002F78A0) { Ent_GetWeaponName(ctx); }
DECOMP_FUNC(002F8160) { Ent_GetWeaponTotalAmmo(ctx); }
DECOMP_FUNC(002F82A0) { Ent_ClearWeapons(ctx); }
DECOMP_FUNC(002F8E00) { Ent_HasAnyWeaponSlot(ctx); }
DECOMP_FUNC(002F8E70) { Ent_PopActorState(ctx); }
DECOMP_FUNC(002FA2C0) { Ent_SetActorAlertMode(ctx); }
DECOMP_FUNC(002FA580) { Ent_SetActorFlags(ctx); }
DECOMP_FUNC(002FC2A0) { ScrWaitList_Clear(ctx); }
DECOMP_FUNC(002FC920) { G_CheckGameModeChange(ctx); }
DECOMP_FUNC(002FD100) { Ent_SetActorStateName(ctx); }
DECOMP_FUNC(002FD9B0) { Scr_GetTeamEntities(ctx); }
DECOMP_FUNC(002FE250) { G_SetObjectiveStrings(ctx); }
DECOMP_FUNC(002FEAF0) { Scr_PlaySoundAlias(ctx); }
DECOMP_FUNC(002FF3E0) { G_InitScriptHeaps(ctx); }
DECOMP_FUNC(002FF8D0) { Cvar_SetQuoted(ctx); }
DECOMP_FUNC(002FFC00) { Ent_SelectWeapon(ctx); }
DECOMP_FUNC(00301AF0) { Ent_PlayVehicleSound(ctx); }
DECOMP_FUNC(00301EE0) { Ent_SetHeadModel(ctx); }
DECOMP_FUNC(00302360) { Scr_RegisterEntityMethods(ctx); }
DECOMP_FUNC(00302D60) { Ent_RotateTo(ctx); }
DECOMP_FUNC(00302E60) { Ent_FadeOver(ctx); }
DECOMP_FUNC(00302FB0) { Ent_RotateAxis(ctx); }
DECOMP_FUNC(00303330) { Ent_LinkTo(ctx); }
DECOMP_FUNC(003034E0) { Ent_LinkToTag(ctx); }
DECOMP_FUNC(00304570) { Ent_SetModel(ctx); }
DECOMP_FUNC(00304F50) { Ent_UseAnimTree(ctx); }
DECOMP_FUNC(003051C0) { Ent_SetAnimRate(ctx); }
DECOMP_FUNC(00305DE0) { Ent_PlaySound(ctx); }
DECOMP_FUNC(00305F00) { Ent_PlayLoopSound(ctx); }
DECOMP_FUNC(00307010) { Ent_BecomeCorpse(ctx); }
DECOMP_FUNC(00307C10) { Ent_AttachTurret(ctx); }
DECOMP_FUNC(00307FA0) { AnimTree_ResetJobs(ctx); }
