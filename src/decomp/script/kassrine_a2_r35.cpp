// script / KASSRINE mission section, agent 2 round 35: kassrine level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_kassrine_GetOrigin_Spawn_script_origin (00531AA0): calls the script interface's ScrEnt_GetOrigin ("script_origin"), the script interface's GScr_Spawn, the script interface's GScr_LinkTo, the script interface's GScr_MoveTo, Scr_WaitTill, the script interface's GScr_Unlink; in an SEH frame, its script strings released
void BroLvl_kassrine_GetOrigin_Spawn_script_origin(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00531AA0 push 0xFFFFFFFF
    Push(c, 0x349766u);  // 00531AA2 push 0x349766
    c.eax = R32(c.fs_base);  // 00531AA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00531AAD push eax
    W32(c.fs_base, c.esp);  // 00531AAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 00531AB5 sub esp, 0x20
    Push(c, c.esi);  // 00531AB8 push esi
    Push(c, c.edi);  // 00531AB9 push edi
    Push(c, 0x83AB88u);  // 00531ABA push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 00531ABF lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00531AC8);  // 00531AC3 call 0x0011EB50
    c.edi = R32(c.esp + 0x38u);  // 00531AC8 mov edi, [esp+0x38]
    c.eax = c.esp + 0x1Cu;  // 00531ACC lea eax, [esp+0x1C]
    Push(c, c.edi);  // 00531AD0 push edi
    Push(c, c.eax);  // 00531AD1 push eax
    W32(c.esp + 0x38u, 0x0u);  // 00531AD2 mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x922B20u), 0x00531AE0);  // 00531ADA call [0x00922B20]
    c.ecx = R32(c.eax);  // 00531AE0 mov ecx, [eax]
    W32(c.esp + 0x18u, c.ecx);  // 00531AE2 mov [esp+0x18], ecx
    c.edx = R32(c.eax + 0x4u);  // 00531AE6 mov edx, [eax+0x04]
    W32(c.esp + 0x1Cu, c.edx);  // 00531AE9 mov [esp+0x1C], edx
    c.eax = R32(c.eax + 0x8u);  // 00531AED mov eax, [eax+0x08]
    Push(c, 0x0u);  // 00531AF0 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00531AF2 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00531AF6 push ecx
    c.edx = c.esp + 0x18u;  // 00531AF7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00531AFB push edx
    W32(c.esp + 0x2Cu, c.eax);  // 00531AFC mov [esp+0x2C], eax
    CallAt(c, R32(0x9222F0u), 0x00531B06);  // 00531B00 call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 00531B06 add esp, 0x14
    c.ecx = c.esp + 0x8u;  // 00531B09 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 00531B0D mov esi, eax
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00531B0F mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00531B1C);  // 00531B17 call 0x0011D640
    Push(c, c.esi);  // 00531B1C push esi
    Push(c, c.edi);  // 00531B1D push edi
    CallAt(c, R32(0x9224FCu), 0x00531B24);  // 00531B1E call [0x009224FC]
    Push(c, 0x0u);  // 00531B24 push 0x00
    Push(c, 0x0u);  // 00531B26 push 0x00
    Push(c, 0x3F000000u);  // 00531B28 push 0x3F000000
    c.eax = c.esp + 0x50u;  // 00531B2D lea eax, [esp+0x50]
    Push(c, c.eax);  // 00531B31 push eax
    Push(c, c.esi);  // 00531B32 push esi
    CallAt(c, R32(0x922794u), 0x00531B39);  // 00531B33 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 00531B39 add esp, 0x1C
    c.eax = 0x2A63B2D6u;  // 00531B3C mov eax, 0x2A63B2D6
    Push(c, c.eax);  // 00531B41 push eax
    Push(c, c.ecx);  // 00531B42 push ecx
    c.eax = c.esp;  // 00531B43 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00531B45 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 00531B49 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00531B50);  // 00531B4B call 0x0011E570
    Push(c, c.edi);  // 00531B50 push edi
    CallAt(c, R32(0x92250Cu), 0x00531B57);  // 00531B51 call [0x0092250C]
    c.ecx = R32(c.esp + 0x34u);  // 00531B57 mov ecx, [esp+0x34]
    c.esp = c.esp + 0xCu;  // 00531B5B add esp, 0x0C
    c.edi = Pop(c);  // 00531B5E pop edi
    W32(c.fs_base, c.ecx);  // 00531B5F mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00531B66 pop esi
    c.esp = c.esp + 0x2Cu;  // 00531B67 add esp, 0x2C
    return Ret(c);  // 00531B6A ret
}

// BroLvl_kassrine_TriggerOn_WaitTill (00531E10): calls BroScr_TriggerOn, Scr_WaitTill, BroScr_GetFriendlyChainNode, the script interface's GScr_SetGoalNode, BroScr_DeleteFriendlyChainTrigger; in an SEH frame, its script strings released
void BroLvl_kassrine_TriggerOn_WaitTill(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00531E10 push 0xFFFFFFFF
    Push(c, 0x349778u);  // 00531E12 push 0x349778
    c.eax = R32(c.fs_base);  // 00531E17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00531E1D push eax
    W32(c.fs_base, c.esp);  // 00531E1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00531E25 sub esp, 0x08
    Push(c, c.esi);  // 00531E28 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00531E29 mov esi, [esp+0x1C]
    c.eax = 0u;  // 00531E2D xor eax, eax
    Push(c, c.ecx);  // 00531E2F push ecx
    W32(c.esp + 0x8u, c.eax);  // 00531E30 mov [esp+0x08], eax
    W32(c.esp + 0x18u, c.eax);  // 00531E34 mov [esp+0x18], eax
    c.eax = c.esp;  // 00531E38 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00531E3A mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00531E3E mov [eax], esi
    CallAt(c, 0x0019B940, 0x00531E45);  // 00531E40 call 0x0019B940
    c.esp = c.esp + 0x4u;  // 00531E45 add esp, 0x04
    c.eax = 0xE2A210CFu;  // 00531E48 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00531E4D push eax
    Push(c, c.ecx);  // 00531E4E push ecx
    c.eax = c.esp;  // 00531E4F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00531E51 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 00531E55 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00531E5C);  // 00531E57 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 00531E5C add esp, 0x04
    c.eax = c.esp + 0x24u;  // 00531E5F lea eax, [esp+0x24]
    c.ecx = c.esp;  // 00531E63 mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 00531E65 mov [esp+0x20], esp
    Push(c, c.eax);  // 00531E69 push eax
    CallAt(c, 0x0011D5E0, 0x00531E6F);  // 00531E6A call 0x0011D5E0
    c.ecx = c.esp + 0x20u;  // 00531E6F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00531E73 push ecx
    CallAt(c, 0x001AA3B0, 0x00531E79);  // 00531E74 call 0x001AA3B0
    c.edx = R32(c.eax);  // 00531E79 mov edx, [eax]
    c.eax = R32(0x921E04u);  // 00531E7B mov eax, [0x00921E04]
    c.ecx = c.esp + 0xCu;  // 00531E80 lea ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.edx);  // 00531E84 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x7F8u);  // 00531E88 mov eax, [eax+0x7F8]
    Push(c, c.ecx);  // 00531E8E push ecx
    Push(c, c.eax);  // 00531E8F push eax
    CallAt(c, R32(0x922618u), 0x00531E96);  // 00531E90 call [0x00922618]
    c.esp = c.esp + 0xCu;  // 00531E96 add esp, 0x0C
    c.edx = c.esp + 0x24u;  // 00531E99 lea edx, [esp+0x24]
    c.ecx = c.esp;  // 00531E9D mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00531E9F mov [esp+0x0C], esp
    Push(c, c.edx);  // 00531EA3 push edx
    CallAt(c, 0x0011D5E0, 0x00531EA9);  // 00531EA4 call 0x0011D5E0
    CallAt(c, 0x001A7D10, 0x00531EAE);  // 00531EA9 call 0x001A7D10
    c.esp = c.esp + 0x4u;  // 00531EAE add esp, 0x04
    c.ecx = c.esp + 0x20u;  // 00531EB1 lea ecx, [esp+0x20]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00531EB5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00531EC2);  // 00531EBD call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00531EC2 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00531EC6 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00531ECD pop esi
    c.esp = c.esp + 0x14u;  // 00531ECE add esp, 0x14
    return Ret(c);  // 00531ED1 ret
}

// BroLvl_kassrine_GetEntArray_WaitTill_ev06_player_is_rushing_towar (00536500): calls the script interface's GScr_GetEntArray ("ev06_player_is_rushing_towards_first_exit"), Scr_WaitTill, the script interface's Scr_QueueNotify (2 times) (notify hashes 0xFFFFFFFF, 0xE73BBC6F, 0x43AEDD27); sets to 1 the byte +0x908 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_WaitTill_ev06_player_is_rushing_towar(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00536500 push 0xFFFFFFFF
    Push(c, 0x349BC8u);  // 00536502 push 0x349BC8
    c.eax = R32(c.fs_base);  // 00536507 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0053650D push eax
    W32(c.fs_base, c.esp);  // 0053650E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00536515 sub esp, 0x08
    Push(c, c.esi);  // 00536518 push esi
    Push(c, 0x8029C4u);  // 00536519 push 0x8029C4
    c.ecx = c.esp + 0x8u;  // 0053651E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00536527);  // 00536522 call 0x0011EB50
    Push(c, 0x0u);  // 00536527 push 0x00
    Push(c, 0x0u);  // 00536529 push 0x00
    Push(c, 0x0u);  // 0053652B push 0x00
    c.eax = c.esp + 0x10u;  // 0053652D lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 00536531 push 0xD786B4C
    Push(c, c.eax);  // 00536536 push eax
    W32(c.esp + 0x28u, 0x0u);  // 00536537 mov dword ptr [esp+0x28], 0x00
    CallAt(c, R32(0x9221C4u), 0x00536545);  // 0053653F call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00536545 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00536548 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0053654C mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0053654E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053655B);  // 00536556 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0053655B mov eax, 0xE2A210CF
    Push(c, c.eax);  // 00536560 push eax
    Push(c, c.ecx);  // 00536561 push ecx
    c.eax = c.esp;  // 00536562 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00536564 mov [esp+0x10], esp
    W32(c.eax, c.esi);  // 00536568 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0053656F);  // 0053656A call 0x0011E570
    c.eax = R32(0x921E04u);  // 0053656F mov eax, [0x00921E04]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x870u)));  // 00536574 mov cl, byte ptr [eax+0x870]
    c.esp = c.esp + 0x8u;  // 0053657A add esp, 0x08
    if ((c.ecx & 0xFF) != 0) goto loc_005365C0;  // 0053657F jnz 0x005365C0
    c.ecx = R32(c.eax + 0x4u);  // 00536581 mov ecx, [eax+0x04]
    Push(c, 0xE73BBC6Fu);  // 00536584 push 0xE73BBC6F
    Push(c, c.ecx);  // 00536589 push ecx
    CallAt(c, R32(0x9221A4u), 0x00536590);  // 0053658A call [0x009221A4]
    c.eax = R32(0x921E04u);  // 00536590 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00536595 add esp, 0x08
    if (c.eax != 0) {  // 0053659A jz 0x005365A1
        c.eax = c.eax + 0x4u;  // 0053659C add eax, 0x04
        goto loc_005365A3;  // 0053659F jmp 0x005365A3
    }
    c.eax = 0u;  // 005365A1 xor eax, eax
loc_005365A3:
    c.edx = R32(c.eax);  // 005365A3 mov edx, [eax]
    Push(c, 0x43AEDD27u);  // 005365A5 push 0x43AEDD27
    Push(c, c.edx);  // 005365AA push edx
    CallAt(c, R32(0x9221A4u), 0x005365B1);  // 005365AB call [0x009221A4]
    c.eax = R32(0x921E04u);  // 005365B1 mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 005365B6 add esp, 0x08
    W8(c.eax + 0x908u, uint8_t(0x1u));  // 005365B9 mov byte ptr [eax+0x908], 0x01
loc_005365C0:
    c.ecx = R32(c.esp + 0xCu);  // 005365C0 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 005365C4 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005365CB pop esi
    c.esp = c.esp + 0x14u;  // 005365CC add esp, 0x14
    return Ret(c);  // 005365CF ret
}

// BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill (00537B20): calls Scr_StartThread_ent_i_PROLOGUE (2 times), Scr_WaitTill
void BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill(X86Context& c) {
    c.eax = R32(0x921E04u);  // 00537B20 mov eax, [0x00921E04]
    if (c.eax != 0) {  // 00537B27 jz 0x00537B2E
        c.ecx = c.eax + 0x4u;  // 00537B29 lea ecx, [eax+0x04]
        goto loc_00537B30;  // 00537B2C jmp 0x00537B30
    }
    c.ecx = 0u;  // 00537B2E xor ecx, ecx
loc_00537B30:
    c.eax = c.esp + 0x8u;  // 00537B30 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00537B34 push eax
    Push(c, c.ecx);  // 00537B35 push ecx
    c.ecx = R32(c.ecx);  // 00537B36 mov ecx, [ecx]
    c.eax = c.esp;  // 00537B38 mov eax, esp
    Push(c, 0x531EE0u);  // 00537B3A push 0x531EE0
    Push(c, 0x0u);  // 00537B3F push 0x00
    Push(c, 0x0u);  // 00537B41 push 0x00
    Push(c, 0x0u);  // 00537B43 push 0x00
    Push(c, 0x0u);  // 00537B45 push 0x00
    W32(c.eax, c.ecx);  // 00537B47 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x00537B4E);  // 00537B49 call 0x0045A680
    c.eax = R32(0x921E04u);  // 00537B4E mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 00537B53 add esp, 0x1C
    if (c.eax != 0) {  // 00537B58 jz 0x00537B5F
        c.ecx = c.eax + 0x4u;  // 00537B5A lea ecx, [eax+0x04]
        goto loc_00537B61;  // 00537B5D jmp 0x00537B61
    }
    c.ecx = 0u;  // 00537B5F xor ecx, ecx
loc_00537B61:
    c.edx = c.esp + 0x4u;  // 00537B61 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00537B65 push edx
    Push(c, c.ecx);  // 00537B66 push ecx
    c.ecx = R32(c.ecx);  // 00537B67 mov ecx, [ecx]
    c.eax = c.esp;  // 00537B69 mov eax, esp
    Push(c, 0x531F40u);  // 00537B6B push 0x531F40
    Push(c, 0x0u);  // 00537B70 push 0x00
    Push(c, 0x0u);  // 00537B72 push 0x00
    Push(c, 0x0u);  // 00537B74 push 0x00
    Push(c, 0x0u);  // 00537B76 push 0x00
    W32(c.eax, c.ecx);  // 00537B78 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x00537B7F);  // 00537B7A call 0x0045A680
    c.eax = R32(0x921E04u);  // 00537B7F mov eax, [0x00921E04]
    c.esp = c.esp + 0x1Cu;  // 00537B84 add esp, 0x1C
    if (c.eax != 0) {  // 00537B89 jz 0x00537B90
        c.eax = c.eax + 0x4u;  // 00537B8B add eax, 0x04
        goto loc_00537B92;  // 00537B8E jmp 0x00537B92
    }
    c.eax = 0u;  // 00537B90 xor eax, eax
loc_00537B92:
    c.edx = R32(c.eax);  // 00537B92 mov edx, [eax]
    c.ecx = 0x1884384Bu;  // 00537B94 mov ecx, 0x1884384B
    Push(c, c.ecx);  // 00537B99 push ecx
    Push(c, c.ecx);  // 00537B9A push ecx
    c.ecx = c.esp;  // 00537B9B mov ecx, esp
    W32(c.ecx, c.edx);  // 00537B9D mov [ecx], edx
    CallAt(c, 0x0011E570, 0x00537BA4);  // 00537B9F call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00537BA4 add esp, 0x08
    return Ret(c);  // 00537BA7 ret
}

// BroLvl_kassrine_WaitTill_StartThread_ent_str_f_ORAN_4B0950_KAS_E06_MXBG_TankChase (00539FB0): calls Scr_WaitTill, Scr_StartThread_ent_str_f_ORAN_4B0950 ("KAS_E06_MXBG_TankChase"); threads of BroLvl_kasserine_RealMusic; in an SEH frame, its script strings released
void BroLvl_kassrine_WaitTill_StartThread_ent_str_f_ORAN_4B0950_KAS_E06_MXBG_TankChase(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00539FB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00539FB6 push 0xFFFFFFFF
    Push(c, 0x349E2Eu);  // 00539FB8 push 0x349E2E
    Push(c, c.eax);  // 00539FBD push eax
    c.eax = R32(0x921E04u);  // 00539FBE mov eax, [0x00921E04]
    W32(c.fs_base, c.esp);  // 00539FC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00539FCA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 00539FCF push esi
    if (ua != 0) {  // 00539FD0 jz 0x00539FD7
        c.ecx = c.eax + 0x4u;  // 00539FD2 lea ecx, [eax+0x04]
        goto loc_00539FD9;  // 00539FD5 jmp 0x00539FD9
    }
    c.ecx = 0u;  // 00539FD7 xor ecx, ecx
loc_00539FD9:
    c.eax = 0x43AEDD27u;  // 00539FD9 mov eax, 0x43AEDD27
    Push(c, c.eax);  // 00539FDE push eax
    Push(c, c.ecx);  // 00539FDF push ecx
    c.ecx = R32(c.ecx);  // 00539FE0 mov ecx, [ecx]
    c.eax = c.esp;  // 00539FE2 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00539FE4 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00539FE8 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00539FEF);  // 00539FEA call 0x0011E570
    c.eax = R32(0x921E04u);  // 00539FEF mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00539FF4 add esp, 0x08
    if (c.eax != 0) {  // 00539FF9 jz 0x0053A000
        c.esi = c.eax + 0x4u;  // 00539FFB lea esi, [eax+0x04]
        goto loc_0053A002;  // 00539FFE jmp 0x0053A002
    }
    c.esi = 0u;  // 0053A000 xor esi, esi
loc_0053A002:
    Push(c, 0x802C4Cu);  // 0053A002 push 0x802C4C
    c.ecx = c.esp + 0xCu;  // 0053A007 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0053A010);  // 0053A00B call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0053A010 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0053A014 push edx
    Push(c, c.eax);  // 0053A015 push eax
    Push(c, c.ecx);  // 0053A016 push ecx
    c.ecx = R32(c.esi);  // 0053A017 mov ecx, [esi]
    c.eax = c.esp;  // 0053A019 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0053A01B mov [esp+0x18], esp
    Push(c, 0x5335F0u);  // 0053A01F push 0x5335F0
    Push(c, 0x0u);  // 0053A024 push 0x00
    Push(c, 0x0u);  // 0053A026 push 0x00
    Push(c, 0x0u);  // 0053A028 push 0x00
    Push(c, 0x0u);  // 0053A02A push 0x00
    W32(c.esp + 0x38u, 0x0u);  // 0053A02C mov dword ptr [esp+0x38], 0x00
    W32(c.esp + 0x24u, 0x99u);  // 0053A034 mov dword ptr [esp+0x24], 0x99
    W32(c.eax, c.ecx);  // 0053A03C mov [eax], ecx
    CallAt(c, 0x004B0950, 0x0053A043);  // 0053A03E call 0x004B0950
    c.esp = c.esp + 0x20u;  // 0053A043 add esp, 0x20
    c.ecx = c.esp + 0x8u;  // 0053A046 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0053A04A mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0053A057);  // 0053A052 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 0053A057 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0053A05B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0053A062 pop esi
    c.esp = c.esp + 0x18u;  // 0053A063 add esp, 0x18
    return Ret(c);  // 0053A066 ret
}

// BroLvl_kassrine_GetEntArray_TriggerOn_ev03_first_house_exited (005412D0): calls the script interface's GScr_GetEntArray ("ev03_first_house_exited"), BroScr_TriggerOn, the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill; sets to 1 the byte +0x910 of an object it holds (the level object for a notify); threads of BroScr_FloodSpawnerTriggerThink; in an SEH frame, its script strings released
void BroLvl_kassrine_GetEntArray_TriggerOn_ev03_first_house_exited(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 005412D0 push 0xFFFFFFFF
    Push(c, 0x34A626u);  // 005412D2 push 0x34A626
    c.eax = R32(c.fs_base);  // 005412D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 005412DD push eax
    W32(c.fs_base, c.esp);  // 005412DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 005412E5 push ecx
    c.eax = R32(0x921E04u);  // 005412E6 mov eax, [0x00921E04]
    Push(c, c.esi);  // 005412EB push esi
    Push(c, 0x803908u);  // 005412EC push 0x803908
    c.ecx = c.esp + 0x8u;  // 005412F1 lea ecx, [esp+0x08]
    W8(c.eax + 0x910u, uint8_t(0x0u));  // 005412F5 mov byte ptr [eax+0x910], 0x00
    CallAt(c, 0x0011EB50, 0x00541301);  // 005412FC call 0x0011EB50
    Push(c, 0x0u);  // 00541301 push 0x00
    Push(c, 0x0u);  // 00541303 push 0x00
    Push(c, 0x0u);  // 00541305 push 0x00
    c.ecx = c.esp + 0x10u;  // 00541307 lea ecx, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0054130B push 0xD786B4C
    Push(c, c.ecx);  // 00541310 push ecx
    W32(c.esp + 0x24u, 0x0u);  // 00541311 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x0054131F);  // 00541319 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0054131F add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00541322 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00541326 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00541328 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00541335);  // 00541330 call 0x0011D640
    Push(c, c.ecx);  // 00541335 push ecx
    c.eax = c.esp;  // 00541336 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 00541338 mov [esp+0x08], esp
    W32(c.eax, c.esi);  // 0054133C mov [eax], esi
    CallAt(c, 0x0019B940, 0x00541343);  // 0054133E call 0x0019B940
    Push(c, 0xCu);  // 00541343 push 0x0C
    CallAt(c, R32(0x922928u), 0x0054134B);  // 00541345 call [0x00922928]
    c.esp = c.esp + 0x8u;  // 0054134B add esp, 0x08
    if (c.eax != 0) {  // 00541350 jz 0x00541364
        W32(c.eax, 0x7F5BA0u);  // 00541352 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x1B4E40u);  // 00541358 mov dword ptr [eax+0x04], 0x1B4E40
        W32(c.eax + 0x8u, c.esi);  // 0054135F mov [eax+0x08], esi
        goto loc_00541366;  // 00541362 jmp 0x00541366
    }
    c.eax = 0u;  // 00541364 xor eax, eax
loc_00541366:
    Push(c, 0x0u);  // 00541366 push 0x00
    Push(c, c.eax);  // 00541368 push eax
    Push(c, c.esi);  // 00541369 push esi
    Push(c, 0x0u);  // 0054136A push 0x00
    Push(c, 0x0u);  // 0054136C push 0x00
    Push(c, 0x0u);  // 0054136E push 0x00
    CallAt(c, R32(0x92216Cu), 0x00541376);  // 00541370 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00541376 add esp, 0x18
    c.eax = 0xE2A210CFu;  // 00541379 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0054137E push eax
    Push(c, c.ecx);  // 0054137F push ecx
    c.eax = c.esp;  // 00541380 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00541382 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00541386 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0054138D);  // 00541388 call 0x0011E570
    c.edx = R32(0x921E04u);  // 0054138D mov edx, [0x00921E04]
    c.ecx = R32(c.esp + 0x10u);  // 00541393 mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 00541397 add esp, 0x08
    W8(c.edx + 0x910u, uint8_t(0x1u));  // 0054139A mov byte ptr [edx+0x910], 0x01
    W32(c.fs_base, c.ecx);  // 005413A1 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 005413A8 pop esi
    c.esp = c.esp + 0x10u;  // 005413A9 add esp, 0x10
    return Ret(c);  // 005413AC ret
}

// BroLvl_kassrine_Wait_QueueNotify (005424E0): calls Scr_Wait (2 times), the script interface's Scr_QueueNotify, Scr_StartThread_ent_ent_f_f_KASSRINE (notify hashes 0x3F000000, 0x5B5BA628); threads of BroLvl_kasserine_Event2Dialogue
void BroLvl_kassrine_Wait_QueueNotify(X86Context& c) {
    c.eax = R32(0x921E04u);  // 005424E0 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8F0u);  // 005424E5 mov ecx, [eax+0x8F0]
    c.edx = 0u;  // 005424EB xor edx, edx
    c.esp = c.esp - 0x8u;  // 005424ED sub esp, 0x08
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x2u)) ? 1u : 0u);  // 005424F3 setl dl
    c.ecx = c.edx;  // 005424F6 mov ecx, edx
    if (c.ecx == 0) goto loc_00542530;  // 005424FA jz 0x00542530
    c.esp = c.esp;  // 005424FC lea esp, [esp]
loc_00542500:
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x96Eu)));  // 00542500 mov cl, byte ptr [eax+0x96E]
    if ((c.ecx & 0xFF) != 0) goto loc_00542530;  // 00542508 jnz 0x00542530
    Push(c, 0x3F000000u);  // 0054250A push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00542514);  // 0054250F call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 00542514 mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8F0u);  // 00542519 mov ecx, [eax+0x8F0]
    c.edx = 0u;  // 0054251F xor edx, edx
    c.esp = c.esp + 0x4u;  // 00542521 add esp, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(0x2u)) ? 1u : 0u);  // 00542527 setl dl
    c.ecx = c.edx;  // 0054252A mov ecx, edx
    if (c.ecx != 0) goto loc_00542500;  // 0054252E jnz 0x00542500
loc_00542530:
    Push(c, 0x3F000000u);  // 00542530 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0054253A);  // 00542535 call 0x0011E4F0
    c.eax = R32(0x921E04u);  // 0054253A mov eax, [0x00921E04]
    c.ecx = R32(c.eax + 0x8F0u);  // 0054253F mov ecx, [eax+0x8F0]
    c.esp = c.esp + 0x4u;  // 00542545 add esp, 0x04
    if (int32_t(c.ecx) < int32_t(0x2u)) goto loc_005425B0;  // 0054254B jl 0x005425B0
    c.eax = R32(c.eax + 0x4u);  // 0054254D mov eax, [eax+0x04]
    Push(c, 0x5B5BA628u);  // 00542550 push 0x5B5BA628
    Push(c, c.eax);  // 00542555 push eax
    CallAt(c, R32(0x9221A4u), 0x0054255C);  // 00542556 call [0x009221A4]
    c.eax = R32(0x921E04u);  // 0054255C mov eax, [0x00921E04]
    c.esp = c.esp + 0x8u;  // 00542561 add esp, 0x08
    if (c.eax != 0) {  // 00542566 jz 0x0054256D
        c.ecx = c.eax + 0x4u;  // 00542568 lea ecx, [eax+0x04]
        goto loc_0054256F;  // 0054256B jmp 0x0054256F
    }
    c.ecx = 0u;  // 0054256D xor ecx, ecx
loc_0054256F:
    LoadSS(c, 0, R32(0x83EAF8u));  // 0054256F movss xmm0, dword ptr [0x0083EAF8]
    c.edx = c.esp;  // 00542577 lea edx, [esp]
    Push(c, c.edx);  // 0054257A push edx
    c.edx = c.esp + 0x8u;  // 0054257B lea edx, [esp+0x08]
    Push(c, c.edx);  // 0054257F push edx
    c.eax = c.eax + 0x8C0u;  // 00542580 add eax, 0x8C0
    Push(c, c.eax);  // 00542585 push eax
    Push(c, c.ecx);  // 00542586 push ecx
    c.ecx = R32(c.ecx);  // 00542587 mov ecx, [ecx]
    c.eax = c.esp;  // 00542589 mov eax, esp
    Push(c, 0x53C8F0u);  // 0054258B push 0x53C8F0
    Push(c, 0x0u);  // 00542590 push 0x00
    Push(c, 0x0u);  // 00542592 push 0x00
    Push(c, 0x0u);  // 00542594 push 0x00
    Push(c, 0x0u);  // 00542596 push 0x00
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00542598 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, 0x7u);  // 0054259E mov dword ptr [esp+0x28], 0x07
    W32(c.eax, c.ecx);  // 005425A6 mov [eax], ecx
    CallAt(c, 0x005653A0, 0x005425AD);  // 005425A8 call 0x005653A0
    c.esp = c.esp + 0x24u;  // 005425AD add esp, 0x24
loc_005425B0:
    c.esp = c.esp + 0x8u;  // 005425B0 add esp, 0x08
    return Ret(c);  // 005425B3 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00531AA0) { decomp::BroLvl_kassrine_GetOrigin_Spawn_script_origin(ctx); }
DECOMP_FUNC(00531E10) { decomp::BroLvl_kassrine_TriggerOn_WaitTill(ctx); }
DECOMP_FUNC(00536500) { decomp::BroLvl_kassrine_GetEntArray_WaitTill_ev06_player_is_rushing_towar(ctx); }
DECOMP_FUNC(00537B20) { decomp::BroLvl_kassrine_StartThread_ent_i_PROLOGUE_WaitTill(ctx); }
DECOMP_FUNC(00539FB0) { decomp::BroLvl_kassrine_WaitTill_StartThread_ent_str_f_ORAN_4B0950_KAS_E06_MXBG_TankChase(ctx); }
DECOMP_FUNC(005412D0) { decomp::BroLvl_kassrine_GetEntArray_TriggerOn_ev03_first_house_exited(ctx); }
DECOMP_FUNC(005424E0) { decomp::BroLvl_kassrine_Wait_QueueNotify(ctx); }
