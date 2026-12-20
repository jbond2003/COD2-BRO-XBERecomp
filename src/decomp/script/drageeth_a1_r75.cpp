// script / DRAGEETH mission section, agent 1 round 75: drageeth level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}

// BroLvl_drageeth_teeth_Event18V2Bombs_WaitOnObject_7970D0 (007970D0): the texts dragons_teeth_zone5, event18_V2_1_bomb, event18_V2_2_bomb; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_drageeth_GetEntArrayFirst; the script interface's 0x922494, 0x922544; an SEH frame
void BroLvl_drageeth_teeth_Event18V2Bombs_WaitOnObject_7970D0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007970D0 push 0xFFFFFFFF
    Push(c, 0x36A454u);  // 007970D2 push 0x36A454
    c.eax = R32(c.fs_base);  // 007970D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007970DD push eax
    W32(c.fs_base, c.esp);  // 007970DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007970E5 sub esp, 0x08
    Push(c, c.esi);  // 007970E8 push esi
    Push(c, 0x8226CCu);  // 007970E9 push 0x8226CC
    c.ecx = c.esp + 0x8u;  // 007970EE lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007970F7);  // 007970F2 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007970F7 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007970FB push eax
    W32(c.esp + 0x18u, 0x0u);  // 007970FC mov dword ptr [esp+0x18], 0x00
    CallAt(c, R32(0x922494u), 0x0079710A);  // 00797104 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 0079710A add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0079710D lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00797111 mov esi, eax
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 00797113 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00797120);  // 0079711B call 0x0011D640
    Push(c, c.esi);  // 00797120 push esi
    CallAt(c, 0x0011E780, 0x00797126);  // 00797121 call 0x0011E780
    c.ecx = c.esp;  // 00797126 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00797128 mov [esp+0x08], esp
    Push(c, 0x82275Cu);  // 0079712C push 0x82275C
    CallAt(c, 0x0011EB50, 0x00797136);  // 00797131 call 0x0011EB50
    c.ecx = c.esp + 0x8u;  // 00797136 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079713A push ecx
    CallAt(c, 0x007942F0, 0x00797140);  // 0079713B call 0x007942F0
    c.edx = R32(c.eax);  // 00797140 mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 00797142 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 00797147 add esp, 0x04
    W32(c.eax + 0x87Cu, c.edx);  // 0079714A mov [eax+0x87C], edx
    c.ecx = c.esp;  // 00797150 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00797152 mov [esp+0x08], esp
    Push(c, 0x822748u);  // 00797156 push 0x822748
    CallAt(c, 0x0011EB50, 0x00797160);  // 0079715B call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 00797160 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00797164 push ecx
    CallAt(c, 0x007942F0, 0x0079716A);  // 00797165 call 0x007942F0
    c.edx = R32(c.eax);  // 0079716A mov edx, [eax]
    c.eax = R32(0x9220D8u);  // 0079716C mov eax, [0x009220D8]
    W32(c.eax + 0x930u, c.edx);  // 00797171 mov [eax+0x930], edx
    c.ecx = R32(0x9220D8u);  // 00797177 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x87Cu);  // 0079717D mov edx, [ecx+0x87C]
    Push(c, 0x1u);  // 00797183 push 0x01
    Push(c, c.edx);  // 00797185 push edx
    CallAt(c, R32(0x922544u), 0x0079718C);  // 00797186 call [0x00922544]
    c.eax = R32(0x9220D8u);  // 0079718C mov eax, [0x009220D8]
    c.ecx = R32(c.eax + 0x930u);  // 00797191 mov ecx, [eax+0x930]
    Push(c, 0x1u);  // 00797197 push 0x01
    Push(c, c.ecx);  // 00797199 push ecx
    CallAt(c, R32(0x922544u), 0x007971A0);  // 0079719A call [0x00922544]
    c.edx = R32(0x9220D8u);  // 007971A0 mov edx, [0x009220D8]
    c.ecx = R32(c.esp + 0x24u);  // 007971A6 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 007971AA add esp, 0x18
    W32(c.edx + 0x884u, 0x0u);  // 007971AD mov dword ptr [edx+0x884], 0x00
    W32(c.fs_base, c.ecx);  // 007971B7 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007971BE pop esi
    c.esp = c.esp + 0x14u;  // 007971BF add esp, 0x14
    return Ret(c);  // 007971C2 ret
}

// BroLvl_drageeth_teeth_LineLookOut_WaitTill_79AED0 (0079AED0): the texts Look out!, dialogue, BUC_E17L04_KEL_LookOut; calls ScriptString_FromText, BroLvl_drageeth_PrintScriptMessageB, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_drageeth_teeth_LineLookOut_WaitTill_79AED0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0079AED0 push 0xFFFFFFFF
    Push(c, 0x36A887u);  // 0079AED2 push 0x36A887
    c.eax = R32(c.fs_base);  // 0079AED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0079AEDD push eax
    W32(c.fs_base, c.esp);  // 0079AEDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0079AEE5 sub esp, 0x0C
    LoadSS(c, 0, R32(0x83EBA8u));  // 0079AEE8 movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0079AEF0 push ecx
    W32(c.esp + 0x8u, c.esp);  // 0079AEF1 mov [esp+0x08], esp
    c.eax = c.esp;  // 0079AEF5 mov eax, esp
    Push(c, c.ecx);  // 0079AEF7 push ecx
    c.ecx = c.esp;  // 0079AEF8 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0079AEFA mov [esp+0x0C], esp
    Push(c, 0x822CA8u);  // 0079AEFE push 0x822CA8
    W32(c.eax, c.xmm[0].u[0]);  // 0079AF03 movss [eax], xmm0
    CallAt(c, 0x0011EB50, 0x0079AF0C);  // 0079AF07 call 0x0011EB50
    Push(c, c.ecx);  // 0079AF0C push ecx
    c.ecx = c.esp;  // 0079AF0D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0079AF0F mov [esp+0x14], esp
    Push(c, 0x81093Cu);  // 0079AF13 push 0x81093C
    W32(c.esp + 0x24u, 0x0u);  // 0079AF18 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011EB50, 0x0079AF25);  // 0079AF20 call 0x0011EB50
    Push(c, c.ecx);  // 0079AF25 push ecx
    c.ecx = R32(0x9220D8u);  // 0079AF26 mov ecx, [0x009220D8]
    c.edx = R32(c.ecx + 0x840u);  // 0079AF2C mov edx, [ecx+0x840]
    c.eax = c.esp;  // 0079AF32 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0079AF34 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 0079AF38 mov [eax], edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0079AF3A mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, 0x00797F50, 0x0079AF47);  // 0079AF42 call 0x00797F50
    c.esp = c.esp + 0x10u;  // 0079AF47 add esp, 0x10
    Push(c, 0x822C90u);  // 0079AF4A push 0x822C90
    c.ecx = c.esp + 0x4u;  // 0079AF4F lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0079AF58);  // 0079AF53 call 0x0011EB50
    c.eax = R32(0x9220D8u);  // 0079AF58 mov eax, [0x009220D8]
    c.eax = R32(c.eax + 0x840u);  // 0079AF5D mov eax, [eax+0x840]
    Push(c, 0x0u);  // 0079AF63 push 0x00
    Push(c, 0xC569A492u);  // 0079AF65 push 0xC569A492
    c.ecx = c.esp + 0x8u;  // 0079AF6A lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 0079AF6E push ecx
    Push(c, c.eax);  // 0079AF6F push eax
    W32(c.esp + 0x24u, 0x1u);  // 0079AF70 mov dword ptr [esp+0x24], 0x01
    CallAt(c, R32(0x92220Cu), 0x0079AF7E);  // 0079AF78 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0079AF7E add esp, 0x10
    c.ecx = c.esp;  // 0079AF81 lea ecx, [esp]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0079AF84 mov dword ptr [esp+0x14], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0079AF91);  // 0079AF8C call 0x0011D640
    c.edx = R32(0x9220D8u);  // 0079AF91 mov edx, [0x009220D8]
    c.eax = 0xC569A492u;  // 0079AF97 mov eax, 0xC569A492
    Push(c, c.eax);  // 0079AF9C push eax
    Push(c, c.ecx);  // 0079AF9D push ecx
    c.ecx = R32(c.edx + 0x840u);  // 0079AF9E mov ecx, [edx+0x840]
    c.eax = c.esp;  // 0079AFA4 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0079AFA6 mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 0079AFAA mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0079AFB1);  // 0079AFAC call 0x0011E570
    c.ecx = R32(c.esp + 0x14u);  // 0079AFB1 mov ecx, [esp+0x14]
    W32(c.fs_base, c.ecx);  // 0079AFB5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 0079AFBC add esp, 0x20
    return Ret(c);  // 0079AFBF ret
}

// BroLvl_drageeth_Scr_StartThread_ent_DRAGEETH_WaitOnObject_7A3F40 (007A3F40): the texts dragons_teeth_zone5; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject; the script interface's 0x922494, 0x922928, 0x92216C; an SEH frame
void BroLvl_drageeth_Scr_StartThread_ent_DRAGEETH_WaitOnObject_7A3F40(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007A3F40 push 0xFFFFFFFF
    Push(c, 0x36AD2Cu);  // 007A3F42 push 0x36AD2C
    c.eax = R32(c.fs_base);  // 007A3F47 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A3F4D push eax
    W32(c.fs_base, c.esp);  // 007A3F4E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 007A3F55 push ecx
    Push(c, c.esi);  // 007A3F56 push esi
    Push(c, 0x8226CCu);  // 007A3F57 push 0x8226CC
    c.ecx = c.esp + 0x8u;  // 007A3F5C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x007A3F65);  // 007A3F60 call 0x0011EB50
    c.eax = c.esp + 0x4u;  // 007A3F65 lea eax, [esp+0x04]
    Push(c, c.eax);  // 007A3F69 push eax
    W32(c.esp + 0x14u, 0x0u);  // 007A3F6A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922494u), 0x007A3F78);  // 007A3F72 call [0x00922494]
    c.esp = c.esp + 0x4u;  // 007A3F78 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 007A3F7B lea ecx, [esp+0x04]
    c.esi = c.eax;  // 007A3F7F mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007A3F81 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A3F8E);  // 007A3F89 call 0x0011D640
    Push(c, c.esi);  // 007A3F8E push esi
    CallAt(c, 0x0011E780, 0x007A3F94);  // 007A3F8F call 0x0011E780
    c.eax = R32(0x9220D8u);  // 007A3F94 mov eax, [0x009220D8]
    c.esp = c.esp + 0x4u;  // 007A3F99 add esp, 0x04
    if (c.eax != 0) {  // 007A3F9E jz 0x007A3FA5
        c.eax = c.eax + 0x4u;  // 007A3FA0 add eax, 0x04
        goto loc_007A3FA7;  // 007A3FA3 jmp 0x007A3FA7
    }
    c.eax = 0u;  // 007A3FA5 xor eax, eax
loc_007A3FA7:
    c.esi = R32(c.eax);  // 007A3FA7 mov esi, [eax]
    Push(c, 0xCu);  // 007A3FA9 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A3FB1);  // 007A3FAB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A3FB1 add esp, 0x04
    if (c.eax != 0) {  // 007A3FB6 jz 0x007A3FCA
        W32(c.eax, 0x7F5BA0u);  // 007A3FB8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A3D10u);  // 007A3FBE mov dword ptr [eax+0x04], 0x7A3D10
        W32(c.eax + 0x8u, c.esi);  // 007A3FC5 mov [eax+0x08], esi
        goto loc_007A3FCC;  // 007A3FC8 jmp 0x007A3FCC
    }
    c.eax = 0u;  // 007A3FCA xor eax, eax
loc_007A3FCC:
    Push(c, 0x0u);  // 007A3FCC push 0x00
    Push(c, c.eax);  // 007A3FCE push eax
    Push(c, c.esi);  // 007A3FCF push esi
    Push(c, 0x0u);  // 007A3FD0 push 0x00
    Push(c, 0x0u);  // 007A3FD2 push 0x00
    Push(c, 0x0u);  // 007A3FD4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A3FDC);  // 007A3FD6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 007A3FDC mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 007A3FE0 add esp, 0x18
    c.esi = Pop(c);  // 007A3FE3 pop esi
    W32(c.fs_base, c.ecx);  // 007A3FE4 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 007A3FEB add esp, 0x10
    return Ret(c);  // 007A3FEE ret
}

// BroLvl_drageeth_RunOn_7A71B0 (007A71B0): the texts checkpoint; calls ScrValue_GetString22D8, Scr_HashScriptString, BroLvl_dragons_teeth_ObjectivesThrough14a, BroLvl_dragons_teeth_ObjectivesThrough15, BroLvl_dragons_teeth_ObjectivesThrough16, ScriptString_Release; the script interface's 0x922324; an SEH frame
void BroLvl_drageeth_RunOn_7A71B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 007A71B0 push 0xFFFFFFFF
    Push(c, 0x36AE6Au);  // 007A71B2 push 0x36AE6A
    c.eax = R32(c.fs_base);  // 007A71B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007A71BD push eax
    W32(c.fs_base, c.esp);  // 007A71BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 007A71C5 sub esp, 0x08
    c.eax = R32(0x9220D8u);  // 007A71C8 mov eax, [0x009220D8]
    c.ecx = c.esp;  // 007A71CD lea ecx, [esp]
    Push(c, 0x8353B8u);  // 007A71D0 push 0x8353B8
    Push(c, c.ecx);  // 007A71D5 push ecx
    W8(c.eax + 0x844u, uint8_t(0x0u));  // 007A71D6 mov byte ptr [eax+0x844], 0x00
    CallAt(c, 0x0011A6B0, 0x007A71E2);  // 007A71DD call 0x0011A6B0
    c.esp = c.esp + 0x8u;  // 007A71E2 add esp, 0x08
    c.eax = R32(c.esp);  // 007A71E5 mov eax, [esp]
    ua = c.eax;
    W32(c.esp + 0x10u, 0x0u);  // 007A71EA mov dword ptr [esp+0x10], 0x00
    if (ua == 0) goto loc_007A7287;  // 007A71F2 jz 0x007A7287
    c.edx = c.esp;  // 007A71F8 lea edx, [esp]
    Push(c, c.edx);  // 007A71FB push edx
    c.eax = c.esp + 0x8u;  // 007A71FC lea eax, [esp+0x08]
    Push(c, c.eax);  // 007A7200 push eax
    CallAt(c, 0x0011D8B0, 0x007A7206);  // 007A7201 call 0x0011D8B0
    c.eax = R32(c.esp + 0xCu);  // 007A7206 mov eax, [esp+0x0C]
    c.esp = c.esp + 0x8u;  // 007A720A add esp, 0x08
    if (c.eax == 0x302D50u) {  // 007A7212 jnz 0x007A7223
        c.ecx = R32(0x9220D8u);  // 007A7214 mov ecx, [0x009220D8]
        W8(c.ecx + 0x844u, uint8_t(0x1u));  // 007A721A mov byte ptr [ecx+0x844], 0x01
        goto loc_007A7271;  // 007A7221 jmp 0x007A7271
    }
    if (c.eax == 0x302D51u) {  // 007A7228 jnz 0x007A723E
        c.edx = R32(0x9220D8u);  // 007A722A mov edx, [0x009220D8]
        W8(c.edx + 0x844u, uint8_t(0x1u));  // 007A7230 mov byte ptr [edx+0x844], 0x01
        CallAt(c, 0x007A6B30, 0x007A723C);  // 007A7237 call 0x007A6B30
        goto loc_007A7271;  // 007A723C jmp 0x007A7271
    }
    if (c.eax == 0x302D52u) {  // 007A7243 jnz 0x007A7258
        c.eax = R32(0x9220D8u);  // 007A7245 mov eax, [0x009220D8]
        W8(c.eax + 0x844u, uint8_t(0x1u));  // 007A724A mov byte ptr [eax+0x844], 0x01
        CallAt(c, 0x0079DC00, 0x007A7256);  // 007A7251 call 0x0079DC00
        goto loc_007A7271;  // 007A7256 jmp 0x007A7271
    }
    if (c.eax != 0x302D53u) goto loc_007A7271;  // 007A725D jnz 0x007A7271
    c.ecx = R32(0x9220D8u);  // 007A725F mov ecx, [0x009220D8]
    W8(c.ecx + 0x844u, uint8_t(0x1u));  // 007A7265 mov byte ptr [ecx+0x844], 0x01
    CallAt(c, 0x007A6C00, 0x007A7271);  // 007A726C call 0x007A6C00
loc_007A7271:
    c.edx = R32(0x9220D8u);  // 007A7271 mov edx, [0x009220D8]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x844u)));  // 007A7277 mov al, byte ptr [edx+0x844]
    if ((c.eax & 0xFF) == 0) goto loc_007A7287;  // 007A727F jz 0x007A7287
    CallAt(c, R32(0x922324u), 0x007A7287);  // 007A7281 call [0x00922324]
loc_007A7287:
    c.ecx = c.esp;  // 007A7287 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 007A728A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007A7297);  // 007A7292 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 007A7297 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 007A729B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 007A72A2 add esp, 0x14
    return Ret(c);  // 007A72A5 ret
}

// BroLvl_drageeth_teeth_15_SecondPillboxDoor_RunOn_7A81C0 (007A81C0): the texts dragons_teeth_15::SecondPillboxDoor, pillbox2_door; calls Scr_HashName, ScriptString_FromText, BroLvl_drageeth_GetEntArrayFirst, FUN_007950b0; the script interface's 0x9221C0, 0x922574, 0x922928, 0x92216C
void BroLvl_drageeth_teeth_15_SecondPillboxDoor_RunOn_7A81C0(X86Context& c) {
    Push(c, c.ecx);  // 007A81C0 push ecx
    Push(c, c.esi);  // 007A81C1 push esi
    c.eax = c.esp + 0x4u;  // 007A81C2 lea eax, [esp+0x04]
    Push(c, 0x8234E0u);  // 007A81C6 push 0x8234E0
    Push(c, c.eax);  // 007A81CB push eax
    CallAt(c, 0x0011D890, 0x007A81D1);  // 007A81CC call 0x0011D890
    c.eax = R32(c.eax);  // 007A81D1 mov eax, [eax]
    c.ecx = R32(c.esp + 0x14u);  // 007A81D3 mov ecx, [esp+0x14]
    Push(c, c.eax);  // 007A81D7 push eax
    Push(c, 0xE2A210CFu);  // 007A81D8 push 0xE2A210CF
    Push(c, c.ecx);  // 007A81DD push ecx
    CallAt(c, R32(0x9221C0u), 0x007A81E4);  // 007A81DE call [0x009221C0]
    c.esp = c.esp + 0x10u;  // 007A81E4 add esp, 0x10
    c.ecx = c.esp;  // 007A81E7 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 007A81E9 mov [esp+0x08], esp
    Push(c, 0x822D78u);  // 007A81ED push 0x822D78
    CallAt(c, 0x0011EB50, 0x007A81F7);  // 007A81F2 call 0x0011EB50
    c.edx = c.esp + 0x8u;  // 007A81F7 lea edx, [esp+0x08]
    Push(c, c.edx);  // 007A81FB push edx
    CallAt(c, 0x007942F0, 0x007A8201);  // 007A81FC call 0x007942F0
    c.eax = R32(c.esp + 0xCu);  // 007A8201 mov eax, [esp+0x0C]
    Push(c, c.eax);  // 007A8205 push eax
    CallAt(c, R32(0x922574u), 0x007A820C);  // 007A8206 call [0x00922574]
    c.esp = c.esp + 0x8u;  // 007A820C add esp, 0x08
    W32(c.esp + 0x8u, c.esp);  // 007A820F mov [esp+0x08], esp
    c.eax = c.esp;  // 007A8213 mov eax, esp
    Push(c, c.ecx);  // 007A8215 push ecx
    c.ecx = c.esp;  // 007A8216 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 007A8218 mov [esp+0x0C], esp
    Push(c, 0x822D78u);  // 007A821C push 0x822D78
    W32(c.eax, 0x1u);  // 007A8221 mov dword ptr [eax], 0x01
    CallAt(c, 0x0011EB50, 0x007A822C);  // 007A8227 call 0x0011EB50
    CallAt(c, 0x007950B0, 0x007A8231);  // 007A822C call 0x007950B0
    c.eax = R32(0x9220D8u);  // 007A8231 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 007A8236 add esp, 0x08
    if (c.eax != 0) {  // 007A823B jz 0x007A8242
        c.eax = c.eax + 0x4u;  // 007A823D add eax, 0x04
        goto loc_007A8244;  // 007A8240 jmp 0x007A8244
    }
    c.eax = 0u;  // 007A8242 xor eax, eax
loc_007A8244:
    c.esi = R32(c.eax);  // 007A8244 mov esi, [eax]
    Push(c, 0xCu);  // 007A8246 push 0x0C
    CallAt(c, R32(0x922928u), 0x007A824E);  // 007A8248 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007A824E add esp, 0x04
    if (c.eax != 0) {  // 007A8253 jz 0x007A8267
        W32(c.eax, 0x7F5BA0u);  // 007A8255 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7A80A0u);  // 007A825B mov dword ptr [eax+0x04], 0x7A80A0
        W32(c.eax + 0x8u, c.esi);  // 007A8262 mov [eax+0x08], esi
        goto loc_007A8269;  // 007A8265 jmp 0x007A8269
    }
    c.eax = 0u;  // 007A8267 xor eax, eax
loc_007A8269:
    Push(c, 0x0u);  // 007A8269 push 0x00
    Push(c, c.eax);  // 007A826B push eax
    Push(c, c.esi);  // 007A826C push esi
    Push(c, 0x0u);  // 007A826D push 0x00
    Push(c, 0x0u);  // 007A826F push 0x00
    Push(c, 0x0u);  // 007A8271 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007A8279);  // 007A8273 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007A8279 add esp, 0x18
    c.esi = Pop(c);  // 007A827C pop esi
    c.ecx = Pop(c);  // 007A827D pop ecx
    return Ret(c);  // 007A827E ret
}

// BroLvl_drageeth_RunOn_794A70 (00794A70): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame (the same code as BroLvl_mons1_RunOn_6E2990, 0x006E2990, of MONS1)
void BroLvl_drageeth_RunOn_794A70(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00794A70 push 0xFFFFFFFF
    Push(c, 0x36A1D7u);  // 00794A72 push 0x36A1D7
    c.eax = R32(c.fs_base);  // 00794A77 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00794A7D push eax
    W32(c.fs_base, c.esp);  // 00794A7E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00794A85 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00794A86 movss xmm0, dword ptr [0x00922EAC]
    c.edx = R32(c.esp + 0x28u);  // 00794A8E mov edx, [esp+0x28]
    W32(c.esp, c.xmm[0].u[0]);  // 00794A92 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00794A97 mov eax, [esp]
    Push(c, c.eax);  // 00794A9A push eax
    c.eax = R32(0x922EB4u);  // 00794A9B mov eax, [0x00922EB4]
    Push(c, c.eax);  // 00794AA0 push eax
    Push(c, c.eax);  // 00794AA1 push eax
    c.eax = R32(c.esp + 0x38u);  // 00794AA2 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00794AA6 sub esp, 0x0C
    c.ecx = c.esp;  // 00794AA9 mov ecx, esp
    W32(c.ecx, c.edx);  // 00794AAB mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00794AAD mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00794AB1 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00794AB4 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00794AB5 mov [ecx+0x08], edx
    c.eax = c.esp + 0x40u;  // 00794AB8 lea eax, [esp+0x40]
    c.ecx = c.esp;  // 00794ABC mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00794ABE mov [esp+0x44], esp
    Push(c, c.eax);  // 00794AC2 push eax
    W32(c.esp + 0x2Cu, 0x0u);  // 00794AC3 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00794AD0);  // 00794ACB call 0x0011D5E0
    c.edx = R32(c.esp + 0x34u);  // 00794AD0 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x38u);  // 00794AD4 mov eax, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00794AD8 sub esp, 0x0C
    c.ecx = c.esp;  // 00794ADB mov ecx, esp
    W32(c.ecx, c.edx);  // 00794ADD mov [ecx], edx
    c.edx = R32(c.esp + 0x48u);  // 00794ADF mov edx, [esp+0x48]
    W32(c.ecx + 0x4u, c.eax);  // 00794AE3 mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00794AE6 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00794AE7 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x40u);  // 00794AEA mov ecx, [esp+0x40]
    c.eax = c.esp;  // 00794AEE mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 00794AF0 mov [esp+0x54], esp
    W32(c.eax, c.ecx);  // 00794AF4 mov [eax], ecx
    CallAt(c, 0x00791850, 0x00794AFB);  // 00794AF6 call 0x00791850
    c.esp = c.esp + 0x2Cu;  // 00794AFB add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00794AFE lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00794B02 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00794B0F);  // 00794B0A call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00794B0F mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00794B13 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00794B1A add esp, 0x10
    return Ret(c);  // 00794B1D ret
}

// BroLvl_drageeth_RunOn_794BE0 (00794BE0): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame (the same code as BroLvl_mons1_RunOn_6E2B00, 0x006E2B00, of MONS1)
void BroLvl_drageeth_RunOn_794BE0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00794BE0 push 0xFFFFFFFF
    Push(c, 0x36A1FBu);  // 00794BE2 push 0x36A1FB
    c.eax = R32(c.fs_base);  // 00794BE7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00794BED push eax
    W32(c.fs_base, c.esp);  // 00794BEE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00794BF5 push ecx
    LoadSS(c, 0, R32(0x922EACu));  // 00794BF6 movss xmm0, dword ptr [0x00922EAC]
    c.ecx = R32(c.esp + 0x38u);  // 00794BFE mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00794C02 mov edx, [esp+0x34]
    W32(c.esp, c.xmm[0].u[0]);  // 00794C06 movss [esp], xmm0
    c.eax = R32(c.esp);  // 00794C0B mov eax, [esp]
    Push(c, c.eax);  // 00794C0E push eax
    Push(c, c.ecx);  // 00794C0F push ecx
    c.ecx = R32(c.esp + 0x30u);  // 00794C10 mov ecx, [esp+0x30]
    Push(c, c.edx);  // 00794C14 push edx
    c.edx = R32(c.esp + 0x38u);  // 00794C15 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00794C19 sub esp, 0x0C
    c.eax = c.esp;  // 00794C1C mov eax, esp
    W32(c.eax, c.ecx);  // 00794C1E mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00794C20 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00794C24 mov [eax+0x04], edx
    Push(c, c.ecx);  // 00794C27 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794C28 mov [eax+0x08], ecx
    c.edx = c.esp + 0x40u;  // 00794C2B lea edx, [esp+0x40]
    c.ecx = c.esp;  // 00794C2F mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00794C31 mov [esp+0x54], esp
    Push(c, c.edx);  // 00794C35 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 00794C36 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x00794C43);  // 00794C3E call 0x0011D5E0
    c.ecx = R32(c.esp + 0x34u);  // 00794C43 mov ecx, [esp+0x34]
    c.edx = R32(c.esp + 0x38u);  // 00794C47 mov edx, [esp+0x38]
    c.esp = c.esp - 0xCu;  // 00794C4B sub esp, 0x0C
    c.eax = c.esp;  // 00794C4E mov eax, esp
    W32(c.eax, c.ecx);  // 00794C50 mov [eax], ecx
    c.ecx = R32(c.esp + 0x48u);  // 00794C52 mov ecx, [esp+0x48]
    W32(c.eax + 0x4u, c.edx);  // 00794C56 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x3Cu);  // 00794C59 mov edx, [esp+0x3C]
    Push(c, c.ecx);  // 00794C5D push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00794C5E mov [eax+0x08], ecx
    c.eax = c.esp;  // 00794C61 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00794C63 mov [esp+0x64], esp
    W32(c.eax, c.edx);  // 00794C67 mov [eax], edx
    CallAt(c, 0x00791850, 0x00794C6E);  // 00794C69 call 0x00791850
    c.esp = c.esp + 0x2Cu;  // 00794C6E add esp, 0x2C
    c.ecx = c.esp + 0x24u;  // 00794C71 lea ecx, [esp+0x24]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00794C75 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00794C82);  // 00794C7D call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00794C82 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00794C86 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00794C8D add esp, 0x10
    return Ret(c);  // 00794C90 ret
}

// BroLvl_drageeth_RunOn_7949A0 (007949A0): calls ScriptString_Copy, FUN_006daf10, ScriptString_Release; an SEH frame (the same code as BroLvl_mons1_RunOn_6E28C0, 0x006E28C0, of MONS1)
void BroLvl_drageeth_RunOn_7949A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 007949A0 push 0xFFFFFFFF
    Push(c, 0x36A1C5u);  // 007949A2 push 0x36A1C5
    c.eax = R32(c.fs_base);  // 007949A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007949AD push eax
    W32(c.fs_base, c.esp);  // 007949AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 007949B5 sub esp, 0x10
    LoadSS(c, 0, R32(0x922EACu));  // 007949B8 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp, c.xmm[0].u[0]);  // 007949C0 movss [esp], xmm0
    c.eax = R32(c.esp);  // 007949C5 mov eax, [esp]
    LoadSS(c, 0, R32(0x922EB8u));  // 007949C8 movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 007949D0 push eax
    c.eax = R32(0x922EB4u);  // 007949D1 mov eax, [0x00922EB4]
    Push(c, c.eax);  // 007949D6 push eax
    Push(c, c.eax);  // 007949D7 push eax
    c.esp = c.esp - 0xCu;  // 007949D8 sub esp, 0x0C
    c.ecx = c.esp;  // 007949DB mov ecx, esp
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 007949DD movss [esp+0x1C], xmm0
    c.edx = R32(c.esp + 0x1Cu);  // 007949E3 mov edx, [esp+0x1C]
    W32(c.ecx, c.edx);  // 007949E7 mov [ecx], edx
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 007949E9 movss [esp+0x20], xmm0
    c.eax = R32(c.esp + 0x20u);  // 007949EF mov eax, [esp+0x20]
    W32(c.ecx + 0x4u, c.eax);  // 007949F3 mov [ecx+0x04], eax
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 007949F6 movss [esp+0x24], xmm0
    c.edx = R32(c.esp + 0x24u);  // 007949FC mov edx, [esp+0x24]
    Push(c, c.ecx);  // 00794A00 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00794A01 mov [ecx+0x08], edx
    c.eax = c.esp + 0x4Cu;  // 00794A04 lea eax, [esp+0x4C]
    c.ecx = c.esp;  // 00794A08 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00794A0A mov [esp+0x1C], esp
    Push(c, c.eax);  // 00794A0E push eax
    W32(c.esp + 0x38u, 0x0u);  // 00794A0F mov dword ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D5E0, 0x00794A1C);  // 00794A17 call 0x0011D5E0
    c.edx = R32(c.esp + 0x40u);  // 00794A1C mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 00794A20 mov eax, [esp+0x44]
    c.esp = c.esp - 0xCu;  // 00794A24 sub esp, 0x0C
    c.ecx = c.esp;  // 00794A27 mov ecx, esp
    W32(c.ecx, c.edx);  // 00794A29 mov [ecx], edx
    c.edx = R32(c.esp + 0x54u);  // 00794A2B mov edx, [esp+0x54]
    W32(c.ecx + 0x4u, c.eax);  // 00794A2F mov [ecx+0x04], eax
    Push(c, c.ecx);  // 00794A32 push ecx
    W32(c.ecx + 0x8u, c.edx);  // 00794A33 mov [ecx+0x08], edx
    c.ecx = R32(c.esp + 0x4Cu);  // 00794A36 mov ecx, [esp+0x4C]
    c.eax = c.esp;  // 00794A3A mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00794A3C mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 00794A40 mov [eax], ecx
    CallAt(c, 0x00791850, 0x00794A47);  // 00794A42 call 0x00791850
    c.esp = c.esp + 0x2Cu;  // 00794A47 add esp, 0x2C
    c.ecx = c.esp + 0x30u;  // 00794A4A lea ecx, [esp+0x30]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 00794A4E mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00794A5B);  // 00794A56 call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 00794A5B mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 00794A5F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 00794A66 add esp, 0x1C
    return Ret(c);  // 00794A69 ret
}

// BroLvl_drageeth_WaitLoop_791500 (00791500): calls Scr_Wait; the script interface's 0x922188, 0x9221A4; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_668E60, 0x00668E60, of TROINA)
void BroLvl_drageeth_WaitLoop_791500(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00791500 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00791506 push 0xFFFFFFFF
    Push(c, 0x369E45u);  // 00791508 push 0x369E45
    Push(c, c.eax);  // 0079150D push eax
    W32(c.fs_base, c.esp);  // 0079150E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 00791515 push esi
    c.eax = R32(c.esp + 0x14u);  // 00791516 mov eax, [esp+0x14]
    Push(c, 0x6730AE8u);  // 0079151A push 0x6730AE8
    Push(c, c.eax);  // 0079151F push eax
    W32(c.esp + 0x14u, 0x0u);  // 00791520 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x0079152E);  // 00791528 call [0x00922188]
    c.ecx = R32(c.esp + 0x40u);  // 0079152E mov ecx, [esp+0x40]
    c.eax = R32(0x922EB4u);  // 00791532 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 00791537 add esp, 0x08
    if (c.ecx == c.eax) goto loc_0079155B;  // 0079153C jz 0x0079155B
    c.eax = R32(0x9220D8u);  // 0079153E mov eax, [0x009220D8]
    if (c.eax != 0) {  // 00791545 jz 0x0079154C
        c.eax = c.eax + 0x4u;  // 00791547 add eax, 0x04
        goto loc_0079154E;  // 0079154A jmp 0x0079154E
    }
    c.eax = 0u;  // 0079154C xor eax, eax
loc_0079154E:
    c.eax = R32(c.eax);  // 0079154E mov eax, [eax]
    Push(c, c.ecx);  // 00791550 push ecx
    Push(c, c.eax);  // 00791551 push eax
    CallAt(c, R32(0x922188u), 0x00791558);  // 00791552 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00791558 add esp, 0x08
loc_0079155B:
    c.esi = R32(c.esp + 0x34u);  // 0079155B mov esi, [esp+0x34]
    if (c.esi == R32(0x922EB4u)) goto loc_007915A1;  // 00791565 jz 0x007915A1
    c.eax = R32(0x9220D8u);  // 00791567 mov eax, [0x009220D8]
    if (c.eax != 0) {  // 0079156E jz 0x00791575
        c.eax = c.eax + 0x4u;  // 00791570 add eax, 0x04
        goto loc_00791577;  // 00791573 jmp 0x00791577
    }
    c.eax = 0u;  // 00791575 xor eax, eax
loc_00791577:
    c.ecx = R32(c.eax);  // 00791577 mov ecx, [eax]
    Push(c, c.esi);  // 00791579 push esi
    Push(c, c.ecx);  // 0079157A push ecx
    CallAt(c, R32(0x9221A4u), 0x00791581);  // 0079157B call [0x009221A4]
    c.eax = R32(0x9220D8u);  // 00791581 mov eax, [0x009220D8]
    c.esp = c.esp + 0x8u;  // 00791586 add esp, 0x08
    if (c.eax != 0) {  // 0079158B jz 0x00791592
        c.eax = c.eax + 0x4u;  // 0079158D add eax, 0x04
        goto loc_00791594;  // 00791590 jmp 0x00791594
    }
    c.eax = 0u;  // 00791592 xor eax, eax
loc_00791594:
    c.eax = R32(c.eax);  // 00791594 mov eax, [eax]
    Push(c, c.esi);  // 00791596 push esi
    Push(c, c.eax);  // 00791597 push eax
    CallAt(c, R32(0x922188u), 0x0079159E);  // 00791598 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0079159E add esp, 0x08
loc_007915A1:
    Push(c, 0x0u);  // 007915A1 push 0x00
    CallAt(c, 0x0011E4F0, 0x007915A8);  // 007915A3 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007915A8 add esp, 0x04
    goto loc_007915A1;  // 007915AB jmp 0x007915A1
}

// BroLvl_drageeth_WaitLoop_791630 (00791630): a piece of FUN_00762b10 (+0x190); calls Scr_Wait; the script interface's 0x922188, 0x9221A4, 0x9223C4; a loop (the same code as BroLvl_buchholz_WaitLoop_762CA0, 0x00762CA0, of BUCHHOLZ)
void BroLvl_drageeth_WaitLoop_791630(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.esi);  // 00791630 push esi
    c.esi = R32(c.esp + 0x8u);  // 00791631 mov esi, [esp+0x08]
    Push(c, c.edi);  // 00791635 push edi
    Push(c, 0x6730AE8u);  // 00791636 push 0x6730AE8
    Push(c, c.esi);  // 0079163B push esi
    CallAt(c, R32(0x922188u), 0x00791642);  // 0079163C call [0x00922188]
    c.edi = R32(c.esp + 0x30u);  // 00791642 mov edi, [esp+0x30]
    c.eax = R32(0x922EB4u);  // 00791646 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 0079164B add esp, 0x08
    if (c.edi != c.eax) {  // 00791650 jz 0x00791665
        Push(c, c.edi);  // 00791652 push edi
        Push(c, c.esi);  // 00791653 push esi
        CallAt(c, R32(0x9221A4u), 0x0079165A);  // 00791654 call [0x009221A4]
        Push(c, c.edi);  // 0079165A push edi
        Push(c, c.esi);  // 0079165B push esi
        CallAt(c, R32(0x922188u), 0x00791662);  // 0079165C call [0x00922188]
        c.esp = c.esp + 0x10u;  // 00791662 add esp, 0x10
    }
    c.eax = R32(c.esp + 0x2Cu);  // 00791665 mov eax, [esp+0x2C]
    LoadSS(c, 0, R32(0x922EACu));  // 00791669 movss xmm0, dword ptr [0x00922EAC]
    W32(c.esp + 0xCu, c.eax);  // 00791671 mov [esp+0x0C], eax
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 00791675 movss xmm1, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 0079167E lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00791682 movss [esp+0x28], xmm0
    if (EvenParity(ua & ub)) {  // 00791688 jnp 0x00791698
        CallAt(c, R32(0x9223C4u), 0x00791690);  // 0079168A call [0x009223C4]
        LoadSS(c, 0, R32(0x922EACu));  // 00791690 movss xmm0, dword ptr [0x00922EAC]
    }
    c.ecx = R32(c.esp + 0x28u);  // 00791698 mov ecx, [esp+0x28]
    W32(c.esp + 0xCu, c.ecx);  // 0079169C mov [esp+0x0C], ecx
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 007916A0 movss xmm1, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[1].f[0], c.xmm[0].f[0]));  // 007916A9 lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007916F0;  // 007916AD jnp 0x007916F0
    W32(c.esp + 0xCu, c.ecx);  // 007916AF mov [esp+0x0C], ecx
loc_007916B3:
    CallAt(c, R32(0x9223C4u), 0x007916B9);  // 007916B3 call [0x009223C4]
    LoadSS(c, 1, R32(c.esp + 0xCu));  // 007916B9 movss xmm1, dword ptr [esp+0x0C]
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007916BF cvtsi2ss xmm0, eax
    if (c.xmm[1].f[0] > c.xmm[0].f[0]) {  // 007916C6 jbe 0x007916CF
        c.eax = 0x1u;  // 007916C8 mov eax, 0x01
        goto loc_007916D1;  // 007916CD jmp 0x007916D1
    }
    c.eax = 0u;  // 007916CF xor eax, eax
loc_007916D1:
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 007916D1 cvtsi2ss xmm0, eax
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x83EAFCu)));  // 007916DC lahf
    if (!EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) goto loc_007916FC;  // 007916E0 jnp 0x007916FC
    Push(c, 0x0u);  // 007916E2 push 0x00
    CallAt(c, 0x0011E4F0, 0x007916E9);  // 007916E4 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007916E9 add esp, 0x04
    goto loc_007916B3;  // 007916EC jmp 0x007916B3
loc_007916F0:
    Push(c, 0x0u);  // 007916F0 push 0x00
    CallAt(c, 0x0011E4F0, 0x007916F7);  // 007916F2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007916F7 add esp, 0x04
    goto loc_007916F0;  // 007916FA jmp 0x007916F0
loc_007916FC:
    c.edi = Pop(c);  // 007916FC pop edi
    c.esi = Pop(c);  // 007916FD pop esi
    return Ret(c);  // 007916FE ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(007970D0) { decomp::BroLvl_drageeth_teeth_Event18V2Bombs_WaitOnObject_7970D0(ctx); }
DECOMP_FUNC(0079AED0) { decomp::BroLvl_drageeth_teeth_LineLookOut_WaitTill_79AED0(ctx); }
DECOMP_FUNC(007A3F40) { decomp::BroLvl_drageeth_Scr_StartThread_ent_DRAGEETH_WaitOnObject_7A3F40(ctx); }
DECOMP_FUNC(007A71B0) { decomp::BroLvl_drageeth_RunOn_7A71B0(ctx); }
DECOMP_FUNC(007A81C0) { decomp::BroLvl_drageeth_teeth_15_SecondPillboxDoor_RunOn_7A81C0(ctx); }
DECOMP_FUNC(00794A70) { decomp::BroLvl_drageeth_RunOn_794A70(ctx); }
DECOMP_FUNC(00794BE0) { decomp::BroLvl_drageeth_RunOn_794BE0(ctx); }
DECOMP_FUNC(007949A0) { decomp::BroLvl_drageeth_RunOn_7949A0(ctx); }
DECOMP_FUNC(00791500) { decomp::BroLvl_drageeth_WaitLoop_791500(ctx); }
DECOMP_FUNC(00791630) { decomp::BroLvl_drageeth_WaitLoop_791630(ctx); }
