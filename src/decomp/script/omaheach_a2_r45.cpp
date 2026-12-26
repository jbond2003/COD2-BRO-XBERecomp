// script / OMAHEACH mission section, agent 2 round 45: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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
// st(i) of the x87 stack
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
// fstp dword [a]: st0 stored as a float and popped
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}

// BroLvl_omaheach_WaitTill_GetVehicleNode_targetname (0069F2F0): calls Scr_WaitTill, the script interface's GScr_GetVehicleNode ("targetname", "tank_start_node"), the script interface's GScr_SpawnVehicle ("ShermanTank", "tank_dozer", "v_sherman_bulldozer"), Scr_Wait, Scr_StartThread_ent_str_PROLOGUE, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_PlaySound ("tankMove"), Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "tank_node1"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_FreeSound, ScrWait_NotifyName ("mine3_enemies"), Scr_Wait, the script interface's GScr_Vehicle_SetSpeedMode2, the script interface's GScr_PlaySound ("tankMove"), the script interface's GScr_GetVehicleNode ("targetname", "tank_node2"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_FreeSound, Scr_WaitTill, the script interface's GScr_Vehicle_SetSpeedMode2, the script interface's GScr_PlaySound ("tankMove"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_GetVehicleNode ("targetname", "tank_node3"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_GetNode ("targetname", "post_blow_chain"), the script interface's GScr_SetGoalNode, the script interface's GScr_GetVehicleNode ("targetname", "blow_barrier"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), Scr_GetEntArray ("temp_barrier"), DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("dozer_push_barricade"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize, the script interface's GScr_Delete, Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_GetEntArray ("tk_start"), ScrWait_NotifyName ("trigger"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_FreeSound, the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, the script interface's ScrEnt_GetOrigin, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Scr_DistanceSquared, DynArray_Resize, Mission_Call128430_Undef, the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, the script interface's ScrEnt_GetOrigin, the script interface's ScrEnt_GetHealth, the script interface's GScr_DoDamage, Scr_HashName ("objective_complete_2"), the script interface's Scr_QueueNotify, the script interface's GScr_SaveCheckpoint ("barricade"), Scr_Free (2 times) (notify hashes 0xFFFFFFFF, 0x40A00000, 0x3E800000, 0x40400000, 0x7CFBE451, 0x40000000, 0x42C80000, 0x43960000, 0x44000000); sets to 1 the byte +0x98 of an object it holds (the level object for a notify); threads of BroScr_TankInit_2, BroScr_TurretStutterCall, BroLvl_omaha_beach_TankCoverLines, BroLvl_omaha_beach_TankKiller; in an SEH frame, its script strings released
void BroLvl_omaheach_WaitTill_GetVehicleNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    c.eax = R32(c.fs_base);  // 0069F2F0 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 0069F2F6 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 0069F2FC push 0xFFFFFFFF
    Push(c, 0x35C60Eu);  // 0069F2FE push 0x35C60E
    Push(c, c.eax);  // 0069F303 push eax
    W32(c.fs_base, c.esp);  // 0069F304 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 0069F30B sub esp, 0x70
    Push(c, c.ebx);  // 0069F30E push ebx
    Push(c, c.ebp);  // 0069F30F push ebp
    c.ebp = 0u;  // 0069F310 xor ebp, ebp
    ua = c.ecx; ub = c.ebp;
    Push(c, c.esi);  // 0069F314 push esi
    Push(c, c.edi);  // 0069F315 push edi
    if (ua != ub) {  // 0069F316 jz 0x0069F31D
        c.ecx = c.ecx + 0x4u;  // 0069F318 add ecx, 0x04
        goto loc_0069F31F;  // 0069F31B jmp 0x0069F31F
    }
    c.ecx = 0u;  // 0069F31D xor ecx, ecx
loc_0069F31F:
    c.eax = 0x3C3A5032u;  // 0069F31F mov eax, 0x3C3A5032
    Push(c, c.eax);  // 0069F324 push eax
    Push(c, c.ecx);  // 0069F325 push ecx
    W32(c.esp + 0x30u, c.esp);  // 0069F326 mov [esp+0x30], esp
    c.ecx = R32(c.ecx);  // 0069F32A mov ecx, [ecx]
    c.eax = c.esp;  // 0069F32C mov eax, esp
    W32(c.eax, c.ecx);  // 0069F32E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0069F335);  // 0069F330 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0069F335 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0069F338 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069F33D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069F346);  // 0069F341 call 0x0011EB50
    Push(c, 0x816CE0u);  // 0069F346 push 0x816CE0
    c.ecx = c.esp + 0x18u;  // 0069F34B lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, c.ebp);  // 0069F34F mov [esp+0x8C], ebp
    CallAt(c, 0x0011EB50, 0x0069F35B);  // 0069F356 call 0x0011EB50
    Push(c, c.ebp);  // 0069F35B push ebp
    Push(c, c.ebp);  // 0069F35C push ebp
    c.edx = c.esp + 0x20u;  // 0069F35D lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069F361 push edx
    c.eax = c.esp + 0x20u;  // 0069F362 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0069F366 push eax
    W8(c.esp + 0x98u, uint8_t(0x1u));  // 0069F367 mov byte ptr [esp+0x98], 0x01
    CallAt(c, R32(0x9221D0u), 0x0069F375);  // 0069F36F call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069F375 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0069F378 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.eax);  // 0069F37C mov [esp+0x28], eax
    W8(c.esp + 0x88u, uint8_t(0x0u));  // 0069F380 mov byte ptr [esp+0x88], 0x00
    CallAt(c, 0x0011D640, 0x0069F38D);  // 0069F388 call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069F38D or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 0069F390 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.edi);  // 0069F394 mov [esp+0x88], edi
    CallAt(c, 0x0011D640, 0x0069F3A0);  // 0069F39B call 0x0011D640
    Push(c, 0x7F7930u);  // 0069F3A0 push 0x7F7930
    c.ecx = c.esp + 0x20u;  // 0069F3A5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069F3AE);  // 0069F3A9 call 0x0011EB50
    Push(c, 0x816AE0u);  // 0069F3AE push 0x816AE0
    c.ecx = c.esp + 0x18u;  // 0069F3B3 lea ecx, [esp+0x18]
    W32(c.esp + 0x8Cu, 0x2u);  // 0069F3B7 mov dword ptr [esp+0x8C], 0x02
    CallAt(c, 0x0011EB50, 0x0069F3C7);  // 0069F3C2 call 0x0011EB50
    SetLow8(c.ebx, 0x3u);  // 0069F3C7 mov bl, 0x03
    Push(c, 0x816ACCu);  // 0069F3C9 push 0x816ACC
    c.ecx = c.esp + 0x1Cu;  // 0069F3CE lea ecx, [esp+0x1C]
    W8(c.esp + 0x8Cu, uint8_t((c.ebx & 0xFF)));  // 0069F3D2 mov byte ptr [esp+0x8C], bl
    CallAt(c, 0x0011EB50, 0x0069F3DE);  // 0069F3D9 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0069F3DE xorps xmm0, xmm0
    c.ecx = R32(0x921F94u);  // 0069F3E1 mov ecx, [0x00921F94]
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0069F3E7 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0069F3ED movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0069F3F3 movss [esp+0x4C], xmm0
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 0069F3F9 movss [esp+0x50], xmm0
    W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 0069F3FF movss [esp+0x54], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0069F405 movss [esp+0x58], xmm0
    c.eax = R32(c.ecx + 0x8C0u);  // 0069F40B mov eax, [ecx+0x8C0]
    Push(c, c.eax);  // 0069F411 push eax
    c.edx = c.esp + 0x48u;  // 0069F412 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0069F416 push edx
    c.eax = c.esp + 0x58u;  // 0069F417 lea eax, [esp+0x58]
    Push(c, c.eax);  // 0069F41B push eax
    c.ecx = c.esp + 0x28u;  // 0069F41C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069F420 push ecx
    c.edx = c.esp + 0x24u;  // 0069F421 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0069F425 push edx
    c.eax = c.esp + 0x2Cu;  // 0069F426 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0069F42A push eax
    W8(c.esp + 0xA0u, uint8_t(0x4u));  // 0069F42B mov byte ptr [esp+0xA0], 0x04
    CallAt(c, R32(0x9222FCu), 0x0069F439);  // 0069F433 call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 0069F439 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0069F43C lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0069F440 mov esi, eax
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0069F442 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0069F44E);  // 0069F449 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0069F44E lea ecx, [esp+0x14]
    W8(c.esp + 0x88u, uint8_t(0x2u));  // 0069F452 mov byte ptr [esp+0x88], 0x02
    CallAt(c, 0x0011D640, 0x0069F45F);  // 0069F45A call 0x0011D640
    W32(c.esp + 0x88u, c.edi);  // 0069F45F mov [esp+0x88], edi
    c.ecx = c.esp + 0x1Cu;  // 0069F466 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011D640, 0x0069F46F);  // 0069F46A call 0x0011D640
    Push(c, 0x40A00000u);  // 0069F46F push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0069F479);  // 0069F474 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0069F479 add esp, 0x04
    Push(c, 0x922E90u);  // 0069F47C push 0x922E90
    Push(c, c.ecx);  // 0069F481 push ecx
    c.eax = c.esp;  // 0069F482 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F484 mov [esp+0x24], esp
    Push(c, 0x1673C0u);  // 0069F488 push 0x1673C0
    Push(c, c.ebp);  // 0069F48D push ebp
    Push(c, c.ebp);  // 0069F48E push ebp
    Push(c, c.ebp);  // 0069F48F push ebp
    Push(c, c.ebp);  // 0069F490 push ebp
    W32(c.eax, c.esi);  // 0069F491 mov [eax], esi
    CallAt(c, 0x0045A7C0, 0x0069F498);  // 0069F493 call 0x0045A7C0
    Push(c, 0x10u);  // 0069F498 push 0x10
    CallAt(c, R32(0x922928u), 0x0069F4A0);  // 0069F49A call [0x00922928]
    c.esp = c.esp + 0x20u;  // 0069F4A0 add esp, 0x20
    if (c.eax != c.ebp) {  // 0069F4A5 jz 0x0069F4C0
        W32(c.eax, 0x7F4A1Cu);  // 0069F4A7 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x69BFB0u);  // 0069F4AD mov dword ptr [eax+0x04], 0x69BFB0
        W32(c.eax + 0x8u, c.esi);  // 0069F4B4 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xF4240u);  // 0069F4B7 mov dword ptr [eax+0x0C], 0xF4240
        goto loc_0069F4C2;  // 0069F4BE jmp 0x0069F4C2
    }
    c.eax = 0u;  // 0069F4C0 xor eax, eax
loc_0069F4C2:
    Push(c, c.ebp);  // 0069F4C2 push ebp
    Push(c, c.eax);  // 0069F4C3 push eax
    Push(c, c.esi);  // 0069F4C4 push esi
    Push(c, c.ebp);  // 0069F4C5 push ebp
    Push(c, c.ebp);  // 0069F4C6 push ebp
    Push(c, c.ebp);  // 0069F4C7 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069F4CE);  // 0069F4C8 call [0x0092216C]
    c.ecx = c.esp + 0x40u;  // 0069F4CE lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0069F4D2 push ecx
    Push(c, c.esi);  // 0069F4D3 push esi
    CallAt(c, R32(0x92287Cu), 0x0069F4DA);  // 0069F4D4 call [0x0092287C]
    Push(c, c.esi);  // 0069F4DA push esi
    CallAt(c, R32(0x922880u), 0x0069F4E1);  // 0069F4DB call [0x00922880]
    c.esp = c.esp + 0x24u;  // 0069F4E1 add esp, 0x24
    Push(c, 0x7F51D0u);  // 0069F4E4 push 0x7F51D0
    c.ecx = c.esp + 0x20u;  // 0069F4E9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069F4F2);  // 0069F4ED call 0x0011EB50
    Push(c, c.ebp);  // 0069F4F2 push ebp
    Push(c, c.ebp);  // 0069F4F3 push ebp
    Push(c, c.ebp);  // 0069F4F4 push ebp
    c.edx = c.esp + 0x28u;  // 0069F4F5 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0069F4F9 push edx
    Push(c, c.esi);  // 0069F4FA push esi
    W32(c.esp + 0x9Cu, 0x5u);  // 0069F4FB mov dword ptr [esp+0x9C], 0x05
    CallAt(c, R32(0x9221DCu), 0x0069F50C);  // 0069F506 call [0x009221DC]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0069F50C or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069F50F add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069F512 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 0069F516 mov edi, eax
    W32(c.esp + 0x88u, c.ebx);  // 0069F518 mov [esp+0x88], ebx
    CallAt(c, 0x0011D640, 0x0069F524);  // 0069F51F call 0x0011D640
    Push(c, c.ebp);  // 0069F524 push ebp
    CallAt(c, 0x0011E4F0, 0x0069F52A);  // 0069F525 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EB20u));  // 0069F52A movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0069F532 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EC24u));  // 0069F538 movss xmm0, dword ptr [0x0083EC24]
    Push(c, 0x14u);  // 0069F540 push 0x14
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0069F542 movss [esp+0x24], xmm0
    CallAt(c, R32(0x922928u), 0x0069F54E);  // 0069F548 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0069F54E add esp, 0x08
    if (c.eax != c.ebp) {  // 0069F553 jz 0x0069F575
        c.ecx = R32(c.esp + 0x1Cu);  // 0069F555 mov ecx, [esp+0x1C]
        c.edx = R32(c.esp + 0x18u);  // 0069F559 mov edx, [esp+0x18]
        W32(c.eax, 0x7F4A64u);  // 0069F55D mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x13F550u);  // 0069F563 mov dword ptr [eax+0x04], 0x13F550
        W32(c.eax + 0x8u, c.esi);  // 0069F56A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0069F56D mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0069F570 mov [eax+0x10], edx
        goto loc_0069F577;  // 0069F573 jmp 0x0069F577
    }
    c.eax = 0u;  // 0069F575 xor eax, eax
loc_0069F577:
    Push(c, c.ebp);  // 0069F577 push ebp
    Push(c, c.eax);  // 0069F578 push eax
    Push(c, c.esi);  // 0069F579 push esi
    Push(c, c.ebp);  // 0069F57A push ebp
    Push(c, c.ebp);  // 0069F57B push ebp
    Push(c, c.ebp);  // 0069F57C push ebp
    CallAt(c, R32(0x92216Cu), 0x0069F583);  // 0069F57D call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0069F583 add esp, 0x18
    Push(c, 0x82DDA8u);  // 0069F586 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069F58B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069F594);  // 0069F58F call 0x0011EB50
    Push(c, 0x816CD4u);  // 0069F594 push 0x816CD4
    c.ecx = c.esp + 0x20u;  // 0069F599 lea ecx, [esp+0x20]
    W32(c.esp + 0x8Cu, 0x6u);  // 0069F59D mov dword ptr [esp+0x8C], 0x06
    CallAt(c, 0x0011EB50, 0x0069F5AD);  // 0069F5A8 call 0x0011EB50
    Push(c, c.ebp);  // 0069F5AD push ebp
    Push(c, c.ebp);  // 0069F5AE push ebp
    c.eax = c.esp + 0x20u;  // 0069F5AF lea eax, [esp+0x20]
    Push(c, c.eax);  // 0069F5B3 push eax
    c.ecx = c.esp + 0x28u;  // 0069F5B4 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069F5B8 push ecx
    W8(c.esp + 0x98u, uint8_t(0x7u));  // 0069F5B9 mov byte ptr [esp+0x98], 0x07
    CallAt(c, R32(0x9221D0u), 0x0069F5C7);  // 0069F5C1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069F5C7 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0069F5CA lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0069F5CE mov [esp+0x10], eax
    W8(c.esp + 0x88u, uint8_t(0x6u));  // 0069F5D2 mov byte ptr [esp+0x88], 0x06
    CallAt(c, 0x0011D640, 0x0069F5DF);  // 0069F5DA call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0069F5DF lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.ebx);  // 0069F5E3 mov [esp+0x88], ebx
    CallAt(c, 0x0011D640, 0x0069F5EF);  // 0069F5EA call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0069F5EF lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069F5F3 push edx
    Push(c, c.esi);  // 0069F5F4 push esi
    CallAt(c, R32(0x922888u), 0x0069F5FB);  // 0069F5F5 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0069F5FB add esp, 0x08
    Push(c, 0x83ABE8u);  // 0069F5FE push 0x83ABE8
    Push(c, c.ecx);  // 0069F603 push ecx
    c.eax = c.esp;  // 0069F604 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F606 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0069F60A mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069F611);  // 0069F60C call 0x0011E750
    Push(c, 0x40A00000u);  // 0069F611 push 0x40A00000
    Push(c, c.ebp);  // 0069F616 push ebp
    Push(c, c.esi);  // 0069F617 push esi
    CallAt(c, R32(0x922890u), 0x0069F61E);  // 0069F618 call [0x00922890]
    Push(c, c.edi);  // 0069F61E push edi
    CallAt(c, R32(0x9221F4u), 0x0069F625);  // 0069F61F call [0x009221F4]
    c.ecx = R32(0x921F94u);  // 0069F625 mov ecx, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 0069F62B add esp, 0x18
    if (c.ecx != c.ebp) {  // 0069F630 jz 0x0069F637
        c.ecx = c.ecx + 0x4u;  // 0069F632 add ecx, 0x04
        goto loc_0069F639;  // 0069F635 jmp 0x0069F639
    }
    c.ecx = 0u;  // 0069F637 xor ecx, ecx
loc_0069F639:
    Push(c, 0x816CC4u);  // 0069F639 push 0x816CC4
    Push(c, c.ecx);  // 0069F63E push ecx
    c.ecx = R32(c.ecx);  // 0069F63F mov ecx, [ecx]
    c.eax = c.esp;  // 0069F641 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F643 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0069F647 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0069F64E);  // 0069F649 call 0x0011E750
    Push(c, 0x40A00000u);  // 0069F64E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x0069F658);  // 0069F653 call 0x0011E4F0
    Push(c, 0x40A00000u);  // 0069F658 push 0x40A00000
    Push(c, c.esi);  // 0069F65D push esi
    CallAt(c, R32(0x922894u), 0x0069F664);  // 0069F65E call [0x00922894]
    c.esp = c.esp + 0x14u;  // 0069F664 add esp, 0x14
    Push(c, 0x7F51D0u);  // 0069F667 push 0x7F51D0
    c.ecx = c.esp + 0x20u;  // 0069F66C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069F675);  // 0069F670 call 0x0011EB50
    Push(c, c.ebp);  // 0069F675 push ebp
    Push(c, c.ebp);  // 0069F676 push ebp
    Push(c, c.ebp);  // 0069F677 push ebp
    c.edx = c.esp + 0x28u;  // 0069F678 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0069F67C push edx
    Push(c, c.esi);  // 0069F67D push esi
    W32(c.esp + 0x9Cu, 0x8u);  // 0069F67E mov dword ptr [esp+0x9C], 0x08
    CallAt(c, R32(0x9221DCu), 0x0069F68F);  // 0069F689 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069F68F add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069F692 lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 0069F696 mov edi, eax
    W32(c.esp + 0x88u, c.ebx);  // 0069F698 mov [esp+0x88], ebx
    CallAt(c, 0x0011D640, 0x0069F6A4);  // 0069F69F call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069F6A4 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069F6A9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069F6B2);  // 0069F6AD call 0x0011EB50
    c.ebx = 0x9u;  // 0069F6B2 mov ebx, 0x09
    Push(c, 0x816CB8u);  // 0069F6B7 push 0x816CB8
    c.ecx = c.esp + 0x20u;  // 0069F6BC lea ecx, [esp+0x20]
    W32(c.esp + 0x8Cu, c.ebx);  // 0069F6C0 mov [esp+0x8C], ebx
    CallAt(c, 0x0011EB50, 0x0069F6CC);  // 0069F6C7 call 0x0011EB50
    Push(c, c.ebp);  // 0069F6CC push ebp
    Push(c, c.ebp);  // 0069F6CD push ebp
    c.eax = c.esp + 0x20u;  // 0069F6CE lea eax, [esp+0x20]
    Push(c, c.eax);  // 0069F6D2 push eax
    c.ecx = c.esp + 0x28u;  // 0069F6D3 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069F6D7 push ecx
    W8(c.esp + 0x98u, uint8_t(0xAu));  // 0069F6D8 mov byte ptr [esp+0x98], 0x0A
    CallAt(c, R32(0x9221D0u), 0x0069F6E6);  // 0069F6E0 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069F6E6 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0069F6E9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0069F6ED mov [esp+0x10], eax
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0069F6F1 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0069F6FD);  // 0069F6F8 call 0x0011D640
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0069F6FD or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 0069F700 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.ebx);  // 0069F704 mov [esp+0x88], ebx
    CallAt(c, 0x0011D640, 0x0069F710);  // 0069F70B call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0069F710 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069F714 push edx
    Push(c, c.esi);  // 0069F715 push esi
    CallAt(c, R32(0x922888u), 0x0069F71C);  // 0069F716 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0069F71C add esp, 0x08
    Push(c, 0x83ABE8u);  // 0069F71F push 0x83ABE8
    Push(c, c.ecx);  // 0069F724 push ecx
    c.eax = c.esp;  // 0069F725 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F727 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0069F72B mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069F732);  // 0069F72D call 0x0011E750
    Push(c, 0x40A00000u);  // 0069F732 push 0x40A00000
    Push(c, c.ebp);  // 0069F737 push ebp
    Push(c, c.esi);  // 0069F738 push esi
    CallAt(c, R32(0x922890u), 0x0069F73F);  // 0069F739 call [0x00922890]
    Push(c, c.edi);  // 0069F73F push edi
    CallAt(c, R32(0x9221F4u), 0x0069F746);  // 0069F740 call [0x009221F4]
    c.eax = R32(0x921F94u);  // 0069F746 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 0069F74B add esp, 0x18
    if (c.eax != c.ebp) {  // 0069F750 jz 0x0069F757
        c.ecx = c.eax + 0x4u;  // 0069F752 lea ecx, [eax+0x04]
        goto loc_0069F759;  // 0069F755 jmp 0x0069F759
    }
    c.ecx = 0u;  // 0069F757 xor ecx, ecx
loc_0069F759:
    c.eax = 0xC4D4F092u;  // 0069F759 mov eax, 0xC4D4F092
    Push(c, c.eax);  // 0069F75E push eax
    Push(c, c.ecx);  // 0069F75F push ecx
    c.ecx = R32(c.ecx);  // 0069F760 mov ecx, [ecx]
    c.eax = c.esp;  // 0069F762 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F764 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0069F768 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0069F76F);  // 0069F76A call 0x0011E570
    Push(c, 0x40A00000u);  // 0069F76F push 0x40A00000
    Push(c, c.esi);  // 0069F774 push esi
    CallAt(c, R32(0x922894u), 0x0069F77B);  // 0069F775 call [0x00922894]
    c.esp = c.esp + 0x10u;  // 0069F77B add esp, 0x10
    Push(c, 0x7F51D0u);  // 0069F77E push 0x7F51D0
    c.ecx = c.esp + 0x20u;  // 0069F783 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069F78C);  // 0069F787 call 0x0011EB50
    Push(c, c.ebp);  // 0069F78C push ebp
    Push(c, c.ebp);  // 0069F78D push ebp
    Push(c, c.ebp);  // 0069F78E push ebp
    c.edx = c.esp + 0x28u;  // 0069F78F lea edx, [esp+0x28]
    Push(c, c.edx);  // 0069F793 push edx
    Push(c, c.esi);  // 0069F794 push esi
    W32(c.esp + 0x9Cu, 0xBu);  // 0069F795 mov dword ptr [esp+0x9C], 0x0B
    CallAt(c, R32(0x9221DCu), 0x0069F7A6);  // 0069F7A0 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069F7A6 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069F7A9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0069F7AD mov [esp+0x14], eax
    W32(c.esp + 0x88u, c.ebx);  // 0069F7B1 mov [esp+0x88], ebx
    CallAt(c, 0x0011D640, 0x0069F7BD);  // 0069F7B8 call 0x0011D640
    c.eax = R32(0x921F94u);  // 0069F7BD mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 0069F7C4 jz 0x0069F7CB
        c.eax = c.eax + 0x4u;  // 0069F7C6 add eax, 0x04
        goto loc_0069F7CD;  // 0069F7C9 jmp 0x0069F7CD
    }
    c.eax = 0u;  // 0069F7CB xor eax, eax
loc_0069F7CD:
    c.edi = R32(c.eax);  // 0069F7CD mov edi, [eax]
    Push(c, 0xCu);  // 0069F7CF push 0x0C
    CallAt(c, R32(0x922928u), 0x0069F7D7);  // 0069F7D1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069F7D7 add esp, 0x04
    if (c.eax != c.ebp) {  // 0069F7DC jz 0x0069F7F0
        W32(c.eax, 0x7F5BA0u);  // 0069F7DE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69A1C0u);  // 0069F7E4 mov dword ptr [eax+0x04], 0x69A1C0
        W32(c.eax + 0x8u, c.edi);  // 0069F7EB mov [eax+0x08], edi
        goto loc_0069F7F2;  // 0069F7EE jmp 0x0069F7F2
    }
    c.eax = 0u;  // 0069F7F0 xor eax, eax
loc_0069F7F2:
    Push(c, c.ebp);  // 0069F7F2 push ebp
    Push(c, c.eax);  // 0069F7F3 push eax
    Push(c, c.edi);  // 0069F7F4 push edi
    Push(c, c.ebp);  // 0069F7F5 push ebp
    Push(c, c.ebp);  // 0069F7F6 push ebp
    Push(c, c.ebp);  // 0069F7F7 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069F7FE);  // 0069F7F8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0069F7FE add esp, 0x18
    Push(c, 0x82DDA8u);  // 0069F801 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069F806 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069F80F);  // 0069F80A call 0x0011EB50
    Push(c, 0x816CACu);  // 0069F80F push 0x816CAC
    c.ecx = c.esp + 0x20u;  // 0069F814 lea ecx, [esp+0x20]
    W32(c.esp + 0x8Cu, 0xCu);  // 0069F818 mov dword ptr [esp+0x8C], 0x0C
    CallAt(c, 0x0011EB50, 0x0069F828);  // 0069F823 call 0x0011EB50
    Push(c, c.ebp);  // 0069F828 push ebp
    Push(c, c.ebp);  // 0069F829 push ebp
    c.eax = c.esp + 0x20u;  // 0069F82A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0069F82E push eax
    c.ecx = c.esp + 0x28u;  // 0069F82F lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069F833 push ecx
    W8(c.esp + 0x98u, uint8_t(0xDu));  // 0069F834 mov byte ptr [esp+0x98], 0x0D
    CallAt(c, R32(0x9221D0u), 0x0069F842);  // 0069F83C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069F842 add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0069F845 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0069F849 mov [esp+0x10], eax
    W8(c.esp + 0x88u, uint8_t(0xCu));  // 0069F84D mov byte ptr [esp+0x88], 0x0C
    CallAt(c, 0x0011D640, 0x0069F85A);  // 0069F855 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0069F85A lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.ebx);  // 0069F85E mov [esp+0x88], ebx
    CallAt(c, 0x0011D640, 0x0069F86A);  // 0069F865 call 0x0011D640
    c.edx = c.esp + 0x10u;  // 0069F86A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0069F86E push edx
    Push(c, c.esi);  // 0069F86F push esi
    CallAt(c, R32(0x922888u), 0x0069F876);  // 0069F870 call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0069F876 add esp, 0x08
    Push(c, 0x83ABE8u);  // 0069F879 push 0x83ABE8
    Push(c, c.ecx);  // 0069F87E push ecx
    c.eax = c.esp;  // 0069F87F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F881 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0069F885 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069F88C);  // 0069F887 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069F88C add esp, 0x08
    Push(c, 0x82DDA8u);  // 0069F88F push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069F894 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069F89D);  // 0069F898 call 0x0011EB50
    c.ebx = 0xEu;  // 0069F89D mov ebx, 0x0E
    Push(c, 0x816C9Cu);  // 0069F8A2 push 0x816C9C
    c.ecx = c.esp + 0x20u;  // 0069F8A7 lea ecx, [esp+0x20]
    W32(c.esp + 0x8Cu, c.ebx);  // 0069F8AB mov [esp+0x8C], ebx
    CallAt(c, 0x0011EB50, 0x0069F8B7);  // 0069F8B2 call 0x0011EB50
    Push(c, c.ebp);  // 0069F8B7 push ebp
    Push(c, c.ebp);  // 0069F8B8 push ebp
    c.eax = c.esp + 0x20u;  // 0069F8B9 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0069F8BD push eax
    c.ecx = c.esp + 0x28u;  // 0069F8BE lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069F8C2 push ecx
    W8(c.esp + 0x98u, uint8_t(0xFu));  // 0069F8C3 mov byte ptr [esp+0x98], 0x0F
    CallAt(c, R32(0x9221CCu), 0x0069F8D1);  // 0069F8CB call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069F8D1 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0069F8D4 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x20u, c.eax);  // 0069F8D9 mov [esp+0x20], eax
    if (ua == ub) {  // 0069F8DD jnz 0x0069F8E3
        W32(c.esp + 0x20u, c.ebp);  // 0069F8DF mov [esp+0x20], ebp
    }
    c.ecx = c.esp + 0x1Cu;  // 0069F8E3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t((c.ebx & 0xFF)));  // 0069F8E7 mov byte ptr [esp+0x88], bl
    CallAt(c, 0x0011D640, 0x0069F8F3);  // 0069F8EE call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0069F8F3 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.edi);  // 0069F8F7 mov [esp+0x88], edi
    CallAt(c, 0x0011D640, 0x0069F903);  // 0069F8FE call 0x0011D640
    c.edx = R32(0x921F94u);  // 0069F903 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 0069F909 mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x20u;  // 0069F90F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069F913 push ecx
    Push(c, c.eax);  // 0069F914 push eax
    CallAt(c, R32(0x922618u), 0x0069F91B);  // 0069F915 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 0069F91B add esp, 0x08
    Push(c, 0x82DDA8u);  // 0069F91E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0069F923 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0069F92C);  // 0069F927 call 0x0011EB50
    Push(c, 0x816C8Cu);  // 0069F92C push 0x816C8C
    c.ecx = c.esp + 0x20u;  // 0069F931 lea ecx, [esp+0x20]
    W32(c.esp + 0x8Cu, 0x10u);  // 0069F935 mov dword ptr [esp+0x8C], 0x10
    CallAt(c, 0x0011EB50, 0x0069F945);  // 0069F940 call 0x0011EB50
    Push(c, c.ebp);  // 0069F945 push ebp
    Push(c, c.ebp);  // 0069F946 push ebp
    c.edx = c.esp + 0x20u;  // 0069F947 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069F94B push edx
    c.eax = c.esp + 0x28u;  // 0069F94C lea eax, [esp+0x28]
    Push(c, c.eax);  // 0069F950 push eax
    W8(c.esp + 0x98u, uint8_t(0x11u));  // 0069F951 mov byte ptr [esp+0x98], 0x11
    CallAt(c, R32(0x9221D0u), 0x0069F95F);  // 0069F959 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069F95F add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0069F962 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 0069F966 mov [esp+0x10], eax
    W8(c.esp + 0x88u, uint8_t(0x10u));  // 0069F96A mov byte ptr [esp+0x88], 0x10
    CallAt(c, 0x0011D640, 0x0069F977);  // 0069F972 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0069F977 lea ecx, [esp+0x18]
    W32(c.esp + 0x88u, c.edi);  // 0069F97B mov [esp+0x88], edi
    CallAt(c, 0x0011D640, 0x0069F987);  // 0069F982 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0069F987 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069F98B push ecx
    Push(c, c.esi);  // 0069F98C push esi
    CallAt(c, R32(0x922888u), 0x0069F993);  // 0069F98D call [0x00922888]
    c.esp = c.esp + 0x8u;  // 0069F993 add esp, 0x08
    Push(c, 0x83ABE8u);  // 0069F996 push 0x83ABE8
    Push(c, c.ecx);  // 0069F99B push ecx
    c.eax = c.esp;  // 0069F99C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0069F99E mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0069F9A2 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069F9A9);  // 0069F9A4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069F9A9 add esp, 0x08
    W32(c.esp + 0x2Cu, c.ebp);  // 0069F9AC mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0069F9B0 mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 0069F9B4 mov [esp+0x34], ebp
    Push(c, 0x816B00u);  // 0069F9B8 push 0x816B00
    c.ecx = c.esp + 0x20u;  // 0069F9BD lea ecx, [esp+0x20]
    W32(c.esp + 0x8Cu, 0x12u);  // 0069F9C1 mov dword ptr [esp+0x8C], 0x12
    CallAt(c, 0x0011EB50, 0x0069F9D1);  // 0069F9CC call 0x0011EB50
    Push(c, c.ebp);  // 0069F9D1 push ebp
    c.edx = c.esp + 0x30u;  // 0069F9D2 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0069F9D6 push edx
    c.eax = 0xD786B4Cu;  // 0069F9D7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 0069F9DC push eax
    c.eax = c.esp + 0x28u;  // 0069F9DD lea eax, [esp+0x28]
    Push(c, c.eax);  // 0069F9E1 push eax
    W8(c.esp + 0x98u, uint8_t(0x13u));  // 0069F9E2 mov byte ptr [esp+0x98], 0x13
    CallAt(c, 0x0011F5D0, 0x0069F9EF);  // 0069F9EA call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069F9EF add esp, 0x10
    c.ecx = c.esp + 0x1Cu;  // 0069F9F2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069F9F6 mov byte ptr [esp+0x88], 0x12
    CallAt(c, 0x0011D640, 0x0069FA03);  // 0069F9FE call 0x0011D640
    c.eax = R32(c.esp + 0x34u);  // 0069FA03 mov eax, [esp+0x34]
    c.ecx = 0u;  // 0069FA07 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0069FA0B setnle cl
    if (c.ecx == c.ebp) goto loc_0069FB3A;  // 0069FA10 jz 0x0069FB3A
    c.edi = 0x1u;  // 0069FA16 mov edi, 0x01
    goto loc_0069FA20;  // 0069FA1B jmp 0x0069FA20
loc_0069FA20:
    c.ecx = c.edi - 0x1u;  // 0069FA20 lea ecx, [edi-0x01]
    if (c.ecx < c.eax) {  // 0069FA25 jnb 0x0069FA2F
        c.ecx = R32(c.esp + 0x2Cu);  // 0069FA27 mov ecx, [esp+0x2C]
        c.ecx = c.ecx + c.ebp;  // 0069FA2B add ecx, ebp
        goto loc_0069FA44;  // 0069FA2D jmp 0x0069FA44
    }
    c.edx = c.edi + 0x3u;  // 0069FA2F lea edx, [edi+0x03]
    Push(c, c.edx);  // 0069FA32 push edx
    Push(c, c.edi);  // 0069FA33 push edi
    c.ecx = c.esp + 0x34u;  // 0069FA34 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0069FA3D);  // 0069FA38 call 0x00015A90
    c.eax = R32(c.esp + 0x2Cu);  // 0069FA3D mov eax, [esp+0x2C]
    c.ecx = c.eax + c.ebp * 1;  // 0069FA41 lea ecx, [eax+ebp*1]
loc_0069FA44:
    c.edx = c.esp + 0x24u;  // 0069FA44 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0069FA48 push edx
    CallAt(c, 0x0011A0D0, 0x0069FA4E);  // 0069FA49 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x24u;  // 0069FA51 lea ecx, [esp+0x24]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0069FA55 setnz bl
    CallAt(c, 0x0011D640, 0x0069FA5D);  // 0069FA58 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0069FAE9;  // 0069FA5F jz 0x0069FAE9
    Push(c, 0x816C74u);  // 0069FA65 push 0x816C74
    c.ecx = c.esp + 0x20u;  // 0069FA6A lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069FA73);  // 0069FA6E call 0x0011EB50
    c.eax = R32(c.esp + 0x34u);  // 0069FA73 mov eax, [esp+0x34]
    c.ebx = c.edi - 0x1u;  // 0069FA77 lea ebx, [edi-0x01]
    ua = c.ebx; ub = c.eax;
    W8(c.esp + 0x88u, uint8_t(0x14u));  // 0069FA7C mov byte ptr [esp+0x88], 0x14
    if (ua < ub) {  // 0069FA84 jnb 0x0069FA8E
        c.eax = R32(c.esp + 0x2Cu);  // 0069FA86 mov eax, [esp+0x2C]
        c.eax = c.eax + c.ebp;  // 0069FA8A add eax, ebp
        goto loc_0069FAA3;  // 0069FA8C jmp 0x0069FAA3
    }
    c.ecx = c.edi + 0x3u;  // 0069FA8E lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069FA91 push ecx
    Push(c, c.edi);  // 0069FA92 push edi
    c.ecx = c.esp + 0x34u;  // 0069FA93 lea ecx, [esp+0x34]
    CallAt(c, 0x00015A90, 0x0069FA9C);  // 0069FA97 call 0x00015A90
    c.edx = R32(c.esp + 0x2Cu);  // 0069FA9C mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 0069FAA0 lea eax, [edx+ebp*1]
loc_0069FAA3:
    c.eax = R32(c.eax);  // 0069FAA3 mov eax, [eax]
    Push(c, 0x0u);  // 0069FAA5 push 0x00
    Push(c, 0x0u);  // 0069FAA7 push 0x00
    Push(c, 0x0u);  // 0069FAA9 push 0x00
    c.ecx = c.esp + 0x28u;  // 0069FAAB lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0069FAAF push ecx
    Push(c, c.eax);  // 0069FAB0 push eax
    CallAt(c, R32(0x9221DCu), 0x0069FAB7);  // 0069FAB1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069FAB7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069FABA lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069FABE mov byte ptr [esp+0x88], 0x12
    CallAt(c, 0x0011D640, 0x0069FACB);  // 0069FAC6 call 0x0011D640
    Push(c, 0x3E800000u);  // 0069FACB push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0069FAD5);  // 0069FAD0 call 0x0011E4F0
    c.eax = R32(c.esp + 0x38u);  // 0069FAD5 mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0069FAD9 add esp, 0x04
    if (c.ebx >= c.eax) goto loc_0069FAFD;  // 0069FADE jnb 0x0069FAFD
    c.edx = R32(c.esp + 0x2Cu);  // 0069FAE0 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 0069FAE4 lea eax, [edx+ebp*1]
    goto loc_0069FB12;  // 0069FAE7 jmp 0x0069FB12
loc_0069FAE9:
    c.ecx = R32(c.esp + 0x34u);  // 0069FAE9 mov ecx, [esp+0x34]
    c.eax = c.edi - 0x1u;  // 0069FAED lea eax, [edi-0x01]
    if (c.eax >= c.ecx) goto loc_0069FAFD;  // 0069FAF2 jnb 0x0069FAFD
    c.edx = R32(c.esp + 0x2Cu);  // 0069FAF4 mov edx, [esp+0x2C]
    c.eax = c.edx + c.ebp * 1;  // 0069FAF8 lea eax, [edx+ebp*1]
    goto loc_0069FB12;  // 0069FAFB jmp 0x0069FB12
loc_0069FAFD:
    c.eax = c.edi + 0x3u;  // 0069FAFD lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069FB00 push eax
    c.ecx = c.esp + 0x30u;  // 0069FB01 lea ecx, [esp+0x30]
    Push(c, c.edi);  // 0069FB05 push edi
    CallAt(c, 0x00015A90, 0x0069FB0B);  // 0069FB06 call 0x00015A90
    c.ecx = R32(c.esp + 0x2Cu);  // 0069FB0B mov ecx, [esp+0x2C]
    c.eax = c.ecx + c.ebp * 1;  // 0069FB0F lea eax, [ecx+ebp*1]
loc_0069FB12:
    c.eax = R32(c.eax);  // 0069FB12 mov eax, [eax]
    Push(c, c.eax);  // 0069FB14 push eax
    CallAt(c, R32(0x922540u), 0x0069FB1B);  // 0069FB15 call [0x00922540]
    c.eax = R32(c.esp + 0x38u);  // 0069FB1B mov eax, [esp+0x38]
    c.esp = c.esp + 0x4u;  // 0069FB1F add esp, 0x04
    c.edi = c.edi + 1u;  // 0069FB22 inc edi
    c.ecx = 0u;  // 0069FB23 xor ecx, ecx
    c.ebp = c.ebp + 0x4u;  // 0069FB25 add ebp, 0x04
    c.edx = c.edi - 0x1u;  // 0069FB28 lea edx, [edi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0069FB2D setl cl
    if (c.ecx != 0) goto loc_0069FA20;  // 0069FB32 jnz 0x0069FA20
    c.ebp = 0u;  // 0069FB38 xor ebp, ebp
loc_0069FB3A:
    Push(c, 0x40400000u);  // 0069FB3A push 0x40400000
    CallAt(c, 0x0011E4F0, 0x0069FB44);  // 0069FB3F call 0x0011E4F0
    Push(c, 0x7CFBE451u);  // 0069FB44 push 0x7CFBE451
    Push(c, c.esi);  // 0069FB49 push esi
    CallAt(c, R32(0x9221A4u), 0x0069FB50);  // 0069FB4A call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0069FB50 add esp, 0x0C
    Push(c, 0x816C68u);  // 0069FB53 push 0x816C68
    c.ecx = c.esp + 0x20u;  // 0069FB58 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069FB61);  // 0069FB5C call 0x0011EB50
    Push(c, c.ebp);  // 0069FB61 push ebp
    Push(c, c.ebp);  // 0069FB62 push ebp
    Push(c, c.ebp);  // 0069FB63 push ebp
    c.eax = c.esp + 0x28u;  // 0069FB64 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 0069FB68 push 0xD786B4C
    Push(c, c.eax);  // 0069FB6D push eax
    W8(c.esp + 0x9Cu, uint8_t(0x15u));  // 0069FB6E mov byte ptr [esp+0x9C], 0x15
    CallAt(c, R32(0x9221C4u), 0x0069FB7C);  // 0069FB76 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069FB7C add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0069FB7F lea ecx, [esp+0x1C]
    c.edi = c.eax;  // 0069FB83 mov edi, eax
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069FB85 mov byte ptr [esp+0x88], 0x12
    CallAt(c, 0x0011D640, 0x0069FB92);  // 0069FB8D call 0x0011D640
    Push(c, 0x83AA58u);  // 0069FB92 push 0x83AA58
    Push(c, c.ecx);  // 0069FB97 push ecx
    c.eax = c.esp;  // 0069FB98 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0069FB9A mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 0069FB9E mov [eax], edi
    CallAt(c, 0x0011E750, 0x0069FBA5);  // 0069FBA0 call 0x0011E750
    LoadSS(c, 0, R32(0x83EB20u));  // 0069FBA5 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x10u);  // 0069FBAD push 0x10
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0069FBAF movss [esp+0x30], xmm0
    CallAt(c, R32(0x922928u), 0x0069FBBB);  // 0069FBB5 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0069FBBB add esp, 0x0C
    if (c.eax != c.ebp) {  // 0069FBC0 jz 0x0069FBDB
        c.ecx = R32(c.esp + 0x24u);  // 0069FBC2 mov ecx, [esp+0x24]
        W32(c.eax, 0x7F4A70u);  // 0069FBC6 mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x4u, 0x697410u);  // 0069FBCC mov dword ptr [eax+0x04], 0x697410
        W32(c.eax + 0x8u, c.edi);  // 0069FBD3 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ecx);  // 0069FBD6 mov [eax+0x0C], ecx
        goto loc_0069FBDD;  // 0069FBD9 jmp 0x0069FBDD
    }
    c.eax = 0u;  // 0069FBDB xor eax, eax
loc_0069FBDD:
    Push(c, c.ebp);  // 0069FBDD push ebp
    Push(c, c.eax);  // 0069FBDE push eax
    Push(c, c.edi);  // 0069FBDF push edi
    Push(c, c.ebp);  // 0069FBE0 push ebp
    Push(c, c.ebp);  // 0069FBE1 push ebp
    Push(c, c.ebp);  // 0069FBE2 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069FBE9);  // 0069FBE3 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 0069FBE9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 0069FBEE add esp, 0x18
    if (c.eax != c.ebp) {  // 0069FBF3 jz 0x0069FBFA
        c.eax = c.eax + 0x4u;  // 0069FBF5 add eax, 0x04
        goto loc_0069FBFC;  // 0069FBF8 jmp 0x0069FBFC
    }
    c.eax = 0u;  // 0069FBFA xor eax, eax
loc_0069FBFC:
    c.edi = R32(c.eax);  // 0069FBFC mov edi, [eax]
    Push(c, 0xCu);  // 0069FBFE push 0x0C
    CallAt(c, R32(0x922928u), 0x0069FC06);  // 0069FC00 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069FC06 add esp, 0x04
    if (c.eax != c.ebp) {  // 0069FC0B jz 0x0069FC1F
        W32(c.eax, 0x7F5BA0u);  // 0069FC0D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69A430u);  // 0069FC13 mov dword ptr [eax+0x04], 0x69A430
        W32(c.eax + 0x8u, c.edi);  // 0069FC1A mov [eax+0x08], edi
        goto loc_0069FC21;  // 0069FC1D jmp 0x0069FC21
    }
    c.eax = 0u;  // 0069FC1F xor eax, eax
loc_0069FC21:
    Push(c, c.ebp);  // 0069FC21 push ebp
    Push(c, c.eax);  // 0069FC22 push eax
    Push(c, c.edi);  // 0069FC23 push edi
    Push(c, c.ebp);  // 0069FC24 push ebp
    Push(c, c.ebp);  // 0069FC25 push ebp
    Push(c, c.ebp);  // 0069FC26 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069FC2D);  // 0069FC27 call [0x0092216C]
    Push(c, 0x40000000u);  // 0069FC2D push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0069FC37);  // 0069FC32 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 0069FC37 mov eax, [0x00921F94]
    c.esp = c.esp + 0x1Cu;  // 0069FC3C add esp, 0x1C
    if (c.eax != c.ebp) {  // 0069FC41 jz 0x0069FC48
        c.eax = c.eax + 0x4u;  // 0069FC43 add eax, 0x04
        goto loc_0069FC4A;  // 0069FC46 jmp 0x0069FC4A
    }
    c.eax = 0u;  // 0069FC48 xor eax, eax
loc_0069FC4A:
    c.edi = R32(c.eax);  // 0069FC4A mov edi, [eax]
    Push(c, 0x10u);  // 0069FC4C push 0x10
    CallAt(c, R32(0x922928u), 0x0069FC54);  // 0069FC4E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0069FC54 add esp, 0x04
    if (c.eax != c.ebp) {  // 0069FC59 jz 0x0069FC70
        W32(c.eax, 0x7F4A28u);  // 0069FC5B mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x694FD0u);  // 0069FC61 mov dword ptr [eax+0x04], 0x694FD0
        W32(c.eax + 0x8u, c.edi);  // 0069FC68 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 0069FC6B mov [eax+0x0C], esi
        goto loc_0069FC72;  // 0069FC6E jmp 0x0069FC72
    }
    c.eax = 0u;  // 0069FC70 xor eax, eax
loc_0069FC72:
    Push(c, c.ebp);  // 0069FC72 push ebp
    Push(c, c.eax);  // 0069FC73 push eax
    Push(c, c.edi);  // 0069FC74 push edi
    Push(c, c.ebp);  // 0069FC75 push ebp
    Push(c, c.ebp);  // 0069FC76 push ebp
    Push(c, c.ebp);  // 0069FC77 push ebp
    CallAt(c, R32(0x92216Cu), 0x0069FC7E);  // 0069FC78 call [0x0092216C]
    c.edx = R32(c.esp + 0x2Cu);  // 0069FC7E mov edx, [esp+0x2C]
    Push(c, c.edx);  // 0069FC82 push edx
    CallAt(c, R32(0x9221F4u), 0x0069FC89);  // 0069FC83 call [0x009221F4]
    c.esp = c.esp + 0x1Cu;  // 0069FC89 add esp, 0x1C
    W32(c.esp + 0x38u, c.ebp);  // 0069FC8C mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0069FC90 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 0069FC94 mov [esp+0x40], ebp
    Push(c, 0x83208Cu);  // 0069FC98 push 0x83208C
    c.ecx = c.esp + 0x20u;  // 0069FC9D lea ecx, [esp+0x20]
    W8(c.esp + 0x8Cu, uint8_t(0x16u));  // 0069FCA1 mov byte ptr [esp+0x8C], 0x16
    CallAt(c, 0x0011EB50, 0x0069FCAE);  // 0069FCA9 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 0069FCAE lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069FCB2 push eax
    c.ecx = c.esp + 0x3Cu;  // 0069FCB3 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 0069FCB7 push ecx
    W8(c.esp + 0x90u, uint8_t(0x17u));  // 0069FCB8 mov byte ptr [esp+0x90], 0x17
    CallAt(c, R32(0x9223D0u), 0x0069FCC6);  // 0069FCC0 call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 0069FCC6 add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 0069FCC9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x88u, uint8_t(0x16u));  // 0069FCCD mov byte ptr [esp+0x88], 0x16
    CallAt(c, 0x0011D640, 0x0069FCDA);  // 0069FCD5 call 0x0011D640
    c.ecx = R32(c.esp + 0x40u);  // 0069FCDA mov ecx, [esp+0x40]
    c.eax = 0u;  // 0069FCDE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0069FCE2 setnle al
    if (c.eax == c.ebp) goto loc_0069FE5D;  // 0069FCE7 jz 0x0069FE5D
    c.edi = 0x1u;  // 0069FCED mov edi, 0x01
loc_0069FCF2:
    c.ebx = c.edi - 0x1u;  // 0069FCF2 lea ebx, [edi-0x01]
    if (c.ebx < c.ecx) {  // 0069FCF7 jnb 0x0069FD02
        c.edx = R32(c.esp + 0x38u);  // 0069FCF9 mov edx, [esp+0x38]
        c.eax = c.edx + c.ebp * 1;  // 0069FCFD lea eax, [edx+ebp*1]
        goto loc_0069FD17;  // 0069FD00 jmp 0x0069FD17
    }
    c.eax = c.edi + 0x3u;  // 0069FD02 lea eax, [edi+0x03]
    Push(c, c.eax);  // 0069FD05 push eax
    Push(c, c.edi);  // 0069FD06 push edi
    c.ecx = c.esp + 0x40u;  // 0069FD07 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0069FD10);  // 0069FD0B call 0x00015A90
    c.ecx = R32(c.esp + 0x38u);  // 0069FD10 mov ecx, [esp+0x38]
    c.eax = c.ecx + c.ebp * 1;  // 0069FD14 lea eax, [ecx+ebp*1]
loc_0069FD17:
    c.eax = R32(c.eax);  // 0069FD17 mov eax, [eax]
    Push(c, c.eax);  // 0069FD19 push eax
    CallAt(c, R32(0x922210u), 0x0069FD20);  // 0069FD1A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 0069FD20 add esp, 0x04
    if (c.eax == 0) goto loc_0069FE3F;  // 0069FD25 jz 0x0069FE3F
    c.edx = c.esp + 0x68u;  // 0069FD2B lea edx, [esp+0x68]
    Push(c, c.esi);  // 0069FD2F push esi
    Push(c, c.edx);  // 0069FD30 push edx
    CallAt(c, R32(0x922B20u), 0x0069FD37);  // 0069FD31 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FD37 mov ecx, [eax]
    W32(c.esp + 0x58u, c.ecx);  // 0069FD39 mov [esp+0x58], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FD3D mov edx, [eax+0x04]
    W32(c.esp + 0x5Cu, c.edx);  // 0069FD40 mov [esp+0x5C], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FD44 mov eax, [eax+0x08]
    W32(c.esp + 0x60u, c.eax);  // 0069FD47 mov [esp+0x60], eax
    c.eax = R32(c.esp + 0x48u);  // 0069FD4B mov eax, [esp+0x48]
    c.esp = c.esp + 0x8u;  // 0069FD4F add esp, 0x08
    if (c.ebx < c.eax) {  // 0069FD54 jnb 0x0069FD5F
        c.ecx = R32(c.esp + 0x38u);  // 0069FD56 mov ecx, [esp+0x38]
        c.eax = c.ecx + c.ebp * 1;  // 0069FD5A lea eax, [ecx+ebp*1]
        goto loc_0069FD73;  // 0069FD5D jmp 0x0069FD73
    }
    c.edx = c.edi + 0x3u;  // 0069FD5F lea edx, [edi+0x03]
    Push(c, c.edx);  // 0069FD62 push edx
    Push(c, c.edi);  // 0069FD63 push edi
    c.ecx = c.esp + 0x40u;  // 0069FD64 lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0069FD6D);  // 0069FD68 call 0x00015A90
    c.eax = R32(c.esp + 0x38u);  // 0069FD6D mov eax, [esp+0x38]
    c.eax = c.eax + c.ebp;  // 0069FD71 add eax, ebp
loc_0069FD73:
    c.ecx = R32(c.eax);  // 0069FD73 mov ecx, [eax]
    Push(c, c.ecx);  // 0069FD75 push ecx
    c.edx = c.esp + 0x78u;  // 0069FD76 lea edx, [esp+0x78]
    Push(c, c.edx);  // 0069FD7A push edx
    CallAt(c, R32(0x922B20u), 0x0069FD81);  // 0069FD7B call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FD81 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0069FD83 mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FD87 mov edx, [eax+0x04]
    W32(c.esp + 0x68u, c.edx);  // 0069FD8A mov [esp+0x68], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FD8E mov eax, [eax+0x08]
    c.ecx = c.esp + 0x58u;  // 0069FD91 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 0069FD95 push ecx
    c.edx = c.esp + 0x68u;  // 0069FD96 lea edx, [esp+0x68]
    Push(c, c.edx);  // 0069FD9A push edx
    W32(c.esp + 0x74u, c.eax);  // 0069FD9B mov [esp+0x74], eax
    CallAt(c, R32(0x92226Cu), 0x0069FDA5);  // 0069FD9F call [0x0092226C]
    x87_push(c, double(F(0x816C64u)));  // 0069FDA5 fld [0x00816C64]
    c.esp = c.esp + 0x10u;  // 0069FDAB add esp, 0x10
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 0069FDAE fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 0069FDB0 fstp st0
    if (!(da > db)) goto loc_0069FE3F;  // 0069FDB2 jbe 0x0069FE3F
    LoadSS(c, 0, R32(0x83EF08u));  // 0069FDB8 movss xmm0, dword ptr [0x0083EF08]
    ua = c.ebx; ub = R32(c.esp + 0x40u);
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 0069FDC4 movss [esp+0x24], xmm0
    c.xmm[0] = X86Xmm{};  // 0069FDCA xorps xmm0, xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0069FDCD movss [esp+0x44], xmm0
    LoadSS(c, 0, R32(0x83EF30u));  // 0069FDD3 movss xmm0, dword ptr [0x0083EF30]
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0069FDDB movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0069FDE1 movss xmm0, dword ptr [0x0083EB3C]
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 0069FDE9 movss [esp+0x4C], xmm0
    if (ua < ub) {  // 0069FDEF jnb 0x0069FDF9
        c.eax = R32(c.esp + 0x38u);  // 0069FDF1 mov eax, [esp+0x38]
        c.eax = c.eax + c.ebp;  // 0069FDF5 add eax, ebp
        goto loc_0069FE0E;  // 0069FDF7 jmp 0x0069FE0E
    }
    c.ecx = c.edi + 0x3u;  // 0069FDF9 lea ecx, [edi+0x03]
    Push(c, c.ecx);  // 0069FDFC push ecx
    Push(c, c.edi);  // 0069FDFD push edi
    c.ecx = c.esp + 0x40u;  // 0069FDFE lea ecx, [esp+0x40]
    CallAt(c, 0x00015A90, 0x0069FE07);  // 0069FE02 call 0x00015A90
    c.edx = R32(c.esp + 0x38u);  // 0069FE07 mov edx, [esp+0x38]
    c.eax = c.edx + c.ebp * 1;  // 0069FE0B lea eax, [edx+ebp*1]
loc_0069FE0E:
    c.ecx = R32(c.esp + 0x24u);  // 0069FE0E mov ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069FE12 push ecx
    c.ecx = R32(c.esp + 0x48u);  // 0069FE13 mov ecx, [esp+0x48]
    c.esp = c.esp - 0xCu;  // 0069FE17 sub esp, 0x0C
    c.edx = c.esp;  // 0069FE1A mov edx, esp
    W32(c.edx, c.ecx);  // 0069FE1C mov [edx], ecx
    c.ecx = R32(c.esp + 0x58u);  // 0069FE1E mov ecx, [esp+0x58]
    W32(c.edx + 0x4u, c.ecx);  // 0069FE22 mov [edx+0x04], ecx
    c.ecx = R32(c.esp + 0x5Cu);  // 0069FE25 mov ecx, [esp+0x5C]
    Push(c, c.ecx);  // 0069FE29 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 0069FE2A mov [edx+0x08], ecx
    c.edx = R32(c.eax);  // 0069FE2D mov edx, [eax]
    c.ecx = c.esp;  // 0069FE2F mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 0069FE31 mov [esp+0x30], esp
    W32(c.ecx, c.edx);  // 0069FE35 mov [ecx], edx
    CallAt(c, 0x00132B40, 0x0069FE3C);  // 0069FE37 call 0x00132B40
    c.esp = c.esp + 0x14u;  // 0069FE3C add esp, 0x14
loc_0069FE3F:
    c.ecx = R32(c.esp + 0x40u);  // 0069FE3F mov ecx, [esp+0x40]
    c.edi = c.edi + 1u;  // 0069FE43 inc edi
    c.edx = 0u;  // 0069FE44 xor edx, edx
    c.eax = c.edi - 0x1u;  // 0069FE46 lea eax, [edi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0069FE49 add ebp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 0069FE4E setl dl
    c.eax = c.edx;  // 0069FE51 mov eax, edx
    if (c.eax != 0) goto loc_0069FCF2;  // 0069FE55 jnz 0x0069FCF2
    c.ebp = 0u;  // 0069FE5B xor ebp, ebp
loc_0069FE5D:
    c.eax = c.esp + 0x74u;  // 0069FE5D lea eax, [esp+0x74]
    Push(c, c.esi);  // 0069FE61 push esi
    Push(c, c.eax);  // 0069FE62 push eax
    CallAt(c, R32(0x922B20u), 0x0069FE69);  // 0069FE63 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FE69 mov ecx, [eax]
    W32(c.esp + 0x64u, c.ecx);  // 0069FE6B mov [esp+0x64], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FE6F mov edx, [eax+0x04]
    Push(c, 0x42C80000u);  // 0069FE72 push 0x42C80000
    Push(c, 0x43960000u);  // 0069FE77 push 0x43960000
    W32(c.esp + 0x70u, c.edx);  // 0069FE7C mov [esp+0x70], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FE80 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x6Cu;  // 0069FE83 lea ecx, [esp+0x6C]
    Push(c, 0x44000000u);  // 0069FE87 push 0x44000000
    Push(c, c.ecx);  // 0069FE8C push ecx
    W32(c.esp + 0x7Cu, c.eax);  // 0069FE8D mov [esp+0x7C], eax
    CallAt(c, R32(0x922428u), 0x0069FE97);  // 0069FE91 call [0x00922428]
    c.edx = c.esp + 0x8Cu;  // 0069FE97 lea edx, [esp+0x8C]
    Push(c, c.esi);  // 0069FE9E push esi
    Push(c, c.edx);  // 0069FE9F push edx
    CallAt(c, R32(0x922B20u), 0x0069FEA6);  // 0069FEA0 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0069FEA6 mov ecx, [eax]
    W32(c.esp + 0x7Cu, c.ecx);  // 0069FEA8 mov [esp+0x7C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0069FEAC mov edx, [eax+0x04]
    W32(c.esp + 0x80u, c.edx);  // 0069FEAF mov [esp+0x80], edx
    c.eax = R32(c.eax + 0x8u);  // 0069FEB6 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0069FEB9 push esi
    W32(c.esp + 0x88u, c.eax);  // 0069FEBA mov [esp+0x88], eax
    CallAt(c, R32(0x922B90u), 0x0069FEC7);  // 0069FEC1 call [0x00922B90]
    W32(c.esp + 0x48u, c.eax);  // 0069FEC7 mov [esp+0x48], eax
    { uint32_t ea = (uint32_t)(c.esp + 0x48u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 0069FECB fild [esp+0x48]
    c.ecx = c.esp + 0x80u;  // 0069FECF lea ecx, [esp+0x80]
    Push(c, c.ecx);  // 0069FED6 push ecx
    FstpF(c, c.esp + 0x4Cu);  // 0069FED7 fstp [esp+0x4C]
    c.edx = R32(c.esp + 0x4Cu);  // 0069FEDB mov edx, [esp+0x4C]
    Push(c, c.edx);  // 0069FEDF push edx
    Push(c, c.esi);  // 0069FEE0 push esi
    CallAt(c, R32(0x922558u), 0x0069FEE7);  // 0069FEE1 call [0x00922558]
    c.eax = R32(0x921F94u);  // 0069FEE7 mov eax, [0x00921F94]
    c.esp = c.esp + 0x30u;  // 0069FEEC add esp, 0x30
    if (c.eax != c.ebp) {  // 0069FEF1 jz 0x0069FEF8
        c.esi = c.eax + 0x4u;  // 0069FEF3 lea esi, [eax+0x04]
        goto loc_0069FEFA;  // 0069FEF6 jmp 0x0069FEFA
    }
    c.esi = 0u;  // 0069FEF8 xor esi, esi
loc_0069FEFA:
    c.eax = c.esp + 0x24u;  // 0069FEFA lea eax, [esp+0x24]
    Push(c, 0x815D20u);  // 0069FEFE push 0x815D20
    Push(c, c.eax);  // 0069FF03 push eax
    CallAt(c, 0x0011D890, 0x0069FF09);  // 0069FF04 call 0x0011D890
    c.eax = R32(c.eax);  // 0069FF09 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069FF0B mov ecx, [esi]
    Push(c, c.eax);  // 0069FF0D push eax
    Push(c, c.ecx);  // 0069FF0E push ecx
    CallAt(c, R32(0x9221A4u), 0x0069FF15);  // 0069FF0F call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0069FF15 add esp, 0x10
    Push(c, 0x816C58u);  // 0069FF18 push 0x816C58
    c.ecx = c.esp + 0x28u;  // 0069FF1D lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0069FF26);  // 0069FF21 call 0x0011EB50
    c.eax = R32(c.esp + 0x24u);  // 0069FF26 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x88u, uint8_t(0x18u));  // 0069FF2C mov byte ptr [esp+0x88], 0x18
    if (ua != ub) {  // 0069FF34 jz 0x0069FF3B
        c.eax = c.eax + 0x6u;  // 0069FF36 add eax, 0x06
        goto loc_0069FF3D;  // 0069FF39 jmp 0x0069FF3D
    }
    c.eax = 0u;  // 0069FF3B xor eax, eax
loc_0069FF3D:
    Push(c, c.eax);  // 0069FF3D push eax
    CallAt(c, R32(0x922320u), 0x0069FF44);  // 0069FF3E call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0069FF44 add esp, 0x04
    c.ecx = c.esp + 0x24u;  // 0069FF47 lea ecx, [esp+0x24]
    W8(c.esp + 0x88u, uint8_t(0x16u));  // 0069FF4B mov byte ptr [esp+0x88], 0x16
    CallAt(c, 0x0011D640, 0x0069FF58);  // 0069FF53 call 0x0011D640
    c.eax = R32(c.esp + 0x38u);  // 0069FF58 mov eax, [esp+0x38]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x88u, uint8_t(0x12u));  // 0069FF5E mov byte ptr [esp+0x88], 0x12
    if (ua != ub) {  // 0069FF66 jz 0x0069FF71
        Push(c, c.eax);  // 0069FF68 push eax
        CallAt(c, 0x002F5E10, 0x0069FF6E);  // 0069FF69 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069FF6E add esp, 0x04
    }
    c.eax = R32(c.esp + 0x2Cu);  // 0069FF71 mov eax, [esp+0x2C]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x88u, 0xFFFFFFFFu);  // 0069FF77 mov dword ptr [esp+0x88], 0xFFFFFFFF
    if (ua != ub) {  // 0069FF82 jz 0x0069FF8D
        Push(c, c.eax);  // 0069FF84 push eax
        CallAt(c, 0x002F5E10, 0x0069FF8A);  // 0069FF85 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069FF8A add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x80u);  // 0069FF8D mov ecx, [esp+0x80]
    c.edi = Pop(c);  // 0069FF94 pop edi
    c.esi = Pop(c);  // 0069FF95 pop esi
    c.ebp = Pop(c);  // 0069FF96 pop ebp
    W32(c.fs_base, c.ecx);  // 0069FF97 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069FF9E pop ebx
    c.esp = c.esp + 0x7Cu;  // 0069FF9F add esp, 0x7C
    return Ret(c);  // 0069FFA2 ret
}

// BroLvl_omaha_beach_Second88Bunker (006BB9F0): calls the script interface's GScr_GetEntArray ("origin_2nd_88_explosion"), the script interface's GScr_GetEntArray ("origin_2nd_88_explosion_miss_1"), the script interface's GScr_GetEntArray ("origin_2nd_88_explosion_miss_2"), the script interface's GScr_GetEntArray ("origin_2nd_88_explosion_miss_3"), Scr_GetEntArray ("2nd_88_bunker_top_flak"), the script interface's GScr_GetEntArray ("trigger_2nd_88_explode"), Scr_WaitTill, the script interface's GScr_PlaySound ("shell_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's GScr_PlaySound ("shell_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_PlaySound ("shell_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_PlaySound ("shell_incoming"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Earthquake, the script interface's GScr_ShellShock ("default"), the script interface's Scr_QueueNotify, DynArray_Resize, Scr_HashName ("omaha_depot::BunkerGuyOneDeath"), the script interface's GScr_GetEntVar, DynArray_Resize, Scr_HashName ("omaha_depot::BunkerGuyTwoDeath"), the script interface's GScr_GetEntVar, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's 0x176B0, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize ("script_origin"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize ("script_origin"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8 ("script_origin"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8 ("script_origin"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, DynArray_Resize, the script interface's GScr_IsAlive, ScrIface_Jump9E8 ("script_origin"), ScriptKeyTable_GetArray, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's GScr_Spawn, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, BroScr_DeathPhysicsLaunchNoForce, the script interface's Vehicle_MakeUnusable, the script interface's GScr_GetEntArray ("smk_ruin_plume_md_a", "origin_2nd_88_plume"), the script interface's GScr_PlaySound, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Free (notify hashes 0xFFFFFFFF, 0x75C3B1BC, 0x3FC00000, 0x450CA000, 0x40000000, 0x3E4CCCCD, 0x3E8F5C29, 0x3F266666, 0x40A00000, 0x17EA1A3D, 0x5E241A2A); threads of BroLvl_omaha_beach_DeleteMidDepot; in an SEH frame, its script strings released
void BroLvl_omaha_beach_Second88Bunker(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006BB9F0 push 0xFFFFFFFF
    Push(c, 0x35E663u);  // 006BB9F2 push 0x35E663
    c.eax = R32(c.fs_base);  // 006BB9F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006BB9FD push eax
    W32(c.fs_base, c.esp);  // 006BB9FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x40u;  // 006BBA05 sub esp, 0x40
    Push(c, c.ebx);  // 006BBA08 push ebx
    Push(c, c.ebp);  // 006BBA09 push ebp
    Push(c, c.esi);  // 006BBA0A push esi
    Push(c, c.edi);  // 006BBA0B push edi
    Push(c, 0x8177E4u);  // 006BBA0C push 0x8177E4
    c.ecx = c.esp + 0x14u;  // 006BBA11 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBA1A);  // 006BBA15 call 0x0011EB50
    c.edi = 0u;  // 006BBA1A xor edi, edi
    Push(c, c.edi);  // 006BBA1C push edi
    Push(c, c.edi);  // 006BBA1D push edi
    Push(c, c.edi);  // 006BBA1E push edi
    c.eax = c.esp + 0x1Cu;  // 006BBA1F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006BBA23 push 0xD786B4C
    Push(c, c.eax);  // 006BBA28 push eax
    W32(c.esp + 0x6Cu, c.edi);  // 006BBA29 mov [esp+0x6C], edi
    CallAt(c, R32(0x9221C4u), 0x006BBA33);  // 006BBA2D call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006BBA33 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006BBA36 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBA39 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 006BBA3D mov ebp, eax
    W32(c.esp + 0x58u, c.ebx);  // 006BBA3F mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x006BBA48);  // 006BBA43 call 0x0011D640
    Push(c, 0x818A14u);  // 006BBA48 push 0x818A14
    c.ecx = c.esp + 0x14u;  // 006BBA4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBA56);  // 006BBA51 call 0x0011EB50
    Push(c, c.edi);  // 006BBA56 push edi
    Push(c, c.edi);  // 006BBA57 push edi
    Push(c, c.edi);  // 006BBA58 push edi
    c.ecx = c.esp + 0x1Cu;  // 006BBA59 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006BBA5D push 0xD786B4C
    Push(c, c.ecx);  // 006BBA62 push ecx
    W32(c.esp + 0x6Cu, 0x1u);  // 006BBA63 mov dword ptr [esp+0x6C], 0x01
    CallAt(c, R32(0x9221C4u), 0x006BBA71);  // 006BBA6B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BBA71 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBA74 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006BBA78 mov [esp+0x14], eax
    W32(c.esp + 0x58u, c.ebx);  // 006BBA7C mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x006BBA85);  // 006BBA80 call 0x0011D640
    Push(c, 0x8189F4u);  // 006BBA85 push 0x8189F4
    c.ecx = c.esp + 0x14u;  // 006BBA8A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBA93);  // 006BBA8E call 0x0011EB50
    Push(c, c.edi);  // 006BBA93 push edi
    Push(c, c.edi);  // 006BBA94 push edi
    Push(c, c.edi);  // 006BBA95 push edi
    c.edx = c.esp + 0x1Cu;  // 006BBA96 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006BBA9A push 0xD786B4C
    Push(c, c.edx);  // 006BBA9F push edx
    W32(c.esp + 0x6Cu, 0x2u);  // 006BBAA0 mov dword ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006BBAAE);  // 006BBAA8 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BBAAE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBAB1 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006BBAB5 mov [esp+0x18], eax
    W32(c.esp + 0x58u, c.ebx);  // 006BBAB9 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x006BBAC2);  // 006BBABD call 0x0011D640
    Push(c, 0x8189D4u);  // 006BBAC2 push 0x8189D4
    c.ecx = c.esp + 0x14u;  // 006BBAC7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBAD0);  // 006BBACB call 0x0011EB50
    Push(c, c.edi);  // 006BBAD0 push edi
    Push(c, c.edi);  // 006BBAD1 push edi
    Push(c, c.edi);  // 006BBAD2 push edi
    c.eax = c.esp + 0x1Cu;  // 006BBAD3 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006BBAD7 push 0xD786B4C
    Push(c, c.eax);  // 006BBADC push eax
    W32(c.esp + 0x6Cu, 0x3u);  // 006BBADD mov dword ptr [esp+0x6C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006BBAEB);  // 006BBAE5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BBAEB add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBAEE lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006BBAF2 mov esi, eax
    W32(c.esp + 0x58u, c.ebx);  // 006BBAF4 mov [esp+0x58], ebx
    CallAt(c, 0x0011D640, 0x006BBAFD);  // 006BBAF8 call 0x0011D640
    W32(c.esp + 0x20u, c.edi);  // 006BBAFD mov [esp+0x20], edi
    W32(c.esp + 0x24u, c.edi);  // 006BBB01 mov [esp+0x24], edi
    W32(c.esp + 0x28u, c.edi);  // 006BBB05 mov [esp+0x28], edi
    c.ebx = 0x4u;  // 006BBB09 mov ebx, 0x04
    W32(c.esp + 0x58u, c.ebx);  // 006BBB0E mov [esp+0x58], ebx
    Push(c, 0x81846Cu);  // 006BBB12 push 0x81846C
    c.ecx = c.esp + 0x14u;  // 006BBB17 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBB20);  // 006BBB1B call 0x0011EB50
    Push(c, c.edi);  // 006BBB20 push edi
    c.ecx = c.esp + 0x24u;  // 006BBB21 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006BBB25 push ecx
    c.eax = 0x2D36ED4Eu;  // 006BBB26 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006BBB2B push eax
    c.edx = c.esp + 0x1Cu;  // 006BBB2C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006BBB30 push edx
    W8(c.esp + 0x68u, uint8_t(0x5u));  // 006BBB31 mov byte ptr [esp+0x68], 0x05
    CallAt(c, 0x0011F5D0, 0x006BBB3B);  // 006BBB36 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006BBB3B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006BBB3E lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBB42 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBB4B);  // 006BBB46 call 0x0011D640
    Push(c, 0x8189BCu);  // 006BBB4B push 0x8189BC
    c.ecx = c.esp + 0x14u;  // 006BBB50 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBB59);  // 006BBB54 call 0x0011EB50
    c.eax = 0xE2A210CFu;  // 006BBB59 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006BBB5E push eax
    Push(c, c.ecx);  // 006BBB5F push ecx
    W32(c.esp + 0x24u, c.esp);  // 006BBB60 mov [esp+0x24], esp
    c.edi = c.esp;  // 006BBB64 mov edi, esp
    Push(c, 0x0u);  // 006BBB66 push 0x00
    Push(c, 0x0u);  // 006BBB68 push 0x00
    Push(c, 0x0u);  // 006BBB6A push 0x00
    c.eax = c.esp + 0x24u;  // 006BBB6C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 006BBB70 push 0xD786B4C
    Push(c, c.eax);  // 006BBB75 push eax
    W8(c.esp + 0x74u, uint8_t(0x6u));  // 006BBB76 mov byte ptr [esp+0x74], 0x06
    CallAt(c, R32(0x9221C4u), 0x006BBB81);  // 006BBB7B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006BBB81 add esp, 0x14
    W32(c.edi, c.eax);  // 006BBB84 mov [edi], eax
    CallAt(c, 0x0011E570, 0x006BBB8B);  // 006BBB86 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006BBB8B add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006BBB8E lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBB92 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBB9B);  // 006BBB96 call 0x0011D640
    Push(c, 0x816454u);  // 006BBB9B push 0x816454
    c.ecx = c.esp + 0x14u;  // 006BBBA0 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBBA9);  // 006BBBA4 call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 006BBBA9 mov edx, [0x00921FA8]
    Push(c, 0x0u);  // 006BBBAF push 0x00
    Push(c, 0x0u);  // 006BBBB1 push 0x00
    Push(c, 0x75C3B1BCu);  // 006BBBB3 push 0x75C3B1BC
    c.ecx = c.esp + 0x1Cu;  // 006BBBB8 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006BBBBC push ecx
    Push(c, c.edx);  // 006BBBBD push edx
    W8(c.esp + 0x6Cu, uint8_t(0x7u));  // 006BBBBE mov byte ptr [esp+0x6C], 0x07
    CallAt(c, R32(0x9221DCu), 0x006BBBC9);  // 006BBBC3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBBC9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBBCC lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBBD0 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBBD9);  // 006BBBD4 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006BBBD9 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006BBBE3);  // 006BBBDE call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BBBE3 add esp, 0x04
    Push(c, 0x7F50F0u);  // 006BBBE6 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 006BBBEB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBBF4);  // 006BBBEF call 0x0011EB50
    Push(c, 0x0u);  // 006BBBF4 push 0x00
    Push(c, 0x0u);  // 006BBBF6 push 0x00
    Push(c, 0x0u);  // 006BBBF8 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006BBBFA lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006BBBFE push eax
    Push(c, c.esi);  // 006BBBFF push esi
    W8(c.esp + 0x6Cu, uint8_t(0x8u));  // 006BBC00 mov byte ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221DCu), 0x006BBC0B);  // 006BBC05 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBC0B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBC0E lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBC12 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBC1B);  // 006BBC16 call 0x0011D640
    c.ecx = R32(0x921FA8u);  // 006BBC1B mov ecx, [0x00921FA8]
    Push(c, c.ecx);  // 006BBC21 push ecx
    c.edx = c.esp + 0x3Cu;  // 006BBC22 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006BBC26 push edx
    CallAt(c, R32(0x922B20u), 0x006BBC2D);  // 006BBC27 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006BBC2D mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006BBC2F mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006BBC33 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 006BBC36 push 0x450CA000
    c.ecx = c.esp + 0x38u;  // 006BBC3B lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BBC3F push ecx
    W32(c.esp + 0x40u, c.edx);  // 006BBC40 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006BBC44 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006BBC47 push 0x40000000
    Push(c, 0x3E4CCCCDu);  // 006BBC4C push 0x3E4CCCCD
    W32(c.esp + 0x4Cu, c.eax);  // 006BBC51 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x006BBC5B);  // 006BBC55 call [0x00922444]
    c.eax = R32(0x921F94u);  // 006BBC5B mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006BBC60 add esp, 0x18
    if (c.eax != 0) {  // 006BBC65 jz 0x006BBC6B
        c.eax = c.eax + c.ebx;  // 006BBC67 add eax, ebx
        goto loc_006BBC6D;  // 006BBC69 jmp 0x006BBC6D
    }
    c.eax = 0u;  // 006BBC6B xor eax, eax
loc_006BBC6D:
    c.esi = R32(c.eax);  // 006BBC6D mov esi, [eax]
    Push(c, 0xCu);  // 006BBC6F push 0x0C
    CallAt(c, R32(0x922928u), 0x006BBC77);  // 006BBC71 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BBC77 add esp, 0x04
    if (c.eax != 0) {  // 006BBC7C jz 0x006BBC90
        W32(c.eax, 0x7F5BA0u);  // 006BBC7E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x698910u);  // 006BBC84 mov dword ptr [eax+0x04], 0x698910
        W32(c.eax + 0x8u, c.esi);  // 006BBC8B mov [eax+0x08], esi
        goto loc_006BBC92;  // 006BBC8E jmp 0x006BBC92
    }
    c.eax = 0u;  // 006BBC90 xor eax, eax
loc_006BBC92:
    Push(c, 0x0u);  // 006BBC92 push 0x00
    Push(c, c.eax);  // 006BBC94 push eax
    Push(c, c.esi);  // 006BBC95 push esi
    Push(c, 0x0u);  // 006BBC96 push 0x00
    Push(c, 0x0u);  // 006BBC98 push 0x00
    Push(c, 0x0u);  // 006BBC9A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006BBCA2);  // 006BBC9C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006BBCA2 add esp, 0x18
    Push(c, 0x816454u);  // 006BBCA5 push 0x816454
    c.ecx = c.esp + 0x14u;  // 006BBCAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBCB3);  // 006BBCAE call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006BBCB3 mov eax, [0x00921FA8]
    Push(c, 0x0u);  // 006BBCB8 push 0x00
    Push(c, 0x0u);  // 006BBCBA push 0x00
    Push(c, 0x75C3B1BCu);  // 006BBCBC push 0x75C3B1BC
    c.edx = c.esp + 0x1Cu;  // 006BBCC1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006BBCC5 push edx
    Push(c, c.eax);  // 006BBCC6 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x9u));  // 006BBCC7 mov byte ptr [esp+0x6C], 0x09
    CallAt(c, R32(0x9221DCu), 0x006BBCD2);  // 006BBCCC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBCD2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBCD5 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBCD9 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBCE2);  // 006BBCDD call 0x0011D640
    Push(c, 0x3FC00000u);  // 006BBCE2 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006BBCEC);  // 006BBCE7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BBCEC add esp, 0x04
    Push(c, 0x7F50F0u);  // 006BBCEF push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 006BBCF4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBCFD);  // 006BBCF8 call 0x0011EB50
    c.edx = R32(c.esp + 0x14u);  // 006BBCFD mov edx, [esp+0x14]
    Push(c, 0x0u);  // 006BBD01 push 0x00
    Push(c, 0x0u);  // 006BBD03 push 0x00
    Push(c, 0x0u);  // 006BBD05 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006BBD07 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006BBD0B push ecx
    Push(c, c.edx);  // 006BBD0C push edx
    W8(c.esp + 0x6Cu, uint8_t(0xAu));  // 006BBD0D mov byte ptr [esp+0x6C], 0x0A
    CallAt(c, R32(0x9221DCu), 0x006BBD18);  // 006BBD12 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBD18 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBD1B lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBD1F mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBD28);  // 006BBD23 call 0x0011D640
    c.eax = R32(0x921FA8u);  // 006BBD28 mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006BBD2D push eax
    c.ecx = c.esp + 0x3Cu;  // 006BBD2E lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 006BBD32 push ecx
    CallAt(c, R32(0x922B20u), 0x006BBD39);  // 006BBD33 call [0x00922B20]
    c.edx = R32(c.eax);  // 006BBD39 mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006BBD3B mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006BBD3F mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006BBD42 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006BBD46 mov edx, [eax+0x08]
    Push(c, 0x450CA000u);  // 006BBD49 push 0x450CA000
    c.eax = c.esp + 0x38u;  // 006BBD4E lea eax, [esp+0x38]
    Push(c, c.eax);  // 006BBD52 push eax
    Push(c, 0x40000000u);  // 006BBD53 push 0x40000000
    Push(c, 0x3E8F5C29u);  // 006BBD58 push 0x3E8F5C29
    W32(c.esp + 0x4Cu, c.edx);  // 006BBD5D mov [esp+0x4C], edx
    CallAt(c, R32(0x922444u), 0x006BBD67);  // 006BBD61 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 006BBD67 add esp, 0x18
    Push(c, 0x816454u);  // 006BBD6A push 0x816454
    c.ecx = c.esp + 0x14u;  // 006BBD6F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBD78);  // 006BBD73 call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 006BBD78 mov edx, [0x00921FA8]
    Push(c, 0x0u);  // 006BBD7E push 0x00
    Push(c, 0x0u);  // 006BBD80 push 0x00
    Push(c, 0x75C3B1BCu);  // 006BBD82 push 0x75C3B1BC
    c.ecx = c.esp + 0x1Cu;  // 006BBD87 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006BBD8B push ecx
    Push(c, c.edx);  // 006BBD8C push edx
    W8(c.esp + 0x6Cu, uint8_t(0xBu));  // 006BBD8D mov byte ptr [esp+0x6C], 0x0B
    CallAt(c, R32(0x9221DCu), 0x006BBD98);  // 006BBD92 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBD98 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBD9B lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBD9F mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBDA8);  // 006BBDA3 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006BBDA8 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006BBDB2);  // 006BBDAD call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BBDB2 add esp, 0x04
    Push(c, 0x7F50F0u);  // 006BBDB5 push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 006BBDBA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBDC3);  // 006BBDBE call 0x0011EB50
    c.ecx = R32(c.esp + 0x18u);  // 006BBDC3 mov ecx, [esp+0x18]
    Push(c, 0x0u);  // 006BBDC7 push 0x00
    Push(c, 0x0u);  // 006BBDC9 push 0x00
    Push(c, 0x0u);  // 006BBDCB push 0x00
    c.eax = c.esp + 0x1Cu;  // 006BBDCD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006BBDD1 push eax
    Push(c, c.ecx);  // 006BBDD2 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0xCu));  // 006BBDD3 mov byte ptr [esp+0x6C], 0x0C
    CallAt(c, R32(0x9221DCu), 0x006BBDDE);  // 006BBDD8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBDDE add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBDE1 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBDE5 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBDEE);  // 006BBDE9 call 0x0011D640
    c.edx = R32(0x921FA8u);  // 006BBDEE mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006BBDF4 push edx
    c.eax = c.esp + 0x3Cu;  // 006BBDF5 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006BBDF9 push eax
    CallAt(c, R32(0x922B20u), 0x006BBE00);  // 006BBDFA call [0x00922B20]
    c.ecx = R32(c.eax);  // 006BBE00 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006BBE02 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006BBE06 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 006BBE09 push 0x450CA000
    c.ecx = c.esp + 0x38u;  // 006BBE0E lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BBE12 push ecx
    W32(c.esp + 0x40u, c.edx);  // 006BBE13 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006BBE17 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006BBE1A push 0x40000000
    Push(c, 0x3E8F5C29u);  // 006BBE1F push 0x3E8F5C29
    W32(c.esp + 0x4Cu, c.eax);  // 006BBE24 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x006BBE2E);  // 006BBE28 call [0x00922444]
    c.esp = c.esp + 0x18u;  // 006BBE2E add esp, 0x18
    Push(c, 0x816454u);  // 006BBE31 push 0x816454
    c.ecx = c.esp + 0x14u;  // 006BBE36 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBE3F);  // 006BBE3A call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006BBE3F mov eax, [0x00921FA8]
    Push(c, 0x0u);  // 006BBE44 push 0x00
    Push(c, 0x0u);  // 006BBE46 push 0x00
    Push(c, 0x75C3B1BCu);  // 006BBE48 push 0x75C3B1BC
    c.edx = c.esp + 0x1Cu;  // 006BBE4D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006BBE51 push edx
    Push(c, c.eax);  // 006BBE52 push eax
    W8(c.esp + 0x6Cu, uint8_t(0xDu));  // 006BBE53 mov byte ptr [esp+0x6C], 0x0D
    CallAt(c, R32(0x9221DCu), 0x006BBE5E);  // 006BBE58 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBE5E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBE61 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBE65 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBE6E);  // 006BBE69 call 0x0011D640
    Push(c, 0x3FC00000u);  // 006BBE6E push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x006BBE78);  // 006BBE73 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006BBE78 add esp, 0x04
    Push(c, 0x7F50F0u);  // 006BBE7B push 0x7F50F0
    c.ecx = c.esp + 0x14u;  // 006BBE80 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBE89);  // 006BBE84 call 0x0011EB50
    Push(c, 0x0u);  // 006BBE89 push 0x00
    Push(c, 0x0u);  // 006BBE8B push 0x00
    Push(c, 0x0u);  // 006BBE8D push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006BBE8F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006BBE93 push ecx
    Push(c, c.ebp);  // 006BBE94 push ebp
    W8(c.esp + 0x6Cu, uint8_t(0xEu));  // 006BBE95 mov byte ptr [esp+0x6C], 0x0E
    CallAt(c, R32(0x9221DCu), 0x006BBEA0);  // 006BBE9A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006BBEA0 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006BBEA3 lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBEA7 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBEB0);  // 006BBEAB call 0x0011D640
    c.edx = R32(0x921FA8u);  // 006BBEB0 mov edx, [0x00921FA8]
    Push(c, c.edx);  // 006BBEB6 push edx
    c.eax = c.esp + 0x3Cu;  // 006BBEB7 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 006BBEBB push eax
    CallAt(c, R32(0x922B20u), 0x006BBEC2);  // 006BBEBC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006BBEC2 mov ecx, [eax]
    W32(c.esp + 0x34u, c.ecx);  // 006BBEC4 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006BBEC8 mov edx, [eax+0x04]
    Push(c, 0x450CA000u);  // 006BBECB push 0x450CA000
    c.ecx = c.esp + 0x38u;  // 006BBED0 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006BBED4 push ecx
    W32(c.esp + 0x40u, c.edx);  // 006BBED5 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 006BBED9 mov eax, [eax+0x08]
    Push(c, 0x40000000u);  // 006BBEDC push 0x40000000
    Push(c, 0x3F266666u);  // 006BBEE1 push 0x3F266666
    W32(c.esp + 0x4Cu, c.eax);  // 006BBEE6 mov [esp+0x4C], eax
    CallAt(c, R32(0x922444u), 0x006BBEF0);  // 006BBEEA call [0x00922444]
    c.esp = c.esp + 0x18u;  // 006BBEF0 add esp, 0x18
    Push(c, 0x831F70u);  // 006BBEF3 push 0x831F70
    c.ecx = c.esp + 0x14u;  // 006BBEF8 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006BBF01);  // 006BBEFC call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 006BBF01 mov eax, [0x00921FA8]
    Push(c, 0x40A00000u);  // 006BBF06 push 0x40A00000
    c.edx = c.esp + 0x14u;  // 006BBF0B lea edx, [esp+0x14]
    Push(c, c.edx);  // 006BBF0F push edx
    Push(c, c.eax);  // 006BBF10 push eax
    W8(c.esp + 0x64u, uint8_t(0xFu));  // 006BBF11 mov byte ptr [esp+0x64], 0x0F
    CallAt(c, R32(0x922624u), 0x006BBF1C);  // 006BBF16 call [0x00922624]
    c.esp = c.esp + 0xCu;  // 006BBF1C add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006BBF1F lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BBF23 mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BBF2C);  // 006BBF27 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BBF2C mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006BBF33 jz 0x006BBF3A
        c.eax = c.eax + 0x4u;  // 006BBF35 add eax, 0x04
        goto loc_006BBF3C;  // 006BBF38 jmp 0x006BBF3C
    }
    c.eax = 0u;  // 006BBF3A xor eax, eax
loc_006BBF3C:
    c.eax = R32(c.eax);  // 006BBF3C mov eax, [eax]
    Push(c, 0x17EA1A3Du);  // 006BBF3E push 0x17EA1A3D
    Push(c, c.eax);  // 006BBF43 push eax
    CallAt(c, R32(0x9221A4u), 0x006BBF4A);  // 006BBF44 call [0x009221A4]
    c.esi = R32(0x921F94u);  // 006BBF4A mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006BBF50 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006BBF56 add esi, 0x9F8
    c.esp = c.esp + 0x8u;  // 006BBF5C add esp, 0x08
    if (int32_t(c.eax) == 0) {  // 006BBF61 jnbe 0x006BBF6D
        Push(c, c.ebx);  // 006BBF63 push ebx
        Push(c, 0x1u);  // 006BBF64 push 0x01
        c.ecx = c.esi;  // 006BBF66 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BBF6D);  // 006BBF68 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006BBF6D mov esi, [esi]
    c.ecx = c.esp + 0x1Cu;  // 006BBF6F lea ecx, [esp+0x1C]
    Push(c, 0x817C08u);  // 006BBF73 push 0x817C08
    Push(c, c.ecx);  // 006BBF78 push ecx
    CallAt(c, 0x0011D890, 0x006BBF7E);  // 006BBF79 call 0x0011D890
    c.eax = R32(c.eax);  // 006BBF7E mov eax, [eax]
    c.ecx = R32(c.esi);  // 006BBF80 mov ecx, [esi]
    Push(c, c.eax);  // 006BBF82 push eax
    Push(c, 0x6730AE8u);  // 006BBF83 push 0x6730AE8
    Push(c, c.ecx);  // 006BBF88 push ecx
    CallAt(c, R32(0x9221C0u), 0x006BBF8F);  // 006BBF89 call [0x009221C0]
    c.esi = R32(0x921F94u);  // 006BBF8F mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006BBF95 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006BBF9B add esi, 0x9F8
    c.esp = c.esp + 0x14u;  // 006BBFA1 add esp, 0x14
    if (c.eax <= 0x1u) {  // 006BBFA7 jnbe 0x006BBFB4
        Push(c, 0x5u);  // 006BBFA9 push 0x05
        Push(c, 0x2u);  // 006BBFAB push 0x02
        c.ecx = c.esi;  // 006BBFAD mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BBFB4);  // 006BBFAF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006BBFB4 mov esi, [esi]
    c.edx = c.esp + 0x1Cu;  // 006BBFB6 lea edx, [esp+0x1C]
    Push(c, 0x817BCCu);  // 006BBFBA push 0x817BCC
    Push(c, c.edx);  // 006BBFBF push edx
    c.esi = c.esi + c.ebx;  // 006BBFC0 add esi, ebx
    CallAt(c, 0x0011D890, 0x006BBFC7);  // 006BBFC2 call 0x0011D890
    c.eax = R32(c.eax);  // 006BBFC7 mov eax, [eax]
    c.esi = R32(c.esi);  // 006BBFC9 mov esi, [esi]
    Push(c, c.eax);  // 006BBFCB push eax
    Push(c, 0x6730AE8u);  // 006BBFCC push 0x6730AE8
    Push(c, c.esi);  // 006BBFD1 push esi
    CallAt(c, R32(0x9221C0u), 0x006BBFD8);  // 006BBFD2 call [0x009221C0]
    c.eax = R32(c.esp + 0x3Cu);  // 006BBFD8 mov eax, [esp+0x3C]
    c.ecx = 0u;  // 006BBFDC xor ecx, ecx
    c.esp = c.esp + 0x14u;  // 006BBFDE add esp, 0x14
    SetLow8(c.ecx, (int32_t(c.eax) > 0) ? 1u : 0u);  // 006BBFE3 setnle cl
    if (c.ecx == 0) goto loc_006BC071;  // 006BBFE8 jz 0x006BC071
    c.edi = 0u;  // 006BBFEE xor edi, edi
    c.esi = 0x1u;  // 006BBFF0 mov esi, 0x01
loc_006BBFF5:
    c.ebp = c.esi - 0x1u;  // 006BBFF5 lea ebp, [esi-0x01]
    if (c.ebp < c.eax) {  // 006BBFFA jnb 0x006BC004
        c.eax = R32(c.esp + 0x20u);  // 006BBFFC mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006BC000 add eax, edi
        goto loc_006BC019;  // 006BC002 jmp 0x006BC019
    }
    c.ecx = c.esi + 0x3u;  // 006BC004 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006BC007 push ecx
    Push(c, c.esi);  // 006BC008 push esi
    c.ecx = c.esp + 0x28u;  // 006BC009 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006BC012);  // 006BC00D call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006BC012 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006BC016 lea eax, [edi+edx*1]
loc_006BC019:
    c.eax = R32(c.eax);  // 006BC019 mov eax, [eax]
    Push(c, c.eax);  // 006BC01B push eax
    CallAt(c, R32(0x922210u), 0x006BC022);  // 006BC01C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BC022 add esp, 0x04
    if (c.eax == 0) goto loc_006BC05A;  // 006BC027 jz 0x006BC05A
    if (c.ebp < R32(c.esp + 0x28u)) {  // 006BC02D jnb 0x006BC037
        c.eax = R32(c.esp + 0x20u);  // 006BC02F mov eax, [esp+0x20]
        c.eax = c.eax + c.edi;  // 006BC033 add eax, edi
        goto loc_006BC04C;  // 006BC035 jmp 0x006BC04C
    }
    c.ecx = c.esi + 0x3u;  // 006BC037 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006BC03A push ecx
    Push(c, c.esi);  // 006BC03B push esi
    c.ecx = c.esp + 0x28u;  // 006BC03C lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006BC045);  // 006BC040 call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 006BC045 mov edx, [esp+0x20]
    c.eax = c.edi + c.edx * 1;  // 006BC049 lea eax, [edi+edx*1]
loc_006BC04C:
    c.eax = R32(c.eax);  // 006BC04C mov eax, [eax]
    Push(c, 0x0u);  // 006BC04E push 0x00
    Push(c, c.eax);  // 006BC050 push eax
    CallAt(c, R32(0x922B8Cu), 0x006BC057);  // 006BC051 call [0x00922B8C]
    c.esp = c.esp + 0x8u;  // 006BC057 add esp, 0x08
loc_006BC05A:
    c.eax = R32(c.esp + 0x28u);  // 006BC05A mov eax, [esp+0x28]
    c.esi = c.esi + 1u;  // 006BC05E inc esi
    c.edx = 0u;  // 006BC05F xor edx, edx
    c.ecx = c.esi - 0x1u;  // 006BC061 lea ecx, [esi-0x01]
    c.edi = c.edi + c.ebx;  // 006BC064 add edi, ebx
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 006BC068 setl dl
    c.ecx = c.edx;  // 006BC06B mov ecx, edx
    if (c.ecx != 0) goto loc_006BBFF5;  // 006BC06F jnz 0x006BBFF5
loc_006BC071:
    c.esi = R32(0x921F94u);  // 006BC071 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006BC077 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006BC07D add esi, 0x9F8
    c.ebp = 0u;  // 006BC083 xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    c.edi = 0x1u;  // 006BC087 mov edi, 0x01
    if (ua <= ub) {  // 006BC08C jnbe 0x006BC097
        Push(c, c.ebx);  // 006BC08E push ebx
        Push(c, c.edi);  // 006BC08F push edi
        c.ecx = c.esi;  // 006BC090 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BC097);  // 006BC092 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006BC097 mov esi, [esi]
    c.esi = R32(c.esi);  // 006BC099 mov esi, [esi]
    Push(c, c.esi);  // 006BC09B push esi
    CallAt(c, R32(0x922210u), 0x006BC0A2);  // 006BC09C call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BC0A2 add esp, 0x04
    if (c.eax != 0) {  // 006BC0A7 jz 0x006BC1AA
        Push(c, 0x83AB88u);  // 006BC0AD push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 006BC0B2 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006BC0BB);  // 006BC0B6 call 0x0011EB50
        c.esi = R32(0x921F94u);  // 006BC0BB mov esi, [0x00921F94]
        c.eax = R32(c.esi + 0xA00u);  // 006BC0C1 mov eax, [esi+0xA00]
        c.esi = c.esi + 0x9F8u;  // 006BC0C7 add esi, 0x9F8
        ua = c.eax; ub = c.ebp;
        W8(c.esp + 0x58u, uint8_t(0x12u));  // 006BC0CF mov byte ptr [esp+0x58], 0x12
        if (ua <= ub) {  // 006BC0D4 jnbe 0x006BC0DF
            Push(c, c.ebx);  // 006BC0D6 push ebx
            Push(c, c.edi);  // 006BC0D7 push edi
            c.ecx = c.esi;  // 006BC0D8 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC0DF);  // 006BC0DA call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006BC0DF mov esi, [esi]
        c.eax = R32(c.esi);  // 006BC0E1 mov eax, [esi]
        Push(c, c.eax);  // 006BC0E3 push eax
        c.ecx = c.esp + 0x48u;  // 006BC0E4 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 006BC0E8 push ecx
        CallAt(c, R32(0x922B20u), 0x006BC0EF);  // 006BC0E9 call [0x00922B20]
        c.edx = R32(c.eax);  // 006BC0EF mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 006BC0F1 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 006BC0F4 mov [esp+0x34], edx
        c.edx = R32(c.eax + 0x8u);  // 006BC0F8 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 006BC0FB movss xmm2, dword ptr [esp+0x34]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EBF0u);  // 006BC101 subss xmm2, [0x0083EBF0]
        W32(c.esp + 0x38u, c.ecx);  // 006BC109 mov [esp+0x38], ecx
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 006BC10D movss xmm1, dword ptr [esp+0x38]
        Push(c, c.ebp);  // 006BC113 push ebp
        c.eax = c.esp + 0x44u;  // 006BC114 lea eax, [esp+0x44]
        W32(c.esp + 0x40u, c.edx);  // 006BC118 mov [esp+0x40], edx
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 006BC11C movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F11Cu));  // 006BC122 addss xmm0, [0x0083F11C]
        Push(c, c.eax);  // 006BC12A push eax
        c.ecx = c.esp + 0x20u;  // 006BC12B lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006BC12F push ecx
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006BC130 movss [esp+0x4C], xmm2
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006BC136 movss [esp+0x50], xmm1
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BC13C movss [esp+0x54], xmm0
        CallAt(c, R32(0x9222F0u), 0x006BC148);  // 006BC142 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006BC148 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006BC14B lea ecx, [esp+0x10]
        c.esi = c.eax;  // 006BC14F mov esi, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC151 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x006BC15A);  // 006BC155 call 0x0011D640
        LoadSS(c, 0, R32(0x83EED4u));  // 006BC15A movss xmm0, dword ptr [0x0083EED4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006BC162 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 006BC168 mov edx, [esp+0x18]
        Push(c, c.edx);  // 006BC16C push edx
        Push(c, c.ecx);  // 006BC16D push ecx
        c.eax = c.esp;  // 006BC16E mov eax, esp
        W32(c.eax, c.esi);  // 006BC170 mov [eax], esi
        c.esi = R32(0x921F94u);  // 006BC172 mov esi, [0x00921F94]
        c.eax = R32(c.esi + 0xA00u);  // 006BC178 mov eax, [esi+0xA00]
        c.esi = c.esi + 0x9F8u;  // 006BC17E add esi, 0x9F8
        ua = c.eax; ub = c.ebp;
        W32(c.esp + 0x24u, c.esp);  // 006BC186 mov [esp+0x24], esp
        if (ua <= ub) {  // 006BC18A jnbe 0x006BC195
            Push(c, c.ebx);  // 006BC18C push ebx
            Push(c, c.edi);  // 006BC18D push edi
            c.ecx = c.esi;  // 006BC18E mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC195);  // 006BC190 call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006BC195 mov esi, [esi]
        Push(c, c.ecx);  // 006BC197 push ecx
        c.ecx = R32(c.esi);  // 006BC198 mov ecx, [esi]
        c.eax = c.esp;  // 006BC19A mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006BC19C mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 006BC1A0 mov [eax], ecx
        CallAt(c, 0x001285E0, 0x006BC1A7);  // 006BC1A2 call 0x001285E0
        c.esp = c.esp + 0xCu;  // 006BC1A7 add esp, 0x0C
    }
    c.esi = R32(0x921F94u);  // 006BC1AA mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006BC1B0 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006BC1B6 add esi, 0x9F8
    if (c.eax <= c.edi) {  // 006BC1BE jnbe 0x006BC1CB
        Push(c, 0x5u);  // 006BC1C0 push 0x05
        Push(c, 0x2u);  // 006BC1C2 push 0x02
        c.ecx = c.esi;  // 006BC1C4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BC1CB);  // 006BC1C6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006BC1CB mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006BC1CD add eax, ebx
    c.eax = R32(c.eax);  // 006BC1CF mov eax, [eax]
    Push(c, c.eax);  // 006BC1D1 push eax
    CallAt(c, R32(0x922210u), 0x006BC1D8);  // 006BC1D2 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BC1D8 add esp, 0x04
    if (c.eax != 0) {  // 006BC1DD jz 0x006BC2EA
        Push(c, 0x83AB88u);  // 006BC1E3 push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 006BC1E8 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006BC1F1);  // 006BC1EC call 0x0011EB50
        c.esi = R32(0x921F94u);  // 006BC1F1 mov esi, [0x00921F94]
        c.eax = R32(c.esi + 0xA00u);  // 006BC1F7 mov eax, [esi+0xA00]
        c.esi = c.esi + 0x9F8u;  // 006BC1FD add esi, 0x9F8
        ua = c.eax; ub = c.edi;
        W8(c.esp + 0x58u, uint8_t(0x13u));  // 006BC205 mov byte ptr [esp+0x58], 0x13
        if (ua <= ub) {  // 006BC20A jnbe 0x006BC217
            Push(c, 0x5u);  // 006BC20C push 0x05
            Push(c, 0x2u);  // 006BC20E push 0x02
            c.ecx = c.esi;  // 006BC210 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC217);  // 006BC212 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006BC217 mov eax, [esi]
        c.edx = R32(c.eax + c.ebx * 1);  // 006BC219 mov edx, [eax+ebx*1]
        c.eax = c.eax + c.ebx;  // 006BC21C add eax, ebx
        Push(c, c.edx);  // 006BC21E push edx
        c.eax = c.esp + 0x48u;  // 006BC21F lea eax, [esp+0x48]
        Push(c, c.eax);  // 006BC223 push eax
        CallAt(c, R32(0x922B20u), 0x006BC22A);  // 006BC224 call [0x00922B20]
        c.ecx = R32(c.eax);  // 006BC22A mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006BC22C mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006BC22F mov eax, [eax+0x08]
        W32(c.esp + 0x34u, c.ecx);  // 006BC232 mov [esp+0x34], ecx
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 006BC236 movss xmm2, dword ptr [esp+0x34]
        c.xmm[2].f[0] = c.xmm[2].f[0] - F(0x83EBF0u);  // 006BC23C subss xmm2, [0x0083EBF0]
        W32(c.esp + 0x38u, c.edx);  // 006BC244 mov [esp+0x38], edx
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 006BC248 movss xmm1, dword ptr [esp+0x38]
        Push(c, c.ebp);  // 006BC24E push ebp
        c.ecx = c.esp + 0x44u;  // 006BC24F lea ecx, [esp+0x44]
        W32(c.esp + 0x40u, c.eax);  // 006BC253 mov [esp+0x40], eax
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 006BC257 movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83F11Cu));  // 006BC25D addss xmm0, [0x0083F11C]
        Push(c, c.ecx);  // 006BC265 push ecx
        c.edx = c.esp + 0x20u;  // 006BC266 lea edx, [esp+0x20]
        Push(c, c.edx);  // 006BC26A push edx
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006BC26B movss [esp+0x4C], xmm2
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006BC271 movss [esp+0x50], xmm1
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BC277 movss [esp+0x54], xmm0
        CallAt(c, R32(0x9222F0u), 0x006BC283);  // 006BC27D call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006BC283 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006BC286 lea ecx, [esp+0x10]
        c.esi = c.eax;  // 006BC28A mov esi, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC28C mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x006BC295);  // 006BC290 call 0x0011D640
        LoadSS(c, 0, R32(0x83EED4u));  // 006BC295 movss xmm0, dword ptr [0x0083EED4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006BC29D movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 006BC2A3 mov eax, [esp+0x18]
        Push(c, c.eax);  // 006BC2A7 push eax
        Push(c, c.ecx);  // 006BC2A8 push ecx
        c.eax = c.esp;  // 006BC2A9 mov eax, esp
        W32(c.eax, c.esi);  // 006BC2AB mov [eax], esi
        c.esi = R32(0x921F94u);  // 006BC2AD mov esi, [0x00921F94]
        c.eax = R32(c.esi + 0xA00u);  // 006BC2B3 mov eax, [esi+0xA00]
        c.esi = c.esi + 0x9F8u;  // 006BC2B9 add esi, 0x9F8
        ua = c.eax; ub = c.edi;
        W32(c.esp + 0x24u, c.esp);  // 006BC2C1 mov [esp+0x24], esp
        if (ua <= ub) {  // 006BC2C5 jnbe 0x006BC2D2
            Push(c, 0x5u);  // 006BC2C7 push 0x05
            Push(c, 0x2u);  // 006BC2C9 push 0x02
            c.ecx = c.esi;  // 006BC2CB mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC2D2);  // 006BC2CD call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006BC2D2 mov esi, [esi]
        Push(c, c.ecx);  // 006BC2D4 push ecx
        c.ecx = R32(c.esi + c.ebx * 1);  // 006BC2D5 mov ecx, [esi+ebx*1]
        c.esi = c.esi + c.ebx;  // 006BC2D8 add esi, ebx
        c.eax = c.esp;  // 006BC2DA mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006BC2DC mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 006BC2E0 mov [eax], ecx
        CallAt(c, 0x001285E0, 0x006BC2E7);  // 006BC2E2 call 0x001285E0
        c.esp = c.esp + 0xCu;  // 006BC2E7 add esp, 0x0C
    }
    c.edx = R32(0x921F94u);  // 006BC2EA mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B0u);  // 006BC2F0 mov eax, [edx+0x9B0]
    Push(c, c.eax);  // 006BC2F6 push eax
    CallAt(c, 0x0011DB20, 0x006BC2FC);  // 006BC2F7 call 0x0011DB20
    c.esi = c.eax;  // 006BC2FC mov esi, eax
    c.esp = c.esp + 0x4u;  // 006BC2FE add esp, 0x04
    if (c.esi == c.ebp) {  // 006BC303 jnz 0x006BC30A
        c.esi = 0x922E94u;  // 006BC305 mov esi, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006BC30A push 0x5E241A2A
    c.ecx = c.esi;  // 006BC30F mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006BC316);  // 006BC311 call 0x0011DB70
    if (c.eax == c.ebp) {  // 006BC318 jnz 0x006BC340
        W32(c.esp + 0x38u, c.ebp);  // 006BC31A mov [esp+0x38], ebp
        W32(c.esp + 0x3Cu, c.ebp);  // 006BC31E mov [esp+0x3C], ebp
        W32(c.esp + 0x40u, c.ebp);  // 006BC322 mov [esp+0x40], ebp
        c.eax = c.esp + 0x38u;  // 006BC326 lea eax, [esp+0x38]
        Push(c, c.eax);  // 006BC32A push eax
        Push(c, 0x5E241A2Au);  // 006BC32B push 0x5E241A2A
        c.ecx = c.esi;  // 006BC330 mov ecx, esi
        W8(c.esp + 0x60u, uint8_t(0x14u));  // 006BC332 mov byte ptr [esp+0x60], 0x14
        CallAt(c, 0x0045CC80, 0x006BC33C);  // 006BC337 call 0x0045CC80
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC33C mov byte ptr [esp+0x58], bl
    }
    c.esi = R32(c.eax);  // 006BC340 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 006BC345 jnbe 0x006BC350
        Push(c, c.ebx);  // 006BC347 push ebx
        Push(c, c.edi);  // 006BC348 push edi
        c.ecx = c.esi;  // 006BC349 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BC350);  // 006BC34B call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006BC350 mov esi, [esi]
    c.esi = R32(c.esi);  // 006BC352 mov esi, [esi]
    Push(c, c.esi);  // 006BC354 push esi
    CallAt(c, R32(0x922210u), 0x006BC35B);  // 006BC355 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BC35B add esp, 0x04
    if (c.eax != 0) {  // 006BC360 jz 0x006BC499
        Push(c, 0x83AB88u);  // 006BC366 push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 006BC36B lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006BC374);  // 006BC36F call 0x0011EB50
        c.ecx = R32(0x921F94u);  // 006BC374 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0x9B0u);  // 006BC37A mov eax, [ecx+0x9B0]
        Push(c, c.eax);  // 006BC380 push eax
        W8(c.esp + 0x5Cu, uint8_t(0x15u));  // 006BC381 mov byte ptr [esp+0x5C], 0x15
        CallAt(c, 0x0011DB20, 0x006BC38B);  // 006BC386 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BC38B add esp, 0x04
        if (c.eax == c.ebp) {  // 006BC390 jnz 0x006BC397
            c.eax = 0x922E94u;  // 006BC392 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006BC397 push 0x5E241A2A
        c.ecx = c.eax;  // 006BC39C mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BC3A3);  // 006BC39E call 0x0045CD50
        c.esi = c.eax;  // 006BC3A3 mov esi, eax
        if (R32(c.esi + 0x8u) <= c.ebp) {  // 006BC3A8 jnbe 0x006BC3B3
            Push(c, c.ebx);  // 006BC3AA push ebx
            Push(c, c.edi);  // 006BC3AB push edi
            c.ecx = c.esi;  // 006BC3AC mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC3B3);  // 006BC3AE call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006BC3B3 mov esi, [esi]
        c.edx = R32(c.esi);  // 006BC3B5 mov edx, [esi]
        Push(c, c.edx);  // 006BC3B7 push edx
        c.eax = c.esp + 0x48u;  // 006BC3B8 lea eax, [esp+0x48]
        Push(c, c.eax);  // 006BC3BC push eax
        CallAt(c, R32(0x922B20u), 0x006BC3C3);  // 006BC3BD call [0x00922B20]
        c.ecx = R32(c.eax);  // 006BC3C3 mov ecx, [eax]
        c.edx = R32(c.eax + 0x4u);  // 006BC3C5 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 006BC3C8 mov eax, [eax+0x08]
        W32(c.esp + 0x34u, c.ecx);  // 006BC3CB mov [esp+0x34], ecx
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 006BC3CF movss xmm2, dword ptr [esp+0x34]
        W32(c.esp + 0x38u, c.edx);  // 006BC3D5 mov [esp+0x38], edx
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 006BC3D9 movss xmm1, dword ptr [esp+0x38]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EF08u));  // 006BC3DF addss xmm1, [0x0083EF08]
        Push(c, c.ebp);  // 006BC3E7 push ebp
        c.ecx = c.esp + 0x44u;  // 006BC3E8 lea ecx, [esp+0x44]
        W32(c.esp + 0x40u, c.eax);  // 006BC3EC mov [esp+0x40], eax
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 006BC3F0 movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F6180u));  // 006BC3F6 addss xmm0, [0x007F6180]
        Push(c, c.ecx);  // 006BC3FE push ecx
        c.edx = c.esp + 0x20u;  // 006BC3FF lea edx, [esp+0x20]
        Push(c, c.edx);  // 006BC403 push edx
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006BC404 movss [esp+0x4C], xmm2
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006BC40A movss [esp+0x50], xmm1
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BC410 movss [esp+0x54], xmm0
        CallAt(c, R32(0x9222F0u), 0x006BC41C);  // 006BC416 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006BC41C add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006BC41F lea ecx, [esp+0x10]
        c.esi = c.eax;  // 006BC423 mov esi, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC425 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x006BC42E);  // 006BC429 call 0x0011D640
        LoadSS(c, 0, R32(0x83EED4u));  // 006BC42E movss xmm0, dword ptr [0x0083EED4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006BC436 movss [esp+0x18], xmm0
        c.eax = R32(c.esp + 0x18u);  // 006BC43C mov eax, [esp+0x18]
        Push(c, c.eax);  // 006BC440 push eax
        Push(c, c.ecx);  // 006BC441 push ecx
        c.eax = c.esp;  // 006BC442 mov eax, esp
        W32(c.eax, c.esi);  // 006BC444 mov [eax], esi
        c.ecx = R32(0x921F94u);  // 006BC446 mov ecx, [0x00921F94]
        c.eax = R32(c.ecx + 0x9B0u);  // 006BC44C mov eax, [ecx+0x9B0]
        W32(c.esp + 0x24u, c.esp);  // 006BC452 mov [esp+0x24], esp
        Push(c, c.eax);  // 006BC456 push eax
        CallAt(c, 0x0011DB20, 0x006BC45C);  // 006BC457 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BC45C add esp, 0x04
        if (c.eax == c.ebp) {  // 006BC461 jnz 0x006BC468
            c.eax = 0x922E94u;  // 006BC463 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006BC468 push 0x5E241A2A
        c.ecx = c.eax;  // 006BC46D mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BC474);  // 006BC46F call 0x0045CD50
        c.esi = c.eax;  // 006BC474 mov esi, eax
        if (R32(c.esi + 0x8u) <= c.ebp) {  // 006BC479 jnbe 0x006BC484
            Push(c, c.ebx);  // 006BC47B push ebx
            Push(c, c.edi);  // 006BC47C push edi
            c.ecx = c.esi;  // 006BC47D mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC484);  // 006BC47F call 0x00015A90
        }
        c.esi = R32(c.esi);  // 006BC484 mov esi, [esi]
        c.edx = R32(c.esi);  // 006BC486 mov edx, [esi]
        Push(c, c.ecx);  // 006BC488 push ecx
        c.eax = c.esp;  // 006BC489 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006BC48B mov [esp+0x28], esp
        W32(c.eax, c.edx);  // 006BC48F mov [eax], edx
        CallAt(c, 0x001285E0, 0x006BC496);  // 006BC491 call 0x001285E0
        c.esp = c.esp + 0xCu;  // 006BC496 add esp, 0x0C
    }
    c.eax = R32(0x921F94u);  // 006BC499 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 006BC49E mov eax, [eax+0x9B0]
    Push(c, c.eax);  // 006BC4A4 push eax
    CallAt(c, 0x0011DB20, 0x006BC4AA);  // 006BC4A5 call 0x0011DB20
    c.esi = c.eax;  // 006BC4AA mov esi, eax
    c.esp = c.esp + 0x4u;  // 006BC4AC add esp, 0x04
    if (c.esi == c.ebp) {  // 006BC4B1 jnz 0x006BC4B8
        c.esi = 0x922E94u;  // 006BC4B3 mov esi, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006BC4B8 push 0x5E241A2A
    c.ecx = c.esi;  // 006BC4BD mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006BC4C4);  // 006BC4BF call 0x0011DB70
    if (c.eax == c.ebp) {  // 006BC4C6 jnz 0x006BC4F0
        W32(c.esp + 0x38u, c.ebp);  // 006BC4C8 mov [esp+0x38], ebp
        W32(c.esp + 0x3Cu, c.ebp);  // 006BC4CC mov [esp+0x3C], ebp
        W32(c.esp + 0x40u, c.ebp);  // 006BC4D0 mov [esp+0x40], ebp
        c.ecx = c.esp + 0x38u;  // 006BC4D4 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006BC4D8 push ecx
        Push(c, 0x5E241A2Au);  // 006BC4D9 push 0x5E241A2A
        c.ecx = c.esi;  // 006BC4DE mov ecx, esi
        W8(c.esp + 0x60u, uint8_t(0x16u));  // 006BC4E0 mov byte ptr [esp+0x60], 0x16
        CallAt(c, 0x0045CC80, 0x006BC4EA);  // 006BC4E5 call 0x0045CC80
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC4EA mov byte ptr [esp+0x58], bl
        c.edi = c.edi;  // 006BC4EE mov edi, edi
    }
    c.esi = R32(c.eax);  // 006BC4F0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 006BC4F5 jnbe 0x006BC502
        Push(c, 0x5u);  // 006BC4F7 push 0x05
        Push(c, 0x2u);  // 006BC4F9 push 0x02
        c.ecx = c.esi;  // 006BC4FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BC502);  // 006BC4FD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006BC502 mov eax, [esi]
    c.eax = c.eax + c.ebx;  // 006BC504 add eax, ebx
    c.eax = R32(c.eax);  // 006BC506 mov eax, [eax]
    Push(c, c.eax);  // 006BC508 push eax
    CallAt(c, R32(0x922210u), 0x006BC50F);  // 006BC509 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BC50F add esp, 0x04
    if (c.eax != 0) {  // 006BC514 jz 0x006BC655
        Push(c, 0x83AB88u);  // 006BC51A push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 006BC51F lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006BC528);  // 006BC523 call 0x0011EB50
        c.edx = R32(0x921F94u);  // 006BC528 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x9B0u);  // 006BC52E mov eax, [edx+0x9B0]
        Push(c, c.eax);  // 006BC534 push eax
        W8(c.esp + 0x5Cu, uint8_t(0x17u));  // 006BC535 mov byte ptr [esp+0x5C], 0x17
        CallAt(c, 0x0011DB20, 0x006BC53F);  // 006BC53A call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BC53F add esp, 0x04
        if (c.eax == c.ebp) {  // 006BC544 jnz 0x006BC54B
            c.eax = 0x922E94u;  // 006BC546 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006BC54B push 0x5E241A2A
        c.ecx = c.eax;  // 006BC550 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BC557);  // 006BC552 call 0x0045CD50
        c.esi = c.eax;  // 006BC557 mov esi, eax
        if (R32(c.esi + 0x8u) <= c.edi) {  // 006BC55C jnbe 0x006BC569
            Push(c, 0x5u);  // 006BC55E push 0x05
            Push(c, 0x2u);  // 006BC560 push 0x02
            c.ecx = c.esi;  // 006BC562 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC569);  // 006BC564 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006BC569 mov eax, [esi]
        c.eax = c.eax + c.ebx;  // 006BC56B add eax, ebx
        c.eax = R32(c.eax);  // 006BC56D mov eax, [eax]
        Push(c, c.eax);  // 006BC56F push eax
        c.ecx = c.esp + 0x48u;  // 006BC570 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 006BC574 push ecx
        CallAt(c, R32(0x922B20u), 0x006BC57B);  // 006BC575 call [0x00922B20]
        c.edx = R32(c.eax);  // 006BC57B mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 006BC57D mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 006BC580 mov [esp+0x34], edx
        c.edx = R32(c.eax + 0x8u);  // 006BC584 mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 006BC587 movss xmm2, dword ptr [esp+0x34]
        W32(c.esp + 0x38u, c.ecx);  // 006BC58D mov [esp+0x38], ecx
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 006BC591 movss xmm1, dword ptr [esp+0x38]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EF08u));  // 006BC597 addss xmm1, [0x0083EF08]
        Push(c, c.ebp);  // 006BC59F push ebp
        c.eax = c.esp + 0x44u;  // 006BC5A0 lea eax, [esp+0x44]
        W32(c.esp + 0x40u, c.edx);  // 006BC5A4 mov [esp+0x40], edx
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 006BC5A8 movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F6180u));  // 006BC5AE addss xmm0, [0x007F6180]
        Push(c, c.eax);  // 006BC5B6 push eax
        c.ecx = c.esp + 0x20u;  // 006BC5B7 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006BC5BB push ecx
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006BC5BC movss [esp+0x4C], xmm2
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006BC5C2 movss [esp+0x50], xmm1
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BC5C8 movss [esp+0x54], xmm0
        CallAt(c, R32(0x9222F0u), 0x006BC5D4);  // 006BC5CE call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006BC5D4 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006BC5D7 lea ecx, [esp+0x10]
        c.esi = c.eax;  // 006BC5DB mov esi, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC5DD mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x006BC5E6);  // 006BC5E1 call 0x0011D640
        LoadSS(c, 0, R32(0x83EED4u));  // 006BC5E6 movss xmm0, dword ptr [0x0083EED4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006BC5EE movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 006BC5F4 mov edx, [esp+0x18]
        Push(c, c.edx);  // 006BC5F8 push edx
        Push(c, c.ecx);  // 006BC5F9 push ecx
        c.eax = c.esp;  // 006BC5FA mov eax, esp
        W32(c.eax, c.esi);  // 006BC5FC mov [eax], esi
        c.eax = R32(0x921F94u);  // 006BC5FE mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x9B0u);  // 006BC603 mov eax, [eax+0x9B0]
        W32(c.esp + 0x24u, c.esp);  // 006BC609 mov [esp+0x24], esp
        Push(c, c.eax);  // 006BC60D push eax
        CallAt(c, 0x0011DB20, 0x006BC613);  // 006BC60E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BC613 add esp, 0x04
        if (c.eax == c.ebp) {  // 006BC618 jnz 0x006BC61F
            c.eax = 0x922E94u;  // 006BC61A mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006BC61F push 0x5E241A2A
        c.ecx = c.eax;  // 006BC624 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BC62B);  // 006BC626 call 0x0045CD50
        c.esi = c.eax;  // 006BC62B mov esi, eax
        if (R32(c.esi + 0x8u) <= c.edi) {  // 006BC630 jnbe 0x006BC63D
            Push(c, 0x5u);  // 006BC632 push 0x05
            Push(c, 0x2u);  // 006BC634 push 0x02
            c.ecx = c.esi;  // 006BC636 mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC63D);  // 006BC638 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006BC63D mov eax, [esi]
        c.edx = R32(c.eax + c.ebx * 1);  // 006BC63F mov edx, [eax+ebx*1]
        Push(c, c.ecx);  // 006BC642 push ecx
        c.eax = c.eax + c.ebx;  // 006BC643 add eax, ebx
        c.ecx = c.esp;  // 006BC645 mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 006BC647 mov [esp+0x28], esp
        W32(c.ecx, c.edx);  // 006BC64B mov [ecx], edx
        CallAt(c, 0x001285E0, 0x006BC652);  // 006BC64D call 0x001285E0
        c.esp = c.esp + 0xCu;  // 006BC652 add esp, 0x0C
    }
    c.eax = R32(0x921F94u);  // 006BC655 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 006BC65A mov eax, [eax+0x9B0]
    Push(c, c.eax);  // 006BC660 push eax
    CallAt(c, 0x0011DB20, 0x006BC666);  // 006BC661 call 0x0011DB20
    c.esi = c.eax;  // 006BC666 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006BC668 add esp, 0x04
    if (c.esi == c.ebp) {  // 006BC66D jnz 0x006BC674
        c.esi = 0x922E94u;  // 006BC66F mov esi, 0x922E94
    }
    Push(c, 0x5E241A2Au);  // 006BC674 push 0x5E241A2A
    c.ecx = c.esi;  // 006BC679 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006BC680);  // 006BC67B call 0x0011DB70
    if (c.eax == c.ebp) {  // 006BC682 jnz 0x006BC6B0
        W32(c.esp + 0x38u, c.ebp);  // 006BC684 mov [esp+0x38], ebp
        W32(c.esp + 0x3Cu, c.ebp);  // 006BC688 mov [esp+0x3C], ebp
        W32(c.esp + 0x40u, c.ebp);  // 006BC68C mov [esp+0x40], ebp
        c.ecx = c.esp + 0x38u;  // 006BC690 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 006BC694 push ecx
        Push(c, 0x5E241A2Au);  // 006BC695 push 0x5E241A2A
        c.ecx = c.esi;  // 006BC69A mov ecx, esi
        W8(c.esp + 0x60u, uint8_t(0x18u));  // 006BC69C mov byte ptr [esp+0x60], 0x18
        CallAt(c, 0x0045CC80, 0x006BC6A6);  // 006BC6A1 call 0x0045CC80
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC6A6 mov byte ptr [esp+0x58], bl
        c.ebx = c.ebx;  // 006BC6AA lea ebx, [ebx]
    }
    c.esi = R32(c.eax);  // 006BC6B0 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 006BC6B2 mov eax, [esi+0x08]
    c.edi = 0x2u;  // 006BC6B5 mov edi, 0x02
    if (c.eax <= c.edi) {  // 006BC6BC jnbe 0x006BC6C9
        Push(c, 0x6u);  // 006BC6BE push 0x06
        Push(c, 0x3u);  // 006BC6C0 push 0x03
        c.ecx = c.esi;  // 006BC6C2 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006BC6C9);  // 006BC6C4 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006BC6C9 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006BC6CB add eax, 0x08
    c.eax = R32(c.eax);  // 006BC6CE mov eax, [eax]
    Push(c, c.eax);  // 006BC6D0 push eax
    CallAt(c, R32(0x922210u), 0x006BC6D7);  // 006BC6D1 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006BC6D7 add esp, 0x04
    if (c.eax != 0) {  // 006BC6DC jz 0x006BC81F
        Push(c, 0x83AB88u);  // 006BC6E2 push 0x83AB88
        c.ecx = c.esp + 0x14u;  // 006BC6E7 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006BC6F0);  // 006BC6EB call 0x0011EB50
        c.edx = R32(0x921F94u);  // 006BC6F0 mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x9B0u);  // 006BC6F6 mov eax, [edx+0x9B0]
        Push(c, c.eax);  // 006BC6FC push eax
        W8(c.esp + 0x5Cu, uint8_t(0x19u));  // 006BC6FD mov byte ptr [esp+0x5C], 0x19
        CallAt(c, 0x0011DB20, 0x006BC707);  // 006BC702 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BC707 add esp, 0x04
        if (c.eax == c.ebp) {  // 006BC70C jnz 0x006BC713
            c.eax = 0x922E94u;  // 006BC70E mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006BC713 push 0x5E241A2A
        c.ecx = c.eax;  // 006BC718 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BC71F);  // 006BC71A call 0x0045CD50
        c.esi = c.eax;  // 006BC71F mov esi, eax
        if (R32(c.esi + 0x8u) <= c.edi) {  // 006BC724 jnbe 0x006BC731
            Push(c, 0x6u);  // 006BC726 push 0x06
            Push(c, 0x3u);  // 006BC728 push 0x03
            c.ecx = c.esi;  // 006BC72A mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC731);  // 006BC72C call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006BC731 mov eax, [esi]
        c.eax = c.eax + 0x8u;  // 006BC733 add eax, 0x08
        c.eax = R32(c.eax);  // 006BC736 mov eax, [eax]
        Push(c, c.eax);  // 006BC738 push eax
        c.ecx = c.esp + 0x48u;  // 006BC739 lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 006BC73D push ecx
        CallAt(c, R32(0x922B20u), 0x006BC744);  // 006BC73E call [0x00922B20]
        c.edx = R32(c.eax);  // 006BC744 mov edx, [eax]
        c.ecx = R32(c.eax + 0x4u);  // 006BC746 mov ecx, [eax+0x04]
        W32(c.esp + 0x34u, c.edx);  // 006BC749 mov [esp+0x34], edx
        c.edx = R32(c.eax + 0x8u);  // 006BC74D mov edx, [eax+0x08]
        LoadSS(c, 2, R32(c.esp + 0x34u));  // 006BC750 movss xmm2, dword ptr [esp+0x34]
        W32(c.esp + 0x38u, c.ecx);  // 006BC756 mov [esp+0x38], ecx
        LoadSS(c, 1, R32(c.esp + 0x38u));  // 006BC75A movss xmm1, dword ptr [esp+0x38]
        c.xmm[1].f[0] = AddSS(c.xmm[1].f[0], F(0x83EF08u));  // 006BC760 addss xmm1, [0x0083EF08]
        Push(c, c.ebp);  // 006BC768 push ebp
        c.eax = c.esp + 0x44u;  // 006BC769 lea eax, [esp+0x44]
        W32(c.esp + 0x40u, c.edx);  // 006BC76D mov [esp+0x40], edx
        LoadSS(c, 0, R32(c.esp + 0x40u));  // 006BC771 movss xmm0, dword ptr [esp+0x40]
        c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x7F6180u));  // 006BC777 addss xmm0, [0x007F6180]
        Push(c, c.eax);  // 006BC77F push eax
        c.ecx = c.esp + 0x20u;  // 006BC780 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006BC784 push ecx
        W32(c.esp + 0x4Cu, c.xmm[2].u[0]);  // 006BC785 movss [esp+0x4C], xmm2
        W32(c.esp + 0x50u, c.xmm[1].u[0]);  // 006BC78B movss [esp+0x50], xmm1
        W32(c.esp + 0x54u, c.xmm[0].u[0]);  // 006BC791 movss [esp+0x54], xmm0
        CallAt(c, R32(0x9222F0u), 0x006BC79D);  // 006BC797 call [0x009222F0]
        c.esp = c.esp + 0x14u;  // 006BC79D add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006BC7A0 lea ecx, [esp+0x10]
        c.esi = c.eax;  // 006BC7A4 mov esi, eax
        W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC7A6 mov byte ptr [esp+0x58], bl
        CallAt(c, 0x0011D640, 0x006BC7AF);  // 006BC7AA call 0x0011D640
        LoadSS(c, 0, R32(0x83EED4u));  // 006BC7AF movss xmm0, dword ptr [0x0083EED4]
        W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 006BC7B7 movss [esp+0x18], xmm0
        c.edx = R32(c.esp + 0x18u);  // 006BC7BD mov edx, [esp+0x18]
        Push(c, c.edx);  // 006BC7C1 push edx
        Push(c, c.ecx);  // 006BC7C2 push ecx
        c.eax = c.esp;  // 006BC7C3 mov eax, esp
        W32(c.eax, c.esi);  // 006BC7C5 mov [eax], esi
        c.eax = R32(0x921F94u);  // 006BC7C7 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x9B0u);  // 006BC7CC mov eax, [eax+0x9B0]
        W32(c.esp + 0x24u, c.esp);  // 006BC7D2 mov [esp+0x24], esp
        Push(c, c.eax);  // 006BC7D6 push eax
        CallAt(c, 0x0011DB20, 0x006BC7DC);  // 006BC7D7 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006BC7DC add esp, 0x04
        if (c.eax == c.ebp) {  // 006BC7E1 jnz 0x006BC7E8
            c.eax = 0x922E94u;  // 006BC7E3 mov eax, 0x922E94
        }
        Push(c, 0x5E241A2Au);  // 006BC7E8 push 0x5E241A2A
        c.ecx = c.eax;  // 006BC7ED mov ecx, eax
        CallAt(c, 0x0045CD50, 0x006BC7F4);  // 006BC7EF call 0x0045CD50
        c.esi = c.eax;  // 006BC7F4 mov esi, eax
        if (R32(c.esi + 0x8u) <= c.edi) {  // 006BC7F9 jnbe 0x006BC806
            Push(c, 0x6u);  // 006BC7FB push 0x06
            Push(c, 0x3u);  // 006BC7FD push 0x03
            c.ecx = c.esi;  // 006BC7FF mov ecx, esi
            CallAt(c, 0x00015A90, 0x006BC806);  // 006BC801 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 006BC806 mov eax, [esi]
        c.edx = R32(c.eax + 0x8u);  // 006BC808 mov edx, [eax+0x08]
        Push(c, c.ecx);  // 006BC80B push ecx
        c.eax = c.eax + 0x8u;  // 006BC80C add eax, 0x08
        c.ecx = c.esp;  // 006BC80F mov ecx, esp
        W32(c.esp + 0x28u, c.esp);  // 006BC811 mov [esp+0x28], esp
        W32(c.ecx, c.edx);  // 006BC815 mov [ecx], edx
        CallAt(c, 0x001285E0, 0x006BC81C);  // 006BC817 call 0x001285E0
        c.esp = c.esp + 0xCu;  // 006BC81C add esp, 0x0C
    }
    c.eax = R32(0x921F94u);  // 006BC81F mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 006BC824 mov eax, [eax+0x9B0]
    Push(c, c.eax);  // 006BC82A push eax
    CallAt(c, R32(0x9228B8u), 0x006BC831);  // 006BC82B call [0x009228B8]
    c.esp = c.esp + 0x4u;  // 006BC831 add esp, 0x04
    Push(c, 0x815A00u);  // 006BC834 push 0x815A00
    c.ecx = c.esp + 0x18u;  // 006BC839 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006BC842);  // 006BC83D call 0x0011EB50
    Push(c, 0x8167F8u);  // 006BC842 push 0x8167F8
    c.ecx = c.esp + 0x14u;  // 006BC847 lea ecx, [esp+0x14]
    W8(c.esp + 0x5Cu, uint8_t(0x1Au));  // 006BC84B mov byte ptr [esp+0x5C], 0x1A
    CallAt(c, 0x0011EB50, 0x006BC855);  // 006BC850 call 0x0011EB50
    Push(c, c.ebp);  // 006BC855 push ebp
    Push(c, c.ebp);  // 006BC856 push ebp
    Push(c, c.ebp);  // 006BC857 push ebp
    c.ecx = c.esp + 0x1Cu;  // 006BC858 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006BC85C push 0xD786B4C
    Push(c, c.ecx);  // 006BC861 push ecx
    W8(c.esp + 0x6Cu, uint8_t(0x1Bu));  // 006BC862 mov byte ptr [esp+0x6C], 0x1B
    CallAt(c, R32(0x9221C4u), 0x006BC86D);  // 006BC867 call [0x009221C4]
    Push(c, c.ebp);  // 006BC86D push ebp
    Push(c, c.ebp);  // 006BC86E push ebp
    Push(c, c.ebp);  // 006BC86F push ebp
    c.edx = c.esp + 0x34u;  // 006BC870 lea edx, [esp+0x34]
    Push(c, c.edx);  // 006BC874 push edx
    Push(c, c.eax);  // 006BC875 push eax
    CallAt(c, R32(0x9221DCu), 0x006BC87C);  // 006BC876 call [0x009221DC]
    c.ecx = R32(0x921F94u);  // 006BC87C mov ecx, [0x00921F94]
    W32(c.ecx + 0x9BCu, c.eax);  // 006BC882 mov [ecx+0x9BC], eax
    c.esp = c.esp + 0x28u;  // 006BC888 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 006BC88B lea ecx, [esp+0x10]
    W8(c.esp + 0x58u, uint8_t(0x1Au));  // 006BC88F mov byte ptr [esp+0x58], 0x1A
    CallAt(c, 0x0011D640, 0x006BC899);  // 006BC894 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006BC899 lea ecx, [esp+0x14]
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006BC89D mov byte ptr [esp+0x58], bl
    CallAt(c, 0x0011D640, 0x006BC8A6);  // 006BC8A1 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006BC8A6 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006BC8AD jz 0x006BC8B4
        c.eax = c.eax + 0x4u;  // 006BC8AF add eax, 0x04
        goto loc_006BC8B6;  // 006BC8B2 jmp 0x006BC8B6
    }
    c.eax = 0u;  // 006BC8B4 xor eax, eax
loc_006BC8B6:
    c.esi = R32(c.eax);  // 006BC8B6 mov esi, [eax]
    Push(c, 0xCu);  // 006BC8B8 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BC8C0);  // 006BC8BA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006BC8C0 add esp, 0x04
    if (c.eax != c.ebp) {  // 006BC8C5 jz 0x006BC8D9
        W32(c.eax, 0x7F5BA0u);  // 006BC8C7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6BB120u);  // 006BC8CD mov dword ptr [eax+0x04], 0x6BB120
        W32(c.eax + 0x8u, c.esi);  // 006BC8D4 mov [eax+0x08], esi
        goto loc_006BC8DB;  // 006BC8D7 jmp 0x006BC8DB
    }
    c.eax = 0u;  // 006BC8D9 xor eax, eax
loc_006BC8DB:
    Push(c, c.ebp);  // 006BC8DB push ebp
    Push(c, c.eax);  // 006BC8DC push eax
    Push(c, c.esi);  // 006BC8DD push esi
    Push(c, c.ebp);  // 006BC8DE push ebp
    Push(c, c.ebp);  // 006BC8DF push ebp
    Push(c, c.ebp);  // 006BC8E0 push ebp
    CallAt(c, R32(0x92216Cu), 0x006BC8E7);  // 006BC8E1 call [0x0092216C]
    Push(c, 0xCu);  // 006BC8E7 push 0x0C
    CallAt(c, R32(0x922928u), 0x006BC8EF);  // 006BC8E9 call [0x00922928]
    c.ecx = R32(c.esp + 0x7Cu);  // 006BC8EF mov ecx, [esp+0x7C]
    c.esp = c.esp + 0x1Cu;  // 006BC8F3 add esp, 0x1C
    if (c.eax != c.ebp) {  // 006BC8F8 jz 0x006BC90C
        W32(c.eax, 0x7F5BA0u);  // 006BC8FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B45F0u);  // 006BC900 mov dword ptr [eax+0x04], 0x6B45F0
        W32(c.eax + 0x8u, c.ecx);  // 006BC907 mov [eax+0x08], ecx
        goto loc_006BC90E;  // 006BC90A jmp 0x006BC90E
    }
    c.eax = 0u;  // 006BC90C xor eax, eax
loc_006BC90E:
    Push(c, c.ebp);  // 006BC90E push ebp
    Push(c, c.eax);  // 006BC90F push eax
    Push(c, c.ecx);  // 006BC910 push ecx
    Push(c, c.ebp);  // 006BC911 push ebp
    Push(c, c.ebp);  // 006BC912 push ebp
    Push(c, c.ebp);  // 006BC913 push ebp
    CallAt(c, R32(0x92216Cu), 0x006BC91A);  // 006BC914 call [0x0092216C]
    c.eax = R32(c.esp + 0x38u);  // 006BC91A mov eax, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006BC91E add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006BC923 mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 006BC92B jz 0x006BC936
        Push(c, c.eax);  // 006BC92D push eax
        CallAt(c, 0x002F5E10, 0x006BC933);  // 006BC92E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006BC933 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 006BC936 mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006BC93A pop edi
    c.esi = Pop(c);  // 006BC93B pop esi
    c.ebp = Pop(c);  // 006BC93C pop ebp
    W32(c.fs_base, c.ecx);  // 006BC93D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006BC944 pop ebx
    c.esp = c.esp + 0x4Cu;  // 006BC945 add esp, 0x4C
    return Ret(c);  // 006BC948 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069F2F0) { decomp::BroLvl_omaheach_WaitTill_GetVehicleNode_targetname(ctx); }
DECOMP_FUNC(006BB9F0) { decomp::BroLvl_omaha_beach_Second88Bunker(ctx); }
