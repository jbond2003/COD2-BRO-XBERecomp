// script / ORAN mission section, agent 2 round 42: oran level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
// lahf after ucomiss a, b (or fucomip with st0 a, st(i) b): ah from the compare's flags (zf 0x40, pf 4, cf 1;
// bit 1 is always set, sf and af clear)
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
// the parity flag: set when the low byte of a result has an even number of bits set
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_oran_SpawnSquadMember (004706B0): calls Scr_HashScriptString, the script interface's GScr_GetEntArray ("spawner_hawkins"), the script interface's GScr_GetEntArray ("hawkins", "spawner_denley"), the script interface's GScr_GetEntArray ("denley", "spawner_bloomfield"), ScrCall_GScr_GetEntArray ("bloomfield", "spawner_kelly"), the script interface's Scr_DoSpawnUnnamed ("kelly", "red_shirt"), the script interface's GScr_ForceSpawn, the script interface's ScrEnt_SetTargetname, ScrWait_NotifyName ("finished spawning"), the script interface's ScrActor_SetFloat_d4, the script interface's ScrActor_SetFloat_d8, the script interface's ScrActor_SetInt_1308, the script interface's ScrActor_SetFloat_7e4, the script interface's ScrActor_SetFloat_82c, the script interface's ScrSentient_SetFloat_18, the script interface's ScrEnt_SetHealth, ScrField_h6067ece3_IsDefined, ScrField_h6067ece3 (2 times), the script interface's Ent_Set29C, ScrObj_SetString_C44, ScrObj_SetString_D2C ("Sgt. Hawkins", "Pvt. Denley", "Pvt. Bloomfield", "Pvt. Kelly"), the script interface's GScr_ActorTryTeleport; in an SEH frame, its script strings released
void BroLvl_oran_SpawnSquadMember(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 004706B0 push 0xFFFFFFFF
    Push(c, 0x33FC21u);  // 004706B2 push 0x33FC21
    c.eax = R32(c.fs_base);  // 004706B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004706BD push eax
    W32(c.fs_base, c.esp);  // 004706BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 004706C5 sub esp, 0x20
    Push(c, c.ebx);  // 004706C8 push ebx
    Push(c, c.esi);  // 004706C9 push esi
    Push(c, c.edi);  // 004706CA push edi
    c.eax = c.esp + 0x40u;  // 004706CB lea eax, [esp+0x40]
    Push(c, c.eax);  // 004706CF push eax
    c.ecx = c.esp + 0x18u;  // 004706D0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 004706D4 push ecx
    W32(c.esp + 0x3Cu, 0x0u);  // 004706D5 mov dword ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D8B0, 0x004706E2);  // 004706DD call 0x0011D8B0
    c.esp = c.esp + 0x8u;  // 004706E2 add esp, 0x08
    Push(c, 0x0u);  // 004706E5 push 0x00
    c.ecx = c.esp + 0x14u;  // 004706E7 lea ecx, [esp+0x14]
    CallAt(c, 0x0011D5D0, 0x004706F0);  // 004706EB call 0x0011D5D0
    c.eax = R32(c.esp + 0x14u);  // 004706F0 mov eax, [esp+0x14]
    ua = c.eax; ub = 0xC54429A9u;
    c.ebx = 0x1u;  // 004706F9 mov ebx, 0x01
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004706FE mov byte ptr [esp+0x34], bl
    if (ua == ub) {  // 00470702 jnz 0x00470767
        c.edx = R32(0x921D04u);  // 00470704 mov edx, [0x00921D04]
        c.eax = R32(c.edx + 0x85Cu);  // 0047070A mov eax, [edx+0x85C]
        Push(c, c.eax);  // 00470710 push eax
        CallAt(c, R32(0x922214u), 0x00470717);  // 00470711 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00470717 add esp, 0x04
        if (c.eax != 0) goto loc_00470BA0;  // 0047071C jnz 0x00470BA0
        Push(c, 0x7F96E0u);  // 00470722 push 0x7F96E0
        c.ecx = c.esp + 0x1Cu;  // 00470727 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00470730);  // 0047072B call 0x0011EB50
        Push(c, 0x0u);  // 00470730 push 0x00
        Push(c, 0x0u);  // 00470732 push 0x00
        Push(c, 0x0u);  // 00470734 push 0x00
        c.edx = c.esp + 0x24u;  // 00470736 lea edx, [esp+0x24]
        Push(c, 0xD786B4Cu);  // 0047073A push 0xD786B4C
        Push(c, c.edx);  // 0047073F push edx
        W8(c.esp + 0x48u, uint8_t(0x2u));  // 00470740 mov byte ptr [esp+0x48], 0x02
        CallAt(c, R32(0x9221C4u), 0x0047074B);  // 00470745 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0047074B add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 0047074E lea ecx, [esp+0x18]
        c.edi = c.eax;  // 00470752 mov edi, eax
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00470754 mov byte ptr [esp+0x34], bl
        CallAt(c, 0x0011D640, 0x0047075D);  // 00470758 call 0x0011D640
        Push(c, 0x7F96D8u);  // 0047075D push 0x7F96D8
        goto loc_004708BE;  // 00470762 jmp 0x004708BE
    }
    if (c.eax == 0xCE66BCD9u) {  // 0047076C jnz 0x004707D0
        c.eax = R32(0x921D04u);  // 0047076E mov eax, [0x00921D04]
        c.ecx = R32(c.eax + 0x948u);  // 00470773 mov ecx, [eax+0x948]
        Push(c, c.ecx);  // 00470779 push ecx
        CallAt(c, R32(0x922214u), 0x00470780);  // 0047077A call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00470780 add esp, 0x04
        if (c.eax != 0) goto loc_004708D5;  // 00470785 jnz 0x004708D5
        Push(c, 0x7F96C8u);  // 0047078B push 0x7F96C8
        c.ecx = c.esp + 0x1Cu;  // 00470790 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00470799);  // 00470794 call 0x0011EB50
        Push(c, 0x0u);  // 00470799 push 0x00
        Push(c, 0x0u);  // 0047079B push 0x00
        Push(c, 0x0u);  // 0047079D push 0x00
        c.eax = c.esp + 0x24u;  // 0047079F lea eax, [esp+0x24]
        Push(c, 0xD786B4Cu);  // 004707A3 push 0xD786B4C
        Push(c, c.eax);  // 004707A8 push eax
        W8(c.esp + 0x48u, uint8_t(0x3u));  // 004707A9 mov byte ptr [esp+0x48], 0x03
        CallAt(c, R32(0x9221C4u), 0x004707B4);  // 004707AE call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 004707B4 add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 004707B7 lea ecx, [esp+0x18]
        c.edi = c.eax;  // 004707BB mov edi, eax
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 004707BD mov byte ptr [esp+0x34], bl
        CallAt(c, 0x0011D640, 0x004707C6);  // 004707C1 call 0x0011D640
        Push(c, 0x7F96C0u);  // 004707C6 push 0x7F96C0
        goto loc_004708BE;  // 004707CB jmp 0x004708BE
    }
    if (c.eax == 0x1C593687u) {  // 004707D5 jnz 0x0047083A
        c.ecx = R32(0x921D04u);  // 004707D7 mov ecx, [0x00921D04]
        c.edx = R32(c.ecx + 0x850u);  // 004707DD mov edx, [ecx+0x850]
        Push(c, c.edx);  // 004707E3 push edx
        CallAt(c, R32(0x922214u), 0x004707EA);  // 004707E4 call [0x00922214]
        c.esp = c.esp + 0x4u;  // 004707EA add esp, 0x04
        if (c.eax != 0) goto loc_00470916;  // 004707EF jnz 0x00470916
        Push(c, 0x7F96ACu);  // 004707F5 push 0x7F96AC
        c.ecx = c.esp + 0x1Cu;  // 004707FA lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00470803);  // 004707FE call 0x0011EB50
        Push(c, 0x0u);  // 00470803 push 0x00
        Push(c, 0x0u);  // 00470805 push 0x00
        Push(c, 0x0u);  // 00470807 push 0x00
        c.ecx = c.esp + 0x24u;  // 00470809 lea ecx, [esp+0x24]
        Push(c, 0xD786B4Cu);  // 0047080D push 0xD786B4C
        Push(c, c.ecx);  // 00470812 push ecx
        W8(c.esp + 0x48u, uint8_t(0x4u));  // 00470813 mov byte ptr [esp+0x48], 0x04
        CallAt(c, R32(0x9221C4u), 0x0047081E);  // 00470818 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0047081E add esp, 0x14
        c.ecx = c.esp + 0x18u;  // 00470821 lea ecx, [esp+0x18]
        c.edi = c.eax;  // 00470825 mov edi, eax
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00470827 mov byte ptr [esp+0x34], bl
        CallAt(c, 0x0011D640, 0x00470830);  // 0047082B call 0x0011D640
        Push(c, 0x7F602Cu);  // 00470830 push 0x7F602C
        goto loc_004708BE;  // 00470835 jmp 0x004708BE
    }
    if (c.eax == 0x6833DF9u) {  // 0047083F jnz 0x004708A2
        c.edx = R32(0x921D04u);  // 00470841 mov edx, [0x00921D04]
        c.eax = R32(c.edx + 0x84Cu);  // 00470847 mov eax, [edx+0x84C]
        Push(c, c.eax);  // 0047084D push eax
        CallAt(c, R32(0x922214u), 0x00470854);  // 0047084E call [0x00922214]
        c.esp = c.esp + 0x4u;  // 00470854 add esp, 0x04
        if (c.eax != 0) goto loc_00470BA0;  // 00470859 jnz 0x00470BA0
        Push(c, 0x7F969Cu);  // 0047085F push 0x7F969C
        c.ecx = c.esp + 0x1Cu;  // 00470864 lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x0047086D);  // 00470868 call 0x0011EB50
        Push(c, 0x0u);  // 0047086D push 0x00
        c.eax = 0xD786B4Cu;  // 0047086F mov eax, 0xD786B4C
        Push(c, c.eax);  // 00470874 push eax
        c.edx = c.esp + 0x20u;  // 00470875 lea edx, [esp+0x20]
        Push(c, c.edx);  // 00470879 push edx
        c.eax = c.esp + 0x28u;  // 0047087A lea eax, [esp+0x28]
        Push(c, c.eax);  // 0047087E push eax
        W8(c.esp + 0x44u, uint8_t(0x5u));  // 0047087F mov byte ptr [esp+0x44], 0x05
        CallAt(c, 0x0011A2E0, 0x00470889);  // 00470884 call 0x0011A2E0
        c.edi = R32(c.eax);  // 00470889 mov edi, [eax]
        c.esp = c.esp + 0x10u;  // 0047088B add esp, 0x10
        c.ecx = c.esp + 0x18u;  // 0047088E lea ecx, [esp+0x18]
        W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00470892 mov byte ptr [esp+0x34], bl
        CallAt(c, 0x0011D640, 0x0047089B);  // 00470896 call 0x0011D640
        Push(c, 0x7F6024u);  // 0047089B push 0x7F6024
        goto loc_004708BE;  // 004708A0 jmp 0x004708BE
    }
    if (c.eax != 0xB905DB05u) goto loc_00470BA0;  // 004708A7 jnz 0x00470BA0
    c.ecx = R32(0x921D04u);  // 004708AD mov ecx, [0x00921D04]
    c.edi = R32(c.ecx + 0x94Cu);  // 004708B3 mov edi, [ecx+0x94C]
    Push(c, 0x7F9690u);  // 004708B9 push 0x7F9690
loc_004708BE:
    c.ecx = c.esp + 0x14u;  // 004708BE lea ecx, [esp+0x14]
    CallAt(c, 0x0011DD20, 0x004708C7);  // 004708C2 call 0x0011DD20
    Push(c, c.edi);  // 004708C7 push edi
    CallAt(c, R32(0x922214u), 0x004708CE);  // 004708C8 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 004708CE add esp, 0x04
    if (c.eax != 0) goto loc_004708E6;  // 004708D3 jnz 0x004708E6
loc_004708D5:
    c.esi = R32(c.esp + 0x3Cu);  // 004708D5 mov esi, [esp+0x3C]
    c.edx = R32(0x922E84u);  // 004708D9 mov edx, [0x00922E84]
    W32(c.esi, c.edx);  // 004708DF mov [esi], edx
    goto loc_00470BAC;  // 004708E1 jmp 0x00470BAC
loc_004708E6:
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x44u)));  // 004708E6 mov al, byte ptr [esp+0x44]
    ua = (c.eax & 0xFF);
    Push(c, 0x0u);  // 004708EC push 0x00
    Push(c, c.edi);  // 004708EE push edi
    if (ua != 0) {  // 004708EF jz 0x004708F9
        CallAt(c, R32(0x922518u), 0x004708F7);  // 004708F1 call [0x00922518]
        goto loc_004708FF;  // 004708F7 jmp 0x004708FF
    }
    CallAt(c, R32(0x922520u), 0x004708FF);  // 004708F9 call [0x00922520]
loc_004708FF:
    c.esi = c.eax;  // 004708FF mov esi, eax
    c.esp = c.esp + 0x8u;  // 00470901 add esp, 0x08
    Push(c, c.esi);  // 00470904 push esi
    W32(c.esp + 0x1Cu, c.esi);  // 00470905 mov [esp+0x1C], esi
    CallAt(c, R32(0x922214u), 0x0047090F);  // 00470909 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 0047090F add esp, 0x04
    if (c.eax != 0) goto loc_00470926;  // 00470914 jnz 0x00470926
loc_00470916:
    c.esi = R32(c.esp + 0x3Cu);  // 00470916 mov esi, [esp+0x3C]
    c.eax = R32(0x922E84u);  // 0047091A mov eax, [0x00922E84]
    W32(c.esi, c.eax);  // 0047091F mov [esi], eax
    goto loc_00470BAC;  // 00470921 jmp 0x00470BAC
loc_00470926:
    Push(c, c.ecx);  // 00470926 push ecx
    c.edx = c.esp + 0x14u;  // 00470927 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0047092B mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 0047092D mov [esp+0x20], esp
    Push(c, c.edx);  // 00470931 push edx
    CallAt(c, 0x0011D5E0, 0x00470937);  // 00470932 call 0x0011D5E0
    Push(c, c.esi);  // 00470937 push esi
    CallAt(c, R32(0x922B54u), 0x0047093E);  // 00470938 call [0x00922B54]
    c.esp = c.esp + 0x8u;  // 0047093E add esp, 0x08
    Push(c, 0x7F6000u);  // 00470941 push 0x7F6000
    Push(c, c.ecx);  // 00470946 push ecx
    c.eax = c.esp;  // 00470947 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 00470949 mov [esp+0x24], esp
    W32(c.eax, c.esi);  // 0047094D mov [eax], esi
    CallAt(c, 0x0011E750, 0x00470954);  // 0047094F call 0x0011E750
    Push(c, 0x3F19999Au);  // 00470954 push 0x3F19999A
    Push(c, c.esi);  // 00470959 push esi
    CallAt(c, R32(0x922C5Cu), 0x00470960);  // 0047095A call [0x00922C5C]
    Push(c, 0x3F333333u);  // 00470960 push 0x3F333333
    Push(c, c.esi);  // 00470965 push esi
    CallAt(c, R32(0x922C64u), 0x0047096C);  // 00470966 call [0x00922C64]
    Push(c, 0x0u);  // 0047096C push 0x00
    Push(c, c.esi);  // 0047096E push esi
    CallAt(c, R32(0x922D24u), 0x00470975);  // 0047096F call [0x00922D24]
    Push(c, 0x41200000u);  // 00470975 push 0x41200000
    Push(c, c.esi);  // 0047097A push esi
    CallAt(c, R32(0x922D0Cu), 0x00470981);  // 0047097B call [0x00922D0C]
    Push(c, 0x49742400u);  // 00470981 push 0x49742400
    Push(c, c.esi);  // 00470986 push esi
    CallAt(c, R32(0x922C8Cu), 0x0047098D);  // 00470987 call [0x00922C8C]
    Push(c, 0x41800000u);  // 0047098D push 0x41800000
    Push(c, c.esi);  // 00470992 push esi
    CallAt(c, R32(0x922DF4u), 0x00470999);  // 00470993 call [0x00922DF4]
    Push(c, 0xFAu);  // 00470999 push 0xFA
    Push(c, c.esi);  // 0047099E push esi
    CallAt(c, R32(0x922B94u), 0x004709A5);  // 0047099F call [0x00922B94]
    c.esp = c.esp + 0x3Cu;  // 004709A5 add esp, 0x3C
    c.eax = c.esp;  // 004709A8 mov eax, esp
    W32(c.eax, c.edi);  // 004709AA mov [eax], edi
    c.eax = c.esp + 0x13u;  // 004709AC lea eax, [esp+0x13]
    W32(c.esp + 0x20u, c.esp);  // 004709B0 mov [esp+0x20], esp
    Push(c, c.eax);  // 004709B4 push eax
    CallAt(c, 0x00191190, 0x004709BA);  // 004709B5 call 0x00191190
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 004709BA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 004709BC add esp, 0x08
    if ((c.ecx & 0xFF) != 0) {  // 004709C1 jz 0x004709E7
        Push(c, c.ecx);  // 004709C3 push ecx
        c.eax = c.esp;  // 004709C4 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004709C6 mov [esp+0x20], esp
        W32(c.eax, c.edi);  // 004709CA mov [eax], edi
        CallAt(c, 0x00191150, 0x004709D1);  // 004709CC call 0x00191150
        c.edi = c.eax;  // 004709D1 mov edi, eax
        c.eax = c.esp;  // 004709D3 mov eax, esp
        W32(c.esp + 0x20u, c.esp);  // 004709D5 mov [esp+0x20], esp
        W32(c.eax, c.esi);  // 004709D9 mov [eax], esi
        CallAt(c, 0x00191150, 0x004709E0);  // 004709DB call 0x00191150
        c.ecx = R32(c.edi);  // 004709E0 mov ecx, [edi]
        c.esp = c.esp + 0x4u;  // 004709E2 add esp, 0x04
        W32(c.eax, c.ecx);  // 004709E5 mov [eax], ecx
    }
    if (R32(c.esp + 0x14u) == 0xB905DB05u) goto loc_00470B08;  // 004709EF jz 0x00470B08
    Push(c, 0x0u);  // 004709F5 push 0x00
    Push(c, c.esi);  // 004709F7 push esi
    CallAt(c, R32(0x92255Cu), 0x004709FE);  // 004709F8 call [0x0092255C]
    c.esp = c.esp + 0x8u;  // 004709FE add esp, 0x08
    c.edx = c.esp + 0x40u;  // 00470A01 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00470A05 push edx
    c.ecx = c.esp + 0x1Cu;  // 00470A06 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011A140, 0x00470A0F);  // 00470A0A call 0x0011A140
    c.eax = R32(c.esp + 0x14u);  // 00470A0F mov eax, [esp+0x14]
    if (c.eax == 0xC54429A9u) {  // 00470A18 jnz 0x00470A4E
        c.eax = R32(0x921D04u);  // 00470A1A mov eax, [0x00921D04]
        Push(c, 0x7F9680u);  // 00470A1F push 0x7F9680
        c.ecx = c.esp + 0x1Cu;  // 00470A24 lea ecx, [esp+0x1C]
        W32(c.eax + 0x85Cu, c.esi);  // 00470A28 mov [eax+0x85C], esi
        CallAt(c, 0x0011EB50, 0x00470A33);  // 00470A2E call 0x0011EB50
        c.ecx = c.esp + 0x18u;  // 00470A33 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00470A37 push ecx
        c.ecx = R32(0x921D04u);  // 00470A38 mov ecx, [0x00921D04]
        W8(c.esp + 0x38u, uint8_t(0x6u));  // 00470A3E mov byte ptr [esp+0x38], 0x06
        c.ecx = c.ecx + 0x85Cu;  // 00470A43 add ecx, 0x85C
        goto loc_00470AF6;  // 00470A49 jmp 0x00470AF6
    }
    if (c.eax == 0xCE66BCD9u) {  // 00470A53 jnz 0x00470A87
        c.edx = R32(0x921D04u);  // 00470A55 mov edx, [0x00921D04]
        Push(c, 0x7F9674u);  // 00470A5B push 0x7F9674
        c.ecx = c.esp + 0x1Cu;  // 00470A60 lea ecx, [esp+0x1C]
        W32(c.edx + 0x948u, c.esi);  // 00470A64 mov [edx+0x948], esi
        CallAt(c, 0x0011EB50, 0x00470A6F);  // 00470A6A call 0x0011EB50
        c.ecx = R32(0x921D04u);  // 00470A6F mov ecx, [0x00921D04]
        c.eax = c.esp + 0x18u;  // 00470A75 lea eax, [esp+0x18]
        W8(c.esp + 0x34u, uint8_t(0x7u));  // 00470A79 mov byte ptr [esp+0x34], 0x07
        Push(c, c.eax);  // 00470A7E push eax
        c.ecx = c.ecx + 0x948u;  // 00470A7F add ecx, 0x948
        goto loc_00470AF6;  // 00470A85 jmp 0x00470AF6
    }
    if (c.eax == 0x1C593687u) {  // 00470A8C jnz 0x00470AC0
        c.ecx = R32(0x921D04u);  // 00470A8E mov ecx, [0x00921D04]
        W32(c.ecx + 0x850u, c.esi);  // 00470A94 mov [ecx+0x850], esi
        Push(c, 0x7F9664u);  // 00470A9A push 0x7F9664
        c.ecx = c.esp + 0x1Cu;  // 00470A9F lea ecx, [esp+0x1C]
        CallAt(c, 0x0011EB50, 0x00470AA8);  // 00470AA3 call 0x0011EB50
        c.ecx = R32(0x921D04u);  // 00470AA8 mov ecx, [0x00921D04]
        c.edx = c.esp + 0x18u;  // 00470AAE lea edx, [esp+0x18]
        W8(c.esp + 0x34u, uint8_t(0x8u));  // 00470AB2 mov byte ptr [esp+0x34], 0x08
        Push(c, c.edx);  // 00470AB7 push edx
        c.ecx = c.ecx + 0x850u;  // 00470AB8 add ecx, 0x850
        goto loc_00470AF6;  // 00470ABE jmp 0x00470AF6
    }
    if (c.eax != 0x6833DF9u) goto loc_00470B08;  // 00470AC5 jnz 0x00470B08
    c.eax = R32(0x921D04u);  // 00470AC7 mov eax, [0x00921D04]
    Push(c, 0x7F9658u);  // 00470ACC push 0x7F9658
    c.ecx = c.esp + 0x1Cu;  // 00470AD1 lea ecx, [esp+0x1C]
    W32(c.eax + 0x84Cu, c.esi);  // 00470AD5 mov [eax+0x84C], esi
    CallAt(c, 0x0011EB50, 0x00470AE0);  // 00470ADB call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 00470AE0 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00470AE4 push ecx
    c.ecx = R32(0x921D04u);  // 00470AE5 mov ecx, [0x00921D04]
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 00470AEB mov byte ptr [esp+0x38], 0x09
    c.ecx = c.ecx + 0x84Cu;  // 00470AF0 add ecx, 0x84C
loc_00470AF6:
    CallAt(c, 0x0011A240, 0x00470AFB);  // 00470AF6 call 0x0011A240
    c.ecx = c.esp + 0x18u;  // 00470AFB lea ecx, [esp+0x18]
    W8(c.esp + 0x34u, uint8_t((c.ebx & 0xFF)));  // 00470AFF mov byte ptr [esp+0x34], bl
    CallAt(c, 0x0011D640, 0x00470B08);  // 00470B03 call 0x0011D640
loc_00470B08:
    LoadSS(c, 1, R32(c.esp + 0x48u));  // 00470B08 movss xmm1, dword ptr [esp+0x48]
    LoadSS(c, 0, R32(0x922EB8u));  // 00470B0E movss xmm0, dword ptr [0x00922EB8]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00470B19 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00470B3D;  // 00470B1D jp 0x00470B3D
    LoadSS(c, 1, R32(c.esp + 0x4Cu));  // 00470B1F movss xmm1, dword ptr [esp+0x4C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00470B28 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00470B3D;  // 00470B2C jp 0x00470B3D
    LoadSS(c, 1, R32(c.esp + 0x50u));  // 00470B2E movss xmm1, dword ptr [esp+0x50]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 00470B37 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_00470B67;  // 00470B3B jnp 0x00470B67
loc_00470B3D:
    c.xmm[0] = X86Xmm{};  // 00470B3D xorps xmm0, xmm0
    Push(c, c.ebx);  // 00470B40 push ebx
    c.edx = c.esp + 0x24u;  // 00470B41 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00470B45 push edx
    c.eax = c.esp + 0x50u;  // 00470B46 lea eax, [esp+0x50]
    Push(c, c.eax);  // 00470B4A push eax
    Push(c, c.esi);  // 00470B4B push esi
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00470B4C movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00470B52 movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 00470B58 movss [esp+0x38], xmm0
    CallAt(c, R32(0x9226F8u), 0x00470B64);  // 00470B5E call [0x009226F8]
    c.esp = c.esp + 0x10u;  // 00470B64 add esp, 0x10
loc_00470B67:
    c.edi = R32(c.esp + 0x3Cu);  // 00470B67 mov edi, [esp+0x3C]
    c.ecx = c.esp + 0x10u;  // 00470B6B lea ecx, [esp+0x10]
    W32(c.edi, c.esi);  // 00470B6F mov [edi], esi
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00470B71 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x00470B7B);  // 00470B76 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00470B7B lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00470B7F mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470B8C);  // 00470B87 call 0x0011D640
    c.eax = c.edi;  // 00470B8C mov eax, edi
    c.ecx = R32(c.esp + 0x2Cu);  // 00470B8E mov ecx, [esp+0x2C]
    W32(c.fs_base, c.ecx);  // 00470B92 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00470B99 pop edi
    c.esi = Pop(c);  // 00470B9A pop esi
    c.ebx = Pop(c);  // 00470B9B pop ebx
    c.esp = c.esp + 0x2Cu;  // 00470B9C add esp, 0x2C
    return Ret(c);  // 00470B9F ret
loc_00470BA0:
    c.ecx = R32(0x922E84u);  // 00470BA0 mov ecx, [0x00922E84]
    c.esi = R32(c.esp + 0x3Cu);  // 00470BA6 mov esi, [esp+0x3C]
    W32(c.esi, c.ecx);  // 00470BAA mov [esi], ecx
loc_00470BAC:
    c.ecx = c.esp + 0x10u;  // 00470BAC lea ecx, [esp+0x10]
    W8(c.esp + 0x34u, uint8_t(0x0u));  // 00470BB0 mov byte ptr [esp+0x34], 0x00
    CallAt(c, 0x0011D640, 0x00470BBA);  // 00470BB5 call 0x0011D640
    c.ecx = c.esp + 0x40u;  // 00470BBA lea ecx, [esp+0x40]
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 00470BBE mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470BCB);  // 00470BC6 call 0x0011D640
    c.ecx = R32(c.esp + 0x2Cu);  // 00470BCB mov ecx, [esp+0x2C]
    c.edi = Pop(c);  // 00470BCF pop edi
    c.eax = c.esi;  // 00470BD0 mov eax, esi
    c.esi = Pop(c);  // 00470BD2 pop esi
    W32(c.fs_base, c.ecx);  // 00470BD3 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00470BDA pop ebx
    c.esp = c.esp + 0x2Cu;  // 00470BDB add esp, 0x2C
    return Ret(c);  // 00470BDE ret
}

// BroLvl_oran_Event3OfficeSecond (0049B260): calls the script interface's GScr_GetNode ("targetname", "node_event3_office_second_0"), BroLvl_oran_Call ("ORA_E03L13_HAW_Outstandin"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Call ("ORA_E03L14_HAW_NowWeHaveT"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Call ("ORA_E03L15_HAW_YouCantGet"), BroLvl_oran_Call ("ORA_E03L16_HAW_TakeBrookl"), BroLvl_oran_Call ("ORA_E03L17_BLO_ImFromTheB"), HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, the script interface's ScrPathNode_GetAngles, the script interface's ScrEnt_GetOrigin, the script interface's GScr_AnimScriptedNoNotify, BroLvl_oran_Call ("ORA_E03L18_HAW_GetInThere"), BroLvl_oran_Call_474FA0 ("ORA_E03L06_BLO_ComeOnWhat"), the script interface's Scr_QueueNotify (notify hashes 0xFFFFFFFF, 0x18F3A8CE, 0x54E3B2B6, 0x536B74F0); sets to 1 the byte +0x94 of an object it holds (the level object for a notify); in an SEH frame, its script strings released
void BroLvl_oran_Event3OfficeSecond(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0049B260 push 0xFFFFFFFF
    Push(c, 0x341E11u);  // 0049B262 push 0x341E11
    c.eax = R32(c.fs_base);  // 0049B267 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0049B26D push eax
    W32(c.fs_base, c.esp);  // 0049B26E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x70u;  // 0049B275 sub esp, 0x70
    Push(c, c.ebx);  // 0049B278 push ebx
    Push(c, c.esi);  // 0049B279 push esi
    Push(c, c.edi);  // 0049B27A push edi
    Push(c, 0x82DDA8u);  // 0049B27B push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0049B280 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0049B289);  // 0049B284 call 0x0011EB50
    Push(c, 0x7FB6E4u);  // 0049B289 push 0x7FB6E4
    c.ecx = c.esp + 0x10u;  // 0049B28E lea ecx, [esp+0x10]
    W32(c.esp + 0x88u, 0x0u);  // 0049B292 mov dword ptr [esp+0x88], 0x00
    CallAt(c, 0x0011EB50, 0x0049B2A2);  // 0049B29D call 0x0011EB50
    Push(c, 0x0u);  // 0049B2A2 push 0x00
    Push(c, 0x0u);  // 0049B2A4 push 0x00
    c.eax = c.esp + 0x1Cu;  // 0049B2A6 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0049B2AA push eax
    c.ecx = c.esp + 0x18u;  // 0049B2AB lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049B2AF push ecx
    W8(c.esp + 0x94u, uint8_t(0x1u));  // 0049B2B0 mov byte ptr [esp+0x94], 0x01
    CallAt(c, R32(0x9221CCu), 0x0049B2BE);  // 0049B2B8 call [0x009221CC]
    c.edi = c.eax;  // 0049B2BE mov edi, eax
    c.esp = c.esp + 0x10u;  // 0049B2C0 add esp, 0x10
    if (c.edi == 0xFFFFFFFFu) {  // 0049B2C6 jnz 0x0049B2CA
        c.edi = 0u;  // 0049B2C8 xor edi, edi
    }
    c.ecx = c.esp + 0xCu;  // 0049B2CA lea ecx, [esp+0x0C]
    W8(c.esp + 0x84u, uint8_t(0x0u));  // 0049B2CE mov byte ptr [esp+0x84], 0x00
    CallAt(c, 0x0011D640, 0x0049B2DB);  // 0049B2D6 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0049B2DB lea ecx, [esp+0x14]
    W32(c.esp + 0x84u, 0xFFFFFFFFu);  // 0049B2DF mov dword ptr [esp+0x84], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0049B2EF);  // 0049B2EA call 0x0011D640
    Push(c, c.ecx);  // 0049B2EF push ecx
    c.ecx = c.esp;  // 0049B2F0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B2F2 mov [esp+0x18], esp
    Push(c, 0x7FB6C8u);  // 0049B2F6 push 0x7FB6C8
    CallAt(c, 0x0011EB50, 0x0049B300);  // 0049B2FB call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B300 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B306 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B307 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B30D mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B30F mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B313 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0049B31A);  // 0049B315 call 0x00470FE0
    c.ecx = R32(0x921D04u);  // 0049B31A mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B320 add esp, 0x08
    c.edx = c.esp + 0x14u;  // 0049B323 lea edx, [esp+0x14]
    c.ebx = 0x68D57FCBu;  // 0049B327 mov ebx, 0x68D57FCB
    Push(c, c.edx);  // 0049B32C push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049B32D add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 0049B333 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, 0x18F3A8CEu);  // 0049B337 mov dword ptr [esp+0x18], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0049B344);  // 0049B33F call 0x004641E0
    c.esi = c.eax;  // 0049B344 mov esi, eax
    c.eax = c.esp + 0xCu;  // 0049B346 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049B34A push eax
    c.ecx = c.esp + 0x18u;  // 0049B34B lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049B34F push ecx
    c.ecx = c.esi;  // 0049B350 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049B357);  // 0049B352 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049B357 mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0049B35A mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0049B360 jnz 0x0049B381
        c.edx = c.esp + 0x14u;  // 0049B362 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0049B366 push edx
        c.eax = c.esp + 0x10u;  // 0049B367 lea eax, [esp+0x10]
        Push(c, c.eax);  // 0049B36B push eax
        c.ecx = c.esi;  // 0049B36C mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 0049B36E mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0049B372 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0049B37F);  // 0049B37A call 0x004608A0
        c.eax = R32(c.eax);  // 0049B37F mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0049B381 mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x14u;  // 0049B384 lea ecx, [esp+0x14]
    Push(c, c.edi);  // 0049B388 push edi
    Push(c, c.ecx);  // 0049B389 push ecx
    CallAt(c, R32(0x922AC0u), 0x0049B390);  // 0049B38A call [0x00922AC0]
    c.edx = R32(c.eax);  // 0049B390 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 0049B392 mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049B396 mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 0049B399 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049B39D mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049B3A0 mov eax, [0x00921D04]
    W32(c.esp + 0x38u, c.edx);  // 0049B3A5 mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x85Cu);  // 0049B3A9 mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049B3AF push ecx
    c.edx = c.esp + 0x64u;  // 0049B3B0 lea edx, [esp+0x64]
    Push(c, c.edx);  // 0049B3B4 push edx
    CallAt(c, R32(0x922B20u), 0x0049B3BB);  // 0049B3B5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049B3BB mov ecx, [eax]
    W32(c.esp + 0x44u, c.ecx);  // 0049B3BD mov [esp+0x44], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B3C1 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049B3C4 mov ecx, [0x00921D04]
    W32(c.esp + 0x48u, c.edx);  // 0049B3CA mov [esp+0x48], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B3CE mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049B3D1 push esi
    W32(c.esp + 0x50u, c.eax);  // 0049B3D2 mov [esp+0x50], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049B3D6 mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x3Cu;  // 0049B3DC lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0049B3E0 push edx
    c.ecx = c.esp + 0x4Cu;  // 0049B3E1 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 0049B3E5 push ecx
    Push(c, 0x54E3B2B6u);  // 0049B3E6 push 0x54E3B2B6
    Push(c, c.eax);  // 0049B3EB push eax
    CallAt(c, R32(0x9224C0u), 0x0049B3F2);  // 0049B3EC call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 0049B3F2 add esp, 0x20
    c.ecx = c.esp;  // 0049B3F5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B3F7 mov [esp+0x18], esp
    Push(c, 0x7FB6ACu);  // 0049B3FB push 0x7FB6AC
    CallAt(c, 0x0011EB50, 0x0049B405);  // 0049B400 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B405 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B40B push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B40C mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B412 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B414 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B418 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0049B41F);  // 0049B41A call 0x00470FE0
    c.ecx = R32(0x921D04u);  // 0049B41F mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B425 add esp, 0x08
    c.edx = c.esp + 0x14u;  // 0049B428 lea edx, [esp+0x14]
    c.ebx = 0x88600E46u;  // 0049B42C mov ebx, 0x88600E46
    Push(c, c.edx);  // 0049B431 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049B432 add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 0049B438 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, 0x18F3A8CEu);  // 0049B43C mov dword ptr [esp+0x18], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0049B449);  // 0049B444 call 0x004641E0
    c.esi = c.eax;  // 0049B449 mov esi, eax
    c.eax = c.esp + 0xCu;  // 0049B44B lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049B44F push eax
    c.ecx = c.esp + 0x18u;  // 0049B450 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049B454 push ecx
    c.ecx = c.esi;  // 0049B455 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049B45C);  // 0049B457 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 0049B45C mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x14u);  // 0049B45F mov eax, [esp+0x14]
    if (c.eax == c.ecx) {  // 0049B465 jnz 0x0049B486
        c.edx = c.esp + 0x14u;  // 0049B467 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0049B46B push edx
        c.eax = c.esp + 0x10u;  // 0049B46C lea eax, [esp+0x10]
        Push(c, c.eax);  // 0049B470 push eax
        c.ecx = c.esi;  // 0049B471 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 0049B473 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0049B477 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0049B484);  // 0049B47F call 0x004608A0
        c.eax = R32(c.eax);  // 0049B484 mov eax, [eax]
    }
    c.esi = R32(c.eax + 0xCu);  // 0049B486 mov esi, [eax+0x0C]
    c.ecx = c.esp + 0x58u;  // 0049B489 lea ecx, [esp+0x58]
    Push(c, c.edi);  // 0049B48D push edi
    Push(c, c.ecx);  // 0049B48E push ecx
    CallAt(c, R32(0x922AC0u), 0x0049B495);  // 0049B48F call [0x00922AC0]
    c.edx = R32(c.eax);  // 0049B495 mov edx, [eax]
    W32(c.esp + 0x3Cu, c.edx);  // 0049B497 mov [esp+0x3C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049B49B mov ecx, [eax+0x04]
    W32(c.esp + 0x40u, c.ecx);  // 0049B49E mov [esp+0x40], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049B4A2 mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049B4A5 mov eax, [0x00921D04]
    W32(c.esp + 0x44u, c.edx);  // 0049B4AA mov [esp+0x44], edx
    c.ecx = R32(c.eax + 0x85Cu);  // 0049B4AE mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049B4B4 push ecx
    c.edx = c.esp + 0x20u;  // 0049B4B5 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0049B4B9 push edx
    CallAt(c, R32(0x922B20u), 0x0049B4C0);  // 0049B4BA call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049B4C0 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 0049B4C2 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B4C6 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049B4C9 mov ecx, [0x00921D04]
    W32(c.esp + 0x3Cu, c.edx);  // 0049B4CF mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B4D3 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049B4D6 push esi
    W32(c.esp + 0x44u, c.eax);  // 0049B4D7 mov [esp+0x44], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049B4DB mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x48u;  // 0049B4E1 lea edx, [esp+0x48]
    Push(c, c.edx);  // 0049B4E5 push edx
    c.ecx = c.esp + 0x40u;  // 0049B4E6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0049B4EA push ecx
    Push(c, 0x54E3B2B6u);  // 0049B4EB push 0x54E3B2B6
    Push(c, c.eax);  // 0049B4F0 push eax
    CallAt(c, R32(0x9224C0u), 0x0049B4F7);  // 0049B4F1 call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 0049B4F7 add esp, 0x20
    c.ecx = c.esp;  // 0049B4FA mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B4FC mov [esp+0x18], esp
    Push(c, 0x7FB690u);  // 0049B500 push 0x7FB690
    CallAt(c, 0x0011EB50, 0x0049B50A);  // 0049B505 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B50A mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B510 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B511 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B517 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B519 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B51D mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0049B524);  // 0049B51F call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 0049B524 add esp, 0x04
    c.ecx = c.esp;  // 0049B527 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B529 mov [esp+0x18], esp
    Push(c, 0x7FB674u);  // 0049B52D push 0x7FB674
    CallAt(c, 0x0011EB50, 0x0049B537);  // 0049B532 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B537 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B53D push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B53E mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B544 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B546 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B54A mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0049B551);  // 0049B54C call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 0049B551 add esp, 0x04
    c.ecx = c.esp;  // 0049B554 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B556 mov [esp+0x18], esp
    Push(c, 0x7FB658u);  // 0049B55A push 0x7FB658
    CallAt(c, 0x0011EB50, 0x0049B564);  // 0049B55F call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B564 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B56A push ecx
    c.ecx = R32(c.edx + 0x850u);  // 0049B56B mov ecx, [edx+0x850]
    c.eax = c.esp;  // 0049B571 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B573 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B577 mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0049B57E);  // 0049B579 call 0x00470FE0
    c.ecx = R32(0x921D04u);  // 0049B57E mov ecx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B584 add esp, 0x08
    c.edx = c.esp + 0x14u;  // 0049B587 lea edx, [esp+0x14]
    c.ebx = 0x1A045E59u;  // 0049B58B mov ebx, 0x1A045E59
    Push(c, c.edx);  // 0049B590 push edx
    c.ecx = c.ecx + 0x19Cu;  // 0049B591 add ecx, 0x19C
    W32(c.esp + 0x10u, c.ebx);  // 0049B597 mov [esp+0x10], ebx
    W32(c.esp + 0x18u, 0x18F3A8CEu);  // 0049B59B mov dword ptr [esp+0x18], 0x18F3A8CE
    CallAt(c, 0x004641E0, 0x0049B5A8);  // 0049B5A3 call 0x004641E0
    c.esi = c.eax;  // 0049B5A8 mov esi, eax
    c.eax = c.esp + 0xCu;  // 0049B5AA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 0049B5AE push eax
    c.ecx = c.esp + 0x18u;  // 0049B5AF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0049B5B3 push ecx
    c.ecx = c.esi;  // 0049B5B4 mov ecx, esi
    CallAt(c, 0x0045E6D0, 0x0049B5BB);  // 0049B5B6 call 0x0045E6D0
    c.eax = R32(c.esi + 0x8u);  // 0049B5BB mov eax, [esi+0x08]
    c.ecx = R32(c.esp + 0x14u);  // 0049B5BE mov ecx, [esp+0x14]
    if (c.ecx == c.eax) {  // 0049B5C4 jnz 0x0049B5E5
        c.edx = c.esp + 0x14u;  // 0049B5C6 lea edx, [esp+0x14]
        Push(c, c.edx);  // 0049B5CA push edx
        c.eax = c.esp + 0x24u;  // 0049B5CB lea eax, [esp+0x24]
        Push(c, c.eax);  // 0049B5CF push eax
        c.ecx = c.esi;  // 0049B5D0 mov ecx, esi
        W32(c.esp + 0x1Cu, c.ebx);  // 0049B5D2 mov [esp+0x1C], ebx
        W32(c.esp + 0x20u, 0x0u);  // 0049B5D6 mov dword ptr [esp+0x20], 0x00
        CallAt(c, 0x004608A0, 0x0049B5E3);  // 0049B5DE call 0x004608A0
        c.ecx = R32(c.eax);  // 0049B5E3 mov ecx, [eax]
    }
    c.esi = R32(c.ecx + 0xCu);  // 0049B5E5 mov esi, [ecx+0x0C]
    c.ecx = c.esp + 0x64u;  // 0049B5E8 lea ecx, [esp+0x64]
    Push(c, c.edi);  // 0049B5EC push edi
    Push(c, c.ecx);  // 0049B5ED push ecx
    CallAt(c, R32(0x922AC0u), 0x0049B5F4);  // 0049B5EE call [0x00922AC0]
    c.edx = R32(c.eax);  // 0049B5F4 mov edx, [eax]
    W32(c.esp + 0x48u, c.edx);  // 0049B5F6 mov [esp+0x48], edx
    c.ecx = R32(c.eax + 0x4u);  // 0049B5FA mov ecx, [eax+0x04]
    W32(c.esp + 0x4Cu, c.ecx);  // 0049B5FD mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0049B601 mov edx, [eax+0x08]
    c.eax = R32(0x921D04u);  // 0049B604 mov eax, [0x00921D04]
    W32(c.esp + 0x50u, c.edx);  // 0049B609 mov [esp+0x50], edx
    c.ecx = R32(c.eax + 0x85Cu);  // 0049B60D mov ecx, [eax+0x85C]
    Push(c, c.ecx);  // 0049B613 push ecx
    c.edx = c.esp + 0x7Cu;  // 0049B614 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 0049B618 push edx
    CallAt(c, R32(0x922B20u), 0x0049B61F);  // 0049B619 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0049B61F mov ecx, [eax]
    W32(c.esp + 0x5Cu, c.ecx);  // 0049B621 mov [esp+0x5C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0049B625 mov edx, [eax+0x04]
    c.ecx = R32(0x921D04u);  // 0049B628 mov ecx, [0x00921D04]
    W32(c.esp + 0x60u, c.edx);  // 0049B62E mov [esp+0x60], edx
    c.eax = R32(c.eax + 0x8u);  // 0049B632 mov eax, [eax+0x08]
    Push(c, c.esi);  // 0049B635 push esi
    W32(c.esp + 0x68u, c.eax);  // 0049B636 mov [esp+0x68], eax
    c.eax = R32(c.ecx + 0x85Cu);  // 0049B63A mov eax, [ecx+0x85C]
    c.edx = c.esp + 0x54u;  // 0049B640 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0049B644 push edx
    c.ecx = c.esp + 0x64u;  // 0049B645 lea ecx, [esp+0x64]
    Push(c, c.ecx);  // 0049B649 push ecx
    Push(c, 0x54E3B2B6u);  // 0049B64A push 0x54E3B2B6
    Push(c, c.eax);  // 0049B64F push eax
    CallAt(c, R32(0x9224C0u), 0x0049B656);  // 0049B650 call [0x009224C0]
    c.esp = c.esp + 0x20u;  // 0049B656 add esp, 0x20
    c.ecx = c.esp;  // 0049B659 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B65B mov [esp+0x18], esp
    Push(c, 0x7FB63Cu);  // 0049B65F push 0x7FB63C
    CallAt(c, 0x0011EB50, 0x0049B669);  // 0049B664 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B669 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B66F push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 0049B670 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 0049B676 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B678 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B67C mov [eax], ecx
    CallAt(c, 0x00470FE0, 0x0049B683);  // 0049B67E call 0x00470FE0
    c.esp = c.esp + 0x4u;  // 0049B683 add esp, 0x04
    c.ecx = c.esp;  // 0049B686 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0049B688 mov [esp+0x18], esp
    Push(c, 0x7FB620u);  // 0049B68C push 0x7FB620
    CallAt(c, 0x0011EB50, 0x0049B696);  // 0049B691 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 0049B696 mov edx, [0x00921D04]
    Push(c, c.ecx);  // 0049B69C push ecx
    c.ecx = R32(c.edx + 0x850u);  // 0049B69D mov ecx, [edx+0x850]
    c.eax = c.esp;  // 0049B6A3 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0049B6A5 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0049B6A9 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x0049B6B0);  // 0049B6AB call 0x00474FA0
    c.eax = R32(0x921D04u);  // 0049B6B0 mov eax, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 0049B6B5 add esp, 0x08
    if (c.eax != 0) {  // 0049B6BA jz 0x0049B6C1
        c.eax = c.eax + 0x4u;  // 0049B6BC add eax, 0x04
        goto loc_0049B6C3;  // 0049B6BF jmp 0x0049B6C3
    }
    c.eax = 0u;  // 0049B6C1 xor eax, eax
loc_0049B6C3:
    c.edx = R32(c.eax);  // 0049B6C3 mov edx, [eax]
    Push(c, 0x536B74F0u);  // 0049B6C5 push 0x536B74F0
    Push(c, c.edx);  // 0049B6CA push edx
    CallAt(c, R32(0x9221A4u), 0x0049B6D1);  // 0049B6CB call [0x009221A4]
    c.ecx = R32(c.esp + 0x84u);  // 0049B6D1 mov ecx, [esp+0x84]
    c.esp = c.esp + 0x8u;  // 0049B6D8 add esp, 0x08
    c.edi = Pop(c);  // 0049B6DB pop edi
    c.esi = Pop(c);  // 0049B6DC pop esi
    W32(c.fs_base, c.ecx);  // 0049B6DD mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0049B6E4 pop ebx
    c.esp = c.esp + 0x7Cu;  // 0049B6E5 add esp, 0x7C
    return Ret(c);  // 0049B6E8 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004706B0) { decomp::BroLvl_oran_SpawnSquadMember(ctx); }
DECOMP_FUNC(0049B260) { decomp::BroLvl_oran_Event3OfficeSecond(ctx); }
