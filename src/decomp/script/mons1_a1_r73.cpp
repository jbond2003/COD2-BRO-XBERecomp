// script / MONS1 mission section, agent 1 round 73: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline uint32_t LahfOf(double a, double b) {
    const bool un = a != a || b != b;
    return ((un || a == b) ? 0x40u : 0u) | (un ? 0x4u : 0u) | 0x2u | ((un || a < b) ? 0x1u : 0u);
}
inline bool EvenParity(uint32_t v) {
    v &= 0xFF;
    v ^= v >> 4;
    v ^= v >> 2;
    v ^= v >> 1;
    return !(v & 1);
}

// BroLvl_mons1_WaitTill_6D2E50 (006D2E50): calls Scr_WaitTill; the script interface's 0x922B94
void BroLvl_mons1_WaitTill_6D2E50(X86Context& c) {
    Push(c, c.esi);  // 006D2E50 push esi
    c.esi = R32(c.esp + 0x8u);  // 006D2E51 mov esi, [esp+0x08]
    c.eax = 0xB91D07AAu;  // 006D2E55 mov eax, 0xB91D07AA
    Push(c, c.eax);  // 006D2E5A push eax
    Push(c, c.ecx);  // 006D2E5B push ecx
    c.eax = c.esp;  // 006D2E5C mov eax, esp
    W32(c.eax, c.esi);  // 006D2E5E mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D2E65);  // 006D2E60 call 0x0011E570
    c.eax = R32(c.esp + 0x14u);  // 006D2E65 mov eax, [esp+0x14]
    Push(c, c.eax);  // 006D2E69 push eax
    Push(c, c.esi);  // 006D2E6A push esi
    CallAt(c, R32(0x922B94u), 0x006D2E71);  // 006D2E6B call [0x00922B94]
    c.esp = c.esp + 0x10u;  // 006D2E71 add esp, 0x10
    c.esi = Pop(c);  // 006D2E74 pop esi
    return Ret(c);  // 006D2E75 ret
}

// BroLvl_mons1_WaitNotifyLoop_6D2EE8 (006D2EE8): a piece of FUN_006d2e80 (+0x68); the texts sound_done; calls ScrWait_NotifyName; the script interface's 0x9221E0; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitNotifyLoop_6D2EE8(X86Context& c) {
    goto loc_006D2EE8;
loc_006D2EE3:
    c.esp = c.esp + 0x8u;  // 006D2EE3 add esp, 0x08
    goto loc_006D2EF0;  // 006D2EE6 jmp 0x006D2EF0
loc_006D2EE8:
    c.esp = c.esp;  // 006D2EE8 lea esp, [esp]
loc_006D2EF0:
    c.eax = R32(0x922EC4u);  // 006D2EF0 mov eax, [0x00922EC4]
    c.ecx = R32(0x922EC8u);  // 006D2EF5 mov ecx, [0x00922EC8]
    c.edx = R32(0x922ECCu);  // 006D2EFB mov edx, [0x00922ECC]
    Push(c, 0x0u);  // 006D2F01 push 0x00
    W32(c.esp + 0xCu, c.eax);  // 006D2F03 mov [esp+0x0C], eax
    Push(c, 0x4DCDBD16u);  // 006D2F07 push 0x4DCDBD16
    c.eax = c.esp + 0x10u;  // 006D2F0C lea eax, [esp+0x10]
    W32(c.esp + 0x14u, c.ecx);  // 006D2F10 mov [esp+0x14], ecx
    Push(c, c.eax);  // 006D2F14 push eax
    c.ecx = c.esp + 0x34u;  // 006D2F15 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006D2F19 push ecx
    Push(c, c.esi);  // 006D2F1A push esi
    W32(c.esp + 0x24u, c.edx);  // 006D2F1B mov [esp+0x24], edx
    CallAt(c, R32(0x9221E0u), 0x006D2F25);  // 006D2F1F call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 006D2F25 add esp, 0x14
    Push(c, 0x808CC0u);  // 006D2F28 push 0x808CC0
    Push(c, c.ecx);  // 006D2F2D push ecx
    c.eax = c.esp;  // 006D2F2E mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006D2F30 mov [esp+0x2C], esp
    W32(c.eax, c.esi);  // 006D2F34 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006D2F3B);  // 006D2F36 call 0x0011E750
    goto loc_006D2EE3;  // 006D2F3B jmp 0x006D2EE3
}

// BroLvl_mons1_WaitTill_6D66E0 (006D66E0): calls Scr_WaitTill; the script interface's 0x9223A0
void BroLvl_mons1_WaitTill_6D66E0(X86Context& c) {
    Push(c, c.esi);  // 006D66E0 push esi
    c.esi = R32(c.esp + 0x8u);  // 006D66E1 mov esi, [esp+0x08]
    Push(c, 0x0u);  // 006D66E5 push 0x00
    Push(c, 0x1u);  // 006D66E7 push 0x01
    Push(c, 0x1u);  // 006D66E9 push 0x01
    Push(c, c.esi);  // 006D66EB push esi
    CallAt(c, R32(0x9223A0u), 0x006D66F2);  // 006D66EC call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 006D66F2 add esp, 0x10
    c.eax = 0x32304Cu;  // 006D66F5 mov eax, 0x32304C
    Push(c, c.eax);  // 006D66FA push eax
    Push(c, c.ecx);  // 006D66FB push ecx
    c.eax = c.esp;  // 006D66FC mov eax, esp
    W32(c.eax, c.esi);  // 006D66FE mov [eax], esi
    CallAt(c, 0x0011E570, 0x006D6705);  // 006D6700 call 0x0011E570
    Push(c, 0x0u);  // 006D6705 push 0x00
    Push(c, 0x0u);  // 006D6707 push 0x00
    Push(c, 0x0u);  // 006D6709 push 0x00
    Push(c, c.esi);  // 006D670B push esi
    CallAt(c, R32(0x9223A0u), 0x006D6712);  // 006D670C call [0x009223A0]
    c.esp = c.esp + 0x18u;  // 006D6712 add esp, 0x18
    c.esi = Pop(c);  // 006D6715 pop esi
    return Ret(c);  // 006D6716 ret
}

// BroLvl_mons1_WaitTill_6DEF00 (006DEF00): a piece of FUN_006dee60 (+0xA0); calls Scr_WaitTill, Scr_Wait; the script interface's 0x922214, 0x922540
void BroLvl_mons1_WaitTill_6DEF00(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(0x921FDCu);  // 006DEF00 mov eax, [0x00921FDC]
    ua = c.eax;
    Push(c, c.esi);  // 006DEF07 push esi
    if (ua != 0) {  // 006DEF08 jz 0x006DEF0F
        c.eax = c.eax + 0x4u;  // 006DEF0A add eax, 0x04
        goto loc_006DEF11;  // 006DEF0D jmp 0x006DEF11
    }
    c.eax = 0u;  // 006DEF0F xor eax, eax
loc_006DEF11:
    c.ecx = R32(c.esp + 0xCu);  // 006DEF11 mov ecx, [esp+0x0C]
    c.edx = R32(c.eax);  // 006DEF15 mov edx, [eax]
    Push(c, c.ecx);  // 006DEF17 push ecx
    Push(c, c.ecx);  // 006DEF18 push ecx
    c.ecx = c.esp;  // 006DEF19 mov ecx, esp
    W32(c.ecx, c.edx);  // 006DEF1B mov [ecx], edx
    CallAt(c, 0x0011E570, 0x006DEF22);  // 006DEF1D call 0x0011E570
    Push(c, 0x3DCCCCCDu);  // 006DEF22 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006DEF2C);  // 006DEF27 call 0x0011E4F0
    c.esi = R32(c.esp + 0x14u);  // 006DEF2C mov esi, [esp+0x14]
    Push(c, c.esi);  // 006DEF30 push esi
    CallAt(c, R32(0x922214u), 0x006DEF37);  // 006DEF31 call [0x00922214]
    c.esp = c.esp + 0x10u;  // 006DEF37 add esp, 0x10
    if (c.eax != 0) {  // 006DEF3C jz 0x006DEF48
        Push(c, c.esi);  // 006DEF3E push esi
        CallAt(c, R32(0x922540u), 0x006DEF45);  // 006DEF3F call [0x00922540]
        c.esp = c.esp + 0x4u;  // 006DEF45 add esp, 0x04
    }
    c.esi = Pop(c);  // 006DEF48 pop esi
    return Ret(c);  // 006DEF49 ret
}

// BroLvl_mons1_RunOn_6DF510 (006DF510): a piece of FUN_006df450 (+0xC0); calls FUN_006df3e0, ScriptString_Release; the script interface's 0x9221C4; an SEH frame
void BroLvl_mons1_RunOn_6DF510(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 006DF510 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006DF516 push 0xFFFFFFFF
    Push(c, 0x360361u);  // 006DF518 push 0x360361
    Push(c, c.eax);  // 006DF51D push eax
    W32(c.fs_base, c.esp);  // 006DF51E mov fs:[0x00000000], esp
    Push(c, 0x0u);  // 006DF525 push 0x00
    Push(c, 0x0u);  // 006DF527 push 0x00
    Push(c, 0x0u);  // 006DF529 push 0x00
    c.eax = c.esp + 0x1Cu;  // 006DF52B lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006DF52F push 0xD786B4C
    Push(c, c.eax);  // 006DF534 push eax
    W32(c.esp + 0x1Cu, 0x0u);  // 006DF535 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9221C4u), 0x006DF543);  // 006DF53D call [0x009221C4]
    c.ecx = R32(c.esp + 0x28u);  // 006DF543 mov ecx, [esp+0x28]
    c.esp = c.esp + 0x14u;  // 006DF547 add esp, 0x14
    Push(c, c.ecx);  // 006DF54A push ecx
    Push(c, c.ecx);  // 006DF54B push ecx
    c.ecx = c.esp;  // 006DF54C mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006DF54E mov [esp+0x1C], esp
    W32(c.ecx, c.eax);  // 006DF552 mov [ecx], eax
    CallAt(c, 0x006DF3E0, 0x006DF559);  // 006DF554 call 0x006DF3E0
    c.esp = c.esp + 0x8u;  // 006DF559 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006DF55C lea ecx, [esp+0x10]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 006DF560 mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DF56D);  // 006DF568 call 0x0011D640
    c.ecx = R32(c.esp);  // 006DF56D mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 006DF570 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 006DF577 add esp, 0x0C
    return Ret(c);  // 006DF57A ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

// BroLvl_mons1_Wait_6DF7D0 (006DF7D0): a piece of FUN_006df730 (+0xA0); calls Scr_Wait; the script interface's 0x922C5C
void BroLvl_mons1_Wait_6DF7D0(X86Context& c) {
    c.ecx = R32(c.esp + 0xCu);  // 006DF7D0 mov ecx, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006DF7D4 mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 006DF7D8 movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006DF7E5 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DF7E9 jnp 0x006DF7F4
        Push(c, c.ecx);  // 006DF7EB push ecx
        CallAt(c, 0x0011E4F0, 0x006DF7F1);  // 006DF7EC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DF7F1 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x8u);  // 006DF7F4 mov eax, [esp+0x08]
    c.ecx = R32(c.esp + 0x4u);  // 006DF7F8 mov ecx, [esp+0x04]
    Push(c, c.eax);  // 006DF7FC push eax
    Push(c, c.ecx);  // 006DF7FD push ecx
    CallAt(c, R32(0x922C5Cu), 0x006DF804);  // 006DF7FE call [0x00922C5C]
    c.esp = c.esp + 0x8u;  // 006DF804 add esp, 0x08
    return Ret(c);  // 006DF807 ret
}

// BroLvl_mons1_Wait_6DF810 (006DF810): a piece of FUN_006df730 (+0xE0); calls Scr_Wait; the script interface's 0x922C5C
void BroLvl_mons1_Wait_6DF810(X86Context& c) {
    c.ecx = R32(0x922EA4u);  // 006DF810 mov ecx, [0x00922EA4]
    Push(c, c.esi);  // 006DF816 push esi
    c.esi = R32(c.esp + 0xCu);  // 006DF817 mov esi, [esp+0x0C]
    W32(c.esp + 0xCu, c.ecx);  // 006DF81B mov [esp+0x0C], ecx
    LoadSS(c, 0, R32(c.esp + 0xCu));  // 006DF81F movss xmm0, dword ptr [esp+0x0C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006DF82C lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 006DF830 jnp 0x006DF83B
        Push(c, c.ecx);  // 006DF832 push ecx
        CallAt(c, 0x0011E4F0, 0x006DF838);  // 006DF833 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006DF838 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x8u);  // 006DF83B mov eax, [esp+0x08]
    Push(c, c.esi);  // 006DF83F push esi
    Push(c, c.eax);  // 006DF840 push eax
    CallAt(c, R32(0x922C5Cu), 0x006DF847);  // 006DF841 call [0x00922C5C]
    c.esp = c.esp + 0x8u;  // 006DF847 add esp, 0x08
    c.esi = Pop(c);  // 006DF84A pop esi
    return Ret(c);  // 006DF84B ret
}

// BroLvl_mons1_MortarRunMood_RunOn_6F4370 (006F4370): a piece of BroLvl_mons1_MortarRunMood (+0x4A0); calls BroLvl_mons1_SpawnMillTank, Scr_AddThreadImport
void BroLvl_mons1_MortarRunMood_RunOn_6F4370(X86Context& c) {
    CallAt(c, 0x006DD5C0, 0x006F4375);  // 006F4370 call 0x006DD5C0
    Push(c, c.ecx);  // 006F4375 push ecx
    c.ecx = R32(c.esp + 0x8u);  // 006F4376 mov ecx, [esp+0x08]
    c.eax = c.esp;  // 006F437A mov eax, esp
    Push(c, 0x6E3690u);  // 006F437C push 0x6E3690
    Push(c, 0x0u);  // 006F4381 push 0x00
    Push(c, 0x0u);  // 006F4383 push 0x00
    Push(c, 0x0u);  // 006F4385 push 0x00
    Push(c, 0x0u);  // 006F4387 push 0x00
    W32(c.eax, c.ecx);  // 006F4389 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x006F4390);  // 006F438B call 0x0011A910
    c.eax = R32(0x921FDCu);  // 006F4390 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 006F4395 add esp, 0x18
    if (c.eax != 0) {  // 006F439A jz 0x006F43A1
        c.eax = c.eax + 0x4u;  // 006F439C add eax, 0x04
        goto loc_006F43A3;  // 006F439F jmp 0x006F43A3
    }
    c.eax = 0u;  // 006F43A1 xor eax, eax
loc_006F43A3:
    c.edx = R32(c.eax);  // 006F43A3 mov edx, [eax]
    Push(c, c.ecx);  // 006F43A5 push ecx
    c.ecx = c.esp;  // 006F43A6 mov ecx, esp
    Push(c, 0x6F09A0u);  // 006F43A8 push 0x6F09A0
    Push(c, 0x0u);  // 006F43AD push 0x00
    Push(c, 0x0u);  // 006F43AF push 0x00
    Push(c, 0x0u);  // 006F43B1 push 0x00
    Push(c, 0x0u);  // 006F43B3 push 0x00
    W32(c.ecx, c.edx);  // 006F43B5 mov [ecx], edx
    CallAt(c, 0x0011A910, 0x006F43BC);  // 006F43B7 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 006F43BC add esp, 0x18
    return Ret(c);  // 006F43BF ret
}

// BroLvl_mons1_ss_88s_Event11_ChargeFriendlyChain_WaitLoop_6F852D (006F852D): a piece of Bro_mons1_ss_88s__Event11_ChargeFriendlyChain (+0x6D); the texts mons1_ss_88s::Event11_ChargeFriendlyChain; calls Scr_Wait, Scr_HashName; the script interface's 0x922530, 0x9221BC; a loop
void BroLvl_mons1_ss_88s_Event11_ChargeFriendlyChain_WaitLoop_6F852D(X86Context& c) {
    c.ecx = c.ecx;  // 006F852D lea ecx, [ecx]
loc_006F8530:
    Push(c, 0x3E4CCCCDu);  // 006F8530 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006F853A);  // 006F8535 call 0x0011E4F0
    c.eax = R32(0x921FFCu);  // 006F853A mov eax, [0x00921FFC]
    Push(c, c.esi);  // 006F853F push esi
    Push(c, c.eax);  // 006F8540 push eax
    CallAt(c, R32(0x922530u), 0x006F8547);  // 006F8541 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 006F8547 add esp, 0x0C
    if ((c.eax & 0xFF) != 0) goto loc_006F8530;  // 006F854C jnz 0x006F8530
    c.ecx = c.esp + 0x4u;  // 006F854E lea ecx, [esp+0x04]
    Push(c, 0x81B988u);  // 006F8552 push 0x81B988
    Push(c, c.ecx);  // 006F8557 push ecx
    CallAt(c, 0x0011D890, 0x006F855D);  // 006F8558 call 0x0011D890
    c.eax = R32(c.eax);  // 006F855D mov eax, [eax]
    Push(c, c.eax);  // 006F855F push eax
    Push(c, 0xE2A210CFu);  // 006F8560 push 0xE2A210CF
    Push(c, c.esi);  // 006F8565 push esi
    CallAt(c, R32(0x9221BCu), 0x006F856C);  // 006F8566 call [0x009221BC]
    c.esp = c.esp + 0x14u;  // 006F856C add esp, 0x14
    c.esi = Pop(c);  // 006F856F pop esi
    c.ecx = Pop(c);  // 006F8570 pop ecx
    return Ret(c);  // 006F8571 ret
}

// BroLvl_mons1_RunOn_6EE960 (006EE960): a piece of FUN_00674de0 (+0xE0); calls ScriptString_Copy, FUN_00674c60 (the same code as BroLvl_troina_RunOn_674EC0, 0x00674EC0, of TROINA)
void BroLvl_mons1_RunOn_6EE960(X86Context& c) {
    Push(c, c.ecx);  // 006EE960 push ecx
    c.eax = R32(0x922EA4u);  // 006EE961 mov eax, [0x00922EA4]
    c.edx = R32(c.esp + 0x10u);  // 006EE966 mov edx, [esp+0x10]
    Push(c, c.eax);  // 006EE96A push eax
    Push(c, c.ecx);  // 006EE96B push ecx
    c.ecx = R32(0x922E84u);  // 006EE96C mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006EE972 mov eax, esp
    W32(c.esp + 0x8u, c.esp);  // 006EE974 mov [esp+0x08], esp
    Push(c, c.edx);  // 006EE978 push edx
    Push(c, c.ecx);  // 006EE979 push ecx
    W32(c.eax, c.ecx);  // 006EE97A mov [eax], ecx
    c.ecx = c.esp;  // 006EE97C mov ecx, esp
    W32(c.esp + 0x20u, c.esp);  // 006EE97E mov [esp+0x20], esp
    Push(c, 0x922E90u);  // 006EE982 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x006EE98C);  // 006EE987 call 0x0011D5E0
    c.eax = R32(c.esp + 0x1Cu);  // 006EE98C mov eax, [esp+0x1C]
    Push(c, c.eax);  // 006EE990 push eax
    Push(c, c.ecx);  // 006EE991 push ecx
    c.ecx = R32(c.esp + 0x20u);  // 006EE992 mov ecx, [esp+0x20]
    c.eax = c.esp;  // 006EE996 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006EE998 mov [esp+0x28], esp
    W32(c.eax, c.ecx);  // 006EE99C mov [eax], ecx
    CallAt(c, 0x006EE700, 0x006EE9A3);  // 006EE99E call 0x006EE700
    c.esp = c.esp + 0x1Cu;  // 006EE9A3 add esp, 0x1C
    return Ret(c);  // 006EE9A6 ret
}

// BroLvl_mons1_WaitLoop_6DB6F0 (006DB6F0): a piece of FUN_00668e60 (+0x2A0); the texts death; calls Scr_EndOnString, Scr_Wait; the script interface's 0x922188; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_WaitLoop_669100, 0x00669100, of TROINA)
void BroLvl_mons1_WaitLoop_6DB6F0(X86Context& c) {
    Push(c, 0x831F60u);  // 006DB6F0 push 0x831F60
    Push(c, c.ecx);  // 006DB6F5 push ecx
    c.ecx = R32(c.esp + 0x10u);  // 006DB6F6 mov ecx, [esp+0x10]
    c.eax = c.esp;  // 006DB6FA mov eax, esp
    W32(c.eax, c.ecx);  // 006DB6FC mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006DB703);  // 006DB6FE call 0x0011D930
    c.ecx = R32(c.esp + 0x20u);  // 006DB703 mov ecx, [esp+0x20]
    c.eax = R32(0x922EB4u);  // 006DB707 mov eax, [0x00922EB4]
    c.esp = c.esp + 0x8u;  // 006DB70C add esp, 0x08
    if (c.ecx == c.eax) goto loc_006DB730;  // 006DB711 jz 0x006DB730
    c.eax = R32(0x921FDCu);  // 006DB713 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006DB71A jz 0x006DB721
        c.eax = c.eax + 0x4u;  // 006DB71C add eax, 0x04
        goto loc_006DB723;  // 006DB71F jmp 0x006DB723
    }
    c.eax = 0u;  // 006DB721 xor eax, eax
loc_006DB723:
    c.eax = R32(c.eax);  // 006DB723 mov eax, [eax]
    Push(c, c.ecx);  // 006DB725 push ecx
    Push(c, c.eax);  // 006DB726 push eax
    CallAt(c, R32(0x922188u), 0x006DB72D);  // 006DB727 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006DB72D add esp, 0x08
loc_006DB730:
    Push(c, 0x3D4CCCCDu);  // 006DB730 push 0x3D4CCCCD
    CallAt(c, 0x0011E4F0, 0x006DB73A);  // 006DB735 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DB73A add esp, 0x04
    goto loc_006DB730;  // 006DB73D jmp 0x006DB730
}

// BroLvl_mons1_BroScr_SetWheelSmokeFxCall_MONS1_2_RunOnLoop_70317D (0070317D): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x23BD); the texts end; calls Scr_WaitTillOutputStr_ORAN, ScriptString_Equals, ScriptString_Release; the script interface's 0x9221A4; a loop (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBDFD, 0x004DBDFD, of TUNISIA)
void BroLvl_mons1_BroScr_SetWheelSmokeFxCall_MONS1_2_RunOnLoop_70317D(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.ecx = c.ecx;  // 0070317D lea ecx, [ecx]
loc_00703180:
    c.edx = c.esp + 0xCu;  // 00703180 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 00703184 push edx
    Push(c, c.edi);  // 00703185 push edi
    Push(c, c.ecx);  // 00703186 push ecx
    c.eax = c.esp;  // 00703187 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 00703189 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 0070318D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x00703194);  // 0070318F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 00703194 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 00703198 push 0x832B28
    Push(c, c.eax);  // 0070319D push eax
    CallAt(c, 0x0011D7C0, 0x007031A3);  // 0070319E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 007031A3 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_00703180;  // 007031A8 jz 0x00703180
    Push(c, 0x6EE43305u);  // 007031AA push 0x6EE43305
    Push(c, c.ebx);  // 007031AF push ebx
    CallAt(c, R32(0x9221A4u), 0x007031B6);  // 007031B0 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 007031B6 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 007031B9 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 007031BD mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007031CA);  // 007031C5 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 007031CA mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 007031CE pop edi
    c.esi = Pop(c);  // 007031CF pop esi
    W32(c.fs_base, c.ecx);  // 007031D0 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007031D7 pop ebx
    c.esp = c.esp + 0x44u;  // 007031D8 add esp, 0x44
    return Ret(c);  // 007031DB ret
    } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // the generated function's resume block
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006D2E50) { decomp::BroLvl_mons1_WaitTill_6D2E50(ctx); }
DECOMP_FUNC(006D2EE8) { decomp::BroLvl_mons1_WaitNotifyLoop_6D2EE8(ctx); }
DECOMP_FUNC(006D66E0) { decomp::BroLvl_mons1_WaitTill_6D66E0(ctx); }
DECOMP_FUNC(006DEF00) { decomp::BroLvl_mons1_WaitTill_6DEF00(ctx); }
DECOMP_FUNC(006DF510) { decomp::BroLvl_mons1_RunOn_6DF510(ctx); }
DECOMP_FUNC(006DF7D0) { decomp::BroLvl_mons1_Wait_6DF7D0(ctx); }
DECOMP_FUNC(006DF810) { decomp::BroLvl_mons1_Wait_6DF810(ctx); }
DECOMP_FUNC(006F4370) { decomp::BroLvl_mons1_MortarRunMood_RunOn_6F4370(ctx); }
DECOMP_FUNC(006F852D) { decomp::BroLvl_mons1_ss_88s_Event11_ChargeFriendlyChain_WaitLoop_6F852D(ctx); }
DECOMP_FUNC(006EE960) { decomp::BroLvl_mons1_RunOn_6EE960(ctx); }
DECOMP_FUNC(006DB6F0) { decomp::BroLvl_mons1_WaitLoop_6DB6F0(ctx); }
DECOMP_FUNC(0070317D) { decomp::BroLvl_mons1_BroScr_SetWheelSmokeFxCall_MONS1_2_RunOnLoop_70317D(ctx); }
