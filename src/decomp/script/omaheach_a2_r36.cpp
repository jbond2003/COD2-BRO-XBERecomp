// script / OMAHEACH mission section, agent 2 round 36: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaheach_G_CreateCodNote_WaitTill_e1_Idles (00696B60): calls the script interface's G_CreateCodNote ("e1_Idles"), Scr_WaitTill, ScrWait_NotifyName ("intro_scene_finished"), the script interface's G_StartCodNote; in an SEH frame, its script strings released
void BroLvl_omaheach_G_CreateCodNote_WaitTill_e1_Idles(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00696B60 push 0xFFFFFFFF
    Push(c, 0x35BB24u);  // 00696B62 push 0x35BB24
    c.eax = R32(c.fs_base);  // 00696B67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00696B6D push eax
    W32(c.fs_base, c.esp);  // 00696B6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00696B75 sub esp, 0x08
    Push(c, c.esi);  // 00696B78 push esi
    Push(c, 0x815F3Cu);  // 00696B79 push 0x815F3C
    c.ecx = c.esp + 0x8u;  // 00696B7E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00696B87);  // 00696B82 call 0x0011EB50
    c.eax = R32(c.esp + 0x4u);  // 00696B87 mov eax, [esp+0x04]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 00696B8D mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 00696B95 jz 0x00696B9C
        c.eax = c.eax + 0x6u;  // 00696B97 add eax, 0x06
        goto loc_00696B9E;  // 00696B9A jmp 0x00696B9E
    }
    c.eax = 0u;  // 00696B9C xor eax, eax
loc_00696B9E:
    Push(c, 0x1u);  // 00696B9E push 0x01
    Push(c, 0x0u);  // 00696BA0 push 0x00
    Push(c, 0x0u);  // 00696BA2 push 0x00
    Push(c, 0xE07EA76Cu);  // 00696BA4 push 0xE07EA76C
    Push(c, c.eax);  // 00696BA9 push eax
    CallAt(c, R32(0x922A30u), 0x00696BB0);  // 00696BAA call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 00696BB0 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00696BB3 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00696BB7 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00696BB9 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00696BC6);  // 00696BC1 call 0x0011D640
    c.eax = R32(0x921F94u);  // 00696BC6 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 00696BCD jz 0x00696BD4
        c.ecx = c.eax + 0x4u;  // 00696BCF lea ecx, [eax+0x04]
        goto loc_00696BD6;  // 00696BD2 jmp 0x00696BD6
    }
    c.ecx = 0u;  // 00696BD4 xor ecx, ecx
loc_00696BD6:
    c.eax = 0xE07EA76Cu;  // 00696BD6 mov eax, 0xE07EA76C
    Push(c, c.eax);  // 00696BDB push eax
    Push(c, c.ecx);  // 00696BDC push ecx
    c.ecx = R32(c.ecx);  // 00696BDD mov ecx, [ecx]
    c.eax = c.esp;  // 00696BDF mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00696BE1 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 00696BE5 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00696BEC);  // 00696BE7 call 0x0011E570
    c.eax = R32(0x921F94u);  // 00696BEC mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x844u);  // 00696BF1 mov ecx, [eax+0x844]
    c.esp = c.esp + 0x8u;  // 00696BF7 add esp, 0x08
    if (c.ecx == 0) {  // 00696BFC jnz 0x00696C17
        c.edx = R32(c.eax + 0x4u);  // 00696BFE mov edx, [eax+0x04]
        Push(c, 0x815F24u);  // 00696C01 push 0x815F24
        Push(c, c.ecx);  // 00696C06 push ecx
        c.ecx = c.esp;  // 00696C07 mov ecx, esp
        W32(c.esp + 0x10u, c.esp);  // 00696C09 mov [esp+0x10], esp
        W32(c.ecx, c.edx);  // 00696C0D mov [ecx], edx
        CallAt(c, 0x0011E750, 0x00696C14);  // 00696C0F call 0x0011E750
        c.esp = c.esp + 0x8u;  // 00696C14 add esp, 0x08
    }
    Push(c, 0x0u);  // 00696C17 push 0x00
    Push(c, 0xEA32F6DAu);  // 00696C19 push 0xEA32F6DA
    Push(c, c.esi);  // 00696C1E push esi
    CallAt(c, R32(0x922A34u), 0x00696C25);  // 00696C1F call [0x00922A34]
    c.ecx = R32(c.esp + 0x18u);  // 00696C25 mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 00696C29 add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00696C2C mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00696C33 pop esi
    c.esp = c.esp + 0x14u;  // 00696C34 add esp, 0x14
    return Ret(c);  // 00696C37 ret
}

// BroLvl_omaheach_EndOn_PlaySoundWithNotify_OMA_E07L04o_HAW_Nowgetupt (006975D0): calls the script interface's Scr_EndOn, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04o_HAW_Nowgetupt"), Scr_Wait, the script interface's GameApi_GetOwnerEntity, the script interface's GScr_MissionFailed, the script interface's GScr_PlaySoundWithNotify ("OMA_E07L04o_HAW_Nowgetupt"); in an SEH frame, its script strings released
void BroLvl_omaheach_EndOn_PlaySoundWithNotify_OMA_E07L04o_HAW_Nowgetupt(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006975D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006975D6 push 0xFFFFFFFF
    Push(c, 0x35BBCEu);  // 006975D8 push 0x35BBCE
    Push(c, c.eax);  // 006975DD push eax
    c.eax = R32(0x921F94u);  // 006975DE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006975E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006975EA sub esp, 0x08
    Push(c, c.esi);  // 006975ED push esi
    Push(c, c.edi);  // 006975EE push edi
    c.edi = 0u;  // 006975EF xor edi, edi
    if (c.eax != c.edi) {  // 006975F3 jz 0x006975FA
        c.eax = c.eax + 0x4u;  // 006975F5 add eax, 0x04
        goto loc_006975FC;  // 006975F8 jmp 0x006975FC
    }
    c.eax = 0u;  // 006975FA xor eax, eax
loc_006975FC:
    c.eax = R32(c.eax);  // 006975FC mov eax, [eax]
    Push(c, 0x2F45544Eu);  // 006975FE push 0x2F45544E
    Push(c, c.eax);  // 00697603 push eax
    CallAt(c, R32(0x922188u), 0x0069760A);  // 00697604 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0069760A add esp, 0x08
    Push(c, 0x815FBCu);  // 0069760D push 0x815FBC
    c.ecx = c.esp + 0xCu;  // 00697612 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x0069761B);  // 00697616 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 0069761B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 00697620 mov eax, [eax+0x8A0]
    Push(c, c.edi);  // 00697626 push edi
    Push(c, c.edi);  // 00697627 push edi
    c.ecx = c.esp + 0x10u;  // 00697628 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069762C push ecx
    Push(c, c.eax);  // 0069762D push eax
    W32(c.esp + 0x28u, c.edi);  // 0069762E mov [esp+0x28], edi
    CallAt(c, R32(0x92220Cu), 0x00697638);  // 00697632 call [0x0092220C]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00697638 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0069763B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0069763E lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, c.esi);  // 00697642 mov [esp+0x18], esi
    CallAt(c, 0x0011D640, 0x0069764B);  // 00697646 call 0x0011D640
    goto loc_00697650;  // 0069764B jmp 0x00697650
loc_00697650:
    Push(c, 0x41100000u);  // 00697650 push 0x41100000
    CallAt(c, 0x0011E4F0, 0x0069765A);  // 00697655 call 0x0011E4F0
    c.edx = R32(0x921F94u);  // 0069765A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9B0u);  // 00697660 mov eax, [edx+0x9B0]
    Push(c, c.eax);  // 00697666 push eax
    CallAt(c, R32(0x9228A8u), 0x0069766D);  // 00697667 call [0x009228A8]
    c.ecx = R32(0x921F94u);  // 0069766D mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x7F8u);  // 00697673 mov edx, [ecx+0x7F8]
    c.esp = c.esp + 0x8u;  // 00697679 add esp, 0x08
    if (c.eax != c.edx) {  // 0069767E jz 0x006976FA
        if (int32_t(c.edi) >= int32_t(0x3u)) {  // 00697683 jl 0x006976B9
            Push(c, 0x8324B8u);  // 00697685 push 0x8324B8
            c.ecx = c.esp + 0xCu;  // 0069768A lea ecx, [esp+0x0C]
            CallAt(c, 0x0011EB50, 0x00697693);  // 0069768E call 0x0011EB50
            c.edx = c.esp + 0x8u;  // 00697693 lea edx, [esp+0x08]
            Push(c, c.edx);  // 00697697 push edx
            W32(c.esp + 0x1Cu, 0x1u);  // 00697698 mov dword ptr [esp+0x1C], 0x01
            CallAt(c, R32(0x922438u), 0x006976A6);  // 006976A0 call [0x00922438]
            c.esp = c.esp + 0x4u;  // 006976A6 add esp, 0x04
            c.ecx = c.esp + 0x8u;  // 006976A9 lea ecx, [esp+0x08]
            W32(c.esp + 0x18u, c.esi);  // 006976AD mov [esp+0x18], esi
            CallAt(c, 0x0011D640, 0x006976B6);  // 006976B1 call 0x0011D640
            c.edi = c.edi + 1u;  // 006976B6 inc edi
            goto loc_00697650;  // 006976B7 jmp 0x00697650
        }
        Push(c, 0x815FBCu);  // 006976B9 push 0x815FBC
        c.ecx = c.esp + 0x10u;  // 006976BE lea ecx, [esp+0x10]
        CallAt(c, 0x0011EB50, 0x006976C7);  // 006976C2 call 0x0011EB50
        c.eax = R32(0x921F94u);  // 006976C7 mov eax, [0x00921F94]
        c.eax = R32(c.eax + 0x8A0u);  // 006976CC mov eax, [eax+0x8A0]
        Push(c, 0x0u);  // 006976D2 push 0x00
        Push(c, 0x0u);  // 006976D4 push 0x00
        c.ecx = c.esp + 0x14u;  // 006976D6 lea ecx, [esp+0x14]
        Push(c, c.ecx);  // 006976DA push ecx
        Push(c, c.eax);  // 006976DB push eax
        W32(c.esp + 0x28u, 0x2u);  // 006976DC mov dword ptr [esp+0x28], 0x02
        CallAt(c, R32(0x92220Cu), 0x006976EA);  // 006976E4 call [0x0092220C]
        c.esp = c.esp + 0x10u;  // 006976EA add esp, 0x10
        c.ecx = c.esp + 0xCu;  // 006976ED lea ecx, [esp+0x0C]
        W32(c.esp + 0x18u, c.esi);  // 006976F1 mov [esp+0x18], esi
        CallAt(c, 0x0011D640, 0x006976FA);  // 006976F5 call 0x0011D640
    }
    c.edi = c.edi + 1u;  // 006976FA inc edi
    goto loc_00697650;  // 006976FB jmp 0x00697650
}

// BroLvl_omaheach_EndOn_UseAnimTree_omaha_boat_drones (00699150): calls the script interface's Scr_EndOn, the script interface's GScr_UseAnimTree ("omaha_boat_drones"), the script interface's Scr_RandomInt, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTillArgs; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOn_UseAnimTree_omaha_boat_drones(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00699150 push 0xFFFFFFFF
    Push(c, 0x35BDD8u);  // 00699152 push 0x35BDD8
    c.eax = R32(c.fs_base);  // 00699157 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069915D push eax
    W32(c.fs_base, c.esp);  // 0069915E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00699165 push ecx
    Push(c, c.ebx);  // 00699166 push ebx
    Push(c, c.esi);  // 00699167 push esi
    c.esi = R32(c.esp + 0x1Cu);  // 00699168 mov esi, [esp+0x1C]
    Push(c, c.edi);  // 0069916C push edi
    Push(c, 0x6730AE8u);  // 0069916D push 0x6730AE8
    Push(c, c.esi);  // 00699172 push esi
    CallAt(c, R32(0x922188u), 0x00699179);  // 00699173 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00699179 add esp, 0x08
    Push(c, 0x815B74u);  // 0069917C push 0x815B74
    c.ecx = c.esp + 0x24u;  // 00699181 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x0069918A);  // 00699185 call 0x0011EB50
    c.eax = c.esp + 0x20u;  // 0069918A lea eax, [esp+0x20]
    Push(c, c.eax);  // 0069918E push eax
    Push(c, c.esi);  // 0069918F push esi
    W32(c.esp + 0x20u, 0x0u);  // 00699190 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x9225F0u), 0x0069919E);  // 00699198 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0069919E add esp, 0x08
    c.ecx = c.esp + 0x20u;  // 006991A1 lea ecx, [esp+0x20]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006991A5 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006991B2);  // 006991AD call 0x0011D640
    c.edi = 0x199A4u;  // 006991B2 mov edi, 0x199A4
    c.ebx = 0x54E3B2B6u;  // 006991B7 mov ebx, 0x54E3B2B6
    c.esp = c.esp;  // 006991BC lea esp, [esp]
loc_006991C0:
    Push(c, 0x64u);  // 006991C0 push 0x64
    CallAt(c, R32(0x92222Cu), 0x006991C8);  // 006991C2 call [0x0092222C]
    c.ecx = 0u;  // 006991C8 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006991CA add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x1Eu)) ? 1u : 0u);  // 006991D0 setl cl
    if (c.ecx != 0) {  // 006991D5 jz 0x006991DE
        c.eax = R32(0x8CAAF0u);  // 006991D7 mov eax, [0x008CAAF0]
        goto loc_006991F6;  // 006991DC jmp 0x006991F6
    }
    c.ecx = 0u;  // 006991DE xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x41u)) ? 1u : 0u);  // 006991E3 setl cl
    c.eax = c.ecx;  // 006991E6 mov eax, ecx
    ua = c.eax;
    c.eax = R32(0x8CAAE4u);  // 006991EA mov eax, [0x008CAAE4]
    if (ua != 0) goto loc_006991F6;  // 006991EF jnz 0x006991F6
    c.eax = R32(0x8CAAD8u);  // 006991F1 mov eax, [0x008CAAD8]
loc_006991F6:
    c.edx = R32(0x8CAACCu);  // 006991F6 mov edx, [0x008CAACC]
    Push(c, 0x1u);  // 006991FC push 0x01
    Push(c, 0x3F800000u);  // 006991FE push 0x3F800000
    Push(c, 0x3E99999Au);  // 00699203 push 0x3E99999A
    Push(c, 0x3F800000u);  // 00699208 push 0x3F800000
    Push(c, c.edx);  // 0069920D push edx
    Push(c, c.eax);  // 0069920E push eax
    Push(c, 0x54E3B2B6u);  // 0069920F push 0x54E3B2B6
    Push(c, c.esi);  // 00699214 push esi
    CallAt(c, R32(0x9225E4u), 0x0069921B);  // 00699215 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 0069921B add esp, 0x1C
    c.eax = c.esp;  // 0069921E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00699220 mov [esp+0x10], esp
    Push(c, c.ecx);  // 00699224 push ecx
    W32(c.eax, 0x0u);  // 00699225 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0069922B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069922D mov [esp+0x14], esp
    Push(c, c.edi);  // 00699231 push edi
    Push(c, c.ebx);  // 00699232 push ebx
    Push(c, c.ecx);  // 00699233 push ecx
    W32(c.eax, 0x0u);  // 00699234 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0069923A mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0069923C mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 00699240 mov [eax], esi
    CallAt(c, 0x0011E650, 0x00699247);  // 00699242 call 0x0011E650
    c.esp = c.esp + 0x14u;  // 00699247 add esp, 0x14
    goto loc_006991C0;  // 0069924A jmp 0x006991C0
}

// BroLvl_omaheach_UseAnimTree_Unlink_omaha_boat_drones (00699250): calls the script interface's GScr_UseAnimTree ("omaha_boat_drones"), the script interface's GScr_Unlink, the script interface's Scr_RandomInt, the script interface's GScr_SetFlaggedAnimKnobAll, Scr_WaitTillArgs, the script interface's GScr_Delete; in an SEH frame, its script strings released
void BroLvl_omaheach_UseAnimTree_Unlink_omaha_boat_drones(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00699250 push 0xFFFFFFFF
    Push(c, 0x35BDEAu);  // 00699252 push 0x35BDEA
    c.eax = R32(c.fs_base);  // 00699257 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069925D push eax
    W32(c.fs_base, c.esp);  // 0069925E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00699265 push ecx
    Push(c, c.esi);  // 00699266 push esi
    Push(c, c.edi);  // 00699267 push edi
    Push(c, 0x815B74u);  // 00699268 push 0x815B74
    c.ecx = c.esp + 0xCu;  // 0069926D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00699276);  // 00699271 call 0x0011EB50
    c.esi = R32(c.esp + 0x1Cu);  // 00699276 mov esi, [esp+0x1C]
    c.eax = c.esp + 0x8u;  // 0069927A lea eax, [esp+0x08]
    Push(c, c.eax);  // 0069927E push eax
    Push(c, c.esi);  // 0069927F push esi
    W32(c.esp + 0x1Cu, 0x0u);  // 00699280 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9225F0u), 0x0069928E);  // 00699288 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0069928E add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00699291 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00699295 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006992A2);  // 0069929D call 0x0011D640
    Push(c, c.esi);  // 006992A2 push esi
    CallAt(c, R32(0x92250Cu), 0x006992A9);  // 006992A3 call [0x0092250C]
    Push(c, 0x5u);  // 006992A9 push 0x05
    c.edi = 0u;  // 006992AB xor edi, edi
    CallAt(c, R32(0x92222Cu), 0x006992B3);  // 006992AD call [0x0092222C]
    c.esp = c.esp + 0x8u;  // 006992B3 add esp, 0x08
    if (c.eax > 0x4u) goto loc_006992E8;  // 006992B9 jnbe 0x006992E8
    switch (R32(c.eax * 4 + 0x699360u)) {  // 006992BB jmp [eax*4+0x699360]
    case 0x6992C2u: goto loc_006992C2;
    case 0x6992CAu: goto loc_006992CA;
    case 0x6992D2u: goto loc_006992D2;
    case 0x6992DAu: goto loc_006992DA;
    case 0x6992E2u: goto loc_006992E2;
    default: return Jump(c, R32(c.eax * 4 + 0x699360u));
    }
loc_006992C2:
    c.edi = R32(0x8CAA3Cu);  // 006992C2 mov edi, [0x008CAA3C]
    goto loc_006992E8;  // 006992C8 jmp 0x006992E8
loc_006992CA:
    c.edi = R32(0x8CAA48u);  // 006992CA mov edi, [0x008CAA48]
    goto loc_006992E8;  // 006992D0 jmp 0x006992E8
loc_006992D2:
    c.edi = R32(0x8CAA54u);  // 006992D2 mov edi, [0x008CAA54]
    goto loc_006992E8;  // 006992D8 jmp 0x006992E8
loc_006992DA:
    c.edi = R32(0x8CAA60u);  // 006992DA mov edi, [0x008CAA60]
    goto loc_006992E8;  // 006992E0 jmp 0x006992E8
loc_006992E2:
    c.edi = R32(0x8CAA6Cu);  // 006992E2 mov edi, [0x008CAA6C]
loc_006992E8:
    c.ecx = R32(0x8CAACCu);  // 006992E8 mov ecx, [0x008CAACC]
    Push(c, 0x1u);  // 006992EE push 0x01
    Push(c, 0x3F800000u);  // 006992F0 push 0x3F800000
    Push(c, 0x3E99999Au);  // 006992F5 push 0x3E99999A
    Push(c, 0x3F800000u);  // 006992FA push 0x3F800000
    Push(c, c.ecx);  // 006992FF push ecx
    Push(c, c.edi);  // 00699300 push edi
    Push(c, 0x54E3B2B6u);  // 00699301 push 0x54E3B2B6
    Push(c, c.esi);  // 00699306 push esi
    CallAt(c, R32(0x9225E4u), 0x0069930D);  // 00699307 call [0x009225E4]
    c.esp = c.esp + 0x1Cu;  // 0069930D add esp, 0x1C
    c.eax = c.esp;  // 00699310 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00699312 mov [esp+0x20], esp
    Push(c, c.ecx);  // 00699316 push ecx
    W32(c.eax, 0x0u);  // 00699317 mov dword ptr [eax], 0x00
    c.eax = c.esp;  // 0069931D mov eax, esp
    W32(c.eax, 0x0u);  // 0069931F mov dword ptr [eax], 0x00
    W32(c.esp + 0x24u, c.esp);  // 00699325 mov [esp+0x24], esp
    c.eax = 0x199A4u;  // 00699329 mov eax, 0x199A4
    Push(c, c.eax);  // 0069932E push eax
    c.ecx = 0x54E3B2B6u;  // 0069932F mov ecx, 0x54E3B2B6
    Push(c, c.ecx);  // 00699334 push ecx
    Push(c, c.ecx);  // 00699335 push ecx
    c.eax = c.esp;  // 00699336 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00699338 mov [esp+0x30], esp
    W32(c.eax, c.esi);  // 0069933C mov [eax], esi
    CallAt(c, 0x0011E650, 0x00699343);  // 0069933E call 0x0011E650
    Push(c, c.esi);  // 00699343 push esi
    CallAt(c, R32(0x922540u), 0x0069934A);  // 00699344 call [0x00922540]
    c.ecx = R32(c.esp + 0x24u);  // 0069934A mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 0069934E add esp, 0x18
    c.edi = Pop(c);  // 00699351 pop edi
    W32(c.fs_base, c.ecx);  // 00699352 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00699359 pop esi
    c.esp = c.esp + 0x10u;  // 0069935A add esp, 0x10
    return Ret(c);  // 0069935D ret
}

// BroLvl_omaheach_EndOn_GetEntArray_building_1_squad_1_guy (0069C650): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("building_1_squad_1_guy"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill, the script interface's Scr_RandomIntRange, Scr_Wait; threads of BroLvl_omaha_beach_Building1Mg; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOn_GetEntArray_building_1_squad_1_guy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0069C650 push 0xFFFFFFFF
    Push(c, 0x35C1C6u);  // 0069C652 push 0x35C1C6
    c.eax = R32(c.fs_base);  // 0069C657 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069C65D push eax
    W32(c.fs_base, c.esp);  // 0069C65E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0069C665 push ecx
    c.eax = R32(0x921F94u);  // 0069C666 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.ebx);  // 0069C66D push ebx
    Push(c, c.esi);  // 0069C66E push esi
    Push(c, c.edi);  // 0069C66F push edi
    if (ua != 0) {  // 0069C670 jz 0x0069C677
        c.eax = c.eax + 0x4u;  // 0069C672 add eax, 0x04
        goto loc_0069C679;  // 0069C675 jmp 0x0069C679
    }
    c.eax = 0u;  // 0069C677 xor eax, eax
loc_0069C679:
    c.eax = R32(c.eax);  // 0069C679 mov eax, [eax]
    Push(c, 0xF2DC3092u);  // 0069C67B push 0xF2DC3092
    Push(c, c.eax);  // 0069C680 push eax
    CallAt(c, R32(0x922188u), 0x0069C687);  // 0069C681 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0069C687 add esp, 0x08
    Push(c, 0x816824u);  // 0069C68A push 0x816824
    c.ecx = c.esp + 0x10u;  // 0069C68F lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069C698);  // 0069C693 call 0x0011EB50
    Push(c, 0x0u);  // 0069C698 push 0x00
    Push(c, 0x0u);  // 0069C69A push 0x00
    Push(c, 0x0u);  // 0069C69C push 0x00
    c.eax = c.esp + 0x18u;  // 0069C69E lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 0069C6A2 push 0xD786B4C
    Push(c, c.eax);  // 0069C6A7 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 0069C6A8 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069C6B6);  // 0069C6B0 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0069C6B6 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069C6B9 lea ecx, [esp+0x0C]
    c.edi = c.eax;  // 0069C6BD mov edi, eax
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 0069C6BF mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069C6CC);  // 0069C6C7 call 0x0011D640
    c.ebx = 0x6730AE8u;  // 0069C6CC mov ebx, 0x6730AE8
loc_0069C6D1:
    Push(c, 0x0u);  // 0069C6D1 push 0x00
    Push(c, c.edi);  // 0069C6D3 push edi
    CallAt(c, R32(0x922520u), 0x0069C6DA);  // 0069C6D4 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0069C6DA add esp, 0x08
    Push(c, 0x7F6000u);  // 0069C6DD push 0x7F6000
    Push(c, c.ecx);  // 0069C6E2 push ecx
    c.esi = c.eax;  // 0069C6E3 mov esi, eax
    c.eax = c.esp;  // 0069C6E5 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069C6E7 mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069C6EB mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069C6F2);  // 0069C6ED call 0x0011E750
    Push(c, 0xCu);  // 0069C6F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0069C6FA);  // 0069C6F4 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0069C6FA add esp, 0x0C
    if (c.eax != 0) {  // 0069C6FF jz 0x0069C713
        W32(c.eax, 0x7F5BA0u);  // 0069C701 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6981F0u);  // 0069C707 mov dword ptr [eax+0x04], 0x6981F0
        W32(c.eax + 0x8u, c.esi);  // 0069C70E mov [eax+0x08], esi
        goto loc_0069C715;  // 0069C711 jmp 0x0069C715
    }
    c.eax = 0u;  // 0069C713 xor eax, eax
loc_0069C715:
    Push(c, 0x0u);  // 0069C715 push 0x00
    Push(c, c.eax);  // 0069C717 push eax
    Push(c, c.esi);  // 0069C718 push esi
    Push(c, 0x0u);  // 0069C719 push 0x00
    Push(c, 0x0u);  // 0069C71B push 0x00
    Push(c, 0x0u);  // 0069C71D push 0x00
    CallAt(c, R32(0x92216Cu), 0x0069C725);  // 0069C71F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0069C725 add esp, 0x18
    Push(c, c.ebx);  // 0069C728 push ebx
    Push(c, c.ecx);  // 0069C729 push ecx
    c.eax = c.esp;  // 0069C72A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0069C72C mov [esp+0x14], esp
    W32(c.eax, c.esi);  // 0069C730 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069C737);  // 0069C732 call 0x0011E570
    Push(c, 0xDu);  // 0069C737 push 0x0D
    Push(c, 0xAu);  // 0069C739 push 0x0A
    CallAt(c, R32(0x922234u), 0x0069C741);  // 0069C73B call [0x00922234]
    c.esp = c.esp + 0xCu;  // 0069C741 add esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 0069C744 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0069C748 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x0069C752);  // 0069C74D call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0069C752 add esp, 0x04
    goto loc_0069C6D1;  // 0069C755 jmp 0x0069C6D1
}

// BroLvl_omaha_beach_DepotEndFix88 (006A4620): calls the script interface's GScr_GetEntArray ("depot_end"), ScrWait_NotifyName ("trigger"), ScrCall_SendGameMessageBoldCStr_KASSPASS ("Give me a minute to fix the 88!!!"), Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("88 is fixed!!!"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread; threads of BroLvl_omaha_beach_StreetTank; in an SEH frame, its script strings released
void BroLvl_omaha_beach_DepotEndFix88(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006A4620 push 0xFFFFFFFF
    Push(c, 0x35CABEu);  // 006A4622 push 0x35CABE
    c.eax = R32(c.fs_base);  // 006A4627 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A462D push eax
    W32(c.fs_base, c.esp);  // 006A462E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006A4635 push ecx
    Push(c, c.esi);  // 006A4636 push esi
    Push(c, 0x8172B8u);  // 006A4637 push 0x8172B8
    c.ecx = c.esp + 0x8u;  // 006A463C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006A4645);  // 006A4640 call 0x0011EB50
    Push(c, 0x0u);  // 006A4645 push 0x00
    Push(c, 0x0u);  // 006A4647 push 0x00
    Push(c, 0x0u);  // 006A4649 push 0x00
    c.eax = c.esp + 0x10u;  // 006A464B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 006A464F push 0xD786B4C
    Push(c, c.eax);  // 006A4654 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006A4655 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x006A4663);  // 006A465D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006A4663 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006A4666 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 006A466A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006A466C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A4679);  // 006A4674 call 0x0011D640
    Push(c, 0x83AA58u);  // 006A4679 push 0x83AA58
    Push(c, c.ecx);  // 006A467E push ecx
    c.eax = c.esp;  // 006A467F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006A4681 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 006A4685 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006A468C);  // 006A4687 call 0x0011E750
    Push(c, 0x817294u);  // 006A468C push 0x817294
    CallAt(c, 0x0052CD50, 0x006A4696);  // 006A4691 call 0x0052CD50
    Push(c, 0x41F00000u);  // 006A4696 push 0x41F00000
    CallAt(c, 0x0011E4F0, 0x006A46A0);  // 006A469B call 0x0011E4F0
    Push(c, 0x817284u);  // 006A46A0 push 0x817284
    CallAt(c, 0x005B45B0, 0x006A46AA);  // 006A46A5 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 006A46AA mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 006A46AF add esp, 0x14
    if (c.eax != 0) {  // 006A46B4 jz 0x006A46BB
        c.eax = c.eax + 0x4u;  // 006A46B6 add eax, 0x04
        goto loc_006A46BD;  // 006A46B9 jmp 0x006A46BD
    }
    c.eax = 0u;  // 006A46BB xor eax, eax
loc_006A46BD:
    c.esi = R32(c.eax);  // 006A46BD mov esi, [eax]
    Push(c, 0xCu);  // 006A46BF push 0x0C
    CallAt(c, R32(0x922928u), 0x006A46C7);  // 006A46C1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006A46C7 add esp, 0x04
    if (c.eax != 0) {  // 006A46CC jz 0x006A46E0
        W32(c.eax, 0x7F5BA0u);  // 006A46CE mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x695CF0u);  // 006A46D4 mov dword ptr [eax+0x04], 0x695CF0
        W32(c.eax + 0x8u, c.esi);  // 006A46DB mov [eax+0x08], esi
        goto loc_006A46E2;  // 006A46DE jmp 0x006A46E2
    }
    c.eax = 0u;  // 006A46E0 xor eax, eax
loc_006A46E2:
    Push(c, 0x0u);  // 006A46E2 push 0x00
    Push(c, c.eax);  // 006A46E4 push eax
    Push(c, c.esi);  // 006A46E5 push esi
    Push(c, 0x0u);  // 006A46E6 push 0x00
    Push(c, 0x0u);  // 006A46E8 push 0x00
    Push(c, 0x0u);  // 006A46EA push 0x00
    CallAt(c, R32(0x92216Cu), 0x006A46F2);  // 006A46EC call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 006A46F2 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 006A46F6 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 006A46F9 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006A4700 pop esi
    c.esp = c.esp + 0x10u;  // 006A4701 add esp, 0x10
    return Ret(c);  // 006A4704 ret
}

// BroLvl_omaheach_EndOn_GetEntArray_building_3_grenade_guy (006AD9D0): calls the script interface's Scr_EndOn, the script interface's GScr_GetEntArray ("building_3_grenade_guy"), the script interface's GScr_ForceSpawn, ScrWait_NotifyName ("finished spawning"), the script interface's ScrIface_Alloc, the script interface's Scr_CreateThread, Scr_WaitTill; threads of BroLvl_omaha_beach_GrenadeGuy88Plume; in an SEH frame, its script strings released
void BroLvl_omaheach_EndOn_GetEntArray_building_3_grenade_guy(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006AD9D0 push 0xFFFFFFFF
    Push(c, 0x35D660u);  // 006AD9D2 push 0x35D660
    c.eax = R32(c.fs_base);  // 006AD9D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AD9DD push eax
    W32(c.fs_base, c.esp);  // 006AD9DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006AD9E5 push ecx
    c.eax = R32(0x921F94u);  // 006AD9E6 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.ebx);  // 006AD9ED push ebx
    Push(c, c.ebp);  // 006AD9EE push ebp
    Push(c, c.esi);  // 006AD9EF push esi
    Push(c, c.edi);  // 006AD9F0 push edi
    if (ua != 0) {  // 006AD9F1 jz 0x006AD9F8
        c.eax = c.eax + 0x4u;  // 006AD9F3 add eax, 0x04
        goto loc_006AD9FA;  // 006AD9F6 jmp 0x006AD9FA
    }
    c.eax = 0u;  // 006AD9F8 xor eax, eax
loc_006AD9FA:
    c.eax = R32(c.eax);  // 006AD9FA mov eax, [eax]
    Push(c, 0xA06FB168u);  // 006AD9FC push 0xA06FB168
    Push(c, c.eax);  // 006ADA01 push eax
    CallAt(c, R32(0x922188u), 0x006ADA08);  // 006ADA02 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006ADA08 add esp, 0x08
    Push(c, 0x817AB8u);  // 006ADA0B push 0x817AB8
    c.ecx = c.esp + 0x14u;  // 006ADA10 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006ADA19);  // 006ADA14 call 0x0011EB50
    Push(c, 0x0u);  // 006ADA19 push 0x00
    Push(c, 0x0u);  // 006ADA1B push 0x00
    Push(c, 0x0u);  // 006ADA1D push 0x00
    c.eax = c.esp + 0x1Cu;  // 006ADA1F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006ADA23 push 0xD786B4C
    Push(c, c.eax);  // 006ADA28 push eax
    W32(c.esp + 0x30u, 0x0u);  // 006ADA29 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x006ADA37);  // 006ADA31 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006ADA37 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006ADA3A lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 006ADA3E mov ebx, eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006ADA40 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006ADA4D);  // 006ADA48 call 0x0011D640
    c.ebp = 0x6730AE8u;  // 006ADA4D mov ebp, 0x6730AE8
loc_006ADA52:
    Push(c, 0x0u);  // 006ADA52 push 0x00
    Push(c, c.ebx);  // 006ADA54 push ebx
    CallAt(c, R32(0x922520u), 0x006ADA5B);  // 006ADA55 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 006ADA5B add esp, 0x08
    Push(c, 0x7F6000u);  // 006ADA5E push 0x7F6000
    Push(c, c.ecx);  // 006ADA63 push ecx
    c.esi = c.eax;  // 006ADA64 mov esi, eax
    c.eax = c.esp;  // 006ADA66 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006ADA68 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006ADA6C mov [eax], esi
    CallAt(c, 0x0011E750, 0x006ADA73);  // 006ADA6E call 0x0011E750
    c.eax = R32(0x921F94u);  // 006ADA73 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006ADA78 add esp, 0x08
    if (c.eax != 0) {  // 006ADA7D jz 0x006ADA84
        c.eax = c.eax + 0x4u;  // 006ADA7F add eax, 0x04
        goto loc_006ADA86;  // 006ADA82 jmp 0x006ADA86
    }
    c.eax = 0u;  // 006ADA84 xor eax, eax
loc_006ADA86:
    c.edi = R32(c.eax);  // 006ADA86 mov edi, [eax]
    Push(c, 0x10u);  // 006ADA88 push 0x10
    CallAt(c, R32(0x922928u), 0x006ADA90);  // 006ADA8A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006ADA90 add esp, 0x04
    if (c.eax != 0) {  // 006ADA95 jz 0x006ADAAC
        W32(c.eax, 0x7F4A28u);  // 006ADA97 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x69C380u);  // 006ADA9D mov dword ptr [eax+0x04], 0x69C380
        W32(c.eax + 0x8u, c.edi);  // 006ADAA4 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.esi);  // 006ADAA7 mov [eax+0x0C], esi
        goto loc_006ADAAE;  // 006ADAAA jmp 0x006ADAAE
    }
    c.eax = 0u;  // 006ADAAC xor eax, eax
loc_006ADAAE:
    Push(c, 0x0u);  // 006ADAAE push 0x00
    Push(c, c.eax);  // 006ADAB0 push eax
    Push(c, c.edi);  // 006ADAB1 push edi
    Push(c, 0x0u);  // 006ADAB2 push 0x00
    Push(c, 0x0u);  // 006ADAB4 push 0x00
    Push(c, 0x0u);  // 006ADAB6 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006ADABE);  // 006ADAB8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006ADABE add esp, 0x18
    Push(c, c.ebp);  // 006ADAC1 push ebp
    Push(c, c.ecx);  // 006ADAC2 push ecx
    c.eax = c.esp;  // 006ADAC3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006ADAC5 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006ADAC9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006ADAD0);  // 006ADACB call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006ADAD0 add esp, 0x08
    goto loc_006ADA52;  // 006ADAD3 jmp 0x006ADA52
}

// BroLvl_omaheach_UseAnimTree_ScrWait_NotifyName_generic_human (006C6780): calls the script interface's GScr_UseAnimTree ("generic_human"), ScrWait_NotifyName ("goal"), HashMap_Index_PROLOGUE_4641E0, HashMap_Index_PROLOGUE_13, 0x6A49A0; in an SEH frame, its script strings released
void BroLvl_omaheach_UseAnimTree_ScrWait_NotifyName_generic_human(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C6780 push 0xFFFFFFFF
    Push(c, 0x35EBAAu);  // 006C6782 push 0x35EBAA
    c.eax = R32(c.fs_base);  // 006C6787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C678D push eax
    W32(c.fs_base, c.esp);  // 006C678E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006C6795 push ecx
    Push(c, c.esi);  // 006C6796 push esi
    Push(c, c.edi);  // 006C6797 push edi
    Push(c, 0x83A894u);  // 006C6798 push 0x83A894
    c.ecx = c.esp + 0xCu;  // 006C679D lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006C67A6);  // 006C67A1 call 0x0011EB50
    c.edi = R32(c.esp + 0x1Cu);  // 006C67A6 mov edi, [esp+0x1C]
    c.eax = c.esp + 0x8u;  // 006C67AA lea eax, [esp+0x08]
    Push(c, c.eax);  // 006C67AE push eax
    Push(c, c.edi);  // 006C67AF push edi
    W32(c.esp + 0x1Cu, 0x0u);  // 006C67B0 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9225F0u), 0x006C67BE);  // 006C67B8 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 006C67BE add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 006C67C1 lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 006C67C5 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C67D2);  // 006C67CD call 0x0011D640
    Push(c, 0x83AD18u);  // 006C67D2 push 0x83AD18
    Push(c, c.ecx);  // 006C67D7 push ecx
    c.eax = c.esp;  // 006C67D8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006C67DA mov [esp+0x24], esp
    W32(c.eax, c.edi);  // 006C67DE mov [eax], edi
    CallAt(c, 0x0011E750, 0x006C67E5);  // 006C67E0 call 0x0011E750
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 006C67E5 mov al, byte ptr [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C67E9 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006C6876;  // 006C67EE jz 0x006C6876
    c.ecx = c.esp + 0x1Cu;  // 006C67F4 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C67F8 push ecx
    c.ecx = R32(0x921F94u);  // 006C67F9 mov ecx, [0x00921F94]
    c.edx = c.esp + 0x24u;  // 006C67FF lea edx, [esp+0x24]
    Push(c, c.edx);  // 006C6803 push edx
    c.ecx = c.ecx + 0x19Cu;  // 006C6804 add ecx, 0x19C
    W32(c.esp + 0x24u, 0x5E5A79B1u);  // 006C680A mov dword ptr [esp+0x24], 0x5E5A79B1
    W32(c.esp + 0x28u, 0x48A69BE1u);  // 006C6812 mov dword ptr [esp+0x28], 0x48A69BE1
    CallAt(c, 0x004641E0, 0x006C681F);  // 006C681A call 0x004641E0
    c.ecx = c.eax;  // 006C681F mov ecx, eax
    CallAt(c, 0x00461030, 0x006C6826);  // 006C6821 call 0x00461030
    c.ecx = R32(0x8CAB74u);  // 006C6826 mov ecx, [0x008CAB74]
    W32(c.eax, c.ecx);  // 006C682C mov [eax], ecx
    c.eax = R32(0x921F94u);  // 006C682E mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C6835 jz 0x006C683C
        c.esi = c.eax + 0x4u;  // 006C6837 lea esi, [eax+0x04]
        goto loc_006C683E;  // 006C683A jmp 0x006C683E
    }
    c.esi = 0u;  // 006C683C xor esi, esi
loc_006C683E:
    c.edx = R32(c.esp + 0x24u);  // 006C683E mov edx, [esp+0x24]
    Push(c, c.edx);  // 006C6842 push edx
    Push(c, c.ecx);  // 006C6843 push ecx
    c.ecx = c.esp;  // 006C6844 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 006C6846 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 006C684A push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006C6854);  // 006C684F call 0x0011D5E0
    c.eax = 0x5E5A79B1u;  // 006C6854 mov eax, 0x5E5A79B1
    Push(c, c.eax);  // 006C6859 push eax
    Push(c, c.ecx);  // 006C685A push ecx
    c.eax = c.esp;  // 006C685B mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006C685D mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006C6861 push ecx
    W32(c.eax, c.edi);  // 006C6862 mov [eax], edi
    c.ecx = R32(c.esi);  // 006C6864 mov ecx, [esi]
    c.eax = c.esp;  // 006C6866 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006C6868 mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 006C686C mov [eax], ecx
    CallAt(c, 0x006A49A0, 0x006C6873);  // 006C686E call 0x006A49A0
    c.esp = c.esp + 0x14u;  // 006C6873 add esp, 0x14
loc_006C6876:
    c.eax = R32(0x921F94u);  // 006C6876 mov eax, [0x00921F94]
    W32(c.eax + 0x96Cu, R32(c.eax + 0x96Cu) + 1u);  // 006C687B inc [eax+0x96C]
    c.ecx = R32(c.esp + 0xCu);  // 006C6881 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 006C6885 pop edi
    W32(c.fs_base, c.ecx);  // 006C6886 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006C688D pop esi
    c.esp = c.esp + 0x10u;  // 006C688E add esp, 0x10
    return Ret(c);  // 006C6891 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00696B60) { decomp::BroLvl_omaheach_G_CreateCodNote_WaitTill_e1_Idles(ctx); }
DECOMP_FUNC(006975D0) { decomp::BroLvl_omaheach_EndOn_PlaySoundWithNotify_OMA_E07L04o_HAW_Nowgetupt(ctx); }
DECOMP_FUNC(00699150) { decomp::BroLvl_omaheach_EndOn_UseAnimTree_omaha_boat_drones(ctx); }
DECOMP_FUNC(00699250) { decomp::BroLvl_omaheach_UseAnimTree_Unlink_omaha_boat_drones(ctx); }
DECOMP_FUNC(0069C650) { decomp::BroLvl_omaheach_EndOn_GetEntArray_building_1_squad_1_guy(ctx); }
DECOMP_FUNC(006A4620) { decomp::BroLvl_omaha_beach_DepotEndFix88(ctx); }
DECOMP_FUNC(006AD9D0) { decomp::BroLvl_omaheach_EndOn_GetEntArray_building_3_grenade_guy(ctx); }
DECOMP_FUNC(006C6780) { decomp::BroLvl_omaheach_UseAnimTree_ScrWait_NotifyName_generic_human(ctx); }
