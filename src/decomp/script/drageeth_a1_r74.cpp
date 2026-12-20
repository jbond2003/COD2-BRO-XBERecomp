// script / DRAGEETH mission section, agent 1 round 74: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_WaitNotify_7900C0 (007900C0): the texts Rocket A charge, flak88_exp; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release; the script interface's 0x9221DC, 0x922568; an SEH frame
void BroLvl_drageeth_WaitNotify_7900C0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007900C0 push 0xFFFFFFFF
    Push(c, 0x369BF7u);  // 007900C2 push 0x369BF7
    c.eax = R32(c.fs_base);  // 007900C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007900CD push eax
    W32(c.fs_base, c.esp);  // 007900CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007900D5 sub esp, 0x08
    Push(c, 0x822298u);  // 007900D8 push 0x822298
    Push(c, c.ecx);  // 007900DD push ecx
    c.ecx = R32(0x9220D8u);  // 007900DE mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x914u);  // 007900E4 mov edx, [ecx+0x914]
    c.eax = c.esp;  // 007900EA mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 007900EC mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 007900F0 mov [eax], edx
    CallAt(c, 0x0011E750, 0x007900F7);  // 007900F2 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 007900F7 add esp, 0x08
    Push(c, 0x814A80u);  // 007900FA push 0x814A80
    c.ecx = c.esp + 0x4u;  // 007900FF lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x00790108);  // 00790103 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 00790108 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x87Cu);  // 0079010D mov eax, [eax+0x87C]
    Push(c, 0x0u);  // 00790113 push 0x00
    Push(c, 0x0u);  // 00790115 push 0x00
    Push(c, 0x0u);  // 00790117 push 0x00
    c.ecx = c.esp + 0xCu;  // 00790119 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 0079011D push ecx
    Push(c, c.eax);  // 0079011E push eax
    W32(c.esp + 0x24u, 0x0u);  // 0079011F mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221DCu), 0x0079012D);  // 00790127 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0079012D add esp, 0x14
    c.ecx = c.esp;  // 00790130 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00790133 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00790140);  // 0079013B call 0x0011D640
    c.edx = R32(0x9220D8u);  // 00790140 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x87Cu);  // 00790146 mov eax, [edx+0x87C]
    Push(c, c.eax);  // 0079014C push eax
    CallAt(c, R32(0x922568u), 0x00790153);  // 0079014D call [0x00922568]
    c.ecx = R32(c.esp + 0xCu);  // 00790153 mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 00790157 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 0079015E add esp, 0x18
    return Ret(c);  // 00790161 ret
}

// BroLvl_drageeth_WaitLoop_7917B0 (007917B0): calls Scr_Wait; the script interface's 0x922188, 0x92261C; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_drageeth_WaitLoop_7917B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007917B0 push 0xFFFFFFFF
    Push(c, 0x369E57u);  // 007917B2 push 0x369E57
    c.eax = R32(c.fs_base);  // 007917B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007917BD push eax
    W32(c.fs_base, c.esp);  // 007917BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 007917C5 sub esp, 0x0C
    Push(c, c.esi);  // 007917C8 push esi
    c.esi = R32(c.esp + 0x24u);  // 007917C9 mov esi, [esp+0x24]
    Push(c, 0x6730AE8u);  // 007917CD push 0x6730AE8
    Push(c, c.esi);  // 007917D2 push esi
    W32(c.esp + 0x20u, 0x0u);  // 007917D3 mov dword ptr [esp+0x20], 0x00
    CallAt(c, R32(0x922188u), 0x007917E1);  // 007917DB call [0x00922188]
    c.ecx = R32(c.esp + 0x40u);  // 007917E1 mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 007917E5 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 007917EA add esp, 0x08
    if (c.ecx == c.eax) goto loc_00791810;  // 007917EF jz 0x00791810
    c.eax = R32(0x9220D8u);  // 007917F1 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007917F8 jz 0x007917FF
        c.eax = c.eax + 0x4u;  // 007917FA add eax, 0x04
        goto loc_00791801;  // 007917FD jmp 0x00791801
    }
    c.eax = 0u;  // 007917FF xor eax, eax
loc_00791801:
    c.eax = R32(c.eax);  // 00791801 mov eax, [eax]
    Push(c, c.ecx);  // 00791803 push ecx
    Push(c, c.eax);  // 00791804 push eax
    CallAt(c, R32(0x922188u), 0x0079180B);  // 00791805 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0079180B add esp, 0x08
    c.edi = c.edi;  // 0079180E mov edi, edi
loc_00791810:
    LoadSS(c, 0, R32(0x922EB8u));  // 00791810 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x28u;  // 00791818 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0079181C push eax
    c.ecx = c.esp + 0x8u;  // 0079181D lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00791821 push ecx
    Push(c, c.esi);  // 00791822 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00791823 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00791829 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0079182F movss [esp+0x18], xmm0
    CallAt(c, R32(0x92261Cu), 0x0079183B);  // 00791835 call [0x0092261C]
    Push(c, 0x3E800000u);  // 0079183B push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x00791845);  // 00791840 call 0x0011E4F0
    c.esp = c.esp + 0x10u;  // 00791845 add esp, 0x10
    goto loc_00791810;  // 00791848 jmp 0x00791810
}

// BroLvl_drageeth_Wait_792BE0 (00792BE0): the texts BG_Drag_Hot_Action, BG_Drag_Snow_int1; calls Scr_Wait, ScriptString_FromText, FUN_00792070, ScriptString_Release; the script interface's 0x922310; an SEH frame
void BroLvl_drageeth_Wait_792BE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00792BE0 push 0xFFFFFFFF
    Push(c, 0x369F51u);  // 00792BE2 push 0x369F51
    c.eax = R32(c.fs_base);  // 00792BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00792BED push eax
    W32(c.fs_base, c.esp);  // 00792BEE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00792BF5 sub esp, 0x08
    Push(c, 0x42680000u);  // 00792BF8 push 0x42680000
    CallAt(c, 0x0011E4F0, 0x00792C02);  // 00792BFD call 0x0011E4F0
    c.ecx = c.esp;  // 00792C02 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00792C04 mov [esp+0x08], esp
    Push(c, 0x8224E0u);  // 00792C08 push 0x8224E0
    CallAt(c, 0x0011EB50, 0x00792C12);  // 00792C0D call 0x0011EB50
    CallAt(c, 0x00792070, 0x00792C17);  // 00792C12 call 0x00792070
    c.eax = R32(0x9220D8u);  // 00792C17 mov eax, [0x009220D8]
    Push(c, 0x3DCCCCCDu);  // 00792C1C push 0x3DCCCCCD
    W32(c.eax + 0x8E0u, 0x0u);  // 00792C21 mov dword ptr [eax+0x8E0], 0x00
    CallAt(c, 0x0011E4F0, 0x00792C30);  // 00792C2B call 0x0011E4F0
    c.ecx = R32(0x9220D8u);  // 00792C30 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x150u);  // 00792C36 mov eax, [ecx+0x150]
    c.esp = c.esp + 0x8u;  // 00792C3C add esp, 0x08
    if (c.eax == 0x78EB2C76u) {  // 00792C44 jnz 0x00792C7E
        Push(c, 0x822498u);  // 00792C46 push 0x822498
        c.ecx = c.esp + 0x4u;  // 00792C4B lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x00792C54);  // 00792C4F call 0x0011EB50
        c.edx = c.esp;  // 00792C54 lea edx, [esp]
        Push(c, 0x3F800000u);  // 00792C57 push 0x3F800000
        Push(c, c.edx);  // 00792C5C push edx
        W32(c.esp + 0x18u, 0x0u);  // 00792C5D mov dword ptr [esp+0x18], 0x00
        CallAt(c, R32(0x922310u), 0x00792C6B);  // 00792C65 call [0x00922310]
        c.esp = c.esp + 0x8u;  // 00792C6B add esp, 0x08
        c.ecx = c.esp;  // 00792C6E lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00792C71 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x00792C7E);  // 00792C79 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x8u);  // 00792C7E mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 00792C82 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 00792C89 add esp, 0x14
    return Ret(c);  // 00792C8C ret
}

// BroLvl_drageeth_Wait_794DB0 (00794DB0): calls Scr_StartThread_ent_f_b_PROLOGUE, Scr_Wait; the script interface's 0x92250C, 0x922540
void BroLvl_drageeth_Wait_794DB0(X86Context& c) {
    Push(c, c.ecx);  // 00794DB0 push ecx
    c.eax = R32(0x9220D8u);  // 00794DB1 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00794DB8 jz 0x00794DBF
        c.eax = c.eax + 0x4u;  // 00794DBA add eax, 0x04
        goto loc_00794DC1;  // 00794DBD jmp 0x00794DC1
    }
    c.eax = 0u;  // 00794DBF xor eax, eax
loc_00794DC1:
    c.eax = R32(c.eax);  // 00794DC1 mov eax, [eax]
    c.ecx = c.esp + 0x3u;  // 00794DC3 lea ecx, [esp+0x03]
    Push(c, c.ecx);  // 00794DC7 push ecx
    c.edx = c.esp + 0x10u;  // 00794DC8 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00794DCC push edx
    Push(c, c.ecx);  // 00794DCD push ecx
    c.ecx = c.esp;  // 00794DCE mov ecx, esp
    Push(c, 0x148CE0u);  // 00794DD0 push 0x148CE0
    Push(c, 0x0u);  // 00794DD5 push 0x00
    Push(c, 0x0u);  // 00794DD7 push 0x00
    Push(c, 0x0u);  // 00794DD9 push 0x00
    Push(c, 0x0u);  // 00794DDB push 0x00
    W8(c.esp + 0x23u, uint8_t(0x0u));  // 00794DDD mov byte ptr [esp+0x23], 0x00
    W32(c.ecx, c.eax);  // 00794DE2 mov [ecx], eax
    CallAt(c, 0x0045B590, 0x00794DE9);  // 00794DE4 call 0x0045B590
    c.ecx = R32(c.esp + 0x2Cu);  // 00794DE9 mov ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00794DED push ecx
    CallAt(c, 0x0011E4F0, 0x00794DF3);  // 00794DEE call 0x0011E4F0
    c.edx = R32(0x9220ECu);  // 00794DF3 mov edx, [0x009220EC]
    Push(c, c.edx);  // 00794DF9 push edx
    CallAt(c, R32(0x92250Cu), 0x00794E00);  // 00794DFA call [0x0092250C]
    c.eax = R32(0x9220D8u);  // 00794E00 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x924u);  // 00794E05 mov ecx, [eax+0x924]
    Push(c, c.ecx);  // 00794E0B push ecx
    CallAt(c, R32(0x922540u), 0x00794E12);  // 00794E0C call [0x00922540]
    c.esp = c.esp + 0x30u;  // 00794E12 add esp, 0x30
    return Ret(c);  // 00794E15 ret
}

// BroLvl_drageeth_RunOn_795010 (00795010): calls ScriptString_Copy, BroLvl_drageeth_GetEntArrayFirst, Scr_CallThread_ent_i_i_KASSPASS, ScriptString_Release; an SEH frame
void BroLvl_drageeth_RunOn_795010(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00795010 push 0xFFFFFFFF
    Push(c, 0x36A21Fu);  // 00795012 push 0x36A21F
    c.eax = R32(c.fs_base);  // 00795017 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079501D push eax
    W32(c.fs_base, c.esp);  // 0079501E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 00795025 sub esp, 0x0C
    c.eax = R32(c.esp + 0x1Cu);  // 00795028 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x14u, 0x0u);  // 0079502E mov dword ptr [esp+0x14], 0x00
    if (ua != 0) {  // 00795036 jz 0x0079508A
        Push(c, c.ecx);  // 00795038 push ecx
        c.eax = c.esp + 0x20u;  // 00795039 lea eax, [esp+0x20]
        c.ecx = c.esp;  // 0079503D mov ecx, esp
        W32(c.esp + 0x8u, c.esp);  // 0079503F mov [esp+0x08], esp
        Push(c, c.eax);  // 00795043 push eax
        CallAt(c, 0x0011D5E0, 0x00795049);  // 00795044 call 0x0011D5E0
        c.ecx = c.esp + 0x8u;  // 00795049 lea ecx, [esp+0x08]
        Push(c, c.ecx);  // 0079504D push ecx
        CallAt(c, 0x007942F0, 0x00795053);  // 0079504E call 0x007942F0
        c.esp = c.esp + 0x8u;  // 00795053 add esp, 0x08
        c.edx = c.esp + 0x20u;  // 00795056 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0079505A push edx
        c.eax = c.esp + 0x4u;  // 0079505B lea eax, [esp+0x04]
        Push(c, c.eax);  // 0079505F push eax
        Push(c, c.ecx);  // 00795060 push ecx
        c.ecx = R32(c.esp + 0x10u);  // 00795061 mov ecx, [esp+0x10]
        c.eax = c.esp;  // 00795065 mov eax, esp
        W32(c.esp + 0x14u, c.esp);  // 00795067 mov [esp+0x14], esp
        Push(c, 0x792A10u);  // 0079506B push 0x792A10
        Push(c, 0x0u);  // 00795070 push 0x00
        Push(c, 0x0u);  // 00795072 push 0x00
        Push(c, 0x0u);  // 00795074 push 0x00
        Push(c, 0x0u);  // 00795076 push 0x00
        W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 00795078 mov dword ptr [esp+0x20], 0xFFFFFFFF
        W32(c.eax, c.ecx);  // 00795080 mov [eax], ecx
        CallAt(c, 0x0052CE50, 0x00795087);  // 00795082 call 0x0052CE50
        c.esp = c.esp + 0x20u;  // 00795087 add esp, 0x20
    }
    c.ecx = c.esp + 0x1Cu;  // 0079508A lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079508E mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079509B);  // 00795096 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0079509B mov ecx, [esp+0x0C]
    W32(c.fs_base, c.ecx);  // 0079509F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x18u;  // 007950A6 add esp, 0x18
    return Ret(c);  // 007950A9 ret
}

// BroLvl_drageeth_teeth_Event18V2Bombs_WaitTill_7971D0 (007971D0): a piece of BroLvl_dragons_teeth_Event18V2Bombs (+0x100); the texts delaney_finalnode; calls ScriptString_FromText, BroLvl_drageeth_GetNodeByTargetname, Scr_WaitTill; the script interface's 0x922DF4, 0x9223A0, 0x922688
void BroLvl_drageeth_teeth_Event18V2Bombs_WaitTill_7971D0(X86Context& c) {
    Push(c, c.ecx);  // 007971D0 push ecx
    c.eax = R32(0x9220D8u);  // 007971D1 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x914u);  // 007971D6 mov ecx, [eax+0x914]
    Push(c, 0x40A00000u);  // 007971DC push 0x40A00000
    Push(c, c.ecx);  // 007971E1 push ecx
    CallAt(c, R32(0x922DF4u), 0x007971E8);  // 007971E2 call [0x00922DF4]
    c.edx = R32(0x9220D8u);  // 007971E8 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 007971EE mov eax, [edx+0x914]
    Push(c, 0x0u);  // 007971F4 push 0x00
    Push(c, 0x1u);  // 007971F6 push 0x01
    Push(c, 0x1u);  // 007971F8 push 0x01
    Push(c, c.eax);  // 007971FA push eax
    CallAt(c, R32(0x9223A0u), 0x00797201);  // 007971FB call [0x009223A0]
    c.esp = c.esp + 0x14u;  // 00797201 add esp, 0x14
    c.ecx = c.esp;  // 00797204 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00797206 mov [esp+0x04], esp
    Push(c, 0x822770u);  // 0079720A push 0x822770
    CallAt(c, 0x0011EB50, 0x00797214);  // 0079720F call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00797214 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00797218 push eax
    CallAt(c, 0x00794360, 0x0079721E);  // 00797219 call 0x00794360
    c.ecx = R32(0x9220D8u);  // 0079721E mov ecx, [0x009220D8]
    c.ecx = R32(c.ecx + 0x914u);  // 00797224 mov ecx, [ecx+0x914]
    Push(c, c.eax);  // 0079722A push eax
    Push(c, c.ecx);  // 0079722B push ecx
    CallAt(c, R32(0x922688u), 0x00797232);  // 0079722C call [0x00922688]
    c.edx = R32(0x9220D8u);  // 00797232 mov edx, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 00797238 add esp, 0x10
    c.eax = 0x32304Cu;  // 0079723B mov eax, 0x32304C
    Push(c, c.eax);  // 00797240 push eax
    Push(c, c.ecx);  // 00797241 push ecx
    c.ecx = R32(c.edx + 0x914u);  // 00797242 mov ecx, [edx+0x914]
    c.eax = c.esp;  // 00797248 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 0079724A mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 0079724E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x00797255);  // 00797250 call 0x0011E570
    c.edx = R32(0x9220D8u);  // 00797255 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x914u);  // 0079725B mov eax, [edx+0x914]
    Push(c, 0x0u);  // 00797261 push 0x00
    Push(c, 0x0u);  // 00797263 push 0x00
    Push(c, 0x0u);  // 00797265 push 0x00
    Push(c, c.eax);  // 00797267 push eax
    CallAt(c, R32(0x9223A0u), 0x0079726E);  // 00797268 call [0x009223A0]
    c.esp = c.esp + 0x1Cu;  // 0079726E add esp, 0x1C
    return Ret(c);  // 00797271 ret
}

// BroLvl_drageeth_teeth_Event18V2Bombs_WaitTill_797330 (00797330): a piece of BroLvl_dragons_teeth_Event18V2Bombs (+0x260); the texts smith_finalnode; calls ScriptString_FromText, BroLvl_drageeth_GetNodeByTargetname, Scr_WaitTill; the script interface's 0x922DF4, 0x9223A0, 0x922688
void BroLvl_drageeth_teeth_Event18V2Bombs_WaitTill_797330(X86Context& c) {
    Push(c, c.ecx);  // 00797330 push ecx
    c.eax = R32(0x9220D8u);  // 00797331 mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x8D4u);  // 00797336 mov ecx, [eax+0x8D4]
    Push(c, 0x40A00000u);  // 0079733C push 0x40A00000
    Push(c, c.ecx);  // 00797341 push ecx
    CallAt(c, R32(0x922DF4u), 0x00797348);  // 00797342 call [0x00922DF4]
    c.edx = R32(0x9220D8u);  // 00797348 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8D4u);  // 0079734E mov eax, [edx+0x8D4]
    Push(c, 0x0u);  // 00797354 push 0x00
    Push(c, 0x1u);  // 00797356 push 0x01
    Push(c, 0x1u);  // 00797358 push 0x01
    Push(c, c.eax);  // 0079735A push eax
    CallAt(c, R32(0x9223A0u), 0x00797361);  // 0079735B call [0x009223A0]
    c.esp = c.esp + 0x14u;  // 00797361 add esp, 0x14
    c.ecx = c.esp;  // 00797364 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 00797366 mov [esp+0x04], esp
    Push(c, 0x822794u);  // 0079736A push 0x822794
    CallAt(c, 0x0011EB50, 0x00797374);  // 0079736F call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 00797374 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00797378 push eax
    CallAt(c, 0x00794360, 0x0079737E);  // 00797379 call 0x00794360
    c.ecx = R32(0x9220D8u);  // 0079737E mov ecx, [0x009220D8]
    c.ecx = R32(c.ecx + 0x8D4u);  // 00797384 mov ecx, [ecx+0x8D4]
    Push(c, c.eax);  // 0079738A push eax
    Push(c, c.ecx);  // 0079738B push ecx
    CallAt(c, R32(0x922688u), 0x00797392);  // 0079738C call [0x00922688]
    c.edx = R32(0x9220D8u);  // 00797392 mov edx, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 00797398 add esp, 0x10
    c.eax = 0x32304Cu;  // 0079739B mov eax, 0x32304C
    Push(c, c.eax);  // 007973A0 push eax
    Push(c, c.ecx);  // 007973A1 push ecx
    c.ecx = R32(c.edx + 0x8D4u);  // 007973A2 mov ecx, [edx+0x8D4]
    c.eax = c.esp;  // 007973A8 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 007973AA mov [esp+0x08], esp
    W32(c.eax, c.ecx);  // 007973AE mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007973B5);  // 007973B0 call 0x0011E570
    c.edx = R32(0x9220D8u);  // 007973B5 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8D4u);  // 007973BB mov eax, [edx+0x8D4]
    Push(c, 0x0u);  // 007973C1 push 0x00
    Push(c, 0x0u);  // 007973C3 push 0x00
    Push(c, 0x0u);  // 007973C5 push 0x00
    Push(c, c.eax);  // 007973C7 push eax
    CallAt(c, R32(0x9223A0u), 0x007973CE);  // 007973C8 call [0x009223A0]
    c.esp = c.esp + 0x1Cu;  // 007973CE add esp, 0x1C
    return Ret(c);  // 007973D1 ret
}

// BroLvl_drageeth_RunOn_79C340 (0079C340): calls ScriptString_Copy, FUN_007980c0, ScriptString_Release; an SEH frame
void BroLvl_drageeth_RunOn_79C340(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079C340 push 0xFFFFFFFF
    Push(c, 0x36A9D0u);  // 0079C342 push 0x36A9D0
    c.eax = R32(c.fs_base);  // 0079C347 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079C34D push eax
    W32(c.fs_base, c.esp);  // 0079C34E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0079C355 sub esp, 0x08
    c.ecx = R32(0x922EC0u);  // 0079C358 mov ecx, [0x00922EC0]
    c.eax = 0u;  // 0079C35E xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0079C360 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0x10u, 0x0u);  // 0079C365 mov dword ptr [esp+0x10], 0x00
    Push(c, c.eax);  // 0079C36D push eax
    Push(c, c.ecx);  // 0079C36E push ecx
    Push(c, c.ecx);  // 0079C36F push ecx
    c.ecx = c.esp;  // 0079C370 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079C372 mov [esp+0x0C], esp
    Push(c, 0x922E90u);  // 0079C376 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0079C380);  // 0079C37B call 0x0011D5E0
    Push(c, c.ecx);  // 0079C380 push ecx
    c.edx = c.esp + 0x2Cu;  // 0079C381 lea edx, [esp+0x2C]
    c.ecx = c.esp;  // 0079C385 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079C387 mov [esp+0x14], esp
    Push(c, c.edx);  // 0079C38B push edx
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 0079C38C mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x0011D5E0, 0x0079C396);  // 0079C391 call 0x0011D5E0
    Push(c, c.ecx);  // 0079C396 push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 0079C397 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 0079C39B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079C39D mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0079C3A1 mov [eax], ecx
    W8(c.esp + 0x24u, uint8_t(0x0u));  // 0079C3A3 mov byte ptr [esp+0x24], 0x00
    CallAt(c, 0x007980C0, 0x0079C3AD);  // 0079C3A8 call 0x007980C0
    c.esp = c.esp + 0x14u;  // 0079C3AD add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0079C3B0 lea ecx, [esp+0x1C]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0079C3B4 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079C3C1);  // 0079C3BC call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0079C3C1 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0079C3C5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0079C3CC add esp, 0x14
    return Ret(c);  // 0079C3CF ret
}

// BroLvl_drageeth_RunOn_79C470 (0079C470): calls ScriptString_Copy, FUN_007980c0, ScriptString_Release; an SEH frame
void BroLvl_drageeth_RunOn_79C470(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079C470 push 0xFFFFFFFF
    Push(c, 0x36AA14u);  // 0079C472 push 0x36AA14
    c.eax = R32(c.fs_base);  // 0079C477 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079C47D push eax
    W32(c.fs_base, c.esp);  // 0079C47E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0079C485 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0079C486 mov ecx, [esp+0x20]
    c.eax = 0u;  // 0079C48A xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 0079C48C mov al, byte ptr [0x00922ED0]
    c.edx = c.esp + 0x1Cu;  // 0079C491 lea edx, [esp+0x1C]
    W32(c.esp + 0xCu, 0x1u);  // 0079C495 mov dword ptr [esp+0x0C], 0x01
    Push(c, c.eax);  // 0079C49D push eax
    Push(c, c.ecx);  // 0079C49E push ecx
    Push(c, c.ecx);  // 0079C49F push ecx
    c.ecx = c.esp;  // 0079C4A0 mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0079C4A2 mov [esp+0x2C], esp
    Push(c, c.edx);  // 0079C4A6 push edx
    CallAt(c, 0x0011D5E0, 0x0079C4AC);  // 0079C4A7 call 0x0011D5E0
    Push(c, c.ecx);  // 0079C4AC push ecx
    c.eax = c.esp + 0x28u;  // 0079C4AD lea eax, [esp+0x28]
    c.ecx = c.esp;  // 0079C4B1 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 0079C4B3 mov [esp+0x10], esp
    Push(c, c.eax);  // 0079C4B7 push eax
    W8(c.esp + 0x20u, uint8_t(0x2u));  // 0079C4B8 mov byte ptr [esp+0x20], 0x02
    CallAt(c, 0x0011D5E0, 0x0079C4C2);  // 0079C4BD call 0x0011D5E0
    Push(c, c.ecx);  // 0079C4C2 push ecx
    c.ecx = R32(c.esp + 0x28u);  // 0079C4C3 mov ecx, [esp+0x28]
    c.eax = c.esp;  // 0079C4C7 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0079C4C9 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0079C4CD mov [eax], ecx
    W8(c.esp + 0x20u, uint8_t(0x1u));  // 0079C4CF mov byte ptr [esp+0x20], 0x01
    CallAt(c, 0x007980C0, 0x0079C4D9);  // 0079C4D4 call 0x007980C0
    c.esp = c.esp + 0x14u;  // 0079C4D9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0079C4DC lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 0079C4E0 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x0079C4EA);  // 0079C4E5 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0079C4EA lea ecx, [esp+0x1C]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0079C4EE mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079C4FB);  // 0079C4F6 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0079C4FB mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0079C4FF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0079C506 add esp, 0x10
    return Ret(c);  // 0079C509 ret
}

// BroLvl_drageeth_RunOn_7943E0 (007943E0): a piece of FUN_0066dce0 (+0x90); calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_RunOn_66DD70, 0x0066DD70, of TROINA)
void BroLvl_drageeth_RunOn_7943E0(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 007943E0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 007943E6 push 0xFFFFFFFF
    Push(c, 0x36A0C7u);  // 007943E8 push 0x36A0C7
    Push(c, c.eax);  // 007943ED push eax
    W32(c.fs_base, c.esp);  // 007943EE mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 007943F5 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x24u);  // 007943FA mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 007943FE mov edx, [esp+0x28]
    Push(c, c.eax);  // 00794402 push eax
    Push(c, c.eax);  // 00794403 push eax
    c.esp = c.esp - 0xCu;  // 00794404 sub esp, 0x0C
    c.eax = c.esp;  // 00794407 mov eax, esp
    W32(c.eax, c.ecx);  // 00794409 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0079440B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0079440F mov [eax+0x04], edx
    Push(c, c.ecx);  // 00794412 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794413 mov [eax+0x08], ecx
    c.edx = c.esp + 0x38u;  // 00794416 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0079441A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0079441C mov [esp+0x3C], esp
    Push(c, c.edx);  // 00794420 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00794421 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0079442E);  // 00794429 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0079442E mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00794432 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00794436 sub esp, 0x0C
    c.eax = c.esp;  // 00794439 mov eax, esp
    W32(c.eax, c.ecx);  // 0079443B mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0079443D mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 00794441 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 00794444 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00794448 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794449 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0079444C mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0079444E mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 00794452 mov [eax], edx
    CallAt(c, 0x00791500, 0x00794459);  // 00794454 call 0x00791500
    x86_trap(c, 0x794459, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 00794459 int3
}

// BroLvl_drageeth_RunOn_794460 (00794460): a piece of FUN_0066dce0 (+0x90); calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_RunOn_66DD70, 0x0066DD70, of TROINA)
void BroLvl_drageeth_RunOn_794460(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 00794460 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00794466 push 0xFFFFFFFF
    Push(c, 0x36A0D9u);  // 00794468 push 0x36A0D9
    Push(c, c.eax);  // 0079446D push eax
    W32(c.fs_base, c.esp);  // 0079446E mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 00794475 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x24u);  // 0079447A mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0079447E mov edx, [esp+0x28]
    Push(c, c.eax);  // 00794482 push eax
    Push(c, c.eax);  // 00794483 push eax
    c.esp = c.esp - 0xCu;  // 00794484 sub esp, 0x0C
    c.eax = c.esp;  // 00794487 mov eax, esp
    W32(c.eax, c.ecx);  // 00794489 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0079448B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0079448F mov [eax+0x04], edx
    Push(c, c.ecx);  // 00794492 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794493 mov [eax+0x08], ecx
    c.edx = c.esp + 0x38u;  // 00794496 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0079449A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0079449C mov [esp+0x3C], esp
    Push(c, c.edx);  // 007944A0 push edx
    W32(c.esp + 0x24u, 0x0u);  // 007944A1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x007944AE);  // 007944A9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 007944AE mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 007944B2 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 007944B6 sub esp, 0x0C
    c.eax = c.esp;  // 007944B9 mov eax, esp
    W32(c.eax, c.ecx);  // 007944BB mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 007944BD mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 007944C1 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 007944C4 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 007944C8 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 007944C9 mov [eax+0x08], ecx
    c.eax = c.esp;  // 007944CC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007944CE mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 007944D2 mov [eax], edx
    CallAt(c, 0x00791500, 0x007944D9);  // 007944D4 call 0x00791500
    x86_trap(c, 0x7944D9, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 007944D9 int3
}

// BroLvl_drageeth_Wait_793950 (00793950): the texts BG_Drag_Hot_Action, BG_Drag_Snow_int1; calls Scr_Wait, ScriptString_FromText, FUN_00792070, ScriptString_Release; the script interface's 0x922310; an SEH frame (the same code as BroLvl_drageeth_Wait_792BE0, 0x00792BE0, of DRAGEETH)
void BroLvl_drageeth_Wait_793950(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00793950 push 0xFFFFFFFF
    Push(c, 0x36A03Bu);  // 00793952 push 0x36A03B
    c.eax = R32(c.fs_base);  // 00793957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079395D push eax
    W32(c.fs_base, c.esp);  // 0079395E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00793965 sub esp, 0x08
    Push(c, 0x42D60000u);  // 00793968 push 0x42D60000
    CallAt(c, 0x0011E4F0, 0x00793972);  // 0079396D call 0x0011E4F0
    c.ecx = c.esp;  // 00793972 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00793974 mov [esp+0x08], esp
    Push(c, 0x822584u);  // 00793978 push 0x822584
    CallAt(c, 0x0011EB50, 0x00793982);  // 0079397D call 0x0011EB50
    CallAt(c, 0x00792070, 0x00793987);  // 00793982 call 0x00792070
    c.eax = R32(0x9220D8u);  // 00793987 mov eax, [0x009220D8]
    Push(c, 0x3DCCCCCDu);  // 0079398C push 0x3DCCCCCD
    W32(c.eax + 0x8E0u, 0x0u);  // 00793991 mov dword ptr [eax+0x8E0], 0x00
    CallAt(c, 0x0011E4F0, 0x007939A0);  // 0079399B call 0x0011E4F0
    c.ecx = R32(0x9220D8u);  // 007939A0 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x150u);  // 007939A6 mov eax, [ecx+0x150]
    c.esp = c.esp + 0x8u;  // 007939AC add esp, 0x08
    if (c.eax == 0x78EB2C76u) {  // 007939B4 jnz 0x007939EE
        Push(c, 0x822498u);  // 007939B6 push 0x822498
        c.ecx = c.esp + 0x4u;  // 007939BB lea ecx, [esp+0x04]
        CallAt(c, 0x0011EB50, 0x007939C4);  // 007939BF call 0x0011EB50
        c.edx = c.esp;  // 007939C4 lea edx, [esp]
        Push(c, 0x3F800000u);  // 007939C7 push 0x3F800000
        Push(c, c.edx);  // 007939CC push edx
        W32(c.esp + 0x18u, 0x0u);  // 007939CD mov dword ptr [esp+0x18], 0x00
        CallAt(c, R32(0x922310u), 0x007939DB);  // 007939D5 call [0x00922310]
        c.esp = c.esp + 0x8u;  // 007939DB add esp, 0x08
        c.ecx = c.esp;  // 007939DE lea ecx, [esp]
        W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007939E1 mov dword ptr [esp+0x10], 0xFFFFFFFF
        CallAt(c, 0x0011D640, 0x007939EE);  // 007939E9 call 0x0011D640
    }
    c.ecx = R32(c.esp + 0x8u);  // 007939EE mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007939F2 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007939F9 add esp, 0x14
    return Ret(c);  // 007939FC ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007900C0) { decomp::BroLvl_drageeth_WaitNotify_7900C0(ctx); }
DECOMP_FUNC(007917B0) { decomp::BroLvl_drageeth_WaitLoop_7917B0(ctx); }
DECOMP_FUNC(00792BE0) { decomp::BroLvl_drageeth_Wait_792BE0(ctx); }
DECOMP_FUNC(00794DB0) { decomp::BroLvl_drageeth_Wait_794DB0(ctx); }
DECOMP_FUNC(00795010) { decomp::BroLvl_drageeth_RunOn_795010(ctx); }
DECOMP_FUNC(007971D0) { decomp::BroLvl_drageeth_teeth_Event18V2Bombs_WaitTill_7971D0(ctx); }
DECOMP_FUNC(00797330) { decomp::BroLvl_drageeth_teeth_Event18V2Bombs_WaitTill_797330(ctx); }
DECOMP_FUNC(0079C340) { decomp::BroLvl_drageeth_RunOn_79C340(ctx); }
DECOMP_FUNC(0079C470) { decomp::BroLvl_drageeth_RunOn_79C470(ctx); }
DECOMP_FUNC(007943E0) { decomp::BroLvl_drageeth_RunOn_7943E0(ctx); }
DECOMP_FUNC(00794460) { decomp::BroLvl_drageeth_RunOn_794460(ctx); }
DECOMP_FUNC(00793950) { decomp::BroLvl_drageeth_Wait_793950(ctx); }
