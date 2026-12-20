// script / TUNISIA mission section, agent 2 round 35: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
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

// BroLvl_tunisia_WaitTill_GetNode_targetname (004B4D30): calls Scr_WaitTill, the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalPosFromNode; sets to 1 the byte +0x20 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_WaitTill_GetNode_targetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004B4D30 push 0xFFFFFFFF
    Push(c, 0x3435BEu);  // 004B4D32 push 0x3435BE
    c.eax = R32(c.fs_base);  // 004B4D37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B4D3D push eax
    W32(c.fs_base, c.esp);  // 004B4D3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B4D45 push ecx
    Push(c, c.esi);  // 004B4D46 push esi
    c.esi = R32(c.esp + 0x18u);  // 004B4D47 mov esi, [esp+0x18]
    c.eax = 0x32304Cu;  // 004B4D4B mov eax, 0x32304C
    Push(c, c.eax);  // 004B4D50 push eax
    Push(c, c.ecx);  // 004B4D51 push ecx
    c.eax = c.esp;  // 004B4D52 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004B4D54 mov [esp+0x0C], esp
    W32(c.esp + 0x18u, 0x0u);  // 004B4D58 mov dword ptr [esp+0x18], 0x00
    W32(c.eax, c.esi);  // 004B4D60 mov [eax], esi
    CallAt(c, 0x0011E570, 0x004B4D67);  // 004B4D62 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 004B4D67 add esp, 0x08
    Push(c, 0x82DDA8u);  // 004B4D6A push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 004B4D6F lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x004B4D78);  // 004B4D73 call 0x0011EB50
    Push(c, 0x0u);  // 004B4D78 push 0x00
    Push(c, 0x0u);  // 004B4D7A push 0x00
    c.eax = c.esp + 0x20u;  // 004B4D7C lea eax, [esp+0x20]
    Push(c, c.eax);  // 004B4D80 push eax
    c.ecx = c.esp + 0x28u;  // 004B4D81 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 004B4D85 push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 004B4D86 mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x004B4D91);  // 004B4D8B call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 004B4D91 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 004B4D97 mov [esp+0x04], eax
    if (ua == ub) {  // 004B4D9B jnz 0x004B4DA5
        W32(c.esp + 0x4u, 0x0u);  // 004B4D9D mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp + 0x18u;  // 004B4DA5 lea ecx, [esp+0x18]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 004B4DA9 mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x004B4DB3);  // 004B4DAE call 0x0011D640
    c.edx = c.esp + 0x4u;  // 004B4DB3 lea edx, [esp+0x04]
    Push(c, c.edx);  // 004B4DB7 push edx
    Push(c, c.esi);  // 004B4DB8 push esi
    CallAt(c, R32(0x922688u), 0x004B4DBF);  // 004B4DB9 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004B4DBF add esp, 0x08
    c.ecx = c.esp + 0x1Cu;  // 004B4DC2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 004B4DC6 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4DD3);  // 004B4DCE call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 004B4DD3 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 004B4DD7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B4DDE pop esi
    c.esp = c.esp + 0x10u;  // 004B4DDF add esp, 0x10
    return Ret(c);  // 004B4DE2 ret
}

// BroLvl_tunisia_SetupEvent3Mg42Death (004B4E30): calls the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), ScrCall_ScrEnt_GetTargetname, the script interface's ScrEnt_SetTargetname ("_guy"), the script interface's ScrActor_SetInt_1378, Scr_HashName ("tunisia2::event3_NotifyMG42Death"), the script interface's GScr_SetEntVar; sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_SetupEvent3Mg42Death(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B4E30 push 0xFFFFFFFF
    Push(c, 0x3435D8u);  // 004B4E32 push 0x3435D8
    c.eax = R32(c.fs_base);  // 004B4E37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B4E3D push eax
    W32(c.fs_base, c.esp);  // 004B4E3E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B4E45 sub esp, 0x10
    c.eax = R32(c.esp + 0x20u);  // 004B4E48 mov eax, [esp+0x20]
    Push(c, c.esi);  // 004B4E4C push esi
    Push(c, 0x0u);  // 004B4E4D push 0x00
    Push(c, c.eax);  // 004B4E4F push eax
    CallAt(c, R32(0x922520u), 0x004B4E56);  // 004B4E50 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 004B4E56 add esp, 0x08
    Push(c, 0x7F6000u);  // 004B4E59 push 0x7F6000
    Push(c, c.ecx);  // 004B4E5E push ecx
    c.esi = c.eax;  // 004B4E5F mov esi, eax
    c.eax = c.esp;  // 004B4E61 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B4E63 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 004B4E67 mov [eax], esi
    CallAt(c, 0x0011E750, 0x004B4E6E);  // 004B4E69 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 004B4E6E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 004B4E71 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 004B4E75 push ecx
    c.ecx = c.esp + 0x28u;  // 004B4E76 lea ecx, [esp+0x28]
    CallAt(c, 0x00119EF0, 0x004B4E7F);  // 004B4E7A call 0x00119EF0
    Push(c, 0x7FCFE4u);  // 004B4E7F push 0x7FCFE4
    Push(c, c.eax);  // 004B4E84 push eax
    c.edx = c.esp + 0xCu;  // 004B4E85 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 004B4E89 push edx
    W32(c.esp + 0x28u, 0x0u);  // 004B4E8A mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011EEC0, 0x004B4E97);  // 004B4E92 call 0x0011EEC0
    c.esp = c.esp + 0x8u;  // 004B4E97 add esp, 0x08
    c.ecx = c.esp;  // 004B4E9A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004B4E9C mov [esp+0x10], esp
    Push(c, c.eax);  // 004B4EA0 push eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B4EA1 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x004B4EAB);  // 004B4EA6 call 0x0011D5E0
    Push(c, c.esi);  // 004B4EAB push esi
    CallAt(c, R32(0x922B54u), 0x004B4EB2);  // 004B4EAC call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 004B4EB2 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 004B4EB5 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 004B4EB9 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x004B4EC3);  // 004B4EBE call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004B4EC3 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 004B4EC7 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4ED4);  // 004B4ECF call 0x0011D640
    Push(c, 0x0u);  // 004B4ED4 push 0x00
    Push(c, c.esi);  // 004B4ED6 push esi
    CallAt(c, R32(0x922D94u), 0x004B4EDD);  // 004B4ED7 call [0x00922D94]
    c.eax = c.esp + 0x18u;  // 004B4EDD lea eax, [esp+0x18]
    Push(c, 0x7FCFC0u);  // 004B4EE1 push 0x7FCFC0
    Push(c, c.eax);  // 004B4EE6 push eax
    CallAt(c, 0x0011D890, 0x004B4EEC);  // 004B4EE7 call 0x0011D890
    c.eax = R32(c.eax);  // 004B4EEC mov eax, [eax]
    Push(c, c.eax);  // 004B4EEE push eax
    Push(c, 0x6730AE8u);  // 004B4EEF push 0x6730AE8
    Push(c, c.esi);  // 004B4EF4 push esi
    CallAt(c, R32(0x9221BCu), 0x004B4EFB);  // 004B4EF5 call [0x009221BC]
    c.ecx = R32(c.esp + 0x30u);  // 004B4EFB mov ecx, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 004B4EFF add esp, 0x1C
    W32(c.fs_base, c.ecx);  // 004B4F02 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B4F09 pop esi
    c.esp = c.esp + 0x1Cu;  // 004B4F0A add esp, 0x1C
    return Ret(c);  // 004B4F0D ret
}

// BroLvl_tunisia_ScrEnt_GetTarget_GetVehicleNode_targetname (004B7410): calls ScrCall_ScrEnt_GetTarget ("targetname"), the script interface's GScr_GetVehicleNode, Scr_WaitTill, the script interface's BroLvl_prologue_VarsD_Set, Scr_HashName ("playerishere"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0xE40AB298); sets to 1 the byte +0x24 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_tunisia_ScrEnt_GetTarget_GetVehicleNode_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B7410 push 0xFFFFFFFF
    Push(c, 0x3438D0u);  // 004B7412 push 0x3438D0
    c.eax = R32(c.fs_base);  // 004B7417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B741D push eax
    W32(c.fs_base, c.esp);  // 004B741E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004B7425 sub esp, 0x08
    Push(c, c.esi);  // 004B7428 push esi
    Push(c, 0x82DDA8u);  // 004B7429 push 0x82DDA8
    c.ecx = c.esp + 0x8u;  // 004B742E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x004B7437);  // 004B7432 call 0x0011EB50
    c.eax = c.esp + 0x8u;  // 004B7437 lea eax, [esp+0x08]
    Push(c, c.eax);  // 004B743B push eax
    c.ecx = c.esp + 0x24u;  // 004B743C lea ecx, [esp+0x24]
    W32(c.esp + 0x18u, 0x0u);  // 004B7440 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x00119E50, 0x004B744D);  // 004B7448 call 0x00119E50
    Push(c, 0x0u);  // 004B744D push 0x00
    Push(c, 0x0u);  // 004B744F push 0x00
    c.ecx = c.esp + 0xCu;  // 004B7451 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 004B7455 push ecx
    Push(c, c.eax);  // 004B7456 push eax
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 004B7457 mov byte ptr [esp+0x24], 0x01
    CallAt(c, R32(0x9221D0u), 0x004B7462);  // 004B745C call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 004B7462 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 004B7465 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 004B7469 mov esi, eax
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 004B746B mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x004B7475);  // 004B7470 call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 004B7475 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004B7479 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B7486);  // 004B7481 call 0x0011D640
    c.edx = R32(c.esp + 0x20u);  // 004B7486 mov edx, [esp+0x20]
    c.eax = 0xE2A210CFu;  // 004B748A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 004B748F push eax
    Push(c, c.ecx);  // 004B7490 push ecx
    c.eax = c.esp;  // 004B7491 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004B7493 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 004B7497 mov [eax], edx
    CallAt(c, 0x0011E570, 0x004B749E);  // 004B7499 call 0x0011E570
    Push(c, 0x1u);  // 004B749E push 0x01
    Push(c, 0xE40AB298u);  // 004B74A0 push 0xE40AB298
    Push(c, c.esi);  // 004B74A5 push esi
    CallAt(c, R32(0x92297Cu), 0x004B74AC);  // 004B74A6 call [0x0092297C]
    c.eax = c.esp + 0x34u;  // 004B74AC lea eax, [esp+0x34]
    Push(c, 0x7FD4B0u);  // 004B74B0 push 0x7FD4B0
    Push(c, c.eax);  // 004B74B5 push eax
    CallAt(c, 0x0011D890, 0x004B74BB);  // 004B74B6 call 0x0011D890
    c.ecx = R32(c.eax);  // 004B74BB mov ecx, [eax]
    c.edx = R32(c.esp + 0x38u);  // 004B74BD mov edx, [esp+0x38]
    Push(c, c.ecx);  // 004B74C1 push ecx
    Push(c, c.edx);  // 004B74C2 push edx
    CallAt(c, R32(0x9221A4u), 0x004B74C9);  // 004B74C3 call [0x009221A4]
    c.ecx = R32(c.esp + 0x30u);  // 004B74C9 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 004B74CD add esp, 0x24
    W32(c.fs_base, c.ecx);  // 004B74D0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004B74D7 pop esi
    c.esp = c.esp + 0x14u;  // 004B74D8 add esp, 0x14
    return Ret(c);  // 004B74DB ret
}

// BroLvl_tunisia_EndOn_VarsD_Get (004B7600): calls the script interface's Scr_EndOn, the script interface's BroLvl_prologue_VarsD_Get (2 times), the script interface's BroLvl_prologue_VarsD_Set, the script interface's BroLvl_prologue_VarsD_Get (2 times), the script interface's GScr_Vehicle_SetSpeed, Scr_Wait, the script interface's BroLvl_prologue_VarsD_Get, the script interface's Scr_RandomFloat, Scr_Wait, the script interface's GScr_Vehicle_SetSpeedMode2
void BroLvl_tunisia_EndOn_VarsD_Get(X86Context& c) {
    Push(c, c.esi);  // 004B7600 push esi
    Push(c, c.edi);  // 004B7601 push edi
    c.edi = R32(c.esp + 0xCu);  // 004B7602 mov edi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 004B7606 push 0x6730AE8
    Push(c, c.edi);  // 004B760B push edi
    CallAt(c, R32(0x922188u), 0x004B7612);  // 004B760C call [0x00922188]
    c.esi = R32(c.esp + 0x18u);  // 004B7612 mov esi, [esp+0x18]
    Push(c, 0x37FF641Au);  // 004B7616 push 0x37FF641A
    Push(c, c.esi);  // 004B761B push esi
    CallAt(c, R32(0x922980u), 0x004B7622);  // 004B761C call [0x00922980]
    c.ecx = R32(0x922EC0u);  // 004B7622 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x10u;  // 004B7628 add esp, 0x10
    if (c.eax != c.ecx) {  // 004B762D jz 0x004B7642
        Push(c, 0x37FF641Au);  // 004B762F push 0x37FF641A
        Push(c, c.esi);  // 004B7634 push esi
        CallAt(c, R32(0x922980u), 0x004B763B);  // 004B7635 call [0x00922980]
        c.esp = c.esp + 0x8u;  // 004B763B add esp, 0x08
        if (c.eax != 0) goto loc_004B7653;  // 004B7640 jnz 0x004B7653
    }
    Push(c, 0x1u);  // 004B7642 push 0x01
    Push(c, 0x37FF641Au);  // 004B7644 push 0x37FF641A
    Push(c, c.esi);  // 004B7649 push esi
    CallAt(c, R32(0x92297Cu), 0x004B7650);  // 004B764A call [0x0092297C]
    c.esp = c.esp + 0xCu;  // 004B7650 add esp, 0x0C
loc_004B7653:
    Push(c, 0x37FF641Au);  // 004B7653 push 0x37FF641A
    Push(c, c.esi);  // 004B7658 push esi
    CallAt(c, R32(0x922980u), 0x004B765F);  // 004B7659 call [0x00922980]
    c.esp = c.esp + 0x8u;  // 004B765F add esp, 0x08
    if (c.eax != 0x1u) goto loc_004B76CE;  // 004B7665 jnz 0x004B76CE
    Push(c, 0x37FF641Au);  // 004B7667 push 0x37FF641A
    Push(c, c.esi);  // 004B766C push esi
    CallAt(c, R32(0x922980u), 0x004B7673);  // 004B766D call [0x00922980]
    c.esp = c.esp + 0x8u;  // 004B7673 add esp, 0x08
    if (c.eax != 0x1u) goto loc_004B76AC;  // 004B7679 jnz 0x004B76AC
    goto loc_004B7680;  // 004B767B jmp 0x004B7680
loc_004B7680:
    Push(c, 0x41700000u);  // 004B7680 push 0x41700000
    Push(c, 0x0u);  // 004B7685 push 0x00
    Push(c, c.edi);  // 004B7687 push edi
    CallAt(c, R32(0x922890u), 0x004B768E);  // 004B7688 call [0x00922890]
    Push(c, 0x3F800000u);  // 004B768E push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004B7698);  // 004B7693 call 0x0011E4F0
    Push(c, 0x37FF641Au);  // 004B7698 push 0x37FF641A
    Push(c, c.esi);  // 004B769D push esi
    CallAt(c, R32(0x922980u), 0x004B76A4);  // 004B769E call [0x00922980]
    c.esp = c.esp + 0x18u;  // 004B76A4 add esp, 0x18
    if (c.eax == 0x1u) goto loc_004B7680;  // 004B76AA jz 0x004B7680
loc_004B76AC:
    Push(c, 0x3F19999Au);  // 004B76AC push 0x3F19999A
    CallAt(c, R32(0x922230u), 0x004B76B7);  // 004B76B1 call [0x00922230]
    FstpF(c, c.esp);  // 004B76B7 fstp [esp]
    CallAt(c, 0x0011E4F0, 0x004B76BF);  // 004B76BA call 0x0011E4F0
    Push(c, 0x41700000u);  // 004B76BF push 0x41700000
    Push(c, c.edi);  // 004B76C4 push edi
    CallAt(c, R32(0x922894u), 0x004B76CB);  // 004B76C5 call [0x00922894]
    c.esp = c.esp + 0xCu;  // 004B76CB add esp, 0x0C
loc_004B76CE:
    c.edi = Pop(c);  // 004B76CE pop edi
    c.esi = Pop(c);  // 004B76CF pop esi
    return Ret(c);  // 004B76D0 ret
}

// BroLvl_tunisia_ScrEnt_GetTarget_GetEntArray_trigger_target (004B8670): calls ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray ("trigger.target"), the script interface's ScrEnt_GetOrigin, 0x4B84F0; in an SEH frame, its script strings released
void BroLvl_tunisia_ScrEnt_GetTarget_GetEntArray_trigger_target(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004B8670 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004B8676 push 0xFFFFFFFF
    Push(c, 0x3439B8u);  // 004B8678 push 0x3439B8
    Push(c, c.eax);  // 004B867D push eax
    W32(c.fs_base, c.esp);  // 004B867E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 004B8685 sub esp, 0x10
    Push(c, c.ebx);  // 004B8688 push ebx
    Push(c, c.esi);  // 004B8689 push esi
    c.eax = c.esp + 0x8u;  // 004B868A lea eax, [esp+0x08]
    Push(c, c.eax);  // 004B868E push eax
    c.ecx = c.esp + 0x2Cu;  // 004B868F lea ecx, [esp+0x2C]
    CallAt(c, 0x00119E50, 0x004B8698);  // 004B8693 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x8u;  // 004B869B lea ecx, [esp+0x08]
    SetLow8(c.ebx, (ua == ub) ? 1u : 0u);  // 004B869F setz bl
    CallAt(c, 0x0011D640, 0x004B86A7);  // 004B86A2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) {  // 004B86A9 jnz 0x004B8721
        Push(c, 0x7FD530u);  // 004B86AB push 0x7FD530
        c.ecx = c.esp + 0xCu;  // 004B86B0 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011EB50, 0x004B86B9);  // 004B86B4 call 0x0011EB50
        Push(c, 0x1u);  // 004B86B9 push 0x01
        Push(c, 0x0u);  // 004B86BB push 0x00
        Push(c, 0x0u);  // 004B86BD push 0x00
        c.ecx = c.esp + 0x14u;  // 004B86BF lea ecx, [esp+0x14]
        Push(c, 0xD786B4Cu);  // 004B86C3 push 0xD786B4C
        Push(c, c.ecx);  // 004B86C8 push ecx
        W32(c.esp + 0x34u, 0x0u);  // 004B86C9 mov dword ptr [esp+0x34], 0x00
        CallAt(c, R32(0x9221C4u), 0x004B86D7);  // 004B86D1 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004B86D7 add esp, 0x14
        c.ecx = c.esp + 0x8u;  // 004B86DA lea ecx, [esp+0x08]
        c.esi = c.eax;  // 004B86DE mov esi, eax
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004B86E0 mov dword ptr [esp+0x20], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x004B86ED);  // 004B86E8 call 0x0011D640
        c.edx = R32(c.esp + 0x28u);  // 004B86ED mov edx, [esp+0x28]
        Push(c, c.edx);  // 004B86F1 push edx
        c.eax = c.esp + 0x10u;  // 004B86F2 lea eax, [esp+0x10]
        Push(c, c.eax);  // 004B86F6 push eax
        CallAt(c, R32(0x922B20u), 0x004B86FD);  // 004B86F7 call [0x00922B20]
        c.edx = R32(c.eax);  // 004B86FD mov edx, [eax]
        Push(c, c.ecx);  // 004B86FF push ecx
        c.ecx = c.esp;  // 004B8700 mov ecx, esp
        W32(c.ecx, c.edx);  // 004B8702 mov [ecx], edx
        c.edx = R32(c.eax + 0x4u);  // 004B8704 mov edx, [eax+0x04]
        c.eax = R32(c.eax + 0x8u);  // 004B8707 mov eax, [eax+0x08]
        W32(c.ecx + 0x4u, c.edx);  // 004B870A mov [ecx+0x04], edx
        Push(c, c.ecx);  // 004B870D push ecx
        W32(c.ecx + 0x8u, c.eax);  // 004B870E mov [ecx+0x08], eax
        c.eax = c.esp;  // 004B8711 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 004B8713 mov [esp+0x18], esp
        W32(c.eax, c.esi);  // 004B8717 mov [eax], esi
        CallAt(c, 0x004B84F0, 0x004B871E);  // 004B8719 call 0x004B84F0
        c.esp = c.esp + 0x10u;  // 004B871E add esp, 0x10
    }
    c.ecx = R32(c.esp + 0x18u);  // 004B8721 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 004B8725 pop esi
    W32(c.fs_base, c.ecx);  // 004B8726 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 004B872D pop ebx
    c.esp = c.esp + 0x1Cu;  // 004B872E add esp, 0x1C
    return Ret(c);  // 004B8731 ret
}

// BroLvl_tunisia_Event2RoofguyTraverse (004C0960): calls Scr_Wait, 0x4BED20 ("targetname", "event2_roofguy_traverse_node"), 0x4BED20 ("targetname", "event2_roofguy_end_node"), the script interface's ScrActor_SetInt_1328; in an SEH frame, its script strings released
void BroLvl_tunisia_Event2RoofguyTraverse(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C0960 push 0xFFFFFFFF
    Push(c, 0x343FE9u);  // 004C0962 push 0x343FE9
    c.eax = R32(c.fs_base);  // 004C0967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C096D push eax
    W32(c.fs_base, c.esp);  // 004C096E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004C0975 sub esp, 0x08
    Push(c, c.esi);  // 004C0978 push esi
    Push(c, 0x40A00000u);  // 004C0979 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x004C0983);  // 004C097E call 0x0011E4F0
    W32(c.esp + 0x8u, c.esp);  // 004C0983 mov [esp+0x08], esp
    c.eax = c.esp;  // 004C0987 mov eax, esp
    Push(c, c.ecx);  // 004C0989 push ecx
    c.ecx = c.esp;  // 004C098A mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004C098C mov [esp+0x0C], esp
    Push(c, 0x82DDA8u);  // 004C0990 push 0x82DDA8
    W32(c.eax, 0x5u);  // 004C0995 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x004C09A0);  // 004C099B call 0x0011EB50
    Push(c, c.ecx);  // 004C09A0 push ecx
    c.ecx = c.esp;  // 004C09A1 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004C09A3 mov [esp+0x14], esp
    Push(c, 0x7FE064u);  // 004C09A7 push 0x7FE064
    W32(c.esp + 0x24u, 0x0u);  // 004C09AC mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x004C09B9);  // 004C09B4 call 0x0011EB50
    c.esi = R32(c.esp + 0x28u);  // 004C09B9 mov esi, [esp+0x28]
    Push(c, c.ecx);  // 004C09BD push ecx
    c.eax = c.esp;  // 004C09BE mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 004C09C0 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 004C09C4 mov [eax], esi
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C09C6 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x004BED20, 0x004C09D3);  // 004C09CE call 0x004BED20
    c.esp = c.esp + 0xCu;  // 004C09D3 add esp, 0x0C
    W32(c.esp + 0x20u, c.esp);  // 004C09D6 mov [esp+0x20], esp
    c.eax = c.esp;  // 004C09DA mov eax, esp
    Push(c, c.ecx);  // 004C09DC push ecx
    c.ecx = c.esp;  // 004C09DD mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 004C09DF mov [esp+0x24], esp
    Push(c, 0x82DDA8u);  // 004C09E3 push 0x82DDA8
    W32(c.eax, 0x5u);  // 004C09E8 mov dword ptr [eax], 0x05
    CallAt(c, 0x0011EB50, 0x004C09F3);  // 004C09EE call 0x0011EB50
    Push(c, c.ecx);  // 004C09F3 push ecx
    c.ecx = c.esp;  // 004C09F4 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 004C09F6 mov [esp+0x14], esp
    Push(c, 0x7FE04Cu);  // 004C09FA push 0x7FE04C
    W32(c.esp + 0x24u, 0x1u);  // 004C09FF mov dword ptr [esp+0x24], 0x01
    CallAt(c, 0x0011EB50, 0x004C0A0C);  // 004C0A07 call 0x0011EB50
    Push(c, c.ecx);  // 004C0A0C push ecx
    c.eax = c.esp;  // 004C0A0D mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004C0A0F mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 004C0A13 mov [eax], esi
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 004C0A15 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x004BED20, 0x004C0A22);  // 004C0A1D call 0x004BED20
    Push(c, 0x7A69u);  // 004C0A22 push 0x7A69
    Push(c, c.esi);  // 004C0A27 push esi
    CallAt(c, R32(0x922D6Cu), 0x004C0A2E);  // 004C0A28 call [0x00922D6C]
    c.ecx = R32(c.esp + 0x24u);  // 004C0A2E mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 004C0A32 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004C0A35 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C0A3C pop esi
    c.esp = c.esp + 0x14u;  // 004C0A3D add esp, 0x14
    return Ret(c);  // 004C0A40 ret
}

// BroLvl_tunisia_Start_StukaFlyby_Etc (004C1970): calls Scr_StartThreadFunctor1, Scr_Wait, Scr_StartThreadFunctor1, Scr_Wait, Scr_StartThreadFunctor1; threads of BroLvl_tunisia_StukaFlyby
void BroLvl_tunisia_Start_StukaFlyby_Etc(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004C1970 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004C1977 jz 0x004C197E
        c.ecx = c.eax + 0x4u;  // 004C1979 lea ecx, [eax+0x04]
        goto loc_004C1980;  // 004C197C jmp 0x004C1980
    }
    c.ecx = 0u;  // 004C197E xor ecx, ecx
loc_004C1980:
    Push(c, c.ecx);  // 004C1980 push ecx
    c.ecx = R32(c.ecx);  // 004C1981 mov ecx, [ecx]
    c.eax = c.esp;  // 004C1983 mov eax, esp
    Push(c, 0x4B7A70u);  // 004C1985 push 0x4B7A70
    Push(c, 0x0u);  // 004C198A push 0x00
    Push(c, 0x0u);  // 004C198C push 0x00
    Push(c, 0x0u);  // 004C198E push 0x00
    Push(c, 0x0u);  // 004C1990 push 0x00
    W32(c.eax, c.ecx);  // 004C1992 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004C1999);  // 004C1994 call 0x0011A910
    Push(c, 0x3F800000u);  // 004C1999 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C19A3);  // 004C199E call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C19A3 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004C19A8 add esp, 0x1C
    if (c.eax != 0) {  // 004C19AD jz 0x004C19B4
        c.ecx = c.eax + 0x4u;  // 004C19AF lea ecx, [eax+0x04]
        goto loc_004C19B6;  // 004C19B2 jmp 0x004C19B6
    }
    c.ecx = 0u;  // 004C19B4 xor ecx, ecx
loc_004C19B6:
    c.edx = R32(c.ecx);  // 004C19B6 mov edx, [ecx]
    Push(c, c.ecx);  // 004C19B8 push ecx
    c.eax = c.esp;  // 004C19B9 mov eax, esp
    Push(c, 0x4B7A70u);  // 004C19BB push 0x4B7A70
    Push(c, 0x0u);  // 004C19C0 push 0x00
    Push(c, 0x0u);  // 004C19C2 push 0x00
    Push(c, 0x0u);  // 004C19C4 push 0x00
    Push(c, 0x0u);  // 004C19C6 push 0x00
    W32(c.eax, c.edx);  // 004C19C8 mov [eax], edx
    CallAt(c, 0x0011A910, 0x004C19CF);  // 004C19CA call 0x0011A910
    Push(c, 0x3F800000u);  // 004C19CF push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C19D9);  // 004C19D4 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004C19D9 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x1Cu;  // 004C19DE add esp, 0x1C
    if (c.eax != 0) {  // 004C19E3 jz 0x004C19EA
        c.ecx = c.eax + 0x4u;  // 004C19E5 lea ecx, [eax+0x04]
        goto loc_004C19EC;  // 004C19E8 jmp 0x004C19EC
    }
    c.ecx = 0u;  // 004C19EA xor ecx, ecx
loc_004C19EC:
    Push(c, c.ecx);  // 004C19EC push ecx
    c.ecx = R32(c.ecx);  // 004C19ED mov ecx, [ecx]
    c.eax = c.esp;  // 004C19EF mov eax, esp
    Push(c, 0x4B7A70u);  // 004C19F1 push 0x4B7A70
    Push(c, 0x0u);  // 004C19F6 push 0x00
    Push(c, 0x0u);  // 004C19F8 push 0x00
    Push(c, 0x0u);  // 004C19FA push 0x00
    Push(c, 0x0u);  // 004C19FC push 0x00
    W32(c.eax, c.ecx);  // 004C19FE mov [eax], ecx
    CallAt(c, 0x0011A910, 0x004C1A05);  // 004C1A00 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 004C1A05 add esp, 0x18
    return Ret(c);  // 004C1A08 ret
}

// BroLvl_tunisia_EndOn_SetHealth_targetname (004C1CE0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_SetHealth, Scr_WaitTill, Scr_Wait, the script interface's ScrEnt_SetHealth, 0x4BED20 ("targetname", "event3_sacrifice_node"); in an SEH frame, its script strings released
void BroLvl_tunisia_EndOn_SetHealth_targetname(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004C1CE0 push 0xFFFFFFFF
    Push(c, 0x34414Fu);  // 004C1CE2 push 0x34414F
    c.eax = R32(c.fs_base);  // 004C1CE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C1CED push eax
    W32(c.fs_base, c.esp);  // 004C1CEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C1CF5 push ecx
    Push(c, c.esi);  // 004C1CF6 push esi
    c.esi = R32(c.esp + 0x18u);  // 004C1CF7 mov esi, [esp+0x18]
    Push(c, 0x6730AE8u);  // 004C1CFB push 0x6730AE8
    Push(c, c.esi);  // 004C1D00 push esi
    CallAt(c, R32(0x922188u), 0x004C1D07);  // 004C1D01 call [0x00922188]
    Push(c, 0x989680u);  // 004C1D07 push 0x989680
    Push(c, c.esi);  // 004C1D0C push esi
    CallAt(c, R32(0x922B94u), 0x004C1D13);  // 004C1D0D call [0x00922B94]
    c.eax = R32(0x921D6Cu);  // 004C1D13 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x10u;  // 004C1D18 add esp, 0x10
    if (c.eax != 0) {  // 004C1D1D jz 0x004C1D24
        c.ecx = c.eax + 0x4u;  // 004C1D1F lea ecx, [eax+0x04]
        goto loc_004C1D26;  // 004C1D22 jmp 0x004C1D26
    }
    c.ecx = 0u;  // 004C1D24 xor ecx, ecx
loc_004C1D26:
    c.eax = 0x22C35715u;  // 004C1D26 mov eax, 0x22C35715
    Push(c, c.eax);  // 004C1D2B push eax
    Push(c, c.ecx);  // 004C1D2C push ecx
    c.ecx = R32(c.ecx);  // 004C1D2D mov ecx, [ecx]
    c.eax = c.esp;  // 004C1D2F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004C1D31 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004C1D35 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C1D3C);  // 004C1D37 call 0x0011E570
    Push(c, 0x3F800000u);  // 004C1D3C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004C1D46);  // 004C1D41 call 0x0011E4F0
    Push(c, 0x32u);  // 004C1D46 push 0x32
    Push(c, c.esi);  // 004C1D48 push esi
    CallAt(c, R32(0x922B94u), 0x004C1D4F);  // 004C1D49 call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 004C1D4F add esp, 0x10
    W32(c.esp + 0x1Cu, c.esp);  // 004C1D52 mov [esp+0x1C], esp
    c.eax = c.esp;  // 004C1D56 mov eax, esp
    Push(c, c.ecx);  // 004C1D58 push ecx
    c.ecx = c.esp;  // 004C1D59 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004C1D5B mov [esp+0x20], esp
    Push(c, 0x82DDA8u);  // 004C1D5F push 0x82DDA8
    W32(c.eax, 0xAu);  // 004C1D64 mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004C1D6F);  // 004C1D6A call 0x0011EB50
    Push(c, c.ecx);  // 004C1D6F push ecx
    c.ecx = c.esp;  // 004C1D70 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004C1D72 mov [esp+0x10], esp
    Push(c, 0x7FE1F4u);  // 004C1D76 push 0x7FE1F4
    W32(c.esp + 0x20u, 0x0u);  // 004C1D7B mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x004C1D88);  // 004C1D83 call 0x0011EB50
    Push(c, c.ecx);  // 004C1D88 push ecx
    c.eax = c.esp;  // 004C1D89 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C1D8B mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004C1D8F mov [eax], esi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C1D91 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x004BED20, 0x004C1D9E);  // 004C1D99 call 0x004BED20
    c.ecx = R32(c.esp + 0x18u);  // 004C1D9E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 004C1DA2 add esp, 0x10
    W32(c.fs_base, c.ecx);  // 004C1DA5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C1DAC pop esi
    c.esp = c.esp + 0x10u;  // 004C1DAD add esp, 0x10
    return Ret(c);  // 004C1DB0 ret
}

// BroLvl_tunisia_WaitTill_SetHealth_targetname (004C38C0): calls Scr_WaitTill, the script interface's ScrEnt_SetHealth, 0x4BED20 ("targetname", "event6_cover01"); in an SEH frame, its script strings released
void BroLvl_tunisia_WaitTill_SetHealth_targetname(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 004C38C0 push 0xFFFFFFFF
    Push(c, 0x3443A3u);  // 004C38C2 push 0x3443A3
    c.eax = R32(c.fs_base);  // 004C38C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004C38CD push eax
    W32(c.fs_base, c.esp);  // 004C38CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004C38D5 push ecx
    c.eax = R32(0x921D6Cu);  // 004C38D6 mov eax, [0x00921D6C]
    ua = c.eax;
    Push(c, c.esi);  // 004C38DD push esi
    if (ua != 0) {  // 004C38DE jz 0x004C38E5
        c.ecx = c.eax + 0x4u;  // 004C38E0 lea ecx, [eax+0x04]
        goto loc_004C38E7;  // 004C38E3 jmp 0x004C38E7
    }
    c.ecx = 0u;  // 004C38E5 xor ecx, ecx
loc_004C38E7:
    c.eax = 0x6E921C2Fu;  // 004C38E7 mov eax, 0x6E921C2F
    Push(c, c.eax);  // 004C38EC push eax
    Push(c, c.ecx);  // 004C38ED push ecx
    c.ecx = R32(c.ecx);  // 004C38EE mov ecx, [ecx]
    c.eax = c.esp;  // 004C38F0 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004C38F2 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 004C38F6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C38FD);  // 004C38F8 call 0x0011E570
    c.esi = R32(c.esp + 0x20u);  // 004C38FD mov esi, [esp+0x20]
    Push(c, 0x64u);  // 004C3901 push 0x64
    Push(c, c.esi);  // 004C3903 push esi
    CallAt(c, R32(0x922B94u), 0x004C390A);  // 004C3904 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 004C390A add esp, 0x0C
    W32(c.esp + 0x1Cu, c.esp);  // 004C390D mov [esp+0x1C], esp
    c.eax = c.esp;  // 004C3911 mov eax, esp
    Push(c, c.ecx);  // 004C3913 push ecx
    c.ecx = c.esp;  // 004C3914 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 004C3916 mov [esp+0x20], esp
    Push(c, 0x82DDA8u);  // 004C391A push 0x82DDA8
    W32(c.eax, 0xAu);  // 004C391F mov dword ptr [eax], 0x0A
    CallAt(c, 0x0011EB50, 0x004C392A);  // 004C3925 call 0x0011EB50
    Push(c, c.ecx);  // 004C392A push ecx
    c.ecx = c.esp;  // 004C392B mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 004C392D mov [esp+0x10], esp
    Push(c, 0x7FE600u);  // 004C3931 push 0x7FE600
    W32(c.esp + 0x20u, 0x0u);  // 004C3936 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x004C3943);  // 004C393E call 0x0011EB50
    Push(c, c.ecx);  // 004C3943 push ecx
    c.eax = c.esp;  // 004C3944 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 004C3946 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 004C394A mov [eax], esi
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 004C394C mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x004BED20, 0x004C3959);  // 004C3954 call 0x004BED20
    c.ecx = R32(c.esp + 0x18u);  // 004C3959 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x10u;  // 004C395D add esp, 0x10
    W32(c.fs_base, c.ecx);  // 004C3960 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004C3967 pop esi
    c.esp = c.esp + 0x10u;  // 004C3968 add esp, 0x10
    return Ret(c);  // 004C396B ret
}

// Bro_tunisia3__FlakDamageTrigger (004CE2D0): calls ScrCall_ScrEnt_GetTarget, the script interface's GScr_GetEntArray, BroLvl_tunisia_FlakDeath, Scr_Wait, the script interface's GScr_Delete; in an SEH frame, its script strings released
void Bro_tunisia3__FlakDamageTrigger(X86Context& c) {
    c.eax = R32(c.fs_base);  // 004CE2D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004CE2D6 push 0xFFFFFFFF
    Push(c, 0x344E86u);  // 004CE2D8 push 0x344E86
    Push(c, c.eax);  // 004CE2DD push eax
    W32(c.fs_base, c.esp);  // 004CE2DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 004CE2E5 sub esp, 0x08
    Push(c, c.esi);  // 004CE2E8 push esi
    c.esi = R32(c.esp + 0x20u);  // 004CE2E9 mov esi, [esp+0x20]
    Push(c, c.esi);  // 004CE2ED push esi
    CallAt(c, R32(0x922214u), 0x004CE2F4);  // 004CE2EE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004CE2F4 add esp, 0x04
    if (c.eax == 0) goto loc_004CE374;  // 004CE2F9 jz 0x004CE374
    if (c.esi != R32(0x921D88u)) {  // 004CE301 jz 0x004CE310
        c.eax = R32(0x921D6Cu);  // 004CE303 mov eax, [0x00921D6C]
        if (c.esi != R32(c.eax + 0x6ECu)) goto loc_004CE374;  // 004CE30E jnz 0x004CE374
    }
    c.ecx = c.esp + 0x4u;  // 004CE310 lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 004CE314 push ecx
    c.ecx = c.esp + 0x20u;  // 004CE315 lea ecx, [esp+0x20]
    CallAt(c, 0x00119E50, 0x004CE31E);  // 004CE319 call 0x00119E50
    Push(c, 0x0u);  // 004CE31E push 0x00
    Push(c, 0x0u);  // 004CE320 push 0x00
    Push(c, 0x0u);  // 004CE322 push 0x00
    Push(c, 0xD786B4Cu);  // 004CE324 push 0xD786B4C
    Push(c, c.eax);  // 004CE329 push eax
    W32(c.esp + 0x28u, 0x0u);  // 004CE32A mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x004CE338);  // 004CE332 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 004CE338 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 004CE33B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 004CE33F mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 004CE341 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004CE34E);  // 004CE349 call 0x0011D640
    Push(c, c.ecx);  // 004CE34E push ecx
    c.eax = c.esp;  // 004CE34F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 004CE351 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 004CE355 mov [eax], esi
    CallAt(c, 0x004CADD0, 0x004CE35C);  // 004CE357 call 0x004CADD0
    Push(c, 0x3F800000u);  // 004CE35C push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004CE366);  // 004CE361 call 0x0011E4F0
    c.edx = R32(c.esp + 0x24u);  // 004CE366 mov edx, [esp+0x24]
    Push(c, c.edx);  // 004CE36A push edx
    CallAt(c, R32(0x922540u), 0x004CE371);  // 004CE36B call [0x00922540]
    c.esp = c.esp + 0xCu;  // 004CE371 add esp, 0x0C
loc_004CE374:
    c.ecx = R32(c.esp + 0xCu);  // 004CE374 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 004CE378 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004CE37F pop esi
    c.esp = c.esp + 0x14u;  // 004CE380 add esp, 0x14
    return Ret(c);  // 004CE383 ret
}

// Bro_tunisia_flakgun__GuyPain (004CEC40): calls ScrField_0032BC4B_IsDefined_TUNISIA, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, BroLvl_tunisia_SetKeyFieldAndNotify, ScrIface_Jump9E8, ScriptKeyTable_Find, BroLvl_prologue_KeyTable_SetFromPtr, 0x4CAD00
void Bro_tunisia_flakgun__GuyPain(X86Context& c) {
    Push(c, c.esi);  // 004CEC40 push esi
    Push(c, c.edi);  // 004CEC41 push edi
    c.edi = R32(c.esp + 0xCu);  // 004CEC42 mov edi, [esp+0x0C]
    Push(c, c.ecx);  // 004CEC46 push ecx
    c.eax = c.esp;  // 004CEC47 mov eax, esp
    c.esi = c.esp + 0x10u;  // 004CEC49 lea esi, [esp+0x10]
    W32(c.eax, c.edi);  // 004CEC4D mov [eax], edi
    CallAt(c, 0x004BAE70, 0x004CEC54);  // 004CEC4F call 0x004BAE70
    SetLow8(c.eax, uint32_t(R8(c.eax)));  // 004CEC54 mov al, byte ptr [eax]
    c.esp = c.esp + 0x4u;  // 004CEC56 add esp, 0x04
    if ((c.eax & 0xFF) != 0) {  // 004CEC5B jz 0x004CECEE
        Push(c, c.edi);  // 004CEC61 push edi
        CallAt(c, 0x0011DB20, 0x004CEC67);  // 004CEC62 call 0x0011DB20
        c.esi = c.eax;  // 004CEC67 mov esi, eax
        c.esp = c.esp + 0x4u;  // 004CEC69 add esp, 0x04
        if (c.esi == 0) {  // 004CEC6E jnz 0x004CEC75
            c.esi = 0x922E94u;  // 004CEC70 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 004CEC75 push 0x32BC4B
        c.ecx = c.esi;  // 004CEC7A mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004CEC81);  // 004CEC7C call 0x0011DB70
        if (c.eax == 0) {  // 004CEC83 jnz 0x004CEC9A
            W32(c.esp + 0xCu, c.eax);  // 004CEC85 mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 004CEC89 lea eax, [esp+0x0C]
            Push(c, c.eax);  // 004CEC8D push eax
            Push(c, 0x32BC4Bu);  // 004CEC8E push 0x32BC4B
            c.ecx = c.esi;  // 004CEC93 mov ecx, esi
            CallAt(c, 0x00458E10, 0x004CEC9A);  // 004CEC95 call 0x00458E10
        }
        c.edx = R32(c.eax);  // 004CEC9A mov edx, [eax]
        Push(c, c.ecx);  // 004CEC9C push ecx
        c.ecx = c.esp;  // 004CEC9D mov ecx, esp
        W32(c.ecx, c.edx);  // 004CEC9F mov [ecx], edx
        CallAt(c, 0x004BE820, 0x004CECA6);  // 004CECA1 call 0x004BE820
        Push(c, c.edi);  // 004CECA6 push edi
        CallAt(c, 0x0011DB20, 0x004CECAC);  // 004CECA7 call 0x0011DB20
        c.esi = c.eax;  // 004CECAC mov esi, eax
        c.esp = c.esp + 0x8u;  // 004CECAE add esp, 0x08
        if (c.esi == 0) {  // 004CECB3 jnz 0x004CECBA
            c.esi = 0x922E94u;  // 004CECB5 mov esi, 0x922E94
        }
        Push(c, 0x32BC4Bu);  // 004CECBA push 0x32BC4B
        c.ecx = c.esi;  // 004CECBF mov ecx, esi
        CallAt(c, 0x0011DB70, 0x004CECC6);  // 004CECC1 call 0x0011DB70
        if (c.eax == 0) {  // 004CECC8 jnz 0x004CECDF
            W32(c.esp + 0xCu, c.eax);  // 004CECCA mov [esp+0x0C], eax
            c.eax = c.esp + 0xCu;  // 004CECCE lea eax, [esp+0x0C]
            Push(c, c.eax);  // 004CECD2 push eax
            Push(c, 0x32BC4Bu);  // 004CECD3 push 0x32BC4B
            c.ecx = c.esi;  // 004CECD8 mov ecx, esi
            CallAt(c, 0x00458E10, 0x004CECDF);  // 004CECDA call 0x00458E10
        }
        c.edx = R32(c.eax);  // 004CECDF mov edx, [eax]
        Push(c, c.ecx);  // 004CECE1 push ecx
        c.ecx = c.esp;  // 004CECE2 mov ecx, esp
        W32(c.ecx, c.edx);  // 004CECE4 mov [ecx], edx
        CallAt(c, 0x004CAD00, 0x004CECEB);  // 004CECE6 call 0x004CAD00
        c.esp = c.esp + 0x4u;  // 004CECEB add esp, 0x04
    }
    c.edi = Pop(c);  // 004CECEE pop edi
    c.esi = Pop(c);  // 004CECEF pop esi
    return Ret(c);  // 004CECF0 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B4D30) { decomp::BroLvl_tunisia_WaitTill_GetNode_targetname(ctx); }
DECOMP_FUNC(004B4E30) { decomp::BroLvl_tunisia_SetupEvent3Mg42Death(ctx); }
DECOMP_FUNC(004B7410) { decomp::BroLvl_tunisia_ScrEnt_GetTarget_GetVehicleNode_targetname(ctx); }
DECOMP_FUNC(004B7600) { decomp::BroLvl_tunisia_EndOn_VarsD_Get(ctx); }
DECOMP_FUNC(004B8670) { decomp::BroLvl_tunisia_ScrEnt_GetTarget_GetEntArray_trigger_target(ctx); }
DECOMP_FUNC(004C0960) { decomp::BroLvl_tunisia_Event2RoofguyTraverse(ctx); }
DECOMP_FUNC(004C1970) { decomp::BroLvl_tunisia_Start_StukaFlyby_Etc(ctx); }
DECOMP_FUNC(004C1CE0) { decomp::BroLvl_tunisia_EndOn_SetHealth_targetname(ctx); }
DECOMP_FUNC(004C38C0) { decomp::BroLvl_tunisia_WaitTill_SetHealth_targetname(ctx); }
DECOMP_FUNC(004CE2D0) { decomp::Bro_tunisia3__FlakDamageTrigger(ctx); }
DECOMP_FUNC(004CEC40) { decomp::Bro_tunisia_flakgun__GuyPain(ctx); }
