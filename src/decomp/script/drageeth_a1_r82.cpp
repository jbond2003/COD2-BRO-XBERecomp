// script / DRAGEETH mission section, agent 1 round 82: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_drageeth_teeth_Flk88_02Drones_WaitTill_799D90 (00799D90): a piece of BroLvl_dragons_teeth_Flk88_02Drones (+0xC70); the texts BG_MX_DRA_E19, Exit_IGC_left, Exit_IGC_right, DRA_E19_L, DRA_E19_R, script_origin, tag_player, dragtend; calls BroLvl_drageeth_SpawnOriginSound, BroLvl_drageeth_SetSightFlagsIfAlive, ScriptString_FromText, BroLvl_drageeth_MusicStop_Wait, BroLvl_drageeth_GetEntArrayFirst, BroLvl_drageeth_teeth_SetCutsceneModels_WaitOnObject_791A90, ScriptString_Release, Scr_WaitTill, ScriptString_Copy; the script interface's 0x9221A4, 0x922E0C, 0x922928, 0x92216C, 0x9221E4, 0x922B20, 0x9222F0, 0x922C44, 0x9224FC, 0x922564, 0x922540, 0x922A30, 0x9221EC, 0x922A34; an SEH frame
void BroLvl_drageeth_teeth_Flk88_02Drones_WaitTill_799D90(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00799D90 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00799D96 push 0xFFFFFFFF
    Push(c, 0x36A77Du);  // 00799D98 push 0x36A77D
    Push(c, c.eax);  // 00799D9D push eax
    c.eax = R32(0x9220D8u);  // 00799D9E mov eax, [0x009220D8]
    W32(c.fs_base, c.esp);  // 00799DA3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x24u;  // 00799DAA sub esp, 0x24
    ua = c.eax;
    Push(c, c.ebx);  // 00799DAF push ebx
    Push(c, c.ebp);  // 00799DB0 push ebp
    Push(c, c.esi);  // 00799DB1 push esi
    Push(c, c.edi);  // 00799DB2 push edi
    if (ua != 0) {  // 00799DB3 jz 0x00799DBA
        c.eax = c.eax + 0x4u;  // 00799DB5 add eax, 0x04
        goto loc_00799DBC;  // 00799DB8 jmp 0x00799DBC
    }
    c.eax = 0u;  // 00799DBA xor eax, eax
loc_00799DBC:
    c.eax = R32(c.eax);  // 00799DBC mov eax, [eax]
    Push(c, 0x9A7209DCu);  // 00799DBE push 0x9A7209DC
    Push(c, c.eax);  // 00799DC3 push eax
    CallAt(c, R32(0x9221A4u), 0x00799DCA);  // 00799DC4 call [0x009221A4]
    c.eax = R32(0x9220ECu);  // 00799DCA mov eax, [0x009220EC]
    Push(c, 0x1u);  // 00799DCF push 0x01
    Push(c, c.eax);  // 00799DD1 push eax
    CallAt(c, R32(0x922E0Cu), 0x00799DD8);  // 00799DD2 call [0x00922E0C]
    c.eax = R32(0x9220D8u);  // 00799DD8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 00799DDD add esp, 0x10
    if (c.eax != 0) {  // 00799DE2 jz 0x00799DE9
        c.ecx = c.eax + 0x4u;  // 00799DE4 lea ecx, [eax+0x04]
        goto loc_00799DEB;  // 00799DE7 jmp 0x00799DEB
    }
    c.ecx = 0u;  // 00799DE9 xor ecx, ecx
loc_00799DEB:
    LoadSS(c, 0, R32(0x83EB24u));  // 00799DEB movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 00799DF3 push ecx
    c.eax = c.esp;  // 00799DF4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00799DF6 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 00799DFA push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00799DFB movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 00799DFF mov ecx, [ecx]
    c.eax = c.esp;  // 00799E01 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 00799E03 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 00799E07 mov [eax], ecx
    CallAt(c, 0x00794CA0, 0x00799E0E);  // 00799E09 call 0x00794CA0
    c.eax = R32(0x9220D8u);  // 00799E0E mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799E13 add esp, 0x08
    if (c.eax != 0) {  // 00799E18 jz 0x00799E1F
        c.ecx = c.eax + 0x4u;  // 00799E1A lea ecx, [eax+0x04]
        goto loc_00799E21;  // 00799E1D jmp 0x00799E21
    }
    c.ecx = 0u;  // 00799E1F xor ecx, ecx
loc_00799E21:
    c.edx = R32(c.ecx);  // 00799E21 mov edx, [ecx]
    Push(c, c.ecx);  // 00799E23 push ecx
    c.eax = c.esp;  // 00799E24 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00799E26 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 00799E2A mov [eax], edx
    CallAt(c, 0x007920D0, 0x00799E31);  // 00799E2C call 0x007920D0
    c.ecx = c.esp;  // 00799E31 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00799E33 mov [esp+0x1C], esp
    Push(c, 0x822A74u);  // 00799E37 push 0x822A74
    CallAt(c, 0x0011EB50, 0x00799E41);  // 00799E3C call 0x0011EB50
    CallAt(c, 0x00792070, 0x00799E46);  // 00799E41 call 0x00792070
    c.ecx = c.esp;  // 00799E46 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00799E48 mov [esp+0x1C], esp
    Push(c, 0x822A64u);  // 00799E4C push 0x822A64
    CallAt(c, 0x0011EB50, 0x00799E56);  // 00799E51 call 0x0011EB50
    c.eax = c.esp + 0x18u;  // 00799E56 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00799E5A push eax
    CallAt(c, 0x007942F0, 0x00799E60);  // 00799E5B call 0x007942F0
    c.esp = c.esp + 0x4u;  // 00799E60 add esp, 0x04
    c.ecx = c.esp;  // 00799E63 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00799E65 mov [esp+0x1C], esp
    Push(c, 0x822A54u);  // 00799E69 push 0x822A54
    CallAt(c, 0x0011EB50, 0x00799E73);  // 00799E6E call 0x0011EB50
    c.ecx = c.esp + 0x1Cu;  // 00799E73 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00799E77 push ecx
    CallAt(c, 0x007942F0, 0x00799E7D);  // 00799E78 call 0x007942F0
    c.eax = R32(0x9220D8u);  // 00799E7D mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00799E82 add esp, 0x08
    if (c.eax != 0) {  // 00799E87 jz 0x00799E8E
        c.ecx = c.eax + 0x4u;  // 00799E89 lea ecx, [eax+0x04]
        goto loc_00799E90;  // 00799E8C jmp 0x00799E90
    }
    c.ecx = 0u;  // 00799E8E xor ecx, ecx
loc_00799E90:
    c.edx = R32(c.ecx);  // 00799E90 mov edx, [ecx]
    Push(c, c.ecx);  // 00799E92 push ecx
    c.eax = c.esp;  // 00799E93 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00799E95 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 00799E99 mov [eax], edx
    CallAt(c, 0x00791A90, 0x00799EA0);  // 00799E9B call 0x00791A90
    c.eax = R32(0x9220D8u);  // 00799EA0 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 00799EA5 add esp, 0x04
    if (c.eax != 0) {  // 00799EAA jz 0x00799EB1
        c.eax = c.eax + 0x4u;  // 00799EAC add eax, 0x04
        goto loc_00799EB3;  // 00799EAF jmp 0x00799EB3
    }
    c.eax = 0u;  // 00799EB1 xor eax, eax
loc_00799EB3:
    c.esi = R32(c.eax);  // 00799EB3 mov esi, [eax]
    Push(c, 0xCu);  // 00799EB5 push 0x0C
    CallAt(c, R32(0x922928u), 0x00799EBD);  // 00799EB7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00799EBD add esp, 0x04
    if (c.eax != 0) {  // 00799EC2 jz 0x00799ED6
        W32(c.eax, 0x7F5BA0u);  // 00799EC4 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x797420u);  // 00799ECA mov dword ptr [eax+0x04], 0x797420
        W32(c.eax + 0x8u, c.esi);  // 00799ED1 mov [eax+0x08], esi
        goto loc_00799ED8;  // 00799ED4 jmp 0x00799ED8
    }
    c.eax = 0u;  // 00799ED6 xor eax, eax
loc_00799ED8:
    Push(c, 0x0u);  // 00799ED8 push 0x00
    Push(c, c.eax);  // 00799EDA push eax
    Push(c, c.esi);  // 00799EDB push esi
    Push(c, 0x0u);  // 00799EDC push 0x00
    Push(c, 0x0u);  // 00799EDE push 0x00
    Push(c, 0x0u);  // 00799EE0 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00799EE8);  // 00799EE2 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 00799EE8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00799EED add esp, 0x18
    if (c.eax != 0) {  // 00799EF2 jz 0x00799EF9
        c.eax = c.eax + 0x4u;  // 00799EF4 add eax, 0x04
        goto loc_00799EFB;  // 00799EF7 jmp 0x00799EFB
    }
    c.eax = 0u;  // 00799EF9 xor eax, eax
loc_00799EFB:
    c.esi = R32(c.eax);  // 00799EFB mov esi, [eax]
    Push(c, 0xCu);  // 00799EFD push 0x0C
    CallAt(c, R32(0x922928u), 0x00799F05);  // 00799EFF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00799F05 add esp, 0x04
    if (c.eax != 0) {  // 00799F0A jz 0x00799F1E
        W32(c.eax, 0x7F5BA0u);  // 00799F0C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790560u);  // 00799F12 mov dword ptr [eax+0x04], 0x790560
        W32(c.eax + 0x8u, c.esi);  // 00799F19 mov [eax+0x08], esi
        goto loc_00799F20;  // 00799F1C jmp 0x00799F20
    }
    c.eax = 0u;  // 00799F1E xor eax, eax
loc_00799F20:
    Push(c, 0x0u);  // 00799F20 push 0x00
    Push(c, c.eax);  // 00799F22 push eax
    Push(c, c.esi);  // 00799F23 push esi
    Push(c, 0x0u);  // 00799F24 push 0x00
    Push(c, 0x0u);  // 00799F26 push 0x00
    Push(c, 0x0u);  // 00799F28 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00799F30);  // 00799F2A call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 00799F30 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 00799F35 add esp, 0x18
    if (c.eax != 0) {  // 00799F3A jz 0x00799F41
        c.eax = c.eax + 0x4u;  // 00799F3C add eax, 0x04
        goto loc_00799F43;  // 00799F3F jmp 0x00799F43
    }
    c.eax = 0u;  // 00799F41 xor eax, eax
loc_00799F43:
    c.esi = R32(c.eax);  // 00799F43 mov esi, [eax]
    Push(c, 0xCu);  // 00799F45 push 0x0C
    CallAt(c, R32(0x922928u), 0x00799F4D);  // 00799F47 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00799F4D add esp, 0x04
    if (c.eax != 0) {  // 00799F52 jz 0x00799F66
        W32(c.eax, 0x7F5BA0u);  // 00799F54 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x790810u);  // 00799F5A mov dword ptr [eax+0x04], 0x790810
        W32(c.eax + 0x8u, c.esi);  // 00799F61 mov [eax+0x08], esi
        goto loc_00799F68;  // 00799F64 jmp 0x00799F68
    }
    c.eax = 0u;  // 00799F66 xor eax, eax
loc_00799F68:
    Push(c, 0x0u);  // 00799F68 push 0x00
    Push(c, c.eax);  // 00799F6A push eax
    Push(c, c.esi);  // 00799F6B push esi
    Push(c, 0x0u);  // 00799F6C push 0x00
    Push(c, 0x0u);  // 00799F6E push 0x00
    Push(c, 0x0u);  // 00799F70 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00799F78);  // 00799F72 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00799F78 add esp, 0x18
    Push(c, 0x822A48u);  // 00799F7B push 0x822A48
    c.ecx = c.esp + 0x14u;  // 00799F80 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00799F89);  // 00799F84 call 0x0011EB50
    c.edi = R32(c.esp + 0x14u);  // 00799F89 mov edi, [esp+0x14]
    Push(c, 0x0u);  // 00799F8D push 0x00
    Push(c, 0x0u);  // 00799F8F push 0x00
    Push(c, 0xAC6B7235u);  // 00799F91 push 0xAC6B7235
    c.eax = c.esp + 0x1Cu;  // 00799F96 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00799F9A push eax
    Push(c, c.edi);  // 00799F9B push edi
    W32(c.esp + 0x50u, 0x0u);  // 00799F9C mov dword ptr [esp+0x50], 0x00
    CallAt(c, R32(0x9221E4u), 0x00799FAA);  // 00799FA4 call [0x009221E4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00799FAA or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 00799FAD add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00799FB0 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 00799FB4 mov ebx, eax
    W32(c.esp + 0x3Cu, c.esi);  // 00799FB6 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x00799FBF);  // 00799FBA call 0x0011D640
    c.eax = 0xAC6B7235u;  // 00799FBF mov eax, 0xAC6B7235
    Push(c, c.eax);  // 00799FC4 push eax
    Push(c, c.ecx);  // 00799FC5 push ecx
    c.eax = c.esp;  // 00799FC6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00799FC8 mov [esp+0x1C], esp
    W32(c.eax, c.edi);  // 00799FCC mov [eax], edi
    CallAt(c, 0x0011E570, 0x00799FD3);  // 00799FCE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00799FD3 add esp, 0x08
    Push(c, 0x822A3Cu);  // 00799FD6 push 0x822A3C
    c.ecx = c.esp + 0x14u;  // 00799FDB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00799FE4);  // 00799FDF call 0x0011EB50
    c.edi = R32(c.esp + 0x18u);  // 00799FE4 mov edi, [esp+0x18]
    Push(c, 0x0u);  // 00799FE8 push 0x00
    Push(c, 0x0u);  // 00799FEA push 0x00
    Push(c, 0xAC6B7236u);  // 00799FEC push 0xAC6B7236
    c.ecx = c.esp + 0x1Cu;  // 00799FF1 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00799FF5 push ecx
    Push(c, c.edi);  // 00799FF6 push edi
    W32(c.esp + 0x50u, 0x1u);  // 00799FF7 mov dword ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221E4u), 0x0079A005);  // 00799FFF call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 0079A005 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A008 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 0079A00C mov ebp, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0079A00E mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0079A017);  // 0079A012 call 0x0011D640
    c.eax = 0xAC6B7236u;  // 0079A017 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 0079A01C push eax
    Push(c, c.ecx);  // 0079A01D push ecx
    c.eax = c.esp;  // 0079A01E mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0079A020 mov [esp+0x20], esp
    W32(c.eax, c.edi);  // 0079A024 mov [eax], edi
    CallAt(c, 0x0011E570, 0x0079A02B);  // 0079A026 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0079A02B add esp, 0x08
    Push(c, 0x83AB88u);  // 0079A02E push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0079A033 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A03C);  // 0079A037 call 0x0011EB50
    c.edx = R32(0x9220ECu);  // 0079A03C mov edx, [0x009220EC]
    Push(c, c.edx);  // 0079A042 push edx
    c.eax = c.esp + 0x2Cu;  // 0079A043 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0079A047 push eax
    W32(c.esp + 0x44u, 0x2u);  // 0079A048 mov dword ptr [esp+0x44], 0x02
    CallAt(c, R32(0x922B20u), 0x0079A056);  // 0079A050 call [0x00922B20]
    c.ecx = R32(c.eax);  // 0079A056 mov ecx, [eax]
    W32(c.esp + 0x24u, c.ecx);  // 0079A058 mov [esp+0x24], ecx
    c.edx = R32(c.eax + 0x4u);  // 0079A05C mov edx, [eax+0x04]
    W32(c.esp + 0x28u, c.edx);  // 0079A05F mov [esp+0x28], edx
    c.eax = R32(c.eax + 0x8u);  // 0079A063 mov eax, [eax+0x08]
    Push(c, 0x0u);  // 0079A066 push 0x00
    c.ecx = c.esp + 0x28u;  // 0079A068 lea ecx, [esp+0x28]
    W32(c.esp + 0x30u, c.eax);  // 0079A06C mov [esp+0x30], eax
    Push(c, c.ecx);  // 0079A070 push ecx
    c.edx = c.esp + 0x20u;  // 0079A071 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0079A075 push edx
    CallAt(c, R32(0x9222F0u), 0x0079A07C);  // 0079A076 call [0x009222F0]
    c.ecx = R32(0x9220D8u);  // 0079A07C mov ecx, [0x009220D8]
    W32(c.ecx + 0x89Cu, c.eax);  // 0079A082 mov [ecx+0x89C], eax
    c.esp = c.esp + 0x14u;  // 0079A088 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A08B lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0079A08F mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0079A098);  // 0079A093 call 0x0011D640
    Push(c, 0x838A54u);  // 0079A098 push 0x838A54
    c.ecx = c.esp + 0x14u;  // 0079A09D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A0A6);  // 0079A0A1 call 0x0011EB50
    c.edi = R32(0x9220D8u);  // 0079A0A6 mov edi, [0x009220D8]
    Push(c, c.ecx);  // 0079A0AC push ecx
    c.edx = c.esp + 0x14u;  // 0079A0AD lea edx, [esp+0x14]
    c.ecx = c.esp;  // 0079A0B1 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0079A0B3 mov [esp+0x1C], esp
    Push(c, c.edx);  // 0079A0B7 push edx
    W32(c.esp + 0x44u, 0x3u);  // 0079A0B8 mov dword ptr [esp+0x44], 0x03
    c.edi = c.edi + 0x89Cu;  // 0079A0C0 add edi, 0x89C
    CallAt(c, 0x0011D5E0, 0x0079A0CB);  // 0079A0C6 call 0x0011D5E0
    c.eax = R32(c.edi);  // 0079A0CB mov eax, [edi]
    Push(c, c.eax);  // 0079A0CD push eax
    CallAt(c, R32(0x922C44u), 0x0079A0D4);  // 0079A0CE call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0079A0D4 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0079A0D7 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.esi);  // 0079A0DB mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0079A0E4);  // 0079A0DF call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 0079A0E4 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x89Cu);  // 0079A0EA mov eax, [ecx+0x89C]
    c.edx = R32(0x9220ECu);  // 0079A0F0 mov edx, [0x009220EC]
    Push(c, c.eax);  // 0079A0F6 push eax
    Push(c, c.edx);  // 0079A0F7 push edx
    CallAt(c, R32(0x9224FCu), 0x0079A0FE);  // 0079A0F8 call [0x009224FC]
    c.eax = R32(0x9220D8u);  // 0079A0FE mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8A4u);  // 0079A103 mov eax, [eax+0x8A4]
    Push(c, c.eax);  // 0079A109 push eax
    CallAt(c, R32(0x922564u), 0x0079A110);  // 0079A10A call [0x00922564]
    c.ecx = R32(0x9220D8u);  // 0079A110 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x8F8u);  // 0079A116 mov eax, [ecx+0x8F8]
    Push(c, c.eax);  // 0079A11C push eax
    CallAt(c, R32(0x922564u), 0x0079A123);  // 0079A11D call [0x00922564]
    c.edx = R32(0x9220D8u);  // 0079A123 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x898u);  // 0079A129 mov eax, [edx+0x898]
    Push(c, c.eax);  // 0079A12F push eax
    CallAt(c, R32(0x922564u), 0x0079A136);  // 0079A130 call [0x00922564]
    c.eax = R32(0x9220D8u);  // 0079A136 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8F4u);  // 0079A13B mov eax, [eax+0x8F4]
    Push(c, c.eax);  // 0079A141 push eax
    CallAt(c, R32(0x922564u), 0x0079A148);  // 0079A142 call [0x00922564]
    c.ecx = R32(0x9220D8u);  // 0079A148 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x868u);  // 0079A14E mov eax, [ecx+0x868]
    Push(c, c.eax);  // 0079A154 push eax
    CallAt(c, R32(0x922564u), 0x0079A15B);  // 0079A155 call [0x00922564]
    c.edx = R32(0x9220D8u);  // 0079A15B mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x8E8u);  // 0079A161 mov eax, [edx+0x8E8]
    Push(c, c.eax);  // 0079A167 push eax
    CallAt(c, R32(0x922564u), 0x0079A16E);  // 0079A168 call [0x00922564]
    c.eax = R32(0x9220D8u);  // 0079A16E mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x920u);  // 0079A173 mov eax, [eax+0x920]
    Push(c, c.eax);  // 0079A179 push eax
    CallAt(c, R32(0x922564u), 0x0079A180);  // 0079A17A call [0x00922564]
    c.ecx = R32(0x9220D8u);  // 0079A180 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x874u);  // 0079A186 mov eax, [ecx+0x874]
    Push(c, c.eax);  // 0079A18C push eax
    CallAt(c, R32(0x922564u), 0x0079A193);  // 0079A18D call [0x00922564]
    c.edx = R32(0x9220D8u);  // 0079A193 mov edx, [0x009220D8]
    c.eax = R32(c.edx + 0x918u);  // 0079A199 mov eax, [edx+0x918]
    Push(c, c.eax);  // 0079A19F push eax
    CallAt(c, R32(0x922564u), 0x0079A1A6);  // 0079A1A0 call [0x00922564]
    c.eax = R32(0x9220D8u);  // 0079A1A6 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x8DCu);  // 0079A1AB mov eax, [eax+0x8DC]
    Push(c, c.eax);  // 0079A1B1 push eax
    CallAt(c, R32(0x922564u), 0x0079A1B8);  // 0079A1B2 call [0x00922564]
    c.ecx = R32(0x9220D8u);  // 0079A1B8 mov ecx, [0x009220D8]
    c.eax = R32(c.ecx + 0x8A0u);  // 0079A1BE mov eax, [ecx+0x8A0]
    Push(c, c.eax);  // 0079A1C4 push eax
    CallAt(c, R32(0x922540u), 0x0079A1CB);  // 0079A1C5 call [0x00922540]
    c.esp = c.esp + 0x34u;  // 0079A1CB add esp, 0x34
    Push(c, 0x822A30u);  // 0079A1CE push 0x822A30
    c.ecx = c.esp + 0x14u;  // 0079A1D3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0079A1DC);  // 0079A1D7 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 0079A1DC mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0x4u);  // 0079A1E2 mov dword ptr [esp+0x3C], 0x04
    if (ua != 0) {  // 0079A1EA jz 0x0079A1F1
        c.eax = c.eax + 0x6u;  // 0079A1EC add eax, 0x06
        goto loc_0079A1F3;  // 0079A1EF jmp 0x0079A1F3
    }
    c.eax = 0u;  // 0079A1F1 xor eax, eax
loc_0079A1F3:
    Push(c, 0x1u);  // 0079A1F3 push 0x01
    Push(c, 0x0u);  // 0079A1F5 push 0x00
    Push(c, 0x3F800000u);  // 0079A1F7 push 0x3F800000
    Push(c, 0x5B1AF321u);  // 0079A1FC push 0x5B1AF321
    Push(c, c.eax);  // 0079A201 push eax
    CallAt(c, R32(0x922A30u), 0x0079A208);  // 0079A202 call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 0079A208 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0079A20B lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0079A20F mov edi, eax
    W32(c.esp + 0x3Cu, c.esi);  // 0079A211 mov [esp+0x3C], esi
    CallAt(c, 0x0011D640, 0x0079A21A);  // 0079A215 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 0079A21A mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079A221 jz 0x0079A228
        c.eax = c.eax + 0x4u;  // 0079A223 add eax, 0x04
        goto loc_0079A22A;  // 0079A226 jmp 0x0079A22A
    }
    c.eax = 0u;  // 0079A228 xor eax, eax
loc_0079A22A:
    c.esi = R32(c.eax);  // 0079A22A mov esi, [eax]
    Push(c, 0xCu);  // 0079A22C push 0x0C
    CallAt(c, R32(0x922928u), 0x0079A234);  // 0079A22E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0079A234 add esp, 0x04
    if (c.eax != 0) {  // 0079A239 jz 0x0079A24D
        W32(c.eax, 0x7F5BA0u);  // 0079A23B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x797770u);  // 0079A241 mov dword ptr [eax+0x04], 0x797770
        W32(c.eax + 0x8u, c.esi);  // 0079A248 mov [eax+0x08], esi
        goto loc_0079A24F;  // 0079A24B jmp 0x0079A24F
    }
    c.eax = 0u;  // 0079A24D xor eax, eax
loc_0079A24F:
    Push(c, 0x0u);  // 0079A24F push 0x00
    Push(c, c.eax);  // 0079A251 push eax
    Push(c, c.esi);  // 0079A252 push esi
    Push(c, 0x0u);  // 0079A253 push 0x00
    Push(c, 0x0u);  // 0079A255 push 0x00
    Push(c, 0x0u);  // 0079A257 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0079A25F);  // 0079A259 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 0079A25F mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 0079A264 add esp, 0x18
    if (c.eax != 0) {  // 0079A269 jz 0x0079A270
        c.ecx = c.eax + 0x4u;  // 0079A26B lea ecx, [eax+0x04]
        goto loc_0079A272;  // 0079A26E jmp 0x0079A272
    }
    c.ecx = 0u;  // 0079A270 xor ecx, ecx
loc_0079A272:
    c.edx = R32(c.ecx);  // 0079A272 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 0079A274 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 0079A279 push eax
    Push(c, c.ecx);  // 0079A27A push ecx
    c.eax = c.esp;  // 0079A27B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0079A27D mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0079A281 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0079A288);  // 0079A283 call 0x0011E570
    Push(c, c.ebx);  // 0079A288 push ebx
    CallAt(c, R32(0x9221ECu), 0x0079A28F);  // 0079A289 call [0x009221EC]
    Push(c, c.ebp);  // 0079A28F push ebp
    CallAt(c, R32(0x9221ECu), 0x0079A296);  // 0079A290 call [0x009221EC]
    Push(c, 0x0u);  // 0079A296 push 0x00
    Push(c, 0xF95C2FCFu);  // 0079A298 push 0xF95C2FCF
    Push(c, c.edi);  // 0079A29D push edi
    CallAt(c, R32(0x922A34u), 0x0079A2A4);  // 0079A29E call [0x00922A34]
    c.ecx = R32(c.esp + 0x50u);  // 0079A2A4 mov ecx, [esp+0x50]
    c.esp = c.esp + 0x1Cu;  // 0079A2A8 add esp, 0x1C
    c.edi = Pop(c);  // 0079A2AB pop edi
    c.esi = Pop(c);  // 0079A2AC pop esi
    c.ebp = Pop(c);  // 0079A2AD pop ebp
    W32(c.fs_base, c.ecx);  // 0079A2AE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0079A2B5 pop ebx
    c.esp = c.esp + 0x30u;  // 0079A2B6 add esp, 0x30
    return Ret(c);  // 0079A2B9 ret
}

// BroLvl_drageeth_teeth_PillboxDoorsAndChains_RunOn_7A54A0 (007A54A0): the texts pillbox1_doortrig, pillbox2_doortrig, FirstMortarLookat, chk1, friendlychain0, friendlychain0b, friendlychain1, friendlychain2, friendlychain3, friendlychain3b, friendlychain4, friendlychain5, friendlychain_pillbox2, pillbox1_door, pillbox2_door, pillboxfence, DT_AI_node1, DT_AI_1, DT_AI_node2, DT_AI_2, DT_AI_node3, DT_AI_3, BG_Drag_Hot_Action, dragons_teeth_zone5; calls ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, ScriptString_Release, BroLvl_drageeth_GetEntArrayFirst_CallThread_ent_i_i_KASSPASS, BroScr_Exploder, BroLvl_drageeth_GetNodeByTargetname, BroScr_PlayLevelMusic; the script interface's 0x922540, 0x9221C4, 0x922928, 0x92216C, 0x922574, 0x922494, 0x9224A4; an SEH frame
void BroLvl_drageeth_teeth_PillboxDoorsAndChains_RunOn_7A54A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A54A0 push 0xFFFFFFFF
    Push(c, 0x36ADC6u);  // 007A54A2 push 0x36ADC6
    c.eax = R32(c.fs_base);  // 007A54A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A54AD push eax
    W32(c.fs_base, c.esp);  // 007A54AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007A54B5 sub esp, 0x10
    Push(c, c.ebx);  // 007A54B8 push ebx
    Push(c, c.esi);  // 007A54B9 push esi
    Push(c, c.edi);  // 007A54BA push edi
    Push(c, c.ecx);  // 007A54BB push ecx
    c.ecx = c.esp;  // 007A54BC mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A54BE mov [esp+0x10], esp
    Push(c, 0x822E8Cu);  // 007A54C2 push 0x822E8C
    CallAt(c, 0x0011EB50, 0x007A54CC);  // 007A54C7 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A54CC lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A54D0 push eax
    CallAt(c, 0x007942F0, 0x007A54D6);  // 007A54D1 call 0x007942F0
    c.eax = R32(c.eax);  // 007A54D6 mov eax, [eax]
    Push(c, c.eax);  // 007A54D8 push eax
    CallAt(c, R32(0x922540u), 0x007A54DF);  // 007A54D9 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A54DF add esp, 0x08
    c.ecx = c.esp;  // 007A54E2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A54E4 mov [esp+0x10], esp
    Push(c, 0x822604u);  // 007A54E8 push 0x822604
    CallAt(c, 0x0011EB50, 0x007A54F2);  // 007A54ED call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A54F2 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A54F6 push ecx
    CallAt(c, 0x007942F0, 0x007A54FC);  // 007A54F7 call 0x007942F0
    c.eax = R32(c.eax);  // 007A54FC mov eax, [eax]
    Push(c, c.eax);  // 007A54FE push eax
    CallAt(c, R32(0x922540u), 0x007A5505);  // 007A54FF call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5505 add esp, 0x08
    c.ecx = c.esp;  // 007A5508 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A550A mov [esp+0x10], esp
    Push(c, 0x822E78u);  // 007A550E push 0x822E78
    CallAt(c, 0x0011EB50, 0x007A5518);  // 007A5513 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A5518 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A551C push edx
    CallAt(c, 0x007942F0, 0x007A5522);  // 007A551D call 0x007942F0
    c.eax = R32(c.eax);  // 007A5522 mov eax, [eax]
    Push(c, c.eax);  // 007A5524 push eax
    CallAt(c, R32(0x922540u), 0x007A552B);  // 007A5525 call [0x00922540]
    c.esp = c.esp + 0xCu;  // 007A552B add esp, 0x0C
    Push(c, 0x801CF0u);  // 007A552E push 0x801CF0
    c.ecx = c.esp + 0x10u;  // 007A5533 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x007A553C);  // 007A5537 call 0x0011EB50
    Push(c, 0x0u);  // 007A553C push 0x00
    Push(c, 0x0u);  // 007A553E push 0x00
    Push(c, 0x0u);  // 007A5540 push 0x00
    c.eax = c.esp + 0x18u;  // 007A5542 lea eax, [esp+0x18]
    Push(c, 0xEE2890D4u);  // 007A5546 push 0xEE2890D4
    Push(c, c.eax);  // 007A554B push eax
    W32(c.esp + 0x38u, 0x0u);  // 007A554C mov dword ptr [esp+0x38], 0x00
    CallAt(c, R32(0x9221C4u), 0x007A555A);  // 007A5554 call [0x009221C4]
    Push(c, c.eax);  // 007A555A push eax
    CallAt(c, R32(0x922540u), 0x007A5561);  // 007A555B call [0x00922540]
    c.esp = c.esp + 0x18u;  // 007A5561 add esp, 0x18
    c.ecx = c.esp + 0xCu;  // 007A5564 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007A5568 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A5575);  // 007A5570 call 0x0011D640
    Push(c, c.ecx);  // 007A5575 push ecx
    c.ecx = c.esp;  // 007A5576 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5578 mov [esp+0x10], esp
    Push(c, 0x822E50u);  // 007A557C push 0x822E50
    CallAt(c, 0x0011EB50, 0x007A5586);  // 007A5581 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A5586 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A558A push ecx
    CallAt(c, 0x007942F0, 0x007A5590);  // 007A558B call 0x007942F0
    c.eax = R32(c.eax);  // 007A5590 mov eax, [eax]
    Push(c, c.eax);  // 007A5592 push eax
    CallAt(c, R32(0x922540u), 0x007A5599);  // 007A5593 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5599 add esp, 0x08
    c.ecx = c.esp;  // 007A559C mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A559E mov [esp+0x10], esp
    Push(c, 0x822E40u);  // 007A55A2 push 0x822E40
    CallAt(c, 0x0011EB50, 0x007A55AC);  // 007A55A7 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A55AC lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A55B0 push edx
    CallAt(c, 0x007942F0, 0x007A55B6);  // 007A55B1 call 0x007942F0
    c.eax = R32(c.eax);  // 007A55B6 mov eax, [eax]
    Push(c, c.eax);  // 007A55B8 push eax
    CallAt(c, R32(0x922540u), 0x007A55BF);  // 007A55B9 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A55BF add esp, 0x08
    c.ecx = c.esp;  // 007A55C2 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A55C4 mov [esp+0x10], esp
    Push(c, 0x822E30u);  // 007A55C8 push 0x822E30
    CallAt(c, 0x0011EB50, 0x007A55D2);  // 007A55CD call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A55D2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A55D6 push eax
    CallAt(c, 0x007942F0, 0x007A55DC);  // 007A55D7 call 0x007942F0
    c.eax = R32(c.eax);  // 007A55DC mov eax, [eax]
    Push(c, c.eax);  // 007A55DE push eax
    CallAt(c, R32(0x922540u), 0x007A55E5);  // 007A55DF call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A55E5 add esp, 0x08
    c.ecx = c.esp;  // 007A55E8 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A55EA mov [esp+0x10], esp
    Push(c, 0x822E20u);  // 007A55EE push 0x822E20
    CallAt(c, 0x0011EB50, 0x007A55F8);  // 007A55F3 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A55F8 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A55FC push ecx
    CallAt(c, 0x007942F0, 0x007A5602);  // 007A55FD call 0x007942F0
    c.eax = R32(c.eax);  // 007A5602 mov eax, [eax]
    Push(c, c.eax);  // 007A5604 push eax
    CallAt(c, R32(0x922540u), 0x007A560B);  // 007A5605 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A560B add esp, 0x08
    c.ecx = c.esp;  // 007A560E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5610 mov [esp+0x10], esp
    Push(c, 0x822E10u);  // 007A5614 push 0x822E10
    CallAt(c, 0x0011EB50, 0x007A561E);  // 007A5619 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A561E lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A5622 push edx
    CallAt(c, 0x007942F0, 0x007A5628);  // 007A5623 call 0x007942F0
    c.eax = R32(c.eax);  // 007A5628 mov eax, [eax]
    Push(c, c.eax);  // 007A562A push eax
    CallAt(c, R32(0x922540u), 0x007A5631);  // 007A562B call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5631 add esp, 0x08
    c.ecx = c.esp;  // 007A5634 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5636 mov [esp+0x10], esp
    Push(c, 0x822E00u);  // 007A563A push 0x822E00
    CallAt(c, 0x0011EB50, 0x007A5644);  // 007A563F call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A5644 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A5648 push eax
    CallAt(c, 0x007942F0, 0x007A564E);  // 007A5649 call 0x007942F0
    c.eax = R32(c.eax);  // 007A564E mov eax, [eax]
    Push(c, c.eax);  // 007A5650 push eax
    CallAt(c, R32(0x922540u), 0x007A5657);  // 007A5651 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A5657 add esp, 0x08
    c.ecx = c.esp;  // 007A565A mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A565C mov [esp+0x10], esp
    Push(c, 0x822DF0u);  // 007A5660 push 0x822DF0
    CallAt(c, 0x0011EB50, 0x007A566A);  // 007A5665 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A566A lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A566E push ecx
    CallAt(c, 0x007942F0, 0x007A5674);  // 007A566F call 0x007942F0
    c.eax = R32(c.eax);  // 007A5674 mov eax, [eax]
    Push(c, c.eax);  // 007A5676 push eax
    CallAt(c, R32(0x922540u), 0x007A567D);  // 007A5677 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A567D add esp, 0x08
    c.ecx = c.esp;  // 007A5680 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5682 mov [esp+0x10], esp
    Push(c, 0x8225F4u);  // 007A5686 push 0x8225F4
    CallAt(c, 0x0011EB50, 0x007A5690);  // 007A568B call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A5690 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A5694 push edx
    CallAt(c, 0x007942F0, 0x007A569A);  // 007A5695 call 0x007942F0
    c.eax = R32(c.eax);  // 007A569A mov eax, [eax]
    Push(c, c.eax);  // 007A569C push eax
    CallAt(c, R32(0x922540u), 0x007A56A3);  // 007A569D call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A56A3 add esp, 0x08
    c.ecx = c.esp;  // 007A56A6 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A56A8 mov [esp+0x10], esp
    Push(c, 0x822DD8u);  // 007A56AC push 0x822DD8
    CallAt(c, 0x0011EB50, 0x007A56B6);  // 007A56B1 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A56B6 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A56BA push eax
    CallAt(c, 0x007942F0, 0x007A56C0);  // 007A56BB call 0x007942F0
    c.eax = R32(c.eax);  // 007A56C0 mov eax, [eax]
    Push(c, c.eax);  // 007A56C2 push eax
    CallAt(c, R32(0x922540u), 0x007A56C9);  // 007A56C3 call [0x00922540]
    c.esp = c.esp + 0x8u;  // 007A56C9 add esp, 0x08
    W32(c.esp + 0x10u, c.esp);  // 007A56CC mov [esp+0x10], esp
    c.eax = c.esp;  // 007A56D0 mov eax, esp
    Push(c, c.ecx);  // 007A56D2 push ecx
    c.ecx = c.esp;  // 007A56D3 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A56D5 mov [esp+0x14], esp
    W32(c.eax, 0x1u);  // 007A56D9 mov dword ptr [eax], 0x01
    Push(c, 0x822D88u);  // 007A56DF push 0x822D88
    CallAt(c, 0x0011EB50, 0x007A56E9);  // 007A56E4 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A56EE);  // 007A56E9 call 0x007950B0
    c.esp = c.esp + 0x4u;  // 007A56EE add esp, 0x04
    W32(c.esp + 0x10u, c.esp);  // 007A56F1 mov [esp+0x10], esp
    c.eax = c.esp;  // 007A56F5 mov eax, esp
    Push(c, c.ecx);  // 007A56F7 push ecx
    c.ecx = c.esp;  // 007A56F8 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A56FA mov [esp+0x14], esp
    Push(c, 0x822D78u);  // 007A56FE push 0x822D78
    W32(c.eax, 0x1u);  // 007A5703 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A570E);  // 007A5709 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A5713);  // 007A570E call 0x007950B0
    c.eax = R32(0x9220D8u);  // 007A5713 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A5718 add esp, 0x08
    if (c.eax != 0) {  // 007A571D jz 0x007A5724
        c.eax = c.eax + 0x4u;  // 007A571F add eax, 0x04
        goto loc_007A5726;  // 007A5722 jmp 0x007A5726
    }
    c.eax = 0u;  // 007A5724 xor eax, eax
loc_007A5726:
    c.esi = R32(c.eax);  // 007A5726 mov esi, [eax]
    Push(c, 0xCu);  // 007A5728 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A5730);  // 007A572A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A5730 add esp, 0x04
    if (c.eax != 0) {  // 007A5735 jz 0x007A5749
        W32(c.eax, 0x7F5BA0u);  // 007A5737 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A4AB0u);  // 007A573D mov dword ptr [eax+0x04], 0x7A4AB0
        W32(c.eax + 0x8u, c.esi);  // 007A5744 mov [eax+0x08], esi
        goto loc_007A574B;  // 007A5747 jmp 0x007A574B
    }
    c.eax = 0u;  // 007A5749 xor eax, eax
loc_007A574B:
    Push(c, 0x0u);  // 007A574B push 0x00
    Push(c, c.eax);  // 007A574D push eax
    Push(c, c.esi);  // 007A574E push esi
    Push(c, 0x0u);  // 007A574F push 0x00
    Push(c, 0x0u);  // 007A5751 push 0x00
    Push(c, 0x0u);  // 007A5753 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A575B);  // 007A5755 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A575B add esp, 0x14
    c.ecx = c.esp;  // 007A575E mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5760 mov [esp+0x10], esp
    Push(c, 0x822618u);  // 007A5764 push 0x822618
    CallAt(c, 0x0011EB50, 0x007A576E);  // 007A5769 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A576E lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A5772 push ecx
    CallAt(c, 0x007942F0, 0x007A5778);  // 007A5773 call 0x007942F0
    c.edx = R32(c.esp + 0x14u);  // 007A5778 mov edx, [esp+0x14]
    Push(c, c.edx);  // 007A577C push edx
    CallAt(c, R32(0x922574u), 0x007A5783);  // 007A577D call [0x00922574]
    c.eax = R32(0x9220D8u);  // 007A5783 mov eax, [0x009220D8]
    c.esp = c.esp + 0xCu;  // 007A5788 add esp, 0x0C
    if (c.eax != 0) {  // 007A578D jz 0x007A5794
        c.ecx = c.eax + 0x4u;  // 007A578F lea ecx, [eax+0x04]
        goto loc_007A5796;  // 007A5792 jmp 0x007A5796
    }
    c.ecx = 0u;  // 007A5794 xor ecx, ecx
loc_007A5796:
    Push(c, c.ecx);  // 007A5796 push ecx
    c.eax = c.esp;  // 007A5797 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5799 mov [esp+0x10], esp
    Push(c, c.ecx);  // 007A579D push ecx
    W32(c.eax, 0x1u);  // 007A579E mov dword ptr [eax], 0x01
    c.ecx = R32(c.ecx);  // 007A57A4 mov ecx, [ecx]
    c.eax = c.esp;  // 007A57A6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A57A8 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 007A57AC mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x007A57B3);  // 007A57AE call 0x001A9BF0
    c.eax = R32(0x9220D8u);  // 007A57B3 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A57B8 add esp, 0x08
    if (c.eax != 0) {  // 007A57BD jz 0x007A57C4
        c.eax = c.eax + 0x4u;  // 007A57BF add eax, 0x04
        goto loc_007A57C6;  // 007A57C2 jmp 0x007A57C6
    }
    c.eax = 0u;  // 007A57C4 xor eax, eax
loc_007A57C6:
    c.esi = R32(c.eax);  // 007A57C6 mov esi, [eax]
    Push(c, 0xCu);  // 007A57C8 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A57D0);  // 007A57CA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A57D0 add esp, 0x04
    if (c.eax != 0) {  // 007A57D5 jz 0x007A57E9
        W32(c.eax, 0x7F5BA0u);  // 007A57D7 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79F4C0u);  // 007A57DD mov dword ptr [eax+0x04], 0x79F4C0
        W32(c.eax + 0x8u, c.esi);  // 007A57E4 mov [eax+0x08], esi
        goto loc_007A57EB;  // 007A57E7 jmp 0x007A57EB
    }
    c.eax = 0u;  // 007A57E9 xor eax, eax
loc_007A57EB:
    Push(c, 0x0u);  // 007A57EB push 0x00
    Push(c, c.eax);  // 007A57ED push eax
    Push(c, c.esi);  // 007A57EE push esi
    Push(c, 0x0u);  // 007A57EF push 0x00
    Push(c, 0x0u);  // 007A57F1 push 0x00
    Push(c, 0x0u);  // 007A57F3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A57FB);  // 007A57F5 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A57FB mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A5800 add esp, 0x18
    if (c.eax != 0) {  // 007A5805 jz 0x007A580C
        c.eax = c.eax + 0x4u;  // 007A5807 add eax, 0x04
        goto loc_007A580E;  // 007A580A jmp 0x007A580E
    }
    c.eax = 0u;  // 007A580C xor eax, eax
loc_007A580E:
    c.esi = R32(c.eax);  // 007A580E mov esi, [eax]
    Push(c, 0xCu);  // 007A5810 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A5818);  // 007A5812 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A5818 add esp, 0x04
    if (c.eax != 0) {  // 007A581D jz 0x007A5831
        W32(c.eax, 0x7F5BA0u);  // 007A581F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x798810u);  // 007A5825 mov dword ptr [eax+0x04], 0x798810
        W32(c.eax + 0x8u, c.esi);  // 007A582C mov [eax+0x08], esi
        goto loc_007A5833;  // 007A582F jmp 0x007A5833
    }
    c.eax = 0u;  // 007A5831 xor eax, eax
loc_007A5833:
    Push(c, 0x0u);  // 007A5833 push 0x00
    Push(c, c.eax);  // 007A5835 push eax
    Push(c, c.esi);  // 007A5836 push esi
    Push(c, 0x0u);  // 007A5837 push 0x00
    Push(c, 0x0u);  // 007A5839 push 0x00
    Push(c, 0x0u);  // 007A583B push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A5843);  // 007A583D call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A5843 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A5848 add esp, 0x18
    if (c.eax != 0) {  // 007A584D jz 0x007A5854
        c.esi = c.eax + 0x4u;  // 007A584F lea esi, [eax+0x04]
        goto loc_007A5856;  // 007A5852 jmp 0x007A5856
    }
    c.esi = 0u;  // 007A5854 xor esi, esi
loc_007A5856:
    Push(c, c.ecx);  // 007A5856 push ecx
    c.ecx = c.esp;  // 007A5857 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 007A5859 mov [esp+0x10], esp
    Push(c, 0x8231D8u);  // 007A585D push 0x8231D8
    CallAt(c, 0x0011EB50, 0x007A5867);  // 007A5862 call 0x0011EB50
    c.edx = c.esp + 0x10u;  // 007A5867 lea edx, [esp+0x10]
    Push(c, c.edx);  // 007A586B push edx
    CallAt(c, 0x00794360, 0x007A5871);  // 007A586C call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A5871 add esp, 0x04
    c.ecx = c.esp;  // 007A5874 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A5876 mov [esp+0x18], esp
    Push(c, 0x8231D0u);  // 007A587A push 0x8231D0
    c.edi = c.eax;  // 007A587F mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A5886);  // 007A5881 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 007A5886 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007A588A push eax
    CallAt(c, 0x007942F0, 0x007A5890);  // 007A588B call 0x007942F0
    c.esi = R32(c.esi);  // 007A5890 mov esi, [esi]
    Push(c, 0x14u);  // 007A5892 push 0x14
    c.ebx = c.eax;  // 007A5894 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x007A589C);  // 007A5896 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A589C add esp, 0x0C
    if (c.eax != 0) {  // 007A58A1 jz 0x007A58BF
        W32(c.eax, 0x81A3A8u);  // 007A58A3 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A58A9 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A58B0 mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 007A58B3 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 007A58B5 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 007A58B8 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 007A58BA mov [eax+0x10], edx
        goto loc_007A58C1;  // 007A58BD jmp 0x007A58C1
    }
    c.eax = 0u;  // 007A58BF xor eax, eax
loc_007A58C1:
    Push(c, 0x0u);  // 007A58C1 push 0x00
    Push(c, c.eax);  // 007A58C3 push eax
    Push(c, c.esi);  // 007A58C4 push esi
    Push(c, 0x0u);  // 007A58C5 push 0x00
    Push(c, 0x0u);  // 007A58C7 push 0x00
    Push(c, 0x0u);  // 007A58C9 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A58D1);  // 007A58CB call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A58D1 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A58D6 add esp, 0x18
    if (c.eax != 0) {  // 007A58DB jz 0x007A58E2
        c.esi = c.eax + 0x4u;  // 007A58DD lea esi, [eax+0x04]
        goto loc_007A58E4;  // 007A58E0 jmp 0x007A58E4
    }
    c.esi = 0u;  // 007A58E2 xor esi, esi
loc_007A58E4:
    Push(c, c.ecx);  // 007A58E4 push ecx
    c.ecx = c.esp;  // 007A58E5 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A58E7 mov [esp+0x1C], esp
    Push(c, 0x8231C4u);  // 007A58EB push 0x8231C4
    CallAt(c, 0x0011EB50, 0x007A58F5);  // 007A58F0 call 0x0011EB50
    c.eax = c.esp + 0x1Cu;  // 007A58F5 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007A58F9 push eax
    CallAt(c, 0x00794360, 0x007A58FF);  // 007A58FA call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A58FF add esp, 0x04
    c.ecx = c.esp;  // 007A5902 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A5904 mov [esp+0x18], esp
    Push(c, 0x8231BCu);  // 007A5908 push 0x8231BC
    c.edi = c.eax;  // 007A590D mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A5914);  // 007A590F call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 007A5914 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007A5918 push ecx
    CallAt(c, 0x007942F0, 0x007A591E);  // 007A5919 call 0x007942F0
    c.esi = R32(c.esi);  // 007A591E mov esi, [esi]
    Push(c, 0x14u);  // 007A5920 push 0x14
    c.ebx = c.eax;  // 007A5922 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x007A592A);  // 007A5924 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A592A add esp, 0x0C
    if (c.eax != 0) {  // 007A592F jz 0x007A594D
        W32(c.eax, 0x81A3A8u);  // 007A5931 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A5937 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A593E mov [eax+0x08], esi
        c.edx = R32(c.ebx);  // 007A5941 mov edx, [ebx]
        W32(c.eax + 0xCu, c.edx);  // 007A5943 mov [eax+0x0C], edx
        c.ecx = R32(c.edi);  // 007A5946 mov ecx, [edi]
        W32(c.eax + 0x10u, c.ecx);  // 007A5948 mov [eax+0x10], ecx
        goto loc_007A594F;  // 007A594B jmp 0x007A594F
    }
    c.eax = 0u;  // 007A594D xor eax, eax
loc_007A594F:
    Push(c, 0x0u);  // 007A594F push 0x00
    Push(c, c.eax);  // 007A5951 push eax
    Push(c, c.esi);  // 007A5952 push esi
    Push(c, 0x0u);  // 007A5953 push 0x00
    Push(c, 0x0u);  // 007A5955 push 0x00
    Push(c, 0x0u);  // 007A5957 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A595F);  // 007A5959 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A595F mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A5964 add esp, 0x18
    if (c.eax != 0) {  // 007A5969 jz 0x007A5970
        c.esi = c.eax + 0x4u;  // 007A596B lea esi, [eax+0x04]
        goto loc_007A5972;  // 007A596E jmp 0x007A5972
    }
    c.esi = 0u;  // 007A5970 xor esi, esi
loc_007A5972:
    Push(c, c.ecx);  // 007A5972 push ecx
    c.ecx = c.esp;  // 007A5973 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A5975 mov [esp+0x1C], esp
    Push(c, 0x8231B0u);  // 007A5979 push 0x8231B0
    CallAt(c, 0x0011EB50, 0x007A5983);  // 007A597E call 0x0011EB50
    c.edx = c.esp + 0x1Cu;  // 007A5983 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 007A5987 push edx
    CallAt(c, 0x00794360, 0x007A598D);  // 007A5988 call 0x00794360
    c.esp = c.esp + 0x4u;  // 007A598D add esp, 0x04
    c.ecx = c.esp;  // 007A5990 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 007A5992 mov [esp+0x18], esp
    Push(c, 0x8231A8u);  // 007A5996 push 0x8231A8
    c.edi = c.eax;  // 007A599B mov edi, eax
    CallAt(c, 0x0011EB50, 0x007A59A2);  // 007A599D call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A59A2 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A59A6 push eax
    CallAt(c, 0x007942F0, 0x007A59AC);  // 007A59A7 call 0x007942F0
    c.esi = R32(c.esi);  // 007A59AC mov esi, [esi]
    Push(c, 0x14u);  // 007A59AE push 0x14
    c.ebx = c.eax;  // 007A59B0 mov ebx, eax
    CallAt(c, R32(0x922928u), 0x007A59B8);  // 007A59B2 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 007A59B8 add esp, 0x0C
    if (c.eax != 0) {  // 007A59BD jz 0x007A59DB
        W32(c.eax, 0x81A3A8u);  // 007A59BF mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x792C90u);  // 007A59C5 mov dword ptr [eax+0x04], 0x792C90
        W32(c.eax + 0x8u, c.esi);  // 007A59CC mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 007A59CF mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 007A59D1 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 007A59D4 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 007A59D6 mov [eax+0x10], edx
        goto loc_007A59DD;  // 007A59D9 jmp 0x007A59DD
    }
    c.eax = 0u;  // 007A59DB xor eax, eax
loc_007A59DD:
    Push(c, 0x0u);  // 007A59DD push 0x00
    Push(c, c.eax);  // 007A59DF push eax
    Push(c, c.esi);  // 007A59E0 push esi
    Push(c, 0x0u);  // 007A59E1 push 0x00
    Push(c, 0x0u);  // 007A59E3 push 0x00
    Push(c, 0x0u);  // 007A59E5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A59ED);  // 007A59E7 call [0x0092216C]
    c.esp = c.esp + 0x14u;  // 007A59ED add esp, 0x14
    c.ecx = c.esp;  // 007A59F0 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007A59F2 mov [esp+0x1C], esp
    Push(c, 0x8224E0u);  // 007A59F6 push 0x8224E0
    CallAt(c, 0x0011EB50, 0x007A5A00);  // 007A59FB call 0x0011EB50
    CallAt(c, 0x00182670, 0x007A5A05);  // 007A5A00 call 0x00182670
    c.esp = c.esp + 0x4u;  // 007A5A05 add esp, 0x04
    Push(c, 0x8226CCu);  // 007A5A08 push 0x8226CC
    c.ecx = c.esp + 0x14u;  // 007A5A0D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A5A16);  // 007A5A11 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 007A5A16 lea eax, [esp+0x10]
    Push(c, c.eax);  // 007A5A1A push eax
    W32(c.esp + 0x28u, 0x1u);  // 007A5A1B mov dword ptr [esp+0x28], 0x01
    CallAt(c, R32(0x922494u), 0x007A5A29);  // 007A5A23 call [0x00922494]
    Push(c, 0xBF800000u);  // 007A5A29 push 0xBF800000
    Push(c, c.eax);  // 007A5A2E push eax
    CallAt(c, R32(0x9224A4u), 0x007A5A35);  // 007A5A2F call [0x009224A4]
    c.esp = c.esp + 0xCu;  // 007A5A35 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 007A5A38 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 007A5A3C mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A5A49);  // 007A5A44 call 0x0011D640
    c.ecx = R32(c.esp + 0x1Cu);  // 007A5A49 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 007A5A4D pop edi
    c.esi = Pop(c);  // 007A5A4E pop esi
    W32(c.fs_base, c.ecx);  // 007A5A4F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A5A56 pop ebx
    c.esp = c.esp + 0x1Cu;  // 007A5A57 add esp, 0x1C
    return Ret(c);  // 007A5A5A ret
}

// BroLvl_drageeth_teeth_Event14BloomIgc_WaitTill_7A65A0 (007A65A0): the texts BG_MX_DRA_E14, Bloom_IGC_left, Bloom_IGC_right, DRA_E14_L, DRA_E14_R, event14; calls BroLvl_drageeth_SpawnOriginSound, BroLvl_drageeth_SetSightFlagsIfAlive, ScriptString_FromText, BroLvl_drageeth_MusicStop_Wait, ScriptString_Release, BroLvl_drageeth_teeth_SetCutsceneModels_WaitOnObject_791A90, Scr_WaitTill, Scr_WaitFrames, BroLvl_drageeth_SetSightFlagsIfAliveB, BroLvl_drageeth_Wait_794DB0; the script interface's 0x922E0C, 0x922928, 0x92216C, 0x9221C4, 0x9221E4, 0x922A30, 0x9221EC, 0x922A34, 0x922168, 0x92218C; an SEH frame
void BroLvl_drageeth_teeth_Event14BloomIgc_WaitTill_7A65A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A65A0 push 0xFFFFFFFF
    Push(c, 0x36AE1Cu);  // 007A65A2 push 0x36AE1C
    c.eax = R32(c.fs_base);  // 007A65A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A65AD push eax
    W32(c.fs_base, c.esp);  // 007A65AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007A65B5 push ecx
    c.eax = R32(0x9220D8u);  // 007A65B6 mov eax, [0x009220D8]
    Push(c, c.ebx);  // 007A65BB push ebx
    Push(c, c.ebp);  // 007A65BC push ebp
    Push(c, c.esi);  // 007A65BD push esi
    Push(c, c.edi);  // 007A65BE push edi
    c.ebp = 0u;  // 007A65BF xor ebp, ebp
    W32(c.eax + 0x908u, c.ebp);  // 007A65C1 mov [eax+0x908], ebp
    c.ecx = R32(0x9220ECu);  // 007A65C7 mov ecx, [0x009220EC]
    c.edi = 0x1u;  // 007A65CD mov edi, 0x01
    Push(c, c.edi);  // 007A65D2 push edi
    Push(c, c.ecx);  // 007A65D3 push ecx
    CallAt(c, R32(0x922E0Cu), 0x007A65DA);  // 007A65D4 call [0x00922E0C]
    c.eax = R32(0x9220D8u);  // 007A65DA mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A65DF add esp, 0x08
    if (c.eax != c.ebp) {  // 007A65E4 jz 0x007A65EB
        c.ecx = c.eax + 0x4u;  // 007A65E6 lea ecx, [eax+0x04]
        goto loc_007A65ED;  // 007A65E9 jmp 0x007A65ED
    }
    c.ecx = 0u;  // 007A65EB xor ecx, ecx
loc_007A65ED:
    LoadSS(c, 0, R32(0x83EB24u));  // 007A65ED movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 007A65F5 push ecx
    c.eax = c.esp;  // 007A65F6 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A65F8 mov [esp+0x14], esp
    W32(c.eax, c.xmm[0].u[0]);  // 007A65FC movss [eax], xmm0
    c.edx = R32(c.ecx);  // 007A6600 mov edx, [ecx]
    Push(c, c.ecx);  // 007A6602 push ecx
    c.eax = c.esp;  // 007A6603 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A6605 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 007A6609 mov [eax], edx
    CallAt(c, 0x00794CA0, 0x007A6610);  // 007A660B call 0x00794CA0
    c.eax = R32(0x9220D8u);  // 007A6610 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A6615 add esp, 0x08
    if (c.eax != c.ebp) {  // 007A661A jz 0x007A6621
        c.ecx = c.eax + 0x4u;  // 007A661C lea ecx, [eax+0x04]
        goto loc_007A6623;  // 007A661F jmp 0x007A6623
    }
    c.ecx = 0u;  // 007A6621 xor ecx, ecx
loc_007A6623:
    Push(c, c.ecx);  // 007A6623 push ecx
    c.ecx = R32(c.ecx);  // 007A6624 mov ecx, [ecx]
    c.eax = c.esp;  // 007A6626 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A6628 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 007A662C mov [eax], ecx
    CallAt(c, 0x007920D0, 0x007A6633);  // 007A662E call 0x007920D0
    c.ecx = c.esp;  // 007A6633 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007A6635 mov [esp+0x14], esp
    Push(c, 0x823444u);  // 007A6639 push 0x823444
    CallAt(c, 0x0011EB50, 0x007A6643);  // 007A663E call 0x0011EB50
    CallAt(c, 0x00792070, 0x007A6648);  // 007A6643 call 0x00792070
    c.eax = R32(0x9220D8u);  // 007A6648 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A664D add esp, 0x04
    if (c.eax != c.ebp) {  // 007A6652 jz 0x007A6659
        c.eax = c.eax + 0x4u;  // 007A6654 add eax, 0x04
        goto loc_007A665B;  // 007A6657 jmp 0x007A665B
    }
    c.eax = 0u;  // 007A6659 xor eax, eax
loc_007A665B:
    c.esi = R32(c.eax);  // 007A665B mov esi, [eax]
    Push(c, 0xCu);  // 007A665D push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6665);  // 007A665F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6665 add esp, 0x04
    if (c.eax != c.ebp) {  // 007A666A jz 0x007A667E
        W32(c.eax, 0x7F5BA0u);  // 007A666C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x792BE0u);  // 007A6672 mov dword ptr [eax+0x04], 0x792BE0
        W32(c.eax + 0x8u, c.esi);  // 007A6679 mov [eax+0x08], esi
        goto loc_007A6680;  // 007A667C jmp 0x007A6680
    }
    c.eax = 0u;  // 007A667E xor eax, eax
loc_007A6680:
    Push(c, c.ebp);  // 007A6680 push ebp
    Push(c, c.eax);  // 007A6681 push eax
    Push(c, c.esi);  // 007A6682 push esi
    Push(c, c.ebp);  // 007A6683 push ebp
    Push(c, c.ebp);  // 007A6684 push ebp
    Push(c, c.ebp);  // 007A6685 push ebp
    CallAt(c, R32(0x92216Cu), 0x007A668C);  // 007A6686 call [0x0092216C]
    c.edx = R32(0x9220D8u);  // 007A668C mov edx, [0x009220D8]
    W32(c.edx + 0x8E0u, c.edi);  // 007A6692 mov [edx+0x8E0], edi
    c.eax = R32(0x9220D8u);  // 007A6698 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A669D add esp, 0x18
    if (c.eax != c.ebp) {  // 007A66A2 jz 0x007A66A9
        c.eax = c.eax + 0x4u;  // 007A66A4 add eax, 0x04
        goto loc_007A66AB;  // 007A66A7 jmp 0x007A66AB
    }
    c.eax = 0u;  // 007A66A9 xor eax, eax
loc_007A66AB:
    c.esi = R32(c.eax);  // 007A66AB mov esi, [eax]
    Push(c, 0xCu);  // 007A66AD push 0x0C
    CallAt(c, R32(0x922928u), 0x007A66B5);  // 007A66AF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A66B5 add esp, 0x04
    if (c.eax != c.ebp) {  // 007A66BA jz 0x007A66CE
        W32(c.eax, 0x7F5BA0u);  // 007A66BC mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x795980u);  // 007A66C2 mov dword ptr [eax+0x04], 0x795980
        W32(c.eax + 0x8u, c.esi);  // 007A66C9 mov [eax+0x08], esi
        goto loc_007A66D0;  // 007A66CC jmp 0x007A66D0
    }
    c.eax = 0u;  // 007A66CE xor eax, eax
loc_007A66D0:
    Push(c, c.ebp);  // 007A66D0 push ebp
    Push(c, c.eax);  // 007A66D1 push eax
    Push(c, c.esi);  // 007A66D2 push esi
    Push(c, c.ebp);  // 007A66D3 push ebp
    Push(c, c.ebp);  // 007A66D4 push ebp
    Push(c, c.ebp);  // 007A66D5 push ebp
    CallAt(c, R32(0x92216Cu), 0x007A66DC);  // 007A66D6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A66DC add esp, 0x18
    Push(c, 0x823434u);  // 007A66DF push 0x823434
    c.ecx = c.esp + 0x14u;  // 007A66E4 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A66ED);  // 007A66E8 call 0x0011EB50
    Push(c, c.ebp);  // 007A66ED push ebp
    Push(c, c.ebp);  // 007A66EE push ebp
    Push(c, c.ebp);  // 007A66EF push ebp
    c.eax = c.esp + 0x1Cu;  // 007A66F0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007A66F4 push 0xD786B4C
    Push(c, c.eax);  // 007A66F9 push eax
    W32(c.esp + 0x30u, c.ebp);  // 007A66FA mov [esp+0x30], ebp
    CallAt(c, R32(0x9221C4u), 0x007A6704);  // 007A66FE call [0x009221C4]
    c.ebx = c.ebx | 0xFFFFFFFFu;  // 007A6704 or ebx, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 007A6707 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A670A lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007A670E mov esi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 007A6710 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x007A6719);  // 007A6714 call 0x0011D640
    Push(c, 0x823424u);  // 007A6719 push 0x823424
    c.ecx = c.esp + 0x14u;  // 007A671E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A6727);  // 007A6722 call 0x0011EB50
    Push(c, c.ebp);  // 007A6727 push ebp
    Push(c, c.ebp);  // 007A6728 push ebp
    Push(c, c.ebp);  // 007A6729 push ebp
    c.ecx = c.esp + 0x1Cu;  // 007A672A lea ecx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 007A672E push 0xD786B4C
    Push(c, c.ecx);  // 007A6733 push ecx
    W32(c.esp + 0x30u, c.edi);  // 007A6734 mov [esp+0x30], edi
    CallAt(c, R32(0x9221C4u), 0x007A673E);  // 007A6738 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007A673E add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A6741 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 007A6745 mov edi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 007A6747 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x007A6750);  // 007A674B call 0x0011D640
    c.ecx = R32(0x9220D8u);  // 007A6750 mov ecx, [0x009220D8]
    if (c.ecx != c.ebp) {  // 007A6758 jz 0x007A675F
        c.ecx = c.ecx + 0x4u;  // 007A675A add ecx, 0x04
        goto loc_007A6761;  // 007A675D jmp 0x007A6761
    }
    c.ecx = 0u;  // 007A675F xor ecx, ecx
loc_007A6761:
    c.edx = R32(c.ecx);  // 007A6761 mov edx, [ecx]
    Push(c, c.ecx);  // 007A6763 push ecx
    c.eax = c.esp;  // 007A6764 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A6766 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 007A676A mov [eax], edx
    CallAt(c, 0x00791A90, 0x007A6771);  // 007A676C call 0x00791A90
    c.esp = c.esp + 0x4u;  // 007A6771 add esp, 0x04
    Push(c, 0x823418u);  // 007A6774 push 0x823418
    c.ecx = c.esp + 0x14u;  // 007A6779 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A6782);  // 007A677D call 0x0011EB50
    Push(c, c.ebp);  // 007A6782 push ebp
    Push(c, c.ebp);  // 007A6783 push ebp
    Push(c, 0xAC6B7235u);  // 007A6784 push 0xAC6B7235
    c.eax = c.esp + 0x1Cu;  // 007A6789 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007A678D push eax
    Push(c, c.esi);  // 007A678E push esi
    W32(c.esp + 0x30u, 0x2u);  // 007A678F mov dword ptr [esp+0x30], 0x02
    CallAt(c, R32(0x9221E4u), 0x007A679D);  // 007A6797 call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 007A679D add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A67A0 lea ecx, [esp+0x10]
    c.ebp = c.eax;  // 007A67A4 mov ebp, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 007A67A6 mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x007A67AF);  // 007A67AA call 0x0011D640
    c.eax = 0xAC6B7235u;  // 007A67AF mov eax, 0xAC6B7235
    Push(c, c.eax);  // 007A67B4 push eax
    Push(c, c.ecx);  // 007A67B5 push ecx
    c.eax = c.esp;  // 007A67B6 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A67B8 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 007A67BC mov [eax], esi
    CallAt(c, 0x0011E570, 0x007A67C3);  // 007A67BE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007A67C3 add esp, 0x08
    Push(c, 0x82340Cu);  // 007A67C6 push 0x82340C
    c.ecx = c.esp + 0x14u;  // 007A67CB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A67D4);  // 007A67CF call 0x0011EB50
    Push(c, 0x0u);  // 007A67D4 push 0x00
    Push(c, 0x0u);  // 007A67D6 push 0x00
    Push(c, 0xAC6B7236u);  // 007A67D8 push 0xAC6B7236
    c.ecx = c.esp + 0x1Cu;  // 007A67DD lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 007A67E1 push ecx
    Push(c, c.edi);  // 007A67E2 push edi
    W32(c.esp + 0x30u, 0x3u);  // 007A67E3 mov dword ptr [esp+0x30], 0x03
    CallAt(c, R32(0x9221E4u), 0x007A67F1);  // 007A67EB call [0x009221E4]
    c.esp = c.esp + 0x14u;  // 007A67F1 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A67F4 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 007A67F8 mov esi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 007A67FA mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x007A6803);  // 007A67FE call 0x0011D640
    c.eax = 0xAC6B7236u;  // 007A6803 mov eax, 0xAC6B7236
    Push(c, c.eax);  // 007A6808 push eax
    Push(c, c.ecx);  // 007A6809 push ecx
    c.eax = c.esp;  // 007A680A mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A680C mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 007A6810 mov [eax], edi
    CallAt(c, 0x0011E570, 0x007A6817);  // 007A6812 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007A6817 add esp, 0x08
    Push(c, 0x823404u);  // 007A681A push 0x823404
    c.ecx = c.esp + 0x14u;  // 007A681F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007A6828);  // 007A6823 call 0x0011EB50
    c.eax = R32(c.esp + 0x10u);  // 007A6828 mov eax, [esp+0x10]
    ua = c.eax;
    W32(c.esp + 0x1Cu, 0x4u);  // 007A682E mov dword ptr [esp+0x1C], 0x04
    if (ua != 0) {  // 007A6836 jz 0x007A683D
        c.eax = c.eax + 0x6u;  // 007A6838 add eax, 0x06
        goto loc_007A683F;  // 007A683B jmp 0x007A683F
    }
    c.eax = 0u;  // 007A683D xor eax, eax
loc_007A683F:
    Push(c, 0x1u);  // 007A683F push 0x01
    Push(c, 0x0u);  // 007A6841 push 0x00
    Push(c, 0x3F000000u);  // 007A6843 push 0x3F000000
    Push(c, 0x5B1AF321u);  // 007A6848 push 0x5B1AF321
    Push(c, c.eax);  // 007A684D push eax
    CallAt(c, R32(0x922A30u), 0x007A6854);  // 007A684E call [0x00922A30]
    c.esp = c.esp + 0x14u;  // 007A6854 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 007A6857 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 007A685B mov edi, eax
    W32(c.esp + 0x1Cu, c.ebx);  // 007A685D mov [esp+0x1C], ebx
    CallAt(c, 0x0011D640, 0x007A6866);  // 007A6861 call 0x0011D640
    c.eax = R32(0x9220D8u);  // 007A6866 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A686D jz 0x007A6874
        c.ecx = c.eax + 0x4u;  // 007A686F lea ecx, [eax+0x04]
        goto loc_007A6876;  // 007A6872 jmp 0x007A6876
    }
    c.ecx = 0u;  // 007A6874 xor ecx, ecx
loc_007A6876:
    c.edx = R32(c.ecx);  // 007A6876 mov edx, [ecx]
    c.eax = 0x5B1AF321u;  // 007A6878 mov eax, 0x5B1AF321
    Push(c, c.eax);  // 007A687D push eax
    Push(c, c.ecx);  // 007A687E push ecx
    c.eax = c.esp;  // 007A687F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A6881 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 007A6885 mov [eax], edx
    CallAt(c, 0x0011E570, 0x007A688C);  // 007A6887 call 0x0011E570
    Push(c, c.ebp);  // 007A688C push ebp
    CallAt(c, R32(0x9221ECu), 0x007A6893);  // 007A688D call [0x009221EC]
    Push(c, c.esi);  // 007A6893 push esi
    CallAt(c, R32(0x9221ECu), 0x007A689A);  // 007A6894 call [0x009221EC]
    Push(c, 0x0u);  // 007A689A push 0x00
    Push(c, 0xF95C2FCFu);  // 007A689C push 0xF95C2FCF
    Push(c, c.edi);  // 007A68A1 push edi
    CallAt(c, R32(0x922A34u), 0x007A68A8);  // 007A68A2 call [0x00922A34]
    c.eax = R32(0x9220D8u);  // 007A68A8 mov eax, [0x009220D8]
    c.esp = c.esp + 0x1Cu;  // 007A68AD add esp, 0x1C
    if (c.eax != 0) {  // 007A68B2 jz 0x007A68B9
        c.ecx = c.eax + 0x4u;  // 007A68B4 lea ecx, [eax+0x04]
        goto loc_007A68BB;  // 007A68B7 jmp 0x007A68BB
    }
    c.ecx = 0u;  // 007A68B9 xor ecx, ecx
loc_007A68BB:
    c.eax = 0xF95C2FCFu;  // 007A68BB mov eax, 0xF95C2FCF
    Push(c, c.eax);  // 007A68C0 push eax
    Push(c, c.ecx);  // 007A68C1 push ecx
    c.ecx = R32(c.ecx);  // 007A68C2 mov ecx, [ecx]
    c.eax = c.esp;  // 007A68C4 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A68C6 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007A68CA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007A68D1);  // 007A68CC call 0x0011E570
    c.eax = R32(0x9220D8u);  // 007A68D1 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A68D6 add esp, 0x08
    if (c.eax != 0) {  // 007A68DB jz 0x007A68E2
        c.eax = c.eax + 0x4u;  // 007A68DD add eax, 0x04
        goto loc_007A68E4;  // 007A68E0 jmp 0x007A68E4
    }
    c.eax = 0u;  // 007A68E2 xor eax, eax
loc_007A68E4:
    c.esi = R32(c.eax);  // 007A68E4 mov esi, [eax]
    Push(c, 0xCu);  // 007A68E6 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A68EE);  // 007A68E8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A68EE add esp, 0x04
    if (c.eax != 0) {  // 007A68F3 jz 0x007A6907
        W32(c.eax, 0x7F5BA0u);  // 007A68F5 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x791C10u);  // 007A68FB mov dword ptr [eax+0x04], 0x791C10
        W32(c.eax + 0x8u, c.esi);  // 007A6902 mov [eax+0x08], esi
        goto loc_007A6909;  // 007A6905 jmp 0x007A6909
    }
    c.eax = 0u;  // 007A6907 xor eax, eax
loc_007A6909:
    Push(c, 0x0u);  // 007A6909 push 0x00
    Push(c, c.eax);  // 007A690B push eax
    Push(c, c.esi);  // 007A690C push esi
    Push(c, 0x0u);  // 007A690D push 0x00
    Push(c, 0x0u);  // 007A690F push 0x00
    Push(c, 0x0u);  // 007A6911 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6919);  // 007A6913 call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A6919 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A691E add esp, 0x18
    if (c.eax != 0) {  // 007A6923 jz 0x007A692A
        c.eax = c.eax + 0x4u;  // 007A6925 add eax, 0x04
        goto loc_007A692C;  // 007A6928 jmp 0x007A692C
    }
    c.eax = 0u;  // 007A692A xor eax, eax
loc_007A692C:
    c.esi = R32(c.eax);  // 007A692C mov esi, [eax]
    Push(c, 0xCu);  // 007A692E push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6936);  // 007A6930 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6936 add esp, 0x04
    if (c.eax != 0) {  // 007A693B jz 0x007A694F
        W32(c.eax, 0x7F5BA0u);  // 007A693D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A4AB0u);  // 007A6943 mov dword ptr [eax+0x04], 0x7A4AB0
        W32(c.eax + 0x8u, c.esi);  // 007A694A mov [eax+0x08], esi
        goto loc_007A6951;  // 007A694D jmp 0x007A6951
    }
    c.eax = 0u;  // 007A694F xor eax, eax
loc_007A6951:
    Push(c, 0x0u);  // 007A6951 push 0x00
    Push(c, c.eax);  // 007A6953 push eax
    Push(c, c.esi);  // 007A6954 push esi
    Push(c, 0x0u);  // 007A6955 push 0x00
    Push(c, 0x0u);  // 007A6957 push 0x00
    Push(c, 0x0u);  // 007A6959 push 0x00
    CallAt(c, R32(0x922168u), 0x007A6961);  // 007A695B call [0x00922168]
    c.esp = c.esp + 0x18u;  // 007A6961 add esp, 0x18
    CallAt(c, R32(0x92218Cu), 0x007A696A);  // 007A6964 call [0x0092218C]
    if ((c.eax & 0xFF) != 0) {  // 007A696C jz 0x007A6978
        Push(c, 0x0u);  // 007A696E push 0x00
        CallAt(c, 0x0011E540, 0x007A6975);  // 007A6970 call 0x0011E540
        c.esp = c.esp + 0x4u;  // 007A6975 add esp, 0x04
    }
    c.eax = R32(0x9220D8u);  // 007A6978 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 007A697F jz 0x007A6986
        c.ecx = c.eax + 0x4u;  // 007A6981 lea ecx, [eax+0x04]
        goto loc_007A6988;  // 007A6984 jmp 0x007A6988
    }
    c.ecx = 0u;  // 007A6986 xor ecx, ecx
loc_007A6988:
    c.edx = R32(c.ecx);  // 007A6988 mov edx, [ecx]
    Push(c, c.ecx);  // 007A698A push ecx
    c.eax = c.esp;  // 007A698B mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A698D mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 007A6991 mov [eax], edx
    CallAt(c, 0x007921B0, 0x007A6998);  // 007A6993 call 0x007921B0
    c.eax = R32(0x9220D8u);  // 007A6998 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A699D add esp, 0x04
    if (c.eax != 0) {  // 007A69A2 jz 0x007A69A9
        c.ecx = c.eax + 0x4u;  // 007A69A4 lea ecx, [eax+0x04]
        goto loc_007A69AB;  // 007A69A7 jmp 0x007A69AB
    }
    c.ecx = 0u;  // 007A69A9 xor ecx, ecx
loc_007A69AB:
    LoadSS(c, 0, R32(0x83EB24u));  // 007A69AB movss xmm0, dword ptr [0x0083EB24]
    Push(c, c.ecx);  // 007A69B3 push ecx
    c.eax = c.esp;  // 007A69B4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007A69B6 mov [esp+0x14], esp
    Push(c, c.ecx);  // 007A69BA push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 007A69BB movss [eax], xmm0
    c.ecx = R32(c.ecx);  // 007A69BF mov ecx, [ecx]
    c.eax = c.esp;  // 007A69C1 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007A69C3 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 007A69C7 mov [eax], ecx
    CallAt(c, 0x00794DB0, 0x007A69CE);  // 007A69C9 call 0x00794DB0
    c.edx = R32(0x9220ECu);  // 007A69CE mov edx, [0x009220EC]
    Push(c, 0x0u);  // 007A69D4 push 0x00
    Push(c, c.edx);  // 007A69D6 push edx
    CallAt(c, R32(0x922E0Cu), 0x007A69DD);  // 007A69D7 call [0x00922E0C]
    c.eax = R32(0x9220D8u);  // 007A69DD mov eax, [0x009220D8]
    c.esp = c.esp + 0x10u;  // 007A69E2 add esp, 0x10
    if (c.eax != 0) {  // 007A69E7 jz 0x007A69EE
        c.eax = c.eax + 0x4u;  // 007A69E9 add eax, 0x04
        goto loc_007A69F0;  // 007A69EC jmp 0x007A69F0
    }
    c.eax = 0u;  // 007A69EE xor eax, eax
loc_007A69F0:
    c.esi = R32(c.eax);  // 007A69F0 mov esi, [eax]
    Push(c, 0xCu);  // 007A69F2 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A69FA);  // 007A69F4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A69FA add esp, 0x04
    if (c.eax != 0) {  // 007A69FF jz 0x007A6A13
        W32(c.eax, 0x7F5BA0u);  // 007A6A01 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x79FDA0u);  // 007A6A07 mov dword ptr [eax+0x04], 0x79FDA0
        W32(c.eax + 0x8u, c.esi);  // 007A6A0E mov [eax+0x08], esi
        goto loc_007A6A15;  // 007A6A11 jmp 0x007A6A15
    }
    c.eax = 0u;  // 007A6A13 xor eax, eax
loc_007A6A15:
    Push(c, 0x0u);  // 007A6A15 push 0x00
    Push(c, c.eax);  // 007A6A17 push eax
    Push(c, c.esi);  // 007A6A18 push esi
    Push(c, 0x0u);  // 007A6A19 push 0x00
    Push(c, 0x0u);  // 007A6A1B push 0x00
    Push(c, 0x0u);  // 007A6A1D push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6A25);  // 007A6A1F call [0x0092216C]
    c.eax = R32(0x9220D8u);  // 007A6A25 mov eax, [0x009220D8]
    c.esp = c.esp + 0x18u;  // 007A6A2A add esp, 0x18
    if (c.eax != 0) {  // 007A6A2F jz 0x007A6A36
        c.eax = c.eax + 0x4u;  // 007A6A31 add eax, 0x04
        goto loc_007A6A38;  // 007A6A34 jmp 0x007A6A38
    }
    c.eax = 0u;  // 007A6A36 xor eax, eax
loc_007A6A38:
    c.esi = R32(c.eax);  // 007A6A38 mov esi, [eax]
    Push(c, 0xCu);  // 007A6A3A push 0x0C
    CallAt(c, R32(0x922928u), 0x007A6A42);  // 007A6A3C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A6A42 add esp, 0x04
    if (c.eax != 0) {  // 007A6A47 jz 0x007A6A5B
        W32(c.eax, 0x7F5BA0u);  // 007A6A49 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x795940u);  // 007A6A4F mov dword ptr [eax+0x04], 0x795940
        W32(c.eax + 0x8u, c.esi);  // 007A6A56 mov [eax+0x08], esi
        goto loc_007A6A5D;  // 007A6A59 jmp 0x007A6A5D
    }
    c.eax = 0u;  // 007A6A5B xor eax, eax
loc_007A6A5D:
    Push(c, 0x0u);  // 007A6A5D push 0x00
    Push(c, c.eax);  // 007A6A5F push eax
    Push(c, c.esi);  // 007A6A60 push esi
    Push(c, 0x0u);  // 007A6A61 push 0x00
    Push(c, 0x0u);  // 007A6A63 push 0x00
    Push(c, 0x0u);  // 007A6A65 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A6A6D);  // 007A6A67 call [0x0092216C]
    c.ecx = R32(c.esp + 0x2Cu);  // 007A6A6D mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 007A6A71 add esp, 0x18
    c.edi = Pop(c);  // 007A6A74 pop edi
    c.esi = Pop(c);  // 007A6A75 pop esi
    c.ebp = Pop(c);  // 007A6A76 pop ebp
    W32(c.fs_base, c.ecx);  // 007A6A77 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007A6A7E pop ebx
    c.esp = c.esp + 0x10u;  // 007A6A7F add esp, 0x10
    return Ret(c);  // 007A6A82 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00799D90) { decomp::BroLvl_drageeth_teeth_Flk88_02Drones_WaitTill_799D90(ctx); }
DECOMP_FUNC(007A54A0) { decomp::BroLvl_drageeth_teeth_PillboxDoorsAndChains_RunOn_7A54A0(ctx); }
DECOMP_FUNC(007A65A0) { decomp::BroLvl_drageeth_teeth_Event14BloomIgc_WaitTill_7A65A0(ctx); }
