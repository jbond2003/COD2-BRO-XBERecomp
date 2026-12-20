// script / ORAN mission section, agent 1 round 76: oran level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_oran_Wait_4674D0 (004674D0): calls Scr_Wait; the script interface's 0x922B20, 0x922558
void BroLvl_oran_Wait_4674D0(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 004674D0 sub esp, 0x18
    c.eax = R32(0x921D04u);  // 004674D3 mov eax, [0x00921D04]
    c.ecx = R32(c.eax + 0x7F8u);  // 004674D8 mov ecx, [eax+0x7F8]
    Push(c, c.ecx);  // 004674DE push ecx
    c.edx = c.esp + 0x10u;  // 004674DF lea edx, [esp+0x10]
    Push(c, c.edx);  // 004674E3 push edx
    CallAt(c, R32(0x922B20u), 0x004674EA);  // 004674E4 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004674EA mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 004674EC mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004674F0 mov edx, [eax+0x04]
    W32(c.esp + 0xCu, c.edx);  // 004674F3 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004674F7 mov eax, [eax+0x08]
    c.edx = R32(0x921D04u);  // 004674FA mov edx, [0x00921D04]
    c.ecx = c.esp + 0x8u;  // 00467500 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00467504 push ecx
    W32(c.esp + 0x14u, c.eax);  // 00467505 mov [esp+0x14], eax
    c.eax = R32(c.edx + 0x7F8u);  // 00467509 mov eax, [edx+0x7F8]
    Push(c, 0x420C0000u);  // 0046750F push 0x420C0000
    Push(c, c.eax);  // 00467514 push eax
    CallAt(c, R32(0x922558u), 0x0046751B);  // 00467515 call [0x00922558]
    Push(c, 0x3E99999Au);  // 0046751B push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00467525);  // 00467520 call 0x0011E4F0
    c.ecx = R32(0x921D04u);  // 00467525 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0046752B mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00467531 push edx
    c.eax = c.esp + 0x28u;  // 00467532 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00467536 push eax
    CallAt(c, R32(0x922B20u), 0x0046753D);  // 00467537 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0046753D mov ecx, [eax]
    W32(c.esp + 0x20u, c.ecx);  // 0046753F mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x4u);  // 00467543 mov edx, [eax+0x04]
    W32(c.esp + 0x24u, c.edx);  // 00467546 mov [esp+0x24], edx
    c.eax = R32(c.eax + 0x8u);  // 0046754A mov eax, [eax+0x08]
    c.edx = R32(0x921D04u);  // 0046754D mov edx, [0x00921D04]
    c.ecx = c.esp + 0x20u;  // 00467553 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00467557 push ecx
    W32(c.esp + 0x2Cu, c.eax);  // 00467558 mov [esp+0x2C], eax
    c.eax = R32(c.edx + 0x7F8u);  // 0046755C mov eax, [edx+0x7F8]
    Push(c, 0x420C0000u);  // 00467562 push 0x420C0000
    Push(c, c.eax);  // 00467567 push eax
    CallAt(c, R32(0x922558u), 0x0046756E);  // 00467568 call [0x00922558]
    Push(c, 0x3E99999Au);  // 0046756E push 0x3E99999A
    CallAt(c, 0x0011E4F0, 0x00467578);  // 00467573 call 0x0011E4F0
    c.ecx = R32(0x921D04u);  // 00467578 mov ecx, [0x00921D04]
    c.edx = R32(c.ecx + 0x7F8u);  // 0046757E mov edx, [ecx+0x7F8]
    Push(c, c.edx);  // 00467584 push edx
    c.eax = c.esp + 0x40u;  // 00467585 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00467589 push eax
    CallAt(c, R32(0x922B20u), 0x00467590);  // 0046758A call [0x00922B20]
    c.ecx = R32(c.eax);  // 00467590 mov ecx, [eax]
    W32(c.esp + 0x38u, c.ecx);  // 00467592 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x4u);  // 00467596 mov edx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.edx);  // 00467599 mov [esp+0x3C], edx
    c.eax = R32(c.eax + 0x8u);  // 0046759D mov eax, [eax+0x08]
    c.edx = R32(0x921D04u);  // 004675A0 mov edx, [0x00921D04]
    c.ecx = c.esp + 0x38u;  // 004675A6 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 004675AA push ecx
    W32(c.esp + 0x44u, c.eax);  // 004675AB mov [esp+0x44], eax
    c.eax = R32(c.edx + 0x7F8u);  // 004675AF mov eax, [edx+0x7F8]
    Push(c, 0x420C0000u);  // 004675B5 push 0x420C0000
    Push(c, c.eax);  // 004675BA push eax
    CallAt(c, R32(0x922558u), 0x004675C1);  // 004675BB call [0x00922558]
    c.esp = c.esp + 0x44u;  // 004675C1 add esp, 0x44
    c.esp = c.esp + 0x18u;  // 004675C4 add esp, 0x18
    return Ret(c);  // 004675C7 ret
}

// BroLvl_oran_SpawnSquadMember_WaitLoop_470CCA (00470CCA): a piece of BroLvl_oran_SpawnSquadMember (+0x61A); the texts flakvierling_guy_, finished spawning; calls ScrString_AppendInt, ScriptString_Copy, ScriptString_Release, Scr_Wait, ScrWait_NotifyName, Mission_Call1580A0_Undef, BroScr_WaitTillNotify08D272E5; the script interface's 0x922214, 0x922520, 0x922C1C, 0x922D14; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_SpawnSquadMember_WaitLoop_470CCA(X86Context& c) {
    c.ebx = c.ebx;  // 00470CCA lea ebx, [ebx]
loc_00470CD0:
    c.esi = R32(0x922E84u);  // 00470CD0 mov esi, [0x00922E84]
    Push(c, c.esi);  // 00470CD6 push esi
    CallAt(c, R32(0x922214u), 0x00470CDD);  // 00470CD7 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00470CDD add esp, 0x04
    if (c.eax != 0) goto loc_00470D45;  // 00470CE2 jnz 0x00470D45
loc_00470CE4:
    Push(c, 0x0u);  // 00470CE4 push 0x00
    Push(c, c.ebp);  // 00470CE6 push ebp
    CallAt(c, R32(0x922520u), 0x00470CED);  // 00470CE7 call [0x00922520]
    Push(c, c.edi);  // 00470CED push edi
    c.esi = c.eax;  // 00470CEE mov esi, eax
    c.eax = c.esp + 0x24u;  // 00470CF0 lea eax, [esp+0x24]
    Push(c, 0x7F96F0u);  // 00470CF4 push 0x7F96F0
    Push(c, c.eax);  // 00470CF9 push eax
    CallAt(c, 0x0011A7D0, 0x00470CFF);  // 00470CFA call 0x0011A7D0
    c.esp = c.esp + 0x10u;  // 00470CFF add esp, 0x10
    c.ecx = c.esp;  // 00470D02 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00470D04 mov [esp+0x18], esp
    Push(c, c.eax);  // 00470D08 push eax
    W32(c.esp + 0x2Cu, c.ebx);  // 00470D09 mov [esp+0x2C], ebx
    CallAt(c, 0x0011D5E0, 0x00470D12);  // 00470D0D call 0x0011D5E0
    Push(c, c.esi);  // 00470D12 push esi
    CallAt(c, R32(0x922C1Cu), 0x00470D19);  // 00470D13 call [0x00922C1C]
    c.esp = c.esp + 0x8u;  // 00470D19 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00470D1C lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 00470D20 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00470D2D);  // 00470D28 call 0x0011D640
    Push(c, 0x3D4CCCCDu);  // 00470D2D push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00470D37);  // 00470D32 call 0x0011E4F0
    Push(c, c.esi);  // 00470D37 push esi
    CallAt(c, R32(0x922214u), 0x00470D3E);  // 00470D38 call [0x00922214]
    c.esp = c.esp + 0x8u;  // 00470D3E add esp, 0x08
    if (c.eax == 0) goto loc_00470CE4;  // 00470D43 jz 0x00470CE4
loc_00470D45:
    Push(c, c.esi);  // 00470D45 push esi
    CallAt(c, R32(0x922214u), 0x00470D4C);  // 00470D46 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00470D4C add esp, 0x04
    if (c.eax != 0) {  // 00470D51 jz 0x00470DA2
        Push(c, 0x7F6000u);  // 00470D53 push 0x7F6000
        Push(c, c.ecx);  // 00470D58 push ecx
        c.eax = c.esp;  // 00470D59 mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00470D5B mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 00470D5F mov [eax], esi
        CallAt(c, 0x0011E750, 0x00470D66);  // 00470D61 call 0x0011E750
        Push(c, c.ebx);  // 00470D66 push ebx
        Push(c, c.esi);  // 00470D67 push esi
        CallAt(c, R32(0x922D14u), 0x00470D6E);  // 00470D68 call [0x00922D14]
        c.esp = c.esp + 0xCu;  // 00470D6E add esp, 0x0C
        c.eax = c.esp;  // 00470D71 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00470D73 mov [esp+0x18], esp
        Push(c, c.ecx);  // 00470D77 push ecx
        W32(c.eax, c.esi);  // 00470D78 mov [eax], esi
        c.ecx = R32(c.esp + 0x18u);  // 00470D7A mov ecx, [esp+0x18]
        c.eax = c.esp;  // 00470D7E mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 00470D80 mov [esp+0x1C], esp
        W32(c.eax, c.ecx);  // 00470D84 mov [eax], ecx
        CallAt(c, 0x00159DE0, 0x00470D8B);  // 00470D86 call 0x00159DE0
        c.edx = R32(c.esp + 0x18u);  // 00470D8B mov edx, [esp+0x18]
        c.esp = c.esp + 0x4u;  // 00470D8F add esp, 0x04
        c.eax = c.esp;  // 00470D92 mov eax, esp
        W32(c.esp + 0x18u, c.esp);  // 00470D94 mov [esp+0x18], esp
        W32(c.eax, c.edx);  // 00470D98 mov [eax], edx
        CallAt(c, 0x00120630, 0x00470D9F);  // 00470D9A call 0x00120630
        c.esp = c.esp + 0x4u;  // 00470D9F add esp, 0x04
    }
    Push(c, 0x3D4CCCCDu);  // 00470DA2 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00470DAC);  // 00470DA7 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00470DAC add esp, 0x04
    goto loc_00470CD0;  // 00470DAF jmp 0x00470CD0
}

// BroLvl_oran_WaitTillLoop_471060 (00471060): a piece of FUN_00470fe0 (+0x80); calls ScrHandle_GetString2B48, ScriptString_Release, Scr_CallThread_ent_hash_ORAN, Scr_WaitTill, Scr_Wait; the script interface's 0x922188, 0x9221C4, 0x922364; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitTillLoop_471060(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00471060 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00471066 push 0xFFFFFFFF
    Push(c, 0x33FC8Bu);  // 00471068 push 0x33FC8B
    Push(c, c.eax);  // 0047106D push eax
    W32(c.fs_base, c.esp);  // 0047106E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00471075 sub esp, 0x08
    Push(c, c.ebx);  // 00471078 push ebx
    Push(c, c.esi);  // 00471079 push esi
    Push(c, c.edi);  // 0047107A push edi
    c.edi = R32(c.esp + 0x24u);  // 0047107B mov edi, [esp+0x24]
    Push(c, 0x4DD11434u);  // 0047107F push 0x4DD11434
    Push(c, c.edi);  // 00471084 push edi
    CallAt(c, R32(0x922188u), 0x0047108B);  // 00471085 call [0x00922188]
    c.ecx = R32(c.esp + 0x30u);  // 0047108B mov ecx, [esp+0x30]
    c.eax = R32(0x922EB4u);  // 0047108F mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00471094 add esp, 0x08
    if (c.ecx == c.eax) goto loc_004710B8;  // 00471099 jz 0x004710B8
    c.eax = R32(0x921D04u);  // 0047109B mov eax, [0x00921D04]
    if (c.eax != 0) {  // 004710A2 jz 0x004710A9
        c.eax = c.eax + 0x4u;  // 004710A4 add eax, 0x04
        goto loc_004710AB;  // 004710A7 jmp 0x004710AB
    }
    c.eax = 0u;  // 004710A9 xor eax, eax
loc_004710AB:
    c.eax = R32(c.eax);  // 004710AB mov eax, [eax]
    Push(c, c.ecx);  // 004710AD push ecx
    Push(c, c.eax);  // 004710AE push eax
    CallAt(c, R32(0x922188u), 0x004710B5);  // 004710AF call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004710B5 add esp, 0x08
loc_004710B8:
    c.eax = c.esp + 0xCu;  // 004710B8 lea eax, [esp+0x0C]
    Push(c, c.eax);  // 004710BC push eax
    c.ecx = c.esp + 0x28u;  // 004710BD lea ecx, [esp+0x28]
    CallAt(c, 0x00119E50, 0x004710C6);  // 004710C1 call 0x00119E50
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0xCu;  // 004710C9 lea ecx, [esp+0x0C]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 004710CD setnz bl
    CallAt(c, 0x0011D640, 0x004710D5);  // 004710D0 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 004710D7 jz 0x0047113A
        c.ecx = c.esp + 0x10u;  // 004710D9 lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 004710DD push ecx
        c.ecx = c.esp + 0x28u;  // 004710DE lea ecx, [esp+0x28]
        CallAt(c, 0x00119E50, 0x004710E7);  // 004710E2 call 0x00119E50
        Push(c, 0x0u);  // 004710E7 push 0x00
        Push(c, 0x0u);  // 004710E9 push 0x00
        Push(c, 0x0u);  // 004710EB push 0x00
        Push(c, 0xD786B4Cu);  // 004710ED push 0xD786B4C
        Push(c, c.eax);  // 004710F2 push eax
        W32(c.esp + 0x30u, 0x0u);  // 004710F3 mov dword ptr [esp+0x30], 0x00
        CallAt(c, R32(0x9221C4u), 0x00471101);  // 004710FB call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 00471101 add esp, 0x14
        c.ecx = c.esp + 0x10u;  // 00471104 lea ecx, [esp+0x10]
        c.esi = c.eax;  // 00471108 mov esi, eax
        W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 0047110A mov dword ptr [esp+0x1C], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00471117);  // 00471112 call 0x0011D640
        c.edx = c.esp + 0x28u;  // 00471117 lea edx, [esp+0x28]
        Push(c, c.edx);  // 0047111B push edx
        Push(c, c.ecx);  // 0047111C push ecx
        c.eax = c.esp;  // 0047111D mov eax, esp
        W32(c.esp + 0x2Cu, c.esp);  // 0047111F mov [esp+0x2C], esp
        Push(c, 0x46B2A0u);  // 00471123 push 0x46B2A0
        Push(c, 0x0u);  // 00471128 push 0x00
        Push(c, 0x0u);  // 0047112A push 0x00
        Push(c, 0x0u);  // 0047112C push 0x00
        Push(c, 0x0u);  // 0047112E push 0x00
        W32(c.eax, c.esi);  // 00471130 mov [eax], esi
        CallAt(c, 0x004B08E0, 0x00471137);  // 00471132 call 0x004B08E0
        c.esp = c.esp + 0x1Cu;  // 00471137 add esp, 0x1C
    }
    c.esi = 0xE2A210CFu;  // 0047113A mov esi, 0xE2A210CF
loc_00471140:
    Push(c, c.esi);  // 00471140 push esi
    Push(c, c.ecx);  // 00471141 push ecx
    c.eax = c.esp;  // 00471142 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00471144 mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00471148 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0047114F);  // 0047114A call 0x0011E570
    Push(c, 0x7A0CFE34u);  // 0047114F push 0x7A0CFE34
    CallAt(c, R32(0x922364u), 0x0047115A);  // 00471154 call [0x00922364]
    Push(c, 0x3F800000u);  // 0047115A push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00471164);  // 0047115F call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00471164 add esp, 0x10
    goto loc_00471140;  // 00471167 jmp 0x00471140
}

// BroLvl_oran_RunOn_473790 (00473790): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free, ScriptString_Release; an SEH frame
void BroLvl_oran_RunOn_473790(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00473790 push 0xFFFFFFFF
    Push(c, 0x33FF0Au);  // 00473792 push 0x33FF0A
    c.eax = R32(c.fs_base);  // 00473797 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0047379D push eax
    W32(c.fs_base, c.esp);  // 0047379E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004737A5 sub esp, 0x0C
    Push(c, c.ebx);  // 004737A8 push ebx
    Push(c, c.esi);  // 004737A9 push esi
    Push(c, c.edi);  // 004737AA push edi
    c.ebx = 0u;  // 004737AB xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 004737AD mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 004737B1 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 004737B5 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 004737B9 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 004737BD push 0x04
    Push(c, 0x1u);  // 004737BF push 0x01
    c.ecx = c.esp + 0x14u;  // 004737C1 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 004737C5 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x004737CF);  // 004737CA call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 004737CF mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 004737D3 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 004737D7 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 004737DB push ecx
    W32(c.edi, c.esi);  // 004737DC mov [edi], esi
    c.ecx = R32(0x922E84u);  // 004737DE mov ecx, [0x00922E84]
    c.eax = c.esp;  // 004737E4 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 004737E6 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 004737EA push ecx
    W32(c.eax, c.ecx);  // 004737EB mov [eax], ecx
    c.eax = c.esp;  // 004737ED mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 004737EF mov [esp+0x30], esp
    Push(c, c.ecx);  // 004737F3 push ecx
    W32(c.eax, c.edx);  // 004737F4 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 004737F6 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 004737FA mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 004737FC mov [esp+0x34], esp
    Push(c, c.eax);  // 00473800 push eax
    CallAt(c, 0x0011D5E0, 0x00473806);  // 00473801 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00473806 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 0047380A push ecx
    c.esp = c.esp - 0xCu;  // 0047380B sub esp, 0x0C
    c.ecx = c.esp;  // 0047380E mov ecx, esp
    c.edx = c.esp + 0x28u;  // 00473810 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 00473814 mov [esp+0x50], esp
    Push(c, c.edx);  // 00473818 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 00473819 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 0047381E mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 00473820 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 00473823 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0047382B);  // 00473826 call 0x0045C270
    Push(c, c.ecx);  // 0047382B push ecx
    c.eax = c.esp;  // 0047382C mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0047382E mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00473832 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 00473834 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x0047383E);  // 00473839 call 0x0016CF80
    Push(c, c.edi);  // 0047383E push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0047383F mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x00473848);  // 00473843 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 00473848 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 0047384B lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0047384F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0047385C);  // 00473857 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 0047385C mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 00473860 pop edi
    c.esi = Pop(c);  // 00473861 pop esi
    W32(c.fs_base, c.ecx);  // 00473862 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00473869 pop ebx
    c.esp = c.esp + 0x18u;  // 0047386A add esp, 0x18
    return Ret(c);  // 0047386D ret
}

// BroLvl_oran_Cleanup_Window_Shooters_WaitTill_4785D0 (004785D0): a piece of Bro_oran_event3__Cleanup_Window_Shooters (+0x190); the texts targetname, node_event4_hanger1_moveup_0_0; calls Scr_WaitTill, ScriptString_FromText, DynArray_Resize, ScriptString_Release; the script interface's 0x922188, 0x9221CC, 0x922688; an SEH frame
void BroLvl_oran_Cleanup_Window_Shooters_WaitTill_4785D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 004785D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 004785D6 push 0xFFFFFFFF
    Push(c, 0x340430u);  // 004785D8 push 0x340430
    Push(c, c.eax);  // 004785DD push eax
    c.eax = R32(0x921D04u);  // 004785DE mov eax, [0x00921D04]
    W32(c.fs_base, c.esp);  // 004785E3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 004785EA sub esp, 0x0C
    ua = c.eax;
    Push(c, c.esi);  // 004785EF push esi
    if (ua != 0) {  // 004785F0 jz 0x004785F7
        c.eax = c.eax + 0x4u;  // 004785F2 add eax, 0x04
        goto loc_004785F9;  // 004785F5 jmp 0x004785F9
    }
    c.eax = 0u;  // 004785F7 xor eax, eax
loc_004785F9:
    c.eax = R32(c.eax);  // 004785F9 mov eax, [eax]
    Push(c, 0x68B80268u);  // 004785FB push 0x68B80268
    Push(c, c.eax);  // 00478600 push eax
    CallAt(c, R32(0x922188u), 0x00478607);  // 00478601 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00478607 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 0047860A mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0047860F push eax
    Push(c, c.ecx);  // 00478610 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 00478611 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 00478615 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00478617 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0047861B mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00478622);  // 0047861D call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00478622 add esp, 0x08
    Push(c, 0x82DDA8u);  // 00478625 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 0047862A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00478633);  // 0047862E call 0x0011EB50
    Push(c, 0x7F9ED8u);  // 00478633 push 0x7F9ED8
    c.ecx = c.esp + 0x8u;  // 00478638 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0x0u);  // 0047863C mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x00478649);  // 00478644 call 0x0011EB50
    Push(c, 0x0u);  // 00478649 push 0x00
    Push(c, 0x0u);  // 0047864B push 0x00
    c.edx = c.esp + 0x10u;  // 0047864D lea edx, [esp+0x10]
    Push(c, c.edx);  // 00478651 push edx
    c.eax = c.esp + 0x10u;  // 00478652 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00478656 push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 00478657 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9221CCu), 0x00478662);  // 0047865C call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00478662 add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp + 0x20u, c.eax);  // 00478668 mov [esp+0x20], eax
    if (ua == ub) {  // 0047866C jnz 0x00478676
        W32(c.esp + 0x20u, 0x0u);  // 0047866E mov dword ptr [esp+0x20], 0x00
    }
    c.esi = R32(0x921D04u);  // 00478676 mov esi, [0x00921D04]
    c.eax = R32(c.esi + 0x8D0u);  // 0047867C mov eax, [esi+0x8D0]
    c.esi = c.esi + 0x8C8u;  // 00478682 add esi, 0x8C8
    if (int32_t(c.eax) == 0) {  // 0047868A jnbe 0x00478697
        Push(c, 0x4u);  // 0047868C push 0x04
        Push(c, 0x1u);  // 0047868E push 0x01
        c.ecx = c.esi;  // 00478690 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00478697);  // 00478692 call 0x00015A90
    }
    c.esi = R32(c.esi);  // 00478697 mov esi, [esi]
    c.esi = R32(c.esi);  // 00478699 mov esi, [esi]
    c.ecx = c.esp + 0x20u;  // 0047869B lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0047869F push ecx
    Push(c, c.esi);  // 004786A0 push esi
    CallAt(c, R32(0x922688u), 0x004786A7);  // 004786A1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 004786A7 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 004786AA lea ecx, [esp+0x04]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 004786AE mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x004786B8);  // 004786B3 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 004786B8 lea ecx, [esp+0x08]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 004786BC mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004786C9);  // 004786C4 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 004786C9 mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 004786CD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004786D4 pop esi
    c.esp = c.esp + 0x18u;  // 004786D5 add esp, 0x18
    return Ret(c);  // 004786D8 ret
}

// BroLvl_oran_HawkinsYellin_RunOnLoop_478EA0 (00478EA0): the texts undefined, end, finished, yellin, ORA_E04L09_HAW_PrivateGet; calls ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_SetText, ScriptString_Equals, ScriptString_FromText, BroLvl_oran_Call_474FA0, ScriptString_Release; a loop; an SEH frame
void BroLvl_oran_HawkinsYellin_RunOnLoop_478EA0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00478EA0 push 0xFFFFFFFF
    Push(c, 0x3404BAu);  // 00478EA2 push 0x3404BA
    c.eax = R32(c.fs_base);  // 00478EA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00478EAD push eax
    W32(c.fs_base, c.esp);  // 00478EAE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00478EB5 push ecx
    Push(c, c.esi);  // 00478EB6 push esi
    Push(c, c.edi);  // 00478EB7 push edi
    Push(c, 0x0u);  // 00478EB8 push 0x00
    c.ecx = c.esp + 0xCu;  // 00478EBA lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x00478EC3);  // 00478EBE call 0x0011D5D0
    c.esi = R32(c.esp + 0x20u);  // 00478EC3 mov esi, [esp+0x20]
    c.edi = R32(c.esp + 0x1Cu);  // 00478EC7 mov edi, [esp+0x1C]
    W32(c.esp + 0x14u, 0x0u);  // 00478ECB mov dword ptr [esp+0x14], 0x00
loc_00478ED3:
    c.eax = c.esp + 0x8u;  // 00478ED3 lea eax, [esp+0x08]
    Push(c, c.eax);  // 00478ED7 push eax
    Push(c, c.esi);  // 00478ED8 push esi
    Push(c, c.ecx);  // 00478ED9 push ecx
    c.eax = c.esp;  // 00478EDA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 00478EDC mov [esp+0x2C], esp
    W32(c.eax, c.edi);  // 00478EE0 mov [eax], edi
    CallAt(c, 0x004B14F0, 0x00478EE7);  // 00478EE2 call 0x004B14F0
    c.eax = R32(c.esp + 0x14u);  // 00478EE7 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 00478EEB add esp, 0x0C
    if (c.eax == 0) {  // 00478EF0 jnz 0x00478F00
        Push(c, 0x7F9E88u);  // 00478EF2 push 0x7F9E88
        c.ecx = c.esp + 0xCu;  // 00478EF7 lea ecx, [esp+0x0C]
        CallAt(c, 0x0011DD20, 0x00478F00);  // 00478EFB call 0x0011DD20
    }
    c.ecx = c.esp + 0x8u;  // 00478F00 lea ecx, [esp+0x08]
    Push(c, 0x832B28u);  // 00478F04 push 0x832B28
    Push(c, c.ecx);  // 00478F09 push ecx
    CallAt(c, 0x0011D7C0, 0x00478F0F);  // 00478F0A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00478F0F add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00478F8F;  // 00478F14 jnz 0x00478F8F
    c.edx = c.esp + 0x8u;  // 00478F16 lea edx, [esp+0x08]
    Push(c, 0x7F9E7Cu);  // 00478F1A push 0x7F9E7C
    Push(c, c.edx);  // 00478F1F push edx
    CallAt(c, 0x0011D7C0, 0x00478F25);  // 00478F20 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00478F25 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00478F8F;  // 00478F2A jnz 0x00478F8F
    c.eax = c.esp + 0x8u;  // 00478F2C lea eax, [esp+0x08]
    Push(c, 0x7F9E88u);  // 00478F30 push 0x7F9E88
    Push(c, c.eax);  // 00478F35 push eax
    CallAt(c, 0x0011D7C0, 0x00478F3B);  // 00478F36 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00478F3B add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_00478F8F;  // 00478F40 jnz 0x00478F8F
    c.ecx = c.esp + 0x8u;  // 00478F42 lea ecx, [esp+0x08]
    Push(c, 0x7FA060u);  // 00478F46 push 0x7FA060
    Push(c, c.ecx);  // 00478F4B push ecx
    CallAt(c, 0x0011D7C0, 0x00478F51);  // 00478F4C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00478F51 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00478ED3;  // 00478F56 jz 0x00478ED3
    Push(c, c.ecx);  // 00478F5C push ecx
    c.ecx = c.esp;  // 00478F5D mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00478F5F mov [esp+0x24], esp
    Push(c, 0x7FA044u);  // 00478F63 push 0x7FA044
    CallAt(c, 0x0011EB50, 0x00478F6D);  // 00478F68 call 0x0011EB50
    c.edx = R32(0x921D04u);  // 00478F6D mov edx, [0x00921D04]
    Push(c, c.ecx);  // 00478F73 push ecx
    c.ecx = R32(c.edx + 0x85Cu);  // 00478F74 mov ecx, [edx+0x85C]
    c.eax = c.esp;  // 00478F7A mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00478F7C mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 00478F80 mov [eax], ecx
    CallAt(c, 0x00474FA0, 0x00478F87);  // 00478F82 call 0x00474FA0
    c.esp = c.esp + 0x8u;  // 00478F87 add esp, 0x08
    goto loc_00478ED3;  // 00478F8A jmp 0x00478ED3
loc_00478F8F:
    c.ecx = c.esp + 0x8u;  // 00478F8F lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00478F93 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00478FA0);  // 00478F9B call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 00478FA0 mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 00478FA4 pop edi
    W32(c.fs_base, c.ecx);  // 00478FA5 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00478FAC pop esi
    c.esp = c.esp + 0x10u;  // 00478FAD add esp, 0x10
    return Ret(c);  // 00478FB0 ret
}

// BroLvl_oran_HangarDismountDenley_WaitTill_480DE0 (00480DE0): the texts convoy2, targetname, hanger_dismount_denley; calls ScriptString_FromText, BroLvl_oran_FindVehicleByTargetname, BroLvl_oran_UnloadPassenger, Scr_WaitTill, ScriptString_Release; the script interface's 0x922DF4, 0x9221CC, 0x922688; an SEH frame
void BroLvl_oran_HangarDismountDenley_WaitTill_480DE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00480DE0 push 0xFFFFFFFF
    Push(c, 0x340BE0u);  // 00480DE2 push 0x340BE0
    c.eax = R32(c.fs_base);  // 00480DE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00480DED push eax
    W32(c.fs_base, c.esp);  // 00480DEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 00480DF5 sub esp, 0x14
    Push(c, c.ecx);  // 00480DF8 push ecx
    c.ecx = c.esp;  // 00480DF9 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00480DFB mov [esp+0x10], esp
    Push(c, 0x7FA264u);  // 00480DFF push 0x7FA264
    CallAt(c, 0x0011EB50, 0x00480E09);  // 00480E04 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00480E09 lea eax, [esp+0x10]
    Push(c, c.eax);  // 00480E0D push eax
    CallAt(c, 0x0047CCC0, 0x00480E13);  // 00480E0E call 0x0047CCC0
    c.esp = c.esp + 0x4u;  // 00480E13 add esp, 0x04
    c.eax = c.esp;  // 00480E16 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00480E18 mov [esp+0x14], esp
    Push(c, c.ecx);  // 00480E1C push ecx
    c.ecx = R32(c.esp + 0x14u);  // 00480E1D mov ecx, [esp+0x14]
    W32(c.eax, 0x3u);  // 00480E21 mov dword ptr [eax], 0x03
    c.eax = c.esp;  // 00480E27 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00480E29 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00480E2D mov [eax], ecx
    CallAt(c, 0x0047ACE0, 0x00480E34);  // 00480E2F call 0x0047ACE0
    c.edx = R32(0x921D04u);  // 00480E34 mov edx, [0x00921D04]
    c.esp = c.esp + 0x8u;  // 00480E3A add esp, 0x08
    c.eax = 0x996A3647u;  // 00480E3D mov eax, 0x996A3647
    Push(c, c.eax);  // 00480E42 push eax
    Push(c, c.ecx);  // 00480E43 push ecx
    c.ecx = R32(c.edx + 0x948u);  // 00480E44 mov ecx, [edx+0x948]
    c.eax = c.esp;  // 00480E4A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00480E4C mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 00480E50 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00480E57);  // 00480E52 call 0x0011E570
    c.edx = R32(0x921D04u);  // 00480E57 mov edx, [0x00921D04]
    c.eax = R32(c.edx + 0x948u);  // 00480E5D mov eax, [edx+0x948]
    Push(c, 0x41800000u);  // 00480E63 push 0x41800000
    Push(c, c.eax);  // 00480E68 push eax
    CallAt(c, R32(0x922DF4u), 0x00480E6F);  // 00480E69 call [0x00922DF4]
    c.esp = c.esp + 0x10u;  // 00480E6F add esp, 0x10
    Push(c, 0x82DDA8u);  // 00480E72 push 0x82DDA8
    c.ecx = c.esp + 0xCu;  // 00480E77 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x00480E80);  // 00480E7B call 0x0011EB50
    Push(c, 0x7FA610u);  // 00480E80 push 0x7FA610
    c.ecx = c.esp + 0x8u;  // 00480E85 lea ecx, [esp+0x08]
    W32(c.esp + 0x20u, 0x0u);  // 00480E89 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011EB50, 0x00480E96);  // 00480E91 call 0x0011EB50
    Push(c, 0x0u);  // 00480E96 push 0x00
    Push(c, 0x0u);  // 00480E98 push 0x00
    c.ecx = c.esp + 0x10u;  // 00480E9A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00480E9E push ecx
    c.edx = c.esp + 0x10u;  // 00480E9F lea edx, [esp+0x10]
    Push(c, c.edx);  // 00480EA3 push edx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 00480EA4 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221CCu), 0x00480EAF);  // 00480EA9 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 00480EAF add esp, 0x10
    ua = c.eax; ub = 0xFFFFFFFFu;
    W32(c.esp, c.eax);  // 00480EB5 mov [esp], eax
    if (ua == ub) {  // 00480EB8 jnz 0x00480EC1
        W32(c.esp, 0x0u);  // 00480EBA mov dword ptr [esp], 0x00
    }
    c.eax = R32(0x921D04u);  // 00480EC1 mov eax, [0x00921D04]
    c.eax = R32(c.eax + 0x948u);  // 00480EC6 mov eax, [eax+0x948]
    c.ecx = c.esp;  // 00480ECC lea ecx, [esp]
    Push(c, c.ecx);  // 00480ECF push ecx
    Push(c, c.eax);  // 00480ED0 push eax
    CallAt(c, R32(0x922688u), 0x00480ED7);  // 00480ED1 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 00480ED7 add esp, 0x08
    c.ecx = c.esp + 0x4u;  // 00480EDA lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x0u));  // 00480EDE mov byte ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011D640, 0x00480EE8);  // 00480EE3 call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 00480EE8 lea ecx, [esp+0x08]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 00480EEC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00480EF9);  // 00480EF4 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 00480EF9 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 00480EFD mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 00480F04 add esp, 0x20
    return Ret(c);  // 00480F07 ret
}

// BroLvl_oran_WaitLoop_481E70 (00481E70): calls ScrField_Default_65637EE2, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, BroLvl_oran_PlaneTurretFire, BroLvl_oran_PlaneStrafeImpacts, Scr_Wait; the script interface's 0x9221A0, 0x92219C, 0x922188; a loop; no return of its own (runs on or jumps on)
void BroLvl_oran_WaitLoop_481E70(X86Context& c) {
    Push(c, c.esi);  // 00481E70 push esi
    c.esi = R32(c.esp + 0x8u);  // 00481E71 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00481E75 push edi
    Push(c, c.ecx);  // 00481E76 push ecx
    c.eax = c.esp;  // 00481E77 mov eax, esp
    W32(c.eax, c.esi);  // 00481E79 mov [eax], esi
    CallAt(c, 0x0012AE70, 0x00481E80);  // 00481E7B call 0x0012AE70
    c.eax = R32(c.eax);  // 00481E80 mov eax, [eax]
    Push(c, c.eax);  // 00481E82 push eax
    CallAt(c, R32(0x9221A0u), 0x00481E89);  // 00481E83 call [0x009221A0]
    c.esp = c.esp + 0x4u;  // 00481E89 add esp, 0x04
    c.eax = c.esp;  // 00481E8C mov eax, esp
    W32(c.eax, c.esi);  // 00481E8E mov [eax], esi
    CallAt(c, 0x0012AE70, 0x00481E95);  // 00481E90 call 0x0012AE70
    c.edi = c.eax;  // 00481E95 mov edi, eax
    CallAt(c, R32(0x92219Cu), 0x00481E9D);  // 00481E97 call [0x0092219C]
    Push(c, 0x6730AE8u);  // 00481E9D push 0x6730AE8
    Push(c, c.esi);  // 00481EA2 push esi
    W32(c.edi, c.eax);  // 00481EA3 mov [edi], eax
    CallAt(c, R32(0x922188u), 0x00481EAB);  // 00481EA5 call [0x00922188]
    Push(c, 0xD379F522u);  // 00481EAB push 0xD379F522
    Push(c, c.esi);  // 00481EB0 push esi
    CallAt(c, R32(0x922188u), 0x00481EB7);  // 00481EB1 call [0x00922188]
    Push(c, 0xB8155170u);  // 00481EB7 push 0xB8155170
    Push(c, c.esi);  // 00481EBC push esi
    CallAt(c, R32(0x922188u), 0x00481EC3);  // 00481EBD call [0x00922188]
    Push(c, c.esi);  // 00481EC3 push esi
    CallAt(c, 0x0011DB20, 0x00481EC9);  // 00481EC4 call 0x0011DB20
    c.edi = c.eax;  // 00481EC9 mov edi, eax
    c.esp = c.esp + 0x20u;  // 00481ECB add esp, 0x20
    if (c.edi == 0) {  // 00481ED0 jnz 0x00481ED7
        c.edi = 0x922E94u;  // 00481ED2 mov edi, 0x922E94
    }
    Push(c, 0xE3889522u);  // 00481ED7 push 0xE3889522
    c.ecx = c.edi;  // 00481EDC mov ecx, edi
    CallAt(c, 0x0011DB70, 0x00481EE3);  // 00481EDE call 0x0011DB70
    if (c.eax == 0) {  // 00481EE5 jnz 0x00481F02
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 00481EE7 mov cl, byte ptr [0x00922ED0]
        W8(c.esp + 0xCu, uint8_t((c.ecx & 0xFF)));  // 00481EED mov byte ptr [esp+0x0C], cl
        c.edx = R32(c.esp + 0xCu);  // 00481EF1 mov edx, [esp+0x0C]
        Push(c, c.edx);  // 00481EF5 push edx
        Push(c, 0xE3889522u);  // 00481EF6 push 0xE3889522
        c.ecx = c.edi;  // 00481EFB mov ecx, edi
        CallAt(c, 0x0011EA10, 0x00481F02);  // 00481EFD call 0x0011EA10
    }
    if (uint32_t(R8(c.eax)) == 0x0u) goto loc_00481F30;  // 00481F05 jz 0x00481F30
loc_00481F07:
    Push(c, c.ecx);  // 00481F07 push ecx
    c.eax = c.esp;  // 00481F08 mov eax, esp
    W32(c.eax, c.esi);  // 00481F0A mov [eax], esi
    CallAt(c, 0x00467690, 0x00481F11);  // 00481F0C call 0x00467690
    c.eax = c.esp;  // 00481F11 mov eax, esp
    W32(c.eax, c.esi);  // 00481F13 mov [eax], esi
    CallAt(c, 0x0047C3A0, 0x00481F1A);  // 00481F15 call 0x0047C3A0
    Push(c, 0x3D4CCCCDu);  // 00481F1A push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x00481F24);  // 00481F1F call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00481F24 add esp, 0x08
    goto loc_00481F07;  // 00481F27 jmp 0x00481F07
loc_00481F30:
    Push(c, c.ecx);  // 00481F30 push ecx
    c.eax = c.esp;  // 00481F31 mov eax, esp
    W32(c.eax, c.esi);  // 00481F33 mov [eax], esi
    CallAt(c, 0x00467690, 0x00481F3A);  // 00481F35 call 0x00467690
    Push(c, 0x3E19999Au);  // 00481F3A push 0x3E19999A
    CallAt(c, 0x0011E4F0, 0x00481F44);  // 00481F3F call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 00481F44 add esp, 0x08
    goto loc_00481F30;  // 00481F47 jmp 0x00481F30
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004674D0) { decomp::BroLvl_oran_Wait_4674D0(ctx); }
DECOMP_FUNC(00470CCA) { decomp::BroLvl_oran_SpawnSquadMember_WaitLoop_470CCA(ctx); }
DECOMP_FUNC(00471060) { decomp::BroLvl_oran_WaitTillLoop_471060(ctx); }
DECOMP_FUNC(00473790) { decomp::BroLvl_oran_RunOn_473790(ctx); }
DECOMP_FUNC(004785D0) { decomp::BroLvl_oran_Cleanup_Window_Shooters_WaitTill_4785D0(ctx); }
DECOMP_FUNC(00478EA0) { decomp::BroLvl_oran_HawkinsYellin_RunOnLoop_478EA0(ctx); }
DECOMP_FUNC(00480DE0) { decomp::BroLvl_oran_HangarDismountDenley_WaitTill_480DE0(ctx); }
DECOMP_FUNC(00481E70) { decomp::BroLvl_oran_WaitLoop_481E70(ctx); }
