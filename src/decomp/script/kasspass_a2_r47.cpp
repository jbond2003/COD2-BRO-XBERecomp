// script / KASSPASS mission section, agent 2 round 47: kasspass level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kasserine_pass_Event8Charge (00504780): calls the script interface's GScr_GetEntArray ("e8_charge"), the script interface's Scr_QueueNotify, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTillTimeout, the script interface's GScr_GetNode ("targetname", "e8_vic_ob_cover"), the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetNode ("targetname", "e8_kelly_ob_cover"), the script interface's GScr_SetGoalPosFromNode, the script interface's ScrSentient_SetFloat_18, the script interface's GScr_GetNode ("targetname", "e8_obryant_plant_node"), the script interface's GScr_SetGoalPosFromNode, Scr_WaitTillTimeout, Scr_Wait, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's Ent_ClearFlag400, the script interface's Ent_SetRefFlagEF, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrEnt_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, Scr_WaitTill, the script interface's GScr_GetNode ("targetname", "e8_obryant_cover_node"), the script interface's ScrSentient_SetFloat_18, the script interface's GScr_SetGoalPosFromNode, Scr_WaitTill, the script interface's GScr_GetEntArray ("archdoor"), the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_Delete, the script interface's GScr_PlaySound ("artillery_dirt"), the script interface's GScr_PlaySound ("building_explo"), the script interface's ScrEnt_GetOrigin, the script interface's GScr_RadiusDamage, Scr_Wait, the script interface's GScr_Delete, the script interface's GScr_GetEntArray ("e8_obstruction_clip"), the script interface's GScr_Delete, Scr_Wait, BroLvl_kasserine_pass_PlayDialogWithNotify_WaitTill_4F4900 ("KPA_E08L10_DEN_DamnItOBry"), Scr_Wait, the script interface's Scr_QueueNotify, the script interface's GScr_SetGoalEntity (3 times), BroScr_GetFriendlyChainNode ("deathbowl_entrance"), the script interface's GScr_SetGoalNode, Scr_Wait, the script interface's GScr_Delete (notify hashes 0xFFFFFFFF, 0xC3C7D4EB, 0x41200000, 0x41800000, 0x41A00000, 0x3F000000, 0x54E3B2B6, 0x42C80000, 0x41C80000, 0x43C80000, 0x43960000, 0x3DCCCCCD, 0x3F400000, 0xA5F87449, 0x40A00000); in an SEH frame, its script strings released
void BroLvl_kasserine_pass_Event8Charge(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00504780 push 0xFFFFFFFF
    Push(c, 0x347558u);  // 00504782 push 0x347558
    c.eax = R32(c.fs_base);  // 00504787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0050478D push eax
    W32(c.fs_base, c.esp);  // 0050478E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00504795 sub esp, 0x48
    Push(c, c.ebx);  // 00504798 push ebx
    Push(c, c.ebp);  // 00504799 push ebp
    Push(c, c.esi);  // 0050479A push esi
    Push(c, c.edi);  // 0050479B push edi
    Push(c, 0x800068u);  // 0050479C push 0x800068
    c.ecx = c.esp + 0x18u;  // 005047A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x005047AA);  // 005047A5 call 0x0011EB50
    Push(c, 0x0u);  // 005047AA push 0x00
    Push(c, 0x0u);  // 005047AC push 0x00
    Push(c, 0x0u);  // 005047AE push 0x00
    c.eax = c.esp + 0x20u;  // 005047B0 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 005047B4 push 0xD786B4C
    Push(c, c.eax);  // 005047B9 push eax
    W32(c.esp + 0x74u, 0x0u);  // 005047BA mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9221C4u), 0x005047C8);  // 005047C2 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 005047C8 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 005047CB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 005047CE lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 005047D2 mov ebp, eax
    W32(c.esp + 0x60u, c.edi);  // 005047D4 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x005047DD);  // 005047D8 call 0x0011D640
    c.eax = R32(0x921DBCu);  // 005047DD mov eax, [0x00921DBC]
    ua = c.eax;
    c.ecx = R32(0x8C860Cu);  // 005047E4 mov ecx, [0x008C860C]
    c.esi = R32(0x8C8600u);  // 005047EA mov esi, [0x008C8600]
    W32(c.esp + 0x20u, c.ecx);  // 005047F0 mov [esp+0x20], ecx
    if (ua != 0) {  // 005047F4 jz 0x005047FB
        c.eax = c.eax + 0x4u;  // 005047F6 add eax, 0x04
        goto loc_005047FD;  // 005047F9 jmp 0x005047FD
    }
    c.eax = 0u;  // 005047FB xor eax, eax
loc_005047FD:
    c.eax = R32(c.eax);  // 005047FD mov eax, [eax]
    Push(c, 0xC3C7D4EBu);  // 005047FF push 0xC3C7D4EB
    Push(c, c.eax);  // 00504804 push eax
    CallAt(c, R32(0x9221A4u), 0x0050480B);  // 00504805 call [0x009221A4]
    c.eax = R32(0x921DBCu);  // 0050480B mov eax, [0x00921DBC]
    c.esp = c.esp + 0x8u;  // 00504810 add esp, 0x08
    if (c.eax != 0) {  // 00504815 jz 0x0050481C
        c.eax = c.eax + 0x4u;  // 00504817 add eax, 0x04
        goto loc_0050481E;  // 0050481A jmp 0x0050481E
    }
    c.eax = 0u;  // 0050481C xor eax, eax
loc_0050481E:
    c.ebx = R32(c.eax);  // 0050481E mov ebx, [eax]
    Push(c, 0xCu);  // 00504820 push 0x0C
    CallAt(c, R32(0x922928u), 0x00504828);  // 00504822 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00504828 add esp, 0x04
    if (c.eax != 0) {  // 0050482D jz 0x00504841
        W32(c.eax, 0x7F5BA0u);  // 0050482F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4F6900u);  // 00504835 mov dword ptr [eax+0x04], 0x4F6900
        W32(c.eax + 0x8u, c.ebx);  // 0050483C mov [eax+0x08], ebx
        goto loc_00504843;  // 0050483F jmp 0x00504843
    }
    c.eax = 0u;  // 00504841 xor eax, eax
loc_00504843:
    Push(c, 0x0u);  // 00504843 push 0x00
    Push(c, c.eax);  // 00504845 push eax
    Push(c, c.ebx);  // 00504846 push ebx
    Push(c, 0x0u);  // 00504847 push 0x00
    Push(c, 0x0u);  // 00504849 push 0x00
    Push(c, 0x0u);  // 0050484B push 0x00
    CallAt(c, R32(0x92216Cu), 0x00504853);  // 0050484D call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00504853 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00504858 add esp, 0x18
    if (c.eax != 0) {  // 0050485D jz 0x00504864
        c.ecx = c.eax + 0x4u;  // 0050485F lea ecx, [eax+0x04]
        goto loc_00504866;  // 00504862 jmp 0x00504866
    }
    c.ecx = 0u;  // 00504864 xor ecx, ecx
loc_00504866:
    c.edx = R32(c.ecx);  // 00504866 mov edx, [ecx]
    c.eax = 0xBD18893Au;  // 00504868 mov eax, 0xBD18893A
    Push(c, 0x41200000u);  // 0050486D push 0x41200000
    Push(c, c.eax);  // 00504872 push eax
    Push(c, c.ecx);  // 00504873 push ecx
    c.eax = c.esp;  // 00504874 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00504876 mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0050487A mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x00504881);  // 0050487C call 0x0011E5E0
    c.esp = c.esp + 0xCu;  // 00504881 add esp, 0x0C
    Push(c, 0x82DDA8u);  // 00504884 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00504889 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00504892);  // 0050488D call 0x0011EB50
    c.ebx = 0x1u;  // 00504892 mov ebx, 0x01
    Push(c, 0x801124u);  // 00504897 push 0x801124
    c.ecx = c.esp + 0x1Cu;  // 0050489C lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, c.ebx);  // 005048A0 mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x005048A9);  // 005048A4 call 0x0011EB50
    Push(c, 0x0u);  // 005048A9 push 0x00
    Push(c, 0x0u);  // 005048AB push 0x00
    c.eax = c.esp + 0x24u;  // 005048AD lea eax, [esp+0x24]
    Push(c, c.eax);  // 005048B1 push eax
    c.ecx = c.esp + 0x24u;  // 005048B2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005048B6 push ecx
    W8(c.esp + 0x70u, uint8_t(0x2u));  // 005048B7 mov byte ptr [esp+0x70], 0x02
    CallAt(c, R32(0x9221CCu), 0x005048C2);  // 005048BC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005048C2 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 005048C7 mov [esp+0x14], eax
    if (ua == ub) {  // 005048CB jnz 0x005048D5
        W32(c.esp + 0x14u, 0x0u);  // 005048CD mov dword ptr [esp+0x14], 0x00
    }
    c.edx = R32(0x921DBCu);  // 005048D5 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 005048DB mov eax, [edx+0x974]
    c.ecx = c.esp + 0x14u;  // 005048E1 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 005048E5 push ecx
    Push(c, c.eax);  // 005048E6 push eax
    CallAt(c, R32(0x922688u), 0x005048ED);  // 005048E7 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 005048ED add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 005048F0 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 005048F4 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x005048FD);  // 005048F8 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005048FD lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00504901 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x0050490A);  // 00504905 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0050490A push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0050490F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00504918);  // 00504913 call 0x0011EB50
    c.ebx = 0x3u;  // 00504918 mov ebx, 0x03
    Push(c, 0x801110u);  // 0050491D push 0x801110
    c.ecx = c.esp + 0x1Cu;  // 00504922 lea ecx, [esp+0x1C]
    W32(c.esp + 0x64u, c.ebx);  // 00504926 mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x0050492F);  // 0050492A call 0x0011EB50
    Push(c, 0x0u);  // 0050492F push 0x00
    Push(c, 0x0u);  // 00504931 push 0x00
    c.edx = c.esp + 0x1Cu;  // 00504933 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00504937 push edx
    c.eax = c.esp + 0x24u;  // 00504938 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0050493C push eax
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 0050493D mov byte ptr [esp+0x70], 0x04
    CallAt(c, R32(0x9221CCu), 0x00504948);  // 00504942 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00504948 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, c.eax);  // 0050494D mov [esp+0x1C], eax
    if (ua == ub) {  // 00504951 jnz 0x0050495B
        W32(c.esp + 0x1Cu, 0x0u);  // 00504953 mov dword ptr [esp+0x1C], 0x00
    }
    c.ecx = R32(0x921DBCu);  // 0050495B mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x840u);  // 00504961 mov eax, [ecx+0x840]
    c.edx = c.esp + 0x1Cu;  // 00504967 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0050496B push edx
    Push(c, c.eax);  // 0050496C push eax
    CallAt(c, R32(0x922688u), 0x00504973);  // 0050496D call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00504973 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00504976 lea ecx, [esp+0x18]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 0050497A mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00504983);  // 0050497E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00504983 lea ecx, [esp+0x14]
    W32(c.esp + 0x60u, c.edi);  // 00504987 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504990);  // 0050498B call 0x0011D640
    c.eax = R32(0x921DBCu);  // 00504990 mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9E8u);  // 00504995 mov ecx, [eax+0x9E8]
    Push(c, 0x41800000u);  // 0050499B push 0x41800000
    Push(c, c.ecx);  // 005049A0 push ecx
    CallAt(c, R32(0x922DF4u), 0x005049A7);  // 005049A1 call [0x00922DF4]
    c.esp = c.esp + 0x8u;  // 005049A7 add esp, 0x08
    Push(c, 0x82DDA8u);  // 005049AA push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 005049AF lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x005049B8);  // 005049B3 call 0x0011EB50
    c.ebx = 0x5u;  // 005049B8 mov ebx, 0x05
    Push(c, 0x8010F8u);  // 005049BD push 0x8010F8
    c.ecx = c.esp + 0x20u;  // 005049C2 lea ecx, [esp+0x20]
    W32(c.esp + 0x64u, c.ebx);  // 005049C6 mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x005049CF);  // 005049CA call 0x0011EB50
    Push(c, 0x0u);  // 005049CF push 0x00
    Push(c, 0x0u);  // 005049D1 push 0x00
    c.edx = c.esp + 0x20u;  // 005049D3 lea edx, [esp+0x20]
    Push(c, c.edx);  // 005049D7 push edx
    c.eax = c.esp + 0x28u;  // 005049D8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 005049DC push eax
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 005049DD mov byte ptr [esp+0x70], 0x06
    CallAt(c, R32(0x9221CCu), 0x005049E8);  // 005049E2 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 005049E8 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x10u, c.eax);  // 005049ED mov [esp+0x10], eax
    if (ua == ub) {  // 005049F1 jnz 0x005049FB
        W32(c.esp + 0x10u, 0x0u);  // 005049F3 mov dword ptr [esp+0x10], 0x00
    }
    c.ecx = c.esp + 0x1Cu;  // 005049FB lea ecx, [esp+0x1C]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 005049FF mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00504A08);  // 00504A03 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00504A08 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.edi);  // 00504A0C mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504A15);  // 00504A10 call 0x0011D640
    c.ecx = R32(0x921DBCu);  // 00504A15 mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E8u);  // 00504A1B mov eax, [ecx+0x9E8]
    c.edx = c.esp + 0x10u;  // 00504A21 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00504A25 push edx
    Push(c, c.eax);  // 00504A26 push eax
    CallAt(c, R32(0x922688u), 0x00504A2D);  // 00504A27 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00504A2D add esp, 0x08
    c.eax = 0x32304Cu;  // 00504A30 mov eax, 0x32304C
    Push(c, 0x41A00000u);  // 00504A35 push 0x41A00000
    Push(c, c.eax);  // 00504A3A push eax
    Push(c, c.ecx);  // 00504A3B push ecx
    c.ecx = R32(0x921DBCu);  // 00504A3C mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 00504A42 mov edx, [ecx+0x9E8]
    c.eax = c.esp;  // 00504A48 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00504A4A mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00504A4E mov [eax], edx
    CallAt(c, 0x0011E5E0, 0x00504A55);  // 00504A50 call 0x0011E5E0
    Push(c, 0x3F000000u);  // 00504A55 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00504A5F);  // 00504A5A call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00504A5F mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9E8u);  // 00504A64 mov ecx, [eax+0x9E8]
    Push(c, c.ecx);  // 00504A6A push ecx
    c.edx = c.esp + 0x54u;  // 00504A6B lea edx, [esp+0x54]
    Push(c, c.edx);  // 00504A6F push edx
    CallAt(c, R32(0x922BA0u), 0x00504A76);  // 00504A70 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00504A76 mov ecx, [eax]
    W32(c.esp + 0x40u, c.ecx);  // 00504A78 mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504A7C mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00504A7F mov ecx, [0x00921DBC]
    W32(c.esp + 0x44u, c.edx);  // 00504A85 mov [esp+0x44], edx
    c.eax = R32(c.eax + 0x8u);  // 00504A89 mov eax, [eax+0x08]
    W32(c.esp + 0x48u, c.eax);  // 00504A8C mov [esp+0x48], eax
    c.edx = R32(c.ecx + 0x9E8u);  // 00504A90 mov edx, [ecx+0x9E8]
    Push(c, c.edx);  // 00504A96 push edx
    c.eax = c.esp + 0x68u;  // 00504A97 lea eax, [esp+0x68]
    Push(c, c.eax);  // 00504A9B push eax
    CallAt(c, R32(0x922B20u), 0x00504AA2);  // 00504A9C call [0x00922B20]
    c.ecx = R32(c.eax);  // 00504AA2 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00504AA4 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504AA8 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00504AAB mov ecx, [0x00921DBC]
    W32(c.esp + 0x58u, c.edx);  // 00504AB1 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00504AB5 mov eax, [eax+0x08]
    Push(c, c.esi);  // 00504AB8 push esi
    W32(c.esp + 0x60u, c.eax);  // 00504AB9 mov [esp+0x60], eax
    c.eax = R32(c.ecx + 0x9E8u);  // 00504ABD mov eax, [ecx+0x9E8]
    c.edx = c.esp + 0x4Cu;  // 00504AC3 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 00504AC7 push edx
    c.ecx = c.esp + 0x5Cu;  // 00504AC8 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 00504ACC push ecx
    Push(c, 0x54E3B2B6u);  // 00504ACD push 0x54E3B2B6
    Push(c, c.eax);  // 00504AD2 push eax
    CallAt(c, R32(0x9224C0u), 0x00504AD9);  // 00504AD3 call [0x009224C0]
    c.edx = R32(0x921DBCu);  // 00504AD9 mov edx, [0x00921DBC]
    c.esp = c.esp + 0x34u;  // 00504ADF add esp, 0x34
    c.eax = 0x54E3B2B6u;  // 00504AE2 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00504AE7 push eax
    Push(c, c.ecx);  // 00504AE8 push ecx
    c.ecx = R32(c.edx + 0x9E8u);  // 00504AE9 mov ecx, [edx+0x9E8]
    c.eax = c.esp;  // 00504AEF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00504AF1 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00504AF5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00504AFC);  // 00504AF7 call 0x0011E570
    Push(c, c.ebp);  // 00504AFC push ebp
    CallAt(c, R32(0x922564u), 0x00504B03);  // 00504AFD call [0x00922564]
    Push(c, 0x0u);  // 00504B03 push 0x00
    Push(c, c.ebp);  // 00504B05 push ebp
    CallAt(c, R32(0x922544u), 0x00504B0C);  // 00504B06 call [0x00922544]
    c.eax = R32(0x921DBCu);  // 00504B0C mov eax, [0x00921DBC]
    c.esp = c.esp + 0x14u;  // 00504B11 add esp, 0x14
    if (c.eax != 0) {  // 00504B16 jz 0x00504B1D
        c.eax = c.eax + 0x4u;  // 00504B18 add eax, 0x04
        goto loc_00504B1F;  // 00504B1B jmp 0x00504B1F
    }
    c.eax = 0u;  // 00504B1D xor eax, eax
loc_00504B1F:
    LoadSS(c, 0, R32(0x83ECE8u));  // 00504B1F movss xmm0, dword ptr [0x0083ECE8]
    c.ebx = R32(c.eax);  // 00504B27 mov ebx, [eax]
    Push(c, 0x14u);  // 00504B29 push 0x14
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00504B2B movss [esp+0x20], xmm0
    CallAt(c, R32(0x922928u), 0x00504B37);  // 00504B31 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00504B37 add esp, 0x04
    if (c.eax != 0) {  // 00504B3C jz 0x00504B5A
        c.edx = R32(c.esp + 0x1Cu);  // 00504B3E mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BFCu);  // 00504B42 mov dword ptr [eax], 0x7F4BFC
        W32(c.eax + 0x4u, 0x4EE480u);  // 00504B48 mov dword ptr [eax+0x04], 0x4EE480
        W32(c.eax + 0x8u, c.ebx);  // 00504B4F mov [eax+0x08], ebx
        W32(c.eax + 0xCu, c.edx);  // 00504B52 mov [eax+0x0C], edx
        W32(c.eax + 0x10u, c.ebp);  // 00504B55 mov [eax+0x10], ebp
        goto loc_00504B5C;  // 00504B58 jmp 0x00504B5C
    }
    c.eax = 0u;  // 00504B5A xor eax, eax
loc_00504B5C:
    Push(c, 0x0u);  // 00504B5C push 0x00
    Push(c, c.eax);  // 00504B5E push eax
    Push(c, c.ebx);  // 00504B5F push ebx
    Push(c, 0x0u);  // 00504B60 push 0x00
    Push(c, 0x0u);  // 00504B62 push 0x00
    Push(c, 0x0u);  // 00504B64 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00504B6C);  // 00504B66 call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00504B6C mov eax, [0x00921DBC]
    c.ecx = R32(c.eax + 0x9E8u);  // 00504B71 mov ecx, [eax+0x9E8]
    Push(c, c.ecx);  // 00504B77 push ecx
    c.edx = c.esp + 0x68u;  // 00504B78 lea edx, [esp+0x68]
    Push(c, c.edx);  // 00504B7C push edx
    CallAt(c, R32(0x922BA0u), 0x00504B83);  // 00504B7D call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00504B83 mov ecx, [eax]
    W32(c.esp + 0x54u, c.ecx);  // 00504B85 mov [esp+0x54], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504B89 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00504B8C mov ecx, [0x00921DBC]
    W32(c.esp + 0x58u, c.edx);  // 00504B92 mov [esp+0x58], edx
    c.eax = R32(c.eax + 0x8u);  // 00504B96 mov eax, [eax+0x08]
    W32(c.esp + 0x5Cu, c.eax);  // 00504B99 mov [esp+0x5C], eax
    c.edx = R32(c.ecx + 0x9E8u);  // 00504B9D mov edx, [ecx+0x9E8]
    Push(c, c.edx);  // 00504BA3 push edx
    c.eax = c.esp + 0x64u;  // 00504BA4 lea eax, [esp+0x64]
    Push(c, c.eax);  // 00504BA8 push eax
    CallAt(c, R32(0x922B20u), 0x00504BAF);  // 00504BA9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00504BAF mov ecx, [eax]
    W32(c.esp + 0x50u, c.ecx);  // 00504BB1 mov [esp+0x50], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504BB5 mov edx, [eax+0x04]
    c.ecx = R32(0x921DBCu);  // 00504BB8 mov ecx, [0x00921DBC]
    W32(c.esp + 0x54u, c.edx);  // 00504BBE mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 00504BC2 mov eax, [eax+0x08]
    c.edx = R32(c.esp + 0x48u);  // 00504BC5 mov edx, [esp+0x48]
    Push(c, c.edx);  // 00504BC9 push edx
    W32(c.esp + 0x5Cu, c.eax);  // 00504BCA mov [esp+0x5C], eax
    c.eax = R32(c.ecx + 0x9E8u);  // 00504BCE mov eax, [ecx+0x9E8]
    c.ecx = c.esp + 0x60u;  // 00504BD4 lea ecx, [esp+0x60]
    Push(c, c.ecx);  // 00504BD8 push ecx
    c.edx = c.esp + 0x58u;  // 00504BD9 lea edx, [esp+0x58]
    Push(c, c.edx);  // 00504BDD push edx
    Push(c, 0x54E3B2B6u);  // 00504BDE push 0x54E3B2B6
    Push(c, c.eax);  // 00504BE3 push eax
    CallAt(c, R32(0x9224C0u), 0x00504BEA);  // 00504BE4 call [0x009224C0]
    c.esp = c.esp + 0x3Cu;  // 00504BEA add esp, 0x3C
    c.eax = 0x54E3B2B6u;  // 00504BED mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 00504BF2 push eax
    Push(c, c.ecx);  // 00504BF3 push ecx
    c.ecx = R32(0x921DBCu);  // 00504BF4 mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x9E8u);  // 00504BFA mov edx, [ecx+0x9E8]
    c.eax = c.esp;  // 00504C00 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00504C02 mov [esp+0x24], esp
    W32(c.eax, c.edx);  // 00504C06 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00504C0D);  // 00504C08 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00504C0D add esp, 0x08
    Push(c, 0x82DDA8u);  // 00504C10 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 00504C15 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00504C1E);  // 00504C19 call 0x0011EB50
    c.ebx = 0x7u;  // 00504C1E mov ebx, 0x07
    Push(c, 0x8010E0u);  // 00504C23 push 0x8010E0
    c.ecx = c.esp + 0x20u;  // 00504C28 lea ecx, [esp+0x20]
    W32(c.esp + 0x64u, c.ebx);  // 00504C2C mov [esp+0x64], ebx
    CallAt(c, 0x0011EB50, 0x00504C35);  // 00504C30 call 0x0011EB50
    Push(c, 0x0u);  // 00504C35 push 0x00
    Push(c, 0x0u);  // 00504C37 push 0x00
    c.eax = c.esp + 0x20u;  // 00504C39 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00504C3D push eax
    c.ecx = c.esp + 0x28u;  // 00504C3E lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00504C42 push ecx
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 00504C43 mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x9221CCu), 0x00504C4E);  // 00504C48 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00504C4E add esp, 0x10
    if (c.eax == c.edi) {  // 00504C53 jnz 0x00504C57
        c.eax = 0u;  // 00504C55 xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 00504C57 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, c.eax);  // 00504C5B mov [esp+0x10], eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00504C5F mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011D640, 0x00504C68);  // 00504C63 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00504C68 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.edi);  // 00504C6C mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504C75);  // 00504C70 call 0x0011D640
    c.edx = R32(0x921DBCu);  // 00504C75 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 00504C7B mov eax, [edx+0x9E8]
    Push(c, 0x42C80000u);  // 00504C81 push 0x42C80000
    Push(c, c.eax);  // 00504C86 push eax
    CallAt(c, R32(0x922DF4u), 0x00504C8D);  // 00504C87 call [0x00922DF4]
    c.ecx = R32(0x921DBCu);  // 00504C8D mov ecx, [0x00921DBC]
    c.eax = R32(c.ecx + 0x9E8u);  // 00504C93 mov eax, [ecx+0x9E8]
    c.edx = c.esp + 0x18u;  // 00504C99 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00504C9D push edx
    Push(c, c.eax);  // 00504C9E push eax
    CallAt(c, R32(0x922688u), 0x00504CA5);  // 00504C9F call [0x00922688]
    c.eax = R32(0x921DBCu);  // 00504CA5 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 00504CAA add esp, 0x10
    if (c.eax != 0) {  // 00504CAF jz 0x00504CB6
        c.ecx = c.eax + 0x4u;  // 00504CB1 lea ecx, [eax+0x04]
        goto loc_00504CB8;  // 00504CB4 jmp 0x00504CB8
    }
    c.ecx = 0u;  // 00504CB6 xor ecx, ecx
loc_00504CB8:
    c.eax = 0x88CA23D0u;  // 00504CB8 mov eax, 0x88CA23D0
    Push(c, c.eax);  // 00504CBD push eax
    Push(c, c.ecx);  // 00504CBE push ecx
    c.ecx = R32(c.ecx);  // 00504CBF mov ecx, [ecx]
    c.eax = c.esp;  // 00504CC1 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00504CC3 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00504CC7 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00504CCE);  // 00504CC9 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00504CCE add esp, 0x08
    Push(c, 0x8010D4u);  // 00504CD1 push 0x8010D4
    c.ecx = c.esp + 0x20u;  // 00504CD6 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00504CDF);  // 00504CDA call 0x0011EB50
    Push(c, 0x0u);  // 00504CDF push 0x00
    Push(c, 0x0u);  // 00504CE1 push 0x00
    Push(c, 0x0u);  // 00504CE3 push 0x00
    c.edx = c.esp + 0x28u;  // 00504CE5 lea edx, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00504CE9 push 0xD786B4C
    Push(c, c.edx);  // 00504CEE push edx
    W32(c.esp + 0x74u, 0x9u);  // 00504CEF mov dword ptr [esp+0x74], 0x09
    CallAt(c, R32(0x9221C4u), 0x00504CFD);  // 00504CF7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00504CFD add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00504D00 lea ecx, [esp+0x1C]
    c.ebx = c.eax;  // 00504D04 mov ebx, eax
    W32(c.esp + 0x60u, c.edi);  // 00504D06 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504D0F);  // 00504D0A call 0x0011D640
    Push(c, 0x83AB88u);  // 00504D0F push 0x83AB88
    c.ecx = c.esp + 0x20u;  // 00504D14 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00504D1D);  // 00504D18 call 0x0011EB50
    c.eax = c.esp + 0x4Cu;  // 00504D1D lea eax, [esp+0x4C]
    Push(c, c.ebp);  // 00504D21 push ebp
    Push(c, c.eax);  // 00504D22 push eax
    W32(c.esp + 0x68u, 0xAu);  // 00504D23 mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x922B20u), 0x00504D31);  // 00504D2B call [0x00922B20]
    c.ecx = R32(c.eax);  // 00504D31 mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00504D33 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504D37 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00504D3A mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00504D3E mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00504D41 push 0x00
    c.ecx = c.esp + 0x40u;  // 00504D43 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00504D47 push ecx
    c.edx = c.esp + 0x2Cu;  // 00504D48 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00504D4C push edx
    W32(c.esp + 0x50u, c.eax);  // 00504D4D mov [esp+0x50], eax
    CallAt(c, R32(0x9222F0u), 0x00504D57);  // 00504D51 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00504D57 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00504D5A lea ecx, [esp+0x1C]
    c.esi = c.eax;  // 00504D5E mov esi, eax
    W32(c.esp + 0x60u, c.edi);  // 00504D60 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504D69);  // 00504D64 call 0x0011D640
    Push(c, c.ebp);  // 00504D69 push ebp
    CallAt(c, R32(0x922540u), 0x00504D70);  // 00504D6A call [0x00922540]
    c.esp = c.esp + 0x4u;  // 00504D70 add esp, 0x04
    Push(c, 0x7F7C7Cu);  // 00504D73 push 0x7F7C7C
    c.ecx = c.esp + 0x20u;  // 00504D78 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00504D81);  // 00504D7C call 0x0011EB50
    Push(c, 0x0u);  // 00504D81 push 0x00
    Push(c, 0x0u);  // 00504D83 push 0x00
    Push(c, 0x0u);  // 00504D85 push 0x00
    c.eax = c.esp + 0x28u;  // 00504D87 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00504D8B push eax
    Push(c, c.esi);  // 00504D8C push esi
    W32(c.esp + 0x74u, 0xBu);  // 00504D8D mov dword ptr [esp+0x74], 0x0B
    CallAt(c, R32(0x9221DCu), 0x00504D9B);  // 00504D95 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00504D9B add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00504D9E lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00504DA2 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504DAB);  // 00504DA6 call 0x0011D640
    Push(c, 0x7FD504u);  // 00504DAB push 0x7FD504
    c.ecx = c.esp + 0x20u;  // 00504DB0 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00504DB9);  // 00504DB4 call 0x0011EB50
    Push(c, 0x0u);  // 00504DB9 push 0x00
    Push(c, 0x0u);  // 00504DBB push 0x00
    Push(c, 0x0u);  // 00504DBD push 0x00
    c.ecx = c.esp + 0x28u;  // 00504DBF lea ecx, [esp+0x28]
    W32(c.esp + 0x6Cu, 0xCu);  // 00504DC3 mov dword ptr [esp+0x6C], 0x0C
    Push(c, c.ecx);  // 00504DCB push ecx
    Push(c, c.esi);  // 00504DCC push esi
    CallAt(c, R32(0x9221DCu), 0x00504DD3);  // 00504DCD call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00504DD3 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00504DD6 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.edi);  // 00504DDA mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504DE3);  // 00504DDE call 0x0011D640
    c.edx = c.esp + 0x4Cu;  // 00504DE3 lea edx, [esp+0x4C]
    Push(c, c.esi);  // 00504DE7 push esi
    Push(c, c.edx);  // 00504DE8 push edx
    CallAt(c, R32(0x922B20u), 0x00504DEF);  // 00504DE9 call [0x00922B20]
    c.ecx = R32(c.eax);  // 00504DEF mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00504DF1 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00504DF5 mov edx, [eax+0x04]
    Push(c, 0x41C80000u);  // 00504DF8 push 0x41C80000
    Push(c, 0x43C80000u);  // 00504DFD push 0x43C80000
    W32(c.esp + 0x48u, c.edx);  // 00504E02 mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 00504E06 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 00504E09 lea ecx, [esp+0x44]
    Push(c, 0x43960000u);  // 00504E0D push 0x43960000
    Push(c, c.ecx);  // 00504E12 push ecx
    W32(c.esp + 0x54u, c.eax);  // 00504E13 mov [esp+0x54], eax
    CallAt(c, R32(0x922428u), 0x00504E1D);  // 00504E17 call [0x00922428]
    Push(c, 0x3DCCCCCDu);  // 00504E1D push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00504E27);  // 00504E22 call 0x0011E4F0
    Push(c, c.ebx);  // 00504E27 push ebx
    CallAt(c, R32(0x922540u), 0x00504E2E);  // 00504E28 call [0x00922540]
    c.esp = c.esp + 0x20u;  // 00504E2E add esp, 0x20
    Push(c, 0x8010C0u);  // 00504E31 push 0x8010C0
    c.ecx = c.esp + 0x24u;  // 00504E36 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x00504E3F);  // 00504E3A call 0x0011EB50
    Push(c, 0x0u);  // 00504E3F push 0x00
    Push(c, 0x0u);  // 00504E41 push 0x00
    Push(c, 0x0u);  // 00504E43 push 0x00
    c.edx = c.esp + 0x2Cu;  // 00504E45 lea edx, [esp+0x2C]
    Push(c, 0xD786B4Cu);  // 00504E49 push 0xD786B4C
    Push(c, c.edx);  // 00504E4E push edx
    W32(c.esp + 0x74u, 0xDu);  // 00504E4F mov dword ptr [esp+0x74], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00504E5D);  // 00504E57 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00504E5D add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 00504E60 lea ecx, [esp+0x20]
    c.ebx = c.eax;  // 00504E64 mov ebx, eax
    W32(c.esp + 0x60u, c.edi);  // 00504E66 mov [esp+0x60], edi
    CallAt(c, 0x0011D640, 0x00504E6F);  // 00504E6A call 0x0011D640
    Push(c, c.ebx);  // 00504E6F push ebx
    CallAt(c, R32(0x922540u), 0x00504E76);  // 00504E70 call [0x00922540]
    Push(c, 0x3F400000u);  // 00504E76 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x00504E80);  // 00504E7B call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00504E80 add esp, 0x04
    W32(c.esp + 0x20u, c.esp);  // 00504E83 mov [esp+0x20], esp
    c.eax = c.esp;  // 00504E87 mov eax, esp
    Push(c, c.ecx);  // 00504E89 push ecx
    c.ecx = c.esp;  // 00504E8A mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00504E8C mov [esp+0x24], esp
    Push(c, 0x8010A4u);  // 00504E90 push 0x8010A4
    W8(c.eax, uint8_t(0x0u));  // 00504E95 mov byte ptr [eax], 0x00
    CallAt(c, 0x0011EB50, 0x00504E9D);  // 00504E98 call 0x0011EB50
    Push(c, c.ecx);  // 00504E9D push ecx
    c.ecx = R32(0x921DBCu);  // 00504E9E mov ecx, [0x00921DBC]
    c.edx = R32(c.ecx + 0x974u);  // 00504EA4 mov edx, [ecx+0x974]
    c.eax = c.esp;  // 00504EAA mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00504EAC mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 00504EB0 mov [eax], edx
    CallAt(c, 0x004F4900, 0x00504EB7);  // 00504EB2 call 0x004F4900
    Push(c, 0x3DCCCCCDu);  // 00504EB7 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00504EC1);  // 00504EBC call 0x0011E4F0
    c.eax = R32(0x921DBCu);  // 00504EC1 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x10u;  // 00504EC6 add esp, 0x10
    if (c.eax != 0) {  // 00504ECB jz 0x00504ED2
        c.eax = c.eax + 0x4u;  // 00504ECD add eax, 0x04
        goto loc_00504ED4;  // 00504ED0 jmp 0x00504ED4
    }
    c.eax = 0u;  // 00504ED2 xor eax, eax
loc_00504ED4:
    c.eax = R32(c.eax);  // 00504ED4 mov eax, [eax]
    Push(c, 0xA5F87449u);  // 00504ED6 push 0xA5F87449
    Push(c, c.eax);  // 00504EDB push eax
    CallAt(c, R32(0x9221A4u), 0x00504EE2);  // 00504EDC call [0x009221A4]
    c.ecx = R32(0x921DD0u);  // 00504EE2 mov ecx, [0x00921DD0]
    c.edx = R32(0x921DBCu);  // 00504EE8 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x9E8u);  // 00504EEE mov eax, [edx+0x9E8]
    Push(c, c.ecx);  // 00504EF4 push ecx
    Push(c, c.eax);  // 00504EF5 push eax
    CallAt(c, R32(0x92268Cu), 0x00504EFC);  // 00504EF6 call [0x0092268C]
    c.ecx = R32(0x921DD0u);  // 00504EFC mov ecx, [0x00921DD0]
    c.edx = R32(0x921DBCu);  // 00504F02 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x840u);  // 00504F08 mov eax, [edx+0x840]
    Push(c, c.ecx);  // 00504F0E push ecx
    Push(c, c.eax);  // 00504F0F push eax
    CallAt(c, R32(0x92268Cu), 0x00504F16);  // 00504F10 call [0x0092268C]
    c.ecx = R32(0x921DD0u);  // 00504F16 mov ecx, [0x00921DD0]
    c.edx = R32(0x921DBCu);  // 00504F1C mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x974u);  // 00504F22 mov eax, [edx+0x974]
    Push(c, c.ecx);  // 00504F28 push ecx
    Push(c, c.eax);  // 00504F29 push eax
    CallAt(c, R32(0x92268Cu), 0x00504F30);  // 00504F2A call [0x0092268C]
    c.esp = c.esp + 0x1Cu;  // 00504F30 add esp, 0x1C
    c.ecx = c.esp;  // 00504F33 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00504F35 mov [esp+0x20], esp
    Push(c, 0x801090u);  // 00504F39 push 0x801090
    CallAt(c, 0x0011EB50, 0x00504F43);  // 00504F3E call 0x0011EB50
    c.ecx = c.esp + 0x28u;  // 00504F43 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00504F47 push ecx
    CallAt(c, 0x001AA3B0, 0x00504F4D);  // 00504F48 call 0x001AA3B0
    c.eax = R32(0x921DD0u);  // 00504F4D mov eax, [0x00921DD0]
    c.edx = c.esp + 0x2Cu;  // 00504F52 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 00504F56 push edx
    Push(c, c.eax);  // 00504F57 push eax
    CallAt(c, R32(0x922618u), 0x00504F5E);  // 00504F58 call [0x00922618]
    Push(c, 0x40A00000u);  // 00504F5E push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00504F68);  // 00504F63 call 0x0011E4F0
    Push(c, c.esi);  // 00504F68 push esi
    CallAt(c, R32(0x922540u), 0x00504F6F);  // 00504F69 call [0x00922540]
    c.ecx = R32(c.esp + 0x70u);  // 00504F6F mov ecx, [esp+0x70]
    c.esp = c.esp + 0x18u;  // 00504F73 add esp, 0x18
    c.edi = Pop(c);  // 00504F76 pop edi
    c.esi = Pop(c);  // 00504F77 pop esi
    c.ebp = Pop(c);  // 00504F78 pop ebp
    W32(c.fs_base, c.ecx);  // 00504F79 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00504F80 pop ebx
    c.esp = c.esp + 0x54u;  // 00504F81 add esp, 0x54
    return Ret(c);  // 00504F84 ret
}

// BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc_527E60 (00527E60): calls the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, BroLvl_kasspass_LoadVehicleSets, the script interface's GScr_GetEntArray ("skiptoevent7_playerstart"), BroLvl_kasserine_pass_Wait_4EBAF0, the script interface's GScr_GetNode ("targetname", "molloy1947"), the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, the script interface's GScr_ActorTryTeleport, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, ScrWait_NotifyName ("done_spawning_engineers"), ScrCall_ScrPathNode_GetTarget, ScrCall_ScrPathNode_GetTarget ("targetname"), the script interface's GScr_GetNode, the script interface's ScrPathNode_GetAngles, the script interface's ScrPathNode_GetOrigin, DynArray_Resize, the script interface's GScr_ActorTryTeleport, DynArray_Resize, the script interface's GScr_SetGoalPosFromNode, the script interface's GScr_GetEntArray ("the_springfield"), the script interface's Ent_ClearFlag400, DynArray_ReserveString_PROLOGUE, the script interface's GScr_FindZone, the script interface's GameApi_SetFloat34AndBump, Scr_WaitOnObject, Scr_Wait, the script interface's GScr_Spawn ("script_origin"), the script interface's GScr_GetVehicleNode ("targetname", "jeep_crap"), the script interface's ScrVehNode_GetAngles ("willyjeep", "sniper_jeep", "v_willysjeep_desert"), the script interface's ScrVehNode_GetOrigin, the script interface's GScr_SpawnVehicle, Scr_Wait, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_Wait, the script interface's Vehicle_MakeUsable, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; sets to 1 the byte +0x5C of an object it holds (the level object for a notify); threads of BroLvl_kasserine_pass_Event4SpawnEngineers, BroScr_WillyJeepSetup; in an SEH frame, its script strings released
void BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc_527E60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00527E60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00527E66 push 0xFFFFFFFF
    Push(c, 0x348EAFu);  // 00527E68 push 0x348EAF
    Push(c, c.eax);  // 00527E6D push eax
    W32(c.fs_base, c.esp);  // 00527E6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 00527E75 sub esp, 0x44
    Push(c, c.ebx);  // 00527E78 push ebx
    Push(c, c.ebp);  // 00527E79 push ebp
    Push(c, c.esi);  // 00527E7A push esi
    Push(c, c.edi);  // 00527E7B push edi
    Push(c, 0xCu);  // 00527E7C push 0x0C
    CallAt(c, R32(0x922928u), 0x00527E84);  // 00527E7E call [0x00922928]
    c.ebp = R32(c.esp + 0x68u);  // 00527E84 mov ebp, [esp+0x68]
    c.ebx = 0u;  // 00527E88 xor ebx, ebx
    c.esp = c.esp + 0x4u;  // 00527E8A add esp, 0x04
    if (c.eax != c.ebx) {  // 00527E8F jz 0x00527EA3
        W32(c.eax, 0x7F5BA0u);  // 00527E91 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EB7D0u);  // 00527E97 mov dword ptr [eax+0x04], 0x4EB7D0
        W32(c.eax + 0x8u, c.ebp);  // 00527E9E mov [eax+0x08], ebp
        goto loc_00527EA5;  // 00527EA1 jmp 0x00527EA5
    }
    c.eax = 0u;  // 00527EA3 xor eax, eax
loc_00527EA5:
    Push(c, c.ebx);  // 00527EA5 push ebx
    Push(c, c.eax);  // 00527EA6 push eax
    Push(c, c.ebp);  // 00527EA7 push ebp
    Push(c, c.ebx);  // 00527EA8 push ebx
    Push(c, c.ebx);  // 00527EA9 push ebx
    Push(c, c.ebx);  // 00527EAA push ebx
    CallAt(c, R32(0x92216Cu), 0x00527EB1);  // 00527EAB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00527EB1 add esp, 0x18
    W32(c.esp + 0x14u, c.ebx);  // 00527EB4 mov [esp+0x14], ebx
    CallAt(c, 0x004FB580, 0x00527EBD);  // 00527EB8 call 0x004FB580
    Push(c, 0x8021C0u);  // 00527EBD push 0x8021C0
    c.ecx = c.esp + 0x1Cu;  // 00527EC2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00527ECB);  // 00527EC6 call 0x0011EB50
    Push(c, c.ebx);  // 00527ECB push ebx
    Push(c, c.ebx);  // 00527ECC push ebx
    Push(c, c.ebx);  // 00527ECD push ebx
    c.eax = c.esp + 0x24u;  // 00527ECE lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00527ED2 push 0xD786B4C
    Push(c, c.eax);  // 00527ED7 push eax
    W32(c.esp + 0x70u, c.ebx);  // 00527ED8 mov [esp+0x70], ebx
    CallAt(c, R32(0x9221C4u), 0x00527EE2);  // 00527EDC call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 00527EE2 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00527EE5 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00527EE8 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 00527EEC mov esi, eax
    W32(c.esp + 0x5Cu, c.edi);  // 00527EEE mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00527EF7);  // 00527EF2 call 0x0011D640
    Push(c, c.ecx);  // 00527EF7 push ecx
    c.eax = c.esp;  // 00527EF8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00527EFA mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00527EFE mov [eax], esi
    CallAt(c, 0x004EBAF0, 0x00527F05);  // 00527F00 call 0x004EBAF0
    c.esp = c.esp + 0x4u;  // 00527F05 add esp, 0x04
    Push(c, 0x82DDA8u);  // 00527F08 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 00527F0D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00527F16);  // 00527F11 call 0x0011EB50
    Push(c, 0x801E80u);  // 00527F16 push 0x801E80
    c.ecx = c.esp + 0x1Cu;  // 00527F1B lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, 0x1u);  // 00527F1F mov dword ptr [esp+0x60], 0x01
    CallAt(c, 0x0011EB50, 0x00527F2C);  // 00527F27 call 0x0011EB50
    Push(c, c.ebx);  // 00527F2C push ebx
    Push(c, c.ebx);  // 00527F2D push ebx
    c.ecx = c.esp + 0x24u;  // 00527F2E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00527F32 push ecx
    c.edx = c.esp + 0x24u;  // 00527F33 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00527F37 push edx
    W8(c.esp + 0x6Cu, uint8_t(0x2u));  // 00527F38 mov byte ptr [esp+0x6C], 0x02
    CallAt(c, R32(0x9221CCu), 0x00527F43);  // 00527F3D call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00527F43 add esp, 0x10
    if (c.eax == c.edi) c.eax = c.ebx;  // 00527F46 cmp eax, edi; 00527F48 cmovz eax, ebx
    c.ecx = c.esp + 0x18u;  // 00527F4B lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 00527F4F mov [esp+0x14], eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00527F53 mov byte ptr [esp+0x5C], 0x01
    CallAt(c, 0x0011D640, 0x00527F5D);  // 00527F58 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00527F5D lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.edi);  // 00527F61 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00527F6A);  // 00527F65 call 0x0011D640
    c.eax = R32(c.esp + 0x14u);  // 00527F6A mov eax, [esp+0x14]
    Push(c, c.eax);  // 00527F6E push eax
    c.ecx = c.esp + 0x40u;  // 00527F6F lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00527F73 push ecx
    CallAt(c, R32(0x922AC0u), 0x00527F7A);  // 00527F74 call [0x00922AC0]
    c.edx = R32(c.eax);  // 00527F7A mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 00527F7C mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 00527F80 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 00527F83 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 00527F87 mov edx, [eax+0x08]
    c.eax = R32(c.esp + 0x1Cu);  // 00527F8A mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00527F8E push eax
    c.ecx = c.esp + 0x54u;  // 00527F8F lea ecx, [esp+0x54]
    Push(c, c.ecx);  // 00527F93 push ecx
    W32(c.esp + 0x3Cu, c.edx);  // 00527F94 mov [esp+0x3C], edx
    CallAt(c, R32(0x922AB8u), 0x00527F9E);  // 00527F98 call [0x00922AB8]
    c.edx = R32(c.eax);  // 00527F9E mov edx, [eax]
    W32(c.esp + 0x40u, c.edx);  // 00527FA0 mov [esp+0x40], edx
    c.ecx = R32(c.eax + 0x4u);  // 00527FA4 mov ecx, [eax+0x04]
    W32(c.esp + 0x44u, c.ecx);  // 00527FA7 mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x8u);  // 00527FAB mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 00527FAE mov eax, [0x00921DBC]
    Push(c, 0x1u);  // 00527FB3 push 0x01
    W32(c.esp + 0x4Cu, c.edx);  // 00527FB5 mov [esp+0x4C], edx
    c.eax = R32(c.eax + 0x974u);  // 00527FB9 mov eax, [eax+0x974]
    c.ecx = c.esp + 0x38u;  // 00527FBF lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 00527FC3 push ecx
    c.edx = c.esp + 0x48u;  // 00527FC4 lea edx, [esp+0x48]
    Push(c, c.edx);  // 00527FC8 push edx
    Push(c, c.eax);  // 00527FC9 push eax
    CallAt(c, R32(0x9226F8u), 0x00527FD0);  // 00527FCA call [0x009226F8]
    c.eax = R32(0x921DBCu);  // 00527FD0 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x20u;  // 00527FD5 add esp, 0x20
    if (c.eax != c.ebx) {  // 00527FDA jz 0x00527FE1
        c.eax = c.eax + 0x4u;  // 00527FDC add eax, 0x04
        goto loc_00527FE3;  // 00527FDF jmp 0x00527FE3
    }
    c.eax = 0u;  // 00527FE1 xor eax, eax
loc_00527FE3:
    c.esi = R32(c.eax);  // 00527FE3 mov esi, [eax]
    Push(c, 0xCu);  // 00527FE5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00527FED);  // 00527FE7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00527FED add esp, 0x04
    if (c.eax != c.ebx) {  // 00527FF2 jz 0x00528006
        W32(c.eax, 0x7F5BA0u);  // 00527FF4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x501DD0u);  // 00527FFA mov dword ptr [eax+0x04], 0x501DD0
        W32(c.eax + 0x8u, c.esi);  // 00528001 mov [eax+0x08], esi
        goto loc_00528008;  // 00528004 jmp 0x00528008
    }
    c.eax = 0u;  // 00528006 xor eax, eax
loc_00528008:
    Push(c, c.ebx);  // 00528008 push ebx
    Push(c, c.eax);  // 00528009 push eax
    Push(c, c.esi);  // 0052800A push esi
    Push(c, c.ebx);  // 0052800B push ebx
    Push(c, c.ebx);  // 0052800C push ebx
    Push(c, c.ebx);  // 0052800D push ebx
    CallAt(c, R32(0x92216Cu), 0x00528014);  // 0052800E call [0x0092216C]
    c.eax = R32(0x921DBCu);  // 00528014 mov eax, [0x00921DBC]
    c.esp = c.esp + 0x18u;  // 00528019 add esp, 0x18
    if (c.eax != c.ebx) {  // 0052801E jz 0x00528025
        c.ecx = c.eax + 0x4u;  // 00528020 lea ecx, [eax+0x04]
        goto loc_00528027;  // 00528023 jmp 0x00528027
    }
    c.ecx = 0u;  // 00528025 xor ecx, ecx
loc_00528027:
    Push(c, 0x800D74u);  // 00528027 push 0x800D74
    Push(c, c.ecx);  // 0052802C push ecx
    c.ecx = R32(c.ecx);  // 0052802D mov ecx, [ecx]
    c.eax = c.esp;  // 0052802F mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00528031 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00528035 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0052803C);  // 00528037 call 0x0011E750
    c.edx = R32(0x921DBCu);  // 0052803C mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x868u);  // 00528042 mov eax, [edx+0x868]
    c.ecx = 0u;  // 00528048 xor ecx, ecx
    c.esp = c.esp + 0x8u;  // 0052804A add esp, 0x08
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0052804F setnle cl
    c.eax = c.ecx;  // 00528052 mov eax, ecx
    if (c.eax == c.ebx) goto loc_005281D4;  // 00528056 jz 0x005281D4
    c.esi = 0x1u;  // 0052805C mov esi, 0x01
loc_00528061:
    c.edx = c.esp + 0x18u;  // 00528061 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00528065 push edx
    c.ecx = c.esp + 0x18u;  // 00528066 lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0052806F);  // 0052806A call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x18u;  // 00528072 lea ecx, [esp+0x18]
    W8(c.esp + 0x13u, uint8_t((ua != ub) ? 1u : 0u));  // 00528076 setnz byte ptr [esp+0x13]
    CallAt(c, 0x0011D640, 0x00528080);  // 0052807B call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 00528080 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) != 0) {  // 00528086 jz 0x005280E9
        Push(c, 0x82DDA8u);  // 00528088 push 0x82DDA8
        c.ecx = c.esp + 0x20u;  // 0052808D lea ecx, [esp+0x20]
        CallAt(c, 0x0011EB50, 0x00528096);  // 00528091 call 0x0011EB50
        c.eax = c.esp + 0x20u;  // 00528096 lea eax, [esp+0x20]
        Push(c, c.eax);  // 0052809A push eax
        c.ecx = c.esp + 0x18u;  // 0052809B lea ecx, [esp+0x18]
        W32(c.esp + 0x60u, 0x3u);  // 0052809F mov dword ptr [esp+0x60], 0x03
        CallAt(c, 0x00119A80, 0x005280AC);  // 005280A7 call 0x00119A80
        Push(c, 0x0u);  // 005280AC push 0x00
        Push(c, 0x0u);  // 005280AE push 0x00
        c.ecx = c.esp + 0x24u;  // 005280B0 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 005280B4 push ecx
        Push(c, c.eax);  // 005280B5 push eax
        W8(c.esp + 0x6Cu, uint8_t(0x4u));  // 005280B6 mov byte ptr [esp+0x6C], 0x04
        CallAt(c, R32(0x9221CCu), 0x005280C1);  // 005280BB call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 005280C1 add esp, 0x10
        if (c.eax == c.edi) {  // 005280C6 jnz 0x005280CA
            c.eax = 0u;  // 005280C8 xor eax, eax
        }
        c.ecx = c.esp + 0x20u;  // 005280CA lea ecx, [esp+0x20]
        W32(c.esp + 0x14u, c.eax);  // 005280CE mov [esp+0x14], eax
        W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 005280D2 mov byte ptr [esp+0x5C], 0x03
        CallAt(c, 0x0011D640, 0x005280DC);  // 005280D7 call 0x0011D640
        c.ecx = c.esp + 0x1Cu;  // 005280DC lea ecx, [esp+0x1C]
        W32(c.esp + 0x5Cu, c.edi);  // 005280E0 mov [esp+0x5C], edi
        CallAt(c, 0x0011D640, 0x005280E9);  // 005280E4 call 0x0011D640
    }
    c.edx = R32(c.esp + 0x14u);  // 005280E9 mov edx, [esp+0x14]
    Push(c, c.edx);  // 005280ED push edx
    c.eax = c.esp + 0x4Cu;  // 005280EE lea eax, [esp+0x4C]
    Push(c, c.eax);  // 005280F2 push eax
    CallAt(c, R32(0x922AC0u), 0x005280F9);  // 005280F3 call [0x00922AC0]
    c.ecx = R32(c.eax);  // 005280F9 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 005280FB mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 005280FF mov edx, [eax+0x04]
    c.ecx = R32(c.esp + 0x1Cu);  // 00528102 mov ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, c.edx);  // 00528106 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0052810A mov eax, [eax+0x08]
    Push(c, c.ecx);  // 0052810D push ecx
    c.edx = c.esp + 0x48u;  // 0052810E lea edx, [esp+0x48]
    Push(c, c.edx);  // 00528112 push edx
    W32(c.esp + 0x48u, c.eax);  // 00528113 mov [esp+0x48], eax
    CallAt(c, R32(0x922AB8u), 0x0052811D);  // 00528117 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0052811D mov ecx, [eax]
    c.edi = R32(0x921DBCu);  // 0052811F mov edi, [0x00921DBC]
    W32(c.esp + 0x34u, c.ecx);  // 00528125 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 00528129 mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 0052812C mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 00528130 mov eax, [eax+0x08]
    c.edi = c.edi + 0x860u;  // 00528133 add edi, 0x860
    W32(c.esp + 0x3Cu, c.eax);  // 00528139 mov [esp+0x3C], eax
    c.eax = R32(c.edi + 0x8u);  // 0052813D mov eax, [edi+0x08]
    c.ebp = c.esi - 0x1u;  // 00528140 lea ebp, [esi-0x01]
    c.esp = c.esp + 0x10u;  // 00528143 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00528148 jb 0x00528156
        c.ecx = c.esi + 0x3u;  // 0052814A lea ecx, [esi+0x03]
        Push(c, c.ecx);  // 0052814D push ecx
        Push(c, c.esi);  // 0052814E push esi
        c.ecx = c.edi;  // 0052814F mov ecx, edi
        CallAt(c, 0x00015A90, 0x00528156);  // 00528151 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00528156 mov eax, [edi]
    Push(c, 0x1u);  // 00528158 push 0x01
    c.edx = c.esp + 0x34u;  // 0052815A lea edx, [esp+0x34]
    Push(c, c.edx);  // 0052815E push edx
    c.eax = c.eax + c.ebx;  // 0052815F add eax, ebx
    c.eax = R32(c.eax);  // 00528161 mov eax, [eax]
    c.ecx = c.esp + 0x2Cu;  // 00528163 lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00528167 push ecx
    Push(c, c.eax);  // 00528168 push eax
    CallAt(c, R32(0x9226F8u), 0x0052816F);  // 00528169 call [0x009226F8]
    c.edi = R32(0x921DBCu);  // 0052816F mov edi, [0x00921DBC]
    c.eax = R32(c.edi + 0x868u);  // 00528175 mov eax, [edi+0x868]
    c.edi = c.edi + 0x860u;  // 0052817B add edi, 0x860
    c.esp = c.esp + 0x10u;  // 00528181 add esp, 0x10
    if (c.ebp >= c.eax) {  // 00528186 jb 0x00528194
        c.edx = c.esi + 0x3u;  // 00528188 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0052818B push edx
        Push(c, c.esi);  // 0052818C push esi
        c.ecx = c.edi;  // 0052818D mov ecx, edi
        CallAt(c, 0x00015A90, 0x00528194);  // 0052818F call 0x00015A90
    }
    c.eax = R32(c.edi);  // 00528194 mov eax, [edi]
    c.eax = c.eax + c.ebx;  // 00528196 add eax, ebx
    c.eax = R32(c.eax);  // 00528198 mov eax, [eax]
    c.ecx = c.esp + 0x14u;  // 0052819A lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0052819E push ecx
    Push(c, c.eax);  // 0052819F push eax
    CallAt(c, R32(0x922688u), 0x005281A6);  // 005281A0 call [0x00922688]
    c.edx = R32(0x921DBCu);  // 005281A6 mov edx, [0x00921DBC]
    c.eax = R32(c.edx + 0x868u);  // 005281AC mov eax, [edx+0x868]
    c.esp = c.esp + 0x8u;  // 005281B2 add esp, 0x08
    c.esi = c.esi + 1u;  // 005281B5 inc esi
    c.edx = 0u;  // 005281B6 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 005281B8 add ebx, 0x04
    c.ecx = c.esi - 0x1u;  // 005281BB lea ecx, [esi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 005281C0 setl dl
    c.edi = c.edi | 0xFFFFFFFFu;  // 005281C3 or edi, 0xFFFFFFFF
    c.eax = c.edx;  // 005281C6 mov eax, edx
    if (c.eax != 0) goto loc_00528061;  // 005281CA jnz 0x00528061
    c.ebp = R32(c.esp + 0x64u);  // 005281D0 mov ebp, [esp+0x64]
loc_005281D4:
    Push(c, 0x8014C8u);  // 005281D4 push 0x8014C8
    c.ecx = c.esp + 0x68u;  // 005281D9 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x005281E2);  // 005281DD call 0x0011EB50
    Push(c, 0x0u);  // 005281E2 push 0x00
    Push(c, 0x0u);  // 005281E4 push 0x00
    Push(c, 0x0u);  // 005281E6 push 0x00
    c.eax = c.esp + 0x70u;  // 005281E8 lea eax, [esp+0x70]
    Push(c, 0xD786B4Cu);  // 005281EC push 0xD786B4C
    Push(c, c.eax);  // 005281F1 push eax
    W32(c.esp + 0x70u, 0x5u);  // 005281F2 mov dword ptr [esp+0x70], 0x05
    CallAt(c, R32(0x9221C4u), 0x00528200);  // 005281FA call [0x009221C4]
    Push(c, c.eax);  // 00528200 push eax
    CallAt(c, R32(0x922564u), 0x00528207);  // 00528201 call [0x00922564]
    c.esp = c.esp + 0x18u;  // 00528207 add esp, 0x18
    c.ecx = c.esp + 0x64u;  // 0052820A lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.edi);  // 0052820E mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00528217);  // 00528212 call 0x0011D640
    c.esi = R32(0x921DBCu);  // 00528217 mov esi, [0x00921DBC]
    c.eax = R32(c.esi + 0x9B0u);  // 0052821D mov eax, [esi+0x9B0]
    c.esi = c.esi + 0x9A8u;  // 00528223 add esi, 0x9A8
    if (c.eax <= 0x2u) {  // 0052822C jnbe 0x00528239
        Push(c, 0x6u);  // 0052822E push 0x06
        Push(c, 0x3u);  // 00528230 push 0x03
        c.ecx = c.esi;  // 00528232 mov ecx, esi
        CallAt(c, 0x0045C2E0, 0x00528239);  // 00528234 call 0x0045C2E0
    }
    c.eax = R32(c.esi);  // 00528239 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 0052823B add eax, 0x08
    Push(c, c.eax);  // 0052823E push eax
    CallAt(c, R32(0x922494u), 0x00528245);  // 0052823F call [0x00922494]
    c.esi = c.eax;  // 00528245 mov esi, eax
    Push(c, 0x0u);  // 00528247 push 0x00
    Push(c, c.esi);  // 00528249 push esi
    CallAt(c, R32(0x9224A4u), 0x00528250);  // 0052824A call [0x009224A4]
    Push(c, c.esi);  // 00528250 push esi
    CallAt(c, 0x0011E780, 0x00528256);  // 00528251 call 0x0011E780
    c.ecx = R32(0x921DBCu);  // 00528256 mov ecx, [0x00921DBC]
    Push(c, 0x0u);  // 0052825C push 0x00
    W32(c.ecx + 0x844u, c.esi);  // 0052825E mov [ecx+0x844], esi
    CallAt(c, 0x0011E4F0, 0x00528269);  // 00528264 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 00528269 add esp, 0x14
    Push(c, 0x83AB88u);  // 0052826C push 0x83AB88
    c.ecx = c.esp + 0x68u;  // 00528271 lea ecx, [esp+0x68]
    CallAt(c, 0x0011EB50, 0x0052827A);  // 00528275 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 0052827A xorps xmm0, xmm0
    Push(c, 0x0u);  // 0052827D push 0x00
    c.edx = c.esp + 0x34u;  // 0052827F lea edx, [esp+0x34]
    Push(c, c.edx);  // 00528283 push edx
    c.eax = c.esp + 0x6Cu;  // 00528284 lea eax, [esp+0x6C]
    Push(c, c.eax);  // 00528288 push eax
    W32(c.esp + 0x68u, 0x6u);  // 00528289 mov dword ptr [esp+0x68], 0x06
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00528291 movss [esp+0x3C], xmm0
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00528297 movss [esp+0x40], xmm0
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 0052829D movss [esp+0x44], xmm0
    CallAt(c, R32(0x9222F0u), 0x005282A9);  // 005282A3 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 005282A9 add esp, 0x0C
    c.ecx = c.esp + 0x64u;  // 005282AC lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.edi);  // 005282B0 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x005282B9);  // 005282B4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 005282B9 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 005282BE lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x005282C7);  // 005282C2 call 0x0011EB50
    c.ebx = 0x7u;  // 005282C7 mov ebx, 0x07
    Push(c, 0x8021B4u);  // 005282CC push 0x8021B4
    c.ecx = c.esp + 0x68u;  // 005282D1 lea ecx, [esp+0x68]
    W32(c.esp + 0x60u, c.ebx);  // 005282D5 mov [esp+0x60], ebx
    CallAt(c, 0x0011EB50, 0x005282DE);  // 005282D9 call 0x0011EB50
    Push(c, 0x0u);  // 005282DE push 0x00
    Push(c, 0x0u);  // 005282E0 push 0x00
    c.ecx = c.esp + 0x24u;  // 005282E2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 005282E6 push ecx
    c.edx = c.esp + 0x70u;  // 005282E7 lea edx, [esp+0x70]
    Push(c, c.edx);  // 005282EB push edx
    W8(c.esp + 0x6Cu, uint8_t(0x8u));  // 005282EC mov byte ptr [esp+0x6C], 0x08
    CallAt(c, R32(0x9221D0u), 0x005282F7);  // 005282F1 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 005282F7 add esp, 0x10
    c.ecx = c.esp + 0x64u;  // 005282FA lea ecx, [esp+0x64]
    c.esi = c.eax;  // 005282FE mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00528300 mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x00528309);  // 00528304 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00528309 lea ecx, [esp+0x1C]
    W32(c.esp + 0x5Cu, c.edi);  // 0052830D mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x00528316);  // 00528311 call 0x0011D640
    Push(c, 0x7F4948u);  // 00528316 push 0x7F4948
    c.ecx = c.esp + 0x1Cu;  // 0052831B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00528324);  // 0052831F call 0x0011EB50
    Push(c, 0x8009B0u);  // 00528324 push 0x8009B0
    c.ecx = c.esp + 0x20u;  // 00528329 lea ecx, [esp+0x20]
    W32(c.esp + 0x60u, 0x9u);  // 0052832D mov dword ptr [esp+0x60], 0x09
    CallAt(c, 0x0011EB50, 0x0052833A);  // 00528335 call 0x0011EB50
    SetLow8(c.ebx, 0xAu);  // 0052833A mov bl, 0x0A
    Push(c, 0x80099Cu);  // 0052833C push 0x80099C
    c.ecx = c.esp + 0x68u;  // 00528341 lea ecx, [esp+0x68]
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00528345 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011EB50, 0x0052834E);  // 00528349 call 0x0011EB50
    c.eax = c.esp + 0x48u;  // 0052834E lea eax, [esp+0x48]
    Push(c, c.esi);  // 00528352 push esi
    Push(c, c.eax);  // 00528353 push eax
    W8(c.esp + 0x64u, uint8_t(0xBu));  // 00528354 mov byte ptr [esp+0x64], 0x0B
    CallAt(c, R32(0x922AF8u), 0x0052835F);  // 00528359 call [0x00922AF8]
    c.ecx = R32(c.eax);  // 0052835F mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00528361 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00528365 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00528368 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0052836C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 0052836F lea ecx, [esp+0x44]
    Push(c, c.esi);  // 00528373 push esi
    Push(c, c.ecx);  // 00528374 push ecx
    W32(c.esp + 0x48u, c.eax);  // 00528375 mov [esp+0x48], eax
    CallAt(c, R32(0x922AF0u), 0x0052837F);  // 00528379 call [0x00922AF0]
    c.edx = R32(c.eax);  // 0052837F mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00528381 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00528385 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00528388 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 0052838C mov edx, [eax+0x08]
    c.eax = R32(0x921DBCu);  // 0052838F mov eax, [0x00921DBC]
    W32(c.esp + 0x3Cu, c.edx);  // 00528394 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x844u);  // 00528398 mov eax, [eax+0x844]
    Push(c, c.eax);  // 0052839E push eax
    c.ecx = c.esp + 0x44u;  // 0052839F lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 005283A3 push ecx
    c.edx = c.esp + 0x3Cu;  // 005283A4 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 005283A8 push edx
    c.eax = c.esp + 0x34u;  // 005283A9 lea eax, [esp+0x34]
    Push(c, c.eax);  // 005283AD push eax
    c.ecx = c.esp + 0x3Cu;  // 005283AE lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 005283B2 push ecx
    c.edx = c.esp + 0x88u;  // 005283B3 lea edx, [esp+0x88]
    Push(c, c.edx);  // 005283BA push edx
    CallAt(c, R32(0x9222FCu), 0x005283C1);  // 005283BB call [0x009222FC]
    c.esp = c.esp + 0x28u;  // 005283C1 add esp, 0x28
    c.ecx = c.esp + 0x64u;  // 005283C4 lea ecx, [esp+0x64]
    c.esi = c.eax;  // 005283C8 mov esi, eax
    W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 005283CA mov byte ptr [esp+0x5C], bl
    CallAt(c, 0x0011D640, 0x005283D3);  // 005283CE call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 005283D3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x5Cu, uint8_t(0x9u));  // 005283D7 mov byte ptr [esp+0x5C], 0x09
    CallAt(c, 0x0011D640, 0x005283E1);  // 005283DC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 005283E1 lea ecx, [esp+0x18]
    W32(c.esp + 0x5Cu, c.edi);  // 005283E5 mov [esp+0x5C], edi
    CallAt(c, 0x0011D640, 0x005283EE);  // 005283E9 call 0x0011D640
    Push(c, 0x0u);  // 005283EE push 0x00
    CallAt(c, 0x0011E4F0, 0x005283F5);  // 005283F0 call 0x0011E4F0
    Push(c, 0xCu);  // 005283F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x005283FD);  // 005283F7 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 005283FD add esp, 0x08
    if (c.eax != 0) {  // 00528402 jz 0x00528416
        W32(c.eax, 0x7F5BA0u);  // 00528404 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x145D60u);  // 0052840A mov dword ptr [eax+0x04], 0x145D60
        W32(c.eax + 0x8u, c.esi);  // 00528411 mov [eax+0x08], esi
        goto loc_00528418;  // 00528414 jmp 0x00528418
    }
    c.eax = 0u;  // 00528416 xor eax, eax
loc_00528418:
    Push(c, 0x0u);  // 00528418 push 0x00
    Push(c, c.eax);  // 0052841A push eax
    Push(c, c.esi);  // 0052841B push esi
    Push(c, 0x0u);  // 0052841C push 0x00
    Push(c, 0x0u);  // 0052841E push 0x00
    Push(c, 0x0u);  // 00528420 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528428);  // 00528422 call [0x0092216C]
    Push(c, 0x0u);  // 00528428 push 0x00
    CallAt(c, 0x0011E4F0, 0x0052842F);  // 0052842A call 0x0011E4F0
    Push(c, c.esi);  // 0052842F push esi
    CallAt(c, R32(0x9228B4u), 0x00528436);  // 00528430 call [0x009228B4]
    c.eax = R32(0x921DBCu);  // 00528436 mov eax, [0x00921DBC]
    Push(c, 0xCu);  // 0052843B push 0x0C
    W32(c.eax + 0x884u, c.esi);  // 0052843D mov [eax+0x884], esi
    CallAt(c, R32(0x922928u), 0x00528449);  // 00528443 call [0x00922928]
    c.esp = c.esp + 0x24u;  // 00528449 add esp, 0x24
    if (c.eax != 0) {  // 0052844E jz 0x00528462
        W32(c.eax, 0x7F5BA0u);  // 00528450 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x527DD0u);  // 00528456 mov dword ptr [eax+0x04], 0x527DD0
        W32(c.eax + 0x8u, c.ebp);  // 0052845D mov [eax+0x08], ebp
        goto loc_00528464;  // 00528460 jmp 0x00528464
    }
    c.eax = 0u;  // 00528462 xor eax, eax
loc_00528464:
    Push(c, 0x0u);  // 00528464 push 0x00
    Push(c, c.eax);  // 00528466 push eax
    Push(c, c.ebp);  // 00528467 push ebp
    Push(c, 0x0u);  // 00528468 push 0x00
    Push(c, 0x0u);  // 0052846A push 0x00
    Push(c, 0x0u);  // 0052846C push 0x00
    CallAt(c, R32(0x92216Cu), 0x00528474);  // 0052846E call [0x0092216C]
    Push(c, 0xCu);  // 00528474 push 0x0C
    CallAt(c, R32(0x922928u), 0x0052847C);  // 00528476 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0052847C add esp, 0x1C
    if (c.eax != 0) {  // 00528481 jz 0x00528495
        W32(c.eax, 0x7F5BA0u);  // 00528483 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x4EDD90u);  // 00528489 mov dword ptr [eax+0x04], 0x4EDD90
        W32(c.eax + 0x8u, c.ebp);  // 00528490 mov [eax+0x08], ebp
        goto loc_00528497;  // 00528493 jmp 0x00528497
    }
    c.eax = 0u;  // 00528495 xor eax, eax
loc_00528497:
    Push(c, 0x0u);  // 00528497 push 0x00
    Push(c, c.eax);  // 00528499 push eax
    Push(c, c.ebp);  // 0052849A push ebp
    Push(c, 0x0u);  // 0052849B push 0x00
    Push(c, 0x0u);  // 0052849D push 0x00
    Push(c, 0x0u);  // 0052849F push 0x00
    CallAt(c, R32(0x92216Cu), 0x005284A7);  // 005284A1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x6Cu);  // 005284A7 mov ecx, [esp+0x6C]
    c.esp = c.esp + 0x18u;  // 005284AB add esp, 0x18
    c.edi = Pop(c);  // 005284AE pop edi
    c.esi = Pop(c);  // 005284AF pop esi
    c.ebp = Pop(c);  // 005284B0 pop ebp
    W32(c.fs_base, c.ecx);  // 005284B1 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 005284B8 pop ebx
    c.esp = c.esp + 0x50u;  // 005284B9 add esp, 0x50
    return Ret(c);  // 005284BC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00504780) { decomp::BroLvl_kasserine_pass_Event8Charge(ctx); }
DECOMP_FUNC(00527E60) { decomp::BroLvl_kasspass_Start_pass_Event4SpawnEngineers_Etc_527E60(ctx); }
