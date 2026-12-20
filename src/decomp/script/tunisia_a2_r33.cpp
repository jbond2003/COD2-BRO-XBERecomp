// script / TUNISIA mission section, agent 2 round 33: tunisia level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_tunisia_Wait_MusicPlay (004B43B0): calls Scr_Wait, the script interface's GScr_MusicPlay; in an SEH frame, its script strings released
void BroLvl_tunisia_Wait_MusicPlay(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 004B43B0 push 0xFFFFFFFF
    Push(c, 0x34347Du);  // 004B43B2 push 0x34347D
    c.eax = R32(c.fs_base);  // 004B43B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 004B43BD push eax
    W32(c.fs_base, c.esp);  // 004B43BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 004B43C5 push ecx
    Push(c, 0x3F800000u);  // 004B43C6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x004B43D0);  // 004B43CB call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 004B43D0 add esp, 0x04
    Push(c, 0x7FCF2Cu);  // 004B43D3 push 0x7FCF2C
    c.ecx = c.esp + 0x4u;  // 004B43D8 lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x004B43E1);  // 004B43DC call 0x0011EB50
    c.eax = c.esp;  // 004B43E1 lea eax, [esp]
    Push(c, c.eax);  // 004B43E4 push eax
    W32(c.esp + 0x10u, 0x0u);  // 004B43E5 mov dword ptr [esp+0x10], 0x00
    CallAt(c, R32(0x922308u), 0x004B43F3);  // 004B43ED call [0x00922308]
    c.esp = c.esp + 0x4u;  // 004B43F3 add esp, 0x04
    c.ecx = c.esp;  // 004B43F6 lea ecx, [esp]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 004B43F9 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x004B4406);  // 004B4401 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 004B4406 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 004B440A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 004B4411 add esp, 0x10
    return Ret(c);  // 004B4414 ret
}

// BroLvl_tunisia_EndOn_GetOrigin (004B4A30): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait
void BroLvl_tunisia_EndOn_GetOrigin(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B4A30 mov eax, [0x00921D6C]
    c.esp = c.esp - 0x18u;  // 004B4A35 sub esp, 0x18
    if (c.eax != 0) {  // 004B4A3A jz 0x004B4A41
        c.eax = c.eax + 0x4u;  // 004B4A3C add eax, 0x04
        goto loc_004B4A43;  // 004B4A3F jmp 0x004B4A43
    }
    c.eax = 0u;  // 004B4A41 xor eax, eax
loc_004B4A43:
    c.eax = R32(c.eax);  // 004B4A43 mov eax, [eax]
    Push(c, 0x6A5EB257u);  // 004B4A45 push 0x6A5EB257
    Push(c, c.eax);  // 004B4A4A push eax
    CallAt(c, R32(0x922188u), 0x004B4A51);  // 004B4A4B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004B4A51 add esp, 0x08
loc_004B4A54:
    c.eax = R32(0x921D6Cu);  // 004B4A54 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004B4A59 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004B4A5F push ecx
    c.edx = c.esp + 0x10u;  // 004B4A60 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B4A64 push edx
    CallAt(c, R32(0x922B20u), 0x004B4A6B);  // 004B4A65 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B4A6B mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 004B4A6D mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B4A71 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x8u;  // 004B4A74 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 004B4A78 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004B4A7C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004B4A7F push ecx
    Push(c, 0x2u);  // 004B4A80 push 0x02
    W32(c.esp + 0x18u, c.eax);  // 004B4A82 mov [esp+0x18], eax
    CallAt(c, R32(0x9222CCu), 0x004B4A8C);  // 004B4A86 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004B4A8C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004B4A96);  // 004B4A91 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004B4A96 add esp, 0x14
    goto loc_004B4A54;  // 004B4A99 jmp 0x004B4A54
}

// BroLvl_tunisia_EndOn_GetOrigin_4B4C50 (004B4C50): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait (the same code as BroLvl_tunisia_EndOn_GetOrigin, 0x004B4A30, of TUNISIA)
void BroLvl_tunisia_EndOn_GetOrigin_4B4C50(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B4C50 mov eax, [0x00921D6C]
    c.esp = c.esp - 0x18u;  // 004B4C55 sub esp, 0x18
    if (c.eax != 0) {  // 004B4C5A jz 0x004B4C61
        c.eax = c.eax + 0x4u;  // 004B4C5C add eax, 0x04
        goto loc_004B4C63;  // 004B4C5F jmp 0x004B4C63
    }
    c.eax = 0u;  // 004B4C61 xor eax, eax
loc_004B4C63:
    c.eax = R32(c.eax);  // 004B4C63 mov eax, [eax]
    Push(c, 0xE1DF2BE9u);  // 004B4C65 push 0xE1DF2BE9
    Push(c, c.eax);  // 004B4C6A push eax
    CallAt(c, R32(0x922188u), 0x004B4C71);  // 004B4C6B call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004B4C71 add esp, 0x08
loc_004B4C74:
    c.eax = R32(0x921D6Cu);  // 004B4C74 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004B4C79 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004B4C7F push ecx
    c.edx = c.esp + 0x10u;  // 004B4C80 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B4C84 push edx
    CallAt(c, R32(0x922B20u), 0x004B4C8B);  // 004B4C85 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B4C8B mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 004B4C8D mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B4C91 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x8u;  // 004B4C94 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 004B4C98 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004B4C9C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004B4C9F push ecx
    Push(c, 0x2u);  // 004B4CA0 push 0x02
    W32(c.esp + 0x18u, c.eax);  // 004B4CA2 mov [esp+0x18], eax
    CallAt(c, R32(0x9222CCu), 0x004B4CAC);  // 004B4CA6 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004B4CAC push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004B4CB6);  // 004B4CB1 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004B4CB6 add esp, 0x14
    goto loc_004B4C74;  // 004B4CB9 jmp 0x004B4C74
}

// BroLvl_tunisia_EndOn_GetOrigin_4B4CC0 (004B4CC0): calls the script interface's Scr_EndOn, the script interface's ScrEnt_GetOrigin, the script interface's Objective_SetOrigin, Scr_Wait (the same code as BroLvl_tunisia_EndOn_GetOrigin, 0x004B4A30, of TUNISIA)
void BroLvl_tunisia_EndOn_GetOrigin_4B4CC0(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004B4CC0 mov eax, [0x00921D6C]
    c.esp = c.esp - 0x18u;  // 004B4CC5 sub esp, 0x18
    if (c.eax != 0) {  // 004B4CCA jz 0x004B4CD1
        c.eax = c.eax + 0x4u;  // 004B4CCC add eax, 0x04
        goto loc_004B4CD3;  // 004B4CCF jmp 0x004B4CD3
    }
    c.eax = 0u;  // 004B4CD1 xor eax, eax
loc_004B4CD3:
    c.eax = R32(c.eax);  // 004B4CD3 mov eax, [eax]
    Push(c, 0xB2CD278Eu);  // 004B4CD5 push 0xB2CD278E
    Push(c, c.eax);  // 004B4CDA push eax
    CallAt(c, R32(0x922188u), 0x004B4CE1);  // 004B4CDB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 004B4CE1 add esp, 0x08
loc_004B4CE4:
    c.eax = R32(0x921D6Cu);  // 004B4CE4 mov eax, [0x00921D6C]
    c.ecx = R32(c.eax + 0x858u);  // 004B4CE9 mov ecx, [eax+0x858]
    Push(c, c.ecx);  // 004B4CEF push ecx
    c.edx = c.esp + 0x10u;  // 004B4CF0 lea edx, [esp+0x10]
    Push(c, c.edx);  // 004B4CF4 push edx
    CallAt(c, R32(0x922B20u), 0x004B4CFB);  // 004B4CF5 call [0x00922B20]
    c.ecx = R32(c.eax);  // 004B4CFB mov ecx, [eax]
    W32(c.esp + 0x8u, c.ecx);  // 004B4CFD mov [esp+0x08], ecx
    c.edx = R32(c.eax + 0x4u);  // 004B4D01 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x8u;  // 004B4D04 lea ecx, [esp+0x08]
    W32(c.esp + 0xCu, c.edx);  // 004B4D08 mov [esp+0x0C], edx
    c.eax = R32(c.eax + 0x8u);  // 004B4D0C mov eax, [eax+0x08]
    Push(c, c.ecx);  // 004B4D0F push ecx
    Push(c, 0x2u);  // 004B4D10 push 0x02
    W32(c.esp + 0x18u, c.eax);  // 004B4D12 mov [esp+0x18], eax
    CallAt(c, R32(0x9222CCu), 0x004B4D1C);  // 004B4D16 call [0x009222CC]
    Push(c, 0x3D4CCCCDu);  // 004B4D1C push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x004B4D26);  // 004B4D21 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 004B4D26 add esp, 0x14
    goto loc_004B4CE4;  // 004B4D29 jmp 0x004B4CE4
}

// Bro_tunisia2__event4_DestroyWestBuildingWallA (004B5140): calls Scr_HashName ("tunisia2::event4_DestroyWestBuildingWallA"), the script interface's GScr_GetEntVar, Scr_Wait, BroScr_Exploder
void Bro_tunisia2__event4_DestroyWestBuildingWallA(X86Context& c) {
    Push(c, c.ecx);  // 004B5140 push ecx
    c.eax = c.esp;  // 004B5141 lea eax, [esp]
    Push(c, 0x7FD050u);  // 004B5144 push 0x7FD050
    Push(c, c.eax);  // 004B5149 push eax
    CallAt(c, 0x0011D890, 0x004B514F);  // 004B514A call 0x0011D890
    c.eax = R32(c.eax);  // 004B514F mov eax, [eax]
    c.ecx = R32(c.esp + 0x10u);  // 004B5151 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 004B5155 push eax
    Push(c, 0xE2A210CFu);  // 004B5156 push 0xE2A210CF
    Push(c, c.ecx);  // 004B515B push ecx
    CallAt(c, R32(0x9221C0u), 0x004B5162);  // 004B515C call [0x009221C0]
    Push(c, 0x3DCCCCCDu);  // 004B5162 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x004B516C);  // 004B5167 call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004B516C mov eax, [0x00921D6C]
    c.esp = c.esp + 0x18u;  // 004B5171 add esp, 0x18
    if (c.eax != 0) {  // 004B5176 jz 0x004B517D
        c.eax = c.eax + 0x4u;  // 004B5178 add eax, 0x04
        goto loc_004B517F;  // 004B517B jmp 0x004B517F
    }
    c.eax = 0u;  // 004B517D xor eax, eax
loc_004B517F:
    Push(c, c.ecx);  // 004B517F push ecx
    c.ecx = c.esp;  // 004B5180 mov ecx, esp
    W32(c.ecx, 0x191u);  // 004B5182 mov dword ptr [ecx], 0x191
    c.edx = R32(c.eax);  // 004B5188 mov edx, [eax]
    Push(c, c.ecx);  // 004B518A push ecx
    c.ecx = c.esp;  // 004B518B mov ecx, esp
    W32(c.ecx, c.edx);  // 004B518D mov [ecx], edx
    CallAt(c, 0x001A9BF0, 0x004B5194);  // 004B518F call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004B5194 add esp, 0x0C
    return Ret(c);  // 004B5197 ret
}

// BroLvl_tunisia_PlayBuildingExplodeSounds_Wait_event3_cornerdust (004BC410): calls BroLvl_tunisia_PlayBuildingExplodeSounds ("event3_cornerdust"), Scr_Wait, BroScr_Exploder
void BroLvl_tunisia_PlayBuildingExplodeSounds_Wait_event3_cornerdust(X86Context& c) {
    Push(c, c.ecx);  // 004BC410 push ecx
    Push(c, c.ecx);  // 004BC411 push ecx
    c.ecx = c.esp;  // 004BC412 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BC414 mov [esp+0x04], esp
    Push(c, 0x7FDA90u);  // 004BC418 push 0x7FDA90
    CallAt(c, 0x0011EB50, 0x004BC422);  // 004BC41D call 0x0011EB50
    CallAt(c, 0x004B8370, 0x004BC427);  // 004BC422 call 0x004B8370
    Push(c, 0x3E4CCCCDu);  // 004BC427 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x004BC431);  // 004BC42C call 0x0011E4F0
    c.eax = R32(0x921D6Cu);  // 004BC431 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004BC436 add esp, 0x08
    if (c.eax != 0) {  // 004BC43B jz 0x004BC442
        c.eax = c.eax + 0x4u;  // 004BC43D add eax, 0x04
        goto loc_004BC444;  // 004BC440 jmp 0x004BC444
    }
    c.eax = 0u;  // 004BC442 xor eax, eax
loc_004BC444:
    Push(c, c.ecx);  // 004BC444 push ecx
    c.ecx = c.esp;  // 004BC445 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 004BC447 mov [esp+0x04], esp
    W32(c.ecx, 0x12Eu);  // 004BC44B mov dword ptr [ecx], 0x12E
    c.eax = R32(c.eax);  // 004BC451 mov eax, [eax]
    Push(c, c.ecx);  // 004BC453 push ecx
    c.ecx = c.esp;  // 004BC454 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 004BC456 mov [esp+0x08], esp
    W32(c.ecx, c.eax);  // 004BC45A mov [ecx], eax
    CallAt(c, 0x001A9BF0, 0x004BC461);  // 004BC45C call 0x001A9BF0
    c.esp = c.esp + 0xCu;  // 004BC461 add esp, 0x0C
    return Ret(c);  // 004BC464 ret
}

// BroLvl_tunisia_NotifyBCE58A2C (004BE150): calls the script interface's Scr_QueueNotify, Scr_WaitFrames, the script interface's GameApi_SetFloat34AndBump (notify hashes 0xBCE58A2C, 0xBF800000)
void BroLvl_tunisia_NotifyBCE58A2C(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004BE150 mov eax, [0x00921D6C]
    if (c.eax != 0) {  // 004BE157 jz 0x004BE15E
        c.eax = c.eax + 0x4u;  // 004BE159 add eax, 0x04
        goto loc_004BE160;  // 004BE15C jmp 0x004BE160
    }
    c.eax = 0u;  // 004BE15E xor eax, eax
loc_004BE160:
    c.eax = R32(c.eax);  // 004BE160 mov eax, [eax]
    Push(c, 0xBCE58A2Cu);  // 004BE162 push 0xBCE58A2C
    Push(c, c.eax);  // 004BE167 push eax
    CallAt(c, R32(0x9221A4u), 0x004BE16E);  // 004BE168 call [0x009221A4]
    Push(c, 0x0u);  // 004BE16E push 0x00
    CallAt(c, 0x0011E540, 0x004BE175);  // 004BE170 call 0x0011E540
    c.ecx = R32(0x921D6Cu);  // 004BE175 mov ecx, [0x00921D6C]
    c.edx = R32(c.ecx + 0x8B8u);  // 004BE17B mov edx, [ecx+0x8B8]
    Push(c, 0xBF800000u);  // 004BE181 push 0xBF800000
    Push(c, c.edx);  // 004BE186 push edx
    CallAt(c, R32(0x9224A4u), 0x004BE18D);  // 004BE187 call [0x009224A4]
    c.esp = c.esp + 0x14u;  // 004BE18D add esp, 0x14
    return Ret(c);  // 004BE190 ret
}

// BroLvl_tunisia_WaitTill_QueueNotify (004C1930): calls Scr_WaitTill, the script interface's Scr_QueueNotify, a tail jump to 0x4BC410 (notify hash 0x22C35715)
void BroLvl_tunisia_WaitTill_QueueNotify(X86Context& c) {
    c.eax = 0x65544C4u;  // 004C1930 mov eax, 0x65544C4
    Push(c, c.eax);  // 004C1935 push eax
    Push(c, c.ecx);  // 004C1936 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 004C1937 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 004C193B mov eax, esp
    W32(c.eax, c.ecx);  // 004C193D mov [eax], ecx
    CallAt(c, 0x0011E570, 0x004C1944);  // 004C193F call 0x0011E570
    c.eax = R32(0x921D6Cu);  // 004C1944 mov eax, [0x00921D6C]
    c.esp = c.esp + 0x8u;  // 004C1949 add esp, 0x08
    if (c.eax != 0) {  // 004C194E jz 0x004C1955
        c.eax = c.eax + 0x4u;  // 004C1950 add eax, 0x04
        goto loc_004C1957;  // 004C1953 jmp 0x004C1957
    }
    c.eax = 0u;  // 004C1955 xor eax, eax
loc_004C1957:
    c.edx = R32(c.eax);  // 004C1957 mov edx, [eax]
    Push(c, 0x22C35715u);  // 004C1959 push 0x22C35715
    Push(c, c.edx);  // 004C195E push edx
    CallAt(c, R32(0x9221A4u), 0x004C1965);  // 004C195F call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 004C1965 add esp, 0x08
    return Jump(c, 0x004BC410);  // 004C1968 jmp 0x004BC410
}

// BroLvl_tunisia_HashName_QueueNotify_newpath (004C96B0): calls Scr_HashName ("newpath"), the script interface's Scr_QueueNotify, BroLvl_tunisia_Event2FriendlyStart
void BroLvl_tunisia_HashName_QueueNotify_newpath(X86Context& c) {
    Push(c, c.ecx);  // 004C96B0 push ecx
    Push(c, c.esi);  // 004C96B1 push esi
    c.eax = c.esp + 0x4u;  // 004C96B2 lea eax, [esp+0x04]
    Push(c, 0x7FE978u);  // 004C96B6 push 0x7FE978
    Push(c, c.eax);  // 004C96BB push eax
    CallAt(c, 0x0011D890, 0x004C96C1);  // 004C96BC call 0x0011D890
    c.eax = R32(c.eax);  // 004C96C1 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 004C96C3 mov esi, [esp+0x14]
    Push(c, c.eax);  // 004C96C7 push eax
    Push(c, c.esi);  // 004C96C8 push esi
    CallAt(c, R32(0x9221A4u), 0x004C96CF);  // 004C96C9 call [0x009221A4]
    c.ecx = R32(c.esp + 0x20u);  // 004C96CF mov ecx, [esp+0x20]
    c.esp = c.esp + 0x10u;  // 004C96D3 add esp, 0x10
    Push(c, c.ecx);  // 004C96D6 push ecx
    Push(c, c.ecx);  // 004C96D7 push ecx
    c.eax = c.esp;  // 004C96D8 mov eax, esp
    W32(c.eax, c.esi);  // 004C96DA mov [eax], esi
    CallAt(c, 0x004C6200, 0x004C96E1);  // 004C96DC call 0x004C6200
    c.esp = c.esp + 0x8u;  // 004C96E1 add esp, 0x08
    c.esi = Pop(c);  // 004C96E4 pop esi
    c.ecx = Pop(c);  // 004C96E5 pop ecx
    return Ret(c);  // 004C96E6 ret
}

// BroLvl_tunisia_SkipToDropoff1_SkipToDropoff2 (004DFED0): calls BroLvl_tunisia_SkipToDropoff1, BroLvl_tunisia_SkipToDropoff2, BroLvl_tunisia_SkipToDropoff4, BroLvl_tunisia_SkipToEvent7, a tail jump to BroLvl_tunisia_PlayerStuart
void BroLvl_tunisia_SkipToDropoff1_SkipToDropoff2(X86Context& c) {
    c.eax = R32(0x921D6Cu);  // 004DFED0 mov eax, [0x00921D6C]
    if (R32(c.eax + 0x8E8u) == 0x2u) {  // 004DFEDC jnz 0x004DFEE3
        CallAt(c, 0x004D6DB0, 0x004DFEE3);  // 004DFEDE call 0x004D6DB0
    }
    c.ecx = R32(0x921D6Cu);  // 004DFEE3 mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x8E8u) == 0x3u) {  // 004DFEF0 jnz 0x004DFEF7
        CallAt(c, 0x004D7A90, 0x004DFEF7);  // 004DFEF2 call 0x004D7A90
    }
    c.edx = R32(0x921D6Cu);  // 004DFEF7 mov edx, [0x00921D6C]
    if (R32(c.edx + 0x8E8u) == 0x5u) {  // 004DFF04 jnz 0x004DFF0B
        CallAt(c, 0x004D8460, 0x004DFF0B);  // 004DFF06 call 0x004D8460
    }
    c.eax = R32(0x921D6Cu);  // 004DFF0B mov eax, [0x00921D6C]
    if (R32(c.eax + 0x8E8u) == 0x6u) {  // 004DFF17 jnz 0x004DFF1E
        CallAt(c, 0x004DE2A0, 0x004DFF1E);  // 004DFF19 call 0x004DE2A0
    }
    c.ecx = R32(0x921D6Cu);  // 004DFF1E mov ecx, [0x00921D6C]
    if (R32(c.ecx + 0x8E8u) == 0x7u) {  // 004DFF2B jnz 0x004DFF32
        return Jump(c, 0x004CDF50);  // 004DFF2D jmp 0x004CDF50
    }
    return Ret(c);  // 004DFF32 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(004B43B0) { decomp::BroLvl_tunisia_Wait_MusicPlay(ctx); }
DECOMP_FUNC(004B4A30) { decomp::BroLvl_tunisia_EndOn_GetOrigin(ctx); }
DECOMP_FUNC(004B4C50) { decomp::BroLvl_tunisia_EndOn_GetOrigin_4B4C50(ctx); }
DECOMP_FUNC(004B4CC0) { decomp::BroLvl_tunisia_EndOn_GetOrigin_4B4CC0(ctx); }
DECOMP_FUNC(004B5140) { decomp::Bro_tunisia2__event4_DestroyWestBuildingWallA(ctx); }
DECOMP_FUNC(004BC410) { decomp::BroLvl_tunisia_PlayBuildingExplodeSounds_Wait_event3_cornerdust(ctx); }
DECOMP_FUNC(004BE150) { decomp::BroLvl_tunisia_NotifyBCE58A2C(ctx); }
DECOMP_FUNC(004C1930) { decomp::BroLvl_tunisia_WaitTill_QueueNotify(ctx); }
DECOMP_FUNC(004C96B0) { decomp::BroLvl_tunisia_HashName_QueueNotify_newpath(ctx); }
DECOMP_FUNC(004DFED0) { decomp::BroLvl_tunisia_SkipToDropoff1_SkipToDropoff2(ctx); }
