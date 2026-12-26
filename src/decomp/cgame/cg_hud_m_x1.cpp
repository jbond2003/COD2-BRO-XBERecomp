// cgame/cg_hud: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// HudCompHealth_HudDeletingDtor_11FD0 (00011FD0): HudCompHealth; as HUD_DELETING_DTOR(00011FD0, 0x008290A8, 0x14) was
void HudCompHealth_HudDeletingDtor_11FD0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00011FD0 push esi
    c.esi = c.ecx;  // 00011FD1 mov esi, ecx
    c.ecx = R32(c.esi + 0x14u);  // 00011FD3 mov ecx, [esi+0x14]
    ua = c.ecx;
    W32(c.esi, 0x8290A8u);  // 00011FD8 mov dword ptr [esi], 0x8290A8
    if (ua != 0) {  // 00011FDE jz 0x00011FE6
        c.eax = R32(c.ecx);  // 00011FE0 mov eax, [ecx]
        Push(c, 0x1u);  // 00011FE2 push 0x01
        CallAt(c, R32(c.eax), 0x00011FE6);  // 00011FE4 call [eax]
    }
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8286FCu);  // 00011FEB mov dword ptr [esi], 0x8286FC
    if ((ua & ub) != 0) {  // 00011FF1 jz 0x00011FFC
        Push(c, c.esi);  // 00011FF3 push esi
        CallAt(c, 0x000428D0, 0x00011FF9);  // 00011FF4 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00011FF9 add esp, 0x04
    }
    c.eax = c.esi;  // 00011FFC mov eax, esi
    c.esi = Pop(c);  // 00011FFE pop esi
    return Ret(c, 0x4);  // 00011FFF ret 0x04
}

// HudCompAmmo_HudDeletingDtor_12010 (00012010): HudCompAmmo; as HUD_DELETING_DTOR(00012010, 0x00828DDC, 0x0C, 0x10) was
void HudCompAmmo_HudDeletingDtor_12010(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00012010 push esi
    c.esi = c.ecx;  // 00012011 mov esi, ecx
    c.ecx = R32(c.esi + 0xCu);  // 00012013 mov ecx, [esi+0x0C]
    ua = c.ecx;
    W32(c.esi, 0x828DDCu);  // 00012018 mov dword ptr [esi], 0x828DDC
    if (ua != 0) {  // 0001201E jz 0x00012026
        c.eax = R32(c.ecx);  // 00012020 mov eax, [ecx]
        Push(c, 0x1u);  // 00012022 push 0x01
        CallAt(c, R32(c.eax), 0x00012026);  // 00012024 call [eax]
    }
    c.ecx = R32(c.esi + 0x10u);  // 00012026 mov ecx, [esi+0x10]
    if (c.ecx != 0) {  // 0001202B jz 0x00012033
        c.edx = R32(c.ecx);  // 0001202D mov edx, [ecx]
        Push(c, 0x1u);  // 0001202F push 0x01
        CallAt(c, R32(c.edx), 0x00012033);  // 00012031 call [edx]
    }
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8286FCu);  // 00012038 mov dword ptr [esi], 0x8286FC
    if ((ua & ub) != 0) {  // 0001203E jz 0x00012049
        Push(c, c.esi);  // 00012040 push esi
        CallAt(c, 0x000428D0, 0x00012046);  // 00012041 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012046 add esp, 0x04
    }
    c.eax = c.esi;  // 00012049 mov eax, esi
    c.esi = Pop(c);  // 0001204B pop esi
    return Ret(c, 0x4);  // 0001204C ret 0x04
}

// HudCompGrenades_HudDeletingDtor_12050 (00012050): HudCompGrenades; as HUD_DELETING_DTOR(00012050, 0x008287E4, 0x10, 0x08, 0x0C) was
void HudCompGrenades_HudDeletingDtor_12050(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00012050 push esi
    c.esi = c.ecx;  // 00012051 mov esi, ecx
    c.ecx = R32(c.esi + 0x10u);  // 00012053 mov ecx, [esi+0x10]
    ua = c.ecx;
    W32(c.esi, 0x8287E4u);  // 00012058 mov dword ptr [esi], 0x8287E4
    if (ua != 0) {  // 0001205E jz 0x00012066
        c.eax = R32(c.ecx);  // 00012060 mov eax, [ecx]
        Push(c, 0x1u);  // 00012062 push 0x01
        CallAt(c, R32(c.eax), 0x00012066);  // 00012064 call [eax]
    }
    c.ecx = R32(c.esi + 0x8u);  // 00012066 mov ecx, [esi+0x08]
    if (c.ecx != 0) {  // 0001206B jz 0x00012073
        c.edx = R32(c.ecx);  // 0001206D mov edx, [ecx]
        Push(c, 0x1u);  // 0001206F push 0x01
        CallAt(c, R32(c.edx), 0x00012073);  // 00012071 call [edx]
    }
    c.ecx = R32(c.esi + 0xCu);  // 00012073 mov ecx, [esi+0x0C]
    if (c.ecx != 0) {  // 00012078 jz 0x00012080
        c.eax = R32(c.ecx);  // 0001207A mov eax, [ecx]
        Push(c, 0x1u);  // 0001207C push 0x01
        CallAt(c, R32(c.eax), 0x00012080);  // 0001207E call [eax]
    }
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8286FCu);  // 00012085 mov dword ptr [esi], 0x8286FC
    if ((ua & ub) != 0) {  // 0001208B jz 0x00012096
        Push(c, c.esi);  // 0001208D push esi
        CallAt(c, 0x000428D0, 0x00012093);  // 0001208E call 0x000428D0
        c.esp = c.esp + 0x4u;  // 00012093 add esp, 0x04
    }
    c.eax = c.esi;  // 00012096 mov eax, esi
    c.esi = Pop(c);  // 00012098 pop esi
    return Ret(c, 0x4);  // 00012099 ret 0x04
}

// HudCompWeaponName_HudDeletingDtor_120A0 (000120A0): HudCompWeaponName; as HUD_DELETING_DTOR(000120A0, 0x00829D28, 0x08, 0x0C) was
void HudCompWeaponName_HudDeletingDtor_120A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000120A0 push esi
    c.esi = c.ecx;  // 000120A1 mov esi, ecx
    c.ecx = R32(c.esi + 0x8u);  // 000120A3 mov ecx, [esi+0x08]
    ua = c.ecx;
    W32(c.esi, 0x829D28u);  // 000120A8 mov dword ptr [esi], 0x829D28
    if (ua != 0) {  // 000120AE jz 0x000120B6
        c.eax = R32(c.ecx);  // 000120B0 mov eax, [ecx]
        Push(c, 0x1u);  // 000120B2 push 0x01
        CallAt(c, R32(c.eax), 0x000120B6);  // 000120B4 call [eax]
    }
    c.ecx = R32(c.esi + 0xCu);  // 000120B6 mov ecx, [esi+0x0C]
    if (c.ecx != 0) {  // 000120BB jz 0x000120C3
        c.edx = R32(c.ecx);  // 000120BD mov edx, [ecx]
        Push(c, 0x1u);  // 000120BF push 0x01
        CallAt(c, R32(c.edx), 0x000120C3);  // 000120C1 call [edx]
    }
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8286FCu);  // 000120C8 mov dword ptr [esi], 0x8286FC
    if ((ua & ub) != 0) {  // 000120CE jz 0x000120D9
        Push(c, c.esi);  // 000120D0 push esi
        CallAt(c, 0x000428D0, 0x000120D6);  // 000120D1 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 000120D6 add esp, 0x04
    }
    c.eax = c.esi;  // 000120D9 mov eax, esi
    c.esi = Pop(c);  // 000120DB pop esi
    return Ret(c, 0x4);  // 000120DC ret 0x04
}

// HudCompHint_HudDeletingDtor_120E0 (000120E0): HudCompHint; as HUD_DELETING_DTOR(000120E0, 0x00829D0C, 0x218) was
void HudCompHint_HudDeletingDtor_120E0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 000120E0 push esi
    c.esi = c.ecx;  // 000120E1 mov esi, ecx
    c.ecx = R32(c.esi + 0x218u);  // 000120E3 mov ecx, [esi+0x218]
    ua = c.ecx;
    W32(c.esi, 0x829D0Cu);  // 000120EB mov dword ptr [esi], 0x829D0C
    if (ua != 0) {  // 000120F1 jz 0x000120F9
        c.eax = R32(c.ecx);  // 000120F3 mov eax, [ecx]
        Push(c, 0x1u);  // 000120F5 push 0x01
        CallAt(c, R32(c.eax), 0x000120F9);  // 000120F7 call [eax]
    }
    ua = uint32_t(R8(c.esp + 0x8u)); ub = 0x1u;
    W32(c.esi, 0x8286FCu);  // 000120FE mov dword ptr [esi], 0x8286FC
    if ((ua & ub) != 0) {  // 00012104 jz 0x0001210F
        Push(c, c.esi);  // 00012106 push esi
        CallAt(c, 0x000428D0, 0x0001210C);  // 00012107 call 0x000428D0
        c.esp = c.esp + 0x4u;  // 0001210C add esp, 0x04
    }
    c.eax = c.esi;  // 0001210F mov eax, esi
    c.esi = Pop(c);  // 00012111 pop esi
    return Ret(c, 0x4);  // 00012112 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00011FD0) { decomp::exact::HudCompHealth_HudDeletingDtor_11FD0(ctx); }
DECOMP_FUNC(00012010) { decomp::exact::HudCompAmmo_HudDeletingDtor_12010(ctx); }
DECOMP_FUNC(00012050) { decomp::exact::HudCompGrenades_HudDeletingDtor_12050(ctx); }
DECOMP_FUNC(000120A0) { decomp::exact::HudCompWeaponName_HudDeletingDtor_120A0(ctx); }
DECOMP_FUNC(000120E0) { decomp::exact::HudCompHint_HudDeletingDtor_120E0(ctx); }
