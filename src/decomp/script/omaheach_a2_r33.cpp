// script / OMAHEACH mission section, agent 2 round 33: omaheach level script functions that reach a script wait (the waits stood in for tests; the play check runs them once, unchecked)
// and have no twin decompiled before (one per shape; the identical copies are generated from these in the same round),
// drafted by tools/decomp/draft.py and reviewed line by line against the game's listing (each line keeps the
// instruction it comes from): the same registers, pushes, SEH frames and return addresses as the game. The script
// interface's slots (0x922xxx) are named by the engine function the running game holds in each.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaheach_GetHealth_SetHealth (006923E0): calls the script interface's ScrEnt_GetHealth, the script interface's ScrEnt_SetHealth, Scr_WaitTill, the script interface's ScrEnt_SetHealth
void BroLvl_omaheach_GetHealth_SetHealth(X86Context& c) {
    Push(c, c.ebx);  // 006923E0 push ebx
    Push(c, c.esi);  // 006923E1 push esi
    c.esi = R32(c.esp + 0xCu);  // 006923E2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 006923E6 push edi
    Push(c, c.esi);  // 006923E7 push esi
    CallAt(c, R32(0x922B90u), 0x006923EE);  // 006923E8 call [0x00922B90]
    c.edi = R32(c.esp + 0x18u);  // 006923EE mov edi, [esp+0x18]
    Push(c, c.edi);  // 006923F2 push edi
    Push(c, c.esi);  // 006923F3 push esi
    CallAt(c, R32(0x922B94u), 0x006923FA);  // 006923F4 call [0x00922B94]
    c.esp = c.esp + 0xCu;  // 006923FA add esp, 0x0C
    c.ebx = 0xCE270885u;  // 006923FD mov ebx, 0xCE270885
loc_00692402:
    Push(c, c.ebx);  // 00692402 push ebx
    Push(c, c.ecx);  // 00692403 push ecx
    c.eax = c.esp;  // 00692404 mov eax, esp
    W32(c.eax, c.esi);  // 00692406 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069240D);  // 00692408 call 0x0011E570
    Push(c, c.edi);  // 0069240D push edi
    Push(c, c.esi);  // 0069240E push esi
    CallAt(c, R32(0x922B94u), 0x00692415);  // 0069240F call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 00692415 add esp, 0x10
    goto loc_00692402;  // 00692418 jmp 0x00692402
}

// BroLvl_omaheach_HashName_PlaySound_Water_Surf (006943A6): calls Scr_HashName ("Water_Surf", "sound_done"), the script interface's GScr_PlaySound, Scr_WaitTill
void BroLvl_omaheach_HashName_PlaySound_Water_Surf(X86Context& c) {
    c.esp = c.esp;  // 006943A6 lea esp, [esp]
    c.ecx = c.ecx;  // 006943AD lea ecx, [ecx]
loc_006943B0:
    Push(c, 0x80DA4Cu);  // 006943B0 push 0x80DA4C
    c.ecx = c.esp + 0x28u;  // 006943B5 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x006943BE);  // 006943B9 call 0x0011EB50
    c.esi = c.eax;  // 006943BE mov esi, eax
    c.eax = c.esp + 0xCu;  // 006943C0 lea eax, [esp+0x0C]
    Push(c, 0x808CC0u);  // 006943C4 push 0x808CC0
    Push(c, c.eax);  // 006943C9 push eax
    W32(c.esp + 0x24u, 0x0u);  // 006943CA mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D890, 0x006943D7);  // 006943D2 call 0x0011D890
    c.eax = R32(c.eax);  // 006943D7 mov eax, [eax]
    Push(c, 0x0u);  // 006943D9 push 0x00
    Push(c, 0x0u);  // 006943DB push 0x00
    Push(c, c.eax);  // 006943DD push eax
    Push(c, c.esi);  // 006943DE push esi
    Push(c, c.edi);  // 006943DF push edi
    CallAt(c, R32(0x9221DCu), 0x006943E6);  // 006943E0 call [0x009221DC]
    c.esp = c.esp + 0x1Cu;  // 006943E6 add esp, 0x1C
    c.ecx = c.esp + 0x24u;  // 006943E9 lea ecx, [esp+0x24]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006943ED mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006943FA);  // 006943F5 call 0x0011D640
    Push(c, c.ebx);  // 006943FA push ebx
    Push(c, c.ecx);  // 006943FB push ecx
    c.eax = c.esp;  // 006943FC mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006943FE mov [esp+0x18], esp
    W32(c.eax, c.edi);  // 00694402 mov [eax], edi
    CallAt(c, 0x0011E570, 0x00694409);  // 00694404 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00694409 add esp, 0x08
    goto loc_006943B0;  // 0069440C jmp 0x006943B0
}

// BroLvl_omaheach_HudSetTextByHash_WaitFrames (00696B00): calls the script interface's GScr_HudSetTextByHash, Scr_WaitFrames, Scr_Wait, a tail jump to the script interface's GScr_HudSetTextByHash
void BroLvl_omaheach_HudSetTextByHash_WaitFrames(X86Context& c) {
    Push(c, 0x2ACE512Bu);  // 00696B00 push 0x2ACE512B
    CallAt(c, R32(0x922364u), 0x00696B0B);  // 00696B05 call [0x00922364]
    c.eax = R32(0x921F94u);  // 00696B0B mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0xA88u);  // 00696B10 mov eax, [eax+0xA88]
    c.esp = c.esp + 0x4u;  // 00696B16 add esp, 0x04
    if (c.eax != 0xFFFFFFFFu) goto loc_00696B3B;  // 00696B1C jnz 0x00696B3B
    c.edi = c.edi;  // 00696B1E mov edi, edi
loc_00696B20:
    Push(c, 0x0u);  // 00696B20 push 0x00
    CallAt(c, 0x0011E540, 0x00696B27);  // 00696B22 call 0x0011E540
    c.ecx = R32(0x921F94u);  // 00696B27 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0xA88u);  // 00696B2D mov eax, [ecx+0xA88]
    c.esp = c.esp + 0x4u;  // 00696B33 add esp, 0x04
    if (c.eax == 0xFFFFFFFFu) goto loc_00696B20;  // 00696B39 jz 0x00696B20
loc_00696B3B:
    Push(c, 0x3F800000u);  // 00696B3B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00696B45);  // 00696B40 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00696B45 add esp, 0x04
    W32(c.esp + 0x4u, 0xFFFFFFFFu);  // 00696B48 mov dword ptr [esp+0x04], 0xFFFFFFFF
    return Jump(c, R32(0x922364u));  // 00696B50 jmp [0x00922364]
}

// BroLvl_omaheach_EndOn_DoDamage (006980F0): calls the script interface's Scr_EndOn, the script interface's GScr_DoDamage, the script interface's Scr_RandomInt, Scr_Wait
void BroLvl_omaheach_EndOn_DoDamage(X86Context& c) {
    c.esp = c.esp - 0xCu;  // 006980F0 sub esp, 0x0C
    Push(c, c.esi);  // 006980F3 push esi
    c.esi = R32(c.esp + 0x14u);  // 006980F4 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 006980F8 push 0x6730AE8
    Push(c, c.esi);  // 006980FD push esi
    CallAt(c, R32(0x922188u), 0x00698104);  // 006980FE call [0x00922188]
    c.esp = c.esp + 0x8u;  // 00698104 add esp, 0x08
    goto loc_00698110;  // 00698107 jmp 0x00698110
loc_00698110:
    LoadSS(c, 0, R32(0x922EB8u));  // 00698110 movss xmm0, dword ptr [0x00922EB8]
    c.eax = c.esp + 0x4u;  // 00698118 lea eax, [esp+0x04]
    Push(c, c.eax);  // 0069811C push eax
    Push(c, 0x41200000u);  // 0069811D push 0x41200000
    Push(c, c.esi);  // 00698122 push esi
    W32(c.esp + 0x10u, c.xmm[0].u[0]);  // 00698123 movss [esp+0x10], xmm0
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 00698129 movss [esp+0x14], xmm0
    W32(c.esp + 0x18u, c.xmm[0].u[0]);  // 0069812F movss [esp+0x18], xmm0
    CallAt(c, R32(0x922558u), 0x0069813B);  // 00698135 call [0x00922558]
    Push(c, 0x5u);  // 0069813B push 0x05
    CallAt(c, R32(0x92222Cu), 0x00698143);  // 0069813D call [0x0092222C]
    c.esp = c.esp + 0xCu;  // 00698143 add esp, 0x0C
    c.xmm[0].f[0] = float(int32_t(c.eax));  // 00698146 cvtsi2ss xmm0, eax
    W32(c.esp, c.xmm[0].u[0]);  // 0069814A movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x00698154);  // 0069814F call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 00698154 add esp, 0x04
    goto loc_00698110;  // 00698157 jmp 0x00698110
}

// BroLvl_omaheach_Call (0069C070): calls 0x6974F0; in an SEH frame, its script strings released
void BroLvl_omaheach_Call(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0069C070 push 0xFFFFFFFF
    Push(c, 0x35C160u);  // 0069C072 push 0x35C160
    c.eax = R32(c.fs_base);  // 0069C077 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069C07D push eax
    W32(c.fs_base, c.esp);  // 0069C07E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0069C085 push ecx
    Push(c, c.ecx);  // 0069C086 push ecx
    c.eax = c.esp;  // 0069C087 mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0069C089 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0069C08D push ecx
    W32(c.eax, 0x8u);  // 0069C08E mov dword ptr [eax], 0x08
    c.eax = c.esp + 0x20u;  // 0069C094 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 0069C098 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0069C09A mov [esp+0x08], esp
    Push(c, c.eax);  // 0069C09E push eax
    W32(c.esp + 0x18u, 0x0u);  // 0069C09F mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0069C0AC);  // 0069C0A7 call 0x0011D5E0
    Push(c, c.ecx);  // 0069C0AC push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0069C0AD mov ecx, [esp+0x20]
    c.eax = c.esp;  // 0069C0B1 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0069C0B3 mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0069C0B7 mov [eax], ecx
    CallAt(c, 0x006974F0, 0x0069C0BE);  // 0069C0B9 call 0x006974F0
    c.esp = c.esp + 0xCu;  // 0069C0BE add esp, 0x0C
    c.ecx = c.esp + 0x18u;  // 0069C0C1 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 0069C0C5 mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0069C0D2);  // 0069C0CD call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 0069C0D2 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0069C0D6 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0069C0DD add esp, 0x10
    return Ret(c);  // 0069C0E0 ret
}

// BroLvl_omaheach_EndOn_Wait_player_would_be_killed_now (0069C0F0): calls the script interface's Scr_EndOn, Scr_Wait, ScrCall_SendGameMessageBoldCStr_LIBEATOR ("player would be killed now!")
void BroLvl_omaheach_EndOn_Wait_player_would_be_killed_now(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F94u);  // 0069C0F0 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.esi);  // 0069C0F7 push esi
    if (ua != 0) {  // 0069C0F8 jz 0x0069C0FF
        c.eax = c.eax + 0x4u;  // 0069C0FA add eax, 0x04
        goto loc_0069C101;  // 0069C0FD jmp 0x0069C101
    }
    c.eax = 0u;  // 0069C0FF xor eax, eax
loc_0069C101:
    c.eax = R32(c.eax);  // 0069C101 mov eax, [eax]
    Push(c, 0x194DF63Du);  // 0069C103 push 0x194DF63D
    Push(c, c.eax);  // 0069C108 push eax
    CallAt(c, R32(0x922188u), 0x0069C10F);  // 0069C109 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0069C10F add esp, 0x08
    c.esi = 0xFu;  // 0069C112 mov esi, 0x0F
    goto loc_0069C120;  // 0069C117 jmp 0x0069C120
loc_0069C120:
    Push(c, 0x3F800000u);  // 0069C120 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069C12A);  // 0069C125 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0069C12A add esp, 0x04
    c.esi = c.esi - 1u;  // 0069C12D dec esi
    if (c.esi != 0) goto loc_0069C120;  // 0069C12E jnz 0x0069C120
    Push(c, 0x816750u);  // 0069C130 push 0x816750
    CallAt(c, 0x005B45B0, 0x0069C13A);  // 0069C135 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 0069C13A mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 0069C13F add esp, 0x04
    W32(c.eax + 0xA30u, 0x1u);  // 0069C142 mov dword ptr [eax+0xA30], 0x01
    c.esi = Pop(c);  // 0069C14C pop esi
    return Ret(c);  // 0069C14D ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006923E0) { decomp::BroLvl_omaheach_GetHealth_SetHealth(ctx); }
DECOMP_FUNC(006943A6) { decomp::BroLvl_omaheach_HashName_PlaySound_Water_Surf(ctx); }
DECOMP_FUNC(00696B00) { decomp::BroLvl_omaheach_HudSetTextByHash_WaitFrames(ctx); }
DECOMP_FUNC(006980F0) { decomp::BroLvl_omaheach_EndOn_DoDamage(ctx); }
DECOMP_FUNC(0069C070) { decomp::BroLvl_omaheach_Call(ctx); }
DECOMP_FUNC(0069C0F0) { decomp::BroLvl_omaheach_EndOn_Wait_player_would_be_killed_now(ctx); }
