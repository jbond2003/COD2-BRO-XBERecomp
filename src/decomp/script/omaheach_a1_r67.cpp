// script / OMAHEACH mission section, agent 1 round 67: omaheach functions whose code is the same, instruction for
// instruction, as a mission script function already decompiled (only the addresses differ: the section's own
// callees, globals, keys and return addresses), generated from that function's body with every address moved
// to the copy's own and checked against the copy's listing line by line.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH (006988B0): calls Scr_HashName ("omaha_depot::StaircaseGuyLowDeath"), the script interface's GScr_GetEntVar, the script interface's Scr_QueueNotify (2 times) (notify hash 0x9C4E472C) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath, 0x00698850, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x006988B0, of OMAHEACH) (the same code as Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH, 0x006988B0, of OMAHEACH)
void Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006988B0 push ecx
    c.eax = c.esp;  // 006988B1 lea eax, [esp]
    Push(c, 0x8161A4u);  // 006988B4 push 0x8161A4
    Push(c, c.eax);  // 006988B9 push eax
    CallAt(c, 0x0011D890, 0x006988BF);  // 006988BA call 0x0011D890
    c.eax = R32(c.eax);  // 006988BF mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 006988C1 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 006988C5 push eax
    Push(c, 0x6730AE8u);  // 006988C6 push 0x6730AE8
    Push(c, c.ecx);  // 006988CB push ecx
    CallAt(c, R32(0x9221C0u), 0x006988D2);  // 006988CC call [0x009221C0]
    c.eax = R32(0x921F94u);  // 006988D2 mov eax, [0x00921F94]
    c.esp = c.esp + 0x14u;  // 006988D7 add esp, 0x14
    if (c.eax != 0) {  // 006988DC jz 0x006988F4
        c.edx = R32(c.eax + 0x4u);  // 006988DE mov edx, [eax+0x04]
        c.eax = c.eax + 0x4u;  // 006988E1 add eax, 0x04
        Push(c, 0x9C4E472Cu);  // 006988E4 push 0x9C4E472C
        Push(c, c.edx);  // 006988E9 push edx
        CallAt(c, R32(0x9221A4u), 0x006988F0);  // 006988EA call [0x009221A4]
        c.esp = c.esp + 0xCu;  // 006988F0 add esp, 0x0C
        return Ret(c);  // 006988F3 ret
    }
    c.eax = 0u;  // 006988F4 xor eax, eax
    c.edx = R32(c.eax);  // 006988F6 mov edx, [eax]
    Push(c, 0x9C4E472Cu);  // 006988F8 push 0x9C4E472C
    Push(c, c.edx);  // 006988FD push edx
    CallAt(c, R32(0x9221A4u), 0x00698904);  // 006988FE call [0x009221A4]
    c.esp = c.esp + 0xCu;  // 00698904 add esp, 0x0C
    return Ret(c);  // 00698907 ret
}

// ScrField_fire_sound_IsDefined_OMAHEACH (00699BF0): calls ScrIface_Jump9E8, ScriptKeyTable_GetStringCopy, ScriptString_Release; the script interface's 0x922214 (the same code as ScrField_fire_sound_IsDefined_KASSPASS, 0x004F31B0, of KASSPASS)
void ScrField_fire_sound_IsDefined_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 00699BF0 push ecx
    Push(c, c.edi);  // 00699BF1 push edi
    c.edi = R32(c.esp + 0xCu);  // 00699BF2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 00699BF6 push edi
    CallAt(c, R32(0x922214u), 0x00699BFD);  // 00699BF7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00699BFD add esp, 0x04
    if (c.eax != 0) {  // 00699C02 jz 0x00699C11
        Push(c, c.edi);  // 00699C04 push edi
        CallAt(c, 0x0011DB20, 0x00699C0A);  // 00699C05 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00699C0A add esp, 0x04
        if (c.eax != 0) goto loc_00699C19;  // 00699C0F jnz 0x00699C19
    }
    W8(c.esi, uint8_t(0x0u));  // 00699C11 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00699C14 mov eax, esi
    c.edi = Pop(c);  // 00699C16 pop edi
    c.ecx = Pop(c);  // 00699C17 pop ecx
    return Ret(c);  // 00699C18 ret
loc_00699C19:
    Push(c, 0xB8847B26u);  // 00699C19 push 0xB8847B26
    c.ecx = c.esp + 0x8u;  // 00699C1E lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00699C22 push ecx
    c.ecx = c.eax;  // 00699C23 mov ecx, eax
    CallAt(c, 0x0052BD10, 0x00699C2A);  // 00699C25 call 0x0052BD10
    SetLow8(c.edx, (R32(c.eax) != 0x0u) ? 1u : 0u);  // 00699C2D setnz dl
    c.ecx = c.esp + 0x4u;  // 00699C30 lea ecx, [esp+0x04]
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00699C34 mov byte ptr [esi], dl
    CallAt(c, 0x0011D640, 0x00699C3B);  // 00699C36 call 0x0011D640
    c.eax = c.esi;  // 00699C3B mov eax, esi
    c.edi = Pop(c);  // 00699C3D pop edi
    c.ecx = Pop(c);  // 00699C3E pop ecx
    return Ret(c);  // 00699C3F ret
}

// BroLvl_omaheach_SetKeyField_BEE60 (0069D280): a piece of FUN_004bed20 (+0x140); a key table field of the entity set (ScriptKeyTable_Find, KeyTable_Set); calls ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set (the same code as BroLvl_tunisia_SetKeyField_BEE60, 0x004BEE60, of TUNISIA)
void BroLvl_omaheach_SetKeyField_BEE60(X86Context& c) {
    c.eax = R32(c.esp + 0x4u);  // 0069D280 mov eax, [esp+0x04]
    Push(c, c.esi);  // 0069D284 push esi
    Push(c, c.eax);  // 0069D285 push eax
    CallAt(c, 0x0011DB20, 0x0069D28B);  // 0069D286 call 0x0011DB20
    c.esi = c.eax;  // 0069D28B mov esi, eax
    c.esp = c.esp + 0x4u;  // 0069D28D add esp, 0x04
    if (c.esi == 0) {  // 0069D292 jnz 0x0069D299
        c.esi = 0x922E94u;  // 0069D294 mov esi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 0069D299 push 0x9AF3E4C4
    c.ecx = c.esi;  // 0069D29E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x0069D2A5);  // 0069D2A0 call 0x0011DB70
    if (c.eax == 0) {  // 0069D2A7 jnz 0x0069D2B6
        Push(c, c.eax);  // 0069D2A9 push eax
        Push(c, 0x9AF3E4C4u);  // 0069D2AA push 0x9AF3E4C4
        c.ecx = c.esi;  // 0069D2AF mov ecx, esi
        CallAt(c, 0x0011EA10, 0x0069D2B6);  // 0069D2B1 call 0x0011EA10
    }
    c.esi = Pop(c);  // 0069D2B6 pop esi
    return Ret(c);  // 0069D2B7 ret
}

// BroLvl_omaheach_DeleteGarbage (0069DB80): the entities named "garbage" read (Scr_GetArgStrings) and each deleted (0x922568), then the array freed (the same code as BroLvl_oran_DeleteGarbage, 0x00472CA0, of ORAN)
void BroLvl_omaheach_DeleteGarbage(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069DB80 push 0xFFFFFFFF
    Push(c, 0x35C3C8u);  // 0069DB82 push 0x35C3C8
    c.eax = R32(c.fs_base);  // 0069DB87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069DB8D push eax
    W32(c.fs_base, c.esp);  // 0069DB8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0069DB95 sub esp, 0x10
    Push(c, c.ebx);  // 0069DB98 push ebx
    c.ebx = 0u;  // 0069DB99 xor ebx, ebx
    Push(c, c.esi);  // 0069DB9B push esi
    W32(c.esp + 0xCu, c.ebx);  // 0069DB9C mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 0069DBA0 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 0069DBA4 mov [esp+0x14], ebx
    Push(c, 0x816AC4u);  // 0069DBA8 push 0x816AC4
    c.ecx = c.esp + 0xCu;  // 0069DBAD lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 0069DBB1 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x0069DBBA);  // 0069DBB5 call 0x0011EB50
    Push(c, c.ebx);  // 0069DBBA push ebx
    c.ecx = c.esp + 0x10u;  // 0069DBBB lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0069DBBF push ecx
    c.eax = 0x93C97595u;  // 0069DBC0 mov eax, 0x93C97595
    Push(c, c.eax);  // 0069DBC5 push eax
    c.edx = c.esp + 0x14u;  // 0069DBC6 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069DBCA push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 0069DBCB mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x0069DBD5);  // 0069DBD0 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0069DBD5 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 0069DBD8 lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 0069DBDC mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x0069DBE5);  // 0069DBE0 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 0069DBE5 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0069DBE9 xor eax, eax
    c.esi = 0u;  // 0069DBEB xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 0069DBEF setnle al
    if (c.eax == c.ebx) goto loc_0069DC37;  // 0069DBF4 jz 0x0069DC37
loc_0069DBF6:
    if (c.esi < c.ecx) {  // 0069DBF8 jnb 0x0069DC03
        c.eax = R32(c.esp + 0xCu);  // 0069DBFA mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 0069DBFE lea eax, [eax+esi*4]
        goto loc_0069DC1B;  // 0069DC01 jmp 0x0069DC1B
    }
    c.eax = c.esi + 0x1u;  // 0069DC03 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0069DC06 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0069DC09 push ecx
    Push(c, c.eax);  // 0069DC0A push eax
    c.ecx = c.esp + 0x14u;  // 0069DC0B lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x0069DC14);  // 0069DC0F call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 0069DC14 mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 0069DC18 lea eax, [edx+esi*4]
loc_0069DC1B:
    c.eax = R32(c.eax);  // 0069DC1B mov eax, [eax]
    Push(c, c.eax);  // 0069DC1D push eax
    CallAt(c, R32(0x922568u), 0x0069DC24);  // 0069DC1E call [0x00922568]
    c.ecx = R32(c.esp + 0x18u);  // 0069DC24 mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 0069DC28 add esp, 0x04
    c.esi = c.esi + 1u;  // 0069DC2B inc esi
    c.eax = 0u;  // 0069DC2C xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0069DC30 setl al
    if (c.eax != c.ebx) goto loc_0069DBF6;  // 0069DC35 jnz 0x0069DBF6
loc_0069DC37:
    c.eax = R32(c.esp + 0xCu);  // 0069DC37 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 0069DC3B pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0069DC3E mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 0069DC46 pop ebx
    if (ua != ub) {  // 0069DC47 jz 0x0069DC52
        Push(c, c.eax);  // 0069DC49 push eax
        CallAt(c, 0x002F5E10, 0x0069DC4F);  // 0069DC4A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0069DC4F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 0069DC52 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 0069DC56 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 0069DC5D add esp, 0x1C
    return Ret(c);  // 0069DC60 ret
}

// BroLvl_omaheach_DeleteBunkers (006B4540): calls Scr_GetEntArray ("delete_bunkers"), PtrVector_Assign_PROLOGUE_45C270, 0x6AFB80, Scr_Free; sets the level object's byte +0x30; in an SEH frame, its script strings released (the same code as BroLvl_omaheach_DeleteBunkers, 0x006B4490, of OMAHEACH) (the same code as BroLvl_omaheach_DeleteBunkers, 0x006B4540, of OMAHEACH) (the same code as BroLvl_omaheach_DeleteBunkers, 0x006B4540, of OMAHEACH)
void BroLvl_omaheach_DeleteBunkers(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B4540 push 0xFFFFFFFF
    Push(c, 0x35DE17u);  // 006B4542 push 0x35DE17
    c.eax = R32(c.fs_base);  // 006B4547 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B454D push eax
    W32(c.fs_base, c.esp);  // 006B454E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006B4555 sub esp, 0x14
    Push(c, c.ebx);  // 006B4558 push ebx
    c.ebx = 0u;  // 006B4559 xor ebx, ebx
    W32(c.esp + 0xCu, c.ebx);  // 006B455B mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006B455F mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006B4563 mov [esp+0x14], ebx
    Push(c, 0x818418u);  // 006B4567 push 0x818418
    c.ecx = c.esp + 0x8u;  // 006B456C lea ecx, [esp+0x08]
    W32(c.esp + 0x24u, c.ebx);  // 006B4570 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006B4579);  // 006B4574 call 0x0011EB50
    Push(c, c.ebx);  // 006B4579 push ebx
    c.ecx = c.esp + 0x10u;  // 006B457A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006B457E push ecx
    c.eax = 0x2D36ED4Eu;  // 006B457F mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006B4584 push eax
    c.edx = c.esp + 0x10u;  // 006B4585 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006B4589 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006B458A mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006B4594);  // 006B458F call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B4594 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B4597 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006B459B mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006B45A4);  // 006B459F call 0x0011D640
    c.esp = c.esp - 0xCu;  // 006B45A4 sub esp, 0x0C
    c.ecx = c.esp;  // 006B45A7 mov ecx, esp
    c.eax = c.esp + 0x18u;  // 006B45A9 lea eax, [esp+0x18]
    W32(c.esp + 0x14u, c.esp);  // 006B45AD mov [esp+0x14], esp
    Push(c, c.eax);  // 006B45B1 push eax
    W32(c.ecx, c.ebx);  // 006B45B2 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006B45B4 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006B45B7 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006B45BF);  // 006B45BA call 0x0045C270
    CallAt(c, 0x006AFB80, 0x006B45C4);  // 006B45BF call 0x006AFB80
    c.eax = R32(c.esp + 0x18u);  // 006B45C4 mov eax, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 006B45C8 add esp, 0x0C
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006B45CD mov dword ptr [esp+0x20], 0xFFFFFFFF
    if (ua != ub) {  // 006B45D5 jz 0x006B45E0
        Push(c, c.eax);  // 006B45D7 push eax
        CallAt(c, 0x002F5E10, 0x006B45DD);  // 006B45D8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B45DD add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x18u);  // 006B45E0 mov ecx, [esp+0x18]
    W32(c.fs_base, c.ecx);  // 006B45E4 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B45EB pop ebx
    c.esp = c.esp + 0x20u;  // 006B45EC add esp, 0x20
    return Ret(c);  // 006B45EF ret
}

// BroLvl_omaheach_FinalDeathOrgTargets (006B0490): calls ScrCall_ScrEnt_GetTarget, Scr_GetEntArray, DynArray_Resize, ScrCall_ScrEnt_GetScriptNoteworthy, DynArray_Resize ("final_deathorg"), the script interface's GScr_Delete, Scr_Free; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_FinalDeathOrgTargets, 0x006261B0, of PIANLUPO) (the same code as BroLvl_omaheach_FinalDeathOrgTargets, 0x006B0490, of OMAHEACH) (the same code as BroLvl_omaheach_FinalDeathOrgTargets, 0x006B0490, of OMAHEACH)
void BroLvl_omaheach_FinalDeathOrgTargets(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B0490 push 0xFFFFFFFF
    Push(c, 0x35D9AFu);  // 006B0492 push 0x35D9AF
    c.eax = R32(c.fs_base);  // 006B0497 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B049D push eax
    W32(c.fs_base, c.esp);  // 006B049E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006B04A5 sub esp, 0x10
    Push(c, c.edi);  // 006B04A8 push edi
    c.edi = 0u;  // 006B04A9 xor edi, edi
    W32(c.esp + 0x8u, c.edi);  // 006B04AB mov [esp+0x08], edi
    W32(c.esp + 0xCu, c.edi);  // 006B04AF mov [esp+0x0C], edi
    W32(c.esp + 0x10u, c.edi);  // 006B04B3 mov [esp+0x10], edi
    c.eax = c.esp + 0x4u;  // 006B04B7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006B04BB push eax
    c.ecx = c.esp + 0x28u;  // 006B04BC lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.edi);  // 006B04C0 mov [esp+0x20], edi
    CallAt(c, 0x00119E50, 0x006B04C9);  // 006B04C4 call 0x00119E50
    Push(c, c.edi);  // 006B04C9 push edi
    c.edx = c.esp + 0xCu;  // 006B04CA lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006B04CE push edx
    c.ecx = 0xD786B4Cu;  // 006B04CF mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006B04D4 push ecx
    Push(c, c.eax);  // 006B04D5 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006B04D6 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011F5D0, 0x006B04E0);  // 006B04DB call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B04E0 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006B04E3 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 006B04E7 mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x006B04F1);  // 006B04EC call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006B04F1 mov ecx, [esp+0x10]
    c.eax = 0u;  // 006B04F5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006B04F9 setnle al
    if (c.eax == c.edi) goto loc_006B05BA;  // 006B04FE jz 0x006B05BA
    Push(c, c.ebx);  // 006B0504 push ebx
    Push(c, c.ebp);  // 006B0505 push ebp
    Push(c, c.esi);  // 006B0506 push esi
    c.esi = 0x1u;  // 006B0507 mov esi, 0x01
    c.esp = c.esp;  // 006B050C lea esp, [esp]
loc_006B0510:
    c.ebp = c.esi - 0x1u;  // 006B0510 lea ebp, [esi-0x01]
    if (c.ebp < c.ecx) {  // 006B0515 jnb 0x006B0520
        c.eax = R32(c.esp + 0x14u);  // 006B0517 mov eax, [esp+0x14]
        c.ecx = c.edi + c.eax * 1;  // 006B051B lea ecx, [edi+eax*1]
        goto loc_006B0535;  // 006B051E jmp 0x006B0535
    }
    c.ecx = c.esi + 0x3u;  // 006B0520 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006B0523 push ecx
    Push(c, c.esi);  // 006B0524 push esi
    c.ecx = c.esp + 0x1Cu;  // 006B0525 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006B052E);  // 006B0529 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006B052E mov edx, [esp+0x14]
    c.ecx = c.edi + c.edx * 1;  // 006B0532 lea ecx, [edi+edx*1]
loc_006B0535:
    c.eax = c.esp + 0x10u;  // 006B0535 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006B0539 push eax
    CallAt(c, 0x0011A0D0, 0x006B053F);  // 006B053A call 0x0011A0D0
    Push(c, 0x8108F4u);  // 006B053F push 0x8108F4
    Push(c, c.eax);  // 006B0544 push eax
    W8(c.esp + 0x30u, uint8_t(0x2u));  // 006B0545 mov byte ptr [esp+0x30], 0x02
    CallAt(c, 0x0011D7C0, 0x006B054F);  // 006B054A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006B054F add esp, 0x08
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006B0552 mov bl, al
    SetLow8(c.ebx, (c.ebx & 0xFF) != 0 ? 0xFFu : 0u);  // 006B0554 neg bl; 006B0556 sbb bl, bl (carry: bl was not 0)
    c.ecx = c.esp + 0x10u;  // 006B0558 lea ecx, [esp+0x10]
    SetLow8(c.ebx, (c.ebx & 0xFF) + 1u);  // 006B055C inc bl
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 006B055E mov byte ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D640, 0x006B0568);  // 006B0563 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006B059B;  // 006B056A jz 0x006B059B
    if (c.ebp < R32(c.esp + 0x1Cu)) {  // 006B0570 jnb 0x006B057B
        c.ecx = R32(c.esp + 0x14u);  // 006B0572 mov ecx, [esp+0x14]
        c.eax = c.edi + c.ecx * 1;  // 006B0576 lea eax, [edi+ecx*1]
        goto loc_006B058F;  // 006B0579 jmp 0x006B058F
    }
    c.edx = c.esi + 0x3u;  // 006B057B lea edx, [esi+0x03]
    Push(c, c.edx);  // 006B057E push edx
    Push(c, c.esi);  // 006B057F push esi
    c.ecx = c.esp + 0x1Cu;  // 006B0580 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006B0589);  // 006B0584 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006B0589 mov eax, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006B058D add eax, edi
loc_006B058F:
    c.eax = R32(c.eax);  // 006B058F mov eax, [eax]
    Push(c, c.eax);  // 006B0591 push eax
    CallAt(c, R32(0x922540u), 0x006B0598);  // 006B0592 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 006B0598 add esp, 0x04
loc_006B059B:
    c.ecx = R32(c.esp + 0x1Cu);  // 006B059B mov ecx, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006B059F inc esi
    c.eax = 0u;  // 006B05A0 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006B05A2 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006B05A5 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006B05AA setl al
    if (c.eax != 0) goto loc_006B0510;  // 006B05AF jnz 0x006B0510
    c.esi = Pop(c);  // 006B05B5 pop esi
    c.ebp = Pop(c);  // 006B05B6 pop ebp
    c.edi = 0u;  // 006B05B7 xor edi, edi
    c.ebx = Pop(c);  // 006B05B9 pop ebx
loc_006B05BA:
    c.eax = R32(c.esp + 0x8u);  // 006B05BA mov eax, [esp+0x08]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006B05C0 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.edi = Pop(c);  // 006B05C8 pop edi
    if (ua != ub) {  // 006B05C9 jz 0x006B05D4
        Push(c, c.eax);  // 006B05CB push eax
        CallAt(c, 0x002F5E10, 0x006B05D1);  // 006B05CC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B05D1 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006B05D4 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006B05D8 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006B05DF add esp, 0x1C
    return Ret(c);  // 006B05E2 ret
}

// BroLvl_omaheach_SetGoalNodeByTargetname (00692D20): calls the script interface's GScr_GetNode ("targetname"), the script interface's GScr_SetGoalNode; in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_SetGoalNodeByTargetname, 0x006088A0, of PIANLUPO) (the same code as BroLvl_omaheach_SetGoalNodeByTargetname, 0x00692D20, of OMAHEACH) (the same code as BroLvl_omaheach_SetGoalNodeByTargetname, 0x00692D20, of OMAHEACH)
void BroLvl_omaheach_SetGoalNodeByTargetname(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00692D20 push 0xFFFFFFFF
    Push(c, 0x35B760u);  // 00692D22 push 0x35B760
    c.eax = R32(c.fs_base);  // 00692D27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00692D2D push eax
    W32(c.fs_base, c.esp);  // 00692D2E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00692D35 sub esp, 0x08
    Push(c, 0x82DDA8u);  // 00692D38 push 0x82DDA8
    c.ecx = c.esp + 0x4u;  // 00692D3D lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, 0x0u);  // 00692D41 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011EB50, 0x00692D4E);  // 00692D49 call 0x0011EB50
    Push(c, 0x0u);  // 00692D4E push 0x00
    Push(c, 0x0u);  // 00692D50 push 0x00
    c.eax = c.esp + 0x8u;  // 00692D52 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00692D56 push eax
    c.ecx = c.esp + 0x24u;  // 00692D57 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00692D5B push ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 00692D5C mov byte ptr [esp+0x20], 0x01
    CallAt(c, R32(0x9221CCu), 0x00692D67);  // 00692D61 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00692D67 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x4u, c.eax);  // 00692D6D mov [esp+0x04], eax
    if (ua == ub) {  // 00692D71 jnz 0x00692D7B
        W32(c.esp + 0x4u, 0x0u);  // 00692D73 mov dword ptr [esp+0x04], 0x00
    }
    c.ecx = c.esp;  // 00692D7B lea ecx, [esp]
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 00692D7E mov byte ptr [esp+0x10], 0x00
    CallAt(c, 0x0011D640, 0x00692D88);  // 00692D83 call 0x0011D640
    c.eax = R32(0x921FA8u);  // 00692D88 mov eax, [0x00921FA8]
    c.edx = c.esp + 0x4u;  // 00692D8D lea edx, [esp+0x04]
    Push(c, c.edx);  // 00692D91 push edx
    Push(c, c.eax);  // 00692D92 push eax
    CallAt(c, R32(0x922618u), 0x00692D99);  // 00692D93 call [0x00922618]
    c.esp = c.esp + 0x8u;  // 00692D99 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00692D9C lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00692DA0 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00692DAD);  // 00692DA8 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 00692DAD mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00692DB1 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00692DB8 add esp, 0x14
    return Ret(c);  // 00692DBB ret
}

// BroLvl_omaheach_Vec3SquareComponents (00692EE0): (vec*) each of the three floats of the vector squared in place (the same code as BroLvl_pianlupo_Vec3SquareComponents, 0x00608570, of PIANLUPO) (the same code as BroLvl_omaheach_Vec3SquareComponents, 0x00692EE0, of OMAHEACH) (the same code as BroLvl_omaheach_Vec3SquareComponents, 0x00692EE0, of OMAHEACH)
void BroLvl_omaheach_Vec3SquareComponents(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 00692EE0 sub esp, 0x0C
    c.eax = R32(c.esp + 0x10u);  // 00692EE3 mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.eax));  // 00692EE7 movss xmm0, dword ptr [eax]
    c.xmm[1] = c.xmm[0];  // 00692EEB movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00692EEE mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x4u));  // 00692EF2 movss xmm0, dword ptr [eax+0x04]
    W32(c.esp, c.xmm[1].u[0]);  // 00692EF7 movss [esp], xmm1
    c.ecx = R32(c.esp);  // 00692EFC mov ecx, [esp]
    c.xmm[1] = c.xmm[0];  // 00692EFF movaps xmm1, xmm0
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00692F02 mulss xmm1, xmm0
    LoadSS(c, 0, R32(c.eax + 0x8u));  // 00692F06 movss xmm0, dword ptr [eax+0x08]
    W32(c.esp + 0x4u, c.xmm[1].u[0]);  // 00692F0B movss [esp+0x04], xmm1
    c.edx = R32(c.esp + 0x4u);  // 00692F11 mov edx, [esp+0x04]
    c.xmm[1] = c.xmm[0];  // 00692F15 movaps xmm1, xmm0
    W32(c.eax, c.ecx);  // 00692F18 mov [eax], ecx
    c.xmm[1].f[0] = MulSS(c.xmm[1].f[0], c.xmm[0].f[0]);  // 00692F1A mulss xmm1, xmm0
    W32(c.esp + 0x8u, c.xmm[1].u[0]);  // 00692F1E movss [esp+0x08], xmm1
    c.ecx = R32(c.esp + 0x8u);  // 00692F24 mov ecx, [esp+0x08]
    W32(c.eax + 0x4u, c.edx);  // 00692F28 mov [eax+0x04], edx
    W32(c.eax + 0x8u, c.ecx);  // 00692F2B mov [eax+0x08], ecx
    c.esp = c.esp + 0xCu;  // 00692F2E add esp, 0x0C
    return Ret(c);  // 00692F31 ret
}

// LevelScript_omaheach_AnimHandles_oran_halftrack_gunner (00693270): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_omaheach_AnimHandles_oran_halftrack_gunner(X86Context& c) {
    if (c.ecx != 0x38B194u) {  // 00693276 jz 0x006932C1
        if (c.ecx != 0x4D9C5D04u) {  // 0069327E jz 0x006932A6
            if (c.ecx != 0xB30011DBu) {  // 00693286 jz 0x0069328B
                c.eax = 0u;  // 00693288 xor eax, eax
                return Ret(c);  // 0069328A ret
            }
            if (c.eax != 0) {  // 0069328D jz 0x0069329D
                c.ecx = R32(0x8CAAFCu);  // 0069328F mov ecx, [0x008CAAFC]
                W32(c.eax, c.ecx);  // 00693295 mov [eax], ecx
                c.eax = R32(0x8CAAFCu);  // 00693297 mov eax, [0x008CAAFC]
                return Ret(c);  // 0069329C ret
            }
            W32(0x8CAAFCu, c.edx);  // 0069329D mov [0x008CAAFC], edx
            c.eax = c.edx;  // 006932A3 mov eax, edx
            return Ret(c);  // 006932A5 ret
        }
        if (c.eax != 0) {  // 006932A8 jz 0x006932B8
            c.edx = R32(0x8CAB08u);  // 006932AA mov edx, [0x008CAB08]
            W32(c.eax, c.edx);  // 006932B0 mov [eax], edx
            c.eax = R32(0x8CAB08u);  // 006932B2 mov eax, [0x008CAB08]
            return Ret(c);  // 006932B7 ret
        }
        W32(0x8CAB08u, c.edx);  // 006932B8 mov [0x008CAB08], edx
        c.eax = c.edx;  // 006932BE mov eax, edx
        return Ret(c);  // 006932C0 ret
    }
    if (c.eax != 0) {  // 006932C3 jz 0x006932D3
        c.ecx = R32(0x8CAB14u);  // 006932C5 mov ecx, [0x008CAB14]
        W32(c.eax, c.ecx);  // 006932CB mov [eax], ecx
        c.eax = R32(0x8CAB14u);  // 006932CD mov eax, [0x008CAB14]
        return Ret(c);  // 006932D2 ret
    }
    W32(0x8CAB14u, c.edx);  // 006932D3 mov [0x008CAB14], edx
    c.eax = c.edx;  // 006932D9 mov eax, edx
    return Ret(c);  // 006932DB ret
}

// LevelScript_omaheach_AnimHandles_oran_halftrack_gunner_6932E0 (006932E0): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_omaheach_AnimHandles_oran_halftrack_gunner_6932E0(X86Context& c) {
    if (c.ecx != 0x38B194u) {  // 006932E6 jz 0x00693331
        if (c.ecx != 0x508DFAF3u) {  // 006932EE jz 0x00693316
            if (c.ecx != 0x9AC3C281u) {  // 006932F6 jz 0x006932FB
                c.eax = 0u;  // 006932F8 xor eax, eax
                return Ret(c);  // 006932FA ret
            }
            if (c.eax != 0) {  // 006932FD jz 0x0069330D
                c.ecx = R32(0x8CAB20u);  // 006932FF mov ecx, [0x008CAB20]
                W32(c.eax, c.ecx);  // 00693305 mov [eax], ecx
                c.eax = R32(0x8CAB20u);  // 00693307 mov eax, [0x008CAB20]
                return Ret(c);  // 0069330C ret
            }
            W32(0x8CAB20u, c.edx);  // 0069330D mov [0x008CAB20], edx
            c.eax = c.edx;  // 00693313 mov eax, edx
            return Ret(c);  // 00693315 ret
        }
        if (c.eax != 0) {  // 00693318 jz 0x00693328
            c.edx = R32(0x8CAB38u);  // 0069331A mov edx, [0x008CAB38]
            W32(c.eax, c.edx);  // 00693320 mov [eax], edx
            c.eax = R32(0x8CAB38u);  // 00693322 mov eax, [0x008CAB38]
            return Ret(c);  // 00693327 ret
        }
        W32(0x8CAB38u, c.edx);  // 00693328 mov [0x008CAB38], edx
        c.eax = c.edx;  // 0069332E mov eax, edx
        return Ret(c);  // 00693330 ret
    }
    if (c.eax != 0) {  // 00693333 jz 0x00693343
        c.ecx = R32(0x8CAB2Cu);  // 00693335 mov ecx, [0x008CAB2C]
        W32(c.eax, c.ecx);  // 0069333B mov [eax], ecx
        c.eax = R32(0x8CAB2Cu);  // 0069333D mov eax, [0x008CAB2C]
        return Ret(c);  // 00693342 ret
    }
    W32(0x8CAB2Cu, c.edx);  // 00693343 mov [0x008CAB2C], edx
    c.eax = c.edx;  // 00693349 mov eax, edx
    return Ret(c);  // 0069334B ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_OMAHEACH (00693350): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_OMAHEACH(X86Context& c) {
    if (c.ecx != 0x3BD74874u) {  // 00693356 jz 0x0069335B
        c.eax = 0u;  // 00693358 xor eax, eax
        return Ret(c);  // 0069335A ret
    }
    if (c.eax != 0) {  // 0069335D jz 0x0069336D
        c.ecx = R32(0x8CAB44u);  // 0069335F mov ecx, [0x008CAB44]
        W32(c.eax, c.ecx);  // 00693365 mov [eax], ecx
        c.eax = R32(0x8CAB44u);  // 00693367 mov eax, [0x008CAB44]
        return Ret(c);  // 0069336C ret
    }
    W32(0x8CAB44u, c.edx);  // 0069336D mov [0x008CAB44], edx
    c.eax = c.edx;  // 00693373 mov eax, edx
    return Ret(c);  // 00693375 ret
}

// LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones_OMAHEACH (00693380): (key in ecx, out* in eax, value in edx) the convoy_stuart_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones, 0x004EC1A0, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones_OMAHEACH(X86Context& c) {
    if (c.ecx <= 0x698F3D5Fu) {  // 00693386 jnbe 0x00693416
        if (c.ecx != 0x698F3D5Fu) {  // 0069338C jz 0x006933FB
            if (c.ecx != 0x10554522u) {  // 00693394 jz 0x006933E0
                if (c.ecx != 0x48873823u) {  // 0069339C jz 0x006933C5
                    if (c.ecx != 0x69888A9Fu) goto loc_0069342E;  // 006933A4 jnz 0x0069342E
                    if (c.eax != 0) {  // 006933AC jz 0x006933BC
                        c.ecx = R32(0x8CAB98u);  // 006933AE mov ecx, [0x008CAB98]
                        W32(c.eax, c.ecx);  // 006933B4 mov [eax], ecx
                        c.eax = R32(0x8CAB98u);  // 006933B6 mov eax, [0x008CAB98]
                        return Ret(c);  // 006933BB ret
                    }
                    W32(0x8CAB98u, c.edx);  // 006933BC mov [0x008CAB98], edx
                    c.eax = c.edx;  // 006933C2 mov eax, edx
                    return Ret(c);  // 006933C4 ret
                }
                if (c.eax != 0) {  // 006933C7 jz 0x006933D7
                    c.edx = R32(0x8CAB50u);  // 006933C9 mov edx, [0x008CAB50]
                    W32(c.eax, c.edx);  // 006933CF mov [eax], edx
                    c.eax = R32(0x8CAB50u);  // 006933D1 mov eax, [0x008CAB50]
                    return Ret(c);  // 006933D6 ret
                }
                W32(0x8CAB50u, c.edx);  // 006933D7 mov [0x008CAB50], edx
                c.eax = c.edx;  // 006933DD mov eax, edx
                return Ret(c);  // 006933DF ret
            }
            if (c.eax != 0) {  // 006933E2 jz 0x006933F2
                c.ecx = R32(0x8CAB74u);  // 006933E4 mov ecx, [0x008CAB74]
                W32(c.eax, c.ecx);  // 006933EA mov [eax], ecx
                c.eax = R32(0x8CAB74u);  // 006933EC mov eax, [0x008CAB74]
                return Ret(c);  // 006933F1 ret
            }
            W32(0x8CAB74u, c.edx);  // 006933F2 mov [0x008CAB74], edx
            c.eax = c.edx;  // 006933F8 mov eax, edx
            return Ret(c);  // 006933FA ret
        }
        if (c.eax != 0) {  // 006933FD jz 0x0069340D
            c.edx = R32(0x8CAB8Cu);  // 006933FF mov edx, [0x008CAB8C]
            W32(c.eax, c.edx);  // 00693405 mov [eax], edx
            c.eax = R32(0x8CAB8Cu);  // 00693407 mov eax, [0x008CAB8C]
            return Ret(c);  // 0069340C ret
        }
        W32(0x8CAB8Cu, c.edx);  // 0069340D mov [0x008CAB8C], edx
        c.eax = c.edx;  // 00693413 mov eax, edx
        return Ret(c);  // 00693415 ret
    }
    if (c.ecx == 0xBFF89FDAu) goto loc_00693467;  // 0069341C jz 0x00693467
    if (c.ecx == 0xBFFF281Au) goto loc_0069344C;  // 00693424 jz 0x0069344C
    if (c.ecx == 0xE6816294u) goto loc_00693431;  // 0069342C jz 0x00693431
loc_0069342E:
    c.eax = 0u;  // 0069342E xor eax, eax
    return Ret(c);  // 00693430 ret
loc_00693431:
    if (c.eax != 0) {  // 00693433 jz 0x00693443
        c.ecx = R32(0x8CAB80u);  // 00693435 mov ecx, [0x008CAB80]
        W32(c.eax, c.ecx);  // 0069343B mov [eax], ecx
        c.eax = R32(0x8CAB80u);  // 0069343D mov eax, [0x008CAB80]
        return Ret(c);  // 00693442 ret
    }
    W32(0x8CAB80u, c.edx);  // 00693443 mov [0x008CAB80], edx
    c.eax = c.edx;  // 00693449 mov eax, edx
    return Ret(c);  // 0069344B ret
loc_0069344C:
    if (c.eax != 0) {  // 0069344E jz 0x0069345E
        c.edx = R32(0x8CAB5Cu);  // 00693450 mov edx, [0x008CAB5C]
        W32(c.eax, c.edx);  // 00693456 mov [eax], edx
        c.eax = R32(0x8CAB5Cu);  // 00693458 mov eax, [0x008CAB5C]
        return Ret(c);  // 0069345D ret
    }
    W32(0x8CAB5Cu, c.edx);  // 0069345E mov [0x008CAB5C], edx
    c.eax = c.edx;  // 00693464 mov eax, edx
    return Ret(c);  // 00693466 ret
loc_00693467:
    if (c.eax != 0) {  // 00693469 jz 0x00693479
        c.ecx = R32(0x8CAB68u);  // 0069346B mov ecx, [0x008CAB68]
        W32(c.eax, c.ecx);  // 00693471 mov [eax], ecx
        c.eax = R32(0x8CAB68u);  // 00693473 mov eax, [0x008CAB68]
        return Ret(c);  // 00693478 ret
    }
    W32(0x8CAB68u, c.edx);  // 00693479 mov [0x008CAB68], edx
    c.eax = c.edx;  // 0069347F mov eax, edx
    return Ret(c);  // 00693481 ret
}

// LevelScript_kasserine_pass_AnimHandles_omaheach_e9_drones (00693490): (key in ecx, out* in eax, value in edx) the kasspass_e9_drones anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_e9_drones, 0x004ECDC0, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_omaheach_e9_drones(X86Context& c) {
    if (c.ecx <= 0xA93D9EF3u) {  // 00693496 jnbe 0x00693576
        if (c.ecx != 0xA93D9EF3u) {  // 0069349C jz 0x0069355B
            if (c.ecx <= 0x37F34A02u) {  // 006934A8 jnbe 0x00693511
                if (c.ecx != 0x37F34A02u) {  // 006934AA jz 0x006934F6
                    if (c.ecx != 0x38B194u) {  // 006934B2 jz 0x006934DB
                        if (c.ecx != 0x189124F2u) goto loc_006935E9;  // 006934BA jnz 0x006935E9
                        if (c.eax != 0) {  // 006934C2 jz 0x006934D2
                            c.ecx = R32(0x8CABF8u);  // 006934C4 mov ecx, [0x008CABF8]
                            W32(c.eax, c.ecx);  // 006934CA mov [eax], ecx
                            c.eax = R32(0x8CABF8u);  // 006934CC mov eax, [0x008CABF8]
                            return Ret(c);  // 006934D1 ret
                        }
                        W32(0x8CABF8u, c.edx);  // 006934D2 mov [0x008CABF8], edx
                        c.eax = c.edx;  // 006934D8 mov eax, edx
                        return Ret(c);  // 006934DA ret
                    }
                    if (c.eax != 0) {  // 006934DD jz 0x006934ED
                        c.edx = R32(0x8CAC10u);  // 006934DF mov edx, [0x008CAC10]
                        W32(c.eax, c.edx);  // 006934E5 mov [eax], edx
                        c.eax = R32(0x8CAC10u);  // 006934E7 mov eax, [0x008CAC10]
                        return Ret(c);  // 006934EC ret
                    }
                    W32(0x8CAC10u, c.edx);  // 006934ED mov [0x008CAC10], edx
                    c.eax = c.edx;  // 006934F3 mov eax, edx
                    return Ret(c);  // 006934F5 ret
                }
                if (c.eax != 0) {  // 006934F8 jz 0x00693508
                    c.ecx = R32(0x8CABE0u);  // 006934FA mov ecx, [0x008CABE0]
                    W32(c.eax, c.ecx);  // 00693500 mov [eax], ecx
                    c.eax = R32(0x8CABE0u);  // 00693502 mov eax, [0x008CABE0]
                    return Ret(c);  // 00693507 ret
                }
                W32(0x8CABE0u, c.edx);  // 00693508 mov [0x008CABE0], edx
                c.eax = c.edx;  // 0069350E mov eax, edx
                return Ret(c);  // 00693510 ret
            }
            if (c.ecx != 0x3821817Du) {  // 00693517 jz 0x00693540
                if (c.ecx != 0x7DE0D586u) goto loc_006935E9;  // 0069351F jnz 0x006935E9
                if (c.eax != 0) {  // 00693527 jz 0x00693537
                    c.edx = R32(0x8CAC04u);  // 00693529 mov edx, [0x008CAC04]
                    W32(c.eax, c.edx);  // 0069352F mov [eax], edx
                    c.eax = R32(0x8CAC04u);  // 00693531 mov eax, [0x008CAC04]
                    return Ret(c);  // 00693536 ret
                }
                W32(0x8CAC04u, c.edx);  // 00693537 mov [0x008CAC04], edx
                c.eax = c.edx;  // 0069353D mov eax, edx
                return Ret(c);  // 0069353F ret
            }
            if (c.eax != 0) {  // 00693542 jz 0x00693552
                c.ecx = R32(0x8CABECu);  // 00693544 mov ecx, [0x008CABEC]
                W32(c.eax, c.ecx);  // 0069354A mov [eax], ecx
                c.eax = R32(0x8CABECu);  // 0069354C mov eax, [0x008CABEC]
                return Ret(c);  // 00693551 ret
            }
            W32(0x8CABECu, c.edx);  // 00693552 mov [0x008CABEC], edx
            c.eax = c.edx;  // 00693558 mov eax, edx
            return Ret(c);  // 0069355A ret
        }
        if (c.eax != 0) {  // 0069355D jz 0x0069356D
            c.edx = R32(0x8CABBCu);  // 0069355F mov edx, [0x008CABBC]
            W32(c.eax, c.edx);  // 00693565 mov [eax], edx
            c.eax = R32(0x8CABBCu);  // 00693567 mov eax, [0x008CABBC]
            return Ret(c);  // 0069356C ret
        }
        W32(0x8CABBCu, c.edx);  // 0069356D mov [0x008CABBC], edx
        c.eax = c.edx;  // 00693573 mov eax, edx
        return Ret(c);  // 00693575 ret
    }
    if (c.ecx <= 0xF2951618u) {  // 0069357C jnbe 0x006935E1
        if (c.ecx != 0xF2951618u) {  // 0069357E jz 0x006935C6
            if (c.ecx != 0xB258C6F9u) {  // 00693586 jz 0x006935AB
                if (c.ecx != 0xB57F62F1u) goto loc_006935E9;  // 0069358E jnz 0x006935E9
                if (c.eax != 0) {  // 00693592 jz 0x006935A2
                    c.ecx = R32(0x8CABD4u);  // 00693594 mov ecx, [0x008CABD4]
                    W32(c.eax, c.ecx);  // 0069359A mov [eax], ecx
                    c.eax = R32(0x8CABD4u);  // 0069359C mov eax, [0x008CABD4]
                    return Ret(c);  // 006935A1 ret
                }
                W32(0x8CABD4u, c.edx);  // 006935A2 mov [0x008CABD4], edx
                c.eax = c.edx;  // 006935A8 mov eax, edx
                return Ret(c);  // 006935AA ret
            }
            if (c.eax != 0) {  // 006935AD jz 0x006935BD
                c.edx = R32(0x8CABC8u);  // 006935AF mov edx, [0x008CABC8]
                W32(c.eax, c.edx);  // 006935B5 mov [eax], edx
                c.eax = R32(0x8CABC8u);  // 006935B7 mov eax, [0x008CABC8]
                return Ret(c);  // 006935BC ret
            }
            W32(0x8CABC8u, c.edx);  // 006935BD mov [0x008CABC8], edx
            c.eax = c.edx;  // 006935C3 mov eax, edx
            return Ret(c);  // 006935C5 ret
        }
        if (c.eax != 0) {  // 006935C8 jz 0x006935D8
            c.ecx = R32(0x8CABB0u);  // 006935CA mov ecx, [0x008CABB0]
            W32(c.eax, c.ecx);  // 006935D0 mov [eax], ecx
            c.eax = R32(0x8CABB0u);  // 006935D2 mov eax, [0x008CABB0]
            return Ret(c);  // 006935D7 ret
        }
        W32(0x8CABB0u, c.edx);  // 006935D8 mov [0x008CABB0], edx
        c.eax = c.edx;  // 006935DE mov eax, edx
        return Ret(c);  // 006935E0 ret
    }
    if (c.ecx == 0xF295161Bu) goto loc_006935EC;  // 006935E7 jz 0x006935EC
loc_006935E9:
    c.eax = 0u;  // 006935E9 xor eax, eax
    return Ret(c);  // 006935EB ret
loc_006935EC:
    if (c.eax != 0) {  // 006935EE jz 0x006935FE
        c.edx = R32(0x8CABA4u);  // 006935F0 mov edx, [0x008CABA4]
        W32(c.eax, c.edx);  // 006935F6 mov [eax], edx
        c.eax = R32(0x8CABA4u);  // 006935F8 mov eax, [0x008CABA4]
        return Ret(c);  // 006935FD ret
    }
    W32(0x8CABA4u, c.edx);  // 006935FE mov [0x008CABA4], edx
    c.eax = c.edx;  // 00693604 mov eax, edx
    return Ret(c);  // 00693606 ret
}

// LevelScript_omaheach_AnimHandles_oran_halftrack_gunner_693610 (00693610): (key in ecx, out* in eax, value in edx) the oran_halftrack_gunner anim handle table of tunisia (the same code as LevelScript_tunisia_AnimHandles_oran_halftrack_gunner, 0x004B94D0, of TUNISIA)
void LevelScript_omaheach_AnimHandles_oran_halftrack_gunner_693610(X86Context& c) {
    if (c.ecx != 0xC9FC31CFu) {  // 00693616 jz 0x00693661
        if (c.ecx != 0xD08D0225u) {  // 0069361E jz 0x00693646
            if (c.ecx != 0xD08D0226u) {  // 00693626 jz 0x0069362B
                c.eax = 0u;  // 00693628 xor eax, eax
                return Ret(c);  // 0069362A ret
            }
            if (c.eax != 0) {  // 0069362D jz 0x0069363D
                c.ecx = R32(0x8CAC1Cu);  // 0069362F mov ecx, [0x008CAC1C]
                W32(c.eax, c.ecx);  // 00693635 mov [eax], ecx
                c.eax = R32(0x8CAC1Cu);  // 00693637 mov eax, [0x008CAC1C]
                return Ret(c);  // 0069363C ret
            }
            W32(0x8CAC1Cu, c.edx);  // 0069363D mov [0x008CAC1C], edx
            c.eax = c.edx;  // 00693643 mov eax, edx
            return Ret(c);  // 00693645 ret
        }
        if (c.eax != 0) {  // 00693648 jz 0x00693658
            c.edx = R32(0x8CAC28u);  // 0069364A mov edx, [0x008CAC28]
            W32(c.eax, c.edx);  // 00693650 mov [eax], edx
            c.eax = R32(0x8CAC28u);  // 00693652 mov eax, [0x008CAC28]
            return Ret(c);  // 00693657 ret
        }
        W32(0x8CAC28u, c.edx);  // 00693658 mov [0x008CAC28], edx
        c.eax = c.edx;  // 0069365E mov eax, edx
        return Ret(c);  // 00693660 ret
    }
    if (c.eax != 0) {  // 00693663 jz 0x00693673
        c.ecx = R32(0x8CAC34u);  // 00693665 mov ecx, [0x008CAC34]
        W32(c.eax, c.ecx);  // 0069366B mov [eax], ecx
        c.eax = R32(0x8CAC34u);  // 0069366D mov eax, [0x008CAC34]
        return Ret(c);  // 00693672 ret
    }
    W32(0x8CAC34u, c.edx);  // 00693673 mov [0x008CAC34], edx
    c.eax = c.edx;  // 00693679 mov eax, edx
    return Ret(c);  // 0069367B ret
}

// LevelScript_kasserine_pass_AnimHandles_omaheach_truck_loaders (00693680): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders, 0x004EC150, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_omaheach_truck_loaders(X86Context& c) {
    if (c.ecx != 0x38B194u) {  // 00693686 jz 0x006936AE
        if (c.ecx != 0xA44944C9u) {  // 0069368E jz 0x00693693
            c.eax = 0u;  // 00693690 xor eax, eax
            return Ret(c);  // 00693692 ret
        }
        if (c.eax != 0) {  // 00693695 jz 0x006936A5
            c.ecx = R32(0x8CAC4Cu);  // 00693697 mov ecx, [0x008CAC4C]
            W32(c.eax, c.ecx);  // 0069369D mov [eax], ecx
            c.eax = R32(0x8CAC4Cu);  // 0069369F mov eax, [0x008CAC4C]
            return Ret(c);  // 006936A4 ret
        }
        W32(0x8CAC4Cu, c.edx);  // 006936A5 mov [0x008CAC4C], edx
        c.eax = c.edx;  // 006936AB mov eax, edx
        return Ret(c);  // 006936AD ret
    }
    if (c.eax != 0) {  // 006936B0 jz 0x006936C0
        c.edx = R32(0x8CAC40u);  // 006936B2 mov edx, [0x008CAC40]
        W32(c.eax, c.edx);  // 006936B8 mov [eax], edx
        c.eax = R32(0x8CAC40u);  // 006936BA mov eax, [0x008CAC40]
        return Ret(c);  // 006936BF ret
    }
    W32(0x8CAC40u, c.edx);  // 006936C0 mov [0x008CAC40], edx
    c.eax = c.edx;  // 006936C6 mov eax, edx
    return Ret(c);  // 006936C8 ret
}

// LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_OMAHEACH_6939E0 (006939E0): (key in ecx, out* in eax, value in edx) the howitzer_m2a1 anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1, 0x004ED000, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_OMAHEACH_6939E0(X86Context& c) {
    if (c.ecx != 0xC0BE6F93u) {  // 006939E6 jz 0x006939EB
        c.eax = 0u;  // 006939E8 xor eax, eax
        return Ret(c);  // 006939EA ret
    }
    if (c.eax != 0) {  // 006939ED jz 0x006939FD
        c.ecx = R32(0x8CAD48u);  // 006939EF mov ecx, [0x008CAD48]
        W32(c.eax, c.ecx);  // 006939F5 mov [eax], ecx
        c.eax = R32(0x8CAD48u);  // 006939F7 mov eax, [0x008CAD48]
        return Ret(c);  // 006939FC ret
    }
    W32(0x8CAD48u, c.edx);  // 006939FD mov [0x008CAD48], edx
    c.eax = c.edx;  // 00693A03 mov eax, edx
    return Ret(c);  // 00693A05 ret
}

// LevelScript_kasserine_pass_AnimHandles_omaheach_truck_loaders_693A10 (00693A10): (key in ecx, out* in eax, value in edx) the kasspass_truck_loaders anim handle table (the same code as LevelScript_kasserine_pass_AnimHandles_kasspass_truck_loaders, 0x004EC150, of KASSPASS)
void LevelScript_kasserine_pass_AnimHandles_omaheach_truck_loaders_693A10(X86Context& c) {
    if (c.ecx != 0x38B194u) {  // 00693A16 jz 0x00693A3E
        if (c.ecx != 0xD5EEB6C2u) {  // 00693A1E jz 0x00693A23
            c.eax = 0u;  // 00693A20 xor eax, eax
            return Ret(c);  // 00693A22 ret
        }
        if (c.eax != 0) {  // 00693A25 jz 0x00693A35
            c.ecx = R32(0x8CAD60u);  // 00693A27 mov ecx, [0x008CAD60]
            W32(c.eax, c.ecx);  // 00693A2D mov [eax], ecx
            c.eax = R32(0x8CAD60u);  // 00693A2F mov eax, [0x008CAD60]
            return Ret(c);  // 00693A34 ret
        }
        W32(0x8CAD60u, c.edx);  // 00693A35 mov [0x008CAD60], edx
        c.eax = c.edx;  // 00693A3B mov eax, edx
        return Ret(c);  // 00693A3D ret
    }
    if (c.eax != 0) {  // 00693A40 jz 0x00693A50
        c.edx = R32(0x8CAD54u);  // 00693A42 mov edx, [0x008CAD54]
        W32(c.eax, c.edx);  // 00693A48 mov [eax], edx
        c.eax = R32(0x8CAD54u);  // 00693A4A mov eax, [0x008CAD54]
        return Ret(c);  // 00693A4F ret
    }
    W32(0x8CAD54u, c.edx);  // 00693A50 mov [0x008CAD54], edx
    c.eax = c.edx;  // 00693A56 mov eax, edx
    return Ret(c);  // 00693A58 ret
}

// BroLvl_omaheach_AnimCallByNames (00693E80): (a, b) both names hashed (Scr_HashName) and passed with 0 to BroLvl_prologue_AnimCallByType; the result made a mask (-1 when it is not 0) and anded with the first hash (the same code as BroLvl_prologue_AnimCallByNames, 0x0041BA00, of PROLOGUE)
void BroLvl_omaheach_AnimCallByNames(X86Context& c) {
    c.esp = c.esp - 0x8u;  // 00693E80 sub esp, 0x08
    c.eax = R32(c.esp + 0xCu);  // 00693E83 mov eax, [esp+0x0C]
    Push(c, c.esi);  // 00693E87 push esi
    Push(c, c.eax);  // 00693E88 push eax
    c.ecx = c.esp + 0xCu;  // 00693E89 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00693E8D push ecx
    W32(c.esp + 0xCu, 0x0u);  // 00693E8E mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D890, 0x00693E9B);  // 00693E96 call 0x0011D890
    c.edx = R32(c.esp + 0x1Cu);  // 00693E9B mov edx, [esp+0x1C]
    c.esi = R32(c.eax);  // 00693E9F mov esi, [eax]
    Push(c, c.edx);  // 00693EA1 push edx
    c.eax = c.esp + 0x14u;  // 00693EA2 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00693EA6 push eax
    CallAt(c, 0x0011D890, 0x00693EAC);  // 00693EA7 call 0x0011D890
    c.eax = R32(c.eax);  // 00693EAC mov eax, [eax]
    Push(c, 0x0u);  // 00693EAE push 0x00
    c.ecx = c.esp + 0x18u;  // 00693EB0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00693EB4 push ecx
    Push(c, c.eax);  // 00693EB5 push eax
    Push(c, c.esi);  // 00693EB6 push esi
    CallAt(c, 0x00693A70, 0x00693EBC);  // 00693EB7 call 0x00693A70
    c.ecx = R32(c.esp + 0x24u);  // 00693EBC mov ecx, [esp+0x24]
    c.esp = c.esp + 0x20u;  // 00693EC0 add esp, 0x20
    c.eax = 0u - c.eax;  // 00693EC3 neg eax
    c.eax = c.eax != 0 ? 0xFFFFFFFFu : 0u;  // 00693EC5 sbb eax, eax (the carry of the neg: the value was not 0)
    c.eax = c.eax & c.ecx;  // 00693EC7 and eax, ecx
    c.esi = Pop(c);  // 00693EC9 pop esi
    c.esp = c.esp + 0x8u;  // 00693ECA add esp, 0x08
    return Ret(c);  // 00693ECD ret
}

// BroLvl_omaheach_GiveDefaultWeapons (00693EE0): calls the script interface's GScr_PlayerGiveWeapon ("m1garand"), the script interface's GScr_PlayerGiveWeapon ("thompson"), the script interface's GScr_PlayerGiveWeapon ("fraggrenade"), the script interface's GScr_PlayerSwitchToWeapon ("m1garand"); in an SEH frame, its script strings released (the same code as BroLvl_pianlupo_GiveDefaultWeapons, 0x00608A60, of PIANLUPO) (the same code as BroLvl_omaheach_GiveDefaultWeapons, 0x00693EE0, of OMAHEACH) (the same code as BroLvl_omaheach_GiveDefaultWeapons, 0x00693EE0, of OMAHEACH)
void BroLvl_omaheach_GiveDefaultWeapons(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00693EE0 push 0xFFFFFFFF
    Push(c, 0x35B7C6u);  // 00693EE2 push 0x35B7C6
    c.eax = R32(c.fs_base);  // 00693EE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00693EED push eax
    W32(c.fs_base, c.esp);  // 00693EEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00693EF5 sub esp, 0x08
    Push(c, c.esi);  // 00693EF8 push esi
    Push(c, 0x7F88C0u);  // 00693EF9 push 0x7F88C0
    c.ecx = c.esp + 0x8u;  // 00693EFE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00693F07);  // 00693F02 call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 00693F07 mov ecx, [0x00921FA8]
    c.eax = c.esp + 0x4u;  // 00693F0D lea eax, [esp+0x04]
    Push(c, c.eax);  // 00693F11 push eax
    Push(c, c.ecx);  // 00693F12 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 00693F13 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9227C4u), 0x00693F21);  // 00693F1B call [0x009227C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00693F21 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 00693F24 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00693F27 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00693F2B mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00693F34);  // 00693F2F call 0x0011D640
    Push(c, 0x7F88CCu);  // 00693F34 push 0x7F88CC
    c.ecx = c.esp + 0x8u;  // 00693F39 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00693F42);  // 00693F3D call 0x0011EB50
    c.eax = R32(0x921FA8u);  // 00693F42 mov eax, [0x00921FA8]
    c.edx = c.esp + 0x4u;  // 00693F47 lea edx, [esp+0x04]
    Push(c, c.edx);  // 00693F4B push edx
    Push(c, c.eax);  // 00693F4C push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 00693F4D mov dword ptr [esp+0x1C], 0x01
    CallAt(c, R32(0x9227C4u), 0x00693F5B);  // 00693F55 call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00693F5B add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00693F5E lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00693F62 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00693F6B);  // 00693F66 call 0x0011D640
    Push(c, 0x839978u);  // 00693F6B push 0x839978
    c.ecx = c.esp + 0x8u;  // 00693F70 lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00693F79);  // 00693F74 call 0x0011EB50
    c.edx = R32(0x921FA8u);  // 00693F79 mov edx, [0x00921FA8]
    c.ecx = c.esp + 0x4u;  // 00693F7F lea ecx, [esp+0x04]
    Push(c, c.ecx);  // 00693F83 push ecx
    Push(c, c.edx);  // 00693F84 push edx
    W32(c.esp + 0x1Cu, 0x2u);  // 00693F85 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, R32(0x9227C4u), 0x00693F93);  // 00693F8D call [0x009227C4]
    c.esp = c.esp + 0x8u;  // 00693F93 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00693F96 lea ecx, [esp+0x04]
    W32(c.esp + 0x14u, c.esi);  // 00693F9A mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00693FA3);  // 00693F9E call 0x0011D640
    Push(c, 0x7F88C0u);  // 00693FA3 push 0x7F88C0
    c.ecx = c.esp + 0xCu;  // 00693FA8 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00693FB1);  // 00693FAC call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 00693FB1 mov ecx, [0x00921FA8]
    c.eax = c.esp + 0x8u;  // 00693FB7 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00693FBB push eax
    Push(c, c.ecx);  // 00693FBC push ecx
    W32(c.esp + 0x1Cu, 0x3u);  // 00693FBD mov dword ptr [esp+0x1C], 0x03
    CallAt(c, R32(0x9227E0u), 0x00693FCB);  // 00693FC5 call [0x009227E0]
    c.esp = c.esp + 0x8u;  // 00693FCB add esp, 0x08
    c.ecx = c.esp + 0x8u;  // 00693FCE lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, c.esi);  // 00693FD2 mov [esp+0x14], esi
    CallAt(c, 0x0011D640, 0x00693FDB);  // 00693FD6 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00693FDB mov ecx, [esp+0x0C]
    c.esi = Pop(c);  // 00693FDF pop esi
    W32(c.fs_base, c.ecx);  // 00693FE0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00693FE7 add esp, 0x14
    return Ret(c);  // 00693FEA ret
}

// BroLvl_omaheach_MusicPlayInt1 (006942A0): calls the script interface's GScr_MusicPlay; sets the level object's byte +0x890; in an SEH frame, its script strings released (the same code as BroLvl_omaheach_MusicPlayInt1, 0x00694220, of OMAHEACH) (the same code as BroLvl_omaheach_MusicPlayInt1, 0x006942A0, of OMAHEACH) (the same code as BroLvl_omaheach_MusicPlayInt1, 0x006942A0, of OMAHEACH)
void BroLvl_omaheach_MusicPlayInt1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006942A0 push 0xFFFFFFFF
    Push(c, 0x35B82Eu);  // 006942A2 push 0x35B82E
    c.eax = R32(c.fs_base);  // 006942A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006942AD push eax
    W32(c.fs_base, c.esp);  // 006942AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006942B5 push ecx
    c.eax = R32(0x921F94u);  // 006942B6 mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x890u)));  // 006942BB mov cl, byte ptr [eax+0x890]
    if ((c.ecx & 0xFF) == 0) {  // 006942C3 jnz 0x00694305
        Push(c, 0x815C6Cu);  // 006942C5 push 0x815C6C
        c.ecx = c.esp + 0x4u;  // 006942CA lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x006942D3);  // 006942CE call 0x0011EB50
        c.ecx = c.esp;  // 006942D3 lea ecx, [esp]
        Push(c, c.ecx);  // 006942D6 push ecx
        W32(c.esp + 0x10u, 0x0u);  // 006942D7 mov dword ptr [esp+0x10], 0x00
        CallAt(c, R32(0x922308u), 0x006942E5);  // 006942DF call [0x00922308]
        c.esp = c.esp + 0x4u;  // 006942E5 add esp, 0x04
        c.ecx = c.esp;  // 006942E8 lea ecx, [esp]
        W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006942EB mov dword ptr [esp+0x0C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x006942F8);  // 006942F3 call 0x0011D640
        c.edx = R32(0x921F94u);  // 006942F8 mov edx, [0x00921F94]
        W8(c.edx + 0x890u, uint8_t(0x1u));  // 006942FE mov byte ptr [edx+0x890], 0x01
    }
    c.ecx = R32(c.esp + 0x4u);  // 00694305 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00694309 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00694310 add esp, 0x10
    return Ret(c);  // 00694313 ret
}

// LevelScript_omaheach_ModuleEntry (006D04E0): the level module's entry: the engine's interface table (the second argument) called to register it, the script interface slots (0x922140) and the object callbacks set (Scr_SetObjectCallbacks), the level's functions stored in the table and the anim names (anim_main_*) registered (the same code as LevelScript_prologue_ModuleEntry, 0x004588D0, of PROLOGUE)
void LevelScript_omaheach_ModuleEntry(X86Context& c) {
    Push(c, c.esi);  // 006D04E0 push esi
    c.esi = R32(c.esp + 0xCu);  // 006D04E1 mov esi, [esp+0x0C]
    CallAt(c, R32(c.esi + 0x90u), 0x006D04EB);  // 006D04E5 call [esi+0x90]
    c.eax = R32(c.esp + 0x8u);  // 006D04EB mov eax, [esp+0x08]
    Push(c, 0x9Cu);  // 006D04EF push 0x9C
    W32(c.eax, 0x922140u);  // 006D04F4 mov dword ptr [eax], 0x922140
    Push(c, 0xD1Cu);  // 006D04FA push 0xD1C
    W8(0x922164u, uint8_t(0x0u));  // 006D04FF mov byte ptr [0x00922164], 0x00
    CallAt(c, R32(c.esi), 0x006D0508);  // 006D0506 call [esi]
    Push(c, c.esi);  // 006D0508 push esi
    W32(0x922E70u, 0x6BE6E0u);  // 006D0509 mov dword ptr [0x00922E70], 0x6BE6E0
    CallAt(c, 0x0011F180, 0x006D0518);  // 006D0513 call 0x0011F180
    Push(c, c.esi);  // 006D0518 push esi
    CallAt(c, 0x006CBAE0, 0x006D051E);  // 006D0519 call 0x006CBAE0
    Push(c, 0x1DCCA0u);  // 006D051E push 0x1DCCA0
    Push(c, 0x83A884u);  // 006D0523 push 0x83A884
    W32(c.esi + 0x74u, 0x693A60u);  // 006D0528 mov dword ptr [esi+0x74], 0x693A60
    W32(c.esi + 0x58u, 0x693E30u);  // 006D052F mov dword ptr [esi+0x58], 0x693E30
    W32(c.esi + 0x5Cu, 0x693BE0u);  // 006D0536 mov dword ptr [esi+0x5C], 0x693BE0
    W32(c.esi + 0x60u, 0x693D50u);  // 006D053D mov dword ptr [esi+0x60], 0x693D50
    W32(c.esi + 0x54u, 0x693BF0u);  // 006D0544 mov dword ptr [esi+0x54], 0x693BF0
    W32(c.esi + 0x68u, 0x693E60u);  // 006D054B mov dword ptr [esi+0x68], 0x693E60
    W32(c.esi + 0x64u, 0x693E70u);  // 006D0552 mov dword ptr [esi+0x64], 0x693E70
    W32(c.esi + 0x6Cu, 0x693E80u);  // 006D0559 mov dword ptr [esi+0x6C], 0x693E80
    W32(c.esi + 0x70u, 0x693BD0u);  // 006D0560 mov dword ptr [esi+0x70], 0x693BD0
    W32(c.esi + 0x88u, 0x693ED0u);  // 006D0567 mov dword ptr [esi+0x88], 0x693ED0
    W32(c.esi + 0x8Cu, 0x6CC5A0u);  // 006D0571 mov dword ptr [esi+0x8C], 0x6CC5A0
    W32(c.esi + 0x84u, 0x1ACC10u);  // 006D057B mov dword ptr [esi+0x84], 0x1ACC10
    W32(c.esi + 0x80u, 0x6C3960u);  // 006D0585 mov dword ptr [esi+0x80], 0x6C3960
    CallAt(c, R32(c.esi + 0x94u), 0x006D0595);  // 006D058F call [esi+0x94]
    Push(c, 0x1DD850u);  // 006D0595 push 0x1DD850
    Push(c, 0x83A870u);  // 006D059A push 0x83A870
    CallAt(c, R32(c.esi + 0x94u), 0x006D05A5);  // 006D059F call [esi+0x94]
    Push(c, 0x1DCCD0u);  // 006D05A5 push 0x1DCCD0
    Push(c, 0x83A850u);  // 006D05AA push 0x83A850
    CallAt(c, R32(c.esi + 0x94u), 0x006D05B5);  // 006D05AF call [esi+0x94]
    Push(c, 0x1DE940u);  // 006D05B5 push 0x1DE940
    Push(c, 0x83A834u);  // 006D05BA push 0x83A834
    CallAt(c, R32(c.esi + 0x94u), 0x006D05C5);  // 006D05BF call [esi+0x94]
    Push(c, 0x1D96D0u);  // 006D05C5 push 0x1D96D0
    Push(c, 0x83A818u);  // 006D05CA push 0x83A818
    CallAt(c, R32(c.esi + 0x94u), 0x006D05D5);  // 006D05CF call [esi+0x94]
    Push(c, 0x1DCCF0u);  // 006D05D5 push 0x1DCCF0
    Push(c, 0x83A800u);  // 006D05DA push 0x83A800
    CallAt(c, R32(c.esi + 0x94u), 0x006D05E5);  // 006D05DF call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006D05E5 add esp, 0x40
    Push(c, 0x1DD870u);  // 006D05E8 push 0x1DD870
    Push(c, 0x83A7E8u);  // 006D05ED push 0x83A7E8
    CallAt(c, R32(c.esi + 0x94u), 0x006D05F8);  // 006D05F2 call [esi+0x94]
    Push(c, 0x1DE960u);  // 006D05F8 push 0x1DE960
    Push(c, 0x83A7D0u);  // 006D05FD push 0x83A7D0
    CallAt(c, R32(c.esi + 0x94u), 0x006D0608);  // 006D0602 call [esi+0x94]
    Push(c, 0x1DD890u);  // 006D0608 push 0x1DD890
    Push(c, 0x83A7B8u);  // 006D060D push 0x83A7B8
    CallAt(c, R32(c.esi + 0x94u), 0x006D0618);  // 006D0612 call [esi+0x94]
    Push(c, 0x1DD8B0u);  // 006D0618 push 0x1DD8B0
    Push(c, 0x83A7A0u);  // 006D061D push 0x83A7A0
    CallAt(c, R32(c.esi + 0x94u), 0x006D0628);  // 006D0622 call [esi+0x94]
    Push(c, 0x1D96F0u);  // 006D0628 push 0x1D96F0
    Push(c, 0x83A784u);  // 006D062D push 0x83A784
    CallAt(c, R32(c.esi + 0x94u), 0x006D0638);  // 006D0632 call [esi+0x94]
    Push(c, 0x1D9710u);  // 006D0638 push 0x1D9710
    Push(c, 0x83A768u);  // 006D063D push 0x83A768
    CallAt(c, R32(c.esi + 0x94u), 0x006D0648);  // 006D0642 call [esi+0x94]
    Push(c, 0x1D9730u);  // 006D0648 push 0x1D9730
    Push(c, 0x83A758u);  // 006D064D push 0x83A758
    CallAt(c, R32(c.esi + 0x94u), 0x006D0658);  // 006D0652 call [esi+0x94]
    Push(c, 0x1C79E0u);  // 006D0658 push 0x1C79E0
    Push(c, 0x83A738u);  // 006D065D push 0x83A738
    CallAt(c, R32(c.esi + 0x94u), 0x006D0668);  // 006D0662 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006D0668 add esp, 0x40
    Push(c, 0x1CDB10u);  // 006D066B push 0x1CDB10
    Push(c, 0x83A728u);  // 006D0670 push 0x83A728
    CallAt(c, R32(c.esi + 0x94u), 0x006D067B);  // 006D0675 call [esi+0x94]
    Push(c, 0x1E3DA0u);  // 006D067B push 0x1E3DA0
    Push(c, 0x83A714u);  // 006D0680 push 0x83A714
    CallAt(c, R32(c.esi + 0x94u), 0x006D068B);  // 006D0685 call [esi+0x94]
    Push(c, 0x1E3C60u);  // 006D068B push 0x1E3C60
    Push(c, 0x83A704u);  // 006D0690 push 0x83A704
    CallAt(c, R32(c.esi + 0x94u), 0x006D069B);  // 006D0695 call [esi+0x94]
    Push(c, 0x1DCD10u);  // 006D069B push 0x1DCD10
    Push(c, 0x83A6F4u);  // 006D06A0 push 0x83A6F4
    CallAt(c, R32(c.esi + 0x94u), 0x006D06AB);  // 006D06A5 call [esi+0x94]
    Push(c, 0x1CDB30u);  // 006D06AB push 0x1CDB30
    Push(c, 0x83A6E0u);  // 006D06B0 push 0x83A6E0
    CallAt(c, R32(c.esi + 0x94u), 0x006D06BB);  // 006D06B5 call [esi+0x94]
    Push(c, 0x1C25F0u);  // 006D06BB push 0x1C25F0
    Push(c, 0x83A6C8u);  // 006D06C0 push 0x83A6C8
    CallAt(c, R32(c.esi + 0x94u), 0x006D06CB);  // 006D06C5 call [esi+0x94]
    Push(c, 0x1ACAC0u);  // 006D06CB push 0x1ACAC0
    Push(c, 0x83A6ACu);  // 006D06D0 push 0x83A6AC
    CallAt(c, R32(c.esi + 0x94u), 0x006D06DB);  // 006D06D5 call [esi+0x94]
    Push(c, 0x1C7A00u);  // 006D06DB push 0x1C7A00
    Push(c, 0x83A69Cu);  // 006D06E0 push 0x83A69C
    CallAt(c, R32(c.esi + 0x94u), 0x006D06EB);  // 006D06E5 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006D06EB add esp, 0x40
    Push(c, 0x1C7A40u);  // 006D06EE push 0x1C7A40
    Push(c, 0x7F8C78u);  // 006D06F3 push 0x7F8C78
    CallAt(c, R32(c.esi + 0x94u), 0x006D06FE);  // 006D06F8 call [esi+0x94]
    Push(c, 0x1C7A70u);  // 006D06FE push 0x1C7A70
    Push(c, 0x7F8C6Cu);  // 006D0703 push 0x7F8C6C
    CallAt(c, R32(c.esi + 0x94u), 0x006D070E);  // 006D0708 call [esi+0x94]
    Push(c, 0x1C2610u);  // 006D070E push 0x1C2610
    Push(c, 0x7F8C5Cu);  // 006D0713 push 0x7F8C5C
    CallAt(c, R32(c.esi + 0x94u), 0x006D071E);  // 006D0718 call [esi+0x94]
    Push(c, 0x1C2640u);  // 006D071E push 0x1C2640
    Push(c, 0x7F8C4Cu);  // 006D0723 push 0x7F8C4C
    CallAt(c, R32(c.esi + 0x94u), 0x006D072E);  // 006D0728 call [esi+0x94]
    Push(c, 0x1C7AA0u);  // 006D072E push 0x1C7AA0
    Push(c, 0x7F8C3Cu);  // 006D0733 push 0x7F8C3C
    CallAt(c, R32(c.esi + 0x94u), 0x006D073E);  // 006D0738 call [esi+0x94]
    Push(c, 0x1836A0u);  // 006D073E push 0x1836A0
    Push(c, 0x83A5F0u);  // 006D0743 push 0x83A5F0
    CallAt(c, R32(c.esi + 0x94u), 0x006D074E);  // 006D0748 call [esi+0x94]
    Push(c, 0x1836C0u);  // 006D074E push 0x1836C0
    Push(c, 0x83A5C0u);  // 006D0753 push 0x83A5C0
    CallAt(c, R32(c.esi + 0x94u), 0x006D075E);  // 006D0758 call [esi+0x94]
    Push(c, 0x1836E0u);  // 006D075E push 0x1836E0
    Push(c, 0x83A4FCu);  // 006D0763 push 0x83A4FC
    CallAt(c, R32(c.esi + 0x94u), 0x006D076E);  // 006D0768 call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006D076E add esp, 0x40
    Push(c, 0x1B8D80u);  // 006D0771 push 0x1B8D80
    Push(c, 0x7F8C30u);  // 006D0776 push 0x7F8C30
    CallAt(c, R32(c.esi + 0x94u), 0x006D0781);  // 006D077B call [esi+0x94]
    Push(c, 0x1B8D60u);  // 006D0781 push 0x1B8D60
    Push(c, 0x7F8C24u);  // 006D0786 push 0x7F8C24
    CallAt(c, R32(c.esi + 0x94u), 0x006D0791);  // 006D078B call [esi+0x94]
    Push(c, 0x1B8C80u);  // 006D0791 push 0x1B8C80
    Push(c, 0x7F8C18u);  // 006D0796 push 0x7F8C18
    CallAt(c, R32(c.esi + 0x94u), 0x006D07A1);  // 006D079B call [esi+0x94]
    Push(c, 0x1B8CA0u);  // 006D07A1 push 0x1B8CA0
    Push(c, 0x7F8C08u);  // 006D07A6 push 0x7F8C08
    CallAt(c, R32(c.esi + 0x94u), 0x006D07B1);  // 006D07AB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 006D07B1 push 0x1B8D00
    Push(c, 0x7F8BFCu);  // 006D07B6 push 0x7F8BFC
    CallAt(c, R32(c.esi + 0x94u), 0x006D07C1);  // 006D07BB call [esi+0x94]
    Push(c, 0x1B8D00u);  // 006D07C1 push 0x1B8D00
    Push(c, 0x7F8BECu);  // 006D07C6 push 0x7F8BEC
    CallAt(c, R32(c.esi + 0x94u), 0x006D07D1);  // 006D07CB call [esi+0x94]
    Push(c, 0x1B8D20u);  // 006D07D1 push 0x1B8D20
    Push(c, 0x7F8BDCu);  // 006D07D6 push 0x7F8BDC
    CallAt(c, R32(c.esi + 0x94u), 0x006D07E1);  // 006D07DB call [esi+0x94]
    Push(c, 0x1B8D40u);  // 006D07E1 push 0x1B8D40
    Push(c, 0x7F8BC8u);  // 006D07E6 push 0x7F8BC8
    CallAt(c, R32(c.esi + 0x94u), 0x006D07F1);  // 006D07EB call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006D07F1 add esp, 0x40
    Push(c, 0x1B8E00u);  // 006D07F4 push 0x1B8E00
    Push(c, 0x7F8BBCu);  // 006D07F9 push 0x7F8BBC
    CallAt(c, R32(c.esi + 0x94u), 0x006D0804);  // 006D07FE call [esi+0x94]
    Push(c, 0x1B8C60u);  // 006D0804 push 0x1B8C60
    Push(c, 0x7F8BACu);  // 006D0809 push 0x7F8BAC
    CallAt(c, R32(c.esi + 0x94u), 0x006D0814);  // 006D080E call [esi+0x94]
    Push(c, 0x1B8E80u);  // 006D0814 push 0x1B8E80
    Push(c, 0x7F8BA0u);  // 006D0819 push 0x7F8BA0
    CallAt(c, R32(c.esi + 0x94u), 0x006D0824);  // 006D081E call [esi+0x94]
    Push(c, 0x1B8CC0u);  // 006D0824 push 0x1B8CC0
    Push(c, 0x7F8B90u);  // 006D0829 push 0x7F8B90
    CallAt(c, R32(c.esi + 0x94u), 0x006D0834);  // 006D082E call [esi+0x94]
    Push(c, 0x1B8CE0u);  // 006D0834 push 0x1B8CE0
    Push(c, 0x7F8B80u);  // 006D0839 push 0x7F8B80
    CallAt(c, R32(c.esi + 0x94u), 0x006D0844);  // 006D083E call [esi+0x94]
    Push(c, 0x1B8DC0u);  // 006D0844 push 0x1B8DC0
    Push(c, 0x7F8B74u);  // 006D0849 push 0x7F8B74
    CallAt(c, R32(c.esi + 0x94u), 0x006D0854);  // 006D084E call [esi+0x94]
    Push(c, 0x1B8DE0u);  // 006D0854 push 0x1B8DE0
    Push(c, 0x7F8B68u);  // 006D0859 push 0x7F8B68
    CallAt(c, R32(c.esi + 0x94u), 0x006D0864);  // 006D085E call [esi+0x94]
    Push(c, 0x1B8E60u);  // 006D0864 push 0x1B8E60
    Push(c, 0x7F8B5Cu);  // 006D0869 push 0x7F8B5C
    CallAt(c, R32(c.esi + 0x94u), 0x006D0874);  // 006D086E call [esi+0x94]
    c.esp = c.esp + 0x40u;  // 006D0874 add esp, 0x40
    Push(c, 0x1B8E20u);  // 006D0877 push 0x1B8E20
    Push(c, 0x7F8B54u);  // 006D087C push 0x7F8B54
    CallAt(c, R32(c.esi + 0x94u), 0x006D0887);  // 006D0881 call [esi+0x94]
    Push(c, 0x1B8DA0u);  // 006D0887 push 0x1B8DA0
    Push(c, 0x7F8B44u);  // 006D088C push 0x7F8B44
    CallAt(c, R32(c.esi + 0x94u), 0x006D0897);  // 006D0891 call [esi+0x94]
    Push(c, 0x1B8E40u);  // 006D0897 push 0x1B8E40
    Push(c, 0x7F8B38u);  // 006D089C push 0x7F8B38
    CallAt(c, R32(c.esi + 0x94u), 0x006D08A7);  // 006D08A1 call [esi+0x94]
    Push(c, 0x1B8EA0u);  // 006D08A7 push 0x1B8EA0
    Push(c, 0x7F8B2Cu);  // 006D08AC push 0x7F8B2C
    CallAt(c, R32(c.esi + 0x94u), 0x006D08B7);  // 006D08B1 call [esi+0x94]
    c.esp = c.esp + 0x20u;  // 006D08B7 add esp, 0x20
    c.eax = 0x6D03A0u;  // 006D08BA mov eax, 0x6D03A0
    c.esi = Pop(c);  // 006D08BF pop esi
    return Ret(c);  // 006D08C0 ret
}

// AeThreadFunctor4_ent_ent_str_pathnode_Invoke_OMAHEACH (006D0AD0): calls ScriptString_Copy (the same code as AeThreadFunctor4_ent_ent_str_pathnode_Invoke, 0x0052C150, of KASSPASS)
void AeThreadFunctor4_ent_ent_str_pathnode_Invoke_OMAHEACH(X86Context& c) {
    Push(c, c.ecx);  // 006D0AD0 push ecx
    Push(c, c.esi);  // 006D0AD1 push esi
    c.esi = c.ecx;  // 006D0AD2 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 006D0AD4 mov eax, [esi+0x14]
    Push(c, c.eax);  // 006D0AD7 push eax
    Push(c, c.ecx);  // 006D0AD8 push ecx
    c.edx = c.esi + 0x10u;  // 006D0AD9 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 006D0ADC mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006D0ADE mov [esp+0x0C], esp
    Push(c, c.edx);  // 006D0AE2 push edx
    CallAt(c, 0x0011D5E0, 0x006D0AE8);  // 006D0AE3 call 0x0011D5E0
    Push(c, c.ecx);  // 006D0AE8 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 006D0AE9 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 006D0AEC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006D0AEE mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 006D0AF2 mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 006D0AF4 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 006D0AF7 push ecx
    c.eax = c.esp;  // 006D0AF8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006D0AFA mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006D0AFE mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x006D0B03);  // 006D0B00 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 006D0B03 add esp, 0x10
    c.esi = Pop(c);  // 006D0B06 pop esi
    c.ecx = Pop(c);  // 006D0B07 pop ecx
    return Ret(c);  // 006D0B08 ret
}

// ScrCall_SendGameMessageBoldCStr_OMAHEACH (006D1000): calls ScriptString_FromRep, ScriptString_SetText, ScriptString_Release; the script interface's 0x92214C; an SEH frame (the same code as ScrCall_SendGameMessageBoldCStr_KASSPASS, 0x0052CD50, of KASSPASS)
void ScrCall_SendGameMessageBoldCStr_OMAHEACH(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1000 push 0xFFFFFFFF
    Push(c, 0x35F428u);  // 006D1002 push 0x35F428
    c.eax = R32(c.fs_base);  // 006D1007 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D100D push eax
    W32(c.fs_base, c.esp);  // 006D100E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1015 push ecx
    Push(c, 0x0u);  // 006D1016 push 0x00
    c.ecx = c.esp + 0x4u;  // 006D1018 lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x006D1021);  // 006D101C call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 006D1021 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006D1025 push eax
    c.ecx = c.esp + 0x4u;  // 006D1026 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0x0u);  // 006D102A mov dword ptr [esp+0x10], 0x00
    CallAt(c, 0x0011DD20, 0x006D1037);  // 006D1032 call 0x0011DD20
    c.eax = R32(c.esp);  // 006D1037 mov eax, [esp]
    if (c.eax != 0) {  // 006D103C jz 0x006D1043
        c.eax = c.eax + 0x6u;  // 006D103E add eax, 0x06
        goto loc_006D1045;  // 006D1041 jmp 0x006D1045
    }
    c.eax = 0u;  // 006D1043 xor eax, eax
loc_006D1045:
    Push(c, c.eax);  // 006D1045 push eax
    CallAt(c, R32(0x92214Cu), 0x006D104C);  // 006D1046 call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006D104C add esp, 0x04
    c.ecx = c.esp;  // 006D104F lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006D1052 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D105F);  // 006D105A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006D105F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006D1063 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D106A add esp, 0x10
    return Ret(c);  // 006D106D ret
}

// BroLvl_liberator_PrintAndSendMessage_OMAHEACH (006D1100): a text built, printed (0x922158) and sent (0x92214C); calls ScriptString_FromRep, ScriptString_SetText, ScriptString_AppendText, ScriptString_Release; the script interface's 0x922158, 0x92214C; an SEH frame (the same code as BroLvl_liberator_PrintAndSendMessage, 0x005B47B0, of LIBEATOR)
void BroLvl_liberator_PrintAndSendMessage_OMAHEACH(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D1100 push 0xFFFFFFFF
    Push(c, 0x35F40Bu);  // 006D1102 push 0x35F40B
    c.eax = R32(c.fs_base);  // 006D1107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D110D push eax
    W32(c.fs_base, c.esp);  // 006D110E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x104u;  // 006D1115 sub esp, 0x104
    Push(c, 0x0u);  // 006D111B push 0x00
    c.ecx = c.esp + 0x4u;  // 006D111D lea ecx, [esp+0x04]
    CallAt(c, 0x0011D5D0, 0x006D1126);  // 006D1121 call 0x0011D5D0
    c.eax = R32(c.esp + 0x114u);  // 006D1126 mov eax, [esp+0x114]
    Push(c, c.eax);  // 006D112D push eax
    c.ecx = c.esp + 0x4u;  // 006D112E lea ecx, [esp+0x04]
    W32(c.esp + 0x110u, 0x0u);  // 006D1132 mov dword ptr [esp+0x110], 0x00
    CallAt(c, 0x0011DD20, 0x006D1142);  // 006D113D call 0x0011DD20
    c.ecx = R32(c.esp + 0x118u);  // 006D1142 mov ecx, [esp+0x118]
    c.eax = R32(c.ecx);  // 006D1149 mov eax, [ecx]
    Push(c, c.eax);  // 006D114B push eax
    c.edx = c.esp + 0x8u;  // 006D114C lea edx, [esp+0x08]
    Push(c, 0x8325B8u);  // 006D1150 push 0x8325B8
    Push(c, c.edx);  // 006D1155 push edx
    CallAt(c, R32(0x922158u), 0x006D115C);  // 006D1156 call [0x00922158]
    c.esp = c.esp + 0xCu;  // 006D115C add esp, 0x0C
    c.eax = c.esp + 0x4u;  // 006D115F lea eax, [esp+0x04]
    Push(c, c.eax);  // 006D1163 push eax
    c.ecx = c.esp + 0x4u;  // 006D1164 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EBC0, 0x006D116D);  // 006D1168 call 0x0011EBC0
    c.eax = R32(c.esp);  // 006D116D mov eax, [esp]
    if (c.eax != 0) {  // 006D1172 jz 0x006D1179
        c.eax = c.eax + 0x6u;  // 006D1174 add eax, 0x06
        goto loc_006D117B;  // 006D1177 jmp 0x006D117B
    }
    c.eax = 0u;  // 006D1179 xor eax, eax
loc_006D117B:
    Push(c, c.eax);  // 006D117B push eax
    CallAt(c, R32(0x92214Cu), 0x006D1182);  // 006D117C call [0x0092214C]
    c.esp = c.esp + 0x4u;  // 006D1182 add esp, 0x04
    c.ecx = c.esp;  // 006D1185 lea ecx, [esp]
    W32(c.esp + 0x10Cu, 0xFFFFFFFFu);  // 006D1188 mov dword ptr [esp+0x10C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D1198);  // 006D1193 call 0x0011D640
    c.ecx = R32(c.esp + 0x104u);  // 006D1198 mov ecx, [esp+0x104]
    W32(c.fs_base, c.ecx);  // 006D119F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x110u;  // 006D11A6 add esp, 0x110
    return Ret(c);  // 006D11AC ret
}

// AeThreadFunctor6_ent_arrent_f_f_str_hash_OMAHEACH_Dtor (006D17D0): calls ScriptString_Release, Scr_Free; an SEH frame (the same code as AeThreadFunctor6_ent_arrent_f_f_str_hash_GELA_Dtor, 0x00602C90, of GELA)
void AeThreadFunctor6_ent_arrent_f_f_str_hash_OMAHEACH_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D17D0 push 0xFFFFFFFF
    Push(c, 0x35F4A3u);  // 006D17D2 push 0x35F4A3
    c.eax = R32(c.fs_base);  // 006D17D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D17DD push eax
    W32(c.fs_base, c.esp);  // 006D17DE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D17E5 push ecx
    Push(c, c.esi);  // 006D17E6 push esi
    c.esi = c.ecx;  // 006D17E7 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D17E9 mov [esp+0x04], esi
    c.ecx = c.esi + 0x20u;  // 006D17ED lea ecx, [esi+0x20]
    W32(c.esp + 0x10u, 0x1u);  // 006D17F0 mov dword ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x006D17FD);  // 006D17F8 call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 006D17FD mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006D1802 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006D1807 jz 0x006D1812
        Push(c, c.eax);  // 006D1809 push eax
        CallAt(c, 0x002F5E10, 0x006D180F);  // 006D180A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006D180F add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 006D1812 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D1816 mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D181C pop esi
    W32(c.fs_base, c.ecx);  // 006D181D mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D1824 add esp, 0x10
    return Ret(c);  // 006D1827 ret
}

// AeThreadFunctor7_ent_arrent_str_arr_i_i_i_OMAHEACH_Dtor (006D1850): calls Scr_Free (2 times); in an SEH frame, its script strings released (the same code as AeThreadFunctor7_ent_arrent_str_arr_i_i_i_PIANLUPO_Dtor, 0x00660DE0, of PIANLUPO) (the same code as AeThreadFunctor7_ent_arrent_str_arr_i_i_i_OMAHEACH_Dtor, 0x006D1850, of OMAHEACH) (the same code as AeThreadFunctor7_ent_arrent_str_arr_i_i_i_OMAHEACH_Dtor, 0x006D1850, of OMAHEACH)
void AeThreadFunctor7_ent_arrent_str_arr_i_i_i_OMAHEACH_Dtor(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006D1850 push 0xFFFFFFFF
    Push(c, 0x35F4CEu);  // 006D1852 push 0x35F4CE
    c.eax = R32(c.fs_base);  // 006D1857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D185D push eax
    W32(c.fs_base, c.esp);  // 006D185E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006D1865 push ecx
    Push(c, c.esi);  // 006D1866 push esi
    c.esi = c.ecx;  // 006D1867 mov esi, ecx
    W32(c.esp + 0x4u, c.esi);  // 006D1869 mov [esp+0x04], esi
    c.eax = R32(c.esi + 0x1Cu);  // 006D186D mov eax, [esi+0x1C]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x2u);  // 006D1872 mov dword ptr [esp+0x10], 0x02
    if (ua != 0) {  // 006D187A jz 0x006D1885
        Push(c, c.eax);  // 006D187C push eax
        CallAt(c, 0x002F5E10, 0x006D1882);  // 006D187D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006D1882 add esp, 0x04
    }
    c.ecx = c.esi + 0x18u;  // 006D1885 lea ecx, [esi+0x18]
    W8(c.esp + 0x10u, uint8_t(0x1u));  // 006D1888 mov byte ptr [esp+0x10], 0x01
    CallAt(c, 0x0011D640, 0x006D1892);  // 006D188D call 0x0011D640
    c.eax = R32(c.esi + 0xCu);  // 006D1892 mov eax, [esi+0x0C]
    ua = c.eax;
    W8(c.esp + 0x10u, uint8_t(0x0u));  // 006D1897 mov byte ptr [esp+0x10], 0x00
    if (ua != 0) {  // 006D189C jz 0x006D18A7
        Push(c, c.eax);  // 006D189E push eax
        CallAt(c, 0x002F5E10, 0x006D18A4);  // 006D189F call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006D18A4 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x8u);  // 006D18A7 mov ecx, [esp+0x08]
    W32(c.esi, 0x7F48D4u);  // 006D18AB mov dword ptr [esi], 0x7F48D4
    c.esi = Pop(c);  // 006D18B1 pop esi
    W32(c.fs_base, c.ecx);  // 006D18B2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006D18B9 add esp, 0x10
    return Ret(c);  // 006D18BC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006988B0) { decomp::Bro_omaha_depot__StaircaseGuyLowDeath_OMAHEACH(ctx); }
DECOMP_FUNC(00699BF0) { decomp::ScrField_fire_sound_IsDefined_OMAHEACH(ctx); }
DECOMP_FUNC(0069D280) { decomp::BroLvl_omaheach_SetKeyField_BEE60(ctx); }
DECOMP_FUNC(0069DB80) { decomp::BroLvl_omaheach_DeleteGarbage(ctx); }
DECOMP_FUNC(006B4540) { decomp::BroLvl_omaheach_DeleteBunkers(ctx); }
DECOMP_FUNC(006B0490) { decomp::BroLvl_omaheach_FinalDeathOrgTargets(ctx); }
DECOMP_FUNC(00692D20) { decomp::BroLvl_omaheach_SetGoalNodeByTargetname(ctx); }
DECOMP_FUNC(00692EE0) { decomp::BroLvl_omaheach_Vec3SquareComponents(ctx); }
DECOMP_FUNC(00693270) { decomp::LevelScript_omaheach_AnimHandles_oran_halftrack_gunner(ctx); }
DECOMP_FUNC(006932E0) { decomp::LevelScript_omaheach_AnimHandles_oran_halftrack_gunner_6932E0(ctx); }
DECOMP_FUNC(00693350) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_OMAHEACH(ctx); }
DECOMP_FUNC(00693380) { decomp::LevelScript_kasserine_pass_AnimHandles_convoy_stuart_drones_OMAHEACH(ctx); }
DECOMP_FUNC(00693490) { decomp::LevelScript_kasserine_pass_AnimHandles_omaheach_e9_drones(ctx); }
DECOMP_FUNC(00693610) { decomp::LevelScript_omaheach_AnimHandles_oran_halftrack_gunner_693610(ctx); }
DECOMP_FUNC(00693680) { decomp::LevelScript_kasserine_pass_AnimHandles_omaheach_truck_loaders(ctx); }
DECOMP_FUNC(006939E0) { decomp::LevelScript_kasserine_pass_AnimHandles_howitzer_m2a1_OMAHEACH_6939E0(ctx); }
DECOMP_FUNC(00693A10) { decomp::LevelScript_kasserine_pass_AnimHandles_omaheach_truck_loaders_693A10(ctx); }
DECOMP_FUNC(00693E80) { decomp::BroLvl_omaheach_AnimCallByNames(ctx); }
DECOMP_FUNC(00693EE0) { decomp::BroLvl_omaheach_GiveDefaultWeapons(ctx); }
DECOMP_FUNC(006942A0) { decomp::BroLvl_omaheach_MusicPlayInt1(ctx); }
DECOMP_FUNC(006D04E0) { decomp::LevelScript_omaheach_ModuleEntry(ctx); }
DECOMP_FUNC(006D0AD0) { decomp::AeThreadFunctor4_ent_ent_str_pathnode_Invoke_OMAHEACH(ctx); }
DECOMP_FUNC(006D1000) { decomp::ScrCall_SendGameMessageBoldCStr_OMAHEACH(ctx); }
DECOMP_FUNC(006D1100) { decomp::BroLvl_liberator_PrintAndSendMessage_OMAHEACH(ctx); }
DECOMP_FUNC(006D17D0) { decomp::AeThreadFunctor6_ent_arrent_f_f_str_hash_OMAHEACH_Dtor(ctx); }
DECOMP_FUNC(006D1850) { decomp::AeThreadFunctor7_ent_arrent_str_arr_i_i_i_OMAHEACH_Dtor(ctx); }
