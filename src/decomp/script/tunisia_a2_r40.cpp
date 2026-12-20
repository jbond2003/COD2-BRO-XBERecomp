// script / TUNISIA mission section, agent 2 round 40: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_Event8P38Flyby (004BE520): calls Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname") (2 times), the script interface's ScrVehNode_GetOrigin ("event8_p38", "v_p-38_wrockets"), the script interface's GScr_SpawnVehicle, BroScr_PlaneSpawnWingTurrets_50cal, the script interface's GScr_Vehicle_AttachPath, the script interface's Ent_Set29C, the script interface's GScr_Vehicle_StartPath, the script interface's GScr_PlaySound, the script interface's GScr_Vehicle_SetWaitNode, Scr_WaitTill, Scr_StartThread_ent_i_f_f_i_i_i_f_b_TUNISIA, Scr_WaitTill; threads of BroScr_PlaneDropBomb; in an SEH frame, its script strings released
void BroLvl_tunisia_Event8P38Flyby(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004BE520 push 0xFFFFFFFF
    Push(c, 0x343DC0u);  // 004BE522 push 0x343DC0
    c.eax = R32(c.fs_base);  // 004BE527 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004BE52D push eax
    W32(c.fs_base, c.esp);  // 004BE52E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x50u;  // 004BE535 sub esp, 0x50
    Push(c, c.ebx);  // 004BE538 push ebx
    Push(c, c.esi);  // 004BE539 push esi
    c.eax = R32(c.esp + 0x74u);  // 004BE53A mov eax, [esp+0x74]
    c.ebx = 0x1u;  // 004BE53E mov ebx, 0x01
    Push(c, c.eax);  // 004BE543 push eax
    W32(c.esp + 0x64u, c.ebx);  // 004BE544 mov [esp+0x64], ebx
    CallAt(c, 0x0011E4F0, 0x004BE54D);  // 004BE548 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004BE54D add esp, 0x04
    Push(c, 0x82DDA8u);  // 004BE550 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004BE555 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BE55E);  // 004BE559 call 0x0011EB50
    Push(c, 0x0u);  // 004BE55E push 0x00
    Push(c, 0x0u);  // 004BE560 push 0x00
    c.ecx = c.esp + 0x14u;  // 004BE562 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004BE566 push ecx
    c.edx = c.esp + 0x78u;  // 004BE567 lea edx, [esp+0x78]
    Push(c, c.edx);  // 004BE56B push edx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 004BE56C mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221D0u), 0x004BE577);  // 004BE571 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BE577 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004BE57A lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, c.eax);  // 004BE57E mov [esp+0x18], eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 004BE582 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x004BE58B);  // 004BE586 call 0x0011D640
    Push(c, 0x82DDA8u);  // 004BE58B push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004BE590 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004BE599);  // 004BE594 call 0x0011EB50
    Push(c, 0x0u);  // 004BE599 push 0x00
    Push(c, 0x0u);  // 004BE59B push 0x00
    c.eax = c.esp + 0x14u;  // 004BE59D lea eax, [esp+0x14]
    Push(c, c.eax);  // 004BE5A1 push eax
    c.ecx = c.esp + 0x7Cu;  // 004BE5A2 lea ecx, [esp+0x7C]
    Push(c, c.ecx);  // 004BE5A6 push ecx
    W8(c.esp + 0x70u, uint8_t(0x3u));  // 004BE5A7 mov byte ptr [esp+0x70], 0x03
    CallAt(c, R32(0x9221D0u), 0x004BE5B2);  // 004BE5AC call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004BE5B2 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 004BE5B5 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.eax);  // 004BE5B9 mov [esp+0x1C], eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 004BE5BD mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x004BE5C6);  // 004BE5C1 call 0x0011D640
    Push(c, 0x7FDEB4u);  // 004BE5C6 push 0x7FDEB4
    c.ecx = c.esp + 0x18u;  // 004BE5CB lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004BE5D4);  // 004BE5CF call 0x0011EB50
    Push(c, 0x7FDEA8u);  // 004BE5D4 push 0x7FDEA8
    c.ecx = c.esp + 0x14u;  // 004BE5D9 lea ecx, [esp+0x14]
    W8(c.esp + 0x64u, uint8_t(0x4u));  // 004BE5DD mov byte ptr [esp+0x64], 0x04
    CallAt(c, 0x0011EB50, 0x004BE5E7);  // 004BE5E2 call 0x0011EB50
    Push(c, 0x7FD130u);  // 004BE5E7 push 0x7FD130
    c.ecx = c.esp + 0x10u;  // 004BE5EC lea ecx, [esp+0x10]
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 004BE5F0 mov byte ptr [esp+0x64], 0x05
    CallAt(c, 0x0011EB50, 0x004BE5FA);  // 004BE5F5 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 004BE5FA mov edx, [esp+0x18]
    c.xmm[0] = X86Xmm{};  // 004BE5FE xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 004BE601 movss xmm1, dword ptr [0x0083EB60]
    Push(c, c.edx);  // 004BE609 push edx
    c.eax = c.esp + 0x50u;  // 004BE60A lea eax, [esp+0x50]
    Push(c, c.eax);  // 004BE60E push eax
    W8(c.esp + 0x68u, uint8_t(0x6u));  // 004BE60F mov byte ptr [esp+0x68], 0x06
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 004BE614 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 004BE61A movss [esp+0x40], xmm1
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 004BE620 movss [esp+0x44], xmm0
    CallAt(c, R32(0x922AF0u), 0x004BE62C);  // 004BE626 call [0x00922AF0]
    c.ecx = R32(c.eax);  // 004BE62C mov ecx, [eax]
    W32(c.esp + 0x48u, c.ecx);  // 004BE62E mov [esp+0x48], ecx
    c.edx = R32(c.eax + 0x4u);  // 004BE632 mov edx, [eax+0x04]
    c.ecx = R32(0x921D6Cu);  // 004BE635 mov ecx, [0x00921D6C]
    W32(c.esp + 0x4Cu, c.edx);  // 004BE63B mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x8u);  // 004BE63F mov eax, [eax+0x08]
    W32(c.esp + 0x50u, c.eax);  // 004BE642 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x898u);  // 004BE646 mov eax, [ecx+0x898]
    Push(c, c.eax);  // 004BE64C push eax
    c.edx = c.esp + 0x40u;  // 004BE64D lea edx, [esp+0x40]
    Push(c, c.edx);  // 004BE651 push edx
    c.eax = c.esp + 0x50u;  // 004BE652 lea eax, [esp+0x50]
    Push(c, c.eax);  // 004BE656 push eax
    c.ecx = c.esp + 0x28u;  // 004BE657 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004BE65B push ecx
    c.edx = c.esp + 0x28u;  // 004BE65C lea edx, [esp+0x28]
    Push(c, c.edx);  // 004BE660 push edx
    c.eax = c.esp + 0x28u;  // 004BE661 lea eax, [esp+0x28]
    Push(c, c.eax);  // 004BE665 push eax
    CallAt(c, R32(0x9222FCu), 0x004BE66C);  // 004BE666 call [0x009222FC]
    c.esp = c.esp + 0x20u;  // 004BE66C add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 004BE66F lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 004BE673 mov esi, eax
    W8(c.esp + 0x60u, uint8_t(0x5u));  // 004BE675 mov byte ptr [esp+0x60], 0x05
    CallAt(c, 0x0011D640, 0x004BE67F);  // 004BE67A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 004BE67F lea ecx, [esp+0x10]
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 004BE683 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D640, 0x004BE68D);  // 004BE688 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 004BE68D lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 004BE691 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x004BE69A);  // 004BE695 call 0x0011D640
    Push(c, c.ecx);  // 004BE69A push ecx
    c.eax = c.esp;  // 004BE69B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004BE69D mov [esp+0x30], esp
    Push(c, c.ecx);  // 004BE6A1 push ecx
    W32(c.eax, 0x2u);  // 004BE6A2 mov dword ptr [eax], 0x02
    c.eax = c.esp;  // 004BE6A8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004BE6AA mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004BE6AE mov [eax], esi
    CallAt(c, 0x00155610, 0x004BE6B5);  // 004BE6B0 call 0x00155610
    c.ecx = c.esp + 0x20u;  // 004BE6B5 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004BE6B9 push ecx
    Push(c, c.esi);  // 004BE6BA push esi
    CallAt(c, R32(0x92287Cu), 0x004BE6C1);  // 004BE6BB call [0x0092287C]
    Push(c, 0x0u);  // 004BE6C1 push 0x00
    Push(c, c.esi);  // 004BE6C3 push esi
    CallAt(c, R32(0x92255Cu), 0x004BE6CA);  // 004BE6C4 call [0x0092255C]
    Push(c, c.esi);  // 004BE6CA push esi
    CallAt(c, R32(0x922880u), 0x004BE6D1);  // 004BE6CB call [0x00922880]
    c.esp = c.esp + 0x1Cu;  // 004BE6D1 add esp, 0x1C
    Push(c, 0x7FDEA0u);  // 004BE6D4 push 0x7FDEA0
    c.ecx = c.esp + 0x18u;  // 004BE6D9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x004BE6E2);  // 004BE6DD call 0x0011EB50
    Push(c, 0x0u);  // 004BE6E2 push 0x00
    Push(c, 0x0u);  // 004BE6E4 push 0x00
    Push(c, 0x0u);  // 004BE6E6 push 0x00
    c.edx = c.esp + 0x20u;  // 004BE6E8 lea edx, [esp+0x20]
    Push(c, c.edx);  // 004BE6EC push edx
    Push(c, c.esi);  // 004BE6ED push esi
    W8(c.esp + 0x74u, uint8_t(0x7u));  // 004BE6EE mov byte ptr [esp+0x74], 0x07
    CallAt(c, R32(0x9221DCu), 0x004BE6F9);  // 004BE6F3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004BE6F9 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 004BE6FC lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 004BE700 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x004BE709);  // 004BE704 call 0x0011D640
    c.eax = c.esp + 0x1Cu;  // 004BE709 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 004BE70D push eax
    Push(c, c.esi);  // 004BE70E push esi
    CallAt(c, R32(0x922888u), 0x004BE715);  // 004BE70F call [0x00922888]
    c.esp = c.esp + 0x8u;  // 004BE715 add esp, 0x08
    c.eax = 0x1EAC1477u;  // 004BE718 mov eax, 0x1EAC1477
    Push(c, c.eax);  // 004BE71D push eax
    Push(c, c.ecx);  // 004BE71E push ecx
    c.eax = c.esp;  // 004BE71F mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 004BE721 mov [esp+0x34], esp
    W32(c.eax, c.esi);  // 004BE725 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004BE72C);  // 004BE727 call 0x0011E570
    LoadSS(c, 0, R32(0x7E5BF0u));  // 004BE72C movss xmm0, dword ptr [0x007E5BF0]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 004BE734 movss [esp+0x1C], xmm0
    LoadSS(c, 0, R32(0x83EB24u));  // 004BE73A movss xmm0, dword ptr [0x0083EB24]
    c.esp = c.esp + 0x8u;  // 004BE742 add esp, 0x08
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 004BE745 movss [esp+0x24], xmm0
    LoadSS(c, 0, R32(0x83EC44u));  // 004BE74B movss xmm0, dword ptr [0x0083EC44]
    c.ecx = c.esp + 0xBu;  // 004BE753 lea ecx, [esp+0x0B]
    W8(c.esp + 0xBu, uint8_t(0x0u));  // 004BE757 mov byte ptr [esp+0x0B], 0x00
    W32(c.esp + 0x10u, 0x384u);  // 004BE75C mov dword ptr [esp+0x10], 0x384
    W32(c.esp + 0xCu, 0x3E8u);  // 004BE764 mov dword ptr [esp+0x0C], 0x3E8
    W32(c.esp + 0x20u, c.ebx);  // 004BE76C mov [esp+0x20], ebx
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 004BE770 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, 0x2u);  // 004BE776 mov dword ptr [esp+0x2C], 0x02
    Push(c, c.ecx);  // 004BE77E push ecx
    c.edx = c.esp + 0x18u;  // 004BE77F lea edx, [esp+0x18]
    Push(c, c.edx);  // 004BE783 push edx
    c.eax = c.esp + 0x18u;  // 004BE784 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004BE788 push eax
    c.ecx = c.esp + 0x18u;  // 004BE789 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004BE78D push ecx
    c.edx = c.esp + 0x30u;  // 004BE78E lea edx, [esp+0x30]
    Push(c, c.edx);  // 004BE792 push edx
    c.eax = c.esp + 0x38u;  // 004BE793 lea eax, [esp+0x38]
    Push(c, c.eax);  // 004BE797 push eax
    c.ecx = c.esp + 0x40u;  // 004BE798 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 004BE79C push ecx
    c.edx = c.esp + 0x48u;  // 004BE79D lea edx, [esp+0x48]
    Push(c, c.edx);  // 004BE7A1 push edx
    Push(c, c.ecx);  // 004BE7A2 push ecx
    c.eax = c.esp;  // 004BE7A3 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 004BE7A5 mov [esp+0x54], esp
    Push(c, 0x16FC30u);  // 004BE7A9 push 0x16FC30
    Push(c, 0x0u);  // 004BE7AE push 0x00
    Push(c, 0x0u);  // 004BE7B0 push 0x00
    Push(c, 0x0u);  // 004BE7B2 push 0x00
    Push(c, 0x0u);  // 004BE7B4 push 0x00
    W32(c.eax, c.esi);  // 004BE7B6 mov [eax], esi
    CallAt(c, 0x004E9680, 0x004BE7BD);  // 004BE7B8 call 0x004E9680
    c.esp = c.esp + 0x38u;  // 004BE7BD add esp, 0x38
    c.eax = 0x485DE552u;  // 004BE7C0 mov eax, 0x485DE552
    Push(c, c.eax);  // 004BE7C5 push eax
    Push(c, c.ecx);  // 004BE7C6 push ecx
    c.eax = c.esp;  // 004BE7C7 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 004BE7C9 mov [esp+0x38], esp
    W32(c.eax, c.esi);  // 004BE7CD mov [eax], esi
    CallAt(c, 0x0011E570, 0x004BE7D4);  // 004BE7CF call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004BE7D4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x924u);  // 004BE7D9 mov ecx, [eax+0x924]
    c.esp = c.esp + 0x8u;  // 004BE7DF add esp, 0x08
    c.ecx = c.ecx + 1u;  // 004BE7E2 inc ecx
    W32(c.eax + 0x924u, c.ecx);  // 004BE7E3 mov [eax+0x924], ecx
    c.ecx = c.esp + 0x6Cu;  // 004BE7E9 lea ecx, [esp+0x6C]
    W8(c.esp + 0x60u, uint8_t(0x0u));  // 004BE7ED mov byte ptr [esp+0x60], 0x00
    CallAt(c, 0x0011D640, 0x004BE7F7);  // 004BE7F2 call 0x0011D640
    c.ecx = c.esp + 0x70u;  // 004BE7F7 lea ecx, [esp+0x70]
    W32(c.esp + 0x60u, 0xFFFFFFFFu);  // 004BE7FB mov dword ptr [esp+0x60], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004BE808);  // 004BE803 call 0x0011D640
    c.ecx = R32(c.esp + 0x58u);  // 004BE808 mov ecx, [esp+0x58]
    c.esi = Pop(c);  // 004BE80C pop esi
    W32(c.fs_base, c.ecx);  // 004BE80D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004BE814 pop ebx
    c.esp = c.esp + 0x5Cu;  // 004BE815 add esp, 0x5C
    return Ret(c);  // 004BE818 ret
}

// BroLvl_tunisia_Event8Truck1Death (004C48D0): calls the script interface's GScr_GetEntArray ("event8_truck1"), Scr_Wait, DynArray_Resize ("flak_burst"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("flak_burst"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("vehicle_explode"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("flak_burst"), the script interface's GScr_PlaySound, Scr_Wait, DynArray_Resize ("vehicle_explode"), the script interface's GScr_PlaySound, the script interface's GScr_SetModel ("p_sta_desert_v_opeltruck_d1"), Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_Event8Truck1Death(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004C48D0 push 0xFFFFFFFF
    Push(c, 0x34453Bu);  // 004C48D2 push 0x34453B
    c.eax = R32(c.fs_base);  // 004C48D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C48DD push eax
    W32(c.fs_base, c.esp);  // 004C48DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C48E5 push ecx
    Push(c, c.ebx);  // 004C48E6 push ebx
    Push(c, c.ebp);  // 004C48E7 push ebp
    Push(c, c.esi);  // 004C48E8 push esi
    Push(c, c.edi);  // 004C48E9 push edi
    c.ebx = 0u;  // 004C48EA xor ebx, ebx
    Push(c, 0x7FD284u);  // 004C48EC push 0x7FD284
    c.ecx = c.esp + 0x14u;  // 004C48F1 lea ecx, [esp+0x14]
    W32(c.esp + 0x20u, c.ebx);  // 004C48F5 mov [esp+0x20], ebx
    CallAt(c, 0x0011EB50, 0x004C48FE);  // 004C48F9 call 0x0011EB50
    Push(c, c.ebx);  // 004C48FE push ebx
    Push(c, c.ebx);  // 004C48FF push ebx
    Push(c, c.ebx);  // 004C4900 push ebx
    c.eax = c.esp + 0x1Cu;  // 004C4901 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 004C4905 push 0xD786B4C
    Push(c, c.eax);  // 004C490A push eax
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 004C490B mov byte ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x004C4916);  // 004C4910 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004C4916 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C4919 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 004C491D mov ebp, eax
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C491F mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C4928);  // 004C4923 call 0x0011D640
    Push(c, 0x40A00000u);  // 004C4928 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004C4932);  // 004C492D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4932 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4935 push 0x7F5DC0
    c.ecx = c.esp + 0x14u;  // 004C493A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C4943);  // 004C493E call 0x0011EB50
    c.eax = R32(c.esp + 0x30u);  // 004C4943 mov eax, [esp+0x30]
    c.edi = 0x1u;  // 004C4947 mov edi, 0x01
    ua = c.eax; ub = c.edi;
    W8(c.esp + 0x1Cu, uint8_t(0x2u));  // 004C494E mov byte ptr [esp+0x1C], 0x02
    if (ua <= ub) {  // 004C4953 jnbe 0x004C4962
        Push(c, 0x5u);  // 004C4955 push 0x05
        Push(c, 0x2u);  // 004C4957 push 0x02
        c.ecx = c.esp + 0x30u;  // 004C4959 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C4962);  // 004C495D call 0x00015A90
    }
    c.esi = R32(c.esp + 0x28u);  // 004C4962 mov esi, [esp+0x28]
    c.eax = R32(c.esi + 0x4u);  // 004C4966 mov eax, [esi+0x04]
    Push(c, c.ebx);  // 004C4969 push ebx
    Push(c, c.ebx);  // 004C496A push ebx
    Push(c, c.ebx);  // 004C496B push ebx
    c.ecx = c.esp + 0x1Cu;  // 004C496C lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C4970 push ecx
    Push(c, c.eax);  // 004C4971 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4978);  // 004C4972 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4978 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C497B lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C497F mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C4988);  // 004C4983 call 0x0011D640
    Push(c, 0x3E99999Au);  // 004C4988 push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x004C4992);  // 004C498D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4992 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4995 push 0x7F5DC0
    c.ecx = c.esp + 0x14u;  // 004C499A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C49A3);  // 004C499E call 0x0011EB50
    ua = R32(c.esp + 0x30u); ub = 0x2u;
    W8(c.esp + 0x1Cu, uint8_t(0x3u));  // 004C49A8 mov byte ptr [esp+0x1C], 0x03
    if (ua <= ub) {  // 004C49AD jnbe 0x004C49C0
        Push(c, 0x6u);  // 004C49AF push 0x06
        Push(c, 0x3u);  // 004C49B1 push 0x03
        c.ecx = c.esp + 0x30u;  // 004C49B3 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C49BC);  // 004C49B7 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 004C49BC mov esi, [esp+0x28]
    }
    c.eax = R32(c.esi + 0x8u);  // 004C49C0 mov eax, [esi+0x08]
    Push(c, c.ebx);  // 004C49C3 push ebx
    Push(c, c.ebx);  // 004C49C4 push ebx
    Push(c, c.ebx);  // 004C49C5 push ebx
    c.edx = c.esp + 0x1Cu;  // 004C49C6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 004C49CA push edx
    Push(c, c.eax);  // 004C49CB push eax
    CallAt(c, R32(0x9221DCu), 0x004C49D2);  // 004C49CC call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C49D2 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C49D5 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C49D9 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C49E2);  // 004C49DD call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 004C49E2 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004C49EC);  // 004C49E7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C49EC add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C49EF push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 004C49F4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C49FD);  // 004C49F8 call 0x0011EB50
    ua = R32(c.esp + 0x30u); ub = c.edi;
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 004C4A01 mov byte ptr [esp+0x1C], 0x04
    if (ua <= ub) {  // 004C4A06 jnbe 0x004C4A19
        Push(c, 0x5u);  // 004C4A08 push 0x05
        Push(c, 0x2u);  // 004C4A0A push 0x02
        c.ecx = c.esp + 0x30u;  // 004C4A0C lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C4A15);  // 004C4A10 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 004C4A15 mov esi, [esp+0x28]
    }
    c.eax = R32(c.esi + 0x4u);  // 004C4A19 mov eax, [esi+0x04]
    Push(c, c.ebx);  // 004C4A1C push ebx
    Push(c, c.ebx);  // 004C4A1D push ebx
    Push(c, c.ebx);  // 004C4A1E push ebx
    c.ecx = c.esp + 0x1Cu;  // 004C4A1F lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C4A23 push ecx
    Push(c, c.eax);  // 004C4A24 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4A2B);  // 004C4A25 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4A2B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C4A2E lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C4A32 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C4A3B);  // 004C4A36 call 0x0011D640
    Push(c, 0x3E4CCCCDu);  // 004C4A3B push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004C4A45);  // 004C4A40 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4A45 add esp, 0x04
    Push(c, 0x7F5DC0u);  // 004C4A48 push 0x7F5DC0
    c.ecx = c.esp + 0x14u;  // 004C4A4D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C4A56);  // 004C4A51 call 0x0011EB50
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W8(c.esp + 0x1Cu, uint8_t(0x5u));  // 004C4A5B mov byte ptr [esp+0x1C], 0x05
    if (ua <= ub) {  // 004C4A60 jnbe 0x004C4A73
        Push(c, 0x7u);  // 004C4A62 push 0x07
        Push(c, 0x4u);  // 004C4A64 push 0x04
        c.ecx = c.esp + 0x30u;  // 004C4A66 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C4A6F);  // 004C4A6A call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 004C4A6F mov esi, [esp+0x28]
    }
    Push(c, c.ebx);  // 004C4A73 push ebx
    Push(c, c.ebx);  // 004C4A74 push ebx
    c.edi = c.esi + 0xCu;  // 004C4A75 lea edi, [esi+0x0C]
    Push(c, c.ebx);  // 004C4A78 push ebx
    c.edx = c.esp + 0x1Cu;  // 004C4A79 lea edx, [esp+0x1C]
    c.eax = c.edi;  // 004C4A7D mov eax, edi
    c.eax = R32(c.eax);  // 004C4A7F mov eax, [eax]
    Push(c, c.edx);  // 004C4A81 push edx
    Push(c, c.eax);  // 004C4A82 push eax
    CallAt(c, R32(0x9221DCu), 0x004C4A89);  // 004C4A83 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4A89 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C4A8C lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C4A90 mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C4A99);  // 004C4A94 call 0x0011D640
    Push(c, 0x3F000000u);  // 004C4A99 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x004C4AA3);  // 004C4A9E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004C4AA3 add esp, 0x04
    Push(c, 0x7F4E40u);  // 004C4AA6 push 0x7F4E40
    c.ecx = c.esp + 0x14u;  // 004C4AAB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C4AB4);  // 004C4AAF call 0x0011EB50
    ua = R32(c.esp + 0x30u); ub = 0x3u;
    W8(c.esp + 0x1Cu, uint8_t(0x6u));  // 004C4AB9 mov byte ptr [esp+0x1C], 0x06
    if (ua <= ub) {  // 004C4ABE jnbe 0x004C4AD4
        Push(c, 0x7u);  // 004C4AC0 push 0x07
        Push(c, 0x4u);  // 004C4AC2 push 0x04
        c.ecx = c.esp + 0x30u;  // 004C4AC4 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x004C4ACD);  // 004C4AC8 call 0x00015A90
        c.esi = R32(c.esp + 0x28u);  // 004C4ACD mov esi, [esp+0x28]
        c.edi = c.esi + 0xCu;  // 004C4AD1 lea edi, [esi+0x0C]
    }
    c.eax = R32(c.edi);  // 004C4AD4 mov eax, [edi]
    Push(c, c.ebx);  // 004C4AD6 push ebx
    Push(c, c.ebx);  // 004C4AD7 push ebx
    Push(c, c.ebx);  // 004C4AD8 push ebx
    c.ecx = c.esp + 0x1Cu;  // 004C4AD9 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 004C4ADD push ecx
    Push(c, c.eax);  // 004C4ADE push eax
    CallAt(c, R32(0x9221DCu), 0x004C4AE5);  // 004C4ADF call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 004C4AE5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 004C4AE8 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C4AEC mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C4AF5);  // 004C4AF0 call 0x0011D640
    Push(c, 0x7FD07Cu);  // 004C4AF5 push 0x7FD07C
    c.ecx = c.esp + 0x14u;  // 004C4AFA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x004C4B03);  // 004C4AFE call 0x0011EB50
    Push(c, c.ebx);  // 004C4B03 push ebx
    c.edx = c.esp + 0x14u;  // 004C4B04 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004C4B08 push edx
    Push(c, c.ebp);  // 004C4B09 push ebp
    W8(c.esp + 0x28u, uint8_t(0x7u));  // 004C4B0A mov byte ptr [esp+0x28], 0x07
    CallAt(c, R32(0x922548u), 0x004C4B15);  // 004C4B0F call [0x00922548]
    c.esp = c.esp + 0xCu;  // 004C4B15 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 004C4B18 lea ecx, [esp+0x10]
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 004C4B1C mov byte ptr [esp+0x1C], bl
    CallAt(c, 0x0011D640, 0x004C4B25);  // 004C4B20 call 0x0011D640
    ua = c.esi; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004C4B27 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    if (ua != ub) {  // 004C4B2F jz 0x004C4B3A
        Push(c, c.esi);  // 004C4B31 push esi
        CallAt(c, 0x002F5E10, 0x004C4B37);  // 004C4B32 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 004C4B37 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x14u);  // 004C4B3A mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 004C4B3E pop edi
    c.esi = Pop(c);  // 004C4B3F pop esi
    c.ebp = Pop(c);  // 004C4B40 pop ebp
    c.ebx = Pop(c);  // 004C4B41 pop ebx
    W32(c.fs_base, c.ecx);  // 004C4B42 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004C4B49 add esp, 0x10
    return Ret(c);  // 004C4B4C ret
}

// BroLvl_tunisia_DynArray_Resize_IsAlive_targetname (004CA12D): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait, the script interface's GScr_GetVehicleNode ("targetname", "dkramer_73"), the script interface's BroLvl_prologue_VarsD_Set (2 times), the script interface's GScr_IsAlive, Scr_HashName ("stopthink"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's Scr_QueueNotify, BroLvl_tunisia_Event2NoBacktrackOff_4C89C0, Scr_WaitFrames, the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread (notify hashes 0x3D4CCCCD, 0xFFFFFFFF, 0xFEFDB41B, 0x37FF641A, 0x4CE6BD5B, 0x6A07CE36); threads of BroLvl_tunisia_Event2Guys; in an SEH frame, its script strings released
void BroLvl_tunisia_DynArray_Resize_IsAlive_targetname(X86Context& c) {
    c.ecx = c.ecx;  // 004CA12D lea ecx, [ecx]
loc_004CA130:
    c.esi = R32(0x921D6Cu);  // 004CA130 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA136 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA13C add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA144 jnbe 0x004CA151
        Push(c, 0x5u);  // 004CA146 push 0x05
        Push(c, 0x2u);  // 004CA148 push 0x02
        c.ecx = c.esi;  // 004CA14A mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA151);  // 004CA14C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA151 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 004CA153 mov edx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 004CA156 add eax, 0x04
    Push(c, c.edx);  // 004CA159 push edx
    CallAt(c, R32(0x922214u), 0x004CA160);  // 004CA15A call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CA160 add esp, 0x04
    if (c.eax == 0) goto loc_004CA208;  // 004CA165 jz 0x004CA208
    c.esi = R32(0x921D6Cu);  // 004CA16B mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA171 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA177 add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA17F jnbe 0x004CA18C
        Push(c, 0x5u);  // 004CA181 push 0x05
        Push(c, 0x2u);  // 004CA183 push 0x02
        c.ecx = c.esi;  // 004CA185 mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA18C);  // 004CA187 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA18C mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA18E add eax, 0x04
    c.eax = R32(c.eax);  // 004CA191 mov eax, [eax]
    Push(c, c.eax);  // 004CA193 push eax
    CallAt(c, R32(0x922210u), 0x004CA19A);  // 004CA194 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA19A add esp, 0x04
    if (c.eax == 0) goto loc_004CA208;  // 004CA19F jz 0x004CA208
    c.esi = R32(0x921D6Cu);  // 004CA1A1 mov esi, [0x00921D6C]
    c.eax = R32(c.esi + 0x854u);  // 004CA1A7 mov eax, [esi+0x854]
    c.esi = c.esi + 0x84Cu;  // 004CA1AD add esi, 0x84C
    if (c.eax <= c.ebx) {  // 004CA1B5 jnbe 0x004CA1C2
        Push(c, 0x5u);  // 004CA1B7 push 0x05
        Push(c, 0x2u);  // 004CA1B9 push 0x02
        c.ecx = c.esi;  // 004CA1BB mov ecx, esi
        CallAt(c, 0x00015A90, 0x004CA1C2);  // 004CA1BD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 004CA1C2 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 004CA1C4 add eax, 0x04
    c.eax = R32(c.eax);  // 004CA1C7 mov eax, [eax]
    Push(c, c.eax);  // 004CA1C9 push eax
    c.ecx = c.esp + 0x20u;  // 004CA1CA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 004CA1CE push ecx
    CallAt(c, R32(0x922B20u), 0x004CA1D5);  // 004CA1CF call [0x00922B20]
    c.edx = R32(c.eax);  // 004CA1D5 mov edx, [eax]
    W32(c.esp + 0x18u, c.edx);  // 004CA1D7 mov [esp+0x18], edx
    c.ecx = R32(c.eax + 0x4u);  // 004CA1DB mov ecx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.ecx);  // 004CA1DE mov [esp+0x1C], ecx
    c.edx = R32(c.eax + 0x8u);  // 004CA1E2 mov edx, [eax+0x08]
    c.eax = c.esp + 0x18u;  // 004CA1E5 lea eax, [esp+0x18]
    Push(c, c.eax);  // 004CA1E9 push eax
    Push(c, 0x4u);  // 004CA1EA push 0x04
    W32(c.esp + 0x28u, c.edx);  // 004CA1EC mov [esp+0x28], edx
    CallAt(c, R32(0x9222CCu), 0x004CA1F6);  // 004CA1F0 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004CA1F6 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004CA200);  // 004CA1FB call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004CA200 add esp, 0x14
    goto loc_004CA130;  // 004CA203 jmp 0x004CA130
loc_004CA208:
    Push(c, 0x82DDA8u);  // 004CA208 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 004CA20D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x004CA216);  // 004CA211 call 0x0011EB50
    Push(c, 0x7FE9B0u);  // 004CA216 push 0x7FE9B0
    c.ecx = c.esp + 0xCu;  // 004CA21B lea ecx, [esp+0x0C]
    W32(c.esp + 0x34u, 0x0u);  // 004CA21F mov dword ptr [esp+0x34], 0x00
    CallAt(c, 0x0011EB50, 0x004CA22C);  // 004CA227 call 0x0011EB50
    Push(c, 0x0u);  // 004CA22C push 0x00
    Push(c, 0x0u);  // 004CA22E push 0x00
    c.ecx = c.esp + 0x14u;  // 004CA230 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 004CA234 push ecx
    c.edx = c.esp + 0x14u;  // 004CA235 lea edx, [esp+0x14]
    Push(c, c.edx);  // 004CA239 push edx
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 004CA23A mov byte ptr [esp+0x40], bl
    CallAt(c, R32(0x9221D0u), 0x004CA244);  // 004CA23E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004CA244 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004CA247 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004CA24B mov esi, eax
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 004CA24D mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x004CA257);  // 004CA252 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 004CA257 lea ecx, [esp+0x0C]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 004CA25B mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CA268);  // 004CA263 call 0x0011D640
    Push(c, c.ebx);  // 004CA268 push ebx
    Push(c, 0xFEFDB41Bu);  // 004CA269 push 0xFEFDB41B
    Push(c, c.esi);  // 004CA26E push esi
    CallAt(c, R32(0x92297Cu), 0x004CA275);  // 004CA26F call [0x0092297C]
    Push(c, 0x2u);  // 004CA275 push 0x02
    Push(c, 0x37FF641Au);  // 004CA277 push 0x37FF641A
    Push(c, c.esi);  // 004CA27C push esi
    CallAt(c, R32(0x92297Cu), 0x004CA283);  // 004CA27D call [0x0092297C]
    c.eax = R32(0x921D6Cu);  // 004CA283 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004CA288 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004CA28E push ecx
    CallAt(c, R32(0x922214u), 0x004CA295);  // 004CA28F call [0x00922214]
    c.esp = c.esp + 0x1Cu;  // 004CA295 add esp, 0x1C
    if (c.eax == 0) goto loc_004CA322;  // 004CA29A jz 0x004CA322
    c.edx = R32(0x921D6Cu);  // 004CA2A0 mov edx, [0x00921D6C]
    c.eax = R32(c.edx + 0x858u);  // 004CA2A6 mov eax, [edx+0x858]
    Push(c, c.eax);  // 004CA2AC push eax
    CallAt(c, R32(0x922210u), 0x004CA2B3);  // 004CA2AD call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CA2B3 add esp, 0x04
    if (c.eax == 0) goto loc_004CA322;  // 004CA2B8 jz 0x004CA322
    c.esi = R32(0x921D6Cu);  // 004CA2BA mov esi, [0x00921D6C]
    c.eax = c.esp + 0xCu;  // 004CA2C0 lea eax, [esp+0x0C]
    Push(c, 0x7FDFA0u);  // 004CA2C4 push 0x7FDFA0
    Push(c, c.eax);  // 004CA2C9 push eax
    c.esi = c.esi + 0x858u;  // 004CA2CA add esi, 0x858
    CallAt(c, 0x0011D890, 0x004CA2D5);  // 004CA2D0 call 0x0011D890
    c.ecx = R32(c.eax);  // 004CA2D5 mov ecx, [eax]
    c.edx = R32(c.esi);  // 004CA2D7 mov edx, [esi]
    Push(c, c.ecx);  // 004CA2D9 push ecx
    Push(c, c.edx);  // 004CA2DA push edx
    CallAt(c, R32(0x9221A4u), 0x004CA2E1);  // 004CA2DB call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004CA2E1 mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x858u);  // 004CA2E6 mov esi, [eax+0x858]
    Push(c, 0xCu);  // 004CA2EC push 0x0C
    CallAt(c, R32(0x922928u), 0x004CA2F4);  // 004CA2EE call [0x00922928]
    c.esp = c.esp + 0x14u;  // 004CA2F4 add esp, 0x14
    if (c.eax != 0) {  // 004CA2F9 jz 0x004CA30D
        W32(c.eax, 0x7F5BA0u);  // 004CA2FB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4B77A0u);  // 004CA301 mov dword ptr [eax+0x04], 0x4B77A0
        W32(c.eax + 0x8u, c.esi);  // 004CA308 mov [eax+0x08], esi
        goto loc_004CA30F;  // 004CA30B jmp 0x004CA30F
    }
    c.eax = 0u;  // 004CA30D xor eax, eax
loc_004CA30F:
    Push(c, 0x0u);  // 004CA30F push 0x00
    Push(c, c.eax);  // 004CA311 push eax
    Push(c, c.esi);  // 004CA312 push esi
    Push(c, 0x0u);  // 004CA313 push 0x00
    Push(c, 0x0u);  // 004CA315 push 0x00
    Push(c, 0x0u);  // 004CA317 push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CA31F);  // 004CA319 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 004CA31F add esp, 0x18
loc_004CA322:
    c.eax = R32(0x921D6Cu);  // 004CA322 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004CA329 jz 0x004CA330
        c.eax = c.eax + 0x4u;  // 004CA32B add eax, 0x04
        goto loc_004CA332;  // 004CA32E jmp 0x004CA332
    }
    c.eax = 0u;  // 004CA330 xor eax, eax
loc_004CA332:
    c.ecx = R32(c.eax);  // 004CA332 mov ecx, [eax]
    Push(c, 0x4CE6BD5Bu);  // 004CA334 push 0x4CE6BD5B
    Push(c, c.ecx);  // 004CA339 push ecx
    CallAt(c, R32(0x9221A4u), 0x004CA340);  // 004CA33A call [0x009221A4]
    CallAt(c, 0x004C89C0, 0x004CA345);  // 004CA340 call 0x004C89C0
    Push(c, 0x0u);  // 004CA345 push 0x00
    CallAt(c, 0x0011E540, 0x004CA34C);  // 004CA347 call 0x0011E540
    c.eax = R32(0x921D6Cu);  // 004CA34C mov eax, [0x00921D6C]
    c.esp = c.esp + 0xCu;  // 004CA351 add esp, 0x0C
    if (c.eax != 0) {  // 004CA356 jz 0x004CA35D
        c.eax = c.eax + 0x4u;  // 004CA358 add eax, 0x04
        goto loc_004CA35F;  // 004CA35B jmp 0x004CA35F
    }
    c.eax = 0u;  // 004CA35D xor eax, eax
loc_004CA35F:
    c.edx = R32(c.eax);  // 004CA35F mov edx, [eax]
    Push(c, 0x6A07CE36u);  // 004CA361 push 0x6A07CE36
    Push(c, c.edx);  // 004CA366 push edx
    CallAt(c, R32(0x9221A4u), 0x004CA36D);  // 004CA367 call [0x009221A4]
    c.eax = R32(0x921D6Cu);  // 004CA36D mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004CA372 add esp, 0x08
    if (c.eax != 0) {  // 004CA377 jz 0x004CA37E
        c.eax = c.eax + 0x4u;  // 004CA379 add eax, 0x04
        goto loc_004CA380;  // 004CA37C jmp 0x004CA380
    }
    c.eax = 0u;  // 004CA37E xor eax, eax
loc_004CA380:
    c.esi = R32(c.eax);  // 004CA380 mov esi, [eax]
    Push(c, 0xCu);  // 004CA382 push 0x0C
    CallAt(c, R32(0x922928u), 0x004CA38A);  // 004CA384 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 004CA38A add esp, 0x04
    if (c.eax != 0) {  // 004CA38F jz 0x004CA3A3
        W32(c.eax, 0x7F5BA0u);  // 004CA391 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4BB720u);  // 004CA397 mov dword ptr [eax+0x04], 0x4BB720
        W32(c.eax + 0x8u, c.esi);  // 004CA39E mov [eax+0x08], esi
        goto loc_004CA3A5;  // 004CA3A1 jmp 0x004CA3A5
    }
    c.eax = 0u;  // 004CA3A3 xor eax, eax
loc_004CA3A5:
    Push(c, 0x0u);  // 004CA3A5 push 0x00
    Push(c, c.eax);  // 004CA3A7 push eax
    Push(c, c.esi);  // 004CA3A8 push esi
    Push(c, 0x0u);  // 004CA3A9 push 0x00
    Push(c, 0x0u);  // 004CA3AB push 0x00
    Push(c, 0x0u);  // 004CA3AD push 0x00
    CallAt(c, R32(0x92216Cu), 0x004CA3B5);  // 004CA3AF call [0x0092216C]
    c.ecx = R32(c.esp + 0x40u);  // 004CA3B5 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x18u;  // 004CA3B9 add esp, 0x18
    c.esi = Pop(c);  // 004CA3BC pop esi
    c.ebx = Pop(c);  // 004CA3BD pop ebx
    W32(c.fs_base, c.ecx);  // 004CA3BE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x2Cu;  // 004CA3C5 add esp, 0x2C
    return Ret(c);  // 004CA3C8 ret
}

// BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink (004CC040): calls Scr_EndOnString ("stopthink"), Scr_EndOnString ("death"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CC040 push 0xFFFFFFFF
    Push(c, 0x344C16u);  // 004CC042 push 0x344C16
    c.eax = R32(c.fs_base);  // 004CC047 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CC04D push eax
    W32(c.fs_base, c.esp);  // 004CC04E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004CC055 sub esp, 0x20
    Push(c, c.ebx);  // 004CC058 push ebx
    Push(c, c.ebp);  // 004CC059 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 004CC05A mov ebp, [esp+0x38]
    Push(c, c.esi);  // 004CC05E push esi
    Push(c, c.edi);  // 004CC05F push edi
    Push(c, 0x7FDFA0u);  // 004CC060 push 0x7FDFA0
    Push(c, c.ecx);  // 004CC065 push ecx
    c.eax = c.esp;  // 004CC066 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC068 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CC06C mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CC073);  // 004CC06E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CC073 add esp, 0x08
    Push(c, 0x831F60u);  // 004CC076 push 0x831F60
    Push(c, c.ecx);  // 004CC07B push ecx
    c.eax = c.esp;  // 004CC07C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CC07E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CC082 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CC089);  // 004CC084 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CC089 add esp, 0x08
    c.esp = c.esp;  // 004CC08C lea esp, [esp]
loc_004CC090:
    c.edi = R32(0x921D6Cu);  // 004CC090 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC096 mov eax, [edi+0x8D0]
    c.ecx = 0u;  // 004CC09C xor ecx, ecx
    c.ebx = 0u;  // 004CC09E xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CC0A2 setnle cl
    c.eax = c.ecx;  // 004CC0A5 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CC1EE;  // 004CC0A9 jz 0x004CC1EE
    c.esi = 0x1u;  // 004CC0AF mov esi, 0x01
    goto loc_004CC0C0;  // 004CC0B4 jmp 0x004CC0C0
loc_004CC0C0:
    c.eax = R32(c.edi + 0x8D0u);  // 004CC0C0 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004CC0C6 add edi, 0x8C8
    c.ebp = c.esi - 0x1u;  // 004CC0CC lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CC0D1 jb 0x004CC0DF
        c.edx = c.esi + 0x3u;  // 004CC0D3 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC0D6 push edx
        Push(c, c.esi);  // 004CC0D7 push esi
        c.ecx = c.edi;  // 004CC0D8 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC0DF);  // 004CC0DA call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC0DF mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC0E1 add eax, ebx
    c.eax = R32(c.eax);  // 004CC0E3 mov eax, [eax]
    Push(c, c.eax);  // 004CC0E5 push eax
    CallAt(c, R32(0x922214u), 0x004CC0EC);  // 004CC0E6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CC0EC add esp, 0x04
    if (c.eax == 0) goto loc_004CC1C2;  // 004CC0F1 jz 0x004CC1C2
    c.edi = R32(0x921D6Cu);  // 004CC0F7 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC0FD mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004CC103 add edi, 0x8C8
    if (c.ebp >= c.eax) {  // 004CC10B jb 0x004CC119
        c.ecx = c.esi + 0x3u;  // 004CC10D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CC110 push ecx
        Push(c, c.esi);  // 004CC111 push esi
        c.ecx = c.edi;  // 004CC112 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC119);  // 004CC114 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC119 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CC11B add eax, ebx
    c.eax = R32(c.eax);  // 004CC11D mov eax, [eax]
    Push(c, c.eax);  // 004CC11F push eax
    CallAt(c, R32(0x922210u), 0x004CC126);  // 004CC120 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CC126 add esp, 0x04
    if (c.eax == 0) goto loc_004CC1C2;  // 004CC12B jz 0x004CC1C2
    c.edi = R32(0x921D6Cu);  // 004CC131 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC137 mov eax, [edi+0x8D0]
    c.edi = c.edi + 0x8C8u;  // 004CC13D add edi, 0x8C8
    if (c.ebp >= c.eax) {  // 004CC145 jb 0x004CC153
        c.edx = c.esi + 0x3u;  // 004CC147 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CC14A push edx
        Push(c, c.esi);  // 004CC14B push esi
        c.ecx = c.edi;  // 004CC14C mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CC153);  // 004CC14E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CC153 mov eax, [edi]
    Push(c, c.ecx);  // 004CC155 push ecx
    c.eax = c.eax + c.ebx;  // 004CC156 add eax, ebx
    c.eax = R32(c.eax);  // 004CC158 mov eax, [eax]
    c.ecx = c.esp;  // 004CC15A mov ecx, esp
    W32(c.ecx, c.eax);  // 004CC15C mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CC15E mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CC162 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CC166 push ecx
    CallAt(c, 0x0011DB20, 0x004CC16C);  // 004CC167 call 0x0011DB20
    c.edi = c.eax;  // 004CC16C mov edi, eax
    c.ebp = 0u;  // 004CC16E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CC170 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CC175 jnz 0x004CC17C
        c.edi = 0x922E94u;  // 004CC177 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC17C push 0xB527D7F6
    c.ecx = c.edi;  // 004CC181 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CC188);  // 004CC183 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CC18A jnz 0x004CC1B5
        W32(c.esp + 0x1Cu, c.ebp);  // 004CC18C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CC190 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CC194 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CC198 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CC19C push edx
        Push(c, 0xB527D7F6u);  // 004CC19D push 0xB527D7F6
        c.ecx = c.edi;  // 004CC1A2 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CC1A4 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CC1AD);  // 004CC1A8 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CC1AD mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC1B5 mov eax, [eax]
    Push(c, c.eax);  // 004CC1B7 push eax
    CallAt(c, 0x001A8840, 0x004CC1BD);  // 004CC1B8 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CC1BD add esp, 0x08
    goto loc_004CC1C4;  // 004CC1C0 jmp 0x004CC1C4
loc_004CC1C2:
    c.ebp = 0u;  // 004CC1C2 xor ebp, ebp
loc_004CC1C4:
    c.edi = R32(0x921D6Cu);  // 004CC1C4 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8D0u);  // 004CC1CA mov eax, [edi+0x8D0]
    c.esi = c.esi + 1u;  // 004CC1D0 inc esi
    c.edx = 0u;  // 004CC1D1 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CC1D3 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CC1D6 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CC1DB setl dl
    c.eax = c.edx;  // 004CC1DE mov eax, edx
    if (c.eax != c.ebp) goto loc_004CC0C0;  // 004CC1E2 jnz 0x004CC0C0
    c.ebp = R32(c.esp + 0x40u);  // 004CC1E8 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CC1EC xor ebx, ebx
loc_004CC1EE:
    Push(c, c.ebp);  // 004CC1EE push ebp
    CallAt(c, 0x0011DB20, 0x004CC1F4);  // 004CC1EF call 0x0011DB20
    c.esi = c.eax;  // 004CC1F4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CC1F6 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CC1FB jnz 0x004CC202
        c.esi = 0x922E94u;  // 004CC1FD mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CC202 push 0xB527D7F6
    c.ecx = c.esi;  // 004CC207 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CC20E);  // 004CC209 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CC210 jnz 0x004CC240
        W32(c.esp + 0x24u, c.ebx);  // 004CC212 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CC216 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CC21A mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CC21E lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CC222 push eax
        Push(c, 0xB527D7F6u);  // 004CC223 push 0xB527D7F6
        c.ecx = c.esi;  // 004CC228 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CC22A mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CC237);  // 004CC232 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CC237 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CC240 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CC242 sub esp, 0x0C
    c.ecx = c.esp;  // 004CC245 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CC247 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CC24B push eax
    W32(c.ecx, c.ebx);  // 004CC24C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CC24E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CC251 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CC259);  // 004CC254 call 0x0045C270
    Push(c, c.ecx);  // 004CC259 push ecx
    c.eax = c.esp;  // 004CC25A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CC25C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CC260 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CC264 push ecx
    W32(c.eax, c.ebp);  // 004CC265 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CC26C);  // 004CC267 call 0x004C6850
    c.esi = R32(c.eax);  // 004CC26C mov esi, [eax]
    Push(c, c.esi);  // 004CC26E push esi
    CallAt(c, R32(0x922214u), 0x004CC275);  // 004CC26F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CC275 add esp, 0x18
    if (c.eax != 0) {  // 004CC27A jz 0x004CC296
        Push(c, c.ecx);  // 004CC27C push ecx
        c.eax = c.esp;  // 004CC27D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CC27F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CC283 push ecx
        W32(c.eax, c.esi);  // 004CC284 mov [eax], esi
        c.eax = c.esp;  // 004CC286 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CC288 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CC28C mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CC293);  // 004CC28E call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CC293 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CC296 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CC2A0);  // 004CC29B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CC2A0 add esp, 0x04
    goto loc_004CC090;  // 004CC2A3 jmp 0x004CC090
}

// BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink_4CE4F0 (004CE4F0): calls Scr_EndOnString ("stopthink"), Scr_EndOnString ("death"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink_4CE4F0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CE4F0 push 0xFFFFFFFF
    Push(c, 0x344EC4u);  // 004CE4F2 push 0x344EC4
    c.eax = R32(c.fs_base);  // 004CE4F7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CE4FD push eax
    W32(c.fs_base, c.esp);  // 004CE4FE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004CE505 sub esp, 0x20
    Push(c, c.ebx);  // 004CE508 push ebx
    Push(c, c.ebp);  // 004CE509 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 004CE50A mov ebp, [esp+0x38]
    Push(c, c.esi);  // 004CE50E push esi
    Push(c, c.edi);  // 004CE50F push edi
    Push(c, 0x7FDFA0u);  // 004CE510 push 0x7FDFA0
    Push(c, c.ecx);  // 004CE515 push ecx
    c.eax = c.esp;  // 004CE516 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE518 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CE51C mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CE523);  // 004CE51E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CE523 add esp, 0x08
    Push(c, 0x831F60u);  // 004CE526 push 0x831F60
    Push(c, c.ecx);  // 004CE52B push ecx
    c.eax = c.esp;  // 004CE52C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE52E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CE532 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CE539);  // 004CE534 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CE539 add esp, 0x08
    c.esp = c.esp;  // 004CE53C lea esp, [esp]
loc_004CE540:
    c.edi = R32(0x921D6Cu);  // 004CE540 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE546 mov eax, [edi+0x93C]
    c.ecx = 0u;  // 004CE54C xor ecx, ecx
    c.ebx = 0u;  // 004CE54E xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CE552 setnle cl
    c.eax = c.ecx;  // 004CE555 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CE69E;  // 004CE559 jz 0x004CE69E
    c.esi = 0x1u;  // 004CE55F mov esi, 0x01
    goto loc_004CE570;  // 004CE564 jmp 0x004CE570
loc_004CE570:
    c.eax = R32(c.edi + 0x93Cu);  // 004CE570 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004CE576 add edi, 0x934
    c.ebp = c.esi - 0x1u;  // 004CE57C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CE581 jb 0x004CE58F
        c.edx = c.esi + 0x3u;  // 004CE583 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE586 push edx
        Push(c, c.esi);  // 004CE587 push esi
        c.ecx = c.edi;  // 004CE588 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE58F);  // 004CE58A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE58F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE591 add eax, ebx
    c.eax = R32(c.eax);  // 004CE593 mov eax, [eax]
    Push(c, c.eax);  // 004CE595 push eax
    CallAt(c, R32(0x922214u), 0x004CE59C);  // 004CE596 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE59C add esp, 0x04
    if (c.eax == 0) goto loc_004CE672;  // 004CE5A1 jz 0x004CE672
    c.edi = R32(0x921D6Cu);  // 004CE5A7 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE5AD mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004CE5B3 add edi, 0x934
    if (c.ebp >= c.eax) {  // 004CE5BB jb 0x004CE5C9
        c.ecx = c.esi + 0x3u;  // 004CE5BD lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CE5C0 push ecx
        Push(c, c.esi);  // 004CE5C1 push esi
        c.ecx = c.edi;  // 004CE5C2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE5C9);  // 004CE5C4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE5C9 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CE5CB add eax, ebx
    c.eax = R32(c.eax);  // 004CE5CD mov eax, [eax]
    Push(c, c.eax);  // 004CE5CF push eax
    CallAt(c, R32(0x922210u), 0x004CE5D6);  // 004CE5D0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CE5D6 add esp, 0x04
    if (c.eax == 0) goto loc_004CE672;  // 004CE5DB jz 0x004CE672
    c.edi = R32(0x921D6Cu);  // 004CE5E1 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE5E7 mov eax, [edi+0x93C]
    c.edi = c.edi + 0x934u;  // 004CE5ED add edi, 0x934
    if (c.ebp >= c.eax) {  // 004CE5F5 jb 0x004CE603
        c.edx = c.esi + 0x3u;  // 004CE5F7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CE5FA push edx
        Push(c, c.esi);  // 004CE5FB push esi
        c.ecx = c.edi;  // 004CE5FC mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CE603);  // 004CE5FE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CE603 mov eax, [edi]
    Push(c, c.ecx);  // 004CE605 push ecx
    c.eax = c.eax + c.ebx;  // 004CE606 add eax, ebx
    c.eax = R32(c.eax);  // 004CE608 mov eax, [eax]
    c.ecx = c.esp;  // 004CE60A mov ecx, esp
    W32(c.ecx, c.eax);  // 004CE60C mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CE60E mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CE612 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CE616 push ecx
    CallAt(c, 0x0011DB20, 0x004CE61C);  // 004CE617 call 0x0011DB20
    c.edi = c.eax;  // 004CE61C mov edi, eax
    c.ebp = 0u;  // 004CE61E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CE620 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CE625 jnz 0x004CE62C
        c.edi = 0x922E94u;  // 004CE627 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE62C push 0xB527D7F6
    c.ecx = c.edi;  // 004CE631 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CE638);  // 004CE633 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CE63A jnz 0x004CE665
        W32(c.esp + 0x1Cu, c.ebp);  // 004CE63C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CE640 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CE644 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CE648 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CE64C push edx
        Push(c, 0xB527D7F6u);  // 004CE64D push 0xB527D7F6
        c.ecx = c.edi;  // 004CE652 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CE654 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CE65D);  // 004CE658 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CE65D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE665 mov eax, [eax]
    Push(c, c.eax);  // 004CE667 push eax
    CallAt(c, 0x001A8840, 0x004CE66D);  // 004CE668 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CE66D add esp, 0x08
    goto loc_004CE674;  // 004CE670 jmp 0x004CE674
loc_004CE672:
    c.ebp = 0u;  // 004CE672 xor ebp, ebp
loc_004CE674:
    c.edi = R32(0x921D6Cu);  // 004CE674 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x93Cu);  // 004CE67A mov eax, [edi+0x93C]
    c.esi = c.esi + 1u;  // 004CE680 inc esi
    c.edx = 0u;  // 004CE681 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CE683 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CE686 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CE68B setl dl
    c.eax = c.edx;  // 004CE68E mov eax, edx
    if (c.eax != c.ebp) goto loc_004CE570;  // 004CE692 jnz 0x004CE570
    c.ebp = R32(c.esp + 0x40u);  // 004CE698 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CE69C xor ebx, ebx
loc_004CE69E:
    Push(c, c.ebp);  // 004CE69E push ebp
    CallAt(c, 0x0011DB20, 0x004CE6A4);  // 004CE69F call 0x0011DB20
    c.esi = c.eax;  // 004CE6A4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CE6A6 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CE6AB jnz 0x004CE6B2
        c.esi = 0x922E94u;  // 004CE6AD mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CE6B2 push 0xB527D7F6
    c.ecx = c.esi;  // 004CE6B7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CE6BE);  // 004CE6B9 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CE6C0 jnz 0x004CE6F0
        W32(c.esp + 0x24u, c.ebx);  // 004CE6C2 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CE6C6 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CE6CA mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CE6CE lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CE6D2 push eax
        Push(c, 0xB527D7F6u);  // 004CE6D3 push 0xB527D7F6
        c.ecx = c.esi;  // 004CE6D8 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CE6DA mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CE6E7);  // 004CE6E2 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CE6E7 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CE6F0 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CE6F2 sub esp, 0x0C
    c.ecx = c.esp;  // 004CE6F5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CE6F7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CE6FB push eax
    W32(c.ecx, c.ebx);  // 004CE6FC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CE6FE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CE701 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CE709);  // 004CE704 call 0x0045C270
    Push(c, c.ecx);  // 004CE709 push ecx
    c.eax = c.esp;  // 004CE70A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CE70C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CE710 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CE714 push ecx
    W32(c.eax, c.ebp);  // 004CE715 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CE71C);  // 004CE717 call 0x004C6850
    c.esi = R32(c.eax);  // 004CE71C mov esi, [eax]
    Push(c, c.esi);  // 004CE71E push esi
    CallAt(c, R32(0x922214u), 0x004CE725);  // 004CE71F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CE725 add esp, 0x18
    if (c.eax != 0) {  // 004CE72A jz 0x004CE746
        Push(c, c.ecx);  // 004CE72C push ecx
        c.eax = c.esp;  // 004CE72D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CE72F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CE733 push ecx
        W32(c.eax, c.esi);  // 004CE734 mov [eax], esi
        c.eax = c.esp;  // 004CE736 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CE738 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CE73C mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CE743);  // 004CE73E call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CE743 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CE746 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CE750);  // 004CE74B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CE750 add esp, 0x04
    goto loc_004CE540;  // 004CE753 jmp 0x004CE540
}

// BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink_4CE9D0 (004CE9D0): calls Scr_EndOnString ("stopthink"), Scr_EndOnString ("death"), DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_Wait; in an SEH frame, its script strings released
void BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink_4CE9D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004CE9D0 push 0xFFFFFFFF
    Push(c, 0x344EF8u);  // 004CE9D2 push 0x344EF8
    c.eax = R32(c.fs_base);  // 004CE9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004CE9DD push eax
    W32(c.fs_base, c.esp);  // 004CE9DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004CE9E5 sub esp, 0x20
    Push(c, c.ebx);  // 004CE9E8 push ebx
    Push(c, c.ebp);  // 004CE9E9 push ebp
    c.ebp = R32(c.esp + 0x38u);  // 004CE9EA mov ebp, [esp+0x38]
    Push(c, c.esi);  // 004CE9EE push esi
    Push(c, c.edi);  // 004CE9EF push edi
    Push(c, 0x7FDFA0u);  // 004CE9F0 push 0x7FDFA0
    Push(c, c.ecx);  // 004CE9F5 push ecx
    c.eax = c.esp;  // 004CE9F6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CE9F8 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CE9FC mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CEA03);  // 004CE9FE call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CEA03 add esp, 0x08
    Push(c, 0x831F60u);  // 004CEA06 push 0x831F60
    Push(c, c.ecx);  // 004CEA0B push ecx
    c.eax = c.esp;  // 004CEA0C mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CEA0E mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 004CEA12 mov [eax], ebp
    CallAt(c, 0x0011D930, 0x004CEA19);  // 004CEA14 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 004CEA19 add esp, 0x08
    c.esp = c.esp;  // 004CEA1C lea esp, [esp]
loc_004CEA20:
    c.edi = R32(0x921D6Cu);  // 004CEA20 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEA26 mov eax, [edi+0x8E4]
    c.ecx = 0u;  // 004CEA2C xor ecx, ecx
    c.ebx = 0u;  // 004CEA2E xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 004CEA32 setnle cl
    c.eax = c.ecx;  // 004CEA35 mov eax, ecx
    if (c.eax == c.ebx) goto loc_004CEB7E;  // 004CEA39 jz 0x004CEB7E
    c.esi = 0x1u;  // 004CEA3F mov esi, 0x01
    goto loc_004CEA50;  // 004CEA44 jmp 0x004CEA50
loc_004CEA50:
    c.eax = R32(c.edi + 0x8E4u);  // 004CEA50 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004CEA56 add edi, 0x8DC
    c.ebp = c.esi - 0x1u;  // 004CEA5C lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CEA61 jb 0x004CEA6F
        c.edx = c.esi + 0x3u;  // 004CEA63 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CEA66 push edx
        Push(c, c.esi);  // 004CEA67 push esi
        c.ecx = c.edi;  // 004CEA68 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEA6F);  // 004CEA6A call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEA6F mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CEA71 add eax, ebx
    c.eax = R32(c.eax);  // 004CEA73 mov eax, [eax]
    Push(c, c.eax);  // 004CEA75 push eax
    CallAt(c, R32(0x922214u), 0x004CEA7C);  // 004CEA76 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CEA7C add esp, 0x04
    if (c.eax == 0) goto loc_004CEB52;  // 004CEA81 jz 0x004CEB52
    c.edi = R32(0x921D6Cu);  // 004CEA87 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEA8D mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004CEA93 add edi, 0x8DC
    if (c.ebp >= c.eax) {  // 004CEA9B jb 0x004CEAA9
        c.ecx = c.esi + 0x3u;  // 004CEA9D lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 004CEAA0 push ecx
        Push(c, c.esi);  // 004CEAA1 push esi
        c.ecx = c.edi;  // 004CEAA2 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEAA9);  // 004CEAA4 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEAA9 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CEAAB add eax, ebx
    c.eax = R32(c.eax);  // 004CEAAD mov eax, [eax]
    Push(c, c.eax);  // 004CEAAF push eax
    CallAt(c, R32(0x922210u), 0x004CEAB6);  // 004CEAB0 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CEAB6 add esp, 0x04
    if (c.eax == 0) goto loc_004CEB52;  // 004CEABB jz 0x004CEB52
    c.edi = R32(0x921D6Cu);  // 004CEAC1 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEAC7 mov eax, [edi+0x8E4]
    c.edi = c.edi + 0x8DCu;  // 004CEACD add edi, 0x8DC
    if (c.ebp >= c.eax) {  // 004CEAD5 jb 0x004CEAE3
        c.edx = c.esi + 0x3u;  // 004CEAD7 lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CEADA push edx
        Push(c, c.esi);  // 004CEADB push esi
        c.ecx = c.edi;  // 004CEADC mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEAE3);  // 004CEADE call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEAE3 mov eax, [edi]
    Push(c, c.ecx);  // 004CEAE5 push ecx
    c.eax = c.eax + c.ebx;  // 004CEAE6 add eax, ebx
    c.eax = R32(c.eax);  // 004CEAE8 mov eax, [eax]
    c.ecx = c.esp;  // 004CEAEA mov ecx, esp
    W32(c.ecx, c.eax);  // 004CEAEC mov [ecx], eax
    c.ecx = R32(c.esp + 0x44u);  // 004CEAEE mov ecx, [esp+0x44]
    W32(c.esp + 0x14u, c.esp);  // 004CEAF2 mov [esp+0x14], esp
    Push(c, c.ecx);  // 004CEAF6 push ecx
    CallAt(c, 0x0011DB20, 0x004CEAFC);  // 004CEAF7 call 0x0011DB20
    c.edi = c.eax;  // 004CEAFC mov edi, eax
    c.ebp = 0u;  // 004CEAFE xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CEB00 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CEB05 jnz 0x004CEB0C
        c.edi = 0x922E94u;  // 004CEB07 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEB0C push 0xB527D7F6
    c.ecx = c.edi;  // 004CEB11 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CEB18);  // 004CEB13 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CEB1A jnz 0x004CEB45
        W32(c.esp + 0x1Cu, c.ebp);  // 004CEB1C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CEB20 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CEB24 mov [esp+0x24], ebp
        c.edx = c.esp + 0x1Cu;  // 004CEB28 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 004CEB2C push edx
        Push(c, 0xB527D7F6u);  // 004CEB2D push 0xB527D7F6
        c.ecx = c.edi;  // 004CEB32 mov ecx, edi
        W32(c.esp + 0x44u, c.ebp);  // 004CEB34 mov [esp+0x44], ebp
        CallAt(c, 0x0045CC80, 0x004CEB3D);  // 004CEB38 call 0x0045CC80
        W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 004CEB3D mov dword ptr [esp+0x3C], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CEB45 mov eax, [eax]
    Push(c, c.eax);  // 004CEB47 push eax
    CallAt(c, 0x001A8840, 0x004CEB4D);  // 004CEB48 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CEB4D add esp, 0x08
    goto loc_004CEB54;  // 004CEB50 jmp 0x004CEB54
loc_004CEB52:
    c.ebp = 0u;  // 004CEB52 xor ebp, ebp
loc_004CEB54:
    c.edi = R32(0x921D6Cu);  // 004CEB54 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x8E4u);  // 004CEB5A mov eax, [edi+0x8E4]
    c.esi = c.esi + 1u;  // 004CEB60 inc esi
    c.edx = 0u;  // 004CEB61 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 004CEB63 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 004CEB66 lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 004CEB6B setl dl
    c.eax = c.edx;  // 004CEB6E mov eax, edx
    if (c.eax != c.ebp) goto loc_004CEA50;  // 004CEB72 jnz 0x004CEA50
    c.ebp = R32(c.esp + 0x40u);  // 004CEB78 mov ebp, [esp+0x40]
    c.ebx = 0u;  // 004CEB7C xor ebx, ebx
loc_004CEB7E:
    Push(c, c.ebp);  // 004CEB7E push ebp
    CallAt(c, 0x0011DB20, 0x004CEB84);  // 004CEB7F call 0x0011DB20
    c.esi = c.eax;  // 004CEB84 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CEB86 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CEB8B jnz 0x004CEB92
        c.esi = 0x922E94u;  // 004CEB8D mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEB92 push 0xB527D7F6
    c.ecx = c.esi;  // 004CEB97 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CEB9E);  // 004CEB99 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CEBA0 jnz 0x004CEBD0
        W32(c.esp + 0x24u, c.ebx);  // 004CEBA2 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, c.ebx);  // 004CEBA6 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CEBAA mov [esp+0x2C], ebx
        c.eax = c.esp + 0x24u;  // 004CEBAE lea eax, [esp+0x24]
        Push(c, c.eax);  // 004CEBB2 push eax
        Push(c, 0xB527D7F6u);  // 004CEBB3 push 0xB527D7F6
        c.ecx = c.esi;  // 004CEBB8 mov ecx, esi
        W32(c.esp + 0x40u, 0x1u);  // 004CEBBA mov dword ptr [esp+0x40], 0x01
        CallAt(c, 0x0045CC80, 0x004CEBC7);  // 004CEBC2 call 0x0045CC80
        W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 004CEBC7 mov dword ptr [esp+0x38], 0xFFFFFFFF
    }
    c.eax = R32(c.eax);  // 004CEBD0 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CEBD2 sub esp, 0x0C
    c.ecx = c.esp;  // 004CEBD5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CEBD7 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CEBDB push eax
    W32(c.ecx, c.ebx);  // 004CEBDC mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CEBDE mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CEBE1 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CEBE9);  // 004CEBE4 call 0x0045C270
    Push(c, c.ecx);  // 004CEBE9 push ecx
    c.eax = c.esp;  // 004CEBEA mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CEBEC lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CEBF0 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CEBF4 push ecx
    W32(c.eax, c.ebp);  // 004CEBF5 mov [eax], ebp
    CallAt(c, 0x004C6850, 0x004CEBFC);  // 004CEBF7 call 0x004C6850
    c.esi = R32(c.eax);  // 004CEBFC mov esi, [eax]
    Push(c, c.esi);  // 004CEBFE push esi
    CallAt(c, R32(0x922214u), 0x004CEC05);  // 004CEBFF call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CEC05 add esp, 0x18
    if (c.eax != 0) {  // 004CEC0A jz 0x004CEC26
        Push(c, c.ecx);  // 004CEC0C push ecx
        c.eax = c.esp;  // 004CEC0D mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CEC0F mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CEC13 push ecx
        W32(c.eax, c.esi);  // 004CEC14 mov [eax], esi
        c.eax = c.esp;  // 004CEC16 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CEC18 mov [esp+0x18], esp
        W32(c.eax, c.ebp);  // 004CEC1C mov [eax], ebp
        CallAt(c, 0x004CB4F0, 0x004CEC23);  // 004CEC1E call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CEC23 add esp, 0x08
    }
    Push(c, 0x40A00000u);  // 004CEC26 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004CEC30);  // 004CEC2B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004CEC30 add esp, 0x04
    goto loc_004CEA20;  // 004CEC33 jmp 0x004CEA20
}

// BroLvl_tunisia_DynArray_Resize_IsAlive (004CED57): calls DynArray_Resize (2 times), the script interface's GScr_IsAlive, DynArray_Resize, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, BroScr_AppendIfValidEnt, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, PtrVector_Assign_PROLOGUE_45C270, BroLvl_tunisia_SpawnArrayAtPositions, BroLvl_tunisia_KeyArrayGoal, Scr_WaitTill
void BroLvl_tunisia_DynArray_Resize_IsAlive(X86Context& c) {
    c.esp = c.esp;  // 004CED57 lea esp, [esp]
    c.edi = c.edi;  // 004CED5E mov edi, edi
loc_004CED60:
    c.eax = R32(0x921D6Cu);  // 004CED60 mov eax, [0x00921D6C]
    c.esi = R32(c.eax + 0x914u);  // 004CED65 mov esi, [eax+0x914]
    c.ecx = 0u;  // 004CED6B xor ecx, ecx
    c.ebx = 0u;  // 004CED6D xor ebx, ebx
    SetLow8(c.ecx, (int32_t(c.esi) > int32_t(c.ebx)) ? 1u : 0u);  // 004CED71 setnle cl
    if (c.ecx == c.ebx) goto loc_004CEEAD;  // 004CED76 jz 0x004CEEAD
    c.esi = 0x1u;  // 004CED7C mov esi, 0x01
loc_004CED81:
    c.edi = c.eax + 0x90Cu;  // 004CED81 lea edi, [eax+0x90C]
    c.eax = R32(c.edi + 0x8u);  // 004CED87 mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 004CED8A lea ebp, [esi-0x01]
    if (c.ebp >= c.eax) {  // 004CED8F jb 0x004CED9D
        c.eax = c.esi + 0x3u;  // 004CED91 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CED94 push eax
        Push(c, c.esi);  // 004CED95 push esi
        c.ecx = c.edi;  // 004CED96 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CED9D);  // 004CED98 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CED9D mov eax, [edi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 004CED9F mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CEDA2 add eax, ebx
    Push(c, c.ecx);  // 004CEDA4 push ecx
    CallAt(c, R32(0x922214u), 0x004CEDAB);  // 004CEDA5 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CEDAB add esp, 0x04
    if (c.eax == 0) goto loc_004CEE82;  // 004CEDB0 jz 0x004CEE82
    c.edi = R32(0x921D6Cu);  // 004CEDB6 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CEDBC mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CEDC2 add edi, 0x90C
    if (c.ebp >= c.eax) {  // 004CEDCA jb 0x004CEDD8
        c.edx = c.esi + 0x3u;  // 004CEDCC lea edx, [esi+0x03]
        Push(c, c.edx);  // 004CEDCF push edx
        Push(c, c.esi);  // 004CEDD0 push esi
        c.ecx = c.edi;  // 004CEDD1 mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEDD8);  // 004CEDD3 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEDD8 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 004CEDDA add eax, ebx
    c.eax = R32(c.eax);  // 004CEDDC mov eax, [eax]
    Push(c, c.eax);  // 004CEDDE push eax
    CallAt(c, R32(0x922210u), 0x004CEDE5);  // 004CEDDF call [0x00922210]
    c.esp = c.esp + 0x4u;  // 004CEDE5 add esp, 0x04
    if (c.eax == 0) goto loc_004CEE82;  // 004CEDEA jz 0x004CEE82
    c.edi = R32(0x921D6Cu);  // 004CEDF0 mov edi, [0x00921D6C]
    c.eax = R32(c.edi + 0x914u);  // 004CEDF6 mov eax, [edi+0x914]
    c.edi = c.edi + 0x90Cu;  // 004CEDFC add edi, 0x90C
    if (c.ebp >= c.eax) {  // 004CEE04 jb 0x004CEE12
        c.eax = c.esi + 0x3u;  // 004CEE06 lea eax, [esi+0x03]
        Push(c, c.eax);  // 004CEE09 push eax
        Push(c, c.esi);  // 004CEE0A push esi
        c.ecx = c.edi;  // 004CEE0B mov ecx, edi
        CallAt(c, 0x00015A90, 0x004CEE12);  // 004CEE0D call 0x00015A90
    }
    c.eax = R32(c.edi);  // 004CEE12 mov eax, [edi]
    c.edx = R32(c.eax + c.ebx * 1);  // 004CEE14 mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 004CEE17 add eax, ebx
    c.eax = R32(c.esp + 0x4Cu);  // 004CEE19 mov eax, [esp+0x4C]
    Push(c, c.ecx);  // 004CEE1D push ecx
    c.ecx = c.esp;  // 004CEE1E mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CEE20 mov [esp+0x14], esp
    Push(c, c.eax);  // 004CEE24 push eax
    W32(c.ecx, c.edx);  // 004CEE25 mov [ecx], edx
    CallAt(c, 0x0011DB20, 0x004CEE2C);  // 004CEE27 call 0x0011DB20
    c.edi = c.eax;  // 004CEE2C mov edi, eax
    c.ebp = 0u;  // 004CEE2E xor ebp, ebp
    c.esp = c.esp + 0x4u;  // 004CEE30 add esp, 0x04
    if (c.edi == c.ebp) {  // 004CEE35 jnz 0x004CEE3C
        c.edi = 0x922E94u;  // 004CEE37 mov edi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEE3C push 0xB527D7F6
    c.ecx = c.edi;  // 004CEE41 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x004CEE48);  // 004CEE43 call 0x0011DB70
    if (c.eax == c.ebp) {  // 004CEE4A jnz 0x004CEE75
        W32(c.esp + 0x1Cu, c.ebp);  // 004CEE4C mov [esp+0x1C], ebp
        W32(c.esp + 0x20u, c.ebp);  // 004CEE50 mov [esp+0x20], ebp
        W32(c.esp + 0x24u, c.ebp);  // 004CEE54 mov [esp+0x24], ebp
        c.ecx = c.esp + 0x1Cu;  // 004CEE58 lea ecx, [esp+0x1C]
        Push(c, c.ecx);  // 004CEE5C push ecx
        Push(c, 0xB527D7F6u);  // 004CEE5D push 0xB527D7F6
        c.ecx = c.edi;  // 004CEE62 mov ecx, edi
        W32(c.esp + 0x50u, c.ebp);  // 004CEE64 mov [esp+0x50], ebp
        CallAt(c, 0x0045CC80, 0x004CEE6D);  // 004CEE68 call 0x0045CC80
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004CEE6D mov dword ptr [esp+0x48], 0xFFFFFFFF
    }
    c.edx = R32(c.eax);  // 004CEE75 mov edx, [eax]
    Push(c, c.edx);  // 004CEE77 push edx
    CallAt(c, 0x001A8840, 0x004CEE7D);  // 004CEE78 call 0x001A8840
    c.esp = c.esp + 0x8u;  // 004CEE7D add esp, 0x08
    goto loc_004CEE84;  // 004CEE80 jmp 0x004CEE84
loc_004CEE82:
    c.ebp = 0u;  // 004CEE82 xor ebp, ebp
loc_004CEE84:
    c.eax = R32(0x921D6Cu);  // 004CEE84 mov eax, [0x00921D6C]
    c.edi = R32(c.eax + 0x914u);  // 004CEE89 mov edi, [eax+0x914]
    c.esi = c.esi + 1u;  // 004CEE8F inc esi
    c.edx = 0u;  // 004CEE90 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 004CEE92 lea ecx, [esi-0x01]
    c.ebx = c.ebx + 0x4u;  // 004CEE95 add ebx, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.edi)) ? 1u : 0u);  // 004CEE9A setl dl
    c.ecx = c.edx;  // 004CEE9D mov ecx, edx
    if (c.ecx != c.ebp) goto loc_004CED81;  // 004CEEA1 jnz 0x004CED81
    c.edi = R32(c.esp + 0x4Cu);  // 004CEEA7 mov edi, [esp+0x4C]
    c.ebx = 0u;  // 004CEEAB xor ebx, ebx
loc_004CEEAD:
    c.eax = R32(c.eax + 0x6ECu);  // 004CEEAD mov eax, [eax+0x6EC]
    Push(c, c.ecx);  // 004CEEB3 push ecx
    c.ecx = c.esp;  // 004CEEB4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004CEEB6 mov [esp+0x14], esp
    Push(c, c.edi);  // 004CEEBA push edi
    W32(c.ecx, c.eax);  // 004CEEBB mov [ecx], eax
    CallAt(c, 0x0011DB20, 0x004CEEC2);  // 004CEEBD call 0x0011DB20
    c.esi = c.eax;  // 004CEEC2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 004CEEC4 add esp, 0x04
    if (c.esi == c.ebx) {  // 004CEEC9 jnz 0x004CEED0
        c.esi = 0x922E94u;  // 004CEECB mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEED0 push 0xB527D7F6
    c.ecx = c.esi;  // 004CEED5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CEEDC);  // 004CEED7 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CEEDE jnz 0x004CEF10
        W32(c.esp + 0x28u, c.ebx);  // 004CEEE0 mov [esp+0x28], ebx
        W32(c.esp + 0x2Cu, c.ebx);  // 004CEEE4 mov [esp+0x2C], ebx
        W32(c.esp + 0x30u, c.ebx);  // 004CEEE8 mov [esp+0x30], ebx
        c.ecx = c.esp + 0x28u;  // 004CEEEC lea ecx, [esp+0x28]
        Push(c, c.ecx);  // 004CEEF0 push ecx
        Push(c, 0xB527D7F6u);  // 004CEEF1 push 0xB527D7F6
        c.ecx = c.esi;  // 004CEEF6 mov ecx, esi
        W32(c.esp + 0x50u, 0x1u);  // 004CEEF8 mov dword ptr [esp+0x50], 0x01
        CallAt(c, 0x0045CC80, 0x004CEF05);  // 004CEF00 call 0x0045CC80
        W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 004CEF05 mov dword ptr [esp+0x48], 0xFFFFFFFF
        c.ecx = c.ecx;  // 004CEF0D lea ecx, [ecx]
    }
    c.edx = R32(c.eax);  // 004CEF10 mov edx, [eax]
    Push(c, c.edx);  // 004CEF12 push edx
    CallAt(c, 0x001A8840, 0x004CEF18);  // 004CEF13 call 0x001A8840
    Push(c, c.edi);  // 004CEF18 push edi
    CallAt(c, 0x0011DB20, 0x004CEF1E);  // 004CEF19 call 0x0011DB20
    c.esi = c.eax;  // 004CEF1E mov esi, eax
    c.esp = c.esp + 0xCu;  // 004CEF20 add esp, 0x0C
    if (c.esi == c.ebx) {  // 004CEF25 jnz 0x004CEF2C
        c.esi = 0x922E94u;  // 004CEF27 mov esi, 0x922E94
    }
    Push(c, 0xB527D7F6u);  // 004CEF2C push 0xB527D7F6
    c.ecx = c.esi;  // 004CEF31 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004CEF38);  // 004CEF33 call 0x0011DB70
    if (c.eax == c.ebx) {  // 004CEF3A jnz 0x004CEF70
        W32(c.esp + 0x30u, c.ebx);  // 004CEF3C mov [esp+0x30], ebx
        W32(c.esp + 0x34u, c.ebx);  // 004CEF40 mov [esp+0x34], ebx
        W32(c.esp + 0x38u, c.ebx);  // 004CEF44 mov [esp+0x38], ebx
        c.eax = c.esp + 0x30u;  // 004CEF48 lea eax, [esp+0x30]
        Push(c, c.eax);  // 004CEF4C push eax
        Push(c, 0xB527D7F6u);  // 004CEF4D push 0xB527D7F6
        c.ecx = c.esi;  // 004CEF52 mov ecx, esi
        W32(c.esp + 0x4Cu, 0x2u);  // 004CEF54 mov dword ptr [esp+0x4C], 0x02
        CallAt(c, 0x0045CC80, 0x004CEF61);  // 004CEF5C call 0x0045CC80
        W32(c.esp + 0x44u, 0xFFFFFFFFu);  // 004CEF61 mov dword ptr [esp+0x44], 0xFFFFFFFF
        c.esp = c.esp;  // 004CEF69 lea esp, [esp]
    }
    c.eax = R32(c.eax);  // 004CEF70 mov eax, [eax]
    c.esp = c.esp - 0xCu;  // 004CEF72 sub esp, 0x0C
    c.ecx = c.esp;  // 004CEF75 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 004CEF77 mov [esp+0x1C], esp
    Push(c, c.eax);  // 004CEF7B push eax
    W32(c.ecx, c.ebx);  // 004CEF7C mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 004CEF7E mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 004CEF81 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x004CEF89);  // 004CEF84 call 0x0045C270
    Push(c, c.ecx);  // 004CEF89 push ecx
    c.eax = c.esp;  // 004CEF8A mov eax, esp
    c.ecx = c.esp + 0x24u;  // 004CEF8C lea ecx, [esp+0x24]
    W32(c.esp + 0x20u, c.esp);  // 004CEF90 mov [esp+0x20], esp
    Push(c, c.ecx);  // 004CEF94 push ecx
    W32(c.eax, c.edi);  // 004CEF95 mov [eax], edi
    CallAt(c, 0x004C6850, 0x004CEF9C);  // 004CEF97 call 0x004C6850
    c.esi = R32(c.eax);  // 004CEF9C mov esi, [eax]
    Push(c, c.esi);  // 004CEF9E push esi
    CallAt(c, R32(0x922214u), 0x004CEFA5);  // 004CEF9F call [0x00922214]
    c.esp = c.esp + 0x18u;  // 004CEFA5 add esp, 0x18
    if (c.eax != 0) {  // 004CEFAA jz 0x004CEFC6
        Push(c, c.ecx);  // 004CEFAC push ecx
        c.eax = c.esp;  // 004CEFAD mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 004CEFAF mov [esp+0x14], esp
        Push(c, c.ecx);  // 004CEFB3 push ecx
        W32(c.eax, c.esi);  // 004CEFB4 mov [eax], esi
        c.eax = c.esp;  // 004CEFB6 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004CEFB8 mov [esp+0x18], esp
        W32(c.eax, c.edi);  // 004CEFBC mov [eax], edi
        CallAt(c, 0x004CB4F0, 0x004CEFC3);  // 004CEFBE call 0x004CB4F0
        c.esp = c.esp + 0x8u;  // 004CEFC3 add esp, 0x08
    }
    c.eax = 0xD76D0BDu;  // 004CEFC6 mov eax, 0xD76D0BD
    Push(c, c.eax);  // 004CEFCB push eax
    Push(c, c.ecx);  // 004CEFCC push ecx
    c.eax = c.esp;  // 004CEFCD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004CEFCF mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 004CEFD3 mov [eax], edi
    CallAt(c, 0x0011E570, 0x004CEFDA);  // 004CEFD5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004CEFDA add esp, 0x08
    goto loc_004CED60;  // 004CEFDD jmp 0x004CED60
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004BE520) { decomp::BroLvl_tunisia_Event8P38Flyby(ctx); }
DECOMP_FUNC(004C48D0) { decomp::BroLvl_tunisia_Event8Truck1Death(ctx); }
DECOMP_FUNC(004CA12D) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive_targetname(ctx); }
DECOMP_FUNC(004CC040) { decomp::BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink(ctx); }
DECOMP_FUNC(004CE4F0) { decomp::BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink_4CE4F0(ctx); }
DECOMP_FUNC(004CE9D0) { decomp::BroLvl_tunisia_EndOnString_DynArray_Resize_stopthink_4CE9D0(ctx); }
DECOMP_FUNC(004CED57) { decomp::BroLvl_tunisia_DynArray_Resize_IsAlive(ctx); }
