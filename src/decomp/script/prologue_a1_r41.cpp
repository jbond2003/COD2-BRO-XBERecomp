// script / PROLOGUE mission section, agent 1 round 41: functions of the prologue level script that call through the
// script interface's slots (0x922xxx) or a thread functor's body, drafted by tools/decomp/draft.py and reviewed line
// by line against the game's listing (each line keeps the instruction it comes from): the same registers, pushes,
// SEH frames and return addresses as the game. The thread functors' Invoke methods and deleting destructors, the
// Scr_StartThread helpers that make and start them, entity field tests and a few level helpers.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_prologue_PlayAlias54E3B2B6 (0041A570): (ent, mode) the script interface's 0x9225E4 with (ent, 0x54E3B2B6, field E0B632E2 when mode is 2 else E0B632E1, field root, 1.0, 0.2, 1.0, 1)
void BroLvl_prologue_PlayAlias54E3B2B6(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.esp + 0x8u);  // 0041A570 mov eax, [esp+0x08]
    Push(c, c.esi);  // 0041A574 push esi
    c.esi = R32(c.esp + 0x8u);  // 0041A575 mov esi, [esp+0x08]
    Push(c, c.edi);  // 0041A579 push edi
    Push(c, c.ecx);  // 0041A57A push ecx
    ua = c.eax; ub = 0x2u;
    c.eax = c.esp;  // 0041A57E mov eax, esp
    W32(c.eax, c.esi);  // 0041A580 mov [eax], esi
    if (ua == ub) {  // 0041A582 jnz 0x0041A5BB
        CallAt(c, 0x00135330, 0x0041A589);  // 0041A584 call 0x00135330
        c.edi = R32(c.eax);  // 0041A589 mov edi, [eax]
        c.eax = c.esp;  // 0041A58B mov eax, esp
        W32(c.eax, c.esi);  // 0041A58D mov [eax], esi
        CallAt(c, 0x001351F0, 0x0041A594);  // 0041A58F call 0x001351F0
        c.eax = R32(c.eax);  // 0041A594 mov eax, [eax]
        Push(c, 0x1u);  // 0041A596 push 0x01
        Push(c, 0x3F800000u);  // 0041A598 push 0x3F800000
        Push(c, 0x3E4CCCCDu);  // 0041A59D push 0x3E4CCCCD
        Push(c, 0x3F800000u);  // 0041A5A2 push 0x3F800000
        Push(c, c.edi);  // 0041A5A7 push edi
        Push(c, c.eax);  // 0041A5A8 push eax
        Push(c, 0x54E3B2B6u);  // 0041A5A9 push 0x54E3B2B6
        Push(c, c.esi);  // 0041A5AE push esi
        CallAt(c, R32(0x9225E4u), 0x0041A5B5);  // 0041A5AF call [0x009225E4]
        c.esp = c.esp + 0x24u;  // 0041A5B5 add esp, 0x24
        c.edi = Pop(c);  // 0041A5B8 pop edi
        c.esi = Pop(c);  // 0041A5B9 pop esi
        return Ret(c);  // 0041A5BA ret
    }
    CallAt(c, 0x00135330, 0x0041A5C0);  // 0041A5BB call 0x00135330
    c.edi = R32(c.eax);  // 0041A5C0 mov edi, [eax]
    c.eax = c.esp;  // 0041A5C2 mov eax, esp
    W32(c.eax, c.esi);  // 0041A5C4 mov [eax], esi
    CallAt(c, 0x00135150, 0x0041A5CB);  // 0041A5C6 call 0x00135150
    c.ecx = R32(c.eax);  // 0041A5CB mov ecx, [eax]
    Push(c, 0x1u);  // 0041A5CD push 0x01
    Push(c, 0x3F800000u);  // 0041A5CF push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 0041A5D4 push 0x3E4CCCCD
    Push(c, 0x3F800000u);  // 0041A5D9 push 0x3F800000
    Push(c, c.edi);  // 0041A5DE push edi
    Push(c, c.ecx);  // 0041A5DF push ecx
    Push(c, 0x54E3B2B6u);  // 0041A5E0 push 0x54E3B2B6
    Push(c, c.esi);  // 0041A5E5 push esi
    CallAt(c, R32(0x9225E4u), 0x0041A5EC);  // 0041A5E6 call [0x009225E4]
    c.esp = c.esp + 0x24u;  // 0041A5EC add esp, 0x24
    c.edi = Pop(c);  // 0041A5EF pop edi
    c.esi = Pop(c);  // 0041A5F0 pop esi
    return Ret(c);  // 0041A5F1 ret
}

// BroLvl_prologue_Iface1C4ByStringThenDelete (0041A600): (s1, s2) when s1 is not empty the script interface's 0x9221C4 (&s1, 0x8007A3D3, 0, 0, 0), else when s2 is not empty (&s2, 0xEE2890D4, 0, 0, 0); what it returns (or 0) deleted (0x922540); both string arguments released (an SEH frame)
void BroLvl_prologue_Iface1C4ByStringThenDelete(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0041A600 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041A606 push 0xFFFFFFFF
    Push(c, 0x33B04Au);  // 0041A608 push 0x33B04A
    Push(c, c.eax);  // 0041A60D push eax
    W32(c.fs_base, c.esp);  // 0041A60E mov fs:[0x00000000], esp
    c.ecx = R32(c.esp + 0x14u);  // 0041A615 mov ecx, [esp+0x14]
    c.eax = 0u;  // 0041A619 xor eax, eax
    ua = c.ecx;
    W32(c.esp + 0x8u, 0x1u);  // 0041A61D mov dword ptr [esp+0x08], 0x01
    if (ua != 0) {  // 0041A625 jz 0x0041A636
        Push(c, c.eax);  // 0041A627 push eax
        Push(c, c.eax);  // 0041A628 push eax
        Push(c, c.eax);  // 0041A629 push eax
        Push(c, 0x8007A3D3u);  // 0041A62A push 0x8007A3D3
        c.eax = c.esp + 0x24u;  // 0041A62F lea eax, [esp+0x24]
        Push(c, c.eax);  // 0041A633 push eax
        goto loc_0041A64E;  // 0041A634 jmp 0x0041A64E
    }
    c.ecx = R32(c.esp + 0x18u);  // 0041A636 mov ecx, [esp+0x18]
    if (c.ecx == 0) goto loc_0041A657;  // 0041A63C jz 0x0041A657
    Push(c, 0x0u);  // 0041A63E push 0x00
    Push(c, 0x0u);  // 0041A640 push 0x00
    Push(c, 0x0u);  // 0041A642 push 0x00
    Push(c, 0xEE2890D4u);  // 0041A644 push 0xEE2890D4
    c.ecx = c.esp + 0x28u;  // 0041A649 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0041A64D push ecx
loc_0041A64E:
    CallAt(c, R32(0x9221C4u), 0x0041A654);  // 0041A64E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0041A654 add esp, 0x14
loc_0041A657:
    Push(c, c.eax);  // 0041A657 push eax
    CallAt(c, R32(0x922540u), 0x0041A65E);  // 0041A658 call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0041A65E add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0041A661 lea ecx, [esp+0x14]
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 0041A665 mov byte ptr [esp+0x08], 0x00
    CallAt(c, 0x0011D640, 0x0041A66F);  // 0041A66A call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0041A66F lea ecx, [esp+0x18]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0041A673 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041A680);  // 0041A67B call 0x0011D640
    c.ecx = R32(c.esp);  // 0041A680 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0041A683 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0041A68A add esp, 0x0C
    return Ret(c);  // 0041A68D ret
}

// BroLvl_prologue_Iface320WithText (0041A700): (s) the script interface's 0x922320 with the text of the string argument s (its rep + 6, or 0 when empty), then s released (an SEH frame)
void BroLvl_prologue_Iface320WithText(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 0041A700 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0041A706 push 0xFFFFFFFF
    Push(c, 0x33B05Cu);  // 0041A708 push 0x33B05C
    Push(c, c.eax);  // 0041A70D push eax
    W32(c.fs_base, c.esp);  // 0041A70E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x14u);  // 0041A715 mov eax, [esp+0x14]
    ua = c.eax;
    W32(c.esp + 0x8u, 0x0u);  // 0041A71B mov dword ptr [esp+0x08], 0x00
    if (ua != 0) {  // 0041A723 jz 0x0041A72A
        c.eax = c.eax + 0x6u;  // 0041A725 add eax, 0x06
        goto loc_0041A72C;  // 0041A728 jmp 0x0041A72C
    }
    c.eax = 0u;  // 0041A72A xor eax, eax
loc_0041A72C:
    Push(c, c.eax);  // 0041A72C push eax
    CallAt(c, R32(0x922320u), 0x0041A733);  // 0041A72D call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0041A733 add esp, 0x04
    c.ecx = c.esp + 0x14u;  // 0041A736 lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 0041A73A mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041A747);  // 0041A742 call 0x0011D640
    c.ecx = R32(c.esp);  // 0041A747 mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 0041A74A mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 0041A751 add esp, 0x0C
    return Ret(c);  // 0041A754 ret
}

// BroLvl_prologue_RandomManDownMedicLine (0041AA00): (result) a random 0..2 (the script interface's 0x92222C): 0 "SQD_DEN_SIT_09_Medic", 1 "SQD_DEN_SIT_08_ManDownMed", else the empty string, made into the script string result
void BroLvl_prologue_RandomManDownMedicLine(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, c.ecx);  // 0041AA00 push ecx
    Push(c, c.esi);  // 0041AA01 push esi
    Push(c, 0x2u);  // 0041AA02 push 0x02
    W32(c.esp + 0x8u, 0x0u);  // 0041AA04 mov dword ptr [esp+0x08], 0x00
    CallAt(c, R32(0x92222Cu), 0x0041AA12);  // 0041AA0C call [0x0092222C]
    c.esi = R32(c.esp + 0x10u);  // 0041AA12 mov esi, [esp+0x10]
    c.esp = c.esp + 0x4u;  // 0041AA16 add esp, 0x04
    ua = c.eax; ub = 0x0u;
    c.eax = c.eax - 0x0u;  // 0041AA19 sub eax, 0x00
    c.ecx = c.esi;  // 0041AA1C mov ecx, esi
    if (ua != ub) {  // 0041AA1E jz 0x0041AA41
        c.eax = c.eax - 1u;  // 0041AA20 dec eax
        if (c.eax != 0) {  // 0041AA21 jz 0x0041AA32
            Push(c, 0x922E90u);  // 0041AA23 push 0x922E90
            CallAt(c, 0x0011D5E0, 0x0041AA2D);  // 0041AA28 call 0x0011D5E0
            c.eax = c.esi;  // 0041AA2D mov eax, esi
            c.esi = Pop(c);  // 0041AA2F pop esi
            c.ecx = Pop(c);  // 0041AA30 pop ecx
            return Ret(c);  // 0041AA31 ret
        }
        Push(c, 0x7F4904u);  // 0041AA32 push 0x7F4904
        CallAt(c, 0x0011EB50, 0x0041AA3C);  // 0041AA37 call 0x0011EB50
        c.eax = c.esi;  // 0041AA3C mov eax, esi
        c.esi = Pop(c);  // 0041AA3E pop esi
        c.ecx = Pop(c);  // 0041AA3F pop ecx
        return Ret(c);  // 0041AA40 ret
    }
    Push(c, 0x7F48ECu);  // 0041AA41 push 0x7F48EC
    CallAt(c, 0x0011EB50, 0x0041AA4B);  // 0041AA46 call 0x0011EB50
    c.eax = c.esi;  // 0041AA4B mov eax, esi
    c.esi = Pop(c);  // 0041AA4D pop esi
    c.ecx = Pop(c);  // 0041AA4E pop ecx
    return Ret(c);  // 0041AA4F ret
}

// BroLvl_prologue_InitVehicleSpawners (0041AA50): the level object's +0x894 and +0x864 set to the script interface's 0x922494 of "prologue_Vehicles01" and "prologue_Vehicles02" (each a temporary script string, released after; an SEH frame)
void BroLvl_prologue_InitVehicleSpawners(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041AA50 push 0xFFFFFFFF
    Push(c, 0x33B076u);  // 0041AA52 push 0x33B076
    c.eax = R32(c.fs_base);  // 0041AA57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041AA5D push eax
    W32(c.fs_base, c.esp);  // 0041AA5E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041AA65 sub esp, 0x08
    Push(c, 0x7F4934u);  // 0041AA68 push 0x7F4934
    c.ecx = c.esp + 0x4u;  // 0041AA6D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0041AA76);  // 0041AA71 call 0x0011EB50
    c.eax = c.esp;  // 0041AA76 lea eax, [esp]
    Push(c, c.eax);  // 0041AA79 push eax
    W32(c.esp + 0x14u, 0x0u);  // 0041AA7A mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922494u), 0x0041AA88);  // 0041AA82 call [0x00922494]
    c.ecx = R32(0x921CBCu);  // 0041AA88 mov ecx, [0x00921CBC]
    W32(c.ecx + 0x894u, c.eax);  // 0041AA8E mov [ecx+0x894], eax
    c.esp = c.esp + 0x4u;  // 0041AA94 add esp, 0x04
    c.ecx = c.esp;  // 0041AA97 lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0041AA9A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041AAA7);  // 0041AAA2 call 0x0011D640
    Push(c, 0x7F4920u);  // 0041AAA7 push 0x7F4920
    c.ecx = c.esp + 0x8u;  // 0041AAAC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x0041AAB5);  // 0041AAB0 call 0x0011EB50
    c.edx = c.esp + 0x4u;  // 0041AAB5 lea edx, [esp+0x04]
    Push(c, c.edx);  // 0041AAB9 push edx
    W32(c.esp + 0x14u, 0x1u);  // 0041AABA mov dword ptr [esp+0x14], 0x01
    CallAt(c, R32(0x922494u), 0x0041AAC8);  // 0041AAC2 call [0x00922494]
    c.ecx = R32(0x921CBCu);  // 0041AAC8 mov ecx, [0x00921CBC]
    W32(c.ecx + 0x864u, c.eax);  // 0041AACE mov [ecx+0x864], eax
    c.esp = c.esp + 0x4u;  // 0041AAD4 add esp, 0x04
    c.ecx = c.esp + 0x4u;  // 0041AAD7 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0041AADB mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041AAE8);  // 0041AAE3 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0041AAE8 mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0041AAEC mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0041AAF3 add esp, 0x14
    return Ret(c);  // 0041AAF6 ret
}

// BroLvl_prologue_LevelApi_IsAnimType (0041B910): the level callback at +0x60: (i, a, b) when i is below 12, the script interface's 0x922160 (a, the i-th of "flak88", "flakvierling", ..., "generic_human", ..., b) != 0; else 0 (al)
void BroLvl_prologue_LevelApi_IsAnimType(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x30u;  // 0041B910 sub esp, 0x30
    c.eax = R32(c.esp + 0x34u);  // 0041B913 mov eax, [esp+0x34]
    ua = c.eax; ub = 0xCu;
    W32(c.esp, 0x7F49D4u);  // 0041B91A mov dword ptr [esp], 0x7F49D4
    W32(c.esp + 0x4u, 0x7F49C4u);  // 0041B921 mov dword ptr [esp+0x04], 0x7F49C4
    W32(c.esp + 0x8u, 0x7F49B0u);  // 0041B929 mov dword ptr [esp+0x08], 0x7F49B0
    W32(c.esp + 0xCu, 0x83A894u);  // 0041B931 mov dword ptr [esp+0x0C], 0x83A894
    W32(c.esp + 0x10u, 0x7F49A8u);  // 0041B939 mov dword ptr [esp+0x10], 0x7F49A8
    W32(c.esp + 0x14u, 0x7F499Cu);  // 0041B941 mov dword ptr [esp+0x14], 0x7F499C
    W32(c.esp + 0x18u, 0x7F498Cu);  // 0041B949 mov dword ptr [esp+0x18], 0x7F498C
    W32(c.esp + 0x1Cu, 0x7F4978u);  // 0041B951 mov dword ptr [esp+0x1C], 0x7F4978
    W32(c.esp + 0x20u, 0x7F4970u);  // 0041B959 mov dword ptr [esp+0x20], 0x7F4970
    W32(c.esp + 0x24u, 0x7F4960u);  // 0041B961 mov dword ptr [esp+0x24], 0x7F4960
    W32(c.esp + 0x28u, 0x7F4954u);  // 0041B969 mov dword ptr [esp+0x28], 0x7F4954
    W32(c.esp + 0x2Cu, 0x7F4948u);  // 0041B971 mov dword ptr [esp+0x2C], 0x7F4948
    if (int32_t(ua) < int32_t(ub)) {  // 0041B979 jnl 0x0041B99B
        c.ecx = R32(c.esp + 0x3Cu);  // 0041B97B mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + c.eax * 4);  // 0041B97F mov edx, [esp+eax*4]
        c.eax = R32(c.esp + 0x38u);  // 0041B982 mov eax, [esp+0x38]
        Push(c, c.ecx);  // 0041B986 push ecx
        Push(c, c.edx);  // 0041B987 push edx
        Push(c, c.eax);  // 0041B988 push eax
        CallAt(c, R32(0x922160u), 0x0041B98F);  // 0041B989 call [0x00922160]
        c.esp = c.esp + 0xCu;  // 0041B98F add esp, 0x0C
        SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 0041B994 setnz al
        c.esp = c.esp + 0x30u;  // 0041B997 add esp, 0x30
        return Ret(c);  // 0041B99A ret
    }
    SetLow8(c.eax, 0u);  // 0041B99B xor al, al
    c.esp = c.esp + 0x30u;  // 0041B99D add esp, 0x30
    return Ret(c);  // 0041B9A0 ret
}

// BroLvl_prologue_IfaceC44Event1Driver (0041CF10): (x) the script interface's 0x922C44 with the script string "event1_driver" (copied) and x (an SEH frame)
void BroLvl_prologue_IfaceC44Event1Driver(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0041CF10 push 0xFFFFFFFF
    Push(c, 0x33B22Cu);  // 0041CF12 push 0x33B22C
    c.eax = R32(c.fs_base);  // 0041CF17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041CF1D push eax
    W32(c.fs_base, c.esp);  // 0041CF1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0041CF25 sub esp, 0x08
    Push(c, 0x7F4E78u);  // 0041CF28 push 0x7F4E78
    c.ecx = c.esp + 0x4u;  // 0041CF2D lea ecx, [esp+0x04]
    CallAt(c, 0x0011EB50, 0x0041CF36);  // 0041CF31 call 0x0011EB50
    Push(c, c.ecx);  // 0041CF36 push ecx
    c.eax = c.esp + 0x4u;  // 0041CF37 lea eax, [esp+0x04]
    c.ecx = c.esp;  // 0041CF3B mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0041CF3D mov [esp+0x08], esp
    Push(c, c.eax);  // 0041CF41 push eax
    W32(c.esp + 0x18u, 0x0u);  // 0041CF42 mov dword ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D5E0, 0x0041CF4F);  // 0041CF4A call 0x0011D5E0
    c.ecx = R32(c.esp + 0x1Cu);  // 0041CF4F mov ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0041CF53 push ecx
    CallAt(c, R32(0x922C44u), 0x0041CF5A);  // 0041CF54 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 0041CF5A add esp, 0x08
    c.ecx = c.esp;  // 0041CF5D lea ecx, [esp]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0041CF60 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0041CF6D);  // 0041CF68 call 0x0011D640
    c.ecx = R32(c.esp + 0x8u);  // 0041CF6D mov ecx, [esp+0x08]
    W32(c.fs_base, c.ecx);  // 0041CF71 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x14u;  // 0041CF78 add esp, 0x14
    return Ret(c);  // 0041CF7B ret
}

// BroLvl_prologue_StanceAtMost (0041D850): (result, n) *result = 1 when n is 3 or more or when the player's stance (0x922600 on [0x921CD0]: "crouch" 2, "prone" 1, else 3) is at most n, else 0; returns result (an SEH frame)
void BroLvl_prologue_StanceAtMost(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0041D850 push 0xFFFFFFFF
    Push(c, 0x33B2A8u);  // 0041D852 push 0x33B2A8
    c.eax = R32(c.fs_base);  // 0041D857 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0041D85D push eax
    W32(c.fs_base, c.esp);  // 0041D85E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0041D865 push ecx
    Push(c, c.esi);  // 0041D866 push esi
    Push(c, c.edi);  // 0041D867 push edi
    Push(c, 0x0u);  // 0041D868 push 0x00
    c.ecx = c.esp + 0xCu;  // 0041D86A lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x0041D873);  // 0041D86E call 0x0011D5D0
    c.edi = R32(c.esp + 0x24u);  // 0041D873 mov edi, [esp+0x24]
    c.eax = 0u;  // 0041D877 xor eax, eax
    c.esi = 0x3u;  // 0041D879 mov esi, 0x03
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.esi)) ? 1u : 0u);  // 0041D880 setl al
    W32(c.esp + 0x14u, 0x0u);  // 0041D883 mov dword ptr [esp+0x14], 0x00
    if (c.eax == 0) goto loc_0041D8F2;  // 0041D88D jz 0x0041D8F2
    c.ecx = R32(0x921CD0u);  // 0041D88F mov ecx, [0x00921CD0]
    c.eax = c.esp + 0x8u;  // 0041D895 lea eax, [esp+0x08]
    Push(c, c.eax);  // 0041D899 push eax
    Push(c, c.ecx);  // 0041D89A push ecx
    CallAt(c, R32(0x922600u), 0x0041D8A1);  // 0041D89B call [0x00922600]
    c.edx = c.esp + 0x10u;  // 0041D8A1 lea edx, [esp+0x10]
    Push(c, 0x83AE7Cu);  // 0041D8A5 push 0x83AE7C
    Push(c, c.edx);  // 0041D8AA push edx
    CallAt(c, 0x0011D7C0, 0x0041D8B0);  // 0041D8AB call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 0041D8B0 add esp, 0x10
    if ((c.eax & 0xFF) != 0) {  // 0041D8B5 jz 0x0041D8BE
        c.esi = 0x2u;  // 0041D8B7 mov esi, 0x02
        goto loc_0041D8D9;  // 0041D8BC jmp 0x0041D8D9
    }
    c.eax = c.esp + 0x8u;  // 0041D8BE lea eax, [esp+0x08]
    Push(c, 0x8367FCu);  // 0041D8C2 push 0x8367FC
    Push(c, c.eax);  // 0041D8C7 push eax
    CallAt(c, 0x0011D7C0, 0x0041D8CD);  // 0041D8C8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0041D8CD add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0041D8D9;  // 0041D8D2 jz 0x0041D8D9
    c.esi = 0x1u;  // 0041D8D4 mov esi, 0x01
loc_0041D8D9:
    ua = c.esi; ub = c.edi;
    c.esi = R32(c.esp + 0x1Cu);  // 0041D8DB mov esi, [esp+0x1C]
    c.ecx = c.esp + 0x8u;  // 0041D8DF lea ecx, [esp+0x08]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041D8E3 mov dword ptr [esp+0x14], 0xFFFFFFFF
    if (int32_t(ua) <= int32_t(ub)) goto loc_0041D902;  // 0041D8EB jle 0x0041D902
    W8(c.esi, uint8_t(0x0u));  // 0041D8ED mov byte ptr [esi], 0x00
    goto loc_0041D905;  // 0041D8F0 jmp 0x0041D905
loc_0041D8F2:
    c.esi = R32(c.esp + 0x1Cu);  // 0041D8F2 mov esi, [esp+0x1C]
    W32(c.esp + 0x14u, 0xFFFFFFFFu);  // 0041D8F6 mov dword ptr [esp+0x14], 0xFFFFFFFF
    c.ecx = c.esp + 0x8u;  // 0041D8FE lea ecx, [esp+0x08]
loc_0041D902:
    W8(c.esi, uint8_t(0x1u));  // 0041D902 mov byte ptr [esi], 0x01
loc_0041D905:
    CallAt(c, 0x0011D640, 0x0041D90A);  // 0041D905 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 0041D90A mov ecx, [esp+0x0C]
    c.edi = Pop(c);  // 0041D90E pop edi
    c.eax = c.esi;  // 0041D90F mov eax, esi
    c.esi = Pop(c);  // 0041D911 pop esi
    W32(c.fs_base, c.ecx);  // 0041D912 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 0041D919 add esp, 0x10
    return Ret(c);  // 0041D91C ret
}

// BroLvl_prologue_Iface4C0AtEntOrigin (0041FDD0): (ent, x) the script interface's 0x922684 (ent, &x) and 0x922DC0 (ent), then 0x9224C0 (ent, 0xDDC1555E, ent's origin from 0x922B20, &x, the word at 0x8C5A94)
void BroLvl_prologue_Iface4C0AtEntOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 0041FDD0 sub esp, 0x18
    Push(c, c.esi);  // 0041FDD3 push esi
    c.esi = R32(c.esp + 0x20u);  // 0041FDD4 mov esi, [esp+0x20]
    Push(c, c.edi);  // 0041FDD8 push edi
    c.eax = c.esp + 0x28u;  // 0041FDD9 lea eax, [esp+0x28]
    Push(c, c.eax);  // 0041FDDD push eax
    Push(c, c.esi);  // 0041FDDE push esi
    CallAt(c, R32(0x922684u), 0x0041FDE5);  // 0041FDDF call [0x00922684]
    Push(c, c.esi);  // 0041FDE5 push esi
    CallAt(c, R32(0x922DC0u), 0x0041FDEC);  // 0041FDE6 call [0x00922DC0]
    c.edi = R32(0x8C5A94u);  // 0041FDEC mov edi, [0x008C5A94]
    c.ecx = c.esp + 0x20u;  // 0041FDF2 lea ecx, [esp+0x20]
    Push(c, c.esi);  // 0041FDF6 push esi
    Push(c, c.ecx);  // 0041FDF7 push ecx
    CallAt(c, R32(0x922B20u), 0x0041FDFE);  // 0041FDF8 call [0x00922B20]
    c.edx = R32(c.eax);  // 0041FDFE mov edx, [eax]
    W32(c.esp + 0x1Cu, c.edx);  // 0041FE00 mov [esp+0x1C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0041FE04 mov ecx, [eax+0x04]
    W32(c.esp + 0x20u, c.ecx);  // 0041FE07 mov [esp+0x20], ecx
    c.edx = R32(c.eax + 0x8u);  // 0041FE0B mov edx, [eax+0x08]
    Push(c, c.edi);  // 0041FE0E push edi
    c.eax = c.esp + 0x4Cu;  // 0041FE0F lea eax, [esp+0x4C]
    Push(c, c.eax);  // 0041FE13 push eax
    c.ecx = c.esp + 0x24u;  // 0041FE14 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0041FE18 push ecx
    Push(c, 0xDDC1555Eu);  // 0041FE19 push 0xDDC1555E
    Push(c, c.esi);  // 0041FE1E push esi
    W32(c.esp + 0x38u, c.edx);  // 0041FE1F mov [esp+0x38], edx
    CallAt(c, R32(0x9224C0u), 0x0041FE29);  // 0041FE23 call [0x009224C0]
    c.esp = c.esp + 0x28u;  // 0041FE29 add esp, 0x28
    c.edi = Pop(c);  // 0041FE2C pop edi
    c.esi = Pop(c);  // 0041FE2D pop esi
    c.esp = c.esp + 0x18u;  // 0041FE2E add esp, 0x18
    return Ret(c);  // 0041FE31 ret
}

// BroLvl_prologue_ClearDeathCallbacksAndDelete (004205B0): (ent) the death callbacks (key 0x6730AE8, 0x9221C0) "_spawner_gmi::Axis_Death", "Allies_Death", "KillFriends_MissionFail_OnDeath" and "prologue::Vehicle_TankDeath" removed from ent, then ent deleted (0x922540)
void BroLvl_prologue_ClearDeathCallbacksAndDelete(X86Context& c) {
    Push(c, c.ecx);  // 004205B0 push ecx
    Push(c, c.esi);  // 004205B1 push esi
    c.eax = c.esp + 0x4u;  // 004205B2 lea eax, [esp+0x04]
    Push(c, 0x7F51B0u);  // 004205B6 push 0x7F51B0
    Push(c, c.eax);  // 004205BB push eax
    CallAt(c, 0x0011D890, 0x004205C1);  // 004205BC call 0x0011D890
    c.eax = R32(c.eax);  // 004205C1 mov eax, [eax]
    c.esi = R32(c.esp + 0x14u);  // 004205C3 mov esi, [esp+0x14]
    Push(c, c.eax);  // 004205C7 push eax
    Push(c, 0x6730AE8u);  // 004205C8 push 0x6730AE8
    Push(c, c.esi);  // 004205CD push esi
    CallAt(c, R32(0x9221C0u), 0x004205D4);  // 004205CE call [0x009221C0]
    c.ecx = c.esp + 0x18u;  // 004205D4 lea ecx, [esp+0x18]
    Push(c, 0x7F5194u);  // 004205D8 push 0x7F5194
    Push(c, c.ecx);  // 004205DD push ecx
    CallAt(c, 0x0011D890, 0x004205E3);  // 004205DE call 0x0011D890
    c.eax = R32(c.eax);  // 004205E3 mov eax, [eax]
    Push(c, c.eax);  // 004205E5 push eax
    Push(c, 0x6730AE8u);  // 004205E6 push 0x6730AE8
    Push(c, c.esi);  // 004205EB push esi
    CallAt(c, R32(0x9221C0u), 0x004205F2);  // 004205EC call [0x009221C0]
    c.edx = c.esp + 0x2Cu;  // 004205F2 lea edx, [esp+0x2C]
    Push(c, 0x7F5164u);  // 004205F6 push 0x7F5164
    Push(c, c.edx);  // 004205FB push edx
    CallAt(c, 0x0011D890, 0x00420601);  // 004205FC call 0x0011D890
    c.eax = R32(c.eax);  // 00420601 mov eax, [eax]
    Push(c, c.eax);  // 00420603 push eax
    Push(c, 0x6730AE8u);  // 00420604 push 0x6730AE8
    Push(c, c.esi);  // 00420609 push esi
    CallAt(c, R32(0x9221C0u), 0x00420610);  // 0042060A call [0x009221C0]
    c.eax = c.esp + 0x40u;  // 00420610 lea eax, [esp+0x40]
    Push(c, 0x7F5148u);  // 00420614 push 0x7F5148
    Push(c, c.eax);  // 00420619 push eax
    CallAt(c, 0x0011D890, 0x0042061F);  // 0042061A call 0x0011D890
    c.eax = R32(c.eax);  // 0042061F mov eax, [eax]
    c.esp = c.esp + 0x44u;  // 00420621 add esp, 0x44
    Push(c, c.eax);  // 00420624 push eax
    Push(c, 0x6730AE8u);  // 00420625 push 0x6730AE8
    Push(c, c.esi);  // 0042062A push esi
    CallAt(c, R32(0x9221C0u), 0x00420631);  // 0042062B call [0x009221C0]
    Push(c, c.esi);  // 00420631 push esi
    CallAt(c, R32(0x922540u), 0x00420638);  // 00420632 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 00420638 add esp, 0x10
    c.esi = Pop(c);  // 0042063B pop esi
    c.ecx = Pop(c);  // 0042063C pop ecx
    return Ret(c);  // 0042063D ret
}

// BroLvl_prologue_Iface428AtEntOrigin (00420B70): (ent) the script interface's 0x922428 at the entity's origin (0x922B20) with 128, 2000 and 1.0
void BroLvl_prologue_Iface428AtEntOrigin(X86Context& c) {
    c.esp = c.esp - 0x18u;  // 00420B70 sub esp, 0x18
    c.eax = R32(c.esp + 0x1Cu);  // 00420B73 mov eax, [esp+0x1C]
    Push(c, c.eax);  // 00420B77 push eax
    c.ecx = c.esp + 0x10u;  // 00420B78 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 00420B7C push ecx
    CallAt(c, R32(0x922B20u), 0x00420B83);  // 00420B7D call [0x00922B20]
    c.edx = R32(c.eax);  // 00420B83 mov edx, [eax]
    W32(c.esp + 0x8u, c.edx);  // 00420B85 mov [esp+0x08], edx
    c.ecx = R32(c.eax + 0x4u);  // 00420B89 mov ecx, [eax+0x04]
    Push(c, 0x3F800000u);  // 00420B8C push 0x3F800000
    W32(c.esp + 0x10u, c.ecx);  // 00420B91 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 00420B95 mov edx, [eax+0x08]
    Push(c, 0x44FA0000u);  // 00420B98 push 0x44FA0000
    c.eax = c.esp + 0x10u;  // 00420B9D lea eax, [esp+0x10]
    Push(c, 0x43000000u);  // 00420BA1 push 0x43000000
    Push(c, c.eax);  // 00420BA6 push eax
    W32(c.esp + 0x20u, c.edx);  // 00420BA7 mov [esp+0x20], edx
    CallAt(c, R32(0x922428u), 0x00420BB1);  // 00420BAB call [0x00922428]
    c.esp = c.esp + 0x30u;  // 00420BB1 add esp, 0x30
    return Ret(c);  // 00420BB4 ret
}

// ScrField_h714cea67_IsSet_PROLOGUE (00422BA0): (esi result; ent) *result = 1 when ent is valid (0x922214) with a script object holding key 0x714CEA67 not -1, else 0; returns result
void ScrField_h714cea67_IsSet_PROLOGUE(X86Context& c) {
    Push(c, c.edi);  // 00422BA0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00422BA1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00422BA5 push edi
    CallAt(c, R32(0x922214u), 0x00422BAC);  // 00422BA6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00422BAC add esp, 0x04
    if (c.eax != 0) {  // 00422BB1 jz 0x00422BC0
        Push(c, c.edi);  // 00422BB3 push edi
        CallAt(c, 0x0011DB20, 0x00422BB9);  // 00422BB4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00422BB9 add esp, 0x04
        if (c.eax != 0) goto loc_00422BC7;  // 00422BBE jnz 0x00422BC7
    }
    W8(c.esi, uint8_t(0x0u));  // 00422BC0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00422BC3 mov eax, esi
    c.edi = Pop(c);  // 00422BC5 pop edi
    return Ret(c);  // 00422BC6 ret
loc_00422BC7:
    Push(c, 0x714CEA67u);  // 00422BC7 push 0x714CEA67
    c.ecx = c.eax;  // 00422BCC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00422BD3);  // 00422BCE call 0x0011DB70
    if (c.eax != 0) {  // 00422BD5 jz 0x00422BE5
        c.eax = R32(c.eax);  // 00422BD7 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 00422BDC setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00422BDF mov byte ptr [esi], al
        c.eax = c.esi;  // 00422BE1 mov eax, esi
        c.edi = Pop(c);  // 00422BE3 pop edi
        return Ret(c);  // 00422BE4 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00422BE5 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 00422BEB setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00422BEE mov byte ptr [esi], al
    c.eax = c.esi;  // 00422BF0 mov eax, esi
    c.edi = Pop(c);  // 00422BF2 pop edi
    return Ret(c);  // 00422BF3 ret
}

// ScrField_stuka_wing_IsDefined_PROLOGUE (00422C90): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0x7C43E15 naming a valid entity (0x922214), else 0; returns result
void ScrField_stuka_wing_IsDefined_PROLOGUE(X86Context& c) {
    Push(c, c.edi);  // 00422C90 push edi
    c.edi = R32(c.esp + 0x8u);  // 00422C91 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00422C95 push edi
    CallAt(c, R32(0x922214u), 0x00422C9C);  // 00422C96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00422C9C add esp, 0x04
    if (c.eax != 0) {  // 00422CA1 jz 0x00422CB0
        Push(c, c.edi);  // 00422CA3 push edi
        CallAt(c, 0x0011DB20, 0x00422CA9);  // 00422CA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00422CA9 add esp, 0x04
        if (c.eax != 0) goto loc_00422CB7;  // 00422CAE jnz 0x00422CB7
    }
    W8(c.esi, uint8_t(0x0u));  // 00422CB0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00422CB3 mov eax, esi
    c.edi = Pop(c);  // 00422CB5 pop edi
    return Ret(c);  // 00422CB6 ret
loc_00422CB7:
    Push(c, 0x7C43E15u);  // 00422CB7 push 0x7C43E15
    c.ecx = c.eax;  // 00422CBC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00422CC3);  // 00422CBE call 0x0011DB70
    if (c.eax != 0) {  // 00422CC5 jz 0x00422CCB
        c.eax = R32(c.eax);  // 00422CC7 mov eax, [eax]
        goto loc_00422CCD;  // 00422CC9 jmp 0x00422CCD
    }
    c.eax = 0u;  // 00422CCB xor eax, eax
loc_00422CCD:
    Push(c, c.eax);  // 00422CCD push eax
    CallAt(c, R32(0x922214u), 0x00422CD4);  // 00422CCE call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00422CD4 add esp, 0x04
    SetLow8(c.eax, (c.eax != 0) ? 1u : 0u);  // 00422CD9 setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00422CDC mov byte ptr [esi], al
    c.eax = c.esi;  // 00422CDE mov eax, esi
    c.edi = Pop(c);  // 00422CE0 pop edi
    return Ret(c);  // 00422CE1 ret
}

// ScrField_hfd2768ea_IsDefined_PROLOGUE (00422E90): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xFD2768EA naming a valid entity (0x922214), else 0; returns result
void ScrField_hfd2768ea_IsDefined_PROLOGUE(X86Context& c) {
    Push(c, c.edi);  // 00422E90 push edi
    c.edi = R32(c.esp + 0x8u);  // 00422E91 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00422E95 push edi
    CallAt(c, R32(0x922214u), 0x00422E9C);  // 00422E96 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00422E9C add esp, 0x04
    if (c.eax != 0) {  // 00422EA1 jz 0x00422EB0
        Push(c, c.edi);  // 00422EA3 push edi
        CallAt(c, 0x0011DB20, 0x00422EA9);  // 00422EA4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00422EA9 add esp, 0x04
        if (c.eax != 0) goto loc_00422EB7;  // 00422EAE jnz 0x00422EB7
    }
    W8(c.esi, uint8_t(0x0u));  // 00422EB0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00422EB3 mov eax, esi
    c.edi = Pop(c);  // 00422EB5 pop edi
    return Ret(c);  // 00422EB6 ret
loc_00422EB7:
    Push(c, 0xFD2768EAu);  // 00422EB7 push 0xFD2768EA
    c.ecx = c.eax;  // 00422EBC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00422EC3);  // 00422EBE call 0x0011DB70
    if (c.eax != 0) {  // 00422EC5 jz 0x00422ED5
        c.eax = R32(c.eax);  // 00422EC7 mov eax, [eax]
        SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 00422ECC setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00422ECF mov byte ptr [esi], al
        c.eax = c.esi;  // 00422ED1 mov eax, esi
        c.edi = Pop(c);  // 00422ED3 pop edi
        return Ret(c);  // 00422ED4 ret
    }
    c.eax = c.eax | 0xFFFFFFFFu;  // 00422ED5 or eax, 0xFFFFFFFF
    SetLow8(c.eax, (c.eax != 0xFFFFFFFFu) ? 1u : 0u);  // 00422EDB setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00422EDE mov byte ptr [esi], al
    c.eax = c.esi;  // 00422EE0 mov eax, esi
    c.edi = Pop(c);  // 00422EE2 pop edi
    return Ret(c);  // 00422EE3 ret
}

// ScrField_tank_firing_IsDefined_PROLOGUE (00422FD0): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xB74E4E8 naming a valid entity (0x922214), else 0; returns result
void ScrField_tank_firing_IsDefined_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, c.edi);  // 00422FD0 push edi
    c.edi = R32(c.esp + 0x8u);  // 00422FD1 mov edi, [esp+0x08]
    Push(c, c.edi);  // 00422FD5 push edi
    CallAt(c, R32(0x922214u), 0x00422FDC);  // 00422FD6 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00422FDC add esp, 0x04
    if (c.eax != 0) {  // 00422FE1 jz 0x00422FF0
        Push(c, c.edi);  // 00422FE3 push edi
        CallAt(c, 0x0011DB20, 0x00422FE9);  // 00422FE4 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00422FE9 add esp, 0x04
        if (c.eax != 0) goto loc_00422FF7;  // 00422FEE jnz 0x00422FF7
    }
    W8(c.esi, uint8_t(0x0u));  // 00422FF0 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00422FF3 mov eax, esi
    c.edi = Pop(c);  // 00422FF5 pop edi
    return Ret(c);  // 00422FF6 ret
loc_00422FF7:
    Push(c, 0xB74E4E8u);  // 00422FF7 push 0xB74E4E8
    c.ecx = c.eax;  // 00422FFC mov ecx, eax
    CallAt(c, 0x0011DB70, 0x00423003);  // 00422FFE call 0x0011DB70
    ua = c.eax;
    c.ecx = R32(0x922EC0u);  // 00423005 mov ecx, [0x00922EC0]
    if (ua != 0) {  // 0042300B jz 0x0042301A
        c.eax = R32(c.eax);  // 0042300D mov eax, [eax]
        SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 00423011 setnz al
        W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00423014 mov byte ptr [esi], al
        c.eax = c.esi;  // 00423016 mov eax, esi
        c.edi = Pop(c);  // 00423018 pop edi
        return Ret(c);  // 00423019 ret
    }
    c.eax = c.ecx;  // 0042301A mov eax, ecx
    SetLow8(c.eax, (c.eax != c.ecx) ? 1u : 0u);  // 0042301E setnz al
    W8(c.esi, uint8_t((c.eax & 0xFF)));  // 00423021 mov byte ptr [esi], al
    c.eax = c.esi;  // 00423023 mov eax, esi
    c.edi = Pop(c);  // 00423025 pop edi
    return Ret(c);  // 00423026 ret
}

// Bro_prologue__Health_Reset (004264B0): (ent) key 0x166CB1DF of the entity's script object set to the word at 0x922EC0 when missing, then the script interface's 0x922B94 (ent, its value)
void Bro_prologue__Health_Reset(X86Context& c) {
    Push(c, c.esi);  // 004264B0 push esi
    Push(c, c.edi);  // 004264B1 push edi
    c.edi = R32(c.esp + 0xCu);  // 004264B2 mov edi, [esp+0x0C]
    Push(c, c.edi);  // 004264B6 push edi
    CallAt(c, 0x0011DB20, 0x004264BC);  // 004264B7 call 0x0011DB20
    c.esi = c.eax;  // 004264BC mov esi, eax
    c.esp = c.esp + 0x4u;  // 004264BE add esp, 0x04
    if (c.esi == 0) {  // 004264C3 jnz 0x004264CA
        c.esi = 0x922E94u;  // 004264C5 mov esi, 0x922E94
    }
    Push(c, 0x166CB1DFu);  // 004264CA push 0x166CB1DF
    c.ecx = c.esi;  // 004264CF mov ecx, esi
    CallAt(c, 0x0011DB70, 0x004264D6);  // 004264D1 call 0x0011DB70
    if (c.eax == 0) {  // 004264D8 jnz 0x004264EC
        c.eax = R32(0x922EC0u);  // 004264DA mov eax, [0x00922EC0]
        Push(c, c.eax);  // 004264DF push eax
        Push(c, 0x166CB1DFu);  // 004264E0 push 0x166CB1DF
        c.ecx = c.esi;  // 004264E5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x004264EC);  // 004264E7 call 0x0011EA10
    }
    c.eax = R32(c.eax);  // 004264EC mov eax, [eax]
    Push(c, c.eax);  // 004264EE push eax
    Push(c, c.edi);  // 004264EF push edi
    CallAt(c, R32(0x922B94u), 0x004264F6);  // 004264F0 call [0x00922B94]
    c.esp = c.esp + 0x8u;  // 004264F6 add esp, 0x08
    c.edi = Pop(c);  // 004264F9 pop edi
    c.esi = Pop(c);  // 004264FA pop esi
    return Ret(c);  // 004264FB ret
}

// BroLvl_prologue_StartThread41FBE0 (0042F8B0): (ent) unless field CE29C482 is set and the entity's noteworthy string is empty: a thread of 0x41FBE0 on ent started (AeThreadFunctor1 0x7F5BA0 from the interface's new 0x922928, started by 0x92216C)
void BroLvl_prologue_StartThread41FBE0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x8u;  // 0042F8B0 sub esp, 0x08
    Push(c, c.ebx);  // 0042F8B3 push ebx
    Push(c, c.esi);  // 0042F8B4 push esi
    c.esi = R32(c.esp + 0x14u);  // 0042F8B5 mov esi, [esp+0x14]
    Push(c, c.ecx);  // 0042F8B9 push ecx
    c.eax = c.esp;  // 0042F8BA mov eax, esp
    W32(c.eax, c.esi);  // 0042F8BC mov [eax], esi
    c.eax = c.esp + 0xFu;  // 0042F8BE lea eax, [esp+0x0F]
    W32(c.esp + 0x10u, c.esp);  // 0042F8C2 mov [esp+0x10], esp
    Push(c, c.eax);  // 0042F8C6 push eax
    CallAt(c, 0x0018F8D0, 0x0042F8CC);  // 0042F8C7 call 0x0018F8D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0042F8CC mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 0042F8CE add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0042F8D3 jnz 0x0042F8F6
        c.ecx = c.esp + 0xCu;  // 0042F8D5 lea ecx, [esp+0x0C]
        Push(c, c.ecx);  // 0042F8D9 push ecx
        c.ecx = c.esp + 0x18u;  // 0042F8DA lea ecx, [esp+0x18]
        CallAt(c, 0x0011A0D0, 0x0042F8E3);  // 0042F8DE call 0x0011A0D0
        ua = R32(c.eax); ub = 0x0u;
        c.ecx = c.esp + 0xCu;  // 0042F8E6 lea ecx, [esp+0x0C]
        SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 0042F8EA setnz bl
        CallAt(c, 0x0011D640, 0x0042F8F2);  // 0042F8ED call 0x0011D640
        if ((c.ebx & 0xFF) == 0) goto loc_0042F92C;  // 0042F8F4 jz 0x0042F92C
    }
    Push(c, 0xCu);  // 0042F8F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0042F8FE);  // 0042F8F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0042F8FE add esp, 0x04
    if (c.eax != 0) {  // 0042F903 jz 0x0042F917
        W32(c.eax, 0x7F5BA0u);  // 0042F905 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x41FBE0u);  // 0042F90B mov dword ptr [eax+0x04], 0x41FBE0
        W32(c.eax + 0x8u, c.esi);  // 0042F912 mov [eax+0x08], esi
        goto loc_0042F919;  // 0042F915 jmp 0x0042F919
    }
    c.eax = 0u;  // 0042F917 xor eax, eax
loc_0042F919:
    Push(c, 0x0u);  // 0042F919 push 0x00
    Push(c, c.eax);  // 0042F91B push eax
    Push(c, c.esi);  // 0042F91C push esi
    Push(c, 0x0u);  // 0042F91D push 0x00
    Push(c, 0x0u);  // 0042F91F push 0x00
    Push(c, 0x0u);  // 0042F921 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0042F929);  // 0042F923 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0042F929 add esp, 0x18
loc_0042F92C:
    c.esi = Pop(c);  // 0042F92C pop esi
    c.ebx = Pop(c);  // 0042F92D pop ebx
    c.esp = c.esp + 0x8u;  // 0042F92E add esp, 0x08
    return Ret(c);  // 0042F931 ret
}

// ScrField_tank_targets_IsDefined_PROLOGUE (00432D30): (esi result; ent) *result = 1 when ent is valid (0x922214) and its script object holds key 0xFE9BB316 naming a valid entity (0x922214), else 0; returns result
void ScrField_tank_targets_IsDefined_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    c.esp = c.esp - 0xCu;  // 00432D30 sub esp, 0x0C
    Push(c, c.edi);  // 00432D33 push edi
    c.edi = R32(c.esp + 0x14u);  // 00432D34 mov edi, [esp+0x14]
    Push(c, c.edi);  // 00432D38 push edi
    CallAt(c, R32(0x922214u), 0x00432D3F);  // 00432D39 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 00432D3F add esp, 0x04
    if (c.eax != 0) {  // 00432D44 jz 0x00432D53
        Push(c, c.edi);  // 00432D46 push edi
        CallAt(c, 0x0011DB20, 0x00432D4C);  // 00432D47 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00432D4C add esp, 0x04
        if (c.eax != 0) goto loc_00432D5D;  // 00432D51 jnz 0x00432D5D
    }
    W8(c.esi, uint8_t(0x0u));  // 00432D53 mov byte ptr [esi], 0x00
    c.eax = c.esi;  // 00432D56 mov eax, esi
    c.edi = Pop(c);  // 00432D58 pop edi
    c.esp = c.esp + 0xCu;  // 00432D59 add esp, 0x0C
    return Ret(c);  // 00432D5C ret
loc_00432D5D:
    Push(c, 0xFE9BB316u);  // 00432D5D push 0xFE9BB316
    c.ecx = c.esp + 0x8u;  // 00432D62 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 00432D66 push ecx
    c.ecx = c.eax;  // 00432D67 mov ecx, eax
    CallAt(c, 0x0045CD00, 0x00432D6E);  // 00432D69 call 0x0045CD00
    c.edi = R32(c.eax + 0x4u);  // 00432D6E mov edi, [eax+0x04]
    SetLow8(c.eax, (c.edi != 0) ? 1u : 0u);  // 00432D73 setnz al
    ua = (c.eax & 0xFF);
    c.eax = R32(c.esp + 0x4u);  // 00432D78 mov eax, [esp+0x04]
    SetLow8(c.edx, (ua != 0) ? 1u : 0u);  // 00432D7C setnz dl
    ua = c.eax;
    W8(c.esi, uint8_t((c.edx & 0xFF)));  // 00432D81 mov byte ptr [esi], dl
    if (ua != 0) {  // 00432D83 jz 0x00432D8E
        Push(c, c.eax);  // 00432D85 push eax
        CallAt(c, 0x002F5E10, 0x00432D8B);  // 00432D86 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00432D8B add esp, 0x04
    }
    c.eax = c.esi;  // 00432D8E mov eax, esi
    c.edi = Pop(c);  // 00432D90 pop edi
    c.esp = c.esp + 0xCu;  // 00432D91 add esp, 0x0C
    return Ret(c);  // 00432D94 ret
}

// BroLvl_prologue_RemoveEntArrayFE9BB316 (0043D350): (ent, value, del) value taken out of the array under key 0xFE9BB316 of the entity's script object (ScriptKeyTable_GetArray, PtrArray_RemoveValue); value deleted (0x922540) when del is set
void BroLvl_prologue_RemoveEntArrayFE9BB316(X86Context& c) {
    Push(c, c.esi);  // 0043D350 push esi
    c.esi = R32(c.esp + 0xCu);  // 0043D351 mov esi, [esp+0x0C]
    Push(c, c.ecx);  // 0043D355 push ecx
    c.eax = c.esp;  // 0043D356 mov eax, esp
    W32(c.eax, c.esi);  // 0043D358 mov [eax], esi
    c.eax = R32(c.esp + 0xCu);  // 0043D35A mov eax, [esp+0x0C]
    Push(c, c.eax);  // 0043D35E push eax
    CallAt(c, 0x0011DB20, 0x0043D364);  // 0043D35F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 0043D364 add esp, 0x04
    if (c.eax == 0) {  // 0043D369 jnz 0x0043D370
        c.eax = 0x922E94u;  // 0043D36B mov eax, 0x922E94
    }
    Push(c, 0xFE9BB316u);  // 0043D370 push 0xFE9BB316
    c.ecx = c.eax;  // 0043D375 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0043D37C);  // 0043D377 call 0x0045CD50
    Push(c, c.eax);  // 0043D37C push eax
    CallAt(c, 0x0019BA60, 0x0043D382);  // 0043D37D call 0x0019BA60
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x18u)));  // 0043D382 mov al, byte ptr [esp+0x18]
    c.esp = c.esp + 0x8u;  // 0043D386 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 0043D38B jz 0x0043D397
        Push(c, c.esi);  // 0043D38D push esi
        CallAt(c, R32(0x922540u), 0x0043D394);  // 0043D38E call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0043D394 add esp, 0x04
    }
    c.esi = Pop(c);  // 0043D397 pop esi
    return Ret(c);  // 0043D398 ret
}

// BroLvl_prologue_StringAppendVec (00458CE0): (s, vec*) s set to its own text (ScriptString_AssignCString) and the vector printed "%f,%f,%f" (0x922158, doubles) appended (ScriptString_AppendCString)
void BroLvl_prologue_StringAppendVec(X86Context& c) {
    c.eax = R32(c.esp + 0x8u);  // 00458CE0 mov eax, [esp+0x08]
    c.ecx = R32(c.eax);  // 00458CE4 mov ecx, [eax]
    c.esp = c.esp - 0x100u;  // 00458CE6 sub esp, 0x100
    Push(c, c.esi);  // 00458CEC push esi
    c.esi = R32(c.esp + 0x108u);  // 00458CED mov esi, [esp+0x108]
    Push(c, c.ecx);  // 00458CF4 push ecx
    c.ecx = c.esi;  // 00458CF5 mov ecx, esi
    CallAt(c, 0x0011DD20, 0x00458CFC);  // 00458CF7 call 0x0011DD20
    c.eax = R32(c.esp + 0x110u);  // 00458CFC mov eax, [esp+0x110]
    x87_push(c, double(F(c.eax + 0x8u)));  // 00458D03 fld [eax+0x08]
    c.esp = c.esp - 0x18u;  // 00458D06 sub esp, 0x18
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00458D09 fstp [esp+0x10]
    c.edx = c.esp + 0x1Cu;  // 00458D0D lea edx, [esp+0x1C]
    x87_push(c, double(F(c.eax + 0x4u)));  // 00458D11 fld [eax+0x04]
    { uint32_t ea = (uint32_t)(c.esp + 0x8u); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00458D14 fstp [esp+0x08]
    x87_push(c, double(F(c.eax)));  // 00458D18 fld [eax]
    { uint32_t ea = (uint32_t)(c.esp); kernel::G<double>(ea) = ST(c, 0); x87_pop(c); }  // 00458D1A fstp [esp]
    Push(c, 0x7F48DCu);  // 00458D1D push 0x7F48DC
    Push(c, c.edx);  // 00458D22 push edx
    CallAt(c, R32(0x922158u), 0x00458D29);  // 00458D23 call [0x00922158]
    c.esp = c.esp + 0x20u;  // 00458D29 add esp, 0x20
    c.eax = c.esp + 0x4u;  // 00458D2C lea eax, [esp+0x04]
    Push(c, c.eax);  // 00458D30 push eax
    c.ecx = c.esi;  // 00458D31 mov ecx, esi
    CallAt(c, 0x0011EBC0, 0x00458D38);  // 00458D33 call 0x0011EBC0
    c.esi = Pop(c);  // 00458D38 pop esi
    c.esp = c.esp + 0x100u;  // 00458D39 add esp, 0x100
    return Ret(c);  // 00458D3F ret
}

// AeThreadFunctor2_ent_vec_Invoke (00459020): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor2_ent_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 00459020 push esi
    c.eax = c.ecx + 0xCu;  // 00459021 lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 00459024 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 00459026 sub esp, 0x0C
    c.edx = c.esp;  // 00459029 mov edx, esp
    W32(c.edx, c.esi);  // 0045902B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0045902D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00459030 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 00459033 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 00459036 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 00459039 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045903C push ecx
    c.eax = c.esp;  // 0045903D mov eax, esp
    W32(c.eax, c.edx);  // 0045903F mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459044);  // 00459041 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 00459044 add esp, 0x10
    c.esi = Pop(c);  // 00459047 pop esi
    return Ret(c);  // 00459048 ret
}

// AeThreadFunctor5_ent_i_f_i_i_Invoke (00459050): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor5_ent_i_f_i_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 00459050 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 00459053 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 00459056 push eax
    c.eax = R32(c.ecx + 0x10u);  // 00459057 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0045905A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0045905B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0045905E push eax
    Push(c, c.edx);  // 0045905F push edx
    c.edx = R32(c.ecx + 0x8u);  // 00459060 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459063 push ecx
    c.eax = c.esp;  // 00459064 mov eax, esp
    W32(c.eax, c.edx);  // 00459066 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045906B);  // 00459068 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0045906B add esp, 0x14
    return Ret(c);  // 0045906E ret
}

// AeThreadFunctor3_ent_ent_ent_Invoke (00459070): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_ent_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 00459070 mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 00459073 push ecx
    c.eax = c.esp;  // 00459074 mov eax, esp
    W32(c.eax, c.edx);  // 00459076 mov [eax], edx
    c.edx = R32(c.ecx + 0xCu);  // 00459078 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0045907B push ecx
    c.eax = c.esp;  // 0045907C mov eax, esp
    W32(c.eax, c.edx);  // 0045907E mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459080 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459083 push ecx
    c.eax = c.esp;  // 00459084 mov eax, esp
    W32(c.eax, c.edx);  // 00459086 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045908B);  // 00459088 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 0045908B add esp, 0x0C
    return Ret(c);  // 0045908E ret
}

// AeThreadFunctor2_ent_i_Invoke (00459090): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor2_ent_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0xCu);  // 00459090 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 00459093 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00459096 push eax
    Push(c, c.ecx);  // 00459097 push ecx
    c.eax = c.esp;  // 00459098 mov eax, esp
    W32(c.eax, c.edx);  // 0045909A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045909F);  // 0045909C call [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 0045909F add esp, 0x08
    return Ret(c);  // 004590A2 ret
}

// AeThreadFunctor2_ent_ent_Invoke (004590B0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor2_ent_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 004590B0 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 004590B3 push ecx
    c.eax = c.esp;  // 004590B4 mov eax, esp
    W32(c.eax, c.edx);  // 004590B6 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 004590B8 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004590BB push ecx
    c.eax = c.esp;  // 004590BC mov eax, esp
    W32(c.eax, c.edx);  // 004590BE mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004590C3);  // 004590C0 call [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 004590C3 add esp, 0x08
    return Ret(c);  // 004590C6 ret
}

// AeThreadFunctor6_ent_str_str_f_f_b_PROLOGUE_Invoke (00459160): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor6_ent_str_str_f_f_b_PROLOGUE_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459160 push 0xFFFFFFFF
    Push(c, 0x33DFF8u);  // 00459162 push 0x33DFF8
    c.eax = R32(c.fs_base);  // 00459167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045916D push eax
    W32(c.fs_base, c.esp);  // 0045916E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00459175 sub esp, 0x08
    Push(c, c.esi);  // 00459178 push esi
    c.esi = c.ecx;  // 00459179 mov esi, ecx
    c.ecx = R32(c.esi + 0x18u);  // 0045917B mov ecx, [esi+0x18]
    c.edx = R32(c.esi + 0x14u);  // 0045917E mov edx, [esi+0x14]
    c.eax = 0u;  // 00459181 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x1Cu)));  // 00459183 mov al, byte ptr [esi+0x1C]
    Push(c, c.eax);  // 00459186 push eax
    Push(c, c.ecx);  // 00459187 push ecx
    Push(c, c.edx);  // 00459188 push edx
    Push(c, c.ecx);  // 00459189 push ecx
    c.eax = c.esi + 0x10u;  // 0045918A lea eax, [esi+0x10]
    c.ecx = c.esp;  // 0045918D mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 0045918F mov [esp+0x14], esp
    Push(c, c.eax);  // 00459193 push eax
    CallAt(c, 0x0011D5E0, 0x00459199);  // 00459194 call 0x0011D5E0
    Push(c, c.ecx);  // 00459199 push ecx
    c.edx = c.esi + 0xCu;  // 0045919A lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0045919D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045919F mov [esp+0x1C], esp
    Push(c, c.edx);  // 004591A3 push edx
    W32(c.esp + 0x2Cu, 0x0u);  // 004591A4 mov dword ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D5E0, 0x004591B1);  // 004591AC call 0x0011D5E0
    Push(c, c.ecx);  // 004591B1 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004591B2 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004591B5 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004591B7 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004591BB mov [eax], ecx
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 004591BD mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x004591C8);  // 004591C5 call [esi+0x04]
    c.ecx = R32(c.esp + 0x24u);  // 004591C8 mov ecx, [esp+0x24]
    c.esp = c.esp + 0x18u;  // 004591CC add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004591CF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004591D6 pop esi
    c.esp = c.esp + 0x14u;  // 004591D7 add esp, 0x14
    return Ret(c);  // 004591DA ret
}

// AeThreadFunctor2_ent_str_Invoke (00459240): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor2_ent_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459240 push ecx
    Push(c, c.esi);  // 00459241 push esi
    c.esi = c.ecx;  // 00459242 mov esi, ecx
    Push(c, c.ecx);  // 00459244 push ecx
    c.eax = c.esi + 0xCu;  // 00459245 lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 00459248 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 0045924A mov [esp+0x08], esp
    Push(c, c.eax);  // 0045924E push eax
    CallAt(c, 0x0011D5E0, 0x00459254);  // 0045924F call 0x0011D5E0
    Push(c, c.ecx);  // 00459254 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00459255 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00459258 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 0045925A mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 0045925E mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00459263);  // 00459260 call [esi+0x04]
    c.esp = c.esp + 0x8u;  // 00459263 add esp, 0x08
    c.esi = Pop(c);  // 00459266 pop esi
    c.ecx = Pop(c);  // 00459267 pop ecx
    return Ret(c);  // 00459268 ret
}

// AeThreadFunctor4_ent_ent_f_f_Invoke (00459270): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_ent_f_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 00459270 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 00459273 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 00459276 push eax
    Push(c, c.edx);  // 00459277 push edx
    c.edx = R32(c.ecx + 0xCu);  // 00459278 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0045927B push ecx
    c.eax = c.esp;  // 0045927C mov eax, esp
    W32(c.eax, c.edx);  // 0045927E mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459280 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459283 push ecx
    c.eax = c.esp;  // 00459284 mov eax, esp
    W32(c.eax, c.edx);  // 00459286 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045928B);  // 00459288 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 0045928B add esp, 0x10
    return Ret(c);  // 0045928E ret
}

// AeThreadFunctor3_ent_i_f_Invoke (00459290): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_i_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 00459290 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 00459293 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 00459296 push eax
    Push(c, c.edx);  // 00459297 push edx
    c.edx = R32(c.ecx + 0x8u);  // 00459298 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045929B push ecx
    c.eax = c.esp;  // 0045929C mov eax, esp
    W32(c.eax, c.edx);  // 0045929E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004592A3);  // 004592A0 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 004592A3 add esp, 0x0C
    return Ret(c);  // 004592A6 ret
}

// AeThreadFunctor3_ent_b_b_Invoke (004592B0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_b_b_Invoke(X86Context& c) {
    c.eax = 0u;  // 004592B0 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xDu)));  // 004592B2 mov al, byte ptr [ecx+0x0D]
    c.edx = 0u;  // 004592B5 xor edx, edx
    SetLow8(c.edx, uint32_t(R8(c.ecx + 0xCu)));  // 004592B7 mov dl, byte ptr [ecx+0x0C]
    Push(c, c.eax);  // 004592BA push eax
    Push(c, c.edx);  // 004592BB push edx
    c.edx = R32(c.ecx + 0x8u);  // 004592BC mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004592BF push ecx
    c.eax = c.esp;  // 004592C0 mov eax, esp
    W32(c.eax, c.edx);  // 004592C2 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004592C7);  // 004592C4 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 004592C7 add esp, 0x0C
    return Ret(c);  // 004592CA ret
}

// AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_Invoke (00459360): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459360 push ecx
    Push(c, c.esi);  // 00459361 push esi
    c.esi = c.ecx;  // 00459362 mov esi, ecx
    c.eax = 0u;  // 00459364 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x20u)));  // 00459366 mov al, byte ptr [esi+0x20]
    Push(c, c.eax);  // 00459369 push eax
    Push(c, c.ecx);  // 0045936A push ecx
    c.ecx = R32(c.esi + 0x1Cu);  // 0045936B mov ecx, [esi+0x1C]
    c.eax = c.esp;  // 0045936E mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00459370 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00459374 push ecx
    W32(c.eax, c.ecx);  // 00459375 mov [eax], ecx
    c.edx = R32(c.esi + 0x18u);  // 00459377 mov edx, [esi+0x18]
    c.eax = c.esp;  // 0045937A mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 0045937C mov [esp+0x10], esp
    Push(c, c.ecx);  // 00459380 push ecx
    W32(c.eax, c.edx);  // 00459381 mov [eax], edx
    c.eax = c.esi + 0x14u;  // 00459383 lea eax, [esi+0x14]
    c.ecx = c.esp;  // 00459386 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 00459388 mov [esp+0x14], esp
    Push(c, c.eax);  // 0045938C push eax
    CallAt(c, 0x0011D5E0, 0x00459392);  // 0045938D call 0x0011D5E0
    c.ecx = R32(c.esi + 0x10u);  // 00459392 mov ecx, [esi+0x10]
    c.edx = R32(c.esi + 0xCu);  // 00459395 mov edx, [esi+0x0C]
    Push(c, c.ecx);  // 00459398 push ecx
    Push(c, c.ecx);  // 00459399 push ecx
    c.eax = c.esp;  // 0045939A mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045939C mov [esp+0x1C], esp
    Push(c, c.ecx);  // 004593A0 push ecx
    W32(c.eax, c.edx);  // 004593A1 mov [eax], edx
    c.ecx = R32(c.esi + 0x8u);  // 004593A3 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004593A6 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004593A8 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 004593AC mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004593B1);  // 004593AE call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 004593B1 add esp, 0x1C
    c.esi = Pop(c);  // 004593B4 pop esi
    c.ecx = Pop(c);  // 004593B5 pop ecx
    return Ret(c);  // 004593B6 ret
}

// AeThreadFunctor4_ent_ent_hash_ent_Invoke (004593C0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_ent_hash_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x14u);  // 004593C0 mov edx, [ecx+0x14]
    Push(c, c.ecx);  // 004593C3 push ecx
    c.eax = c.esp;  // 004593C4 mov eax, esp
    W32(c.eax, c.edx);  // 004593C6 mov [eax], edx
    c.eax = R32(c.ecx + 0x10u);  // 004593C8 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 004593CB mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 004593CE push eax
    Push(c, c.ecx);  // 004593CF push ecx
    c.eax = c.esp;  // 004593D0 mov eax, esp
    W32(c.eax, c.edx);  // 004593D2 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 004593D4 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004593D7 push ecx
    c.eax = c.esp;  // 004593D8 mov eax, esp
    W32(c.eax, c.edx);  // 004593DA mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004593DF);  // 004593DC call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 004593DF add esp, 0x10
    return Ret(c);  // 004593E2 ret
}

// AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke (004593F0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x24u);  // 004593F0 mov eax, [ecx+0x24]
    c.edx = R32(c.ecx + 0x20u);  // 004593F3 mov edx, [ecx+0x20]
    Push(c, c.eax);  // 004593F6 push eax
    c.eax = R32(c.ecx + 0x1Cu);  // 004593F7 mov eax, [ecx+0x1C]
    Push(c, c.edx);  // 004593FA push edx
    c.edx = R32(c.ecx + 0x18u);  // 004593FB mov edx, [ecx+0x18]
    Push(c, c.eax);  // 004593FE push eax
    c.eax = R32(c.ecx + 0x14u);  // 004593FF mov eax, [ecx+0x14]
    Push(c, c.edx);  // 00459402 push edx
    c.edx = R32(c.ecx + 0x10u);  // 00459403 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 00459406 push eax
    Push(c, c.edx);  // 00459407 push edx
    c.edx = R32(c.ecx + 0xCu);  // 00459408 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0045940B push ecx
    c.eax = c.esp;  // 0045940C mov eax, esp
    W32(c.eax, c.edx);  // 0045940E mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459410 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459413 push ecx
    c.eax = c.esp;  // 00459414 mov eax, esp
    W32(c.eax, c.edx);  // 00459416 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045941B);  // 00459418 call [ecx+0x04]
    c.esp = c.esp + 0x20u;  // 0045941B add esp, 0x20
    return Ret(c);  // 0045941E ret
}

// AeThreadFunctor4_ent_i_i_b_Invoke (00459420): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_i_i_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 00459420 mov edx, [ecx+0x10]
    c.eax = 0u;  // 00459423 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x14u)));  // 00459425 mov al, byte ptr [ecx+0x14]
    Push(c, c.eax);  // 00459428 push eax
    c.eax = R32(c.ecx + 0xCu);  // 00459429 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0045942C push edx
    c.edx = R32(c.ecx + 0x8u);  // 0045942D mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00459430 push eax
    Push(c, c.ecx);  // 00459431 push ecx
    c.eax = c.esp;  // 00459432 mov eax, esp
    W32(c.eax, c.edx);  // 00459434 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459439);  // 00459436 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 00459439 add esp, 0x10
    return Ret(c);  // 0045943C ret
}

// AeThreadFunctor3_ent_str_f_Invoke (004594B0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_str_f_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 004594B0 push ecx
    Push(c, c.esi);  // 004594B1 push esi
    c.esi = c.ecx;  // 004594B2 mov esi, ecx
    c.eax = R32(c.esi + 0x10u);  // 004594B4 mov eax, [esi+0x10]
    Push(c, c.eax);  // 004594B7 push eax
    Push(c, c.ecx);  // 004594B8 push ecx
    c.edx = c.esi + 0xCu;  // 004594B9 lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 004594BC mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 004594BE mov [esp+0x0C], esp
    Push(c, c.edx);  // 004594C2 push edx
    CallAt(c, 0x0011D5E0, 0x004594C8);  // 004594C3 call 0x0011D5E0
    Push(c, c.ecx);  // 004594C8 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 004594C9 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 004594CC mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 004594CE mov [esp+0x10], esp
    W32(c.eax, c.ecx);  // 004594D2 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x004594D7);  // 004594D4 call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 004594D7 add esp, 0x0C
    c.esi = Pop(c);  // 004594DA pop esi
    c.ecx = Pop(c);  // 004594DB pop ecx
    return Ret(c);  // 004594DC ret
}

// AeThreadFunctor2_ent_b_Invoke (004594E0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor2_ent_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x8u);  // 004594E0 mov edx, [ecx+0x08]
    c.eax = 0u;  // 004594E3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0xCu)));  // 004594E5 mov al, byte ptr [ecx+0x0C]
    Push(c, c.eax);  // 004594E8 push eax
    Push(c, c.ecx);  // 004594E9 push ecx
    c.eax = c.esp;  // 004594EA mov eax, esp
    W32(c.eax, c.edx);  // 004594EC mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004594F1);  // 004594EE call [ecx+0x04]
    c.esp = c.esp + 0x8u;  // 004594F1 add esp, 0x08
    return Ret(c);  // 004594F4 ret
}

// AeThreadFunctor4_ent_vec_f_hash_Invoke (00459500): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_vec_f_hash_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 00459500 mov eax, [ecx+0x1C]
    c.edx = R32(c.ecx + 0x18u);  // 00459503 mov edx, [ecx+0x18]
    Push(c, c.esi);  // 00459506 push esi
    Push(c, c.eax);  // 00459507 push eax
    Push(c, c.edx);  // 00459508 push edx
    c.eax = c.ecx + 0xCu;  // 00459509 lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 0045950C mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 0045950E sub esp, 0x0C
    c.edx = c.esp;  // 00459511 mov edx, esp
    W32(c.edx, c.esi);  // 00459513 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00459515 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00459518 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0045951B mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0045951E mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 00459521 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459524 push ecx
    c.eax = c.esp;  // 00459525 mov eax, esp
    W32(c.eax, c.edx);  // 00459527 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045952C);  // 00459529 call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 0045952C add esp, 0x18
    c.esi = Pop(c);  // 0045952F pop esi
    return Ret(c);  // 00459530 ret
}

// AeThreadFunctor4_ent_vec_vec_vec_Invoke (004595B0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_vec_vec_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 004595B0 push esi
    c.esp = c.esp - 0xCu;  // 004595B1 sub esp, 0x0C
    c.eax = c.ecx + 0x24u;  // 004595B4 lea eax, [ecx+0x24]
    c.esi = R32(c.eax);  // 004595B7 mov esi, [eax]
    c.edx = c.esp;  // 004595B9 mov edx, esp
    W32(c.edx, c.esi);  // 004595BB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 004595BD mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004595C0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 004595C3 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 004595C6 mov [edx+0x08], eax
    c.edx = c.ecx + 0x18u;  // 004595C9 lea edx, [ecx+0x18]
    c.esi = R32(c.edx);  // 004595CC mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 004595CE sub esp, 0x0C
    c.eax = c.esp;  // 004595D1 mov eax, esp
    W32(c.eax, c.esi);  // 004595D3 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 004595D5 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 004595D8 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 004595DB mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 004595DE mov [eax+0x08], edx
    c.eax = c.ecx + 0xCu;  // 004595E1 lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 004595E4 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 004595E6 sub esp, 0x0C
    c.edx = c.esp;  // 004595E9 mov edx, esp
    W32(c.edx, c.esi);  // 004595EB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 004595ED mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 004595F0 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 004595F3 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 004595F6 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 004595F9 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004595FC push ecx
    c.eax = c.esp;  // 004595FD mov eax, esp
    W32(c.eax, c.edx);  // 004595FF mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459604);  // 00459601 call [ecx+0x04]
    c.esp = c.esp + 0x28u;  // 00459604 add esp, 0x28
    c.esi = Pop(c);  // 00459607 pop esi
    return Ret(c);  // 00459608 ret
}

// AeThreadFunctor8_ent_f_f_f_f_f_f_hash_Invoke (00459610): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor8_ent_f_f_f_f_f_f_hash_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x24u);  // 00459610 mov eax, [ecx+0x24]
    c.edx = R32(c.ecx + 0x20u);  // 00459613 mov edx, [ecx+0x20]
    Push(c, c.eax);  // 00459616 push eax
    c.eax = R32(c.ecx + 0x1Cu);  // 00459617 mov eax, [ecx+0x1C]
    Push(c, c.edx);  // 0045961A push edx
    c.edx = R32(c.ecx + 0x18u);  // 0045961B mov edx, [ecx+0x18]
    Push(c, c.eax);  // 0045961E push eax
    c.eax = R32(c.ecx + 0x14u);  // 0045961F mov eax, [ecx+0x14]
    Push(c, c.edx);  // 00459622 push edx
    c.edx = R32(c.ecx + 0x10u);  // 00459623 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 00459626 push eax
    c.eax = R32(c.ecx + 0xCu);  // 00459627 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 0045962A push edx
    c.edx = R32(c.ecx + 0x8u);  // 0045962B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 0045962E push eax
    Push(c, c.ecx);  // 0045962F push ecx
    c.eax = c.esp;  // 00459630 mov eax, esp
    W32(c.eax, c.edx);  // 00459632 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459637);  // 00459634 call [ecx+0x04]
    c.esp = c.esp + 0x20u;  // 00459637 add esp, 0x20
    return Ret(c);  // 0045963A ret
}

// AeThreadFunctor4_ent_pathnode_vec_hash_Invoke (00459640): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_pathnode_vec_hash_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 00459640 mov eax, [ecx+0x1C]
    Push(c, c.esi);  // 00459643 push esi
    Push(c, c.eax);  // 00459644 push eax
    c.edx = c.ecx + 0x10u;  // 00459645 lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 00459648 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 0045964A sub esp, 0x0C
    c.eax = c.esp;  // 0045964D mov eax, esp
    W32(c.eax, c.esi);  // 0045964F mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00459651 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00459654 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 00459657 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0045965A mov [eax+0x08], edx
    c.eax = R32(c.ecx + 0xCu);  // 0045965D mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 00459660 mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00459663 push eax
    Push(c, c.ecx);  // 00459664 push ecx
    c.eax = c.esp;  // 00459665 mov eax, esp
    W32(c.eax, c.edx);  // 00459667 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045966C);  // 00459669 call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 0045966C add esp, 0x18
    c.esi = Pop(c);  // 0045966F pop esi
    return Ret(c);  // 00459670 ret
}

// AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Invoke (00459720): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459720 push 0xFFFFFFFF
    Push(c, 0x33DE28u);  // 00459722 push 0x33DE28
    c.eax = R32(c.fs_base);  // 00459727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045972D push eax
    W32(c.fs_base, c.esp);  // 0045972E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 00459735 sub esp, 0x10
    Push(c, c.esi);  // 00459738 push esi
    c.esi = c.ecx;  // 00459739 mov esi, ecx
    Push(c, c.ecx);  // 0045973B push ecx
    c.eax = c.esi + 0x1Cu;  // 0045973C lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 0045973F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00459741 mov [esp+0x08], esp
    Push(c, c.eax);  // 00459745 push eax
    CallAt(c, 0x0011D5E0, 0x0045974B);  // 00459746 call 0x0011D5E0
    Push(c, c.ecx);  // 0045974B push ecx
    c.edx = c.esi + 0x18u;  // 0045974C lea edx, [esi+0x18]
    c.ecx = c.esp;  // 0045974F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00459751 mov [esp+0x10], esp
    Push(c, c.edx);  // 00459755 push edx
    W32(c.esp + 0x28u, 0x0u);  // 00459756 mov dword ptr [esp+0x28], 0x00
    CallAt(c, 0x0011D5E0, 0x00459763);  // 0045975E call 0x0011D5E0
    c.eax = R32(c.esi + 0x14u);  // 00459763 mov eax, [esi+0x14]
    Push(c, c.eax);  // 00459766 push eax
    Push(c, c.ecx);  // 00459767 push ecx
    c.edx = c.esi + 0x10u;  // 00459768 lea edx, [esi+0x10]
    c.ecx = c.esp;  // 0045976B mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045976D mov [esp+0x1C], esp
    Push(c, c.edx);  // 00459771 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 00459772 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011D5E0, 0x0045977C);  // 00459777 call 0x0011D5E0
    Push(c, c.ecx);  // 0045977C push ecx
    c.eax = c.esi + 0xCu;  // 0045977D lea eax, [esi+0x0C]
    c.ecx = c.esp;  // 00459780 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00459782 mov [esp+0x24], esp
    Push(c, c.eax);  // 00459786 push eax
    W8(c.esp + 0x34u, uint8_t(0x2u));  // 00459787 mov byte ptr [esp+0x34], 0x02
    CallAt(c, 0x0011D5E0, 0x00459791);  // 0045978C call 0x0011D5E0
    Push(c, c.ecx);  // 00459791 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00459792 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00459795 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00459797 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 0045979B mov [eax], ecx
    W32(c.esp + 0x34u, 0xFFFFFFFFu);  // 0045979D mov dword ptr [esp+0x34], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x004597A8);  // 004597A5 call [esi+0x04]
    c.ecx = R32(c.esp + 0x2Cu);  // 004597A8 mov ecx, [esp+0x2C]
    c.esp = c.esp + 0x18u;  // 004597AC add esp, 0x18
    W32(c.fs_base, c.ecx);  // 004597AF mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 004597B6 pop esi
    c.esp = c.esp + 0x1Cu;  // 004597B7 add esp, 0x1C
    return Ret(c);  // 004597BA ret
}

// AeThreadFunctor3_ent_str_str_PROLOGUE_Invoke (00459830): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_str_str_PROLOGUE_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00459830 push 0xFFFFFFFF
    Push(c, 0x33DFF8u);  // 00459832 push 0x33DFF8
    c.eax = R32(c.fs_base);  // 00459837 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045983D push eax
    W32(c.fs_base, c.esp);  // 0045983E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00459845 sub esp, 0x08
    Push(c, c.esi);  // 00459848 push esi
    c.esi = c.ecx;  // 00459849 mov esi, ecx
    Push(c, c.ecx);  // 0045984B push ecx
    c.eax = c.esi + 0x10u;  // 0045984C lea eax, [esi+0x10]
    c.ecx = c.esp;  // 0045984F mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00459851 mov [esp+0x08], esp
    Push(c, c.eax);  // 00459855 push eax
    CallAt(c, 0x0011D5E0, 0x0045985B);  // 00459856 call 0x0011D5E0
    Push(c, c.ecx);  // 0045985B push ecx
    c.edx = c.esi + 0xCu;  // 0045985C lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 0045985F mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00459861 mov [esp+0x10], esp
    Push(c, c.edx);  // 00459865 push edx
    W32(c.esp + 0x20u, 0x0u);  // 00459866 mov dword ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D5E0, 0x00459873);  // 0045986E call 0x0011D5E0
    Push(c, c.ecx);  // 00459873 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00459874 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00459877 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00459879 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 0045987D mov [eax], ecx
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 0045987F mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0045988A);  // 00459887 call [esi+0x04]
    c.ecx = R32(c.esp + 0x18u);  // 0045988A mov ecx, [esp+0x18]
    c.esp = c.esp + 0xCu;  // 0045988E add esp, 0x0C
    W32(c.fs_base, c.ecx);  // 00459891 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00459898 pop esi
    c.esp = c.esp + 0x14u;  // 00459899 add esp, 0x14
    return Ret(c);  // 0045989C ret
}

// AeThreadFunctor5_ent_vec_f_f_b_Invoke (004598A0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor5_ent_vec_f_f_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x1Cu);  // 004598A0 mov edx, [ecx+0x1C]
    c.eax = 0u;  // 004598A3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x20u)));  // 004598A5 mov al, byte ptr [ecx+0x20]
    Push(c, c.esi);  // 004598A8 push esi
    Push(c, c.eax);  // 004598A9 push eax
    c.eax = R32(c.ecx + 0x18u);  // 004598AA mov eax, [ecx+0x18]
    Push(c, c.edx);  // 004598AD push edx
    Push(c, c.eax);  // 004598AE push eax
    c.edx = c.ecx + 0xCu;  // 004598AF lea edx, [ecx+0x0C]
    c.esi = R32(c.edx);  // 004598B2 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 004598B4 sub esp, 0x0C
    c.eax = c.esp;  // 004598B7 mov eax, esp
    W32(c.eax, c.esi);  // 004598B9 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 004598BB mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 004598BE mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 004598C1 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 004598C4 mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 004598C7 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 004598CA push ecx
    c.eax = c.esp;  // 004598CB mov eax, esp
    W32(c.eax, c.edx);  // 004598CD mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x004598D2);  // 004598CF call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 004598D2 add esp, 0x1C
    c.esi = Pop(c);  // 004598D5 pop esi
    return Ret(c);  // 004598D6 ret
}

// AeThreadFunctor5_ent_vec_f_str_f_Invoke (00459970): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor5_ent_vec_f_str_f_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459970 push ecx
    Push(c, c.esi);  // 00459971 push esi
    c.esi = c.ecx;  // 00459972 mov esi, ecx
    c.eax = R32(c.esi + 0x20u);  // 00459974 mov eax, [esi+0x20]
    Push(c, c.eax);  // 00459977 push eax
    Push(c, c.ecx);  // 00459978 push ecx
    c.edx = c.esi + 0x1Cu;  // 00459979 lea edx, [esi+0x1C]
    c.ecx = c.esp;  // 0045997C mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0045997E mov [esp+0x0C], esp
    Push(c, c.edx);  // 00459982 push edx
    CallAt(c, 0x0011D5E0, 0x00459988);  // 00459983 call 0x0011D5E0
    c.eax = R32(c.esi + 0x18u);  // 00459988 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0045998B push eax
    c.ecx = c.esi + 0xCu;  // 0045998C lea ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 0045998F mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00459991 sub esp, 0x0C
    c.edx = c.esp;  // 00459994 mov edx, esp
    W32(c.edx, c.eax);  // 00459996 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00459998 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0045999B mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0045999E mov [edx+0x04], eax
    Push(c, c.ecx);  // 004599A1 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 004599A2 mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x8u);  // 004599A5 mov edx, [esi+0x08]
    c.eax = c.esp;  // 004599A8 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 004599AA mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 004599AE mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x004599B3);  // 004599B0 call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 004599B3 add esp, 0x1C
    c.esi = Pop(c);  // 004599B6 pop esi
    c.ecx = Pop(c);  // 004599B7 pop ecx
    return Ret(c);  // 004599B8 ret
}

// AeThreadFunctor4_ent_str_f_f_Invoke (00459A30): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_str_f_f_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459A30 push ecx
    Push(c, c.esi);  // 00459A31 push esi
    c.esi = c.ecx;  // 00459A32 mov esi, ecx
    c.eax = R32(c.esi + 0x14u);  // 00459A34 mov eax, [esi+0x14]
    c.ecx = R32(c.esi + 0x10u);  // 00459A37 mov ecx, [esi+0x10]
    Push(c, c.eax);  // 00459A3A push eax
    Push(c, c.ecx);  // 00459A3B push ecx
    Push(c, c.ecx);  // 00459A3C push ecx
    c.edx = c.esi + 0xCu;  // 00459A3D lea edx, [esi+0x0C]
    c.ecx = c.esp;  // 00459A40 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00459A42 mov [esp+0x10], esp
    Push(c, c.edx);  // 00459A46 push edx
    CallAt(c, 0x0011D5E0, 0x00459A4C);  // 00459A47 call 0x0011D5E0
    Push(c, c.ecx);  // 00459A4C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00459A4D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 00459A50 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00459A52 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 00459A56 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00459A5B);  // 00459A58 call [esi+0x04]
    c.esp = c.esp + 0x10u;  // 00459A5B add esp, 0x10
    c.esi = Pop(c);  // 00459A5E pop esi
    c.ecx = Pop(c);  // 00459A5F pop ecx
    return Ret(c);  // 00459A60 ret
}

// AeThreadFunctor4_ent_vec_f_str_Invoke (00459AF0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_vec_f_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459AF0 push ecx
    Push(c, c.esi);  // 00459AF1 push esi
    c.esi = c.ecx;  // 00459AF2 mov esi, ecx
    Push(c, c.ecx);  // 00459AF4 push ecx
    c.eax = c.esi + 0x1Cu;  // 00459AF5 lea eax, [esi+0x1C]
    c.ecx = c.esp;  // 00459AF8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00459AFA mov [esp+0x08], esp
    Push(c, c.eax);  // 00459AFE push eax
    CallAt(c, 0x0011D5E0, 0x00459B04);  // 00459AFF call 0x0011D5E0
    c.ecx = R32(c.esi + 0x18u);  // 00459B04 mov ecx, [esi+0x18]
    Push(c, c.ecx);  // 00459B07 push ecx
    c.edx = c.esi + 0xCu;  // 00459B08 lea edx, [esi+0x0C]
    c.ecx = R32(c.edx);  // 00459B0B mov ecx, [edx]
    c.esp = c.esp - 0xCu;  // 00459B0D sub esp, 0x0C
    c.eax = c.esp;  // 00459B10 mov eax, esp
    W32(c.eax, c.ecx);  // 00459B12 mov [eax], ecx
    c.ecx = R32(c.edx + 0x4u);  // 00459B14 mov ecx, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00459B17 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.ecx);  // 00459B1A mov [eax+0x04], ecx
    Push(c, c.ecx);  // 00459B1D push ecx
    c.ecx = R32(c.esi + 0x8u);  // 00459B1E mov ecx, [esi+0x08]
    W32(c.eax + 0x8u, c.edx);  // 00459B21 mov [eax+0x08], edx
    c.eax = c.esp;  // 00459B24 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00459B26 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 00459B2A mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x00459B2F);  // 00459B2C call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 00459B2F add esp, 0x18
    c.esi = Pop(c);  // 00459B32 pop esi
    c.ecx = Pop(c);  // 00459B33 pop ecx
    return Ret(c);  // 00459B34 ret
}

// AeThreadFunctor3_ent_vec_i_Invoke (00459B40): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_vec_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 00459B40 mov eax, [ecx+0x18]
    Push(c, c.esi);  // 00459B43 push esi
    Push(c, c.eax);  // 00459B44 push eax
    c.edx = c.ecx + 0xCu;  // 00459B45 lea edx, [ecx+0x0C]
    c.esi = R32(c.edx);  // 00459B48 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 00459B4A sub esp, 0x0C
    c.eax = c.esp;  // 00459B4D mov eax, esp
    W32(c.eax, c.esi);  // 00459B4F mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00459B51 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00459B54 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 00459B57 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 00459B5A mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459B5D mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459B60 push ecx
    c.eax = c.esp;  // 00459B61 mov eax, esp
    W32(c.eax, c.edx);  // 00459B63 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459B68);  // 00459B65 call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 00459B68 add esp, 0x14
    c.esi = Pop(c);  // 00459B6B pop esi
    return Ret(c);  // 00459B6C ret
}

// AeThreadFunctor3_ent_ent_str_Invoke (00459BE0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_ent_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459BE0 push ecx
    Push(c, c.esi);  // 00459BE1 push esi
    c.esi = c.ecx;  // 00459BE2 mov esi, ecx
    Push(c, c.ecx);  // 00459BE4 push ecx
    c.eax = c.esi + 0x10u;  // 00459BE5 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 00459BE8 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00459BEA mov [esp+0x08], esp
    Push(c, c.eax);  // 00459BEE push eax
    CallAt(c, 0x0011D5E0, 0x00459BF4);  // 00459BEF call 0x0011D5E0
    Push(c, c.ecx);  // 00459BF4 push ecx
    c.ecx = R32(c.esi + 0xCu);  // 00459BF5 mov ecx, [esi+0x0C]
    c.eax = c.esp;  // 00459BF8 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00459BFA mov [esp+0x0C], esp
    W32(c.eax, c.ecx);  // 00459BFE mov [eax], ecx
    c.edx = R32(c.esi + 0x8u);  // 00459C00 mov edx, [esi+0x08]
    Push(c, c.ecx);  // 00459C03 push ecx
    c.eax = c.esp;  // 00459C04 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00459C06 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00459C0A mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00459C0F);  // 00459C0C call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 00459C0F add esp, 0x0C
    c.esi = Pop(c);  // 00459C12 pop esi
    c.ecx = Pop(c);  // 00459C13 pop ecx
    return Ret(c);  // 00459C14 ret
}

// AeThreadFunctor4_ent_ent_vec_hash_Invoke (00459C20): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_ent_vec_hash_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x1Cu);  // 00459C20 mov eax, [ecx+0x1C]
    Push(c, c.esi);  // 00459C23 push esi
    Push(c, c.eax);  // 00459C24 push eax
    c.edx = c.ecx + 0x10u;  // 00459C25 lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 00459C28 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 00459C2A sub esp, 0x0C
    c.eax = c.esp;  // 00459C2D mov eax, esp
    W32(c.eax, c.esi);  // 00459C2F mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00459C31 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00459C34 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 00459C37 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 00459C3A mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0xCu);  // 00459C3D mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 00459C40 push ecx
    c.eax = c.esp;  // 00459C41 mov eax, esp
    W32(c.eax, c.edx);  // 00459C43 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459C45 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459C48 push ecx
    c.eax = c.esp;  // 00459C49 mov eax, esp
    W32(c.eax, c.edx);  // 00459C4B mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459C50);  // 00459C4D call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 00459C50 add esp, 0x18
    c.esi = Pop(c);  // 00459C53 pop esi
    return Ret(c);  // 00459C54 ret
}

// AeThreadFunctor4_ent_i_f_f_Invoke (00459C60): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_i_f_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x14u);  // 00459C60 mov eax, [ecx+0x14]
    c.edx = R32(c.ecx + 0x10u);  // 00459C63 mov edx, [ecx+0x10]
    Push(c, c.eax);  // 00459C66 push eax
    c.eax = R32(c.ecx + 0xCu);  // 00459C67 mov eax, [ecx+0x0C]
    Push(c, c.edx);  // 00459C6A push edx
    c.edx = R32(c.ecx + 0x8u);  // 00459C6B mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00459C6E push eax
    Push(c, c.ecx);  // 00459C6F push ecx
    c.eax = c.esp;  // 00459C70 mov eax, esp
    W32(c.eax, c.edx);  // 00459C72 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459C77);  // 00459C74 call [ecx+0x04]
    c.esp = c.esp + 0x10u;  // 00459C77 add esp, 0x10
    return Ret(c);  // 00459C7A ret
}

// AeThreadFunctor3_ent_ent_hash_Invoke (00459C80): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_ent_hash_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x10u);  // 00459C80 mov eax, [ecx+0x10]
    c.edx = R32(c.ecx + 0xCu);  // 00459C83 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 00459C86 push eax
    Push(c, c.ecx);  // 00459C87 push ecx
    c.eax = c.esp;  // 00459C88 mov eax, esp
    W32(c.eax, c.edx);  // 00459C8A mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459C8C mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459C8F push ecx
    c.eax = c.esp;  // 00459C90 mov eax, esp
    W32(c.eax, c.edx);  // 00459C92 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459C97);  // 00459C94 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00459C97 add esp, 0x0C
    return Ret(c);  // 00459C9A ret
}

// AeThreadFunctor3_ent_pathnode_b_Invoke (00459CA0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_pathnode_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0xCu);  // 00459CA0 mov edx, [ecx+0x0C]
    c.eax = 0u;  // 00459CA3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x10u)));  // 00459CA5 mov al, byte ptr [ecx+0x10]
    Push(c, c.eax);  // 00459CA8 push eax
    Push(c, c.edx);  // 00459CA9 push edx
    c.edx = R32(c.ecx + 0x8u);  // 00459CAA mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459CAD push ecx
    c.eax = c.esp;  // 00459CAE mov eax, esp
    W32(c.eax, c.edx);  // 00459CB0 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459CB5);  // 00459CB2 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00459CB5 add esp, 0x0C
    return Ret(c);  // 00459CB8 ret
}

// AeThreadFunctor3_ent_f_ent_Invoke (00459CC0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_f_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x10u);  // 00459CC0 mov edx, [ecx+0x10]
    Push(c, c.ecx);  // 00459CC3 push ecx
    c.eax = c.esp;  // 00459CC4 mov eax, esp
    W32(c.eax, c.edx);  // 00459CC6 mov [eax], edx
    c.eax = R32(c.ecx + 0xCu);  // 00459CC8 mov eax, [ecx+0x0C]
    c.edx = R32(c.ecx + 0x8u);  // 00459CCB mov edx, [ecx+0x08]
    Push(c, c.eax);  // 00459CCE push eax
    Push(c, c.ecx);  // 00459CCF push ecx
    c.eax = c.esp;  // 00459CD0 mov eax, esp
    W32(c.eax, c.edx);  // 00459CD2 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459CD7);  // 00459CD4 call [ecx+0x04]
    c.esp = c.esp + 0xCu;  // 00459CD7 add esp, 0x0C
    return Ret(c);  // 00459CDA ret
}

// AeThreadFunctor4_ent_vec_f_b_Invoke (00459CE0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_vec_f_b_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x18u);  // 00459CE0 mov edx, [ecx+0x18]
    c.eax = 0u;  // 00459CE3 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x1Cu)));  // 00459CE5 mov al, byte ptr [ecx+0x1C]
    Push(c, c.esi);  // 00459CE8 push esi
    Push(c, c.eax);  // 00459CE9 push eax
    Push(c, c.edx);  // 00459CEA push edx
    c.eax = c.ecx + 0xCu;  // 00459CEB lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 00459CEE mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 00459CF0 sub esp, 0x0C
    c.edx = c.esp;  // 00459CF3 mov edx, esp
    W32(c.edx, c.esi);  // 00459CF5 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00459CF7 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00459CFA mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 00459CFD mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 00459D00 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 00459D03 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459D06 push ecx
    c.eax = c.esp;  // 00459D07 mov eax, esp
    W32(c.eax, c.edx);  // 00459D09 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459D0E);  // 00459D0B call [ecx+0x04]
    c.esp = c.esp + 0x18u;  // 00459D0E add esp, 0x18
    c.esi = Pop(c);  // 00459D11 pop esi
    return Ret(c);  // 00459D12 ret
}

// AeThreadFunctor4_ent_vec_vec_f_Invoke (00459D20): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_vec_vec_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x24u);  // 00459D20 mov eax, [ecx+0x24]
    Push(c, c.esi);  // 00459D23 push esi
    Push(c, c.eax);  // 00459D24 push eax
    c.edx = c.ecx + 0x18u;  // 00459D25 lea edx, [ecx+0x18]
    c.esi = R32(c.edx);  // 00459D28 mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 00459D2A sub esp, 0x0C
    c.eax = c.esp;  // 00459D2D mov eax, esp
    W32(c.eax, c.esi);  // 00459D2F mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00459D31 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00459D34 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 00459D37 mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 00459D3A mov [eax+0x08], edx
    c.eax = c.ecx + 0xCu;  // 00459D3D lea eax, [ecx+0x0C]
    c.esi = R32(c.eax);  // 00459D40 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 00459D42 sub esp, 0x0C
    c.edx = c.esp;  // 00459D45 mov edx, esp
    W32(c.edx, c.esi);  // 00459D47 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00459D49 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00459D4C mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 00459D4F mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 00459D52 mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0x8u);  // 00459D55 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459D58 push ecx
    c.eax = c.esp;  // 00459D59 mov eax, esp
    W32(c.eax, c.edx);  // 00459D5B mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459D60);  // 00459D5D call [ecx+0x04]
    c.esp = c.esp + 0x20u;  // 00459D60 add esp, 0x20
    c.esi = Pop(c);  // 00459D63 pop esi
    return Ret(c);  // 00459D64 ret
}

// AeThreadFunctor3_ent_vec_vec_Invoke (00459D70): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_vec_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 00459D70 push esi
    c.eax = c.ecx + 0x18u;  // 00459D71 lea eax, [ecx+0x18]
    c.esi = R32(c.eax);  // 00459D74 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 00459D76 sub esp, 0x0C
    c.edx = c.esp;  // 00459D79 mov edx, esp
    W32(c.edx, c.esi);  // 00459D7B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00459D7D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 00459D80 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 00459D83 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 00459D86 mov [edx+0x08], eax
    c.edx = c.ecx + 0xCu;  // 00459D89 lea edx, [ecx+0x0C]
    c.esi = R32(c.edx);  // 00459D8C mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 00459D8E sub esp, 0x0C
    c.eax = c.esp;  // 00459D91 mov eax, esp
    W32(c.eax, c.esi);  // 00459D93 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 00459D95 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 00459D98 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 00459D9B mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 00459D9E mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0x8u);  // 00459DA1 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459DA4 push ecx
    c.eax = c.esp;  // 00459DA5 mov eax, esp
    W32(c.eax, c.edx);  // 00459DA7 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459DAC);  // 00459DA9 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 00459DAC add esp, 0x1C
    c.esi = Pop(c);  // 00459DAF pop esi
    return Ret(c);  // 00459DB0 ret
}

// AeThreadFunctor3_ent_vec_str_Invoke (00459E40): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_vec_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459E40 push ecx
    Push(c, c.esi);  // 00459E41 push esi
    c.esi = c.ecx;  // 00459E42 mov esi, ecx
    Push(c, c.ecx);  // 00459E44 push ecx
    c.eax = c.esi + 0x18u;  // 00459E45 lea eax, [esi+0x18]
    c.ecx = c.esp;  // 00459E48 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00459E4A mov [esp+0x08], esp
    Push(c, c.eax);  // 00459E4E push eax
    CallAt(c, 0x0011D5E0, 0x00459E54);  // 00459E4F call 0x0011D5E0
    c.ecx = c.esi + 0xCu;  // 00459E54 lea ecx, [esi+0x0C]
    c.eax = R32(c.ecx);  // 00459E57 mov eax, [ecx]
    c.esp = c.esp - 0xCu;  // 00459E59 sub esp, 0x0C
    c.edx = c.esp;  // 00459E5C mov edx, esp
    W32(c.edx, c.eax);  // 00459E5E mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 00459E60 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 00459E63 mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 00459E66 mov [edx+0x04], eax
    Push(c, c.ecx);  // 00459E69 push ecx
    W32(c.edx + 0x8u, c.ecx);  // 00459E6A mov [edx+0x08], ecx
    c.edx = R32(c.esi + 0x8u);  // 00459E6D mov edx, [esi+0x08]
    c.eax = c.esp;  // 00459E70 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 00459E72 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 00459E76 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00459E7B);  // 00459E78 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 00459E7B add esp, 0x14
    c.esi = Pop(c);  // 00459E7E pop esi
    c.ecx = Pop(c);  // 00459E7F pop ecx
    return Ret(c);  // 00459E80 ret
}

// AeThreadFunctor3_ent_b_str_Invoke (00459F00): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_b_str_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 00459F00 push ecx
    Push(c, c.esi);  // 00459F01 push esi
    c.esi = c.ecx;  // 00459F02 mov esi, ecx
    Push(c, c.ecx);  // 00459F04 push ecx
    c.eax = c.esi + 0x10u;  // 00459F05 lea eax, [esi+0x10]
    c.ecx = c.esp;  // 00459F08 mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00459F0A mov [esp+0x08], esp
    Push(c, c.eax);  // 00459F0E push eax
    CallAt(c, 0x0011D5E0, 0x00459F14);  // 00459F0F call 0x0011D5E0
    c.edx = R32(c.esi + 0x8u);  // 00459F14 mov edx, [esi+0x08]
    c.ecx = 0u;  // 00459F17 xor ecx, ecx
    SetLow8(c.ecx, uint32_t(R8(c.esi + 0xCu)));  // 00459F19 mov cl, byte ptr [esi+0x0C]
    Push(c, c.ecx);  // 00459F1C push ecx
    Push(c, c.ecx);  // 00459F1D push ecx
    c.eax = c.esp;  // 00459F1E mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 00459F20 mov [esp+0x10], esp
    W32(c.eax, c.edx);  // 00459F24 mov [eax], edx
    CallAt(c, R32(c.esi + 0x4u), 0x00459F29);  // 00459F26 call [esi+0x04]
    c.esp = c.esp + 0xCu;  // 00459F29 add esp, 0x0C
    c.esi = Pop(c);  // 00459F2C pop esi
    c.ecx = Pop(c);  // 00459F2D pop ecx
    return Ret(c);  // 00459F2E ret
}

// AeThreadFunctor7_ent_i_f_f_i_i_i_Invoke (00459F30): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor7_ent_i_f_f_i_i_i_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x20u);  // 00459F30 mov eax, [ecx+0x20]
    c.edx = R32(c.ecx + 0x1Cu);  // 00459F33 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 00459F36 push eax
    c.eax = R32(c.ecx + 0x18u);  // 00459F37 mov eax, [ecx+0x18]
    Push(c, c.edx);  // 00459F3A push edx
    c.edx = R32(c.ecx + 0x14u);  // 00459F3B mov edx, [ecx+0x14]
    Push(c, c.eax);  // 00459F3E push eax
    c.eax = R32(c.ecx + 0x10u);  // 00459F3F mov eax, [ecx+0x10]
    Push(c, c.edx);  // 00459F42 push edx
    c.edx = R32(c.ecx + 0xCu);  // 00459F43 mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 00459F46 push eax
    Push(c, c.edx);  // 00459F47 push edx
    c.edx = R32(c.ecx + 0x8u);  // 00459F48 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 00459F4B push ecx
    c.eax = c.esp;  // 00459F4C mov eax, esp
    W32(c.eax, c.edx);  // 00459F4E mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x00459F53);  // 00459F50 call [ecx+0x04]
    c.esp = c.esp + 0x1Cu;  // 00459F53 add esp, 0x1C
    return Ret(c);  // 00459F56 ret
}

// AeThreadFunctor6_ent_ent_vec_vec_vec_vec_Invoke (00459FF0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor6_ent_ent_vec_vec_vec_vec_Invoke(X86Context& c) {
    Push(c, c.esi);  // 00459FF0 push esi
    c.esp = c.esp - 0xCu;  // 00459FF1 sub esp, 0x0C
    c.edx = c.esp;  // 00459FF4 mov edx, esp
    c.eax = c.ecx + 0x34u;  // 00459FF6 lea eax, [ecx+0x34]
    c.esi = R32(c.eax);  // 00459FF9 mov esi, [eax]
    W32(c.edx, c.esi);  // 00459FFB mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 00459FFD mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0045A000 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0045A003 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0045A006 mov [edx+0x08], eax
    c.esp = c.esp - 0xCu;  // 0045A009 sub esp, 0x0C
    c.edx = c.ecx + 0x28u;  // 0045A00C lea edx, [ecx+0x28]
    c.esi = R32(c.edx);  // 0045A00F mov esi, [edx]
    c.eax = c.esp;  // 0045A011 mov eax, esp
    W32(c.eax, c.esi);  // 0045A013 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 0045A015 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0045A018 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0045A01B mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0045A01E mov [eax+0x08], edx
    c.esp = c.esp - 0xCu;  // 0045A021 sub esp, 0x0C
    c.eax = c.ecx + 0x1Cu;  // 0045A024 lea eax, [ecx+0x1C]
    c.esi = R32(c.eax);  // 0045A027 mov esi, [eax]
    c.edx = c.esp;  // 0045A029 mov edx, esp
    W32(c.edx, c.esi);  // 0045A02B mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0045A02D mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0045A030 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0045A033 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0045A036 mov [edx+0x08], eax
    c.edx = c.ecx + 0x10u;  // 0045A039 lea edx, [ecx+0x10]
    c.esi = R32(c.edx);  // 0045A03C mov esi, [edx]
    c.esp = c.esp - 0xCu;  // 0045A03E sub esp, 0x0C
    c.eax = c.esp;  // 0045A041 mov eax, esp
    W32(c.eax, c.esi);  // 0045A043 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 0045A045 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0045A048 mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0045A04B mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0045A04E mov [eax+0x08], edx
    c.edx = R32(c.ecx + 0xCu);  // 0045A051 mov edx, [ecx+0x0C]
    Push(c, c.ecx);  // 0045A054 push ecx
    c.eax = c.esp;  // 0045A055 mov eax, esp
    W32(c.eax, c.edx);  // 0045A057 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0045A059 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045A05C push ecx
    c.eax = c.esp;  // 0045A05D mov eax, esp
    W32(c.eax, c.edx);  // 0045A05F mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045A064);  // 0045A061 call [ecx+0x04]
    c.esp = c.esp + 0x38u;  // 0045A064 add esp, 0x38
    c.esi = Pop(c);  // 0045A067 pop esi
    return Ret(c);  // 0045A068 ret
}

// AeThreadFunctor7_ent_hash_vec_vec_hash_f_f_Invoke (0045A0E0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor7_ent_hash_vec_vec_hash_f_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x30u);  // 0045A0E0 mov eax, [ecx+0x30]
    c.edx = R32(c.ecx + 0x2Cu);  // 0045A0E3 mov edx, [ecx+0x2C]
    Push(c, c.esi);  // 0045A0E6 push esi
    Push(c, c.eax);  // 0045A0E7 push eax
    c.eax = R32(c.ecx + 0x28u);  // 0045A0E8 mov eax, [ecx+0x28]
    Push(c, c.edx);  // 0045A0EB push edx
    Push(c, c.eax);  // 0045A0EC push eax
    c.esp = c.esp - 0xCu;  // 0045A0ED sub esp, 0x0C
    c.edx = c.ecx + 0x1Cu;  // 0045A0F0 lea edx, [ecx+0x1C]
    c.esi = R32(c.edx);  // 0045A0F3 mov esi, [edx]
    c.eax = c.esp;  // 0045A0F5 mov eax, esp
    W32(c.eax, c.esi);  // 0045A0F7 mov [eax], esi
    c.esi = R32(c.edx + 0x4u);  // 0045A0F9 mov esi, [edx+0x04]
    c.edx = R32(c.edx + 0x8u);  // 0045A0FC mov edx, [edx+0x08]
    W32(c.eax + 0x4u, c.esi);  // 0045A0FF mov [eax+0x04], esi
    W32(c.eax + 0x8u, c.edx);  // 0045A102 mov [eax+0x08], edx
    c.eax = c.ecx + 0x10u;  // 0045A105 lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 0045A108 mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 0045A10A sub esp, 0x0C
    c.edx = c.esp;  // 0045A10D mov edx, esp
    W32(c.edx, c.esi);  // 0045A10F mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0045A111 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0045A114 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0045A117 mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0045A11A mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 0045A11D mov edx, [ecx+0x0C]
    Push(c, c.edx);  // 0045A120 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0045A121 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045A124 push ecx
    c.eax = c.esp;  // 0045A125 mov eax, esp
    W32(c.eax, c.edx);  // 0045A127 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045A12C);  // 0045A129 call [ecx+0x04]
    c.esp = c.esp + 0x2Cu;  // 0045A12C add esp, 0x2C
    c.esi = Pop(c);  // 0045A12F pop esi
    return Ret(c);  // 0045A130 ret
}

// AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_Invoke (0045A1C0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x30u);  // 0045A1C0 mov eax, [ecx+0x30]
    c.edx = R32(c.ecx + 0x2Cu);  // 0045A1C3 mov edx, [ecx+0x2C]
    Push(c, c.esi);  // 0045A1C6 push esi
    Push(c, c.eax);  // 0045A1C7 push eax
    c.eax = R32(c.ecx + 0x28u);  // 0045A1C8 mov eax, [ecx+0x28]
    Push(c, c.edx);  // 0045A1CB push edx
    c.edx = R32(c.ecx + 0x24u);  // 0045A1CC mov edx, [ecx+0x24]
    Push(c, c.eax);  // 0045A1CF push eax
    c.eax = R32(c.ecx + 0x20u);  // 0045A1D0 mov eax, [ecx+0x20]
    Push(c, c.edx);  // 0045A1D3 push edx
    c.edx = R32(c.ecx + 0x1Cu);  // 0045A1D4 mov edx, [ecx+0x1C]
    Push(c, c.eax);  // 0045A1D7 push eax
    Push(c, c.edx);  // 0045A1D8 push edx
    c.eax = c.ecx + 0x10u;  // 0045A1D9 lea eax, [ecx+0x10]
    c.esi = R32(c.eax);  // 0045A1DC mov esi, [eax]
    c.esp = c.esp - 0xCu;  // 0045A1DE sub esp, 0x0C
    c.edx = c.esp;  // 0045A1E1 mov edx, esp
    W32(c.edx, c.esi);  // 0045A1E3 mov [edx], esi
    c.esi = R32(c.eax + 0x4u);  // 0045A1E5 mov esi, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 0045A1E8 mov eax, [eax+0x08]
    W32(c.edx + 0x4u, c.esi);  // 0045A1EB mov [edx+0x04], esi
    W32(c.edx + 0x8u, c.eax);  // 0045A1EE mov [edx+0x08], eax
    c.edx = R32(c.ecx + 0xCu);  // 0045A1F1 mov edx, [ecx+0x0C]
    Push(c, c.edx);  // 0045A1F4 push edx
    c.edx = R32(c.ecx + 0x8u);  // 0045A1F5 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045A1F8 push ecx
    c.eax = c.esp;  // 0045A1F9 mov eax, esp
    W32(c.eax, c.edx);  // 0045A1FB mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045A200);  // 0045A1FD call [ecx+0x04]
    c.esp = c.esp + 0x2Cu;  // 0045A200 add esp, 0x2C
    c.esi = Pop(c);  // 0045A203 pop esi
    return Ret(c);  // 0045A204 ret
}

// AeThreadFunctor5_ent_ent_f_f_f_Invoke (0045A210): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor5_ent_ent_f_f_f_Invoke(X86Context& c) {
    c.eax = R32(c.ecx + 0x18u);  // 0045A210 mov eax, [ecx+0x18]
    c.edx = R32(c.ecx + 0x14u);  // 0045A213 mov edx, [ecx+0x14]
    Push(c, c.eax);  // 0045A216 push eax
    c.eax = R32(c.ecx + 0x10u);  // 0045A217 mov eax, [ecx+0x10]
    Push(c, c.edx);  // 0045A21A push edx
    c.edx = R32(c.ecx + 0xCu);  // 0045A21B mov edx, [ecx+0x0C]
    Push(c, c.eax);  // 0045A21E push eax
    Push(c, c.ecx);  // 0045A21F push ecx
    c.eax = c.esp;  // 0045A220 mov eax, esp
    W32(c.eax, c.edx);  // 0045A222 mov [eax], edx
    c.edx = R32(c.ecx + 0x8u);  // 0045A224 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045A227 push ecx
    c.eax = c.esp;  // 0045A228 mov eax, esp
    W32(c.eax, c.edx);  // 0045A22A mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045A22F);  // 0045A22C call [ecx+0x04]
    c.esp = c.esp + 0x14u;  // 0045A22F add esp, 0x14
    return Ret(c);  // 0045A232 ret
}

// AeThreadFunctor1_ent_Invoke (0045A4D0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor1_ent_Invoke(X86Context& c) {
    c.edx = R32(c.ecx + 0x8u);  // 0045A4D0 mov edx, [ecx+0x08]
    Push(c, c.ecx);  // 0045A4D3 push ecx
    c.eax = c.esp;  // 0045A4D4 mov eax, esp
    W32(c.eax, c.edx);  // 0045A4D6 mov [eax], edx
    CallAt(c, R32(c.ecx + 0x4u), 0x0045A4DB);  // 0045A4D8 call [ecx+0x04]
    c.ecx = Pop(c);  // 0045A4DB pop ecx
    return Ret(c);  // 0045A4DC ret
}

// Scr_StartThread_ent_vec_PROLOGUE (0045A540): (ent, body, arguments...) a thread functor (vtable 0x7F49E0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_PROLOGUE(X86Context& c) {
    Push(c, 0x18u);  // 0045A540 push 0x18
    CallAt(c, R32(0x922928u), 0x0045A548);  // 0045A542 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A548 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A54C add esp, 0x04
    if (c.eax != 0) {  // 0045A551 jz 0x0045A580
        c.edx = R32(c.esp + 0x14u);  // 0045A553 mov edx, [esp+0x14]
        Push(c, c.esi);  // 0045A557 push esi
        c.esi = R32(c.esp + 0x20u);  // 0045A558 mov esi, [esp+0x20]
        W32(c.eax + 0x4u, c.edx);  // 0045A55C mov [eax+0x04], edx
        W32(c.eax, 0x7F49E0u);  // 0045A55F mov dword ptr [eax], 0x7F49E0
        W32(c.eax + 0x8u, c.ecx);  // 0045A565 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045A568 push edi
        c.edi = R32(c.esi);  // 0045A569 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045A56B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045A56E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045A570 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045A573 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045A576 mov esi, [esi+0x08]
        c.edi = Pop(c);  // 0045A579 pop edi
        W32(c.edx + 0x8u, c.esi);  // 0045A57A mov [edx+0x08], esi
        c.esi = Pop(c);  // 0045A57D pop esi
        goto loc_0045A582;  // 0045A57E jmp 0x0045A582
    }
    c.eax = 0u;  // 0045A580 xor eax, eax
loc_0045A582:
    c.edx = R32(c.esp + 0x4u);  // 0045A582 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A586 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A587 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A58B push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A58C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A590 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A591 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A595 push eax
    Push(c, c.ecx);  // 0045A596 push ecx
    Push(c, c.edx);  // 0045A597 push edx
    CallAt(c, R32(0x92216Cu), 0x0045A59E);  // 0045A598 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A59E add esp, 0x18
    return Ret(c);  // 0045A5A1 ret
}

// Scr_StartThread_ent_i_f_i_i_PROLOGUE (0045A5B0): (ent, body, arguments...) a thread functor (vtable 0x7F49F8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_i_f_i_i_PROLOGUE(X86Context& c) {
    Push(c, 0x1Cu);  // 0045A5B0 push 0x1C
    CallAt(c, R32(0x922928u), 0x0045A5B8);  // 0045A5B2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A5B8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A5BC add esp, 0x04
    if (c.eax != 0) {  // 0045A5C1 jz 0x0045A5F9
        c.edx = R32(c.esp + 0x14u);  // 0045A5C3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A5C7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A5CA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F49F8u);  // 0045A5CE mov dword ptr [eax], 0x7F49F8
        W32(c.eax + 0x8u, c.ecx);  // 0045A5D4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A5D7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A5D9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045A5DC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045A5E0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045A5E2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045A5E5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045A5E9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045A5EB mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0045A5EE mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045A5F2 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045A5F4 mov [eax+0x18], edx
        goto loc_0045A5FB;  // 0045A5F7 jmp 0x0045A5FB
    }
    c.eax = 0u;  // 0045A5F9 xor eax, eax
loc_0045A5FB:
    c.edx = R32(c.esp + 0x4u);  // 0045A5FB mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A5FF push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A600 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A604 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A605 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A609 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A60A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A60E push eax
    Push(c, c.ecx);  // 0045A60F push ecx
    Push(c, c.edx);  // 0045A610 push edx
    CallAt(c, R32(0x92216Cu), 0x0045A617);  // 0045A611 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A617 add esp, 0x18
    return Ret(c);  // 0045A61A ret
}

// Scr_StartThread_ent_ent_ent_PROLOGUE (0045A620): (ent, body, arguments...) a thread functor (vtable 0x7F4A10) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_ent_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045A620 push 0x14
    CallAt(c, R32(0x922928u), 0x0045A628);  // 0045A622 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A628 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A62C add esp, 0x04
    if (c.eax != 0) {  // 0045A631 jz 0x0045A657
        c.edx = R32(c.esp + 0x14u);  // 0045A633 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A637 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A63A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A10u);  // 0045A63E mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x8u, c.ecx);  // 0045A644 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A647 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A649 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045A64C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045A650 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045A652 mov [eax+0x10], edx
        goto loc_0045A659;  // 0045A655 jmp 0x0045A659
    }
    c.eax = 0u;  // 0045A657 xor eax, eax
loc_0045A659:
    c.edx = R32(c.esp + 0x4u);  // 0045A659 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A65D push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A65E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A662 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A663 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A667 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A668 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A66C push eax
    Push(c, c.ecx);  // 0045A66D push ecx
    Push(c, c.edx);  // 0045A66E push edx
    CallAt(c, R32(0x92216Cu), 0x0045A675);  // 0045A66F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A675 add esp, 0x18
    return Ret(c);  // 0045A678 ret
}

// Scr_StartThread_ent_i_PROLOGUE (0045A680): (ent, body, arguments...) a thread functor (vtable 0x7F4A1C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_i_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045A680 push 0x10
    CallAt(c, R32(0x922928u), 0x0045A688);  // 0045A682 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A688 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A68C add esp, 0x04
    if (c.eax != 0) {  // 0045A691 jz 0x0045A6AE
        c.edx = R32(c.esp + 0x14u);  // 0045A693 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A697 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A69A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A1Cu);  // 0045A69E mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x8u, c.ecx);  // 0045A6A4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A6A7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A6A9 mov [eax+0x0C], edx
        goto loc_0045A6B0;  // 0045A6AC jmp 0x0045A6B0
    }
    c.eax = 0u;  // 0045A6AE xor eax, eax
loc_0045A6B0:
    c.edx = R32(c.esp + 0x4u);  // 0045A6B0 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A6B4 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A6B5 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A6B9 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A6BA mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A6BE push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A6BF mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A6C3 push eax
    Push(c, c.ecx);  // 0045A6C4 push ecx
    Push(c, c.edx);  // 0045A6C5 push edx
    CallAt(c, R32(0x92216Cu), 0x0045A6CC);  // 0045A6C6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A6CC add esp, 0x18
    return Ret(c);  // 0045A6CF ret
}

// Scr_StartThread_ent_ent_PROLOGUE (0045A6D0): (ent, body, arguments...) a thread functor (vtable 0x7F4A28) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045A6D0 push 0x10
    CallAt(c, R32(0x922928u), 0x0045A6D8);  // 0045A6D2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A6D8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A6DC add esp, 0x04
    if (c.eax != 0) {  // 0045A6E1 jz 0x0045A6FE
        c.edx = R32(c.esp + 0x14u);  // 0045A6E3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A6E7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A6EA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A28u);  // 0045A6EE mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x8u, c.ecx);  // 0045A6F4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A6F7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A6F9 mov [eax+0x0C], edx
        goto loc_0045A700;  // 0045A6FC jmp 0x0045A700
    }
    c.eax = 0u;  // 0045A6FE xor eax, eax
loc_0045A700:
    c.edx = R32(c.esp + 0x4u);  // 0045A700 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A704 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A705 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A709 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A70A mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A70E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A70F mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A713 push eax
    Push(c, c.ecx);  // 0045A714 push ecx
    Push(c, c.edx);  // 0045A715 push edx
    CallAt(c, R32(0x92216Cu), 0x0045A71C);  // 0045A716 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A71C add esp, 0x18
    return Ret(c);  // 0045A71F ret
}

// Scr_StartThread_ent_str_str_f_f_b_PROLOGUE (0045A720): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_str_str_f_f_b_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045A720 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045A722 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045A727 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045A72D push eax
    W32(c.fs_base, c.esp);  // 0045A72E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045A735 push ecx
    Push(c, 0x20u);  // 0045A736 push 0x20
    CallAt(c, R32(0x922928u), 0x0045A73E);  // 0045A738 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045A73E add esp, 0x04
    W32(c.esp, c.eax);  // 0045A741 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045A746 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045A74E jz 0x0045A77C
        c.ecx = R32(c.esp + 0x3Cu);  // 0045A750 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0045A754 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0045A758 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0045A759 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0045A75D push edx
        c.edx = R32(c.esp + 0x38u);  // 0045A75E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0045A762 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0045A763 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0045A767 push edx
        Push(c, c.ecx);  // 0045A768 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0045A769 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0045A76D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0045A771 push edx
        Push(c, c.ecx);  // 0045A772 push ecx
        c.ecx = c.eax;  // 0045A773 mov ecx, eax
        CallAt(c, 0x004590D0, 0x0045A77A);  // 0045A775 call 0x004590D0
        goto loc_0045A77E;  // 0045A77A jmp 0x0045A77E
    }
    c.eax = 0u;  // 0045A77C xor eax, eax
loc_0045A77E:
    c.edx = R32(c.esp + 0x14u);  // 0045A77E mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045A782 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045A786 push edx
    c.edx = R32(c.esp + 0x20u);  // 0045A787 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045A78B push eax
    c.eax = R32(c.esp + 0x30u);  // 0045A78C mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045A790 push eax
    c.eax = R32(c.esp + 0x24u);  // 0045A791 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045A795 push ecx
    Push(c, c.edx);  // 0045A796 push edx
    Push(c, c.eax);  // 0045A797 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045A798 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045A7A6);  // 0045A7A0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A7A6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045A7AA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045A7B1 add esp, 0x28
    return Ret(c);  // 0045A7B4 ret
}

// Scr_StartThread_ent_str_PROLOGUE (0045A7C0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045A7C0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045A7C2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045A7C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045A7CD push eax
    W32(c.fs_base, c.esp);  // 0045A7CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045A7D5 push ecx
    Push(c, 0x10u);  // 0045A7D6 push 0x10
    CallAt(c, R32(0x922928u), 0x0045A7DE);  // 0045A7D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045A7DE add esp, 0x04
    W32(c.esp, c.eax);  // 0045A7E1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045A7E6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045A7EE jz 0x0045A808
        c.ecx = R32(c.esp + 0x2Cu);  // 0045A7F0 mov ecx, [esp+0x2C]
        Push(c, c.ecx);  // 0045A7F4 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0045A7F5 mov ecx, [esp+0x28]
        c.edx = c.esp + 0x2Cu;  // 0045A7F9 lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0045A7FD push edx
        Push(c, c.ecx);  // 0045A7FE push ecx
        c.ecx = c.eax;  // 0045A7FF mov ecx, eax
        CallAt(c, 0x004591E0, 0x0045A806);  // 0045A801 call 0x004591E0
        goto loc_0045A80A;  // 0045A806 jmp 0x0045A80A
    }
    c.eax = 0u;  // 0045A808 xor eax, eax
loc_0045A80A:
    c.edx = R32(c.esp + 0x14u);  // 0045A80A mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045A80E mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045A812 push edx
    c.edx = R32(c.esp + 0x20u);  // 0045A813 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045A817 push eax
    c.eax = R32(c.esp + 0x30u);  // 0045A818 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045A81C push eax
    c.eax = R32(c.esp + 0x24u);  // 0045A81D mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045A821 push ecx
    Push(c, c.edx);  // 0045A822 push edx
    Push(c, c.eax);  // 0045A823 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045A824 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045A832);  // 0045A82C call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A832 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045A836 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045A83D add esp, 0x28
    return Ret(c);  // 0045A840 ret
}

// Scr_StartThread_ent_ent_f_f_PROLOGUE (0045A850): (ent, body, arguments...) a thread functor (vtable 0x7F4A4C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x18u);  // 0045A850 push 0x18
    CallAt(c, R32(0x922928u), 0x0045A858);  // 0045A852 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A858 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A85C add esp, 0x04
    if (c.eax != 0) {  // 0045A861 jz 0x0045A890
        c.edx = R32(c.esp + 0x14u);  // 0045A863 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A867 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A86A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A4Cu);  // 0045A86E mov dword ptr [eax], 0x7F4A4C
        W32(c.eax + 0x8u, c.ecx);  // 0045A874 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A877 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A879 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045A87C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045A880 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045A882 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045A885 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045A889 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045A88B mov [eax+0x14], edx
        goto loc_0045A892;  // 0045A88E jmp 0x0045A892
    }
    c.eax = 0u;  // 0045A890 xor eax, eax
loc_0045A892:
    c.edx = R32(c.esp + 0x4u);  // 0045A892 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A896 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A897 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A89B push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A89C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A8A0 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A8A1 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A8A5 push eax
    Push(c, c.ecx);  // 0045A8A6 push ecx
    Push(c, c.edx);  // 0045A8A7 push edx
    CallAt(c, R32(0x92216Cu), 0x0045A8AE);  // 0045A8A8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A8AE add esp, 0x18
    return Ret(c);  // 0045A8B1 ret
}

// Scr_StartThread_ent_f_f_PROLOGUE (0045A8C0): (ent, body, arguments...) a thread functor (vtable 0x7F4A64) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045A8C0 push 0x14
    CallAt(c, R32(0x922928u), 0x0045A8C8);  // 0045A8C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A8C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A8CC add esp, 0x04
    if (c.eax != 0) {  // 0045A8D1 jz 0x0045A8F7
        c.edx = R32(c.esp + 0x14u);  // 0045A8D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A8D7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A8DA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A64u);  // 0045A8DE mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x8u, c.ecx);  // 0045A8E4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A8E7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A8E9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045A8EC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045A8F0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045A8F2 mov [eax+0x10], edx
        goto loc_0045A8F9;  // 0045A8F5 jmp 0x0045A8F9
    }
    c.eax = 0u;  // 0045A8F7 xor eax, eax
loc_0045A8F9:
    c.edx = R32(c.esp + 0x4u);  // 0045A8F9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A8FD push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A8FE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A902 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A903 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A907 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A908 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A90C push eax
    Push(c, c.ecx);  // 0045A90D push ecx
    Push(c, c.edx);  // 0045A90E push edx
    CallAt(c, R32(0x92216Cu), 0x0045A915);  // 0045A90F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A915 add esp, 0x18
    return Ret(c);  // 0045A918 ret
}

// Scr_StartThread_ent_f_PROLOGUE (0045A920): (ent, body, arguments...) a thread functor (vtable 0x7F4A70) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_f_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045A920 push 0x10
    CallAt(c, R32(0x922928u), 0x0045A928);  // 0045A922 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A928 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A92C add esp, 0x04
    if (c.eax != 0) {  // 0045A931 jz 0x0045A94E
        c.edx = R32(c.esp + 0x14u);  // 0045A933 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A937 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A93A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A70u);  // 0045A93E mov dword ptr [eax], 0x7F4A70
        W32(c.eax + 0x8u, c.ecx);  // 0045A944 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A947 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A949 mov [eax+0x0C], edx
        goto loc_0045A950;  // 0045A94C jmp 0x0045A950
    }
    c.eax = 0u;  // 0045A94E xor eax, eax
loc_0045A950:
    c.edx = R32(c.esp + 0x4u);  // 0045A950 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A954 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A955 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A959 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A95A mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A95E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A95F mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A963 push eax
    Push(c, c.ecx);  // 0045A964 push ecx
    Push(c, c.edx);  // 0045A965 push edx
    CallAt(c, R32(0x92216Cu), 0x0045A96C);  // 0045A966 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A96C add esp, 0x18
    return Ret(c);  // 0045A96F ret
}

// Scr_StartThread_ent_b_b_PROLOGUE (0045A970): (ent, body, arguments...) a thread functor (vtable 0x7F4A7C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_b_b_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045A970 push 0x10
    CallAt(c, R32(0x922928u), 0x0045A978);  // 0045A972 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A978 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A97C add esp, 0x04
    if (c.eax != 0) {  // 0045A981 jz 0x0045A9A7
        c.edx = R32(c.esp + 0x14u);  // 0045A983 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A987 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A98A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A7Cu);  // 0045A98E mov dword ptr [eax], 0x7F4A7C
        W32(c.eax + 0x8u, c.ecx);  // 0045A994 mov [eax+0x08], ecx
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045A997 mov dl, byte ptr [edx]
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0045A999 mov byte ptr [eax+0x0C], dl
        c.edx = R32(c.esp + 0x20u);  // 0045A99C mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045A9A0 mov dl, byte ptr [edx]
        W8(c.eax + 0xDu, uint8_t((c.edx & 0xFF)));  // 0045A9A2 mov byte ptr [eax+0x0D], dl
        goto loc_0045A9A9;  // 0045A9A5 jmp 0x0045A9A9
    }
    c.eax = 0u;  // 0045A9A7 xor eax, eax
loc_0045A9A9:
    c.edx = R32(c.esp + 0x4u);  // 0045A9A9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045A9AD push edx
    c.edx = R32(c.esp + 0xCu);  // 0045A9AE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045A9B2 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045A9B3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045A9B7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045A9B8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045A9BC push eax
    Push(c, c.ecx);  // 0045A9BD push ecx
    Push(c, c.edx);  // 0045A9BE push edx
    CallAt(c, R32(0x92216Cu), 0x0045A9C5);  // 0045A9BF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045A9C5 add esp, 0x18
    return Ret(c);  // 0045A9C8 ret
}

// Scr_StartThread_ent_ent_hash_PROLOGUE (0045A9D0): (ent, body, arguments...) a thread functor (vtable 0x7F4A88) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_hash_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045A9D0 push 0x14
    CallAt(c, R32(0x922928u), 0x0045A9D8);  // 0045A9D2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045A9D8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045A9DC add esp, 0x04
    if (c.eax != 0) {  // 0045A9E1 jz 0x0045AA07
        c.edx = R32(c.esp + 0x14u);  // 0045A9E3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045A9E7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045A9EA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4A88u);  // 0045A9EE mov dword ptr [eax], 0x7F4A88
        W32(c.eax + 0x8u, c.ecx);  // 0045A9F4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045A9F7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045A9F9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045A9FC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045AA00 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045AA02 mov [eax+0x10], edx
        goto loc_0045AA09;  // 0045AA05 jmp 0x0045AA09
    }
    c.eax = 0u;  // 0045AA07 xor eax, eax
loc_0045AA09:
    c.edx = R32(c.esp + 0x4u);  // 0045AA09 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AA0D push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AA0E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AA12 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AA13 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AA17 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AA18 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AA1C push eax
    Push(c, c.ecx);  // 0045AA1D push ecx
    Push(c, c.edx);  // 0045AA1E push edx
    CallAt(c, R32(0x92216Cu), 0x0045AA25);  // 0045AA1F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AA25 add esp, 0x18
    return Ret(c);  // 0045AA28 ret
}

// Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE (0045AA30): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045AA30 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045AA32 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045AA37 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045AA3D push eax
    W32(c.fs_base, c.esp);  // 0045AA3E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045AA45 push ecx
    Push(c, 0x24u);  // 0045AA46 push 0x24
    CallAt(c, R32(0x922928u), 0x0045AA4E);  // 0045AA48 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045AA4E add esp, 0x04
    W32(c.esp, c.eax);  // 0045AA51 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045AA56 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045AA5E jz 0x0045AA91
        c.ecx = R32(c.esp + 0x40u);  // 0045AA60 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0045AA64 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0045AA68 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0045AA69 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0045AA6D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0045AA6E mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0045AA72 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0045AA73 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0045AA77 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0045AA78 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0045AA7C push ecx
        Push(c, c.edx);  // 0045AA7D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0045AA7E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0045AA82 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0045AA86 push ecx
        Push(c, c.edx);  // 0045AA87 push edx
        c.ecx = c.eax;  // 0045AA88 mov ecx, eax
        CallAt(c, 0x004592D0, 0x0045AA8F);  // 0045AA8A call 0x004592D0
        goto loc_0045AA93;  // 0045AA8F jmp 0x0045AA93
    }
    c.eax = 0u;  // 0045AA91 xor eax, eax
loc_0045AA93:
    c.ecx = R32(c.esp + 0x14u);  // 0045AA93 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045AA97 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045AA9B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045AA9C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045AAA0 push eax
    c.eax = R32(c.esp + 0x28u);  // 0045AAA1 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045AAA5 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045AAA6 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045AAAA push eax
    Push(c, c.ecx);  // 0045AAAB push ecx
    Push(c, c.edx);  // 0045AAAC push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045AAAD mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045AABB);  // 0045AAB5 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AABB mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045AABF mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045AAC6 add esp, 0x28
    return Ret(c);  // 0045AAC9 ret
}

// Scr_StartThread_ent_pathnode_PROLOGUE (0045AAD0): (ent, body, arguments...) a thread functor (vtable 0x7F4AAC) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_pathnode_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045AAD0 push 0x10
    CallAt(c, R32(0x922928u), 0x0045AAD8);  // 0045AAD2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AAD8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045AADC add esp, 0x04
    if (c.eax != 0) {  // 0045AAE1 jz 0x0045AAFE
        c.edx = R32(c.esp + 0x14u);  // 0045AAE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045AAE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045AAEA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4AACu);  // 0045AAEE mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x8u, c.ecx);  // 0045AAF4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045AAF7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045AAF9 mov [eax+0x0C], edx
        goto loc_0045AB00;  // 0045AAFC jmp 0x0045AB00
    }
    c.eax = 0u;  // 0045AAFE xor eax, eax
loc_0045AB00:
    c.edx = R32(c.esp + 0x4u);  // 0045AB00 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AB04 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AB05 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AB09 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AB0A mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AB0E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AB0F mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AB13 push eax
    Push(c, c.ecx);  // 0045AB14 push ecx
    Push(c, c.edx);  // 0045AB15 push edx
    CallAt(c, R32(0x92216Cu), 0x0045AB1C);  // 0045AB16 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AB1C add esp, 0x18
    return Ret(c);  // 0045AB1F ret
}

// Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE (0045AB20): (ent, body, arguments...) a thread functor (vtable 0x7F4AB8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x28u);  // 0045AB20 push 0x28
    CallAt(c, R32(0x922928u), 0x0045AB28);  // 0045AB22 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AB28 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045AB2C add esp, 0x04
    if (c.eax != 0) {  // 0045AB31 jz 0x0045AB84
        c.edx = R32(c.esp + 0x14u);  // 0045AB33 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045AB37 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045AB3A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4AB8u);  // 0045AB3E mov dword ptr [eax], 0x7F4AB8
        W32(c.eax + 0x8u, c.ecx);  // 0045AB44 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045AB47 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045AB49 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045AB4C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045AB50 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045AB52 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045AB55 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045AB59 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045AB5B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0045AB5E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045AB62 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045AB64 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045AB67 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045AB6B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0045AB6D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0045AB70 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0045AB74 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0045AB76 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 0045AB79 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 0045AB7D mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 0045AB7F mov [eax+0x24], edx
        goto loc_0045AB86;  // 0045AB82 jmp 0x0045AB86
    }
    c.eax = 0u;  // 0045AB84 xor eax, eax
loc_0045AB86:
    c.edx = R32(c.esp + 0x4u);  // 0045AB86 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AB8A push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AB8B mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AB8F push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AB90 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AB94 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AB95 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AB99 push eax
    Push(c, c.ecx);  // 0045AB9A push ecx
    Push(c, c.edx);  // 0045AB9B push edx
    CallAt(c, R32(0x92216Cu), 0x0045ABA2);  // 0045AB9C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045ABA2 add esp, 0x18
    return Ret(c);  // 0045ABA5 ret
}

// Scr_StartThread_ent_i_i_b_PROLOGUE (0045ABB0): (ent, body, arguments...) a thread functor (vtable 0x7F4AC4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_i_i_b_PROLOGUE(X86Context& c) {
    Push(c, 0x18u);  // 0045ABB0 push 0x18
    CallAt(c, R32(0x922928u), 0x0045ABB8);  // 0045ABB2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045ABB8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045ABBC add esp, 0x04
    if (c.eax != 0) {  // 0045ABC1 jz 0x0045ABF0
        c.edx = R32(c.esp + 0x14u);  // 0045ABC3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045ABC7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045ABCA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4AC4u);  // 0045ABCE mov dword ptr [eax], 0x7F4AC4
        W32(c.eax + 0x8u, c.ecx);  // 0045ABD4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045ABD7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045ABD9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045ABDC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045ABE0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045ABE2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045ABE5 mov edx, [esp+0x24]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045ABE9 mov dl, byte ptr [edx]
        W8(c.eax + 0x14u, uint8_t((c.edx & 0xFF)));  // 0045ABEB mov byte ptr [eax+0x14], dl
        goto loc_0045ABF2;  // 0045ABEE jmp 0x0045ABF2
    }
    c.eax = 0u;  // 0045ABF0 xor eax, eax
loc_0045ABF2:
    c.edx = R32(c.esp + 0x4u);  // 0045ABF2 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045ABF6 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045ABF7 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045ABFB push eax
    c.eax = R32(c.esp + 0x18u);  // 0045ABFC mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AC00 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AC01 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AC05 push eax
    Push(c, c.ecx);  // 0045AC06 push ecx
    Push(c, c.edx);  // 0045AC07 push edx
    CallAt(c, R32(0x92216Cu), 0x0045AC0E);  // 0045AC08 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AC0E add esp, 0x18
    return Ret(c);  // 0045AC11 ret
}

// Scr_StartThread_ent_str_f_PROLOGUE (0045AC20): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_str_f_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045AC20 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045AC22 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045AC27 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045AC2D push eax
    W32(c.fs_base, c.esp);  // 0045AC2E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045AC35 push ecx
    Push(c, 0x14u);  // 0045AC36 push 0x14
    CallAt(c, R32(0x922928u), 0x0045AC3E);  // 0045AC38 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045AC3E add esp, 0x04
    W32(c.esp, c.eax);  // 0045AC41 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045AC46 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045AC4E jz 0x0045AC6D
        c.ecx = R32(c.esp + 0x30u);  // 0045AC50 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045AC54 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045AC58 push ecx
        Push(c, c.edx);  // 0045AC59 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045AC5A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045AC5E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045AC62 push ecx
        Push(c, c.edx);  // 0045AC63 push edx
        c.ecx = c.eax;  // 0045AC64 mov ecx, eax
        CallAt(c, 0x00459440, 0x0045AC6B);  // 0045AC66 call 0x00459440
        goto loc_0045AC6F;  // 0045AC6B jmp 0x0045AC6F
    }
    c.eax = 0u;  // 0045AC6D xor eax, eax
loc_0045AC6F:
    c.ecx = R32(c.esp + 0x14u);  // 0045AC6F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045AC73 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045AC77 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045AC78 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045AC7C push eax
    c.eax = R32(c.esp + 0x28u);  // 0045AC7D mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045AC81 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045AC82 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045AC86 push eax
    Push(c, c.ecx);  // 0045AC87 push ecx
    Push(c, c.edx);  // 0045AC88 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045AC89 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045AC97);  // 0045AC91 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AC97 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045AC9B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045ACA2 add esp, 0x28
    return Ret(c);  // 0045ACA5 ret
}

// Scr_BeginThread_ent_b_PROLOGUE (0045ACB0): (ent, body, arguments...) a thread functor (vtable 0x7F4ADC) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_BeginThread_ent_b_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045ACB0 push 0x10
    CallAt(c, R32(0x922928u), 0x0045ACB8);  // 0045ACB2 call [0x00922928]
    c.ecx = R32(c.esp + 0x20u);  // 0045ACB8 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 0045ACBC add esp, 0x04
    if (c.eax != 0) {  // 0045ACC1 jz 0x0045ACDE
        c.edx = R32(c.esp + 0x18u);  // 0045ACC3 mov edx, [esp+0x18]
        W32(c.eax + 0x4u, c.edx);  // 0045ACC7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x20u);  // 0045ACCA mov edx, [esp+0x20]
        W32(c.eax, 0x7F4ADCu);  // 0045ACCE mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x8u, c.ecx);  // 0045ACD4 mov [eax+0x08], ecx
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045ACD7 mov dl, byte ptr [edx]
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0045ACD9 mov byte ptr [eax+0x0C], dl
        goto loc_0045ACE0;  // 0045ACDC jmp 0x0045ACE0
    }
    c.eax = 0u;  // 0045ACDE xor eax, eax
loc_0045ACE0:
    c.edx = R32(c.esp + 0x10u);  // 0045ACE0 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0045ACE4 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045ACE5 mov eax, [esp+0x18]
    Push(c, c.eax);  // 0045ACE9 push eax
    c.eax = R32(c.esp + 0x14u);  // 0045ACEA mov eax, [esp+0x14]
    Push(c, c.edx);  // 0045ACEE push edx
    c.edx = R32(c.esp + 0x10u);  // 0045ACEF mov edx, [esp+0x10]
    Push(c, c.ecx);  // 0045ACF3 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045ACF4 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045ACF8 push eax
    Push(c, c.ecx);  // 0045ACF9 push ecx
    Push(c, c.edx);  // 0045ACFA push edx
    CallAt(c, R32(0x922170u), 0x0045AD01);  // 0045ACFB call [0x00922170]
    c.esp = c.esp + 0x1Cu;  // 0045AD01 add esp, 0x1C
    return Ret(c);  // 0045AD04 ret
}

// Scr_StartThread_ent_vec_f_hash_PROLOGUE (0045AD10): (ent, body, arguments...) a thread functor (vtable 0x7F4AE8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_f_hash_PROLOGUE(X86Context& c) {
    Push(c, 0x20u);  // 0045AD10 push 0x20
    CallAt(c, R32(0x922928u), 0x0045AD18);  // 0045AD12 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AD18 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045AD1C add esp, 0x04
    if (c.eax != 0) {  // 0045AD21 jz 0x0045AD62
        c.edx = R32(c.esp + 0x14u);  // 0045AD23 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045AD27 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045AD2A push esi
        c.esi = R32(c.esp + 0x20u);  // 0045AD2B mov esi, [esp+0x20]
        W32(c.eax, 0x7F4AE8u);  // 0045AD2F mov dword ptr [eax], 0x7F4AE8
        W32(c.eax + 0x8u, c.ecx);  // 0045AD35 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045AD38 push edi
        c.edi = R32(c.esi);  // 0045AD39 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045AD3B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045AD3E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045AD40 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045AD43 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045AD46 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045AD49 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0045AD4C mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045AD50 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045AD52 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045AD55 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045AD59 mov edx, [edx]
        c.edi = Pop(c);  // 0045AD5B pop edi
        W32(c.eax + 0x1Cu, c.edx);  // 0045AD5C mov [eax+0x1C], edx
        c.esi = Pop(c);  // 0045AD5F pop esi
        goto loc_0045AD64;  // 0045AD60 jmp 0x0045AD64
    }
    c.eax = 0u;  // 0045AD62 xor eax, eax
loc_0045AD64:
    c.edx = R32(c.esp + 0x4u);  // 0045AD64 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AD68 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AD69 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AD6D push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AD6E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AD72 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AD73 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AD77 push eax
    Push(c, c.ecx);  // 0045AD78 push ecx
    Push(c, c.edx);  // 0045AD79 push edx
    CallAt(c, R32(0x92216Cu), 0x0045AD80);  // 0045AD7A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AD80 add esp, 0x18
    return Ret(c);  // 0045AD83 ret
}

// Scr_StartThread_ent_ent_i_PROLOGUE (0045AD90): (ent, body, arguments...) a thread functor (vtable 0x7F4AF4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_i_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045AD90 push 0x14
    CallAt(c, R32(0x922928u), 0x0045AD98);  // 0045AD92 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AD98 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045AD9C add esp, 0x04
    if (c.eax != 0) {  // 0045ADA1 jz 0x0045ADC7
        c.edx = R32(c.esp + 0x14u);  // 0045ADA3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045ADA7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045ADAA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4AF4u);  // 0045ADAE mov dword ptr [eax], 0x7F4AF4
        W32(c.eax + 0x8u, c.ecx);  // 0045ADB4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045ADB7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045ADB9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045ADBC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045ADC0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045ADC2 mov [eax+0x10], edx
        goto loc_0045ADC9;  // 0045ADC5 jmp 0x0045ADC9
    }
    c.eax = 0u;  // 0045ADC7 xor eax, eax
loc_0045ADC9:
    c.edx = R32(c.esp + 0x4u);  // 0045ADC9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045ADCD push edx
    c.edx = R32(c.esp + 0xCu);  // 0045ADCE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045ADD2 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045ADD3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045ADD7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045ADD8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045ADDC push eax
    Push(c, c.ecx);  // 0045ADDD push ecx
    Push(c, c.edx);  // 0045ADDE push edx
    CallAt(c, R32(0x92216Cu), 0x0045ADE5);  // 0045ADDF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045ADE5 add esp, 0x18
    return Ret(c);  // 0045ADE8 ret
}

// Scr_StartThread_ent_hash_PROLOGUE (0045ADF0): (ent, body, arguments...) a thread functor (vtable 0x7F4B00) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_hash_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045ADF0 push 0x10
    CallAt(c, R32(0x922928u), 0x0045ADF8);  // 0045ADF2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045ADF8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045ADFC add esp, 0x04
    if (c.eax != 0) {  // 0045AE01 jz 0x0045AE1E
        c.edx = R32(c.esp + 0x14u);  // 0045AE03 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045AE07 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045AE0A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4B00u);  // 0045AE0E mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x8u, c.ecx);  // 0045AE14 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045AE17 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045AE19 mov [eax+0x0C], edx
        goto loc_0045AE20;  // 0045AE1C jmp 0x0045AE20
    }
    c.eax = 0u;  // 0045AE1E xor eax, eax
loc_0045AE20:
    c.edx = R32(c.esp + 0x4u);  // 0045AE20 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AE24 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AE25 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AE29 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AE2A mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AE2E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AE2F mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AE33 push eax
    Push(c, c.ecx);  // 0045AE34 push ecx
    Push(c, c.edx);  // 0045AE35 push edx
    CallAt(c, R32(0x92216Cu), 0x0045AE3C);  // 0045AE36 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AE3C add esp, 0x18
    return Ret(c);  // 0045AE3F ret
}

// Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE (0045AE40): (ent, body, arguments...) a thread functor (vtable 0x7F4B18) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE(X86Context& c) {
    Push(c, 0x28u);  // 0045AE40 push 0x28
    CallAt(c, R32(0x922928u), 0x0045AE48);  // 0045AE42 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AE48 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045AE4C add esp, 0x04
    if (c.eax != 0) {  // 0045AE51 jz 0x0045AEA4
        c.edx = R32(c.esp + 0x14u);  // 0045AE53 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045AE57 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045AE5A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4B18u);  // 0045AE5E mov dword ptr [eax], 0x7F4B18
        W32(c.eax + 0x8u, c.ecx);  // 0045AE64 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045AE67 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045AE69 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045AE6C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045AE70 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045AE72 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045AE75 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045AE79 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045AE7B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0045AE7E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045AE82 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045AE84 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045AE87 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045AE8B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0045AE8D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0045AE90 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0045AE94 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0045AE96 mov [eax+0x20], edx
        c.edx = R32(c.esp + 0x34u);  // 0045AE99 mov edx, [esp+0x34]
        c.edx = R32(c.edx);  // 0045AE9D mov edx, [edx]
        W32(c.eax + 0x24u, c.edx);  // 0045AE9F mov [eax+0x24], edx
        goto loc_0045AEA6;  // 0045AEA2 jmp 0x0045AEA6
    }
    c.eax = 0u;  // 0045AEA4 xor eax, eax
loc_0045AEA6:
    c.edx = R32(c.esp + 0x4u);  // 0045AEA6 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AEAA push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AEAB mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AEAF push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AEB0 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AEB4 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AEB5 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AEB9 push eax
    Push(c, c.ecx);  // 0045AEBA push ecx
    Push(c, c.edx);  // 0045AEBB push edx
    CallAt(c, R32(0x92216Cu), 0x0045AEC2);  // 0045AEBC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AEC2 add esp, 0x18
    return Ret(c);  // 0045AEC5 ret
}

// Scr_StartThread_ent_pathnode_vec_hash_PROLOGUE (0045AED0): (ent, body, arguments...) a thread functor (vtable 0x7F4B24) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_pathnode_vec_hash_PROLOGUE(X86Context& c) {
    Push(c, 0x20u);  // 0045AED0 push 0x20
    CallAt(c, R32(0x922928u), 0x0045AED8);  // 0045AED2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AED8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045AEDC add esp, 0x04
    if (c.eax != 0) {  // 0045AEE1 jz 0x0045AF22
        c.edx = R32(c.esp + 0x14u);  // 0045AEE3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045AEE7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045AEEA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4B24u);  // 0045AEEE mov dword ptr [eax], 0x7F4B24
        W32(c.eax + 0x8u, c.ecx);  // 0045AEF4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045AEF7 mov edx, [edx]
        Push(c, c.esi);  // 0045AEF9 push esi
        c.esi = R32(c.esp + 0x24u);  // 0045AEFA mov esi, [esp+0x24]
        W32(c.eax + 0xCu, c.edx);  // 0045AEFE mov [eax+0x0C], edx
        Push(c, c.edi);  // 0045AF01 push edi
        c.edi = R32(c.esi);  // 0045AF02 mov edi, [esi]
        c.edx = c.eax + 0x10u;  // 0045AF04 lea edx, [eax+0x10]
        W32(c.edx, c.edi);  // 0045AF07 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045AF09 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045AF0C mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045AF0F mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045AF12 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x2Cu);  // 0045AF15 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045AF19 mov edx, [edx]
        c.edi = Pop(c);  // 0045AF1B pop edi
        W32(c.eax + 0x1Cu, c.edx);  // 0045AF1C mov [eax+0x1C], edx
        c.esi = Pop(c);  // 0045AF1F pop esi
        goto loc_0045AF24;  // 0045AF20 jmp 0x0045AF24
    }
    c.eax = 0u;  // 0045AF22 xor eax, eax
loc_0045AF24:
    c.edx = R32(c.esp + 0x4u);  // 0045AF24 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045AF28 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045AF29 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045AF2D push eax
    c.eax = R32(c.esp + 0x18u);  // 0045AF2E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045AF32 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045AF33 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045AF37 push eax
    Push(c, c.ecx);  // 0045AF38 push ecx
    Push(c, c.edx);  // 0045AF39 push edx
    CallAt(c, R32(0x92216Cu), 0x0045AF40);  // 0045AF3A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045AF40 add esp, 0x18
    return Ret(c);  // 0045AF43 ret
}

// Scr_StartThread_ent_str_str_i_str_str_PROLOGUE (0045AF50): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_str_str_i_str_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045AF50 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045AF52 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045AF57 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045AF5D push eax
    W32(c.fs_base, c.esp);  // 0045AF5E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045AF65 push ecx
    Push(c, 0x20u);  // 0045AF66 push 0x20
    CallAt(c, R32(0x922928u), 0x0045AF6E);  // 0045AF68 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045AF6E add esp, 0x04
    W32(c.esp, c.eax);  // 0045AF71 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045AF76 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045AF7E jz 0x0045AFAC
        c.ecx = R32(c.esp + 0x3Cu);  // 0045AF80 mov ecx, [esp+0x3C]
        c.edx = R32(c.esp + 0x38u);  // 0045AF84 mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0045AF88 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0045AF89 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0045AF8D push edx
        c.edx = R32(c.esp + 0x38u);  // 0045AF8E mov edx, [esp+0x38]
        Push(c, c.ecx);  // 0045AF92 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0045AF93 mov ecx, [esp+0x38]
        Push(c, c.edx);  // 0045AF97 push edx
        Push(c, c.ecx);  // 0045AF98 push ecx
        c.ecx = R32(c.esp + 0x38u);  // 0045AF99 mov ecx, [esp+0x38]
        c.edx = c.esp + 0x3Cu;  // 0045AF9D lea edx, [esp+0x3C]
        Push(c, c.edx);  // 0045AFA1 push edx
        Push(c, c.ecx);  // 0045AFA2 push ecx
        c.ecx = c.eax;  // 0045AFA3 mov ecx, eax
        CallAt(c, 0x00459680, 0x0045AFAA);  // 0045AFA5 call 0x00459680
        goto loc_0045AFAE;  // 0045AFAA jmp 0x0045AFAE
    }
    c.eax = 0u;  // 0045AFAC xor eax, eax
loc_0045AFAE:
    c.edx = R32(c.esp + 0x14u);  // 0045AFAE mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045AFB2 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045AFB6 push edx
    c.edx = R32(c.esp + 0x20u);  // 0045AFB7 mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045AFBB push eax
    c.eax = R32(c.esp + 0x30u);  // 0045AFBC mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045AFC0 push eax
    c.eax = R32(c.esp + 0x24u);  // 0045AFC1 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045AFC5 push ecx
    Push(c, c.edx);  // 0045AFC6 push edx
    Push(c, c.eax);  // 0045AFC7 push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045AFC8 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045AFD6);  // 0045AFD0 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045AFD6 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045AFDA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045AFE1 add esp, 0x28
    return Ret(c);  // 0045AFE4 ret
}

// Scr_StartThread_ent_str_str_PROLOGUE (0045AFF0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_str_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045AFF0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045AFF2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045AFF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045AFFD push eax
    W32(c.fs_base, c.esp);  // 0045AFFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B005 push ecx
    Push(c, 0x14u);  // 0045B006 push 0x14
    CallAt(c, R32(0x922928u), 0x0045B00E);  // 0045B008 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B00E add esp, 0x04
    W32(c.esp, c.eax);  // 0045B011 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B016 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B01E jz 0x0045B03D
        c.ecx = R32(c.esp + 0x30u);  // 0045B020 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045B024 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045B028 push ecx
        Push(c, c.edx);  // 0045B029 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B02A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045B02E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045B032 push ecx
        Push(c, c.edx);  // 0045B033 push edx
        c.ecx = c.eax;  // 0045B034 mov ecx, eax
        CallAt(c, 0x004597C0, 0x0045B03B);  // 0045B036 call 0x004597C0
        goto loc_0045B03F;  // 0045B03B jmp 0x0045B03F
    }
    c.eax = 0u;  // 0045B03D xor eax, eax
loc_0045B03F:
    c.ecx = R32(c.esp + 0x14u);  // 0045B03F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045B043 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045B047 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045B048 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045B04C push eax
    c.eax = R32(c.esp + 0x28u);  // 0045B04D mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045B051 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045B052 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045B056 push eax
    Push(c, c.ecx);  // 0045B057 push ecx
    Push(c, c.edx);  // 0045B058 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B059 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B067);  // 0045B061 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B067 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B06B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B072 add esp, 0x28
    return Ret(c);  // 0045B075 ret
}

// Scr_StartThread_ent_vec_f_f_b_PROLOGUE (0045B080): (ent, body, arguments...) a thread functor (vtable 0x7F4B48) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_f_f_b_PROLOGUE(X86Context& c) {
    Push(c, 0x24u);  // 0045B080 push 0x24
    CallAt(c, R32(0x922928u), 0x0045B088);  // 0045B082 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B088 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B08C add esp, 0x04
    if (c.eax != 0) {  // 0045B091 jz 0x0045B0DB
        c.edx = R32(c.esp + 0x14u);  // 0045B093 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B097 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045B09A push esi
        c.esi = R32(c.esp + 0x20u);  // 0045B09B mov esi, [esp+0x20]
        W32(c.eax, 0x7F4B48u);  // 0045B09F mov dword ptr [eax], 0x7F4B48
        W32(c.eax + 0x8u, c.ecx);  // 0045B0A5 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045B0A8 push edi
        c.edi = R32(c.esi);  // 0045B0A9 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045B0AB lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045B0AE mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B0B0 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B0B3 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B0B6 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045B0B9 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0045B0BC mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045B0C0 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045B0C2 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B0C5 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045B0C9 mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0045B0CB mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0045B0CE mov edx, [esp+0x30]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045B0D2 mov dl, byte ptr [edx]
        c.edi = Pop(c);  // 0045B0D4 pop edi
        W8(c.eax + 0x20u, uint8_t((c.edx & 0xFF)));  // 0045B0D5 mov byte ptr [eax+0x20], dl
        c.esi = Pop(c);  // 0045B0D8 pop esi
        goto loc_0045B0DD;  // 0045B0D9 jmp 0x0045B0DD
    }
    c.eax = 0u;  // 0045B0DB xor eax, eax
loc_0045B0DD:
    c.edx = R32(c.esp + 0x4u);  // 0045B0DD mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B0E1 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B0E2 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B0E6 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B0E7 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B0EB push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B0EC mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B0F0 push eax
    Push(c, c.ecx);  // 0045B0F1 push ecx
    Push(c, c.edx);  // 0045B0F2 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B0F9);  // 0045B0F3 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B0F9 add esp, 0x18
    return Ret(c);  // 0045B0FC ret
}

// Scr_StartThread_ent_vec_f_str_f_PROLOGUE (0045B100): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_f_str_f_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B100 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B102 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B107 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B10D push eax
    W32(c.fs_base, c.esp);  // 0045B10E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B115 push ecx
    Push(c, 0x24u);  // 0045B116 push 0x24
    CallAt(c, R32(0x922928u), 0x0045B11E);  // 0045B118 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B11E add esp, 0x04
    W32(c.esp, c.eax);  // 0045B121 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B126 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B12E jz 0x0045B157
        c.ecx = R32(c.esp + 0x38u);  // 0045B130 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0045B134 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045B138 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0045B139 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0045B13D push edx
        c.edx = R32(c.esp + 0x34u);  // 0045B13E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045B142 push ecx
        Push(c, c.edx);  // 0045B143 push edx
        c.edx = R32(c.esp + 0x34u);  // 0045B144 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0045B148 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0045B14C push ecx
        Push(c, c.edx);  // 0045B14D push edx
        c.ecx = c.eax;  // 0045B14E mov ecx, eax
        CallAt(c, 0x004598E0, 0x0045B155);  // 0045B150 call 0x004598E0
        goto loc_0045B159;  // 0045B155 jmp 0x0045B159
    }
    c.eax = 0u;  // 0045B157 xor eax, eax
loc_0045B159:
    c.ecx = R32(c.esp + 0x14u);  // 0045B159 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045B15D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045B161 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045B162 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045B166 push eax
    c.eax = R32(c.esp + 0x28u);  // 0045B167 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045B16B push edx
    c.edx = R32(c.esp + 0x24u);  // 0045B16C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045B170 push eax
    Push(c, c.ecx);  // 0045B171 push ecx
    Push(c, c.edx);  // 0045B172 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B173 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B181);  // 0045B17B call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B181 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B185 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B18C add esp, 0x28
    return Ret(c);  // 0045B18F ret
}

// Scr_StartThread_ent_str_f_f_PROLOGUE (0045B190): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_str_f_f_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B190 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B192 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B19D push eax
    W32(c.fs_base, c.esp);  // 0045B19E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B1A5 push ecx
    Push(c, 0x18u);  // 0045B1A6 push 0x18
    CallAt(c, R32(0x922928u), 0x0045B1AE);  // 0045B1A8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B1AE add esp, 0x04
    W32(c.esp, c.eax);  // 0045B1B1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B1B6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B1BE jz 0x0045B1E2
        c.ecx = R32(c.esp + 0x34u);  // 0045B1C0 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0045B1C4 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0045B1C8 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045B1C9 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0045B1CD push edx
        Push(c, c.ecx);  // 0045B1CE push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045B1CF mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0045B1D3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0045B1D7 push edx
        Push(c, c.ecx);  // 0045B1D8 push ecx
        c.ecx = c.eax;  // 0045B1D9 mov ecx, eax
        CallAt(c, 0x004599C0, 0x0045B1E0);  // 0045B1DB call 0x004599C0
        goto loc_0045B1E4;  // 0045B1E0 jmp 0x0045B1E4
    }
    c.eax = 0u;  // 0045B1E2 xor eax, eax
loc_0045B1E4:
    c.edx = R32(c.esp + 0x14u);  // 0045B1E4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045B1E8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045B1EC push edx
    c.edx = R32(c.esp + 0x20u);  // 0045B1ED mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045B1F1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0045B1F2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045B1F6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0045B1F7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045B1FB push ecx
    Push(c, c.edx);  // 0045B1FC push edx
    Push(c, c.eax);  // 0045B1FD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B1FE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B20C);  // 0045B206 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B20C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B210 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B217 add esp, 0x28
    return Ret(c);  // 0045B21A ret
}

// Scr_StartThread_ent_vec_f_str_PROLOGUE (0045B220): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_f_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B220 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B222 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B227 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B22D push eax
    W32(c.fs_base, c.esp);  // 0045B22E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B235 push ecx
    Push(c, 0x20u);  // 0045B236 push 0x20
    CallAt(c, R32(0x922928u), 0x0045B23E);  // 0045B238 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B23E add esp, 0x04
    W32(c.esp, c.eax);  // 0045B241 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B246 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B24E jz 0x0045B272
        c.ecx = R32(c.esp + 0x34u);  // 0045B250 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0045B254 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0045B258 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045B259 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0045B25D push edx
        Push(c, c.ecx);  // 0045B25E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045B25F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0045B263 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0045B267 push edx
        Push(c, c.ecx);  // 0045B268 push ecx
        c.ecx = c.eax;  // 0045B269 mov ecx, eax
        CallAt(c, 0x00459A70, 0x0045B270);  // 0045B26B call 0x00459A70
        goto loc_0045B274;  // 0045B270 jmp 0x0045B274
    }
    c.eax = 0u;  // 0045B272 xor eax, eax
loc_0045B274:
    c.edx = R32(c.esp + 0x14u);  // 0045B274 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045B278 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045B27C push edx
    c.edx = R32(c.esp + 0x20u);  // 0045B27D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045B281 push eax
    c.eax = R32(c.esp + 0x30u);  // 0045B282 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045B286 push eax
    c.eax = R32(c.esp + 0x24u);  // 0045B287 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045B28B push ecx
    Push(c, c.edx);  // 0045B28C push edx
    Push(c, c.eax);  // 0045B28D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B28E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B29C);  // 0045B296 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B29C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B2A0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B2A7 add esp, 0x28
    return Ret(c);  // 0045B2AA ret
}

// Scr_StartThread_ent_hash_i_PROLOGUE (0045B350): (ent, body, arguments...) a thread functor (vtable 0x7F4B90) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_hash_i_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045B350 push 0x14
    CallAt(c, R32(0x922928u), 0x0045B358);  // 0045B352 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B358 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B35C add esp, 0x04
    if (c.eax != 0) {  // 0045B361 jz 0x0045B387
        c.edx = R32(c.esp + 0x14u);  // 0045B363 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B367 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045B36A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4B90u);  // 0045B36E mov dword ptr [eax], 0x7F4B90
        W32(c.eax + 0x8u, c.ecx);  // 0045B374 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045B377 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045B379 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045B37C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045B380 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045B382 mov [eax+0x10], edx
        goto loc_0045B389;  // 0045B385 jmp 0x0045B389
    }
    c.eax = 0u;  // 0045B387 xor eax, eax
loc_0045B389:
    c.edx = R32(c.esp + 0x4u);  // 0045B389 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B38D push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B38E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B392 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B393 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B397 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B398 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B39C push eax
    Push(c, c.ecx);  // 0045B39D push ecx
    Push(c, c.edx);  // 0045B39E push edx
    CallAt(c, R32(0x92216Cu), 0x0045B3A5);  // 0045B39F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B3A5 add esp, 0x18
    return Ret(c);  // 0045B3A8 ret
}

// Scr_StartThread_ent_ent_str_PROLOGUE (0045B3B0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B3B0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B3B2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B3B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B3BD push eax
    W32(c.fs_base, c.esp);  // 0045B3BE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B3C5 push ecx
    Push(c, 0x14u);  // 0045B3C6 push 0x14
    CallAt(c, R32(0x922928u), 0x0045B3CE);  // 0045B3C8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B3CE add esp, 0x04
    W32(c.esp, c.eax);  // 0045B3D1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B3D6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B3DE jz 0x0045B3FD
        c.ecx = R32(c.esp + 0x30u);  // 0045B3E0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045B3E4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045B3E8 push ecx
        Push(c, c.edx);  // 0045B3E9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B3EA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045B3EE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045B3F2 push ecx
        Push(c, c.edx);  // 0045B3F3 push edx
        c.ecx = c.eax;  // 0045B3F4 mov ecx, eax
        CallAt(c, 0x00459B70, 0x0045B3FB);  // 0045B3F6 call 0x00459B70
        goto loc_0045B3FF;  // 0045B3FB jmp 0x0045B3FF
    }
    c.eax = 0u;  // 0045B3FD xor eax, eax
loc_0045B3FF:
    c.ecx = R32(c.esp + 0x14u);  // 0045B3FF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045B403 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045B407 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045B408 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045B40C push eax
    c.eax = R32(c.esp + 0x28u);  // 0045B40D mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045B411 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045B412 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045B416 push eax
    Push(c, c.ecx);  // 0045B417 push ecx
    Push(c, c.edx);  // 0045B418 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B419 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B427);  // 0045B421 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B427 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B42B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B432 add esp, 0x28
    return Ret(c);  // 0045B435 ret
}

// Scr_StartThread_ent_vec_f_f_PROLOGUE (0045B440): (ent, body, arguments...) a thread functor (vtable 0x7F4BA8) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x20u);  // 0045B440 push 0x20
    CallAt(c, R32(0x922928u), 0x0045B448);  // 0045B442 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B448 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B44C add esp, 0x04
    if (c.eax != 0) {  // 0045B451 jz 0x0045B492
        c.edx = R32(c.esp + 0x14u);  // 0045B453 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B457 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045B45A push esi
        c.esi = R32(c.esp + 0x20u);  // 0045B45B mov esi, [esp+0x20]
        W32(c.eax, 0x7F4BA8u);  // 0045B45F mov dword ptr [eax], 0x7F4BA8
        W32(c.eax + 0x8u, c.ecx);  // 0045B465 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045B468 push edi
        c.edi = R32(c.esi);  // 0045B469 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045B46B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045B46E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B470 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B473 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B476 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045B479 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0045B47C mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045B480 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045B482 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B485 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045B489 mov edx, [edx]
        c.edi = Pop(c);  // 0045B48B pop edi
        W32(c.eax + 0x1Cu, c.edx);  // 0045B48C mov [eax+0x1C], edx
        c.esi = Pop(c);  // 0045B48F pop esi
        goto loc_0045B494;  // 0045B490 jmp 0x0045B494
    }
    c.eax = 0u;  // 0045B492 xor eax, eax
loc_0045B494:
    c.edx = R32(c.esp + 0x4u);  // 0045B494 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B498 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B499 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B49D push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B49E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B4A2 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B4A3 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B4A7 push eax
    Push(c, c.ecx);  // 0045B4A8 push ecx
    Push(c, c.edx);  // 0045B4A9 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B4B0);  // 0045B4AA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B4B0 add esp, 0x18
    return Ret(c);  // 0045B4B3 ret
}

// Scr_StartThread_ent_i_f_i_PROLOGUE (0045B4C0): (ent, body, arguments...) a thread functor (vtable 0x7F4BC0) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_i_f_i_PROLOGUE(X86Context& c) {
    Push(c, 0x18u);  // 0045B4C0 push 0x18
    CallAt(c, R32(0x922928u), 0x0045B4C8);  // 0045B4C2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B4C8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B4CC add esp, 0x04
    if (c.eax != 0) {  // 0045B4D1 jz 0x0045B500
        c.edx = R32(c.esp + 0x14u);  // 0045B4D3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B4D7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045B4DA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BC0u);  // 0045B4DE mov dword ptr [eax], 0x7F4BC0
        W32(c.eax + 0x8u, c.ecx);  // 0045B4E4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045B4E7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045B4E9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045B4EC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045B4F0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045B4F2 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045B4F5 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045B4F9 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045B4FB mov [eax+0x14], edx
        goto loc_0045B502;  // 0045B4FE jmp 0x0045B502
    }
    c.eax = 0u;  // 0045B500 xor eax, eax
loc_0045B502:
    c.edx = R32(c.esp + 0x4u);  // 0045B502 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B506 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B507 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B50B push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B50C mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B510 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B511 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B515 push eax
    Push(c, c.ecx);  // 0045B516 push ecx
    Push(c, c.edx);  // 0045B517 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B51E);  // 0045B518 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B51E add esp, 0x18
    return Ret(c);  // 0045B521 ret
}

// Scr_StartThread_ent_ent_f_PROLOGUE (0045B530): (ent, body, arguments...) a thread functor (vtable 0x7F4BCC) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_f_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045B530 push 0x14
    CallAt(c, R32(0x922928u), 0x0045B538);  // 0045B532 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B538 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B53C add esp, 0x04
    if (c.eax != 0) {  // 0045B541 jz 0x0045B567
        c.edx = R32(c.esp + 0x14u);  // 0045B543 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B547 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045B54A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BCCu);  // 0045B54E mov dword ptr [eax], 0x7F4BCC
        W32(c.eax + 0x8u, c.ecx);  // 0045B554 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045B557 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045B559 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045B55C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045B560 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045B562 mov [eax+0x10], edx
        goto loc_0045B569;  // 0045B565 jmp 0x0045B569
    }
    c.eax = 0u;  // 0045B567 xor eax, eax
loc_0045B569:
    c.edx = R32(c.esp + 0x4u);  // 0045B569 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B56D push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B56E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B572 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B573 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B577 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B578 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B57C push eax
    Push(c, c.ecx);  // 0045B57D push ecx
    Push(c, c.edx);  // 0045B57E push edx
    CallAt(c, R32(0x92216Cu), 0x0045B585);  // 0045B57F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B585 add esp, 0x18
    return Ret(c);  // 0045B588 ret
}

// Scr_StartThread_ent_f_b_PROLOGUE (0045B590): (ent, body, arguments...) a thread functor (vtable 0x7F4BE4) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_f_b_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045B590 push 0x14
    CallAt(c, R32(0x922928u), 0x0045B598);  // 0045B592 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B598 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B59C add esp, 0x04
    if (c.eax != 0) {  // 0045B5A1 jz 0x0045B5C7
        c.edx = R32(c.esp + 0x14u);  // 0045B5A3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B5A7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045B5AA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4BE4u);  // 0045B5AE mov dword ptr [eax], 0x7F4BE4
        W32(c.eax + 0x8u, c.ecx);  // 0045B5B4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045B5B7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045B5B9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045B5BC mov edx, [esp+0x20]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045B5C0 mov dl, byte ptr [edx]
        W8(c.eax + 0x10u, uint8_t((c.edx & 0xFF)));  // 0045B5C2 mov byte ptr [eax+0x10], dl
        goto loc_0045B5C9;  // 0045B5C5 jmp 0x0045B5C9
    }
    c.eax = 0u;  // 0045B5C7 xor eax, eax
loc_0045B5C9:
    c.edx = R32(c.esp + 0x4u);  // 0045B5C9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B5CD push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B5CE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B5D2 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B5D3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B5D7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B5D8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B5DC push eax
    Push(c, c.ecx);  // 0045B5DD push ecx
    Push(c, c.edx);  // 0045B5DE push edx
    CallAt(c, R32(0x92216Cu), 0x0045B5E5);  // 0045B5DF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B5E5 add esp, 0x18
    return Ret(c);  // 0045B5E8 ret
}

// Scr_StartThread_ent_vec_f_b_PROLOGUE (0045B5F0): (ent, body, arguments...) a thread functor (vtable 0x7F4C08) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_f_b_PROLOGUE(X86Context& c) {
    Push(c, 0x20u);  // 0045B5F0 push 0x20
    CallAt(c, R32(0x922928u), 0x0045B5F8);  // 0045B5F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B5F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B5FC add esp, 0x04
    if (c.eax != 0) {  // 0045B601 jz 0x0045B642
        c.edx = R32(c.esp + 0x14u);  // 0045B603 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B607 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045B60A push esi
        c.esi = R32(c.esp + 0x20u);  // 0045B60B mov esi, [esp+0x20]
        W32(c.eax, 0x7F4C08u);  // 0045B60F mov dword ptr [eax], 0x7F4C08
        W32(c.eax + 0x8u, c.ecx);  // 0045B615 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045B618 push edi
        c.edi = R32(c.esi);  // 0045B619 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045B61B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045B61E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B620 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B623 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B626 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045B629 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0045B62C mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045B630 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045B632 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B635 mov edx, [esp+0x2C]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045B639 mov dl, byte ptr [edx]
        c.edi = Pop(c);  // 0045B63B pop edi
        W8(c.eax + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 0045B63C mov byte ptr [eax+0x1C], dl
        c.esi = Pop(c);  // 0045B63F pop esi
        goto loc_0045B644;  // 0045B640 jmp 0x0045B644
    }
    c.eax = 0u;  // 0045B642 xor eax, eax
loc_0045B644:
    c.edx = R32(c.esp + 0x4u);  // 0045B644 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B648 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B649 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B64D push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B64E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B652 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B653 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B657 push eax
    Push(c, c.ecx);  // 0045B658 push ecx
    Push(c, c.edx);  // 0045B659 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B660);  // 0045B65A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B660 add esp, 0x18
    return Ret(c);  // 0045B663 ret
}

// Scr_StartThread_ent_vec_vec_f_PROLOGUE (0045B670): (ent, body, arguments...) a thread functor (vtable 0x7F4C14) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_vec_f_PROLOGUE(X86Context& c) {
    Push(c, 0x28u);  // 0045B670 push 0x28
    CallAt(c, R32(0x922928u), 0x0045B678);  // 0045B672 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B678 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B67C add esp, 0x04
    if (c.eax != 0) {  // 0045B681 jz 0x0045B6D0
        c.edx = R32(c.esp + 0x14u);  // 0045B683 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B687 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045B68A push esi
        c.esi = R32(c.esp + 0x20u);  // 0045B68B mov esi, [esp+0x20]
        W32(c.eax, 0x7F4C14u);  // 0045B68F mov dword ptr [eax], 0x7F4C14
        W32(c.eax + 0x8u, c.ecx);  // 0045B695 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045B698 push edi
        c.edi = R32(c.esi);  // 0045B699 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045B69B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045B69E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B6A0 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B6A3 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B6A6 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045B6A9 mov [edx+0x08], esi
        c.esi = R32(c.esp + 0x28u);  // 0045B6AC mov esi, [esp+0x28]
        c.edi = R32(c.esi);  // 0045B6B0 mov edi, [esi]
        c.edx = c.eax + 0x18u;  // 0045B6B2 lea edx, [eax+0x18]
        W32(c.edx, c.edi);  // 0045B6B5 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B6B7 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B6BA mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B6BD mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045B6C0 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x2Cu);  // 0045B6C3 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045B6C7 mov edx, [edx]
        c.edi = Pop(c);  // 0045B6C9 pop edi
        W32(c.eax + 0x24u, c.edx);  // 0045B6CA mov [eax+0x24], edx
        c.esi = Pop(c);  // 0045B6CD pop esi
        goto loc_0045B6D2;  // 0045B6CE jmp 0x0045B6D2
    }
    c.eax = 0u;  // 0045B6D0 xor eax, eax
loc_0045B6D2:
    c.edx = R32(c.esp + 0x4u);  // 0045B6D2 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B6D6 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B6D7 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B6DB push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B6DC mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B6E0 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B6E1 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B6E5 push eax
    Push(c, c.ecx);  // 0045B6E6 push ecx
    Push(c, c.edx);  // 0045B6E7 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B6EE);  // 0045B6E8 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B6EE add esp, 0x18
    return Ret(c);  // 0045B6F1 ret
}

// Scr_StartThread_ent_vec_vec_PROLOGUE (0045B700): (ent, body, arguments...) a thread functor (vtable 0x7F4C20) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_vec_PROLOGUE(X86Context& c) {
    Push(c, 0x24u);  // 0045B700 push 0x24
    CallAt(c, R32(0x922928u), 0x0045B708);  // 0045B702 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B708 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B70C add esp, 0x04
    if (c.eax != 0) {  // 0045B711 jz 0x0045B757
        c.edx = R32(c.esp + 0x14u);  // 0045B713 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B717 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045B71A push esi
        c.esi = R32(c.esp + 0x20u);  // 0045B71B mov esi, [esp+0x20]
        W32(c.eax, 0x7F4C20u);  // 0045B71F mov dword ptr [eax], 0x7F4C20
        W32(c.eax + 0x8u, c.ecx);  // 0045B725 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045B728 push edi
        c.edi = R32(c.esi);  // 0045B729 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045B72B lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045B72E mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B730 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B733 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B736 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045B739 mov [edx+0x08], esi
        c.esi = R32(c.esp + 0x28u);  // 0045B73C mov esi, [esp+0x28]
        c.edi = R32(c.esi);  // 0045B740 mov edi, [esi]
        c.edx = c.eax + 0x18u;  // 0045B742 lea edx, [eax+0x18]
        W32(c.edx, c.edi);  // 0045B745 mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045B747 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045B74A mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045B74D mov esi, [esi+0x08]
        c.edi = Pop(c);  // 0045B750 pop edi
        W32(c.edx + 0x8u, c.esi);  // 0045B751 mov [edx+0x08], esi
        c.esi = Pop(c);  // 0045B754 pop esi
        goto loc_0045B759;  // 0045B755 jmp 0x0045B759
    }
    c.eax = 0u;  // 0045B757 xor eax, eax
loc_0045B759:
    c.edx = R32(c.esp + 0x4u);  // 0045B759 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B75D push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B75E mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B762 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B763 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B767 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B768 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B76C push eax
    Push(c, c.ecx);  // 0045B76D push ecx
    Push(c, c.edx);  // 0045B76E push edx
    CallAt(c, R32(0x92216Cu), 0x0045B775);  // 0045B76F call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B775 add esp, 0x18
    return Ret(c);  // 0045B778 ret
}

// Scr_StartThread_ent_vec_str_PROLOGUE (0045B780): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B780 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B782 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B787 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B78D push eax
    W32(c.fs_base, c.esp);  // 0045B78E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B795 push ecx
    Push(c, 0x1Cu);  // 0045B796 push 0x1C
    CallAt(c, R32(0x922928u), 0x0045B79E);  // 0045B798 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B79E add esp, 0x04
    W32(c.esp, c.eax);  // 0045B7A1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B7A6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B7AE jz 0x0045B7CD
        c.ecx = R32(c.esp + 0x30u);  // 0045B7B0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045B7B4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045B7B8 push ecx
        Push(c, c.edx);  // 0045B7B9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B7BA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045B7BE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045B7C2 push ecx
        Push(c, c.edx);  // 0045B7C3 push edx
        c.ecx = c.eax;  // 0045B7C4 mov ecx, eax
        CallAt(c, 0x00459DC0, 0x0045B7CB);  // 0045B7C6 call 0x00459DC0
        goto loc_0045B7CF;  // 0045B7CB jmp 0x0045B7CF
    }
    c.eax = 0u;  // 0045B7CD xor eax, eax
loc_0045B7CF:
    c.ecx = R32(c.esp + 0x14u);  // 0045B7CF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045B7D3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045B7D7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045B7D8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045B7DC push eax
    c.eax = R32(c.esp + 0x28u);  // 0045B7DD mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045B7E1 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045B7E2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045B7E6 push eax
    Push(c, c.ecx);  // 0045B7E7 push ecx
    Push(c, c.edx);  // 0045B7E8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B7E9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B7F7);  // 0045B7F1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B7F7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B7FB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B802 add esp, 0x28
    return Ret(c);  // 0045B805 ret
}

// Scr_StartThread_ent_b_PROLOGUE (0045B810): (ent, body, arguments...) a thread functor (vtable 0x7F4ADC) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_b_PROLOGUE(X86Context& c) {
    Push(c, 0x10u);  // 0045B810 push 0x10
    CallAt(c, R32(0x922928u), 0x0045B818);  // 0045B812 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B818 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B81C add esp, 0x04
    if (c.eax != 0) {  // 0045B821 jz 0x0045B83E
        c.edx = R32(c.esp + 0x14u);  // 0045B823 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B827 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045B82A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4ADCu);  // 0045B82E mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x8u, c.ecx);  // 0045B834 mov [eax+0x08], ecx
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045B837 mov dl, byte ptr [edx]
        W8(c.eax + 0xCu, uint8_t((c.edx & 0xFF)));  // 0045B839 mov byte ptr [eax+0x0C], dl
        goto loc_0045B840;  // 0045B83C jmp 0x0045B840
    }
    c.eax = 0u;  // 0045B83E xor eax, eax
loc_0045B840:
    c.edx = R32(c.esp + 0x4u);  // 0045B840 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B844 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B845 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B849 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B84A mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B84E push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B84F mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B853 push eax
    Push(c, c.ecx);  // 0045B854 push ecx
    Push(c, c.edx);  // 0045B855 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B85C);  // 0045B856 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B85C add esp, 0x18
    return Ret(c);  // 0045B85F ret
}

// Scr_StartThread_ent_b_str_PROLOGUE (0045B860): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_b_str_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045B860 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045B862 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045B867 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045B86D push eax
    W32(c.fs_base, c.esp);  // 0045B86E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045B875 push ecx
    Push(c, 0x14u);  // 0045B876 push 0x14
    CallAt(c, R32(0x922928u), 0x0045B87E);  // 0045B878 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B87E add esp, 0x04
    W32(c.esp, c.eax);  // 0045B881 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045B886 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045B88E jz 0x0045B8AD
        c.ecx = R32(c.esp + 0x30u);  // 0045B890 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045B894 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045B898 push ecx
        Push(c, c.edx);  // 0045B899 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B89A mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045B89E lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045B8A2 push ecx
        Push(c, c.edx);  // 0045B8A3 push edx
        c.ecx = c.eax;  // 0045B8A4 mov ecx, eax
        CallAt(c, 0x00459E90, 0x0045B8AB);  // 0045B8A6 call 0x00459E90
        goto loc_0045B8AF;  // 0045B8AB jmp 0x0045B8AF
    }
    c.eax = 0u;  // 0045B8AD xor eax, eax
loc_0045B8AF:
    c.ecx = R32(c.esp + 0x14u);  // 0045B8AF mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045B8B3 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045B8B7 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045B8B8 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045B8BC push eax
    c.eax = R32(c.esp + 0x28u);  // 0045B8BD mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045B8C1 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045B8C2 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045B8C6 push eax
    Push(c, c.ecx);  // 0045B8C7 push ecx
    Push(c, c.edx);  // 0045B8C8 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045B8C9 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045B8D7);  // 0045B8D1 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B8D7 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045B8DB mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045B8E2 add esp, 0x28
    return Ret(c);  // 0045B8E5 ret
}

// Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE (0045B8F0): (ent, body, arguments...) a thread functor (vtable 0x7F4C44) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE(X86Context& c) {
    Push(c, 0x24u);  // 0045B8F0 push 0x24
    CallAt(c, R32(0x922928u), 0x0045B8F8);  // 0045B8F2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045B8F8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045B8FC add esp, 0x04
    if (c.eax != 0) {  // 0045B901 jz 0x0045B94B
        c.edx = R32(c.esp + 0x14u);  // 0045B903 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045B907 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045B90A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4C44u);  // 0045B90E mov dword ptr [eax], 0x7F4C44
        W32(c.eax + 0x8u, c.ecx);  // 0045B914 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045B917 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045B919 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045B91C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045B920 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045B922 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045B925 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045B929 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045B92B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0045B92E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045B932 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045B934 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B937 mov edx, [esp+0x2C]
        c.edx = R32(c.edx);  // 0045B93B mov edx, [edx]
        W32(c.eax + 0x1Cu, c.edx);  // 0045B93D mov [eax+0x1C], edx
        c.edx = R32(c.esp + 0x30u);  // 0045B940 mov edx, [esp+0x30]
        c.edx = R32(c.edx);  // 0045B944 mov edx, [edx]
        W32(c.eax + 0x20u, c.edx);  // 0045B946 mov [eax+0x20], edx
        goto loc_0045B94D;  // 0045B949 jmp 0x0045B94D
    }
    c.eax = 0u;  // 0045B94B xor eax, eax
loc_0045B94D:
    c.edx = R32(c.esp + 0x4u);  // 0045B94D mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045B951 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045B952 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045B956 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045B957 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045B95B push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045B95C mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045B960 push eax
    Push(c, c.ecx);  // 0045B961 push ecx
    Push(c, c.edx);  // 0045B962 push edx
    CallAt(c, R32(0x92216Cu), 0x0045B969);  // 0045B963 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B969 add esp, 0x18
    return Ret(c);  // 0045B96C ret
}

// Scr_StartThread_ent_ent_vec_vec_vec_vec_PROLOGUE (0045B970): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_vec_vec_vec_vec_PROLOGUE(X86Context& c) {
    Push(c, 0x40u);  // 0045B970 push 0x40
    CallAt(c, R32(0x922928u), 0x0045B978);  // 0045B972 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B978 add esp, 0x04
    if (c.eax != 0) {  // 0045B97D jz 0x0045B9AB
        c.ecx = R32(c.esp + 0x2Cu);  // 0045B97F mov ecx, [esp+0x2C]
        c.edx = R32(c.esp + 0x28u);  // 0045B983 mov edx, [esp+0x28]
        Push(c, c.ecx);  // 0045B987 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0045B988 mov ecx, [esp+0x28]
        Push(c, c.edx);  // 0045B98C push edx
        c.edx = R32(c.esp + 0x28u);  // 0045B98D mov edx, [esp+0x28]
        Push(c, c.ecx);  // 0045B991 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0045B992 mov ecx, [esp+0x28]
        Push(c, c.edx);  // 0045B996 push edx
        Push(c, c.ecx);  // 0045B997 push ecx
        c.ecx = R32(c.esp + 0x28u);  // 0045B998 mov ecx, [esp+0x28]
        c.edx = c.esp + 0x2Cu;  // 0045B99C lea edx, [esp+0x2C]
        Push(c, c.edx);  // 0045B9A0 push edx
        Push(c, c.ecx);  // 0045B9A1 push ecx
        c.ecx = c.eax;  // 0045B9A2 mov ecx, eax
        CallAt(c, 0x00459F60, 0x0045B9A9);  // 0045B9A4 call 0x00459F60
        goto loc_0045B9AD;  // 0045B9A9 jmp 0x0045B9AD
    }
    c.eax = 0u;  // 0045B9AB xor eax, eax
loc_0045B9AD:
    c.edx = R32(c.esp + 0x4u);  // 0045B9AD mov edx, [esp+0x04]
    c.ecx = R32(c.esp + 0x10u);  // 0045B9B1 mov ecx, [esp+0x10]
    Push(c, c.edx);  // 0045B9B5 push edx
    c.edx = R32(c.esp + 0x10u);  // 0045B9B6 mov edx, [esp+0x10]
    Push(c, c.eax);  // 0045B9BA push eax
    c.eax = R32(c.esp + 0x20u);  // 0045B9BB mov eax, [esp+0x20]
    Push(c, c.eax);  // 0045B9BF push eax
    c.eax = R32(c.esp + 0x14u);  // 0045B9C0 mov eax, [esp+0x14]
    Push(c, c.ecx);  // 0045B9C4 push ecx
    Push(c, c.edx);  // 0045B9C5 push edx
    Push(c, c.eax);  // 0045B9C6 push eax
    CallAt(c, R32(0x92216Cu), 0x0045B9CD);  // 0045B9C7 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045B9CD add esp, 0x18
    return Ret(c);  // 0045B9D0 ret
}

// Scr_StartThread_ent_hash_vec_vec_hash_f_f_PROLOGUE (0045B9E0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_hash_vec_vec_hash_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x34u);  // 0045B9E0 push 0x34
    CallAt(c, R32(0x922928u), 0x0045B9E8);  // 0045B9E2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045B9E8 add esp, 0x04
    if (c.eax != 0) {  // 0045B9ED jz 0x0045BA20
        c.ecx = R32(c.esp + 0x30u);  // 0045B9EF mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045B9F3 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045B9F7 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0045B9F8 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0045B9FC push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045B9FD mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045BA01 push ecx
        c.ecx = R32(c.esp + 0x2Cu);  // 0045BA02 mov ecx, [esp+0x2C]
        Push(c, c.edx);  // 0045BA06 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045BA07 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045BA0B push ecx
        Push(c, c.edx);  // 0045BA0C push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045BA0D mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045BA11 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045BA15 push ecx
        Push(c, c.edx);  // 0045BA16 push edx
        c.ecx = c.eax;  // 0045BA17 mov ecx, eax
        CallAt(c, 0x0045A070, 0x0045BA1E);  // 0045BA19 call 0x0045A070
        goto loc_0045BA22;  // 0045BA1E jmp 0x0045BA22
    }
    c.eax = 0u;  // 0045BA20 xor eax, eax
loc_0045BA22:
    c.ecx = R32(c.esp + 0x4u);  // 0045BA22 mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 0045BA26 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0045BA2A push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0045BA2B mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0045BA2F push eax
    c.eax = R32(c.esp + 0x18u);  // 0045BA30 mov eax, [esp+0x18]
    Push(c, c.edx);  // 0045BA34 push edx
    c.edx = R32(c.esp + 0x14u);  // 0045BA35 mov edx, [esp+0x14]
    Push(c, c.eax);  // 0045BA39 push eax
    Push(c, c.ecx);  // 0045BA3A push ecx
    Push(c, c.edx);  // 0045BA3B push edx
    CallAt(c, R32(0x92216Cu), 0x0045BA42);  // 0045BA3C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045BA42 add esp, 0x18
    return Ret(c);  // 0045BA45 ret
}

// Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_PROLOGUE (0045BA50): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x34u);  // 0045BA50 push 0x34
    CallAt(c, R32(0x922928u), 0x0045BA58);  // 0045BA52 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045BA58 add esp, 0x04
    if (c.eax != 0) {  // 0045BA5D jz 0x0045BA9A
        c.ecx = R32(c.esp + 0x38u);  // 0045BA5F mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0045BA63 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045BA67 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0045BA68 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0045BA6C push edx
        c.edx = R32(c.esp + 0x34u);  // 0045BA6D mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045BA71 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0045BA72 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0045BA76 push edx
        c.edx = R32(c.esp + 0x34u);  // 0045BA77 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045BA7B push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0045BA7C mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0045BA80 push edx
        c.edx = R32(c.esp + 0x34u);  // 0045BA81 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045BA85 push ecx
        Push(c, c.edx);  // 0045BA86 push edx
        c.edx = R32(c.esp + 0x34u);  // 0045BA87 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0045BA8B lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0045BA8F push ecx
        Push(c, c.edx);  // 0045BA90 push edx
        c.ecx = c.eax;  // 0045BA91 mov ecx, eax
        CallAt(c, 0x0045A140, 0x0045BA98);  // 0045BA93 call 0x0045A140
        goto loc_0045BA9C;  // 0045BA98 jmp 0x0045BA9C
    }
    c.eax = 0u;  // 0045BA9A xor eax, eax
loc_0045BA9C:
    c.ecx = R32(c.esp + 0x4u);  // 0045BA9C mov ecx, [esp+0x04]
    c.edx = R32(c.esp + 0x18u);  // 0045BAA0 mov edx, [esp+0x18]
    Push(c, c.ecx);  // 0045BAA4 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 0045BAA5 mov ecx, [esp+0x10]
    Push(c, c.eax);  // 0045BAA9 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045BAAA mov eax, [esp+0x18]
    Push(c, c.edx);  // 0045BAAE push edx
    c.edx = R32(c.esp + 0x14u);  // 0045BAAF mov edx, [esp+0x14]
    Push(c, c.eax);  // 0045BAB3 push eax
    Push(c, c.ecx);  // 0045BAB4 push ecx
    Push(c, c.edx);  // 0045BAB5 push edx
    CallAt(c, R32(0x92216Cu), 0x0045BABC);  // 0045BAB6 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045BABC add esp, 0x18
    return Ret(c);  // 0045BABF ret
}

// Scr_StartThread_ent_vec_hash_b_PROLOGUE (0045BAC0): (ent, body, arguments...) a thread functor (vtable 0x7F4C74) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_vec_hash_b_PROLOGUE(X86Context& c) {
    Push(c, 0x20u);  // 0045BAC0 push 0x20
    CallAt(c, R32(0x922928u), 0x0045BAC8);  // 0045BAC2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045BAC8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045BACC add esp, 0x04
    if (c.eax != 0) {  // 0045BAD1 jz 0x0045BB12
        c.edx = R32(c.esp + 0x14u);  // 0045BAD3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045BAD7 mov [eax+0x04], edx
        Push(c, c.esi);  // 0045BADA push esi
        c.esi = R32(c.esp + 0x20u);  // 0045BADB mov esi, [esp+0x20]
        W32(c.eax, 0x7F4C74u);  // 0045BADF mov dword ptr [eax], 0x7F4C74
        W32(c.eax + 0x8u, c.ecx);  // 0045BAE5 mov [eax+0x08], ecx
        Push(c, c.edi);  // 0045BAE8 push edi
        c.edi = R32(c.esi);  // 0045BAE9 mov edi, [esi]
        c.edx = c.eax + 0xCu;  // 0045BAEB lea edx, [eax+0x0C]
        W32(c.edx, c.edi);  // 0045BAEE mov [edx], edi
        c.edi = R32(c.esi + 0x4u);  // 0045BAF0 mov edi, [esi+0x04]
        W32(c.edx + 0x4u, c.edi);  // 0045BAF3 mov [edx+0x04], edi
        c.esi = R32(c.esi + 0x8u);  // 0045BAF6 mov esi, [esi+0x08]
        W32(c.edx + 0x8u, c.esi);  // 0045BAF9 mov [edx+0x08], esi
        c.edx = R32(c.esp + 0x28u);  // 0045BAFC mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045BB00 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045BB02 mov [eax+0x18], edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045BB05 mov edx, [esp+0x2C]
        SetLow8(c.edx, uint32_t(R8(c.edx)));  // 0045BB09 mov dl, byte ptr [edx]
        c.edi = Pop(c);  // 0045BB0B pop edi
        W8(c.eax + 0x1Cu, uint8_t((c.edx & 0xFF)));  // 0045BB0C mov byte ptr [eax+0x1C], dl
        c.esi = Pop(c);  // 0045BB0F pop esi
        goto loc_0045BB14;  // 0045BB10 jmp 0x0045BB14
    }
    c.eax = 0u;  // 0045BB12 xor eax, eax
loc_0045BB14:
    c.edx = R32(c.esp + 0x4u);  // 0045BB14 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045BB18 push edx
    c.edx = R32(c.esp + 0xCu);  // 0045BB19 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045BB1D push eax
    c.eax = R32(c.esp + 0x18u);  // 0045BB1E mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045BB22 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045BB23 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045BB27 push eax
    Push(c, c.ecx);  // 0045BB28 push ecx
    Push(c, c.edx);  // 0045BB29 push edx
    CallAt(c, R32(0x92216Cu), 0x0045BB30);  // 0045BB2A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045BB30 add esp, 0x18
    return Ret(c);  // 0045BB33 ret
}

// Scr_StartThread_ent_ent_f_f_f_PROLOGUE (0045BB40): (ent, body, arguments...) a thread functor (vtable 0x7F4C80) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_ent_f_f_f_PROLOGUE(X86Context& c) {
    Push(c, 0x1Cu);  // 0045BB40 push 0x1C
    CallAt(c, R32(0x922928u), 0x0045BB48);  // 0045BB42 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045BB48 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045BB4C add esp, 0x04
    if (c.eax != 0) {  // 0045BB51 jz 0x0045BB89
        c.edx = R32(c.esp + 0x14u);  // 0045BB53 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045BB57 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045BB5A mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4C80u);  // 0045BB5E mov dword ptr [eax], 0x7F4C80
        W32(c.eax + 0x8u, c.ecx);  // 0045BB64 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045BB67 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045BB69 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045BB6C mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045BB70 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045BB72 mov [eax+0x10], edx
        c.edx = R32(c.esp + 0x24u);  // 0045BB75 mov edx, [esp+0x24]
        c.edx = R32(c.edx);  // 0045BB79 mov edx, [edx]
        W32(c.eax + 0x14u, c.edx);  // 0045BB7B mov [eax+0x14], edx
        c.edx = R32(c.esp + 0x28u);  // 0045BB7E mov edx, [esp+0x28]
        c.edx = R32(c.edx);  // 0045BB82 mov edx, [edx]
        W32(c.eax + 0x18u, c.edx);  // 0045BB84 mov [eax+0x18], edx
        goto loc_0045BB8B;  // 0045BB87 jmp 0x0045BB8B
    }
    c.eax = 0u;  // 0045BB89 xor eax, eax
loc_0045BB8B:
    c.edx = R32(c.esp + 0x4u);  // 0045BB8B mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045BB8F push edx
    c.edx = R32(c.esp + 0xCu);  // 0045BB90 mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045BB94 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045BB95 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045BB99 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045BB9A mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045BB9E push eax
    Push(c, c.ecx);  // 0045BB9F push ecx
    Push(c, c.edx);  // 0045BBA0 push edx
    CallAt(c, R32(0x92216Cu), 0x0045BBA7);  // 0045BBA1 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045BBA7 add esp, 0x18
    return Ret(c);  // 0045BBAA ret
}

// Scr_StartThread_ent_i_ent_PROLOGUE (0045BBB0): (ent, body, arguments...) a thread functor (vtable 0x7F4C8C) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_i_ent_PROLOGUE(X86Context& c) {
    Push(c, 0x14u);  // 0045BBB0 push 0x14
    CallAt(c, R32(0x922928u), 0x0045BBB8);  // 0045BBB2 call [0x00922928]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045BBB8 mov ecx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 0045BBBC add esp, 0x04
    if (c.eax != 0) {  // 0045BBC1 jz 0x0045BBE7
        c.edx = R32(c.esp + 0x14u);  // 0045BBC3 mov edx, [esp+0x14]
        W32(c.eax + 0x4u, c.edx);  // 0045BBC7 mov [eax+0x04], edx
        c.edx = R32(c.esp + 0x1Cu);  // 0045BBCA mov edx, [esp+0x1C]
        W32(c.eax, 0x7F4C8Cu);  // 0045BBCE mov dword ptr [eax], 0x7F4C8C
        W32(c.eax + 0x8u, c.ecx);  // 0045BBD4 mov [eax+0x08], ecx
        c.edx = R32(c.edx);  // 0045BBD7 mov edx, [edx]
        W32(c.eax + 0xCu, c.edx);  // 0045BBD9 mov [eax+0x0C], edx
        c.edx = R32(c.esp + 0x20u);  // 0045BBDC mov edx, [esp+0x20]
        c.edx = R32(c.edx);  // 0045BBE0 mov edx, [edx]
        W32(c.eax + 0x10u, c.edx);  // 0045BBE2 mov [eax+0x10], edx
        goto loc_0045BBE9;  // 0045BBE5 jmp 0x0045BBE9
    }
    c.eax = 0u;  // 0045BBE7 xor eax, eax
loc_0045BBE9:
    c.edx = R32(c.esp + 0x4u);  // 0045BBE9 mov edx, [esp+0x04]
    Push(c, c.edx);  // 0045BBED push edx
    c.edx = R32(c.esp + 0xCu);  // 0045BBEE mov edx, [esp+0x0C]
    Push(c, c.eax);  // 0045BBF2 push eax
    c.eax = R32(c.esp + 0x18u);  // 0045BBF3 mov eax, [esp+0x18]
    Push(c, c.ecx);  // 0045BBF7 push ecx
    c.ecx = R32(c.esp + 0x18u);  // 0045BBF8 mov ecx, [esp+0x18]
    Push(c, c.eax);  // 0045BBFC push eax
    Push(c, c.ecx);  // 0045BBFD push ecx
    Push(c, c.edx);  // 0045BBFE push edx
    CallAt(c, R32(0x92216Cu), 0x0045BC05);  // 0045BBFF call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0045BC05 add esp, 0x18
    return Ret(c);  // 0045BC08 ret
}

// AeThreadFunctor_PROLOGUE_DeletingDtor (0045BDC0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor_PROLOGUE_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0045BDC0 push esi
    c.esi = c.ecx;  // 0045BDC1 mov esi, ecx
    CallAt(c, 0x0045BF10, 0x0045BDC8);  // 0045BDC3 call 0x0045BF10
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045BDCD jz 0x0045BDD9
        Push(c, c.esi);  // 0045BDCF push esi
        CallAt(c, R32(0x92292Cu), 0x0045BDD6);  // 0045BDD0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045BDD6 add esp, 0x04
    }
    c.eax = c.esi;  // 0045BDD9 mov eax, esi
    c.esi = Pop(c);  // 0045BDDB pop esi
    return Ret(c, 0x4);  // 0045BDDC ret 0x04
}

// AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_DeletingDtor (0045BDE0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0045BDE0 push esi
    c.esi = c.ecx;  // 0045BDE1 mov esi, ecx
    CallAt(c, 0x0045BE00, 0x0045BDE8);  // 0045BDE3 call 0x0045BE00
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045BDED jz 0x0045BDF9
        Push(c, c.esi);  // 0045BDEF push esi
        CallAt(c, R32(0x92292Cu), 0x0045BDF6);  // 0045BDF0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045BDF6 add esp, 0x04
    }
    c.eax = c.esi;  // 0045BDF9 mov eax, esi
    c.esi = Pop(c);  // 0045BDFB pop esi
    return Ret(c, 0x4);  // 0045BDFC ret 0x04
}

// AeThreadFunctor_PROLOGUE_DeletingDtor_2 (0045BE60): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor_2) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor_PROLOGUE_DeletingDtor_2(X86Context& c) {
    Push(c, c.esi);  // 0045BE60 push esi
    c.esi = c.ecx;  // 0045BE61 mov esi, ecx
    CallAt(c, 0x0045BF80, 0x0045BE68);  // 0045BE63 call 0x0045BF80
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045BE6D jz 0x0045BE79
        Push(c, c.esi);  // 0045BE6F push esi
        CallAt(c, R32(0x92292Cu), 0x0045BE76);  // 0045BE70 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045BE76 add esp, 0x04
    }
    c.eax = c.esi;  // 0045BE79 mov eax, esi
    c.esi = Pop(c);  // 0045BE7B pop esi
    return Ret(c, 0x4);  // 0045BE7C ret 0x04
}

// AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_DeletingDtor (0045BE80): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0045BE80 push esi
    c.esi = c.ecx;  // 0045BE81 mov esi, ecx
    CallAt(c, 0x0045BEA0, 0x0045BE88);  // 0045BE83 call 0x0045BEA0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045BE8D jz 0x0045BE99
        Push(c, c.esi);  // 0045BE8F push esi
        CallAt(c, R32(0x92292Cu), 0x0045BE96);  // 0045BE90 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045BE96 add esp, 0x04
    }
    c.eax = c.esi;  // 0045BE99 mov eax, esi
    c.esi = Pop(c);  // 0045BE9B pop esi
    return Ret(c, 0x4);  // 0045BE9C ret 0x04
}

// AeThreadFunctor_PROLOGUE_DeletingDtor_3 (0045BF60): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor_3) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor_PROLOGUE_DeletingDtor_3(X86Context& c) {
    Push(c, c.esi);  // 0045BF60 push esi
    c.esi = c.ecx;  // 0045BF61 mov esi, ecx
    CallAt(c, 0x0045BFD0, 0x0045BF68);  // 0045BF63 call 0x0045BFD0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045BF6D jz 0x0045BF79
        Push(c, c.esi);  // 0045BF6F push esi
        CallAt(c, R32(0x92292Cu), 0x0045BF76);  // 0045BF70 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045BF76 add esp, 0x04
    }
    c.eax = c.esi;  // 0045BF79 mov eax, esi
    c.esi = Pop(c);  // 0045BF7B pop esi
    return Ret(c, 0x4);  // 0045BF7C ret 0x04
}

// AeThreadFunctor_PROLOGUE_DeletingDtor_4 (0045C020): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor_4) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor_PROLOGUE_DeletingDtor_4(X86Context& c) {
    Push(c, c.esi);  // 0045C020 push esi
    c.esi = c.ecx;  // 0045C021 mov esi, ecx
    CallAt(c, 0x0045BE50, 0x0045C028);  // 0045C023 call 0x0045BE50
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045C02D jz 0x0045C039
        Push(c, c.esi);  // 0045C02F push esi
        CallAt(c, R32(0x92292Cu), 0x0045C036);  // 0045C030 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045C036 add esp, 0x04
    }
    c.eax = c.esi;  // 0045C039 mov eax, esi
    c.esi = Pop(c);  // 0045C03B pop esi
    return Ret(c, 0x4);  // 0045C03C ret 0x04
}

// AeThreadFunctor_PROLOGUE_DeletingDtor_5 (0045C040): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor_5) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor_PROLOGUE_DeletingDtor_5(X86Context& c) {
    Push(c, c.esi);  // 0045C040 push esi
    c.esi = c.ecx;  // 0045C041 mov esi, ecx
    CallAt(c, 0x0045C060, 0x0045C048);  // 0045C043 call 0x0045C060
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045C04D jz 0x0045C059
        Push(c, c.esi);  // 0045C04F push esi
        CallAt(c, R32(0x92292Cu), 0x0045C056);  // 0045C050 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045C056 add esp, 0x04
    }
    c.eax = c.esi;  // 0045C059 mov eax, esi
    c.esi = Pop(c);  // 0045C05B pop esi
    return Ret(c, 0x4);  // 0045C05C ret 0x04
}

// AeThreadFunctor3_ent_vec_str_PROLOGUE_DeletingDtor (0045C0B0): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor3_ent_vec_str_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor3_ent_vec_str_PROLOGUE_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0045C0B0 push esi
    c.esi = c.ecx;  // 0045C0B1 mov esi, ecx
    CallAt(c, 0x0045C0D0, 0x0045C0B8);  // 0045C0B3 call 0x0045C0D0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045C0BD jz 0x0045C0C9
        Push(c, c.esi);  // 0045C0BF push esi
        CallAt(c, R32(0x92292Cu), 0x0045C0C6);  // 0045C0C0 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045C0C6 add esp, 0x04
    }
    c.eax = c.esi;  // 0045C0C9 mov eax, esi
    c.esi = Pop(c);  // 0045C0CB pop esi
    return Ret(c, 0x4);  // 0045C0CC ret 0x04
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Invoke (0045DBC0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Invoke(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 0045DBC0 push 0xFFFFFFFF
    Push(c, 0x33DFF8u);  // 0045DBC2 push 0x33DFF8
    c.eax = R32(c.fs_base);  // 0045DBC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045DBCD push eax
    W32(c.fs_base, c.esp);  // 0045DBCE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 0045DBD5 sub esp, 0x08
    Push(c, c.esi);  // 0045DBD8 push esi
    c.esi = c.ecx;  // 0045DBD9 mov esi, ecx
    c.ecx = R32(c.esi + 0x24u);  // 0045DBDB mov ecx, [esi+0x24]
    c.edx = R32(c.esi + 0x20u);  // 0045DBDE mov edx, [esi+0x20]
    c.eax = 0u;  // 0045DBE1 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(c.esi + 0x28u)));  // 0045DBE3 mov al, byte ptr [esi+0x28]
    Push(c, c.eax);  // 0045DBE6 push eax
    c.eax = R32(c.esi + 0x1Cu);  // 0045DBE7 mov eax, [esi+0x1C]
    Push(c, c.ecx);  // 0045DBEA push ecx
    Push(c, c.edx);  // 0045DBEB push edx
    Push(c, c.eax);  // 0045DBEC push eax
    Push(c, c.ecx);  // 0045DBED push ecx
    c.edx = c.esi + 0x18u;  // 0045DBEE lea edx, [esi+0x18]
    c.ecx = c.esp;  // 0045DBF1 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 0045DBF3 mov [esp+0x18], esp
    Push(c, c.edx);  // 0045DBF7 push edx
    CallAt(c, 0x0011D5E0, 0x0045DBFD);  // 0045DBF8 call 0x0011D5E0
    c.eax = 0u;  // 0045DBFD xor eax, eax
    c.esp = c.esp - 0xCu;  // 0045DBFF sub esp, 0x0C
    c.ecx = c.esp;  // 0045DC02 mov ecx, esp
    W32(c.esp + 0x34u, c.eax);  // 0045DC04 mov [esp+0x34], eax
    W32(c.ecx, c.eax);  // 0045DC08 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045DC0A mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045DC0D mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 0045DC10 lea eax, [esi+0x0C]
    W32(c.esp + 0x28u, c.esp);  // 0045DC13 mov [esp+0x28], esp
    Push(c, c.eax);  // 0045DC17 push eax
    CallAt(c, 0x0045C270, 0x0045DC1D);  // 0045DC18 call 0x0045C270
    Push(c, c.ecx);  // 0045DC1D push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0045DC1E mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0045DC21 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0045DC23 mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 0045DC27 mov [eax], ecx
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0045DC29 mov dword ptr [esp+0x38], 0xFFFFFFFF
    CallAt(c, R32(c.esi + 0x4u), 0x0045DC34);  // 0045DC31 call [esi+0x04]
    c.ecx = R32(c.esp + 0x30u);  // 0045DC34 mov ecx, [esp+0x30]
    c.esp = c.esp + 0x24u;  // 0045DC38 add esp, 0x24
    W32(c.fs_base, c.ecx);  // 0045DC3B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 0045DC42 pop esi
    c.esp = c.esp + 0x14u;  // 0045DC43 add esp, 0x14
    return Ret(c);  // 0045DC46 ret
}

// AeThreadFunctor4_ent_arrent_vec_i_Invoke (0045DC50): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_arrent_vec_i_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0045DC50 push ecx
    Push(c, c.esi);  // 0045DC51 push esi
    c.esi = c.ecx;  // 0045DC52 mov esi, ecx
    c.eax = R32(c.esi + 0x24u);  // 0045DC54 mov eax, [esi+0x24]
    Push(c, c.eax);  // 0045DC57 push eax
    c.esp = c.esp - 0xCu;  // 0045DC58 sub esp, 0x0C
    c.ecx = c.esi + 0x18u;  // 0045DC5B lea ecx, [esi+0x18]
    c.eax = R32(c.ecx);  // 0045DC5E mov eax, [ecx]
    c.edx = c.esp;  // 0045DC60 mov edx, esp
    W32(c.edx, c.eax);  // 0045DC62 mov [edx], eax
    c.eax = R32(c.ecx + 0x4u);  // 0045DC64 mov eax, [ecx+0x04]
    c.ecx = R32(c.ecx + 0x8u);  // 0045DC67 mov ecx, [ecx+0x08]
    W32(c.edx + 0x4u, c.eax);  // 0045DC6A mov [edx+0x04], eax
    c.esp = c.esp - 0xCu;  // 0045DC6D sub esp, 0x0C
    W32(c.edx + 0x8u, c.ecx);  // 0045DC70 mov [edx+0x08], ecx
    c.ecx = c.esp;  // 0045DC73 mov ecx, esp
    c.eax = 0u;  // 0045DC75 xor eax, eax
    c.edx = c.esi + 0xCu;  // 0045DC77 lea edx, [esi+0x0C]
    W32(c.esp + 0x20u, c.esp);  // 0045DC7A mov [esp+0x20], esp
    Push(c, c.edx);  // 0045DC7E push edx
    W32(c.ecx, c.eax);  // 0045DC7F mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045DC81 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045DC84 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045DC8C);  // 0045DC87 call 0x0045C270
    Push(c, c.ecx);  // 0045DC8C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0045DC8D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0045DC90 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0045DC92 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 0045DC96 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0045DC9B);  // 0045DC98 call [esi+0x04]
    c.esp = c.esp + 0x20u;  // 0045DC9B add esp, 0x20
    c.esi = Pop(c);  // 0045DC9E pop esi
    c.ecx = Pop(c);  // 0045DC9F pop ecx
    return Ret(c);  // 0045DCA0 ret
}

// AeThreadFunctor4_ent_arrent_hash_hash_Invoke (0045DCB0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_arrent_hash_hash_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0045DCB0 push ecx
    Push(c, c.esi);  // 0045DCB1 push esi
    c.esi = c.ecx;  // 0045DCB2 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0045DCB4 mov eax, [esi+0x1C]
    c.ecx = R32(c.esi + 0x18u);  // 0045DCB7 mov ecx, [esi+0x18]
    Push(c, c.eax);  // 0045DCBA push eax
    Push(c, c.ecx);  // 0045DCBB push ecx
    c.esp = c.esp - 0xCu;  // 0045DCBC sub esp, 0x0C
    c.ecx = c.esp;  // 0045DCBF mov ecx, esp
    c.eax = 0u;  // 0045DCC1 xor eax, eax
    c.edx = c.esi + 0xCu;  // 0045DCC3 lea edx, [esi+0x0C]
    W32(c.esp + 0x18u, c.esp);  // 0045DCC6 mov [esp+0x18], esp
    Push(c, c.edx);  // 0045DCCA push edx
    W32(c.ecx, c.eax);  // 0045DCCB mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045DCCD mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045DCD0 mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045DCD8);  // 0045DCD3 call 0x0045C270
    Push(c, c.ecx);  // 0045DCD8 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0045DCD9 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0045DCDC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045DCDE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0045DCE2 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0045DCE7);  // 0045DCE4 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0045DCE7 add esp, 0x18
    c.esi = Pop(c);  // 0045DCEA pop esi
    c.ecx = Pop(c);  // 0045DCEB pop ecx
    return Ret(c);  // 0045DCEC ret
}

// AeThreadFunctor4_ent_arrvec_hash_hash_Invoke (0045DCF0): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor4_ent_arrvec_hash_hash_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0045DCF0 push ecx
    Push(c, c.esi);  // 0045DCF1 push esi
    c.esi = c.ecx;  // 0045DCF2 mov esi, ecx
    c.eax = R32(c.esi + 0x1Cu);  // 0045DCF4 mov eax, [esi+0x1C]
    c.ecx = R32(c.esi + 0x18u);  // 0045DCF7 mov ecx, [esi+0x18]
    Push(c, c.eax);  // 0045DCFA push eax
    Push(c, c.ecx);  // 0045DCFB push ecx
    c.esp = c.esp - 0xCu;  // 0045DCFC sub esp, 0x0C
    c.ecx = c.esp;  // 0045DCFF mov ecx, esp
    c.eax = 0u;  // 0045DD01 xor eax, eax
    c.edx = c.esi + 0xCu;  // 0045DD03 lea edx, [esi+0x0C]
    W32(c.esp + 0x18u, c.esp);  // 0045DD06 mov [esp+0x18], esp
    Push(c, c.edx);  // 0045DD0A push edx
    W32(c.ecx, c.eax);  // 0045DD0B mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045DD0D mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045DD10 mov [ecx+0x08], eax
    CallAt(c, 0x0045C410, 0x0045DD18);  // 0045DD13 call 0x0045C410
    Push(c, c.ecx);  // 0045DD18 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0045DD19 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0045DD1C mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0045DD1E mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0045DD22 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0045DD27);  // 0045DD24 call [esi+0x04]
    c.esp = c.esp + 0x18u;  // 0045DD27 add esp, 0x18
    c.esi = Pop(c);  // 0045DD2A pop esi
    c.ecx = Pop(c);  // 0045DD2B pop ecx
    return Ret(c);  // 0045DD2C ret
}

// AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke (0045DD30): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0045DD30 push ecx
    Push(c, c.esi);  // 0045DD31 push esi
    c.esi = c.ecx;  // 0045DD32 mov esi, ecx
    c.eax = R32(c.esi + 0x20u);  // 0045DD34 mov eax, [esi+0x20]
    c.ecx = R32(c.esi + 0x1Cu);  // 0045DD37 mov ecx, [esi+0x1C]
    c.edx = R32(c.esi + 0x18u);  // 0045DD3A mov edx, [esi+0x18]
    Push(c, c.eax);  // 0045DD3D push eax
    Push(c, c.ecx);  // 0045DD3E push ecx
    Push(c, c.edx);  // 0045DD3F push edx
    c.esp = c.esp - 0xCu;  // 0045DD40 sub esp, 0x0C
    c.ecx = c.esp;  // 0045DD43 mov ecx, esp
    c.eax = 0u;  // 0045DD45 xor eax, eax
    W32(c.ecx, c.eax);  // 0045DD47 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045DD49 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045DD4C mov [ecx+0x08], eax
    c.eax = c.esi + 0xCu;  // 0045DD4F lea eax, [esi+0x0C]
    W32(c.esp + 0x1Cu, c.esp);  // 0045DD52 mov [esp+0x1C], esp
    Push(c, c.eax);  // 0045DD56 push eax
    CallAt(c, 0x0045C5B0, 0x0045DD5C);  // 0045DD57 call 0x0045C5B0
    Push(c, c.ecx);  // 0045DD5C push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0045DD5D mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0045DD60 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0045DD62 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0045DD66 mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0045DD6B);  // 0045DD68 call [esi+0x04]
    c.esp = c.esp + 0x1Cu;  // 0045DD6B add esp, 0x1C
    c.esi = Pop(c);  // 0045DD6E pop esi
    c.ecx = Pop(c);  // 0045DD6F pop ecx
    return Ret(c);  // 0045DD70 ret
}

// AeThreadFunctor3_ent_arrent_i_Invoke (0045DD80): (ecx functor) the thread body (+4) called with the stored entity (+8) and the stored arguments copied in (script strings by ScriptString_Copy, arrays by their assign)
void AeThreadFunctor3_ent_arrent_i_Invoke(X86Context& c) {
    Push(c, c.ecx);  // 0045DD80 push ecx
    Push(c, c.esi);  // 0045DD81 push esi
    c.esi = c.ecx;  // 0045DD82 mov esi, ecx
    c.eax = R32(c.esi + 0x18u);  // 0045DD84 mov eax, [esi+0x18]
    Push(c, c.eax);  // 0045DD87 push eax
    c.esp = c.esp - 0xCu;  // 0045DD88 sub esp, 0x0C
    c.ecx = c.esp;  // 0045DD8B mov ecx, esp
    c.eax = 0u;  // 0045DD8D xor eax, eax
    c.edx = c.esi + 0xCu;  // 0045DD8F lea edx, [esi+0x0C]
    W32(c.esp + 0x14u, c.esp);  // 0045DD92 mov [esp+0x14], esp
    Push(c, c.edx);  // 0045DD96 push edx
    W32(c.ecx, c.eax);  // 0045DD97 mov [ecx], eax
    W32(c.ecx + 0x4u, c.eax);  // 0045DD99 mov [ecx+0x04], eax
    W32(c.ecx + 0x8u, c.eax);  // 0045DD9C mov [ecx+0x08], eax
    CallAt(c, 0x0045C270, 0x0045DDA4);  // 0045DD9F call 0x0045C270
    Push(c, c.ecx);  // 0045DDA4 push ecx
    c.ecx = R32(c.esi + 0x8u);  // 0045DDA5 mov ecx, [esi+0x08]
    c.eax = c.esp;  // 0045DDA8 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 0045DDAA mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 0045DDAE mov [eax], ecx
    CallAt(c, R32(c.esi + 0x4u), 0x0045DDB3);  // 0045DDB0 call [esi+0x04]
    c.esp = c.esp + 0x14u;  // 0045DDB3 add esp, 0x14
    c.esi = Pop(c);  // 0045DDB6 pop esi
    c.ecx = Pop(c);  // 0045DDB7 pop ecx
    return Ret(c);  // 0045DDB8 ret
}

// Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE (0045DDC0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045DDC0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045DDC2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045DDC7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045DDCD push eax
    W32(c.fs_base, c.esp);  // 0045DDCE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045DDD5 push ecx
    Push(c, 0x2Cu);  // 0045DDD6 push 0x2C
    CallAt(c, R32(0x922928u), 0x0045DDDE);  // 0045DDD8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045DDDE add esp, 0x04
    W32(c.esp, c.eax);  // 0045DDE1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045DDE6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045DDEE jz 0x0045DE21
        c.ecx = R32(c.esp + 0x40u);  // 0045DDF0 mov ecx, [esp+0x40]
        c.edx = R32(c.esp + 0x3Cu);  // 0045DDF4 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0045DDF8 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0045DDF9 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0045DDFD push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0045DDFE mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0045DE02 push ecx
        c.ecx = R32(c.esp + 0x3Cu);  // 0045DE03 mov ecx, [esp+0x3C]
        Push(c, c.edx);  // 0045DE07 push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0045DE08 mov edx, [esp+0x3C]
        Push(c, c.ecx);  // 0045DE0C push ecx
        Push(c, c.edx);  // 0045DE0D push edx
        c.edx = R32(c.esp + 0x3Cu);  // 0045DE0E mov edx, [esp+0x3C]
        c.ecx = c.esp + 0x40u;  // 0045DE12 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 0045DE16 push ecx
        Push(c, c.edx);  // 0045DE17 push edx
        c.ecx = c.eax;  // 0045DE18 mov ecx, eax
        CallAt(c, 0x0045D090, 0x0045DE1F);  // 0045DE1A call 0x0045D090
        goto loc_0045DE23;  // 0045DE1F jmp 0x0045DE23
    }
    c.eax = 0u;  // 0045DE21 xor eax, eax
loc_0045DE23:
    c.ecx = R32(c.esp + 0x14u);  // 0045DE23 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045DE27 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045DE2B push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045DE2C mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045DE30 push eax
    c.eax = R32(c.esp + 0x28u);  // 0045DE31 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045DE35 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045DE36 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045DE3A push eax
    Push(c, c.ecx);  // 0045DE3B push ecx
    Push(c, c.edx);  // 0045DE3C push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045DE3D mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045DE4B);  // 0045DE45 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045DE4B mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045DE4F mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045DE56 add esp, 0x28
    return Ret(c);  // 0045DE59 ret
}

// Scr_StartThread_ent_arrent_vec_i_PROLOGUE (0045DE60): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_arrent_vec_i_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045DE60 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045DE62 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045DE67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045DE6D push eax
    W32(c.fs_base, c.esp);  // 0045DE6E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045DE75 push ecx
    Push(c, 0x28u);  // 0045DE76 push 0x28
    CallAt(c, R32(0x922928u), 0x0045DE7E);  // 0045DE78 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045DE7E add esp, 0x04
    W32(c.esp, c.eax);  // 0045DE81 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045DE86 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045DE8E jz 0x0045DEB2
        c.ecx = R32(c.esp + 0x34u);  // 0045DE90 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0045DE94 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0045DE98 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045DE99 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0045DE9D push edx
        Push(c, c.ecx);  // 0045DE9E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045DE9F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0045DEA3 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0045DEA7 push edx
        Push(c, c.ecx);  // 0045DEA8 push ecx
        c.ecx = c.eax;  // 0045DEA9 mov ecx, eax
        CallAt(c, 0x0045D130, 0x0045DEB0);  // 0045DEAB call 0x0045D130
        goto loc_0045DEB4;  // 0045DEB0 jmp 0x0045DEB4
    }
    c.eax = 0u;  // 0045DEB2 xor eax, eax
loc_0045DEB4:
    c.edx = R32(c.esp + 0x14u);  // 0045DEB4 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045DEB8 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045DEBC push edx
    c.edx = R32(c.esp + 0x20u);  // 0045DEBD mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045DEC1 push eax
    c.eax = R32(c.esp + 0x30u);  // 0045DEC2 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045DEC6 push eax
    c.eax = R32(c.esp + 0x24u);  // 0045DEC7 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045DECB push ecx
    Push(c, c.edx);  // 0045DECC push edx
    Push(c, c.eax);  // 0045DECD push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045DECE mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045DEDC);  // 0045DED6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045DEDC mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045DEE0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045DEE7 add esp, 0x28
    return Ret(c);  // 0045DEEA ret
}

// Scr_StartThread_ent_arrent_hash_hash_PROLOGUE (0045DEF0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_arrent_hash_hash_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045DEF0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045DEF2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045DEF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045DEFD push eax
    W32(c.fs_base, c.esp);  // 0045DEFE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045DF05 push ecx
    Push(c, 0x20u);  // 0045DF06 push 0x20
    CallAt(c, R32(0x922928u), 0x0045DF0E);  // 0045DF08 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045DF0E add esp, 0x04
    W32(c.esp, c.eax);  // 0045DF11 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045DF16 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045DF1E jz 0x0045DF42
        c.ecx = R32(c.esp + 0x34u);  // 0045DF20 mov ecx, [esp+0x34]
        c.edx = R32(c.esp + 0x30u);  // 0045DF24 mov edx, [esp+0x30]
        Push(c, c.ecx);  // 0045DF28 push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045DF29 mov ecx, [esp+0x30]
        Push(c, c.edx);  // 0045DF2D push edx
        Push(c, c.ecx);  // 0045DF2E push ecx
        c.ecx = R32(c.esp + 0x30u);  // 0045DF2F mov ecx, [esp+0x30]
        c.edx = c.esp + 0x34u;  // 0045DF33 lea edx, [esp+0x34]
        Push(c, c.edx);  // 0045DF37 push edx
        Push(c, c.ecx);  // 0045DF38 push ecx
        c.ecx = c.eax;  // 0045DF39 mov ecx, eax
        CallAt(c, 0x0045D1C0, 0x0045DF40);  // 0045DF3B call 0x0045D1C0
        goto loc_0045DF44;  // 0045DF40 jmp 0x0045DF44
    }
    c.eax = 0u;  // 0045DF42 xor eax, eax
loc_0045DF44:
    c.edx = R32(c.esp + 0x14u);  // 0045DF44 mov edx, [esp+0x14]
    c.ecx = R32(c.esp + 0x20u);  // 0045DF48 mov ecx, [esp+0x20]
    Push(c, c.edx);  // 0045DF4C push edx
    c.edx = R32(c.esp + 0x20u);  // 0045DF4D mov edx, [esp+0x20]
    Push(c, c.eax);  // 0045DF51 push eax
    c.eax = R32(c.esp + 0x30u);  // 0045DF52 mov eax, [esp+0x30]
    Push(c, c.eax);  // 0045DF56 push eax
    c.eax = R32(c.esp + 0x24u);  // 0045DF57 mov eax, [esp+0x24]
    Push(c, c.ecx);  // 0045DF5B push ecx
    Push(c, c.edx);  // 0045DF5C push edx
    Push(c, c.eax);  // 0045DF5D push eax
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045DF5E mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045DF6C);  // 0045DF66 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045DF6C mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045DF70 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045DF77 add esp, 0x28
    return Ret(c);  // 0045DF7A ret
}

// Scr_StartThread_ent_arrvehiclenode_f_f_hash_PROLOGUE (0045E030): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_arrvehiclenode_f_f_hash_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E030 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045E032 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045E037 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E03D push eax
    W32(c.fs_base, c.esp);  // 0045E03E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E045 push ecx
    Push(c, 0x24u);  // 0045E046 push 0x24
    CallAt(c, R32(0x922928u), 0x0045E04E);  // 0045E048 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045E04E add esp, 0x04
    W32(c.esp, c.eax);  // 0045E051 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045E056 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045E05E jz 0x0045E087
        c.ecx = R32(c.esp + 0x38u);  // 0045E060 mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x34u);  // 0045E064 mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045E068 push ecx
        c.ecx = R32(c.esp + 0x34u);  // 0045E069 mov ecx, [esp+0x34]
        Push(c, c.edx);  // 0045E06D push edx
        c.edx = R32(c.esp + 0x34u);  // 0045E06E mov edx, [esp+0x34]
        Push(c, c.ecx);  // 0045E072 push ecx
        Push(c, c.edx);  // 0045E073 push edx
        c.edx = R32(c.esp + 0x34u);  // 0045E074 mov edx, [esp+0x34]
        c.ecx = c.esp + 0x38u;  // 0045E078 lea ecx, [esp+0x38]
        Push(c, c.ecx);  // 0045E07C push ecx
        Push(c, c.edx);  // 0045E07D push edx
        c.ecx = c.eax;  // 0045E07E mov ecx, eax
        CallAt(c, 0x0045D2C0, 0x0045E085);  // 0045E080 call 0x0045D2C0
        goto loc_0045E089;  // 0045E085 jmp 0x0045E089
    }
    c.eax = 0u;  // 0045E087 xor eax, eax
loc_0045E089:
    c.ecx = R32(c.esp + 0x14u);  // 0045E089 mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045E08D mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045E091 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045E092 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045E096 push eax
    c.eax = R32(c.esp + 0x28u);  // 0045E097 mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045E09B push edx
    c.edx = R32(c.esp + 0x24u);  // 0045E09C mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045E0A0 push eax
    Push(c, c.ecx);  // 0045E0A1 push ecx
    Push(c, c.edx);  // 0045E0A2 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045E0A3 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045E0B1);  // 0045E0AB call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045E0B1 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045E0B5 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045E0BC add esp, 0x28
    return Ret(c);  // 0045E0BF ret
}

// Scr_StartThread_ent_arrent_i_PROLOGUE (0045E0C0): (ent, body, arguments...) a thread functor (vtable ?) made with the interface's new (0x922928) holding the body, ent and the arguments, then started through the script interface's 0x92216C
void Scr_StartThread_ent_arrent_i_PROLOGUE(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 0045E0C0 push 0xFFFFFFFF
    Push(c, 0x33DE6Bu);  // 0045E0C2 push 0x33DE6B
    c.eax = R32(c.fs_base);  // 0045E0C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0045E0CD push eax
    W32(c.fs_base, c.esp);  // 0045E0CE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 0045E0D5 push ecx
    Push(c, 0x1Cu);  // 0045E0D6 push 0x1C
    CallAt(c, R32(0x922928u), 0x0045E0DE);  // 0045E0D8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0045E0DE add esp, 0x04
    W32(c.esp, c.eax);  // 0045E0E1 mov [esp], eax
    ua = c.eax;
    W32(c.esp + 0xCu, 0x0u);  // 0045E0E6 mov dword ptr [esp+0x0C], 0x00
    if (ua != 0) {  // 0045E0EE jz 0x0045E10D
        c.ecx = R32(c.esp + 0x30u);  // 0045E0F0 mov ecx, [esp+0x30]
        c.edx = R32(c.esp + 0x2Cu);  // 0045E0F4 mov edx, [esp+0x2C]
        Push(c, c.ecx);  // 0045E0F8 push ecx
        Push(c, c.edx);  // 0045E0F9 push edx
        c.edx = R32(c.esp + 0x2Cu);  // 0045E0FA mov edx, [esp+0x2C]
        c.ecx = c.esp + 0x30u;  // 0045E0FE lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 0045E102 push ecx
        Push(c, c.edx);  // 0045E103 push edx
        c.ecx = c.eax;  // 0045E104 mov ecx, eax
        CallAt(c, 0x0045D340, 0x0045E10B);  // 0045E106 call 0x0045D340
        goto loc_0045E10F;  // 0045E10B jmp 0x0045E10F
    }
    c.eax = 0u;  // 0045E10D xor eax, eax
loc_0045E10F:
    c.ecx = R32(c.esp + 0x14u);  // 0045E10F mov ecx, [esp+0x14]
    c.edx = R32(c.esp + 0x28u);  // 0045E113 mov edx, [esp+0x28]
    Push(c, c.ecx);  // 0045E117 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 0045E118 mov ecx, [esp+0x20]
    Push(c, c.eax);  // 0045E11C push eax
    c.eax = R32(c.esp + 0x28u);  // 0045E11D mov eax, [esp+0x28]
    Push(c, c.edx);  // 0045E121 push edx
    c.edx = R32(c.esp + 0x24u);  // 0045E122 mov edx, [esp+0x24]
    Push(c, c.eax);  // 0045E126 push eax
    Push(c, c.ecx);  // 0045E127 push ecx
    Push(c, c.edx);  // 0045E128 push edx
    W32(c.esp + 0x24u, 0xFFFFFFFFu);  // 0045E129 mov dword ptr [esp+0x24], 0xFFFFFFFF
    CallAt(c, R32(0x92216Cu), 0x0045E137);  // 0045E131 call [0x0092216C]
    c.ecx = R32(c.esp + 0x1Cu);  // 0045E137 mov ecx, [esp+0x1C]
    W32(c.fs_base, c.ecx);  // 0045E13B mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x28u;  // 0045E142 add esp, 0x28
    return Ret(c);  // 0045E145 ret
}

// AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_DeletingDtor (0045E360): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Dtor) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_DeletingDtor(X86Context& c) {
    Push(c, c.esi);  // 0045E360 push esi
    c.esi = c.ecx;  // 0045E361 mov esi, ecx
    CallAt(c, 0x0045E380, 0x0045E368);  // 0045E363 call 0x0045E380
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045E36D jz 0x0045E379
        Push(c, c.esi);  // 0045E36F push esi
        CallAt(c, R32(0x92292Cu), 0x0045E376);  // 0045E370 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045E376 add esp, 0x04
    }
    c.eax = c.esi;  // 0045E379 mov eax, esi
    c.esi = Pop(c);  // 0045E37B pop esi
    return Ret(c, 0x4);  // 0045E37C ret 0x04
}

// AeThreadFunctor_PROLOGUE_DeletingDtor_6 (0045E430): (ecx functor, flags; ret 4) its destructor (AeThreadFunctor_PROLOGUE_Dtor_6) run and the functor freed (the interface's delete 0x92292C) when flags bit 0 is set; returns the functor
void AeThreadFunctor_PROLOGUE_DeletingDtor_6(X86Context& c) {
    Push(c, c.esi);  // 0045E430 push esi
    c.esi = c.ecx;  // 0045E431 mov esi, ecx
    CallAt(c, 0x0045E3E0, 0x0045E438);  // 0045E433 call 0x0045E3E0
    if ((uint32_t(R8(c.esp + 0x8u)) & 0x1u) != 0) {  // 0045E43D jz 0x0045E449
        Push(c, c.esi);  // 0045E43F push esi
        CallAt(c, R32(0x92292Cu), 0x0045E446);  // 0045E440 call [0x0092292C]
        c.esp = c.esp + 0x4u;  // 0045E446 add esp, 0x04
    }
    c.eax = c.esi;  // 0045E449 mov eax, esi
    c.esi = Pop(c);  // 0045E44B pop esi
    return Ret(c, 0x4);  // 0045E44C ret 0x04
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0041A570) { decomp::BroLvl_prologue_PlayAlias54E3B2B6(ctx); }
DECOMP_FUNC(0041A600) { decomp::BroLvl_prologue_Iface1C4ByStringThenDelete(ctx); }
DECOMP_FUNC(0041A700) { decomp::BroLvl_prologue_Iface320WithText(ctx); }
DECOMP_FUNC(0041AA00) { decomp::BroLvl_prologue_RandomManDownMedicLine(ctx); }
DECOMP_FUNC(0041AA50) { decomp::BroLvl_prologue_InitVehicleSpawners(ctx); }
DECOMP_FUNC(0041B910) { decomp::BroLvl_prologue_LevelApi_IsAnimType(ctx); }
DECOMP_FUNC(0041CF10) { decomp::BroLvl_prologue_IfaceC44Event1Driver(ctx); }
DECOMP_FUNC(0041D850) { decomp::BroLvl_prologue_StanceAtMost(ctx); }
DECOMP_FUNC(0041FDD0) { decomp::BroLvl_prologue_Iface4C0AtEntOrigin(ctx); }
DECOMP_FUNC(004205B0) { decomp::BroLvl_prologue_ClearDeathCallbacksAndDelete(ctx); }
DECOMP_FUNC(00420B70) { decomp::BroLvl_prologue_Iface428AtEntOrigin(ctx); }
DECOMP_FUNC(00422BA0) { decomp::ScrField_h714cea67_IsSet_PROLOGUE(ctx); }
DECOMP_FUNC(00422C90) { decomp::ScrField_stuka_wing_IsDefined_PROLOGUE(ctx); }
DECOMP_FUNC(00422E90) { decomp::ScrField_hfd2768ea_IsDefined_PROLOGUE(ctx); }
DECOMP_FUNC(00422FD0) { decomp::ScrField_tank_firing_IsDefined_PROLOGUE(ctx); }
DECOMP_FUNC(004264B0) { decomp::Bro_prologue__Health_Reset(ctx); }
DECOMP_FUNC(0042F8B0) { decomp::BroLvl_prologue_StartThread41FBE0(ctx); }
DECOMP_FUNC(00432D30) { decomp::ScrField_tank_targets_IsDefined_PROLOGUE(ctx); }
DECOMP_FUNC(0043D350) { decomp::BroLvl_prologue_RemoveEntArrayFE9BB316(ctx); }
DECOMP_FUNC(00458CE0) { decomp::BroLvl_prologue_StringAppendVec(ctx); }
DECOMP_FUNC(00459020) { decomp::AeThreadFunctor2_ent_vec_Invoke(ctx); }
DECOMP_FUNC(00459050) { decomp::AeThreadFunctor5_ent_i_f_i_i_Invoke(ctx); }
DECOMP_FUNC(00459070) { decomp::AeThreadFunctor3_ent_ent_ent_Invoke(ctx); }
DECOMP_FUNC(00459090) { decomp::AeThreadFunctor2_ent_i_Invoke(ctx); }
DECOMP_FUNC(004590B0) { decomp::AeThreadFunctor2_ent_ent_Invoke(ctx); }
DECOMP_FUNC(00459160) { decomp::AeThreadFunctor6_ent_str_str_f_f_b_PROLOGUE_Invoke(ctx); }
DECOMP_FUNC(00459240) { decomp::AeThreadFunctor2_ent_str_Invoke(ctx); }
DECOMP_FUNC(00459270) { decomp::AeThreadFunctor4_ent_ent_f_f_Invoke(ctx); }
DECOMP_FUNC(00459290) { decomp::AeThreadFunctor3_ent_i_f_Invoke(ctx); }
DECOMP_FUNC(004592B0) { decomp::AeThreadFunctor3_ent_b_b_Invoke(ctx); }
DECOMP_FUNC(00459360) { decomp::AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_Invoke(ctx); }
DECOMP_FUNC(004593C0) { decomp::AeThreadFunctor4_ent_ent_hash_ent_Invoke(ctx); }
DECOMP_FUNC(004593F0) { decomp::AeThreadFunctor8_ent_ent_hash_i_i_i_f_f_Invoke(ctx); }
DECOMP_FUNC(00459420) { decomp::AeThreadFunctor4_ent_i_i_b_Invoke(ctx); }
DECOMP_FUNC(004594B0) { decomp::AeThreadFunctor3_ent_str_f_Invoke(ctx); }
DECOMP_FUNC(004594E0) { decomp::AeThreadFunctor2_ent_b_Invoke(ctx); }
DECOMP_FUNC(00459500) { decomp::AeThreadFunctor4_ent_vec_f_hash_Invoke(ctx); }
DECOMP_FUNC(004595B0) { decomp::AeThreadFunctor4_ent_vec_vec_vec_Invoke(ctx); }
DECOMP_FUNC(00459610) { decomp::AeThreadFunctor8_ent_f_f_f_f_f_f_hash_Invoke(ctx); }
DECOMP_FUNC(00459640) { decomp::AeThreadFunctor4_ent_pathnode_vec_hash_Invoke(ctx); }
DECOMP_FUNC(00459720) { decomp::AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_Invoke(ctx); }
DECOMP_FUNC(00459830) { decomp::AeThreadFunctor3_ent_str_str_PROLOGUE_Invoke(ctx); }
DECOMP_FUNC(004598A0) { decomp::AeThreadFunctor5_ent_vec_f_f_b_Invoke(ctx); }
DECOMP_FUNC(00459970) { decomp::AeThreadFunctor5_ent_vec_f_str_f_Invoke(ctx); }
DECOMP_FUNC(00459A30) { decomp::AeThreadFunctor4_ent_str_f_f_Invoke(ctx); }
DECOMP_FUNC(00459AF0) { decomp::AeThreadFunctor4_ent_vec_f_str_Invoke(ctx); }
DECOMP_FUNC(00459B40) { decomp::AeThreadFunctor3_ent_vec_i_Invoke(ctx); }
DECOMP_FUNC(00459BE0) { decomp::AeThreadFunctor3_ent_ent_str_Invoke(ctx); }
DECOMP_FUNC(00459C20) { decomp::AeThreadFunctor4_ent_ent_vec_hash_Invoke(ctx); }
DECOMP_FUNC(00459C60) { decomp::AeThreadFunctor4_ent_i_f_f_Invoke(ctx); }
DECOMP_FUNC(00459C80) { decomp::AeThreadFunctor3_ent_ent_hash_Invoke(ctx); }
DECOMP_FUNC(00459CA0) { decomp::AeThreadFunctor3_ent_pathnode_b_Invoke(ctx); }
DECOMP_FUNC(00459CC0) { decomp::AeThreadFunctor3_ent_f_ent_Invoke(ctx); }
DECOMP_FUNC(00459CE0) { decomp::AeThreadFunctor4_ent_vec_f_b_Invoke(ctx); }
DECOMP_FUNC(00459D20) { decomp::AeThreadFunctor4_ent_vec_vec_f_Invoke(ctx); }
DECOMP_FUNC(00459D70) { decomp::AeThreadFunctor3_ent_vec_vec_Invoke(ctx); }
DECOMP_FUNC(00459E40) { decomp::AeThreadFunctor3_ent_vec_str_Invoke(ctx); }
DECOMP_FUNC(00459F00) { decomp::AeThreadFunctor3_ent_b_str_Invoke(ctx); }
DECOMP_FUNC(00459F30) { decomp::AeThreadFunctor7_ent_i_f_f_i_i_i_Invoke(ctx); }
DECOMP_FUNC(00459FF0) { decomp::AeThreadFunctor6_ent_ent_vec_vec_vec_vec_Invoke(ctx); }
DECOMP_FUNC(0045A0E0) { decomp::AeThreadFunctor7_ent_hash_vec_vec_hash_f_f_Invoke(ctx); }
DECOMP_FUNC(0045A1C0) { decomp::AeThreadFunctor9_ent_hash_vec_i_i_f_f_f_f_Invoke(ctx); }
DECOMP_FUNC(0045A210) { decomp::AeThreadFunctor5_ent_ent_f_f_f_Invoke(ctx); }
DECOMP_FUNC(0045A4D0) { decomp::AeThreadFunctor1_ent_Invoke(ctx); }
DECOMP_FUNC(0045A540) { decomp::Scr_StartThread_ent_vec_PROLOGUE(ctx); }
DECOMP_FUNC(0045A5B0) { decomp::Scr_StartThread_ent_i_f_i_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045A620) { decomp::Scr_StartThread_ent_ent_ent_PROLOGUE(ctx); }
DECOMP_FUNC(0045A680) { decomp::Scr_StartThread_ent_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045A6D0) { decomp::Scr_StartThread_ent_ent_PROLOGUE(ctx); }
DECOMP_FUNC(0045A720) { decomp::Scr_StartThread_ent_str_str_f_f_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045A7C0) { decomp::Scr_StartThread_ent_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045A850) { decomp::Scr_StartThread_ent_ent_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045A8C0) { decomp::Scr_StartThread_ent_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045A920) { decomp::Scr_StartThread_ent_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045A970) { decomp::Scr_StartThread_ent_b_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045A9D0) { decomp::Scr_StartThread_ent_ent_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045AA30) { decomp::Scr_StartThread_ent_ent_hash_str_ent_ent_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045AAD0) { decomp::Scr_StartThread_ent_pathnode_PROLOGUE(ctx); }
DECOMP_FUNC(0045AB20) { decomp::Scr_StartThread_ent_ent_hash_i_i_i_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045ABB0) { decomp::Scr_StartThread_ent_i_i_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045AC20) { decomp::Scr_StartThread_ent_str_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045ACB0) { decomp::Scr_BeginThread_ent_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045AD10) { decomp::Scr_StartThread_ent_vec_f_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045AD90) { decomp::Scr_StartThread_ent_ent_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045ADF0) { decomp::Scr_StartThread_ent_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045AE40) { decomp::Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045AED0) { decomp::Scr_StartThread_ent_pathnode_vec_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045AF50) { decomp::Scr_StartThread_ent_str_str_i_str_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045AFF0) { decomp::Scr_StartThread_ent_str_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045B080) { decomp::Scr_StartThread_ent_vec_f_f_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045B100) { decomp::Scr_StartThread_ent_vec_f_str_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045B190) { decomp::Scr_StartThread_ent_str_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045B220) { decomp::Scr_StartThread_ent_vec_f_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045B350) { decomp::Scr_StartThread_ent_hash_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045B3B0) { decomp::Scr_StartThread_ent_ent_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045B440) { decomp::Scr_StartThread_ent_vec_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045B4C0) { decomp::Scr_StartThread_ent_i_f_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045B530) { decomp::Scr_StartThread_ent_ent_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045B590) { decomp::Scr_StartThread_ent_f_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045B5F0) { decomp::Scr_StartThread_ent_vec_f_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045B670) { decomp::Scr_StartThread_ent_vec_vec_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045B700) { decomp::Scr_StartThread_ent_vec_vec_PROLOGUE(ctx); }
DECOMP_FUNC(0045B780) { decomp::Scr_StartThread_ent_vec_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045B810) { decomp::Scr_StartThread_ent_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045B860) { decomp::Scr_StartThread_ent_b_str_PROLOGUE(ctx); }
DECOMP_FUNC(0045B8F0) { decomp::Scr_StartThread_ent_i_f_f_i_i_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045B970) { decomp::Scr_StartThread_ent_ent_vec_vec_vec_vec_PROLOGUE(ctx); }
DECOMP_FUNC(0045B9E0) { decomp::Scr_StartThread_ent_hash_vec_vec_hash_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045BA50) { decomp::Scr_StartThread_ent_hash_vec_i_i_f_f_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045BAC0) { decomp::Scr_StartThread_ent_vec_hash_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045BB40) { decomp::Scr_StartThread_ent_ent_f_f_f_PROLOGUE(ctx); }
DECOMP_FUNC(0045BBB0) { decomp::Scr_StartThread_ent_i_ent_PROLOGUE(ctx); }
DECOMP_FUNC(0045BDC0) { decomp::AeThreadFunctor_PROLOGUE_DeletingDtor(ctx); }
DECOMP_FUNC(0045BDE0) { decomp::AeThreadFunctor7_ent_ent_hash_str_ent_ent_b_PROLOGUE_DeletingDtor(ctx); }
DECOMP_FUNC(0045BE60) { decomp::AeThreadFunctor_PROLOGUE_DeletingDtor_2(ctx); }
DECOMP_FUNC(0045BE80) { decomp::AeThreadFunctor6_ent_str_str_i_str_str_PROLOGUE_DeletingDtor(ctx); }
DECOMP_FUNC(0045BF60) { decomp::AeThreadFunctor_PROLOGUE_DeletingDtor_3(ctx); }
DECOMP_FUNC(0045C020) { decomp::AeThreadFunctor_PROLOGUE_DeletingDtor_4(ctx); }
DECOMP_FUNC(0045C040) { decomp::AeThreadFunctor_PROLOGUE_DeletingDtor_5(ctx); }
DECOMP_FUNC(0045C0B0) { decomp::AeThreadFunctor3_ent_vec_str_PROLOGUE_DeletingDtor(ctx); }
DECOMP_FUNC(0045DBC0) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_Invoke(ctx); }
DECOMP_FUNC(0045DC50) { decomp::AeThreadFunctor4_ent_arrent_vec_i_Invoke(ctx); }
DECOMP_FUNC(0045DCB0) { decomp::AeThreadFunctor4_ent_arrent_hash_hash_Invoke(ctx); }
DECOMP_FUNC(0045DCF0) { decomp::AeThreadFunctor4_ent_arrvec_hash_hash_Invoke(ctx); }
DECOMP_FUNC(0045DD30) { decomp::AeThreadFunctor5_ent_arrvehiclenode_f_f_hash_Invoke(ctx); }
DECOMP_FUNC(0045DD80) { decomp::AeThreadFunctor3_ent_arrent_i_Invoke(ctx); }
DECOMP_FUNC(0045DDC0) { decomp::Scr_StartThread_ent_arrent_str_i_f_f_b_PROLOGUE(ctx); }
DECOMP_FUNC(0045DE60) { decomp::Scr_StartThread_ent_arrent_vec_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045DEF0) { decomp::Scr_StartThread_ent_arrent_hash_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045E030) { decomp::Scr_StartThread_ent_arrvehiclenode_f_f_hash_PROLOGUE(ctx); }
DECOMP_FUNC(0045E0C0) { decomp::Scr_StartThread_ent_arrent_i_PROLOGUE(ctx); }
DECOMP_FUNC(0045E360) { decomp::AeThreadFunctor7_ent_arrent_str_i_f_f_b_PROLOGUE_DeletingDtor(ctx); }
DECOMP_FUNC(0045E430) { decomp::AeThreadFunctor_PROLOGUE_DeletingDtor_6(ctx); }
