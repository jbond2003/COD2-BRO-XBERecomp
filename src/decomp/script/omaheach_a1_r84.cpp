// script / OMAHEACH mission section, agent 1 round 84: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaha_beach_SkipToDepot_WaitNotify_6B5C30 (006B5C30): a piece of BroLvl_omaha_beach_SkipToDepot (+0x5D0); the texts omaha_artillery_dirt, event1_drones, beach_drone4, beach_drone0, beach_drone1, beach_drone2, hill_guy_start, trigger, beach_shrimp_R_0, beach_shrimp_R_1, beach_shrimp_R_2, beach_drone2_start, beach_drone3, bend_start, mine1_start, beach_shrimp_L_0, beach_shrimp_L_1, beach_shrimp_L_2; calls ScriptString_SetText, ScriptString_FromText, Scr_StartThread_ent_str_str_f_f_b_PROLOGUE, ScriptString_Release, Scr_GetArgStrings, Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE, ScrWait_NotifyName, Scr_StartThread_ent_str_str_u_u_OMAHEACH, Scr_StartThread_ent_str_PROLOGUE, Scr_StartThread_ent_str_f_f_OMAHEACH, Scr_WaitTill, Scr_GetArgIntPair, Scr_Wait, BroLvl_omaha_beach_SpawnGroup, Scr_Free; the script interface's 0x9221C4; an SEH frame
void BroLvl_omaha_beach_SkipToDepot_WaitNotify_6B5C30(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B5C30 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 006B5C36 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 006B5C3C push 0xFFFFFFFF
    Push(c, 0x35E05Du);  // 006B5C3E push 0x35E05D
    Push(c, c.eax);  // 006B5C43 push eax
    W32(c.fs_base, c.esp);  // 006B5C44 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 006B5C4B sub esp, 0x28
    Push(c, c.ebx);  // 006B5C4E push ebx
    Push(c, c.ebp);  // 006B5C4F push ebp
    Push(c, c.esi);  // 006B5C50 push esi
    Push(c, c.edi);  // 006B5C51 push edi
    Push(c, 0x818600u);  // 006B5C52 push 0x818600
    c.ecx = c.ecx + 0x6E8u;  // 006B5C57 add ecx, 0x6E8
    CallAt(c, 0x0011DD20, 0x006B5C62);  // 006B5C5D call 0x0011DD20
    c.eax = R32(0x921F94u);  // 006B5C62 mov eax, [0x00921F94]
    c.ebp = 0u;  // 006B5C67 xor ebp, ebp
    if (c.eax != c.ebp) {  // 006B5C6B jz 0x006B5C72
        c.edi = c.eax + 0x4u;  // 006B5C6D lea edi, [eax+0x04]
        goto loc_006B5C74;  // 006B5C70 jmp 0x006B5C74
    }
    c.edi = 0u;  // 006B5C72 xor edi, edi
loc_006B5C74:
    Push(c, 0x7F6644u);  // 006B5C74 push 0x7F6644
    c.ecx = c.esp + 0x24u;  // 006B5C79 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B5C82);  // 006B5C7D call 0x0011EB50
    c.esi = c.eax;  // 006B5C82 mov esi, eax
    Push(c, 0x8185F0u);  // 006B5C84 push 0x8185F0
    c.ecx = c.esp + 0x20u;  // 006B5C89 lea ecx, [esp+0x20]
    W32(c.esp + 0x44u, c.ebp);  // 006B5C8D mov [esp+0x44], ebp
    CallAt(c, 0x0011EB50, 0x006B5C96);  // 006B5C91 call 0x0011EB50
    LoadSS(c, 0, R32(0x83F1F8u));  // 006B5C96 movss xmm0, dword ptr [0x0083F1F8]
    c.ecx = c.esp + 0x13u;  // 006B5C9E lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006B5CA2 push ecx
    c.edx = c.esp + 0x18u;  // 006B5CA3 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B5CA7 push edx
    c.edx = R32(c.edi);  // 006B5CA8 mov edx, [edi]
    c.ecx = c.esp + 0x20u;  // 006B5CAA lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 006B5CAE push ecx
    Push(c, c.esi);  // 006B5CAF push esi
    Push(c, c.eax);  // 006B5CB0 push eax
    Push(c, c.ecx);  // 006B5CB1 push ecx
    c.eax = c.esp;  // 006B5CB2 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006B5CB4 mov [esp+0x40], esp
    Push(c, 0x1751B0u);  // 006B5CB8 push 0x1751B0
    Push(c, c.ebp);  // 006B5CBD push ebp
    Push(c, c.ebp);  // 006B5CBE push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006B5CBF movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 006B5CC5 movss xmm0, dword ptr [0x0083ECE8]
    Push(c, c.ebp);  // 006B5CCD push ebp
    Push(c, c.ebp);  // 006B5CCE push ebp
    W8(c.esp + 0x6Cu, uint8_t(0x1u));  // 006B5CCF mov byte ptr [esp+0x6C], 0x01
    W8(c.esp + 0x3Fu, uint8_t(0x0u));  // 006B5CD4 mov byte ptr [esp+0x3F], 0x00
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B5CD9 movss [esp+0x44], xmm0
    W32(c.eax, c.edx);  // 006B5CDF mov [eax], edx
    CallAt(c, 0x0045A720, 0x006B5CE6);  // 006B5CE1 call 0x0045A720
    c.esp = c.esp + 0x2Cu;  // 006B5CE6 add esp, 0x2C
    c.ecx = c.esp + 0x1Cu;  // 006B5CE9 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006B5CED mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006B5CF7);  // 006B5CF2 call 0x0011D640
    c.ecx = c.esp + 0x20u;  // 006B5CF7 lea ecx, [esp+0x20]
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006B5CFB mov dword ptr [esp+0x40], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B5D08);  // 006B5D03 call 0x0011D640
    W32(c.esp + 0x2Cu, c.ebp);  // 006B5D08 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 006B5D0C mov [esp+0x30], ebp
    W32(c.esp + 0x34u, c.ebp);  // 006B5D10 mov [esp+0x34], ebp
    c.ebx = 0x2u;  // 006B5D14 mov ebx, 0x02
    Push(c, 0x8185E0u);  // 006B5D19 push 0x8185E0
    c.ecx = c.esp + 0x18u;  // 006B5D1E lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.ebx);  // 006B5D22 mov [esp+0x44], ebx
    CallAt(c, 0x0011EB50, 0x006B5D2B);  // 006B5D26 call 0x0011EB50
    Push(c, c.ebp);  // 006B5D2B push ebp
    c.ecx = c.esp + 0x30u;  // 006B5D2C lea ecx, [esp+0x30]
    c.edi = 0xD786B4Cu;  // 006B5D30 mov edi, 0xD786B4C
    Push(c, c.ecx);  // 006B5D35 push ecx
    c.eax = c.edi;  // 006B5D36 mov eax, edi
    Push(c, c.eax);  // 006B5D38 push eax
    c.edx = c.esp + 0x20u;  // 006B5D39 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B5D3D push edx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 006B5D3E mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x0011F5D0, 0x006B5D48);  // 006B5D43 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B5D48 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B5D4B lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5D4F mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5D58);  // 006B5D53 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B5D58 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B5D5F jz 0x006B5D66
        c.esi = c.eax + 0x4u;  // 006B5D61 lea esi, [eax+0x04]
        goto loc_006B5D68;  // 006B5D64 jmp 0x006B5D68
    }
    c.esi = 0u;  // 006B5D66 xor esi, esi
loc_006B5D68:
    Push(c, 0x7F6644u);  // 006B5D68 push 0x7F6644
    c.ecx = c.esp + 0x18u;  // 006B5D6D lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5D76);  // 006B5D71 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 006B5D76 movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x13u;  // 006B5D7E lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006B5D82 push ecx
    c.edx = c.esp + 0x24u;  // 006B5D83 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5D87 push edx
    c.ecx = c.esp + 0x24u;  // 006B5D88 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B5D8C push ecx
    c.edx = c.esp + 0x24u;  // 006B5D8D lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5D91 push edx
    Push(c, c.eax);  // 006B5D92 push eax
    c.eax = c.esp + 0x40u;  // 006B5D93 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006B5D97 push eax
    Push(c, c.ecx);  // 006B5D98 push ecx
    c.ecx = R32(c.esi);  // 006B5D99 mov ecx, [esi]
    c.eax = c.esp;  // 006B5D9B mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B5D9D mov [esp+0x44], esp
    Push(c, 0x173710u);  // 006B5DA1 push 0x173710
    Push(c, c.ebp);  // 006B5DA6 push ebp
    Push(c, c.ebp);  // 006B5DA7 push ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B5DA8 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B5DAE movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebp);  // 006B5DB6 push ebp
    Push(c, c.ebp);  // 006B5DB7 push ebp
    W8(c.esp + 0x70u, uint8_t(0x4u));  // 006B5DB8 mov byte ptr [esp+0x70], 0x04
    W8(c.esp + 0x43u, uint8_t(0x0u));  // 006B5DBD mov byte ptr [esp+0x43], 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B5DC2 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, 0x1u);  // 006B5DC8 mov dword ptr [esp+0x48], 0x01
    W32(c.eax, c.ecx);  // 006B5DD0 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006B5DD7);  // 006B5DD2 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006B5DD7 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006B5DDA lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5DDE mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5DE7);  // 006B5DE2 call 0x0011D640
    Push(c, 0x8185D0u);  // 006B5DE7 push 0x8185D0
    c.ecx = c.esp + 0x18u;  // 006B5DEC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5DF5);  // 006B5DF0 call 0x0011EB50
    Push(c, c.ebp);  // 006B5DF5 push ebp
    c.edx = c.esp + 0x30u;  // 006B5DF6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006B5DFA push edx
    c.eax = c.edi;  // 006B5DFB mov eax, edi
    Push(c, c.eax);  // 006B5DFD push eax
    c.eax = c.esp + 0x20u;  // 006B5DFE lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B5E02 push eax
    W8(c.esp + 0x50u, uint8_t(0x5u));  // 006B5E03 mov byte ptr [esp+0x50], 0x05
    CallAt(c, 0x0011F5D0, 0x006B5E0D);  // 006B5E08 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B5E0D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B5E10 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5E14 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5E1D);  // 006B5E18 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B5E1D mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B5E24 jz 0x006B5E2B
        c.esi = c.eax + 0x4u;  // 006B5E26 lea esi, [eax+0x04]
        goto loc_006B5E2D;  // 006B5E29 jmp 0x006B5E2D
    }
    c.esi = 0u;  // 006B5E2B xor esi, esi
loc_006B5E2D:
    Push(c, 0x7F6644u);  // 006B5E2D push 0x7F6644
    c.ecx = c.esp + 0x18u;  // 006B5E32 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5E3B);  // 006B5E36 call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 006B5E3B movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x13u;  // 006B5E43 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006B5E47 push ecx
    c.edx = c.esp + 0x24u;  // 006B5E48 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5E4C push edx
    c.ecx = c.esp + 0x24u;  // 006B5E4D lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B5E51 push ecx
    c.edx = c.esp + 0x24u;  // 006B5E52 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5E56 push edx
    Push(c, c.eax);  // 006B5E57 push eax
    c.eax = c.esp + 0x40u;  // 006B5E58 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006B5E5C push eax
    Push(c, c.ecx);  // 006B5E5D push ecx
    c.ecx = R32(c.esi);  // 006B5E5E mov ecx, [esi]
    c.eax = c.esp;  // 006B5E60 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B5E62 mov [esp+0x44], esp
    Push(c, 0x173710u);  // 006B5E66 push 0x173710
    Push(c, c.ebp);  // 006B5E6B push ebp
    Push(c, c.ebp);  // 006B5E6C push ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B5E6D movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B5E73 movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebp);  // 006B5E7B push ebp
    Push(c, c.ebp);  // 006B5E7C push ebp
    W8(c.esp + 0x70u, uint8_t(0x6u));  // 006B5E7D mov byte ptr [esp+0x70], 0x06
    W8(c.esp + 0x43u, uint8_t(0x0u));  // 006B5E82 mov byte ptr [esp+0x43], 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B5E87 movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.ebp);  // 006B5E8D mov [esp+0x48], ebp
    W32(c.eax, c.ecx);  // 006B5E91 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006B5E98);  // 006B5E93 call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006B5E98 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006B5E9B lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5E9F mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5EA8);  // 006B5EA3 call 0x0011D640
    Push(c, 0x8185C0u);  // 006B5EA8 push 0x8185C0
    c.ecx = c.esp + 0x18u;  // 006B5EAD lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5EB6);  // 006B5EB1 call 0x0011EB50
    Push(c, c.ebp);  // 006B5EB6 push ebp
    c.edx = c.esp + 0x30u;  // 006B5EB7 lea edx, [esp+0x30]
    Push(c, c.edx);  // 006B5EBB push edx
    c.eax = c.edi;  // 006B5EBC mov eax, edi
    Push(c, c.eax);  // 006B5EBE push eax
    c.eax = c.esp + 0x20u;  // 006B5EBF lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B5EC3 push eax
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 006B5EC4 mov byte ptr [esp+0x50], 0x07
    CallAt(c, 0x0011F5D0, 0x006B5ECE);  // 006B5EC9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B5ECE add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B5ED1 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5ED5 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5EDE);  // 006B5ED9 call 0x0011D640
    Push(c, 0x817EC0u);  // 006B5EDE push 0x817EC0
    c.ecx = c.esp + 0x18u;  // 006B5EE3 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B5EEC);  // 006B5EE7 call 0x0011EB50
    Push(c, c.ebp);  // 006B5EEC push ebp
    Push(c, c.ebp);  // 006B5EED push ebp
    Push(c, c.ebp);  // 006B5EEE push ebp
    c.ecx = c.esp + 0x20u;  // 006B5EEF lea ecx, [esp+0x20]
    Push(c, c.edi);  // 006B5EF3 push edi
    Push(c, c.ecx);  // 006B5EF4 push ecx
    W8(c.esp + 0x54u, uint8_t(0x8u));  // 006B5EF5 mov byte ptr [esp+0x54], 0x08
    CallAt(c, R32(0x9221C4u), 0x006B5F00);  // 006B5EFA call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B5F00 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B5F03 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B5F07 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5F09 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5F12);  // 006B5F0D call 0x0011D640
    Push(c, 0x83AA58u);  // 006B5F12 push 0x83AA58
    Push(c, c.ecx);  // 006B5F17 push ecx
    c.eax = c.esp;  // 006B5F18 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B5F1A mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006B5F1E mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B5F25);  // 006B5F20 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B5F25 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B5F2A add esp, 0x08
    if (c.eax != c.ebp) {  // 006B5F2F jz 0x006B5F36
        c.esi = c.eax + 0x4u;  // 006B5F31 lea esi, [eax+0x04]
        goto loc_006B5F38;  // 006B5F34 jmp 0x006B5F38
    }
    c.esi = 0u;  // 006B5F36 xor esi, esi
loc_006B5F38:
    Push(c, 0x8185E0u);  // 006B5F38 push 0x8185E0
    c.ecx = c.esp + 0x1Cu;  // 006B5F3D lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B5F46);  // 006B5F41 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B5F46 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x20u;  // 006B5F4E lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B5F52 push edx
    c.ecx = c.esp + 0x17u;  // 006B5F53 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 006B5F57 push ecx
    c.edx = c.esp + 0x24u;  // 006B5F58 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5F5C push edx
    Push(c, c.eax);  // 006B5F5D push eax
    Push(c, c.ecx);  // 006B5F5E push ecx
    c.ecx = R32(c.esi);  // 006B5F5F mov ecx, [esi]
    c.eax = c.esp;  // 006B5F61 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006B5F63 mov [esp+0x3C], esp
    Push(c, 0x6A9360u);  // 006B5F67 push 0x6A9360
    Push(c, c.ebp);  // 006B5F6C push ebp
    Push(c, c.ebp);  // 006B5F6D push ebp
    Push(c, c.ebp);  // 006B5F6E push ebp
    Push(c, c.ebp);  // 006B5F6F push ebp
    W8(c.esp + 0x68u, uint8_t(0x9u));  // 006B5F70 mov byte ptr [esp+0x68], 0x09
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B5F75 movss [esp+0x48], xmm0
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 006B5F7B mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x44u, c.edi);  // 006B5F80 mov [esp+0x44], edi
    W32(c.eax, c.ecx);  // 006B5F84 mov [eax], ecx
    CallAt(c, 0x006D0EE0, 0x006B5F8B);  // 006B5F86 call 0x006D0EE0
    c.esp = c.esp + 0x28u;  // 006B5F8B add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006B5F8E lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B5F92 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B5F9B);  // 006B5F96 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B5F9B mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B5FA2 jz 0x006B5FA9
        c.esi = c.eax + 0x4u;  // 006B5FA4 lea esi, [eax+0x04]
        goto loc_006B5FAB;  // 006B5FA7 jmp 0x006B5FAB
    }
    c.esi = 0u;  // 006B5FA9 xor esi, esi
loc_006B5FAB:
    Push(c, 0x8185D0u);  // 006B5FAB push 0x8185D0
    c.ecx = c.esp + 0x1Cu;  // 006B5FB0 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B5FB9);  // 006B5FB4 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B5FB9 movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x20u;  // 006B5FC1 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B5FC5 push edx
    c.ecx = c.esp + 0x17u;  // 006B5FC6 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 006B5FCA push ecx
    c.edx = c.esp + 0x24u;  // 006B5FCB lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5FCF push edx
    Push(c, c.eax);  // 006B5FD0 push eax
    Push(c, c.ecx);  // 006B5FD1 push ecx
    c.ecx = R32(c.esi);  // 006B5FD2 mov ecx, [esi]
    c.eax = c.esp;  // 006B5FD4 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006B5FD6 mov [esp+0x3C], esp
    Push(c, 0x6A9360u);  // 006B5FDA push 0x6A9360
    Push(c, c.ebp);  // 006B5FDF push ebp
    Push(c, c.ebp);  // 006B5FE0 push ebp
    Push(c, c.ebp);  // 006B5FE1 push ebp
    Push(c, c.ebp);  // 006B5FE2 push ebp
    W8(c.esp + 0x68u, uint8_t(0xAu));  // 006B5FE3 mov byte ptr [esp+0x68], 0x0A
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B5FE8 movss [esp+0x48], xmm0
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 006B5FEE mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x44u, c.edi);  // 006B5FF3 mov [esp+0x44], edi
    W32(c.eax, c.ecx);  // 006B5FF7 mov [eax], ecx
    CallAt(c, 0x006D0EE0, 0x006B5FFE);  // 006B5FF9 call 0x006D0EE0
    c.esp = c.esp + 0x28u;  // 006B5FFE add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006B6001 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B6005 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B600E);  // 006B6009 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B600E mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B6015 jz 0x006B601C
        c.esi = c.eax + 0x4u;  // 006B6017 lea esi, [eax+0x04]
        goto loc_006B601E;  // 006B601A jmp 0x006B601E
    }
    c.esi = 0u;  // 006B601C xor esi, esi
loc_006B601E:
    Push(c, 0x8185C0u);  // 006B601E push 0x8185C0
    c.ecx = c.esp + 0x1Cu;  // 006B6023 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006B602C);  // 006B6027 call 0x0011EB50
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B602C movss xmm0, dword ptr [0x0083EC9C]
    c.edx = c.esp + 0x20u;  // 006B6034 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006B6038 push edx
    c.ecx = c.esp + 0x17u;  // 006B6039 lea ecx, [esp+0x17]
    Push(c, c.ecx);  // 006B603D push ecx
    c.edx = c.esp + 0x24u;  // 006B603E lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B6042 push edx
    Push(c, c.eax);  // 006B6043 push eax
    Push(c, c.ecx);  // 006B6044 push ecx
    c.ecx = R32(c.esi);  // 006B6045 mov ecx, [esi]
    c.eax = c.esp;  // 006B6047 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006B6049 mov [esp+0x3C], esp
    Push(c, 0x6A9360u);  // 006B604D push 0x6A9360
    Push(c, c.ebp);  // 006B6052 push ebp
    Push(c, c.ebp);  // 006B6053 push ebp
    Push(c, c.ebp);  // 006B6054 push ebp
    Push(c, c.ebp);  // 006B6055 push ebp
    W8(c.esp + 0x68u, uint8_t(0xBu));  // 006B6056 mov byte ptr [esp+0x68], 0x0B
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B605B movss [esp+0x48], xmm0
    W8(c.esp + 0x3Bu, uint8_t(0x0u));  // 006B6061 mov byte ptr [esp+0x3B], 0x00
    W32(c.esp + 0x44u, c.edi);  // 006B6066 mov [esp+0x44], edi
    W32(c.eax, c.ecx);  // 006B606A mov [eax], ecx
    CallAt(c, 0x006D0EE0, 0x006B6071);  // 006B606C call 0x006D0EE0
    c.esp = c.esp + 0x28u;  // 006B6071 add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 006B6074 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B6078 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B6081);  // 006B607C call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6081 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B6088 jz 0x006B608F
        c.esi = c.eax + 0x4u;  // 006B608A lea esi, [eax+0x04]
        goto loc_006B6091;  // 006B608D jmp 0x006B6091
    }
    c.esi = 0u;  // 006B608F xor esi, esi
loc_006B6091:
    Push(c, 0x8185D0u);  // 006B6091 push 0x8185D0
    c.ecx = c.esp + 0x24u;  // 006B6096 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B609F);  // 006B609A call 0x0011EB50
    c.edx = R32(c.esi);  // 006B609F mov edx, [esi]
    Push(c, c.eax);  // 006B60A1 push eax
    Push(c, c.ecx);  // 006B60A2 push ecx
    c.eax = c.esp;  // 006B60A3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B60A5 mov [esp+0x30], esp
    Push(c, 0x135ED0u);  // 006B60A9 push 0x135ED0
    Push(c, c.ebp);  // 006B60AE push ebp
    Push(c, c.ebp);  // 006B60AF push ebp
    Push(c, c.ebp);  // 006B60B0 push ebp
    Push(c, c.ebp);  // 006B60B1 push ebp
    W8(c.esp + 0x5Cu, uint8_t(0xCu));  // 006B60B2 mov byte ptr [esp+0x5C], 0x0C
    W32(c.eax, c.edx);  // 006B60B7 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006B60BE);  // 006B60B9 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B60BE add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B60C1 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B60C5 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B60CE);  // 006B60C9 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B60CE mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B60D5 jz 0x006B60DC
        c.esi = c.eax + 0x4u;  // 006B60D7 lea esi, [eax+0x04]
        goto loc_006B60DE;  // 006B60DA jmp 0x006B60DE
    }
    c.esi = 0u;  // 006B60DC xor esi, esi
loc_006B60DE:
    Push(c, 0x8185ACu);  // 006B60DE push 0x8185AC
    c.ecx = c.esp + 0x24u;  // 006B60E3 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B60EC);  // 006B60E7 call 0x0011EB50
    Push(c, c.eax);  // 006B60EC push eax
    Push(c, c.ecx);  // 006B60ED push ecx
    c.ecx = R32(c.esi);  // 006B60EE mov ecx, [esi]
    c.eax = c.esp;  // 006B60F0 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B60F2 mov [esp+0x30], esp
    Push(c, 0x174F60u);  // 006B60F6 push 0x174F60
    Push(c, c.ebp);  // 006B60FB push ebp
    Push(c, c.ebp);  // 006B60FC push ebp
    Push(c, c.ebp);  // 006B60FD push ebp
    Push(c, c.ebp);  // 006B60FE push ebp
    W8(c.esp + 0x5Cu, uint8_t(0xDu));  // 006B60FF mov byte ptr [esp+0x5C], 0x0D
    W32(c.eax, c.ecx);  // 006B6104 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006B610B);  // 006B6106 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B610B add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B610E lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B6112 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B611B);  // 006B6116 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B611B mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B6122 jz 0x006B6129
        c.esi = c.eax + 0x4u;  // 006B6124 lea esi, [eax+0x04]
        goto loc_006B612B;  // 006B6127 jmp 0x006B612B
    }
    c.esi = 0u;  // 006B6129 xor esi, esi
loc_006B612B:
    Push(c, 0x818598u);  // 006B612B push 0x818598
    c.ecx = c.esp + 0x24u;  // 006B6130 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B6139);  // 006B6134 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B6139 mov edx, [esi]
    Push(c, c.eax);  // 006B613B push eax
    Push(c, c.ecx);  // 006B613C push ecx
    c.eax = c.esp;  // 006B613D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B613F mov [esp+0x30], esp
    Push(c, 0x174F60u);  // 006B6143 push 0x174F60
    Push(c, c.ebp);  // 006B6148 push ebp
    Push(c, c.ebp);  // 006B6149 push ebp
    Push(c, c.ebp);  // 006B614A push ebp
    Push(c, c.ebp);  // 006B614B push ebp
    W8(c.esp + 0x5Cu, uint8_t(0xEu));  // 006B614C mov byte ptr [esp+0x5C], 0x0E
    W32(c.eax, c.edx);  // 006B6151 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006B6158);  // 006B6153 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B6158 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B615B lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B615F mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B6168);  // 006B6163 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6168 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B616F jz 0x006B6176
        c.esi = c.eax + 0x4u;  // 006B6171 lea esi, [eax+0x04]
        goto loc_006B6178;  // 006B6174 jmp 0x006B6178
    }
    c.esi = 0u;  // 006B6176 xor esi, esi
loc_006B6178:
    Push(c, 0x818584u);  // 006B6178 push 0x818584
    c.ecx = c.esp + 0x24u;  // 006B617D lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B6186);  // 006B6181 call 0x0011EB50
    Push(c, c.eax);  // 006B6186 push eax
    Push(c, c.ecx);  // 006B6187 push ecx
    c.ecx = R32(c.esi);  // 006B6188 mov ecx, [esi]
    c.eax = c.esp;  // 006B618A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B618C mov [esp+0x30], esp
    Push(c, 0x174F60u);  // 006B6190 push 0x174F60
    Push(c, c.ebp);  // 006B6195 push ebp
    Push(c, c.ebp);  // 006B6196 push ebp
    Push(c, c.ebp);  // 006B6197 push ebp
    Push(c, c.ebp);  // 006B6198 push ebp
    W8(c.esp + 0x5Cu, uint8_t(0xFu));  // 006B6199 mov byte ptr [esp+0x5C], 0x0F
    W32(c.eax, c.ecx);  // 006B619E mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006B61A5);  // 006B61A0 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B61A5 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B61A8 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B61AC mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B61B5);  // 006B61B0 call 0x0011D640
    Push(c, 0x817EACu);  // 006B61B5 push 0x817EAC
    c.ecx = c.esp + 0x18u;  // 006B61BA lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B61C3);  // 006B61BE call 0x0011EB50
    Push(c, c.ebp);  // 006B61C3 push ebp
    Push(c, c.ebp);  // 006B61C4 push ebp
    Push(c, c.ebp);  // 006B61C5 push ebp
    c.edx = c.esp + 0x20u;  // 006B61C6 lea edx, [esp+0x20]
    Push(c, c.edi);  // 006B61CA push edi
    Push(c, c.edx);  // 006B61CB push edx
    W8(c.esp + 0x54u, uint8_t(0x10u));  // 006B61CC mov byte ptr [esp+0x54], 0x10
    CallAt(c, R32(0x9221C4u), 0x006B61D7);  // 006B61D1 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B61D7 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B61DA lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B61DE mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B61E0 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B61E9);  // 006B61E4 call 0x0011D640
    Push(c, 0x83AA58u);  // 006B61E9 push 0x83AA58
    Push(c, c.ecx);  // 006B61EE push ecx
    c.eax = c.esp;  // 006B61EF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B61F1 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006B61F5 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B61FC);  // 006B61F7 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B61FC mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6201 add esp, 0x08
    if (c.eax != c.ebp) {  // 006B6206 jz 0x006B620D
        c.esi = c.eax + 0x4u;  // 006B6208 lea esi, [eax+0x04]
        goto loc_006B620F;  // 006B620B jmp 0x006B620F
    }
    c.esi = 0u;  // 006B620D xor esi, esi
loc_006B620F:
    Push(c, 0x8185ACu);  // 006B620F push 0x8185AC
    c.ecx = c.esp + 0x20u;  // 006B6214 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006B621D);  // 006B6218 call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 006B621D lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006B6221 push ecx
    c.edx = c.esp + 0x24u;  // 006B6222 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B6226 push edx
    Push(c, c.eax);  // 006B6227 push eax
    Push(c, c.ecx);  // 006B6228 push ecx
    c.ecx = R32(c.esi);  // 006B6229 mov ecx, [esi]
    c.eax = c.esp;  // 006B622B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B622D mov [esp+0x38], esp
    Push(c, 0x6A8FA0u);  // 006B6231 push 0x6A8FA0
    Push(c, c.ebp);  // 006B6236 push ebp
    Push(c, c.ebp);  // 006B6237 push ebp
    Push(c, c.ebp);  // 006B6238 push ebp
    Push(c, c.ebp);  // 006B6239 push ebp
    W8(c.esp + 0x64u, uint8_t(0x11u));  // 006B623A mov byte ptr [esp+0x64], 0x11
    W8(c.esp + 0x37u, uint8_t(0x0u));  // 006B623F mov byte ptr [esp+0x37], 0x00
    W32(c.esp + 0x44u, c.edi);  // 006B6244 mov [esp+0x44], edi
    W32(c.eax, c.ecx);  // 006B6248 mov [eax], ecx
    CallAt(c, 0x006D0F70, 0x006B624F);  // 006B624A call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006B624F add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 006B6252 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B6256 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B625F);  // 006B625A call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B625F mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B6266 jz 0x006B626D
        c.esi = c.eax + 0x4u;  // 006B6268 lea esi, [eax+0x04]
        goto loc_006B626F;  // 006B626B jmp 0x006B626F
    }
    c.esi = 0u;  // 006B626D xor esi, esi
loc_006B626F:
    Push(c, 0x818598u);  // 006B626F push 0x818598
    c.ecx = c.esp + 0x20u;  // 006B6274 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006B627D);  // 006B6278 call 0x0011EB50
    c.edx = c.esp + 0x13u;  // 006B627D lea edx, [esp+0x13]
    Push(c, c.edx);  // 006B6281 push edx
    c.edx = R32(c.esi);  // 006B6282 mov edx, [esi]
    c.ecx = c.esp + 0x24u;  // 006B6284 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B6288 push ecx
    Push(c, c.eax);  // 006B6289 push eax
    Push(c, c.ecx);  // 006B628A push ecx
    c.eax = c.esp;  // 006B628B mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B628D mov [esp+0x38], esp
    Push(c, 0x6A8FA0u);  // 006B6291 push 0x6A8FA0
    Push(c, c.ebp);  // 006B6296 push ebp
    Push(c, c.ebp);  // 006B6297 push ebp
    Push(c, c.ebp);  // 006B6298 push ebp
    Push(c, c.ebp);  // 006B6299 push ebp
    W8(c.esp + 0x64u, uint8_t(0x12u));  // 006B629A mov byte ptr [esp+0x64], 0x12
    W8(c.esp + 0x37u, uint8_t(0x0u));  // 006B629F mov byte ptr [esp+0x37], 0x00
    W32(c.esp + 0x44u, c.edi);  // 006B62A4 mov [esp+0x44], edi
    W32(c.eax, c.edx);  // 006B62A8 mov [eax], edx
    CallAt(c, 0x006D0F70, 0x006B62AF);  // 006B62AA call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006B62AF add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 006B62B2 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B62B6 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B62BF);  // 006B62BA call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B62BF mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B62C6 jz 0x006B62CD
        c.esi = c.eax + 0x4u;  // 006B62C8 lea esi, [eax+0x04]
        goto loc_006B62CF;  // 006B62CB jmp 0x006B62CF
    }
    c.esi = 0u;  // 006B62CD xor esi, esi
loc_006B62CF:
    Push(c, 0x818584u);  // 006B62CF push 0x818584
    c.ecx = c.esp + 0x20u;  // 006B62D4 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006B62DD);  // 006B62D8 call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 006B62DD lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006B62E1 push ecx
    c.edx = c.esp + 0x24u;  // 006B62E2 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B62E6 push edx
    Push(c, c.eax);  // 006B62E7 push eax
    Push(c, c.ecx);  // 006B62E8 push ecx
    c.ecx = R32(c.esi);  // 006B62E9 mov ecx, [esi]
    c.eax = c.esp;  // 006B62EB mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B62ED mov [esp+0x38], esp
    Push(c, 0x6A8FA0u);  // 006B62F1 push 0x6A8FA0
    Push(c, c.ebp);  // 006B62F6 push ebp
    Push(c, c.ebp);  // 006B62F7 push ebp
    Push(c, c.ebp);  // 006B62F8 push ebp
    Push(c, c.ebp);  // 006B62F9 push ebp
    W8(c.esp + 0x64u, uint8_t(0x13u));  // 006B62FA mov byte ptr [esp+0x64], 0x13
    W8(c.esp + 0x37u, uint8_t(0x0u));  // 006B62FF mov byte ptr [esp+0x37], 0x00
    W32(c.esp + 0x44u, c.edi);  // 006B6304 mov [esp+0x44], edi
    W32(c.eax, c.ecx);  // 006B6308 mov [eax], ecx
    CallAt(c, 0x006D0F70, 0x006B630F);  // 006B630A call 0x006D0F70
    c.esp = c.esp + 0x24u;  // 006B630F add esp, 0x24
    c.ecx = c.esp + 0x1Cu;  // 006B6312 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B6316 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B631F);  // 006B631A call 0x0011D640
    Push(c, 0x818574u);  // 006B631F push 0x818574
    c.ecx = c.esp + 0x18u;  // 006B6324 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B632D);  // 006B6328 call 0x0011EB50
    Push(c, c.ebp);  // 006B632D push ebp
    c.edx = c.esp + 0x30u;  // 006B632E lea edx, [esp+0x30]
    Push(c, c.edx);  // 006B6332 push edx
    c.eax = c.edi;  // 006B6333 mov eax, edi
    Push(c, c.eax);  // 006B6335 push eax
    c.eax = c.esp + 0x20u;  // 006B6336 lea eax, [esp+0x20]
    Push(c, c.eax);  // 006B633A push eax
    W8(c.esp + 0x50u, uint8_t(0x14u));  // 006B633B mov byte ptr [esp+0x50], 0x14
    CallAt(c, 0x0011F5D0, 0x006B6345);  // 006B6340 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B6345 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006B6348 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B634C mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B6355);  // 006B6350 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6355 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B635C jz 0x006B6363
        c.esi = c.eax + 0x4u;  // 006B635E lea esi, [eax+0x04]
        goto loc_006B6365;  // 006B6361 jmp 0x006B6365
    }
    c.esi = 0u;  // 006B6363 xor esi, esi
loc_006B6365:
    Push(c, 0x7F6644u);  // 006B6365 push 0x7F6644
    c.ecx = c.esp + 0x18u;  // 006B636A lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B6373);  // 006B636E call 0x0011EB50
    LoadSS(c, 0, R32(0x83ECE8u));  // 006B6373 movss xmm0, dword ptr [0x0083ECE8]
    c.ecx = c.esp + 0x13u;  // 006B637B lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 006B637F push ecx
    c.edx = c.esp + 0x24u;  // 006B6380 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B6384 push edx
    c.ecx = c.esp + 0x24u;  // 006B6385 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006B6389 push ecx
    c.edx = c.esp + 0x24u;  // 006B638A lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B638E push edx
    Push(c, c.eax);  // 006B638F push eax
    c.eax = c.esp + 0x40u;  // 006B6390 lea eax, [esp+0x40]
    Push(c, c.eax);  // 006B6394 push eax
    Push(c, c.ecx);  // 006B6395 push ecx
    c.ecx = R32(c.esi);  // 006B6396 mov ecx, [esi]
    c.eax = c.esp;  // 006B6398 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006B639A mov [esp+0x44], esp
    Push(c, 0x173710u);  // 006B639E push 0x173710
    Push(c, c.ebp);  // 006B63A3 push ebp
    Push(c, c.ebp);  // 006B63A4 push ebp
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 006B63A5 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x83EC9Cu));  // 006B63AB movss xmm0, dword ptr [0x0083EC9C]
    Push(c, c.ebp);  // 006B63B3 push ebp
    Push(c, c.ebp);  // 006B63B4 push ebp
    W8(c.esp + 0x70u, uint8_t(0x15u));  // 006B63B5 mov byte ptr [esp+0x70], 0x15
    W8(c.esp + 0x43u, uint8_t(0x0u));  // 006B63BA mov byte ptr [esp+0x43], 0x00
    W32(c.esp + 0x4Cu, c.xmm[0].u[0]);  // 006B63BF movss [esp+0x4C], xmm0
    W32(c.esp + 0x48u, c.ebp);  // 006B63C5 mov [esp+0x48], ebp
    W32(c.eax, c.ecx);  // 006B63C9 mov [eax], ecx
    CallAt(c, 0x0045DDC0, 0x006B63D0);  // 006B63CB call 0x0045DDC0
    c.esp = c.esp + 0x30u;  // 006B63D0 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 006B63D3 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B63D7 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B63E0);  // 006B63DB call 0x0011D640
    Push(c, 0x817EA0u);  // 006B63E0 push 0x817EA0
    c.ecx = c.esp + 0x18u;  // 006B63E5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006B63EE);  // 006B63E9 call 0x0011EB50
    Push(c, c.ebp);  // 006B63EE push ebp
    Push(c, c.ebp);  // 006B63EF push ebp
    Push(c, c.ebp);  // 006B63F0 push ebp
    c.edx = c.esp + 0x20u;  // 006B63F1 lea edx, [esp+0x20]
    Push(c, c.edi);  // 006B63F5 push edi
    Push(c, c.edx);  // 006B63F6 push edx
    W8(c.esp + 0x54u, uint8_t(0x16u));  // 006B63F7 mov byte ptr [esp+0x54], 0x16
    CallAt(c, R32(0x9221C4u), 0x006B6402);  // 006B63FC call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006B6402 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006B6405 lea ecx, [esp+0x14]
    c.esi = c.eax;  // 006B6409 mov esi, eax
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B640B mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B6414);  // 006B640F call 0x0011D640
    Push(c, 0x83AA58u);  // 006B6414 push 0x83AA58
    Push(c, c.ecx);  // 006B6419 push ecx
    c.eax = c.esp;  // 006B641A mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B641C mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 006B6420 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006B6427);  // 006B6422 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B6427 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B642C add esp, 0x08
    if (c.eax != c.ebp) {  // 006B6431 jz 0x006B6438
        c.esi = c.eax + 0x4u;  // 006B6433 lea esi, [eax+0x04]
        goto loc_006B643A;  // 006B6436 jmp 0x006B643A
    }
    c.esi = 0u;  // 006B6438 xor esi, esi
loc_006B643A:
    Push(c, 0x8185C0u);  // 006B643A push 0x8185C0
    c.ecx = c.esp + 0x24u;  // 006B643F lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B6448);  // 006B6443 call 0x0011EB50
    Push(c, c.eax);  // 006B6448 push eax
    Push(c, c.ecx);  // 006B6449 push ecx
    c.ecx = R32(c.esi);  // 006B644A mov ecx, [esi]
    c.eax = c.esp;  // 006B644C mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B644E mov [esp+0x30], esp
    Push(c, 0x135ED0u);  // 006B6452 push 0x135ED0
    Push(c, c.ebp);  // 006B6457 push ebp
    Push(c, c.ebp);  // 006B6458 push ebp
    Push(c, c.ebp);  // 006B6459 push ebp
    Push(c, c.ebp);  // 006B645A push ebp
    W8(c.esp + 0x5Cu, uint8_t(0x17u));  // 006B645B mov byte ptr [esp+0x5C], 0x17
    W32(c.eax, c.ecx);  // 006B6460 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006B6467);  // 006B6462 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B6467 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B646A lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B646E mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B6477);  // 006B6472 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6477 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B647E jz 0x006B6485
        c.esi = c.eax + 0x4u;  // 006B6480 lea esi, [eax+0x04]
        goto loc_006B6487;  // 006B6483 jmp 0x006B6487
    }
    c.esi = 0u;  // 006B6485 xor esi, esi
loc_006B6487:
    Push(c, 0x8185F0u);  // 006B6487 push 0x8185F0
    c.ecx = c.esp + 0x24u;  // 006B648C lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B6495);  // 006B6490 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B6495 mov edx, [esi]
    Push(c, c.eax);  // 006B6497 push eax
    Push(c, c.ecx);  // 006B6498 push ecx
    c.eax = c.esp;  // 006B6499 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B649B mov [esp+0x30], esp
    Push(c, 0x171970u);  // 006B649F push 0x171970
    Push(c, c.ebp);  // 006B64A4 push ebp
    Push(c, c.ebp);  // 006B64A5 push ebp
    Push(c, c.ebp);  // 006B64A6 push ebp
    Push(c, c.ebp);  // 006B64A7 push ebp
    W8(c.esp + 0x5Cu, uint8_t(0x18u));  // 006B64A8 mov byte ptr [esp+0x5C], 0x18
    W32(c.eax, c.edx);  // 006B64AD mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006B64B4);  // 006B64AF call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B64B4 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B64B7 lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B64BB mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B64C4);  // 006B64BF call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B64C4 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B64CB jz 0x006B64D2
        c.ecx = c.eax + 0x4u;  // 006B64CD lea ecx, [eax+0x04]
        goto loc_006B64D4;  // 006B64D0 jmp 0x006B64D4
    }
    c.ecx = 0u;  // 006B64D2 xor ecx, ecx
loc_006B64D4:
    Push(c, 0x815D6Cu);  // 006B64D4 push 0x815D6C
    Push(c, c.ecx);  // 006B64D9 push ecx
    c.ecx = R32(c.ecx);  // 006B64DA mov ecx, [ecx]
    c.eax = c.esp;  // 006B64DC mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B64DE mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006B64E2 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006B64E9);  // 006B64E4 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006B64E9 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B64EE add esp, 0x08
    if (c.eax != c.ebp) {  // 006B64F3 jz 0x006B64FA
        c.esi = c.eax + 0x4u;  // 006B64F5 lea esi, [eax+0x04]
        goto loc_006B64FC;  // 006B64F8 jmp 0x006B64FC
    }
    c.esi = 0u;  // 006B64FA xor esi, esi
loc_006B64FC:
    Push(c, 0x818574u);  // 006B64FC push 0x818574
    c.ecx = c.esp + 0x24u;  // 006B6501 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006B650A);  // 006B6505 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B650A mov edx, [esi]
    Push(c, c.eax);  // 006B650C push eax
    Push(c, c.ecx);  // 006B650D push ecx
    c.eax = c.esp;  // 006B650E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B6510 mov [esp+0x30], esp
    Push(c, 0x135ED0u);  // 006B6514 push 0x135ED0
    Push(c, c.ebp);  // 006B6519 push ebp
    Push(c, c.ebp);  // 006B651A push ebp
    Push(c, c.ebp);  // 006B651B push ebp
    Push(c, c.ebp);  // 006B651C push ebp
    W8(c.esp + 0x5Cu, uint8_t(0x19u));  // 006B651D mov byte ptr [esp+0x5C], 0x19
    W32(c.eax, c.edx);  // 006B6522 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006B6529);  // 006B6524 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B6529 add esp, 0x1C
    c.ecx = c.esp + 0x20u;  // 006B652C lea ecx, [esp+0x20]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B6530 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B6539);  // 006B6534 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B6539 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B6540 jz 0x006B6547
        c.ecx = c.eax + 0x4u;  // 006B6542 lea ecx, [eax+0x04]
        goto loc_006B6549;  // 006B6545 jmp 0x006B6549
    }
    c.ecx = 0u;  // 006B6547 xor ecx, ecx
loc_006B6549:
    c.eax = 0x3C3A3032u;  // 006B6549 mov eax, 0x3C3A3032
    Push(c, c.eax);  // 006B654E push eax
    Push(c, c.ecx);  // 006B654F push ecx
    c.ecx = R32(c.ecx);  // 006B6550 mov ecx, [ecx]
    c.eax = c.esp;  // 006B6552 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B6554 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006B6558 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006B655F);  // 006B655A call 0x0011E570
    c.eax = R32(0x921F94u);  // 006B655F mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6564 add esp, 0x08
    if (c.eax != c.ebp) {  // 006B6569 jz 0x006B6570
        c.esi = c.eax + 0x4u;  // 006B656B lea esi, [eax+0x04]
        goto loc_006B6572;  // 006B656E jmp 0x006B6572
    }
    c.esi = 0u;  // 006B6570 xor esi, esi
loc_006B6572:
    Push(c, 0x8185F0u);  // 006B6572 push 0x8185F0
    c.ecx = c.esp + 0x28u;  // 006B6577 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006B6580);  // 006B657B call 0x0011EB50
    c.edx = R32(c.esi);  // 006B6580 mov edx, [esi]
    Push(c, c.eax);  // 006B6582 push eax
    Push(c, c.ecx);  // 006B6583 push ecx
    c.eax = c.esp;  // 006B6584 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B6586 mov [esp+0x30], esp
    Push(c, 0x135ED0u);  // 006B658A push 0x135ED0
    Push(c, c.ebp);  // 006B658F push ebp
    Push(c, c.ebp);  // 006B6590 push ebp
    Push(c, c.ebp);  // 006B6591 push ebp
    Push(c, c.ebp);  // 006B6592 push ebp
    W8(c.esp + 0x5Cu, uint8_t(0x1Au));  // 006B6593 mov byte ptr [esp+0x5C], 0x1A
    W32(c.eax, c.edx);  // 006B6598 mov [eax], edx
    CallAt(c, 0x0045A7C0, 0x006B659F);  // 006B659A call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006B659F add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 006B65A2 lea ecx, [esp+0x24]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 006B65A6 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011D640, 0x006B65AF);  // 006B65AA call 0x0011D640
    c.eax = R32(0x921F94u);  // 006B65AF mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006B65B6 jz 0x006B65BD
        c.esi = c.eax + 0x4u;  // 006B65B8 lea esi, [eax+0x04]
        goto loc_006B65BF;  // 006B65BB jmp 0x006B65BF
    }
    c.esi = 0u;  // 006B65BD xor esi, esi
loc_006B65BF:
    Push(c, c.ecx);  // 006B65BF push ecx
    c.ecx = c.esp;  // 006B65C0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B65C2 mov [esp+0x2C], esp
    Push(c, 0x816290u);  // 006B65C6 push 0x816290
    CallAt(c, 0x0011EB50, 0x006B65D0);  // 006B65CB call 0x0011EB50
    Push(c, c.ecx);  // 006B65D0 push ecx
    c.ecx = R32(c.esi);  // 006B65D1 mov ecx, [esi]
    c.eax = c.esp;  // 006B65D3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B65D5 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006B65D9 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x006B65E0);  // 006B65DB call 0x0013DDF0
    c.eax = R32(0x921F94u);  // 006B65E0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B65E5 add esp, 0x08
    if (c.eax != c.ebp) {  // 006B65EA jz 0x006B65F1
        c.esi = c.eax + 0x4u;  // 006B65EC lea esi, [eax+0x04]
        goto loc_006B65F3;  // 006B65EF jmp 0x006B65F3
    }
    c.esi = 0u;  // 006B65F1 xor esi, esi
loc_006B65F3:
    Push(c, c.ecx);  // 006B65F3 push ecx
    c.ecx = c.esp;  // 006B65F4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B65F6 mov [esp+0x2C], esp
    Push(c, 0x81627Cu);  // 006B65FA push 0x81627C
    CallAt(c, 0x0011EB50, 0x006B6604);  // 006B65FF call 0x0011EB50
    c.edx = R32(c.esi);  // 006B6604 mov edx, [esi]
    Push(c, c.ecx);  // 006B6606 push ecx
    c.eax = c.esp;  // 006B6607 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B6609 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006B660D mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x006B6614);  // 006B660F call 0x0013DDF0
    c.eax = R32(0x921F94u);  // 006B6614 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6619 add esp, 0x08
    if (c.eax != c.ebp) {  // 006B661E jz 0x006B6625
        c.esi = c.eax + 0x4u;  // 006B6620 lea esi, [eax+0x04]
        goto loc_006B6627;  // 006B6623 jmp 0x006B6627
    }
    c.esi = 0u;  // 006B6625 xor esi, esi
loc_006B6627:
    Push(c, c.ecx);  // 006B6627 push ecx
    c.ecx = c.esp;  // 006B6628 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B662A mov [esp+0x2C], esp
    Push(c, 0x816268u);  // 006B662E push 0x816268
    CallAt(c, 0x0011EB50, 0x006B6638);  // 006B6633 call 0x0011EB50
    Push(c, c.ecx);  // 006B6638 push ecx
    c.ecx = R32(c.esi);  // 006B6639 mov ecx, [esi]
    c.eax = c.esp;  // 006B663B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B663D mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006B6641 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x006B6648);  // 006B6643 call 0x0013DDF0
    c.eax = R32(0x921F94u);  // 006B6648 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B664D add esp, 0x08
    if (c.eax != c.ebp) {  // 006B6652 jz 0x006B6659
        c.esi = c.eax + 0x4u;  // 006B6654 lea esi, [eax+0x04]
        goto loc_006B665B;  // 006B6657 jmp 0x006B665B
    }
    c.esi = 0u;  // 006B6659 xor esi, esi
loc_006B665B:
    Push(c, c.ecx);  // 006B665B push ecx
    c.ecx = c.esp;  // 006B665C mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B665E mov [esp+0x2C], esp
    Push(c, 0x8185ACu);  // 006B6662 push 0x8185AC
    CallAt(c, 0x0011EB50, 0x006B666C);  // 006B6667 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B666C mov edx, [esi]
    Push(c, c.ecx);  // 006B666E push ecx
    c.eax = c.esp;  // 006B666F mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B6671 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006B6675 mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x006B667C);  // 006B6677 call 0x0013DDF0
    c.eax = R32(0x921F94u);  // 006B667C mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B6681 add esp, 0x08
    if (c.eax != c.ebp) {  // 006B6686 jz 0x006B668D
        c.esi = c.eax + 0x4u;  // 006B6688 lea esi, [eax+0x04]
        goto loc_006B668F;  // 006B668B jmp 0x006B668F
    }
    c.esi = 0u;  // 006B668D xor esi, esi
loc_006B668F:
    Push(c, c.ecx);  // 006B668F push ecx
    c.ecx = c.esp;  // 006B6690 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B6692 mov [esp+0x2C], esp
    Push(c, 0x818598u);  // 006B6696 push 0x818598
    CallAt(c, 0x0011EB50, 0x006B66A0);  // 006B669B call 0x0011EB50
    Push(c, c.ecx);  // 006B66A0 push ecx
    c.ecx = R32(c.esi);  // 006B66A1 mov ecx, [esi]
    c.eax = c.esp;  // 006B66A3 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B66A5 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006B66A9 mov [eax], ecx
    CallAt(c, 0x0013DDF0, 0x006B66B0);  // 006B66AB call 0x0013DDF0
    c.eax = R32(0x921F94u);  // 006B66B0 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006B66B5 add esp, 0x08
    if (c.eax != c.ebp) {  // 006B66BA jz 0x006B66C1
        c.esi = c.eax + 0x4u;  // 006B66BC lea esi, [eax+0x04]
        goto loc_006B66C3;  // 006B66BF jmp 0x006B66C3
    }
    c.esi = 0u;  // 006B66C1 xor esi, esi
loc_006B66C3:
    Push(c, c.ecx);  // 006B66C3 push ecx
    c.ecx = c.esp;  // 006B66C4 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B66C6 mov [esp+0x2C], esp
    Push(c, 0x818584u);  // 006B66CA push 0x818584
    CallAt(c, 0x0011EB50, 0x006B66D4);  // 006B66CF call 0x0011EB50
    c.edx = R32(c.esi);  // 006B66D4 mov edx, [esi]
    Push(c, c.ecx);  // 006B66D6 push ecx
    c.eax = c.esp;  // 006B66D7 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006B66D9 mov [esp+0x30], esp
    W32(c.eax, c.edx);  // 006B66DD mov [eax], edx
    CallAt(c, 0x0013DDF0, 0x006B66E4);  // 006B66DF call 0x0013DDF0
    Push(c, 0x40A00000u);  // 006B66E4 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006B66EE);  // 006B66E9 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006B66EE mov eax, [0x00921F94]
    c.esp = c.esp + 0xCu;  // 006B66F3 add esp, 0x0C
    if (c.eax != c.ebp) {  // 006B66F8 jz 0x006B66FF
        c.esi = c.eax + 0x4u;  // 006B66FA lea esi, [eax+0x04]
        goto loc_006B6701;  // 006B66FD jmp 0x006B6701
    }
    c.esi = 0u;  // 006B66FF xor esi, esi
loc_006B6701:
    Push(c, c.ecx);  // 006B6701 push ecx
    c.eax = c.esp;  // 006B6702 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B6704 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B6708 mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B670B mov eax, edi
    Push(c, c.eax);  // 006B670D push eax
    Push(c, c.ecx);  // 006B670E push ecx
    c.ecx = c.esp;  // 006B670F mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6711 mov [esp+0x34], esp
    Push(c, 0x816290u);  // 006B6715 push 0x816290
    CallAt(c, 0x0011EB50, 0x006B671F);  // 006B671A call 0x0011EB50
    Push(c, c.ecx);  // 006B671F push ecx
    c.ecx = R32(c.esi);  // 006B6720 mov ecx, [esi]
    c.eax = c.esp;  // 006B6722 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B6724 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006B6728 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B672F);  // 006B672A call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B672F mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B6734 add esp, 0x10
    if (c.eax != c.ebp) {  // 006B6739 jz 0x006B6740
        c.esi = c.eax + 0x4u;  // 006B673B lea esi, [eax+0x04]
        goto loc_006B6742;  // 006B673E jmp 0x006B6742
    }
    c.esi = 0u;  // 006B6740 xor esi, esi
loc_006B6742:
    Push(c, c.ecx);  // 006B6742 push ecx
    c.eax = c.esp;  // 006B6743 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B6745 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B6749 mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B674C mov eax, edi
    Push(c, c.eax);  // 006B674E push eax
    Push(c, c.ecx);  // 006B674F push ecx
    c.ecx = c.esp;  // 006B6750 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6752 mov [esp+0x34], esp
    Push(c, 0x81627Cu);  // 006B6756 push 0x81627C
    CallAt(c, 0x0011EB50, 0x006B6760);  // 006B675B call 0x0011EB50
    c.edx = R32(c.esi);  // 006B6760 mov edx, [esi]
    Push(c, c.ecx);  // 006B6762 push ecx
    c.eax = c.esp;  // 006B6763 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B6765 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006B6769 mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B6770);  // 006B676B call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B6770 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B6775 add esp, 0x10
    if (c.eax != c.ebp) {  // 006B677A jz 0x006B6781
        c.esi = c.eax + 0x4u;  // 006B677C lea esi, [eax+0x04]
        goto loc_006B6783;  // 006B677F jmp 0x006B6783
    }
    c.esi = 0u;  // 006B6781 xor esi, esi
loc_006B6783:
    Push(c, c.ecx);  // 006B6783 push ecx
    c.eax = c.esp;  // 006B6784 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B6786 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B678A mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B678D mov eax, edi
    Push(c, c.eax);  // 006B678F push eax
    Push(c, c.ecx);  // 006B6790 push ecx
    c.ecx = c.esp;  // 006B6791 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6793 mov [esp+0x34], esp
    Push(c, 0x816268u);  // 006B6797 push 0x816268
    CallAt(c, 0x0011EB50, 0x006B67A1);  // 006B679C call 0x0011EB50
    Push(c, c.ecx);  // 006B67A1 push ecx
    c.ecx = R32(c.esi);  // 006B67A2 mov ecx, [esi]
    c.eax = c.esp;  // 006B67A4 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B67A6 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006B67AA mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B67B1);  // 006B67AC call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B67B1 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B67B6 add esp, 0x10
    if (c.eax != c.ebp) {  // 006B67BB jz 0x006B67C2
        c.esi = c.eax + 0x4u;  // 006B67BD lea esi, [eax+0x04]
        goto loc_006B67C4;  // 006B67C0 jmp 0x006B67C4
    }
    c.esi = 0u;  // 006B67C2 xor esi, esi
loc_006B67C4:
    Push(c, c.ecx);  // 006B67C4 push ecx
    c.eax = c.esp;  // 006B67C5 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B67C7 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B67CB mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B67CE mov eax, edi
    Push(c, c.eax);  // 006B67D0 push eax
    Push(c, c.ecx);  // 006B67D1 push ecx
    c.ecx = c.esp;  // 006B67D2 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B67D4 mov [esp+0x34], esp
    Push(c, 0x8185ACu);  // 006B67D8 push 0x8185AC
    CallAt(c, 0x0011EB50, 0x006B67E2);  // 006B67DD call 0x0011EB50
    c.edx = R32(c.esi);  // 006B67E2 mov edx, [esi]
    Push(c, c.ecx);  // 006B67E4 push ecx
    c.eax = c.esp;  // 006B67E5 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B67E7 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006B67EB mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B67F2);  // 006B67ED call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B67F2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B67F7 add esp, 0x10
    if (c.eax != c.ebp) {  // 006B67FC jz 0x006B6803
        c.esi = c.eax + 0x4u;  // 006B67FE lea esi, [eax+0x04]
        goto loc_006B6805;  // 006B6801 jmp 0x006B6805
    }
    c.esi = 0u;  // 006B6803 xor esi, esi
loc_006B6805:
    Push(c, c.ecx);  // 006B6805 push ecx
    c.eax = c.esp;  // 006B6806 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B6808 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B680C mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B680F mov eax, edi
    Push(c, c.eax);  // 006B6811 push eax
    Push(c, c.ecx);  // 006B6812 push ecx
    c.ecx = c.esp;  // 006B6813 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6815 mov [esp+0x34], esp
    Push(c, 0x818598u);  // 006B6819 push 0x818598
    CallAt(c, 0x0011EB50, 0x006B6823);  // 006B681E call 0x0011EB50
    Push(c, c.ecx);  // 006B6823 push ecx
    c.ecx = R32(c.esi);  // 006B6824 mov ecx, [esi]
    c.eax = c.esp;  // 006B6826 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B6828 mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006B682C mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B6833);  // 006B682E call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B6833 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B6838 add esp, 0x10
    if (c.eax != c.ebp) {  // 006B683D jz 0x006B6844
        c.esi = c.eax + 0x4u;  // 006B683F lea esi, [eax+0x04]
        goto loc_006B6846;  // 006B6842 jmp 0x006B6846
    }
    c.esi = 0u;  // 006B6844 xor esi, esi
loc_006B6846:
    Push(c, c.ecx);  // 006B6846 push ecx
    c.eax = c.esp;  // 006B6847 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B6849 mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B684D mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B6850 mov eax, edi
    Push(c, c.eax);  // 006B6852 push eax
    Push(c, c.ecx);  // 006B6853 push ecx
    c.ecx = c.esp;  // 006B6854 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6856 mov [esp+0x34], esp
    Push(c, 0x818584u);  // 006B685A push 0x818584
    CallAt(c, 0x0011EB50, 0x006B6864);  // 006B685F call 0x0011EB50
    c.edx = R32(c.esi);  // 006B6864 mov edx, [esi]
    Push(c, c.ecx);  // 006B6866 push ecx
    c.eax = c.esp;  // 006B6867 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B6869 mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006B686D mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B6874);  // 006B686F call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B6874 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B6879 add esp, 0x10
    if (c.eax != c.ebp) {  // 006B687E jz 0x006B6885
        c.esi = c.eax + 0x4u;  // 006B6880 lea esi, [eax+0x04]
        goto loc_006B6887;  // 006B6883 jmp 0x006B6887
    }
    c.esi = 0u;  // 006B6885 xor esi, esi
loc_006B6887:
    Push(c, c.ecx);  // 006B6887 push ecx
    c.eax = c.esp;  // 006B6888 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B688A mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B688E mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B6891 mov eax, edi
    Push(c, c.eax);  // 006B6893 push eax
    Push(c, c.ecx);  // 006B6894 push ecx
    c.ecx = c.esp;  // 006B6895 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6897 mov [esp+0x34], esp
    Push(c, 0x8185F0u);  // 006B689B push 0x8185F0
    CallAt(c, 0x0011EB50, 0x006B68A5);  // 006B68A0 call 0x0011EB50
    Push(c, c.ecx);  // 006B68A5 push ecx
    c.ecx = R32(c.esi);  // 006B68A6 mov ecx, [esi]
    c.eax = c.esp;  // 006B68A8 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B68AA mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006B68AE mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B68B5);  // 006B68B0 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B68B5 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B68BA add esp, 0x10
    if (c.eax != c.ebp) {  // 006B68BF jz 0x006B68C6
        c.esi = c.eax + 0x4u;  // 006B68C1 lea esi, [eax+0x04]
        goto loc_006B68C8;  // 006B68C4 jmp 0x006B68C8
    }
    c.esi = 0u;  // 006B68C6 xor esi, esi
loc_006B68C8:
    Push(c, c.ecx);  // 006B68C8 push ecx
    c.eax = c.esp;  // 006B68C9 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B68CB mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B68CF mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B68D2 mov eax, edi
    Push(c, c.eax);  // 006B68D4 push eax
    Push(c, c.ecx);  // 006B68D5 push ecx
    c.ecx = c.esp;  // 006B68D6 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B68D8 mov [esp+0x34], esp
    Push(c, 0x818574u);  // 006B68DC push 0x818574
    CallAt(c, 0x0011EB50, 0x006B68E6);  // 006B68E1 call 0x0011EB50
    c.edx = R32(c.esi);  // 006B68E6 mov edx, [esi]
    Push(c, c.ecx);  // 006B68E8 push ecx
    c.eax = c.esp;  // 006B68E9 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B68EB mov [esp+0x38], esp
    W32(c.eax, c.edx);  // 006B68EF mov [eax], edx
    CallAt(c, 0x006A8FA0, 0x006B68F6);  // 006B68F1 call 0x006A8FA0
    c.eax = R32(0x921F94u);  // 006B68F6 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B68FB add esp, 0x10
    if (c.eax != c.ebp) {  // 006B6900 jz 0x006B6907
        c.esi = c.eax + 0x4u;  // 006B6902 lea esi, [eax+0x04]
        goto loc_006B6909;  // 006B6905 jmp 0x006B6909
    }
    c.esi = 0u;  // 006B6907 xor esi, esi
loc_006B6909:
    Push(c, c.ecx);  // 006B6909 push ecx
    c.eax = c.esp;  // 006B690A mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006B690C mov [esp+0x2C], esp
    W8(c.eax, uint8_t(0x0u));  // 006B6910 mov byte ptr [eax], 0x00
    c.eax = c.edi;  // 006B6913 mov eax, edi
    Push(c, c.eax);  // 006B6915 push eax
    Push(c, c.ecx);  // 006B6916 push ecx
    c.ecx = c.esp;  // 006B6917 mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006B6919 mov [esp+0x34], esp
    Push(c, 0x8185C0u);  // 006B691D push 0x8185C0
    CallAt(c, 0x0011EB50, 0x006B6927);  // 006B6922 call 0x0011EB50
    Push(c, c.ecx);  // 006B6927 push ecx
    c.ecx = R32(c.esi);  // 006B6928 mov ecx, [esi]
    c.eax = c.esp;  // 006B692A mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006B692C mov [esp+0x38], esp
    W32(c.eax, c.ecx);  // 006B6930 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006B6937);  // 006B6932 call 0x006A8FA0
    c.eax = R32(c.esp + 0x3Cu);  // 006B6937 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x10u;  // 006B693B add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x40u, 0xFFFFFFFFu);  // 006B6940 mov dword ptr [esp+0x40], 0xFFFFFFFF
    if (ua != ub) {  // 006B6948 jz 0x006B6953
        Push(c, c.eax);  // 006B694A push eax
        CallAt(c, 0x002F5E10, 0x006B6950);  // 006B694B call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B6950 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006B6953 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006B6957 pop edi
    c.esi = Pop(c);  // 006B6958 pop esi
    c.ebp = Pop(c);  // 006B6959 pop ebp
    W32(c.fs_base, c.ecx);  // 006B695A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B6961 pop ebx
    c.esp = c.esp + 0x34u;  // 006B6962 add esp, 0x34
    return Ret(c);  // 006B6965 ret
}

// BroLvl_omaha_beach_BunkerMortarSpotter_WaitTill_6CAB10 (006CAB10): the texts trigger_bunker_anim, JCauto517, trigger_mortar_spotted_1, bunker_mortar_spotter_1, finished spawning, spotter, bunker_mortar_loader_1, loader, mortar_pit_destroyed, jcauto9334, JCauto519, trigger_mortar_spotted_2, trigger_mortar_spotted_3, bunker_mortar_spotter_2, bunker_mortar_loader_2, bunker_mortar_spotter_3, bunker_mortar_loader_3; calls BroLvl_omaheach_RegisterAnimSet, ScriptString_FromText, ScriptString_Release, Scr_WaitTill, DynArray_Resize, ScrWait_NotifyName, Scr_StartThread_ent_str_f_f_OMAHEACH_6D1070; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922520; an SEH frame
void BroLvl_omaha_beach_BunkerMortarSpotter_WaitTill_6CAB10(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006CAB10 push 0xFFFFFFFF
    Push(c, 0x35EF76u);  // 006CAB12 push 0x35EF76
    c.eax = R32(c.fs_base);  // 006CAB17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006CAB1D push eax
    W32(c.fs_base, c.esp);  // 006CAB1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006CAB25 sub esp, 0x10
    Push(c, c.ebx);  // 006CAB28 push ebx
    Push(c, c.ebp);  // 006CAB29 push ebp
    Push(c, c.esi);  // 006CAB2A push esi
    Push(c, c.edi);  // 006CAB2B push edi
    CallAt(c, 0x006C8B50, 0x006CAB31);  // 006CAB2C call 0x006C8B50
    Push(c, 0x8195F0u);  // 006CAB31 push 0x8195F0
    c.ecx = c.esp + 0x14u;  // 006CAB36 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CAB3F);  // 006CAB3A call 0x0011EB50
    Push(c, 0x0u);  // 006CAB3F push 0x00
    Push(c, 0x0u);  // 006CAB41 push 0x00
    Push(c, 0x0u);  // 006CAB43 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006CAB45 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CAB49 push 0xD786B4C
    Push(c, c.eax);  // 006CAB4E push eax
    W32(c.esp + 0x3Cu, 0x0u);  // 006CAB4F mov dword ptr [esp+0x3C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006CAB5D);  // 006CAB57 call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006CAB5D or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006CAB60 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CAB63 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006CAB67 mov esi, eax
    W32(c.esp + 0x28u, c.ebx);  // 006CAB69 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CAB72);  // 006CAB6D call 0x0011D640
    c.eax = 0xE2A210CFu;  // 006CAB72 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006CAB77 push eax
    Push(c, c.ecx);  // 006CAB78 push ecx
    c.eax = c.esp;  // 006CAB79 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006CAB7B mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 006CAB7F mov [eax], esi
    CallAt(c, 0x0011E570, 0x006CAB86);  // 006CAB81 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006CAB86 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006CAB8B add esp, 0x08
    if (c.eax != 0) {  // 006CAB90 jz 0x006CAB97
        c.eax = c.eax + 0x4u;  // 006CAB92 add eax, 0x04
        goto loc_006CAB99;  // 006CAB95 jmp 0x006CAB99
    }
    c.eax = 0u;  // 006CAB97 xor eax, eax
loc_006CAB99:
    c.esi = R32(c.eax);  // 006CAB99 mov esi, [eax]
    Push(c, 0xCu);  // 006CAB9B push 0x0C
    CallAt(c, R32(0x922928u), 0x006CABA3);  // 006CAB9D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CABA3 add esp, 0x04
    if (c.eax != 0) {  // 006CABA8 jz 0x006CABBC
        W32(c.eax, 0x7F5BA0u);  // 006CABAA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B1F10u);  // 006CABB0 mov dword ptr [eax+0x04], 0x6B1F10
        W32(c.eax + 0x8u, c.esi);  // 006CABB7 mov [eax+0x08], esi
        goto loc_006CABBE;  // 006CABBA jmp 0x006CABBE
    }
    c.eax = 0u;  // 006CABBC xor eax, eax
loc_006CABBE:
    Push(c, 0x0u);  // 006CABBE push 0x00
    Push(c, c.eax);  // 006CABC0 push eax
    Push(c, c.esi);  // 006CABC1 push esi
    Push(c, 0x0u);  // 006CABC2 push 0x00
    Push(c, 0x0u);  // 006CABC4 push 0x00
    Push(c, 0x0u);  // 006CABC6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CABCE);  // 006CABC8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CABCE add esp, 0x18
    Push(c, 0x8195E4u);  // 006CABD1 push 0x8195E4
    c.ecx = c.esp + 0x14u;  // 006CABD6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CABDF);  // 006CABDA call 0x0011EB50
    Push(c, 0x0u);  // 006CABDF push 0x00
    Push(c, 0x0u);  // 006CABE1 push 0x00
    Push(c, 0x0u);  // 006CABE3 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 006CABE5 lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CABE9 push 0xD786B4C
    c.ebp = 0x1u;  // 006CABEE mov ebp, 0x01
    Push(c, c.ecx);  // 006CABF3 push ecx
    W32(c.esp + 0x3Cu, c.ebp);  // 006CABF4 mov [esp+0x3C], ebp
    CallAt(c, R32(0x9221C4u), 0x006CABFE);  // 006CABF8 call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006CABFE mov esi, [0x00921F94]
    c.esi = c.esi + 0xA48u;  // 006CAC04 add esi, 0xA48
    c.edi = c.eax;  // 006CAC0A mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CAC0C mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006CAC0F add esp, 0x14
    if (c.eax <= c.ebp) {  // 006CAC14 jnbe 0x006CAC21
        Push(c, 0x5u);  // 006CAC16 push 0x05
        Push(c, 0x2u);  // 006CAC18 push 0x02
        c.ecx = c.esi;  // 006CAC1A mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAC21);  // 006CAC1C call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CAC21 mov eax, [esi]
    c.eax = c.eax + 0x4u;  // 006CAC23 add eax, 0x04
    c.ecx = c.esp + 0x10u;  // 006CAC26 lea ecx, [esp+0x10]
    W32(c.eax, c.edi);  // 006CAC2A mov [eax], edi
    W32(c.esp + 0x28u, c.ebx);  // 006CAC2C mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CAC35);  // 006CAC30 call 0x0011D640
    Push(c, 0x8195C8u);  // 006CAC35 push 0x8195C8
    c.ecx = c.esp + 0x14u;  // 006CAC3A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CAC43);  // 006CAC3E call 0x0011EB50
    Push(c, 0x0u);  // 006CAC43 push 0x00
    Push(c, 0x0u);  // 006CAC45 push 0x00
    Push(c, 0x0u);  // 006CAC47 push 0x00
    c.edx = c.esp + 0x1Cu;  // 006CAC49 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CAC4D push 0xD786B4C
    Push(c, c.edx);  // 006CAC52 push edx
    W32(c.esp + 0x3Cu, 0x2u);  // 006CAC53 mov dword ptr [esp+0x3C], 0x02
    CallAt(c, R32(0x9221C4u), 0x006CAC61);  // 006CAC5B call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CAC61 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006CAC64 lea ecx, [esp+0x10]
    W32(c.esp + 0x14u, c.eax);  // 006CAC68 mov [esp+0x14], eax
    W32(c.esp + 0x28u, c.ebx);  // 006CAC6C mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CAC75);  // 006CAC70 call 0x0011D640
    Push(c, 0x8195B0u);  // 006CAC75 push 0x8195B0
    c.ecx = c.esp + 0x14u;  // 006CAC7A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CAC83);  // 006CAC7E call 0x0011EB50
    Push(c, 0x0u);  // 006CAC83 push 0x00
    Push(c, 0x0u);  // 006CAC85 push 0x00
    Push(c, 0x0u);  // 006CAC87 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006CAC89 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CAC8D push 0xD786B4C
    Push(c, c.eax);  // 006CAC92 push eax
    W32(c.esp + 0x3Cu, 0x3u);  // 006CAC93 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221C4u), 0x006CACA1);  // 006CAC9B call [0x009221C4]
    Push(c, 0x0u);  // 006CACA1 push 0x00
    Push(c, c.eax);  // 006CACA3 push eax
    CallAt(c, R32(0x922520u), 0x006CACAA);  // 006CACA4 call [0x00922520]
    c.esi = R32(0x921F94u);  // 006CACAA mov esi, [0x00921F94]
    c.esi = c.esi + 0x8A4u;  // 006CACB0 add esi, 0x8A4
    c.edi = c.eax;  // 006CACB6 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CACB8 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 006CACBB add esp, 0x1C
    if (c.eax <= c.ebp) {  // 006CACC0 jnbe 0x006CACCD
        Push(c, 0x5u);  // 006CACC2 push 0x05
        Push(c, 0x2u);  // 006CACC4 push 0x02
        c.ecx = c.esi;  // 006CACC6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CACCD);  // 006CACC8 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CACCD mov esi, [esi]
    c.esi = c.esi + 0x4u;  // 006CACCF add esi, 0x04
    c.ecx = c.esp + 0x10u;  // 006CACD2 lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006CACD6 mov [esi], edi
    W32(c.esp + 0x28u, c.ebx);  // 006CACD8 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CACE1);  // 006CACDC call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CACE1 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CACE7 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CACED add esi, 0x8A4
    if (c.eax <= c.ebp) {  // 006CACF5 jnbe 0x006CAD02
        Push(c, 0x5u);  // 006CACF7 push 0x05
        Push(c, 0x2u);  // 006CACF9 push 0x02
        c.ecx = c.esi;  // 006CACFB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAD02);  // 006CACFD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CAD02 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 006CAD04 mov edx, [eax+0x04]
    Push(c, 0x7F6000u);  // 006CAD07 push 0x7F6000
    Push(c, c.ecx);  // 006CAD0C push ecx
    c.eax = c.eax + 0x4u;  // 006CAD0D add eax, 0x04
    c.ecx = c.esp;  // 006CAD10 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006CAD12 mov [esp+0x20], esp
    W32(c.ecx, c.edx);  // 006CAD16 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006CAD1D);  // 006CAD18 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CAD1D add esp, 0x08
    Push(c, 0x836870u);  // 006CAD20 push 0x836870
    c.ecx = c.esp + 0x1Cu;  // 006CAD25 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x006CAD2E);  // 006CAD29 call 0x0011EB50
    c.ebx = c.eax;  // 006CAD2E mov ebx, eax
    c.esi = R32(0x921F94u);  // 006CAD30 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA50u);  // 006CAD36 mov eax, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006CAD3C add esi, 0xA48
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0x4u);  // 006CAD44 mov dword ptr [esp+0x28], 0x04
    W32(c.esp + 0x10u, c.ebp);  // 006CAD4C mov [esp+0x10], ebp
    if (ua <= ub) {  // 006CAD50 jnbe 0x006CAD5D
        Push(c, 0x5u);  // 006CAD52 push 0x05
        Push(c, 0x2u);  // 006CAD54 push 0x02
        c.ecx = c.esi;  // 006CAD56 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAD5D);  // 006CAD58 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CAD5D mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CAD63 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CAD65 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CAD6B add edi, 0x8A4
    c.esi = c.esi + 0x4u;  // 006CAD71 add esi, 0x04
    if (c.eax <= c.ebp) {  // 006CAD76 jnbe 0x006CAD83
        Push(c, 0x5u);  // 006CAD78 push 0x05
        Push(c, 0x2u);  // 006CAD7A push 0x02
        c.ecx = c.edi;  // 006CAD7C mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CAD83);  // 006CAD7E call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006CAD83 mov eax, [edi]
    c.edx = R32(c.eax + 0x4u);  // 006CAD85 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 006CAD88 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006CAD8C push ecx
    Push(c, c.ebx);  // 006CAD8D push ebx
    Push(c, c.esi);  // 006CAD8E push esi
    Push(c, c.ecx);  // 006CAD8F push ecx
    c.ecx = c.esp;  // 006CAD90 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CAD92 mov [esp+0x2C], esp
    Push(c, 0x6C8D10u);  // 006CAD96 push 0x6C8D10
    Push(c, 0x0u);  // 006CAD9B push 0x00
    Push(c, 0x0u);  // 006CAD9D push 0x00
    c.eax = c.eax + 0x4u;  // 006CAD9F add eax, 0x04
    Push(c, 0x0u);  // 006CADA2 push 0x00
    Push(c, 0x0u);  // 006CADA4 push 0x00
    W32(c.ecx, c.edx);  // 006CADA6 mov [ecx], edx
    CallAt(c, 0x006D1070, 0x006CADAD);  // 006CADA8 call 0x006D1070
    c.esp = c.esp + 0x24u;  // 006CADAD add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 006CADB0 lea ecx, [esp+0x18]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CADB4 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CADC1);  // 006CADBC call 0x0011D640
    Push(c, 0x819598u);  // 006CADC1 push 0x819598
    c.ecx = c.esp + 0x14u;  // 006CADC6 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CADCF);  // 006CADCA call 0x0011EB50
    Push(c, 0x0u);  // 006CADCF push 0x00
    Push(c, 0x0u);  // 006CADD1 push 0x00
    Push(c, 0x0u);  // 006CADD3 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006CADD5 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006CADD9 push 0xD786B4C
    Push(c, c.eax);  // 006CADDE push eax
    W32(c.esp + 0x3Cu, 0x5u);  // 006CADDF mov dword ptr [esp+0x3C], 0x05
    CallAt(c, R32(0x9221C4u), 0x006CADED);  // 006CADE7 call [0x009221C4]
    Push(c, 0x0u);  // 006CADED push 0x00
    Push(c, c.eax);  // 006CADEF push eax
    CallAt(c, R32(0x922520u), 0x006CADF6);  // 006CADF0 call [0x00922520]
    c.esi = R32(0x921F94u);  // 006CADF6 mov esi, [0x00921F94]
    c.esi = c.esi + 0x8A4u;  // 006CADFC add esi, 0x8A4
    c.edi = c.eax;  // 006CAE02 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CAE04 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 006CAE07 add esp, 0x1C
    if (c.eax <= 0x2u) {  // 006CAE0D jnbe 0x006CAE1A
        Push(c, 0x6u);  // 006CAE0F push 0x06
        Push(c, 0x3u);  // 006CAE11 push 0x03
        c.ecx = c.esi;  // 006CAE13 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAE1A);  // 006CAE15 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CAE1A mov esi, [esi]
    c.esi = c.esi + 0x8u;  // 006CAE1C add esi, 0x08
    c.ecx = c.esp + 0x10u;  // 006CAE1F lea ecx, [esp+0x10]
    W32(c.esi, c.edi);  // 006CAE23 mov [esi], edi
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CAE25 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CAE32);  // 006CAE2D call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CAE32 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CAE38 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CAE3E add esi, 0x8A4
    if (c.eax <= 0x2u) {  // 006CAE47 jnbe 0x006CAE54
        Push(c, 0x6u);  // 006CAE49 push 0x06
        Push(c, 0x3u);  // 006CAE4B push 0x03
        c.ecx = c.esi;  // 006CAE4D mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAE54);  // 006CAE4F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CAE54 mov eax, [esi]
    c.edx = R32(c.eax + 0x8u);  // 006CAE56 mov edx, [eax+0x08]
    Push(c, 0x7F6000u);  // 006CAE59 push 0x7F6000
    Push(c, c.ecx);  // 006CAE5E push ecx
    c.eax = c.eax + 0x8u;  // 006CAE5F add eax, 0x08
    c.ecx = c.esp;  // 006CAE62 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006CAE64 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 006CAE68 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006CAE6F);  // 006CAE6A call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CAE6F add esp, 0x08
    Push(c, 0x7FF37Cu);  // 006CAE72 push 0x7FF37C
    c.ecx = c.esp + 0x14u;  // 006CAE77 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CAE80);  // 006CAE7B call 0x0011EB50
    c.ebx = c.eax;  // 006CAE80 mov ebx, eax
    c.esi = R32(0x921F94u);  // 006CAE82 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0xA50u);  // 006CAE88 mov eax, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006CAE8E add esi, 0xA48
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x28u, 0x6u);  // 006CAE96 mov dword ptr [esp+0x28], 0x06
    W32(c.esp + 0x18u, c.ebp);  // 006CAE9E mov [esp+0x18], ebp
    if (ua <= ub) {  // 006CAEA2 jnbe 0x006CAEAF
        Push(c, 0x5u);  // 006CAEA4 push 0x05
        Push(c, 0x2u);  // 006CAEA6 push 0x02
        c.ecx = c.esi;  // 006CAEA8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAEAF);  // 006CAEAA call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CAEAF mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CAEB5 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CAEB7 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CAEBD add edi, 0x8A4
    c.esi = c.esi + 0x4u;  // 006CAEC3 add esi, 0x04
    if (c.eax <= 0x2u) {  // 006CAEC9 jnbe 0x006CAED6
        Push(c, 0x6u);  // 006CAECB push 0x06
        Push(c, 0x3u);  // 006CAECD push 0x03
        c.ecx = c.edi;  // 006CAECF mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CAED6);  // 006CAED1 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006CAED6 mov eax, [edi]
    c.edx = R32(c.eax + 0x8u);  // 006CAED8 mov edx, [eax+0x08]
    c.ecx = c.esp + 0x18u;  // 006CAEDB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CAEDF push ecx
    Push(c, c.ebx);  // 006CAEE0 push ebx
    Push(c, c.esi);  // 006CAEE1 push esi
    Push(c, c.ecx);  // 006CAEE2 push ecx
    c.ecx = c.esp;  // 006CAEE3 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CAEE5 mov [esp+0x2C], esp
    Push(c, 0x6C8D10u);  // 006CAEE9 push 0x6C8D10
    Push(c, 0x0u);  // 006CAEEE push 0x00
    Push(c, 0x0u);  // 006CAEF0 push 0x00
    c.eax = c.eax + 0x8u;  // 006CAEF2 add eax, 0x08
    Push(c, 0x0u);  // 006CAEF5 push 0x00
    Push(c, 0x0u);  // 006CAEF7 push 0x00
    W32(c.ecx, c.edx);  // 006CAEF9 mov [ecx], edx
    CallAt(c, 0x006D1070, 0x006CAF00);  // 006CAEFB call 0x006D1070
    c.esp = c.esp + 0x24u;  // 006CAF00 add esp, 0x24
    c.ecx = c.esp + 0x10u;  // 006CAF03 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CAF07 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CAF14);  // 006CAF0F call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CAF14 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CAF1A mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CAF20 add esi, 0x8A4
    if (c.eax <= 0x2u) {  // 006CAF29 jnbe 0x006CAF36
        Push(c, 0x6u);  // 006CAF2B push 0x06
        Push(c, 0x3u);  // 006CAF2D push 0x03
        c.ecx = c.esi;  // 006CAF2F mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAF36);  // 006CAF31 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CAF36 mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CAF3C mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CAF3E mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CAF44 add edi, 0x8A4
    c.esi = c.esi + 0x8u;  // 006CAF4A add esi, 0x08
    if (c.eax <= c.ebp) {  // 006CAF4F jnbe 0x006CAF5C
        Push(c, 0x5u);  // 006CAF51 push 0x05
        Push(c, 0x2u);  // 006CAF53 push 0x02
        c.ecx = c.edi;  // 006CAF55 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CAF5C);  // 006CAF57 call 0x00015A90
    }
    c.ebx = R32(c.edi);  // 006CAF5C mov ebx, [edi]
    c.edi = R32(0x921F94u);  // 006CAF5E mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0xA50u);  // 006CAF64 mov eax, [edi+0xA50]
    c.edi = c.edi + 0xA48u;  // 006CAF6A add edi, 0xA48
    c.ebx = c.ebx + 0x4u;  // 006CAF70 add ebx, 0x04
    if (c.eax <= c.ebp) {  // 006CAF75 jnbe 0x006CAF82
        Push(c, 0x5u);  // 006CAF77 push 0x05
        Push(c, 0x2u);  // 006CAF79 push 0x02
        c.ecx = c.edi;  // 006CAF7B mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CAF82);  // 006CAF7D call 0x00015A90
    }
    c.edi = R32(c.edi);  // 006CAF82 mov edi, [edi]
    Push(c, 0x18u);  // 006CAF84 push 0x18
    c.edi = c.edi + 0x4u;  // 006CAF86 add edi, 0x04
    CallAt(c, R32(0x922928u), 0x006CAF8F);  // 006CAF89 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CAF8F add esp, 0x04
    if (c.eax != 0) {  // 006CAF94 jz 0x006CAFBB
        c.ecx = R32(c.esp + 0x14u);  // 006CAF96 mov ecx, [esp+0x14]
        W32(c.eax, 0x7FFB6Cu);  // 006CAF9A mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x695340u);  // 006CAFA0 mov dword ptr [eax+0x04], 0x695340
        W32(c.eax + 0x8u, c.ecx);  // 006CAFA7 mov [eax+0x08], ecx
        c.edx = R32(c.edi);  // 006CAFAA mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 006CAFAC mov [eax+0x0C], edx
        c.ecx = R32(c.ebx);  // 006CAFAF mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 006CAFB1 mov [eax+0x10], ecx
        c.edx = R32(c.esi);  // 006CAFB4 mov edx, [esi]
        W32(c.eax + 0x14u, c.edx);  // 006CAFB6 mov [eax+0x14], edx
        goto loc_006CAFBD;  // 006CAFB9 jmp 0x006CAFBD
    }
    c.eax = 0u;  // 006CAFBB xor eax, eax
loc_006CAFBD:
    Push(c, 0x0u);  // 006CAFBD push 0x00
    Push(c, c.eax);  // 006CAFBF push eax
    c.eax = R32(c.esp + 0x1Cu);  // 006CAFC0 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 006CAFC4 push eax
    Push(c, 0x0u);  // 006CAFC5 push 0x00
    Push(c, 0x0u);  // 006CAFC7 push 0x00
    Push(c, 0x0u);  // 006CAFC9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CAFD1);  // 006CAFCB call [0x0092216C]
    c.esi = R32(0x921F94u);  // 006CAFD1 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CAFD7 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CAFDD add esi, 0x8A4
    c.esp = c.esp + 0x18u;  // 006CAFE3 add esp, 0x18
    if (c.eax <= 0x2u) {  // 006CAFE9 jnbe 0x006CAFF6
        Push(c, 0x6u);  // 006CAFEB push 0x06
        Push(c, 0x3u);  // 006CAFED push 0x03
        c.ecx = c.esi;  // 006CAFEF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CAFF6);  // 006CAFF1 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CAFF6 mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CAFFC mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CAFFE mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB004 add edi, 0x8A4
    c.esi = c.esi + 0x8u;  // 006CB00A add esi, 0x08
    if (c.eax <= c.ebp) {  // 006CB00F jnbe 0x006CB01C
        Push(c, 0x5u);  // 006CB011 push 0x05
        Push(c, 0x2u);  // 006CB013 push 0x02
        c.ecx = c.edi;  // 006CB015 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB01C);  // 006CB017 call 0x00015A90
    }
    c.ebx = R32(0x921F94u);  // 006CB01C mov ebx, [0x00921F94]
    c.edi = R32(c.edi);  // 006CB022 mov edi, [edi]
    c.eax = R32(c.ebx + 0xA50u);  // 006CB024 mov eax, [ebx+0xA50]
    c.ebx = c.ebx + 0xA48u;  // 006CB02A add ebx, 0xA48
    c.edi = c.edi + 0x4u;  // 006CB030 add edi, 0x04
    if (c.eax <= c.ebp) {  // 006CB035 jnbe 0x006CB042
        Push(c, 0x5u);  // 006CB037 push 0x05
        Push(c, 0x2u);  // 006CB039 push 0x02
        c.ecx = c.ebx;  // 006CB03B mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006CB042);  // 006CB03D call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006CB042 mov eax, [ebx]
    c.ebx = R32(c.eax + 0x4u);  // 006CB044 mov ebx, [eax+0x04]
    c.eax = c.eax + 0x4u;  // 006CB047 add eax, 0x04
    Push(c, 0x14u);  // 006CB04A push 0x14
    CallAt(c, R32(0x922928u), 0x006CB052);  // 006CB04C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CB052 add esp, 0x04
    if (c.eax != 0) {  // 006CB057 jz 0x006CB075
        W32(c.eax, 0x7F4A10u);  // 006CB059 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6A1150u);  // 006CB05F mov dword ptr [eax+0x04], 0x6A1150
        W32(c.eax + 0x8u, c.ebx);  // 006CB066 mov [eax+0x08], ebx
        c.ecx = R32(c.edi);  // 006CB069 mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 006CB06B mov [eax+0x0C], ecx
        c.edx = R32(c.esi);  // 006CB06E mov edx, [esi]
        W32(c.eax + 0x10u, c.edx);  // 006CB070 mov [eax+0x10], edx
        goto loc_006CB077;  // 006CB073 jmp 0x006CB077
    }
    c.eax = 0u;  // 006CB075 xor eax, eax
loc_006CB077:
    Push(c, 0x0u);  // 006CB077 push 0x00
    Push(c, c.eax);  // 006CB079 push eax
    Push(c, c.ebx);  // 006CB07A push ebx
    Push(c, 0x0u);  // 006CB07B push 0x00
    Push(c, 0x0u);  // 006CB07D push 0x00
    Push(c, 0x0u);  // 006CB07F push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CB087);  // 006CB081 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CB087 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CB08C add esp, 0x18
    if (c.eax != 0) {  // 006CB091 jz 0x006CB098
        c.ecx = c.eax + 0x4u;  // 006CB093 lea ecx, [eax+0x04]
        goto loc_006CB09A;  // 006CB096 jmp 0x006CB09A
    }
    c.ecx = 0u;  // 006CB098 xor ecx, ecx
loc_006CB09A:
    Push(c, 0x816FA8u);  // 006CB09A push 0x816FA8
    Push(c, c.ecx);  // 006CB09F push ecx
    c.ecx = R32(c.ecx);  // 006CB0A0 mov ecx, [ecx]
    c.eax = c.esp;  // 006CB0A2 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CB0A4 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 006CB0A8 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006CB0AF);  // 006CB0AA call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CB0AF add esp, 0x08
    Push(c, 0x81958Cu);  // 006CB0B2 push 0x81958C
    c.ecx = c.esp + 0x18u;  // 006CB0B7 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB0C0);  // 006CB0BB call 0x0011EB50
    Push(c, 0x0u);  // 006CB0C0 push 0x00
    Push(c, 0x0u);  // 006CB0C2 push 0x00
    Push(c, 0x0u);  // 006CB0C4 push 0x00
    c.edx = c.esp + 0x20u;  // 006CB0C6 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB0CA push 0xD786B4C
    Push(c, c.edx);  // 006CB0CF push edx
    W32(c.esp + 0x3Cu, 0x7u);  // 006CB0D0 mov dword ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221C4u), 0x006CB0DE);  // 006CB0D8 call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006CB0DE mov esi, [0x00921F94]
    c.esi = c.esi + 0xA48u;  // 006CB0E4 add esi, 0xA48
    c.edi = c.eax;  // 006CB0EA mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CB0EC mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006CB0EF add esp, 0x14
    if (c.eax <= 0x2u) {  // 006CB0F5 jnbe 0x006CB102
        Push(c, 0x6u);  // 006CB0F7 push 0x06
        Push(c, 0x3u);  // 006CB0F9 push 0x03
        c.ecx = c.esi;  // 006CB0FB mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB102);  // 006CB0FD call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CB102 mov eax, [esi]
    c.eax = c.eax + 0x8u;  // 006CB104 add eax, 0x08
    c.ecx = c.esp + 0x14u;  // 006CB107 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 006CB10B mov [eax], edi
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CB10D mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CB11A);  // 006CB115 call 0x0011D640
    Push(c, 0x819580u);  // 006CB11A push 0x819580
    c.ecx = c.esp + 0x18u;  // 006CB11F lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB128);  // 006CB123 call 0x0011EB50
    Push(c, 0x0u);  // 006CB128 push 0x00
    Push(c, 0x0u);  // 006CB12A push 0x00
    Push(c, 0x0u);  // 006CB12C push 0x00
    c.eax = c.esp + 0x20u;  // 006CB12E lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB132 push 0xD786B4C
    Push(c, c.eax);  // 006CB137 push eax
    W32(c.esp + 0x3Cu, 0x8u);  // 006CB138 mov dword ptr [esp+0x3C], 0x08
    CallAt(c, R32(0x9221C4u), 0x006CB146);  // 006CB140 call [0x009221C4]
    c.esi = R32(0x921F94u);  // 006CB146 mov esi, [0x00921F94]
    c.esi = c.esi + 0xA48u;  // 006CB14C add esi, 0xA48
    c.edi = c.eax;  // 006CB152 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CB154 mov eax, [esi+0x08]
    c.esp = c.esp + 0x14u;  // 006CB157 add esp, 0x14
    if (c.eax <= 0x3u) {  // 006CB15D jnbe 0x006CB16A
        Push(c, 0x7u);  // 006CB15F push 0x07
        Push(c, 0x4u);  // 006CB161 push 0x04
        c.ecx = c.esi;  // 006CB163 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB16A);  // 006CB165 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CB16A mov eax, [esi]
    c.eax = c.eax + 0xCu;  // 006CB16C add eax, 0x0C
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 006CB16F or ebx, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 006CB172 lea ecx, [esp+0x14]
    W32(c.eax, c.edi);  // 006CB176 mov [eax], edi
    W32(c.esp + 0x28u, c.ebx);  // 006CB178 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CB181);  // 006CB17C call 0x0011D640
    Push(c, 0x819564u);  // 006CB181 push 0x819564
    c.ecx = c.esp + 0x18u;  // 006CB186 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB18F);  // 006CB18A call 0x0011EB50
    Push(c, 0x0u);  // 006CB18F push 0x00
    Push(c, 0x0u);  // 006CB191 push 0x00
    Push(c, 0x0u);  // 006CB193 push 0x00
    c.ecx = c.esp + 0x20u;  // 006CB195 lea ecx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB199 push 0xD786B4C
    Push(c, c.ecx);  // 006CB19E push ecx
    W32(c.esp + 0x3Cu, 0x9u);  // 006CB19F mov dword ptr [esp+0x3C], 0x09
    CallAt(c, R32(0x9221C4u), 0x006CB1AD);  // 006CB1A7 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CB1AD add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CB1B0 lea ecx, [esp+0x14]
    c.ebp = c.eax;  // 006CB1B4 mov ebp, eax
    W32(c.esp + 0x28u, c.ebx);  // 006CB1B6 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CB1BF);  // 006CB1BA call 0x0011D640
    Push(c, 0x819548u);  // 006CB1BF push 0x819548
    c.ecx = c.esp + 0x18u;  // 006CB1C4 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB1CD);  // 006CB1C8 call 0x0011EB50
    Push(c, 0x0u);  // 006CB1CD push 0x00
    Push(c, 0x0u);  // 006CB1CF push 0x00
    Push(c, 0x0u);  // 006CB1D1 push 0x00
    c.edx = c.esp + 0x20u;  // 006CB1D3 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB1D7 push 0xD786B4C
    Push(c, c.edx);  // 006CB1DC push edx
    W32(c.esp + 0x3Cu, 0xAu);  // 006CB1DD mov dword ptr [esp+0x3C], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006CB1EB);  // 006CB1E5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CB1EB add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 006CB1EE lea ecx, [esp+0x14]
    W32(c.esp + 0x10u, c.eax);  // 006CB1F2 mov [esp+0x10], eax
    W32(c.esp + 0x28u, c.ebx);  // 006CB1F6 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CB1FF);  // 006CB1FA call 0x0011D640
    Push(c, 0x819530u);  // 006CB1FF push 0x819530
    c.ecx = c.esp + 0x18u;  // 006CB204 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB20D);  // 006CB208 call 0x0011EB50
    Push(c, 0x0u);  // 006CB20D push 0x00
    Push(c, 0x0u);  // 006CB20F push 0x00
    Push(c, 0x0u);  // 006CB211 push 0x00
    c.eax = c.esp + 0x20u;  // 006CB213 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB217 push 0xD786B4C
    Push(c, c.eax);  // 006CB21C push eax
    W32(c.esp + 0x3Cu, 0xBu);  // 006CB21D mov dword ptr [esp+0x3C], 0x0B
    CallAt(c, R32(0x9221C4u), 0x006CB22B);  // 006CB225 call [0x009221C4]
    Push(c, 0x0u);  // 006CB22B push 0x00
    Push(c, c.eax);  // 006CB22D push eax
    CallAt(c, R32(0x922520u), 0x006CB234);  // 006CB22E call [0x00922520]
    c.esi = R32(0x921F94u);  // 006CB234 mov esi, [0x00921F94]
    c.esi = c.esi + 0x8A4u;  // 006CB23A add esi, 0x8A4
    c.edi = c.eax;  // 006CB240 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CB242 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 006CB245 add esp, 0x1C
    if (c.eax <= 0x3u) {  // 006CB24B jnbe 0x006CB258
        Push(c, 0x7u);  // 006CB24D push 0x07
        Push(c, 0x4u);  // 006CB24F push 0x04
        c.ecx = c.esi;  // 006CB251 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB258);  // 006CB253 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CB258 mov esi, [esi]
    c.esi = c.esi + 0xCu;  // 006CB25A add esi, 0x0C
    c.ecx = c.esp + 0x14u;  // 006CB25D lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 006CB261 mov [esi], edi
    W32(c.esp + 0x28u, c.ebx);  // 006CB263 mov [esp+0x28], ebx
    CallAt(c, 0x0011D640, 0x006CB26C);  // 006CB267 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CB26C mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB272 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB278 add esi, 0x8A4
    if (c.eax <= 0x3u) {  // 006CB281 jnbe 0x006CB28E
        Push(c, 0x7u);  // 006CB283 push 0x07
        Push(c, 0x4u);  // 006CB285 push 0x04
        c.ecx = c.esi;  // 006CB287 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB28E);  // 006CB289 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CB28E mov eax, [esi]
    c.edx = R32(c.eax + 0xCu);  // 006CB290 mov edx, [eax+0x0C]
    Push(c, 0x7F6000u);  // 006CB293 push 0x7F6000
    Push(c, c.ecx);  // 006CB298 push ecx
    c.eax = c.eax + 0xCu;  // 006CB299 add eax, 0x0C
    c.ecx = c.esp;  // 006CB29C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006CB29E mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 006CB2A2 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006CB2A9);  // 006CB2A4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CB2A9 add esp, 0x08
    Push(c, 0x836870u);  // 006CB2AC push 0x836870
    c.ecx = c.esp + 0x18u;  // 006CB2B1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB2BA);  // 006CB2B5 call 0x0011EB50
    c.ebx = c.eax;  // 006CB2BA mov ebx, eax
    c.esi = R32(0x921F94u);  // 006CB2BC mov esi, [0x00921F94]
    c.ecx = R32(c.esi + 0xA50u);  // 006CB2C2 mov ecx, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006CB2C8 add esi, 0xA48
    c.eax = 0x2u;  // 006CB2CE mov eax, 0x02
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x28u, 0xCu);  // 006CB2D5 mov dword ptr [esp+0x28], 0x0C
    W32(c.esp + 0x18u, c.eax);  // 006CB2DD mov [esp+0x18], eax
    if (ua <= ub) {  // 006CB2E1 jnbe 0x006CB2EE
        Push(c, 0x6u);  // 006CB2E3 push 0x06
        Push(c, 0x3u);  // 006CB2E5 push 0x03
        c.ecx = c.esi;  // 006CB2E7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB2EE);  // 006CB2E9 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB2EE mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB2F4 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB2F6 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB2FC add edi, 0x8A4
    c.esi = c.esi + 0x8u;  // 006CB302 add esi, 0x08
    if (c.eax <= 0x3u) {  // 006CB308 jnbe 0x006CB315
        Push(c, 0x7u);  // 006CB30A push 0x07
        Push(c, 0x4u);  // 006CB30C push 0x04
        c.ecx = c.edi;  // 006CB30E mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB315);  // 006CB310 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006CB315 mov eax, [edi]
    c.edx = R32(c.eax + 0xCu);  // 006CB317 mov edx, [eax+0x0C]
    c.ecx = c.esp + 0x18u;  // 006CB31A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CB31E push ecx
    Push(c, c.ebx);  // 006CB31F push ebx
    Push(c, c.esi);  // 006CB320 push esi
    Push(c, c.ecx);  // 006CB321 push ecx
    c.ecx = c.esp;  // 006CB322 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CB324 mov [esp+0x2C], esp
    Push(c, 0x6C8D10u);  // 006CB328 push 0x6C8D10
    Push(c, 0x0u);  // 006CB32D push 0x00
    Push(c, 0x0u);  // 006CB32F push 0x00
    c.eax = c.eax + 0xCu;  // 006CB331 add eax, 0x0C
    Push(c, 0x0u);  // 006CB334 push 0x00
    Push(c, 0x0u);  // 006CB336 push 0x00
    W32(c.ecx, c.edx);  // 006CB338 mov [ecx], edx
    CallAt(c, 0x006D1070, 0x006CB33F);  // 006CB33A call 0x006D1070
    c.esp = c.esp + 0x24u;  // 006CB33F add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 006CB342 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CB346 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CB353);  // 006CB34E call 0x0011D640
    Push(c, 0x819518u);  // 006CB353 push 0x819518
    c.ecx = c.esp + 0x18u;  // 006CB358 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB361);  // 006CB35C call 0x0011EB50
    Push(c, 0x0u);  // 006CB361 push 0x00
    Push(c, 0x0u);  // 006CB363 push 0x00
    Push(c, 0x0u);  // 006CB365 push 0x00
    c.eax = c.esp + 0x20u;  // 006CB367 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB36B push 0xD786B4C
    Push(c, c.eax);  // 006CB370 push eax
    W32(c.esp + 0x3Cu, 0xDu);  // 006CB371 mov dword ptr [esp+0x3C], 0x0D
    CallAt(c, R32(0x9221C4u), 0x006CB37F);  // 006CB379 call [0x009221C4]
    Push(c, 0x0u);  // 006CB37F push 0x00
    Push(c, c.eax);  // 006CB381 push eax
    CallAt(c, R32(0x922520u), 0x006CB388);  // 006CB382 call [0x00922520]
    c.esi = R32(0x921F94u);  // 006CB388 mov esi, [0x00921F94]
    c.esi = c.esi + 0x8A4u;  // 006CB38E add esi, 0x8A4
    c.edi = c.eax;  // 006CB394 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CB396 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 006CB399 add esp, 0x1C
    if (c.eax <= 0x4u) {  // 006CB39F jnbe 0x006CB3AC
        Push(c, 0x8u);  // 006CB3A1 push 0x08
        Push(c, 0x5u);  // 006CB3A3 push 0x05
        c.ecx = c.esi;  // 006CB3A5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB3AC);  // 006CB3A7 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CB3AC mov esi, [esi]
    c.esi = c.esi + 0x10u;  // 006CB3AE add esi, 0x10
    c.ecx = c.esp + 0x14u;  // 006CB3B1 lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 006CB3B5 mov [esi], edi
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CB3B7 mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CB3C4);  // 006CB3BF call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CB3C4 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB3CA mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB3D0 add esi, 0x8A4
    if (c.eax <= 0x4u) {  // 006CB3D9 jnbe 0x006CB3E6
        Push(c, 0x8u);  // 006CB3DB push 0x08
        Push(c, 0x5u);  // 006CB3DD push 0x05
        c.ecx = c.esi;  // 006CB3DF mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB3E6);  // 006CB3E1 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CB3E6 mov eax, [esi]
    c.edx = R32(c.eax + 0x10u);  // 006CB3E8 mov edx, [eax+0x10]
    Push(c, 0x7F6000u);  // 006CB3EB push 0x7F6000
    Push(c, c.ecx);  // 006CB3F0 push ecx
    c.eax = c.eax + 0x10u;  // 006CB3F1 add eax, 0x10
    c.ecx = c.esp;  // 006CB3F4 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006CB3F6 mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 006CB3FA mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006CB401);  // 006CB3FC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CB401 add esp, 0x08
    Push(c, 0x7FF37Cu);  // 006CB404 push 0x7FF37C
    c.ecx = c.esp + 0x18u;  // 006CB409 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB412);  // 006CB40D call 0x0011EB50
    c.ebx = c.eax;  // 006CB412 mov ebx, eax
    c.esi = R32(0x921F94u);  // 006CB414 mov esi, [0x00921F94]
    c.ecx = R32(c.esi + 0xA50u);  // 006CB41A mov ecx, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006CB420 add esi, 0xA48
    c.eax = 0x2u;  // 006CB426 mov eax, 0x02
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x28u, 0xEu);  // 006CB42D mov dword ptr [esp+0x28], 0x0E
    W32(c.esp + 0x18u, c.eax);  // 006CB435 mov [esp+0x18], eax
    if (ua <= ub) {  // 006CB439 jnbe 0x006CB446
        Push(c, 0x6u);  // 006CB43B push 0x06
        Push(c, 0x3u);  // 006CB43D push 0x03
        c.ecx = c.esi;  // 006CB43F mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB446);  // 006CB441 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB446 mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB44C mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB44E mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB454 add edi, 0x8A4
    c.esi = c.esi + 0x8u;  // 006CB45A add esi, 0x08
    if (c.eax <= 0x4u) {  // 006CB460 jnbe 0x006CB46D
        Push(c, 0x8u);  // 006CB462 push 0x08
        Push(c, 0x5u);  // 006CB464 push 0x05
        c.ecx = c.edi;  // 006CB466 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB46D);  // 006CB468 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006CB46D mov eax, [edi]
    c.edx = R32(c.eax + 0x10u);  // 006CB46F mov edx, [eax+0x10]
    c.ecx = c.esp + 0x18u;  // 006CB472 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CB476 push ecx
    Push(c, c.ebx);  // 006CB477 push ebx
    Push(c, c.esi);  // 006CB478 push esi
    Push(c, c.ecx);  // 006CB479 push ecx
    c.ecx = c.esp;  // 006CB47A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CB47C mov [esp+0x2C], esp
    Push(c, 0x6C8D10u);  // 006CB480 push 0x6C8D10
    Push(c, 0x0u);  // 006CB485 push 0x00
    Push(c, 0x0u);  // 006CB487 push 0x00
    c.eax = c.eax + 0x10u;  // 006CB489 add eax, 0x10
    Push(c, 0x0u);  // 006CB48C push 0x00
    Push(c, 0x0u);  // 006CB48E push 0x00
    W32(c.ecx, c.edx);  // 006CB490 mov [ecx], edx
    CallAt(c, 0x006D1070, 0x006CB497);  // 006CB492 call 0x006D1070
    c.esp = c.esp + 0x24u;  // 006CB497 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 006CB49A lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, 0xFFFFFFFFu);  // 006CB49E mov dword ptr [esp+0x28], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006CB4AB);  // 006CB4A6 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CB4AB mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB4B1 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB4B7 add esi, 0x8A4
    if (c.eax <= 0x4u) {  // 006CB4C0 jnbe 0x006CB4CD
        Push(c, 0x8u);  // 006CB4C2 push 0x08
        Push(c, 0x5u);  // 006CB4C4 push 0x05
        c.ecx = c.esi;  // 006CB4C6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB4CD);  // 006CB4C8 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB4CD mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB4D3 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB4D5 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB4DB add edi, 0x8A4
    c.esi = c.esi + 0x10u;  // 006CB4E1 add esi, 0x10
    if (c.eax <= 0x3u) {  // 006CB4E7 jnbe 0x006CB4F4
        Push(c, 0x7u);  // 006CB4E9 push 0x07
        Push(c, 0x4u);  // 006CB4EB push 0x04
        c.ecx = c.edi;  // 006CB4ED mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB4F4);  // 006CB4EF call 0x00015A90
    }
    c.ebx = R32(c.edi);  // 006CB4F4 mov ebx, [edi]
    c.edi = R32(0x921F94u);  // 006CB4F6 mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0xA50u);  // 006CB4FC mov eax, [edi+0xA50]
    c.edi = c.edi + 0xA48u;  // 006CB502 add edi, 0xA48
    c.ebx = c.ebx + 0xCu;  // 006CB508 add ebx, 0x0C
    if (c.eax <= 0x2u) {  // 006CB50E jnbe 0x006CB51B
        Push(c, 0x6u);  // 006CB510 push 0x06
        Push(c, 0x3u);  // 006CB512 push 0x03
        c.ecx = c.edi;  // 006CB514 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB51B);  // 006CB516 call 0x00015A90
    }
    c.edi = R32(c.edi);  // 006CB51B mov edi, [edi]
    Push(c, 0x18u);  // 006CB51D push 0x18
    c.edi = c.edi + 0x8u;  // 006CB51F add edi, 0x08
    CallAt(c, R32(0x922928u), 0x006CB528);  // 006CB522 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CB528 add esp, 0x04
    if (c.eax != 0) {  // 006CB52D jz 0x006CB550
        W32(c.eax, 0x7FFB6Cu);  // 006CB52F mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x695340u);  // 006CB535 mov dword ptr [eax+0x04], 0x695340
        W32(c.eax + 0x8u, c.ebp);  // 006CB53C mov [eax+0x08], ebp
        c.ecx = R32(c.edi);  // 006CB53F mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 006CB541 mov [eax+0x0C], ecx
        c.edx = R32(c.ebx);  // 006CB544 mov edx, [ebx]
        W32(c.eax + 0x10u, c.edx);  // 006CB546 mov [eax+0x10], edx
        c.ecx = R32(c.esi);  // 006CB549 mov ecx, [esi]
        W32(c.eax + 0x14u, c.ecx);  // 006CB54B mov [eax+0x14], ecx
        goto loc_006CB552;  // 006CB54E jmp 0x006CB552
    }
    c.eax = 0u;  // 006CB550 xor eax, eax
loc_006CB552:
    Push(c, 0x0u);  // 006CB552 push 0x00
    Push(c, c.eax);  // 006CB554 push eax
    Push(c, c.ebp);  // 006CB555 push ebp
    Push(c, 0x0u);  // 006CB556 push 0x00
    Push(c, 0x0u);  // 006CB558 push 0x00
    Push(c, 0x0u);  // 006CB55A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CB562);  // 006CB55C call [0x0092216C]
    c.esi = R32(0x921F94u);  // 006CB562 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB568 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB56E add esi, 0x8A4
    c.esp = c.esp + 0x18u;  // 006CB574 add esp, 0x18
    if (c.eax <= 0x4u) {  // 006CB57A jnbe 0x006CB587
        Push(c, 0x8u);  // 006CB57C push 0x08
        Push(c, 0x5u);  // 006CB57E push 0x05
        c.ecx = c.esi;  // 006CB580 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB587);  // 006CB582 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB587 mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB58D mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB58F mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB595 add edi, 0x8A4
    c.esi = c.esi + 0x10u;  // 006CB59B add esi, 0x10
    if (c.eax <= 0x3u) {  // 006CB5A1 jnbe 0x006CB5AE
        Push(c, 0x7u);  // 006CB5A3 push 0x07
        Push(c, 0x4u);  // 006CB5A5 push 0x04
        c.ecx = c.edi;  // 006CB5A7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB5AE);  // 006CB5A9 call 0x00015A90
    }
    c.ebx = R32(0x921F94u);  // 006CB5AE mov ebx, [0x00921F94]
    c.edi = R32(c.edi);  // 006CB5B4 mov edi, [edi]
    c.eax = R32(c.ebx + 0xA50u);  // 006CB5B6 mov eax, [ebx+0xA50]
    c.ebx = c.ebx + 0xA48u;  // 006CB5BC add ebx, 0xA48
    c.edi = c.edi + 0xCu;  // 006CB5C2 add edi, 0x0C
    if (c.eax <= 0x2u) {  // 006CB5C8 jnbe 0x006CB5D5
        Push(c, 0x6u);  // 006CB5CA push 0x06
        Push(c, 0x3u);  // 006CB5CC push 0x03
        c.ecx = c.ebx;  // 006CB5CE mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006CB5D5);  // 006CB5D0 call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006CB5D5 mov eax, [ebx]
    c.ebx = R32(c.eax + 0x8u);  // 006CB5D7 mov ebx, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 006CB5DA add eax, 0x08
    Push(c, 0x14u);  // 006CB5DD push 0x14
    CallAt(c, R32(0x922928u), 0x006CB5E5);  // 006CB5DF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CB5E5 add esp, 0x04
    if (c.eax != 0) {  // 006CB5EA jz 0x006CB608
        W32(c.eax, 0x7F4A10u);  // 006CB5EC mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6A1150u);  // 006CB5F2 mov dword ptr [eax+0x04], 0x6A1150
        W32(c.eax + 0x8u, c.ebx);  // 006CB5F9 mov [eax+0x08], ebx
        c.edx = R32(c.edi);  // 006CB5FC mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 006CB5FE mov [eax+0x0C], edx
        c.ecx = R32(c.esi);  // 006CB601 mov ecx, [esi]
        W32(c.eax + 0x10u, c.ecx);  // 006CB603 mov [eax+0x10], ecx
        goto loc_006CB60A;  // 006CB606 jmp 0x006CB60A
    }
    c.eax = 0u;  // 006CB608 xor eax, eax
loc_006CB60A:
    Push(c, 0x0u);  // 006CB60A push 0x00
    Push(c, c.eax);  // 006CB60C push eax
    Push(c, c.ebx);  // 006CB60D push ebx
    Push(c, 0x0u);  // 006CB60E push 0x00
    Push(c, 0x0u);  // 006CB610 push 0x00
    Push(c, 0x0u);  // 006CB612 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CB61A);  // 006CB614 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CB61A add esp, 0x18
    Push(c, 0x819500u);  // 006CB61D push 0x819500
    c.ecx = c.esp + 0x18u;  // 006CB622 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB62B);  // 006CB626 call 0x0011EB50
    Push(c, 0x0u);  // 006CB62B push 0x00
    Push(c, 0x0u);  // 006CB62D push 0x00
    Push(c, 0x0u);  // 006CB62F push 0x00
    c.edx = c.esp + 0x20u;  // 006CB631 lea edx, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB635 push 0xD786B4C
    Push(c, c.edx);  // 006CB63A push edx
    W32(c.esp + 0x3Cu, 0xFu);  // 006CB63B mov dword ptr [esp+0x3C], 0x0F
    CallAt(c, R32(0x9221C4u), 0x006CB649);  // 006CB643 call [0x009221C4]
    Push(c, 0x0u);  // 006CB649 push 0x00
    Push(c, c.eax);  // 006CB64B push eax
    CallAt(c, R32(0x922520u), 0x006CB652);  // 006CB64C call [0x00922520]
    c.esi = R32(0x921F94u);  // 006CB652 mov esi, [0x00921F94]
    c.esi = c.esi + 0x8A4u;  // 006CB658 add esi, 0x8A4
    c.edi = c.eax;  // 006CB65E mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CB660 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 006CB663 add esp, 0x1C
    if (c.eax <= 0x5u) {  // 006CB669 jnbe 0x006CB676
        Push(c, 0x9u);  // 006CB66B push 0x09
        Push(c, 0x6u);  // 006CB66D push 0x06
        c.ecx = c.esi;  // 006CB66F mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB676);  // 006CB671 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CB676 mov esi, [esi]
    c.esi = c.esi + 0x14u;  // 006CB678 add esi, 0x14
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006CB67B or ebp, 0xFFFFFFFF
    c.ecx = c.esp + 0x14u;  // 006CB67E lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 006CB682 mov [esi], edi
    W32(c.esp + 0x28u, c.ebp);  // 006CB684 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x006CB68D);  // 006CB688 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CB68D mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB693 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB699 add esi, 0x8A4
    if (c.eax <= 0x5u) {  // 006CB6A2 jnbe 0x006CB6AF
        Push(c, 0x9u);  // 006CB6A4 push 0x09
        Push(c, 0x6u);  // 006CB6A6 push 0x06
        c.ecx = c.esi;  // 006CB6A8 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB6AF);  // 006CB6AA call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CB6AF mov eax, [esi]
    Push(c, 0x7F6000u);  // 006CB6B1 push 0x7F6000
    Push(c, c.ecx);  // 006CB6B6 push ecx
    c.eax = c.eax + 0x14u;  // 006CB6B7 add eax, 0x14
    c.eax = R32(c.eax);  // 006CB6BA mov eax, [eax]
    c.ecx = c.esp;  // 006CB6BC mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006CB6BE mov [esp+0x24], esp
    W32(c.ecx, c.eax);  // 006CB6C2 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x006CB6C9);  // 006CB6C4 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CB6C9 add esp, 0x08
    Push(c, 0x836870u);  // 006CB6CC push 0x836870
    c.ecx = c.esp + 0x18u;  // 006CB6D1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB6DA);  // 006CB6D5 call 0x0011EB50
    c.ebx = c.eax;  // 006CB6DA mov ebx, eax
    c.esi = R32(0x921F94u);  // 006CB6DC mov esi, [0x00921F94]
    c.ecx = R32(c.esi + 0xA50u);  // 006CB6E2 mov ecx, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006CB6E8 add esi, 0xA48
    c.eax = 0x3u;  // 006CB6EE mov eax, 0x03
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x28u, 0x10u);  // 006CB6F5 mov dword ptr [esp+0x28], 0x10
    W32(c.esp + 0x18u, c.eax);  // 006CB6FD mov [esp+0x18], eax
    if (ua <= ub) {  // 006CB701 jnbe 0x006CB70E
        Push(c, 0x7u);  // 006CB703 push 0x07
        Push(c, 0x4u);  // 006CB705 push 0x04
        c.ecx = c.esi;  // 006CB707 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB70E);  // 006CB709 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB70E mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB714 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB716 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB71C add edi, 0x8A4
    c.esi = c.esi + 0xCu;  // 006CB722 add esi, 0x0C
    if (c.eax <= 0x5u) {  // 006CB728 jnbe 0x006CB735
        Push(c, 0x9u);  // 006CB72A push 0x09
        Push(c, 0x6u);  // 006CB72C push 0x06
        c.ecx = c.edi;  // 006CB72E mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB735);  // 006CB730 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006CB735 mov eax, [edi]
    c.edx = R32(c.eax + 0x14u);  // 006CB737 mov edx, [eax+0x14]
    c.ecx = c.esp + 0x18u;  // 006CB73A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CB73E push ecx
    Push(c, c.ebx);  // 006CB73F push ebx
    Push(c, c.esi);  // 006CB740 push esi
    Push(c, c.ecx);  // 006CB741 push ecx
    c.ecx = c.esp;  // 006CB742 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CB744 mov [esp+0x2C], esp
    Push(c, 0x6C8D10u);  // 006CB748 push 0x6C8D10
    Push(c, 0x0u);  // 006CB74D push 0x00
    Push(c, 0x0u);  // 006CB74F push 0x00
    c.eax = c.eax + 0x14u;  // 006CB751 add eax, 0x14
    Push(c, 0x0u);  // 006CB754 push 0x00
    Push(c, 0x0u);  // 006CB756 push 0x00
    W32(c.ecx, c.edx);  // 006CB758 mov [ecx], edx
    CallAt(c, 0x006D1070, 0x006CB75F);  // 006CB75A call 0x006D1070
    c.esp = c.esp + 0x24u;  // 006CB75F add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 006CB762 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 006CB766 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x006CB76F);  // 006CB76A call 0x0011D640
    Push(c, 0x8194E8u);  // 006CB76F push 0x8194E8
    c.ecx = c.esp + 0x18u;  // 006CB774 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB77D);  // 006CB778 call 0x0011EB50
    Push(c, 0x0u);  // 006CB77D push 0x00
    Push(c, 0x0u);  // 006CB77F push 0x00
    Push(c, 0x0u);  // 006CB781 push 0x00
    c.eax = c.esp + 0x20u;  // 006CB783 lea eax, [esp+0x20]
    Push(c, 0xD786B4Cu);  // 006CB787 push 0xD786B4C
    Push(c, c.eax);  // 006CB78C push eax
    W32(c.esp + 0x3Cu, 0x11u);  // 006CB78D mov dword ptr [esp+0x3C], 0x11
    CallAt(c, R32(0x9221C4u), 0x006CB79B);  // 006CB795 call [0x009221C4]
    Push(c, 0x0u);  // 006CB79B push 0x00
    Push(c, c.eax);  // 006CB79D push eax
    CallAt(c, R32(0x922520u), 0x006CB7A4);  // 006CB79E call [0x00922520]
    c.esi = R32(0x921F94u);  // 006CB7A4 mov esi, [0x00921F94]
    c.esi = c.esi + 0x8A4u;  // 006CB7AA add esi, 0x8A4
    c.edi = c.eax;  // 006CB7B0 mov edi, eax
    c.eax = R32(c.esi + 0x8u);  // 006CB7B2 mov eax, [esi+0x08]
    c.esp = c.esp + 0x1Cu;  // 006CB7B5 add esp, 0x1C
    if (c.eax <= 0x6u) {  // 006CB7BB jnbe 0x006CB7C8
        Push(c, 0xAu);  // 006CB7BD push 0x0A
        Push(c, 0x7u);  // 006CB7BF push 0x07
        c.ecx = c.esi;  // 006CB7C1 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB7C8);  // 006CB7C3 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 006CB7C8 mov esi, [esi]
    c.esi = c.esi + 0x18u;  // 006CB7CA add esi, 0x18
    c.ecx = c.esp + 0x14u;  // 006CB7CD lea ecx, [esp+0x14]
    W32(c.esi, c.edi);  // 006CB7D1 mov [esi], edi
    W32(c.esp + 0x28u, c.ebp);  // 006CB7D3 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x006CB7DC);  // 006CB7D7 call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CB7DC mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB7E2 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB7E8 add esi, 0x8A4
    if (c.eax <= 0x6u) {  // 006CB7F1 jnbe 0x006CB7FE
        Push(c, 0xAu);  // 006CB7F3 push 0x0A
        Push(c, 0x7u);  // 006CB7F5 push 0x07
        c.ecx = c.esi;  // 006CB7F7 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB7FE);  // 006CB7F9 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006CB7FE mov eax, [esi]
    c.edx = R32(c.eax + 0x18u);  // 006CB800 mov edx, [eax+0x18]
    Push(c, 0x7F6000u);  // 006CB803 push 0x7F6000
    Push(c, c.ecx);  // 006CB808 push ecx
    c.eax = c.eax + 0x18u;  // 006CB809 add eax, 0x18
    c.ecx = c.esp;  // 006CB80C mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006CB80E mov [esp+0x24], esp
    W32(c.ecx, c.edx);  // 006CB812 mov [ecx], edx
    CallAt(c, 0x0011E750, 0x006CB819);  // 006CB814 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CB819 add esp, 0x08
    Push(c, 0x7FF37Cu);  // 006CB81C push 0x7FF37C
    c.ecx = c.esp + 0x18u;  // 006CB821 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CB82A);  // 006CB825 call 0x0011EB50
    c.ebx = c.eax;  // 006CB82A mov ebx, eax
    c.esi = R32(0x921F94u);  // 006CB82C mov esi, [0x00921F94]
    c.ecx = R32(c.esi + 0xA50u);  // 006CB832 mov ecx, [esi+0xA50]
    c.esi = c.esi + 0xA48u;  // 006CB838 add esi, 0xA48
    c.eax = 0x3u;  // 006CB83E mov eax, 0x03
    ua = c.ecx; ub = c.eax;
    W32(c.esp + 0x28u, 0x12u);  // 006CB845 mov dword ptr [esp+0x28], 0x12
    W32(c.esp + 0x18u, c.eax);  // 006CB84D mov [esp+0x18], eax
    if (ua <= ub) {  // 006CB851 jnbe 0x006CB85E
        Push(c, 0x7u);  // 006CB853 push 0x07
        Push(c, 0x4u);  // 006CB855 push 0x04
        c.ecx = c.esi;  // 006CB857 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB85E);  // 006CB859 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB85E mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB864 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB866 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB86C add edi, 0x8A4
    c.esi = c.esi + 0xCu;  // 006CB872 add esi, 0x0C
    if (c.eax <= 0x6u) {  // 006CB878 jnbe 0x006CB885
        Push(c, 0xAu);  // 006CB87A push 0x0A
        Push(c, 0x7u);  // 006CB87C push 0x07
        c.ecx = c.edi;  // 006CB87E mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB885);  // 006CB880 call 0x00015A90
    }
    c.eax = R32(c.edi);  // 006CB885 mov eax, [edi]
    c.edx = R32(c.eax + 0x18u);  // 006CB887 mov edx, [eax+0x18]
    c.ecx = c.esp + 0x18u;  // 006CB88A lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CB88E push ecx
    Push(c, c.ebx);  // 006CB88F push ebx
    Push(c, c.esi);  // 006CB890 push esi
    Push(c, c.ecx);  // 006CB891 push ecx
    c.ecx = c.esp;  // 006CB892 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006CB894 mov [esp+0x2C], esp
    Push(c, 0x6C8D10u);  // 006CB898 push 0x6C8D10
    Push(c, 0x0u);  // 006CB89D push 0x00
    Push(c, 0x0u);  // 006CB89F push 0x00
    c.eax = c.eax + 0x18u;  // 006CB8A1 add eax, 0x18
    Push(c, 0x0u);  // 006CB8A4 push 0x00
    Push(c, 0x0u);  // 006CB8A6 push 0x00
    W32(c.ecx, c.edx);  // 006CB8A8 mov [ecx], edx
    CallAt(c, 0x006D1070, 0x006CB8AF);  // 006CB8AA call 0x006D1070
    c.esp = c.esp + 0x24u;  // 006CB8AF add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 006CB8B2 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebp);  // 006CB8B6 mov [esp+0x28], ebp
    CallAt(c, 0x0011D640, 0x006CB8BF);  // 006CB8BA call 0x0011D640
    c.esi = R32(0x921F94u);  // 006CB8BF mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB8C5 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB8CB add esi, 0x8A4
    if (c.eax <= 0x6u) {  // 006CB8D4 jnbe 0x006CB8E1
        Push(c, 0xAu);  // 006CB8D6 push 0x0A
        Push(c, 0x7u);  // 006CB8D8 push 0x07
        c.ecx = c.esi;  // 006CB8DA mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB8E1);  // 006CB8DC call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB8E1 mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB8E7 mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB8E9 mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB8EF add edi, 0x8A4
    c.esi = c.esi + 0x18u;  // 006CB8F5 add esi, 0x18
    if (c.eax <= 0x5u) {  // 006CB8FB jnbe 0x006CB908
        Push(c, 0x9u);  // 006CB8FD push 0x09
        Push(c, 0x6u);  // 006CB8FF push 0x06
        c.ecx = c.edi;  // 006CB901 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB908);  // 006CB903 call 0x00015A90
    }
    c.ebx = R32(c.edi);  // 006CB908 mov ebx, [edi]
    c.edi = R32(0x921F94u);  // 006CB90A mov edi, [0x00921F94]
    c.eax = R32(c.edi + 0xA50u);  // 006CB910 mov eax, [edi+0xA50]
    c.edi = c.edi + 0xA48u;  // 006CB916 add edi, 0xA48
    c.ebp = 0x3u;  // 006CB91C mov ebp, 0x03
    c.ebx = c.ebx + 0x14u;  // 006CB921 add ebx, 0x14
    if (c.eax <= c.ebp) {  // 006CB926 jnbe 0x006CB933
        Push(c, 0x7u);  // 006CB928 push 0x07
        Push(c, 0x4u);  // 006CB92A push 0x04
        c.ecx = c.edi;  // 006CB92C mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB933);  // 006CB92E call 0x00015A90
    }
    c.edi = R32(c.edi);  // 006CB933 mov edi, [edi]
    Push(c, 0x18u);  // 006CB935 push 0x18
    c.edi = c.edi + 0xCu;  // 006CB937 add edi, 0x0C
    CallAt(c, R32(0x922928u), 0x006CB940);  // 006CB93A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CB940 add esp, 0x04
    if (c.eax != 0) {  // 006CB945 jz 0x006CB96C
        c.ecx = R32(c.esp + 0x10u);  // 006CB947 mov ecx, [esp+0x10]
        W32(c.eax, 0x7FFB6Cu);  // 006CB94B mov dword ptr [eax], 0x7FFB6C
        W32(c.eax + 0x4u, 0x695340u);  // 006CB951 mov dword ptr [eax+0x04], 0x695340
        W32(c.eax + 0x8u, c.ecx);  // 006CB958 mov [eax+0x08], ecx
        c.edx = R32(c.edi);  // 006CB95B mov edx, [edi]
        W32(c.eax + 0xCu, c.edx);  // 006CB95D mov [eax+0x0C], edx
        c.ecx = R32(c.ebx);  // 006CB960 mov ecx, [ebx]
        W32(c.eax + 0x10u, c.ecx);  // 006CB962 mov [eax+0x10], ecx
        c.edx = R32(c.esi);  // 006CB965 mov edx, [esi]
        W32(c.eax + 0x14u, c.edx);  // 006CB967 mov [eax+0x14], edx
        goto loc_006CB96E;  // 006CB96A jmp 0x006CB96E
    }
    c.eax = 0u;  // 006CB96C xor eax, eax
loc_006CB96E:
    Push(c, 0x0u);  // 006CB96E push 0x00
    Push(c, c.eax);  // 006CB970 push eax
    c.eax = R32(c.esp + 0x18u);  // 006CB971 mov eax, [esp+0x18]
    Push(c, c.eax);  // 006CB975 push eax
    Push(c, 0x0u);  // 006CB976 push 0x00
    Push(c, 0x0u);  // 006CB978 push 0x00
    Push(c, 0x0u);  // 006CB97A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CB982);  // 006CB97C call [0x0092216C]
    c.esi = R32(0x921F94u);  // 006CB982 mov esi, [0x00921F94]
    c.eax = R32(c.esi + 0x8ACu);  // 006CB988 mov eax, [esi+0x8AC]
    c.esi = c.esi + 0x8A4u;  // 006CB98E add esi, 0x8A4
    c.esp = c.esp + 0x18u;  // 006CB994 add esp, 0x18
    if (c.eax <= 0x6u) {  // 006CB99A jnbe 0x006CB9A7
        Push(c, 0xAu);  // 006CB99C push 0x0A
        Push(c, 0x7u);  // 006CB99E push 0x07
        c.ecx = c.esi;  // 006CB9A0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006CB9A7);  // 006CB9A2 call 0x00015A90
    }
    c.edi = R32(0x921F94u);  // 006CB9A7 mov edi, [0x00921F94]
    c.esi = R32(c.esi);  // 006CB9AD mov esi, [esi]
    c.eax = R32(c.edi + 0x8ACu);  // 006CB9AF mov eax, [edi+0x8AC]
    c.edi = c.edi + 0x8A4u;  // 006CB9B5 add edi, 0x8A4
    c.esi = c.esi + 0x18u;  // 006CB9BB add esi, 0x18
    if (c.eax <= 0x5u) {  // 006CB9C1 jnbe 0x006CB9CE
        Push(c, 0x9u);  // 006CB9C3 push 0x09
        Push(c, 0x6u);  // 006CB9C5 push 0x06
        c.ecx = c.edi;  // 006CB9C7 mov ecx, edi
        CallAt(c, 0x00015A90, 0x006CB9CE);  // 006CB9C9 call 0x00015A90
    }
    c.ebx = R32(0x921F94u);  // 006CB9CE mov ebx, [0x00921F94]
    c.edi = R32(c.edi);  // 006CB9D4 mov edi, [edi]
    c.eax = R32(c.ebx + 0xA50u);  // 006CB9D6 mov eax, [ebx+0xA50]
    c.ebx = c.ebx + 0xA48u;  // 006CB9DC add ebx, 0xA48
    c.edi = c.edi + 0x14u;  // 006CB9E2 add edi, 0x14
    if (c.eax <= c.ebp) {  // 006CB9E7 jnbe 0x006CB9F4
        Push(c, 0x7u);  // 006CB9E9 push 0x07
        Push(c, 0x4u);  // 006CB9EB push 0x04
        c.ecx = c.ebx;  // 006CB9ED mov ecx, ebx
        CallAt(c, 0x00015A90, 0x006CB9F4);  // 006CB9EF call 0x00015A90
    }
    c.eax = R32(c.ebx);  // 006CB9F4 mov eax, [ebx]
    c.ebx = R32(c.eax + 0xCu);  // 006CB9F6 mov ebx, [eax+0x0C]
    c.eax = c.eax + 0xCu;  // 006CB9F9 add eax, 0x0C
    Push(c, 0x14u);  // 006CB9FC push 0x14
    CallAt(c, R32(0x922928u), 0x006CBA04);  // 006CB9FE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CBA04 add esp, 0x04
    if (c.eax != 0) {  // 006CBA09 jz 0x006CBA27
        W32(c.eax, 0x7F4A10u);  // 006CBA0B mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6A1150u);  // 006CBA11 mov dword ptr [eax+0x04], 0x6A1150
        W32(c.eax + 0x8u, c.ebx);  // 006CBA18 mov [eax+0x08], ebx
        c.ecx = R32(c.edi);  // 006CBA1B mov ecx, [edi]
        W32(c.eax + 0xCu, c.ecx);  // 006CBA1D mov [eax+0x0C], ecx
        c.edx = R32(c.esi);  // 006CBA20 mov edx, [esi]
        W32(c.eax + 0x10u, c.edx);  // 006CBA22 mov [eax+0x10], edx
        goto loc_006CBA29;  // 006CBA25 jmp 0x006CBA29
    }
    c.eax = 0u;  // 006CBA27 xor eax, eax
loc_006CBA29:
    Push(c, 0x0u);  // 006CBA29 push 0x00
    Push(c, c.eax);  // 006CBA2B push eax
    Push(c, c.ebx);  // 006CBA2C push ebx
    Push(c, 0x0u);  // 006CBA2D push 0x00
    Push(c, 0x0u);  // 006CBA2F push 0x00
    Push(c, 0x0u);  // 006CBA31 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CBA39);  // 006CBA33 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 006CBA39 mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 006CBA3D add esp, 0x18
    c.edi = Pop(c);  // 006CBA40 pop edi
    c.esi = Pop(c);  // 006CBA41 pop esi
    c.ebp = Pop(c);  // 006CBA42 pop ebp
    W32(c.fs_base, c.ecx);  // 006CBA43 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006CBA4A pop ebx
    c.esp = c.esp + 0x1Cu;  // 006CBA4B add esp, 0x1C
    return Ret(c);  // 006CBA4E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006B5C30) { decomp::BroLvl_omaha_beach_SkipToDepot_WaitNotify_6B5C30(ctx); }
DECOMP_FUNC(006CAB10) { decomp::BroLvl_omaha_beach_BunkerMortarSpotter_WaitTill_6CAB10(ctx); }
