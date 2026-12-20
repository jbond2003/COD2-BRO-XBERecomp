// script / OMAHEACH mission section, agent 2 round 38: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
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

// BroLvl_omaha_beach_WarehouseDoorGuys (006956E0): calls the script interface's GScr_GetEntArray ("door_guys0"), the script interface's GScr_GetEntArray ("door_guys1"), Scr_Wait, the script interface's GScr_ForceSpawn, Scr_Wait, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("explosion"), the script interface's GScr_GetEntArray ("orig_warehouse_throw_0"), the script interface's GScr_GetEntArray ("orig_warehouse_throw_1"), BroScr_DeathPhysicsLaunchNoForce, Scr_Wait, BroScr_DeathPhysicsLaunchNoForce; in an SEH frame, its script strings released
void BroLvl_omaha_beach_WarehouseDoorGuys(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006956E0 push 0xFFFFFFFF
    Push(c, 0x35B996u);  // 006956E2 push 0x35B996
    c.eax = R32(c.fs_base);  // 006956E7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006956ED push eax
    W32(c.fs_base, c.esp);  // 006956EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006956F5 sub esp, 0x08
    Push(c, c.ebx);  // 006956F8 push ebx
    Push(c, c.ebp);  // 006956F9 push ebp
    Push(c, c.esi);  // 006956FA push esi
    Push(c, c.edi);  // 006956FB push edi
    Push(c, 0x815E0Cu);  // 006956FC push 0x815E0C
    c.ecx = c.esp + 0x14u;  // 00695701 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069570A);  // 00695705 call 0x0011EB50
    Push(c, 0x0u);  // 0069570A push 0x00
    Push(c, 0x0u);  // 0069570C push 0x00
    Push(c, 0x0u);  // 0069570E push 0x00
    c.eax = c.esp + 0x1Cu;  // 00695710 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00695714 push 0xD786B4C
    Push(c, c.eax);  // 00695719 push eax
    W32(c.esp + 0x34u, 0x0u);  // 0069571A mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221C4u), 0x00695728);  // 00695722 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 00695728 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069572B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069572E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 00695732 mov esi, eax
    W32(c.esp + 0x20u, c.ebp);  // 00695734 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0069573D);  // 00695738 call 0x0011D640
    Push(c, 0x815E00u);  // 0069573D push 0x815E00
    c.ecx = c.esp + 0x14u;  // 00695742 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069574B);  // 00695746 call 0x0011EB50
    Push(c, 0x0u);  // 0069574B push 0x00
    Push(c, 0x0u);  // 0069574D push 0x00
    Push(c, 0x0u);  // 0069574F push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00695751 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 00695755 push 0xD786B4C
    Push(c, c.ecx);  // 0069575A push ecx
    W32(c.esp + 0x34u, 0x1u);  // 0069575B mov dword ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x00695769);  // 00695763 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00695769 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069576C lea ecx, [esp+0x10]
    c.edi = c.eax;  // 00695770 mov edi, eax
    W32(c.esp + 0x20u, c.ebp);  // 00695772 mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x0069577B);  // 00695776 call 0x0011D640
    Push(c, 0x41A00000u);  // 0069577B push 0x41A00000
    CallAt(c, 0x0011E4F0, 0x00695785);  // 00695780 call 0x0011E4F0
    Push(c, 0x0u);  // 00695785 push 0x00
    Push(c, c.esi);  // 00695787 push esi
    CallAt(c, R32(0x922520u), 0x0069578E);  // 00695788 call [0x00922520]
    Push(c, 0x3F000000u);  // 0069578E push 0x3F000000
    c.esi = c.eax;  // 00695793 mov esi, eax
    CallAt(c, 0x0011E4F0, 0x0069579A);  // 00695795 call 0x0011E4F0
    Push(c, 0x0u);  // 0069579A push 0x00
    Push(c, c.edi);  // 0069579C push edi
    CallAt(c, R32(0x922520u), 0x006957A3);  // 0069579D call [0x00922520]
    c.edx = R32(0x921F94u);  // 006957A3 mov edx, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006957A9 add esp, 0x18
    Push(c, 0x83D2ACu);  // 006957AC push 0x83D2AC
    Push(c, c.ecx);  // 006957B1 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006957B2 mov ecx, [edx+0x8A0]
    c.edi = c.eax;  // 006957B8 mov edi, eax
    c.eax = c.esp;  // 006957BA mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006957BC mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006957C0 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006957C7);  // 006957C2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006957C7 add esp, 0x08
    Push(c, 0x815DE8u);  // 006957CA push 0x815DE8
    c.ecx = c.esp + 0x14u;  // 006957CF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006957D8);  // 006957D3 call 0x0011EB50
    Push(c, 0x0u);  // 006957D8 push 0x00
    Push(c, 0x0u);  // 006957DA push 0x00
    Push(c, 0x0u);  // 006957DC push 0x00
    c.edx = c.esp + 0x1Cu;  // 006957DE lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006957E2 push 0xD786B4C
    Push(c, c.edx);  // 006957E7 push edx
    W32(c.esp + 0x34u, 0x2u);  // 006957E8 mov dword ptr [esp+0x34], 0x02
    CallAt(c, R32(0x9221C4u), 0x006957F6);  // 006957F0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006957F6 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006957F9 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006957FD mov ebx, eax
    W32(c.esp + 0x20u, c.ebp);  // 006957FF mov [esp+0x20], ebp
    CallAt(c, 0x0011D640, 0x00695808);  // 00695803 call 0x0011D640
    Push(c, 0x815DD0u);  // 00695808 push 0x815DD0
    c.ecx = c.esp + 0x18u;  // 0069580D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00695816);  // 00695811 call 0x0011EB50
    Push(c, 0x0u);  // 00695816 push 0x00
    Push(c, 0x0u);  // 00695818 push 0x00
    Push(c, 0x0u);  // 0069581A push 0x00
    c.eax = c.esp + 0x20u;  // 0069581C lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 00695820 push 0xD786B4C
    Push(c, c.eax);  // 00695825 push eax
    W32(c.esp + 0x34u, 0x3u);  // 00695826 mov dword ptr [esp+0x34], 0x03
    CallAt(c, R32(0x9221C4u), 0x00695834);  // 0069582E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00695834 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 00695837 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 0069583B mov ebp, eax
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0069583D mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069584A);  // 00695845 call 0x0011D640
    LoadSS(c, 0, R32(0x83EF08u));  // 0069584A movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00695852 movss [esp+0x10], xmm0
    c.ecx = R32(c.esp + 0x10u);  // 00695858 mov ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069585C push ecx
    Push(c, c.ecx);  // 0069585D push ecx
    c.eax = c.esp;  // 0069585E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00695860 mov [esp+0x18], esp
    Push(c, c.ecx);  // 00695864 push ecx
    W32(c.eax, c.ebx);  // 00695865 mov [eax], ebx
    c.eax = c.esp;  // 00695867 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00695869 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0069586D mov [eax], esi
    CallAt(c, 0x001285E0, 0x00695874);  // 0069586F call 0x001285E0
    Push(c, 0x3DCCCCCDu);  // 00695874 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x0069587E);  // 00695879 call 0x0011E4F0
    LoadSS(c, 0, R32(0x83EF08u));  // 0069587E movss xmm0, dword ptr [0x0083EF08]
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00695886 movss [esp+0x20], xmm0
    c.edx = R32(c.esp + 0x20u);  // 0069588C mov edx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 00695890 add esp, 0x10
    Push(c, c.edx);  // 00695893 push edx
    Push(c, c.ecx);  // 00695894 push ecx
    c.eax = c.esp;  // 00695895 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00695897 mov [esp+0x18], esp
    Push(c, c.ecx);  // 0069589B push ecx
    W32(c.eax, c.ebp);  // 0069589C mov [eax], ebp
    c.eax = c.esp;  // 0069589E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006958A0 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 006958A4 mov [eax], edi
    CallAt(c, 0x001285E0, 0x006958AB);  // 006958A6 call 0x001285E0
    c.ecx = R32(c.esp + 0x24u);  // 006958AB mov ecx, [esp+0x24]
    c.esp = c.esp + 0xCu;  // 006958AF add esp, 0x0C
    c.edi = Pop(c);  // 006958B2 pop edi
    c.esi = Pop(c);  // 006958B3 pop esi
    c.ebp = Pop(c);  // 006958B4 pop ebp
    W32(c.fs_base, c.ecx);  // 006958B5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006958BC pop ebx
    c.esp = c.esp + 0x14u;  // 006958BD add esp, 0x14
    return Ret(c);  // 006958C0 ret
}

// BroLvl_omaha_beach_StreetTank (00695CF0): calls the script interface's GScr_GetVehicleNode ("targetname", "street_tank_start"), the script interface's GScr_SpawnVehicle ("ShermanTank", "street_tank", "v_sherman"), the script interface's GScr_Vehicle_AttachPath, the script interface's GScr_GetVehicleNode ("targetname", "gate_node"), the script interface's GScr_Vehicle_SetWaitNode, ScrWait_NotifyName ("reached_wait_node"), the script interface's GScr_Vehicle_SetSpeed, the script interface's GScr_DisconnectPaths; sets to 1 the byte +0x50 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_StreetTank(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00695CF0 push 0xFFFFFFFF
    Push(c, 0x35BA28u);  // 00695CF2 push 0x35BA28
    c.eax = R32(c.fs_base);  // 00695CF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00695CFD push eax
    W32(c.fs_base, c.esp);  // 00695CFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x34u;  // 00695D05 sub esp, 0x34
    Push(c, c.esi);  // 00695D08 push esi
    Push(c, 0x82DDA8u);  // 00695D09 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00695D0E lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00695D17);  // 00695D12 call 0x0011EB50
    Push(c, 0x815E84u);  // 00695D17 push 0x815E84
    c.ecx = c.esp + 0x8u;  // 00695D1C lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0x0u);  // 00695D20 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x00695D2D);  // 00695D28 call 0x0011EB50
    Push(c, 0x0u);  // 00695D2D push 0x00
    Push(c, 0x0u);  // 00695D2F push 0x00
    c.eax = c.esp + 0x10u;  // 00695D31 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00695D35 push eax
    c.ecx = c.esp + 0x10u;  // 00695D36 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00695D3A push ecx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 00695D3B mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221D0u), 0x00695D46);  // 00695D40 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00695D46 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 00695D49 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, c.eax);  // 00695D4D mov [esp+0x18], eax
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 00695D51 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x00695D5B);  // 00695D56 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00695D5B lea ecx, [esp+0x08]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00695D5F mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695D6C);  // 00695D67 call 0x0011D640
    Push(c, 0x7F7930u);  // 00695D6C push 0x7F7930
    c.ecx = c.esp + 0x10u;  // 00695D71 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00695D7A);  // 00695D75 call 0x0011EB50
    Push(c, 0x815E78u);  // 00695D7A push 0x815E78
    c.ecx = c.esp + 0x8u;  // 00695D7F lea ecx, [esp+0x08]
    W32(c.esp + 0x44u, 0x2u);  // 00695D83 mov dword ptr [esp+0x44], 0x02
    CallAt(c, 0x0011EB50, 0x00695D90);  // 00695D8B call 0x0011EB50
    Push(c, 0x7F790Cu);  // 00695D90 push 0x7F790C
    c.ecx = c.esp + 0xCu;  // 00695D95 lea ecx, [esp+0x0C]
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 00695D99 mov byte ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x00695DA3);  // 00695D9E call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00695DA3 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00695DA6 push 0x00
    c.edx = c.esp + 0x24u;  // 00695DA8 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00695DAC push edx
    c.eax = c.esp + 0x34u;  // 00695DAD lea eax, [esp+0x34]
    Push(c, c.eax);  // 00695DB1 push eax
    c.ecx = c.esp + 0x18u;  // 00695DB2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00695DB6 push ecx
    c.edx = c.esp + 0x14u;  // 00695DB7 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00695DBB push edx
    c.eax = c.esp + 0x1Cu;  // 00695DBC lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00695DC0 push eax
    W8(c.esp + 0x58u, uint8_t(0x4u));  // 00695DC1 mov byte ptr [esp+0x58], 0x04
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00695DC6 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00695DCC movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00695DD2 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 00695DD8 movss [esp+0x44], xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00695DDE movss [esp+0x48], xmm0
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 00695DE4 movss [esp+0x4C], xmm0
    CallAt(c, R32(0x9222FCu), 0x00695DF0);  // 00695DEA call [0x009222FC]
    c.esp = c.esp + 0x18u;  // 00695DF0 add esp, 0x18
    c.ecx = c.esp + 0x8u;  // 00695DF3 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00695DF7 mov esi, eax
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 00695DF9 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x00695E03);  // 00695DFE call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 00695E03 lea ecx, [esp+0x04]
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00695E07 mov byte ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D640, 0x00695E11);  // 00695E0C call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00695E11 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00695E15 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695E22);  // 00695E1D call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00695E22 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00695E26 push ecx
    Push(c, c.esi);  // 00695E27 push esi
    CallAt(c, R32(0x92287Cu), 0x00695E2E);  // 00695E28 call [0x0092287C]
    c.esp = c.esp + 0x8u;  // 00695E2E add esp, 0x08
    Push(c, 0x82DDA8u);  // 00695E31 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00695E36 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00695E3F);  // 00695E3A call 0x0011EB50
    W32(c.esp + 0x40u, 0x5u);  // 00695E3F mov dword ptr [esp+0x40], 0x05
    Push(c, 0x815E6Cu);  // 00695E47 push 0x815E6C
    c.ecx = c.esp + 0x14u;  // 00695E4C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00695E55);  // 00695E50 call 0x0011EB50
    Push(c, 0x0u);  // 00695E55 push 0x00
    Push(c, 0x0u);  // 00695E57 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00695E59 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00695E5D push edx
    c.eax = c.esp + 0x1Cu;  // 00695E5E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00695E62 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 00695E63 mov byte ptr [esp+0x50], 0x06
    CallAt(c, R32(0x9221D0u), 0x00695E6E);  // 00695E68 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00695E6E add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00695E71 lea ecx, [esp+0x10]
    W32(c.esp + 0x1Cu, c.eax);  // 00695E75 mov [esp+0x1C], eax
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 00695E79 mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011D640, 0x00695E83);  // 00695E7E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00695E83 lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 00695E87 mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00695E94);  // 00695E8F call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00695E94 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00695E98 push ecx
    Push(c, c.esi);  // 00695E99 push esi
    CallAt(c, R32(0x922888u), 0x00695EA0);  // 00695E9A call [0x00922888]
    c.esp = c.esp + 0x8u;  // 00695EA0 add esp, 0x08
    Push(c, 0x83ABE8u);  // 00695EA3 push 0x83ABE8
    Push(c, c.ecx);  // 00695EA8 push ecx
    c.eax = c.esp;  // 00695EA9 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00695EAB mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00695EAF mov [eax], esi
    CallAt(c, 0x0011E750, 0x00695EB6);  // 00695EB1 call 0x0011E750
    Push(c, 0x40A00000u);  // 00695EB6 push 0x40A00000
    Push(c, 0x0u);  // 00695EBB push 0x00
    Push(c, c.esi);  // 00695EBD push esi
    CallAt(c, R32(0x922890u), 0x00695EC4);  // 00695EBE call [0x00922890]
    Push(c, c.esi);  // 00695EC4 push esi
    CallAt(c, R32(0x922570u), 0x00695ECB);  // 00695EC5 call [0x00922570]
    c.ecx = R32(c.esp + 0x50u);  // 00695ECB mov ecx, [esp+0x50]
    c.esp = c.esp + 0x18u;  // 00695ECF add esp, 0x18
    W32(c.fs_base, c.ecx);  // 00695ED2 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00695ED9 pop esi
    c.esp = c.esp + 0x40u;  // 00695EDA add esp, 0x40
    return Ret(c);  // 00695EDD ret
}

// BroLvl_omaheach_PlaySound_RandomFloatRange_lci_prop_turrets_f (00696FE9): calls the script interface's GScr_PlaySound ("lci_prop_turrets_f"), the script interface's GScr_PlaySound ("LCI_gun_3p"), the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("lci_prop_turrets_l"), the script interface's GScr_PlaySound ("LCI_gun_3p"), the script interface's Scr_RandomFloatRange, Scr_Wait, the script interface's GScr_PlaySound ("lci_prop_turrets_r"), the script interface's GScr_PlaySound ("LCI_gun_3p"), the script interface's Scr_RandomFloatRange, Scr_Wait
void BroLvl_omaheach_PlaySound_RandomFloatRange_lci_prop_turrets_f(X86Context& c) {
    c.esp = c.esp;  // 00696FE9 lea esp, [esp]
loc_00696FF0:
    Push(c, 0x815F9Cu);  // 00696FF0 push 0x815F9C
    c.ecx = c.esp + 0xCu;  // 00696FF5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00696FFE);  // 00696FF9 call 0x0011EB50
    Push(c, 0x0u);  // 00696FFE push 0x00
    Push(c, 0x0u);  // 00697000 push 0x00
    Push(c, 0x0u);  // 00697002 push 0x00
    c.eax = c.esp + 0x14u;  // 00697004 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00697008 push eax
    Push(c, c.esi);  // 00697009 push esi
    W32(c.esp + 0x3Cu, 0x0u);  // 0069700A mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221DCu), 0x00697018);  // 00697012 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00697018 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069701B lea ecx, [esp+0x08]
    W32(c.esp + 0x28u, c.edi);  // 0069701F mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00697028);  // 00697023 call 0x0011D640
    Push(c, 0x815F90u);  // 00697028 push 0x815F90
    c.ecx = c.esp + 0x10u;  // 0069702D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00697036);  // 00697031 call 0x0011EB50
    Push(c, 0x0u);  // 00697036 push 0x00
    Push(c, 0x0u);  // 00697038 push 0x00
    Push(c, 0x0u);  // 0069703A push 0x00
    c.ecx = c.esp + 0x18u;  // 0069703C lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00697040 push ecx
    Push(c, c.esi);  // 00697041 push esi
    W32(c.esp + 0x3Cu, 0x1u);  // 00697042 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x9221DCu), 0x00697050);  // 0069704A call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00697050 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00697053 lea ecx, [esp+0x0C]
    W32(c.esp + 0x28u, c.edi);  // 00697057 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00697060);  // 0069705B call 0x0011D640
    Push(c, 0x3E800000u);  // 00697060 push 0x3E800000
    Push(c, 0x3DCCCCCDu);  // 00697065 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00697070);  // 0069706A call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00697070 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 00697074 mov edx, [esp+0x38]
    Push(c, c.edx);  // 00697078 push edx
    CallAt(c, 0x0011E4F0, 0x0069707E);  // 00697079 call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0069707E add esp, 0x0C
    Push(c, 0x815F7Cu);  // 00697081 push 0x815F7C
    c.ecx = c.esp + 0x14u;  // 00697086 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069708F);  // 0069708A call 0x0011EB50
    Push(c, 0x0u);  // 0069708F push 0x00
    Push(c, 0x0u);  // 00697091 push 0x00
    Push(c, 0x0u);  // 00697093 push 0x00
    c.eax = c.esp + 0x1Cu;  // 00697095 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00697099 push eax
    Push(c, c.esi);  // 0069709A push esi
    W32(c.esp + 0x3Cu, 0x2u);  // 0069709B mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221DCu), 0x006970A9);  // 006970A3 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006970A9 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006970AC lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, c.edi);  // 006970B0 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006970B9);  // 006970B4 call 0x0011D640
    Push(c, 0x815F90u);  // 006970B9 push 0x815F90
    c.ecx = c.esp + 0x18u;  // 006970BE lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006970C7);  // 006970C2 call 0x0011EB50
    Push(c, 0x0u);  // 006970C7 push 0x00
    Push(c, 0x0u);  // 006970C9 push 0x00
    Push(c, 0x0u);  // 006970CB push 0x00
    c.ecx = c.esp + 0x20u;  // 006970CD lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006970D1 push ecx
    Push(c, c.esi);  // 006970D2 push esi
    W32(c.esp + 0x3Cu, 0x3u);  // 006970D3 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221DCu), 0x006970E1);  // 006970DB call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006970E1 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006970E4 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.edi);  // 006970E8 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x006970F1);  // 006970EC call 0x0011D640
    Push(c, 0x3E800000u);  // 006970F1 push 0x3E800000
    Push(c, 0x3DCCCCCDu);  // 006970F6 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00697101);  // 006970FB call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00697101 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 00697105 mov edx, [esp+0x38]
    Push(c, c.edx);  // 00697109 push edx
    CallAt(c, 0x0011E4F0, 0x0069710F);  // 0069710A call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 0069710F add esp, 0x0C
    Push(c, 0x815F68u);  // 00697112 push 0x815F68
    c.ecx = c.esp + 0x1Cu;  // 00697117 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00697120);  // 0069711B call 0x0011EB50
    Push(c, 0x0u);  // 00697120 push 0x00
    Push(c, 0x0u);  // 00697122 push 0x00
    Push(c, 0x0u);  // 00697124 push 0x00
    c.eax = c.esp + 0x24u;  // 00697126 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0069712A push eax
    Push(c, c.esi);  // 0069712B push esi
    W32(c.esp + 0x3Cu, 0x4u);  // 0069712C mov dword ptr [esp+0x3C], 0x04
    CallAt(c, R32(0x9221DCu), 0x0069713A);  // 00697134 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069713A add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0069713D lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, c.edi);  // 00697141 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x0069714A);  // 00697145 call 0x0011D640
    Push(c, 0x815F90u);  // 0069714A push 0x815F90
    c.ecx = c.esp + 0x20u;  // 0069714F lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00697158);  // 00697153 call 0x0011EB50
    Push(c, 0x0u);  // 00697158 push 0x00
    Push(c, 0x0u);  // 0069715A push 0x00
    Push(c, 0x0u);  // 0069715C push 0x00
    c.ecx = c.esp + 0x28u;  // 0069715E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00697162 push ecx
    Push(c, c.esi);  // 00697163 push esi
    W32(c.esp + 0x3Cu, 0x5u);  // 00697164 mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221DCu), 0x00697172);  // 0069716C call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00697172 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00697175 lea ecx, [esp+0x1C]
    W32(c.esp + 0x28u, c.edi);  // 00697179 mov [esp+0x28], edi
    CallAt(c, 0x0011D640, 0x00697182);  // 0069717D call 0x0011D640
    Push(c, 0x3E800000u);  // 00697182 push 0x3E800000
    Push(c, 0x3DCCCCCDu);  // 00697187 push 0x3DCCCCCD
    CallAt(c, R32(0x922238u), 0x00697192);  // 0069718C call [0x00922238]
    FstpF(c, c.esp + 0x38u);  // 00697192 fstp [esp+0x38]
    c.edx = R32(c.esp + 0x38u);  // 00697196 mov edx, [esp+0x38]
    Push(c, c.edx);  // 0069719A push edx
    CallAt(c, 0x0011E4F0, 0x006971A0);  // 0069719B call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006971A0 add esp, 0x0C
    goto loc_00696FF0;  // 006971A3 jmp 0x00696FF0
}

// BroLvl_omaha_beach_SmittyFix88 (00697D00): calls the script interface's Scr_EndOn, BroScr_PutGunInHand, the script interface's GScr_GetNode ("targetname", "node_smitty_fix"), the script interface's Actor_SetAllowedStances, the script interface's GScr_PlayLoopSound ("OMA_Fix_The_88"), Scr_WaitTillTimeout, the script interface's GScr_StopSound, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, Scr_WaitFrames; sets to 1 the byte +0x58 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_SmittyFix88(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00697D00 push 0xFFFFFFFF
    Push(c, 0x35BC7Cu);  // 00697D02 push 0x35BC7C
    c.eax = R32(c.fs_base);  // 00697D07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00697D0D push eax
    W32(c.fs_base, c.esp);  // 00697D0E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00697D15 sub esp, 0x38
    c.eax = R32(0x921F94u);  // 00697D18 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x968u);  // 00697D1D mov eax, [eax+0x968]
    Push(c, c.esi);  // 00697D23 push esi
    Push(c, c.edi);  // 00697D24 push edi
    Push(c, 0x124D7EA0u);  // 00697D25 push 0x124D7EA0
    Push(c, c.eax);  // 00697D2A push eax
    CallAt(c, R32(0x922188u), 0x00697D31);  // 00697D2B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00697D31 add esp, 0x08
    c.eax = 0x36B1A5u;  // 00697D34 mov eax, 0x36B1A5
    Push(c, c.eax);  // 00697D39 push eax
    Push(c, c.ecx);  // 00697D3A push ecx
    c.ecx = R32(0x921F94u);  // 00697D3B mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 00697D41 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 00697D47 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00697D49 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00697D4D mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x00697D54);  // 00697D4F call 0x001AD3F0
    c.esp = c.esp + 0x8u;  // 00697D54 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00697D57 push 0x82DDA8
    c.ecx = c.esp + 0x10u;  // 00697D5C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00697D65);  // 00697D60 call 0x0011EB50
    Push(c, 0x81609Cu);  // 00697D65 push 0x81609C
    c.ecx = c.esp + 0xCu;  // 00697D6A lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0x0u);  // 00697D6E mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011EB50, 0x00697D7B);  // 00697D76 call 0x0011EB50
    Push(c, 0x0u);  // 00697D7B push 0x00
    Push(c, 0x0u);  // 00697D7D push 0x00
    c.eax = c.esp + 0x14u;  // 00697D7F lea eax, [esp+0x14]
    Push(c, c.eax);  // 00697D83 push eax
    c.ecx = c.esp + 0x14u;  // 00697D84 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00697D88 push ecx
    W8(c.esp + 0x58u, uint8_t(0x1u));  // 00697D89 mov byte ptr [esp+0x58], 0x01
    CallAt(c, R32(0x9221CCu), 0x00697D94);  // 00697D8E call [0x009221CC]
    c.esi = c.eax;  // 00697D94 mov esi, eax
    c.esp = c.esp + 0x10u;  // 00697D96 add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) {  // 00697D9C jnz 0x00697DA0
        c.esi = 0u;  // 00697D9E xor esi, esi
    }
    c.ecx = c.esp + 0x8u;  // 00697DA0 lea ecx, [esp+0x08]
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 00697DA4 mov byte ptr [esp+0x48], 0x00
    CallAt(c, 0x0011D640, 0x00697DAE);  // 00697DA9 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 00697DAE lea ecx, [esp+0x0C]
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00697DB2 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00697DBF);  // 00697DBA call 0x0011D640
    c.edx = R32(0x921F94u);  // 00697DBF mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 00697DC5 mov eax, [edx+0x968]
    Push(c, 0xC1165808u);  // 00697DCB push 0xC1165808
    Push(c, 0xC1165808u);  // 00697DD0 push 0xC1165808
    Push(c, 0xC1165808u);  // 00697DD5 push 0xC1165808
    Push(c, c.eax);  // 00697DDA push eax
    CallAt(c, R32(0x922710u), 0x00697DE1);  // 00697DDB call [0x00922710]
    c.esp = c.esp + 0x10u;  // 00697DE1 add esp, 0x10
    Push(c, 0x81608Cu);  // 00697DE4 push 0x81608C
    c.ecx = c.esp + 0x10u;  // 00697DE9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00697DF2);  // 00697DED call 0x0011EB50
    c.eax = R32(0x921F94u);  // 00697DF2 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x9B0u);  // 00697DF7 mov eax, [eax+0x9B0]
    Push(c, 0x0u);  // 00697DFD push 0x00
    Push(c, 0x0u);  // 00697DFF push 0x00
    Push(c, 0xED36F6D2u);  // 00697E01 push 0xED36F6D2
    c.ecx = c.esp + 0x18u;  // 00697E06 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00697E0A push ecx
    Push(c, c.eax);  // 00697E0B push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 00697E0C mov dword ptr [esp+0x5C], 0x02
    CallAt(c, R32(0x9221E4u), 0x00697E1A);  // 00697E14 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 00697E1A add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 00697E1D lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 00697E21 mov edi, eax
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 00697E23 mov dword ptr [esp+0x48], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00697E30);  // 00697E2B call 0x0011D640
    c.edx = R32(0x921F94u);  // 00697E30 mov edx, [0x00921F94]
    c.eax = 0xED36F6D2u;  // 00697E36 mov eax, 0xED36F6D2
    Push(c, 0x3F800000u);  // 00697E3B push 0x3F800000
    Push(c, c.eax);  // 00697E40 push eax
    Push(c, c.ecx);  // 00697E41 push ecx
    c.ecx = R32(c.edx + 0x9B0u);  // 00697E42 mov ecx, [edx+0x9B0]
    c.eax = c.esp;  // 00697E48 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00697E4A mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00697E4E mov [eax], ecx
    CallAt(c, 0x0011E5E0, 0x00697E55);  // 00697E50 call 0x0011E5E0
    Push(c, c.edi);  // 00697E55 push edi
    CallAt(c, R32(0x9221ECu), 0x00697E5C);  // 00697E56 call [0x009221EC]
    c.esp = c.esp + 0x10u;  // 00697E5C add esp, 0x10
    c.edi = 0x54E3B2B6u;  // 00697E5F mov edi, 0x54E3B2B6
loc_00697E64:
    c.edx = c.esp + 0x28u;  // 00697E64 lea edx, [esp+0x28]
    Push(c, c.esi);  // 00697E68 push esi
    Push(c, c.edx);  // 00697E69 push edx
    CallAt(c, R32(0x922AC0u), 0x00697E70);  // 00697E6A call [0x00922AC0]
    c.ecx = R32(c.eax);  // 00697E70 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00697E72 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00697E76 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00697E79 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00697E7D mov eax, [eax+0x08]
    c.ecx = c.esp + 0x3Cu;  // 00697E80 lea ecx, [esp+0x3C]
    Push(c, c.esi);  // 00697E84 push esi
    Push(c, c.ecx);  // 00697E85 push ecx
    W32(c.esp + 0x28u, c.eax);  // 00697E86 mov [esp+0x28], eax
    CallAt(c, R32(0x922AB8u), 0x00697E90);  // 00697E8A call [0x00922AB8]
    c.edx = R32(c.eax);  // 00697E90 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00697E92 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00697E96 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00697E99 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00697E9D mov edx, [eax+0x08]
    c.ecx = R32(0x8CAB74u);  // 00697EA0 mov ecx, [0x008CAB74]
    c.eax = R32(0x921F94u);  // 00697EA6 mov eax, [0x00921F94]
    Push(c, c.ecx);  // 00697EAB push ecx
    W32(c.esp + 0x38u, c.edx);  // 00697EAC mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x968u);  // 00697EB0 mov eax, [eax+0x968]
    c.edx = c.esp + 0x24u;  // 00697EB6 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00697EBA push edx
    c.ecx = c.esp + 0x34u;  // 00697EBB lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00697EBF push ecx
    Push(c, 0x54E3B2B6u);  // 00697EC0 push 0x54E3B2B6
    Push(c, c.eax);  // 00697EC5 push eax
    CallAt(c, R32(0x9224C0u), 0x00697ECC);  // 00697EC6 call [0x009224C0]
    c.edx = R32(0x921F94u);  // 00697ECC mov edx, [0x00921F94]
    c.esp = c.esp + 0x24u;  // 00697ED2 add esp, 0x24
    Push(c, c.edi);  // 00697ED5 push edi
    Push(c, c.ecx);  // 00697ED6 push ecx
    c.ecx = R32(c.edx + 0x968u);  // 00697ED7 mov ecx, [edx+0x968]
    c.eax = c.esp;  // 00697EDD mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00697EDF mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00697EE3 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00697EEA);  // 00697EE5 call 0x0011E570
    Push(c, 0x0u);  // 00697EEA push 0x00
    CallAt(c, 0x0011E540, 0x00697EF1);  // 00697EEC call 0x0011E540
    c.esp = c.esp + 0xCu;  // 00697EF1 add esp, 0x0C
    goto loc_00697E64;  // 00697EF4 jmp 0x00697E64
}

// BroLvl_omaha_beach_GuySaved (0069B780): calls ScrWait_NotifyName ("goal"), the script interface's GScr_IsAlive, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's GScr_SetGoalPosFromNode, the script interface's Actor_SetAllowedStances, the script interface's ScrSentient_SetInt_30, ScrWait_NotifyName ("goal"), Scr_HashName ("guy_saved"), the script interface's Scr_QueueNotify, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_HashName ("objective_complete_10"), the script interface's Scr_QueueNotify, the script interface's ScrEnt_SetHealth, the script interface's ScrSentient_SetInt_30, ScrCall_SendGameMessageBoldCStr_LIBEATOR (notify hash 0xFFFFFFFF); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_GuySaved(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069B780 push 0xFFFFFFFF
    Push(c, 0x35C0AEu);  // 0069B782 push 0x35C0AE
    c.eax = R32(c.fs_base);  // 0069B787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069B78D push eax
    W32(c.fs_base, c.esp);  // 0069B78E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069B795 sub esp, 0x0C
    Push(c, c.esi);  // 0069B798 push esi
    c.esi = R32(c.esp + 0x20u);  // 0069B799 mov esi, [esp+0x20]
    Push(c, c.edi);  // 0069B79D push edi
    Push(c, 0x83AD18u);  // 0069B79E push 0x83AD18
    Push(c, c.ecx);  // 0069B7A3 push ecx
    c.eax = c.esp;  // 0069B7A4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069B7A6 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069B7AA mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069B7B1);  // 0069B7AC call 0x0011E750
    Push(c, c.esi);  // 0069B7B1 push esi
    CallAt(c, R32(0x922210u), 0x0069B7B8);  // 0069B7B2 call [0x00922210]
    c.esp = c.esp + 0xCu;  // 0069B7B8 add esp, 0x0C
    if (c.eax == 0) goto loc_0069B8F8;  // 0069B7BD jz 0x0069B8F8
    Push(c, 0x82DDA8u);  // 0069B7C3 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0069B7C8 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0069B7D1);  // 0069B7CC call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 0069B7D1 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0069B7D5 push eax
    c.ecx = c.esp + 0x2Cu;  // 0069B7D6 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0x0u);  // 0069B7DA mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x00119A80, 0x0069B7E7);  // 0069B7E2 call 0x00119A80
    Push(c, 0x0u);  // 0069B7E7 push 0x00
    Push(c, 0x0u);  // 0069B7E9 push 0x00
    c.ecx = c.esp + 0x2Cu;  // 0069B7EB lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 0069B7EF push ecx
    Push(c, c.eax);  // 0069B7F0 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 0069B7F1 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x0069B7FC);  // 0069B7F6 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069B7FC add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x8u, c.eax);  // 0069B802 mov [esp+0x08], eax
    if (ua == ub) {  // 0069B806 jnz 0x0069B810
        W32(c.esp + 0x8u, 0x0u);  // 0069B808 mov dword ptr [esp+0x08], 0x00
    }
    c.ecx = c.esp + 0xCu;  // 0069B810 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 0069B814 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x0069B81E);  // 0069B819 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0069B81E lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0069B822 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069B82F);  // 0069B82A call 0x0011D640
    c.edx = c.esp + 0x8u;  // 0069B82F lea edx, [esp+0x08]
    Push(c, c.edx);  // 0069B833 push edx
    Push(c, c.esi);  // 0069B834 push esi
    CallAt(c, R32(0x922688u), 0x0069B83B);  // 0069B835 call [0x00922688]
    Push(c, 0x738B1A5u);  // 0069B83B push 0x738B1A5
    Push(c, 0x738B1A5u);  // 0069B840 push 0x738B1A5
    Push(c, 0x738B1A5u);  // 0069B845 push 0x738B1A5
    Push(c, c.esi);  // 0069B84A push esi
    CallAt(c, R32(0x922710u), 0x0069B851);  // 0069B84B call [0x00922710]
    Push(c, 0x0u);  // 0069B851 push 0x00
    Push(c, c.esi);  // 0069B853 push esi
    CallAt(c, R32(0x922E0Cu), 0x0069B85A);  // 0069B854 call [0x00922E0C]
    c.esp = c.esp + 0x20u;  // 0069B85A add esp, 0x20
    Push(c, 0x83AD18u);  // 0069B85D push 0x83AD18
    Push(c, c.ecx);  // 0069B862 push ecx
    c.eax = c.esp;  // 0069B863 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0069B865 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 0069B869 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069B870);  // 0069B86B call 0x0011E750
    c.eax = R32(0x921F94u);  // 0069B870 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069B875 add esp, 0x08
    if (c.eax != 0) {  // 0069B87A jz 0x0069B881
        c.edi = c.eax + 0x4u;  // 0069B87C lea edi, [eax+0x04]
        goto loc_0069B883;  // 0069B87F jmp 0x0069B883
    }
    c.edi = 0u;  // 0069B881 xor edi, edi
loc_0069B883:
    c.eax = c.esp + 0x24u;  // 0069B883 lea eax, [esp+0x24]
    Push(c, 0x8165E8u);  // 0069B887 push 0x8165E8
    Push(c, c.eax);  // 0069B88C push eax
    CallAt(c, 0x0011D890, 0x0069B892);  // 0069B88D call 0x0011D890
    c.ecx = R32(c.eax);  // 0069B892 mov ecx, [eax]
    c.edx = R32(c.edi);  // 0069B894 mov edx, [edi]
    Push(c, c.ecx);  // 0069B896 push ecx
    Push(c, c.edx);  // 0069B897 push edx
    CallAt(c, R32(0x9221A4u), 0x0069B89E);  // 0069B898 call [0x009221A4]
    Push(c, 0x8165D8u);  // 0069B89E push 0x8165D8
    CallAt(c, 0x005B45B0, 0x0069B8A8);  // 0069B8A3 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 0069B8A8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 0069B8AD add esp, 0x14
    if (c.eax != 0) {  // 0069B8B2 jz 0x0069B8B9
        c.edi = c.eax + 0x4u;  // 0069B8B4 lea edi, [eax+0x04]
        goto loc_0069B8BB;  // 0069B8B7 jmp 0x0069B8BB
    }
    c.edi = 0u;  // 0069B8B9 xor edi, edi
loc_0069B8BB:
    c.eax = c.esp + 0x10u;  // 0069B8BB lea eax, [esp+0x10]
    Push(c, 0x8165C0u);  // 0069B8BF push 0x8165C0
    Push(c, c.eax);  // 0069B8C4 push eax
    CallAt(c, 0x0011D890, 0x0069B8CA);  // 0069B8C5 call 0x0011D890
    c.ecx = R32(c.eax);  // 0069B8CA mov ecx, [eax]
    c.edx = R32(c.edi);  // 0069B8CC mov edx, [edi]
    Push(c, c.ecx);  // 0069B8CE push ecx
    Push(c, c.edx);  // 0069B8CF push edx
    CallAt(c, R32(0x9221A4u), 0x0069B8D6);  // 0069B8D0 call [0x009221A4]
    Push(c, 0x96u);  // 0069B8D6 push 0x96
    Push(c, c.esi);  // 0069B8DB push esi
    CallAt(c, R32(0x922B94u), 0x0069B8E2);  // 0069B8DC call [0x00922B94]
    Push(c, 0x1u);  // 0069B8E2 push 0x01
    Push(c, c.esi);  // 0069B8E4 push esi
    CallAt(c, R32(0x922E0Cu), 0x0069B8EB);  // 0069B8E5 call [0x00922E0C]
    Push(c, 0x8165ACu);  // 0069B8EB push 0x8165AC
    CallAt(c, 0x005B45B0, 0x0069B8F5);  // 0069B8F0 call 0x005B45B0
    c.esp = c.esp + 0x24u;  // 0069B8F5 add esp, 0x24
loc_0069B8F8:
    c.ecx = R32(c.esp + 0x14u);  // 0069B8F8 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 0069B8FC pop edi
    W32(c.fs_base, c.ecx);  // 0069B8FD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069B904 pop esi
    c.esp = c.esp + 0x18u;  // 0069B905 add esp, 0x18
    return Ret(c);  // 0069B908 ret
}

// BroLvl_omaha_beach_ChurchGunUseTank (0069BA80): calls the script interface's GScr_GetEntArray ("use_tank"), ScrWait_NotifyName ("trigger"), the script interface's GScr_GetEntArray ("church_gun"), the script interface's GScr_PlaySound ("artillery_generic"), Scr_Wait, the script interface's GScr_PlaySound ("artillery_generic"), ScrCall_SendGameMessageBoldCStr_LIBEATOR, the script interface's GScr_Delete, Scr_HashName ("objective_complete_11"), the script interface's Scr_QueueNotify, BroScr_TriggerOff (notify hashes 0xFFFFFFFF, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_omaha_beach_ChurchGunUseTank(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069BA80 push 0xFFFFFFFF
    Push(c, 0x35C0FAu);  // 0069BA82 push 0x35C0FA
    c.eax = R32(c.fs_base);  // 0069BA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069BA8D push eax
    W32(c.fs_base, c.esp);  // 0069BA8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069BA95 sub esp, 0x08
    Push(c, c.ebx);  // 0069BA98 push ebx
    Push(c, c.esi);  // 0069BA99 push esi
    Push(c, c.edi);  // 0069BA9A push edi
    Push(c, 0x816618u);  // 0069BA9B push 0x816618
    c.ecx = c.esp + 0x10u;  // 0069BAA0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BAA9);  // 0069BAA4 call 0x0011EB50
    Push(c, 0x0u);  // 0069BAA9 push 0x00
    Push(c, 0x0u);  // 0069BAAB push 0x00
    Push(c, 0x0u);  // 0069BAAD push 0x00
    c.eax = c.esp + 0x18u;  // 0069BAAF lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069BAB3 push 0xD786B4C
    Push(c, c.eax);  // 0069BAB8 push eax
    W32(c.esp + 0x30u, 0x0u);  // 0069BAB9 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069BAC7);  // 0069BAC1 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 0069BAC7 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069BACA add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069BACD lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0069BAD1 mov edi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 0069BAD3 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0069BADC);  // 0069BAD7 call 0x0011D640
    Push(c, 0x83AA58u);  // 0069BADC push 0x83AA58
    Push(c, c.ecx);  // 0069BAE1 push ecx
    c.eax = c.esp;  // 0069BAE2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069BAE4 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 0069BAE8 mov [eax], edi
    CallAt(c, 0x0011E750, 0x0069BAEF);  // 0069BAEA call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069BAEF add esp, 0x08
    Push(c, 0x816660u);  // 0069BAF2 push 0x816660
    c.ecx = c.esp + 0x10u;  // 0069BAF7 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BB00);  // 0069BAFB call 0x0011EB50
    Push(c, 0x0u);  // 0069BB00 push 0x00
    Push(c, 0x0u);  // 0069BB02 push 0x00
    Push(c, 0x0u);  // 0069BB04 push 0x00
    c.ecx = c.esp + 0x18u;  // 0069BB06 lea ecx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069BB0A push 0xD786B4C
    Push(c, c.ecx);  // 0069BB0F push ecx
    W32(c.esp + 0x30u, 0x1u);  // 0069BB10 mov dword ptr [esp+0x30], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069BB1E);  // 0069BB18 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069BB1E add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069BB21 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 0069BB25 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 0069BB27 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0069BB30);  // 0069BB2B call 0x0011D640
    Push(c, 0x7F50F0u);  // 0069BB30 push 0x7F50F0
    c.ecx = c.esp + 0x10u;  // 0069BB35 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BB3E);  // 0069BB39 call 0x0011EB50
    Push(c, 0x0u);  // 0069BB3E push 0x00
    Push(c, 0x0u);  // 0069BB40 push 0x00
    Push(c, 0x0u);  // 0069BB42 push 0x00
    c.edx = c.esp + 0x18u;  // 0069BB44 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0069BB48 push edx
    Push(c, c.esi);  // 0069BB49 push esi
    W32(c.esp + 0x30u, 0x2u);  // 0069BB4A mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221DCu), 0x0069BB58);  // 0069BB52 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069BB58 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069BB5B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0069BB5F mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0069BB68);  // 0069BB63 call 0x0011D640
    Push(c, 0x3F800000u);  // 0069BB68 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069BB72);  // 0069BB6D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0069BB72 add esp, 0x04
    Push(c, 0x7F50F0u);  // 0069BB75 push 0x7F50F0
    c.ecx = c.esp + 0x10u;  // 0069BB7A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069BB83);  // 0069BB7E call 0x0011EB50
    Push(c, 0x0u);  // 0069BB83 push 0x00
    Push(c, 0x0u);  // 0069BB85 push 0x00
    Push(c, 0x0u);  // 0069BB87 push 0x00
    c.eax = c.esp + 0x18u;  // 0069BB89 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0069BB8D push eax
    Push(c, c.esi);  // 0069BB8E push esi
    W32(c.esp + 0x30u, 0x3u);  // 0069BB8F mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221DCu), 0x0069BB9D);  // 0069BB97 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069BB9D add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069BBA0 lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, c.ebx);  // 0069BBA4 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x0069BBAD);  // 0069BBA8 call 0x0011D640
    Push(c, 0x81664Cu);  // 0069BBAD push 0x81664C
    CallAt(c, 0x005B45B0, 0x0069BBB7);  // 0069BBB2 call 0x005B45B0
    Push(c, c.esi);  // 0069BBB7 push esi
    CallAt(c, R32(0x922540u), 0x0069BBBE);  // 0069BBB8 call [0x00922540]
    c.eax = R32(0x921F94u);  // 0069BBBE mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 0069BBC3 add esp, 0x08
    if (c.eax != 0) {  // 0069BBC8 jz 0x0069BBCF
        c.esi = c.eax + 0x4u;  // 0069BBCA lea esi, [eax+0x04]
        goto loc_0069BBD1;  // 0069BBCD jmp 0x0069BBD1
    }
    c.esi = 0u;  // 0069BBCF xor esi, esi
loc_0069BBD1:
    c.ecx = c.esp + 0x10u;  // 0069BBD1 lea ecx, [esp+0x10]
    Push(c, 0x816634u);  // 0069BBD5 push 0x816634
    Push(c, c.ecx);  // 0069BBDA push ecx
    CallAt(c, 0x0011D890, 0x0069BBE0);  // 0069BBDB call 0x0011D890
    c.edx = R32(c.eax);  // 0069BBE0 mov edx, [eax]
    c.eax = R32(c.esi);  // 0069BBE2 mov eax, [esi]
    Push(c, c.edx);  // 0069BBE4 push edx
    Push(c, c.eax);  // 0069BBE5 push eax
    CallAt(c, R32(0x9221A4u), 0x0069BBEC);  // 0069BBE6 call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 0069BBEC add esp, 0x0C
    c.eax = c.esp;  // 0069BBEF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069BBF1 mov [esp+0x10], esp
    W32(c.eax, c.edi);  // 0069BBF5 mov [eax], edi
    CallAt(c, 0x0019B830, 0x0069BBFC);  // 0069BBF7 call 0x0019B830
    c.ecx = R32(c.esp + 0x18u);  // 0069BBFC mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0069BC00 add esp, 0x04
    c.edi = Pop(c);  // 0069BC03 pop edi
    c.esi = Pop(c);  // 0069BC04 pop esi
    W32(c.fs_base, c.ecx);  // 0069BC05 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069BC0C pop ebx
    c.esp = c.esp + 0x14u;  // 0069BC0D add esp, 0x14
    return Ret(c);  // 0069BC10 ret
}

// BroLvl_omaha_beach_Event12ChurchGun (0069BC20): calls the script interface's GScr_GetEntArray ("start_church_gun"), ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_GELA, Scr_EndOnString ("objective_complete_11"), the script interface's GScr_GetEntArray ("blow_church_gun"), ScrWait_NotifyName ("trigger"), the script interface's GScr_GetEntArray ("church_gun"), the script interface's GScr_PlaySound ("artillery_generic"), Scr_Wait, the script interface's GScr_Delete, ScrCall_SendGameMessageBoldCStr_LIBEATOR, Scr_HashName ("objective_complete_11"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x3F800000); in an SEH frame, its script strings released
void BroLvl_omaha_beach_Event12ChurchGun(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069BC20 push 0xFFFFFFFF
    Push(c, 0x35C124u);  // 0069BC22 push 0x35C124
    c.eax = R32(c.fs_base);  // 0069BC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069BC2D push eax
    W32(c.fs_base, c.esp);  // 0069BC2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0069BC35 sub esp, 0x08
    Push(c, c.esi);  // 0069BC38 push esi
    Push(c, c.edi);  // 0069BC39 push edi
    Push(c, 0x8166C0u);  // 0069BC3A push 0x8166C0
    c.ecx = c.esp + 0xCu;  // 0069BC3F lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069BC48);  // 0069BC43 call 0x0011EB50
    Push(c, 0x0u);  // 0069BC48 push 0x00
    Push(c, 0x0u);  // 0069BC4A push 0x00
    Push(c, 0x0u);  // 0069BC4C push 0x00
    c.eax = c.esp + 0x14u;  // 0069BC4E lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069BC52 push 0xD786B4C
    Push(c, c.eax);  // 0069BC57 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0069BC58 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069BC66);  // 0069BC60 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069BC66 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069BC69 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069BC6C lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069BC70 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0069BC72 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069BC7B);  // 0069BC76 call 0x0011D640
    Push(c, 0x83AA58u);  // 0069BC7B push 0x83AA58
    Push(c, c.ecx);  // 0069BC80 push ecx
    c.eax = c.esp;  // 0069BC81 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069BC83 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0069BC87 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069BC8E);  // 0069BC89 call 0x0011E750
    Push(c, 0x816698u);  // 0069BC8E push 0x816698
    CallAt(c, 0x006025B0, 0x0069BC98);  // 0069BC93 call 0x006025B0
    c.eax = R32(0x921F94u);  // 0069BC98 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 0069BC9D add esp, 0x0C
    if (c.eax != 0) {  // 0069BCA2 jz 0x0069BCA9
        c.ecx = c.eax + 0x4u;  // 0069BCA4 lea ecx, [eax+0x04]
        goto loc_0069BCAB;  // 0069BCA7 jmp 0x0069BCAB
    }
    c.ecx = 0u;  // 0069BCA9 xor ecx, ecx
loc_0069BCAB:
    Push(c, 0x816634u);  // 0069BCAB push 0x816634
    Push(c, c.ecx);  // 0069BCB0 push ecx
    c.ecx = R32(c.ecx);  // 0069BCB1 mov ecx, [ecx]
    c.eax = c.esp;  // 0069BCB3 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069BCB5 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0069BCB9 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x0069BCC0);  // 0069BCBB call 0x0011D930
    c.esp = c.esp + 0x8u;  // 0069BCC0 add esp, 0x08
    Push(c, 0x816688u);  // 0069BCC3 push 0x816688
    c.ecx = c.esp + 0xCu;  // 0069BCC8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069BCD1);  // 0069BCCC call 0x0011EB50
    Push(c, 0x0u);  // 0069BCD1 push 0x00
    Push(c, 0x0u);  // 0069BCD3 push 0x00
    Push(c, 0x0u);  // 0069BCD5 push 0x00
    c.edx = c.esp + 0x14u;  // 0069BCD7 lea edx, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069BCDB push 0xD786B4C
    Push(c, c.edx);  // 0069BCE0 push edx
    W32(c.esp + 0x2Cu, 0x1u);  // 0069BCE1 mov dword ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221C4u), 0x0069BCEF);  // 0069BCE9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069BCEF add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069BCF2 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069BCF6 mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0069BCF8 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069BD01);  // 0069BCFC call 0x0011D640
    Push(c, 0x83AA58u);  // 0069BD01 push 0x83AA58
    Push(c, c.ecx);  // 0069BD06 push ecx
    c.eax = c.esp;  // 0069BD07 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0069BD09 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 0069BD0D mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069BD14);  // 0069BD0F call 0x0011E750
    c.esp = c.esp + 0x8u;  // 0069BD14 add esp, 0x08
    Push(c, 0x816660u);  // 0069BD17 push 0x816660
    c.ecx = c.esp + 0xCu;  // 0069BD1C lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069BD25);  // 0069BD20 call 0x0011EB50
    Push(c, 0x0u);  // 0069BD25 push 0x00
    Push(c, 0x0u);  // 0069BD27 push 0x00
    Push(c, 0x0u);  // 0069BD29 push 0x00
    c.eax = c.esp + 0x14u;  // 0069BD2B lea eax, [esp+0x14]
    Push(c, 0xD786B4Cu);  // 0069BD2F push 0xD786B4C
    Push(c, c.eax);  // 0069BD34 push eax
    W32(c.esp + 0x2Cu, 0x2u);  // 0069BD35 mov dword ptr [esp+0x2C], 0x02
    CallAt(c, R32(0x9221C4u), 0x0069BD43);  // 0069BD3D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069BD43 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069BD46 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 0069BD4A mov esi, eax
    W32(c.esp + 0x18u, c.edi);  // 0069BD4C mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069BD55);  // 0069BD50 call 0x0011D640
    Push(c, 0x7F50F0u);  // 0069BD55 push 0x7F50F0
    c.ecx = c.esp + 0xCu;  // 0069BD5A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069BD63);  // 0069BD5E call 0x0011EB50
    Push(c, 0x0u);  // 0069BD63 push 0x00
    Push(c, 0x0u);  // 0069BD65 push 0x00
    Push(c, 0x0u);  // 0069BD67 push 0x00
    c.ecx = c.esp + 0x14u;  // 0069BD69 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0069BD6D push ecx
    Push(c, c.esi);  // 0069BD6E push esi
    W32(c.esp + 0x2Cu, 0x3u);  // 0069BD6F mov dword ptr [esp+0x2C], 0x03
    CallAt(c, R32(0x9221DCu), 0x0069BD7D);  // 0069BD77 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069BD7D add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 0069BD80 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.edi);  // 0069BD84 mov [esp+0x18], edi
    CallAt(c, 0x0011D640, 0x0069BD8D);  // 0069BD88 call 0x0011D640
    Push(c, 0x3F800000u);  // 0069BD8D push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069BD97);  // 0069BD92 call 0x0011E4F0
    Push(c, c.esi);  // 0069BD97 push esi
    CallAt(c, R32(0x922540u), 0x0069BD9E);  // 0069BD98 call [0x00922540]
    Push(c, 0x81666Cu);  // 0069BD9E push 0x81666C
    CallAt(c, 0x005B45B0, 0x0069BDA8);  // 0069BDA3 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 0069BDA8 mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 0069BDAD add esp, 0x0C
    if (c.eax != 0) {  // 0069BDB2 jz 0x0069BDB9
        c.esi = c.eax + 0x4u;  // 0069BDB4 lea esi, [eax+0x04]
        goto loc_0069BDBB;  // 0069BDB7 jmp 0x0069BDBB
    }
    c.esi = 0u;  // 0069BDB9 xor esi, esi
loc_0069BDBB:
    c.edx = c.esp + 0xCu;  // 0069BDBB lea edx, [esp+0x0C]
    Push(c, 0x816634u);  // 0069BDBF push 0x816634
    Push(c, c.edx);  // 0069BDC4 push edx
    CallAt(c, 0x0011D890, 0x0069BDCA);  // 0069BDC5 call 0x0011D890
    c.eax = R32(c.eax);  // 0069BDCA mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069BDCC mov ecx, [esi]
    Push(c, c.eax);  // 0069BDCE push eax
    Push(c, c.ecx);  // 0069BDCF push ecx
    CallAt(c, R32(0x9221A4u), 0x0069BDD6);  // 0069BDD0 call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 0069BDD6 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 0069BDDA add esp, 0x10
    c.edi = Pop(c);  // 0069BDDD pop edi
    W32(c.fs_base, c.ecx);  // 0069BDDE mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0069BDE5 pop esi
    c.esp = c.esp + 0x14u;  // 0069BDE6 add esp, 0x14
    return Ret(c);  // 0069BDE9 ret
}

// BroLvl_omaha_beach_AboveBarricadeEnemies (006A0D60): calls the script interface's GScr_GetEntArray ("above_barricade"), the script interface's GScr_GetAI ("axis"), DynArray_Resize, the script interface's GScr_IsAlive, DynArray_Resize, the script interface's GScr_IsTouching, Scr_Wait, the script interface's Scr_SendGameMessageBold ("Enemies alive"), the script interface's Scr_SendGameMessageBold, Scr_Free; sets to 1 the byte +0x30 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaha_beach_AboveBarricadeEnemies(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A0D60 push 0xFFFFFFFF
    Push(c, 0x35C734u);  // 006A0D62 push 0x35C734
    c.eax = R32(c.fs_base);  // 006A0D67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A0D6D push eax
    W32(c.fs_base, c.esp);  // 006A0D6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 006A0D75 sub esp, 0x18
    Push(c, c.ebx);  // 006A0D78 push ebx
    Push(c, c.ebp);  // 006A0D79 push ebp
    Push(c, c.esi);  // 006A0D7A push esi
    Push(c, c.edi);  // 006A0D7B push edi
    Push(c, 0x816F00u);  // 006A0D7C push 0x816F00
    c.ecx = c.esp + 0x14u;  // 006A0D81 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A0D8A);  // 006A0D85 call 0x0011EB50
    c.ebx = 0u;  // 006A0D8A xor ebx, ebx
    Push(c, c.ebx);  // 006A0D8C push ebx
    Push(c, c.ebx);  // 006A0D8D push ebx
    Push(c, c.ebx);  // 006A0D8E push ebx
    c.eax = c.esp + 0x1Cu;  // 006A0D8F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006A0D93 push 0xD786B4C
    Push(c, c.eax);  // 006A0D98 push eax
    W32(c.esp + 0x44u, c.ebx);  // 006A0D99 mov [esp+0x44], ebx
    CallAt(c, R32(0x9221C4u), 0x006A0DA3);  // 006A0D9D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A0DA3 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006A0DA6 lea ecx, [esp+0x10]
    W32(c.esp + 0x18u, c.eax);  // 006A0DAA mov [esp+0x18], eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 006A0DAE mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A0DBB);  // 006A0DB6 call 0x0011D640
    W32(c.esp + 0x1Cu, c.ebx);  // 006A0DBB mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006A0DBF mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006A0DC3 mov [esp+0x24], ebx
    Push(c, 0x83208Cu);  // 006A0DC7 push 0x83208C
    c.ecx = c.esp + 0x18u;  // 006A0DCC lea ecx, [esp+0x18]
    W32(c.esp + 0x34u, 0x1u);  // 006A0DD0 mov dword ptr [esp+0x34], 0x01
    CallAt(c, 0x0011EB50, 0x006A0DDD);  // 006A0DD8 call 0x0011EB50
    c.ecx = c.esp + 0x14u;  // 006A0DDD lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A0DE1 push ecx
    c.edx = c.esp + 0x20u;  // 006A0DE2 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A0DE6 push edx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006A0DE7 mov byte ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9223D0u), 0x006A0DF2);  // 006A0DEC call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 006A0DF2 add esp, 0x08
loc_006A0DF5:
    c.ecx = c.esp + 0x14u;  // 006A0DF5 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006A0DF9 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D640, 0x006A0E03);  // 006A0DFE call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 006A0E03 mov ecx, [esp+0x24]
    c.eax = 0u;  // 006A0E07 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006A0E0B setnle al
    W32(c.esp + 0x10u, c.ebx);  // 006A0E0E mov [esp+0x10], ebx
    if (c.eax == c.ebx) goto loc_006A0F06;  // 006A0E14 jz 0x006A0F06
    c.edi = 0u;  // 006A0E1A xor edi, edi
    c.esi = 0x1u;  // 006A0E1C mov esi, 0x01
loc_006A0E21:
    c.ebp = c.esi - 0x1u;  // 006A0E21 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006A0E26 jnb 0x006A0E30
        c.eax = R32(c.esp + 0x1Cu);  // 006A0E28 mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006A0E2C add eax, edi
        goto loc_006A0E45;  // 006A0E2E jmp 0x006A0E45
    }
    c.ecx = c.esi + 0x3u;  // 006A0E30 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A0E33 push ecx
    Push(c, c.esi);  // 006A0E34 push esi
    c.ecx = c.esp + 0x24u;  // 006A0E35 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A0E3E);  // 006A0E39 call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006A0E3E mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006A0E42 lea eax, [edi+edx*1]
loc_006A0E45:
    c.eax = R32(c.eax);  // 006A0E45 mov eax, [eax]
    Push(c, c.eax);  // 006A0E47 push eax
    CallAt(c, R32(0x922210u), 0x006A0E4E);  // 006A0E48 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A0E4E add esp, 0x04
    if (c.eax == 0) goto loc_006A0E91;  // 006A0E53 jz 0x006A0E91
    if (c.ebp < R32(c.esp + 0x24u)) {  // 006A0E59 jnb 0x006A0E63
        c.eax = R32(c.esp + 0x1Cu);  // 006A0E5B mov eax, [esp+0x1C]
        c.eax = c.eax + c.edi;  // 006A0E5F add eax, edi
        goto loc_006A0E78;  // 006A0E61 jmp 0x006A0E78
    }
    c.ecx = c.esi + 0x3u;  // 006A0E63 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006A0E66 push ecx
    Push(c, c.esi);  // 006A0E67 push esi
    c.ecx = c.esp + 0x24u;  // 006A0E68 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x006A0E71);  // 006A0E6C call 0x00015A90
    c.edx = R32(c.esp + 0x1Cu);  // 006A0E71 mov edx, [esp+0x1C]
    c.eax = c.edi + c.edx * 1;  // 006A0E75 lea eax, [edi+edx*1]
loc_006A0E78:
    c.ecx = R32(c.esp + 0x18u);  // 006A0E78 mov ecx, [esp+0x18]
    c.eax = R32(c.eax);  // 006A0E7C mov eax, [eax]
    Push(c, c.ecx);  // 006A0E7E push ecx
    Push(c, c.eax);  // 006A0E7F push eax
    CallAt(c, R32(0x922530u), 0x006A0E86);  // 006A0E80 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 006A0E86 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006A0E91;  // 006A0E8B jz 0x006A0E91
    W32(c.esp + 0x10u, R32(c.esp + 0x10u) + 1u);  // 006A0E8D inc [esp+0x10]
loc_006A0E91:
    c.ecx = R32(c.esp + 0x24u);  // 006A0E91 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 006A0E95 inc esi
    c.eax = 0u;  // 006A0E96 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006A0E98 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A0E9B lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006A0EA0 setl al
    if (c.eax != c.ebx) goto loc_006A0E21;  // 006A0EA5 jnz 0x006A0E21
    if (R32(c.esp + 0x10u) == c.ebx) goto loc_006A0F06;  // 006A0EAF jz 0x006A0F06
    Push(c, 0x3F800000u);  // 006A0EB1 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006A0EBB);  // 006A0EB6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006A0EBB add esp, 0x04
    Push(c, c.ebx);  // 006A0EBE push ebx
    c.ecx = c.esp + 0x18u;  // 006A0EBF lea ecx, [esp+0x18]
    CallAt(c, 0x0011D5D0, 0x006A0EC8);  // 006A0EC3 call 0x0011D5D0
    Push(c, 0x816EF0u);  // 006A0EC8 push 0x816EF0
    c.ecx = c.esp + 0x18u;  // 006A0ECD lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 006A0ED1 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x0011DD20, 0x006A0EDB);  // 006A0ED6 call 0x0011DD20
    c.eax = R32(c.esp + 0x14u);  // 006A0EDB mov eax, [esp+0x14]
    if (c.eax != c.ebx) {  // 006A0EE1 jz 0x006A0EF5
        c.eax = c.eax + 0x6u;  // 006A0EE3 add eax, 0x06
        Push(c, c.eax);  // 006A0EE6 push eax
        CallAt(c, R32(0x92214Cu), 0x006A0EED);  // 006A0EE7 call [0x0092214C]
        c.esp = c.esp + 0x4u;  // 006A0EED add esp, 0x04
        goto loc_006A0DF5;  // 006A0EF0 jmp 0x006A0DF5
    }
    c.eax = 0u;  // 006A0EF5 xor eax, eax
    Push(c, c.eax);  // 006A0EF7 push eax
    CallAt(c, R32(0x92214Cu), 0x006A0EFE);  // 006A0EF8 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006A0EFE add esp, 0x04
    goto loc_006A0DF5;  // 006A0F01 jmp 0x006A0DF5
loc_006A0F06:
    c.eax = R32(c.esp + 0x1Cu);  // 006A0F06 mov eax, [esp+0x1C]
    c.edi = Pop(c);  // 006A0F0A pop edi
    c.esi = Pop(c);  // 006A0F0B pop esi
    c.ebp = Pop(c);  // 006A0F0C pop ebp
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006A0F0F mov dword ptr [esp+0x24], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006A0F17 pop ebx
    if (ua != ub) {  // 006A0F18 jz 0x006A0F23
        Push(c, c.eax);  // 006A0F1A push eax
        CallAt(c, 0x002F5E10, 0x006A0F20);  // 006A0F1B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A0F20 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006A0F23 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006A0F27 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x24u;  // 006A0F2E add esp, 0x24
    return Ret(c);  // 006A0F31 ret
}

// BroLvl_omaheach_EndOnString_ForceSpawn_guy_saved (006A4230): calls Scr_EndOnString ("guy_saved"), the script interface's GScr_ForceSpawn, the script interface's ScrSentient_SetInt_30, the script interface's ScrSentient_SetFloat_18, the script interface's ScrActor_SetInt_7e8, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrEnt_SetHealth, ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("death"), ScrCall_SendGameMessageBoldCStr_KASSPASS, Scr_HashName ("tank_crew_dead"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x40800000, 0x459C4000); sets to 1 the byte +0x2C of an object it holds (the level object for a notify); threads of BroLvl_omaha_beach_GuySaved; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_ForceSpawn_guy_saved(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006A4230 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A4236 push 0xFFFFFFFF
    Push(c, 0x35CA82u);  // 006A4238 push 0x35CA82
    Push(c, c.eax);  // 006A423D push eax
    c.eax = R32(0x921F94u);  // 006A423E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A4243 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006A424A sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 006A424F push esi
    Push(c, c.edi);  // 006A4250 push edi
    if (ua != 0) {  // 006A4251 jz 0x006A4258
        c.ecx = c.eax + 0x4u;  // 006A4253 lea ecx, [eax+0x04]
        goto loc_006A425A;  // 006A4256 jmp 0x006A425A
    }
    c.ecx = 0u;  // 006A4258 xor ecx, ecx
loc_006A425A:
    Push(c, 0x8165E8u);  // 006A425A push 0x8165E8
    Push(c, c.ecx);  // 006A425F push ecx
    c.ecx = R32(c.ecx);  // 006A4260 mov ecx, [ecx]
    c.eax = c.esp;  // 006A4262 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A4264 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006A4268 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006A426F);  // 006A426A call 0x0011D930
    c.edx = R32(c.esp + 0x30u);  // 006A426F mov edx, [esp+0x30]
    Push(c, 0x0u);  // 006A4273 push 0x00
    Push(c, c.edx);  // 006A4275 push edx
    CallAt(c, R32(0x922520u), 0x006A427C);  // 006A4276 call [0x00922520]
    c.esi = c.eax;  // 006A427C mov esi, eax
    Push(c, 0x1u);  // 006A427E push 0x01
    Push(c, c.esi);  // 006A4280 push esi
    CallAt(c, R32(0x922E0Cu), 0x006A4287);  // 006A4281 call [0x00922E0C]
    Push(c, 0x40800000u);  // 006A4287 push 0x40800000
    Push(c, c.esi);  // 006A428C push esi
    CallAt(c, R32(0x922DF4u), 0x006A4293);  // 006A428D call [0x00922DF4]
    Push(c, 0x1u);  // 006A4293 push 0x01
    Push(c, c.esi);  // 006A4295 push esi
    CallAt(c, R32(0x922D14u), 0x006A429C);  // 006A4296 call [0x00922D14]
    Push(c, 0x0u);  // 006A429C push 0x00
    Push(c, c.esi);  // 006A429E push esi
    CallAt(c, R32(0x922D24u), 0x006A42A5);  // 006A429F call [0x00922D24]
    Push(c, 0x459C4000u);  // 006A42A5 push 0x459C4000
    Push(c, c.esi);  // 006A42AA push esi
    CallAt(c, R32(0x922D0Cu), 0x006A42B1);  // 006A42AB call [0x00922D0C]
    Push(c, 0xFAu);  // 006A42B1 push 0xFA
    Push(c, c.esi);  // 006A42B6 push esi
    CallAt(c, R32(0x922B94u), 0x006A42BD);  // 006A42B7 call [0x00922B94]
    c.esp = c.esp + 0x40u;  // 006A42BD add esp, 0x40
    Push(c, 0x82DDA8u);  // 006A42C0 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 006A42C5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006A42CE);  // 006A42C9 call 0x0011EB50
    c.eax = c.esp + 0xCu;  // 006A42CE lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006A42D2 push eax
    c.ecx = c.esp + 0x2Cu;  // 006A42D3 lea ecx, [esp+0x2C]
    W32(c.esp + 0x20u, 0x0u);  // 006A42D7 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x00119E50, 0x006A42E4);  // 006A42DF call 0x00119E50
    Push(c, 0x0u);  // 006A42E4 push 0x00
    Push(c, 0x0u);  // 006A42E6 push 0x00
    c.ecx = c.esp + 0x10u;  // 006A42E8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006A42EC push ecx
    Push(c, c.eax);  // 006A42ED push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006A42EE mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x006A42F9);  // 006A42F3 call [0x009221CC]
    c.edi = c.eax;  // 006A42F9 mov edi, eax
    c.esp = c.esp + 0x10u;  // 006A42FB add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 006A4301 jnz 0x006A4305
        c.edi = 0u;  // 006A4303 xor edi, edi
    }
    Push(c, 0x10u);  // 006A4305 push 0x10
    CallAt(c, R32(0x922928u), 0x006A430D);  // 006A4307 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A430D add esp, 0x04
    if (c.eax != 0) {  // 006A4312 jz 0x006A4329
        W32(c.eax, 0x7F4AACu);  // 006A4314 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x69B780u);  // 006A431A mov dword ptr [eax+0x04], 0x69B780
        W32(c.eax + 0x8u, c.esi);  // 006A4321 mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.edi);  // 006A4324 mov [eax+0x0C], edi
        goto loc_006A432B;  // 006A4327 jmp 0x006A432B
    }
    c.eax = 0u;  // 006A4329 xor eax, eax
loc_006A432B:
    Push(c, 0x0u);  // 006A432B push 0x00
    Push(c, c.eax);  // 006A432D push eax
    Push(c, c.esi);  // 006A432E push esi
    Push(c, 0x0u);  // 006A432F push 0x00
    Push(c, 0x0u);  // 006A4331 push 0x00
    Push(c, 0x0u);  // 006A4333 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A433B);  // 006A4335 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006A433B add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 006A433E lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 006A4342 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x006A434C);  // 006A4347 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006A434C lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006A4350 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A435D);  // 006A4358 call 0x0011D640
    Push(c, 0x831F60u);  // 006A435D push 0x831F60
    Push(c, c.ecx);  // 006A4362 push ecx
    c.eax = c.esp;  // 006A4363 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A4365 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 006A4369 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A4370);  // 006A436B call 0x0011E750
    c.eax = R32(0x921F94u);  // 006A4370 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x880u);  // 006A4375 mov ecx, [eax+0x880]
    c.esp = c.esp + 0x8u;  // 006A437B add esp, 0x08
    c.ecx = c.ecx - 1u;  // 006A437E dec ecx
    W32(c.eax + 0x880u, c.ecx);  // 006A437F mov [eax+0x880], ecx
    c.edx = R32(0x921F94u);  // 006A4385 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x880u);  // 006A438B mov eax, [edx+0x880]
    if (int32_t(c.eax) > 0) goto loc_006A43D0;  // 006A4393 jnle 0x006A43D0
    Push(c, 0x817254u);  // 006A4395 push 0x817254
    CallAt(c, 0x0052CD50, 0x006A439F);  // 006A439A call 0x0052CD50
    c.eax = R32(0x921F94u);  // 006A439F mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006A43A4 add esp, 0x04
    if (c.eax != 0) {  // 006A43A9 jz 0x006A43B0
        c.esi = c.eax + 0x4u;  // 006A43AB lea esi, [eax+0x04]
        goto loc_006A43B2;  // 006A43AE jmp 0x006A43B2
    }
    c.esi = 0u;  // 006A43B0 xor esi, esi
loc_006A43B2:
    c.eax = c.esp + 0x10u;  // 006A43B2 lea eax, [esp+0x10]
    Push(c, 0x816624u);  // 006A43B6 push 0x816624
    Push(c, c.eax);  // 006A43BB push eax
    CallAt(c, 0x0011D890, 0x006A43C1);  // 006A43BC call 0x0011D890
    c.ecx = R32(c.eax);  // 006A43C1 mov ecx, [eax]
    c.edx = R32(c.esi);  // 006A43C3 mov edx, [esi]
    Push(c, c.ecx);  // 006A43C5 push ecx
    Push(c, c.edx);  // 006A43C6 push edx
    CallAt(c, R32(0x9221A4u), 0x006A43CD);  // 006A43C7 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 006A43CD add esp, 0x10
loc_006A43D0:
    c.ecx = R32(c.esp + 0x14u);  // 006A43D0 mov ecx, [esp+0x14]
    c.edi = Pop(c);  // 006A43D4 pop edi
    W32(c.fs_base, c.ecx);  // 006A43D5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006A43DC pop esi
    c.esp = c.esp + 0x18u;  // 006A43DD add esp, 0x18
    return Ret(c);  // 006A43E0 ret
}

// BroLvl_omaheach_EndOnString_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0_player_boat_done (006A8AF0): calls Scr_EndOnString ("player_boat_done"), BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, the script interface's GScr_PlaySound ("bow_splash", "oma_lci_bowsplash"), ScrCall_ScrEnt_GetTargetname, the script interface's GScr_PlaySound ("lci", "oma_lci_bowsplash_3rd"), ScrCall_ScrEnt_GetTargetname, the script interface's GScr_PlaySound ("higgin", "oma_higgins_bowsplash"); sets to 1 the byte +0x44 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_EndOnString_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0_player_boat_done(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006A8AF0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A8AF6 push 0xFFFFFFFF
    Push(c, 0x35D058u);  // 006A8AF8 push 0x35D058
    Push(c, c.eax);  // 006A8AFD push eax
    c.eax = R32(0x921F94u);  // 006A8AFE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A8B03 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x1Cu;  // 006A8B0A sub esp, 0x1C
    ua = c.eax;
    Push(c, c.ebx);  // 006A8B0F push ebx
    Push(c, c.esi);  // 006A8B10 push esi
    Push(c, c.edi);  // 006A8B11 push edi
    if (ua != 0) {  // 006A8B12 jz 0x006A8B19
        c.ecx = c.eax + 0x4u;  // 006A8B14 lea ecx, [eax+0x04]
        goto loc_006A8B1B;  // 006A8B17 jmp 0x006A8B1B
    }
    c.ecx = 0u;  // 006A8B19 xor ecx, ecx
loc_006A8B1B:
    Push(c, 0x815F04u);  // 006A8B1B push 0x815F04
    Push(c, c.ecx);  // 006A8B20 push ecx
    c.ecx = R32(c.ecx);  // 006A8B21 mov ecx, [ecx]
    c.eax = c.esp;  // 006A8B23 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006A8B25 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006A8B29 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006A8B30);  // 006A8B2B call 0x0011D930
    c.esp = c.esp + 0x8u;  // 006A8B30 add esp, 0x08
    Push(c, 0x0u);  // 006A8B33 push 0x00
    c.ecx = c.esp + 0x10u;  // 006A8B35 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x006A8B3E);  // 006A8B39 call 0x0011D5D0
    c.esi = R32(c.esp + 0x38u);  // 006A8B3E mov esi, [esp+0x38]
    W32(c.esp + 0x30u, 0x0u);  // 006A8B42 mov dword ptr [esp+0x30], 0x00
    c.edi = 0xADC1542Du;  // 006A8B4A mov edi, 0xADC1542D
loc_006A8B50:
    c.edx = c.esp + 0xCu;  // 006A8B50 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006A8B54 push edx
    Push(c, c.edi);  // 006A8B55 push edi
    Push(c, c.ecx);  // 006A8B56 push ecx
    c.eax = c.esp;  // 006A8B57 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006A8B59 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006A8B5D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006A8B64);  // 006A8B5F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 006A8B64 lea eax, [esp+0x18]
    Push(c, 0x80A340u);  // 006A8B68 push 0x80A340
    Push(c, c.eax);  // 006A8B6D push eax
    CallAt(c, 0x0011D7C0, 0x006A8B73);  // 006A8B6E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 006A8B73 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_006A8B50;  // 006A8B78 jz 0x006A8B50
    c.ecx = R32(0x921F94u);  // 006A8B7A mov ecx, [0x00921F94]
    if (c.esi == R32(c.ecx + 0x8BCu)) {  // 006A8B86 jnz 0x006A8BC0
        Push(c, 0x817628u);  // 006A8B88 push 0x817628
        c.ecx = c.esp + 0x14u;  // 006A8B8D lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006A8B96);  // 006A8B91 call 0x0011EB50
        Push(c, 0x0u);  // 006A8B96 push 0x00
        Push(c, 0x0u);  // 006A8B98 push 0x00
        Push(c, 0x0u);  // 006A8B9A push 0x00
        c.edx = c.esp + 0x1Cu;  // 006A8B9C lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006A8BA0 push edx
        Push(c, c.esi);  // 006A8BA1 push esi
        W8(c.esp + 0x44u, uint8_t(0x1u));  // 006A8BA2 mov byte ptr [esp+0x44], 0x01
        CallAt(c, R32(0x9221DCu), 0x006A8BAD);  // 006A8BA7 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A8BAD add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 006A8BB0 lea ecx, [esp+0x10]
        W8(c.esp + 0x30u, uint8_t(0x0u));  // 006A8BB4 mov byte ptr [esp+0x30], 0x00
        CallAt(c, 0x0011D640, 0x006A8BBE);  // 006A8BB9 call 0x0011D640
        goto loc_006A8B50;  // 006A8BBE jmp 0x006A8B50
    }
    c.eax = c.esp + 0x1Cu;  // 006A8BC0 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A8BC4 push eax
    c.ecx = c.esp + 0x3Cu;  // 006A8BC5 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119EF0, 0x006A8BCE);  // 006A8BC9 call 0x00119EF0
    Push(c, 0x817600u);  // 006A8BCE push 0x817600
    Push(c, c.eax);  // 006A8BD3 push eax
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006A8BD4 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011D7C0, 0x006A8BDE);  // 006A8BD9 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A8BDE add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 006A8BE1 lea ecx, [esp+0x1C]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006A8BE5 mov bl, al
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006A8BE7 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x006A8BF1);  // 006A8BEC call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006A8BF3 jz 0x006A8C30
        Push(c, 0x817610u);  // 006A8BF5 push 0x817610
        c.ecx = c.esp + 0x18u;  // 006A8BFA lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x006A8C03);  // 006A8BFE call 0x0011EB50
        Push(c, 0x0u);  // 006A8C03 push 0x00
        Push(c, 0x0u);  // 006A8C05 push 0x00
        Push(c, 0x0u);  // 006A8C07 push 0x00
        c.ecx = c.esp + 0x20u;  // 006A8C09 lea ecx, [esp+0x20]
        Push(c, c.ecx);  // 006A8C0D push ecx
        Push(c, c.esi);  // 006A8C0E push esi
        W8(c.esp + 0x44u, uint8_t(0x3u));  // 006A8C0F mov byte ptr [esp+0x44], 0x03
        CallAt(c, R32(0x9221DCu), 0x006A8C1A);  // 006A8C14 call [0x009221DC]
        c.esp = c.esp + 0x14u;  // 006A8C1A add esp, 0x14
        c.ecx = c.esp + 0x14u;  // 006A8C1D lea ecx, [esp+0x14]
        W8(c.esp + 0x30u, uint8_t(0x0u));  // 006A8C21 mov byte ptr [esp+0x30], 0x00
        CallAt(c, 0x0011D640, 0x006A8C2B);  // 006A8C26 call 0x0011D640
        goto loc_006A8B50;  // 006A8C2B jmp 0x006A8B50
    }
    c.edx = c.esp + 0x20u;  // 006A8C30 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006A8C34 push edx
    c.ecx = c.esp + 0x3Cu;  // 006A8C35 lea ecx, [esp+0x3C]
    CallAt(c, 0x00119EF0, 0x006A8C3E);  // 006A8C39 call 0x00119EF0
    Push(c, 0x8175B0u);  // 006A8C3E push 0x8175B0
    Push(c, c.eax);  // 006A8C43 push eax
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 006A8C44 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D7C0, 0x006A8C4E);  // 006A8C49 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006A8C4E add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006A8C51 lea ecx, [esp+0x20]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006A8C55 mov bl, al
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006A8C57 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x006A8C61);  // 006A8C5C call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006A8B50;  // 006A8C63 jz 0x006A8B50
    Push(c, 0x80A34Cu);  // 006A8C69 push 0x80A34C
    c.ecx = c.esp + 0x1Cu;  // 006A8C6E lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006A8C77);  // 006A8C72 call 0x0011EB50
    Push(c, 0x0u);  // 006A8C77 push 0x00
    Push(c, 0x0u);  // 006A8C79 push 0x00
    Push(c, 0x0u);  // 006A8C7B push 0x00
    c.eax = c.esp + 0x24u;  // 006A8C7D lea eax, [esp+0x24]
    Push(c, c.eax);  // 006A8C81 push eax
    Push(c, c.esi);  // 006A8C82 push esi
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 006A8C83 mov byte ptr [esp+0x44], 0x05
    CallAt(c, R32(0x9221DCu), 0x006A8C8E);  // 006A8C88 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A8C8E add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 006A8C91 lea ecx, [esp+0x18]
    W8(c.esp + 0x30u, uint8_t(0x0u));  // 006A8C95 mov byte ptr [esp+0x30], 0x00
    CallAt(c, 0x0011D640, 0x006A8C9F);  // 006A8C9A call 0x0011D640
    goto loc_006A8B50;  // 006A8C9F jmp 0x006A8B50
}

// Bro_omaha_depot__BunkerGuyTwoDeath (006AE8E0): calls DynArray_Resize, Scr_HashName ("omaha_depot::BunkerGuyTwoDeath"), the script interface's GScr_GetEntVar, the script interface's Scr_RandomInt, Scr_Wait, DynArray_Resize, the script interface's GScr_ForceSpawn, DynArray_Resize (2 times), ScrWait_NotifyName ("finished spawning"), DynArray_Resize, Scr_HashName ("omaha_depot::BunkerGuyTwoDeath"), the script interface's GScr_SetEntVar, DynArray_Resize ("node_2nd_88_bunker_top_2"), BroLvl_omaheach_Call; in an SEH frame, its script strings released
void Bro_omaha_depot__BunkerGuyTwoDeath(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006AE8E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006AE8E6 push 0xFFFFFFFF
    Push(c, 0x35D75Cu);  // 006AE8E8 push 0x35D75C
    Push(c, c.eax);  // 006AE8ED push eax
    W32(c.fs_base, c.esp);  // 006AE8EE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006AE8F5 sub esp, 0x08
    Push(c, c.ebx);  // 006AE8F8 push ebx
    Push(c, c.esi);  // 006AE8F9 push esi
    c.esi = R32(0x921F94u);  // 006AE8FA mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE900 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE906 add esi, 0x9F8
    c.ebx = 0x1u;  // 006AE90C mov ebx, 0x01
    ua = c.eax; ub = c.ebx;
    Push(c, c.edi);  // 006AE913 push edi
    if (ua <= ub) {  // 006AE914 jnbe 0x006AE921
        Push(c, 0x5u);  // 006AE916 push 0x05
        Push(c, 0x2u);  // 006AE918 push 0x02
        c.ecx = c.esi;  // 006AE91A mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE921);  // 006AE91C call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE921 mov esi, [esi]
    c.eax = c.esp + 0xCu;  // 006AE923 lea eax, [esp+0x0C]
    Push(c, 0x817BCCu);  // 006AE927 push 0x817BCC
    Push(c, c.eax);  // 006AE92C push eax
    c.esi = c.esi + 0x4u;  // 006AE92D add esi, 0x04
    CallAt(c, 0x0011D890, 0x006AE935);  // 006AE930 call 0x0011D890
    c.eax = R32(c.eax);  // 006AE935 mov eax, [eax]
    c.esi = R32(c.esi);  // 006AE937 mov esi, [esi]
    Push(c, c.eax);  // 006AE939 push eax
    Push(c, 0x6730AE8u);  // 006AE93A push 0x6730AE8
    Push(c, c.esi);  // 006AE93F push esi
    CallAt(c, R32(0x9221C0u), 0x006AE946);  // 006AE940 call [0x009221C0]
    Push(c, 0x4u);  // 006AE946 push 0x04
    CallAt(c, R32(0x92222Cu), 0x006AE94E);  // 006AE948 call [0x0092222C]
    c.esp = c.esp + 0x14u;  // 006AE94E add esp, 0x14
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 006AE951 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 006AE955 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006AE95F);  // 006AE95A call 0x0011E4F0
    c.esi = R32(0x921F94u);  // 006AE95F mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA68u);  // 006AE965 mov eax, [esi+0xA68]
    c.esi = c.esi + 0xA60u;  // 006AE96B add esi, 0xA60
    c.esp = c.esp + 0x4u;  // 006AE971 add esp, 0x04
    if (c.eax <= c.ebx) {  // 006AE976 jnbe 0x006AE983
        Push(c, 0x5u);  // 006AE978 push 0x05
        Push(c, 0x2u);  // 006AE97A push 0x02
        c.ecx = c.esi;  // 006AE97C mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE983);  // 006AE97E call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AE983 mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 006AE985 add esi, 0x04
    c.esi = R32(c.esi);  // 006AE988 mov esi, [esi]
    Push(c, 0x0u);  // 006AE98A push 0x00
    Push(c, c.esi);  // 006AE98C push esi
    CallAt(c, R32(0x922520u), 0x006AE993);  // 006AE98D call [0x00922520]
    c.esi = R32(0x921F94u);  // 006AE993 mov esi, [0x00921F94]
    c.esi = c.esi + 0x9F8u;  // 006AE999 add esi, 0x9F8
    c.edi = c.eax;  // 006AE99F mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006AE9A1 mov eax, [esi+0x08]
    c.esp = c.esp + 0x8u;  // 006AE9A4 add esp, 0x08
    if (c.eax <= c.ebx) {  // 006AE9A9 jnbe 0x006AE9B6
        Push(c, 0x5u);  // 006AE9AB push 0x05
        Push(c, 0x2u);  // 006AE9AD push 0x02
        c.ecx = c.esi;  // 006AE9AF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE9B6);  // 006AE9B1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006AE9B6 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006AE9B8 add eax, 0x04
    W32(c.eax, c.edi);  // 006AE9BB mov [eax], edi
    c.esi = R32(0x921F94u);  // 006AE9BD mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE9C3 mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AE9C9 add esi, 0x9F8
    if (c.eax <= c.ebx) {  // 006AE9D1 jnbe 0x006AE9DE
        Push(c, 0x5u);  // 006AE9D3 push 0x05
        Push(c, 0x2u);  // 006AE9D5 push 0x02
        c.ecx = c.esi;  // 006AE9D7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AE9DE);  // 006AE9D9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006AE9DE mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 006AE9E0 mov edx, [eax+0x04]
    Push(c, 0x7F6000u);  // 006AE9E3 push 0x7F6000
    Push(c, c.ecx);  // 006AE9E8 push ecx
    c.eax = c.eax + 0x4u;  // 006AE9E9 add eax, 0x04
    c.ecx = c.esp;  // 006AE9EC mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006AE9EE mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 006AE9F2 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006AE9F9);  // 006AE9F4 call 0x0011E750
    c.esi = R32(0x921F94u);  // 006AE9F9 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AE9FF mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AEA05 add esi, 0x9F8
    c.esp = c.esp + 0x8u;  // 006AEA0B add esp, 0x08
    if (c.eax <= c.ebx) {  // 006AEA10 jnbe 0x006AEA1D
        Push(c, 0x5u);  // 006AEA12 push 0x05
        Push(c, 0x2u);  // 006AEA14 push 0x02
        c.ecx = c.esi;  // 006AEA16 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AEA1D);  // 006AEA18 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AEA1D mov esi, [esi]
    c.eax = c.esp + 0x10u;  // 006AEA1F lea eax, [esp+0x10]
    Push(c, 0x817BCCu);  // 006AEA23 push 0x817BCC
    Push(c, c.eax);  // 006AEA28 push eax
    c.esi = c.esi + 0x4u;  // 006AEA29 add esi, 0x04
    CallAt(c, 0x0011D890, 0x006AEA31);  // 006AEA2C call 0x0011D890
    c.eax = R32(c.eax);  // 006AEA31 mov eax, [eax]
    c.esi = R32(c.esi);  // 006AEA33 mov esi, [esi]
    Push(c, c.eax);  // 006AEA35 push eax
    Push(c, 0x6730AE8u);  // 006AEA36 push 0x6730AE8
    Push(c, c.esi);  // 006AEA3B push esi
    CallAt(c, R32(0x9221BCu), 0x006AEA42);  // 006AEA3C call [0x009221BC]
    c.esp = c.esp + 0x10u;  // 006AEA42 add esp, 0x10
    c.ecx = c.esp;  // 006AEA45 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 006AEA47 mov [esp+0x10], esp
    Push(c, 0x817BB0u);  // 006AEA4B push 0x817BB0
    CallAt(c, 0x0011EB50, 0x006AEA55);  // 006AEA50 call 0x0011EB50
    c.esi = R32(0x921F94u);  // 006AEA55 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA00u);  // 006AEA5B mov eax, [esi+0xA00]
    c.esi = c.esi + 0x9F8u;  // 006AEA61 add esi, 0x9F8
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0x0u);  // 006AEA69 mov dword ptr [esp+0x20], 0x00
    if (ua <= ub) {  // 006AEA71 jnbe 0x006AEA7E
        Push(c, 0x5u);  // 006AEA73 push 0x05
        Push(c, 0x2u);  // 006AEA75 push 0x02
        c.ecx = c.esi;  // 006AEA77 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006AEA7E);  // 006AEA79 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006AEA7E mov esi, [esi]
    Push(c, c.ecx);  // 006AEA80 push ecx
    c.ecx = R32(c.esi + 0x4u);  // 006AEA81 mov ecx, [esi+0x04]
    c.esi = c.esi + 0x4u;  // 006AEA84 add esi, 0x04
    c.eax = c.esp;  // 006AEA87 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006AEA89 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006AEA8D mov [eax], ecx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 006AEA8F mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0069C070, 0x006AEA9C);  // 006AEA97 call 0x0069C070
    c.ecx = R32(c.esp + 0x1Cu);  // 006AEA9C mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006AEAA0 add esp, 0x08
    c.edi = Pop(c);  // 006AEAA3 pop edi
    c.esi = Pop(c);  // 006AEAA4 pop esi
    W32(c.fs_base, c.ecx);  // 006AEAA5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AEAAC pop ebx
    c.esp = c.esp + 0x14u;  // 006AEAAD add esp, 0x14
    return Ret(c);  // 006AEAB0 ret
}

// BroLvl_omaheach_HashScriptString_QueueNotify_objective_complete (006B4F80): calls Scr_HashScriptString ("objective_complete_"), the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GScr_GetNode ("targetname", "draw_skip"), the script interface's ScrPathNode_GetOrigin, Scr_WaitFrames, BroLvl_omaheach_EntVecThreads, BroScr_GetFriendlyChainNode ("draw"), the script interface's GScr_SetGoalNode (notify hash 0xFFFFFFFF); sets to 1 the byte +0x38 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_omaheach_HashScriptString_QueueNotify_objective_complete(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006B4F80 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B4F86 push 0xFFFFFFFF
    Push(c, 0x35DEA5u);  // 006B4F88 push 0x35DEA5
    Push(c, c.eax);  // 006B4F8D push eax
    c.eax = R32(0x921F94u);  // 006B4F8E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B4F93 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 006B4F9A sub esp, 0x24
    Push(c, c.ebp);  // 006B4F9D push ebp
    Push(c, c.esi);  // 006B4F9E push esi
    Push(c, c.edi);  // 006B4F9F push edi
    W32(c.eax + 0x844u, 0x2u);  // 006B4FA0 mov dword ptr [eax+0x844], 0x02
    c.esi = 0x1u;  // 006B4FAA mov esi, 0x01
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006B4FAF or ebp, 0xFFFFFFFF
loc_006B4FB2:
    c.edi = R32(0x921F94u);  // 006B4FB2 mov edi, [0x00921F94]
    if (c.edi != 0) {  // 006B4FBA jz 0x006B4FC1
        c.edi = c.edi + 0x4u;  // 006B4FBC add edi, 0x04
        goto loc_006B4FC3;  // 006B4FBF jmp 0x006B4FC3
    }
    c.edi = 0u;  // 006B4FC1 xor edi, edi
loc_006B4FC3:
    Push(c, c.esi);  // 006B4FC3 push esi
    c.ecx = c.esp + 0x14u;  // 006B4FC4 lea ecx, [esp+0x14]
    Push(c, 0x8184ACu);  // 006B4FC8 push 0x8184AC
    Push(c, c.ecx);  // 006B4FCD push ecx
    CallAt(c, 0x0011A7D0, 0x006B4FD3);  // 006B4FCE call 0x0011A7D0
    Push(c, c.eax);  // 006B4FD3 push eax
    c.edx = c.esp + 0x1Cu;  // 006B4FD4 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006B4FD8 push edx
    W32(c.esp + 0x4Cu, 0x0u);  // 006B4FD9 mov dword ptr [esp+0x4C], 0x00
    CallAt(c, 0x0011D8B0, 0x006B4FE6);  // 006B4FE1 call 0x0011D8B0
    c.eax = R32(c.eax);  // 006B4FE6 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006B4FE8 mov ecx, [edi]
    Push(c, c.eax);  // 006B4FEA push eax
    Push(c, c.ecx);  // 006B4FEB push ecx
    CallAt(c, R32(0x9221A4u), 0x006B4FF2);  // 006B4FEC call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006B4FF2 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006B4FF5 lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 006B4FF9 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x006B5002);  // 006B4FFD call 0x0011D640
    Push(c, 0x0u);  // 006B5002 push 0x00
    CallAt(c, 0x0011E540, 0x006B5009);  // 006B5004 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006B5009 add esp, 0x04
    c.esi = c.esi + 1u;  // 006B500C inc esi
    c.eax = 0u;  // 006B500D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x2u)) ? 1u : 0u);  // 006B5012 setl al
    if (c.eax != 0) goto loc_006B4FB2;  // 006B5017 jnz 0x006B4FB2
    Push(c, 0x82DDA8u);  // 006B5019 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B501E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B5027);  // 006B5022 call 0x0011EB50
    Push(c, 0x8184A0u);  // 006B5027 push 0x8184A0
    c.ecx = c.esp + 0x10u;  // 006B502C lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, 0x1u);  // 006B5030 mov dword ptr [esp+0x3C], 0x01
    CallAt(c, 0x0011EB50, 0x006B503D);  // 006B5038 call 0x0011EB50
    Push(c, 0x0u);  // 006B503D push 0x00
    Push(c, 0x0u);  // 006B503F push 0x00
    c.eax = c.esp + 0x18u;  // 006B5041 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B5045 push eax
    c.ecx = c.esp + 0x18u;  // 006B5046 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B504A push ecx
    W8(c.esp + 0x48u, uint8_t(0x2u));  // 006B504B mov byte ptr [esp+0x48], 0x02
    CallAt(c, R32(0x9221CCu), 0x006B5056);  // 006B5050 call [0x009221CC]
    c.esi = c.eax;  // 006B5056 mov esi, eax
    c.esp = c.esp + 0x10u;  // 006B5058 add esp, 0x10
    if (c.esi == c.ebp) {  // 006B505D jnz 0x006B5061
        c.esi = 0u;  // 006B505F xor esi, esi
    }
    c.ecx = c.esp + 0xCu;  // 006B5061 lea ecx, [esp+0x0C]
    W8(c.esp + 0x38u, uint8_t(0x1u));  // 006B5065 mov byte ptr [esp+0x38], 0x01
    CallAt(c, 0x0011D640, 0x006B506F);  // 006B506A call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B506F lea ecx, [esp+0x10]
    W32(c.esp + 0x38u, c.ebp);  // 006B5073 mov [esp+0x38], ebp
    CallAt(c, 0x0011D640, 0x006B507C);  // 006B5077 call 0x0011D640
    c.edx = c.esp + 0x24u;  // 006B507C lea edx, [esp+0x24]
    Push(c, c.esi);  // 006B5080 push esi
    Push(c, c.edx);  // 006B5081 push edx
    CallAt(c, R32(0x922AB8u), 0x006B5088);  // 006B5082 call [0x00922AB8]
    c.xmm[0] = X86Xmm{};  // 006B5088 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F01Cu));  // 006B508B movss xmm1, dword ptr [0x0083F01C]
    c.esi = R32(c.eax);  // 006B5093 mov esi, [eax]
    c.edi = R32(c.eax + 0x4u);  // 006B5095 mov edi, [eax+0x04]
    c.ebp = R32(c.eax + 0x8u);  // 006B5098 mov ebp, [eax+0x08]
    Push(c, 0x0u);  // 006B509B push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006B509D movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[1].u[0]);  // 006B50A3 movss [esp+0x28], xmm1
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006B50A9 movss [esp+0x2C], xmm0
    CallAt(c, 0x0011E540, 0x006B50B4);  // 006B50AF call 0x0011E540
    c.ecx = R32(c.esp + 0x24u);  // 006B50B4 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 006B50B8 mov edx, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006B50BC add esp, 0x08
    c.eax = c.esp;  // 006B50BF mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006B50C1 mov [esp+0x14], esp
    W8(c.eax, uint8_t(0x0u));  // 006B50C5 mov byte ptr [eax], 0x00
    c.esp = c.esp - 0xCu;  // 006B50C8 sub esp, 0x0C
    c.eax = c.esp;  // 006B50CB mov eax, esp
    W32(c.eax, c.ecx);  // 006B50CD mov [eax], ecx
    c.ecx = R32(c.esp + 0x30u);  // 006B50CF mov ecx, [esp+0x30]
    W32(c.eax + 0x4u, c.edx);  // 006B50D3 mov [eax+0x04], edx
    c.esp = c.esp - 0xCu;  // 006B50D6 sub esp, 0x0C
    W32(c.eax + 0x8u, c.ecx);  // 006B50D9 mov [eax+0x08], ecx
    c.edx = c.esp;  // 006B50DC mov edx, esp
    W32(c.edx, c.esi);  // 006B50DE mov [edx], esi
    W32(c.edx + 0x4u, c.edi);  // 006B50E0 mov [edx+0x04], edi
    W32(c.edx + 0x8u, c.ebp);  // 006B50E3 mov [edx+0x08], ebp
    CallAt(c, 0x006B0C20, 0x006B50EB);  // 006B50E6 call 0x006B0C20
    c.esp = c.esp + 0x18u;  // 006B50EB add esp, 0x18
    c.ecx = c.esp;  // 006B50EE mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006B50F0 mov [esp+0x14], esp
    Push(c, 0x818498u);  // 006B50F4 push 0x818498
    CallAt(c, 0x0011EB50, 0x006B50FE);  // 006B50F9 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 006B50FE lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B5102 push eax
    CallAt(c, 0x001AA3B0, 0x006B5108);  // 006B5103 call 0x001AA3B0
    c.edx = R32(0x921F94u);  // 006B5108 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006B510E mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 006B5114 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B5118 push ecx
    Push(c, c.eax);  // 006B5119 push eax
    CallAt(c, R32(0x922618u), 0x006B5120);  // 006B511A call [0x00922618]
    c.ecx = R32(c.esp + 0x40u);  // 006B5120 mov ecx, [esp+0x40]
    c.esp = c.esp + 0x10u;  // 006B5124 add esp, 0x10
    c.edi = Pop(c);  // 006B5127 pop edi
    c.esi = Pop(c);  // 006B5128 pop esi
    W32(c.fs_base, c.ecx);  // 006B5129 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006B5130 pop ebp
    c.esp = c.esp + 0x30u;  // 006B5131 add esp, 0x30
    return Ret(c);  // 006B5134 ret
}

// Bro_omaha_depot__GuyDeathPasser (006C22C0): calls Scr_HashName ("omaha_depot::GuyDeathPasser"), the script interface's GScr_GetEntVar, the script interface's GScr_Unlink, DynArray_Resize4_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize, the script interface's 0x17710, ScrWait_NotifyName ("restart flak guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_ent_str_PROLOGUE ("passer"); threads of BroLvl_omaha_beach_DepotGunCrew; in an SEH frame, its script strings released
void Bro_omaha_depot__GuyDeathPasser(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006C22C0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C22C6 push 0xFFFFFFFF
    Push(c, 0x35E8A7u);  // 006C22C8 push 0x35E8A7
    Push(c, c.eax);  // 006C22CD push eax
    W32(c.fs_base, c.esp);  // 006C22CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006C22D5 sub esp, 0x0C
    Push(c, c.esi);  // 006C22D8 push esi
    c.eax = c.esp + 0x4u;  // 006C22D9 lea eax, [esp+0x04]
    Push(c, 0x818C04u);  // 006C22DD push 0x818C04
    Push(c, c.eax);  // 006C22E2 push eax
    CallAt(c, 0x0011D890, 0x006C22E8);  // 006C22E3 call 0x0011D890
    c.eax = R32(c.eax);  // 006C22E8 mov eax, [eax]
    c.esi = R32(c.esp + 0x28u);  // 006C22EA mov esi, [esp+0x28]
    Push(c, c.eax);  // 006C22EE push eax
    Push(c, 0x6730AE8u);  // 006C22EF push 0x6730AE8
    Push(c, c.esi);  // 006C22F4 push esi
    CallAt(c, R32(0x9221C0u), 0x006C22FB);  // 006C22F5 call [0x009221C0]
    Push(c, c.esi);  // 006C22FB push esi
    CallAt(c, R32(0x92250Cu), 0x006C2302);  // 006C22FC call [0x0092250C]
    c.esi = R32(0x921F94u);  // 006C2302 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C2308 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C230E add esi, 0xA94
    c.esp = c.esp + 0x18u;  // 006C2314 add esp, 0x18
    if (c.eax <= 0x2u) {  // 006C231A jnbe 0x006C2327
        Push(c, 0x6u);  // 006C231C push 0x06
        Push(c, 0x3u);  // 006C231E push 0x03
        c.ecx = c.esi;  // 006C2320 mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C2327);  // 006C2322 call 0x0045CAD0
    }
    c.eax = R32(c.esi);  // 006C2327 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006C2329 add eax, 0x08
    Push(c, 0x40400000u);  // 006C232C push 0x40400000
    W32(c.eax, 0x0u);  // 006C2331 mov dword ptr [eax], 0x00
    CallAt(c, R32(0x922230u), 0x006C233D);  // 006C2337 call [0x00922230]
    FstpF(c, c.esp);  // 006C233D fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006C2345);  // 006C2340 call 0x0011E4F0
    c.esi = R32(0x921F94u);  // 006C2345 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C234B mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C2351 add esi, 0x9CC
    c.esp = c.esp + 0x4u;  // 006C2357 add esp, 0x04
    if (c.eax <= 0x2u) {  // 006C235D jnbe 0x006C236A
        Push(c, 0x6u);  // 006C235F push 0x06
        Push(c, 0x3u);  // 006C2361 push 0x03
        c.ecx = c.esi;  // 006C2363 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C236A);  // 006C2365 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006C236A mov eax, [esi]
    c.ecx = R32(c.eax + 0x8u);  // 006C236C mov ecx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006C236F add eax, 0x08
    Push(c, c.ecx);  // 006C2372 push ecx
    CallAt(c, R32(0x922B88u), 0x006C2379);  // 006C2373 call [0x00922B88]
    c.edx = 0u;  // 006C2379 xor edx, edx
    c.esp = c.esp + 0x4u;  // 006C237B add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x5Du)) ? 1u : 0u);  // 006C2381 setl dl
    c.eax = c.edx;  // 006C2384 mov eax, edx
    if (c.eax == 0) goto loc_006C23B2;  // 006C2388 jz 0x006C23B2
    c.eax = R32(0x921F94u);  // 006C238A mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C2391 jz 0x006C2398
        c.eax = c.eax + 0x4u;  // 006C2393 add eax, 0x04
        goto loc_006C239A;  // 006C2396 jmp 0x006C239A
    }
    c.eax = 0u;  // 006C2398 xor eax, eax
loc_006C239A:
    c.eax = R32(c.eax);  // 006C239A mov eax, [eax]
    Push(c, 0x818A80u);  // 006C239C push 0x818A80
    Push(c, c.ecx);  // 006C23A1 push ecx
    c.ecx = c.esp;  // 006C23A2 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006C23A4 mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 006C23A8 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C23AF);  // 006C23AA call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C23AF add esp, 0x08
loc_006C23B2:
    c.esi = R32(0x921F94u);  // 006C23B2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C23B8 mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C23BE add esi, 0x9CC
    if (c.eax <= 0x2u) {  // 006C23C7 jnbe 0x006C23D4
        Push(c, 0x6u);  // 006C23C9 push 0x06
        Push(c, 0x3u);  // 006C23CB push 0x03
        c.ecx = c.esi;  // 006C23CD mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C23D4);  // 006C23CF call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006C23D4 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006C23D6 add eax, 0x08
    c.eax = R32(c.eax);  // 006C23D9 mov eax, [eax]
    Push(c, 0x0u);  // 006C23DB push 0x00
    Push(c, c.eax);  // 006C23DD push eax
    CallAt(c, R32(0x922520u), 0x006C23E4);  // 006C23DE call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C23E4 add esp, 0x08
    Push(c, 0x7F6000u);  // 006C23E7 push 0x7F6000
    Push(c, c.ecx);  // 006C23EC push ecx
    c.ecx = c.esp;  // 006C23ED mov ecx, esp
    W32(c.esp + 0xCu, c.eax);  // 006C23EF mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.esp);  // 006C23F3 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006C23F7 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C23FE);  // 006C23F9 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C23FE add esp, 0x08
    Push(c, 0x7FF368u);  // 006C2401 push 0x7FF368
    c.ecx = c.esp + 0xCu;  // 006C2406 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C240F);  // 006C240A call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C240F mov edx, [0x00921F94]
    Push(c, c.eax);  // 006C2415 push eax
    c.ecx = c.esp + 0x8u;  // 006C2416 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006C241A push ecx
    Push(c, c.ecx);  // 006C241B push ecx
    c.ecx = R32(c.edx + 0x9B0u);  // 006C241C mov ecx, [edx+0x9B0]
    c.eax = c.esp;  // 006C2422 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006C2424 mov [esp+0x18], esp
    Push(c, 0x6C2090u);  // 006C2428 push 0x6C2090
    Push(c, 0x0u);  // 006C242D push 0x00
    Push(c, 0x0u);  // 006C242F push 0x00
    Push(c, 0x0u);  // 006C2431 push 0x00
    Push(c, 0x0u);  // 006C2433 push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 006C2435 mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.ecx);  // 006C243D mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x006C2444);  // 006C243F call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C2444 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 006C2447 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006C244B mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C2458);  // 006C2453 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006C2458 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006C245C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C2463 pop esi
    c.esp = c.esp + 0x18u;  // 006C2464 add esp, 0x18
    return Ret(c);  // 006C2467 ret
}

// Bro_omaha_depot__GuyDeathLoader (006C2470): calls Scr_HashName ("omaha_depot::GuyDeathLoader"), the script interface's GScr_GetEntVar, the script interface's GScr_Unlink, DynArray_Resize4_PROLOGUE, the script interface's Scr_RandomFloat, Scr_Wait, DynArray_Resize, the script interface's 0x17710, ScrWait_NotifyName ("restart flak guys"), DynArray_Resize, the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), Scr_StartThread_ent_ent_str_PROLOGUE ("loader"); threads of BroLvl_omaha_beach_DepotGunCrew; in an SEH frame, its script strings released
void Bro_omaha_depot__GuyDeathLoader(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006C2470 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C2476 push 0xFFFFFFFF
    Push(c, 0x35E8B9u);  // 006C2478 push 0x35E8B9
    Push(c, c.eax);  // 006C247D push eax
    W32(c.fs_base, c.esp);  // 006C247E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006C2485 sub esp, 0x0C
    Push(c, c.esi);  // 006C2488 push esi
    c.eax = c.esp + 0x4u;  // 006C2489 lea eax, [esp+0x04]
    Push(c, 0x818C20u);  // 006C248D push 0x818C20
    Push(c, c.eax);  // 006C2492 push eax
    CallAt(c, 0x0011D890, 0x006C2498);  // 006C2493 call 0x0011D890
    c.eax = R32(c.eax);  // 006C2498 mov eax, [eax]
    c.esi = R32(c.esp + 0x28u);  // 006C249A mov esi, [esp+0x28]
    Push(c, c.eax);  // 006C249E push eax
    Push(c, 0x6730AE8u);  // 006C249F push 0x6730AE8
    Push(c, c.esi);  // 006C24A4 push esi
    CallAt(c, R32(0x9221C0u), 0x006C24AB);  // 006C24A5 call [0x009221C0]
    Push(c, c.esi);  // 006C24AB push esi
    CallAt(c, R32(0x92250Cu), 0x006C24B2);  // 006C24AC call [0x0092250C]
    c.esi = R32(0x921F94u);  // 006C24B2 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA9Cu);  // 006C24B8 mov eax, [esi+0xA9C]
    c.esi = c.esi + 0xA94u;  // 006C24BE add esi, 0xA94
    c.esp = c.esp + 0x18u;  // 006C24C4 add esp, 0x18
    if (int32_t(c.eax) == 0) {  // 006C24C9 jnbe 0x006C24D6
        Push(c, 0x4u);  // 006C24CB push 0x04
        Push(c, 0x1u);  // 006C24CD push 0x01
        c.ecx = c.esi;  // 006C24CF mov ecx, esi
        CallAt(c, 0x0045CAD0, 0x006C24D6);  // 006C24D1 call 0x0045CAD0
    }
    c.esi = R32(c.esi);  // 006C24D6 mov esi, [esi]
    Push(c, 0x40400000u);  // 006C24D8 push 0x40400000
    W32(c.esi, 0x0u);  // 006C24DD mov dword ptr [esi], 0x00
    CallAt(c, R32(0x922230u), 0x006C24E9);  // 006C24E3 call [0x00922230]
    FstpF(c, c.esp);  // 006C24E9 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x006C24F1);  // 006C24EC call 0x0011E4F0
    c.esi = R32(0x921F94u);  // 006C24F1 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C24F7 mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C24FD add esi, 0x9CC
    c.esp = c.esp + 0x4u;  // 006C2503 add esp, 0x04
    if (int32_t(c.eax) == 0) {  // 006C2508 jnbe 0x006C2515
        Push(c, 0x4u);  // 006C250A push 0x04
        Push(c, 0x1u);  // 006C250C push 0x01
        c.ecx = c.esi;  // 006C250E mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C2515);  // 006C2510 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C2515 mov esi, [esi]
    c.ecx = R32(c.esi);  // 006C2517 mov ecx, [esi]
    Push(c, c.ecx);  // 006C2519 push ecx
    CallAt(c, R32(0x922B88u), 0x006C2520);  // 006C251A call [0x00922B88]
    c.edx = 0u;  // 006C2520 xor edx, edx
    c.esp = c.esp + 0x4u;  // 006C2522 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(0x5Du)) ? 1u : 0u);  // 006C2528 setl dl
    c.eax = c.edx;  // 006C252B mov eax, edx
    if (c.eax == 0) goto loc_006C2559;  // 006C252F jz 0x006C2559
    c.eax = R32(0x921F94u);  // 006C2531 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C2538 jz 0x006C253F
        c.eax = c.eax + 0x4u;  // 006C253A add eax, 0x04
        goto loc_006C2541;  // 006C253D jmp 0x006C2541
    }
    c.eax = 0u;  // 006C253F xor eax, eax
loc_006C2541:
    c.eax = R32(c.eax);  // 006C2541 mov eax, [eax]
    Push(c, 0x818A80u);  // 006C2543 push 0x818A80
    Push(c, c.ecx);  // 006C2548 push ecx
    c.ecx = c.esp;  // 006C2549 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006C254B mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 006C254F mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C2556);  // 006C2551 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C2556 add esp, 0x08
loc_006C2559:
    c.esi = R32(0x921F94u);  // 006C2559 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x9D4u);  // 006C255F mov eax, [esi+0x9D4]
    c.esi = c.esi + 0x9CCu;  // 006C2565 add esi, 0x9CC
    if (int32_t(c.eax) == 0) {  // 006C256D jnbe 0x006C257A
        Push(c, 0x4u);  // 006C256F push 0x04
        Push(c, 0x1u);  // 006C2571 push 0x01
        c.ecx = c.esi;  // 006C2573 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006C257A);  // 006C2575 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006C257A mov esi, [esi]
    c.eax = R32(c.esi);  // 006C257C mov eax, [esi]
    Push(c, 0x0u);  // 006C257E push 0x00
    Push(c, c.eax);  // 006C2580 push eax
    CallAt(c, R32(0x922520u), 0x006C2587);  // 006C2581 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006C2587 add esp, 0x08
    Push(c, 0x7F6000u);  // 006C258A push 0x7F6000
    Push(c, c.ecx);  // 006C258F push ecx
    c.ecx = c.esp;  // 006C2590 mov ecx, esp
    W32(c.esp + 0xCu, c.eax);  // 006C2592 mov [esp+0x0C], eax
    W32(c.esp + 0x14u, c.esp);  // 006C2596 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006C259A mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006C25A1);  // 006C259C call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C25A1 add esp, 0x08
    Push(c, 0x7FF37Cu);  // 006C25A4 push 0x7FF37C
    c.ecx = c.esp + 0xCu;  // 006C25A9 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C25B2);  // 006C25AD call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006C25B2 mov edx, [0x00921F94]
    Push(c, c.eax);  // 006C25B8 push eax
    c.ecx = c.esp + 0x8u;  // 006C25B9 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006C25BD push ecx
    Push(c, c.ecx);  // 006C25BE push ecx
    c.ecx = R32(c.edx + 0x9B0u);  // 006C25BF mov ecx, [edx+0x9B0]
    c.eax = c.esp;  // 006C25C5 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006C25C7 mov [esp+0x18], esp
    Push(c, 0x6C2090u);  // 006C25CB push 0x6C2090
    Push(c, 0x0u);  // 006C25D0 push 0x00
    Push(c, 0x0u);  // 006C25D2 push 0x00
    Push(c, 0x0u);  // 006C25D4 push 0x00
    Push(c, 0x0u);  // 006C25D6 push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 006C25D8 mov dword ptr [esp+0x38], 0x00
    W32(c.eax, c.ecx);  // 006C25E0 mov [eax], ecx
    CallAt(c, 0x0045B3B0, 0x006C25E7);  // 006C25E2 call 0x0045B3B0
    c.esp = c.esp + 0x20u;  // 006C25E7 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 006C25EA lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006C25EE mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C25FB);  // 006C25F6 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006C25FB mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006C25FF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C2606 pop esi
    c.esp = c.esp + 0x18u;  // 006C2607 add esp, 0x18
    return Ret(c);  // 006C260A ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006956E0) { decomp::BroLvl_omaha_beach_WarehouseDoorGuys(ctx); }
DECOMP_FUNC(00695CF0) { decomp::BroLvl_omaha_beach_StreetTank(ctx); }
DECOMP_FUNC(00696FE9) { decomp::BroLvl_omaheach_PlaySound_RandomFloatRange_lci_prop_turrets_f(ctx); }
DECOMP_FUNC(00697D00) { decomp::BroLvl_omaha_beach_SmittyFix88(ctx); }
DECOMP_FUNC(0069B780) { decomp::BroLvl_omaha_beach_GuySaved(ctx); }
DECOMP_FUNC(0069BA80) { decomp::BroLvl_omaha_beach_ChurchGunUseTank(ctx); }
DECOMP_FUNC(0069BC20) { decomp::BroLvl_omaha_beach_Event12ChurchGun(ctx); }
DECOMP_FUNC(006A0D60) { decomp::BroLvl_omaha_beach_AboveBarricadeEnemies(ctx); }
DECOMP_FUNC(006A4230) { decomp::BroLvl_omaheach_EndOnString_ForceSpawn_guy_saved(ctx); }
DECOMP_FUNC(006A8AF0) { decomp::BroLvl_omaheach_EndOnString_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0_player_boat_done(ctx); }
DECOMP_FUNC(006AE8E0) { decomp::Bro_omaha_depot__BunkerGuyTwoDeath(ctx); }
DECOMP_FUNC(006B4F80) { decomp::BroLvl_omaheach_HashScriptString_QueueNotify_objective_complete(ctx); }
DECOMP_FUNC(006C22C0) { decomp::Bro_omaha_depot__GuyDeathPasser(ctx); }
DECOMP_FUNC(006C2470) { decomp::Bro_omaha_depot__GuyDeathLoader(ctx); }
