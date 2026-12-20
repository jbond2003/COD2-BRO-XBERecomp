// script / OMAHEACH mission section, agent 1 round 74: omaheach level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_omaha_beach_WaitTillLoop_694380 (00694380): a piece of FUN_006942a0 (+0xE0); the texts Water_Surf, sound_done; calls ScriptString_FromText, Scr_HashName, ScriptString_Release, Scr_WaitTill; the script interface's 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitTillLoop_694380(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00694380 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00694386 push 0xFFFFFFFF
    Push(c, 0x35B852u);  // 00694388 push 0x35B852
    Push(c, c.eax);  // 0069438D push eax
    W32(c.fs_base, c.esp);  // 0069438E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00694395 sub esp, 0x08
    Push(c, c.ebx);  // 00694398 push ebx
    Push(c, c.esi);  // 00694399 push esi
    Push(c, c.edi);  // 0069439A push edi
    c.edi = R32(c.esp + 0x24u);  // 0069439B mov edi, [esp+0x24]
    c.ebx = 0x4DCDBD16u;  // 0069439F mov ebx, 0x4DCDBD16
    goto loc_006943B0;  // 006943A4 jmp 0x006943B0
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

// BroLvl_omaha_beach_WaitNotify_694F50 (00694F50): a piece of FUN_00694c00 (+0x350); the texts death, mine1_start; calls ScrWait_NotifyName, Scr_HashName; the script interface's 0x922B8C, 0x922520, 0x9221A4
void BroLvl_omaha_beach_WaitNotify_694F50(X86Context& c) {
    Push(c, c.ecx);  // 00694F50 push ecx
    Push(c, c.esi);  // 00694F51 push esi
    c.esi = R32(c.esp + 0x10u);  // 00694F52 mov esi, [esp+0x10]
    Push(c, 0x1u);  // 00694F56 push 0x01
    Push(c, c.esi);  // 00694F58 push esi
    CallAt(c, R32(0x922B8Cu), 0x00694F5F);  // 00694F59 call [0x00922B8C]
    Push(c, 0x0u);  // 00694F5F push 0x00
    Push(c, c.esi);  // 00694F61 push esi
    CallAt(c, R32(0x922520u), 0x00694F68);  // 00694F62 call [0x00922520]
    c.esp = c.esp + 0x10u;  // 00694F68 add esp, 0x10
    Push(c, 0x831F60u);  // 00694F6B push 0x831F60
    Push(c, c.ecx);  // 00694F70 push ecx
    c.ecx = c.esp;  // 00694F71 mov ecx, esp
    W32(c.ecx, c.eax);  // 00694F73 mov [ecx], eax
    CallAt(c, 0x0011E750, 0x00694F7A);  // 00694F75 call 0x0011E750
    c.eax = R32(0x921F94u);  // 00694F7A mov eax, [0x00921F94]
    c.edx = R32(c.eax + 0x89Cu);  // 00694F7F mov edx, [eax+0x89C]
    c.esp = c.esp + 0x8u;  // 00694F85 add esp, 0x08
    c.edx = c.edx - 1u;  // 00694F88 dec edx
    W32(c.eax + 0x89Cu, c.edx);  // 00694F89 mov [eax+0x89C], edx
    c.eax = R32(0x921F94u);  // 00694F8F mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x89Cu);  // 00694F94 mov ecx, [eax+0x89C]
    if (int32_t(c.ecx) <= 0) {  // 00694F9C jnle 0x00694FBF
        c.esi = c.eax + 0x4u;  // 00694F9E lea esi, [eax+0x04]
        c.eax = c.esp + 0x4u;  // 00694FA1 lea eax, [esp+0x04]
        Push(c, 0x815D6Cu);  // 00694FA5 push 0x815D6C
        Push(c, c.eax);  // 00694FAA push eax
        CallAt(c, 0x0011D890, 0x00694FB0);  // 00694FAB call 0x0011D890
        c.ecx = R32(c.eax);  // 00694FB0 mov ecx, [eax]
        c.edx = R32(c.esi);  // 00694FB2 mov edx, [esi]
        Push(c, c.ecx);  // 00694FB4 push ecx
        Push(c, c.edx);  // 00694FB5 push edx
        CallAt(c, R32(0x9221A4u), 0x00694FBC);  // 00694FB6 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 00694FBC add esp, 0x10
    }
    c.esi = Pop(c);  // 00694FBF pop esi
    c.ecx = Pop(c);  // 00694FC0 pop ecx
    return Ret(c);  // 00694FC1 ret
}

// BroLvl_omaha_beach_WaitLoop_6952B0 (006952B0): a piece of FUN_00695160 (+0x150); the texts barricade_explode; calls Scr_EndOnString, Scr_Wait; the script interface's 0x922B20, 0x9222CC, 0x9222D4; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitLoop_6952B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921F94u);  // 006952B0 mov eax, [0x00921F94]
    c.esp = c.esp - 0x18u;  // 006952B5 sub esp, 0x18
    ua = c.eax;
    Push(c, c.esi);  // 006952BA push esi
    if (ua != 0) {  // 006952BB jz 0x006952C2
        c.eax = c.eax + 0x4u;  // 006952BD add eax, 0x04
        goto loc_006952C4;  // 006952C0 jmp 0x006952C4
    }
    c.eax = 0u;  // 006952C2 xor eax, eax
loc_006952C4:
    c.eax = R32(c.eax);  // 006952C4 mov eax, [eax]
    Push(c, 0x815DA0u);  // 006952C6 push 0x815DA0
    Push(c, c.ecx);  // 006952CB push ecx
    c.ecx = c.esp;  // 006952CC mov ecx, esp
    W32(c.ecx, c.eax);  // 006952CE mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006952D5);  // 006952D0 call 0x0011D930
    c.esi = R32(c.esp + 0x28u);  // 006952D5 mov esi, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006952D9 add esp, 0x08
    c.esp = c.esp;  // 006952DC lea esp, [esp]
loc_006952E0:
    c.ecx = c.esp + 0x10u;  // 006952E0 lea ecx, [esp+0x10]
    Push(c, c.esi);  // 006952E4 push esi
    Push(c, c.ecx);  // 006952E5 push ecx
    CallAt(c, R32(0x922B20u), 0x006952EC);  // 006952E6 call [0x00922B20]
    c.edx = R32(c.eax);  // 006952EC mov edx, [eax]
    W32(c.esp + 0xCu, c.edx);  // 006952EE mov [esp+0x0C], edx
    c.ecx = R32(c.eax + 0x4u);  // 006952F2 mov ecx, [eax+0x04]
    W32(c.esp + 0x10u, c.ecx);  // 006952F5 mov [esp+0x10], ecx
    c.edx = R32(c.eax + 0x8u);  // 006952F9 mov edx, [eax+0x08]
    c.ecx = R32(0x921F94u);  // 006952FC mov ecx, [0x00921F94]
    c.eax = c.esp + 0xCu;  // 00695302 lea eax, [esp+0x0C]
    W32(c.esp + 0x14u, c.edx);  // 00695306 mov [esp+0x14], edx
    c.edx = R32(c.ecx + 0x850u);  // 0069530A mov edx, [ecx+0x850]
    Push(c, c.eax);  // 00695310 push eax
    Push(c, c.edx);  // 00695311 push edx
    CallAt(c, R32(0x9222CCu), 0x00695318);  // 00695312 call [0x009222CC]
    c.eax = R32(0x921F94u);  // 00695318 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x850u);  // 0069531D mov ecx, [eax+0x850]
    Push(c, c.ecx);  // 00695323 push ecx
    CallAt(c, R32(0x9222D4u), 0x0069532A);  // 00695324 call [0x009222D4]
    Push(c, 0x3F333333u);  // 0069532A push 0x3F333333
    CallAt(c, 0x0011E4F0, 0x00695334);  // 0069532F call 0x0011E4F0
    c.esp = c.esp + 0x18u;  // 00695334 add esp, 0x18
    goto loc_006952E0;  // 00695337 jmp 0x006952E0
}

// BroLvl_omaha_beach_WaitTill_695340 (00695340): the texts end_mortar; calls Scr_EndOnString, Scr_WaitTill, Scr_HashName; the script interface's 0x9221A4, 0x9225D4, 0x922D14
void BroLvl_omaha_beach_WaitTill_695340(X86Context& c) {
    Push(c, c.esi);  // 00695340 push esi
    c.esi = R32(c.esp + 0xCu);  // 00695341 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 00695345 push edi
    Push(c, 0x815DB4u);  // 00695346 push 0x815DB4
    Push(c, c.ecx);  // 0069534B push ecx
    c.eax = c.esp;  // 0069534C mov eax, esp
    W32(c.eax, c.esi);  // 0069534E mov [eax], esi
    CallAt(c, 0x0011D930, 0x00695355);  // 00695350 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00695355 add esp, 0x08
    c.eax = 0xE2A210CFu;  // 00695358 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0069535D push eax
    Push(c, c.ecx);  // 0069535E push ecx
    c.ecx = R32(c.esp + 0x14u);  // 0069535F mov ecx, [esp+0x14]
    c.eax = c.esp;  // 00695363 mov eax, esp
    W32(c.eax, c.ecx);  // 00695365 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0069536C);  // 00695367 call 0x0011E570
    c.edx = c.esp + 0x18u;  // 0069536C lea edx, [esp+0x18]
    Push(c, 0x815DB4u);  // 00695370 push 0x815DB4
    Push(c, c.edx);  // 00695375 push edx
    CallAt(c, 0x0011D890, 0x0069537B);  // 00695376 call 0x0011D890
    c.eax = R32(c.eax);  // 0069537B mov eax, [eax]
    Push(c, c.eax);  // 0069537D push eax
    Push(c, c.esi);  // 0069537E push esi
    CallAt(c, R32(0x9221A4u), 0x00695385);  // 0069537F call [0x009221A4]
    c.ecx = R32(0x8CF300u);  // 00695385 mov ecx, [0x008CF300]
    c.esi = R32(c.esp + 0x2Cu);  // 0069538B mov esi, [esp+0x2C]
    Push(c, 0x3E4CCCCDu);  // 0069538F push 0x3E4CCCCD
    Push(c, c.ecx);  // 00695394 push ecx
    Push(c, c.esi);  // 00695395 push esi
    CallAt(c, R32(0x9225D4u), 0x0069539C);  // 00695396 call [0x009225D4]
    c.edx = R32(0x8CF300u);  // 0069539C mov edx, [0x008CF300]
    c.edi = R32(c.esp + 0x3Cu);  // 006953A2 mov edi, [esp+0x3C]
    Push(c, 0x3E4CCCCDu);  // 006953A6 push 0x3E4CCCCD
    Push(c, c.edx);  // 006953AB push edx
    Push(c, c.edi);  // 006953AC push edi
    CallAt(c, R32(0x9225D4u), 0x006953B3);  // 006953AD call [0x009225D4]
    Push(c, 0x0u);  // 006953B3 push 0x00
    Push(c, c.esi);  // 006953B5 push esi
    CallAt(c, R32(0x922D14u), 0x006953BC);  // 006953B6 call [0x00922D14]
    Push(c, 0x0u);  // 006953BC push 0x00
    Push(c, c.edi);  // 006953BE push edi
    CallAt(c, R32(0x922D14u), 0x006953C5);  // 006953BF call [0x00922D14]
    c.esp = c.esp + 0x40u;  // 006953C5 add esp, 0x40
    c.edi = Pop(c);  // 006953C8 pop edi
    c.esi = Pop(c);  // 006953C9 pop esi
    return Ret(c);  // 006953CA ret
}

// BroLvl_omaha_beach_WaitLoop_69764D (0069764D): a piece of FUN_006974f0 (+0x15D); the texts NEED_LOVE, OMA_E07L04o_HAW_Nowgetupt; calls Scr_Wait, ScriptString_FromText, ScriptString_Release; the script interface's 0x9228A8, 0x922438, 0x92220C; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitLoop_69764D(X86Context& c) {
    c.ecx = c.ecx;  // 0069764D lea ecx, [ecx]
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

// BroLvl_omaha_beach_Event12ChurchGun_WaitTillLoop_69BFB0 (0069BFB0): a piece of BroLvl_omaha_beach_Event12ChurchGun (+0x390); the texts ^2 health is ; calls BroLvl_liberator_PrintAndSendMessage_OMAHEACH, Scr_WaitTill; the script interface's 0x922188, 0x922B90, 0x922B94; a loop; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_Event12ChurchGun_WaitTillLoop_69BFB0(X86Context& c) {
    Push(c, c.ebx);  // 0069BFB0 push ebx
    Push(c, c.esi);  // 0069BFB1 push esi
    c.esi = R32(c.esp + 0xCu);  // 0069BFB2 mov esi, [esp+0x0C]
    Push(c, c.edi);  // 0069BFB6 push edi
    Push(c, 0x7CFBE451u);  // 0069BFB7 push 0x7CFBE451
    Push(c, c.esi);  // 0069BFBC push esi
    CallAt(c, R32(0x922188u), 0x0069BFC3);  // 0069BFBD call [0x00922188]
    Push(c, c.esi);  // 0069BFC3 push esi
    CallAt(c, R32(0x922B90u), 0x0069BFCA);  // 0069BFC4 call [0x00922B90]
    c.edi = R32(c.esp + 0x20u);  // 0069BFCA mov edi, [esp+0x20]
    Push(c, c.edi);  // 0069BFCE push edi
    Push(c, c.esi);  // 0069BFCF push esi
    CallAt(c, R32(0x922B94u), 0x0069BFD6);  // 0069BFD0 call [0x00922B94]
    c.esp = c.esp + 0x14u;  // 0069BFD6 add esp, 0x14
    c.ebx = 0xCE270885u;  // 0069BFD9 mov ebx, 0xCE270885
    c.edi = c.edi;  // 0069BFDE mov edi, edi
loc_0069BFE0:
    Push(c, c.esi);  // 0069BFE0 push esi
    CallAt(c, R32(0x922B90u), 0x0069BFE7);  // 0069BFE1 call [0x00922B90]
    W32(c.esp + 0x14u, c.eax);  // 0069BFE7 mov [esp+0x14], eax
    c.eax = c.esp + 0x14u;  // 0069BFEB lea eax, [esp+0x14]
    Push(c, c.eax);  // 0069BFEF push eax
    Push(c, 0x816740u);  // 0069BFF0 push 0x816740
    CallAt(c, 0x006D1100, 0x0069BFFA);  // 0069BFF5 call 0x006D1100
    c.esp = c.esp + 0xCu;  // 0069BFFA add esp, 0x0C
    Push(c, c.ebx);  // 0069BFFD push ebx
    Push(c, c.ecx);  // 0069BFFE push ecx
    c.eax = c.esp;  // 0069BFFF mov eax, esp
    W32(c.eax, c.esi);  // 0069C001 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069C008);  // 0069C003 call 0x0011E570
    Push(c, c.edi);  // 0069C008 push edi
    Push(c, c.esi);  // 0069C009 push esi
    CallAt(c, R32(0x922B94u), 0x0069C010);  // 0069C00A call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 0069C010 add esp, 0x10
    goto loc_0069BFE0;  // 0069C013 jmp 0x0069BFE0
}

// BroLvl_omaha_beach_SpawnGroup_Wait_6A9360 (006A9360): a piece of BroLvl_omaha_beach_SpawnGroup (+0x3C0); calls Scr_Wait, ScriptString_Copy, BroLvl_omaha_beach_SpawnGroup, ScriptString_Release; an SEH frame
void BroLvl_omaha_beach_SpawnGroup_Wait_6A9360(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006A9360 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A9366 push 0xFFFFFFFF
    Push(c, 0x35D0FCu);  // 006A9368 push 0x35D0FC
    Push(c, c.eax);  // 006A936D push eax
    W32(c.fs_base, c.esp);  // 006A936E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x20u);  // 006A9375 mov eax, [esp+0x20]
    Push(c, c.eax);  // 006A9379 push eax
    W32(c.esp + 0xCu, 0x0u);  // 006A937A mov dword ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011E4F0, 0x006A9387);  // 006A9382 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x20u);  // 006A9387 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x1Cu);  // 006A938B mov edx, [esp+0x1C]
    c.esp = c.esp + 0x4u;  // 006A938F add esp, 0x04
    Push(c, c.ecx);  // 006A9392 push ecx
    Push(c, c.edx);  // 006A9393 push edx
    Push(c, c.ecx);  // 006A9394 push ecx
    c.eax = c.esp + 0x20u;  // 006A9395 lea eax, [esp+0x20]
    c.ecx = c.esp;  // 006A9399 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 006A939B mov [esp+0x28], esp
    Push(c, c.eax);  // 006A939F push eax
    CallAt(c, 0x0011D5E0, 0x006A93A5);  // 006A93A0 call 0x0011D5E0
    Push(c, c.ecx);  // 006A93A5 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006A93A6 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 006A93AA mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A93AC mov [esp+0x2C], esp
    W32(c.eax, c.ecx);  // 006A93B0 mov [eax], ecx
    CallAt(c, 0x006A8FA0, 0x006A93B7);  // 006A93B2 call 0x006A8FA0
    c.esp = c.esp + 0x10u;  // 006A93B7 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006A93BA lea ecx, [esp+0x14]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006A93BE mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A93CB);  // 006A93C6 call 0x0011D640
    c.ecx = R32(c.esp);  // 006A93CB mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006A93CE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006A93D5 add esp, 0x0C
    return Ret(c);  // 006A93D8 ret
}

// BroLvl_omaha_beach_RunOn_6CFE30 (006CFE30): calls BroLvl_omaha_beach_InitLevelSettings, BroLvl_omaheach_SetOceanWavesB, Scr_AddThreadImport
void BroLvl_omaha_beach_RunOn_6CFE30(X86Context& c) {
    CallAt(c, 0x006CFC50, 0x006CFE35);  // 006CFE30 call 0x006CFC50
    CallAt(c, 0x006994A0, 0x006CFE3A);  // 006CFE35 call 0x006994A0
    c.eax = R32(0x921F94u);  // 006CFE3A mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CFE41 jz 0x006CFE48
        c.ecx = c.eax + 0x4u;  // 006CFE43 lea ecx, [eax+0x04]
        goto loc_006CFE4A;  // 006CFE46 jmp 0x006CFE4A
    }
    c.ecx = 0u;  // 006CFE48 xor ecx, ecx
loc_006CFE4A:
    Push(c, c.ecx);  // 006CFE4A push ecx
    c.ecx = R32(c.ecx);  // 006CFE4B mov ecx, [ecx]
    c.eax = c.esp;  // 006CFE4D mov eax, esp
    Push(c, 0x6BD830u);  // 006CFE4F push 0x6BD830
    Push(c, 0x0u);  // 006CFE54 push 0x00
    Push(c, 0x0u);  // 006CFE56 push 0x00
    Push(c, 0x0u);  // 006CFE58 push 0x00
    Push(c, 0x0u);  // 006CFE5A push 0x00
    W32(c.eax, c.ecx);  // 006CFE5C mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006CFE63);  // 006CFE5E call 0x0011A910
    c.eax = R32(0x921F94u);  // 006CFE63 mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CFE68 add esp, 0x18
    if (c.eax != 0) {  // 006CFE6D jz 0x006CFE74
        c.eax = c.eax + 0x4u;  // 006CFE6F add eax, 0x04
        goto loc_006CFE76;  // 006CFE72 jmp 0x006CFE76
    }
    c.eax = 0u;  // 006CFE74 xor eax, eax
loc_006CFE76:
    c.edx = R32(c.eax);  // 006CFE76 mov edx, [eax]
    Push(c, c.ecx);  // 006CFE78 push ecx
    c.ecx = c.esp;  // 006CFE79 mov ecx, esp
    Push(c, 0x69C8D0u);  // 006CFE7B push 0x69C8D0
    Push(c, 0x0u);  // 006CFE80 push 0x00
    Push(c, 0x0u);  // 006CFE82 push 0x00
    Push(c, 0x0u);  // 006CFE84 push 0x00
    Push(c, 0x0u);  // 006CFE86 push 0x00
    W32(c.ecx, c.edx);  // 006CFE88 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006CFE8F);  // 006CFE8A call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006CFE8F add esp, 0x18
    return Ret(c);  // 006CFE92 ret
}

// BroLvl_omaheach_RunOn_6A47B0 (006A47B0): a piece of FUN_00430b00 (+0xA0); calls ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430BA0, 0x00430BA0, of PROLOGUE)
void BroLvl_omaheach_RunOn_6A47B0(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006A47B0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A47B6 push 0xFFFFFFFF
    Push(c, 0x35CAF2u);  // 006A47B8 push 0x35CAF2
    Push(c, c.eax);  // 006A47BD push eax
    W32(c.fs_base, c.esp);  // 006A47BE mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 006A47C5 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 006A47C9 mov edx, [esp+0x28]
    Push(c, c.eax);  // 006A47CD push eax
    Push(c, c.ecx);  // 006A47CE push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006A47CF mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006A47D3 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006A47D5 mov [esp+0x38], esp
    Push(c, c.edx);  // 006A47D9 push edx
    Push(c, c.ecx);  // 006A47DA push ecx
    W32(c.eax, c.ecx);  // 006A47DB mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 006A47DD lea eax, [esp+0x34]
    c.ecx = c.esp;  // 006A47E1 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 006A47E3 mov [esp+0x40], esp
    Push(c, c.eax);  // 006A47E7 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006A47E8 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006A47F5);  // 006A47F0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006A47F5 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A47F9 push ecx
    c.edx = c.esp + 0x28u;  // 006A47FA lea edx, [esp+0x28]
    Push(c, c.edx);  // 006A47FE push edx
    Push(c, c.ecx);  // 006A47FF push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006A4800 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006A4804 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006A4806 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 006A480A mov [eax], ecx
    CallAt(c, 0x001784C0, 0x006A4811);  // 006A480C call 0x001784C0
    c.eax = R32(c.esp + 0x30u);  // 006A4811 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 006A4815 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006A481A mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 006A481F jz 0x006A482A
        Push(c, c.eax);  // 006A4821 push eax
        CallAt(c, 0x002F5E10, 0x006A4827);  // 006A4822 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A4827 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 006A482A lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006A482E mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A483B);  // 006A4836 call 0x0011D640
    c.ecx = R32(c.esp);  // 006A483B mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006A483E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006A4845 add esp, 0x0C
    return Ret(c);  // 006A4848 ret
}

// BroLvl_omaheach_RunOn_6A8D50 (006A8D50): a piece of FUN_00430b00 (+0xA0); calls ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430BA0, 0x00430BA0, of PROLOGUE)
void BroLvl_omaheach_RunOn_6A8D50(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 006A8D50 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A8D56 push 0xFFFFFFFF
    Push(c, 0x35D08Cu);  // 006A8D58 push 0x35D08C
    Push(c, c.eax);  // 006A8D5D push eax
    W32(c.fs_base, c.esp);  // 006A8D5E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 006A8D65 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 006A8D69 mov edx, [esp+0x28]
    Push(c, c.eax);  // 006A8D6D push eax
    Push(c, c.ecx);  // 006A8D6E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006A8D6F mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006A8D73 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 006A8D75 mov [esp+0x38], esp
    Push(c, c.edx);  // 006A8D79 push edx
    Push(c, c.ecx);  // 006A8D7A push ecx
    W32(c.eax, c.ecx);  // 006A8D7B mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 006A8D7D lea eax, [esp+0x34]
    c.ecx = c.esp;  // 006A8D81 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 006A8D83 mov [esp+0x40], esp
    Push(c, c.eax);  // 006A8D87 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 006A8D88 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x006A8D95);  // 006A8D90 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 006A8D95 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 006A8D99 push ecx
    c.edx = c.esp + 0x28u;  // 006A8D9A lea edx, [esp+0x28]
    Push(c, c.edx);  // 006A8D9E push edx
    Push(c, c.ecx);  // 006A8D9F push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006A8DA0 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 006A8DA4 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 006A8DA6 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 006A8DAA mov [eax], ecx
    CallAt(c, 0x001784C0, 0x006A8DB1);  // 006A8DAC call 0x001784C0
    c.eax = R32(c.esp + 0x30u);  // 006A8DB1 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 006A8DB5 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 006A8DBA mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 006A8DBF jz 0x006A8DCA
        Push(c, c.eax);  // 006A8DC1 push eax
        CallAt(c, 0x002F5E10, 0x006A8DC7);  // 006A8DC2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A8DC7 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 006A8DCA lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006A8DCE mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A8DDB);  // 006A8DD6 call 0x0011D640
    c.ecx = R32(c.esp);  // 006A8DDB mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006A8DDE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006A8DE5 add esp, 0x0C
    return Ret(c);  // 006A8DE8 ret
}

// BroLvl_omaheach_RunOn_6A49A0 (006A49A0): calls ScriptString_Copy, FUN_00430c40, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_437EC0, 0x00437EC0, of PROLOGUE)
void BroLvl_omaheach_RunOn_6A49A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006A49A0 push 0xFFFFFFFF
    Push(c, 0x35CB1Eu);  // 006A49A2 push 0x35CB1E
    c.eax = R32(c.fs_base);  // 006A49A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A49AD push eax
    W32(c.fs_base, c.esp);  // 006A49AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006A49B5 push ecx
    c.ecx = R32(0x922EA4u);  // 006A49B6 mov ecx, [0x00922EA4]
    c.edx = R32(0x922E84u);  // 006A49BC mov edx, [0x00922E84]
    c.eax = 0u;  // 006A49C2 xor eax, eax
    SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006A49C4 mov al, byte ptr [0x00922ED0]
    W32(c.esp + 0xCu, 0x0u);  // 006A49C9 mov dword ptr [esp+0x0C], 0x00
    Push(c, c.eax);  // 006A49D1 push eax
    Push(c, c.ecx);  // 006A49D2 push ecx
    Push(c, c.ecx);  // 006A49D3 push ecx
    c.eax = c.esp;  // 006A49D4 mov eax, esp
    W32(c.eax, c.edx);  // 006A49D6 mov [eax], edx
    c.eax = R32(c.esp + 0x30u);  // 006A49D8 mov eax, [esp+0x30]
    W32(c.esp + 0xCu, c.esp);  // 006A49DC mov [esp+0x0C], esp
    Push(c, c.eax);  // 006A49E0 push eax
    Push(c, c.ecx);  // 006A49E1 push ecx
    c.edx = c.esp + 0x34u;  // 006A49E2 lea edx, [esp+0x34]
    c.ecx = c.esp;  // 006A49E6 mov ecx, esp
    W32(c.esp + 0x38u, c.esp);  // 006A49E8 mov [esp+0x38], esp
    Push(c, c.edx);  // 006A49EC push edx
    CallAt(c, 0x0011D5E0, 0x006A49F2);  // 006A49ED call 0x0011D5E0
    c.eax = R32(c.esp + 0x30u);  // 006A49F2 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 006A49F6 mov edx, [esp+0x28]
    Push(c, c.eax);  // 006A49FA push eax
    Push(c, c.ecx);  // 006A49FB push ecx
    c.ecx = R32(c.esp + 0x34u);  // 006A49FC mov ecx, [esp+0x34]
    c.eax = c.esp;  // 006A4A00 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006A4A02 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006A4A06 push ecx
    W32(c.eax, c.ecx);  // 006A4A07 mov [eax], ecx
    c.eax = c.esp;  // 006A4A09 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006A4A0B mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 006A4A0F mov [eax], edx
    CallAt(c, 0x006A4850, 0x006A4A16);  // 006A4A11 call 0x006A4850
    c.esp = c.esp + 0x20u;  // 006A4A16 add esp, 0x20
    c.ecx = c.esp + 0x20u;  // 006A4A19 lea ecx, [esp+0x20]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 006A4A1D mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006A4A2A);  // 006A4A25 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 006A4A2A mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 006A4A2E mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 006A4A35 add esp, 0x10
    return Ret(c);  // 006A4A38 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00694380) { decomp::BroLvl_omaha_beach_WaitTillLoop_694380(ctx); }
DECOMP_FUNC(00694F50) { decomp::BroLvl_omaha_beach_WaitNotify_694F50(ctx); }
DECOMP_FUNC(006952B0) { decomp::BroLvl_omaha_beach_WaitLoop_6952B0(ctx); }
DECOMP_FUNC(00695340) { decomp::BroLvl_omaha_beach_WaitTill_695340(ctx); }
DECOMP_FUNC(0069764D) { decomp::BroLvl_omaha_beach_WaitLoop_69764D(ctx); }
DECOMP_FUNC(0069BFB0) { decomp::BroLvl_omaha_beach_Event12ChurchGun_WaitTillLoop_69BFB0(ctx); }
DECOMP_FUNC(006A9360) { decomp::BroLvl_omaha_beach_SpawnGroup_Wait_6A9360(ctx); }
DECOMP_FUNC(006CFE30) { decomp::BroLvl_omaha_beach_RunOn_6CFE30(ctx); }
DECOMP_FUNC(006A47B0) { decomp::BroLvl_omaheach_RunOn_6A47B0(ctx); }
DECOMP_FUNC(006A8D50) { decomp::BroLvl_omaheach_RunOn_6A8D50(ctx); }
DECOMP_FUNC(006A49A0) { decomp::BroLvl_omaheach_RunOn_6A49A0(ctx); }
