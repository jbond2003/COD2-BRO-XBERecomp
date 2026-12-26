// script / PROLOGUE mission section, agent 2 round 35: prologue level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_prologue_SpawnVehicleDrone (0041A2F0): calls BroLvl_prologue_SpawnVehicleDrone; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041A2F0 push 0xFFFFFFFF
    Push(c, 0x33B030u);  // 0041A2F2 push 0x33B030
    c.eax = R32(c.fs_base);  // 0041A2F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041A2FD push eax
    W32(c.fs_base, c.esp);  // 0041A2FE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0041A305 push ecx
    Push(c, c.esi);  // 0041A306 push esi
    c.eax = R32(c.esp + 0x2Cu);  // 0041A307 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x28u);  // 0041A30B mov ecx, [esp+0x28]
    c.edx = R32(0x922EA4u);  // 0041A30F mov edx, [0x00922EA4]
    Push(c, c.eax);  // 0041A315 push eax
    Push(c, c.ecx);  // 0041A316 push ecx
    Push(c, c.edx);  // 0041A317 push edx
    Push(c, c.ecx);  // 0041A318 push ecx
    c.ecx = c.esp;  // 0041A319 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 0041A31B mov [esp+0x38], esp
    Push(c, 0x922E90u);  // 0041A31F push 0x922E90
    W32(c.esp + 0x24u, 0x0u);  // 0041A324 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0041A331);  // 0041A32C call 0x0011D5E0
    c.eax = R32(0x922EBCu);  // 0041A331 mov eax, [0x00922EBC]
    c.ecx = R32(0x922EA4u);  // 0041A336 mov ecx, [0x00922EA4]
    Push(c, c.eax);  // 0041A33C push eax
    Push(c, c.ecx);  // 0041A33D push ecx
    Push(c, c.ecx);  // 0041A33E push ecx
    c.edx = c.esp + 0x40u;  // 0041A33F lea edx, [esp+0x40]
    c.ecx = c.esp;  // 0041A343 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0041A345 mov [esp+0x20], esp
    Push(c, c.edx);  // 0041A349 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0041A34A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x0041A354);  // 0041A34F call 0x0011D5E0
    c.eax = R32(c.esp + 0x3Cu);  // 0041A354 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 0041A358 push eax
    Push(c, c.ecx);  // 0041A359 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 0041A35A mov ecx, [esp+0x40]
    c.eax = c.esp;  // 0041A35E mov eax, esp
    c.edx = c.esp + 0x50u;  // 0041A360 lea edx, [esp+0x50]
    W32(c.esp + 0x4Cu, c.esp);  // 0041A364 mov [esp+0x4C], esp
    Push(c, c.edx);  // 0041A368 push edx
    W32(c.eax, c.ecx);  // 0041A369 mov [eax], ecx
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0041A36B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0044E120, 0x0041A375);  // 0041A370 call 0x0044E120
    c.eax = R32(c.esp + 0x54u);  // 0041A375 mov eax, [esp+0x54]
    c.esi = R32(c.esp + 0x40u);  // 0041A379 mov esi, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 0041A37D add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 0041A380 lea ecx, [esp+0x24]
    W32(c.esi, c.eax);  // 0041A384 mov [esi], eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0041A386 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041A393);  // 0041A38E call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0041A393 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0041A397 mov eax, esi
    W32(c.fs_base, c.ecx);  // 0041A399 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041A3A0 pop esi
    c.esp = c.esp + 0x10u;  // 0041A3A1 add esp, 0x10
    return Ret(c);  // 0041A3A4 ret
}

// BroLvl_prologue_Spawn_Mission_Call15C390Then16FA40_script_origin (0041EE80): calls the script interface's GScr_Spawn ("script_origin"), Mission_Call15C390Then16FA40, Scr_WaitTill, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_Spawn_Mission_Call15C390Then16FA40_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041EE80 push 0xFFFFFFFF
    Push(c, 0x33B458u);  // 0041EE82 push 0x33B458
    c.eax = R32(c.fs_base);  // 0041EE87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041EE8D push eax
    W32(c.fs_base, c.esp);  // 0041EE8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0041EE95 push ecx
    Push(c, c.esi);  // 0041EE96 push esi
    Push(c, 0x83AB88u);  // 0041EE97 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0041EE9C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041EEA5);  // 0041EEA0 call 0x0011EB50
    Push(c, 0x0u);  // 0041EEA5 push 0x00
    c.eax = c.esp + 0x20u;  // 0041EEA7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0041EEAB push eax
    c.ecx = c.esp + 0xCu;  // 0041EEAC lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041EEB0 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 0041EEB1 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9222F0u), 0x0041EEBF);  // 0041EEB9 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0041EEBF add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0041EEC2 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0041EEC6 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0041EEC8 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041EED5);  // 0041EED0 call 0x0011D640
    c.eax = R32(0x922EA4u);  // 0041EED5 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x28u);  // 0041EEDA mov edx, [esp+0x28]
    LoadSS(c, 0, R32(0x83EB20u));  // 0041EEDE movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.edx);  // 0041EEE6 push edx
    Push(c, c.eax);  // 0041EEE7 push eax
    Push(c, c.eax);  // 0041EEE8 push eax
    Push(c, c.eax);  // 0041EEE9 push eax
    Push(c, c.ecx);  // 0041EEEA push ecx
    c.eax = c.esp;  // 0041EEEB mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0041EEED movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EC30u));  // 0041EEF1 movss xmm0, dword ptr [0x0083EC30]
    W32(c.esp + 0x3Cu, c.esp);  // 0041EEF9 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 0041EEFD push ecx
    c.eax = c.esp;  // 0041EEFE mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0041EF00 movss [eax], xmm0
    LoadSS(c, 0, R32(0x83EBF4u));  // 0041EF04 movss xmm0, dword ptr [0x0083EBF4]
    W32(c.esp + 0x40u, c.esp);  // 0041EF0C mov [esp+0x40], esp
    Push(c, c.ecx);  // 0041EF10 push ecx
    c.eax = c.esp;  // 0041EF11 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 0041EF13 mov [esp+0x44], esp
    Push(c, c.ecx);  // 0041EF17 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0041EF18 movss [eax], xmm0
    c.eax = c.esp;  // 0041EF1C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0041EF1E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 0041EF22 mov [eax], esi
    CallAt(c, 0x001705A0, 0x0041EF29);  // 0041EF24 call 0x001705A0
    c.esp = c.esp + 0x20u;  // 0041EF29 add esp, 0x20
    c.eax = 0xBD1FE198u;  // 0041EF2C mov eax, 0xBD1FE198
    Push(c, c.eax);  // 0041EF31 push eax
    Push(c, c.ecx);  // 0041EF32 push ecx
    c.eax = c.esp;  // 0041EF33 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0041EF35 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0041EF39 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0041EF40);  // 0041EF3B call 0x0011E570
    Push(c, c.esi);  // 0041EF40 push esi
    CallAt(c, R32(0x922540u), 0x0041EF47);  // 0041EF41 call [0x00922540]
    c.ecx = R32(c.esp + 0x14u);  // 0041EF47 mov ecx, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0041EF4B add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0041EF4E mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0041EF55 pop esi
    c.esp = c.esp + 0x10u;  // 0041EF56 add esp, 0x10
    return Ret(c);  // 0041EF59 ret
}

// BroLvl_prologue_SetGoalPos_Wait (0041F3A0): calls the script interface's GScr_SetGoalPos, Scr_Wait, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_1308, the script interface's ScrSentient_SetInt_30, the script interface's ScrEnt_GetOrigin, the script interface's GScr_SetGoalPos, Scr_Wait, the script interface's Actor_SetAllowedStances
void BroLvl_prologue_SetGoalPos_Wait(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0041F3A0 sub esp, 0x18
    LoadSS(c, 0, R32(0x7F5128u));  // 0041F3A3 movss xmm0, dword ptr [0x007F5128]
    c.ecx = R32(0x921CBCu);  // 0041F3AB mov ecx, [0x00921CBC]
    W32(c.esp, c.xmm[0].u[0]);  // 0041F3B1 movss [esp], xmm0
    LoadSS(c, 0, R32(0x7F5124u));  // 0041F3B6 movss xmm0, dword ptr [0x007F5124]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 0041F3BE movss [esp+0x04], xmm0
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0041F3C4 movss xmm0, dword ptr [0x007BD0C8]
    c.eax = c.esp;  // 0041F3CC lea eax, [esp]
    W32(c.esp + 0x8u, c.xmm[0].u[0]);  // 0041F3CF movss [esp+0x08], xmm0
    c.edx = R32(c.ecx + 0x848u);  // 0041F3D5 mov edx, [ecx+0x848]
    Push(c, c.eax);  // 0041F3DB push eax
    Push(c, c.edx);  // 0041F3DC push edx
    CallAt(c, R32(0x922684u), 0x0041F3E3);  // 0041F3DD call [0x00922684]
    Push(c, 0x40200000u);  // 0041F3E3 push 0x40200000
    CallAt(c, 0x0011E4F0, 0x0041F3ED);  // 0041F3E8 call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0041F3ED mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 0041F3F2 mov ecx, [eax+0x848]
    Push(c, 0x1u);  // 0041F3F8 push 0x01
    Push(c, c.ecx);  // 0041F3FA push ecx
    CallAt(c, R32(0x922D14u), 0x0041F401);  // 0041F3FB call [0x00922D14]
    c.edx = R32(0x921CBCu);  // 0041F401 mov edx, [0x00921CBC]
    c.eax = R32(c.edx + 0x848u);  // 0041F407 mov eax, [edx+0x848]
    Push(c, 0x0u);  // 0041F40D push 0x00
    Push(c, c.eax);  // 0041F40F push eax
    CallAt(c, R32(0x922D24u), 0x0041F416);  // 0041F410 call [0x00922D24]
    c.ecx = R32(0x921CBCu);  // 0041F416 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x848u);  // 0041F41C mov edx, [ecx+0x848]
    Push(c, 0x1u);  // 0041F422 push 0x01
    Push(c, c.edx);  // 0041F424 push edx
    CallAt(c, R32(0x922E0Cu), 0x0041F42B);  // 0041F425 call [0x00922E0C]
    c.eax = R32(c.esp + 0x44u);  // 0041F42B mov eax, [esp+0x44]
    Push(c, c.eax);  // 0041F42F push eax
    c.ecx = c.esp + 0x34u;  // 0041F430 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0041F434 push ecx
    CallAt(c, R32(0x922B20u), 0x0041F43B);  // 0041F435 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041F43B mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0041F43D mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0041F441 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0041F444 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0041F448 mov edx, [eax+0x08]
    c.ecx = R32(0x921CBCu);  // 0041F44B mov ecx, [0x00921CBC]
    c.eax = c.esp + 0x2Cu;  // 0041F451 lea eax, [esp+0x2C]
    W32(c.esp + 0x34u, c.edx);  // 0041F455 mov [esp+0x34], edx
    c.edx = R32(c.ecx + 0x848u);  // 0041F459 mov edx, [ecx+0x848]
    Push(c, c.eax);  // 0041F45F push eax
    Push(c, c.edx);  // 0041F460 push edx
    CallAt(c, R32(0x922684u), 0x0041F467);  // 0041F461 call [0x00922684]
    Push(c, 0x3F800000u);  // 0041F467 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0041F471);  // 0041F46C call 0x0011E4F0
    c.eax = R32(0x921CBCu);  // 0041F471 mov eax, [0x00921CBC]
    c.ecx = R32(c.eax + 0x848u);  // 0041F476 mov ecx, [eax+0x848]
    Push(c, 0xC1165808u);  // 0041F47C push 0xC1165808
    Push(c, 0xC1165808u);  // 0041F481 push 0xC1165808
    Push(c, 0xC1165808u);  // 0041F486 push 0xC1165808
    Push(c, c.ecx);  // 0041F48B push ecx
    CallAt(c, R32(0x922710u), 0x0041F492);  // 0041F48C call [0x00922710]
    c.esp = c.esp + 0x48u;  // 0041F492 add esp, 0x48
    c.esp = c.esp + 0x18u;  // 0041F495 add esp, 0x18
    return Ret(c);  // 0041F498 ret
}

// BroLvl_prologue_WaitTill_ScrEnt_GetScriptNoteworthy_delete (0041FBE0): calls Scr_WaitTill, ScrCall_ScrEnt_GetScriptNoteworthy (2 times), Scr_HashScriptString, Scr_HashName ("delete"), Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_WaitTill_ScrEnt_GetScriptNoteworthy_delete(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0041FBE0 push 0xFFFFFFFF
    Push(c, 0x33B4C0u);  // 0041FBE2 push 0x33B4C0
    c.eax = R32(c.fs_base);  // 0041FBE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041FBED push eax
    W32(c.fs_base, c.esp);  // 0041FBEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041FBF5 sub esp, 0x08
    Push(c, c.ebx);  // 0041FBF8 push ebx
    Push(c, c.esi);  // 0041FBF9 push esi
    Push(c, c.edi);  // 0041FBFA push edi
    c.edi = R32(c.esp + 0x24u);  // 0041FBFB mov edi, [esp+0x24]
    c.eax = 0xE2A210CFu;  // 0041FBFF mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0041FC04 push eax
    Push(c, c.ecx);  // 0041FC05 push ecx
    c.eax = c.esp;  // 0041FC06 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0041FC08 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0041FC0C mov [eax], edi
    CallAt(c, 0x0011E570, 0x0041FC13);  // 0041FC0E call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0041FC13 add esp, 0x08
    c.eax = c.esp + 0xCu;  // 0041FC16 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0041FC1A push eax
    c.ecx = c.esp + 0x28u;  // 0041FC1B lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0041FC24);  // 0041FC1F call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 0041FC27 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0041FC2B setnz bl
    CallAt(c, 0x0011D640, 0x0041FC33);  // 0041FC2E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0041FC9A;  // 0041FC35 jz 0x0041FC9A
    c.ecx = c.esp + 0xCu;  // 0041FC37 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0041FC3B push ecx
    c.ecx = c.esp + 0x28u;  // 0041FC3C lea ecx, [esp+0x28]
    CallAt(c, 0x0011A0D0, 0x0041FC45);  // 0041FC40 call 0x0011A0D0
    Push(c, c.eax);  // 0041FC45 push eax
    c.edx = c.esp + 0x14u;  // 0041FC46 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0041FC4A push edx
    W32(c.esp + 0x24u, 0x0u);  // 0041FC4B mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D8B0, 0x0041FC58);  // 0041FC53 call 0x0011D8B0
    c.esi = R32(c.eax);  // 0041FC58 mov esi, [eax]
    c.esp = c.esp + 0x8u;  // 0041FC5A add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 0041FC5D lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0041FC61 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041FC6E);  // 0041FC69 call 0x0011D640
    c.eax = c.esp + 0x24u;  // 0041FC6E lea eax, [esp+0x24]
    Push(c, 0x7F513Cu);  // 0041FC72 push 0x7F513C
    Push(c, c.eax);  // 0041FC77 push eax
    CallAt(c, 0x0011D890, 0x0041FC7D);  // 0041FC78 call 0x0011D890
    c.ecx = R32(c.eax);  // 0041FC7D mov ecx, [eax]
    c.esp = c.esp + 0x8u;  // 0041FC7F add esp, 0x08
    if (c.esi != c.ecx) goto loc_0041FC9A;  // 0041FC84 jnz 0x0041FC9A
    Push(c, 0x3F800000u);  // 0041FC86 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0041FC90);  // 0041FC8B call 0x0011E4F0
    Push(c, c.edi);  // 0041FC90 push edi
    CallAt(c, R32(0x922540u), 0x0041FC97);  // 0041FC91 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 0041FC97 add esp, 0x08
loc_0041FC9A:
    c.ecx = R32(c.esp + 0x14u);  // 0041FC9A mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0041FC9E pop edi
    c.esi = Pop(c);  // 0041FC9F pop esi
    W32(c.fs_base, c.ecx);  // 0041FCA0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0041FCA7 pop ebx
    c.esp = c.esp + 0x14u;  // 0041FCA8 add esp, 0x14
    return Ret(c);  // 0041FCAB ret
}

// BroLvl_prologue_EndOn_WaitTill (00425330): calls the script interface's Scr_EndOn (2 times), Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify (notify hashes 0x9A07F1E4, 0x408E5187)
void BroLvl_prologue_EndOn_WaitTill(X86Context& c) {
    Push(c, c.esi);  // 00425330 push esi
    Push(c, c.edi);  // 00425331 push edi
    c.edi = R32(c.esp + 0xCu);  // 00425332 mov edi, [esp+0x0C]
    Push(c, 0x9A07F1E4u);  // 00425336 push 0x9A07F1E4
    Push(c, c.edi);  // 0042533B push edi
    CallAt(c, R32(0x922188u), 0x00425342);  // 0042533C call [0x00922188]
    c.esi = R32(c.esp + 0x18u);  // 00425342 mov esi, [esp+0x18]
    Push(c, 0x6730AE8u);  // 00425346 push 0x6730AE8
    Push(c, c.esi);  // 0042534B push esi
    CallAt(c, R32(0x922188u), 0x00425352);  // 0042534C call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00425352 add esp, 0x10
    c.eax = 0x32304Cu;  // 00425355 mov eax, 0x32304C
    Push(c, c.eax);  // 0042535A push eax
    Push(c, c.ecx);  // 0042535B push ecx
    c.eax = c.esp;  // 0042535C mov eax, esp
    W32(c.eax, c.esi);  // 0042535E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00425365);  // 00425360 call 0x0011E570
    Push(c, c.edi);  // 00425365 push edi
    CallAt(c, 0x0011DB20, 0x0042536B);  // 00425366 call 0x0011DB20
    c.esi = c.eax;  // 0042536B mov esi, eax
    c.esp = c.esp + 0xCu;  // 0042536D add esp, 0x0C
    if (c.esi == 0) {  // 00425372 jnz 0x00425379
        c.esi = 0x922E94u;  // 00425374 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00425379 push 0x408E5187
    c.ecx = c.esi;  // 0042537E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00425385);  // 00425380 call 0x0011DB70
    if (c.eax == 0) {  // 00425387 jnz 0x0042539B
        c.eax = R32(0x922EC0u);  // 00425389 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0042538E push eax
        Push(c, 0x408E5187u);  // 0042538F push 0x408E5187
        c.ecx = c.esi;  // 00425394 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042539B);  // 00425396 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 0042539B mov esi, [eax]
    c.esi = c.esi - 1u;  // 0042539D dec esi
    Push(c, c.edi);  // 0042539E push edi
    W32(c.eax, c.esi);  // 0042539F mov [eax], esi
    CallAt(c, 0x0011DB20, 0x004253A6);  // 004253A1 call 0x0011DB20
    c.esi = c.eax;  // 004253A6 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004253A8 add esp, 0x04
    if (c.esi == 0) {  // 004253AD jnz 0x004253B4
        c.esi = 0x922E94u;  // 004253AF mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 004253B4 push 0x408E5187
    c.ecx = c.esi;  // 004253B9 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004253C0);  // 004253BB call 0x0011DB70
    if (c.eax == 0) {  // 004253C2 jnz 0x004253D6
        c.eax = R32(0x922EC0u);  // 004253C4 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004253C9 push eax
        Push(c, 0x408E5187u);  // 004253CA push 0x408E5187
        c.ecx = c.esi;  // 004253CF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004253D6);  // 004253D1 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 004253D9 jnz 0x004253EA
        Push(c, 0x9A07F1E4u);  // 004253DB push 0x9A07F1E4
        Push(c, c.edi);  // 004253E0 push edi
        CallAt(c, R32(0x9221A4u), 0x004253E7);  // 004253E1 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004253E7 add esp, 0x08
    }
    c.edi = Pop(c);  // 004253EA pop edi
    c.esi = Pop(c);  // 004253EB pop esi
    return Ret(c);  // 004253EC ret
}

// BroLvl_prologue_EndOn_WaitTill_4253F0 (004253F0): calls the script interface's Scr_EndOn (2 times), Scr_WaitTill, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's Scr_QueueNotify (notify hashes 0x9A07F1E4, 0x408E5187) (the same code as BroLvl_prologue_EndOn_WaitTill, 0x00425330, of PROLOGUE)
void BroLvl_prologue_EndOn_WaitTill_4253F0(X86Context& c) {
    Push(c, c.esi);  // 004253F0 push esi
    Push(c, c.edi);  // 004253F1 push edi
    c.edi = R32(c.esp + 0xCu);  // 004253F2 mov edi, [esp+0x0C]
    Push(c, 0x9A07F1E4u);  // 004253F6 push 0x9A07F1E4
    Push(c, c.edi);  // 004253FB push edi
    CallAt(c, R32(0x922188u), 0x00425402);  // 004253FC call [0x00922188]
    c.esi = R32(c.esp + 0x18u);  // 00425402 mov esi, [esp+0x18]
    Push(c, 0x32304Cu);  // 00425406 push 0x32304C
    Push(c, c.esi);  // 0042540B push esi
    CallAt(c, R32(0x922188u), 0x00425412);  // 0042540C call [0x00922188]
    c.esp = c.esp + 0x10u;  // 00425412 add esp, 0x10
    c.eax = 0x6730AE8u;  // 00425415 mov eax, 0x6730AE8
    Push(c, c.eax);  // 0042541A push eax
    Push(c, c.ecx);  // 0042541B push ecx
    c.eax = c.esp;  // 0042541C mov eax, esp
    W32(c.eax, c.esi);  // 0042541E mov [eax], esi
    CallAt(c, 0x0011E570, 0x00425425);  // 00425420 call 0x0011E570
    Push(c, c.edi);  // 00425425 push edi
    CallAt(c, 0x0011DB20, 0x0042542B);  // 00425426 call 0x0011DB20
    c.esi = c.eax;  // 0042542B mov esi, eax
    c.esp = c.esp + 0xCu;  // 0042542D add esp, 0x0C
    if (c.esi == 0) {  // 00425432 jnz 0x00425439
        c.esi = 0x922E94u;  // 00425434 mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00425439 push 0x408E5187
    c.ecx = c.esi;  // 0042543E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00425445);  // 00425440 call 0x0011DB70
    if (c.eax == 0) {  // 00425447 jnz 0x0042545B
        c.eax = R32(0x922EC0u);  // 00425449 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 0042544E push eax
        Push(c, 0x408E5187u);  // 0042544F push 0x408E5187
        c.ecx = c.esi;  // 00425454 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042545B);  // 00425456 call 0x0011EA10
    }
    c.esi = R32(c.eax);  // 0042545B mov esi, [eax]
    c.esi = c.esi - 1u;  // 0042545D dec esi
    Push(c, c.edi);  // 0042545E push edi
    W32(c.eax, c.esi);  // 0042545F mov [eax], esi
    CallAt(c, 0x0011DB20, 0x00425466);  // 00425461 call 0x0011DB20
    c.esi = c.eax;  // 00425466 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00425468 add esp, 0x04
    if (c.esi == 0) {  // 0042546D jnz 0x00425474
        c.esi = 0x922E94u;  // 0042546F mov esi, 0x922E94
    }
    Push(c, 0x408E5187u);  // 00425474 push 0x408E5187
    c.ecx = c.esi;  // 00425479 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00425480);  // 0042547B call 0x0011DB70
    if (c.eax == 0) {  // 00425482 jnz 0x00425496
        c.eax = R32(0x922EC0u);  // 00425484 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00425489 push eax
        Push(c, 0x408E5187u);  // 0042548A push 0x408E5187
        c.ecx = c.esi;  // 0042548F mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00425496);  // 00425491 call 0x0011EA10
    }
    if (R32(c.eax) == 0x0u) {  // 00425499 jnz 0x004254AA
        Push(c, 0x9A07F1E4u);  // 0042549B push 0x9A07F1E4
        Push(c, c.edi);  // 004254A0 push edi
        CallAt(c, R32(0x9221A4u), 0x004254A7);  // 004254A1 call [0x009221A4]
        c.esp = c.esp + 0x8u;  // 004254A7 add esp, 0x08
    }
    c.edi = Pop(c);  // 004254AA pop edi
    c.esi = Pop(c);  // 004254AB pop esi
    return Ret(c);  // 004254AC ret
}

// BroLvl_prologue_PlaySound_Wait_us_aa_death (00425810): calls the script interface's GScr_PlaySound ("us_aa_death"), Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_prologue_PlaySound_Wait_us_aa_death(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00425810 push 0xFFFFFFFF
    Push(c, 0x33B78Bu);  // 00425812 push 0x33B78B
    c.eax = R32(c.fs_base);  // 00425817 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042581D push eax
    W32(c.fs_base, c.esp);  // 0042581E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00425825 push ecx
    Push(c, c.esi);  // 00425826 push esi
    Push(c, 0x7F5D00u);  // 00425827 push 0x7F5D00
    c.ecx = c.esp + 0x8u;  // 0042582C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00425835);  // 00425830 call 0x0011EB50
    c.esi = R32(c.esp + 0x18u);  // 00425835 mov esi, [esp+0x18]
    Push(c, 0x0u);  // 00425839 push 0x00
    Push(c, 0x0u);  // 0042583B push 0x00
    Push(c, 0x0u);  // 0042583D push 0x00
    c.eax = c.esp + 0x10u;  // 0042583F lea eax, [esp+0x10]
    Push(c, c.eax);  // 00425843 push eax
    Push(c, c.esi);  // 00425844 push esi
    W32(c.esp + 0x24u, 0x0u);  // 00425845 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x00425853);  // 0042584D call [0x009221DC]
    Push(c, 0x3F800000u);  // 00425853 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0042585D);  // 00425858 call 0x0011E4F0
    Push(c, c.esi);  // 0042585D push esi
    CallAt(c, 0x0011DB20, 0x00425863);  // 0042585E call 0x0011DB20
    c.esi = c.eax;  // 00425863 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00425865 add esp, 0x1C
    if (c.esi == 0) {  // 0042586A jnz 0x00425871
        c.esi = 0x922E94u;  // 0042586C mov esi, 0x922E94
    }
    Push(c, 0x726AFFBu);  // 00425871 push 0x726AFFB
    c.ecx = c.esi;  // 00425876 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0042587D);  // 00425878 call 0x0011DB70
    if (c.eax == 0) {  // 0042587F jnz 0x0042588E
        Push(c, c.eax);  // 00425881 push eax
        Push(c, 0x726AFFBu);  // 00425882 push 0x726AFFB
        c.ecx = c.esi;  // 00425887 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0042588E);  // 00425889 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 0042588E mov eax, [eax]
    Push(c, c.eax);  // 00425890 push eax
    CallAt(c, R32(0x922540u), 0x00425897);  // 00425891 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00425897 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0042589A lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0042589E mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004258AB);  // 004258A6 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004258AB mov ecx, [esp+0x08]
    c.esi = Pop(c);  // 004258AF pop esi
    W32(c.fs_base, c.ecx);  // 004258B0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004258B7 add esp, 0x10
    return Ret(c);  // 004258BA ret
}

// BroLvl_prologue_HashName_SetEntVar_prologue_Health_Reset (004263F0): calls Scr_HashName ("prologue::Health_Reset"), the script interface's GScr_SetEntVar, the script interface's Scr_EndOn (2 times), the script interface's ScrEnt_GetHealth, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_Set, the script interface's ScrEnt_SetHealth, Scr_WaitTill, the script interface's ScrEnt_SetHealth, Scr_Wait
void BroLvl_prologue_HashName_SetEntVar_prologue_Health_Reset(X86Context& c) {
    Push(c, c.ecx);  // 004263F0 push ecx
    Push(c, c.ebx);  // 004263F1 push ebx
    Push(c, c.esi);  // 004263F2 push esi
    Push(c, c.edi);  // 004263F3 push edi
    c.eax = c.esp + 0xCu;  // 004263F4 lea eax, [esp+0x0C]
    Push(c, 0x7F5DDCu);  // 004263F8 push 0x7F5DDC
    Push(c, c.eax);  // 004263FD push eax
    CallAt(c, 0x0011D890, 0x00426403);  // 004263FE call 0x0011D890
    c.eax = R32(c.eax);  // 00426403 mov eax, [eax]
    c.esi = R32(c.esp + 0x1Cu);  // 00426405 mov esi, [esp+0x1C]
    Push(c, c.eax);  // 00426409 push eax
    Push(c, 0x7CFBE451u);  // 0042640A push 0x7CFBE451
    Push(c, c.esi);  // 0042640F push esi
    CallAt(c, R32(0x9221BCu), 0x00426416);  // 00426410 call [0x009221BC]
    Push(c, 0x7CFBE451u);  // 00426416 push 0x7CFBE451
    Push(c, c.esi);  // 0042641B push esi
    CallAt(c, R32(0x922188u), 0x00426422);  // 0042641C call [0x00922188]
    Push(c, 0x6730AE8u);  // 00426422 push 0x6730AE8
    Push(c, c.esi);  // 00426427 push esi
    CallAt(c, R32(0x922188u), 0x0042642E);  // 00426428 call [0x00922188]
    Push(c, c.esi);  // 0042642E push esi
    CallAt(c, R32(0x922B90u), 0x00426435);  // 0042642F call [0x00922B90]
    Push(c, c.esi);  // 00426435 push esi
    c.ebx = c.eax;  // 00426436 mov ebx, eax
    CallAt(c, 0x0011DB20, 0x0042643D);  // 00426438 call 0x0011DB20
    c.edi = c.eax;  // 0042643D mov edi, eax
    c.esp = c.esp + 0x2Cu;  // 0042643F add esp, 0x2C
    if (c.edi == 0) {  // 00426444 jnz 0x0042644B
        c.edi = 0x922E94u;  // 00426446 mov edi, 0x922E94
    }
    Push(c, 0x166CB1DFu);  // 0042644B push 0x166CB1DF
    c.ecx = c.edi;  // 00426450 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00426457);  // 00426452 call 0x0011DB70
    if (c.eax == 0) {  // 00426459 jnz 0x0042646D
        c.eax = R32(0x922EC0u);  // 0042645B mov eax, [0x00922EC0]
        Push(c, c.eax);  // 00426460 push eax
        Push(c, 0x166CB1DFu);  // 00426461 push 0x166CB1DF
        c.ecx = c.edi;  // 00426466 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x0042646D);  // 00426468 call 0x0011EA10
    }
    c.edi = R32(c.esp + 0x18u);  // 0042646D mov edi, [esp+0x18]
    Push(c, c.edi);  // 00426471 push edi
    Push(c, c.esi);  // 00426472 push esi
    W32(c.eax, c.ebx);  // 00426473 mov [eax], ebx
    CallAt(c, R32(0x922B94u), 0x0042647B);  // 00426475 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 0042647B add esp, 0x08
    c.ebx = 0xCE270885u;  // 0042647E mov ebx, 0xCE270885
loc_00426483:
    Push(c, c.ebx);  // 00426483 push ebx
    Push(c, c.ecx);  // 00426484 push ecx
    c.eax = c.esp;  // 00426485 mov eax, esp
    W32(c.eax, c.esi);  // 00426487 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0042648E);  // 00426489 call 0x0011E570
    Push(c, c.edi);  // 0042648E push edi
    Push(c, c.esi);  // 0042648F push esi
    CallAt(c, R32(0x922B94u), 0x00426496);  // 00426490 call [0x00922B94]
    Push(c, 0x3F000000u);  // 00426496 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004264A0);  // 0042649B call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004264A0 add esp, 0x14
    goto loc_00426483;  // 004264A3 jmp 0x00426483
}

// BroLvl_prologue_StartThread_ent_str_PROLOGUE_WaitTill_PRO_E03L06_KEL_LetsGo (0042D2B0): calls Scr_StartThread_ent_str_PROLOGUE ("PRO_E03L06_KEL_LetsGo"), Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE ("PRO_E03L06_KEL_MoveMove"); in an SEH frame, its script strings released
void BroLvl_prologue_StartThread_ent_str_PROLOGUE_WaitTill_PRO_E03L06_KEL_LetsGo(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0042D2B0 push 0xFFFFFFFF
    Push(c, 0x33BDD2u);  // 0042D2B2 push 0x33BDD2
    c.eax = R32(c.fs_base);  // 0042D2B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042D2BD push eax
    W32(c.fs_base, c.esp);  // 0042D2BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0042D2C5 sub esp, 0x0C
    Push(c, 0x7F62A4u);  // 0042D2C8 push 0x7F62A4
    c.ecx = c.esp + 0x4u;  // 0042D2CD lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0042D2D6);  // 0042D2D1 call 0x0011EB50
    Push(c, c.eax);  // 0042D2D6 push eax
    Push(c, c.ecx);  // 0042D2D7 push ecx
    c.ecx = R32(0x921CBCu);  // 0042D2D8 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0042D2DE mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0042D2E4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042D2E6 mov [esp+0x10], esp
    Push(c, 0x425640u);  // 0042D2EA push 0x425640
    Push(c, 0x0u);  // 0042D2EF push 0x00
    Push(c, 0x0u);  // 0042D2F1 push 0x00
    Push(c, 0x0u);  // 0042D2F3 push 0x00
    Push(c, 0x0u);  // 0042D2F5 push 0x00
    W32(c.esp + 0x30u, 0x0u);  // 0042D2F7 mov dword ptr [esp+0x30], 0x00
    W32(c.eax, c.edx);  // 0042D2FF mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0042D306);  // 0042D301 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042D306 add esp, 0x1C
    c.ecx = c.esp;  // 0042D309 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0042D30C mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042D319);  // 0042D314 call 0x0011D640
    c.eax = 0xFACA5D86u;  // 0042D319 mov eax, 0xFACA5D86
    Push(c, c.eax);  // 0042D31E push eax
    Push(c, c.ecx);  // 0042D31F push ecx
    c.ecx = R32(0x921CBCu);  // 0042D320 mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0042D326 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0042D32C mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042D32E mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 0042D332 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0042D339);  // 0042D334 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0042D339 add esp, 0x08
    Push(c, 0x7F628Cu);  // 0042D33C push 0x7F628C
    c.ecx = c.esp + 0x8u;  // 0042D341 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0042D34A);  // 0042D345 call 0x0011EB50
    Push(c, c.eax);  // 0042D34A push eax
    Push(c, c.ecx);  // 0042D34B push ecx
    c.ecx = R32(0x921CBCu);  // 0042D34C mov ecx, [0x00921CBC]
    c.edx = R32(c.ecx + 0x840u);  // 0042D352 mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0042D358 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0042D35A mov [esp+0x10], esp
    Push(c, 0x425640u);  // 0042D35E push 0x425640
    Push(c, 0x0u);  // 0042D363 push 0x00
    Push(c, 0x0u);  // 0042D365 push 0x00
    Push(c, 0x0u);  // 0042D367 push 0x00
    Push(c, 0x0u);  // 0042D369 push 0x00
    W32(c.esp + 0x30u, 0x1u);  // 0042D36B mov dword ptr [esp+0x30], 0x01
    W32(c.eax, c.edx);  // 0042D373 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x0042D37A);  // 0042D375 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0042D37A add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 0042D37D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0042D381 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042D38E);  // 0042D389 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0042D38E mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0042D392 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0042D399 add esp, 0x18
    return Ret(c);  // 0042D39C ret
}

// BroLvl_prologue_GetOrigin_Spawn_script_origin (0042F090): calls the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn ("script_origin"), 0x421180; in an SEH frame, its script strings released
void BroLvl_prologue_GetOrigin_Spawn_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0042F090 push 0xFFFFFFFF
    Push(c, 0x33BF5Eu);  // 0042F092 push 0x33BF5E
    c.eax = R32(c.fs_base);  // 0042F097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0042F09D push eax
    W32(c.fs_base, c.esp);  // 0042F09E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 0042F0A5 sub esp, 0x28
    c.eax = R32(c.esp + 0x3Cu);  // 0042F0A8 mov eax, [esp+0x3C]
    Push(c, c.esi);  // 0042F0AC push esi
    Push(c, c.eax);  // 0042F0AD push eax
    c.ecx = c.esp + 0x24u;  // 0042F0AE lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0042F0B2 push ecx
    CallAt(c, R32(0x922B20u), 0x0042F0B9);  // 0042F0B3 call [0x00922B20]
    c.edx = R32(c.eax);  // 0042F0B9 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 0042F0BB mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.edx);  // 0042F0BE mov [esp+0x10], edx
    c.edx = R32(c.eax + 0x8u);  // 0042F0C2 mov edx, [eax+0x08]
    LoadSS(c, 2, R32(c.esp + 0x10u));  // 0042F0C5 movss xmm2, dword ptr [esp+0x10]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x7F6540u);  // 0042F0CB subss xmm2, [0x007F6540]
    W32(c.esp + 0x14u, c.ecx);  // 0042F0D3 mov [esp+0x14], ecx
    LoadSS(c, 1, R32(c.esp + 0x14u));  // 0042F0D7 movss xmm1, dword ptr [esp+0x14]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(0x83EB98u);  // 0042F0DD subss xmm1, [0x0083EB98]
    c.esp = c.esp + 0x8u;  // 0042F0E5 add esp, 0x08
    W32(c.esp + 0x10u, c.edx);  // 0042F0E8 mov [esp+0x10], edx
    LoadSS(c, 0, R32(c.esp + 0x10u));  // 0042F0EC movss xmm0, dword ptr [esp+0x10]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EB3Cu));  // 0042F0F2 addss xmm0, [0x0083EB3C]
    Push(c, 0x83AB88u);  // 0042F0FA push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0042F0FF lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.xmm[2].u[0]);  // 0042F103 movss [esp+0x18], xmm2
    W32(c.esp + 0x1Cu, c.xmm[1].u[0]);  // 0042F109 movss [esp+0x1C], xmm1
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 0042F10F movss [esp+0x20], xmm0
    CallAt(c, 0x0011EB50, 0x0042F11A);  // 0042F115 call 0x0011EB50
    Push(c, 0x0u);  // 0042F11A push 0x00
    c.eax = c.esp + 0x18u;  // 0042F11C lea eax, [esp+0x18]
    Push(c, c.eax);  // 0042F120 push eax
    c.ecx = c.esp + 0xCu;  // 0042F121 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0042F125 push ecx
    W32(c.esp + 0x40u, 0x0u);  // 0042F126 mov dword ptr [esp+0x40], 0x00
    CallAt(c, R32(0x9222F0u), 0x0042F134);  // 0042F12E call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0042F134 add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 0042F137 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0042F13B mov esi, eax
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0042F13D mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0042F14A);  // 0042F145 call 0x0011D640
    c.edx = 0u;  // 0042F14A xor edx, edx
    SetLow8(c.edx, uint32_t(R8(0x922ED0u)));  // 0042F14C mov dl, byte ptr [0x00922ED0]
    Push(c, c.edx);  // 0042F152 push edx
    Push(c, 0x427710u);  // 0042F153 push 0x427710
    Push(c, c.ecx);  // 0042F158 push ecx
    c.eax = c.esp;  // 0042F159 mov eax, esp
    W32(c.eax, c.esi);  // 0042F15B mov [eax], esi
    CallAt(c, 0x00421180, 0x0042F162);  // 0042F15D call 0x00421180
    c.ecx = R32(c.esp + 0x38u);  // 0042F162 mov ecx, [esp+0x38]
    c.esp = c.esp + 0xCu;  // 0042F166 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 0042F169 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0042F170 pop esi
    c.esp = c.esp + 0x34u;  // 0042F171 add esp, 0x34
    return Ret(c);  // 0042F174 ret
}

// BroLvl_prologue_DynArray_Resize_AnimSingleAtNode (00431170): calls DynArray_Resize, BroScr_AnimSingleAtNode, Scr_Free; in an SEH frame, its script strings released
void BroLvl_prologue_DynArray_Resize_AnimSingleAtNode(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00431170 push 0xFFFFFFFF
    Push(c, 0x33C17Eu);  // 00431172 push 0x33C17E
    c.eax = R32(c.fs_base);  // 00431177 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0043117D push eax
    W32(c.fs_base, c.esp);  // 0043117E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00431185 sub esp, 0x0C
    Push(c, c.esi);  // 00431188 push esi
    Push(c, c.edi);  // 00431189 push edi
    c.edi = 0u;  // 0043118A xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 0043118C mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 00431190 mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 00431194 mov [esp+0x10], edi
    Push(c, 0x4u);  // 00431198 push 0x04
    Push(c, 0x1u);  // 0043119A push 0x01
    c.ecx = c.esp + 0x10u;  // 0043119C lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 004311A0 mov [esp+0x24], edi
    CallAt(c, 0x00015A90, 0x004311A9);  // 004311A4 call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 004311A9 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 004311AD mov esi, [esp+0x24]
    W32(c.eax, c.esi);  // 004311B1 mov [eax], esi
    c.edx = R32(0x922E84u);  // 004311B3 mov edx, [0x00922E84]
    c.ecx = 0u;  // 004311B9 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 004311BB mov cl, byte ptr [0x00922ED0]
    Push(c, c.ecx);  // 004311C1 push ecx
    Push(c, c.ecx);  // 004311C2 push ecx
    c.eax = c.esp;  // 004311C3 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004311C5 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 004311C9 mov [eax], edx
    c.eax = R32(0x922EA0u);  // 004311CB mov eax, [0x00922EA0]
    Push(c, c.eax);  // 004311D0 push eax
    Push(c, c.ecx);  // 004311D1 push ecx
    c.ecx = c.esp;  // 004311D2 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004311D4 mov [esp+0x34], esp
    Push(c, 0x922E90u);  // 004311D8 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004311E2);  // 004311DD call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 004311E2 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 004311E6 push ecx
    c.edx = c.esp + 0x1Cu;  // 004311E7 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004311EB push edx
    Push(c, c.ecx);  // 004311EC push ecx
    c.eax = c.esp;  // 004311ED mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 004311EF mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 004311F3 mov [eax], esi
    CallAt(c, 0x001784C0, 0x004311FA);  // 004311F5 call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 004311FA mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 004311FE add esp, 0x1C
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00431203 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != ub) {  // 0043120B jz 0x00431216
        Push(c, c.eax);  // 0043120D push eax
        CallAt(c, 0x002F5E10, 0x00431213);  // 0043120E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00431213 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 00431216 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0043121A pop edi
    W32(c.fs_base, c.ecx);  // 0043121B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00431222 pop esi
    c.esp = c.esp + 0x18u;  // 00431223 add esp, 0x18
    return Ret(c);  // 00431226 ret
}

// BroLvl_prologue_PtrVector_Assign_PROLOGUE_45C270_Free (00437CB0): calls PtrVector_Assign_PROLOGUE_45C270, 0x430BA0, Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_PtrVector_Assign_PROLOGUE_45C270_Free(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00437CB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00437CB6 push 0xFFFFFFFF
    Push(c, 0x33C7C7u);  // 00437CB8 push 0x33C7C7
    Push(c, c.eax);  // 00437CBD push eax
    W32(c.fs_base, c.esp);  // 00437CBE mov fs:[0x00000000], esp
    Push(c, c.ebx);  // 00437CC5 push ebx
    c.eax = R32(c.esp + 0x28u);  // 00437CC6 mov eax, [esp+0x28]
    Push(c, c.eax);  // 00437CCA push eax
    Push(c, c.ecx);  // 00437CCB push ecx
    c.ecx = R32(0x922E84u);  // 00437CCC mov ecx, [0x00922E84]
    c.eax = c.esp;  // 00437CD2 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00437CD4 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 00437CD8 mov [eax], ecx
    c.eax = 0u;  // 00437CDA xor eax, eax
    Push(c, c.eax);  // 00437CDC push eax
    Push(c, c.ecx);  // 00437CDD push ecx
    c.ecx = c.esp;  // 00437CDE mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 00437CE0 mov [esp+0x38], esp
    c.ebx = 0u;  // 00437CE4 xor ebx, ebx
    Push(c, 0x922E90u);  // 00437CE6 push 0x922E90
    W32(c.esp + 0x20u, c.ebx);  // 00437CEB mov [esp+0x20], ebx
    CallAt(c, 0x0011D5E0, 0x00437CF4);  // 00437CEF call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 00437CF4 mov edx, [esp+0x34]
    Push(c, c.edx);  // 00437CF8 push edx
    c.esp = c.esp - 0xCu;  // 00437CF9 sub esp, 0x0C
    c.ecx = c.esp;  // 00437CFC mov ecx, esp
    c.eax = c.esp + 0x38u;  // 00437CFE lea eax, [esp+0x38]
    W32(c.esp + 0x44u, c.esp);  // 00437D02 mov [esp+0x44], esp
    Push(c, c.eax);  // 00437D06 push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00437D07 mov byte ptr [esp+0x30], 0x01
    W32(c.ecx, c.ebx);  // 00437D0C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00437D0E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00437D11 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x00437D19);  // 00437D14 call 0x0045C270
    Push(c, c.ecx);  // 00437D19 push ecx
    c.ecx = R32(c.esp + 0x38u);  // 00437D1A mov ecx, [esp+0x38]
    c.eax = c.esp;  // 00437D1E mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00437D20 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 00437D24 mov [eax], ecx
    W8(c.esp + 0x30u, uint8_t((c.ebx & 0xFF)));  // 00437D26 mov byte ptr [esp+0x30], bl
    CallAt(c, 0x00430BA0, 0x00437D2F);  // 00437D2A call 0x00430BA0
    c.eax = R32(c.esp + 0x3Cu);  // 00437D2F mov eax, [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 00437D33 add esp, 0x24
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00437D38 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    if (ua != ub) {  // 00437D40 jz 0x00437D4B
        Push(c, c.eax);  // 00437D42 push eax
        CallAt(c, 0x002F5E10, 0x00437D48);  // 00437D43 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00437D48 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x4u);  // 00437D4B mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00437D4F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00437D56 pop ebx
    c.esp = c.esp + 0xCu;  // 00437D57 add esp, 0x0C
    return Ret(c);  // 00437D5A ret
}

// BroLvl_prologue_SpawnVehicleDrone_452F10 (00452F10): calls BroLvl_prologue_SpawnVehicleDrone; sets to 1 the byte +0x34 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone_452F10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00452F10 push 0xFFFFFFFF
    Push(c, 0x33D898u);  // 00452F12 push 0x33D898
    c.eax = R32(c.fs_base);  // 00452F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00452F1D push eax
    W32(c.fs_base, c.esp);  // 00452F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00452F25 sub esp, 0x08
    Push(c, c.esi);  // 00452F28 push esi
    c.edx = R32(0x922EA4u);  // 00452F29 mov edx, [0x00922EA4]
    c.eax = 0u;  // 00452F2F xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00452F31 mov al, byte ptr [0x00922ED0]
    c.ecx = 0u;  // 00452F36 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00452F38 mov cl, al
    W32(c.esp + 0x14u, 0x0u);  // 00452F3A mov dword ptr [esp+0x14], 0x00
    Push(c, c.ecx);  // 00452F42 push ecx
    Push(c, c.eax);  // 00452F43 push eax
    Push(c, c.edx);  // 00452F44 push edx
    Push(c, c.ecx);  // 00452F45 push ecx
    c.ecx = c.esp;  // 00452F46 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00452F48 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 00452F4C push 0x922E90
    CallAt(c, 0x0011D5E0, 0x00452F56);  // 00452F51 call 0x0011D5E0
    c.eax = R32(0x922EBCu);  // 00452F56 mov eax, [0x00922EBC]
    c.ecx = R32(0x922EA4u);  // 00452F5B mov ecx, [0x00922EA4]
    Push(c, c.eax);  // 00452F61 push eax
    Push(c, c.ecx);  // 00452F62 push ecx
    Push(c, c.ecx);  // 00452F63 push ecx
    c.edx = c.esp + 0x44u;  // 00452F64 lea edx, [esp+0x44]
    c.ecx = c.esp;  // 00452F68 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00452F6A mov [esp+0x24], esp
    Push(c, c.edx);  // 00452F6E push edx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 00452F6F mov byte ptr [esp+0x34], 0x01
    CallAt(c, 0x0011D5E0, 0x00452F79);  // 00452F74 call 0x0011D5E0
    c.eax = R32(c.esp + 0x40u);  // 00452F79 mov eax, [esp+0x40]
    Push(c, c.eax);  // 00452F7D push eax
    Push(c, c.ecx);  // 00452F7E push ecx
    c.ecx = R32(c.esp + 0x44u);  // 00452F7F mov ecx, [esp+0x44]
    c.eax = c.esp;  // 00452F83 mov eax, esp
    c.edx = c.esp + 0x48u;  // 00452F85 lea edx, [esp+0x48]
    W32(c.esp + 0x48u, c.esp);  // 00452F89 mov [esp+0x48], esp
    Push(c, c.edx);  // 00452F8D push edx
    W32(c.eax, c.ecx);  // 00452F8E mov [eax], ecx
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00452F90 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0044E120, 0x00452F9A);  // 00452F95 call 0x0044E120
    c.eax = R32(c.esp + 0x4Cu);  // 00452F9A mov eax, [esp+0x4C]
    c.esi = R32(c.esp + 0x44u);  // 00452F9E mov esi, [esp+0x44]
    c.esp = c.esp + 0x28u;  // 00452FA2 add esp, 0x28
    c.ecx = c.esp + 0x28u;  // 00452FA5 lea ecx, [esp+0x28]
    W32(c.esi, c.eax);  // 00452FA9 mov [esi], eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00452FAB mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00452FB8);  // 00452FB3 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00452FB8 mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 00452FBC mov eax, esi
    W32(c.fs_base, c.ecx);  // 00452FBE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00452FC5 pop esi
    c.esp = c.esp + 0x14u;  // 00452FC6 add esp, 0x14
    return Ret(c);  // 00452FC9 ret
}

// BroLvl_prologue_SpawnVehicleDrone_453090 (00453090): calls BroLvl_prologue_SpawnVehicleDrone; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone_453090(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00453090 push 0xFFFFFFFF
    Push(c, 0x33D8CCu);  // 00453092 push 0x33D8CC
    c.eax = R32(c.fs_base);  // 00453097 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045309D push eax
    W32(c.fs_base, c.esp);  // 0045309E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004530A5 push ecx
    Push(c, c.esi);  // 004530A6 push esi
    c.edx = R32(0x922EA4u);  // 004530A7 mov edx, [0x00922EA4]
    c.eax = 0u;  // 004530AD xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 004530AF mov al, byte ptr [0x00922ED0]
    c.ecx = 0u;  // 004530B4 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 004530B6 mov cl, al
    W32(c.esp + 0x10u, 0x0u);  // 004530B8 mov dword ptr [esp+0x10], 0x00
    Push(c, c.ecx);  // 004530C0 push ecx
    Push(c, c.eax);  // 004530C1 push eax
    Push(c, c.edx);  // 004530C2 push edx
    Push(c, c.ecx);  // 004530C3 push ecx
    c.ecx = c.esp;  // 004530C4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004530C6 mov [esp+0x14], esp
    Push(c, 0x922E90u);  // 004530CA push 0x922E90
    CallAt(c, 0x0011D5E0, 0x004530D4);  // 004530CF call 0x0011D5E0
    c.eax = R32(c.esp + 0x3Cu);  // 004530D4 mov eax, [esp+0x3C]
    c.ecx = R32(c.esp + 0x38u);  // 004530D8 mov ecx, [esp+0x38]
    Push(c, c.eax);  // 004530DC push eax
    Push(c, c.ecx);  // 004530DD push ecx
    Push(c, c.ecx);  // 004530DE push ecx
    c.edx = c.esp + 0x40u;  // 004530DF lea edx, [esp+0x40]
    c.ecx = c.esp;  // 004530E3 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 004530E5 mov [esp+0x48], esp
    Push(c, c.edx);  // 004530E9 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004530EA mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x004530F4);  // 004530EF call 0x0011D5E0
    c.eax = R32(c.esp + 0x3Cu);  // 004530F4 mov eax, [esp+0x3C]
    Push(c, c.eax);  // 004530F8 push eax
    Push(c, c.ecx);  // 004530F9 push ecx
    c.ecx = R32(c.esp + 0x40u);  // 004530FA mov ecx, [esp+0x40]
    c.eax = c.esp;  // 004530FE mov eax, esp
    c.edx = c.esp + 0x50u;  // 00453100 lea edx, [esp+0x50]
    W32(c.esp + 0x50u, c.esp);  // 00453104 mov [esp+0x50], esp
    Push(c, c.edx);  // 00453108 push edx
    W32(c.eax, c.ecx);  // 00453109 mov [eax], ecx
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0045310B mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0044E120, 0x00453115);  // 00453110 call 0x0044E120
    c.eax = R32(c.esp + 0x54u);  // 00453115 mov eax, [esp+0x54]
    c.esi = R32(c.esp + 0x40u);  // 00453119 mov esi, [esp+0x40]
    c.esp = c.esp + 0x28u;  // 0045311D add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 00453120 lea ecx, [esp+0x24]
    W32(c.esi, c.eax);  // 00453124 mov [esi], eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00453126 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00453133);  // 0045312E call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00453133 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00453137 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00453139 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00453140 pop esi
    c.esp = c.esp + 0x10u;  // 00453141 add esp, 0x10
    return Ret(c);  // 00453144 ret
}

// BroLvl_prologue_SpawnVehicleDrone_453150 (00453150): calls BroLvl_prologue_SpawnVehicleDrone; sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_prologue_SpawnVehicleDrone_453150(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00453150 push 0xFFFFFFFF
    Push(c, 0x33D8EEu);  // 00453152 push 0x33D8EE
    c.eax = R32(c.fs_base);  // 00453157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045315D push eax
    W32(c.fs_base, c.esp);  // 0045315E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00453165 push ecx
    Push(c, c.esi);  // 00453166 push esi
    c.edx = R32(0x922EA4u);  // 00453167 mov edx, [0x00922EA4]
    c.eax = 0u;  // 0045316D xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0045316F mov al, byte ptr [0x00922ED0]
    c.ecx = 0u;  // 00453174 xor ecx, ecx
    SetLow8(c.ecx, (c.eax & 0xFF));  // 00453176 mov cl, al
    W32(c.esp + 0x10u, 0x1u);  // 00453178 mov dword ptr [esp+0x10], 0x01
    Push(c, c.ecx);  // 00453180 push ecx
    Push(c, c.eax);  // 00453181 push eax
    Push(c, c.edx);  // 00453182 push edx
    Push(c, c.ecx);  // 00453183 push ecx
    c.eax = c.esp + 0x40u;  // 00453184 lea eax, [esp+0x40]
    c.ecx = c.esp;  // 00453188 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0045318A mov [esp+0x14], esp
    Push(c, c.eax);  // 0045318E push eax
    CallAt(c, 0x0011D5E0, 0x00453194);  // 0045318F call 0x0011D5E0
    c.ecx = R32(c.esp + 0x3Cu);  // 00453194 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x38u);  // 00453198 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 0045319C push ecx
    Push(c, c.edx);  // 0045319D push edx
    Push(c, c.ecx);  // 0045319E push ecx
    c.eax = c.esp + 0x40u;  // 0045319F lea eax, [esp+0x40]
    c.ecx = c.esp;  // 004531A3 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 004531A5 mov [esp+0x48], esp
    Push(c, c.eax);  // 004531A9 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 004531AA mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D5E0, 0x004531B4);  // 004531AF call 0x0011D5E0
    c.ecx = R32(c.esp + 0x3Cu);  // 004531B4 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x38u);  // 004531B8 mov edx, [esp+0x38]
    Push(c, c.ecx);  // 004531BC push ecx
    Push(c, c.ecx);  // 004531BD push ecx
    c.eax = c.esp;  // 004531BE mov eax, esp
    W32(c.eax, c.edx);  // 004531C0 mov [eax], edx
    c.eax = c.esp + 0x50u;  // 004531C2 lea eax, [esp+0x50]
    W32(c.esp + 0x50u, c.esp);  // 004531C6 mov [esp+0x50], esp
    Push(c, c.eax);  // 004531CA push eax
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 004531CB mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0044E120, 0x004531D5);  // 004531D0 call 0x0044E120
    c.ecx = R32(c.esp + 0x54u);  // 004531D5 mov ecx, [esp+0x54]
    c.esi = R32(c.esp + 0x40u);  // 004531D9 mov esi, [esp+0x40]
    W32(c.esi, c.ecx);  // 004531DD mov [esi], ecx
    c.esp = c.esp + 0x28u;  // 004531DF add esp, 0x28
    c.ecx = c.esp + 0x24u;  // 004531E2 lea ecx, [esp+0x24]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 004531E6 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004531F0);  // 004531EB call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 004531F0 lea ecx, [esp+0x30]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004531F4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00453201);  // 004531FC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00453201 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 00453205 mov eax, esi
    W32(c.fs_base, c.ecx);  // 00453207 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0045320E pop esi
    c.esp = c.esp + 0x10u;  // 0045320F add esp, 0x10
    return Ret(c);  // 00453212 ret
}

// Scr_CallThread_ent_str_PROLOGUE (0045B2B0): calls the script interface's ScrIface_Alloc, AeThreadFunctor2_ent_str_PROLOGUE_Ctor, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames; in an SEH frame, its script strings released
void Scr_CallThread_ent_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B2B0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B2B2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B2B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B2BD push eax
    W32(c.fs_base, c.esp);  // 0045B2BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B2C5 push ecx
    Push(c, 0x10u);  // 0045B2C6 push 0x10
    CallAt(c, R32(0x922928u), 0x0045B2CE);  // 0045B2C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B2CE add esp, 0x04
    W32(c.esp, c.eax);  // 0045B2D1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B2D6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B2DE jz 0x0045B2F8
        c.ecx = R32(c.esp + 0x2Cu);  // 0045B2E0 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0045B2E4 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0045B2E5 mov ecx, [esp+0x28]
        c.edx = c.esp + 0x2Cu;  // 0045B2E9 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0045B2ED push edx
        Push(c, c.ecx);  // 0045B2EE push ecx
        c.ecx = c.eax;  // 0045B2EF mov ecx, eax
        CallAt(c, 0x004591E0, 0x0045B2F6);  // 0045B2F1 call 0x004591E0
        goto loc_0045B2FA;  // 0045B2F6 jmp 0x0045B2FA
    }
    c.eax = 0u;  // 0045B2F8 xor eax, eax
loc_0045B2FA:
    c.edx = R32(c.esp + 0x14u);  // 0045B2FA mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045B2FE mov ecx, [esp+0x20]
    Push(c, c.esi);  // 0045B302 push esi
    Push(c, c.edx);  // 0045B303 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045B304 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045B308 push eax
    c.eax = R32(c.esp + 0x34u);  // 0045B309 mov eax, [esp+0x34]
    Push(c, c.eax);  // 0045B30D push eax
    c.eax = R32(c.esp + 0x28u);  // 0045B30E mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0045B312 push ecx
    Push(c, c.edx);  // 0045B313 push edx
    Push(c, c.eax);  // 0045B314 push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0045B315 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x0045B323);  // 0045B31D call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0045B323 add esp, 0x18
    c.esi = c.eax;  // 0045B326 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0045B32E);  // 0045B328 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0045B330 jz 0x0045B33C
        Push(c, 0x0u);  // 0045B332 push 0x00
        CallAt(c, 0x0011E540, 0x0045B339);  // 0045B334 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0045B339 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045B33C mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0045B340 mov eax, esi
    c.esi = Pop(c);  // 0045B342 pop esi
    W32(c.fs_base, c.ecx);  // 0045B343 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045B34A add esp, 0x10
    return Ret(c);  // 0045B34D ret
}

// Scr_CallThread_ent_arrvec_hash_hash_PROLOGUE (0045DF80): calls the script interface's ScrIface_Alloc, AeThreadFunctor4_ent_arrvec_hash_hash_PROLOGUE_Ctor, the script interface's Scr_BeginThread, the script interface's Scr_InThread, Scr_WaitFrames; in an SEH frame, its script strings released
void Scr_CallThread_ent_arrvec_hash_hash_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045DF80 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045DF82 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045DF87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045DF8D push eax
    W32(c.fs_base, c.esp);  // 0045DF8E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045DF95 push ecx
    Push(c, 0x20u);  // 0045DF96 push 0x20
    CallAt(c, R32(0x922928u), 0x0045DF9E);  // 0045DF98 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045DF9E add esp, 0x04
    W32(c.esp, c.eax);  // 0045DFA1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045DFA6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045DFAE jz 0x0045DFD2
        c.ecx = R32(c.esp + 0x34u);  // 0045DFB0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0045DFB4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0045DFB8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045DFB9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0045DFBD push edx
        Push(c, c.ecx);  // 0045DFBE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045DFBF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0045DFC3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0045DFC7 push edx
        Push(c, c.ecx);  // 0045DFC8 push ecx
        c.ecx = c.eax;  // 0045DFC9 mov ecx, eax
        CallAt(c, 0x0045D240, 0x0045DFD0);  // 0045DFCB call 0x0045D240
        goto loc_0045DFD4;  // 0045DFD0 jmp 0x0045DFD4
    }
    c.eax = 0u;  // 0045DFD2 xor eax, eax
loc_0045DFD4:
    c.edx = R32(c.esp + 0x14u);  // 0045DFD4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045DFD8 mov ecx, [esp+0x20]
    Push(c, c.esi);  // 0045DFDC push esi
    Push(c, c.edx);  // 0045DFDD push edx
    c.edx = R32(c.esp + 0x24u);  // 0045DFDE mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045DFE2 push eax
    c.eax = R32(c.esp + 0x34u);  // 0045DFE3 mov eax, [esp+0x34]
    Push(c, c.eax);  // 0045DFE7 push eax
    c.eax = R32(c.esp + 0x28u);  // 0045DFE8 mov eax, [esp+0x28]
    Push(c, c.ecx);  // 0045DFEC push ecx
    Push(c, c.edx);  // 0045DFED push edx
    Push(c, c.eax);  // 0045DFEE push eax
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 0045DFEF mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, R32(0x922168u), 0x0045DFFD);  // 0045DFF7 call [0x00922168]
    c.esp = c.esp + 0x18u;  // 0045DFFD add esp, 0x18
    c.esi = c.eax;  // 0045E000 mov esi, eax
    CallAt(c, R32(0x92218Cu), 0x0045E008);  // 0045E002 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 0045E00A jz 0x0045E016
        Push(c, 0x0u);  // 0045E00C push 0x00
        CallAt(c, 0x0011E540, 0x0045E013);  // 0045E00E call 0x0011E540
        c.esp = c.esp + 0x4u;  // 0045E013 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 0045E016 mov ecx, [esp+0x08]
    c.eax = c.esi;  // 0045E01A mov eax, esi
    c.esi = Pop(c);  // 0045E01C pop esi
    W32(c.fs_base, c.ecx);  // 0045E01D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0045E024 add esp, 0x10
    return Ret(c);  // 0045E027 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A2F0) { decomp::BroLvl_prologue_SpawnVehicleDrone(ctx); }
DECOMP_FUNC(0041EE80) { decomp::BroLvl_prologue_Spawn_Mission_Call15C390Then16FA40_script_origin(ctx); }
DECOMP_FUNC(0041F3A0) { decomp::BroLvl_prologue_SetGoalPos_Wait(ctx); }
DECOMP_FUNC(0041FBE0) { decomp::BroLvl_prologue_WaitTill_ScrEnt_GetScriptNoteworthy_delete(ctx); }
DECOMP_FUNC(00425330) { decomp::BroLvl_prologue_EndOn_WaitTill(ctx); }
DECOMP_FUNC(004253F0) { decomp::BroLvl_prologue_EndOn_WaitTill_4253F0(ctx); }
DECOMP_FUNC(00425810) { decomp::BroLvl_prologue_PlaySound_Wait_us_aa_death(ctx); }
DECOMP_FUNC(004263F0) { decomp::BroLvl_prologue_HashName_SetEntVar_prologue_Health_Reset(ctx); }
DECOMP_FUNC(0042D2B0) { decomp::BroLvl_prologue_StartThread_ent_str_PROLOGUE_WaitTill_PRO_E03L06_KEL_LetsGo(ctx); }
DECOMP_FUNC(0042F090) { decomp::BroLvl_prologue_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(00431170) { decomp::BroLvl_prologue_DynArray_Resize_AnimSingleAtNode(ctx); }
DECOMP_FUNC(00437CB0) { decomp::BroLvl_prologue_PtrVector_Assign_PROLOGUE_45C270_Free(ctx); }
DECOMP_FUNC(00452F10) { decomp::BroLvl_prologue_SpawnVehicleDrone_452F10(ctx); }
DECOMP_FUNC(00453090) { decomp::BroLvl_prologue_SpawnVehicleDrone_453090(ctx); }
DECOMP_FUNC(00453150) { decomp::BroLvl_prologue_SpawnVehicleDrone_453150(ctx); }
DECOMP_FUNC(0045B2B0) { decomp::Scr_CallThread_ent_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045DF80) { decomp::Scr_CallThread_ent_arrvec_hash_hash_PROLOGUE(ctx); }
