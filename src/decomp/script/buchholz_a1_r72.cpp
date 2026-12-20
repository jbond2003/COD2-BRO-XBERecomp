// script / BUCHHOLZ mission section, agent 1 round 72: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_SetCharacterModels_Wait_7606F0 (007606F0): a piece of BroLvl_buchholz_SetCharacterModels (+0x1B0); calls Scr_Wait; the script interface's 0x9223A0
void BroLvl_buchholz_SetCharacterModels_Wait_7606F0(X86Context& c) {
    Push(c, 0x3F000000u);  // 007606F0 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x007606FA);  // 007606F5 call 0x0011E4F0
    c.eax = R32(c.esp + 0x8u);  // 007606FA mov eax, [esp+0x08]
    Push(c, 0x0u);  // 007606FE push 0x00
    Push(c, 0x0u);  // 00760700 push 0x00
    Push(c, 0x0u);  // 00760702 push 0x00
    Push(c, c.eax);  // 00760704 push eax
    CallAt(c, R32(0x9223A0u), 0x0076070B);  // 00760705 call [0x009223A0]
    c.esp = c.esp + 0x14u;  // 0076070B add esp, 0x14
    return Ret(c);  // 0076070E ret
}

// BroLvl_buchholz_Wait_761310 (00761310): a piece of FUN_007612d0 (+0x40); calls Scr_Wait; the script interface's 0x9221A4
void BroLvl_buchholz_Wait_761310(X86Context& c) {
    Push(c, 0x40A00000u);  // 00761310 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0076131A);  // 00761315 call 0x0011E4F0
    c.eax = R32(0x922078u);  // 0076131A mov eax, [0x00922078]
    c.ecx = R32(c.eax + 0x878u);  // 0076131F mov ecx, [eax+0x878]
    Push(c, 0x80FD56D5u);  // 00761325 push 0x80FD56D5
    Push(c, c.ecx);  // 0076132A push ecx
    CallAt(c, R32(0x9221A4u), 0x00761331);  // 0076132B call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00761331 add esp, 0x0C
    return Ret(c);  // 00761334 ret
}

// BroLvl_buchholz_Wait_761E40 (00761E40): a piece of FUN_00761dd0 (+0x70); calls Scr_Wait; the script interface's 0x922188, 0x9221A4
void BroLvl_buchholz_Wait_761E40(X86Context& c) {
    Push(c, c.esi);  // 00761E40 push esi
    c.esi = R32(c.esp + 0x8u);  // 00761E41 mov esi, [esp+0x08]
    Push(c, 0xE2A210CFu);  // 00761E45 push 0xE2A210CF
    Push(c, c.esi);  // 00761E4A push esi
    CallAt(c, R32(0x922188u), 0x00761E51);  // 00761E4B call [0x00922188]
    c.eax = R32(c.esp + 0x14u);  // 00761E51 mov eax, [esp+0x14]
    Push(c, c.eax);  // 00761E55 push eax
    CallAt(c, 0x0011E4F0, 0x00761E5B);  // 00761E56 call 0x0011E4F0
    Push(c, 0xE2A210CFu);  // 00761E5B push 0xE2A210CF
    Push(c, c.esi);  // 00761E60 push esi
    CallAt(c, R32(0x9221A4u), 0x00761E67);  // 00761E61 call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 00761E67 add esp, 0x14
    c.esi = Pop(c);  // 00761E6A pop esi
    return Ret(c);  // 00761E6B ret
}

// BroLvl_buchholz_WaitLoop_762D5E (00762D5E): a piece of FUN_00762b10 (+0x24E); calls Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_762D5E(X86Context& c) {
    c.edi = c.edi;  // 00762D5E mov edi, edi
loc_00762D60:
    Push(c, 0x0u);  // 00762D60 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762D67);  // 00762D62 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762D67 add esp, 0x04
    goto loc_00762D60;  // 00762D6A jmp 0x00762D60
}

// BroLvl_buchholz_WaitLoop_762F6C (00762F6C): a piece of FUN_00762e20 (+0x14C); calls Scr_Wait; a loop; no return of its own (runs on or jumps on)
void BroLvl_buchholz_WaitLoop_762F6C(X86Context& c) {
    c.esp = c.esp;  // 00762F6C lea esp, [esp]
loc_00762F70:
    Push(c, 0x0u);  // 00762F70 push 0x00
    CallAt(c, 0x0011E4F0, 0x00762F77);  // 00762F72 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00762F77 add esp, 0x04
    goto loc_00762F70;  // 00762F7A jmp 0x00762F70
}

// BroLvl_buchholz_RunOn_765250 (00765250): a piece of FUN_007650d0 (+0x180); calls FUN_00762050
void BroLvl_buchholz_RunOn_765250(X86Context& c) {
    Push(c, c.ecx);  // 00765250 push ecx
    c.eax = c.esp;  // 00765251 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00765253 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0xCu);  // 00765256 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0076525A push eax
    Push(c, c.ecx);  // 0076525B push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0076525C mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00765260 mov eax, esp
    W32(c.eax, c.ecx);  // 00765262 mov [eax], ecx
    CallAt(c, 0x00762050, 0x00765269);  // 00765264 call 0x00762050
    c.esp = c.esp + 0xCu;  // 00765269 add esp, 0x0C
    return Ret(c);  // 0076526C ret
}

// BroLvl_buchholz_RunOn_765290 (00765290): a piece of FUN_007650d0 (+0x1C0); calls FUN_00762050
void BroLvl_buchholz_RunOn_765290(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 00765290 mov eax, [0x00922EBC]
    Push(c, c.ecx);  // 00765295 push ecx
    c.ecx = c.esp;  // 00765296 mov ecx, esp
    Push(c, c.eax);  // 00765298 push eax
    Push(c, c.ecx);  // 00765299 push ecx
    W8(c.ecx, uint8_t(0x1u));  // 0076529A mov byte ptr [ecx], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 0076529D mov ecx, [esp+0x10]
    c.eax = c.esp;  // 007652A1 mov eax, esp
    W32(c.eax, c.ecx);  // 007652A3 mov [eax], ecx
    CallAt(c, 0x00762050, 0x007652AA);  // 007652A5 call 0x00762050
    c.esp = c.esp + 0xCu;  // 007652AA add esp, 0x0C
    return Ret(c);  // 007652AD ret
}

// BroLvl_buchholz_RunOn_7654E0 (007654E0): calls FUN_00765470
void BroLvl_buchholz_RunOn_7654E0(X86Context& c) {
    c.eax = R32(0x922EA4u);  // 007654E0 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x4u);  // 007654E5 mov edx, [esp+0x04]
    Push(c, c.eax);  // 007654E9 push eax
    Push(c, c.ecx);  // 007654EA push ecx
    c.ecx = R32(c.esp + 0x10u);  // 007654EB mov ecx, [esp+0x10]
    c.eax = c.esp;  // 007654EF mov eax, esp
    W32(c.eax, c.ecx);  // 007654F1 mov [eax], ecx
    Push(c, c.ecx);  // 007654F3 push ecx
    c.eax = c.esp;  // 007654F4 mov eax, esp
    W32(c.eax, c.edx);  // 007654F6 mov [eax], edx
    CallAt(c, 0x00765470, 0x007654FD);  // 007654F8 call 0x00765470
    c.esp = c.esp + 0xCu;  // 007654FD add esp, 0x0C
    return Ret(c);  // 00765500 ret
}

// BroLvl_buchholz_RunOn_766FA0 (00766FA0): a piece of FUN_00766d20 (+0x280); calls FUN_00764030; no return of its own (runs on or jumps on)
void BroLvl_buchholz_RunOn_766FA0(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 00766FA0 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 00766FA5 push eax
    Push(c, c.ecx);  // 00766FA6 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00766FA7 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00766FAB mov eax, esp
    W32(c.eax, c.ecx);  // 00766FAD mov [eax], ecx
    CallAt(c, 0x00764030, 0x00766FB4);  // 00766FAF call 0x00764030
    x86_trap(c, 0x766FB4, "int3");  // 00766FB4 int3
}

// BroLvl_buchholz_RunOn_773000 (00773000): a piece of FUN_007723d0 (+0xC30); calls sub_0076F940
void BroLvl_buchholz_RunOn_773000(X86Context& c) {
    Push(c, c.ecx);  // 00773000 push ecx
    c.eax = c.esp;  // 00773001 mov eax, esp
    Push(c, c.ecx);  // 00773003 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00773004 mov ecx, [esp+0x0C]
    W32(c.eax, 0x0u);  // 00773008 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0077300E mov eax, esp
    W32(c.eax, c.ecx);  // 00773010 mov [eax], ecx
    CallAt(c, 0x0076F940, 0x00773017);  // 00773012 call 0x0076F940
    c.esp = c.esp + 0x8u;  // 00773017 add esp, 0x08
    return Ret(c);  // 0077301A ret
}

// BroLvl_buchholz_RunOn_773020 (00773020): a piece of FUN_007723d0 (+0xC50); calls sub_0076FC90
void BroLvl_buchholz_RunOn_773020(X86Context& c) {
    c.eax = 0u;  // 00773020 xor eax, eax
    Push(c, c.eax);  // 00773022 push eax
    Push(c, c.ecx);  // 00773023 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00773024 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00773028 mov eax, esp
    W32(c.eax, c.ecx);  // 0077302A mov [eax], ecx
    CallAt(c, 0x0076FC90, 0x00773031);  // 0077302C call 0x0076FC90
    c.esp = c.esp + 0x8u;  // 00773031 add esp, 0x08
    return Ret(c);  // 00773034 ret
}

// BroLvl_buchholz_PlayerTriggerBarn3_RunOn_7851D0 (007851D0): a piece of Bro_buchholz_event2__PlayerTriggerBarn3 (+0x80); calls FUN_00784a60; no return of its own (runs on or jumps on)
void BroLvl_buchholz_PlayerTriggerBarn3_RunOn_7851D0(X86Context& c) {
    c.eax = R32(0x922078u);  // 007851D0 mov eax, [0x00922078]
    W8(c.eax + 0x908u, uint8_t(0x0u));  // 007851D5 mov byte ptr [eax+0x908], 0x00
    return Jump(c, 0x00784A60);  // 007851DC jmp 0x00784A60
}

// BroLvl_liberator_WaitExactLoop_7649D0_BUCHHOLZ (007649D0): a piece of FUN_00566c80 (+0x480); calls Scr_WaitExact; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_liberator_WaitExactLoop_567100, 0x00567100, of LIBEATOR)
void BroLvl_liberator_WaitExactLoop_7649D0_BUCHHOLZ(X86Context& c) {
loc_007649D0:
    Push(c, 0x42200000u);  // 007649D0 push 0x42200000
    CallAt(c, 0x0011E4F0, 0x007649DA);  // 007649D5 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007649DA add esp, 0x04
    return Jump(c, 0x007629F0);  // 007649DD jmp 0x007629F0
}

// BroLvl_buchholz_RunOn_765270 (00765270): a piece of FUN_007650d0 (+0x180); calls FUN_00762140 (the same code as BroLvl_buchholz_RunOn_765250, 0x00765250, of BUCHHOLZ)
void BroLvl_buchholz_RunOn_765270(X86Context& c) {
    Push(c, c.ecx);  // 00765270 push ecx
    c.eax = c.esp;  // 00765271 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00765273 mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0xCu);  // 00765276 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0076527A push eax
    Push(c, c.ecx);  // 0076527B push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0076527C mov ecx, [esp+0x10]
    c.eax = c.esp;  // 00765280 mov eax, esp
    W32(c.eax, c.ecx);  // 00765282 mov [eax], ecx
    CallAt(c, 0x00762140, 0x00765289);  // 00765284 call 0x00762140
    c.esp = c.esp + 0xCu;  // 00765289 add esp, 0x0C
    return Ret(c);  // 0076528C ret
}

// BroLvl_buchholz_RunOn_7652B0 (007652B0): a piece of FUN_007650d0 (+0x1C0); calls FUN_00762140 (the same code as BroLvl_buchholz_RunOn_765290, 0x00765290, of BUCHHOLZ)
void BroLvl_buchholz_RunOn_7652B0(X86Context& c) {
    c.eax = R32(0x922EBCu);  // 007652B0 mov eax, [0x00922EBC]
    Push(c, c.ecx);  // 007652B5 push ecx
    c.ecx = c.esp;  // 007652B6 mov ecx, esp
    Push(c, c.eax);  // 007652B8 push eax
    Push(c, c.ecx);  // 007652B9 push ecx
    W8(c.ecx, uint8_t(0x1u));  // 007652BA mov byte ptr [ecx], 0x01
    c.ecx = R32(c.esp + 0x10u);  // 007652BD mov ecx, [esp+0x10]
    c.eax = c.esp;  // 007652C1 mov eax, esp
    W32(c.eax, c.ecx);  // 007652C3 mov [eax], ecx
    CallAt(c, 0x00762140, 0x007652CA);  // 007652C5 call 0x00762140
    c.esp = c.esp + 0xCu;  // 007652CA add esp, 0x0C
    return Ret(c);  // 007652CD ret
}

// BroLvl_liberator_BomberDamageZones_RunOn_787AC0_BUCHHOLZ (00787AC0): a piece of BroLvl_liberator_BomberDamageZones (+0x2000); calls BroLvl_liberator_PlayDialogArray (the same code as BroLvl_liberator_BomberDamageZones_RunOn_597C00, 0x00597C00, of LIBEATOR)
void BroLvl_liberator_BomberDamageZones_RunOn_787AC0_BUCHHOLZ(X86Context& c) {
    c.edx = R32(c.esp + 0x4u);  // 00787AC0 mov edx, [esp+0x04]
    Push(c, c.ecx);  // 00787AC4 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 00787AC5 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 00787AC9 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 00787ACB mov byte ptr [eax], 0x01
    c.eax = R32(c.esp + 0x10u);  // 00787ACE mov eax, [esp+0x10]
    Push(c, c.eax);  // 00787AD2 push eax
    Push(c, c.ecx);  // 00787AD3 push ecx
    Push(c, c.ecx);  // 00787AD4 push ecx
    c.eax = c.esp;  // 00787AD5 mov eax, esp
    W32(c.eax, c.edx);  // 00787AD7 mov [eax], edx
    CallAt(c, 0x00785C20, 0x00787ADE);  // 00787AD9 call 0x00785C20
    c.esp = c.esp + 0x10u;  // 00787ADE add esp, 0x10
    return Ret(c);  // 00787AE1 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007606F0) { decomp::BroLvl_buchholz_SetCharacterModels_Wait_7606F0(ctx); }
DECOMP_FUNC(00761310) { decomp::BroLvl_buchholz_Wait_761310(ctx); }
DECOMP_FUNC(00761E40) { decomp::BroLvl_buchholz_Wait_761E40(ctx); }
DECOMP_FUNC(00762D5E) { decomp::BroLvl_buchholz_WaitLoop_762D5E(ctx); }
DECOMP_FUNC(00762F6C) { decomp::BroLvl_buchholz_WaitLoop_762F6C(ctx); }
DECOMP_FUNC(00765250) { decomp::BroLvl_buchholz_RunOn_765250(ctx); }
DECOMP_FUNC(00765290) { decomp::BroLvl_buchholz_RunOn_765290(ctx); }
DECOMP_FUNC(007654E0) { decomp::BroLvl_buchholz_RunOn_7654E0(ctx); }
DECOMP_FUNC(00766FA0) { decomp::BroLvl_buchholz_RunOn_766FA0(ctx); }
DECOMP_FUNC(00773000) { decomp::BroLvl_buchholz_RunOn_773000(ctx); }
DECOMP_FUNC(00773020) { decomp::BroLvl_buchholz_RunOn_773020(ctx); }
DECOMP_FUNC(007851D0) { decomp::BroLvl_buchholz_PlayerTriggerBarn3_RunOn_7851D0(ctx); }
DECOMP_FUNC(007649D0) { decomp::BroLvl_liberator_WaitExactLoop_7649D0_BUCHHOLZ(ctx); }
DECOMP_FUNC(00765270) { decomp::BroLvl_buchholz_RunOn_765270(ctx); }
DECOMP_FUNC(007652B0) { decomp::BroLvl_buchholz_RunOn_7652B0(ctx); }
DECOMP_FUNC(00787AC0) { decomp::BroLvl_liberator_BomberDamageZones_RunOn_787AC0_BUCHHOLZ(ctx); }
