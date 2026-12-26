// script / MONS1 mission section, agent 1 round 83: mons1 level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/fpu.h"
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }
inline void FstpF(X86Context& c, uint32_t a) {
    kernel::G<float>(a) = float(ST(c, 0));
    x87_pop(c);
}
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

// BroLvl_mons1_SetupSquad_WaitNotify_6E0960 (006E0960): the texts friends, anderson, finished spawning, Cpl. Bloomfield, bloomfield, jeep2_driver, mclaughlin, Pvt. McLaughlin, jeep1_driver, delaney, Sgt. Hawkins, hawkins, jeep2_passenger, blount, Cpl. Kelly, kelly, jeep1_gunner, snyder, Pvt. Smith, smith, jeep3_passenger; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, ScriptString_Copy, ScrField_Slot_F203DF5E, ScriptString_SetText, Scr_StartThread_ent_i_f_i_i_PROLOGUE, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptKeyTable_Find, KeyTable_Set, Scr_GetArgStrings; the script interface's 0x9221C4, 0x922D2C, 0x922C1C, 0x922DF4, 0x922C5C, 0x922D0C, 0x922D24, 0x922C8C, 0x922C44, 0x92255C, 0x922214, 0x922D94; an SEH frame
void BroLvl_mons1_SetupSquad_WaitNotify_6E0960(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006E0960 push 0xFFFFFFFF
    Push(c, 0x36041Fu);  // 006E0962 push 0x36041F
    c.eax = R32(c.fs_base);  // 006E0967 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E096D push eax
    W32(c.fs_base, c.esp);  // 006E096E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006E0975 sub esp, 0x0C
    Push(c, c.ebx);  // 006E0978 push ebx
    Push(c, c.esi);  // 006E0979 push esi
    Push(c, c.edi);  // 006E097A push edi
    Push(c, 0x7F6038u);  // 006E097B push 0x7F6038
    c.ecx = c.esp + 0x10u;  // 006E0980 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006E0989);  // 006E0984 call 0x0011EB50
    c.ebx = 0u;  // 006E0989 xor ebx, ebx
    Push(c, 0x81AA28u);  // 006E098B push 0x81AA28
    c.ecx = c.esp + 0x14u;  // 006E0990 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.ebx);  // 006E0994 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006E099D);  // 006E0998 call 0x0011EB50
    Push(c, c.ebx);  // 006E099D push ebx
    Push(c, c.ebx);  // 006E099E push ebx
    Push(c, c.ebx);  // 006E099F push ebx
    c.eax = c.esp + 0x1Cu;  // 006E09A0 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E09A4 push 0xD786B4C
    Push(c, c.eax);  // 006E09A9 push eax
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 006E09AA mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221C4u), 0x006E09B5);  // 006E09AF call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E09B5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006E09B8 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006E09BC mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E09BE mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E09C7);  // 006E09C2 call 0x0011D640
    Push(c, 0x7F6000u);  // 006E09C7 push 0x7F6000
    Push(c, c.ecx);  // 006E09CC push ecx
    c.eax = c.esp;  // 006E09CD mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006E09CF mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006E09D3 mov [eax], esi
    CallAt(c, 0x0011E750, 0x006E09DA);  // 006E09D5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006E09DA add esp, 0x08
    Push(c, 0x7F5FC8u);  // 006E09DD push 0x7F5FC8
    c.ecx = c.esp + 0x14u;  // 006E09E2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E09EB);  // 006E09E6 call 0x0011EB50
    Push(c, c.ecx);  // 006E09EB push ecx
    c.edx = c.esp + 0x14u;  // 006E09EC lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006E09F0 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E09F2 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E09F6 push edx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006E09F7 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D5E0, 0x006E0A01);  // 006E09FC call 0x0011D5E0
    Push(c, c.esi);  // 006E0A01 push esi
    CallAt(c, R32(0x922D2Cu), 0x006E0A08);  // 006E0A02 call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 006E0A08 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006E0A0B lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0A0F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0A18);  // 006E0A13 call 0x0011D640
    Push(c, c.ecx);  // 006E0A18 push ecx
    c.eax = c.esp + 0x10u;  // 006E0A19 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 006E0A1D mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E0A1F mov [esp+0x18], esp
    Push(c, c.eax);  // 006E0A23 push eax
    CallAt(c, 0x0011D5E0, 0x006E0A29);  // 006E0A24 call 0x0011D5E0
    Push(c, c.esi);  // 006E0A29 push esi
    CallAt(c, R32(0x922C1Cu), 0x006E0A30);  // 006E0A2A call [0x00922C1C]
    Push(c, 0x40800000u);  // 006E0A30 push 0x40800000
    Push(c, c.esi);  // 006E0A35 push esi
    CallAt(c, R32(0x922DF4u), 0x006E0A3C);  // 006E0A36 call [0x00922DF4]
    Push(c, 0x3D4CCCCDu);  // 006E0A3C push 0x3D4CCCCD
    Push(c, c.esi);  // 006E0A41 push esi
    CallAt(c, R32(0x922C5Cu), 0x006E0A48);  // 006E0A42 call [0x00922C5C]
    Push(c, 0x42C80000u);  // 006E0A48 push 0x42C80000
    Push(c, c.esi);  // 006E0A4D push esi
    CallAt(c, R32(0x922D0Cu), 0x006E0A54);  // 006E0A4E call [0x00922D0C]
    Push(c, 0x1u);  // 006E0A54 push 0x01
    Push(c, c.esi);  // 006E0A56 push esi
    CallAt(c, R32(0x922D24u), 0x006E0A5D);  // 006E0A57 call [0x00922D24]
    Push(c, 0x4A742400u);  // 006E0A5D push 0x4A742400
    Push(c, c.esi);  // 006E0A62 push esi
    CallAt(c, R32(0x922C8Cu), 0x006E0A69);  // 006E0A63 call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 006E0A69 add esp, 0x30
    Push(c, 0x7F602Cu);  // 006E0A6C push 0x7F602C
    c.ecx = c.esp + 0x14u;  // 006E0A71 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0A7A);  // 006E0A75 call 0x0011EB50
    Push(c, c.ecx);  // 006E0A7A push ecx
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 006E0A7B mov byte ptr [esp+0x24], 0x03
    c.ecx = c.esp;  // 006E0A80 mov ecx, esp
    c.edx = c.esp + 0x14u;  // 006E0A82 lea edx, [esp+0x14]
    W32(c.esp + 0x18u, c.esp);  // 006E0A86 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E0A8A push edx
    CallAt(c, 0x0011D5E0, 0x006E0A90);  // 006E0A8B call 0x0011D5E0
    Push(c, c.esi);  // 006E0A90 push esi
    CallAt(c, R32(0x922C44u), 0x006E0A97);  // 006E0A91 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006E0A97 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006E0A9A lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0A9E mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0AA7);  // 006E0AA2 call 0x0011D640
    Push(c, 0x7F602Cu);  // 006E0AA7 push 0x7F602C
    Push(c, c.ecx);  // 006E0AAC push ecx
    c.eax = c.esp;  // 006E0AAD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E0AAF mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E0AB3 mov [eax], esi
    CallAt(c, 0x0012DB50, 0x006E0ABA);  // 006E0AB5 call 0x0012DB50
    c.esp = c.esp + 0x4u;  // 006E0ABA add esp, 0x04
    c.ecx = c.eax;  // 006E0ABD mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E0AC4);  // 006E0ABF call 0x0011DD20
    Push(c, 0x922EBCu);  // 006E0AC4 push 0x922EBC
    Push(c, 0x922EBCu);  // 006E0AC9 push 0x922EBC
    Push(c, 0x922EA4u);  // 006E0ACE push 0x922EA4
    Push(c, 0x922EBCu);  // 006E0AD3 push 0x922EBC
    Push(c, c.ecx);  // 006E0AD8 push ecx
    c.eax = c.esp;  // 006E0AD9 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E0ADB mov [esp+0x28], esp
    Push(c, 0x19BBF0u);  // 006E0ADF push 0x19BBF0
    Push(c, c.ebx);  // 006E0AE4 push ebx
    Push(c, c.ebx);  // 006E0AE5 push ebx
    Push(c, c.ebx);  // 006E0AE6 push ebx
    Push(c, c.ebx);  // 006E0AE7 push ebx
    W32(c.eax, c.esi);  // 006E0AE8 mov [eax], esi
    CallAt(c, 0x0045A5B0, 0x006E0AEF);  // 006E0AEA call 0x0045A5B0
    c.eax = R32(0x921FDCu);  // 006E0AEF mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9FCu);  // 006E0AF4 mov eax, [eax+0x9FC]
    Push(c, c.ebx);  // 006E0AFA push ebx
    Push(c, c.eax);  // 006E0AFB push eax
    CallAt(c, R32(0x92255Cu), 0x006E0B02);  // 006E0AFC call [0x0092255C]
    c.esp = c.esp + 0x30u;  // 006E0B02 add esp, 0x30
    Push(c, 0x81AA18u);  // 006E0B05 push 0x81AA18
    Push(c, c.esi);  // 006E0B0A push esi
    CallAt(c, 0x0011DB20, 0x006E0B10);  // 006E0B0B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E0B10 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E0B15 jnz 0x006E0B1C
        c.eax = 0x922E94u;  // 006E0B17 mov eax, 0x922E94
    }
    Push(c, 0x8D368A8Cu);  // 006E0B1C push 0x8D368A8C
    c.ecx = c.eax;  // 006E0B21 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0B28);  // 006E0B23 call 0x00458DA0
    c.ecx = c.eax;  // 006E0B28 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E0B2F);  // 006E0B2A call 0x0011DD20
    Push(c, 0x81AA28u);  // 006E0B2F push 0x81AA28
    Push(c, c.esi);  // 006E0B34 push esi
    CallAt(c, 0x0011DB20, 0x006E0B3A);  // 006E0B35 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E0B3A add esp, 0x04
    if (c.eax == c.ebx) {  // 006E0B3F jnz 0x006E0B46
        c.eax = 0x922E94u;  // 006E0B41 mov eax, 0x922E94
    }
    Push(c, 0xCF846B4Au);  // 006E0B46 push 0xCF846B4A
    c.ecx = c.eax;  // 006E0B4B mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0B52);  // 006E0B4D call 0x00458DA0
    c.ecx = c.eax;  // 006E0B52 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E0B59);  // 006E0B54 call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 006E0B59 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x9FCu, c.esi);  // 006E0B5F mov [ecx+0x9FC], esi
    Push(c, 0x81AA0Cu);  // 006E0B65 push 0x81AA0C
    c.ecx = c.esp + 0x14u;  // 006E0B6A lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0B73);  // 006E0B6E call 0x0011EB50
    Push(c, c.ebx);  // 006E0B73 push ebx
    Push(c, c.ebx);  // 006E0B74 push ebx
    Push(c, c.ebx);  // 006E0B75 push ebx
    c.edx = c.esp + 0x1Cu;  // 006E0B76 lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E0B7A push 0xD786B4C
    Push(c, c.edx);  // 006E0B7F push edx
    W8(c.esp + 0x34u, uint8_t(0x4u));  // 006E0B80 mov byte ptr [esp+0x34], 0x04
    CallAt(c, R32(0x9221C4u), 0x006E0B8B);  // 006E0B85 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E0B8B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006E0B8E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006E0B92 mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0B94 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0B9D);  // 006E0B98 call 0x0011D640
    Push(c, c.esi);  // 006E0B9D push esi
    CallAt(c, R32(0x922214u), 0x006E0BA4);  // 006E0B9E call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006E0BA4 add esp, 0x04
    if (c.eax != 0) {  // 006E0BA9 jz 0x006E0D40
        Push(c, 0x81A9FCu);  // 006E0BAF push 0x81A9FC
        c.ecx = c.esp + 0x14u;  // 006E0BB4 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006E0BBD);  // 006E0BB8 call 0x0011EB50
        Push(c, c.ecx);  // 006E0BBD push ecx
        c.eax = c.esp + 0x14u;  // 006E0BBE lea eax, [esp+0x14]
        c.ecx = c.esp;  // 006E0BC2 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006E0BC4 mov [esp+0x18], esp
        Push(c, c.eax);  // 006E0BC8 push eax
        W8(c.esp + 0x28u, uint8_t(0x5u));  // 006E0BC9 mov byte ptr [esp+0x28], 0x05
        CallAt(c, 0x0011D5E0, 0x006E0BD3);  // 006E0BCE call 0x0011D5E0
        Push(c, c.esi);  // 006E0BD3 push esi
        CallAt(c, R32(0x922D2Cu), 0x006E0BDA);  // 006E0BD4 call [0x00922D2C]
        c.esp = c.esp + 0x8u;  // 006E0BDA add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 006E0BDD lea ecx, [esp+0x10]
        W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0BE1 mov byte ptr [esp+0x20], bl
        CallAt(c, 0x0011D640, 0x006E0BEA);  // 006E0BE5 call 0x0011D640
        Push(c, c.ecx);  // 006E0BEA push ecx
        c.edx = c.esp + 0x10u;  // 006E0BEB lea edx, [esp+0x10]
        c.ecx = c.esp;  // 006E0BEF mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006E0BF1 mov [esp+0x18], esp
        Push(c, c.edx);  // 006E0BF5 push edx
        CallAt(c, 0x0011D5E0, 0x006E0BFB);  // 006E0BF6 call 0x0011D5E0
        Push(c, c.esi);  // 006E0BFB push esi
        CallAt(c, R32(0x922C1Cu), 0x006E0C02);  // 006E0BFC call [0x00922C1C]
        Push(c, 0x40800000u);  // 006E0C02 push 0x40800000
        Push(c, c.esi);  // 006E0C07 push esi
        CallAt(c, R32(0x922DF4u), 0x006E0C0E);  // 006E0C08 call [0x00922DF4]
        Push(c, 0x3D4CCCCDu);  // 006E0C0E push 0x3D4CCCCD
        Push(c, c.esi);  // 006E0C13 push esi
        CallAt(c, R32(0x922C5Cu), 0x006E0C1A);  // 006E0C14 call [0x00922C5C]
        Push(c, 0x42C80000u);  // 006E0C1A push 0x42C80000
        Push(c, c.esi);  // 006E0C1F push esi
        CallAt(c, R32(0x922D0Cu), 0x006E0C26);  // 006E0C20 call [0x00922D0C]
        Push(c, 0x1u);  // 006E0C26 push 0x01
        Push(c, c.esi);  // 006E0C28 push esi
        CallAt(c, R32(0x922D24u), 0x006E0C2F);  // 006E0C29 call [0x00922D24]
        Push(c, 0x4A742400u);  // 006E0C2F push 0x4A742400
        Push(c, c.esi);  // 006E0C34 push esi
        CallAt(c, R32(0x922C8Cu), 0x006E0C3B);  // 006E0C35 call [0x00922C8C]
        c.esp = c.esp + 0x30u;  // 006E0C3B add esp, 0x30
        Push(c, 0x81AA0Cu);  // 006E0C3E push 0x81AA0C
        c.ecx = c.esp + 0x14u;  // 006E0C43 lea ecx, [esp+0x14]
        CallAt(c, 0x0011EB50, 0x006E0C4C);  // 006E0C47 call 0x0011EB50
        Push(c, c.ecx);  // 006E0C4C push ecx
        c.eax = c.esp + 0x14u;  // 006E0C4D lea eax, [esp+0x14]
        c.ecx = c.esp;  // 006E0C51 mov ecx, esp
        W32(c.esp + 0x18u, c.esp);  // 006E0C53 mov [esp+0x18], esp
        Push(c, c.eax);  // 006E0C57 push eax
        W8(c.esp + 0x28u, uint8_t(0x6u));  // 006E0C58 mov byte ptr [esp+0x28], 0x06
        CallAt(c, 0x0011D5E0, 0x006E0C62);  // 006E0C5D call 0x0011D5E0
        Push(c, c.esi);  // 006E0C62 push esi
        CallAt(c, R32(0x922C44u), 0x006E0C69);  // 006E0C63 call [0x00922C44]
        c.esp = c.esp + 0x8u;  // 006E0C69 add esp, 0x08
        c.ecx = c.esp + 0x10u;  // 006E0C6C lea ecx, [esp+0x10]
        W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0C70 mov byte ptr [esp+0x20], bl
        CallAt(c, 0x0011D640, 0x006E0C79);  // 006E0C74 call 0x0011D640
        Push(c, 0x81AA0Cu);  // 006E0C79 push 0x81AA0C
        Push(c, c.ecx);  // 006E0C7E push ecx
        c.eax = c.esp;  // 006E0C7F mov eax, esp
        W32(c.esp + 0x1Cu, c.esp);  // 006E0C81 mov [esp+0x1C], esp
        W32(c.eax, c.esi);  // 006E0C85 mov [eax], esi
        CallAt(c, 0x0012DB50, 0x006E0C8C);  // 006E0C87 call 0x0012DB50
        c.esp = c.esp + 0x4u;  // 006E0C8C add esp, 0x04
        c.ecx = c.eax;  // 006E0C8F mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006E0C96);  // 006E0C91 call 0x0011DD20
        Push(c, 0x922EBCu);  // 006E0C96 push 0x922EBC
        Push(c, 0x922EBCu);  // 006E0C9B push 0x922EBC
        Push(c, 0x922EA4u);  // 006E0CA0 push 0x922EA4
        Push(c, 0x922EBCu);  // 006E0CA5 push 0x922EBC
        Push(c, c.ecx);  // 006E0CAA push ecx
        c.eax = c.esp;  // 006E0CAB mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 006E0CAD mov [esp+0x28], esp
        Push(c, 0x19BBF0u);  // 006E0CB1 push 0x19BBF0
        Push(c, c.ebx);  // 006E0CB6 push ebx
        Push(c, c.ebx);  // 006E0CB7 push ebx
        Push(c, c.ebx);  // 006E0CB8 push ebx
        Push(c, c.ebx);  // 006E0CB9 push ebx
        W32(c.eax, c.esi);  // 006E0CBA mov [eax], esi
        CallAt(c, 0x0045A5B0, 0x006E0CC1);  // 006E0CBC call 0x0045A5B0
        c.ecx = R32(0x921FDCu);  // 006E0CC1 mov ecx, [0x00921FDC]
        c.eax = R32(c.ecx + 0xA60u);  // 006E0CC7 mov eax, [ecx+0xA60]
        Push(c, c.ebx);  // 006E0CCD push ebx
        Push(c, c.eax);  // 006E0CCE push eax
        CallAt(c, R32(0x92255Cu), 0x006E0CD5);  // 006E0CCF call [0x0092255C]
        Push(c, c.ebx);  // 006E0CD5 push ebx
        Push(c, c.esi);  // 006E0CD6 push esi
        CallAt(c, R32(0x922D94u), 0x006E0CDD);  // 006E0CD7 call [0x00922D94]
        c.esp = c.esp + 0x38u;  // 006E0CDD add esp, 0x38
        Push(c, 0x81A9ECu);  // 006E0CE0 push 0x81A9EC
        Push(c, c.esi);  // 006E0CE5 push esi
        CallAt(c, 0x0011DB20, 0x006E0CEB);  // 006E0CE6 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E0CEB add esp, 0x04
        if (c.eax == c.ebx) {  // 006E0CF0 jnz 0x006E0CF7
            c.eax = 0x922E94u;  // 006E0CF2 mov eax, 0x922E94
        }
        Push(c, 0x8D368A8Cu);  // 006E0CF7 push 0x8D368A8C
        c.ecx = c.eax;  // 006E0CFC mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006E0D03);  // 006E0CFE call 0x00458DA0
        c.ecx = c.eax;  // 006E0D03 mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006E0D0A);  // 006E0D05 call 0x0011DD20
        Push(c, 0x81AA0Cu);  // 006E0D0A push 0x81AA0C
        Push(c, c.esi);  // 006E0D0F push esi
        CallAt(c, 0x0011DB20, 0x006E0D15);  // 006E0D10 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 006E0D15 add esp, 0x04
        if (c.eax == c.ebx) {  // 006E0D1A jnz 0x006E0D21
            c.eax = 0x922E94u;  // 006E0D1C mov eax, 0x922E94
        }
        Push(c, 0xCF846B4Au);  // 006E0D21 push 0xCF846B4A
        c.ecx = c.eax;  // 006E0D26 mov ecx, eax
        CallAt(c, 0x00458DA0, 0x006E0D2D);  // 006E0D28 call 0x00458DA0
        c.ecx = c.eax;  // 006E0D2D mov ecx, eax
        CallAt(c, 0x0011DD20, 0x006E0D34);  // 006E0D2F call 0x0011DD20
        c.edx = R32(0x921FDCu);  // 006E0D34 mov edx, [0x00921FDC]
        W32(c.edx + 0xA60u, c.esi);  // 006E0D3A mov [edx+0xA60], esi
    }
    Push(c, 0x7F5FB4u);  // 006E0D40 push 0x7F5FB4
    c.ecx = c.esp + 0x14u;  // 006E0D45 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0D4E);  // 006E0D49 call 0x0011EB50
    Push(c, c.ebx);  // 006E0D4E push ebx
    Push(c, c.ebx);  // 006E0D4F push ebx
    Push(c, c.ebx);  // 006E0D50 push ebx
    c.eax = c.esp + 0x1Cu;  // 006E0D51 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E0D55 push 0xD786B4C
    Push(c, c.eax);  // 006E0D5A push eax
    W8(c.esp + 0x34u, uint8_t(0x7u));  // 006E0D5B mov byte ptr [esp+0x34], 0x07
    CallAt(c, R32(0x9221C4u), 0x006E0D66);  // 006E0D60 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E0D66 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006E0D69 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006E0D6D mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0D6F mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0D78);  // 006E0D73 call 0x0011D640
    Push(c, 0x7F9680u);  // 006E0D78 push 0x7F9680
    c.ecx = c.esp + 0x14u;  // 006E0D7D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0D86);  // 006E0D81 call 0x0011EB50
    Push(c, c.ecx);  // 006E0D86 push ecx
    c.edx = c.esp + 0x14u;  // 006E0D87 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006E0D8B mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E0D8D mov [esp+0x18], esp
    Push(c, c.edx);  // 006E0D91 push edx
    W8(c.esp + 0x28u, uint8_t(0x8u));  // 006E0D92 mov byte ptr [esp+0x28], 0x08
    CallAt(c, 0x0011D5E0, 0x006E0D9C);  // 006E0D97 call 0x0011D5E0
    Push(c, c.esi);  // 006E0D9C push esi
    CallAt(c, R32(0x922D2Cu), 0x006E0DA3);  // 006E0D9D call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 006E0DA3 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006E0DA6 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0DAA mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0DB3);  // 006E0DAE call 0x0011D640
    Push(c, c.ecx);  // 006E0DB3 push ecx
    c.eax = c.esp + 0x10u;  // 006E0DB4 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 006E0DB8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E0DBA mov [esp+0x18], esp
    Push(c, c.eax);  // 006E0DBE push eax
    CallAt(c, 0x0011D5E0, 0x006E0DC4);  // 006E0DBF call 0x0011D5E0
    Push(c, c.esi);  // 006E0DC4 push esi
    CallAt(c, R32(0x922C1Cu), 0x006E0DCB);  // 006E0DC5 call [0x00922C1C]
    Push(c, 0x40800000u);  // 006E0DCB push 0x40800000
    Push(c, c.esi);  // 006E0DD0 push esi
    CallAt(c, R32(0x922DF4u), 0x006E0DD7);  // 006E0DD1 call [0x00922DF4]
    Push(c, 0x3D4CCCCDu);  // 006E0DD7 push 0x3D4CCCCD
    Push(c, c.esi);  // 006E0DDC push esi
    CallAt(c, R32(0x922C5Cu), 0x006E0DE3);  // 006E0DDD call [0x00922C5C]
    Push(c, 0x42C80000u);  // 006E0DE3 push 0x42C80000
    Push(c, c.esi);  // 006E0DE8 push esi
    CallAt(c, R32(0x922D0Cu), 0x006E0DEF);  // 006E0DE9 call [0x00922D0C]
    Push(c, 0x1u);  // 006E0DEF push 0x01
    Push(c, c.esi);  // 006E0DF1 push esi
    CallAt(c, R32(0x922D24u), 0x006E0DF8);  // 006E0DF2 call [0x00922D24]
    Push(c, 0x4A742400u);  // 006E0DF8 push 0x4A742400
    Push(c, c.esi);  // 006E0DFD push esi
    CallAt(c, R32(0x922C8Cu), 0x006E0E04);  // 006E0DFE call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 006E0E04 add esp, 0x30
    Push(c, 0x7F96D8u);  // 006E0E07 push 0x7F96D8
    c.ecx = c.esp + 0x14u;  // 006E0E0C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0E15);  // 006E0E10 call 0x0011EB50
    Push(c, c.ecx);  // 006E0E15 push ecx
    c.edx = c.esp + 0x14u;  // 006E0E16 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006E0E1A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E0E1C mov [esp+0x18], esp
    Push(c, c.edx);  // 006E0E20 push edx
    W8(c.esp + 0x28u, uint8_t(0x9u));  // 006E0E21 mov byte ptr [esp+0x28], 0x09
    CallAt(c, 0x0011D5E0, 0x006E0E2B);  // 006E0E26 call 0x0011D5E0
    Push(c, c.esi);  // 006E0E2B push esi
    CallAt(c, R32(0x922C44u), 0x006E0E32);  // 006E0E2C call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006E0E32 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006E0E35 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0E39 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0E42);  // 006E0E3D call 0x0011D640
    Push(c, 0x7F96D8u);  // 006E0E42 push 0x7F96D8
    Push(c, c.ecx);  // 006E0E47 push ecx
    c.eax = c.esp;  // 006E0E48 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E0E4A mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E0E4E mov [eax], esi
    CallAt(c, 0x0012DB50, 0x006E0E55);  // 006E0E50 call 0x0012DB50
    c.esp = c.esp + 0x4u;  // 006E0E55 add esp, 0x04
    c.ecx = c.eax;  // 006E0E58 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E0E5F);  // 006E0E5A call 0x0011DD20
    Push(c, 0x922EBCu);  // 006E0E5F push 0x922EBC
    Push(c, 0x922EBCu);  // 006E0E64 push 0x922EBC
    Push(c, 0x922EA4u);  // 006E0E69 push 0x922EA4
    Push(c, 0x922EBCu);  // 006E0E6E push 0x922EBC
    Push(c, c.ecx);  // 006E0E73 push ecx
    c.eax = c.esp;  // 006E0E74 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E0E76 mov [esp+0x28], esp
    Push(c, 0x19BBF0u);  // 006E0E7A push 0x19BBF0
    Push(c, c.ebx);  // 006E0E7F push ebx
    Push(c, c.ebx);  // 006E0E80 push ebx
    Push(c, c.ebx);  // 006E0E81 push ebx
    Push(c, c.ebx);  // 006E0E82 push ebx
    W32(c.eax, c.esi);  // 006E0E83 mov [eax], esi
    CallAt(c, 0x0045A5B0, 0x006E0E8A);  // 006E0E85 call 0x0045A5B0
    c.eax = R32(0x921FDCu);  // 006E0E8A mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006E0E8F mov eax, [eax+0xA78]
    Push(c, c.ebx);  // 006E0E95 push ebx
    Push(c, c.eax);  // 006E0E96 push eax
    CallAt(c, R32(0x92255Cu), 0x006E0E9D);  // 006E0E97 call [0x0092255C]
    Push(c, c.esi);  // 006E0E9D push esi
    CallAt(c, 0x0011DB20, 0x006E0EA3);  // 006E0E9E call 0x0011DB20
    c.edi = c.eax;  // 006E0EA3 mov edi, eax
    c.esp = c.esp + 0x34u;  // 006E0EA5 add esp, 0x34
    if (c.edi == c.ebx) {  // 006E0EAA jnz 0x006E0EB1
        c.edi = 0x922E94u;  // 006E0EAC mov edi, 0x922E94
    }
    Push(c, 0xA58909FBu);  // 006E0EB1 push 0xA58909FB
    c.ecx = c.edi;  // 006E0EB6 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006E0EBD);  // 006E0EB8 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006E0EBF jnz 0x006E0ED3
        c.eax = R32(0x922EC0u);  // 006E0EC1 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E0EC6 push eax
        Push(c, 0xA58909FBu);  // 006E0EC7 push 0xA58909FB
        c.ecx = c.edi;  // 006E0ECC mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006E0ED3);  // 006E0ECE call 0x0011EA10
    }
    Push(c, c.esi);  // 006E0ED3 push esi
    W32(c.eax, c.ebx);  // 006E0ED4 mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x006E0EDB);  // 006E0ED6 call 0x0011DB20
    c.edi = c.eax;  // 006E0EDB mov edi, eax
    c.esp = c.esp + 0x4u;  // 006E0EDD add esp, 0x04
    if (c.edi == c.ebx) {  // 006E0EE2 jnz 0x006E0EE9
        c.edi = 0x922E94u;  // 006E0EE4 mov edi, 0x922E94
    }
    Push(c, 0x5D927CA7u);  // 006E0EE9 push 0x5D927CA7
    c.ecx = c.edi;  // 006E0EEE mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006E0EF5);  // 006E0EF0 call 0x0011DB70
    if (c.eax == c.ebx) {  // 006E0EF7 jnz 0x006E0F0B
        c.eax = R32(0x922EC0u);  // 006E0EF9 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006E0EFE push eax
        Push(c, 0x5D927CA7u);  // 006E0EFF push 0x5D927CA7
        c.ecx = c.edi;  // 006E0F04 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006E0F0B);  // 006E0F06 call 0x0011EA10
    }
    Push(c, 0x81A9DCu);  // 006E0F0B push 0x81A9DC
    Push(c, c.esi);  // 006E0F10 push esi
    W32(c.eax, c.ebx);  // 006E0F11 mov [eax], ebx
    CallAt(c, 0x0011DB20, 0x006E0F18);  // 006E0F13 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E0F18 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E0F1D jnz 0x006E0F24
        c.eax = 0x922E94u;  // 006E0F1F mov eax, 0x922E94
    }
    Push(c, 0x8D368A8Cu);  // 006E0F24 push 0x8D368A8C
    c.ecx = c.eax;  // 006E0F29 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0F30);  // 006E0F2B call 0x00458DA0
    c.ecx = c.eax;  // 006E0F30 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E0F37);  // 006E0F32 call 0x0011DD20
    Push(c, 0x7F5FB4u);  // 006E0F37 push 0x7F5FB4
    Push(c, c.esi);  // 006E0F3C push esi
    CallAt(c, 0x0011DB20, 0x006E0F42);  // 006E0F3D call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E0F42 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E0F47 jnz 0x006E0F4E
        c.eax = 0x922E94u;  // 006E0F49 mov eax, 0x922E94
    }
    Push(c, 0xCF846B4Au);  // 006E0F4E push 0xCF846B4A
    c.ecx = c.eax;  // 006E0F53 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E0F5A);  // 006E0F55 call 0x00458DA0
    c.ecx = c.eax;  // 006E0F5A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E0F61);  // 006E0F5C call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 006E0F61 mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA78u, c.esi);  // 006E0F67 mov [ecx+0xA78], esi
    Push(c, 0x81A9D4u);  // 006E0F6D push 0x81A9D4
    c.ecx = c.esp + 0x14u;  // 006E0F72 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0F7B);  // 006E0F76 call 0x0011EB50
    Push(c, c.ebx);  // 006E0F7B push ebx
    Push(c, c.ebx);  // 006E0F7C push ebx
    Push(c, c.ebx);  // 006E0F7D push ebx
    c.edx = c.esp + 0x1Cu;  // 006E0F7E lea edx, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E0F82 push 0xD786B4C
    Push(c, c.edx);  // 006E0F87 push edx
    W8(c.esp + 0x34u, uint8_t(0xAu));  // 006E0F88 mov byte ptr [esp+0x34], 0x0A
    CallAt(c, R32(0x9221C4u), 0x006E0F93);  // 006E0F8D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E0F93 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006E0F96 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006E0F9A mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0F9C mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0FA5);  // 006E0FA0 call 0x0011D640
    Push(c, 0x7F5FBCu);  // 006E0FA5 push 0x7F5FBC
    c.ecx = c.esp + 0x14u;  // 006E0FAA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E0FB3);  // 006E0FAE call 0x0011EB50
    Push(c, c.ecx);  // 006E0FB3 push ecx
    c.eax = c.esp + 0x14u;  // 006E0FB4 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006E0FB8 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E0FBA mov [esp+0x18], esp
    Push(c, c.eax);  // 006E0FBE push eax
    W8(c.esp + 0x28u, uint8_t(0xBu));  // 006E0FBF mov byte ptr [esp+0x28], 0x0B
    CallAt(c, 0x0011D5E0, 0x006E0FC9);  // 006E0FC4 call 0x0011D5E0
    Push(c, c.esi);  // 006E0FC9 push esi
    CallAt(c, R32(0x922D2Cu), 0x006E0FD0);  // 006E0FCA call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 006E0FD0 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006E0FD3 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E0FD7 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E0FE0);  // 006E0FDB call 0x0011D640
    Push(c, c.ecx);  // 006E0FE0 push ecx
    c.edx = c.esp + 0x10u;  // 006E0FE1 lea edx, [esp+0x10]
    c.ecx = c.esp;  // 006E0FE5 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E0FE7 mov [esp+0x18], esp
    Push(c, c.edx);  // 006E0FEB push edx
    CallAt(c, 0x0011D5E0, 0x006E0FF1);  // 006E0FEC call 0x0011D5E0
    Push(c, c.esi);  // 006E0FF1 push esi
    CallAt(c, R32(0x922C1Cu), 0x006E0FF8);  // 006E0FF2 call [0x00922C1C]
    Push(c, 0x40800000u);  // 006E0FF8 push 0x40800000
    Push(c, c.esi);  // 006E0FFD push esi
    CallAt(c, R32(0x922DF4u), 0x006E1004);  // 006E0FFE call [0x00922DF4]
    Push(c, 0x3D4CCCCDu);  // 006E1004 push 0x3D4CCCCD
    Push(c, c.esi);  // 006E1009 push esi
    CallAt(c, R32(0x922C5Cu), 0x006E1010);  // 006E100A call [0x00922C5C]
    Push(c, 0x42C80000u);  // 006E1010 push 0x42C80000
    Push(c, c.esi);  // 006E1015 push esi
    CallAt(c, R32(0x922D0Cu), 0x006E101C);  // 006E1016 call [0x00922D0C]
    Push(c, 0x1u);  // 006E101C push 0x01
    Push(c, c.esi);  // 006E101E push esi
    CallAt(c, R32(0x922D24u), 0x006E1025);  // 006E101F call [0x00922D24]
    Push(c, 0x4A742400u);  // 006E1025 push 0x4A742400
    Push(c, c.esi);  // 006E102A push esi
    CallAt(c, R32(0x922C8Cu), 0x006E1031);  // 006E102B call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 006E1031 add esp, 0x30
    Push(c, 0x7F6024u);  // 006E1034 push 0x7F6024
    c.ecx = c.esp + 0x14u;  // 006E1039 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E1042);  // 006E103D call 0x0011EB50
    Push(c, c.ecx);  // 006E1042 push ecx
    c.eax = c.esp + 0x14u;  // 006E1043 lea eax, [esp+0x14]
    c.ecx = c.esp;  // 006E1047 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E1049 mov [esp+0x18], esp
    Push(c, c.eax);  // 006E104D push eax
    W8(c.esp + 0x28u, uint8_t(0xCu));  // 006E104E mov byte ptr [esp+0x28], 0x0C
    CallAt(c, 0x0011D5E0, 0x006E1058);  // 006E1053 call 0x0011D5E0
    Push(c, c.esi);  // 006E1058 push esi
    CallAt(c, R32(0x922C44u), 0x006E105F);  // 006E1059 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006E105F add esp, 0x08
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E1062 mov byte ptr [esp+0x20], bl
    c.ecx = c.esp + 0x10u;  // 006E1066 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006E106F);  // 006E106A call 0x0011D640
    Push(c, 0x7F6024u);  // 006E106F push 0x7F6024
    Push(c, c.ecx);  // 006E1074 push ecx
    c.eax = c.esp;  // 006E1075 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E1077 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E107B mov [eax], esi
    CallAt(c, 0x0012DB50, 0x006E1082);  // 006E107D call 0x0012DB50
    c.esp = c.esp + 0x4u;  // 006E1082 add esp, 0x04
    c.ecx = c.eax;  // 006E1085 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E108C);  // 006E1087 call 0x0011DD20
    Push(c, 0x922EBCu);  // 006E108C push 0x922EBC
    Push(c, 0x922EBCu);  // 006E1091 push 0x922EBC
    Push(c, 0x922EA4u);  // 006E1096 push 0x922EA4
    Push(c, 0x922EBCu);  // 006E109B push 0x922EBC
    Push(c, c.ecx);  // 006E10A0 push ecx
    c.eax = c.esp;  // 006E10A1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E10A3 mov [esp+0x28], esp
    Push(c, 0x19BBF0u);  // 006E10A7 push 0x19BBF0
    Push(c, c.ebx);  // 006E10AC push ebx
    Push(c, c.ebx);  // 006E10AD push ebx
    Push(c, c.ebx);  // 006E10AE push ebx
    Push(c, c.ebx);  // 006E10AF push ebx
    W32(c.eax, c.esi);  // 006E10B0 mov [eax], esi
    CallAt(c, 0x0045A5B0, 0x006E10B7);  // 006E10B2 call 0x0045A5B0
    c.ecx = R32(0x921FDCu);  // 006E10B7 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x858u);  // 006E10BD mov eax, [ecx+0x858]
    Push(c, c.ebx);  // 006E10C3 push ebx
    Push(c, c.eax);  // 006E10C4 push eax
    CallAt(c, R32(0x92255Cu), 0x006E10CB);  // 006E10C5 call [0x0092255C]
    c.esp = c.esp + 0x30u;  // 006E10CB add esp, 0x30
    Push(c, 0x81A9C4u);  // 006E10CE push 0x81A9C4
    Push(c, c.esi);  // 006E10D3 push esi
    CallAt(c, 0x0011DB20, 0x006E10D9);  // 006E10D4 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E10D9 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E10DE jnz 0x006E10E5
        c.eax = 0x922E94u;  // 006E10E0 mov eax, 0x922E94
    }
    Push(c, 0x8D368A8Cu);  // 006E10E5 push 0x8D368A8C
    c.ecx = c.eax;  // 006E10EA mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E10F1);  // 006E10EC call 0x00458DA0
    c.ecx = c.eax;  // 006E10F1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E10F8);  // 006E10F3 call 0x0011DD20
    Push(c, 0x81A9D4u);  // 006E10F8 push 0x81A9D4
    Push(c, c.esi);  // 006E10FD push esi
    CallAt(c, 0x0011DB20, 0x006E1103);  // 006E10FE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E1103 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E1108 jnz 0x006E110F
        c.eax = 0x922E94u;  // 006E110A mov eax, 0x922E94
    }
    Push(c, 0xCF846B4Au);  // 006E110F push 0xCF846B4A
    c.ecx = c.eax;  // 006E1114 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E111B);  // 006E1116 call 0x00458DA0
    c.ecx = c.eax;  // 006E111B mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E1122);  // 006E111D call 0x0011DD20
    c.edx = R32(0x921FDCu);  // 006E1122 mov edx, [0x00921FDC]
    Push(c, 0x81A9BCu);  // 006E1128 push 0x81A9BC
    c.ecx = c.esp + 0x14u;  // 006E112D lea ecx, [esp+0x14]
    W32(c.edx + 0x858u, c.esi);  // 006E1131 mov [edx+0x858], esi
    CallAt(c, 0x0011EB50, 0x006E113C);  // 006E1137 call 0x0011EB50
    Push(c, c.ebx);  // 006E113C push ebx
    Push(c, c.ebx);  // 006E113D push ebx
    Push(c, c.ebx);  // 006E113E push ebx
    c.eax = c.esp + 0x1Cu;  // 006E113F lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 006E1143 push 0xD786B4C
    Push(c, c.eax);  // 006E1148 push eax
    W8(c.esp + 0x34u, uint8_t(0xDu));  // 006E1149 mov byte ptr [esp+0x34], 0x0D
    CallAt(c, R32(0x9221C4u), 0x006E1154);  // 006E114E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006E1154 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 006E1157 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 006E115B mov esi, eax
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E115D mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E1166);  // 006E1161 call 0x0011D640
    Push(c, 0x816A70u);  // 006E1166 push 0x816A70
    c.ecx = c.esp + 0x14u;  // 006E116B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E1174);  // 006E116F call 0x0011EB50
    Push(c, c.ecx);  // 006E1174 push ecx
    c.edx = c.esp + 0x14u;  // 006E1175 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006E1179 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E117B mov [esp+0x18], esp
    Push(c, c.edx);  // 006E117F push edx
    W8(c.esp + 0x28u, uint8_t(0xEu));  // 006E1180 mov byte ptr [esp+0x28], 0x0E
    CallAt(c, 0x0011D5E0, 0x006E118A);  // 006E1185 call 0x0011D5E0
    Push(c, c.esi);  // 006E118A push esi
    CallAt(c, R32(0x922D2Cu), 0x006E1191);  // 006E118B call [0x00922D2C]
    c.esp = c.esp + 0x8u;  // 006E1191 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 006E1194 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E1198 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E11A1);  // 006E119C call 0x0011D640
    Push(c, c.ecx);  // 006E11A1 push ecx
    c.eax = c.esp + 0x10u;  // 006E11A2 lea eax, [esp+0x10]
    c.ecx = c.esp;  // 006E11A6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E11A8 mov [esp+0x18], esp
    Push(c, c.eax);  // 006E11AC push eax
    CallAt(c, 0x0011D5E0, 0x006E11B2);  // 006E11AD call 0x0011D5E0
    Push(c, c.esi);  // 006E11B2 push esi
    CallAt(c, R32(0x922C1Cu), 0x006E11B9);  // 006E11B3 call [0x00922C1C]
    Push(c, 0x40800000u);  // 006E11B9 push 0x40800000
    Push(c, c.esi);  // 006E11BE push esi
    CallAt(c, R32(0x922DF4u), 0x006E11C5);  // 006E11BF call [0x00922DF4]
    Push(c, 0x3D4CCCCDu);  // 006E11C5 push 0x3D4CCCCD
    Push(c, c.esi);  // 006E11CA push esi
    CallAt(c, R32(0x922C5Cu), 0x006E11D1);  // 006E11CB call [0x00922C5C]
    Push(c, 0x42C80000u);  // 006E11D1 push 0x42C80000
    Push(c, c.esi);  // 006E11D6 push esi
    CallAt(c, R32(0x922D0Cu), 0x006E11DD);  // 006E11D7 call [0x00922D0C]
    Push(c, 0x1u);  // 006E11DD push 0x01
    Push(c, c.esi);  // 006E11DF push esi
    CallAt(c, R32(0x922D24u), 0x006E11E6);  // 006E11E0 call [0x00922D24]
    Push(c, 0x4A742400u);  // 006E11E6 push 0x4A742400
    Push(c, c.esi);  // 006E11EB push esi
    CallAt(c, R32(0x922C8Cu), 0x006E11F2);  // 006E11EC call [0x00922C8C]
    c.esp = c.esp + 0x30u;  // 006E11F2 add esp, 0x30
    Push(c, 0x816A7Cu);  // 006E11F5 push 0x816A7C
    c.ecx = c.esp + 0x14u;  // 006E11FA lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E1203);  // 006E11FE call 0x0011EB50
    Push(c, c.ecx);  // 006E1203 push ecx
    c.edx = c.esp + 0x14u;  // 006E1204 lea edx, [esp+0x14]
    c.ecx = c.esp;  // 006E1208 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006E120A mov [esp+0x18], esp
    Push(c, c.edx);  // 006E120E push edx
    W8(c.esp + 0x28u, uint8_t(0xFu));  // 006E120F mov byte ptr [esp+0x28], 0x0F
    CallAt(c, 0x0011D5E0, 0x006E1219);  // 006E1214 call 0x0011D5E0
    Push(c, c.esi);  // 006E1219 push esi
    CallAt(c, R32(0x922C44u), 0x006E1220);  // 006E121A call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 006E1220 add esp, 0x08
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E1223 mov byte ptr [esp+0x20], bl
    c.ecx = c.esp + 0x10u;  // 006E1227 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x006E1230);  // 006E122B call 0x0011D640
    Push(c, 0x816A7Cu);  // 006E1230 push 0x816A7C
    Push(c, c.ecx);  // 006E1235 push ecx
    c.eax = c.esp;  // 006E1236 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006E1238 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 006E123C mov [eax], esi
    CallAt(c, 0x0012DB50, 0x006E1243);  // 006E123E call 0x0012DB50
    c.esp = c.esp + 0x4u;  // 006E1243 add esp, 0x04
    c.ecx = c.eax;  // 006E1246 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E124D);  // 006E1248 call 0x0011DD20
    Push(c, 0x922EBCu);  // 006E124D push 0x922EBC
    Push(c, 0x922EBCu);  // 006E1252 push 0x922EBC
    Push(c, 0x922EA4u);  // 006E1257 push 0x922EA4
    Push(c, 0x922EBCu);  // 006E125C push 0x922EBC
    Push(c, c.ecx);  // 006E1261 push ecx
    c.eax = c.esp;  // 006E1262 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 006E1264 mov [esp+0x28], esp
    Push(c, 0x19BBF0u);  // 006E1268 push 0x19BBF0
    Push(c, c.ebx);  // 006E126D push ebx
    Push(c, c.ebx);  // 006E126E push ebx
    Push(c, c.ebx);  // 006E126F push ebx
    Push(c, c.ebx);  // 006E1270 push ebx
    W32(c.eax, c.esi);  // 006E1271 mov [eax], esi
    CallAt(c, 0x0045A5B0, 0x006E1278);  // 006E1273 call 0x0045A5B0
    c.eax = R32(0x921FDCu);  // 006E1278 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x938u);  // 006E127D mov eax, [eax+0x938]
    Push(c, c.ebx);  // 006E1283 push ebx
    Push(c, c.eax);  // 006E1284 push eax
    CallAt(c, R32(0x92255Cu), 0x006E128B);  // 006E1285 call [0x0092255C]
    c.esp = c.esp + 0x30u;  // 006E128B add esp, 0x30
    Push(c, 0x81A9ACu);  // 006E128E push 0x81A9AC
    Push(c, c.esi);  // 006E1293 push esi
    CallAt(c, 0x0011DB20, 0x006E1299);  // 006E1294 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E1299 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E129E jnz 0x006E12A5
        c.eax = 0x922E94u;  // 006E12A0 mov eax, 0x922E94
    }
    Push(c, 0x8D368A8Cu);  // 006E12A5 push 0x8D368A8C
    c.ecx = c.eax;  // 006E12AA mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E12B1);  // 006E12AC call 0x00458DA0
    c.ecx = c.eax;  // 006E12B1 mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E12B8);  // 006E12B3 call 0x0011DD20
    Push(c, 0x81A9BCu);  // 006E12B8 push 0x81A9BC
    Push(c, c.esi);  // 006E12BD push esi
    CallAt(c, 0x0011DB20, 0x006E12C3);  // 006E12BE call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006E12C3 add esp, 0x04
    if (c.eax == c.ebx) {  // 006E12C8 jnz 0x006E12CF
        c.eax = 0x922E94u;  // 006E12CA mov eax, 0x922E94
    }
    Push(c, 0xCF846B4Au);  // 006E12CF push 0xCF846B4A
    c.ecx = c.eax;  // 006E12D4 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006E12DB);  // 006E12D6 call 0x00458DA0
    c.ecx = c.eax;  // 006E12DB mov ecx, eax
    CallAt(c, 0x0011DD20, 0x006E12E2);  // 006E12DD call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 006E12E2 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x938u, c.esi);  // 006E12E8 mov [ecx+0x938], esi
    Push(c, 0x7F6038u);  // 006E12EE push 0x7F6038
    c.ecx = c.esp + 0x14u;  // 006E12F3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006E12FC);  // 006E12F7 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 006E12FC mov edx, [0x00921FDC]
    Push(c, c.ebx);  // 006E1302 push ebx
    c.edx = c.edx + 0xA64u;  // 006E1303 add edx, 0xA64
    Push(c, c.edx);  // 006E1309 push edx
    c.eax = 0x2D36ED4Eu;  // 006E130A mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006E130F push eax
    c.eax = c.esp + 0x1Cu;  // 006E1310 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006E1314 push eax
    W8(c.esp + 0x30u, uint8_t(0x10u));  // 006E1315 mov byte ptr [esp+0x30], 0x10
    CallAt(c, 0x0011F5D0, 0x006E131F);  // 006E131A call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006E131F add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006E1322 lea ecx, [esp+0x10]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E1326 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E132F);  // 006E132A call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006E132F lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006E1333 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006E1340);  // 006E133B call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006E1340 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006E1344 pop edi
    c.esi = Pop(c);  // 006E1345 pop esi
    W32(c.fs_base, c.ecx);  // 006E1346 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006E134D pop ebx
    c.esp = c.esp + 0x18u;  // 006E134E add esp, 0x18
    return Ret(c);  // 006E1351 ret
}

// BroLvl_mons1_PlayFxIds_WaitNotifyLoop_6EB8A0 (006EB8A0): the texts fxid_0, fx_1, fxid_1, fxid_2, fx_2, fx_3, fxid_3, fx_4; calls ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrField_he5d3774f, DynArray_Resize4_PROLOGUE, ScrWait_NotifyName, Scr_Free; the script interface's 0x9221DC, 0x9221F4; a loop; an SEH frame
void BroLvl_mons1_PlayFxIds_WaitNotifyLoop_6EB8A0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006EB8A0 push 0xFFFFFFFF
    Push(c, 0x360F37u);  // 006EB8A2 push 0x360F37
    c.eax = R32(c.fs_base);  // 006EB8A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EB8AD push eax
    W32(c.fs_base, c.esp);  // 006EB8AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x68u;  // 006EB8B5 sub esp, 0x68
    Push(c, c.ebx);  // 006EB8B8 push ebx
    Push(c, c.ebp);  // 006EB8B9 push ebp
    c.ebx = 0u;  // 006EB8BA xor ebx, ebx
    Push(c, c.esi);  // 006EB8BC push esi
    Push(c, c.edi);  // 006EB8BD push edi
    W32(c.esp + 0x3Cu, c.ebx);  // 006EB8BE mov [esp+0x3C], ebx
    W32(c.esp + 0x40u, c.ebx);  // 006EB8C2 mov [esp+0x40], ebx
    W32(c.esp + 0x44u, c.ebx);  // 006EB8C6 mov [esp+0x44], ebx
    W32(c.esp + 0x80u, c.ebx);  // 006EB8CA mov [esp+0x80], ebx
    W32(c.esp + 0x30u, c.ebx);  // 006EB8D1 mov [esp+0x30], ebx
    W32(c.esp + 0x34u, c.ebx);  // 006EB8D5 mov [esp+0x34], ebx
    W32(c.esp + 0x38u, c.ebx);  // 006EB8D9 mov [esp+0x38], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006EB8DD mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006EB8E1 mov [esp+0x28], ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 006EB8E5 mov [esp+0x2C], ebx
    W32(c.esp + 0x18u, c.ebx);  // 006EB8E9 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 006EB8ED mov [esp+0x1C], ebx
    W32(c.esp + 0x20u, c.ebx);  // 006EB8F1 mov [esp+0x20], ebx
    Push(c, 0x81B068u);  // 006EB8F5 push 0x81B068
    c.ecx = c.esp + 0x14u;  // 006EB8FA lea ecx, [esp+0x14]
    W8(c.esp + 0x84u, uint8_t(0x3u));  // 006EB8FE mov byte ptr [esp+0x84], 0x03
    CallAt(c, 0x0011EB50, 0x006EB90B);  // 006EB906 call 0x0011EB50
    Push(c, c.ebx);  // 006EB90B push ebx
    c.ecx = c.esp + 0x40u;  // 006EB90C lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006EB910 push ecx
    c.eax = 0x93C97595u;  // 006EB911 mov eax, 0x93C97595
    Push(c, c.eax);  // 006EB916 push eax
    c.edx = c.esp + 0x1Cu;  // 006EB917 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EB91B push edx
    W8(c.esp + 0x90u, uint8_t(0x4u));  // 006EB91C mov byte ptr [esp+0x90], 0x04
    CallAt(c, 0x0011F5D0, 0x006EB929);  // 006EB924 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EB929 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EB92C lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 006EB930 mov byte ptr [esp+0x80], 0x03
    CallAt(c, 0x0011D640, 0x006EB93D);  // 006EB938 call 0x0011D640
    W32(c.esp + 0x6Cu, c.ebx);  // 006EB93D mov [esp+0x6C], ebx
    W32(c.esp + 0x70u, c.ebx);  // 006EB941 mov [esp+0x70], ebx
    W32(c.esp + 0x74u, c.ebx);  // 006EB945 mov [esp+0x74], ebx
    c.ecx = R32(c.esp + 0x44u);  // 006EB949 mov ecx, [esp+0x44]
    c.eax = 0u;  // 006EB94D xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EB951 setnle al
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 006EB954 mov byte ptr [esp+0x80], 0x05
    if (c.eax == c.ebx) goto loc_006EBA2A;  // 006EB95E jz 0x006EBA2A
    c.edi = 0u;  // 006EB964 xor edi, edi
    c.esi = 0x1u;  // 006EB966 mov esi, 0x01
    goto loc_006EB970;  // 006EB96B jmp 0x006EB970
loc_006EB970:
    c.eax = c.esi - 0x1u;  // 006EB970 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 006EB975 jnb 0x006EB97F
        c.eax = R32(c.esp + 0x3Cu);  // 006EB977 mov eax, [esp+0x3C]
        c.eax = c.eax + c.edi;  // 006EB97B add eax, edi
        goto loc_006EB994;  // 006EB97D jmp 0x006EB994
    }
    c.ecx = c.esi + 0x3u;  // 006EB97F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EB982 push ecx
    Push(c, c.esi);  // 006EB983 push esi
    c.ecx = c.esp + 0x44u;  // 006EB984 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006EB98D);  // 006EB988 call 0x00015A90
    c.edx = R32(c.esp + 0x3Cu);  // 006EB98D mov edx, [esp+0x3C]
    c.eax = c.edi + c.edx * 1;  // 006EB991 lea eax, [edi+edx*1]
loc_006EB994:
    c.eax = R32(c.eax);  // 006EB994 mov eax, [eax]
    Push(c, c.ecx);  // 006EB996 push ecx
    c.ecx = c.esp;  // 006EB997 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EB999 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006EB99D mov [ecx], eax
    CallAt(c, 0x00191770, 0x006EB9A4);  // 006EB99F call 0x00191770
    c.ecx = R32(c.esp + 0x48u);  // 006EB9A4 mov ecx, [esp+0x48]
    c.ebp = c.eax;  // 006EB9A8 mov ebp, eax
    c.eax = c.esi - 0x1u;  // 006EB9AA lea eax, [esi-0x01]
    c.esp = c.esp + 0x4u;  // 006EB9AD add esp, 0x04
    if (c.eax < c.ecx) {  // 006EB9B2 jnb 0x006EB9BD
        c.ecx = R32(c.esp + 0x3Cu);  // 006EB9B4 mov ecx, [esp+0x3C]
        c.eax = c.edi + c.ecx * 1;  // 006EB9B8 lea eax, [edi+ecx*1]
        goto loc_006EB9D1;  // 006EB9BB jmp 0x006EB9D1
    }
    c.edx = c.esi + 0x3u;  // 006EB9BD lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EB9C0 push edx
    Push(c, c.esi);  // 006EB9C1 push esi
    c.ecx = c.esp + 0x44u;  // 006EB9C2 lea ecx, [esp+0x44]
    CallAt(c, 0x00015A90, 0x006EB9CB);  // 006EB9C6 call 0x00015A90
    c.eax = R32(c.esp + 0x3Cu);  // 006EB9CB mov eax, [esp+0x3C]
    c.eax = c.eax + c.edi;  // 006EB9CF add eax, edi
loc_006EB9D1:
    c.eax = R32(c.eax);  // 006EB9D1 mov eax, [eax]
    Push(c, c.ebx);  // 006EB9D3 push ebx
    Push(c, c.ebx);  // 006EB9D4 push ebx
    Push(c, c.ebx);  // 006EB9D5 push ebx
    Push(c, c.ebp);  // 006EB9D6 push ebp
    Push(c, c.eax);  // 006EB9D7 push eax
    CallAt(c, R32(0x9221DCu), 0x006EB9DE);  // 006EB9D8 call [0x009221DC]
    c.ecx = R32(c.esp + 0x88u);  // 006EB9DE mov ecx, [esp+0x88]
    c.ebp = c.eax;  // 006EB9E5 mov ebp, eax
    c.eax = c.esi - 0x1u;  // 006EB9E7 lea eax, [esi-0x01]
    c.esp = c.esp + 0x14u;  // 006EB9EA add esp, 0x14
    if (c.eax < c.ecx) {  // 006EB9EF jnb 0x006EB9FA
        c.ecx = R32(c.esp + 0x6Cu);  // 006EB9F1 mov ecx, [esp+0x6C]
        c.eax = c.edi + c.ecx * 1;  // 006EB9F5 lea eax, [edi+ecx*1]
        goto loc_006EBA0E;  // 006EB9F8 jmp 0x006EBA0E
    }
    c.edx = c.esi + 0x3u;  // 006EB9FA lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EB9FD push edx
    Push(c, c.esi);  // 006EB9FE push esi
    c.ecx = c.esp + 0x74u;  // 006EB9FF lea ecx, [esp+0x74]
    CallAt(c, 0x0045CAD0, 0x006EBA08);  // 006EBA03 call 0x0045CAD0
    c.eax = R32(c.esp + 0x6Cu);  // 006EBA08 mov eax, [esp+0x6C]
    c.eax = c.eax + c.edi;  // 006EBA0C add eax, edi
loc_006EBA0E:
    c.esi = c.esi + 1u;  // 006EBA0E inc esi
    W32(c.eax, c.ebp);  // 006EBA0F mov [eax], ebp
    c.ecx = R32(c.esp + 0x44u);  // 006EBA11 mov ecx, [esp+0x44]
    c.eax = 0u;  // 006EBA15 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006EBA17 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006EBA1A lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBA1F setl al
    if (c.eax != c.ebx) goto loc_006EB970;  // 006EBA24 jnz 0x006EB970
loc_006EBA2A:
    c.eax = R32(0x921FDCu);  // 006EBA2A mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 006EBA31 jz 0x006EBA38
        c.ecx = c.eax + 0x4u;  // 006EBA33 lea ecx, [eax+0x04]
        goto loc_006EBA3A;  // 006EBA36 jmp 0x006EBA3A
    }
    c.ecx = 0u;  // 006EBA38 xor ecx, ecx
loc_006EBA3A:
    Push(c, 0x81B060u);  // 006EBA3A push 0x81B060
    Push(c, c.ecx);  // 006EBA3F push ecx
    c.ecx = R32(c.ecx);  // 006EBA40 mov ecx, [ecx]
    c.eax = c.esp;  // 006EBA42 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBA44 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006EBA48 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBA4F);  // 006EBA4A call 0x0011E750
    c.edi = R32(c.esp + 0x7Cu);  // 006EBA4F mov edi, [esp+0x7C]
    c.eax = 0u;  // 006EBA53 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EBA55 add esp, 0x08
    c.esi = 0u;  // 006EBA58 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebx)) ? 1u : 0u);  // 006EBA5C setnle al
    if (c.eax == c.ebx) goto loc_006EBA9E;  // 006EBA61 jz 0x006EBA9E
    c.ebp = R32(c.esp + 0x6Cu);  // 006EBA63 mov ebp, [esp+0x6C]
loc_006EBA67:
    if (c.esi >= c.edi) {  // 006EBA69 jb 0x006EBA84
        c.eax = c.esi + 0x1u;  // 006EBA6B lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006EBA6E lea edx, [eax+0x03]
        Push(c, c.edx);  // 006EBA71 push edx
        Push(c, c.eax);  // 006EBA72 push eax
        c.ecx = c.esp + 0x74u;  // 006EBA73 lea ecx, [esp+0x74]
        CallAt(c, 0x0045CAD0, 0x006EBA7C);  // 006EBA77 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x6Cu);  // 006EBA7C mov ebp, [esp+0x6C]
        c.edi = R32(c.esp + 0x74u);  // 006EBA80 mov edi, [esp+0x74]
    }
    c.eax = R32(c.ebp + c.esi * 4);  // 006EBA84 mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 006EBA88 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBA8F);  // 006EBA89 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBA8F add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBA92 inc esi
    c.eax = 0u;  // 006EBA93 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBA97 setl al
    if (c.eax != c.ebx) goto loc_006EBA67;  // 006EBA9C jnz 0x006EBA67
loc_006EBA9E:
    Push(c, 0x81B058u);  // 006EBA9E push 0x81B058
    c.ecx = c.esp + 0x14u;  // 006EBAA3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EBAAC);  // 006EBAA7 call 0x0011EB50
    Push(c, c.ebx);  // 006EBAAC push ebx
    c.ecx = c.esp + 0x34u;  // 006EBAAD lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006EBAB1 push ecx
    c.eax = 0x93C97595u;  // 006EBAB2 mov eax, 0x93C97595
    Push(c, c.eax);  // 006EBAB7 push eax
    c.edx = c.esp + 0x1Cu;  // 006EBAB8 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EBABC push edx
    W8(c.esp + 0x90u, uint8_t(0x6u));  // 006EBABD mov byte ptr [esp+0x90], 0x06
    CallAt(c, 0x0011F5D0, 0x006EBACA);  // 006EBAC5 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EBACA add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EBACD lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 006EBAD1 mov byte ptr [esp+0x80], 0x05
    CallAt(c, 0x0011D640, 0x006EBADE);  // 006EBAD9 call 0x0011D640
    W32(c.esp + 0x60u, c.ebx);  // 006EBADE mov [esp+0x60], ebx
    W32(c.esp + 0x64u, c.ebx);  // 006EBAE2 mov [esp+0x64], ebx
    W32(c.esp + 0x68u, c.ebx);  // 006EBAE6 mov [esp+0x68], ebx
    c.ecx = R32(c.esp + 0x38u);  // 006EBAEA mov ecx, [esp+0x38]
    c.eax = 0u;  // 006EBAEE xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006EBAF2 setnle al
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006EBAF5 mov byte ptr [esp+0x80], 0x07
    if (c.eax == c.ebx) goto loc_006EBBC4;  // 006EBAFF jz 0x006EBBC4
    c.edi = 0u;  // 006EBB05 xor edi, edi
    c.esi = 0x1u;  // 006EBB07 mov esi, 0x01
    c.esp = c.esp;  // 006EBB0C lea esp, [esp]
loc_006EBB10:
    c.ebx = c.esi - 0x1u;  // 006EBB10 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006EBB15 jnb 0x006EBB1F
        c.eax = R32(c.esp + 0x30u);  // 006EBB17 mov eax, [esp+0x30]
        c.eax = c.eax + c.edi;  // 006EBB1B add eax, edi
        goto loc_006EBB34;  // 006EBB1D jmp 0x006EBB34
    }
    c.ecx = c.esi + 0x3u;  // 006EBB1F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBB22 push ecx
    Push(c, c.esi);  // 006EBB23 push esi
    c.ecx = c.esp + 0x38u;  // 006EBB24 lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006EBB2D);  // 006EBB28 call 0x00015A90
    c.edx = R32(c.esp + 0x30u);  // 006EBB2D mov edx, [esp+0x30]
    c.eax = c.edi + c.edx * 1;  // 006EBB31 lea eax, [edi+edx*1]
loc_006EBB34:
    c.eax = R32(c.eax);  // 006EBB34 mov eax, [eax]
    Push(c, c.ecx);  // 006EBB36 push ecx
    c.ecx = c.esp;  // 006EBB37 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EBB39 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006EBB3D mov [ecx], eax
    CallAt(c, 0x00191770, 0x006EBB44);  // 006EBB3F call 0x00191770
    c.ebp = c.eax;  // 006EBB44 mov ebp, eax
    c.eax = R32(c.esp + 0x3Cu);  // 006EBB46 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x4u;  // 006EBB4A add esp, 0x04
    if (c.ebx < c.eax) {  // 006EBB4F jnb 0x006EBB5A
        c.ecx = R32(c.esp + 0x30u);  // 006EBB51 mov ecx, [esp+0x30]
        c.eax = c.edi + c.ecx * 1;  // 006EBB55 lea eax, [edi+ecx*1]
        goto loc_006EBB6E;  // 006EBB58 jmp 0x006EBB6E
    }
    c.edx = c.esi + 0x3u;  // 006EBB5A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBB5D push edx
    Push(c, c.esi);  // 006EBB5E push esi
    c.ecx = c.esp + 0x38u;  // 006EBB5F lea ecx, [esp+0x38]
    CallAt(c, 0x00015A90, 0x006EBB68);  // 006EBB63 call 0x00015A90
    c.eax = R32(c.esp + 0x30u);  // 006EBB68 mov eax, [esp+0x30]
    c.eax = c.eax + c.edi;  // 006EBB6C add eax, edi
loc_006EBB6E:
    c.eax = R32(c.eax);  // 006EBB6E mov eax, [eax]
    Push(c, 0x0u);  // 006EBB70 push 0x00
    Push(c, 0x0u);  // 006EBB72 push 0x00
    Push(c, 0x0u);  // 006EBB74 push 0x00
    Push(c, c.ebp);  // 006EBB76 push ebp
    Push(c, c.eax);  // 006EBB77 push eax
    CallAt(c, R32(0x9221DCu), 0x006EBB7E);  // 006EBB78 call [0x009221DC]
    c.ebp = c.eax;  // 006EBB7E mov ebp, eax
    c.eax = R32(c.esp + 0x7Cu);  // 006EBB80 mov eax, [esp+0x7C]
    c.esp = c.esp + 0x14u;  // 006EBB84 add esp, 0x14
    if (c.ebx < c.eax) {  // 006EBB89 jnb 0x006EBB94
        c.ecx = R32(c.esp + 0x60u);  // 006EBB8B mov ecx, [esp+0x60]
        c.eax = c.edi + c.ecx * 1;  // 006EBB8F lea eax, [edi+ecx*1]
        goto loc_006EBBA8;  // 006EBB92 jmp 0x006EBBA8
    }
    c.edx = c.esi + 0x3u;  // 006EBB94 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBB97 push edx
    Push(c, c.esi);  // 006EBB98 push esi
    c.ecx = c.esp + 0x68u;  // 006EBB99 lea ecx, [esp+0x68]
    CallAt(c, 0x0045CAD0, 0x006EBBA2);  // 006EBB9D call 0x0045CAD0
    c.eax = R32(c.esp + 0x60u);  // 006EBBA2 mov eax, [esp+0x60]
    c.eax = c.eax + c.edi;  // 006EBBA6 add eax, edi
loc_006EBBA8:
    c.esi = c.esi + 1u;  // 006EBBA8 inc esi
    W32(c.eax, c.ebp);  // 006EBBA9 mov [eax], ebp
    c.ecx = R32(c.esp + 0x38u);  // 006EBBAB mov ecx, [esp+0x38]
    c.eax = 0u;  // 006EBBAF xor eax, eax
    c.edi = c.edi + 0x4u;  // 006EBBB1 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006EBBB4 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBBB9 setl al
    if (c.eax != 0) goto loc_006EBB10;  // 006EBBBE jnz 0x006EBB10
loc_006EBBC4:
    Push(c, 0x81B050u);  // 006EBBC4 push 0x81B050
    c.ecx = c.esp + 0x14u;  // 006EBBC9 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EBBD2);  // 006EBBCD call 0x0011EB50
    c.esi = 0u;  // 006EBBD2 xor esi, esi
    Push(c, c.esi);  // 006EBBD4 push esi
    c.ecx = c.esp + 0x28u;  // 006EBBD5 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006EBBD9 push ecx
    c.eax = 0x93C97595u;  // 006EBBDA mov eax, 0x93C97595
    Push(c, c.eax);  // 006EBBDF push eax
    c.edx = c.esp + 0x1Cu;  // 006EBBE0 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EBBE4 push edx
    W8(c.esp + 0x90u, uint8_t(0x8u));  // 006EBBE5 mov byte ptr [esp+0x90], 0x08
    CallAt(c, 0x0011F5D0, 0x006EBBF2);  // 006EBBED call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EBBF2 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EBBF5 lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006EBBF9 mov byte ptr [esp+0x80], 0x07
    CallAt(c, 0x0011D640, 0x006EBC06);  // 006EBC01 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 006EBC06 mov eax, [0x00921FDC]
    if (c.eax != c.esi) {  // 006EBC0D jz 0x006EBC14
        c.ecx = c.eax + 0x4u;  // 006EBC0F lea ecx, [eax+0x04]
        goto loc_006EBC16;  // 006EBC12 jmp 0x006EBC16
    }
    c.ecx = 0u;  // 006EBC14 xor ecx, ecx
loc_006EBC16:
    Push(c, 0x81B048u);  // 006EBC16 push 0x81B048
    Push(c, c.ecx);  // 006EBC1B push ecx
    c.ecx = R32(c.ecx);  // 006EBC1C mov ecx, [ecx]
    c.eax = c.esp;  // 006EBC1E mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBC20 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006EBC24 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBC2B);  // 006EBC26 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006EBC2B add esp, 0x08
    W32(c.esp + 0x48u, c.esi);  // 006EBC2E mov [esp+0x48], esi
    W32(c.esp + 0x4Cu, c.esi);  // 006EBC32 mov [esp+0x4C], esi
    W32(c.esp + 0x50u, c.esi);  // 006EBC36 mov [esp+0x50], esi
    c.ecx = R32(c.esp + 0x2Cu);  // 006EBC3A mov ecx, [esp+0x2C]
    c.eax = 0u;  // 006EBC3E xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.esi)) ? 1u : 0u);  // 006EBC42 setnle al
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 006EBC45 mov byte ptr [esp+0x80], 0x09
    if (c.eax == c.esi) goto loc_006EBD17;  // 006EBC4F jz 0x006EBD17
    c.edi = 0u;  // 006EBC55 xor edi, edi
    c.esi = 0x1u;  // 006EBC57 mov esi, 0x01
    c.esp = c.esp;  // 006EBC5C lea esp, [esp]
loc_006EBC60:
    c.ebx = c.esi - 0x1u;  // 006EBC60 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006EBC65 jnb 0x006EBC70
        c.edx = R32(c.esp + 0x24u);  // 006EBC67 mov edx, [esp+0x24]
        c.eax = c.edi + c.edx * 1;  // 006EBC6B lea eax, [edi+edx*1]
        goto loc_006EBC85;  // 006EBC6E jmp 0x006EBC85
    }
    c.eax = c.esi + 0x3u;  // 006EBC70 lea eax, [esi+0x03]
    Push(c, c.eax);  // 006EBC73 push eax
    Push(c, c.esi);  // 006EBC74 push esi
    c.ecx = c.esp + 0x2Cu;  // 006EBC75 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006EBC7E);  // 006EBC79 call 0x00015A90
    c.ecx = R32(c.esp + 0x24u);  // 006EBC7E mov ecx, [esp+0x24]
    c.eax = c.edi + c.ecx * 1;  // 006EBC82 lea eax, [edi+ecx*1]
loc_006EBC85:
    c.edx = R32(c.eax);  // 006EBC85 mov edx, [eax]
    Push(c, c.ecx);  // 006EBC87 push ecx
    c.ecx = c.esp;  // 006EBC88 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EBC8A mov [esp+0x14], esp
    W32(c.ecx, c.edx);  // 006EBC8E mov [ecx], edx
    CallAt(c, 0x00191770, 0x006EBC95);  // 006EBC90 call 0x00191770
    c.ebp = c.eax;  // 006EBC95 mov ebp, eax
    c.eax = R32(c.esp + 0x30u);  // 006EBC97 mov eax, [esp+0x30]
    c.esp = c.esp + 0x4u;  // 006EBC9B add esp, 0x04
    if (c.ebx < c.eax) {  // 006EBCA0 jnb 0x006EBCAA
        c.eax = R32(c.esp + 0x24u);  // 006EBCA2 mov eax, [esp+0x24]
        c.eax = c.eax + c.edi;  // 006EBCA6 add eax, edi
        goto loc_006EBCBF;  // 006EBCA8 jmp 0x006EBCBF
    }
    c.ecx = c.esi + 0x3u;  // 006EBCAA lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBCAD push ecx
    Push(c, c.esi);  // 006EBCAE push esi
    c.ecx = c.esp + 0x2Cu;  // 006EBCAF lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x006EBCB8);  // 006EBCB3 call 0x00015A90
    c.edx = R32(c.esp + 0x24u);  // 006EBCB8 mov edx, [esp+0x24]
    c.eax = c.edi + c.edx * 1;  // 006EBCBC lea eax, [edi+edx*1]
loc_006EBCBF:
    c.eax = R32(c.eax);  // 006EBCBF mov eax, [eax]
    Push(c, 0x0u);  // 006EBCC1 push 0x00
    Push(c, 0x0u);  // 006EBCC3 push 0x00
    Push(c, 0x0u);  // 006EBCC5 push 0x00
    Push(c, c.ebp);  // 006EBCC7 push ebp
    Push(c, c.eax);  // 006EBCC8 push eax
    CallAt(c, R32(0x9221DCu), 0x006EBCCF);  // 006EBCC9 call [0x009221DC]
    c.ebp = c.eax;  // 006EBCCF mov ebp, eax
    c.eax = R32(c.esp + 0x64u);  // 006EBCD1 mov eax, [esp+0x64]
    c.esp = c.esp + 0x14u;  // 006EBCD5 add esp, 0x14
    if (c.ebx < c.eax) {  // 006EBCDA jnb 0x006EBCE4
        c.eax = R32(c.esp + 0x48u);  // 006EBCDC mov eax, [esp+0x48]
        c.eax = c.eax + c.edi;  // 006EBCE0 add eax, edi
        goto loc_006EBCF9;  // 006EBCE2 jmp 0x006EBCF9
    }
    c.ecx = c.esi + 0x3u;  // 006EBCE4 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBCE7 push ecx
    Push(c, c.esi);  // 006EBCE8 push esi
    c.ecx = c.esp + 0x50u;  // 006EBCE9 lea ecx, [esp+0x50]
    CallAt(c, 0x0045CAD0, 0x006EBCF2);  // 006EBCED call 0x0045CAD0
    c.edx = R32(c.esp + 0x48u);  // 006EBCF2 mov edx, [esp+0x48]
    c.eax = c.edi + c.edx * 1;  // 006EBCF6 lea eax, [edi+edx*1]
loc_006EBCF9:
    c.esi = c.esi + 1u;  // 006EBCF9 inc esi
    W32(c.eax, c.ebp);  // 006EBCFA mov [eax], ebp
    c.ecx = R32(c.esp + 0x2Cu);  // 006EBCFC mov ecx, [esp+0x2C]
    c.edx = 0u;  // 006EBD00 xor edx, edx
    c.eax = c.esi - 0x1u;  // 006EBD02 lea eax, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 006EBD05 add edi, 0x04
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBD0A setl dl
    c.eax = c.edx;  // 006EBD0D mov eax, edx
    if (c.eax != 0) goto loc_006EBC60;  // 006EBD11 jnz 0x006EBC60
loc_006EBD17:
    c.eax = R32(0x921FDCu);  // 006EBD17 mov eax, [0x00921FDC]
    c.ebp = 0u;  // 006EBD1C xor ebp, ebp
    if (c.eax != c.ebp) {  // 006EBD20 jz 0x006EBD27
        c.ecx = c.eax + 0x4u;  // 006EBD22 lea ecx, [eax+0x04]
        goto loc_006EBD29;  // 006EBD25 jmp 0x006EBD29
    }
    c.ecx = 0u;  // 006EBD27 xor ecx, ecx
loc_006EBD29:
    Push(c, 0x81B040u);  // 006EBD29 push 0x81B040
    Push(c, c.ecx);  // 006EBD2E push ecx
    c.ecx = R32(c.ecx);  // 006EBD2F mov ecx, [ecx]
    c.eax = c.esp;  // 006EBD31 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBD33 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006EBD37 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBD3E);  // 006EBD39 call 0x0011E750
    c.edi = R32(c.esp + 0x70u);  // 006EBD3E mov edi, [esp+0x70]
    c.eax = 0u;  // 006EBD42 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EBD44 add esp, 0x08
    c.esi = 0u;  // 006EBD47 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > int32_t(c.ebp)) ? 1u : 0u);  // 006EBD4B setnle al
    if (c.eax == c.ebp) goto loc_006EBD8C;  // 006EBD50 jz 0x006EBD8C
    c.ebx = R32(c.esp + 0x60u);  // 006EBD52 mov ebx, [esp+0x60]
loc_006EBD56:
    if (c.esi >= c.edi) {  // 006EBD58 jb 0x006EBD73
        c.eax = c.esi + 0x1u;  // 006EBD5A lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006EBD5D lea edx, [eax+0x03]
        Push(c, c.edx);  // 006EBD60 push edx
        Push(c, c.eax);  // 006EBD61 push eax
        c.ecx = c.esp + 0x68u;  // 006EBD62 lea ecx, [esp+0x68]
        CallAt(c, 0x0045CAD0, 0x006EBD6B);  // 006EBD66 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x60u);  // 006EBD6B mov ebx, [esp+0x60]
        c.edi = R32(c.esp + 0x68u);  // 006EBD6F mov edi, [esp+0x68]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 006EBD73 mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 006EBD76 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBD7D);  // 006EBD77 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBD7D add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBD80 inc esi
    c.eax = 0u;  // 006EBD81 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBD85 setl al
    if (c.eax != c.ebp) goto loc_006EBD56;  // 006EBD8A jnz 0x006EBD56
loc_006EBD8C:
    Push(c, 0x81B038u);  // 006EBD8C push 0x81B038
    c.ecx = c.esp + 0x14u;  // 006EBD91 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006EBD9A);  // 006EBD95 call 0x0011EB50
    Push(c, c.ebp);  // 006EBD9A push ebp
    c.ecx = c.esp + 0x1Cu;  // 006EBD9B lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006EBD9F push ecx
    c.eax = 0x93C97595u;  // 006EBDA0 mov eax, 0x93C97595
    Push(c, c.eax);  // 006EBDA5 push eax
    c.edx = c.esp + 0x1Cu;  // 006EBDA6 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EBDAA push edx
    W8(c.esp + 0x90u, uint8_t(0xAu));  // 006EBDAB mov byte ptr [esp+0x90], 0x0A
    CallAt(c, 0x0011F5D0, 0x006EBDB8);  // 006EBDB3 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006EBDB8 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006EBDBB lea ecx, [esp+0x10]
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 006EBDBF mov byte ptr [esp+0x80], 0x09
    CallAt(c, 0x0011D640, 0x006EBDCC);  // 006EBDC7 call 0x0011D640
    W32(c.esp + 0x54u, c.ebp);  // 006EBDCC mov [esp+0x54], ebp
    W32(c.esp + 0x58u, c.ebp);  // 006EBDD0 mov [esp+0x58], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 006EBDD4 mov [esp+0x5C], ebp
    c.ecx = R32(c.esp + 0x20u);  // 006EBDD8 mov ecx, [esp+0x20]
    c.eax = 0u;  // 006EBDDC xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 006EBDE0 setnle al
    W8(c.esp + 0x80u, uint8_t(0xBu));  // 006EBDE3 mov byte ptr [esp+0x80], 0x0B
    if (c.eax == c.ebp) goto loc_006EBEB4;  // 006EBDED jz 0x006EBEB4
    c.edi = 0u;  // 006EBDF3 xor edi, edi
    c.esi = 0x1u;  // 006EBDF5 mov esi, 0x01
    c.ebx = c.ebx;  // 006EBDFA lea ebx, [ebx]
loc_006EBE00:
    c.ebx = c.esi - 0x1u;  // 006EBE00 lea ebx, [esi-0x01]
    if (c.ebx < c.ecx) {  // 006EBE05 jnb 0x006EBE0F
        c.eax = R32(c.esp + 0x18u);  // 006EBE07 mov eax, [esp+0x18]
        c.eax = c.eax + c.edi;  // 006EBE0B add eax, edi
        goto loc_006EBE24;  // 006EBE0D jmp 0x006EBE24
    }
    c.ecx = c.esi + 0x3u;  // 006EBE0F lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 006EBE12 push ecx
    Push(c, c.esi);  // 006EBE13 push esi
    c.ecx = c.esp + 0x20u;  // 006EBE14 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006EBE1D);  // 006EBE18 call 0x00015A90
    c.edx = R32(c.esp + 0x18u);  // 006EBE1D mov edx, [esp+0x18]
    c.eax = c.edi + c.edx * 1;  // 006EBE21 lea eax, [edi+edx*1]
loc_006EBE24:
    c.eax = R32(c.eax);  // 006EBE24 mov eax, [eax]
    Push(c, c.ecx);  // 006EBE26 push ecx
    c.ecx = c.esp;  // 006EBE27 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006EBE29 mov [esp+0x18], esp
    W32(c.ecx, c.eax);  // 006EBE2D mov [ecx], eax
    CallAt(c, 0x00191770, 0x006EBE34);  // 006EBE2F call 0x00191770
    c.ebp = c.eax;  // 006EBE34 mov ebp, eax
    c.eax = R32(c.esp + 0x24u);  // 006EBE36 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006EBE3A add esp, 0x04
    if (c.ebx < c.eax) {  // 006EBE3F jnb 0x006EBE4A
        c.ecx = R32(c.esp + 0x18u);  // 006EBE41 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006EBE45 lea eax, [edi+ecx*1]
        goto loc_006EBE5E;  // 006EBE48 jmp 0x006EBE5E
    }
    c.edx = c.esi + 0x3u;  // 006EBE4A lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBE4D push edx
    Push(c, c.esi);  // 006EBE4E push esi
    c.ecx = c.esp + 0x20u;  // 006EBE4F lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006EBE58);  // 006EBE53 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006EBE58 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006EBE5C add eax, edi
loc_006EBE5E:
    c.eax = R32(c.eax);  // 006EBE5E mov eax, [eax]
    Push(c, 0x0u);  // 006EBE60 push 0x00
    Push(c, 0x0u);  // 006EBE62 push 0x00
    Push(c, 0x0u);  // 006EBE64 push 0x00
    Push(c, c.ebp);  // 006EBE66 push ebp
    Push(c, c.eax);  // 006EBE67 push eax
    CallAt(c, R32(0x9221DCu), 0x006EBE6E);  // 006EBE68 call [0x009221DC]
    c.ebp = c.eax;  // 006EBE6E mov ebp, eax
    c.eax = R32(c.esp + 0x70u);  // 006EBE70 mov eax, [esp+0x70]
    c.esp = c.esp + 0x14u;  // 006EBE74 add esp, 0x14
    if (c.ebx < c.eax) {  // 006EBE79 jnb 0x006EBE84
        c.ecx = R32(c.esp + 0x54u);  // 006EBE7B mov ecx, [esp+0x54]
        c.eax = c.edi + c.ecx * 1;  // 006EBE7F lea eax, [edi+ecx*1]
        goto loc_006EBE98;  // 006EBE82 jmp 0x006EBE98
    }
    c.edx = c.esi + 0x3u;  // 006EBE84 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006EBE87 push edx
    Push(c, c.esi);  // 006EBE88 push esi
    c.ecx = c.esp + 0x5Cu;  // 006EBE89 lea ecx, [esp+0x5C]
    CallAt(c, 0x0045CAD0, 0x006EBE92);  // 006EBE8D call 0x0045CAD0
    c.eax = R32(c.esp + 0x54u);  // 006EBE92 mov eax, [esp+0x54]
    c.eax = c.eax + c.edi;  // 006EBE96 add eax, edi
loc_006EBE98:
    c.esi = c.esi + 1u;  // 006EBE98 inc esi
    W32(c.eax, c.ebp);  // 006EBE99 mov [eax], ebp
    c.ecx = R32(c.esp + 0x20u);  // 006EBE9B mov ecx, [esp+0x20]
    c.eax = 0u;  // 006EBE9F xor eax, eax
    c.edi = c.edi + 0x4u;  // 006EBEA1 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006EBEA4 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006EBEA9 setl al
    if (c.eax != 0) goto loc_006EBE00;  // 006EBEAE jnz 0x006EBE00
loc_006EBEB4:
    c.eax = R32(0x921FDCu);  // 006EBEB4 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006EBEBB jz 0x006EBEC2
        c.ecx = c.eax + 0x4u;  // 006EBEBD lea ecx, [eax+0x04]
        goto loc_006EBEC4;  // 006EBEC0 jmp 0x006EBEC4
    }
    c.ecx = 0u;  // 006EBEC2 xor ecx, ecx
loc_006EBEC4:
    Push(c, 0x81B030u);  // 006EBEC4 push 0x81B030
    Push(c, c.ecx);  // 006EBEC9 push ecx
    c.ecx = R32(c.ecx);  // 006EBECA mov ecx, [ecx]
    c.eax = c.esp;  // 006EBECC mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006EBECE mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006EBED2 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006EBED9);  // 006EBED4 call 0x0011E750
    c.edi = R32(c.esp + 0x58u);  // 006EBED9 mov edi, [esp+0x58]
    c.ebp = R32(c.esp + 0x50u);  // 006EBEDD mov ebp, [esp+0x50]
    c.eax = 0u;  // 006EBEE1 xor eax, eax
    c.esp = c.esp + 0x8u;  // 006EBEE3 add esp, 0x08
    c.esi = 0u;  // 006EBEE6 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006EBEEA setnle al
    if (c.eax == 0) goto loc_006EBF28;  // 006EBEEF jz 0x006EBF28
loc_006EBEF1:
    if (c.esi >= c.edi) {  // 006EBEF3 jb 0x006EBF0E
        c.eax = c.esi + 0x1u;  // 006EBEF5 lea eax, [esi+0x01]
        c.edx = c.eax + 0x3u;  // 006EBEF8 lea edx, [eax+0x03]
        Push(c, c.edx);  // 006EBEFB push edx
        Push(c, c.eax);  // 006EBEFC push eax
        c.ecx = c.esp + 0x50u;  // 006EBEFD lea ecx, [esp+0x50]
        CallAt(c, 0x0045CAD0, 0x006EBF06);  // 006EBF01 call 0x0045CAD0
        c.ebp = R32(c.esp + 0x48u);  // 006EBF06 mov ebp, [esp+0x48]
        c.edi = R32(c.esp + 0x50u);  // 006EBF0A mov edi, [esp+0x50]
    }
    c.eax = R32(c.ebp + c.esi * 4);  // 006EBF0E mov eax, [ebp+esi*4]
    Push(c, c.eax);  // 006EBF12 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBF19);  // 006EBF13 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBF19 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBF1C inc esi
    c.eax = 0u;  // 006EBF1D xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBF21 setl al
    if (c.eax != 0) goto loc_006EBEF1;  // 006EBF26 jnz 0x006EBEF1
loc_006EBF28:
    c.edi = R32(c.esp + 0x5Cu);  // 006EBF28 mov edi, [esp+0x5C]
    c.ebx = R32(c.esp + 0x54u);  // 006EBF2C mov ebx, [esp+0x54]
    c.eax = 0u;  // 006EBF30 xor eax, eax
    c.esi = 0u;  // 006EBF32 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edi) > 0) ? 1u : 0u);  // 006EBF36 setnle al
    if (c.eax == 0) goto loc_006EBF76;  // 006EBF3B jz 0x006EBF76
    c.ecx = c.ecx;  // 006EBF3D lea ecx, [ecx]
loc_006EBF40:
    if (c.esi >= c.edi) {  // 006EBF42 jb 0x006EBF5D
        c.eax = c.esi + 0x1u;  // 006EBF44 lea eax, [esi+0x01]
        c.ecx = c.eax + 0x3u;  // 006EBF47 lea ecx, [eax+0x03]
        Push(c, c.ecx);  // 006EBF4A push ecx
        Push(c, c.eax);  // 006EBF4B push eax
        c.ecx = c.esp + 0x5Cu;  // 006EBF4C lea ecx, [esp+0x5C]
        CallAt(c, 0x0045CAD0, 0x006EBF55);  // 006EBF50 call 0x0045CAD0
        c.ebx = R32(c.esp + 0x54u);  // 006EBF55 mov ebx, [esp+0x54]
        c.edi = R32(c.esp + 0x5Cu);  // 006EBF59 mov edi, [esp+0x5C]
    }
    c.eax = R32(c.ebx + c.esi * 4);  // 006EBF5D mov eax, [ebx+esi*4]
    Push(c, c.eax);  // 006EBF60 push eax
    CallAt(c, R32(0x9221F4u), 0x006EBF67);  // 006EBF61 call [0x009221F4]
    c.esp = c.esp + 0x4u;  // 006EBF67 add esp, 0x04
    c.esi = c.esi + 1u;  // 006EBF6A inc esi
    c.eax = 0u;  // 006EBF6B xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edi)) ? 1u : 0u);  // 006EBF6F setl al
    if (c.eax != 0) goto loc_006EBF40;  // 006EBF74 jnz 0x006EBF40
loc_006EBF76:
    ua = c.ebx;
    W8(c.esp + 0x80u, uint8_t(0x9u));  // 006EBF78 mov byte ptr [esp+0x80], 0x09
    if (ua != 0) {  // 006EBF80 jz 0x006EBF8B
        Push(c, c.ebx);  // 006EBF82 push ebx
        CallAt(c, 0x002F5E10, 0x006EBF88);  // 006EBF83 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBF88 add esp, 0x04
    }
    ua = c.ebp;
    W8(c.esp + 0x80u, uint8_t(0x7u));  // 006EBF8D mov byte ptr [esp+0x80], 0x07
    if (ua != 0) {  // 006EBF95 jz 0x006EBFA0
        Push(c, c.ebp);  // 006EBF97 push ebp
        CallAt(c, 0x002F5E10, 0x006EBF9D);  // 006EBF98 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBF9D add esp, 0x04
    }
    c.eax = R32(c.esp + 0x60u);  // 006EBFA0 mov eax, [esp+0x60]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x5u));  // 006EBFA6 mov byte ptr [esp+0x80], 0x05
    if (ua != 0) {  // 006EBFAE jz 0x006EBFB9
        Push(c, c.eax);  // 006EBFB0 push eax
        CallAt(c, 0x002F5E10, 0x006EBFB6);  // 006EBFB1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBFB6 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x6Cu);  // 006EBFB9 mov eax, [esp+0x6C]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x3u));  // 006EBFBF mov byte ptr [esp+0x80], 0x03
    if (ua != 0) {  // 006EBFC7 jz 0x006EBFD2
        Push(c, c.eax);  // 006EBFC9 push eax
        CallAt(c, 0x002F5E10, 0x006EBFCF);  // 006EBFCA call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBFCF add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 006EBFD2 mov eax, [esp+0x18]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x2u));  // 006EBFD8 mov byte ptr [esp+0x80], 0x02
    if (ua != 0) {  // 006EBFE0 jz 0x006EBFEB
        Push(c, c.eax);  // 006EBFE2 push eax
        CallAt(c, 0x002F5E10, 0x006EBFE8);  // 006EBFE3 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EBFE8 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 006EBFEB mov eax, [esp+0x24]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x1u));  // 006EBFF1 mov byte ptr [esp+0x80], 0x01
    if (ua != 0) {  // 006EBFF9 jz 0x006EC004
        Push(c, c.eax);  // 006EBFFB push eax
        CallAt(c, 0x002F5E10, 0x006EC001);  // 006EBFFC call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC001 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x30u);  // 006EC004 mov eax, [esp+0x30]
    ua = c.eax;
    W8(c.esp + 0x80u, uint8_t(0x0u));  // 006EC00A mov byte ptr [esp+0x80], 0x00
    if (ua != 0) {  // 006EC012 jz 0x006EC01D
        Push(c, c.eax);  // 006EC014 push eax
        CallAt(c, 0x002F5E10, 0x006EC01A);  // 006EC015 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC01A add esp, 0x04
    }
    c.eax = R32(c.esp + 0x3Cu);  // 006EC01D mov eax, [esp+0x3C]
    ua = c.eax;
    W32(c.esp + 0x80u, 0xFFFFFFFFu);  // 006EC023 mov dword ptr [esp+0x80], 0xFFFFFFFF
    if (ua != 0) {  // 006EC02E jz 0x006EC039
        Push(c, c.eax);  // 006EC030 push eax
        CallAt(c, 0x002F5E10, 0x006EC036);  // 006EC031 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EC036 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x78u);  // 006EC039 mov ecx, [esp+0x78]
    c.edi = Pop(c);  // 006EC03D pop edi
    c.esi = Pop(c);  // 006EC03E pop esi
    c.ebp = Pop(c);  // 006EC03F pop ebp
    W32(c.fs_base, c.ecx);  // 006EC040 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EC047 pop ebx
    c.esp = c.esp + 0x74u;  // 006EC048 add esp, 0x74
    return Ret(c);  // 006EC04B ret
}

// BroLvl_mons1_Event6MillDrones_WaitTillLoop_6F4CED (006F4CED): a piece of BroLvl_mons1_Event6MillDrones (+0x92D); the texts tag_flash; calls DynArray_Resize, ScriptString_ConcatText, ScriptString_Assign, ScriptString_Release, ScrString_CopyAppendInt, Scr_WaitTill, Scr_Wait, DynArray_ReserveString_PROLOGUE, ScriptString_FromText, Scr_StartThread_ent_ent_hash_str_ent_ent_b_KASSPASS, Scr_Free; the script interface's 0x9221C4, 0x922214, 0x9228CC, 0x92220C, 0x92261C, 0x922B24, 0x922620, 0x922BA4, 0x9228D4, 0x922BA0, 0x9221E0, 0x922B20, 0x922444, 0x922280, 0x92226C, 0x922540, 0x9221A4; a loop
void BroLvl_mons1_Event6MillDrones_WaitTillLoop_6F4CED(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    double da = 0, db = 0;
    goto loc_006F4CED;
loc_006F4CE4:
    c.ebp = R32(c.esp + 0x98u);  // 006F4CE4 mov ebp, [esp+0x98]
    goto loc_006F4CF0;  // 006F4CEB jmp 0x006F4CF0
loc_006F4CED:
    c.ecx = c.ecx;  // 006F4CED lea ecx, [ecx]
loc_006F4CF0:
    Push(c, 0x0u);  // 006F4CF0 push 0x00
    Push(c, 0x0u);  // 006F4CF2 push 0x00
    c.ecx = c.esp + 0x30u;  // 006F4CF4 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x006F4CFD);  // 006F4CF8 call 0x00015A90
    ua = c.edi; ub = 0x1u;
    c.eax = c.esp + 0x58u;  // 006F4D00 lea eax, [esp+0x58]
    if (ua == ub) {  // 006F4D04 jnz 0x006F4E75
        Push(c, 0x81B4F8u);  // 006F4D0A push 0x81B4F8
        Push(c, c.eax);  // 006F4D0F push eax
        c.ecx = c.esp + 0x11Cu;  // 006F4D10 lea ecx, [esp+0x11C]
        Push(c, c.ecx);  // 006F4D17 push ecx
        CallAt(c, 0x0011EEC0, 0x006F4D1D);  // 006F4D18 call 0x0011EEC0
        c.esp = c.esp + 0xCu;  // 006F4D1D add esp, 0x0C
        Push(c, c.eax);  // 006F4D20 push eax
        c.ecx = c.esp + 0x3Cu;  // 006F4D21 lea ecx, [esp+0x3C]
        W8(c.esp + 0x200u, uint8_t(0x16u));  // 006F4D25 mov byte ptr [esp+0x200], 0x16
        CallAt(c, 0x0011D600, 0x006F4D32);  // 006F4D2D call 0x0011D600
        c.ecx = c.esp + 0x114u;  // 006F4D32 lea ecx, [esp+0x114]
        W8(c.esp + 0x1FCu, uint8_t(0x10u));  // 006F4D39 mov byte ptr [esp+0x1FC], 0x10
        CallAt(c, 0x0011D640, 0x006F4D46);  // 006F4D41 call 0x0011D640
        Push(c, 0x0u);  // 006F4D46 push 0x00
        Push(c, 0x0u);  // 006F4D48 push 0x00
        Push(c, 0x0u);  // 006F4D4A push 0x00
        c.edx = c.esp + 0x44u;  // 006F4D4C lea edx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 006F4D50 push 0xD786B4C
        Push(c, c.edx);  // 006F4D55 push edx
        CallAt(c, R32(0x9221C4u), 0x006F4D5C);  // 006F4D56 call [0x009221C4]
        c.esi = c.eax;  // 006F4D5C mov esi, eax
        c.eax = R32(c.esp + 0x44u);  // 006F4D5E mov eax, [esp+0x44]
        c.esp = c.esp + 0x14u;  // 006F4D62 add esp, 0x14
        if (int32_t(c.eax) == 0) {  // 006F4D67 jnbe 0x006F4D75
            Push(c, 0x4u);  // 006F4D69 push 0x04
            Push(c, c.edi);  // 006F4D6B push edi
            c.ecx = c.esp + 0x30u;  // 006F4D6C lea ecx, [esp+0x30]
            CallAt(c, 0x00015A90, 0x006F4D75);  // 006F4D70 call 0x00015A90
        }
        c.ebx = R32(c.esp + 0x28u);  // 006F4D75 mov ebx, [esp+0x28]
        Push(c, 0x81B4F4u);  // 006F4D79 push 0x81B4F4
        c.eax = c.esp + 0x5Cu;  // 006F4D7E lea eax, [esp+0x5C]
        Push(c, c.eax);  // 006F4D82 push eax
        c.ecx = c.esp + 0x120u;  // 006F4D83 lea ecx, [esp+0x120]
        Push(c, c.ecx);  // 006F4D8A push ecx
        W32(c.ebx, c.esi);  // 006F4D8B mov [ebx], esi
        CallAt(c, 0x0011EEC0, 0x006F4D92);  // 006F4D8D call 0x0011EEC0
        c.esp = c.esp + 0xCu;  // 006F4D92 add esp, 0x0C
        Push(c, c.eax);  // 006F4D95 push eax
        c.ecx = c.esp + 0x3Cu;  // 006F4D96 lea ecx, [esp+0x3C]
        W8(c.esp + 0x200u, uint8_t(0x17u));  // 006F4D9A mov byte ptr [esp+0x200], 0x17
        CallAt(c, 0x0011D600, 0x006F4DA7);  // 006F4DA2 call 0x0011D600
        c.ecx = c.esp + 0x118u;  // 006F4DA7 lea ecx, [esp+0x118]
        W8(c.esp + 0x1FCu, uint8_t(0x10u));  // 006F4DAE mov byte ptr [esp+0x1FC], 0x10
        CallAt(c, 0x0011D640, 0x006F4DBB);  // 006F4DB6 call 0x0011D640
        Push(c, 0x0u);  // 006F4DBB push 0x00
        Push(c, 0x0u);  // 006F4DBD push 0x00
        Push(c, 0x0u);  // 006F4DBF push 0x00
        c.edx = c.esp + 0x44u;  // 006F4DC1 lea edx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 006F4DC5 push 0xD786B4C
        Push(c, c.edx);  // 006F4DCA push edx
        CallAt(c, R32(0x9221C4u), 0x006F4DD1);  // 006F4DCB call [0x009221C4]
        c.esi = c.eax;  // 006F4DD1 mov esi, eax
        c.eax = R32(c.esp + 0x44u);  // 006F4DD3 mov eax, [esp+0x44]
        c.esp = c.esp + 0x14u;  // 006F4DD7 add esp, 0x14
        if (c.eax <= 0x1u) {  // 006F4DDD jnbe 0x006F4DF0
            Push(c, 0x5u);  // 006F4DDF push 0x05
            Push(c, 0x2u);  // 006F4DE1 push 0x02
            c.ecx = c.esp + 0x30u;  // 006F4DE3 lea ecx, [esp+0x30]
            CallAt(c, 0x00015A90, 0x006F4DEC);  // 006F4DE7 call 0x00015A90
            c.ebx = R32(c.esp + 0x28u);  // 006F4DEC mov ebx, [esp+0x28]
        }
        Push(c, 0x81B4F0u);  // 006F4DF0 push 0x81B4F0
        c.eax = c.esp + 0x5Cu;  // 006F4DF5 lea eax, [esp+0x5C]
        Push(c, c.eax);  // 006F4DF9 push eax
        c.ecx = c.esp + 0xFCu;  // 006F4DFA lea ecx, [esp+0xFC]
        Push(c, c.ecx);  // 006F4E01 push ecx
        W32(c.ebx + 0x4u, c.esi);  // 006F4E02 mov [ebx+0x04], esi
        CallAt(c, 0x0011EEC0, 0x006F4E0A);  // 006F4E05 call 0x0011EEC0
        c.esp = c.esp + 0xCu;  // 006F4E0A add esp, 0x0C
        Push(c, c.eax);  // 006F4E0D push eax
        c.ecx = c.esp + 0x3Cu;  // 006F4E0E lea ecx, [esp+0x3C]
        W8(c.esp + 0x200u, uint8_t(0x18u));  // 006F4E12 mov byte ptr [esp+0x200], 0x18
        CallAt(c, 0x0011D600, 0x006F4E1F);  // 006F4E1A call 0x0011D600
        c.ecx = c.esp + 0xF4u;  // 006F4E1F lea ecx, [esp+0xF4]
        W8(c.esp + 0x1FCu, uint8_t(0x10u));  // 006F4E26 mov byte ptr [esp+0x1FC], 0x10
        CallAt(c, 0x0011D640, 0x006F4E33);  // 006F4E2E call 0x0011D640
        Push(c, 0x0u);  // 006F4E33 push 0x00
        Push(c, 0x0u);  // 006F4E35 push 0x00
        Push(c, 0x0u);  // 006F4E37 push 0x00
        c.edx = c.esp + 0x44u;  // 006F4E39 lea edx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 006F4E3D push 0xD786B4C
        Push(c, c.edx);  // 006F4E42 push edx
        CallAt(c, R32(0x9221C4u), 0x006F4E49);  // 006F4E43 call [0x009221C4]
        c.esi = c.eax;  // 006F4E49 mov esi, eax
        c.eax = R32(c.esp + 0x44u);  // 006F4E4B mov eax, [esp+0x44]
        c.esp = c.esp + 0x14u;  // 006F4E4F add esp, 0x14
        if (c.eax > 0x2u) {  // 006F4E55 jbe 0x006F4E5F
            c.eax = c.ebx + 0x8u;  // 006F4E57 lea eax, [ebx+0x08]
            goto loc_006F4EF0;  // 006F4E5A jmp 0x006F4EF0
        }
        Push(c, 0x6u);  // 006F4E5F push 0x06
        Push(c, 0x3u);  // 006F4E61 push 0x03
        c.ecx = c.esp + 0x30u;  // 006F4E63 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006F4E6C);  // 006F4E67 call 0x00015A90
        c.eax = R32(c.esp + 0x28u);  // 006F4E6C mov eax, [esp+0x28]
        c.eax = c.eax + 0x8u;  // 006F4E70 add eax, 0x08
        goto loc_006F4EF0;  // 006F4E73 jmp 0x006F4EF0
    }
    Push(c, c.edi);  // 006F4E75 push edi
    Push(c, c.eax);  // 006F4E76 push eax
    c.ecx = c.esp + 0x10Cu;  // 006F4E77 lea ecx, [esp+0x10C]
    Push(c, c.ecx);  // 006F4E7E push ecx
    CallAt(c, 0x0011B1C0, 0x006F4E84);  // 006F4E7F call 0x0011B1C0
    c.esp = c.esp + 0xCu;  // 006F4E84 add esp, 0x0C
    Push(c, c.eax);  // 006F4E87 push eax
    c.ecx = c.esp + 0x3Cu;  // 006F4E88 lea ecx, [esp+0x3C]
    W8(c.esp + 0x200u, uint8_t(0x19u));  // 006F4E8C mov byte ptr [esp+0x200], 0x19
    CallAt(c, 0x0011D600, 0x006F4E99);  // 006F4E94 call 0x0011D600
    c.ecx = c.esp + 0x104u;  // 006F4E99 lea ecx, [esp+0x104]
    W8(c.esp + 0x1FCu, uint8_t(0x10u));  // 006F4EA0 mov byte ptr [esp+0x1FC], 0x10
    CallAt(c, 0x0011D640, 0x006F4EAD);  // 006F4EA8 call 0x0011D640
    Push(c, 0x0u);  // 006F4EAD push 0x00
    Push(c, 0x0u);  // 006F4EAF push 0x00
    Push(c, 0x0u);  // 006F4EB1 push 0x00
    c.edx = c.esp + 0x44u;  // 006F4EB3 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 006F4EB7 push 0xD786B4C
    Push(c, c.edx);  // 006F4EBC push edx
    CallAt(c, R32(0x9221C4u), 0x006F4EC3);  // 006F4EBD call [0x009221C4]
    c.esi = c.eax;  // 006F4EC3 mov esi, eax
    Push(c, c.esi);  // 006F4EC5 push esi
    CallAt(c, R32(0x922214u), 0x006F4ECC);  // 006F4EC6 call [0x00922214]
    c.esp = c.esp + 0x18u;  // 006F4ECC add esp, 0x18
    if (c.eax == 0) goto loc_006F5524;  // 006F4ED1 jz 0x006F5524
    c.eax = R32(c.esp + 0x30u);  // 006F4ED7 mov eax, [esp+0x30]
    if (int32_t(c.eax) == 0) {  // 006F4EDD jnbe 0x006F4EEC
        Push(c, 0x4u);  // 006F4EDF push 0x04
        Push(c, 0x1u);  // 006F4EE1 push 0x01
        c.ecx = c.esp + 0x30u;  // 006F4EE3 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006F4EEC);  // 006F4EE7 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 006F4EEC mov eax, [esp+0x28]
loc_006F4EF0:
    c.xmm[0] = X86Xmm{};  // 006F4EF0 xorps xmm0, xmm0
    W32(c.eax, c.esi);  // 006F4EF3 mov [eax], esi
    ua = c.edi; ub = R32(c.esp + 0x24u);
    W32(c.esp + 0x164u, c.xmm[0].u[0]);  // 006F4EF9 movss [esp+0x164], xmm0
    W32(c.esp + 0x168u, c.xmm[0].u[0]);  // 006F4F02 movss [esp+0x168], xmm0
    W32(c.esp + 0x16Cu, c.xmm[0].u[0]);  // 006F4F0B movss [esp+0x16C], xmm0
    if (ua >= ub) {  // 006F4F14 jb 0x006F4F27
        c.edx = c.edi + 0x4u;  // 006F4F16 lea edx, [edi+0x04]
        Push(c, c.edx);  // 006F4F19 push edx
        c.eax = c.edi + 0x1u;  // 006F4F1A lea eax, [edi+0x01]
        Push(c, c.eax);  // 006F4F1D push eax
        c.ecx = c.esp + 0x24u;  // 006F4F1E lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006F4F27);  // 006F4F22 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x1Cu);  // 006F4F27 mov ecx, [esp+0x1C]
    c.ebx = c.ecx + c.edi * 4;  // 006F4F2B lea ebx, [ecx+edi*4]
    c.edx = c.esp + 0x164u;  // 006F4F2E lea edx, [esp+0x164]
    c.eax = c.ebx;  // 006F4F35 mov eax, ebx
    c.eax = R32(c.eax);  // 006F4F37 mov eax, [eax]
    Push(c, c.edx);  // 006F4F39 push edx
    Push(c, c.eax);  // 006F4F3A push eax
    Push(c, c.ebp);  // 006F4F3B push ebp
    CallAt(c, R32(0x9228CCu), 0x006F4F42);  // 006F4F3C call [0x009228CC]
    c.esp = c.esp + 0xCu;  // 006F4F42 add esp, 0x0C
    c.eax = 0x3D70A110u;  // 006F4F45 mov eax, 0x3D70A110
    Push(c, c.eax);  // 006F4F4A push eax
    Push(c, c.ecx);  // 006F4F4B push ecx
    c.eax = c.esp;  // 006F4F4C mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F4F4E mov [esp+0x3C], esp
    W32(c.eax, c.ebp);  // 006F4F52 mov [eax], ebp
    CallAt(c, 0x0011E570, 0x006F4F59);  // 006F4F54 call 0x0011E570
    Push(c, 0x3F000000u);  // 006F4F59 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x006F4F63);  // 006F4F5E call 0x0011E4F0
    c.eax = R32(c.esp + 0x60u);  // 006F4F63 mov eax, [esp+0x60]
    c.esp = c.esp + 0xCu;  // 006F4F67 add esp, 0x0C
    if (c.edi >= c.eax) {  // 006F4F6C jb 0x006F4F7F
        c.ecx = c.edi + 0x4u;  // 006F4F6E lea ecx, [edi+0x04]
        Push(c, c.ecx);  // 006F4F71 push ecx
        c.edx = c.edi + 0x1u;  // 006F4F72 lea edx, [edi+0x01]
        Push(c, c.edx);  // 006F4F75 push edx
        c.ecx = c.esp + 0x54u;  // 006F4F76 lea ecx, [esp+0x54]
        CallAt(c, 0x0045C2E0, 0x006F4F7F);  // 006F4F7A call 0x0045C2E0
    }
    c.eax = R32(c.esp + 0x4Cu);  // 006F4F7F mov eax, [esp+0x4C]
    c.esi = c.eax + c.edi * 4;  // 006F4F83 lea esi, [eax+edi*4]
    if (c.edi >= R32(c.esp + 0x48u)) {  // 006F4F8A jb 0x006F4F9D
        c.edx = c.edi + 0x4u;  // 006F4F8C lea edx, [edi+0x04]
        Push(c, c.edx);  // 006F4F8F push edx
        c.eax = c.edi + 0x1u;  // 006F4F90 lea eax, [edi+0x01]
        Push(c, c.eax);  // 006F4F93 push eax
        c.ecx = c.esp + 0x48u;  // 006F4F94 lea ecx, [esp+0x48]
        CallAt(c, 0x00015A90, 0x006F4F9D);  // 006F4F98 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x40u);  // 006F4F9D mov ecx, [esp+0x40]
    Push(c, 0x0u);  // 006F4FA1 push 0x00
    c.ebp = c.ecx + c.edi * 4;  // 006F4FA3 lea ebp, [ecx+edi*4]
    Push(c, 0xACD845DDu);  // 006F4FA6 push 0xACD845DD
    c.eax = c.ebp;  // 006F4FAB mov eax, ebp
    c.eax = R32(c.eax);  // 006F4FAD mov eax, [eax]
    Push(c, c.esi);  // 006F4FAF push esi
    Push(c, c.eax);  // 006F4FB0 push eax
    CallAt(c, R32(0x92220Cu), 0x006F4FB7);  // 006F4FB1 call [0x0092220C]
    c.eax = R32(c.esp + 0x58u);  // 006F4FB7 mov eax, [esp+0x58]
    c.esp = c.esp + 0x10u;  // 006F4FBB add esp, 0x10
    ua = c.edi; ub = c.eax;
    c.esi = 0xACD845DDu;  // 006F4FC0 mov esi, 0xACD845DD
    if (ua < ub) {  // 006F4FC5 jnb 0x006F4FCB
        c.ecx = c.ebp;  // 006F4FC7 mov ecx, ebp
        goto loc_006F4FE3;  // 006F4FC9 jmp 0x006F4FE3
    }
    c.edx = c.edi + 0x4u;  // 006F4FCB lea edx, [edi+0x04]
    Push(c, c.edx);  // 006F4FCE push edx
    c.eax = c.edi + 0x1u;  // 006F4FCF lea eax, [edi+0x01]
    Push(c, c.eax);  // 006F4FD2 push eax
    c.ecx = c.esp + 0x48u;  // 006F4FD3 lea ecx, [esp+0x48]
    CallAt(c, 0x00015A90, 0x006F4FDC);  // 006F4FD7 call 0x00015A90
    c.ecx = R32(c.esp + 0x40u);  // 006F4FDC mov ecx, [esp+0x40]
    c.ecx = c.ecx + c.edi * 4;  // 006F4FE0 lea ecx, [ecx+edi*4]
loc_006F4FE3:
    c.edx = R32(c.ecx);  // 006F4FE3 mov edx, [ecx]
    Push(c, c.esi);  // 006F4FE5 push esi
    Push(c, c.ecx);  // 006F4FE6 push ecx
    c.eax = c.esp;  // 006F4FE7 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006F4FE9 mov [esp+0x3C], esp
    W32(c.eax, c.edx);  // 006F4FED mov [eax], edx
    CallAt(c, 0x0011E570, 0x006F4FF4);  // 006F4FEF call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006F4FF4 add esp, 0x08
    Push(c, 0x8389C0u);  // 006F4FF7 push 0x8389C0
    c.ecx = c.esp + 0x14u;  // 006F4FFC lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006F5005);  // 006F5000 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006F5005 movss xmm0, dword ptr [0x00922EB8]
    c.esi = R32(c.esp + 0x98u);  // 006F500D mov esi, [esp+0x98]
    c.eax = c.esp + 0x10u;  // 006F5014 lea eax, [esp+0x10]
    Push(c, c.eax);  // 006F5018 push eax
    c.ecx = c.esp + 0xACu;  // 006F5019 lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 006F5020 push ecx
    Push(c, c.esi);  // 006F5021 push esi
    W8(c.esp + 0x208u, uint8_t(0x1Au));  // 006F5022 mov byte ptr [esp+0x208], 0x1A
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 006F502A movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 006F5033 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 006F503C movss [esp+0xBC], xmm0
    CallAt(c, R32(0x92261Cu), 0x006F504B);  // 006F5045 call [0x0092261C]
    c.eax = R32(c.esp + 0xB4u);  // 006F504B mov eax, [esp+0xB4]
    c.ecx = R32(c.esp + 0xB8u);  // 006F5052 mov ecx, [esp+0xB8]
    c.ebp = R32(c.esp + 0x24u);  // 006F5059 mov ebp, [esp+0x24]
    c.edx = c.esp;  // 006F505D mov edx, esp
    W32(c.edx, c.eax);  // 006F505F mov [edx], eax
    c.eax = R32(c.esp + 0xBCu);  // 006F5061 mov eax, [esp+0xBC]
    W32(c.edx + 0x4u, c.ecx);  // 006F5068 mov [edx+0x04], ecx
    Push(c, c.ebp);  // 006F506B push ebp
    W32(c.edx + 0x8u, c.eax);  // 006F506C mov [edx+0x08], eax
    CallAt(c, R32(0x922B24u), 0x006F5075);  // 006F506F call [0x00922B24]
    c.esp = c.esp + 0x10u;  // 006F5075 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006F5078 lea ecx, [esp+0x10]
    W8(c.esp + 0x1FCu, uint8_t(0x10u));  // 006F507C mov byte ptr [esp+0x1FC], 0x10
    CallAt(c, 0x0011D640, 0x006F5089);  // 006F5084 call 0x0011D640
    Push(c, 0x8389C0u);  // 006F5089 push 0x8389C0
    c.ecx = c.esp + 0x18u;  // 006F508E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006F5097);  // 006F5092 call 0x0011EB50
    LoadSS(c, 0, R32(0x922EB8u));  // 006F5097 movss xmm0, dword ptr [0x00922EB8]
    c.ecx = c.esp + 0x14u;  // 006F509F lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006F50A3 push ecx
    c.edx = c.esp + 0xC4u;  // 006F50A4 lea edx, [esp+0xC4]
    Push(c, c.edx);  // 006F50AB push edx
    Push(c, c.esi);  // 006F50AC push esi
    W8(c.esp + 0x208u, uint8_t(0x1Bu));  // 006F50AD mov byte ptr [esp+0x208], 0x1B
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 006F50B5 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 006F50BE movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 006F50C7 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x922620u), 0x006F50D6);  // 006F50D0 call [0x00922620]
    c.ecx = R32(c.esp + 0xCCu);  // 006F50D6 mov ecx, [esp+0xCC]
    c.edx = R32(c.esp + 0xD0u);  // 006F50DD mov edx, [esp+0xD0]
    c.eax = c.esp;  // 006F50E4 mov eax, esp
    W32(c.eax, c.ecx);  // 006F50E6 mov [eax], ecx
    c.ecx = R32(c.esp + 0xD4u);  // 006F50E8 mov ecx, [esp+0xD4]
    W32(c.eax + 0x4u, c.edx);  // 006F50EF mov [eax+0x04], edx
    Push(c, c.ebp);  // 006F50F2 push ebp
    W32(c.eax + 0x8u, c.ecx);  // 006F50F3 mov [eax+0x08], ecx
    CallAt(c, R32(0x922BA4u), 0x006F50FC);  // 006F50F6 call [0x00922BA4]
    c.esp = c.esp + 0x10u;  // 006F50FC add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006F50FF lea ecx, [esp+0x14]
    W8(c.esp + 0x1FCu, uint8_t(0x10u));  // 006F5103 mov byte ptr [esp+0x1FC], 0x10
    CallAt(c, 0x0011D640, 0x006F5110);  // 006F510B call 0x0011D640
    Push(c, c.esi);  // 006F5110 push esi
    CallAt(c, R32(0x9228D4u), 0x006F5117);  // 006F5111 call [0x009228D4]
    c.edx = c.esp + 0x198u;  // 006F5117 lea edx, [esp+0x198]
    Push(c, c.ebp);  // 006F511E push ebp
    Push(c, c.edx);  // 006F511F push edx
    CallAt(c, R32(0x922BA0u), 0x006F5126);  // 006F5120 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006F5126 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F5128 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F512B mov eax, [eax+0x08]
    Push(c, 0x0u);  // 006F512E push 0x00
    W32(c.esp + 0x168u, c.ecx);  // 006F5130 mov [esp+0x168], ecx
    W32(c.esp + 0x16Cu, c.edx);  // 006F5137 mov [esp+0x16C], edx
    W32(c.esp + 0x170u, c.eax);  // 006F513E mov [esp+0x170], eax
    Push(c, 0x0u);  // 006F5145 push 0x00
    c.ecx = c.esp + 0x16Cu;  // 006F5147 lea ecx, [esp+0x16C]
    Push(c, c.ecx);  // 006F514E push ecx
    c.edx = c.esp + 0xACu;  // 006F514F lea edx, [esp+0xAC]
    Push(c, c.edx);  // 006F5156 push edx
    Push(c, c.ebp);  // 006F5157 push ebp
    CallAt(c, R32(0x9221E0u), 0x006F515E);  // 006F5158 call [0x009221E0]
    Push(c, 0x3DCCCCCDu);  // 006F515E push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F5168);  // 006F5163 call 0x0011E4F0
    c.eax = R32(c.esp + 0x48u);  // 006F5168 mov eax, [esp+0x48]
    c.esp = c.esp + 0x24u;  // 006F516C add esp, 0x24
    if (c.edi >= c.eax) {  // 006F5171 jb 0x006F518B
        c.eax = c.edi + 0x4u;  // 006F5173 lea eax, [edi+0x04]
        Push(c, c.eax);  // 006F5176 push eax
        c.ecx = c.edi + 0x1u;  // 006F5177 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 006F517A push ecx
        c.ecx = c.esp + 0x24u;  // 006F517B lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006F5184);  // 006F517F call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 006F5184 mov edx, [esp+0x1C]
        c.ebx = c.edx + c.edi * 4;  // 006F5188 lea ebx, [edx+edi*4]
    }
    c.eax = c.ebx;  // 006F518B mov eax, ebx
    c.eax = R32(c.eax);  // 006F518D mov eax, [eax]
    Push(c, c.eax);  // 006F518F push eax
    c.ecx = c.esp + 0x180u;  // 006F5190 lea ecx, [esp+0x180]
    Push(c, c.ecx);  // 006F5197 push ecx
    CallAt(c, R32(0x922B20u), 0x006F519E);  // 006F5198 call [0x00922B20]
    c.edx = R32(c.eax);  // 006F519E mov edx, [eax]
    W32(c.esp + 0x178u, c.edx);  // 006F51A0 mov [esp+0x178], edx
    c.ecx = R32(c.eax + 0x4u);  // 006F51A7 mov ecx, [eax+0x04]
    W32(c.esp + 0x17Cu, c.ecx);  // 006F51AA mov [esp+0x17C], ecx
    c.edx = R32(c.eax + 0x8u);  // 006F51B1 mov edx, [eax+0x08]
    Push(c, 0x44834000u);  // 006F51B4 push 0x44834000
    c.eax = c.esp + 0x17Cu;  // 006F51B9 lea eax, [esp+0x17C]
    Push(c, c.eax);  // 006F51C0 push eax
    Push(c, 0x40400000u);  // 006F51C1 push 0x40400000
    Push(c, 0x3F19999Au);  // 006F51C6 push 0x3F19999A
    W32(c.esp + 0x190u, c.edx);  // 006F51CB mov [esp+0x190], edx
    CallAt(c, R32(0x922444u), 0x006F51D8);  // 006F51D2 call [0x00922444]
    c.edx = R32(c.esp + 0x48u);  // 006F51D8 mov edx, [esp+0x48]
    c.eax = 0u;  // 006F51DC xor eax, eax
    c.esp = c.esp + 0x18u;  // 006F51DE add esp, 0x18
    c.esi = 0u;  // 006F51E1 xor esi, esi
    SetLow8(c.eax, (int32_t(c.edx) > 0) ? 1u : 0u);  // 006F51E5 setnle al
    if (c.eax == 0) goto loc_006F550E;  // 006F51EA jz 0x006F550E
loc_006F51F0:
    if (c.esi == 0) goto loc_006F5555;  // 006F51F2 jz 0x006F5555
    Push(c, 0x3DCCCCCDu);  // 006F51F8 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x006F5202);  // 006F51FD call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 006F5202 mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006F5206 add esp, 0x04
    if (c.esi >= c.eax) {  // 006F520B jb 0x006F521E
        c.edx = c.esi + 0x4u;  // 006F520D lea edx, [esi+0x04]
        Push(c, c.edx);  // 006F5210 push edx
        c.eax = c.esi + 0x1u;  // 006F5211 lea eax, [esi+0x01]
        Push(c, c.eax);  // 006F5214 push eax
        c.ecx = c.esp + 0x30u;  // 006F5215 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006F521E);  // 006F5219 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x28u);  // 006F521E mov ecx, [esp+0x28]
    c.ebp = c.ecx + c.esi * 4;  // 006F5222 lea ebp, [ecx+esi*4]
    c.eax = c.ebp;  // 006F5225 mov eax, ebp
    c.edx = R32(c.eax);  // 006F5227 mov edx, [eax]
    Push(c, c.edx);  // 006F5229 push edx
    c.eax = c.esp + 0x1C8u;  // 006F522A lea eax, [esp+0x1C8]
    Push(c, c.eax);  // 006F5231 push eax
    CallAt(c, R32(0x922B20u), 0x006F5238);  // 006F5232 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F5238 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F523A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F523D mov eax, [eax+0x08]
    W32(c.esp + 0x100u, c.ecx);  // 006F5240 mov [esp+0x100], ecx
    c.ecx = R32(c.esp + 0x20u);  // 006F5247 mov ecx, [esp+0x20]
    W32(c.esp + 0x104u, c.edx);  // 006F524B mov [esp+0x104], edx
    Push(c, c.ecx);  // 006F5252 push ecx
    c.edx = c.esp + 0x1B8u;  // 006F5253 lea edx, [esp+0x1B8]
    Push(c, c.edx);  // 006F525A push edx
    W32(c.esp + 0x110u, c.eax);  // 006F525B mov [esp+0x110], eax
    CallAt(c, R32(0x922B20u), 0x006F5268);  // 006F5262 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F5268 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F526A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F526D mov eax, [eax+0x08]
    W32(c.esp + 0xDCu, c.ecx);  // 006F5270 mov [esp+0xDC], ecx
    LoadSS(c, 2, R32(c.esp + 0xDCu));  // 006F5277 movss xmm2, dword ptr [esp+0xDC]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x108u);  // 006F5280 subss xmm2, [esp+0x108]
    W32(c.esp + 0xE0u, c.edx);  // 006F5289 mov [esp+0xE0], edx
    LoadSS(c, 1, R32(c.esp + 0xE0u));  // 006F5290 movss xmm1, dword ptr [esp+0xE0]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x10Cu);  // 006F5299 subss xmm1, [esp+0x10C]
    W32(c.esp + 0xE8u, c.xmm[2].u[0]);  // 006F52A2 movss [esp+0xE8], xmm2
    c.ecx = R32(c.esp + 0xE8u);  // 006F52AB mov ecx, [esp+0xE8]
    W32(c.esp + 0xE4u, c.eax);  // 006F52B2 mov [esp+0xE4], eax
    LoadSS(c, 0, R32(c.esp + 0xE4u));  // 006F52B9 movss xmm0, dword ptr [esp+0xE4]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0x110u);  // 006F52C2 subss xmm0, [esp+0x110]
    W32(c.esp + 0xECu, c.xmm[1].u[0]);  // 006F52CB movss [esp+0xEC], xmm1
    c.edx = R32(c.esp + 0xECu);  // 006F52D4 mov edx, [esp+0xEC]
    W32(c.esp + 0x8Cu, c.ecx);  // 006F52DB mov [esp+0x8C], ecx
    c.ecx = c.esp + 0x8Cu;  // 006F52E2 lea ecx, [esp+0x8C]
    W32(c.esp + 0xF0u, c.xmm[0].u[0]);  // 006F52E9 movss [esp+0xF0], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006F52F2 movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0xF0u);  // 006F52FA mov eax, [esp+0xF0]
    W32(c.esp + 0x90u, c.edx);  // 006F5301 mov [esp+0x90], edx
    Push(c, c.ecx);  // 006F5308 push ecx
    c.edx = c.esp + 0xB0u;  // 006F5309 lea edx, [esp+0xB0]
    Push(c, c.edx);  // 006F5310 push edx
    W32(c.esp + 0x9Cu, c.eax);  // 006F5311 mov [esp+0x9C], eax
    W32(c.esp + 0xB4u, c.xmm[0].u[0]);  // 006F5318 movss [esp+0xB4], xmm0
    W32(c.esp + 0xB8u, c.xmm[0].u[0]);  // 006F5321 movss [esp+0xB8], xmm0
    W32(c.esp + 0xBCu, c.xmm[0].u[0]);  // 006F532A movss [esp+0xBC], xmm0
    CallAt(c, R32(0x922280u), 0x006F5339);  // 006F5333 call [0x00922280]
    c.eax = R32(c.esp + 0x48u);  // 006F5339 mov eax, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 006F533D add esp, 0x18
    if (c.esi >= c.eax) {  // 006F5342 jb 0x006F535C
        c.eax = c.esi + 0x4u;  // 006F5344 lea eax, [esi+0x04]
        Push(c, c.eax);  // 006F5347 push eax
        c.ecx = c.esi + 0x1u;  // 006F5348 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006F534B push ecx
        c.ecx = c.esp + 0x30u;  // 006F534C lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006F5355);  // 006F5350 call 0x00015A90
        c.edx = R32(c.esp + 0x28u);  // 006F5355 mov edx, [esp+0x28]
        c.ebp = c.edx + c.esi * 4;  // 006F5359 lea ebp, [edx+esi*4]
    }
    c.ecx = R32(c.esp + 0x9Cu);  // 006F535C mov ecx, [esp+0x9C]
    c.edx = R32(c.esp + 0xA0u);  // 006F5363 mov edx, [esp+0xA0]
    Push(c, 0x0u);  // 006F536A push 0x00
    W32(c.esp + 0x12Cu, c.ecx);  // 006F536C mov [esp+0x12C], ecx
    c.ecx = R32(c.esp + 0xA8u);  // 006F5373 mov ecx, [esp+0xA8]
    W32(c.esp + 0x130u, c.edx);  // 006F537A mov [esp+0x130], edx
    Push(c, 0x0u);  // 006F5381 push 0x00
    c.edx = c.esp + 0x130u;  // 006F5383 lea edx, [esp+0x130]
    W32(c.esp + 0x138u, c.ecx);  // 006F538A mov [esp+0x138], ecx
    Push(c, c.edx);  // 006F5391 push edx
    c.ecx = c.esp + 0x78u;  // 006F5392 lea ecx, [esp+0x78]
    c.eax = c.ebp;  // 006F5396 mov eax, ebp
    c.eax = R32(c.eax);  // 006F5398 mov eax, [eax]
    Push(c, c.ecx);  // 006F539A push ecx
    Push(c, c.eax);  // 006F539B push eax
    CallAt(c, R32(0x9221E0u), 0x006F53A2);  // 006F539C call [0x009221E0]
    c.eax = R32(c.esp + 0x44u);  // 006F53A2 mov eax, [esp+0x44]
    c.esp = c.esp + 0x14u;  // 006F53A6 add esp, 0x14
    if (c.esi >= c.eax) {  // 006F53AB jb 0x006F53C5
        c.edx = c.esi + 0x4u;  // 006F53AD lea edx, [esi+0x04]
        Push(c, c.edx);  // 006F53B0 push edx
        c.eax = c.esi + 0x1u;  // 006F53B1 lea eax, [esi+0x01]
        Push(c, c.eax);  // 006F53B4 push eax
        c.ecx = c.esp + 0x30u;  // 006F53B5 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006F53BE);  // 006F53B9 call 0x00015A90
        c.ecx = R32(c.esp + 0x28u);  // 006F53BE mov ecx, [esp+0x28]
        c.ebp = c.ecx + c.esi * 4;  // 006F53C2 lea ebp, [ecx+esi*4]
    }
    c.edx = R32(c.ebp);  // 006F53C5 mov edx, [ebp]
    Push(c, c.edx);  // 006F53C8 push edx
    c.eax = c.esp + 0x1E0u;  // 006F53C9 lea eax, [esp+0x1E0]
    Push(c, c.eax);  // 006F53D0 push eax
    CallAt(c, R32(0x922B20u), 0x006F53D7);  // 006F53D1 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F53D7 mov ecx, [eax]
    W32(c.esp + 0x154u, c.ecx);  // 006F53D9 mov [esp+0x154], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F53E0 mov edx, [eax+0x04]
    c.ecx = R32(0x921FFCu);  // 006F53E3 mov ecx, [0x00921FFC]
    W32(c.esp + 0x158u, c.edx);  // 006F53E9 mov [esp+0x158], edx
    c.eax = R32(c.eax + 0x8u);  // 006F53F0 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006F53F3 push ecx
    c.edx = c.esp + 0x194u;  // 006F53F4 lea edx, [esp+0x194]
    Push(c, c.edx);  // 006F53FB push edx
    W32(c.esp + 0x164u, c.eax);  // 006F53FC mov [esp+0x164], eax
    CallAt(c, R32(0x922B20u), 0x006F5409);  // 006F5403 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F5409 mov ecx, [eax]
    W32(c.esp + 0x144u, c.ecx);  // 006F540B mov [esp+0x144], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F5412 mov edx, [eax+0x04]
    W32(c.esp + 0x148u, c.edx);  // 006F5415 mov [esp+0x148], edx
    c.eax = R32(c.eax + 0x8u);  // 006F541C mov eax, [eax+0x08]
    c.ecx = c.esp + 0x15Cu;  // 006F541F lea ecx, [esp+0x15C]
    Push(c, c.ecx);  // 006F5426 push ecx
    c.edx = c.esp + 0x148u;  // 006F5427 lea edx, [esp+0x148]
    Push(c, c.edx);  // 006F542E push edx
    W32(c.esp + 0x154u, c.eax);  // 006F542F mov [esp+0x154], eax
    CallAt(c, R32(0x92226Cu), 0x006F543C);  // 006F5436 call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 006F543C fld [0x007F51CC]
    c.esp = c.esp + 0x18u;  // 006F5442 add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006F5445 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006F5447 fstp st0
    if (da >= db) {  // 006F5449 jb 0x006F54BD
        Push(c, 0x922E90u);  // 006F544B push 0x922E90
        c.eax = c.esp + 0x78u;  // 006F5450 lea eax, [esp+0x78]
        Push(c, c.eax);  // 006F5454 push eax
        c.edx = c.esp + 0x70u;  // 006F5455 lea edx, [esp+0x70]
        Push(c, c.edx);  // 006F5459 push edx
        c.ecx = 0u;  // 006F545A xor ecx, ecx
        c.eax = c.esp + 0x7Cu;  // 006F545C lea eax, [esp+0x7C]
        Push(c, c.eax);  // 006F5460 push eax
        c.edx = c.esp + 0x88u;  // 006F5461 lea edx, [esp+0x88]
        Push(c, c.edx);  // 006F5468 push edx
        c.edx = R32(0x921FFCu);  // 006F5469 mov edx, [0x00921FFC]
        c.eax = c.esp + 0x48u;  // 006F546F lea eax, [esp+0x48]
        Push(c, c.eax);  // 006F5473 push eax
        Push(c, c.ecx);  // 006F5474 push ecx
        c.eax = c.esp;  // 006F5475 mov eax, esp
        W32(c.esp + 0x10Cu, c.esp);  // 006F5477 mov [esp+0x10C], esp
        Push(c, 0x145000u);  // 006F547E push 0x145000
        Push(c, c.ecx);  // 006F5483 push ecx
        Push(c, c.ecx);  // 006F5484 push ecx
        Push(c, c.ecx);  // 006F5485 push ecx
        Push(c, c.ecx);  // 006F5486 push ecx
        W32(c.esp + 0xA4u, c.ecx);  // 006F5487 mov [esp+0xA4], ecx
        W32(c.esp + 0x98u, c.ecx);  // 006F548E mov [esp+0x98], ecx
        W32(c.esp + 0xA0u, 0x2u);  // 006F5495 mov dword ptr [esp+0xA0], 0x02
        W32(c.esp + 0xA8u, 0xAu);  // 006F54A0 mov dword ptr [esp+0xA8], 0x0A
        W32(c.esp + 0x64u, 0x4u);  // 006F54AB mov dword ptr [esp+0x64], 0x04
        W32(c.eax, c.edx);  // 006F54B3 mov [eax], edx
        CallAt(c, 0x0052CC30, 0x006F54BA);  // 006F54B5 call 0x0052CC30
        c.esp = c.esp + 0x30u;  // 006F54BA add esp, 0x30
    }
    c.ebp = R32(c.esp + 0x18u);  // 006F54BD mov ebp, [esp+0x18]
loc_006F54C1:
    Push(c, 0x3E4CCCCDu);  // 006F54C1 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x006F54CB);  // 006F54C6 call 0x0011E4F0
    c.eax = R32(c.esp + 0x34u);  // 006F54CB mov eax, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006F54CF add esp, 0x04
    if (c.esi >= c.eax) {  // 006F54D4 jb 0x006F54E7
        c.ecx = c.esi + 0x4u;  // 006F54D6 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006F54D9 push ecx
        c.edx = c.esi + 0x1u;  // 006F54DA lea edx, [esi+0x01]
        Push(c, c.edx);  // 006F54DD push edx
        c.ecx = c.esp + 0x30u;  // 006F54DE lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x006F54E7);  // 006F54E2 call 0x00015A90
    }
    c.eax = R32(c.esp + 0x28u);  // 006F54E7 mov eax, [esp+0x28]
    c.eax = c.eax + c.esi * 4;  // 006F54EB lea eax, [eax+esi*4]
    c.eax = R32(c.eax);  // 006F54EE mov eax, [eax]
    Push(c, c.eax);  // 006F54F0 push eax
    CallAt(c, R32(0x922540u), 0x006F54F7);  // 006F54F1 call [0x00922540]
    c.edx = R32(c.esp + 0x34u);  // 006F54F7 mov edx, [esp+0x34]
    c.esp = c.esp + 0x4u;  // 006F54FB add esp, 0x04
    c.esi = c.esi + 1u;  // 006F54FE inc esi
    c.eax = 0u;  // 006F54FF xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.edx)) ? 1u : 0u);  // 006F5503 setl al
    if (c.eax != 0) goto loc_006F51F0;  // 006F5508 jnz 0x006F51F0
loc_006F550E:
    c.ecx = R32(c.esp + 0x24u);  // 006F550E mov ecx, [esp+0x24]
    c.ecx = c.ecx - 1u;  // 006F5512 dec ecx
    if (c.edi == c.ecx) goto loc_006F5524;  // 006F5515 jz 0x006F5524
    Push(c, 0x40A00000u);  // 006F5517 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006F5521);  // 006F551C call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006F5521 add esp, 0x04
loc_006F5524:
    c.edx = R32(c.esp + 0x24u);  // 006F5524 mov edx, [esp+0x24]
    c.edi = c.edi + 1u;  // 006F5528 inc edi
    c.eax = 0u;  // 006F5529 xor eax, eax
    SetLow8(c.eax, (int32_t(c.edi) < int32_t(c.edx)) ? 1u : 0u);  // 006F552D setl al
    if (c.eax != 0) goto loc_006F4CE4;  // 006F5532 jnz 0x006F4CE4
    c.esi = R32(c.esp + 0x40u);  // 006F5538 mov esi, [esp+0x40]
    c.ebx = R32(c.esp + 0x28u);  // 006F553C mov ebx, [esp+0x28]
    c.eax = R32(0x921FDCu);  // 006F5540 mov eax, [0x00921FDC]
    if (c.eax == 0) goto loc_006F5802;  // 006F5547 jz 0x006F5802
    c.eax = c.eax + 0x4u;  // 006F554D add eax, 0x04
    goto loc_006F5804;  // 006F5550 jmp 0x006F5804
loc_006F5555:
    if (c.edi >= R32(c.esp + 0x24u)) {  // 006F5559 jb 0x006F5573
        c.eax = c.edi + 0x4u;  // 006F555B lea eax, [edi+0x04]
        Push(c, c.eax);  // 006F555E push eax
        c.ecx = c.edi + 0x1u;  // 006F555F lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 006F5562 push ecx
        c.ecx = c.esp + 0x24u;  // 006F5563 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006F556C);  // 006F5567 call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 006F556C mov edx, [esp+0x1C]
        c.ebx = c.edx + c.edi * 4;  // 006F5570 lea ebx, [edx+edi*4]
    }
    c.eax = c.ebx;  // 006F5573 mov eax, ebx
    c.eax = R32(c.eax);  // 006F5575 mov eax, [eax]
    Push(c, c.eax);  // 006F5577 push eax
    c.ecx = c.esp + 0x1A4u;  // 006F5578 lea ecx, [esp+0x1A4]
    Push(c, c.ecx);  // 006F557F push ecx
    CallAt(c, R32(0x922B20u), 0x006F5586);  // 006F5580 call [0x00922B20]
    c.edx = R32(c.eax);  // 006F5586 mov edx, [eax]
    c.ecx = R32(c.eax + 0x4u);  // 006F5588 mov ecx, [eax+0x04]
    W32(c.esp + 0x90u, c.edx);  // 006F558B mov [esp+0x90], edx
    c.edx = R32(c.eax + 0x8u);  // 006F5592 mov edx, [eax+0x08]
    c.eax = c.esp + 0x1C0u;  // 006F5595 lea eax, [esp+0x1C0]
    Push(c, c.ebp);  // 006F559C push ebp
    Push(c, c.eax);  // 006F559D push eax
    W32(c.esp + 0x9Cu, c.ecx);  // 006F559E mov [esp+0x9C], ecx
    W32(c.esp + 0xA0u, c.edx);  // 006F55A5 mov [esp+0xA0], edx
    CallAt(c, R32(0x922B20u), 0x006F55B2);  // 006F55AC call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F55B2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006F55B4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006F55B7 mov eax, [eax+0x08]
    W32(c.esp + 0xF4u, c.ecx);  // 006F55BA mov [esp+0xF4], ecx
    LoadSS(c, 2, R32(c.esp + 0xF4u));  // 006F55C1 movss xmm2, dword ptr [esp+0xF4]
    c.xmm[2].f[0] = c.xmm[2].f[0] - F(c.esp + 0x98u);  // 006F55CA subss xmm2, [esp+0x98]
    W32(c.esp + 0xF8u, c.edx);  // 006F55D3 mov [esp+0xF8], edx
    LoadSS(c, 1, R32(c.esp + 0xF8u));  // 006F55DA movss xmm1, dword ptr [esp+0xF8]
    c.xmm[1].f[0] = c.xmm[1].f[0] - F(c.esp + 0x9Cu);  // 006F55E3 subss xmm1, [esp+0x9C]
    W32(c.esp + 0x6Cu, c.xmm[2].u[0]);  // 006F55EC movss [esp+0x6C], xmm2
    c.ecx = R32(c.esp + 0x6Cu);  // 006F55F2 mov ecx, [esp+0x6C]
    W32(c.esp + 0xFCu, c.eax);  // 006F55F6 mov [esp+0xFC], eax
    LoadSS(c, 0, R32(c.esp + 0xFCu));  // 006F55FD movss xmm0, dword ptr [esp+0xFC]
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(c.esp + 0xA0u);  // 006F5606 subss xmm0, [esp+0xA0]
    W32(c.esp + 0x70u, c.xmm[1].u[0]);  // 006F560F movss [esp+0x70], xmm1
    c.edx = R32(c.esp + 0x70u);  // 006F5615 mov edx, [esp+0x70]
    W32(c.esp + 0x8Cu, c.ecx);  // 006F5619 mov [esp+0x8C], ecx
    c.ecx = c.esp + 0x8Cu;  // 006F5620 lea ecx, [esp+0x8C]
    W32(c.esp + 0x74u, c.xmm[0].u[0]);  // 006F5627 movss [esp+0x74], xmm0
    LoadSS(c, 0, R32(0x922EB8u));  // 006F562D movss xmm0, dword ptr [0x00922EB8]
    c.eax = R32(c.esp + 0x74u);  // 006F5635 mov eax, [esp+0x74]
    W32(c.esp + 0x90u, c.edx);  // 006F5639 mov [esp+0x90], edx
    Push(c, c.ecx);  // 006F5640 push ecx
    c.edx = c.esp + 0xC8u;  // 006F5641 lea edx, [esp+0xC8]
    Push(c, c.edx);  // 006F5648 push edx
    W32(c.esp + 0x9Cu, c.eax);  // 006F5649 mov [esp+0x9C], eax
    W32(c.esp + 0xCCu, c.xmm[0].u[0]);  // 006F5650 movss [esp+0xCC], xmm0
    W32(c.esp + 0xD0u, c.xmm[0].u[0]);  // 006F5659 movss [esp+0xD0], xmm0
    W32(c.esp + 0xD4u, c.xmm[0].u[0]);  // 006F5662 movss [esp+0xD4], xmm0
    CallAt(c, R32(0x922280u), 0x006F5671);  // 006F566B call [0x00922280]
    c.eax = R32(c.esp + 0x3Cu);  // 006F5671 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 006F5675 add esp, 0x18
    if (c.edi >= c.eax) {  // 006F567A jb 0x006F5694
        c.eax = c.edi + 0x4u;  // 006F567C lea eax, [edi+0x04]
        Push(c, c.eax);  // 006F567F push eax
        c.ecx = c.edi + 0x1u;  // 006F5680 lea ecx, [edi+0x01]
        Push(c, c.ecx);  // 006F5683 push ecx
        c.ecx = c.esp + 0x24u;  // 006F5684 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006F568D);  // 006F5688 call 0x00015A90
        c.edx = R32(c.esp + 0x1Cu);  // 006F568D mov edx, [esp+0x1C]
        c.ebx = c.edx + c.edi * 4;  // 006F5691 lea ebx, [edx+edi*4]
    }
    c.ecx = R32(c.esp + 0xB4u);  // 006F5694 mov ecx, [esp+0xB4]
    c.edx = R32(c.esp + 0xB8u);  // 006F569B mov edx, [esp+0xB8]
    Push(c, 0x0u);  // 006F56A2 push 0x00
    W32(c.esp + 0x144u, c.ecx);  // 006F56A4 mov [esp+0x144], ecx
    c.ecx = R32(c.esp + 0xC0u);  // 006F56AB mov ecx, [esp+0xC0]
    W32(c.esp + 0x148u, c.edx);  // 006F56B2 mov [esp+0x148], edx
    Push(c, 0x0u);  // 006F56B9 push 0x00
    c.edx = c.esp + 0x148u;  // 006F56BB lea edx, [esp+0x148]
    W32(c.esp + 0x150u, c.ecx);  // 006F56C2 mov [esp+0x150], ecx
    Push(c, c.edx);  // 006F56C9 push edx
    c.ecx = c.esp + 0x78u;  // 006F56CA lea ecx, [esp+0x78]
    c.eax = c.ebx;  // 006F56CE mov eax, ebx
    c.eax = R32(c.eax);  // 006F56D0 mov eax, [eax]
    Push(c, c.ecx);  // 006F56D2 push ecx
    Push(c, c.eax);  // 006F56D3 push eax
    CallAt(c, R32(0x9221E0u), 0x006F56DA);  // 006F56D4 call [0x009221E0]
    c.eax = R32(c.esp + 0x38u);  // 006F56DA mov eax, [esp+0x38]
    c.esp = c.esp + 0x14u;  // 006F56DE add esp, 0x14
    if (c.edi >= c.eax) {  // 006F56E3 jb 0x006F56FD
        c.edx = c.edi + 0x4u;  // 006F56E5 lea edx, [edi+0x04]
        Push(c, c.edx);  // 006F56E8 push edx
        c.eax = c.edi + 0x1u;  // 006F56E9 lea eax, [edi+0x01]
        Push(c, c.eax);  // 006F56EC push eax
        c.ecx = c.esp + 0x24u;  // 006F56ED lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x006F56F6);  // 006F56F1 call 0x00015A90
        c.ecx = R32(c.esp + 0x1Cu);  // 006F56F6 mov ecx, [esp+0x1C]
        c.ebx = c.ecx + c.edi * 4;  // 006F56FA lea ebx, [ecx+edi*4]
    }
    c.eax = c.ebx;  // 006F56FD mov eax, ebx
    c.edx = R32(c.eax);  // 006F56FF mov edx, [eax]
    Push(c, c.edx);  // 006F5701 push edx
    c.eax = c.esp + 0x1D4u;  // 006F5702 lea eax, [esp+0x1D4]
    Push(c, c.eax);  // 006F5709 push eax
    CallAt(c, R32(0x922B20u), 0x006F5710);  // 006F570A call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F5710 mov ecx, [eax]
    W32(c.esp + 0x124u, c.ecx);  // 006F5712 mov [esp+0x124], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F5719 mov edx, [eax+0x04]
    c.ecx = R32(0x921FFCu);  // 006F571C mov ecx, [0x00921FFC]
    W32(c.esp + 0x128u, c.edx);  // 006F5722 mov [esp+0x128], edx
    c.eax = R32(c.eax + 0x8u);  // 006F5729 mov eax, [eax+0x08]
    Push(c, c.ecx);  // 006F572C push ecx
    c.edx = c.esp + 0x1F4u;  // 006F572D lea edx, [esp+0x1F4]
    Push(c, c.edx);  // 006F5734 push edx
    W32(c.esp + 0x134u, c.eax);  // 006F5735 mov [esp+0x134], eax
    CallAt(c, R32(0x922B20u), 0x006F5742);  // 006F573C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006F5742 mov ecx, [eax]
    W32(c.esp + 0x118u, c.ecx);  // 006F5744 mov [esp+0x118], ecx
    c.edx = R32(c.eax + 0x4u);  // 006F574B mov edx, [eax+0x04]
    W32(c.esp + 0x11Cu, c.edx);  // 006F574E mov [esp+0x11C], edx
    c.eax = R32(c.eax + 0x8u);  // 006F5755 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x12Cu;  // 006F5758 lea ecx, [esp+0x12C]
    Push(c, c.ecx);  // 006F575F push ecx
    c.edx = c.esp + 0x11Cu;  // 006F5760 lea edx, [esp+0x11C]
    Push(c, c.edx);  // 006F5767 push edx
    W32(c.esp + 0x128u, c.eax);  // 006F5768 mov [esp+0x128], eax
    CallAt(c, R32(0x92226Cu), 0x006F5775);  // 006F576F call [0x0092226C]
    x87_push(c, double(F(0x7F51CCu)));  // 006F5775 fld [0x007F51CC]
    c.esp = c.esp + 0x18u;  // 006F577B add esp, 0x18
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006F577E fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006F5780 fstp st0
    if (!(da >= db)) goto loc_006F54C1;  // 006F5782 jb 0x006F54C1
    Push(c, 0x922E90u);  // 006F5788 push 0x922E90
    c.eax = c.esp + 0x38u;  // 006F578D lea eax, [esp+0x38]
    Push(c, c.eax);  // 006F5791 push eax
    c.edx = c.esp + 0x80u;  // 006F5792 lea edx, [esp+0x80]
    Push(c, c.edx);  // 006F5799 push edx
    c.ecx = 0u;  // 006F579A xor ecx, ecx
    c.eax = c.esp + 0x7Cu;  // 006F579C lea eax, [esp+0x7C]
    Push(c, c.eax);  // 006F57A0 push eax
    c.edx = c.esp + 0x78u;  // 006F57A1 lea edx, [esp+0x78]
    Push(c, c.edx);  // 006F57A5 push edx
    c.edx = R32(0x921FFCu);  // 006F57A6 mov edx, [0x00921FFC]
    c.eax = c.esp + 0x88u;  // 006F57AC lea eax, [esp+0x88]
    Push(c, c.eax);  // 006F57B3 push eax
    Push(c, c.ecx);  // 006F57B4 push ecx
    c.eax = c.esp;  // 006F57B5 mov eax, esp
    W32(c.esp + 0x10Cu, c.esp);  // 006F57B7 mov [esp+0x10C], esp
    Push(c, 0x145000u);  // 006F57BE push 0x145000
    Push(c, c.ecx);  // 006F57C3 push ecx
    Push(c, c.ecx);  // 006F57C4 push ecx
    Push(c, c.ecx);  // 006F57C5 push ecx
    Push(c, c.ecx);  // 006F57C6 push ecx
    W32(c.esp + 0x64u, c.ecx);  // 006F57C7 mov [esp+0x64], ecx
    W32(c.esp + 0xA8u, c.ecx);  // 006F57CB mov [esp+0xA8], ecx
    W32(c.esp + 0xA0u, 0x2u);  // 006F57D2 mov dword ptr [esp+0xA0], 0x02
    W32(c.esp + 0x98u, 0xAu);  // 006F57DD mov dword ptr [esp+0x98], 0x0A
    W32(c.esp + 0xA4u, 0x4u);  // 006F57E8 mov dword ptr [esp+0xA4], 0x04
    W32(c.eax, c.edx);  // 006F57F3 mov [eax], edx
    CallAt(c, 0x0052CC30, 0x006F57FA);  // 006F57F5 call 0x0052CC30
    c.esp = c.esp + 0x30u;  // 006F57FA add esp, 0x30
    goto loc_006F54C1;  // 006F57FD jmp 0x006F54C1
loc_006F5802:
    c.eax = 0u;  // 006F5802 xor eax, eax
loc_006F5804:
    c.eax = R32(c.eax);  // 006F5804 mov eax, [eax]
    Push(c, 0x68EC6D59u);  // 006F5806 push 0x68EC6D59
    Push(c, c.eax);  // 006F580B push eax
    CallAt(c, R32(0x9221A4u), 0x006F5812);  // 006F580C call [0x009221A4]
    Push(c, 0x40000000u);  // 006F5812 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x006F581C);  // 006F5817 call 0x0011E4F0
    c.edx = R32(c.esp + 0x24u);  // 006F581C mov edx, [esp+0x24]
    Push(c, c.edx);  // 006F5820 push edx
    CallAt(c, R32(0x922540u), 0x006F5827);  // 006F5821 call [0x00922540]
    c.esp = c.esp + 0x10u;  // 006F5827 add esp, 0x10
    c.ecx = c.esp + 0x6Cu;  // 006F582A lea ecx, [esp+0x6C]
    W8(c.esp + 0x1FCu, uint8_t(0xFu));  // 006F582E mov byte ptr [esp+0x1FC], 0x0F
    CallAt(c, 0x0011D640, 0x006F583B);  // 006F5836 call 0x0011D640
    c.ecx = c.esp + 0x94u;  // 006F583B lea ecx, [esp+0x94]
    W8(c.esp + 0x1FCu, uint8_t(0xEu));  // 006F5842 mov byte ptr [esp+0x1FC], 0x0E
    CallAt(c, 0x0011D640, 0x006F584F);  // 006F584A call 0x0011D640
    c.ecx = c.esp + 0x58u;  // 006F584F lea ecx, [esp+0x58]
    W8(c.esp + 0x1FCu, uint8_t(0xDu));  // 006F5853 mov byte ptr [esp+0x1FC], 0x0D
    CallAt(c, 0x0011D640, 0x006F5860);  // 006F585B call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 006F5860 lea ecx, [esp+0x38]
    W8(c.esp + 0x1FCu, uint8_t(0xCu));  // 006F5864 mov byte ptr [esp+0x1FC], 0x0C
    CallAt(c, 0x0011D640, 0x006F5871);  // 006F586C call 0x0011D640
    ua = c.esi;
    W8(c.esp + 0x1FCu, uint8_t(0xBu));  // 006F5873 mov byte ptr [esp+0x1FC], 0x0B
    if (ua != 0) {  // 006F587B jz 0x006F5886
        Push(c, c.esi);  // 006F587D push esi
        CallAt(c, 0x002F5E10, 0x006F5883);  // 006F587E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F5883 add esp, 0x04
    }
    c.ebp = R32(c.esp + 0x4Cu);  // 006F5886 mov ebp, [esp+0x4C]
    ua = c.ebp;
    W8(c.esp + 0x1FCu, uint8_t(0xAu));  // 006F588C mov byte ptr [esp+0x1FC], 0x0A
    if (ua == 0) goto loc_006F58BB;  // 006F5894 jz 0x006F58BB
    c.eax = R32(c.esp + 0x54u);  // 006F5896 mov eax, [esp+0x54]
    c.edi = c.ebp + c.eax * 4;  // 006F589A lea edi, [ebp+eax*4]
    ua = c.ebp; ub = c.edi;
    c.esi = c.ebp;  // 006F58A0 mov esi, ebp
    if (ua == ub) goto loc_006F58B2;  // 006F58A2 jz 0x006F58B2
loc_006F58A4:
    c.ecx = c.esi;  // 006F58A4 mov ecx, esi
    CallAt(c, 0x0011D640, 0x006F58AB);  // 006F58A6 call 0x0011D640
    c.esi = c.esi + 0x4u;  // 006F58AB add esi, 0x04
    if (c.esi != c.edi) goto loc_006F58A4;  // 006F58B0 jnz 0x006F58A4
loc_006F58B2:
    Push(c, c.ebp);  // 006F58B2 push ebp
    CallAt(c, 0x002F5E10, 0x006F58B8);  // 006F58B3 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 006F58B8 add esp, 0x04
loc_006F58BB:
    ua = c.ebx;
    W8(c.esp + 0x1FCu, uint8_t(0x9u));  // 006F58BD mov byte ptr [esp+0x1FC], 0x09
    if (ua != 0) {  // 006F58C5 jz 0x006F58D0
        Push(c, c.ebx);  // 006F58C7 push ebx
        CallAt(c, 0x002F5E10, 0x006F58CD);  // 006F58C8 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F58CD add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 006F58D0 mov eax, [esp+0x1C]
    ua = c.eax;
    W32(c.esp + 0x1FCu, 0xFFFFFFFFu);  // 006F58D6 mov dword ptr [esp+0x1FC], 0xFFFFFFFF
    if (ua != 0) {  // 006F58E1 jz 0x006F58EC
        Push(c, c.eax);  // 006F58E3 push eax
        CallAt(c, 0x002F5E10, 0x006F58E9);  // 006F58E4 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006F58E9 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x1F4u);  // 006F58EC mov ecx, [esp+0x1F4]
    c.edi = Pop(c);  // 006F58F3 pop edi
    c.esi = Pop(c);  // 006F58F4 pop esi
    c.ebp = Pop(c);  // 006F58F5 pop ebp
    W32(c.fs_base, c.ecx);  // 006F58F6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F58FD pop ebx
    c.esp = c.esp + 0x1F0u;  // 006F58FE add esp, 0x1F0
    return Ret(c);  // 006F5904 ret
}

// BroLvl_mons1_KickDoorSetup_WaitNotifyLoop_6FDA80 (006FDA80): the texts goal, setup, targetname, kick_door, right; calls ScrHandle_GetString2B50, ScrWait_NotifyName, ScrObj_GetString_AB0, ScriptString_Equals, ScriptString_Release, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill, ScrHandle_GetString2AA0, ScriptString_FromText, ScrObj_GetString_A98, ScrPathNodeField_script_door, BroScr_PathNodeHasDoor, ScrIface_Jump9E8, ScriptKeyTable_GetString, ScriptString_Copy, Scr_Wait, BroLvl_mons1_KickOpenDoor; the script interface's 0x9221CC, 0x9223A0, 0x9221C4, 0x922238, 0x922928, 0x92216C; a loop; an SEH frame
void BroLvl_mons1_KickDoorSetup_WaitNotifyLoop_6FDA80(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006FDA80 push 0xFFFFFFFF
    Push(c, 0x3621AAu);  // 006FDA82 push 0x3621AA
    c.eax = R32(c.fs_base);  // 006FDA87 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006FDA8D push eax
    W32(c.fs_base, c.esp);  // 006FDA8E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x84u;  // 006FDA95 sub esp, 0x84
    Push(c, c.ebx);  // 006FDA9B push ebx
    Push(c, c.ebp);  // 006FDA9C push ebp
    Push(c, c.esi);  // 006FDA9D push esi
    Push(c, c.edi);  // 006FDA9E push edi
    c.eax = c.esp + 0x60u;  // 006FDA9F lea eax, [esp+0x60]
    c.ebx = 0u;  // 006FDAA3 xor ebx, ebx
    Push(c, c.eax);  // 006FDAA5 push eax
    c.ecx = c.esp + 0xA8u;  // 006FDAA6 lea ecx, [esp+0xA8]
    c.esi = 0u;  // 006FDAAD xor esi, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 006FDAAF mov [esp+0x1C], ebx
    CallAt(c, 0x00119EF0, 0x006FDAB8);  // 006FDAB3 call 0x00119EF0
    W32(c.esp + 0x9Cu, c.esi);  // 006FDAB8 mov [esp+0x9C], esi
loc_006FDAC0:
    c.ebp = R32(c.esp + 0xA4u);  // 006FDAC0 mov ebp, [esp+0xA4]
    Push(c, 0x83AD18u);  // 006FDAC7 push 0x83AD18
    Push(c, c.ecx);  // 006FDACC push ecx
    c.eax = c.esp;  // 006FDACD mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FDACF mov [esp+0x1C], esp
    W32(c.eax, c.ebp);  // 006FDAD3 mov [eax], ebp
    CallAt(c, 0x0011E750, 0x006FDADA);  // 006FDAD5 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006FDADA add esp, 0x08
    c.ecx = c.esp + 0x4Cu;  // 006FDADD lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 006FDAE1 push ecx
    c.ecx = c.esp + 0xACu;  // 006FDAE2 lea ecx, [esp+0xAC]
    CallAt(c, 0x0011B9A0, 0x006FDAEE);  // 006FDAE9 call 0x0011B9A0
    c.ecx = R32(c.eax);  // 006FDAEE mov ecx, [eax]
    c.ebx = c.ebx | 0x1u;  // 006FDAF0 or ebx, 0x01
    ua = c.ecx; ub = c.esi;
    W8(c.esp + 0x9Cu, uint8_t(0x1u));  // 006FDAF5 mov byte ptr [esp+0x9C], 0x01
    W32(c.esp + 0x18u, c.ebx);  // 006FDAFD mov [esp+0x18], ebx
    if (ua != ub) {  // 006FDB01 jz 0x006FDB3D
        c.edx = c.esp + 0x64u;  // 006FDB03 lea edx, [esp+0x64]
        Push(c, c.edx);  // 006FDB07 push edx
        c.ecx = c.esp + 0xACu;  // 006FDB08 lea ecx, [esp+0xAC]
        CallAt(c, 0x0011B9A0, 0x006FDB14);  // 006FDB0F call 0x0011B9A0
        Push(c, 0x81BE30u);  // 006FDB14 push 0x81BE30
        c.ebx = c.ebx | 0x2u;  // 006FDB19 or ebx, 0x02
        Push(c, c.eax);  // 006FDB1C push eax
        W32(c.esp + 0xA4u, 0x2u);  // 006FDB1D mov dword ptr [esp+0xA4], 0x02
        W32(c.esp + 0x20u, c.ebx);  // 006FDB28 mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x006FDB31);  // 006FDB2C call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006FDB31 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 006FDB36 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_006FDB42;  // 006FDB3B jnz 0x006FDB42
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 006FDB3D mov byte ptr [esp+0x13], 0x00
loc_006FDB42:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x9Cu, 0x1u);  // 006FDB45 mov dword ptr [esp+0x9C], 0x01
    if ((ua & ub) != 0) {  // 006FDB50 jz 0x006FDB62
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 006FDB52 and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x64u;  // 006FDB55 lea ecx, [esp+0x64]
        W32(c.esp + 0x18u, c.ebx);  // 006FDB59 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x006FDB62);  // 006FDB5D call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x9Cu, c.esi);  // 006FDB65 mov [esp+0x9C], esi
    if ((ua & ub) != 0) {  // 006FDB6C jz 0x006FDB7E
        c.ebx = c.ebx & 0xFFFFFFFEu;  // 006FDB6E and ebx, 0xFFFFFFFE
        c.ecx = c.esp + 0x4Cu;  // 006FDB71 lea ecx, [esp+0x4C]
        W32(c.esp + 0x18u, c.ebx);  // 006FDB75 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x006FDB7E);  // 006FDB79 call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006FDB7E mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_006FDCC0;  // 006FDB84 jz 0x006FDCC0
    c.edi = R32(0x921FDCu);  // 006FDB8A mov edi, [0x00921FDC]
    if (c.ebp == R32(c.edi + 0x9FCu)) {  // 006FDB96 jnz 0x006FDBAB
        c.eax = R32(c.esp + 0xA8u);  // 006FDB98 mov eax, [esp+0xA8]
        W32(c.edi + 0x928u, c.eax);  // 006FDB9F mov [edi+0x928], eax
        c.edi = R32(0x921FDCu);  // 006FDBA5 mov edi, [0x00921FDC]
    }
    c.ecx = c.esp + 0x14u;  // 006FDBAB lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006FDBAF push ecx
    c.edx = c.esp + 0x2Cu;  // 006FDBB0 lea edx, [esp+0x2C]
    c.esi = c.edi + 0x32Cu;  // 006FDBB4 lea esi, [edi+0x32C]
    c.ebx = 0xD457A20Bu;  // 006FDBBA mov ebx, 0xD457A20B
    Push(c, c.edx);  // 006FDBBF push edx
    c.ecx = c.esi;  // 006FDBC0 mov ecx, esi
    W32(c.esp + 0x1Cu, c.ebx);  // 006FDBC2 mov [esp+0x1C], ebx
    CallAt(c, 0x0045E6D0, 0x006FDBCB);  // 006FDBC6 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FDBCB mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x28u);  // 006FDBCE mov eax, [esp+0x28]
    if (c.eax == c.ecx) {  // 006FDBD4 jnz 0x006FDC06
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006FDBD6 mov al, byte ptr [0x00922ED0]
        c.ecx = c.esp + 0x74u;  // 006FDBDB lea ecx, [esp+0x74]
        Push(c, c.ecx);  // 006FDBDF push ecx
        c.edx = c.esp + 0x88u;  // 006FDBE0 lea edx, [esp+0x88]
        Push(c, c.edx);  // 006FDBE7 push edx
        c.ecx = c.esi;  // 006FDBE8 mov ecx, esi
        W32(c.esp + 0x7Cu, c.ebx);  // 006FDBEA mov [esp+0x7C], ebx
        W8(c.esp + 0x80u, uint8_t((c.eax & 0xFF)));  // 006FDBEE mov byte ptr [esp+0x80], al
        CallAt(c, 0x004608A0, 0x006FDBFA);  // 006FDBF5 call 0x004608A0
        c.eax = R32(c.eax);  // 006FDBFA mov eax, [eax]
        c.edi = R32(0x921FDCu);  // 006FDBFC mov edi, [0x00921FDC]
        W32(c.esp + 0x28u, c.eax);  // 006FDC02 mov [esp+0x28], eax
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xCu)));  // 006FDC06 mov cl, byte ptr [eax+0x0C]
    if ((c.ecx & 0xFF) != 0) goto loc_006FDC2E;  // 006FDC0B jnz 0x006FDC2E
    if (c.edi != 0) {  // 006FDC0F jz 0x006FDC16
        c.ecx = c.edi + 0x4u;  // 006FDC11 lea ecx, [edi+0x04]
        goto loc_006FDC18;  // 006FDC14 jmp 0x006FDC18
    }
    c.ecx = 0u;  // 006FDC16 xor ecx, ecx
loc_006FDC18:
    c.eax = c.ebx;  // 006FDC18 mov eax, ebx
    Push(c, c.eax);  // 006FDC1A push eax
    Push(c, c.ecx);  // 006FDC1B push ecx
    c.ecx = R32(c.ecx);  // 006FDC1C mov ecx, [ecx]
    c.eax = c.esp;  // 006FDC1E mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FDC20 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006FDC24 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006FDC2B);  // 006FDC26 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006FDC2B add esp, 0x08
loc_006FDC2E:
    c.edx = c.esp + 0x40u;  // 006FDC2E lea edx, [esp+0x40]
    Push(c, c.edx);  // 006FDC32 push edx
    c.ecx = c.esp + 0xACu;  // 006FDC33 lea ecx, [esp+0xAC]
    CallAt(c, 0x00119A80, 0x006FDC3F);  // 006FDC3A call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x40u;  // 006FDC42 lea ecx, [esp+0x40]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006FDC46 setnz bl
    CallAt(c, 0x0011D640, 0x006FDC4E);  // 006FDC49 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006FE10D;  // 006FDC50 jz 0x006FE10D
    Push(c, 0x82DDA8u);  // 006FDC56 push 0x82DDA8
    c.ecx = c.esp + 0x40u;  // 006FDC5B lea ecx, [esp+0x40]
    CallAt(c, 0x0011EB50, 0x006FDC64);  // 006FDC5F call 0x0011EB50
    c.eax = c.esp + 0x70u;  // 006FDC64 lea eax, [esp+0x70]
    Push(c, c.eax);  // 006FDC68 push eax
    c.ecx = c.esp + 0xACu;  // 006FDC69 lea ecx, [esp+0xAC]
    W8(c.esp + 0xA0u, uint8_t(0x3u));  // 006FDC70 mov byte ptr [esp+0xA0], 0x03
    CallAt(c, 0x00119A80, 0x006FDC7D);  // 006FDC78 call 0x00119A80
    Push(c, 0x0u);  // 006FDC7D push 0x00
    Push(c, 0x0u);  // 006FDC7F push 0x00
    c.ecx = c.esp + 0x44u;  // 006FDC81 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 006FDC85 push ecx
    Push(c, c.eax);  // 006FDC86 push eax
    W8(c.esp + 0xACu, uint8_t(0x4u));  // 006FDC87 mov byte ptr [esp+0xAC], 0x04
    CallAt(c, R32(0x9221CCu), 0x006FDC95);  // 006FDC8F call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006FDC95 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 006FDC9B jnz 0x006FDC9F
        c.eax = 0u;  // 006FDC9D xor eax, eax
    }
    c.ecx = c.esp + 0x70u;  // 006FDC9F lea ecx, [esp+0x70]
    W32(c.esp + 0xA8u, c.eax);  // 006FDCA3 mov [esp+0xA8], eax
    W8(c.esp + 0x9Cu, uint8_t(0x3u));  // 006FDCAA mov byte ptr [esp+0x9C], 0x03
    CallAt(c, 0x0011D640, 0x006FDCB7);  // 006FDCB2 call 0x0011D640
    c.ecx = c.esp + 0x3Cu;  // 006FDCB7 lea ecx, [esp+0x3C]
    goto loc_006FE100;  // 006FDCBB jmp 0x006FE100
loc_006FDCC0:
    c.edx = c.esp + 0x6Cu;  // 006FDCC0 lea edx, [esp+0x6C]
    Push(c, c.edx);  // 006FDCC4 push edx
    c.ecx = c.esp + 0xACu;  // 006FDCC5 lea ecx, [esp+0xAC]
    CallAt(c, 0x0011B9A0, 0x006FDCD1);  // 006FDCCC call 0x0011B9A0
    c.ecx = R32(c.eax);  // 006FDCD1 mov ecx, [eax]
    c.ebx = c.ebx | 0x4u;  // 006FDCD3 or ebx, 0x04
    ua = c.ecx; ub = c.esi;
    W8(c.esp + 0x9Cu, uint8_t(0x5u));  // 006FDCD8 mov byte ptr [esp+0x9C], 0x05
    W32(c.esp + 0x18u, c.ebx);  // 006FDCE0 mov [esp+0x18], ebx
    if (ua != ub) {  // 006FDCE4 jz 0x006FDD20
        c.eax = c.esp + 0x54u;  // 006FDCE6 lea eax, [esp+0x54]
        Push(c, c.eax);  // 006FDCEA push eax
        c.ecx = c.esp + 0xACu;  // 006FDCEB lea ecx, [esp+0xAC]
        CallAt(c, 0x0011B9A0, 0x006FDCF7);  // 006FDCF2 call 0x0011B9A0
        Push(c, 0x81BE24u);  // 006FDCF7 push 0x81BE24
        c.ebx = c.ebx | 0x8u;  // 006FDCFC or ebx, 0x08
        Push(c, c.eax);  // 006FDCFF push eax
        W32(c.esp + 0xA4u, 0x6u);  // 006FDD00 mov dword ptr [esp+0xA4], 0x06
        W32(c.esp + 0x20u, c.ebx);  // 006FDD0B mov [esp+0x20], ebx
        CallAt(c, 0x0011D7C0, 0x006FDD14);  // 006FDD0F call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 006FDD14 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x13u, uint8_t(0x1u));  // 006FDD19 mov byte ptr [esp+0x13], 0x01
        if (ua != 0) goto loc_006FDD25;  // 006FDD1E jnz 0x006FDD25
    }
    W8(c.esp + 0x13u, uint8_t(0x0u));  // 006FDD20 mov byte ptr [esp+0x13], 0x00
loc_006FDD25:
    ua = (c.ebx & 0xFF); ub = 0x8u;
    W32(c.esp + 0x9Cu, 0x5u);  // 006FDD28 mov dword ptr [esp+0x9C], 0x05
    if ((ua & ub) != 0) {  // 006FDD33 jz 0x006FDD45
        c.ebx = c.ebx & 0xFFFFFFF7u;  // 006FDD35 and ebx, 0xFFFFFFF7
        c.ecx = c.esp + 0x54u;  // 006FDD38 lea ecx, [esp+0x54]
        W32(c.esp + 0x18u, c.ebx);  // 006FDD3C mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x006FDD45);  // 006FDD40 call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x4u;
    W32(c.esp + 0x9Cu, c.esi);  // 006FDD48 mov [esp+0x9C], esi
    if ((ua & ub) != 0) {  // 006FDD4F jz 0x006FDD61
        c.ebx = c.ebx & 0xFFFFFFFBu;  // 006FDD51 and ebx, 0xFFFFFFFB
        c.ecx = c.esp + 0x6Cu;  // 006FDD54 lea ecx, [esp+0x6C]
        W32(c.esp + 0x18u, c.ebx);  // 006FDD58 mov [esp+0x18], ebx
        CallAt(c, 0x0011D640, 0x006FDD61);  // 006FDD5C call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 006FDD61 mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_006FE077;  // 006FDD67 jz 0x006FE077
    Push(c, c.esi);  // 006FDD6D push esi
    Push(c, 0x1u);  // 006FDD6E push 0x01
    Push(c, 0x1u);  // 006FDD70 push 0x01
    Push(c, c.ebp);  // 006FDD72 push ebp
    CallAt(c, R32(0x9223A0u), 0x006FDD79);  // 006FDD73 call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 006FDD79 add esp, 0x10
    c.ecx = c.esp + 0x2Cu;  // 006FDD7C lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 006FDD80 push ecx
    c.ecx = c.esp + 0xACu;  // 006FDD81 lea ecx, [esp+0xAC]
    CallAt(c, 0x0011CD30, 0x006FDD8D);  // 006FDD88 call 0x0011CD30
    c.ebx = R32(c.esp + 0xA8u);  // 006FDD8D mov ebx, [esp+0xA8]
    c.edx = c.esp + 0x24u;  // 006FDD94 lea edx, [esp+0x24]
    Push(c, c.ebx);  // 006FDD98 push ebx
    Push(c, c.edx);  // 006FDD99 push edx
    W8(c.esp + 0xA4u, uint8_t(0x7u));  // 006FDD9A mov byte ptr [esp+0xA4], 0x07
    CallAt(c, 0x0018B130, 0x006FDDA7);  // 006FDDA2 call 0x0018B130
    c.eax = c.esp + 0x27u;  // 006FDDA7 lea eax, [esp+0x27]
    Push(c, c.ebx);  // 006FDDAB push ebx
    Push(c, c.eax);  // 006FDDAC push eax
    W8(c.esp + 0xACu, uint8_t(0x8u));  // 006FDDAD mov byte ptr [esp+0xAC], 0x08
    CallAt(c, 0x00198A40, 0x006FDDBA);  // 006FDDB5 call 0x00198A40
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 006FDDBA mov cl, byte ptr [eax]
    c.esp = c.esp + 0x10u;  // 006FDDBC add esp, 0x10
    if ((c.ecx & 0xFF) == 0) {  // 006FDDC1 jnz 0x006FDDEE
        c.ecx = c.esp + 0x24u;  // 006FDDC3 lea ecx, [esp+0x24]
        W8(c.esp + 0x9Cu, uint8_t(0x7u));  // 006FDDC7 mov byte ptr [esp+0x9C], 0x07
        CallAt(c, 0x0011D640, 0x006FDDD4);  // 006FDDCF call 0x0011D640
        c.ecx = c.esp + 0x2Cu;  // 006FDDD4 lea ecx, [esp+0x2C]
        W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 006FDDD8 mov byte ptr [esp+0x9C], 0x00
        CallAt(c, 0x0011D640, 0x006FDDE5);  // 006FDDE0 call 0x0011D640
        c.ebx = R32(c.esp + 0x18u);  // 006FDDE5 mov ebx, [esp+0x18]
        goto loc_006FDAC0;  // 006FDDE9 jmp 0x006FDAC0
    }
    c.ecx = c.esp + 0x5Cu;  // 006FDDEE lea ecx, [esp+0x5C]
    Push(c, c.ebx);  // 006FDDF2 push ebx
    Push(c, c.ecx);  // 006FDDF3 push ecx
    CallAt(c, 0x0018B130, 0x006FDDF9);  // 006FDDF4 call 0x0018B130
    Push(c, c.esi);  // 006FDDF9 push esi
    Push(c, c.esi);  // 006FDDFA push esi
    Push(c, c.esi);  // 006FDDFB push esi
    Push(c, 0xD786B4Cu);  // 006FDDFC push 0xD786B4C
    Push(c, c.eax);  // 006FDE01 push eax
    W8(c.esp + 0xB8u, uint8_t(0x9u));  // 006FDE02 mov byte ptr [esp+0xB8], 0x09
    CallAt(c, R32(0x9221C4u), 0x006FDE10);  // 006FDE0A call [0x009221C4]
    c.esp = c.esp + 0x1Cu;  // 006FDE10 add esp, 0x1C
    c.ecx = c.esp + 0x5Cu;  // 006FDE13 lea ecx, [esp+0x5C]
    c.ebp = c.eax;  // 006FDE17 mov ebp, eax
    W8(c.esp + 0x9Cu, uint8_t(0x8u));  // 006FDE19 mov byte ptr [esp+0x9C], 0x08
    CallAt(c, 0x0011D640, 0x006FDE26);  // 006FDE21 call 0x0011D640
    Push(c, c.ebp);  // 006FDE26 push ebp
    CallAt(c, 0x0011DB20, 0x006FDE2C);  // 006FDE27 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006FDE2C add esp, 0x04
    if (c.eax == 0) {  // 006FDE31 jnz 0x006FDE38
        c.eax = 0x922E94u;  // 006FDE33 mov eax, 0x922E94
    }
    Push(c, 0x7F382E03u);  // 006FDE38 push 0x7F382E03
    c.ecx = c.eax;  // 006FDE3D mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006FDE44);  // 006FDE3F call 0x00458DA0
    Push(c, c.eax);  // 006FDE44 push eax
    c.ecx = c.esp + 0x34u;  // 006FDE45 lea ecx, [esp+0x34]
    CallAt(c, 0x0011D5E0, 0x006FDE4E);  // 006FDE49 call 0x0011D5E0
    c.edi = R32(0x921FDCu);  // 006FDE4E mov edi, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 006FDE54 lea edx, [esp+0x14]
    Push(c, c.edx);  // 006FDE58 push edx
    c.eax = c.esp + 0x24u;  // 006FDE59 lea eax, [esp+0x24]
    c.esi = c.edi + 0x32Cu;  // 006FDE5D lea esi, [edi+0x32C]
    Push(c, c.eax);  // 006FDE63 push eax
    c.ecx = c.esi;  // 006FDE64 mov ecx, esi
    W8(c.esp + 0xA4u, uint8_t(0xAu));  // 006FDE66 mov byte ptr [esp+0xA4], 0x0A
    W32(c.esp + 0x1Cu, 0xFC8EDA7Au);  // 006FDE6E mov dword ptr [esp+0x1C], 0xFC8EDA7A
    CallAt(c, 0x0045E6D0, 0x006FDE7B);  // 006FDE76 call 0x0045E6D0
    c.ecx = R32(c.esi + 0x8u);  // 006FDE7B mov ecx, [esi+0x08]
    c.eax = R32(c.esp + 0x20u);  // 006FDE7E mov eax, [esp+0x20]
    if (c.eax == c.ecx) {  // 006FDE84 jnz 0x006FDEBE
        SetLow8(c.ecx, uint32_t(R8(0x922ED0u)));  // 006FDE86 mov cl, byte ptr [0x00922ED0]
        c.edx = c.esp + 0x7Cu;  // 006FDE8C lea edx, [esp+0x7C]
        Push(c, c.edx);  // 006FDE90 push edx
        c.eax = c.esp + 0x90u;  // 006FDE91 lea eax, [esp+0x90]
        W8(c.esp + 0x84u, uint8_t((c.ecx & 0xFF)));  // 006FDE98 mov byte ptr [esp+0x84], cl
        Push(c, c.eax);  // 006FDE9F push eax
        c.ecx = c.esi;  // 006FDEA0 mov ecx, esi
        W32(c.esp + 0x84u, 0xFC8EDA7Au);  // 006FDEA2 mov dword ptr [esp+0x84], 0xFC8EDA7A
        CallAt(c, 0x004608A0, 0x006FDEB2);  // 006FDEAD call 0x004608A0
        c.eax = R32(c.eax);  // 006FDEB2 mov eax, [eax]
        c.edi = R32(0x921FDCu);  // 006FDEB4 mov edi, [0x00921FDC]
        W32(c.esp + 0x20u, c.eax);  // 006FDEBA mov [esp+0x20], eax
    }
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xCu)));  // 006FDEBE mov cl, byte ptr [eax+0x0C]
    if ((c.ecx & 0xFF) != 0) goto loc_006FDEE9;  // 006FDEC3 jnz 0x006FDEE9
    if (c.edi != 0) {  // 006FDEC7 jz 0x006FDECE
        c.ecx = c.edi + 0x4u;  // 006FDEC9 lea ecx, [edi+0x04]
        goto loc_006FDED0;  // 006FDECC jmp 0x006FDED0
    }
    c.ecx = 0u;  // 006FDECE xor ecx, ecx
loc_006FDED0:
    c.eax = 0xFC8EDA7Au;  // 006FDED0 mov eax, 0xFC8EDA7A
    Push(c, c.eax);  // 006FDED5 push eax
    Push(c, c.ecx);  // 006FDED6 push ecx
    c.ecx = R32(c.ecx);  // 006FDED7 mov ecx, [ecx]
    c.eax = c.esp;  // 006FDED9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006FDEDB mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006FDEDF mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006FDEE6);  // 006FDEE1 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006FDEE6 add esp, 0x08
loc_006FDEE9:
    Push(c, 0x3F800000u);  // 006FDEE9 push 0x3F800000
    Push(c, 0x3E4CCCCDu);  // 006FDEEE push 0x3E4CCCCD
    CallAt(c, R32(0x922238u), 0x006FDEF9);  // 006FDEF3 call [0x00922238]
    FstpF(c, c.esp + 0x70u);  // 006FDEF9 fstp [esp+0x70]
    c.edx = R32(c.esp + 0x70u);  // 006FDEFD mov edx, [esp+0x70]
    Push(c, c.edx);  // 006FDF01 push edx
    CallAt(c, 0x0011E4F0, 0x006FDF07);  // 006FDF02 call 0x0011E4F0
    c.eax = c.esp + 0x3Cu;  // 006FDF07 lea eax, [esp+0x3C]
    Push(c, 0x83B7B4u);  // 006FDF0B push 0x83B7B4
    Push(c, c.eax);  // 006FDF10 push eax
    CallAt(c, 0x0011D7C0, 0x006FDF16);  // 006FDF11 call 0x0011D7C0
    c.ecx = R32(0x921FDCu);  // 006FDF16 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 006FDF1C add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_006FDF44;  // 006FDF21 jz 0x006FDF44
    if (c.ecx != 0) {  // 006FDF25 jz 0x006FDF2C
        c.ecx = c.ecx + 0x4u;  // 006FDF27 add ecx, 0x04
        goto loc_006FDF2E;  // 006FDF2A jmp 0x006FDF2E
    }
    c.ecx = 0u;  // 006FDF2C xor ecx, ecx
loc_006FDF2E:
    Push(c, c.ecx);  // 006FDF2E push ecx
    c.eax = c.esp;  // 006FDF2F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006FDF31 mov [esp+0x18], esp
    W32(c.eax, c.ebp);  // 006FDF35 mov [eax], ebp
    c.edx = R32(0x922E84u);  // 006FDF37 mov edx, [0x00922E84]
    Push(c, c.ecx);  // 006FDF3D push ecx
    c.eax = c.esp;  // 006FDF3E mov eax, esp
    W32(c.eax, c.edx);  // 006FDF40 mov [eax], edx
    goto loc_006FDF63;  // 006FDF42 jmp 0x006FDF63
loc_006FDF44:
    if (c.ecx != 0) {  // 006FDF46 jz 0x006FDF4D
        c.ecx = c.ecx + 0x4u;  // 006FDF48 add ecx, 0x04
        goto loc_006FDF4F;  // 006FDF4B jmp 0x006FDF4F
    }
    c.ecx = 0u;  // 006FDF4D xor ecx, ecx
loc_006FDF4F:
    c.edx = R32(0x922E84u);  // 006FDF4F mov edx, [0x00922E84]
    Push(c, c.ecx);  // 006FDF55 push ecx
    c.eax = c.esp;  // 006FDF56 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006FDF58 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006FDF5C mov [eax], edx
    Push(c, c.ecx);  // 006FDF5E push ecx
    c.eax = c.esp;  // 006FDF5F mov eax, esp
    W32(c.eax, c.ebp);  // 006FDF61 mov [eax], ebp
loc_006FDF63:
    c.edx = R32(c.esp + 0xACu);  // 006FDF63 mov edx, [esp+0xAC]
    W32(c.esp + 0x1Cu, c.esp);  // 006FDF6A mov [esp+0x1C], esp
    Push(c, c.ebx);  // 006FDF6E push ebx
    Push(c, c.ecx);  // 006FDF6F push ecx
    c.eax = c.esp;  // 006FDF70 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006FDF72 mov [esp+0x24], esp
    Push(c, c.ecx);  // 006FDF76 push ecx
    W32(c.eax, c.edx);  // 006FDF77 mov [eax], edx
    c.ecx = R32(c.ecx);  // 006FDF79 mov ecx, [ecx]
    c.eax = c.esp;  // 006FDF7B mov eax, esp
    W32(c.eax, c.ecx);  // 006FDF7D mov [eax], ecx
    W32(c.esp + 0x28u, c.esp);  // 006FDF7F mov [esp+0x28], esp
    CallAt(c, 0x006F9B40, 0x006FDF88);  // 006FDF83 call 0x006F9B40
    c.esp = c.esp + 0x14u;  // 006FDF88 add esp, 0x14
    c.edx = c.esp + 0x44u;  // 006FDF8B lea edx, [esp+0x44]
    Push(c, c.edx);  // 006FDF8F push edx
    c.ecx = c.esp + 0xACu;  // 006FDF90 lea ecx, [esp+0xAC]
    CallAt(c, 0x00119A80, 0x006FDF9C);  // 006FDF97 call 0x00119A80
    ua = R32(c.eax); ub = 0x0u;
    c.ecx = c.esp + 0x44u;  // 006FDF9F lea ecx, [esp+0x44]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006FDFA3 setnz bl
    CallAt(c, 0x0011D640, 0x006FDFAB);  // 006FDFA6 call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 006FDFAD jz 0x006FE021
        Push(c, 0x82DDA8u);  // 006FDFAF push 0x82DDA8
        c.ecx = c.esp + 0x3Cu;  // 006FDFB4 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x006FDFBD);  // 006FDFB8 call 0x0011EB50
        c.eax = c.esp + 0x48u;  // 006FDFBD lea eax, [esp+0x48]
        Push(c, c.eax);  // 006FDFC1 push eax
        c.ecx = c.esp + 0xACu;  // 006FDFC2 lea ecx, [esp+0xAC]
        W8(c.esp + 0xA0u, uint8_t(0xBu));  // 006FDFC9 mov byte ptr [esp+0xA0], 0x0B
        CallAt(c, 0x00119A80, 0x006FDFD6);  // 006FDFD1 call 0x00119A80
        Push(c, 0x0u);  // 006FDFD6 push 0x00
        Push(c, 0x0u);  // 006FDFD8 push 0x00
        c.ecx = c.esp + 0x40u;  // 006FDFDA lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 006FDFDE push ecx
        Push(c, c.eax);  // 006FDFDF push eax
        W8(c.esp + 0xACu, uint8_t(0xCu));  // 006FDFE0 mov byte ptr [esp+0xAC], 0x0C
        CallAt(c, R32(0x9221CCu), 0x006FDFEE);  // 006FDFE8 call [0x009221CC]
        c.esp = c.esp + 0x10u;  // 006FDFEE add esp, 0x10
        if (c.eax == 0xFFFFFFFFu) {  // 006FDFF4 jnz 0x006FDFF8
            c.eax = 0u;  // 006FDFF6 xor eax, eax
        }
        c.ecx = c.esp + 0x48u;  // 006FDFF8 lea ecx, [esp+0x48]
        W32(c.esp + 0xA8u, c.eax);  // 006FDFFC mov [esp+0xA8], eax
        W8(c.esp + 0x9Cu, uint8_t(0xBu));  // 006FE003 mov byte ptr [esp+0x9C], 0x0B
        CallAt(c, 0x0011D640, 0x006FE010);  // 006FE00B call 0x0011D640
        c.ecx = c.esp + 0x38u;  // 006FE010 lea ecx, [esp+0x38]
        W8(c.esp + 0x9Cu, uint8_t(0xAu));  // 006FE014 mov byte ptr [esp+0x9C], 0x0A
        CallAt(c, 0x0011D640, 0x006FE021);  // 006FE01C call 0x0011D640
    }
    c.edx = R32(c.esp + 0xA4u);  // 006FE021 mov edx, [esp+0xA4]
    Push(c, 0x0u);  // 006FE028 push 0x00
    Push(c, 0x0u);  // 006FE02A push 0x00
    Push(c, 0x0u);  // 006FE02C push 0x00
    Push(c, c.edx);  // 006FE02E push edx
    CallAt(c, R32(0x9223A0u), 0x006FE035);  // 006FE02F call [0x009223A0]
    c.esp = c.esp + 0x10u;  // 006FE035 add esp, 0x10
    c.ecx = c.esp + 0x30u;  // 006FE038 lea ecx, [esp+0x30]
    W8(c.esp + 0x9Cu, uint8_t(0x8u));  // 006FE03C mov byte ptr [esp+0x9C], 0x08
    CallAt(c, 0x0011D640, 0x006FE049);  // 006FE044 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 006FE049 lea ecx, [esp+0x24]
    W8(c.esp + 0x9Cu, uint8_t(0x7u));  // 006FE04D mov byte ptr [esp+0x9C], 0x07
    CallAt(c, 0x0011D640, 0x006FE05A);  // 006FE055 call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 006FE05A lea ecx, [esp+0x2C]
    W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 006FE05E mov byte ptr [esp+0x9C], 0x00
    CallAt(c, 0x0011D640, 0x006FE06B);  // 006FE066 call 0x0011D640
    c.ebp = R32(c.esp + 0xA4u);  // 006FE06B mov ebp, [esp+0xA4]
    goto loc_006FE10D;  // 006FE072 jmp 0x006FE10D
loc_006FE077:
    c.eax = c.esp + 0x50u;  // 006FE077 lea eax, [esp+0x50]
    Push(c, c.eax);  // 006FE07B push eax
    c.ecx = c.esp + 0xACu;  // 006FE07C lea ecx, [esp+0xAC]
    CallAt(c, 0x00119A80, 0x006FE088);  // 006FE083 call 0x00119A80
    ua = R32(c.eax); ub = c.esi;
    c.ecx = c.esp + 0x50u;  // 006FE08A lea ecx, [esp+0x50]
    SetLow8(c.ebx, (ua != ub) ? 1u : 0u);  // 006FE08E setnz bl
    CallAt(c, 0x0011D640, 0x006FE096);  // 006FE091 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006FE154;  // 006FE098 jz 0x006FE154
    Push(c, 0x82DDA8u);  // 006FE09E push 0x82DDA8
    c.ecx = c.esp + 0x38u;  // 006FE0A3 lea ecx, [esp+0x38]
    CallAt(c, 0x0011EB50, 0x006FE0AC);  // 006FE0A7 call 0x0011EB50
    c.ecx = c.esp + 0x58u;  // 006FE0AC lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 006FE0B0 push ecx
    c.ecx = c.esp + 0xACu;  // 006FE0B1 lea ecx, [esp+0xAC]
    W8(c.esp + 0xA0u, uint8_t(0xDu));  // 006FE0B8 mov byte ptr [esp+0xA0], 0x0D
    CallAt(c, 0x00119A80, 0x006FE0C5);  // 006FE0C0 call 0x00119A80
    Push(c, c.esi);  // 006FE0C5 push esi
    Push(c, c.esi);  // 006FE0C6 push esi
    c.edx = c.esp + 0x3Cu;  // 006FE0C7 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006FE0CB push edx
    Push(c, c.eax);  // 006FE0CC push eax
    W8(c.esp + 0xACu, uint8_t(0xEu));  // 006FE0CD mov byte ptr [esp+0xAC], 0x0E
    CallAt(c, R32(0x9221CCu), 0x006FE0DB);  // 006FE0D5 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 006FE0DB add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) c.eax = c.esi;  // 006FE0E1 cmovz eax, esi (flags of 006FE0DE cmp eax, 0xFFFFFFFF)
    c.ecx = c.esp + 0x58u;  // 006FE0E4 lea ecx, [esp+0x58]
    W32(c.esp + 0xA8u, c.eax);  // 006FE0E8 mov [esp+0xA8], eax
    W8(c.esp + 0x9Cu, uint8_t(0xDu));  // 006FE0EF mov byte ptr [esp+0x9C], 0x0D
    CallAt(c, 0x0011D640, 0x006FE0FC);  // 006FE0F7 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 006FE0FC lea ecx, [esp+0x34]
loc_006FE100:
    W8(c.esp + 0x9Cu, uint8_t(0x0u));  // 006FE100 mov byte ptr [esp+0x9C], 0x00
    CallAt(c, 0x0011D640, 0x006FE10D);  // 006FE108 call 0x0011D640
loc_006FE10D:
    Push(c, 0x10u);  // 006FE10D push 0x10
    CallAt(c, R32(0x922928u), 0x006FE115);  // 006FE10F call [0x00922928]
    c.esi = 0u;  // 006FE115 xor esi, esi
    c.esp = c.esp + 0x4u;  // 006FE117 add esp, 0x04
    if (c.eax != c.esi) {  // 006FE11C jz 0x006FE13A
        c.ecx = R32(c.esp + 0xA8u);  // 006FE11E mov ecx, [esp+0xA8]
        W32(c.eax, 0x7F4AACu);  // 006FE125 mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6DF3E0u);  // 006FE12B mov dword ptr [eax+0x04], 0x6DF3E0
        W32(c.eax + 0x8u, c.ebp);  // 006FE132 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ecx);  // 006FE135 mov [eax+0x0C], ecx
        goto loc_006FE13C;  // 006FE138 jmp 0x006FE13C
    }
    c.eax = 0u;  // 006FE13A xor eax, eax
loc_006FE13C:
    Push(c, c.esi);  // 006FE13C push esi
    Push(c, c.eax);  // 006FE13D push eax
    Push(c, c.ebp);  // 006FE13E push ebp
    Push(c, c.esi);  // 006FE13F push esi
    Push(c, c.esi);  // 006FE140 push esi
    Push(c, c.esi);  // 006FE141 push esi
    CallAt(c, R32(0x92216Cu), 0x006FE148);  // 006FE142 call [0x0092216C]
    c.ebx = R32(c.esp + 0x30u);  // 006FE148 mov ebx, [esp+0x30]
    c.esp = c.esp + 0x18u;  // 006FE14C add esp, 0x18
    goto loc_006FDAC0;  // 006FE14F jmp 0x006FDAC0
loc_006FE154:
    c.ecx = c.esp + 0x60u;  // 006FE154 lea ecx, [esp+0x60]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 006FE158 mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006FE168);  // 006FE163 call 0x0011D640
    c.ecx = R32(c.esp + 0x94u);  // 006FE168 mov ecx, [esp+0x94]
    c.edi = Pop(c);  // 006FE16F pop edi
    c.esi = Pop(c);  // 006FE170 pop esi
    c.ebp = Pop(c);  // 006FE171 pop ebp
    W32(c.fs_base, c.ecx);  // 006FE172 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006FE179 pop ebx
    c.esp = c.esp + 0x90u;  // 006FE17A add esp, 0x90
    return Ret(c);  // 006FE180 ret
}

// BroLvl_mons1_Wait_703420 (00703420): the texts event1_battle1_ruinsBrush1, event1_battle1_ruinsBrush2, event1_battle1_ruinsBrush3, event1_battle1_ruinsBrush4, event1_battle1_ruinsBrush5, event1_battle1_ruinsBrush6, event1_battle1_ruinsBrush7, event5_battle1_ruinsExplode1, event5_battle1_ruinsExplode2, event5_battle1_ruinsExplode3, event5_battle1_ruinsExplode4, event5_battle1_ruinsExplode5, event5_battle1_ruinsExplode6, event5_battle1_ruinsExplode7a, event5_battle1_ruinsExplode7b, event5_battle1_ruinsExplode7c, event5_battle1_ruinsExplode, rock_explo; calls ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_f_f_f_f_f_f_hash_PROLOGUE, Scr_Wait; the script interface's 0x9221C4, 0x9221DC, 0x922540, 0x9221A4, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_Wait_703420(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00703420 push 0xFFFFFFFF
    Push(c, 0x36254Eu);  // 00703422 push 0x36254E
    c.eax = R32(c.fs_base);  // 00703427 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0070342D push eax
    W32(c.fs_base, c.esp);  // 0070342E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x48u;  // 00703435 sub esp, 0x48
    Push(c, c.ebx);  // 00703438 push ebx
    Push(c, c.ebp);  // 00703439 push ebp
    Push(c, c.esi);  // 0070343A push esi
    Push(c, c.edi);  // 0070343B push edi
    Push(c, 0x81C0F0u);  // 0070343C push 0x81C0F0
    c.ecx = c.esp + 0x1Cu;  // 00703441 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070344A);  // 00703445 call 0x0011EB50
    Push(c, 0x0u);  // 0070344A push 0x00
    Push(c, 0x0u);  // 0070344C push 0x00
    Push(c, 0x0u);  // 0070344E push 0x00
    c.eax = c.esp + 0x24u;  // 00703450 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703454 push 0xD786B4C
    Push(c, c.eax);  // 00703459 push eax
    W32(c.esp + 0x74u, 0x0u);  // 0070345A mov dword ptr [esp+0x74], 0x00
    CallAt(c, R32(0x9221C4u), 0x00703468);  // 00703462 call [0x009221C4]
    c.esi = c.esi | 0xFFFFFFFFu;  // 00703468 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0070346B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070346E lea ecx, [esp+0x18]
    W32(c.esp + 0x38u, c.eax);  // 00703472 mov [esp+0x38], eax
    W32(c.esp + 0x60u, c.esi);  // 00703476 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070347F);  // 0070347A call 0x0011D640
    Push(c, 0x81C0D4u);  // 0070347F push 0x81C0D4
    c.ecx = c.esp + 0x1Cu;  // 00703484 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070348D);  // 00703488 call 0x0011EB50
    Push(c, 0x0u);  // 0070348D push 0x00
    Push(c, 0x0u);  // 0070348F push 0x00
    Push(c, 0x0u);  // 00703491 push 0x00
    c.ecx = c.esp + 0x24u;  // 00703493 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703497 push 0xD786B4C
    Push(c, c.ecx);  // 0070349C push ecx
    W32(c.esp + 0x74u, 0x1u);  // 0070349D mov dword ptr [esp+0x74], 0x01
    CallAt(c, R32(0x9221C4u), 0x007034AB);  // 007034A5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007034AB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007034AE lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.eax);  // 007034B2 mov [esp+0x3C], eax
    W32(c.esp + 0x60u, c.esi);  // 007034B6 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007034BF);  // 007034BA call 0x0011D640
    Push(c, 0x81C0B8u);  // 007034BF push 0x81C0B8
    c.ecx = c.esp + 0x1Cu;  // 007034C4 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007034CD);  // 007034C8 call 0x0011EB50
    Push(c, 0x0u);  // 007034CD push 0x00
    Push(c, 0x0u);  // 007034CF push 0x00
    Push(c, 0x0u);  // 007034D1 push 0x00
    c.edx = c.esp + 0x24u;  // 007034D3 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007034D7 push 0xD786B4C
    Push(c, c.edx);  // 007034DC push edx
    W32(c.esp + 0x74u, 0x2u);  // 007034DD mov dword ptr [esp+0x74], 0x02
    CallAt(c, R32(0x9221C4u), 0x007034EB);  // 007034E5 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007034EB add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007034EE lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, c.eax);  // 007034F2 mov [esp+0x40], eax
    W32(c.esp + 0x60u, c.esi);  // 007034F6 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007034FF);  // 007034FA call 0x0011D640
    Push(c, 0x81C09Cu);  // 007034FF push 0x81C09C
    c.ecx = c.esp + 0x1Cu;  // 00703504 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070350D);  // 00703508 call 0x0011EB50
    Push(c, 0x0u);  // 0070350D push 0x00
    Push(c, 0x0u);  // 0070350F push 0x00
    Push(c, 0x0u);  // 00703511 push 0x00
    c.eax = c.esp + 0x24u;  // 00703513 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703517 push 0xD786B4C
    Push(c, c.eax);  // 0070351C push eax
    W32(c.esp + 0x74u, 0x3u);  // 0070351D mov dword ptr [esp+0x74], 0x03
    CallAt(c, R32(0x9221C4u), 0x0070352B);  // 00703525 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0070352B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070352E lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 00703532 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070353B);  // 00703536 call 0x0011D640
    Push(c, 0x81C080u);  // 0070353B push 0x81C080
    c.ecx = c.esp + 0x1Cu;  // 00703540 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00703549);  // 00703544 call 0x0011EB50
    Push(c, 0x0u);  // 00703549 push 0x00
    Push(c, 0x0u);  // 0070354B push 0x00
    Push(c, 0x0u);  // 0070354D push 0x00
    W32(c.esp + 0x6Cu, 0x4u);  // 0070354F mov dword ptr [esp+0x6C], 0x04
    Push(c, 0xD786B4Cu);  // 00703557 push 0xD786B4C
    c.ecx = c.esp + 0x28u;  // 0070355C lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00703560 push ecx
    CallAt(c, R32(0x9221C4u), 0x00703567);  // 00703561 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00703567 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070356A lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 0070356E mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703577);  // 00703572 call 0x0011D640
    Push(c, 0x81C064u);  // 00703577 push 0x81C064
    c.ecx = c.esp + 0x1Cu;  // 0070357C lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00703585);  // 00703580 call 0x0011EB50
    Push(c, 0x0u);  // 00703585 push 0x00
    Push(c, 0x0u);  // 00703587 push 0x00
    Push(c, 0x0u);  // 00703589 push 0x00
    c.edx = c.esp + 0x24u;  // 0070358B lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0070358F push 0xD786B4C
    Push(c, c.edx);  // 00703594 push edx
    W32(c.esp + 0x74u, 0x5u);  // 00703595 mov dword ptr [esp+0x74], 0x05
    CallAt(c, R32(0x9221C4u), 0x007035A3);  // 0070359D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007035A3 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007035A6 lea ecx, [esp+0x18]
    W32(c.esp + 0x60u, c.esi);  // 007035AA mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007035B3);  // 007035AE call 0x0011D640
    Push(c, 0x81C048u);  // 007035B3 push 0x81C048
    c.ecx = c.esp + 0x1Cu;  // 007035B8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007035C1);  // 007035BC call 0x0011EB50
    Push(c, 0x0u);  // 007035C1 push 0x00
    Push(c, 0x0u);  // 007035C3 push 0x00
    Push(c, 0x0u);  // 007035C5 push 0x00
    c.eax = c.esp + 0x24u;  // 007035C7 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007035CB push 0xD786B4C
    Push(c, c.eax);  // 007035D0 push eax
    W32(c.esp + 0x74u, 0x6u);  // 007035D1 mov dword ptr [esp+0x74], 0x06
    CallAt(c, R32(0x9221C4u), 0x007035DF);  // 007035D9 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007035DF add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007035E2 lea ecx, [esp+0x18]
    W32(c.esp + 0x44u, c.eax);  // 007035E6 mov [esp+0x44], eax
    W32(c.esp + 0x60u, c.esi);  // 007035EA mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007035F3);  // 007035EE call 0x0011D640
    Push(c, 0x81C028u);  // 007035F3 push 0x81C028
    c.ecx = c.esp + 0x1Cu;  // 007035F8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00703601);  // 007035FC call 0x0011EB50
    Push(c, 0x0u);  // 00703601 push 0x00
    Push(c, 0x0u);  // 00703603 push 0x00
    Push(c, 0x0u);  // 00703605 push 0x00
    c.ecx = c.esp + 0x24u;  // 00703607 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0070360B push 0xD786B4C
    Push(c, c.ecx);  // 00703610 push ecx
    W32(c.esp + 0x74u, 0x7u);  // 00703611 mov dword ptr [esp+0x74], 0x07
    CallAt(c, R32(0x9221C4u), 0x0070361F);  // 00703619 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0070361F add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00703622 lea ecx, [esp+0x18]
    c.edi = c.eax;  // 00703626 mov edi, eax
    W32(c.esp + 0x60u, c.esi);  // 00703628 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703631);  // 0070362C call 0x0011D640
    Push(c, 0x81C008u);  // 00703631 push 0x81C008
    c.ecx = c.esp + 0x1Cu;  // 00703636 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070363F);  // 0070363A call 0x0011EB50
    Push(c, 0x0u);  // 0070363F push 0x00
    Push(c, 0x0u);  // 00703641 push 0x00
    Push(c, 0x0u);  // 00703643 push 0x00
    c.edx = c.esp + 0x24u;  // 00703645 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703649 push 0xD786B4C
    Push(c, c.edx);  // 0070364E push edx
    W32(c.esp + 0x74u, 0x8u);  // 0070364F mov dword ptr [esp+0x74], 0x08
    CallAt(c, R32(0x9221C4u), 0x0070365D);  // 00703657 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0070365D add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 00703660 lea ecx, [esp+0x18]
    c.ebx = c.eax;  // 00703664 mov ebx, eax
    W32(c.esp + 0x60u, c.esi);  // 00703666 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070366F);  // 0070366A call 0x0011D640
    Push(c, 0x81BFE8u);  // 0070366F push 0x81BFE8
    c.ecx = c.esp + 0x1Cu;  // 00703674 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070367D);  // 00703678 call 0x0011EB50
    Push(c, 0x0u);  // 0070367D push 0x00
    W32(c.esp + 0x64u, 0x9u);  // 0070367F mov dword ptr [esp+0x64], 0x09
    Push(c, 0x0u);  // 00703687 push 0x00
    Push(c, 0x0u);  // 00703689 push 0x00
    c.eax = c.esp + 0x24u;  // 0070368B lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0070368F push 0xD786B4C
    Push(c, c.eax);  // 00703694 push eax
    CallAt(c, R32(0x9221C4u), 0x0070369B);  // 00703695 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0070369B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070369E lea ecx, [esp+0x18]
    c.ebp = c.eax;  // 007036A2 mov ebp, eax
    W32(c.esp + 0x60u, c.esi);  // 007036A4 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007036AD);  // 007036A8 call 0x0011D640
    Push(c, 0x81BFC8u);  // 007036AD push 0x81BFC8
    c.ecx = c.esp + 0x1Cu;  // 007036B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007036BB);  // 007036B6 call 0x0011EB50
    Push(c, 0x0u);  // 007036BB push 0x00
    Push(c, 0x0u);  // 007036BD push 0x00
    Push(c, 0x0u);  // 007036BF push 0x00
    c.ecx = c.esp + 0x24u;  // 007036C1 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007036C5 push 0xD786B4C
    Push(c, c.ecx);  // 007036CA push ecx
    W32(c.esp + 0x74u, 0xAu);  // 007036CB mov dword ptr [esp+0x74], 0x0A
    CallAt(c, R32(0x9221C4u), 0x007036D9);  // 007036D3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007036D9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007036DC lea ecx, [esp+0x18]
    W32(c.esp + 0x48u, c.eax);  // 007036E0 mov [esp+0x48], eax
    W32(c.esp + 0x60u, c.esi);  // 007036E4 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007036ED);  // 007036E8 call 0x0011D640
    Push(c, 0x81BFA8u);  // 007036ED push 0x81BFA8
    c.ecx = c.esp + 0x1Cu;  // 007036F2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007036FB);  // 007036F6 call 0x0011EB50
    Push(c, 0x0u);  // 007036FB push 0x00
    Push(c, 0x0u);  // 007036FD push 0x00
    Push(c, 0x0u);  // 007036FF push 0x00
    c.edx = c.esp + 0x24u;  // 00703701 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703705 push 0xD786B4C
    Push(c, c.edx);  // 0070370A push edx
    W32(c.esp + 0x74u, 0xBu);  // 0070370B mov dword ptr [esp+0x74], 0x0B
    CallAt(c, R32(0x9221C4u), 0x00703719);  // 00703713 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00703719 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070371C lea ecx, [esp+0x18]
    W32(c.esp + 0x4Cu, c.eax);  // 00703720 mov [esp+0x4C], eax
    W32(c.esp + 0x60u, c.esi);  // 00703724 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070372D);  // 00703728 call 0x0011D640
    Push(c, 0x81BF88u);  // 0070372D push 0x81BF88
    c.ecx = c.esp + 0x1Cu;  // 00703732 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070373B);  // 00703736 call 0x0011EB50
    Push(c, 0x0u);  // 0070373B push 0x00
    Push(c, 0x0u);  // 0070373D push 0x00
    Push(c, 0x0u);  // 0070373F push 0x00
    c.eax = c.esp + 0x24u;  // 00703741 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703745 push 0xD786B4C
    Push(c, c.eax);  // 0070374A push eax
    W32(c.esp + 0x74u, 0xCu);  // 0070374B mov dword ptr [esp+0x74], 0x0C
    CallAt(c, R32(0x9221C4u), 0x00703759);  // 00703753 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00703759 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070375C lea ecx, [esp+0x18]
    W32(c.esp + 0x50u, c.eax);  // 00703760 mov [esp+0x50], eax
    W32(c.esp + 0x60u, c.esi);  // 00703764 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070376D);  // 00703768 call 0x0011D640
    Push(c, 0x81BF68u);  // 0070376D push 0x81BF68
    c.ecx = c.esp + 0x1Cu;  // 00703772 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0070377B);  // 00703776 call 0x0011EB50
    Push(c, 0x0u);  // 0070377B push 0x00
    Push(c, 0x0u);  // 0070377D push 0x00
    Push(c, 0x0u);  // 0070377F push 0x00
    c.ecx = c.esp + 0x24u;  // 00703781 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00703785 push 0xD786B4C
    Push(c, c.ecx);  // 0070378A push ecx
    W32(c.esp + 0x74u, 0xDu);  // 0070378B mov dword ptr [esp+0x74], 0x0D
    CallAt(c, R32(0x9221C4u), 0x00703799);  // 00703793 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00703799 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0070379C lea ecx, [esp+0x18]
    W32(c.esp + 0x14u, c.eax);  // 007037A0 mov [esp+0x14], eax
    W32(c.esp + 0x60u, c.esi);  // 007037A4 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007037AD);  // 007037A8 call 0x0011D640
    Push(c, 0x81BF48u);  // 007037AD push 0x81BF48
    c.ecx = c.esp + 0x1Cu;  // 007037B2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007037BB);  // 007037B6 call 0x0011EB50
    Push(c, 0x0u);  // 007037BB push 0x00
    Push(c, 0x0u);  // 007037BD push 0x00
    Push(c, 0x0u);  // 007037BF push 0x00
    c.edx = c.esp + 0x24u;  // 007037C1 lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 007037C5 push 0xD786B4C
    Push(c, c.edx);  // 007037CA push edx
    W32(c.esp + 0x74u, 0xEu);  // 007037CB mov dword ptr [esp+0x74], 0x0E
    CallAt(c, R32(0x9221C4u), 0x007037D9);  // 007037D3 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007037D9 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007037DC lea ecx, [esp+0x18]
    W32(c.esp + 0x10u, c.eax);  // 007037E0 mov [esp+0x10], eax
    W32(c.esp + 0x60u, c.esi);  // 007037E4 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007037ED);  // 007037E8 call 0x0011D640
    Push(c, 0x81BF28u);  // 007037ED push 0x81BF28
    c.ecx = c.esp + 0x20u;  // 007037F2 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x007037FB);  // 007037F6 call 0x0011EB50
    Push(c, 0x0u);  // 007037FB push 0x00
    Push(c, 0x0u);  // 007037FD push 0x00
    Push(c, 0x0u);  // 007037FF push 0x00
    c.eax = c.esp + 0x28u;  // 00703801 lea eax, [esp+0x28]
    Push(c, 0xD786B4Cu);  // 00703805 push 0xD786B4C
    Push(c, c.eax);  // 0070380A push eax
    W32(c.esp + 0x74u, 0xFu);  // 0070380B mov dword ptr [esp+0x74], 0x0F
    CallAt(c, R32(0x9221C4u), 0x00703819);  // 00703813 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00703819 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 0070381C lea ecx, [esp+0x1C]
    W32(c.esp + 0x18u, c.eax);  // 00703820 mov [esp+0x18], eax
    W32(c.esp + 0x60u, c.esi);  // 00703824 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070382D);  // 00703828 call 0x0011D640
    LoadSS(c, 0, R32(0x81BE7Cu));  // 0070382D movss xmm0, dword ptr [0x0081BE7C]
    c.ecx = c.esp + 0x1Cu;  // 00703835 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00703839 push ecx
    c.edx = c.esp + 0x24u;  // 0070383A lea edx, [esp+0x24]
    Push(c, c.edx);  // 0070383E push edx
    c.eax = c.esp + 0x2Cu;  // 0070383F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00703843 push eax
    c.ecx = c.esp + 0x34u;  // 00703844 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00703848 push ecx
    c.edx = c.esp + 0x3Cu;  // 00703849 lea edx, [esp+0x3C]
    Push(c, c.edx);  // 0070384D push edx
    c.eax = c.esp + 0x44u;  // 0070384E lea eax, [esp+0x44]
    Push(c, c.eax);  // 00703852 push eax
    c.ecx = c.esp + 0x4Cu;  // 00703853 lea ecx, [esp+0x4C]
    Push(c, c.ecx);  // 00703857 push ecx
    Push(c, c.ecx);  // 00703858 push ecx
    c.eax = c.esp;  // 00703859 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 0070385B mov [esp+0x74], esp
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 0070385F movss [esp+0x40], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00703865 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x1705A0u);  // 0070386D push 0x1705A0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 00703872 movss [esp+0x48], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 00703878 movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x0u);  // 00703880 push 0x00
    W32(c.esp + 0x50u, c.xmm[0].u[0]);  // 00703882 movss [esp+0x50], xmm0
    c.xmm[0] = X86Xmm{};  // 00703888 xorps xmm0, xmm0
    Push(c, 0x0u);  // 0070388B push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 0070388D movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 00703893 movss xmm0, dword ptr [0x0083EBC4]
    Push(c, 0x0u);  // 0070389B push 0x00
    Push(c, 0x0u);  // 0070389D push 0x00
    W32(c.esp + 0x50u, 0xD4F7F8B4u);  // 0070389F mov dword ptr [esp+0x50], 0xD4F7F8B4
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007038A7 movss [esp+0x64], xmm0
    W32(c.esp + 0x68u, c.xmm[0].u[0]);  // 007038AD movss [esp+0x68], xmm0
    W32(c.eax, c.edi);  // 007038B3 mov [eax], edi
    CallAt(c, 0x0045AE40, 0x007038BA);  // 007038B5 call 0x0045AE40
    LoadSS(c, 0, R32(0x81BE7Cu));  // 007038BA movss xmm0, dword ptr [0x0081BE7C]
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 007038C2 movss [esp+0x64], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 007038C8 movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x60u, c.xmm[0].u[0]);  // 007038D0 movss [esp+0x60], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 007038D6 movss xmm0, dword ptr [0x007C6490]
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 007038DE movss [esp+0x5C], xmm0
    c.xmm[0] = X86Xmm{};  // 007038E4 xorps xmm0, xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 007038E7 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 007038ED movss xmm0, dword ptr [0x0083EBC4]
    c.esp = c.esp + 0x34u;  // 007038F5 add esp, 0x34
    W32(c.esp + 0x34u, 0xD4F7F8B4u);  // 007038F8 mov dword ptr [esp+0x34], 0xD4F7F8B4
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00703900 movss [esp+0x20], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00703906 movss [esp+0x1C], xmm0
    c.edx = c.esp + 0x34u;  // 0070390C lea edx, [esp+0x34]
    Push(c, c.edx);  // 00703910 push edx
    c.eax = c.esp + 0x34u;  // 00703911 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00703915 push eax
    c.ecx = c.esp + 0x34u;  // 00703916 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0070391A push ecx
    c.edx = c.esp + 0x34u;  // 0070391B lea edx, [esp+0x34]
    Push(c, c.edx);  // 0070391F push edx
    c.eax = c.esp + 0x34u;  // 00703920 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00703924 push eax
    c.ecx = c.esp + 0x34u;  // 00703925 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 00703929 push ecx
    c.edx = c.esp + 0x34u;  // 0070392A lea edx, [esp+0x34]
    Push(c, c.edx);  // 0070392E push edx
    Push(c, c.ecx);  // 0070392F push ecx
    c.eax = c.esp;  // 00703930 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00703932 mov [esp+0x74], esp
    Push(c, 0x1705A0u);  // 00703936 push 0x1705A0
    Push(c, 0x0u);  // 0070393B push 0x00
    Push(c, 0x0u);  // 0070393D push 0x00
    Push(c, 0x0u);  // 0070393F push 0x00
    Push(c, 0x0u);  // 00703941 push 0x00
    W32(c.eax, c.ebx);  // 00703943 mov [eax], ebx
    CallAt(c, 0x0045AE40, 0x0070394A);  // 00703945 call 0x0045AE40
    Push(c, 0x3FC00000u);  // 0070394A push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00703954);  // 0070394F call 0x0011E4F0
    c.esp = c.esp + 0x38u;  // 00703954 add esp, 0x38
    Push(c, 0x81BF0Cu);  // 00703957 push 0x81BF0C
    c.ecx = c.esp + 0x20u;  // 0070395C lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703965);  // 00703960 call 0x0011EB50
    Push(c, 0x0u);  // 00703965 push 0x00
    Push(c, 0x0u);  // 00703967 push 0x00
    Push(c, 0x0u);  // 00703969 push 0x00
    c.eax = c.esp + 0x28u;  // 0070396B lea eax, [esp+0x28]
    Push(c, c.eax);  // 0070396F push eax
    Push(c, c.edi);  // 00703970 push edi
    W32(c.esp + 0x74u, 0x10u);  // 00703971 mov dword ptr [esp+0x74], 0x10
    CallAt(c, R32(0x9221DCu), 0x0070397F);  // 00703979 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0070397F add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703982 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703986 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x0070398F);  // 0070398A call 0x0011D640
    Push(c, 0x81BF00u);  // 0070398F push 0x81BF00
    c.ecx = c.esp + 0x20u;  // 00703994 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0070399D);  // 00703998 call 0x0011EB50
    Push(c, 0x0u);  // 0070399D push 0x00
    Push(c, 0x0u);  // 0070399F push 0x00
    Push(c, 0x0u);  // 007039A1 push 0x00
    c.ecx = c.esp + 0x28u;  // 007039A3 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 007039A7 push ecx
    Push(c, c.edi);  // 007039A8 push edi
    W32(c.esp + 0x74u, 0x11u);  // 007039A9 mov dword ptr [esp+0x74], 0x11
    CallAt(c, R32(0x9221DCu), 0x007039B7);  // 007039B1 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007039B7 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 007039BA lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 007039BE mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007039C7);  // 007039C2 call 0x0011D640
    Push(c, 0x81BF0Cu);  // 007039C7 push 0x81BF0C
    c.ecx = c.esp + 0x20u;  // 007039CC lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x007039D5);  // 007039D0 call 0x0011EB50
    Push(c, 0x0u);  // 007039D5 push 0x00
    Push(c, 0x0u);  // 007039D7 push 0x00
    Push(c, 0x0u);  // 007039D9 push 0x00
    c.edx = c.esp + 0x28u;  // 007039DB lea edx, [esp+0x28]
    Push(c, c.edx);  // 007039DF push edx
    Push(c, c.ebx);  // 007039E0 push ebx
    W32(c.esp + 0x74u, 0x12u);  // 007039E1 mov dword ptr [esp+0x74], 0x12
    CallAt(c, R32(0x9221DCu), 0x007039EF);  // 007039E9 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007039EF add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 007039F2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 007039F6 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x007039FF);  // 007039FA call 0x0011D640
    Push(c, 0x81BF00u);  // 007039FF push 0x81BF00
    c.ecx = c.esp + 0x20u;  // 00703A04 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703A0D);  // 00703A08 call 0x0011EB50
    Push(c, 0x0u);  // 00703A0D push 0x00
    W32(c.esp + 0x64u, 0x13u);  // 00703A0F mov dword ptr [esp+0x64], 0x13
    Push(c, 0x0u);  // 00703A17 push 0x00
    Push(c, 0x0u);  // 00703A19 push 0x00
    c.eax = c.esp + 0x28u;  // 00703A1B lea eax, [esp+0x28]
    Push(c, c.eax);  // 00703A1F push eax
    Push(c, c.ebx);  // 00703A20 push ebx
    CallAt(c, R32(0x9221DCu), 0x00703A27);  // 00703A21 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703A27 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703A2A lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703A2E mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703A37);  // 00703A32 call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00703A37 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00703A41);  // 00703A3C call 0x0011E4F0
    c.ecx = R32(c.esp + 0x3Cu);  // 00703A41 mov ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00703A45 push ecx
    CallAt(c, R32(0x922540u), 0x00703A4C);  // 00703A46 call [0x00922540]
    c.edx = R32(c.esp + 0x44u);  // 00703A4C mov edx, [esp+0x44]
    Push(c, c.edx);  // 00703A50 push edx
    CallAt(c, R32(0x922540u), 0x00703A57);  // 00703A51 call [0x00922540]
    LoadSS(c, 0, R32(0x81BE7Cu));  // 00703A57 movss xmm0, dword ptr [0x0081BE7C]
    c.esp = c.esp + 0xCu;  // 00703A5F add esp, 0x0C
    c.eax = c.esp + 0x3Cu;  // 00703A62 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00703A66 push eax
    c.ecx = c.esp + 0x3Cu;  // 00703A67 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00703A6B push ecx
    c.edx = c.esp + 0x3Cu;  // 00703A6C lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00703A70 push edx
    c.eax = c.esp + 0x3Cu;  // 00703A71 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00703A75 push eax
    c.ecx = c.esp + 0x3Cu;  // 00703A76 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00703A7A push ecx
    c.edx = c.esp + 0x3Cu;  // 00703A7B lea edx, [esp+0x3C]
    Push(c, c.edx);  // 00703A7F push edx
    c.eax = c.esp + 0x3Cu;  // 00703A80 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 00703A84 push eax
    Push(c, c.ecx);  // 00703A85 push ecx
    c.eax = c.esp;  // 00703A86 mov eax, esp
    W32(c.esp + 0x74u, c.esp);  // 00703A88 mov [esp+0x74], esp
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703A8C movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00703A92 movss xmm0, dword ptr [0x0083EB20]
    Push(c, 0x1705A0u);  // 00703A9A push 0x1705A0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703A9F movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 00703AA5 movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x0u);  // 00703AAD push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703AAF movss [esp+0x58], xmm0
    c.xmm[0] = X86Xmm{};  // 00703AB5 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00703AB8 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703ABA movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EBC4u));  // 00703AC0 movss xmm0, dword ptr [0x0083EBC4]
    Push(c, 0x0u);  // 00703AC8 push 0x00
    Push(c, 0x0u);  // 00703ACA push 0x00
    W32(c.esp + 0x70u, 0xD4F7F8B4u);  // 00703ACC mov dword ptr [esp+0x70], 0xD4F7F8B4
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00703AD4 movss [esp+0x5C], xmm0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703ADA movss [esp+0x58], xmm0
    W32(c.eax, c.ebp);  // 00703AE0 mov [eax], ebp
    CallAt(c, 0x0045AE40, 0x00703AE7);  // 00703AE2 call 0x0045AE40
    Push(c, 0x3FC00000u);  // 00703AE7 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00703AF1);  // 00703AEC call 0x0011E4F0
    c.esp = c.esp + 0x38u;  // 00703AF1 add esp, 0x38
    Push(c, 0x81BF0Cu);  // 00703AF4 push 0x81BF0C
    c.ecx = c.esp + 0x20u;  // 00703AF9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703B02);  // 00703AFD call 0x0011EB50
    Push(c, 0x0u);  // 00703B02 push 0x00
    Push(c, 0x0u);  // 00703B04 push 0x00
    Push(c, 0x0u);  // 00703B06 push 0x00
    c.ecx = c.esp + 0x28u;  // 00703B08 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00703B0C push ecx
    Push(c, c.ebp);  // 00703B0D push ebp
    W32(c.esp + 0x74u, 0x14u);  // 00703B0E mov dword ptr [esp+0x74], 0x14
    CallAt(c, R32(0x9221DCu), 0x00703B1C);  // 00703B16 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703B1C add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703B1F lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703B23 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703B2C);  // 00703B27 call 0x0011D640
    Push(c, 0x81BF00u);  // 00703B2C push 0x81BF00
    c.ecx = c.esp + 0x20u;  // 00703B31 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703B3A);  // 00703B35 call 0x0011EB50
    Push(c, 0x0u);  // 00703B3A push 0x00
    Push(c, 0x0u);  // 00703B3C push 0x00
    W32(c.esp + 0x68u, 0x15u);  // 00703B3E mov dword ptr [esp+0x68], 0x15
    Push(c, 0x0u);  // 00703B46 push 0x00
    c.edx = c.esp + 0x28u;  // 00703B48 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00703B4C push edx
    Push(c, c.ebp);  // 00703B4D push ebp
    CallAt(c, R32(0x9221DCu), 0x00703B54);  // 00703B4E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703B54 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703B57 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703B5B mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703B64);  // 00703B5F call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00703B64 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00703B6E);  // 00703B69 call 0x0011E4F0
    c.eax = R32(c.esp + 0x44u);  // 00703B6E mov eax, [esp+0x44]
    Push(c, c.eax);  // 00703B72 push eax
    CallAt(c, R32(0x922540u), 0x00703B79);  // 00703B73 call [0x00922540]
    Push(c, 0x3FC00000u);  // 00703B79 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00703B83);  // 00703B7E call 0x0011E4F0
    LoadSS(c, 0, R32(0x81BE7Cu));  // 00703B83 movss xmm0, dword ptr [0x0081BE7C]
    c.esp = c.esp + 0xCu;  // 00703B8B add esp, 0x0C
    c.ecx = c.esp + 0x40u;  // 00703B8E lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00703B92 push ecx
    c.edx = c.esp + 0x40u;  // 00703B93 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00703B97 push edx
    c.eax = c.esp + 0x40u;  // 00703B98 lea eax, [esp+0x40]
    Push(c, c.eax);  // 00703B9C push eax
    c.ecx = c.esp + 0x40u;  // 00703B9D lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00703BA1 push ecx
    c.edx = c.esp + 0x40u;  // 00703BA2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 00703BA6 push edx
    c.edx = R32(c.esp + 0x24u);  // 00703BA7 mov edx, [esp+0x24]
    c.eax = c.esp + 0x40u;  // 00703BAB lea eax, [esp+0x40]
    Push(c, c.eax);  // 00703BAF push eax
    c.ecx = c.esp + 0x40u;  // 00703BB0 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 00703BB4 push ecx
    Push(c, c.ecx);  // 00703BB5 push ecx
    c.eax = c.esp;  // 00703BB6 mov eax, esp
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00703BB8 movss [esp+0x5C], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 00703BBE movss xmm0, dword ptr [0x0083EB20]
    W32(c.esp + 0x74u, c.esp);  // 00703BC6 mov [esp+0x74], esp
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703BCA movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x7C6490u));  // 00703BD0 movss xmm0, dword ptr [0x007C6490]
    Push(c, 0x1705A0u);  // 00703BD8 push 0x1705A0
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703BDD movss [esp+0x58], xmm0
    c.xmm[0] = X86Xmm{};  // 00703BE3 xorps xmm0, xmm0
    Push(c, 0x0u);  // 00703BE6 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703BE8 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83ECE8u));  // 00703BEE movss xmm0, dword ptr [0x0083ECE8]
    Push(c, 0x0u);  // 00703BF6 push 0x00
    W32(c.esp + 0x58u, c.xmm[0].u[0]);  // 00703BF8 movss [esp+0x58], xmm0
    LoadSS(c, 0, R32(0x83EB98u));  // 00703BFE movss xmm0, dword ptr [0x0083EB98]
    Push(c, 0x0u);  // 00703C06 push 0x00
    Push(c, 0x0u);  // 00703C08 push 0x00
    W32(c.esp + 0x74u, 0xD4F7F8B4u);  // 00703C0A mov dword ptr [esp+0x74], 0xD4F7F8B4
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 00703C12 movss [esp+0x5C], xmm0
    W32(c.eax, c.edx);  // 00703C18 mov [eax], edx
    CallAt(c, 0x0045AE40, 0x00703C1F);  // 00703C1A call 0x0045AE40
    Push(c, 0x3FC00000u);  // 00703C1F push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x00703C29);  // 00703C24 call 0x0011E4F0
    c.esp = c.esp + 0x38u;  // 00703C29 add esp, 0x38
    Push(c, 0x81BF0Cu);  // 00703C2C push 0x81BF0C
    c.ecx = c.esp + 0x20u;  // 00703C31 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703C3A);  // 00703C35 call 0x0011EB50
    c.ecx = R32(c.esp + 0x14u);  // 00703C3A mov ecx, [esp+0x14]
    Push(c, 0x0u);  // 00703C3E push 0x00
    Push(c, 0x0u);  // 00703C40 push 0x00
    Push(c, 0x0u);  // 00703C42 push 0x00
    c.eax = c.esp + 0x28u;  // 00703C44 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00703C48 push eax
    Push(c, c.ecx);  // 00703C49 push ecx
    W32(c.esp + 0x74u, 0x16u);  // 00703C4A mov dword ptr [esp+0x74], 0x16
    CallAt(c, R32(0x9221DCu), 0x00703C58);  // 00703C52 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703C58 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703C5B lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703C5F mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703C68);  // 00703C63 call 0x0011D640
    Push(c, 0x81BF00u);  // 00703C68 push 0x81BF00
    c.ecx = c.esp + 0x20u;  // 00703C6D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703C76);  // 00703C71 call 0x0011EB50
    Push(c, 0x0u);  // 00703C76 push 0x00
    W32(c.esp + 0x64u, 0x17u);  // 00703C78 mov dword ptr [esp+0x64], 0x17
    Push(c, 0x0u);  // 00703C80 push 0x00
    c.eax = R32(c.esp + 0x1Cu);  // 00703C82 mov eax, [esp+0x1C]
    Push(c, 0x0u);  // 00703C86 push 0x00
    c.edx = c.esp + 0x28u;  // 00703C88 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00703C8C push edx
    Push(c, c.eax);  // 00703C8D push eax
    CallAt(c, R32(0x9221DCu), 0x00703C94);  // 00703C8E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703C94 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703C97 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703C9B mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703CA4);  // 00703C9F call 0x0011D640
    Push(c, 0x81BF0Cu);  // 00703CA4 push 0x81BF0C
    c.ecx = c.esp + 0x20u;  // 00703CA9 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703CB2);  // 00703CAD call 0x0011EB50
    c.edx = R32(c.esp + 0x10u);  // 00703CB2 mov edx, [esp+0x10]
    Push(c, 0x0u);  // 00703CB6 push 0x00
    Push(c, 0x0u);  // 00703CB8 push 0x00
    Push(c, 0x0u);  // 00703CBA push 0x00
    c.ecx = c.esp + 0x28u;  // 00703CBC lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00703CC0 push ecx
    Push(c, c.edx);  // 00703CC1 push edx
    W32(c.esp + 0x74u, 0x18u);  // 00703CC2 mov dword ptr [esp+0x74], 0x18
    CallAt(c, R32(0x9221DCu), 0x00703CD0);  // 00703CCA call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703CD0 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703CD3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703CD7 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703CE0);  // 00703CDB call 0x0011D640
    Push(c, 0x81BF00u);  // 00703CE0 push 0x81BF00
    c.ecx = c.esp + 0x20u;  // 00703CE5 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703CEE);  // 00703CE9 call 0x0011EB50
    c.ecx = R32(c.esp + 0x10u);  // 00703CEE mov ecx, [esp+0x10]
    Push(c, 0x0u);  // 00703CF2 push 0x00
    Push(c, 0x0u);  // 00703CF4 push 0x00
    Push(c, 0x0u);  // 00703CF6 push 0x00
    c.eax = c.esp + 0x28u;  // 00703CF8 lea eax, [esp+0x28]
    Push(c, c.eax);  // 00703CFC push eax
    Push(c, c.ecx);  // 00703CFD push ecx
    W32(c.esp + 0x74u, 0x19u);  // 00703CFE mov dword ptr [esp+0x74], 0x19
    CallAt(c, R32(0x9221DCu), 0x00703D0C);  // 00703D06 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703D0C add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703D0F lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703D13 mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703D1C);  // 00703D17 call 0x0011D640
    Push(c, 0x81BF0Cu);  // 00703D1C push 0x81BF0C
    c.ecx = c.esp + 0x20u;  // 00703D21 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703D2A);  // 00703D25 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 00703D2A mov eax, [esp+0x18]
    Push(c, 0x0u);  // 00703D2E push 0x00
    Push(c, 0x0u);  // 00703D30 push 0x00
    Push(c, 0x0u);  // 00703D32 push 0x00
    c.edx = c.esp + 0x28u;  // 00703D34 lea edx, [esp+0x28]
    Push(c, c.edx);  // 00703D38 push edx
    Push(c, c.eax);  // 00703D39 push eax
    W32(c.esp + 0x74u, 0x1Au);  // 00703D3A mov dword ptr [esp+0x74], 0x1A
    CallAt(c, R32(0x9221DCu), 0x00703D48);  // 00703D42 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703D48 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703D4B lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703D4F mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703D58);  // 00703D53 call 0x0011D640
    Push(c, 0x81BF00u);  // 00703D58 push 0x81BF00
    c.ecx = c.esp + 0x20u;  // 00703D5D lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x00703D66);  // 00703D61 call 0x0011EB50
    c.edx = R32(c.esp + 0x18u);  // 00703D66 mov edx, [esp+0x18]
    Push(c, 0x0u);  // 00703D6A push 0x00
    Push(c, 0x0u);  // 00703D6C push 0x00
    Push(c, 0x0u);  // 00703D6E push 0x00
    c.ecx = c.esp + 0x28u;  // 00703D70 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 00703D74 push ecx
    Push(c, c.edx);  // 00703D75 push edx
    W32(c.esp + 0x74u, 0x1Bu);  // 00703D76 mov dword ptr [esp+0x74], 0x1B
    CallAt(c, R32(0x9221DCu), 0x00703D84);  // 00703D7E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 00703D84 add esp, 0x14
    c.ecx = c.esp + 0x1Cu;  // 00703D87 lea ecx, [esp+0x1C]
    W32(c.esp + 0x60u, c.esi);  // 00703D8B mov [esp+0x60], esi
    CallAt(c, 0x0011D640, 0x00703D94);  // 00703D8F call 0x0011D640
    Push(c, 0x3DCCCCCDu);  // 00703D94 push 0x3DCCCCCD
    CallAt(c, 0x0011E4F0, 0x00703D9E);  // 00703D99 call 0x0011E4F0
    c.eax = R32(c.esp + 0x48u);  // 00703D9E mov eax, [esp+0x48]
    Push(c, c.eax);  // 00703DA2 push eax
    CallAt(c, R32(0x922540u), 0x00703DA9);  // 00703DA3 call [0x00922540]
    Push(c, 0x3F800000u);  // 00703DA9 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00703DB3);  // 00703DAE call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00703DB3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 00703DB8 add esp, 0x0C
    if (c.eax != 0) {  // 00703DBD jz 0x00703DC4
        c.eax = c.eax + 0x4u;  // 00703DBF add eax, 0x04
        goto loc_00703DC6;  // 00703DC2 jmp 0x00703DC6
    }
    c.eax = 0u;  // 00703DC4 xor eax, eax
loc_00703DC6:
    c.ecx = R32(c.eax);  // 00703DC6 mov ecx, [eax]
    Push(c, 0x5E17785Au);  // 00703DC8 push 0x5E17785A
    Push(c, c.ecx);  // 00703DCD push ecx
    CallAt(c, R32(0x9221A4u), 0x00703DD4);  // 00703DCE call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 00703DD4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00703DD9 add esp, 0x08
    if (c.eax != 0) {  // 00703DDE jz 0x00703DE5
        c.eax = c.eax + 0x4u;  // 00703DE0 add eax, 0x04
        goto loc_00703DE7;  // 00703DE3 jmp 0x00703DE7
    }
    c.eax = 0u;  // 00703DE5 xor eax, eax
loc_00703DE7:
    c.esi = R32(c.eax);  // 00703DE7 mov esi, [eax]
    Push(c, 0xCu);  // 00703DE9 push 0x0C
    CallAt(c, R32(0x922928u), 0x00703DF1);  // 00703DEB call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00703DF1 add esp, 0x04
    if (c.eax != 0) {  // 00703DF6 jz 0x00703E0A
        W32(c.eax, 0x7F5BA0u);  // 00703DF8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FAFE0u);  // 00703DFE mov dword ptr [eax+0x04], 0x6FAFE0
        W32(c.eax + 0x8u, c.esi);  // 00703E05 mov [eax+0x08], esi
        goto loc_00703E0C;  // 00703E08 jmp 0x00703E0C
    }
    c.eax = 0u;  // 00703E0A xor eax, eax
loc_00703E0C:
    Push(c, 0x0u);  // 00703E0C push 0x00
    Push(c, c.eax);  // 00703E0E push eax
    Push(c, c.esi);  // 00703E0F push esi
    Push(c, 0x0u);  // 00703E10 push 0x00
    Push(c, 0x0u);  // 00703E12 push 0x00
    Push(c, 0x0u);  // 00703E14 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00703E1C);  // 00703E16 call [0x0092216C]
    Push(c, 0x40A00000u);  // 00703E1C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00703E26);  // 00703E21 call 0x0011E4F0
    Push(c, c.edi);  // 00703E26 push edi
    CallAt(c, R32(0x922540u), 0x00703E2D);  // 00703E27 call [0x00922540]
    Push(c, c.ebx);  // 00703E2D push ebx
    CallAt(c, R32(0x922540u), 0x00703E34);  // 00703E2E call [0x00922540]
    Push(c, c.ebp);  // 00703E34 push ebp
    CallAt(c, R32(0x922540u), 0x00703E3B);  // 00703E35 call [0x00922540]
    c.edx = R32(c.esp + 0x70u);  // 00703E3B mov edx, [esp+0x70]
    Push(c, c.edx);  // 00703E3F push edx
    CallAt(c, R32(0x922540u), 0x00703E46);  // 00703E40 call [0x00922540]
    c.eax = R32(c.esp + 0x78u);  // 00703E46 mov eax, [esp+0x78]
    Push(c, c.eax);  // 00703E4A push eax
    CallAt(c, R32(0x922540u), 0x00703E51);  // 00703E4B call [0x00922540]
    c.ecx = R32(c.esp + 0x80u);  // 00703E51 mov ecx, [esp+0x80]
    Push(c, c.ecx);  // 00703E58 push ecx
    CallAt(c, R32(0x922540u), 0x00703E5F);  // 00703E59 call [0x00922540]
    c.edx = R32(c.esp + 0x48u);  // 00703E5F mov edx, [esp+0x48]
    Push(c, c.edx);  // 00703E63 push edx
    CallAt(c, R32(0x922540u), 0x00703E6A);  // 00703E64 call [0x00922540]
    c.eax = R32(c.esp + 0x48u);  // 00703E6A mov eax, [esp+0x48]
    Push(c, c.eax);  // 00703E6E push eax
    CallAt(c, R32(0x922540u), 0x00703E75);  // 00703E6F call [0x00922540]
    c.ecx = R32(c.esp + 0x54u);  // 00703E75 mov ecx, [esp+0x54]
    Push(c, c.ecx);  // 00703E79 push ecx
    CallAt(c, R32(0x922540u), 0x00703E80);  // 00703E7A call [0x00922540]
    c.ecx = R32(c.esp + 0x98u);  // 00703E80 mov ecx, [esp+0x98]
    c.esp = c.esp + 0x40u;  // 00703E87 add esp, 0x40
    c.edi = Pop(c);  // 00703E8A pop edi
    c.esi = Pop(c);  // 00703E8B pop esi
    c.ebp = Pop(c);  // 00703E8C pop ebp
    W32(c.fs_base, c.ecx);  // 00703E8D mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00703E94 pop ebx
    c.esp = c.esp + 0x54u;  // 00703E95 add esp, 0x54
    return Ret(c);  // 00703E98 ret
}

// BroLvl_mons1_JeepsCrash_Wait_7182A0 (007182A0): the texts jeep crash, jeep1, jeep2, jeep3, jeep4; calls Scr_EndOnString, Scr_WaitTillOutputEnt_ORAN, ScrHandle_GetString2B50, ScriptString_Equals, ScriptString_Release, ScrHandle_GetString2C28, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, Scr_StartThread_ent_ent_f_f_PIANLUPO, Scr_Wait, ScrString_KeyOf, BroLvl_mons1_GetEntKey2D315AF3, BroLvl_prologue_DynArray_At_Resize, Scr_StartThread_ent_i_PROLOGUE; the script interface's 0x9229E0, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_JeepsCrash_Wait_7182A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 007182A0 push 0xFFFFFFFF
    Push(c, 0x3633D8u);  // 007182A2 push 0x3633D8
    c.eax = R32(c.fs_base);  // 007182A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 007182AD push eax
    W32(c.fs_base, c.esp);  // 007182AE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x18u;  // 007182B5 sub esp, 0x18
    Push(c, c.ebx);  // 007182B8 push ebx
    Push(c, c.ebp);  // 007182B9 push ebp
    Push(c, c.esi);  // 007182BA push esi
    c.esi = 0u;  // 007182BB xor esi, esi
    W32(c.esp + 0x10u, c.esi);  // 007182BD mov [esp+0x10], esi
    c.ecx = R32(0x921FDCu);  // 007182C1 mov ecx, [0x00921FDC]
    ua = c.ecx; ub = c.esi;
    Push(c, c.edi);  // 007182C9 push edi
    if (ua != ub) {  // 007182CA jz 0x007182D1
        c.ecx = c.ecx + 0x4u;  // 007182CC add ecx, 0x04
        goto loc_007182D3;  // 007182CF jmp 0x007182D3
    }
    c.ecx = 0u;  // 007182D1 xor ecx, ecx
loc_007182D3:
    Push(c, 0x812CA0u);  // 007182D3 push 0x812CA0
    Push(c, c.ecx);  // 007182D8 push ecx
    c.ecx = R32(c.ecx);  // 007182D9 mov ecx, [ecx]
    c.eax = c.esp;  // 007182DB mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 007182DD mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 007182E1 mov [eax], ecx
    CallAt(c, 0x0011D930, 0x007182E8);  // 007182E3 call 0x0011D930
    c.esp = c.esp + 0x8u;  // 007182E8 add esp, 0x08
    c.edx = c.esp + 0x10u;  // 007182EB lea edx, [esp+0x10]
    Push(c, c.edx);  // 007182EF push edx
    c.eax = 0xE2A210CFu;  // 007182F0 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 007182F5 push eax
    Push(c, c.ecx);  // 007182F6 push ecx
    c.ecx = R32(c.esp + 0x44u);  // 007182F7 mov ecx, [esp+0x44]
    c.eax = c.esp;  // 007182FB mov eax, esp
    W32(c.esp + 0x1Cu, c.esi);  // 007182FD mov [esp+0x1C], esi
    W32(c.esp + 0x24u, c.esp);  // 00718301 mov [esp+0x24], esp
    W32(c.eax, c.ecx);  // 00718305 mov [eax], ecx
    CallAt(c, 0x004B1590, 0x0071830C);  // 00718307 call 0x004B1590
    c.esp = c.esp + 0xCu;  // 0071830C add esp, 0x0C
    c.edx = c.esp + 0x18u;  // 0071830F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00718313 push edx
    c.ecx = c.esp + 0x14u;  // 00718314 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x0071831D);  // 00718318 call 0x00119EF0
    Push(c, 0x800908u);  // 0071831D push 0x800908
    c.ebp = 0x1u;  // 00718322 mov ebp, 0x01
    Push(c, c.eax);  // 00718327 push eax
    W32(c.esp + 0x38u, c.esi);  // 00718328 mov [esp+0x38], esi
    W32(c.esp + 0x1Cu, c.ebp);  // 0071832C mov [esp+0x1C], ebp
    CallAt(c, 0x0011D7C0, 0x00718335);  // 00718330 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00718335 add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_0071834E;  // 0071833A jz 0x0071834E
    c.eax = R32(0x921FDCu);  // 0071833C mov eax, [0x00921FDC]
    if ((uint32_t(R8(c.eax + 0x83Cu)) & 0x4u) != 0) goto loc_0071834E;  // 00718348 jnz 0x0071834E
    SetLow8(c.ebx, 0x1u);  // 0071834A mov bl, 0x01
    goto loc_00718350;  // 0071834C jmp 0x00718350
loc_0071834E:
    SetLow8(c.ebx, 0u);  // 0071834E xor bl, bl
loc_00718350:
    c.edi = c.edi | 0xFFFFFFFFu;  // 00718350 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x18u;  // 00718353 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00718357 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00718360);  // 0071835B call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00718634;  // 00718362 jz 0x00718634
    c.eax = R32(0x921FDCu);  // 00718368 mov eax, [0x00921FDC]
    c.edi = R32(c.eax + 0x83Cu);  // 0071836D mov edi, [eax+0x83C]
    c.ecx = c.esp + 0x18u;  // 00718373 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00718377 push ecx
    c.edi = c.edi | 0x4u;  // 00718378 or edi, 0x04
    c.ecx = c.esp + 0x3Cu;  // 0071837B lea ecx, [esp+0x3C]
    W32(c.eax + 0x83Cu, c.edi);  // 0071837F mov [eax+0x83C], edi
    CallAt(c, 0x0011A0D0, 0x0071838A);  // 00718385 call 0x0011A0D0
    c.eax = R32(c.eax);  // 0071838A mov eax, [eax]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x30u, c.ebp);  // 0071838E mov [esp+0x30], ebp
    if (ua != ub) {  // 00718392 jz 0x00718399
        c.eax = c.eax + 0x6u;  // 00718394 add eax, 0x06
        goto loc_0071839B;  // 00718397 jmp 0x0071839B
    }
    c.eax = 0u;  // 00718399 xor eax, eax
loc_0071839B:
    Push(c, c.eax);  // 0071839B push eax
    CallAt(c, R32(0x9229E0u), 0x007183A2);  // 0071839C call [0x009229E0]
    c.edx = R32(0x921FDCu);  // 007183A2 mov edx, [0x00921FDC]
    c.edi = c.eax;  // 007183A8 mov edi, eax
    c.eax = R32(c.edx + 0xA3Cu);  // 007183AA mov eax, [edx+0xA3C]
    Push(c, c.eax);  // 007183B0 push eax
    CallAt(c, 0x0011DB20, 0x007183B6);  // 007183B1 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 007183B6 add esp, 0x08
    if (c.eax == c.esi) {  // 007183BB jnz 0x007183C2
        c.eax = 0x922E94u;  // 007183BD mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007183C2 push 0x2D315AF3
    c.ecx = c.eax;  // 007183C7 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x007183CE);  // 007183C9 call 0x0045CD50
    c.esi = c.eax;  // 007183CE mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 007183D0 mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 007183D5 jnbe 0x007183E2
        Push(c, 0x4u);  // 007183D7 push 0x04
        Push(c, 0x1u);  // 007183D9 push 0x01
        c.ecx = c.esi;  // 007183DB mov ecx, esi
        CallAt(c, 0x00015A90, 0x007183E2);  // 007183DD call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007183E2 mov esi, [esi]
    c.esi = R32(c.esi);  // 007183E4 mov esi, [esi]
    Push(c, 0x18u);  // 007183E6 push 0x18
    CallAt(c, R32(0x922928u), 0x007183EE);  // 007183E8 call [0x00922928]
    c.ebp = R32(c.esp + 0x40u);  // 007183EE mov ebp, [esp+0x40]
    c.ebx = R32(c.esp + 0x14u);  // 007183F2 mov ebx, [esp+0x14]
    c.esp = c.esp + 0x4u;  // 007183F6 add esp, 0x04
    if (c.eax != 0) {  // 007183FB jz 0x00718418
        W32(c.eax, 0x7FFBE4u);  // 007183FD mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x713110u);  // 00718403 mov dword ptr [eax+0x04], 0x713110
        W32(c.eax + 0x8u, c.esi);  // 0071840A mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 0071840D mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebp);  // 00718410 mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.edi);  // 00718413 mov [eax+0x14], edi
        goto loc_0071841A;  // 00718416 jmp 0x0071841A
    }
    c.eax = 0u;  // 00718418 xor eax, eax
loc_0071841A:
    Push(c, 0x0u);  // 0071841A push 0x00
    Push(c, c.eax);  // 0071841C push eax
    Push(c, c.esi);  // 0071841D push esi
    Push(c, 0x0u);  // 0071841E push 0x00
    Push(c, 0x0u);  // 00718420 push 0x00
    Push(c, 0x0u);  // 00718422 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0071842A);  // 00718424 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071842A add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 0071842D lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, 0xFFFFFFFFu);  // 00718431 mov dword ptr [esp+0x30], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0071843E);  // 00718439 call 0x0011D640
    c.eax = c.esp + 0x18u;  // 0071843E lea eax, [esp+0x18]
    Push(c, c.eax);  // 00718442 push eax
    c.ecx = c.esp + 0x3Cu;  // 00718443 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x0071844C);  // 00718447 call 0x0011A0D0
    c.eax = R32(c.eax);  // 0071844C mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x30u, 0x2u);  // 00718450 mov dword ptr [esp+0x30], 0x02
    if (ua != 0) {  // 00718458 jz 0x0071845F
        c.eax = c.eax + 0x6u;  // 0071845A add eax, 0x06
        goto loc_00718461;  // 0071845D jmp 0x00718461
    }
    c.eax = 0u;  // 0071845F xor eax, eax
loc_00718461:
    Push(c, c.eax);  // 00718461 push eax
    CallAt(c, R32(0x9229E0u), 0x00718468);  // 00718462 call [0x009229E0]
    c.ecx = R32(0x921FDCu);  // 00718468 mov ecx, [0x00921FDC]
    c.edi = c.eax;  // 0071846E mov edi, eax
    c.eax = R32(c.ecx + 0xA3Cu);  // 00718470 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 00718476 push eax
    CallAt(c, 0x0011DB20, 0x0071847C);  // 00718477 call 0x0011DB20
    c.esp = c.esp + 0x8u;  // 0071847C add esp, 0x08
    if (c.eax == 0) {  // 00718481 jnz 0x00718488
        c.eax = 0x922E94u;  // 00718483 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00718488 push 0x2D315AF3
    c.ecx = c.eax;  // 0071848D mov ecx, eax
    CallAt(c, 0x0045CD50, 0x00718494);  // 0071848F call 0x0045CD50
    c.esi = c.eax;  // 00718494 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x2u) {  // 0071849A jnbe 0x007184A7
        Push(c, 0x6u);  // 0071849C push 0x06
        Push(c, 0x3u);  // 0071849E push 0x03
        c.ecx = c.esi;  // 007184A0 mov ecx, esi
        CallAt(c, 0x00015A90, 0x007184A7);  // 007184A2 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 007184A7 mov eax, [esi]
    c.esi = R32(c.eax + 0x8u);  // 007184A9 mov esi, [eax+0x08]
    c.eax = c.eax + 0x8u;  // 007184AC add eax, 0x08
    Push(c, 0x18u);  // 007184AF push 0x18
    CallAt(c, R32(0x922928u), 0x007184B7);  // 007184B1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007184B7 add esp, 0x04
    if (c.eax != 0) {  // 007184BC jz 0x007184D9
        W32(c.eax, 0x7FFBE4u);  // 007184BE mov dword ptr [eax], 0x7FFBE4
        W32(c.eax + 0x4u, 0x715B00u);  // 007184C4 mov dword ptr [eax+0x04], 0x715B00
        W32(c.eax + 0x8u, c.esi);  // 007184CB mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ebx);  // 007184CE mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.ebp);  // 007184D1 mov [eax+0x10], ebp
        W32(c.eax + 0x14u, c.edi);  // 007184D4 mov [eax+0x14], edi
        goto loc_007184DB;  // 007184D7 jmp 0x007184DB
    }
    c.eax = 0u;  // 007184D9 xor eax, eax
loc_007184DB:
    Push(c, 0x0u);  // 007184DB push 0x00
    Push(c, c.eax);  // 007184DD push eax
    Push(c, c.esi);  // 007184DE push esi
    Push(c, 0x0u);  // 007184DF push 0x00
    Push(c, 0x0u);  // 007184E1 push 0x00
    Push(c, 0x0u);  // 007184E3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007184EB);  // 007184E5 call [0x0092216C]
    c.edi = c.edi | 0xFFFFFFFFu;  // 007184EB or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x18u;  // 007184EE add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 007184F1 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 007184F5 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x007184FE);  // 007184F9 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 007184FE mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x91Du)));  // 00718504 mov al, byte ptr [edx+0x91D]
    if ((c.eax & 0xFF) != 0) goto loc_007185C2;  // 0071850C jnz 0x007185C2
    c.eax = c.esp + 0x14u;  // 00718512 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00718516 push eax
    c.ecx = c.esp + 0x3Cu;  // 00718517 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x00718520);  // 0071851B call 0x0011A0D0
    c.eax = R32(c.eax);  // 00718520 mov eax, [eax]
    ua = c.eax;
    W32(c.esp + 0x30u, 0x3u);  // 00718524 mov dword ptr [esp+0x30], 0x03
    if (ua != 0) {  // 0071852C jz 0x00718533
        c.eax = c.eax + 0x6u;  // 0071852E add eax, 0x06
        goto loc_00718535;  // 00718531 jmp 0x00718535
    }
    c.eax = 0u;  // 00718533 xor eax, eax
loc_00718535:
    Push(c, c.eax);  // 00718535 push eax
    CallAt(c, R32(0x9229E0u), 0x0071853C);  // 00718536 call [0x009229E0]
    c.esp = c.esp + 0x4u;  // 0071853C add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0071853F lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 00718543 push ecx
    c.ecx = R32(0x921FDCu);  // 00718544 mov ecx, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.eax);  // 0071854A mov [esp+0x1C], eax
    c.edx = c.esp + 0x40u;  // 0071854E lea edx, [esp+0x40]
    Push(c, c.edx);  // 00718552 push edx
    c.eax = c.esp + 0x18u;  // 00718553 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00718557 push eax
    c.eax = R32(c.ecx + 0xA3Cu);  // 00718558 mov eax, [ecx+0xA3C]
    Push(c, c.eax);  // 0071855E push eax
    CallAt(c, 0x0011DB20, 0x00718564);  // 0071855F call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 00718564 add esp, 0x04
    if (c.eax == 0) {  // 00718569 jnz 0x00718570
        c.eax = 0x922E94u;  // 0071856B mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00718570 push 0x2D315AF3
    c.ecx = c.eax;  // 00718575 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0071857C);  // 00718577 call 0x0045CD50
    c.esi = c.eax;  // 0071857C mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 00718582 jnbe 0x0071858F
        Push(c, 0x5u);  // 00718584 push 0x05
        Push(c, 0x2u);  // 00718586 push 0x02
        c.ecx = c.esi;  // 00718588 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0071858F);  // 0071858A call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0071858F mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00718591 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 00718594 push ecx
    c.ecx = c.esp;  // 00718595 mov ecx, esp
    W32(c.esp + 0x30u, c.esp);  // 00718597 mov [esp+0x30], esp
    Push(c, 0x70F6C0u);  // 0071859B push 0x70F6C0
    Push(c, 0x0u);  // 007185A0 push 0x00
    Push(c, 0x0u);  // 007185A2 push 0x00
    c.eax = c.eax + 0x4u;  // 007185A4 add eax, 0x04
    Push(c, 0x0u);  // 007185A7 push 0x00
    Push(c, 0x0u);  // 007185A9 push 0x00
    W32(c.ecx, c.edx);  // 007185AB mov [ecx], edx
    CallAt(c, 0x00660240, 0x007185B2);  // 007185AD call 0x00660240
    c.esp = c.esp + 0x24u;  // 007185B2 add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 007185B5 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 007185B9 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x007185C2);  // 007185BD call 0x0011D640
loc_007185C2:
    Push(c, 0x10u);  // 007185C2 push 0x10
    CallAt(c, R32(0x922928u), 0x007185CA);  // 007185C4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007185CA add esp, 0x04
    if (c.eax != 0) {  // 007185CF jz 0x007185EA
        c.ecx = R32(c.esp + 0x38u);  // 007185D1 mov ecx, [esp+0x38]
        W32(c.eax, 0x7F4A1Cu);  // 007185D5 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x7182A0u);  // 007185DB mov dword ptr [eax+0x04], 0x7182A0
        W32(c.eax + 0x8u, c.ecx);  // 007185E2 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.ebp);  // 007185E5 mov [eax+0x0C], ebp
        goto loc_007185EC;  // 007185E8 jmp 0x007185EC
    }
    c.eax = 0u;  // 007185EA xor eax, eax
loc_007185EC:
    c.edx = R32(c.esp + 0x38u);  // 007185EC mov edx, [esp+0x38]
    Push(c, 0x0u);  // 007185F0 push 0x00
    Push(c, c.eax);  // 007185F2 push eax
    Push(c, c.edx);  // 007185F3 push edx
    Push(c, 0x0u);  // 007185F4 push 0x00
    Push(c, 0x0u);  // 007185F6 push 0x00
    Push(c, 0x0u);  // 007185F8 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00718600);  // 007185FA call [0x0092216C]
    Push(c, 0x40000000u);  // 00718600 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0071860A);  // 00718605 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0071860A mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x83Cu);  // 0071860F mov ecx, [eax+0x83C]
    c.esp = c.esp + 0x1Cu;  // 00718615 add esp, 0x1C
    c.ecx = c.ecx & 0xFFFFFFFBu;  // 00718618 and ecx, 0xFFFFFFFB
    W32(c.eax + 0x83Cu, c.ecx);  // 0071861B mov [eax+0x83C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00718621 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00718625 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0071862C pop edi
    c.esi = Pop(c);  // 0071862D pop esi
    c.ebp = Pop(c);  // 0071862E pop ebp
    c.ebx = Pop(c);  // 0071862F pop ebx
    c.esp = c.esp + 0x24u;  // 00718630 add esp, 0x24
    return Ret(c);  // 00718633 ret
loc_00718634:
    c.eax = c.esp + 0x18u;  // 00718634 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00718638 push eax
    c.ecx = c.esp + 0x14u;  // 00718639 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x00718642);  // 0071863D call 0x00119EF0
    Push(c, 0x81A444u);  // 00718642 push 0x81A444
    c.ebp = 0x4u;  // 00718647 mov ebp, 0x04
    Push(c, c.eax);  // 0071864C push eax
    W32(c.esp + 0x38u, c.ebp);  // 0071864D mov [esp+0x38], ebp
    W32(c.esp + 0x1Cu, 0x2u);  // 00718651 mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011D7C0, 0x0071865E);  // 00718659 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0071865E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_00718678;  // 00718663 jz 0x00718678
    c.ecx = R32(0x921FDCu);  // 00718665 mov ecx, [0x00921FDC]
    if ((uint32_t(R8(c.ecx + 0x83Cu)) & 0x10u) != 0) goto loc_00718678;  // 00718672 jnz 0x00718678
    SetLow8(c.ebx, 0x1u);  // 00718674 mov bl, 0x01
    goto loc_0071867A;  // 00718676 jmp 0x0071867A
loc_00718678:
    SetLow8(c.ebx, 0u);  // 00718678 xor bl, bl
loc_0071867A:
    c.ecx = c.esp + 0x18u;  // 0071867A lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 0071867E mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00718687);  // 00718682 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_00718876;  // 00718689 jz 0x00718876
    c.eax = R32(0x921FDCu);  // 0071868F mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x83Cu);  // 00718694 mov ecx, [eax+0x83C]
    c.ecx = c.ecx | 0x10u;  // 0071869A or ecx, 0x10
    c.edx = c.esp + 0x14u;  // 0071869D lea edx, [esp+0x14]
    W32(c.eax + 0x83Cu, c.ecx);  // 007186A1 mov [eax+0x83C], ecx
    Push(c, c.edx);  // 007186A7 push edx
    c.ecx = c.esp + 0x3Cu;  // 007186A8 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011A0D0, 0x007186B1);  // 007186AC call 0x0011A0D0
    c.eax = R32(c.eax);  // 007186B1 mov eax, [eax]
    ua = c.eax; ub = c.esi;
    W32(c.esp + 0x30u, 0x5u);  // 007186B5 mov dword ptr [esp+0x30], 0x05
    if (ua != ub) {  // 007186BD jz 0x007186C4
        c.eax = c.eax + 0x6u;  // 007186BF add eax, 0x06
        goto loc_007186C6;  // 007186C2 jmp 0x007186C6
    }
    c.eax = 0u;  // 007186C4 xor eax, eax
loc_007186C6:
    Push(c, c.eax);  // 007186C6 push eax
    CallAt(c, R32(0x9229E0u), 0x007186CD);  // 007186C7 call [0x009229E0]
    W32(c.esp + 0x1Cu, c.eax);  // 007186CD mov [esp+0x1C], eax
    c.esp = c.esp + 0x4u;  // 007186D1 add esp, 0x04
    c.eax = c.esp + 0x18u;  // 007186D4 lea eax, [esp+0x18]
    Push(c, c.eax);  // 007186D8 push eax
    c.eax = R32(0x921FDCu);  // 007186D9 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007186DE mov eax, [eax+0x9CC]
    c.ecx = c.esp + 0x40u;  // 007186E4 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 007186E8 push ecx
    c.edx = c.esp + 0x18u;  // 007186E9 lea edx, [esp+0x18]
    Push(c, c.edx);  // 007186ED push edx
    Push(c, c.eax);  // 007186EE push eax
    CallAt(c, 0x0011DB20, 0x007186F4);  // 007186EF call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 007186F4 add esp, 0x04
    if (c.eax == c.esi) {  // 007186F9 jnz 0x00718700
        c.eax = 0x922E94u;  // 007186FB mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00718700 push 0x2D315AF3
    c.ecx = c.eax;  // 00718705 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x0071870C);  // 00718707 call 0x0045CD50
    c.esi = c.eax;  // 0071870C mov esi, eax
    c.eax = R32(c.esi + 0x8u);  // 0071870E mov eax, [esi+0x08]
    if (int32_t(c.eax) == 0) {  // 00718713 jnbe 0x0071871F
        Push(c, c.ebp);  // 00718715 push ebp
        Push(c, 0x1u);  // 00718716 push 0x01
        c.ecx = c.esi;  // 00718718 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0071871F);  // 0071871A call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0071871F mov esi, [esi]
    Push(c, c.ecx);  // 00718721 push ecx
    c.ecx = R32(c.esi);  // 00718722 mov ecx, [esi]
    c.eax = c.esp;  // 00718724 mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 00718726 mov [esp+0x30], esp
    Push(c, 0x713110u);  // 0071872A push 0x713110
    Push(c, 0x0u);  // 0071872F push 0x00
    Push(c, 0x0u);  // 00718731 push 0x00
    Push(c, 0x0u);  // 00718733 push 0x00
    Push(c, 0x0u);  // 00718735 push 0x00
    W32(c.eax, c.ecx);  // 00718737 mov [eax], ecx
    CallAt(c, 0x00660240, 0x0071873E);  // 00718739 call 0x00660240
    c.esp = c.esp + 0x24u;  // 0071873E add esp, 0x24
    c.ecx = c.esp + 0x14u;  // 00718741 lea ecx, [esp+0x14]
    W32(c.esp + 0x30u, c.edi);  // 00718745 mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x0071874E);  // 00718749 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071874E mov edx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.edx + 0x91Du)));  // 00718754 mov al, byte ptr [edx+0x91D]
    if ((c.eax & 0xFF) == 0) {  // 0071875C jnz 0x00718800
        c.eax = c.esp + 0x18u;  // 00718762 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00718766 push eax
        c.ecx = c.esp + 0x3Cu;  // 00718767 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x00718770);  // 0071876B call 0x0011A0D0
        Push(c, c.eax);  // 00718770 push eax
        c.ecx = c.esp + 0x24u;  // 00718771 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00718775 push ecx
        W32(c.esp + 0x38u, 0x6u);  // 00718776 mov dword ptr [esp+0x38], 0x06
        CallAt(c, 0x0011BA80, 0x00718783);  // 0071877E call 0x0011BA80
        c.ecx = R32(0x921FDCu);  // 00718783 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00718789 add esp, 0x08
        Push(c, c.eax);  // 0071878C push eax
        c.edx = c.esp + 0x40u;  // 0071878D lea edx, [esp+0x40]
        Push(c, c.edx);  // 00718791 push edx
        c.eax = c.esp + 0x18u;  // 00718792 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00718796 push eax
        c.eax = R32(c.ecx + 0x9CCu);  // 00718797 mov eax, [ecx+0x9CC]
        Push(c, c.eax);  // 0071879D push eax
        CallAt(c, 0x0011DB20, 0x007187A3);  // 0071879E call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007187A3 add esp, 0x04
        if (c.eax == 0) {  // 007187A8 jnz 0x007187AF
            c.eax = 0x922E94u;  // 007187AA mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 007187AF push 0x2D315AF3
        c.ecx = c.eax;  // 007187B4 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x007187BB);  // 007187B6 call 0x0045CD50
        c.esi = c.eax;  // 007187BB mov esi, eax
        if (R32(c.esi + 0x8u) <= 0x1u) {  // 007187C1 jnbe 0x007187CE
            Push(c, 0x5u);  // 007187C3 push 0x05
            Push(c, 0x2u);  // 007187C5 push 0x02
            c.ecx = c.esi;  // 007187C7 mov ecx, esi
            CallAt(c, 0x00015A90, 0x007187CE);  // 007187C9 call 0x00015A90
        }
        c.eax = R32(c.esi);  // 007187CE mov eax, [esi]
        c.edx = R32(c.eax + c.ebp * 1);  // 007187D0 mov edx, [eax+ebp*1]
        Push(c, c.ecx);  // 007187D3 push ecx
        c.ecx = c.esp;  // 007187D4 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 007187D6 mov [esp+0x24], esp
        Push(c, 0x70F6C0u);  // 007187DA push 0x70F6C0
        Push(c, 0x0u);  // 007187DF push 0x00
        Push(c, 0x0u);  // 007187E1 push 0x00
        c.eax = c.eax + c.ebp;  // 007187E3 add eax, ebp
        Push(c, 0x0u);  // 007187E5 push 0x00
        Push(c, 0x0u);  // 007187E7 push 0x00
        W32(c.ecx, c.edx);  // 007187E9 mov [ecx], edx
        CallAt(c, 0x00660240, 0x007187F0);  // 007187EB call 0x00660240
        c.esp = c.esp + 0x24u;  // 007187F0 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 007187F3 lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 007187F7 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00718800);  // 007187FB call 0x0011D640
    }
    Push(c, 0x10u);  // 00718800 push 0x10
    CallAt(c, R32(0x922928u), 0x00718808);  // 00718802 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00718808 add esp, 0x04
    if (c.eax != 0) {  // 0071880D jz 0x0071882C
        c.ecx = R32(c.esp + 0x38u);  // 0071880F mov ecx, [esp+0x38]
        c.edx = R32(c.esp + 0x3Cu);  // 00718813 mov edx, [esp+0x3C]
        W32(c.eax, 0x7F4A1Cu);  // 00718817 mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x7182A0u);  // 0071881D mov dword ptr [eax+0x04], 0x7182A0
        W32(c.eax + 0x8u, c.ecx);  // 00718824 mov [eax+0x08], ecx
        W32(c.eax + 0xCu, c.edx);  // 00718827 mov [eax+0x0C], edx
        goto loc_0071882E;  // 0071882A jmp 0x0071882E
    }
    c.eax = 0u;  // 0071882C xor eax, eax
loc_0071882E:
    Push(c, 0x0u);  // 0071882E push 0x00
    Push(c, c.eax);  // 00718830 push eax
    c.eax = R32(c.esp + 0x40u);  // 00718831 mov eax, [esp+0x40]
    Push(c, c.eax);  // 00718835 push eax
    Push(c, 0x0u);  // 00718836 push 0x00
    Push(c, 0x0u);  // 00718838 push 0x00
    Push(c, 0x0u);  // 0071883A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00718842);  // 0071883C call [0x0092216C]
    Push(c, 0x40000000u);  // 00718842 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x0071884C);  // 00718847 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0071884C mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x83Cu);  // 00718851 mov ecx, [eax+0x83C]
    c.esp = c.esp + 0x1Cu;  // 00718857 add esp, 0x1C
    c.ecx = c.ecx & 0xFFFFFFEFu;  // 0071885A and ecx, 0xFFFFFFEF
    W32(c.eax + 0x83Cu, c.ecx);  // 0071885D mov [eax+0x83C], ecx
    c.ecx = R32(c.esp + 0x28u);  // 00718863 mov ecx, [esp+0x28]
    W32(c.fs_base, c.ecx);  // 00718867 mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 0071886E pop edi
    c.esi = Pop(c);  // 0071886F pop esi
    c.ebp = Pop(c);  // 00718870 pop ebp
    c.ebx = Pop(c);  // 00718871 pop ebx
    c.esp = c.esp + 0x24u;  // 00718872 add esp, 0x24
    return Ret(c);  // 00718875 ret
loc_00718876:
    c.ecx = c.esp + 0x18u;  // 00718876 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0071887A push ecx
    c.ecx = c.esp + 0x14u;  // 0071887B lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x00718884);  // 0071887F call 0x00119EF0
    Push(c, 0x81A43Cu);  // 00718884 push 0x81A43C
    Push(c, c.eax);  // 00718889 push eax
    W32(c.esp + 0x38u, 0x7u);  // 0071888A mov dword ptr [esp+0x38], 0x07
    W32(c.esp + 0x1Cu, c.ebp);  // 00718892 mov [esp+0x1C], ebp
    CallAt(c, 0x0011D7C0, 0x0071889B);  // 00718896 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0071889B add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007188B5;  // 007188A0 jz 0x007188B5
    c.edx = R32(0x921FDCu);  // 007188A2 mov edx, [0x00921FDC]
    if ((uint32_t(R8(c.edx + 0x83Cu)) & 0x40u) != 0) goto loc_007188B5;  // 007188AF jnz 0x007188B5
    SetLow8(c.ebx, 0x1u);  // 007188B1 mov bl, 0x01
    goto loc_007188B7;  // 007188B3 jmp 0x007188B7
loc_007188B5:
    SetLow8(c.ebx, 0u);  // 007188B5 xor bl, bl
loc_007188B7:
    c.ecx = c.esp + 0x18u;  // 007188B7 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 007188BB mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x007188C4);  // 007188BF call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 007188C6 jz 0x00718AFF
        c.eax = R32(0x921FDCu);  // 007188CC mov eax, [0x00921FDC]
        W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) | 0x40u);  // 007188D1 or dword ptr [eax+0x83C], 0x40
        c.eax = c.esp + 0x18u;  // 007188D8 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007188DC push eax
        c.ecx = c.esp + 0x3Cu;  // 007188DD lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x007188E6);  // 007188E1 call 0x0011A0D0
        Push(c, c.eax);  // 007188E6 push eax
        c.ecx = c.esp + 0x24u;  // 007188E7 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 007188EB push ecx
        W32(c.esp + 0x38u, 0x8u);  // 007188EC mov dword ptr [esp+0x38], 0x08
        CallAt(c, 0x0011BA80, 0x007188F9);  // 007188F4 call 0x0011BA80
        c.ecx = R32(0x921FDCu);  // 007188F9 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 007188FF add esp, 0x08
        Push(c, c.eax);  // 00718902 push eax
        c.edx = c.esp + 0x40u;  // 00718903 lea edx, [esp+0x40]
        Push(c, c.edx);  // 00718907 push edx
        c.eax = c.esp + 0x18u;  // 00718908 lea eax, [esp+0x18]
        Push(c, c.eax);  // 0071890C push eax
        c.eax = R32(c.ecx + 0x88Cu);  // 0071890D mov eax, [ecx+0x88C]
        Push(c, c.eax);  // 00718913 push eax
        CallAt(c, 0x0011DB20, 0x00718919);  // 00718914 call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 00718919 add esp, 0x04
        if (c.eax == c.esi) {  // 0071891E jnz 0x00718925
            c.eax = 0x922E94u;  // 00718920 mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 00718925 push 0x2D315AF3
        c.ecx = c.eax;  // 0071892A mov ecx, eax
        CallAt(c, 0x0045CD50, 0x00718931);  // 0071892C call 0x0045CD50
        c.esi = c.eax;  // 00718931 mov esi, eax
        c.eax = R32(c.esi + 0x8u);  // 00718933 mov eax, [esi+0x08]
        if (int32_t(c.eax) == 0) {  // 00718938 jnbe 0x00718944
            Push(c, c.ebp);  // 0071893A push ebp
            Push(c, 0x1u);  // 0071893B push 0x01
            c.ecx = c.esi;  // 0071893D mov ecx, esi
            CallAt(c, 0x00015A90, 0x00718944);  // 0071893F call 0x00015A90
        }
        c.esi = R32(c.esi);  // 00718944 mov esi, [esi]
        c.edx = R32(c.esi);  // 00718946 mov edx, [esi]
        Push(c, c.ecx);  // 00718948 push ecx
        c.eax = c.esp;  // 00718949 mov eax, esp
        W32(c.esp + 0x24u, c.esp);  // 0071894B mov [esp+0x24], esp
        Push(c, 0x713110u);  // 0071894F push 0x713110
        Push(c, 0x0u);  // 00718954 push 0x00
        Push(c, 0x0u);  // 00718956 push 0x00
        Push(c, 0x0u);  // 00718958 push 0x00
        Push(c, 0x0u);  // 0071895A push 0x00
        W32(c.eax, c.edx);  // 0071895C mov [eax], edx
        CallAt(c, 0x00660240, 0x00718963);  // 0071895E call 0x00660240
        c.esp = c.esp + 0x24u;  // 00718963 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00718966 lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 0071896A mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00718973);  // 0071896E call 0x0011D640
        c.eax = c.esp + 0x18u;  // 00718973 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00718977 push eax
        c.ecx = c.esp + 0x3Cu;  // 00718978 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x00718981);  // 0071897C call 0x0011A0D0
        Push(c, c.eax);  // 00718981 push eax
        c.ecx = c.esp + 0x24u;  // 00718982 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00718986 push ecx
        W32(c.esp + 0x38u, 0x9u);  // 00718987 mov dword ptr [esp+0x38], 0x09
        CallAt(c, 0x0011BA80, 0x00718994);  // 0071898F call 0x0011BA80
        c.ecx = R32(0x921FDCu);  // 00718994 mov ecx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 0071899A add esp, 0x08
        Push(c, c.eax);  // 0071899D push eax
        c.edx = c.esp + 0x40u;  // 0071899E lea edx, [esp+0x40]
        Push(c, c.edx);  // 007189A2 push edx
        c.eax = c.esp + 0x18u;  // 007189A3 lea eax, [esp+0x18]
        Push(c, c.eax);  // 007189A7 push eax
        c.eax = R32(c.ecx + 0x88Cu);  // 007189A8 mov eax, [ecx+0x88C]
        Push(c, c.eax);  // 007189AE push eax
        CallAt(c, 0x0011DB20, 0x007189B4);  // 007189AF call 0x0011DB20
        c.esp = c.esp + 0x4u;  // 007189B4 add esp, 0x04
        if (c.eax == 0) {  // 007189B9 jnz 0x007189C0
            c.eax = 0x922E94u;  // 007189BB mov eax, 0x922E94
        }
        Push(c, 0x2D315AF3u);  // 007189C0 push 0x2D315AF3
        c.ecx = c.eax;  // 007189C5 mov ecx, eax
        CallAt(c, 0x0045CD50, 0x007189CC);  // 007189C7 call 0x0045CD50
        c.esi = c.eax;  // 007189CC mov esi, eax
        if (R32(c.esi + 0x8u) <= 0x2u) {  // 007189D2 jnbe 0x007189DF
            Push(c, 0x6u);  // 007189D4 push 0x06
            Push(c, 0x3u);  // 007189D6 push 0x03
            c.ecx = c.esi;  // 007189D8 mov ecx, esi
            CallAt(c, 0x00015A90, 0x007189DF);  // 007189DA call 0x00015A90
        }
        c.eax = R32(c.esi);  // 007189DF mov eax, [esi]
        c.edx = R32(c.eax + 0x8u);  // 007189E1 mov edx, [eax+0x08]
        Push(c, c.ecx);  // 007189E4 push ecx
        c.ecx = c.esp;  // 007189E5 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 007189E7 mov [esp+0x24], esp
        Push(c, 0x715B00u);  // 007189EB push 0x715B00
        Push(c, 0x0u);  // 007189F0 push 0x00
        Push(c, 0x0u);  // 007189F2 push 0x00
        c.eax = c.eax + 0x8u;  // 007189F4 add eax, 0x08
        Push(c, 0x0u);  // 007189F7 push 0x00
        Push(c, 0x0u);  // 007189F9 push 0x00
        W32(c.ecx, c.edx);  // 007189FB mov [ecx], edx
        CallAt(c, 0x00660240, 0x00718A02);  // 007189FD call 0x00660240
        c.esp = c.esp + 0x24u;  // 00718A02 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00718A05 lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 00718A09 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00718A12);  // 00718A0D call 0x0011D640
        c.eax = R32(0x921FDCu);  // 00718A12 mov eax, [0x00921FDC]
        SetLow8(c.ecx, uint32_t(R8(c.eax + 0x91Du)));  // 00718A17 mov cl, byte ptr [eax+0x91D]
        if ((c.ecx & 0xFF) == 0) {  // 00718A1F jnz 0x00718AA7
            c.ecx = c.esp + 0x18u;  // 00718A25 lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00718A29 push ecx
            c.ecx = c.esp + 0x3Cu;  // 00718A2A lea ecx, [esp+0x3C]
            CallAt(c, 0x0011A0D0, 0x00718A33);  // 00718A2E call 0x0011A0D0
            Push(c, c.eax);  // 00718A33 push eax
            c.edx = c.esp + 0x24u;  // 00718A34 lea edx, [esp+0x24]
            Push(c, c.edx);  // 00718A38 push edx
            W32(c.esp + 0x38u, 0xAu);  // 00718A39 mov dword ptr [esp+0x38], 0x0A
            CallAt(c, 0x0011BA80, 0x00718A46);  // 00718A41 call 0x0011BA80
            c.edx = R32(0x921FDCu);  // 00718A46 mov edx, [0x00921FDC]
            c.esp = c.esp + 0x8u;  // 00718A4C add esp, 0x08
            Push(c, c.eax);  // 00718A4F push eax
            c.eax = c.esp + 0x40u;  // 00718A50 lea eax, [esp+0x40]
            Push(c, c.eax);  // 00718A54 push eax
            c.ecx = c.esp + 0x18u;  // 00718A55 lea ecx, [esp+0x18]
            Push(c, c.ecx);  // 00718A59 push ecx
            Push(c, 0x1u);  // 00718A5A push 0x01
            Push(c, c.ecx);  // 00718A5C push ecx
            c.ecx = R32(c.edx + 0x88Cu);  // 00718A5D mov ecx, [edx+0x88C]
            c.eax = c.esp;  // 00718A63 mov eax, esp
            W32(c.esp + 0x28u, c.esp);  // 00718A65 mov [esp+0x28], esp
            W32(c.eax, c.ecx);  // 00718A69 mov [eax], ecx
            CallAt(c, 0x006F31C0, 0x00718A70);  // 00718A6B call 0x006F31C0
            c.esp = c.esp + 0x4u;  // 00718A70 add esp, 0x04
            c.ecx = c.eax;  // 00718A73 mov ecx, eax
            CallAt(c, 0x0045CB70, 0x00718A7A);  // 00718A75 call 0x0045CB70
            c.edx = R32(c.eax);  // 00718A7A mov edx, [eax]
            Push(c, c.ecx);  // 00718A7C push ecx
            c.ecx = c.esp;  // 00718A7D mov ecx, esp
            W32(c.esp + 0x24u, c.esp);  // 00718A7F mov [esp+0x24], esp
            Push(c, 0x70F6C0u);  // 00718A83 push 0x70F6C0
            Push(c, 0x0u);  // 00718A88 push 0x00
            Push(c, 0x0u);  // 00718A8A push 0x00
            Push(c, 0x0u);  // 00718A8C push 0x00
            Push(c, 0x0u);  // 00718A8E push 0x00
            W32(c.ecx, c.edx);  // 00718A90 mov [ecx], edx
            CallAt(c, 0x00660240, 0x00718A97);  // 00718A92 call 0x00660240
            c.esp = c.esp + 0x24u;  // 00718A97 add esp, 0x24
            c.ecx = c.esp + 0x18u;  // 00718A9A lea ecx, [esp+0x18]
            W32(c.esp + 0x30u, c.edi);  // 00718A9E mov [esp+0x30], edi
            CallAt(c, 0x0011D640, 0x00718AA7);  // 00718AA2 call 0x0011D640
        }
        c.eax = c.esp + 0x3Cu;  // 00718AA7 lea eax, [esp+0x3C]
        Push(c, c.eax);  // 00718AAB push eax
        Push(c, c.ecx);  // 00718AAC push ecx
        c.ecx = R32(c.esp + 0x40u);  // 00718AAD mov ecx, [esp+0x40]
        c.eax = c.esp;  // 00718AB1 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00718AB3 mov [esp+0x28], esp
        Push(c, 0x7182A0u);  // 00718AB7 push 0x7182A0
        Push(c, 0x0u);  // 00718ABC push 0x00
        Push(c, 0x0u);  // 00718ABE push 0x00
        Push(c, 0x0u);  // 00718AC0 push 0x00
        Push(c, 0x0u);  // 00718AC2 push 0x00
        W32(c.eax, c.ecx);  // 00718AC4 mov [eax], ecx
        CallAt(c, 0x0045A680, 0x00718ACB);  // 00718AC6 call 0x0045A680
        Push(c, 0x40000000u);  // 00718ACB push 0x40000000
        CallAt(c, 0x0011E4F0, 0x00718AD5);  // 00718AD0 call 0x0011E4F0
        c.eax = R32(0x921FDCu);  // 00718AD5 mov eax, [0x00921FDC]
        c.ecx = R32(c.eax + 0x83Cu);  // 00718ADA mov ecx, [eax+0x83C]
        c.esp = c.esp + 0x20u;  // 00718AE0 add esp, 0x20
        c.ecx = c.ecx & 0xFFFFFFBFu;  // 00718AE3 and ecx, 0xFFFFFFBF
        W32(c.eax + 0x83Cu, c.ecx);  // 00718AE6 mov [eax+0x83C], ecx
        c.ecx = R32(c.esp + 0x28u);  // 00718AEC mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 00718AF0 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00718AF7 pop edi
        c.esi = Pop(c);  // 00718AF8 pop esi
        c.ebp = Pop(c);  // 00718AF9 pop ebp
        c.ebx = Pop(c);  // 00718AFA pop ebx
        c.esp = c.esp + 0x24u;  // 00718AFB add esp, 0x24
        return Ret(c);  // 00718AFE ret
    }
    c.edx = c.esp + 0x18u;  // 00718AFF lea edx, [esp+0x18]
    Push(c, c.edx);  // 00718B03 push edx
    c.ecx = c.esp + 0x14u;  // 00718B04 lea ecx, [esp+0x14]
    CallAt(c, 0x00119EF0, 0x00718B0D);  // 00718B08 call 0x00119EF0
    Push(c, 0x81A434u);  // 00718B0D push 0x81A434
    Push(c, c.eax);  // 00718B12 push eax
    W32(c.esp + 0x38u, 0xBu);  // 00718B13 mov dword ptr [esp+0x38], 0x0B
    W32(c.esp + 0x1Cu, 0x8u);  // 00718B1B mov dword ptr [esp+0x1C], 0x08
    CallAt(c, 0x0011D7C0, 0x00718B28);  // 00718B23 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00718B28 add esp, 0x08
    ua = (c.eax & 0xFF);
    c.esi = 0x100u;  // 00718B2D mov esi, 0x100
    if (ua == 0) goto loc_00718B45;  // 00718B32 jz 0x00718B45
    c.eax = R32(0x921FDCu);  // 00718B34 mov eax, [0x00921FDC]
    if ((R32(c.eax + 0x83Cu) & c.esi) != 0) goto loc_00718B45;  // 00718B3F jnz 0x00718B45
    SetLow8(c.ebx, 0x1u);  // 00718B41 mov bl, 0x01
    goto loc_00718B47;  // 00718B43 jmp 0x00718B47
loc_00718B45:
    SetLow8(c.ebx, 0u);  // 00718B45 xor bl, bl
loc_00718B47:
    c.ecx = c.esp + 0x18u;  // 00718B47 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 00718B4B mov [esp+0x30], edi
    CallAt(c, 0x0011D640, 0x00718B54);  // 00718B4F call 0x0011D640
    if ((c.ebx & 0xFF) != 0) {  // 00718B56 jz 0x00718D14
        c.eax = R32(0x921FDCu);  // 00718B5C mov eax, [0x00921FDC]
        W32(c.eax + 0x83Cu, R32(c.eax + 0x83Cu) | c.esi);  // 00718B61 or [eax+0x83C], esi
        c.ecx = c.esp + 0x18u;  // 00718B67 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00718B6B push ecx
        c.ecx = c.esp + 0x3Cu;  // 00718B6C lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x00718B75);  // 00718B70 call 0x0011A0D0
        Push(c, c.eax);  // 00718B75 push eax
        c.edx = c.esp + 0x24u;  // 00718B76 lea edx, [esp+0x24]
        Push(c, c.edx);  // 00718B7A push edx
        W32(c.esp + 0x38u, 0xCu);  // 00718B7B mov dword ptr [esp+0x38], 0x0C
        CallAt(c, 0x0011BA80, 0x00718B88);  // 00718B83 call 0x0011BA80
        c.edx = R32(0x921FDCu);  // 00718B88 mov edx, [0x00921FDC]
        c.esp = c.esp + 0x8u;  // 00718B8E add esp, 0x08
        Push(c, c.eax);  // 00718B91 push eax
        c.eax = c.esp + 0x40u;  // 00718B92 lea eax, [esp+0x40]
        Push(c, c.eax);  // 00718B96 push eax
        c.ecx = c.esp + 0x18u;  // 00718B97 lea ecx, [esp+0x18]
        Push(c, c.ecx);  // 00718B9B push ecx
        Push(c, 0x0u);  // 00718B9C push 0x00
        Push(c, c.ecx);  // 00718B9E push ecx
        c.ecx = R32(c.edx + 0xA8Cu);  // 00718B9F mov ecx, [edx+0xA8C]
        c.eax = c.esp;  // 00718BA5 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00718BA7 mov [esp+0x28], esp
        W32(c.eax, c.ecx);  // 00718BAB mov [eax], ecx
        CallAt(c, 0x006F31C0, 0x00718BB2);  // 00718BAD call 0x006F31C0
        c.esp = c.esp + 0x4u;  // 00718BB2 add esp, 0x04
        c.ecx = c.eax;  // 00718BB5 mov ecx, eax
        CallAt(c, 0x0045CB70, 0x00718BBC);  // 00718BB7 call 0x0045CB70
        c.edx = R32(c.eax);  // 00718BBC mov edx, [eax]
        Push(c, c.ecx);  // 00718BBE push ecx
        c.ecx = c.esp;  // 00718BBF mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00718BC1 mov [esp+0x24], esp
        Push(c, 0x713110u);  // 00718BC5 push 0x713110
        Push(c, 0x0u);  // 00718BCA push 0x00
        Push(c, 0x0u);  // 00718BCC push 0x00
        Push(c, 0x0u);  // 00718BCE push 0x00
        Push(c, 0x0u);  // 00718BD0 push 0x00
        W32(c.ecx, c.edx);  // 00718BD2 mov [ecx], edx
        CallAt(c, 0x00660240, 0x00718BD9);  // 00718BD4 call 0x00660240
        c.esp = c.esp + 0x24u;  // 00718BD9 add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00718BDC lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 00718BE0 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00718BE9);  // 00718BE4 call 0x0011D640
        c.eax = c.esp + 0x18u;  // 00718BE9 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00718BED push eax
        c.ecx = c.esp + 0x3Cu;  // 00718BEE lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x00718BF7);  // 00718BF2 call 0x0011A0D0
        Push(c, c.eax);  // 00718BF7 push eax
        c.ecx = c.esp + 0x24u;  // 00718BF8 lea ecx, [esp+0x24]
        Push(c, c.ecx);  // 00718BFC push ecx
        W32(c.esp + 0x38u, 0xDu);  // 00718BFD mov dword ptr [esp+0x38], 0x0D
        CallAt(c, 0x0011BA80, 0x00718C0A);  // 00718C05 call 0x0011BA80
        c.esp = c.esp + 0x8u;  // 00718C0A add esp, 0x08
        Push(c, c.eax);  // 00718C0D push eax
        c.edx = c.esp + 0x40u;  // 00718C0E lea edx, [esp+0x40]
        Push(c, c.edx);  // 00718C12 push edx
        c.eax = c.esp + 0x18u;  // 00718C13 lea eax, [esp+0x18]
        Push(c, c.eax);  // 00718C17 push eax
        Push(c, 0x2u);  // 00718C18 push 0x02
        Push(c, c.ecx);  // 00718C1A push ecx
        c.ecx = R32(0x921FDCu);  // 00718C1B mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0xA8Cu);  // 00718C21 mov edx, [ecx+0xA8C]
        c.eax = c.esp;  // 00718C27 mov eax, esp
        W32(c.esp + 0x28u, c.esp);  // 00718C29 mov [esp+0x28], esp
        W32(c.eax, c.edx);  // 00718C2D mov [eax], edx
        CallAt(c, 0x006F31C0, 0x00718C34);  // 00718C2F call 0x006F31C0
        c.esp = c.esp + 0x4u;  // 00718C34 add esp, 0x04
        c.ecx = c.eax;  // 00718C37 mov ecx, eax
        CallAt(c, 0x0045CB70, 0x00718C3E);  // 00718C39 call 0x0045CB70
        c.eax = R32(c.eax);  // 00718C3E mov eax, [eax]
        Push(c, c.ecx);  // 00718C40 push ecx
        c.ecx = c.esp;  // 00718C41 mov ecx, esp
        W32(c.esp + 0x24u, c.esp);  // 00718C43 mov [esp+0x24], esp
        Push(c, 0x715B00u);  // 00718C47 push 0x715B00
        Push(c, 0x0u);  // 00718C4C push 0x00
        W32(c.ecx, c.eax);  // 00718C4E mov [ecx], eax
        Push(c, 0x0u);  // 00718C50 push 0x00
        Push(c, 0x0u);  // 00718C52 push 0x00
        Push(c, 0x0u);  // 00718C54 push 0x00
        CallAt(c, 0x00660240, 0x00718C5B);  // 00718C56 call 0x00660240
        c.esp = c.esp + 0x24u;  // 00718C5B add esp, 0x24
        c.ecx = c.esp + 0x18u;  // 00718C5E lea ecx, [esp+0x18]
        W32(c.esp + 0x30u, c.edi);  // 00718C62 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00718C6B);  // 00718C66 call 0x0011D640
        c.ecx = R32(0x921FDCu);  // 00718C6B mov ecx, [0x00921FDC]
        SetLow8(c.eax, uint32_t(R8(c.ecx + 0x91Du)));  // 00718C71 mov al, byte ptr [ecx+0x91D]
        if ((c.eax & 0xFF) != 0) goto loc_00718D3B;  // 00718C79 jnz 0x00718D3B
        c.edx = c.esp + 0x1Cu;  // 00718C7F lea edx, [esp+0x1C]
        Push(c, c.edx);  // 00718C83 push edx
        c.ecx = c.esp + 0x3Cu;  // 00718C84 lea ecx, [esp+0x3C]
        CallAt(c, 0x0011A0D0, 0x00718C8D);  // 00718C88 call 0x0011A0D0
        Push(c, c.eax);  // 00718C8D push eax
        c.eax = c.esp + 0x28u;  // 00718C8E lea eax, [esp+0x28]
        Push(c, c.eax);  // 00718C92 push eax
        W32(c.esp + 0x38u, 0xEu);  // 00718C93 mov dword ptr [esp+0x38], 0x0E
        CallAt(c, 0x0011BA80, 0x00718CA0);  // 00718C9B call 0x0011BA80
        c.esp = c.esp + 0x8u;  // 00718CA0 add esp, 0x08
        Push(c, c.eax);  // 00718CA3 push eax
        c.ecx = c.esp + 0x40u;  // 00718CA4 lea ecx, [esp+0x40]
        Push(c, c.ecx);  // 00718CA8 push ecx
        c.edx = c.esp + 0x18u;  // 00718CA9 lea edx, [esp+0x18]
        Push(c, c.edx);  // 00718CAD push edx
        Push(c, 0x1u);  // 00718CAE push 0x01
        Push(c, c.ecx);  // 00718CB0 push ecx
        c.ecx = R32(0x921FDCu);  // 00718CB1 mov ecx, [0x00921FDC]
        c.edx = R32(c.ecx + 0xA8Cu);  // 00718CB7 mov edx, [ecx+0xA8C]
        c.eax = c.esp;  // 00718CBD mov eax, esp
        W32(c.esp + 0x4Cu, c.esp);  // 00718CBF mov [esp+0x4C], esp
        W32(c.eax, c.edx);  // 00718CC3 mov [eax], edx
        CallAt(c, 0x006F31C0, 0x00718CCA);  // 00718CC5 call 0x006F31C0
        c.esp = c.esp + 0x4u;  // 00718CCA add esp, 0x04
        c.ecx = c.eax;  // 00718CCD mov ecx, eax
        CallAt(c, 0x0045CB70, 0x00718CD4);  // 00718CCF call 0x0045CB70
        c.eax = R32(c.eax);  // 00718CD4 mov eax, [eax]
        Push(c, c.ecx);  // 00718CD6 push ecx
        c.ecx = c.esp;  // 00718CD7 mov ecx, esp
        W32(c.esp + 0x48u, c.esp);  // 00718CD9 mov [esp+0x48], esp
        Push(c, 0x70F6C0u);  // 00718CDD push 0x70F6C0
        Push(c, 0x0u);  // 00718CE2 push 0x00
        Push(c, 0x0u);  // 00718CE4 push 0x00
        Push(c, 0x0u);  // 00718CE6 push 0x00
        Push(c, 0x0u);  // 00718CE8 push 0x00
        W32(c.ecx, c.eax);  // 00718CEA mov [ecx], eax
        CallAt(c, 0x00660240, 0x00718CF1);  // 00718CEC call 0x00660240
        c.esp = c.esp + 0x24u;  // 00718CF1 add esp, 0x24
        c.ecx = c.esp + 0x1Cu;  // 00718CF4 lea ecx, [esp+0x1C]
        W32(c.esp + 0x30u, c.edi);  // 00718CF8 mov [esp+0x30], edi
        CallAt(c, 0x0011D640, 0x00718D01);  // 00718CFC call 0x0011D640
        c.ecx = R32(c.esp + 0x28u);  // 00718D01 mov ecx, [esp+0x28]
        W32(c.fs_base, c.ecx);  // 00718D05 mov fs:[0x00000000], ecx
        c.edi = Pop(c);  // 00718D0C pop edi
        c.esi = Pop(c);  // 00718D0D pop esi
        c.ebp = Pop(c);  // 00718D0E pop ebp
        c.ebx = Pop(c);  // 00718D0F pop ebx
        c.esp = c.esp + 0x24u;  // 00718D10 add esp, 0x24
        return Ret(c);  // 00718D13 ret
    }
    c.edx = R32(c.esp + 0x38u);  // 00718D14 mov edx, [esp+0x38]
    c.ecx = c.esp + 0x3Cu;  // 00718D18 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00718D1C push ecx
    Push(c, c.ecx);  // 00718D1D push ecx
    c.eax = c.esp;  // 00718D1E mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 00718D20 mov [esp+0x28], esp
    Push(c, 0x7182A0u);  // 00718D24 push 0x7182A0
    Push(c, 0x0u);  // 00718D29 push 0x00
    Push(c, 0x0u);  // 00718D2B push 0x00
    Push(c, 0x0u);  // 00718D2D push 0x00
    Push(c, 0x0u);  // 00718D2F push 0x00
    W32(c.eax, c.edx);  // 00718D31 mov [eax], edx
    CallAt(c, 0x0045A680, 0x00718D38);  // 00718D33 call 0x0045A680
    c.esp = c.esp + 0x1Cu;  // 00718D38 add esp, 0x1C
loc_00718D3B:
    c.ecx = R32(c.esp + 0x28u);  // 00718D3B mov ecx, [esp+0x28]
    c.edi = Pop(c);  // 00718D3F pop edi
    c.esi = Pop(c);  // 00718D40 pop esi
    c.ebp = Pop(c);  // 00718D41 pop ebp
    W32(c.fs_base, c.ecx);  // 00718D42 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00718D49 pop ebx
    c.esp = c.esp + 0x24u;  // 00718D4A add esp, 0x24
    return Ret(c);  // 00718D4D ret
}

// BroLvl_mons1_Event5AxisMortarTeam_2_WaitTillLoop_71E190 (0071E190): the texts MON_E05LAE_SMI_Krautmorta, MON_E05LAF_BLO_Wegotboysf, event5_stopFakeMortarTeam_Loop, event5_axis_mortarTeam, targetname, event5_allied_mortarNode1, event5_allied_mortarNode2, event5_allied_mortarTeamKillers, MON_E05LAJ_BLO_Theydidnt; calls BroLvl_mons1_Event5AxisMortarTeam, PtrVector_Assign_PROLOGUE_45C270, Scr_Free, DynArray_Resize, Scr_WaitTill, ScriptString_FromText, ScriptString_Release, BroLvl_mons1_Event5AlliedMortarTeamKillers, Scr_HashName, Scr_StartThread_ent_arrent_i_PROLOGUE, Scr_StartThread_ent_vec_str_MONS1_73C130, Scr_StartThread_ent_vec_str_MONS1, ScriptString_Copy, FUN_006f5bd0, DynArray_ReserveInt0_PROLOGUE, BroLvl_mons1_Event5MillMg42Shooter2, BroLvl_mons1_Call; the script interface's 0x922928, 0x92216C, 0x92220C, 0x9221A4, 0x9221CC, 0x922688, 0x922C5C; a loop; an SEH frame
void BroLvl_mons1_Event5AxisMortarTeam_2_WaitTillLoop_71E190(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0071E190 push 0xFFFFFFFF
    Push(c, 0x36394Fu);  // 0071E192 push 0x36394F
    c.eax = R32(c.fs_base);  // 0071E197 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0071E19D push eax
    W32(c.fs_base, c.esp);  // 0071E19E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x30u;  // 0071E1A5 sub esp, 0x30
    Push(c, c.ebx);  // 0071E1A8 push ebx
    Push(c, c.ebp);  // 0071E1A9 push ebp
    c.ebp = 0u;  // 0071E1AA xor ebp, ebp
    Push(c, c.esi);  // 0071E1AC push esi
    Push(c, c.edi);  // 0071E1AD push edi
    W32(c.esp + 0x28u, c.ebp);  // 0071E1AE mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0071E1B2 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 0071E1B6 mov [esp+0x30], ebp
    W32(c.esp + 0x48u, c.ebp);  // 0071E1BA mov [esp+0x48], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0071E1BE mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0071E1C2 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 0071E1C6 mov [esp+0x24], ebp
    c.eax = c.esp + 0x34u;  // 0071E1CA lea eax, [esp+0x34]
    Push(c, c.eax);  // 0071E1CE push eax
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0071E1CF mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x006EF810, 0x0071E1D9);  // 0071E1D4 call 0x006EF810
    c.esp = c.esp + 0x4u;  // 0071E1D9 add esp, 0x04
    Push(c, c.eax);  // 0071E1DC push eax
    c.ecx = c.esp + 0x2Cu;  // 0071E1DD lea ecx, [esp+0x2C]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 0071E1E1 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0045C270, 0x0071E1EB);  // 0071E1E6 call 0x0045C270
    c.eax = R32(c.esp + 0x34u);  // 0071E1EB mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071E1F1 mov byte ptr [esp+0x48], 0x01
    if (ua != ub) {  // 0071E1F6 jz 0x0071E201
        Push(c, c.eax);  // 0071E1F8 push eax
        CallAt(c, 0x002F5E10, 0x0071E1FE);  // 0071E1F9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0071E1FE add esp, 0x04
    }
    c.ebx = R32(c.esp + 0x30u);  // 0071E201 mov ebx, [esp+0x30]
    c.esi = c.ebx - 0x1u;  // 0071E205 lea esi, [ebx-0x01]
    ua = c.esi; ub = c.ebx;
    c.edi = 0x32304Cu;  // 0071E20A mov edi, 0x32304C
    if (ua >= ub) {  // 0071E20F jb 0x0071E226
        c.edx = c.esi + 0x4u;  // 0071E211 lea edx, [esi+0x04]
        Push(c, c.edx);  // 0071E214 push edx
        c.eax = c.esi + 0x1u;  // 0071E215 lea eax, [esi+0x01]
        Push(c, c.eax);  // 0071E218 push eax
        c.ecx = c.esp + 0x30u;  // 0071E219 lea ecx, [esp+0x30]
        CallAt(c, 0x00015A90, 0x0071E222);  // 0071E21D call 0x00015A90
        c.ebx = R32(c.esp + 0x30u);  // 0071E222 mov ebx, [esp+0x30]
    }
    c.ecx = R32(c.esp + 0x28u);  // 0071E226 mov ecx, [esp+0x28]
    c.edx = R32(c.ecx + c.esi * 4);  // 0071E22A mov edx, [ecx+esi*4]
    Push(c, c.edi);  // 0071E22D push edi
    Push(c, c.ecx);  // 0071E22E push ecx
    c.esi = c.ecx + c.esi * 4;  // 0071E22F lea esi, [ecx+esi*4]
    c.eax = c.esp;  // 0071E232 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E234 mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0071E238 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0071E23F);  // 0071E23A call 0x0011E570
    c.eax = 0u;  // 0071E23F xor eax, eax
    c.esp = c.esp + 0x8u;  // 0071E241 add esp, 0x08
    c.esi = 0u;  // 0071E244 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0071E248 setnle al
    if (c.eax == c.ebp) goto loc_0071E2C0;  // 0071E24D jz 0x0071E2C0
loc_0071E250:
    if (c.esi < c.ebx) {  // 0071E252 jnb 0x0071E25D
        c.eax = R32(c.esp + 0x28u);  // 0071E254 mov eax, [esp+0x28]
        c.eax = c.eax + c.esi * 4;  // 0071E258 lea eax, [eax+esi*4]
        goto loc_0071E279;  // 0071E25B jmp 0x0071E279
    }
    c.eax = c.esi + 0x1u;  // 0071E25D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 0071E260 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 0071E263 push ecx
    Push(c, c.eax);  // 0071E264 push eax
    c.ecx = c.esp + 0x30u;  // 0071E265 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x0071E26E);  // 0071E269 call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 0071E26E mov edx, [esp+0x28]
    c.ebx = R32(c.esp + 0x30u);  // 0071E272 mov ebx, [esp+0x30]
    c.eax = c.edx + c.esi * 4;  // 0071E276 lea eax, [edx+esi*4]
loc_0071E279:
    c.edi = R32(c.eax);  // 0071E279 mov edi, [eax]
    Push(c, 0x10u);  // 0071E27B push 0x10
    CallAt(c, R32(0x922928u), 0x0071E283);  // 0071E27D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071E283 add esp, 0x04
    if (c.eax != c.ebp) {  // 0071E288 jz 0x0071E2A3
        W32(c.eax, 0x7F4B00u);  // 0071E28A mov dword ptr [eax], 0x7F4B00
        W32(c.eax + 0x4u, 0x70F2C0u);  // 0071E290 mov dword ptr [eax+0x04], 0x70F2C0
        W32(c.eax + 0x8u, c.edi);  // 0071E297 mov [eax+0x08], edi
        W32(c.eax + 0xCu, 0xA72CC8C6u);  // 0071E29A mov dword ptr [eax+0x0C], 0xA72CC8C6
        goto loc_0071E2A5;  // 0071E2A1 jmp 0x0071E2A5
    }
    c.eax = 0u;  // 0071E2A3 xor eax, eax
loc_0071E2A5:
    Push(c, c.ebp);  // 0071E2A5 push ebp
    Push(c, c.eax);  // 0071E2A6 push eax
    Push(c, c.edi);  // 0071E2A7 push edi
    Push(c, c.ebp);  // 0071E2A8 push ebp
    Push(c, c.ebp);  // 0071E2A9 push ebp
    Push(c, c.ebp);  // 0071E2AA push ebp
    CallAt(c, R32(0x92216Cu), 0x0071E2B1);  // 0071E2AB call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0071E2B1 add esp, 0x18
    c.esi = c.esi + 1u;  // 0071E2B4 inc esi
    c.eax = 0u;  // 0071E2B5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ebx)) ? 1u : 0u);  // 0071E2B9 setl al
    if (c.eax != c.ebp) goto loc_0071E250;  // 0071E2BE jnz 0x0071E250
loc_0071E2C0:
    Push(c, 0x81C8C8u);  // 0071E2C0 push 0x81C8C8
    c.ecx = c.esp + 0x18u;  // 0071E2C5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071E2CE);  // 0071E2C9 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071E2CE mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 0071E2D3 mov eax, [eax+0xA78]
    Push(c, c.ebp);  // 0071E2D9 push ebp
    Push(c, 0xC569A492u);  // 0071E2DA push 0xC569A492
    c.ecx = c.esp + 0x1Cu;  // 0071E2DF lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0071E2E3 push ecx
    Push(c, c.eax);  // 0071E2E4 push eax
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 0071E2E5 mov byte ptr [esp+0x58], 0x03
    CallAt(c, R32(0x92220Cu), 0x0071E2F0);  // 0071E2EA call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0071E2F0 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0071E2F3 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071E2F7 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0071E301);  // 0071E2FC call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0071E301 mov edx, [0x00921FDC]
    c.eax = 0xC569A492u;  // 0071E307 mov eax, 0xC569A492
    Push(c, c.eax);  // 0071E30C push eax
    Push(c, c.ecx);  // 0071E30D push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 0071E30E mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0071E314 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E316 mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0071E31A mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0071E321);  // 0071E31C call 0x0011E570
    c.edx = R32(0x921FDCu);  // 0071E321 mov edx, [0x00921FDC]
    c.eax = c.esp + 0x3Cu;  // 0071E327 lea eax, [esp+0x3C]
    Push(c, c.eax);  // 0071E32B push eax
    W8(c.edx + 0x93Cu, uint8_t(0x1u));  // 0071E32C mov byte ptr [edx+0x93C], 0x01
    CallAt(c, 0x006EFAE0, 0x0071E338);  // 0071E333 call 0x006EFAE0
    c.esp = c.esp + 0xCu;  // 0071E338 add esp, 0x0C
    Push(c, c.eax);  // 0071E33B push eax
    c.ecx = c.esp + 0x20u;  // 0071E33C lea ecx, [esp+0x20]
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 0071E340 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0045C270, 0x0071E34A);  // 0071E345 call 0x0045C270
    c.eax = R32(c.esp + 0x34u);  // 0071E34A mov eax, [esp+0x34]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071E350 mov byte ptr [esp+0x48], 0x01
    if (ua != ub) {  // 0071E355 jz 0x0071E360
        Push(c, c.eax);  // 0071E357 push eax
        CallAt(c, 0x002F5E10, 0x0071E35D);  // 0071E358 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0071E35D add esp, 0x04
    }
    Push(c, 0x81C8ACu);  // 0071E360 push 0x81C8AC
    c.ecx = c.esp + 0x18u;  // 0071E365 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071E36E);  // 0071E369 call 0x0011EB50
    c.ecx = R32(0x921FDCu);  // 0071E36E mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0x9FCu);  // 0071E374 mov eax, [ecx+0x9FC]
    Push(c, c.ebp);  // 0071E37A push ebp
    Push(c, c.ebp);  // 0071E37B push ebp
    c.edx = c.esp + 0x1Cu;  // 0071E37C lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0071E380 push edx
    Push(c, c.eax);  // 0071E381 push eax
    W8(c.esp + 0x58u, uint8_t(0x5u));  // 0071E382 mov byte ptr [esp+0x58], 0x05
    CallAt(c, R32(0x92220Cu), 0x0071E38D);  // 0071E387 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0071E38D add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 0071E390 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071E394 mov byte ptr [esp+0x48], 0x01
    CallAt(c, 0x0011D640, 0x0071E39E);  // 0071E399 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0071E39E mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0071E3A5 jz 0x0071E3AC
        c.esi = c.eax + 0x4u;  // 0071E3A7 lea esi, [eax+0x04]
        goto loc_0071E3AE;  // 0071E3AA jmp 0x0071E3AE
    }
    c.esi = 0u;  // 0071E3AC xor esi, esi
loc_0071E3AE:
    c.eax = c.esp + 0x18u;  // 0071E3AE lea eax, [esp+0x18]
    Push(c, 0x81C88Cu);  // 0071E3B2 push 0x81C88C
    Push(c, c.eax);  // 0071E3B7 push eax
    CallAt(c, 0x0011D890, 0x0071E3BD);  // 0071E3B8 call 0x0011D890
    c.eax = R32(c.eax);  // 0071E3BD mov eax, [eax]
    c.ecx = R32(c.esi);  // 0071E3BF mov ecx, [esi]
    Push(c, c.eax);  // 0071E3C1 push eax
    Push(c, c.ecx);  // 0071E3C2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0071E3C9);  // 0071E3C3 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0071E3C9 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 0071E3CE add esp, 0x10
    if (c.eax != c.ebp) {  // 0071E3D3 jz 0x0071E3DA
        c.ecx = c.eax + 0x4u;  // 0071E3D5 lea ecx, [eax+0x04]
        goto loc_0071E3DC;  // 0071E3D8 jmp 0x0071E3DC
    }
    c.ecx = 0u;  // 0071E3DA xor ecx, ecx
loc_0071E3DC:
    c.edx = c.esp + 0x18u;  // 0071E3DC lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071E3E0 push edx
    c.eax = c.esp + 0x2Cu;  // 0071E3E1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0071E3E5 push eax
    Push(c, c.ecx);  // 0071E3E6 push ecx
    c.ecx = R32(c.ecx);  // 0071E3E7 mov ecx, [ecx]
    c.eax = c.esp;  // 0071E3E9 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E3EB mov [esp+0x20], esp
    Push(c, 0x6F2720u);  // 0071E3EF push 0x6F2720
    Push(c, c.ebp);  // 0071E3F4 push ebp
    Push(c, c.ebp);  // 0071E3F5 push ebp
    Push(c, c.ebp);  // 0071E3F6 push ebp
    Push(c, c.ebp);  // 0071E3F7 push ebp
    W32(c.esp + 0x38u, 0xAu);  // 0071E3F8 mov dword ptr [esp+0x38], 0x0A
    W32(c.eax, c.ecx);  // 0071E400 mov [eax], ecx
    CallAt(c, 0x0045E0C0, 0x0071E407);  // 0071E402 call 0x0045E0C0
    c.eax = R32(0x921FDCu);  // 0071E407 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0071E40C add esp, 0x20
    if (c.eax != c.ebp) {  // 0071E411 jz 0x0071E418
        c.ecx = c.eax + 0x4u;  // 0071E413 lea ecx, [eax+0x04]
        goto loc_0071E41A;  // 0071E416 jmp 0x0071E41A
    }
    c.ecx = 0u;  // 0071E418 xor ecx, ecx
loc_0071E41A:
    LoadSS(c, 0, R32(0x83EC18u));  // 0071E41A movss xmm0, dword ptr [0x0083EC18]
    c.edx = c.esp + 0x18u;  // 0071E422 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071E426 push edx
    c.eax = c.esp + 0x20u;  // 0071E427 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071E42B push eax
    Push(c, c.ecx);  // 0071E42C push ecx
    c.ecx = R32(c.ecx);  // 0071E42D mov ecx, [ecx]
    c.eax = c.esp;  // 0071E42F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E431 mov [esp+0x20], esp
    Push(c, 0x6F27B0u);  // 0071E435 push 0x6F27B0
    Push(c, c.ebp);  // 0071E43A push ebp
    Push(c, c.ebp);  // 0071E43B push ebp
    Push(c, c.ebp);  // 0071E43C push ebp
    Push(c, c.ebp);  // 0071E43D push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071E43E movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 0071E444 mov [eax], ecx
    CallAt(c, 0x0073C130, 0x0071E44B);  // 0071E446 call 0x0073C130
    c.eax = R32(0x921FDCu);  // 0071E44B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0071E450 add esp, 0x20
    if (c.eax != c.ebp) {  // 0071E455 jz 0x0071E45C
        c.ecx = c.eax + 0x4u;  // 0071E457 lea ecx, [eax+0x04]
        goto loc_0071E45E;  // 0071E45A jmp 0x0071E45E
    }
    c.ecx = 0u;  // 0071E45C xor ecx, ecx
loc_0071E45E:
    LoadSS(c, 0, R32(0x83EB94u));  // 0071E45E movss xmm0, dword ptr [0x0083EB94]
    c.edx = c.esp + 0x18u;  // 0071E466 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0071E46A push edx
    c.eax = c.esp + 0x2Cu;  // 0071E46B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 0071E46F push eax
    Push(c, c.ecx);  // 0071E470 push ecx
    c.ecx = R32(c.ecx);  // 0071E471 mov ecx, [ecx]
    c.eax = c.esp;  // 0071E473 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E475 mov [esp+0x20], esp
    Push(c, 0x6F27B0u);  // 0071E479 push 0x6F27B0
    Push(c, c.ebp);  // 0071E47E push ebp
    Push(c, c.ebp);  // 0071E47F push ebp
    Push(c, c.ebp);  // 0071E480 push ebp
    Push(c, c.ebp);  // 0071E481 push ebp
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0071E482 movss [esp+0x38], xmm0
    W32(c.eax, c.ecx);  // 0071E488 mov [eax], ecx
    CallAt(c, 0x0073C130, 0x0071E48F);  // 0071E48A call 0x0073C130
    c.eax = R32(0x921FDCu);  // 0071E48F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0071E494 add esp, 0x20
    if (c.eax != c.ebp) {  // 0071E499 jz 0x0071E4A0
        c.ecx = c.eax + 0x4u;  // 0071E49B lea ecx, [eax+0x04]
        goto loc_0071E4A2;  // 0071E49E jmp 0x0071E4A2
    }
    c.ecx = 0u;  // 0071E4A0 xor ecx, ecx
loc_0071E4A2:
    c.edx = c.esp + 0x13u;  // 0071E4A2 lea edx, [esp+0x13]
    Push(c, c.edx);  // 0071E4A6 push edx
    c.eax = c.esp + 0x20u;  // 0071E4A7 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071E4AB push eax
    Push(c, c.ecx);  // 0071E4AC push ecx
    c.ecx = R32(c.ecx);  // 0071E4AD mov ecx, [ecx]
    c.eax = c.esp;  // 0071E4AF mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0071E4B1 mov [esp+0x24], esp
    Push(c, 0x6F2690u);  // 0071E4B5 push 0x6F2690
    Push(c, c.ebp);  // 0071E4BA push ebp
    Push(c, c.ebp);  // 0071E4BB push ebp
    Push(c, c.ebp);  // 0071E4BC push ebp
    Push(c, c.ebp);  // 0071E4BD push ebp
    W8(c.esp + 0x33u, uint8_t(0x0u));  // 0071E4BE mov byte ptr [esp+0x33], 0x00
    W32(c.eax, c.ecx);  // 0071E4C3 mov [eax], ecx
    CallAt(c, 0x0073BF80, 0x0071E4CA);  // 0071E4C5 call 0x0073BF80
    c.eax = R32(0x921FDCu);  // 0071E4CA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 0071E4CF add esp, 0x20
    if (c.eax != c.ebp) {  // 0071E4D4 jz 0x0071E4DB
        c.esi = c.eax + 0x4u;  // 0071E4D6 lea esi, [eax+0x04]
        goto loc_0071E4DD;  // 0071E4D9 jmp 0x0071E4DD
    }
    c.esi = 0u;  // 0071E4DB xor esi, esi
loc_0071E4DD:
    LoadSS(c, 0, R32(0x83EBA8u));  // 0071E4DD movss xmm0, dword ptr [0x0083EBA8]
    Push(c, c.ecx);  // 0071E4E5 push ecx
    c.eax = c.esp;  // 0071E4E6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071E4E8 mov [esp+0x1C], esp
    Push(c, c.ecx);  // 0071E4EC push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0071E4ED movss [eax], xmm0
    c.eax = c.esp;  // 0071E4F1 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E4F3 mov [esp+0x20], esp
    W8(c.eax, uint8_t(0x0u));  // 0071E4F7 mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 0071E4FA mov edx, [0x00922EBC]
    Push(c, c.edx);  // 0071E500 push edx
    Push(c, c.ecx);  // 0071E501 push ecx
    c.ecx = c.esp;  // 0071E502 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0071E504 mov [esp+0x28], esp
    Push(c, 0x81B188u);  // 0071E508 push 0x81B188
    CallAt(c, 0x0011EB50, 0x0071E512);  // 0071E50D call 0x0011EB50
    Push(c, c.ecx);  // 0071E512 push ecx
    c.ecx = c.esp;  // 0071E513 mov ecx, esp
    W32(c.esp + 0x28u, c.esp);  // 0071E515 mov [esp+0x28], esp
    Push(c, 0x922E90u);  // 0071E519 push 0x922E90
    W8(c.esp + 0x60u, uint8_t(0x6u));  // 0071E51E mov byte ptr [esp+0x60], 0x06
    CallAt(c, 0x0011D5E0, 0x0071E528);  // 0071E523 call 0x0011D5E0
    Push(c, c.ecx);  // 0071E528 push ecx
    c.ecx = R32(c.esi);  // 0071E529 mov ecx, [esi]
    c.eax = c.esp;  // 0071E52B mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0071E52D mov [esp+0x30], esp
    W32(c.eax, c.ecx);  // 0071E531 mov [eax], ecx
    W8(c.esp + 0x60u, uint8_t(0x1u));  // 0071E533 mov byte ptr [esp+0x60], 0x01
    CallAt(c, 0x006F5BD0, 0x0071E53D);  // 0071E538 call 0x006F5BD0
    c.edx = R32(0x921FDCu);  // 0071E53D mov edx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071E543 add esp, 0x18
    W8(c.edx + 0x92Cu, uint8_t(0x1u));  // 0071E546 mov byte ptr [edx+0x92C], 0x01
    W32(c.esp + 0x34u, c.ebp);  // 0071E54D mov [esp+0x34], ebp
    W32(c.esp + 0x38u, c.ebp);  // 0071E551 mov [esp+0x38], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 0071E555 mov [esp+0x3C], ebp
    Push(c, 0x82DDA8u);  // 0071E559 push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0071E55E lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 0071E562 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, 0x0011EB50, 0x0071E56C);  // 0071E567 call 0x0011EB50
    SetLow8(c.ebx, 0x8u);  // 0071E56C mov bl, 0x08
    Push(c, 0x81C870u);  // 0071E56E push 0x81C870
    c.ecx = c.esp + 0x18u;  // 0071E573 lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 0071E577 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011EB50, 0x0071E580);  // 0071E57B call 0x0011EB50
    Push(c, c.ebp);  // 0071E580 push ebp
    Push(c, c.ebp);  // 0071E581 push ebp
    c.eax = c.esp + 0x20u;  // 0071E582 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0071E586 push eax
    c.ecx = c.esp + 0x20u;  // 0071E587 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071E58B push ecx
    W8(c.esp + 0x58u, uint8_t(0x9u));  // 0071E58C mov byte ptr [esp+0x58], 0x09
    CallAt(c, R32(0x9221CCu), 0x0071E597);  // 0071E591 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0071E597 add esp, 0x10
    c.esi = c.eax;  // 0071E59A mov esi, eax
    Push(c, 0x4u);  // 0071E59C push 0x04
    Push(c, 0x1u);  // 0071E5A1 push 0x01
    c.ecx = c.esp + 0x3Cu;  // 0071E5A3 lea ecx, [esp+0x3C]
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebp;  // 0071E5A7 cmovz esi, ebp (flags of 0071E59E cmp esi, 0xFFFFFFFF)
    CallAt(c, 0x0045D480, 0x0071E5AF);  // 0071E5AA call 0x0045D480
    c.edi = R32(c.esp + 0x34u);  // 0071E5AF mov edi, [esp+0x34]
    c.ecx = c.esp + 0x14u;  // 0071E5B3 lea ecx, [esp+0x14]
    W32(c.edi, c.esi);  // 0071E5B7 mov [edi], esi
    W8(c.esp + 0x48u, uint8_t((c.ebx & 0xFF)));  // 0071E5B9 mov byte ptr [esp+0x48], bl
    CallAt(c, 0x0011D640, 0x0071E5C2);  // 0071E5BD call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0071E5C2 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0071E5C6 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D640, 0x0071E5D0);  // 0071E5CB call 0x0011D640
    Push(c, 0x82DDA8u);  // 0071E5D0 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0071E5D5 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0071E5DE);  // 0071E5D9 call 0x0011EB50
    Push(c, 0x81C854u);  // 0071E5DE push 0x81C854
    c.ecx = c.esp + 0x1Cu;  // 0071E5E3 lea ecx, [esp+0x1C]
    W8(c.esp + 0x4Cu, uint8_t(0xAu));  // 0071E5E7 mov byte ptr [esp+0x4C], 0x0A
    CallAt(c, 0x0011EB50, 0x0071E5F1);  // 0071E5EC call 0x0011EB50
    Push(c, c.ebp);  // 0071E5F1 push ebp
    Push(c, c.ebp);  // 0071E5F2 push ebp
    c.edx = c.esp + 0x1Cu;  // 0071E5F3 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0071E5F7 push edx
    c.eax = c.esp + 0x24u;  // 0071E5F8 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0071E5FC push eax
    W8(c.esp + 0x58u, uint8_t(0xBu));  // 0071E5FD mov byte ptr [esp+0x58], 0x0B
    CallAt(c, R32(0x9221CCu), 0x0071E608);  // 0071E602 call [0x009221CC]
    c.esi = c.eax;  // 0071E608 mov esi, eax
    c.eax = R32(c.esp + 0x4Cu);  // 0071E60A mov eax, [esp+0x4C]
    c.esp = c.esp + 0x10u;  // 0071E60E add esp, 0x10
    if (c.esi == 0xFFFFFFFFu) c.esi = c.ebp;  // 0071E614 cmovz esi, ebp (flags of 0071E611 cmp esi, 0xFFFFFFFF)
    if (c.eax > 0x1u) {  // 0071E61A jbe 0x0071E621
        c.eax = c.edi + 0x4u;  // 0071E61C lea eax, [edi+0x04]
        goto loc_0071E635;  // 0071E61F jmp 0x0071E635
    }
    Push(c, 0x5u);  // 0071E621 push 0x05
    Push(c, 0x2u);  // 0071E623 push 0x02
    c.ecx = c.esp + 0x3Cu;  // 0071E625 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045D480, 0x0071E62E);  // 0071E629 call 0x0045D480
    c.eax = R32(c.esp + 0x34u);  // 0071E62E mov eax, [esp+0x34]
    c.eax = c.eax + 0x4u;  // 0071E632 add eax, 0x04
loc_0071E635:
    c.ecx = c.esp + 0x18u;  // 0071E635 lea ecx, [esp+0x18]
    W32(c.eax, c.esi);  // 0071E639 mov [eax], esi
    W8(c.esp + 0x48u, uint8_t(0xAu));  // 0071E63B mov byte ptr [esp+0x48], 0x0A
    CallAt(c, 0x0011D640, 0x0071E645);  // 0071E640 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0071E645 lea ecx, [esp+0x14]
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0071E649 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D640, 0x0071E653);  // 0071E64E call 0x0011D640
    c.ebx = R32(c.esp + 0x24u);  // 0071E653 mov ebx, [esp+0x24]
    c.eax = 0u;  // 0071E657 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > int32_t(c.ebp)) ? 1u : 0u);  // 0071E65B setnle al
    if (c.eax == c.ebp) goto loc_0071E6E2;  // 0071E660 jz 0x0071E6E2
    c.edi = 0u;  // 0071E666 xor edi, edi
    c.esi = 0x1u;  // 0071E668 mov esi, 0x01
    c.ecx = c.ecx;  // 0071E66D lea ecx, [ecx]
loc_0071E670:
    c.ecx = R32(c.esp + 0x3Cu);  // 0071E670 mov ecx, [esp+0x3C]
    c.eax = c.esi - 0x1u;  // 0071E674 lea eax, [esi-0x01]
    if (c.eax < c.ecx) {  // 0071E679 jnb 0x0071E684
        c.ecx = R32(c.esp + 0x34u);  // 0071E67B mov ecx, [esp+0x34]
        c.ebp = c.edi + c.ecx * 1;  // 0071E67F lea ebp, [edi+ecx*1]
        goto loc_0071E699;  // 0071E682 jmp 0x0071E699
    }
    c.edx = c.esi + 0x3u;  // 0071E684 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0071E687 push edx
    Push(c, c.esi);  // 0071E688 push esi
    c.ecx = c.esp + 0x3Cu;  // 0071E689 lea ecx, [esp+0x3C]
    CallAt(c, 0x0045D480, 0x0071E692);  // 0071E68D call 0x0045D480
    c.eax = R32(c.esp + 0x34u);  // 0071E692 mov eax, [esp+0x34]
    c.ebp = c.edi + c.eax * 1;  // 0071E696 lea ebp, [edi+eax*1]
loc_0071E699:
    c.eax = c.esi - 0x1u;  // 0071E699 lea eax, [esi-0x01]
    if (c.eax < c.ebx) {  // 0071E69E jnb 0x0071E6A9
        c.ecx = R32(c.esp + 0x1Cu);  // 0071E6A0 mov ecx, [esp+0x1C]
        c.eax = c.edi + c.ecx * 1;  // 0071E6A4 lea eax, [edi+ecx*1]
        goto loc_0071E6C1;  // 0071E6A7 jmp 0x0071E6C1
    }
    c.edx = c.esi + 0x3u;  // 0071E6A9 lea edx, [esi+0x03]
    Push(c, c.edx);  // 0071E6AC push edx
    Push(c, c.esi);  // 0071E6AD push esi
    c.ecx = c.esp + 0x24u;  // 0071E6AE lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x0071E6B7);  // 0071E6B2 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 0071E6B7 mov eax, [esp+0x1C]
    c.ebx = R32(c.esp + 0x24u);  // 0071E6BB mov ebx, [esp+0x24]
    c.eax = c.eax + c.edi;  // 0071E6BF add eax, edi
loc_0071E6C1:
    c.eax = R32(c.eax);  // 0071E6C1 mov eax, [eax]
    Push(c, c.ebp);  // 0071E6C3 push ebp
    Push(c, c.eax);  // 0071E6C4 push eax
    CallAt(c, R32(0x922688u), 0x0071E6CB);  // 0071E6C5 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0071E6CB add esp, 0x08
    c.esi = c.esi + 1u;  // 0071E6CE inc esi
    c.eax = 0u;  // 0071E6CF xor eax, eax
    c.edi = c.edi + 0x4u;  // 0071E6D1 add edi, 0x04
    c.ecx = c.esi - 0x1u;  // 0071E6D4 lea ecx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.ecx) < int32_t(c.ebx)) ? 1u : 0u);  // 0071E6D9 setl al
    if (c.eax != 0) goto loc_0071E670;  // 0071E6DE jnz 0x0071E670
    c.ebp = 0u;  // 0071E6E0 xor ebp, ebp
loc_0071E6E2:
    c.esi = c.ebx - 0x1u;  // 0071E6E2 lea esi, [ebx-0x01]
    ua = c.esi; ub = c.ebx;
    c.edi = 0x32304Cu;  // 0071E6E7 mov edi, 0x32304C
    if (ua >= ub) {  // 0071E6EC jb 0x0071E6FF
        c.eax = c.esi + 0x4u;  // 0071E6EE lea eax, [esi+0x04]
        Push(c, c.eax);  // 0071E6F1 push eax
        c.ecx = c.esi + 0x1u;  // 0071E6F2 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 0071E6F5 push ecx
        c.ecx = c.esp + 0x24u;  // 0071E6F6 lea ecx, [esp+0x24]
        CallAt(c, 0x00015A90, 0x0071E6FF);  // 0071E6FA call 0x00015A90
    }
    c.edx = R32(c.esp + 0x1Cu);  // 0071E6FF mov edx, [esp+0x1C]
    Push(c, c.edi);  // 0071E703 push edi
    Push(c, c.ecx);  // 0071E704 push ecx
    c.ecx = R32(c.edx + c.esi * 4);  // 0071E705 mov ecx, [edx+esi*4]
    c.esi = c.edx + c.esi * 4;  // 0071E708 lea esi, [edx+esi*4]
    c.eax = c.esp;  // 0071E70B mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0071E70D mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 0071E711 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0071E718);  // 0071E713 call 0x0011E570
    c.edx = c.esp + 0x20u;  // 0071E718 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0071E71C push edx
    CallAt(c, 0x006E84F0, 0x0071E722);  // 0071E71D call 0x006E84F0
    c.ebx = R32(c.eax);  // 0071E722 mov ebx, [eax]
    c.eax = R32(0x921FDCu);  // 0071E724 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0071E729 add esp, 0x0C
    if (c.eax != c.ebp) {  // 0071E72E jz 0x0071E735
        c.eax = c.eax + 0x4u;  // 0071E730 add eax, 0x04
        goto loc_0071E737;  // 0071E733 jmp 0x0071E737
    }
    c.eax = 0u;  // 0071E735 xor eax, eax
loc_0071E737:
    c.edi = R32(c.eax);  // 0071E737 mov edi, [eax]
    Push(c, 0x1Cu);  // 0071E739 push 0x1C
    CallAt(c, R32(0x922928u), 0x0071E741);  // 0071E73B call [0x00922928]
    c.esi = c.eax;  // 0071E741 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0071E743 add esp, 0x04
    W32(c.esp + 0x18u, c.esi);  // 0071E746 mov [esp+0x18], esi
    if (c.esi != c.ebp) {  // 0071E74C jz 0x0071E781
        W32(c.esi, 0x7F5F90u);  // 0071E74E mov dword ptr [esi], 0x7F5F90
        W32(c.esi + 0x4u, 0x6F2720u);  // 0071E754 mov dword ptr [esi+0x04], 0x6F2720
        c.ecx = c.esi + 0xCu;  // 0071E75B lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edi);  // 0071E75E mov [esi+0x08], edi
        c.eax = c.esp + 0x1Cu;  // 0071E761 lea eax, [esp+0x1C]
        Push(c, c.eax);  // 0071E765 push eax
        W8(c.esp + 0x4Cu, uint8_t(0xDu));  // 0071E766 mov byte ptr [esp+0x4C], 0x0D
        W32(c.ecx, c.ebp);  // 0071E76B mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebp);  // 0071E76D mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebp);  // 0071E770 mov [ecx+0x08], ebp
        CallAt(c, 0x0045C270, 0x0071E778);  // 0071E773 call 0x0045C270
        W32(c.esi + 0x18u, 0x19u);  // 0071E778 mov dword ptr [esi+0x18], 0x19
        goto loc_0071E783;  // 0071E77F jmp 0x0071E783
    }
    c.esi = 0u;  // 0071E781 xor esi, esi
loc_0071E783:
    Push(c, c.ebp);  // 0071E783 push ebp
    Push(c, c.esi);  // 0071E784 push esi
    Push(c, c.edi);  // 0071E785 push edi
    Push(c, c.ebp);  // 0071E786 push ebp
    Push(c, c.ebp);  // 0071E787 push ebp
    Push(c, c.ebp);  // 0071E788 push ebp
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 0071E789 mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x92216Cu), 0x0071E794);  // 0071E78E call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071E794 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071E799 add esp, 0x18
    if (c.eax != c.ebp) {  // 0071E79E jz 0x0071E7A5
        c.eax = c.eax + 0x4u;  // 0071E7A0 add eax, 0x04
        goto loc_0071E7A7;  // 0071E7A3 jmp 0x0071E7A7
    }
    c.eax = 0u;  // 0071E7A5 xor eax, eax
loc_0071E7A7:
    LoadSS(c, 0, R32(0x83EB94u));  // 0071E7A7 movss xmm0, dword ptr [0x0083EB94]
    c.edi = R32(c.eax);  // 0071E7AF mov edi, [eax]
    Push(c, 0x1Cu);  // 0071E7B1 push 0x1C
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0071E7B3 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0071E7BF);  // 0071E7B9 call [0x00922928]
    c.esi = c.eax;  // 0071E7BF mov esi, eax
    c.esp = c.esp + 0x4u;  // 0071E7C1 add esp, 0x04
    W32(c.esp + 0x14u, c.esi);  // 0071E7C4 mov [esp+0x14], esi
    if (c.esi != c.ebp) {  // 0071E7CA jz 0x0071E7FF
        W32(c.esi, 0x81B124u);  // 0071E7CC mov dword ptr [esi], 0x81B124
        W32(c.esi + 0x4u, 0x6F27B0u);  // 0071E7D2 mov dword ptr [esi+0x04], 0x6F27B0
        c.ecx = c.esi + 0xCu;  // 0071E7D9 lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edi);  // 0071E7DC mov [esi+0x08], edi
        c.edx = c.esp + 0x1Cu;  // 0071E7DF lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0071E7E3 push edx
        W8(c.esp + 0x4Cu, uint8_t(0xFu));  // 0071E7E4 mov byte ptr [esp+0x4C], 0x0F
        W32(c.ecx, c.ebp);  // 0071E7E9 mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebp);  // 0071E7EB mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebp);  // 0071E7EE mov [ecx+0x08], ebp
        CallAt(c, 0x0045C270, 0x0071E7F6);  // 0071E7F1 call 0x0045C270
        c.eax = R32(c.esp + 0x18u);  // 0071E7F6 mov eax, [esp+0x18]
        W32(c.esi + 0x18u, c.eax);  // 0071E7FA mov [esi+0x18], eax
        goto loc_0071E801;  // 0071E7FD jmp 0x0071E801
    }
    c.esi = 0u;  // 0071E7FF xor esi, esi
loc_0071E801:
    Push(c, c.ebp);  // 0071E801 push ebp
    Push(c, c.esi);  // 0071E802 push esi
    Push(c, c.edi);  // 0071E803 push edi
    Push(c, c.ebp);  // 0071E804 push ebp
    Push(c, c.ebp);  // 0071E805 push ebp
    Push(c, c.ebp);  // 0071E806 push ebp
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 0071E807 mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x92216Cu), 0x0071E812);  // 0071E80C call [0x0092216C]
    Push(c, 0x3F733333u);  // 0071E812 push 0x3F733333
    Push(c, c.ebx);  // 0071E817 push ebx
    CallAt(c, R32(0x922C5Cu), 0x0071E81E);  // 0071E818 call [0x00922C5C]
    c.ecx = R32(0x921FDCu);  // 0071E81E mov ecx, [0x00921FDC]
    LoadSS(c, 0, R32(0x7BD0C8u));  // 0071E824 movss xmm0, dword ptr [0x007BD0C8]
    c.edi = R32(c.ecx + 0x950u);  // 0071E82C mov edi, [ecx+0x950]
    Push(c, 0x1Cu);  // 0071E832 push 0x1C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0071E834 movss [esp+0x3C], xmm0
    CallAt(c, R32(0x922928u), 0x0071E840);  // 0071E83A call [0x00922928]
    c.esi = c.eax;  // 0071E840 mov esi, eax
    c.esp = c.esp + 0x24u;  // 0071E842 add esp, 0x24
    W32(c.esp + 0x14u, c.esi);  // 0071E845 mov [esp+0x14], esi
    if (c.esi != c.ebp) {  // 0071E84B jz 0x0071E880
        W32(c.esi, 0x81B124u);  // 0071E84D mov dword ptr [esi], 0x81B124
        W32(c.esi + 0x4u, 0x6F2140u);  // 0071E853 mov dword ptr [esi+0x04], 0x6F2140
        c.ecx = c.esi + 0xCu;  // 0071E85A lea ecx, [esi+0x0C]
        W32(c.esi + 0x8u, c.edi);  // 0071E85D mov [esi+0x08], edi
        c.edx = c.esp + 0x1Cu;  // 0071E860 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 0071E864 push edx
        W8(c.esp + 0x4Cu, uint8_t(0x11u));  // 0071E865 mov byte ptr [esp+0x4C], 0x11
        W32(c.ecx, c.ebp);  // 0071E86A mov [ecx], ebp
        W32(c.ecx + 0x4u, c.ebp);  // 0071E86C mov [ecx+0x04], ebp
        W32(c.ecx + 0x8u, c.ebp);  // 0071E86F mov [ecx+0x08], ebp
        CallAt(c, 0x0045C270, 0x0071E877);  // 0071E872 call 0x0045C270
        c.eax = R32(c.esp + 0x18u);  // 0071E877 mov eax, [esp+0x18]
        W32(c.esi + 0x18u, c.eax);  // 0071E87B mov [esi+0x18], eax
        goto loc_0071E882;  // 0071E87E jmp 0x0071E882
    }
    c.esi = 0u;  // 0071E880 xor esi, esi
loc_0071E882:
    Push(c, c.ebp);  // 0071E882 push ebp
    Push(c, c.esi);  // 0071E883 push esi
    Push(c, c.edi);  // 0071E884 push edi
    Push(c, c.ebp);  // 0071E885 push ebp
    Push(c, c.ebp);  // 0071E886 push ebp
    Push(c, c.ebp);  // 0071E887 push ebp
    W8(c.esp + 0x60u, uint8_t(0x7u));  // 0071E888 mov byte ptr [esp+0x60], 0x07
    CallAt(c, R32(0x92216Cu), 0x0071E893);  // 0071E88D call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0071E893 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0071E898 add esp, 0x18
    if (c.eax != c.ebp) {  // 0071E89D jz 0x0071E8A4
        c.esi = c.eax + 0x4u;  // 0071E89F lea esi, [eax+0x04]
        goto loc_0071E8A6;  // 0071E8A2 jmp 0x0071E8A6
    }
    c.esi = 0u;  // 0071E8A4 xor esi, esi
loc_0071E8A6:
    Push(c, c.ecx);  // 0071E8A6 push ecx
    c.eax = c.esp;  // 0071E8A7 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0071E8A9 mov [esp+0x1C], esp
    W8(c.eax, uint8_t(0x0u));  // 0071E8AD mov byte ptr [eax], 0x00
    c.ecx = R32(0x922EBCu);  // 0071E8B0 mov ecx, [0x00922EBC]
    Push(c, c.ecx);  // 0071E8B6 push ecx
    Push(c, c.ecx);  // 0071E8B7 push ecx
    c.ecx = c.esp;  // 0071E8B8 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071E8BA mov [esp+0x24], esp
    Push(c, 0x81B1C4u);  // 0071E8BE push 0x81B1C4
    CallAt(c, 0x0011EB50, 0x0071E8C8);  // 0071E8C3 call 0x0011EB50
    Push(c, c.ecx);  // 0071E8C8 push ecx
    c.ecx = c.esp;  // 0071E8C9 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 0071E8CB mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0071E8CF push 0x922E90
    W8(c.esp + 0x5Cu, uint8_t(0x12u));  // 0071E8D4 mov byte ptr [esp+0x5C], 0x12
    CallAt(c, 0x0011D5E0, 0x0071E8DE);  // 0071E8D9 call 0x0011D5E0
    c.edx = R32(c.esi);  // 0071E8DE mov edx, [esi]
    Push(c, c.ecx);  // 0071E8E0 push ecx
    c.eax = c.esp;  // 0071E8E1 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0071E8E3 mov [esp+0x2C], esp
    W32(c.eax, c.edx);  // 0071E8E7 mov [eax], edx
    W8(c.esp + 0x5Cu, uint8_t(0x7u));  // 0071E8E9 mov byte ptr [esp+0x5C], 0x07
    CallAt(c, 0x006FA860, 0x0071E8F3);  // 0071E8EE call 0x006FA860
    c.esp = c.esp + 0x14u;  // 0071E8F3 add esp, 0x14
    Push(c, 0x81C838u);  // 0071E8F6 push 0x81C838
    c.ecx = c.esp + 0x1Cu;  // 0071E8FB lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0071E904);  // 0071E8FF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 0071E904 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9FCu);  // 0071E909 mov eax, [eax+0x9FC]
    Push(c, c.ebp);  // 0071E90F push ebp
    Push(c, c.ebp);  // 0071E910 push ebp
    c.ecx = c.esp + 0x20u;  // 0071E911 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0071E915 push ecx
    Push(c, c.eax);  // 0071E916 push eax
    W8(c.esp + 0x58u, uint8_t(0x13u));  // 0071E917 mov byte ptr [esp+0x58], 0x13
    CallAt(c, R32(0x92220Cu), 0x0071E922);  // 0071E91C call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0071E922 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 0071E925 lea ecx, [esp+0x18]
    W8(c.esp + 0x48u, uint8_t(0x7u));  // 0071E929 mov byte ptr [esp+0x48], 0x07
    CallAt(c, 0x0011D640, 0x0071E933);  // 0071E92E call 0x0011D640
    LoadSS(c, 0, R32(0x83EB24u));  // 0071E933 movss xmm0, dword ptr [0x0083EB24]
    Push(c, 0x14u);  // 0071E93B push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0071E93D movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0071E949);  // 0071E943 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0071E949 add esp, 0x04
    if (c.eax != c.ebp) {  // 0071E94E jz 0x0071E96D
        c.edx = R32(c.esp + 0x18u);  // 0071E950 mov edx, [esp+0x18]
        W32(c.eax, 0x7F8FA0u);  // 0071E954 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, 0x6ED1D0u);  // 0071E95A mov dword ptr [eax+0x04], 0x6ED1D0
        W32(c.eax + 0x8u, c.ebx);  // 0071E961 mov [eax+0x08], ebx
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0071E964 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.edx);  // 0071E968 mov [eax+0x10], edx
        goto loc_0071E96F;  // 0071E96B jmp 0x0071E96F
    }
    c.eax = 0u;  // 0071E96D xor eax, eax
loc_0071E96F:
    Push(c, c.ebp);  // 0071E96F push ebp
    Push(c, c.eax);  // 0071E970 push eax
    Push(c, c.ebx);  // 0071E971 push ebx
    Push(c, c.ebp);  // 0071E972 push ebp
    Push(c, c.ebp);  // 0071E973 push ebp
    Push(c, c.ebp);  // 0071E974 push ebp
    CallAt(c, R32(0x92216Cu), 0x0071E97B);  // 0071E975 call [0x0092216C]
    c.eax = R32(c.esp + 0x4Cu);  // 0071E97B mov eax, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 0071E97F add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x1u));  // 0071E984 mov byte ptr [esp+0x48], 0x01
    if (ua != ub) {  // 0071E989 jz 0x0071E994
        Push(c, c.eax);  // 0071E98B push eax
        CallAt(c, 0x002F5E10, 0x0071E991);  // 0071E98C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0071E991 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x1Cu);  // 0071E994 mov eax, [esp+0x1C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x48u, uint8_t(0x0u));  // 0071E99A mov byte ptr [esp+0x48], 0x00
    if (ua != ub) {  // 0071E99F jz 0x0071E9AA
        Push(c, c.eax);  // 0071E9A1 push eax
        CallAt(c, 0x002F5E10, 0x0071E9A7);  // 0071E9A2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0071E9A7 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x28u);  // 0071E9AA mov eax, [esp+0x28]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x48u, 0xFFFFFFFFu);  // 0071E9B0 mov dword ptr [esp+0x48], 0xFFFFFFFF
    if (ua != ub) {  // 0071E9B8 jz 0x0071E9C3
        Push(c, c.eax);  // 0071E9BA push eax
        CallAt(c, 0x002F5E10, 0x0071E9C0);  // 0071E9BB call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0071E9C0 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x40u);  // 0071E9C3 mov ecx, [esp+0x40]
    c.edi = Pop(c);  // 0071E9C7 pop edi
    c.esi = Pop(c);  // 0071E9C8 pop esi
    c.ebp = Pop(c);  // 0071E9C9 pop ebp
    W32(c.fs_base, c.ecx);  // 0071E9CA mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0071E9D1 pop ebx
    c.esp = c.esp + 0x3Cu;  // 0071E9D2 add esp, 0x3C
    return Ret(c);  // 0071E9D5 ret
}

// BroLvl_mons1_PanzerTrigger_WaitLoop_723E8A (00723E8A): a piece of BroLvl_mons1_PanzerTrigger (+0x77A); the texts ss_802, event11_delete, trigger_friendlychain, trigger_once, trigger_multiple, end_mons_loop, event11_axis_hillGroup2, event11_axis_hillGroup1, event11_end, axis, objective 12 complete; calls PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, Scr_Wait, Scr_WaitTill, ScriptString_FromText, BroLvl_mons1_SetGoalNodeByTargetname, BroLvl_mons1_AliveSetGoalEntityLoop, ScriptString_FromRep, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrObj_GetString_B18, ScriptString_Assign, ScriptString_Equals, ScriptString_Copy, BroLvl_mons1_Call, Scr_HashName, Scr_Free; the script interface's 0x9223A0, 0x922928, 0x92216C, 0x922540, 0x922A30, 0x9221C4, 0x922530, 0x9223D0, 0x922210, 0x9221A4; a loop
void BroLvl_mons1_PanzerTrigger_WaitLoop_723E8A(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ebx = c.ebx;  // 00723E8A lea ebx, [ebx]
loc_00723E90:
    LoadSS(c, 0, R32(0x83EF08u));  // 00723E90 movss xmm0, dword ptr [0x0083EF08]
    Push(c, c.ecx);  // 00723E98 push ecx
    c.eax = c.esp;  // 00723E99 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 00723E9B movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 00723E9F mov eax, [0x00921FDC]
    W32(c.esp + 0x18u, c.esp);  // 00723EA4 mov [esp+0x18], esp
    c.esp = c.esp - 0xCu;  // 00723EA8 sub esp, 0x0C
    c.ecx = c.esp;  // 00723EAB mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 00723EAD add eax, 0xA64
    W32(c.esp + 0x24u, c.esp);  // 00723EB2 mov [esp+0x24], esp
    Push(c, c.eax);  // 00723EB6 push eax
    W32(c.ecx, c.ebp);  // 00723EB7 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 00723EB9 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 00723EBC mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x00723EC4);  // 00723EBF call 0x0045C270
    c.ecx = c.esp + 0x58u;  // 00723EC4 lea ecx, [esp+0x58]
    Push(c, c.ecx);  // 00723EC8 push ecx
    CallAt(c, 0x006EB0D0, 0x00723ECE);  // 00723EC9 call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00723ECE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 00723ED0 add esp, 0x14
    if ((c.ecx & 0xFF) == 0) {  // 00723ED5 jnz 0x00723EE6
        Push(c, 0x3E800000u);  // 00723ED7 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x00723EE1);  // 00723EDC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 00723EE1 add esp, 0x04
        goto loc_00723E90;  // 00723EE4 jmp 0x00723E90
    }
    c.edx = R32(0x921FDCu);  // 00723EE6 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 00723EEC mov eax, [edx+0xA78]
    Push(c, c.ebp);  // 00723EF2 push ebp
    Push(c, 0x1u);  // 00723EF3 push 0x01
    Push(c, 0x1u);  // 00723EF5 push 0x01
    Push(c, c.eax);  // 00723EF7 push eax
    CallAt(c, R32(0x9223A0u), 0x00723EFE);  // 00723EF8 call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 00723EFE mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x858u);  // 00723F03 mov eax, [eax+0x858]
    Push(c, c.ebp);  // 00723F09 push ebp
    Push(c, 0x1u);  // 00723F0A push 0x01
    Push(c, 0x1u);  // 00723F0C push 0x01
    Push(c, c.eax);  // 00723F0E push eax
    CallAt(c, R32(0x9223A0u), 0x00723F15);  // 00723F0F call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 00723F15 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x20u;  // 00723F1A add esp, 0x20
    if (c.eax != c.ebp) {  // 00723F1F jz 0x00723F26
        c.eax = c.eax + 0x4u;  // 00723F21 add eax, 0x04
        goto loc_00723F28;  // 00723F24 jmp 0x00723F28
    }
    c.eax = 0u;  // 00723F26 xor eax, eax
loc_00723F28:
    c.esi = R32(c.eax);  // 00723F28 mov esi, [eax]
    Push(c, 0xCu);  // 00723F2A push 0x0C
    CallAt(c, R32(0x922928u), 0x00723F32);  // 00723F2C call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00723F32 add esp, 0x04
    if (c.eax != c.ebp) {  // 00723F37 jz 0x00723F4B
        W32(c.eax, 0x7F5BA0u);  // 00723F39 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x720E60u);  // 00723F3F mov dword ptr [eax+0x04], 0x720E60
        W32(c.eax + 0x8u, c.esi);  // 00723F46 mov [eax+0x08], esi
        goto loc_00723F4D;  // 00723F49 jmp 0x00723F4D
    }
    c.eax = 0u;  // 00723F4B xor eax, eax
loc_00723F4D:
    Push(c, c.ebp);  // 00723F4D push ebp
    Push(c, c.eax);  // 00723F4E push eax
    Push(c, c.esi);  // 00723F4F push esi
    Push(c, c.ebp);  // 00723F50 push ebp
    Push(c, c.ebp);  // 00723F51 push ebp
    Push(c, c.ebp);  // 00723F52 push ebp
    CallAt(c, R32(0x92216Cu), 0x00723F59);  // 00723F53 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00723F59 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00723F5E add esp, 0x18
    if (c.eax != c.ebp) {  // 00723F63 jz 0x00723F6A
        c.eax = c.eax + 0x4u;  // 00723F65 add eax, 0x04
        goto loc_00723F6C;  // 00723F68 jmp 0x00723F6C
    }
    c.eax = 0u;  // 00723F6A xor eax, eax
loc_00723F6C:
    c.esi = R32(c.eax);  // 00723F6C mov esi, [eax]
    Push(c, 0xCu);  // 00723F6E push 0x0C
    CallAt(c, R32(0x922928u), 0x00723F76);  // 00723F70 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00723F76 add esp, 0x04
    if (c.eax != c.ebp) {  // 00723F7B jz 0x00723F8F
        W32(c.eax, 0x7F5BA0u);  // 00723F7D mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D57D0u);  // 00723F83 mov dword ptr [eax+0x04], 0x6D57D0
        W32(c.eax + 0x8u, c.esi);  // 00723F8A mov [eax+0x08], esi
        goto loc_00723F91;  // 00723F8D jmp 0x00723F91
    }
    c.eax = 0u;  // 00723F8F xor eax, eax
loc_00723F91:
    Push(c, c.ebp);  // 00723F91 push ebp
    Push(c, c.eax);  // 00723F92 push eax
    Push(c, c.esi);  // 00723F93 push esi
    Push(c, c.ebp);  // 00723F94 push ebp
    Push(c, c.ebp);  // 00723F95 push ebp
    Push(c, c.ebp);  // 00723F96 push ebp
    CallAt(c, R32(0x92216Cu), 0x00723F9D);  // 00723F97 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00723F9D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00723FA2 add esp, 0x18
    if (c.eax != c.ebp) {  // 00723FA7 jz 0x00723FAE
        c.eax = c.eax + 0x4u;  // 00723FA9 add eax, 0x04
        goto loc_00723FB0;  // 00723FAC jmp 0x00723FB0
    }
    c.eax = 0u;  // 00723FAE xor eax, eax
loc_00723FB0:
    c.esi = R32(c.eax);  // 00723FB0 mov esi, [eax]
    Push(c, 0xCu);  // 00723FB2 push 0x0C
    CallAt(c, R32(0x922928u), 0x00723FBA);  // 00723FB4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00723FBA add esp, 0x04
    if (c.eax != c.ebp) {  // 00723FBF jz 0x00723FD3
        W32(c.eax, 0x7F5BA0u);  // 00723FC1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F8C80u);  // 00723FC7 mov dword ptr [eax+0x04], 0x6F8C80
        W32(c.eax + 0x8u, c.esi);  // 00723FCE mov [eax+0x08], esi
        goto loc_00723FD5;  // 00723FD1 jmp 0x00723FD5
    }
    c.eax = 0u;  // 00723FD3 xor eax, eax
loc_00723FD5:
    Push(c, c.ebp);  // 00723FD5 push ebp
    Push(c, c.eax);  // 00723FD6 push eax
    Push(c, c.esi);  // 00723FD7 push esi
    Push(c, c.ebp);  // 00723FD8 push ebp
    Push(c, c.ebp);  // 00723FD9 push ebp
    Push(c, c.ebp);  // 00723FDA push ebp
    CallAt(c, R32(0x92216Cu), 0x00723FE1);  // 00723FDB call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00723FE1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00723FE6 add esp, 0x18
    if (c.eax != c.ebp) {  // 00723FEB jz 0x00723FF2
        c.eax = c.eax + 0x4u;  // 00723FED add eax, 0x04
        goto loc_00723FF4;  // 00723FF0 jmp 0x00723FF4
    }
    c.eax = 0u;  // 00723FF2 xor eax, eax
loc_00723FF4:
    c.esi = R32(c.eax);  // 00723FF4 mov esi, [eax]
    Push(c, 0xCu);  // 00723FF6 push 0x0C
    CallAt(c, R32(0x922928u), 0x00723FFE);  // 00723FF8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00723FFE add esp, 0x04
    if (c.eax != c.ebp) {  // 00724003 jz 0x00724017
        W32(c.eax, 0x7F5BA0u);  // 00724005 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D5600u);  // 0072400B mov dword ptr [eax+0x04], 0x6D5600
        W32(c.eax + 0x8u, c.esi);  // 00724012 mov [eax+0x08], esi
        goto loc_00724019;  // 00724015 jmp 0x00724019
    }
    c.eax = 0u;  // 00724017 xor eax, eax
loc_00724019:
    Push(c, c.ebp);  // 00724019 push ebp
    Push(c, c.eax);  // 0072401A push eax
    Push(c, c.esi);  // 0072401B push esi
    Push(c, c.ebp);  // 0072401C push ebp
    Push(c, c.ebp);  // 0072401D push ebp
    Push(c, c.ebp);  // 0072401E push ebp
    CallAt(c, R32(0x92216Cu), 0x00724025);  // 0072401F call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 00724025 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072402A add esp, 0x18
    if (c.eax != c.ebp) {  // 0072402F jz 0x00724036
        c.ecx = c.eax + 0x4u;  // 00724031 lea ecx, [eax+0x04]
        goto loc_00724038;  // 00724034 jmp 0x00724038
    }
    c.ecx = 0u;  // 00724036 xor ecx, ecx
loc_00724038:
    c.eax = 0xDEB2EFE3u;  // 00724038 mov eax, 0xDEB2EFE3
    Push(c, c.eax);  // 0072403D push eax
    Push(c, c.ecx);  // 0072403E push ecx
    c.ecx = R32(c.ecx);  // 0072403F mov ecx, [ecx]
    c.eax = c.esp;  // 00724041 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 00724043 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 00724047 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0072404E);  // 00724049 call 0x0011E570
    c.esp = c.esp + 0x4u;  // 0072404E add esp, 0x04
    c.ecx = c.esp;  // 00724051 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00724053 mov [esp+0x4C], esp
    Push(c, 0x81CC38u);  // 00724057 push 0x81CC38
    CallAt(c, 0x0011EB50, 0x00724061);  // 0072405C call 0x0011EB50
    CallAt(c, 0x006D6580, 0x00724066);  // 00724061 call 0x006D6580
    c.edx = R32(0x921FFCu);  // 00724066 mov edx, [0x00921FFC]
    c.eax = c.esp;  // 0072406C mov eax, esp
    W32(c.eax, c.edx);  // 0072406E mov [eax], edx
    c.eax = R32(0x921FDCu);  // 00724070 mov eax, [0x00921FDC]
    c.eax = c.eax + 0xA64u;  // 00724075 add eax, 0xA64
    W32(c.esp + 0x4Cu, c.esp);  // 0072407A mov [esp+0x4C], esp
    Push(c, c.eax);  // 0072407E push eax
    CallAt(c, 0x006ECEF0, 0x00724084);  // 0072407F call 0x006ECEF0
    c.eax = R32(0x921FDCu);  // 00724084 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00724089 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072408E jz 0x00724095
        c.ecx = c.eax + 0x4u;  // 00724090 lea ecx, [eax+0x04]
        goto loc_00724097;  // 00724093 jmp 0x00724097
    }
    c.ecx = 0u;  // 00724095 xor ecx, ecx
loc_00724097:
    c.eax = 0x1C849BD6u;  // 00724097 mov eax, 0x1C849BD6
    Push(c, c.eax);  // 0072409C push eax
    Push(c, c.ecx);  // 0072409D push ecx
    c.ecx = R32(c.ecx);  // 0072409E mov ecx, [ecx]
    c.eax = c.esp;  // 007240A0 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 007240A2 mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 007240A6 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x007240AD);  // 007240A8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007240AD add esp, 0x08
    W32(c.esp + 0x28u, c.ebp);  // 007240B0 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 007240B4 mov [esp+0x2C], ebp
    W32(c.esp + 0x30u, c.ebp);  // 007240B8 mov [esp+0x30], ebp
    Push(c, c.ebp);  // 007240BC push ebp
    c.ecx = c.esp + 0x14u;  // 007240BD lea ecx, [esp+0x14]
    W32(c.esp + 0x40u, 0x2u);  // 007240C1 mov dword ptr [esp+0x40], 0x02
    CallAt(c, 0x0011D5D0, 0x007240CE);  // 007240C9 call 0x0011D5D0
    Push(c, 0x81C2B0u);  // 007240CE push 0x81C2B0
    c.ecx = c.esp + 0x4Cu;  // 007240D3 lea ecx, [esp+0x4C]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 007240D7 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EB50, 0x007240E1);  // 007240DC call 0x0011EB50
    Push(c, c.ebp);  // 007240E1 push ebp
    c.edx = c.esp + 0x2Cu;  // 007240E2 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 007240E6 push edx
    c.eax = 0x93C97595u;  // 007240E7 mov eax, 0x93C97595
    Push(c, c.eax);  // 007240EC push eax
    c.eax = c.esp + 0x54u;  // 007240ED lea eax, [esp+0x54]
    Push(c, c.eax);  // 007240F1 push eax
    W8(c.esp + 0x4Cu, uint8_t(0x4u));  // 007240F2 mov byte ptr [esp+0x4C], 0x04
    CallAt(c, 0x0011F5D0, 0x007240FC);  // 007240F7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007240FC add esp, 0x10
    c.ecx = c.esp + 0x48u;  // 007240FF lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00724103 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x0072410D);  // 00724108 call 0x0011D640
    c.eax = R32(c.esp + 0x30u);  // 0072410D mov eax, [esp+0x30]
    c.ecx = 0u;  // 00724111 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 00724115 setnle cl
    if (c.ecx == c.ebp) goto loc_007241FF;  // 0072411A jz 0x007241FF
    c.edi = 0u;  // 00724120 xor edi, edi
    c.esi = 0x1u;  // 00724122 mov esi, 0x01
loc_00724127:
    c.ebx = c.esi - 0x1u;  // 00724127 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 0072412C jnb 0x00724136
        c.ecx = R32(c.esp + 0x28u);  // 0072412E mov ecx, [esp+0x28]
        c.ecx = c.ecx + c.edi;  // 00724132 add ecx, edi
        goto loc_0072414B;  // 00724134 jmp 0x0072414B
    }
    c.edx = c.esi + 0x3u;  // 00724136 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00724139 push edx
    Push(c, c.esi);  // 0072413A push esi
    c.ecx = c.esp + 0x30u;  // 0072413B lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x00724144);  // 0072413F call 0x00015A90
    c.eax = R32(c.esp + 0x28u);  // 00724144 mov eax, [esp+0x28]
    c.ecx = c.eax + c.edi * 1;  // 00724148 lea ecx, [eax+edi*1]
loc_0072414B:
    c.edx = c.esp + 0x48u;  // 0072414B lea edx, [esp+0x48]
    Push(c, c.edx);  // 0072414F push edx
    CallAt(c, 0x00119D00, 0x00724155);  // 00724150 call 0x00119D00
    Push(c, c.eax);  // 00724155 push eax
    c.ecx = c.esp + 0x14u;  // 00724156 lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 0072415A mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011D600, 0x00724164);  // 0072415F call 0x0011D600
    c.ecx = c.esp + 0x48u;  // 00724164 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00724168 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00724172);  // 0072416D call 0x0011D640
    c.eax = c.esp + 0x10u;  // 00724172 lea eax, [esp+0x10]
    Push(c, 0x839E3Cu);  // 00724176 push 0x839E3C
    Push(c, c.eax);  // 0072417B push eax
    CallAt(c, 0x0011D7C0, 0x00724181);  // 0072417C call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00724181 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_007241B4;  // 00724186 jnz 0x007241B4
    c.ecx = c.esp + 0x10u;  // 00724188 lea ecx, [esp+0x10]
    Push(c, 0x839E64u);  // 0072418C push 0x839E64
    Push(c, c.ecx);  // 00724191 push ecx
    CallAt(c, 0x0011D7C0, 0x00724197);  // 00724192 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 00724197 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_007241B4;  // 0072419C jnz 0x007241B4
    c.edx = c.esp + 0x10u;  // 0072419E lea edx, [esp+0x10]
    Push(c, 0x832270u);  // 007241A2 push 0x832270
    Push(c, c.edx);  // 007241A7 push edx
    CallAt(c, 0x0011D7C0, 0x007241AD);  // 007241A8 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 007241AD add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_007241E3;  // 007241B2 jz 0x007241E3
loc_007241B4:
    if (c.ebx < R32(c.esp + 0x30u)) {  // 007241B8 jnb 0x007241C2
        c.eax = R32(c.esp + 0x28u);  // 007241BA mov eax, [esp+0x28]
        c.eax = c.eax + c.edi;  // 007241BE add eax, edi
        goto loc_007241D7;  // 007241C0 jmp 0x007241D7
    }
    c.ecx = c.esi + 0x3u;  // 007241C2 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 007241C5 push ecx
    Push(c, c.esi);  // 007241C6 push esi
    c.ecx = c.esp + 0x30u;  // 007241C7 lea ecx, [esp+0x30]
    CallAt(c, 0x00015A90, 0x007241D0);  // 007241CB call 0x00015A90
    c.edx = R32(c.esp + 0x28u);  // 007241D0 mov edx, [esp+0x28]
    c.eax = c.edx + c.edi * 1;  // 007241D4 lea eax, [edx+edi*1]
loc_007241D7:
    c.eax = R32(c.eax);  // 007241D7 mov eax, [eax]
    Push(c, c.eax);  // 007241D9 push eax
    CallAt(c, R32(0x922540u), 0x007241E0);  // 007241DA call [0x00922540]
    c.esp = c.esp + 0x4u;  // 007241E0 add esp, 0x04
loc_007241E3:
    c.eax = R32(c.esp + 0x30u);  // 007241E3 mov eax, [esp+0x30]
    c.esi = c.esi + 1u;  // 007241E7 inc esi
    c.edx = 0u;  // 007241E8 xor edx, edx
    c.ecx = c.esi - 0x1u;  // 007241EA lea ecx, [esi-0x01]
    c.edi = c.edi + 0x4u;  // 007241ED add edi, 0x04
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.eax)) ? 1u : 0u);  // 007241F2 setl dl
    c.ecx = c.edx;  // 007241F5 mov ecx, edx
    if (c.ecx != c.ebp) goto loc_00724127;  // 007241F9 jnz 0x00724127
loc_007241FF:
    Push(c, 0x81CC28u);  // 007241FF push 0x81CC28
    c.ecx = c.esp + 0x4Cu;  // 00724204 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x0072420D);  // 00724208 call 0x0011EB50
    c.eax = R32(c.esp + 0x48u);  // 0072420D mov eax, [esp+0x48]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x3Cu, uint8_t(0x6u));  // 00724213 mov byte ptr [esp+0x3C], 0x06
    if (ua != ub) {  // 00724218 jz 0x0072421F
        c.eax = c.eax + 0x6u;  // 0072421A add eax, 0x06
        goto loc_00724221;  // 0072421D jmp 0x00724221
    }
    c.eax = 0u;  // 0072421F xor eax, eax
loc_00724221:
    Push(c, 0x1u);  // 00724221 push 0x01
    Push(c, c.ebp);  // 00724223 push ebp
    Push(c, 0x3F800000u);  // 00724224 push 0x3F800000
    Push(c, 0xE10AFA8u);  // 00724229 push 0xE10AFA8
    Push(c, c.eax);  // 0072422E push eax
    CallAt(c, R32(0x922A30u), 0x00724235);  // 0072422F call [0x00922A30]
    c.ecx = R32(0x921FDCu);  // 00724235 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x9C8u, c.eax);  // 0072423B mov [ecx+0x9C8], eax
    c.esp = c.esp + 0x14u;  // 00724241 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 00724244 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00724248 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00724252);  // 0072424D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00724252 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00724259 jz 0x00724260
        c.ecx = c.eax + 0x4u;  // 0072425B lea ecx, [eax+0x04]
        goto loc_00724262;  // 0072425E jmp 0x00724262
    }
    c.ecx = 0u;  // 00724260 xor ecx, ecx
loc_00724262:
    c.edx = R32(c.ecx);  // 00724262 mov edx, [ecx]
    c.eax = 0xE10AFA8u;  // 00724264 mov eax, 0xE10AFA8
    Push(c, c.eax);  // 00724269 push eax
    Push(c, c.ecx);  // 0072426A push ecx
    c.eax = c.esp;  // 0072426B mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0072426D mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 00724271 mov [eax], edx
    CallAt(c, 0x0011E570, 0x00724278);  // 00724273 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 00724278 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072427D add esp, 0x08
    if (c.eax != c.ebp) {  // 00724282 jz 0x00724289
        c.eax = c.eax + 0x4u;  // 00724284 add eax, 0x04
        goto loc_0072428B;  // 00724287 jmp 0x0072428B
    }
    c.eax = 0u;  // 00724289 xor eax, eax
loc_0072428B:
    c.esi = R32(c.eax);  // 0072428B mov esi, [eax]
    Push(c, 0x10u);  // 0072428D push 0x10
    CallAt(c, R32(0x922928u), 0x00724295);  // 0072428F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00724295 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072429A jz 0x007242B2
        W32(c.eax, 0x7F4ADCu);  // 0072429C mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x704160u);  // 007242A2 mov dword ptr [eax+0x04], 0x704160
        W32(c.eax + 0x8u, c.esi);  // 007242A9 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 007242AC mov byte ptr [eax+0x0C], 0x00
        goto loc_007242B4;  // 007242B0 jmp 0x007242B4
    }
    c.eax = 0u;  // 007242B2 xor eax, eax
loc_007242B4:
    Push(c, c.ebp);  // 007242B4 push ebp
    Push(c, c.eax);  // 007242B5 push eax
    Push(c, c.esi);  // 007242B6 push esi
    Push(c, c.ebp);  // 007242B7 push ebp
    Push(c, c.ebp);  // 007242B8 push ebp
    Push(c, c.ebp);  // 007242B9 push ebp
    CallAt(c, R32(0x92216Cu), 0x007242C0);  // 007242BA call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007242C0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007242C5 add esp, 0x18
    if (c.eax != c.ebp) {  // 007242CA jz 0x007242D1
        c.esi = c.eax + 0x4u;  // 007242CC lea esi, [eax+0x04]
        goto loc_007242D3;  // 007242CF jmp 0x007242D3
    }
    c.esi = 0u;  // 007242D1 xor esi, esi
loc_007242D3:
    Push(c, c.ecx);  // 007242D3 push ecx
    c.eax = c.esp;  // 007242D4 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007242D6 mov [esp+0x4C], esp
    W8(c.eax, uint8_t(0x0u));  // 007242DA mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 007242DD mov eax, [0x00922EBC]
    Push(c, c.eax);  // 007242E2 push eax
    Push(c, c.ecx);  // 007242E3 push ecx
    c.ecx = c.esp;  // 007242E4 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 007242E6 mov [esp+0x54], esp
    Push(c, 0x819EFCu);  // 007242EA push 0x819EFC
    CallAt(c, 0x0011EB50, 0x007242F4);  // 007242EF call 0x0011EB50
    Push(c, c.ecx);  // 007242F4 push ecx
    c.ecx = c.esp;  // 007242F5 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 007242F7 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 007242FB push 0x922E90
    W8(c.esp + 0x50u, uint8_t(0x7u));  // 00724300 mov byte ptr [esp+0x50], 0x07
    CallAt(c, 0x0011D5E0, 0x0072430A);  // 00724305 call 0x0011D5E0
    Push(c, c.ecx);  // 0072430A push ecx
    c.ecx = R32(c.esi);  // 0072430B mov ecx, [esi]
    c.eax = c.esp;  // 0072430D mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0072430F mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 00724313 mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00724315 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x006FA860, 0x0072431F);  // 0072431A call 0x006FA860
    c.eax = R32(0x921FDCu);  // 0072431F mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 00724324 add esp, 0x14
    if (c.eax != c.ebp) {  // 00724329 jz 0x00724330
        c.esi = c.eax + 0x4u;  // 0072432B lea esi, [eax+0x04]
        goto loc_00724332;  // 0072432E jmp 0x00724332
    }
    c.esi = 0u;  // 00724330 xor esi, esi
loc_00724332:
    Push(c, c.ecx);  // 00724332 push ecx
    c.eax = c.esp;  // 00724333 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00724335 mov [esp+0x4C], esp
    W8(c.eax, uint8_t(0x0u));  // 00724339 mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 0072433C mov edx, [0x00922EBC]
    Push(c, c.edx);  // 00724342 push edx
    Push(c, c.ecx);  // 00724343 push ecx
    c.ecx = c.esp;  // 00724344 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 00724346 mov [esp+0x54], esp
    Push(c, 0x819F14u);  // 0072434A push 0x819F14
    CallAt(c, 0x0011EB50, 0x00724354);  // 0072434F call 0x0011EB50
    Push(c, c.ecx);  // 00724354 push ecx
    c.ecx = c.esp;  // 00724355 mov ecx, esp
    W32(c.esp + 0x24u, c.esp);  // 00724357 mov [esp+0x24], esp
    Push(c, 0x922E90u);  // 0072435B push 0x922E90
    W8(c.esp + 0x50u, uint8_t(0x8u));  // 00724360 mov byte ptr [esp+0x50], 0x08
    CallAt(c, 0x0011D5E0, 0x0072436A);  // 00724365 call 0x0011D5E0
    Push(c, c.ecx);  // 0072436A push ecx
    c.ecx = R32(c.esi);  // 0072436B mov ecx, [esi]
    c.eax = c.esp;  // 0072436D mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0072436F mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 00724373 mov [eax], ecx
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00724375 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x006FA860, 0x0072437F);  // 0072437A call 0x006FA860
    c.esp = c.esp + 0x14u;  // 0072437F add esp, 0x14
    Push(c, 0x81CC1Cu);  // 00724382 push 0x81CC1C
    c.ecx = c.esp + 0x4Cu;  // 00724387 lea ecx, [esp+0x4C]
    CallAt(c, 0x0011EB50, 0x00724390);  // 0072438B call 0x0011EB50
    Push(c, c.ebp);  // 00724390 push ebp
    Push(c, c.ebp);  // 00724391 push ebp
    Push(c, c.ebp);  // 00724392 push ebp
    c.edx = c.esp + 0x54u;  // 00724393 lea edx, [esp+0x54]
    Push(c, 0xD786B4Cu);  // 00724397 push 0xD786B4C
    Push(c, c.edx);  // 0072439C push edx
    W8(c.esp + 0x50u, uint8_t(0x9u));  // 0072439D mov byte ptr [esp+0x50], 0x09
    CallAt(c, R32(0x9221C4u), 0x007243A8);  // 007243A2 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 007243A8 add esp, 0x14
    c.ecx = c.esp + 0x48u;  // 007243AB lea ecx, [esp+0x48]
    c.esi = c.eax;  // 007243AF mov esi, eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 007243B1 mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x007243BB);  // 007243B6 call 0x0011D640
    c.eax = R32(0x921FFCu);  // 007243BB mov eax, [0x00921FFC]
    Push(c, c.esi);  // 007243C0 push esi
    Push(c, c.eax);  // 007243C1 push eax
    CallAt(c, R32(0x922530u), 0x007243C8);  // 007243C2 call [0x00922530]
    c.esp = c.esp + 0x8u;  // 007243C8 add esp, 0x08
    if ((c.eax & 0xFF) != 0) goto loc_007243EF;  // 007243CD jnz 0x007243EF
loc_007243D0:
    Push(c, 0x3F800000u);  // 007243D0 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007243DA);  // 007243D5 call 0x0011E4F0
    c.ecx = R32(0x921FFCu);  // 007243DA mov ecx, [0x00921FFC]
    Push(c, c.esi);  // 007243E0 push esi
    Push(c, c.ecx);  // 007243E1 push ecx
    CallAt(c, R32(0x922530u), 0x007243E8);  // 007243E2 call [0x00922530]
    c.esp = c.esp + 0xCu;  // 007243E8 add esp, 0x0C
    if ((c.eax & 0xFF) == 0) goto loc_007243D0;  // 007243ED jz 0x007243D0
loc_007243EF:
    W32(c.esp + 0x1Cu, c.ebp);  // 007243EF mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 007243F3 mov [esp+0x20], ebp
    W32(c.esp + 0x24u, c.ebp);  // 007243F7 mov [esp+0x24], ebp
    SetLow8(c.ebx, 0xAu);  // 007243FB mov bl, 0x0A
    Push(c, 0x83208Cu);  // 007243FD push 0x83208C
    c.ecx = c.esp + 0x4Cu;  // 00724402 lea ecx, [esp+0x4C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00724406 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x0072440F);  // 0072440A call 0x0011EB50
    c.edx = c.esp + 0x48u;  // 0072440F lea edx, [esp+0x48]
    Push(c, c.edx);  // 00724413 push edx
    c.eax = c.esp + 0x20u;  // 00724414 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00724418 push eax
    W8(c.esp + 0x44u, uint8_t(0xBu));  // 00724419 mov byte ptr [esp+0x44], 0x0B
    CallAt(c, R32(0x9223D0u), 0x00724424);  // 0072441E call [0x009223D0]
    c.esp = c.esp + 0x8u;  // 00724424 add esp, 0x08
    c.ecx = c.esp + 0x48u;  // 00724427 lea ecx, [esp+0x48]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 0072442B mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00724434);  // 0072442F call 0x0011D640
    c.ecx = R32(c.esp + 0x24u);  // 00724434 mov ecx, [esp+0x24]
    c.eax = 0u;  // 00724438 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebp)) ? 1u : 0u);  // 0072443C setnle al
    if (c.eax == c.ebp) goto loc_0072450C;  // 00724441 jz 0x0072450C
    c.ebp = 0u;  // 00724447 xor ebp, ebp
    c.esi = 0x1u;  // 00724449 mov esi, 0x01
    c.ebx = 0x6ED1D0u;  // 0072444E mov ebx, 0x6ED1D0
loc_00724453:
    c.edi = c.esi - 0x1u;  // 00724453 lea edi, [esi-0x01]
    if (c.edi < c.ecx) {  // 00724458 jnb 0x00724463
        c.ecx = R32(c.esp + 0x1Cu);  // 0072445A mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 0072445E lea eax, [ecx+ebp*1]
        goto loc_00724477;  // 00724461 jmp 0x00724477
    }
    c.edx = c.esi + 0x3u;  // 00724463 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00724466 push edx
    Push(c, c.esi);  // 00724467 push esi
    c.ecx = c.esp + 0x24u;  // 00724468 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x00724471);  // 0072446C call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 00724471 mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 00724475 add eax, ebp
loc_00724477:
    c.eax = R32(c.eax);  // 00724477 mov eax, [eax]
    Push(c, c.eax);  // 00724479 push eax
    CallAt(c, R32(0x922210u), 0x00724480);  // 0072447A call [0x00922210]
    c.esp = c.esp + 0x4u;  // 00724480 add esp, 0x04
    if (c.eax == 0) goto loc_007244F2;  // 00724485 jz 0x007244F2
    ua = c.edi; ub = R32(c.esp + 0x24u);
    c.xmm[0] = X86Xmm{};  // 0072448B xorps xmm0, xmm0
    W32(c.esp + 0x48u, c.xmm[0].u[0]);  // 0072448E movss [esp+0x48], xmm0
    if (ua < ub) {  // 00724494 jnb 0x0072449F
        c.ecx = R32(c.esp + 0x1Cu);  // 00724496 mov ecx, [esp+0x1C]
        c.eax = c.ecx + c.ebp * 1;  // 0072449A lea eax, [ecx+ebp*1]
        goto loc_007244B3;  // 0072449D jmp 0x007244B3
    }
    c.edx = c.esi + 0x3u;  // 0072449F lea edx, [esi+0x03]
    Push(c, c.edx);  // 007244A2 push edx
    Push(c, c.esi);  // 007244A3 push esi
    c.ecx = c.esp + 0x24u;  // 007244A4 lea ecx, [esp+0x24]
    CallAt(c, 0x00015A90, 0x007244AD);  // 007244A8 call 0x00015A90
    c.eax = R32(c.esp + 0x1Cu);  // 007244AD mov eax, [esp+0x1C]
    c.eax = c.eax + c.ebp;  // 007244B1 add eax, ebp
loc_007244B3:
    c.edi = R32(c.eax);  // 007244B3 mov edi, [eax]
    Push(c, 0x14u);  // 007244B5 push 0x14
    CallAt(c, R32(0x922928u), 0x007244BD);  // 007244B7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007244BD add esp, 0x04
    if (c.eax != 0) {  // 007244C2 jz 0x007244DD
        c.ecx = R32(c.esp + 0x48u);  // 007244C4 mov ecx, [esp+0x48]
        W32(c.eax, 0x7F8FA0u);  // 007244C8 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, c.ebx);  // 007244CE mov [eax+0x04], ebx
        W32(c.eax + 0x8u, c.edi);  // 007244D1 mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 007244D4 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ecx);  // 007244D8 mov [eax+0x10], ecx
        goto loc_007244DF;  // 007244DB jmp 0x007244DF
    }
    c.eax = 0u;  // 007244DD xor eax, eax
loc_007244DF:
    Push(c, 0x0u);  // 007244DF push 0x00
    Push(c, c.eax);  // 007244E1 push eax
    Push(c, c.edi);  // 007244E2 push edi
    Push(c, 0x0u);  // 007244E3 push 0x00
    Push(c, 0x0u);  // 007244E5 push 0x00
    Push(c, 0x0u);  // 007244E7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007244EF);  // 007244E9 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 007244EF add esp, 0x18
loc_007244F2:
    c.ecx = R32(c.esp + 0x24u);  // 007244F2 mov ecx, [esp+0x24]
    c.esi = c.esi + 1u;  // 007244F6 inc esi
    c.eax = 0u;  // 007244F7 xor eax, eax
    c.ebp = c.ebp + 0x4u;  // 007244F9 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 007244FC lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 00724501 setl al
    if (c.eax != 0) goto loc_00724453;  // 00724506 jnz 0x00724453
loc_0072450C:
    c.eax = R32(0x921FDCu);  // 0072450C mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 00724513 jz 0x0072451A
        c.esi = c.eax + 0x4u;  // 00724515 lea esi, [eax+0x04]
        goto loc_0072451C;  // 00724518 jmp 0x0072451C
    }
    c.esi = 0u;  // 0072451A xor esi, esi
loc_0072451C:
    c.eax = c.esp + 0x18u;  // 0072451C lea eax, [esp+0x18]
    Push(c, 0x8103F8u);  // 00724520 push 0x8103F8
    Push(c, c.eax);  // 00724525 push eax
    CallAt(c, 0x0011D890, 0x0072452B);  // 00724526 call 0x0011D890
    c.eax = R32(c.eax);  // 0072452B mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072452D mov ecx, [esi]
    Push(c, c.eax);  // 0072452F push eax
    Push(c, c.ecx);  // 00724530 push ecx
    CallAt(c, R32(0x9221A4u), 0x00724537);  // 00724531 call [0x009221A4]
    c.ecx = R32(0x921FDCu);  // 00724537 mov ecx, [0x00921FDC]
    W8(c.ecx + 0x870u, uint8_t(0x1u));  // 0072453D mov byte ptr [ecx+0x870], 0x01
    c.eax = R32(c.esp + 0x2Cu);  // 00724544 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x10u;  // 00724548 add esp, 0x10
    ua = c.eax;
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0072454D mov byte ptr [esp+0x3C], 0x03
    if (ua != 0) {  // 00724552 jz 0x0072455D
        Push(c, c.eax);  // 00724554 push eax
        CallAt(c, 0x002F5E10, 0x0072455A);  // 00724555 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0072455A add esp, 0x04
    }
    c.ecx = c.esp + 0x10u;  // 0072455D lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t(0x2u));  // 00724561 mov byte ptr [esp+0x3C], 0x02
    CallAt(c, 0x0011D640, 0x0072456B);  // 00724566 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0072456B mov eax, [esp+0x28]
    ua = c.eax;
    W32(c.esp + 0x3Cu, 0xFFFFFFFFu);  // 00724571 mov dword ptr [esp+0x3C], 0xFFFFFFFF
    if (ua != 0) {  // 00724579 jz 0x00724584
        Push(c, c.eax);  // 0072457B push eax
        CallAt(c, 0x002F5E10, 0x00724581);  // 0072457C call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00724581 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x34u);  // 00724584 mov ecx, [esp+0x34]
    c.edi = Pop(c);  // 00724588 pop edi
    c.esi = Pop(c);  // 00724589 pop esi
    c.ebp = Pop(c);  // 0072458A pop ebp
    W32(c.fs_base, c.ecx);  // 0072458B mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 00724592 pop ebx
    c.esp = c.esp + 0x30u;  // 00724593 add esp, 0x30
    return Ret(c);  // 00724596 ret
}

// BroLvl_mons1_Event11Alley1_WaitNotifyLoop_726040 (00726040): a piece of BroLvl_mons1_Event11Alley1 (+0xE80); the texts jeep crash, rail_mortar_fx, event3_ai_trig4, trigger, event3_ai_4, event3_ai_trig4_delete, MON_E04L08_HAW_MORTARS, MON_E04L09_CAS_WeAintGonn, MON_E04L10_HAW_KeepDrivin; calls Scr_EndOnString, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, ScrWait_NotifyName, DynArray_Resize, Scr_Wait, ScrIface_Jump9E8, ScriptKeyTable_Find, ScriptKeyTable_SetArray, Scr_WaitTill, Scr_Free; the script interface's 0x9221C4, 0x922B20, 0x92249C, 0x922520, 0x922D0C, 0x922DF4, 0x922D24, 0x922928, 0x92216C, 0x922210, 0x922540, 0x92220C; a loop; an SEH frame
void BroLvl_mons1_Event11Alley1_WaitNotifyLoop_726040(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 00726040 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00726046 push 0xFFFFFFFF
    Push(c, 0x36407Fu);  // 00726048 push 0x36407F
    Push(c, c.eax);  // 0072604D push eax
    c.eax = R32(0x921FDCu);  // 0072604E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 00726053 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 0072605A sub esp, 0x44
    Push(c, c.ebx);  // 0072605D push ebx
    Push(c, c.ebp);  // 0072605E push ebp
    c.ebp = 0u;  // 0072605F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 00726063 push esi
    Push(c, c.edi);  // 00726064 push edi
    if (ua != ub) {  // 00726065 jz 0x0072606C
        c.ecx = c.eax + 0x4u;  // 00726067 lea ecx, [eax+0x04]
        goto loc_0072606E;  // 0072606A jmp 0x0072606E
    }
    c.ecx = 0u;  // 0072606C xor ecx, ecx
loc_0072606E:
    Push(c, 0x812CA0u);  // 0072606E push 0x812CA0
    Push(c, c.ecx);  // 00726073 push ecx
    c.ecx = R32(c.ecx);  // 00726074 mov ecx, [ecx]
    c.eax = c.esp;  // 00726076 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00726078 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0072607C mov [eax], ecx
    CallAt(c, 0x0011D930, 0x00726083);  // 0072607E call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00726083 add esp, 0x08
    W32(c.esp + 0x18u, c.ebp);  // 00726086 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0072608A mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0072608E mov [esp+0x20], ebp
    W32(c.esp + 0x5Cu, c.ebp);  // 00726092 mov [esp+0x5C], ebp
    W32(c.esp + 0x24u, c.ebp);  // 00726096 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0072609A mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0072609E mov [esp+0x2C], ebp
    W32(c.esp + 0x3Cu, c.ebp);  // 007260A2 mov [esp+0x3C], ebp
    W32(c.esp + 0x40u, c.ebp);  // 007260A6 mov [esp+0x40], ebp
    W32(c.esp + 0x44u, c.ebp);  // 007260AA mov [esp+0x44], ebp
    Push(c, 0x81CF38u);  // 007260AE push 0x81CF38
    c.ecx = c.esp + 0x14u;  // 007260B3 lea ecx, [esp+0x14]
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 007260B7 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011EB50, 0x007260C1);  // 007260BC call 0x0011EB50
    Push(c, c.ebp);  // 007260C1 push ebp
    c.edx = c.esp + 0x40u;  // 007260C2 lea edx, [esp+0x40]
    Push(c, c.edx);  // 007260C6 push edx
    c.eax = 0xD786B4Cu;  // 007260C7 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007260CC push eax
    c.eax = c.esp + 0x1Cu;  // 007260CD lea eax, [esp+0x1C]
    Push(c, c.eax);  // 007260D1 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x3u));  // 007260D2 mov byte ptr [esp+0x6C], 0x03
    CallAt(c, 0x0011F5D0, 0x007260DC);  // 007260D7 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007260DC add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 007260DF lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 007260E3 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x007260ED);  // 007260E8 call 0x0011D640
    Push(c, 0x81CF28u);  // 007260ED push 0x81CF28
    c.ecx = c.esp + 0x14u;  // 007260F2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007260FB);  // 007260F6 call 0x0011EB50
    Push(c, 0x83AA58u);  // 007260FB push 0x83AA58
    Push(c, c.ecx);  // 00726100 push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 00726101 mov [esp+0x1C], esp
    c.esi = c.esp;  // 00726105 mov esi, esp
    Push(c, c.ebp);  // 00726107 push ebp
    Push(c, c.ebp);  // 00726108 push ebp
    Push(c, c.ebp);  // 00726109 push ebp
    c.ecx = c.esp + 0x24u;  // 0072610A lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072610E push 0xD786B4C
    Push(c, c.ecx);  // 00726113 push ecx
    W8(c.esp + 0x78u, uint8_t(0x4u));  // 00726114 mov byte ptr [esp+0x78], 0x04
    CallAt(c, R32(0x9221C4u), 0x0072611F);  // 00726119 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072611F add esp, 0x14
    W32(c.esi, c.eax);  // 00726122 mov [esi], eax
    CallAt(c, 0x0011E750, 0x00726129);  // 00726124 call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00726129 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 0072612C lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00726130 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x0072613A);  // 00726135 call 0x0011D640
    Push(c, 0x81CF1Cu);  // 0072613A push 0x81CF1C
    c.ecx = c.esp + 0x14u;  // 0072613F lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00726148);  // 00726143 call 0x0011EB50
    Push(c, c.ebp);  // 00726148 push ebp
    c.edx = c.esp + 0x28u;  // 00726149 lea edx, [esp+0x28]
    Push(c, c.edx);  // 0072614D push edx
    c.eax = 0xD786B4Cu;  // 0072614E mov eax, 0xD786B4C
    Push(c, c.eax);  // 00726153 push eax
    c.eax = c.esp + 0x1Cu;  // 00726154 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00726158 push eax
    W8(c.esp + 0x6Cu, uint8_t(0x5u));  // 00726159 mov byte ptr [esp+0x6C], 0x05
    CallAt(c, 0x0011F5D0, 0x00726163);  // 0072615E call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 00726163 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00726166 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0072616A mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x00726174);  // 0072616F call 0x0011D640
    c.eax = R32(c.esp + 0x2Cu);  // 00726174 mov eax, [esp+0x2C]
    c.ecx = 0u;  // 00726178 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0072617C setnle cl
    if (c.ecx == c.ebp) goto loc_00726307;  // 00726181 jz 0x00726307
    c.esi = 0x1u;  // 00726187 mov esi, 0x01
    c.esp = c.esp;  // 0072618C lea esp, [esp]
loc_00726190:
    c.ebx = c.esi - 0x1u;  // 00726190 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 00726195 jnb 0x007261A0
        c.ecx = R32(c.esp + 0x24u);  // 00726197 mov ecx, [esp+0x24]
        c.eax = c.ecx + c.ebp * 1;  // 0072619B lea eax, [ecx+ebp*1]
        goto loc_007261B4;  // 0072619E jmp 0x007261B4
    }
    c.edx = c.esi + 0x3u;  // 007261A0 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007261A3 push edx
    Push(c, c.esi);  // 007261A4 push esi
    c.ecx = c.esp + 0x2Cu;  // 007261A5 lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007261AE);  // 007261A9 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007261AE mov eax, [esp+0x24]
    c.eax = c.eax + c.ebp;  // 007261B2 add eax, ebp
loc_007261B4:
    c.ecx = R32(c.eax);  // 007261B4 mov ecx, [eax]
    Push(c, c.ecx);  // 007261B6 push ecx
    c.edx = c.esp + 0x4Cu;  // 007261B7 lea edx, [esp+0x4C]
    Push(c, c.edx);  // 007261BB push edx
    CallAt(c, R32(0x922B20u), 0x007261C2);  // 007261BC call [0x00922B20]
    c.ecx = R32(c.eax);  // 007261C2 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 007261C4 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 007261C7 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.eax);  // 007261CA mov [esp+0x40], eax
    c.eax = R32(c.esp + 0x34u);  // 007261CE mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 007261D2 add esp, 0x08
    ua = c.ebx; ub = c.eax;
    W32(c.esp + 0x30u, c.ecx);  // 007261D7 mov [esp+0x30], ecx
    W32(c.esp + 0x34u, c.edx);  // 007261DB mov [esp+0x34], edx
    if (ua < ub) {  // 007261DF jnb 0x007261EA
        c.ecx = R32(c.esp + 0x24u);  // 007261E1 mov ecx, [esp+0x24]
        c.edi = c.ecx + c.ebp * 1;  // 007261E5 lea edi, [ecx+ebp*1]
        goto loc_007261FF;  // 007261E8 jmp 0x007261FF
    }
    c.edx = c.esi + 0x3u;  // 007261EA lea edx, [esi+0x03]
    Push(c, c.edx);  // 007261ED push edx
    Push(c, c.esi);  // 007261EE push esi
    c.ecx = c.esp + 0x2Cu;  // 007261EF lea ecx, [esp+0x2C]
    CallAt(c, 0x00015A90, 0x007261F8);  // 007261F3 call 0x00015A90
    c.eax = R32(c.esp + 0x24u);  // 007261F8 mov eax, [esp+0x24]
    c.edi = c.eax + c.ebp * 1;  // 007261FC lea edi, [eax+ebp*1]
loc_007261FF:
    c.ecx = R32(c.esp + 0x38u);  // 007261FF mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00726203 mov edx, [esp+0x34]
    c.eax = R32(c.esp + 0x30u);  // 00726207 mov eax, [esp+0x30]
    Push(c, c.ecx);  // 0072620B push ecx
    Push(c, c.edx);  // 0072620C push edx
    Push(c, c.eax);  // 0072620D push eax
    CallAt(c, R32(0x92249Cu), 0x00726214);  // 0072620E call [0x0092249C]
    c.ecx = R32(c.edi);  // 00726214 mov ecx, [edi]
    Push(c, c.eax);  // 00726216 push eax
    Push(c, c.ecx);  // 00726217 push ecx
    CallAt(c, R32(0x922520u), 0x0072621E);  // 00726218 call [0x00922520]
    W32(c.esp + 0x24u, c.eax);  // 0072621E mov [esp+0x24], eax
    c.eax = R32(c.esp + 0x34u);  // 00726222 mov eax, [esp+0x34]
    c.esp = c.esp + 0x14u;  // 00726226 add esp, 0x14
    if (c.ebx < c.eax) {  // 0072622B jnb 0x00726236
        c.ecx = R32(c.esp + 0x18u);  // 0072622D mov ecx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 00726231 lea edi, [ecx+ebp*1]
        goto loc_0072624B;  // 00726234 jmp 0x0072624B
    }
    c.edx = c.esi + 0x3u;  // 00726236 lea edx, [esi+0x03]
    Push(c, c.edx);  // 00726239 push edx
    Push(c, c.esi);  // 0072623A push esi
    c.ecx = c.esp + 0x20u;  // 0072623B lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x00726244);  // 0072623F call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 00726244 mov eax, [esp+0x18]
    c.edi = c.eax + c.ebp * 1;  // 00726248 lea edi, [eax+ebp*1]
loc_0072624B:
    c.ecx = R32(c.esp + 0x10u);  // 0072624B mov ecx, [esp+0x10]
    c.eax = c.edi;  // 0072624F mov eax, edi
    Push(c, 0x3F000000u);  // 00726251 push 0x3F000000
    W32(c.eax, c.ecx);  // 00726256 mov [eax], ecx
    CallAt(c, 0x0011E4F0, 0x0072625D);  // 00726258 call 0x0011E4F0
    c.eax = R32(c.esp + 0x24u);  // 0072625D mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 00726261 add esp, 0x04
    if (c.ebx >= c.eax) {  // 00726266 jb 0x0072627D
        c.edx = c.esi + 0x3u;  // 00726268 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0072626B push edx
        Push(c, c.esi);  // 0072626C push esi
        c.ecx = c.esp + 0x20u;  // 0072626D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x00726276);  // 00726271 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 00726276 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 0072627A lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 0072627D mov eax, edi
    c.ecx = R32(c.eax);  // 0072627F mov ecx, [eax]
    Push(c, 0x47C35000u);  // 00726281 push 0x47C35000
    Push(c, c.ecx);  // 00726286 push ecx
    CallAt(c, R32(0x922D0Cu), 0x0072628D);  // 00726287 call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 0072628D mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 00726291 add esp, 0x08
    if (c.ebx >= c.eax) {  // 00726296 jb 0x007262AD
        c.edx = c.esi + 0x3u;  // 00726298 lea edx, [esi+0x03]
        Push(c, c.edx);  // 0072629B push edx
        Push(c, c.esi);  // 0072629C push esi
        c.ecx = c.esp + 0x20u;  // 0072629D lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x007262A6);  // 007262A1 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 007262A6 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 007262AA lea edi, [eax+ebp*1]
    }
    c.eax = c.edi;  // 007262AD mov eax, edi
    c.ecx = R32(c.eax);  // 007262AF mov ecx, [eax]
    Push(c, 0x40800000u);  // 007262B1 push 0x40800000
    Push(c, c.ecx);  // 007262B6 push ecx
    CallAt(c, R32(0x922DF4u), 0x007262BD);  // 007262B7 call [0x00922DF4]
    c.eax = R32(c.esp + 0x28u);  // 007262BD mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 007262C1 add esp, 0x08
    if (c.ebx >= c.eax) {  // 007262C6 jb 0x007262DD
        c.edx = c.esi + 0x3u;  // 007262C8 lea edx, [esi+0x03]
        Push(c, c.edx);  // 007262CB push edx
        Push(c, c.esi);  // 007262CC push esi
        c.ecx = c.esp + 0x20u;  // 007262CD lea ecx, [esp+0x20]
        CallAt(c, 0x00015A90, 0x007262D6);  // 007262D1 call 0x00015A90
        c.eax = R32(c.esp + 0x18u);  // 007262D6 mov eax, [esp+0x18]
        c.edi = c.eax + c.ebp * 1;  // 007262DA lea edi, [eax+ebp*1]
    }
    c.ecx = R32(c.edi);  // 007262DD mov ecx, [edi]
    Push(c, 0x0u);  // 007262DF push 0x00
    Push(c, c.ecx);  // 007262E1 push ecx
    CallAt(c, R32(0x922D24u), 0x007262E8);  // 007262E2 call [0x00922D24]
    c.eax = R32(c.esp + 0x34u);  // 007262E8 mov eax, [esp+0x34]
    c.esp = c.esp + 0x8u;  // 007262EC add esp, 0x08
    c.esi = c.esi + 1u;  // 007262EF inc esi
    c.ecx = 0u;  // 007262F0 xor ecx, ecx
    c.ebp = c.ebp + 0x4u;  // 007262F2 add ebp, 0x04
    c.edx = c.esi - 0x1u;  // 007262F5 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 007262FA setl cl
    if (c.ecx != 0) goto loc_00726190;  // 007262FF jnz 0x00726190
    c.ebp = 0u;  // 00726305 xor ebp, ebp
loc_00726307:
    Push(c, 0x81CF04u);  // 00726307 push 0x81CF04
    c.ecx = c.esp + 0x14u;  // 0072630C lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00726315);  // 00726310 call 0x0011EB50
    Push(c, 0x83AA58u);  // 00726315 push 0x83AA58
    Push(c, c.ecx);  // 0072631A push ecx
    W32(c.esp + 0x1Cu, c.esp);  // 0072631B mov [esp+0x1C], esp
    c.esi = c.esp;  // 0072631F mov esi, esp
    Push(c, c.ebp);  // 00726321 push ebp
    Push(c, c.ebp);  // 00726322 push ebp
    Push(c, c.ebp);  // 00726323 push ebp
    c.eax = c.esp + 0x24u;  // 00726324 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 00726328 push 0xD786B4C
    Push(c, c.eax);  // 0072632D push eax
    W8(c.esp + 0x78u, uint8_t(0x6u));  // 0072632E mov byte ptr [esp+0x78], 0x06
    CallAt(c, R32(0x9221C4u), 0x00726339);  // 00726333 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00726339 add esp, 0x14
    W32(c.esi, c.eax);  // 0072633C mov [esi], eax
    CallAt(c, 0x0011E750, 0x00726343);  // 0072633E call 0x0011E750
    c.esp = c.esp + 0x8u;  // 00726343 add esp, 0x08
    c.ecx = c.esp + 0x10u;  // 00726346 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0072634A mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x00726354);  // 0072634F call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00726354 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072635B jz 0x00726362
        c.eax = c.eax + 0x4u;  // 0072635D add eax, 0x04
        goto loc_00726364;  // 00726360 jmp 0x00726364
    }
    c.eax = 0u;  // 00726362 xor eax, eax
loc_00726364:
    c.esi = R32(c.eax);  // 00726364 mov esi, [eax]
    Push(c, 0xCu);  // 00726366 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072636E);  // 00726368 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072636E add esp, 0x04
    if (c.eax != c.ebp) {  // 00726373 jz 0x00726387
        W32(c.eax, 0x7F5BA0u);  // 00726375 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x725090u);  // 0072637B mov dword ptr [eax+0x04], 0x725090
        W32(c.eax + 0x8u, c.esi);  // 00726382 mov [eax+0x08], esi
        goto loc_00726389;  // 00726385 jmp 0x00726389
    }
    c.eax = 0u;  // 00726387 xor eax, eax
loc_00726389:
    Push(c, c.ebp);  // 00726389 push ebp
    Push(c, c.eax);  // 0072638A push eax
    Push(c, c.esi);  // 0072638B push esi
    Push(c, c.ebp);  // 0072638C push ebp
    Push(c, c.ebp);  // 0072638D push ebp
    Push(c, c.ebp);  // 0072638E push ebp
    CallAt(c, R32(0x92216Cu), 0x00726395);  // 0072638F call [0x0092216C]
    c.edx = R32(c.esp + 0x38u);  // 00726395 mov edx, [esp+0x38]
    c.eax = 0u;  // 00726399 xor eax, eax
    c.esp = c.esp + 0x18u;  // 0072639B add esp, 0x18
    SetLow8(c.eax, (int32_t(c.edx) > int32_t(c.ebp)) ? 1u : 0u);  // 007263A0 setnle al
    if (c.eax == c.ebp) goto loc_0072642A;  // 007263A5 jz 0x0072642A
    c.esi = 0x1u;  // 007263AB mov esi, 0x01
loc_007263B0:
    c.eax = R32(c.esp + 0x20u);  // 007263B0 mov eax, [esp+0x20]
    c.ebx = c.esi - 0x1u;  // 007263B4 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 007263B9 jnb 0x007263C4
        c.ecx = R32(c.esp + 0x18u);  // 007263BB mov ecx, [esp+0x18]
        c.edi = c.ecx + c.ebp * 1;  // 007263BF lea edi, [ecx+ebp*1]
        goto loc_007263D9;  // 007263C2 jmp 0x007263D9
    }
    c.edx = c.esi + 0x3u;  // 007263C4 lea edx, [esi+0x03]
    Push(c, c.edx);  // 007263C7 push edx
    Push(c, c.esi);  // 007263C8 push esi
    c.ecx = c.esp + 0x20u;  // 007263C9 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x007263D2);  // 007263CD call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 007263D2 mov eax, [esp+0x18]
    c.edi = c.eax + c.ebp * 1;  // 007263D6 lea edi, [eax+ebp*1]
loc_007263D9:
    c.eax = R32(c.edi);  // 007263D9 mov eax, [edi]
    Push(c, c.eax);  // 007263DB push eax
    CallAt(c, R32(0x922210u), 0x007263E2);  // 007263DC call [0x00922210]
    c.esp = c.esp + 0x4u;  // 007263E2 add esp, 0x04
    if (c.eax != 0) {  // 007263E7 jz 0x00726410
        if (c.ebx >= R32(c.esp + 0x20u)) {  // 007263ED jb 0x00726404
            c.ecx = c.esi + 0x3u;  // 007263EF lea ecx, [esi+0x03]
            Push(c, c.ecx);  // 007263F2 push ecx
            Push(c, c.esi);  // 007263F3 push esi
            c.ecx = c.esp + 0x20u;  // 007263F4 lea ecx, [esp+0x20]
            CallAt(c, 0x00015A90, 0x007263FD);  // 007263F8 call 0x00015A90
            c.edx = R32(c.esp + 0x18u);  // 007263FD mov edx, [esp+0x18]
            c.edi = c.edx + c.ebp * 1;  // 00726401 lea edi, [edx+ebp*1]
        }
        c.edi = R32(c.edi);  // 00726404 mov edi, [edi]
        Push(c, c.edi);  // 00726406 push edi
        CallAt(c, R32(0x922540u), 0x0072640D);  // 00726407 call [0x00922540]
        c.esp = c.esp + 0x4u;  // 0072640D add esp, 0x04
    }
    c.edx = R32(c.esp + 0x20u);  // 00726410 mov edx, [esp+0x20]
    c.esi = c.esi + 1u;  // 00726414 inc esi
    c.ecx = 0u;  // 00726415 xor ecx, ecx
    c.eax = c.esi - 0x1u;  // 00726417 lea eax, [esi-0x01]
    c.ebp = c.ebp + 0x4u;  // 0072641A add ebp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 0072641F setl cl
    c.eax = c.ecx;  // 00726422 mov eax, ecx
    if (c.eax != 0) goto loc_007263B0;  // 00726426 jnz 0x007263B0
    c.ebp = 0u;  // 00726428 xor ebp, ebp
loc_0072642A:
    c.eax = R32(0x921FDCu);  // 0072642A mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 00726431 jz 0x00726438
        c.eax = c.eax + 0x4u;  // 00726433 add eax, 0x04
        goto loc_0072643A;  // 00726436 jmp 0x0072643A
    }
    c.eax = 0u;  // 00726438 xor eax, eax
loc_0072643A:
    c.esi = R32(c.eax);  // 0072643A mov esi, [eax]
    Push(c, 0xCu);  // 0072643C push 0x0C
    CallAt(c, R32(0x922928u), 0x00726444);  // 0072643E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00726444 add esp, 0x04
    if (c.eax != c.ebp) {  // 00726449 jz 0x0072645D
        W32(c.eax, 0x7F5BA0u);  // 0072644B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D4B90u);  // 00726451 mov dword ptr [eax+0x04], 0x6D4B90
        W32(c.eax + 0x8u, c.esi);  // 00726458 mov [eax+0x08], esi
        goto loc_0072645F;  // 0072645B jmp 0x0072645F
    }
    c.eax = 0u;  // 0072645D xor eax, eax
loc_0072645F:
    Push(c, c.ebp);  // 0072645F push ebp
    Push(c, c.eax);  // 00726460 push eax
    Push(c, c.esi);  // 00726461 push esi
    Push(c, c.ebp);  // 00726462 push ebp
    Push(c, c.ebp);  // 00726463 push ebp
    Push(c, c.ebp);  // 00726464 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072646B);  // 00726465 call [0x0092216C]
    Push(c, 0x40000000u);  // 0072646B push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00726475);  // 00726470 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00726475 add esp, 0x1C
    Push(c, 0x81CEECu);  // 00726478 push 0x81CEEC
    c.ecx = c.esp + 0x14u;  // 0072647D lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00726486);  // 00726481 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 00726486 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9CCu);  // 0072648C mov eax, [edx+0x9CC]
    SetLow8(c.ebx, 0x7u);  // 00726492 mov bl, 0x07
    Push(c, c.eax);  // 00726494 push eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 00726495 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011DB20, 0x0072649E);  // 00726499 call 0x0011DB20
    c.esi = c.eax;  // 0072649E mov esi, eax
    c.esp = c.esp + 0x4u;  // 007264A0 add esp, 0x04
    if (c.esi == c.ebp) {  // 007264A5 jnz 0x007264AC
        c.esi = 0x922E94u;  // 007264A7 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007264AC push 0x2D315AF3
    c.ecx = c.esi;  // 007264B1 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007264B8);  // 007264B3 call 0x0011DB70
    if (c.eax == c.ebp) {  // 007264BA jnz 0x007264E2
        W32(c.esp + 0x30u, c.ebp);  // 007264BC mov [esp+0x30], ebp
        W32(c.esp + 0x34u, c.ebp);  // 007264C0 mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebp);  // 007264C4 mov [esp+0x38], ebp
        c.eax = c.esp + 0x30u;  // 007264C8 lea eax, [esp+0x30]
        Push(c, c.eax);  // 007264CC push eax
        Push(c, 0x2D315AF3u);  // 007264CD push 0x2D315AF3
        c.ecx = c.esi;  // 007264D2 mov ecx, esi
        W8(c.esp + 0x64u, uint8_t(0x8u));  // 007264D4 mov byte ptr [esp+0x64], 0x08
        CallAt(c, 0x0045CC80, 0x007264DE);  // 007264D9 call 0x0045CC80
        W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 007264DE mov byte ptr [esp+0x5C], bl
    }
    c.esi = R32(c.eax);  // 007264E2 mov esi, [eax]
    c.eax = R32(c.esi + 0x8u);  // 007264E4 mov eax, [esi+0x08]
    c.edi = 0x1u;  // 007264E7 mov edi, 0x01
    if (c.eax <= c.edi) {  // 007264EE jnbe 0x007264FB
        Push(c, 0x5u);  // 007264F0 push 0x05
        Push(c, 0x2u);  // 007264F2 push 0x02
        c.ecx = c.esi;  // 007264F4 mov ecx, esi
        CallAt(c, 0x00015A90, 0x007264FB);  // 007264F6 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 007264FB mov eax, [esi]
    Push(c, c.ebp);  // 007264FD push ebp
    c.eax = c.eax + 0x4u;  // 007264FE add eax, 0x04
    c.eax = R32(c.eax);  // 00726501 mov eax, [eax]
    Push(c, 0xF7458E42u);  // 00726503 push 0xF7458E42
    c.ecx = c.esp + 0x18u;  // 00726508 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072650C push ecx
    Push(c, c.eax);  // 0072650D push eax
    CallAt(c, R32(0x92220Cu), 0x00726514);  // 0072650E call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00726514 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00726517 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 0072651B mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x00726525);  // 00726520 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00726525 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 0072652B mov eax, 0xF7458E42
    Push(c, c.eax);  // 00726530 push eax
    c.eax = R32(c.edx + 0x9CCu);  // 00726531 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 00726537 push eax
    CallAt(c, 0x0011DB20, 0x0072653D);  // 00726538 call 0x0011DB20
    c.esi = c.eax;  // 0072653D mov esi, eax
    c.esp = c.esp + 0x4u;  // 0072653F add esp, 0x04
    if (c.esi == c.ebp) {  // 00726544 jnz 0x0072654B
        c.esi = 0x922E94u;  // 00726546 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 0072654B push 0x2D315AF3
    c.ecx = c.esi;  // 00726550 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00726557);  // 00726552 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00726559 jnz 0x00726582
        W32(c.esp + 0x34u, c.ebp);  // 0072655B mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebp);  // 0072655F mov [esp+0x38], ebp
        W32(c.esp + 0x3Cu, c.ebp);  // 00726563 mov [esp+0x3C], ebp
        c.eax = c.esp + 0x34u;  // 00726567 lea eax, [esp+0x34]
        Push(c, c.eax);  // 0072656B push eax
        Push(c, 0x2D315AF3u);  // 0072656C push 0x2D315AF3
        c.ecx = c.esi;  // 00726571 mov ecx, esi
        W8(c.esp + 0x68u, uint8_t(0x9u));  // 00726573 mov byte ptr [esp+0x68], 0x09
        CallAt(c, 0x0045CC80, 0x0072657D);  // 00726578 call 0x0045CC80
        W8(c.esp + 0x60u, uint8_t(0x2u));  // 0072657D mov byte ptr [esp+0x60], 0x02
    }
    c.esi = R32(c.eax);  // 00726582 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 00726587 jnbe 0x00726594
        Push(c, 0x5u);  // 00726589 push 0x05
        Push(c, 0x2u);  // 0072658B push 0x02
        c.ecx = c.esi;  // 0072658D mov ecx, esi
        CallAt(c, 0x00015A90, 0x00726594);  // 0072658F call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00726594 mov eax, [esi]
    c.edx = R32(c.eax + 0x4u);  // 00726596 mov edx, [eax+0x04]
    Push(c, c.ecx);  // 00726599 push ecx
    c.eax = c.eax + 0x4u;  // 0072659A add eax, 0x04
    c.ecx = c.esp;  // 0072659D mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072659F mov [esp+0x1C], esp
    W32(c.ecx, c.edx);  // 007265A3 mov [ecx], edx
    CallAt(c, 0x0011E570, 0x007265AA);  // 007265A5 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007265AA add esp, 0x08
    Push(c, 0x81CED0u);  // 007265AD push 0x81CED0
    c.ecx = c.esp + 0x14u;  // 007265B2 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007265BB);  // 007265B6 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 007265BB mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007265C0 mov eax, [eax+0x9CC]
    SetLow8(c.ebx, 0xAu);  // 007265C6 mov bl, 0x0A
    Push(c, c.eax);  // 007265C8 push eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 007265C9 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011DB20, 0x007265D2);  // 007265CD call 0x0011DB20
    c.esi = c.eax;  // 007265D2 mov esi, eax
    c.esp = c.esp + 0x4u;  // 007265D4 add esp, 0x04
    if (c.esi == c.ebp) {  // 007265D9 jnz 0x007265E0
        c.esi = 0x922E94u;  // 007265DB mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 007265E0 push 0x2D315AF3
    c.ecx = c.esi;  // 007265E5 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x007265EC);  // 007265E7 call 0x0011DB70
    if (c.eax == c.ebp) {  // 007265EE jnz 0x00726616
        W32(c.esp + 0x30u, c.ebp);  // 007265F0 mov [esp+0x30], ebp
        W32(c.esp + 0x34u, c.ebp);  // 007265F4 mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebp);  // 007265F8 mov [esp+0x38], ebp
        c.ecx = c.esp + 0x30u;  // 007265FC lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00726600 push ecx
        Push(c, 0x2D315AF3u);  // 00726601 push 0x2D315AF3
        c.ecx = c.esi;  // 00726606 mov ecx, esi
        W8(c.esp + 0x64u, uint8_t(0xBu));  // 00726608 mov byte ptr [esp+0x64], 0x0B
        CallAt(c, 0x0045CC80, 0x00726612);  // 0072660D call 0x0045CC80
        W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 00726612 mov byte ptr [esp+0x5C], bl
    }
    c.esi = R32(c.eax);  // 00726616 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 0072661B jnbe 0x00726628
        Push(c, 0x5u);  // 0072661D push 0x05
        Push(c, 0x2u);  // 0072661F push 0x02
        c.ecx = c.esi;  // 00726621 mov ecx, esi
        CallAt(c, 0x00015A90, 0x00726628);  // 00726623 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00726628 mov eax, [esi]
    Push(c, c.ebp);  // 0072662A push ebp
    c.eax = c.eax + 0x4u;  // 0072662B add eax, 0x04
    c.eax = R32(c.eax);  // 0072662E mov eax, [eax]
    Push(c, 0xF7458E42u);  // 00726630 push 0xF7458E42
    c.edx = c.esp + 0x18u;  // 00726635 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00726639 push edx
    Push(c, c.eax);  // 0072663A push eax
    CallAt(c, R32(0x92220Cu), 0x00726641);  // 0072663B call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 00726641 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 00726644 lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00726648 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x00726652);  // 0072664D call 0x0011D640
    c.eax = 0xF7458E42u;  // 00726652 mov eax, 0xF7458E42
    Push(c, c.eax);  // 00726657 push eax
    c.eax = R32(0x921FDCu);  // 00726658 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 0072665D mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 00726663 push eax
    CallAt(c, 0x0011DB20, 0x00726669);  // 00726664 call 0x0011DB20
    c.esi = c.eax;  // 00726669 mov esi, eax
    c.esp = c.esp + 0x4u;  // 0072666B add esp, 0x04
    if (c.esi == c.ebp) {  // 00726670 jnz 0x00726677
        c.esi = 0x922E94u;  // 00726672 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00726677 push 0x2D315AF3
    c.ecx = c.esi;  // 0072667C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00726683);  // 0072667E call 0x0011DB70
    if (c.eax == c.ebp) {  // 00726685 jnz 0x007266B0
        W32(c.esp + 0x34u, c.ebp);  // 00726687 mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebp);  // 0072668B mov [esp+0x38], ebp
        W32(c.esp + 0x3Cu, c.ebp);  // 0072668F mov [esp+0x3C], ebp
        c.ecx = c.esp + 0x34u;  // 00726693 lea ecx, [esp+0x34]
        Push(c, c.ecx);  // 00726697 push ecx
        Push(c, 0x2D315AF3u);  // 00726698 push 0x2D315AF3
        c.ecx = c.esi;  // 0072669D mov ecx, esi
        W8(c.esp + 0x68u, uint8_t(0xCu));  // 0072669F mov byte ptr [esp+0x68], 0x0C
        CallAt(c, 0x0045CC80, 0x007266A9);  // 007266A4 call 0x0045CC80
        W8(c.esp + 0x60u, uint8_t(0x2u));  // 007266A9 mov byte ptr [esp+0x60], 0x02
        c.edi = c.edi;  // 007266AE mov edi, edi
    }
    c.esi = R32(c.eax);  // 007266B0 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.ebp) {  // 007266B5 jnbe 0x007266C1
        Push(c, 0x4u);  // 007266B7 push 0x04
        Push(c, c.edi);  // 007266B9 push edi
        c.ecx = c.esi;  // 007266BA mov ecx, esi
        CallAt(c, 0x00015A90, 0x007266C1);  // 007266BC call 0x00015A90
    }
    c.esi = R32(c.esi);  // 007266C1 mov esi, [esi]
    c.edx = R32(c.esi);  // 007266C3 mov edx, [esi]
    Push(c, c.ecx);  // 007266C5 push ecx
    c.eax = c.esp;  // 007266C6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 007266C8 mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 007266CC mov [eax], edx
    CallAt(c, 0x0011E570, 0x007266D3);  // 007266CE call 0x0011E570
    c.esp = c.esp + 0x8u;  // 007266D3 add esp, 0x08
    Push(c, 0x81CEB4u);  // 007266D6 push 0x81CEB4
    c.ecx = c.esp + 0x14u;  // 007266DB lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x007266E4);  // 007266DF call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 007266E4 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 007266E9 mov eax, [eax+0x9CC]
    SetLow8(c.ebx, 0xDu);  // 007266EF mov bl, 0x0D
    Push(c, c.eax);  // 007266F1 push eax
    W8(c.esp + 0x60u, uint8_t((c.ebx & 0xFF)));  // 007266F2 mov byte ptr [esp+0x60], bl
    CallAt(c, 0x0011DB20, 0x007266FB);  // 007266F6 call 0x0011DB20
    c.esi = c.eax;  // 007266FB mov esi, eax
    c.esp = c.esp + 0x4u;  // 007266FD add esp, 0x04
    if (c.esi == c.ebp) {  // 00726702 jnz 0x00726709
        c.esi = 0x922E94u;  // 00726704 mov esi, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 00726709 push 0x2D315AF3
    c.ecx = c.esi;  // 0072670E mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00726715);  // 00726710 call 0x0011DB70
    if (c.eax == c.ebp) {  // 00726717 jnz 0x00726740
        W32(c.esp + 0x30u, c.ebp);  // 00726719 mov [esp+0x30], ebp
        W32(c.esp + 0x34u, c.ebp);  // 0072671D mov [esp+0x34], ebp
        W32(c.esp + 0x38u, c.ebp);  // 00726721 mov [esp+0x38], ebp
        c.ecx = c.esp + 0x30u;  // 00726725 lea ecx, [esp+0x30]
        Push(c, c.ecx);  // 00726729 push ecx
        Push(c, 0x2D315AF3u);  // 0072672A push 0x2D315AF3
        c.ecx = c.esi;  // 0072672F mov ecx, esi
        W8(c.esp + 0x64u, uint8_t(0xEu));  // 00726731 mov byte ptr [esp+0x64], 0x0E
        CallAt(c, 0x0045CC80, 0x0072673B);  // 00726736 call 0x0045CC80
        W8(c.esp + 0x5Cu, uint8_t((c.ebx & 0xFF)));  // 0072673B mov byte ptr [esp+0x5C], bl
    }
    c.esi = R32(c.eax);  // 00726740 mov esi, [eax]
    if (R32(c.esi + 0x8u) <= c.edi) {  // 00726745 jnbe 0x00726752
        Push(c, 0x5u);  // 00726747 push 0x05
        Push(c, 0x2u);  // 00726749 push 0x02
        c.ecx = c.esi;  // 0072674B mov ecx, esi
        CallAt(c, 0x00015A90, 0x00726752);  // 0072674D call 0x00015A90
    }
    c.eax = R32(c.esi);  // 00726752 mov eax, [esi]
    Push(c, c.ebp);  // 00726754 push ebp
    c.eax = c.eax + 0x4u;  // 00726755 add eax, 0x04
    c.eax = R32(c.eax);  // 00726758 mov eax, [eax]
    Push(c, 0xF7458E42u);  // 0072675A push 0xF7458E42
    c.edx = c.esp + 0x18u;  // 0072675F lea edx, [esp+0x18]
    Push(c, c.edx);  // 00726763 push edx
    Push(c, c.eax);  // 00726764 push eax
    CallAt(c, R32(0x92220Cu), 0x0072676B);  // 00726765 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072676B add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0072676E lea ecx, [esp+0x10]
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 00726772 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D640, 0x0072677C);  // 00726777 call 0x0011D640
    c.eax = R32(c.esp + 0x3Cu);  // 0072677C mov eax, [esp+0x3C]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 00726782 mov byte ptr [esp+0x5C], 0x01
    if (ua != ub) {  // 00726787 jz 0x00726792
        Push(c, c.eax);  // 00726789 push eax
        CallAt(c, 0x002F5E10, 0x0072678F);  // 0072678A call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0072678F add esp, 0x04
    }
    c.eax = R32(c.esp + 0x24u);  // 00726792 mov eax, [esp+0x24]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x5Cu, uint8_t(0x0u));  // 00726798 mov byte ptr [esp+0x5C], 0x00
    if (ua != ub) {  // 0072679D jz 0x007267A8
        Push(c, c.eax);  // 0072679F push eax
        CallAt(c, 0x002F5E10, 0x007267A5);  // 007267A0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007267A5 add esp, 0x04
    }
    c.eax = R32(c.esp + 0x18u);  // 007267A8 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x5Cu, 0xFFFFFFFFu);  // 007267AE mov dword ptr [esp+0x5C], 0xFFFFFFFF
    if (ua != ub) {  // 007267B6 jz 0x007267C1
        Push(c, c.eax);  // 007267B8 push eax
        CallAt(c, 0x002F5E10, 0x007267BE);  // 007267B9 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007267BE add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x54u);  // 007267C1 mov ecx, [esp+0x54]
    c.edi = Pop(c);  // 007267C5 pop edi
    c.esi = Pop(c);  // 007267C6 pop esi
    c.ebp = Pop(c);  // 007267C7 pop ebp
    W32(c.fs_base, c.ecx);  // 007267C8 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007267CF pop ebx
    c.esp = c.esp + 0x50u;  // 007267D0 add esp, 0x50
    return Ret(c);  // 007267D3 ret
}

// BroLvl_mons1_Sdkfz222NoDamage_Wait_728970 (00728970): the texts sdkfz222_nodam, sdk1, v_sdkfz222_mons, sdk2, sdk, targetname, sdk_1, sdk_2; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScriptString_Copy, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScrHandle_GetString2C40, Scr_HashScriptString, StringMap_Index_PROLOGUE_461120; the script interface's 0x922928, 0x92216C, 0x9222FC, 0x922C44, 0x9221D0, 0x92287C, 0x922880, 0x9225F0; an SEH frame
void BroLvl_mons1_Sdkfz222NoDamage_Wait_728970(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 00728970 push 0xFFFFFFFF
    Push(c, 0x364263u);  // 00728972 push 0x364263
    c.eax = R32(c.fs_base);  // 00728977 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072897D push eax
    W32(c.fs_base, c.esp);  // 0072897E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x28u;  // 00728985 sub esp, 0x28
    c.eax = R32(0x921FDCu);  // 00728988 mov eax, [0x00921FDC]
    Push(c, c.ebx);  // 0072898D push ebx
    Push(c, c.esi);  // 0072898E push esi
    Push(c, c.edi);  // 0072898F push edi
    c.edi = c.edi | 0xFFFFFFFFu;  // 00728990 or edi, 0xFFFFFFFF
    ua = c.eax;
    W32(c.esp + 0xCu, c.edi);  // 00728995 mov [esp+0x0C], edi
    if (ua != 0) {  // 00728999 jz 0x007289A0
        c.eax = c.eax + 0x4u;  // 0072899B add eax, 0x04
        goto loc_007289A2;  // 0072899E jmp 0x007289A2
    }
    c.eax = 0u;  // 007289A0 xor eax, eax
loc_007289A2:
    c.esi = R32(c.eax);  // 007289A2 mov esi, [eax]
    Push(c, 0xCu);  // 007289A4 push 0x0C
    CallAt(c, R32(0x922928u), 0x007289AC);  // 007289A6 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007289AC add esp, 0x04
    if (c.eax != 0) {  // 007289B1 jz 0x007289C5
        W32(c.eax, 0x7F5BA0u);  // 007289B3 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x728460u);  // 007289B9 mov dword ptr [eax+0x04], 0x728460
        W32(c.eax + 0x8u, c.esi);  // 007289C0 mov [eax+0x08], esi
        goto loc_007289C7;  // 007289C3 jmp 0x007289C7
    }
    c.eax = 0u;  // 007289C5 xor eax, eax
loc_007289C7:
    Push(c, 0x0u);  // 007289C7 push 0x00
    Push(c, c.eax);  // 007289C9 push eax
    Push(c, c.esi);  // 007289CA push esi
    Push(c, 0x0u);  // 007289CB push 0x00
    Push(c, 0x0u);  // 007289CD push 0x00
    Push(c, 0x0u);  // 007289CF push 0x00
    CallAt(c, R32(0x92216Cu), 0x007289D7);  // 007289D1 call [0x0092216C]
    Push(c, 0x40A00000u);  // 007289D7 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x007289E1);  // 007289DC call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 007289E1 add esp, 0x1C
    Push(c, 0x81C9A4u);  // 007289E4 push 0x81C9A4
    c.ecx = c.esp + 0x1Cu;  // 007289E9 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x007289F2);  // 007289ED call 0x0011EB50
    Push(c, 0x81D158u);  // 007289F2 push 0x81D158
    c.ecx = c.esp + 0x18u;  // 007289F7 lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, 0x0u);  // 007289FB mov dword ptr [esp+0x40], 0x00
    CallAt(c, 0x0011EB50, 0x00728A08);  // 00728A03 call 0x0011EB50
    SetLow8(c.ebx, 0x1u);  // 00728A08 mov bl, 0x01
    Push(c, 0x81C98Cu);  // 00728A0A push 0x81C98C
    c.ecx = c.esp + 0x14u;  // 00728A0F lea ecx, [esp+0x14]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00728A13 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x00728A1C);  // 00728A17 call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00728A1C xorps xmm0, xmm0
    c.eax = R32(0x921FDCu);  // 00728A1F mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00728A24 movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00728A2A movss [esp+0x20], xmm0
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00728A30 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00728A36 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00728A3C movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00728A42 movss [esp+0x30], xmm0
    c.eax = R32(c.eax + 0xA40u);  // 00728A48 mov eax, [eax+0xA40]
    Push(c, c.eax);  // 00728A4E push eax
    c.ecx = c.esp + 0x20u;  // 00728A4F lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 00728A53 push ecx
    c.edx = c.esp + 0x30u;  // 00728A54 lea edx, [esp+0x30]
    Push(c, c.edx);  // 00728A58 push edx
    c.eax = c.esp + 0x24u;  // 00728A59 lea eax, [esp+0x24]
    Push(c, c.eax);  // 00728A5D push eax
    c.ecx = c.esp + 0x24u;  // 00728A5E lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00728A62 push ecx
    c.edx = c.esp + 0x24u;  // 00728A63 lea edx, [esp+0x24]
    Push(c, c.edx);  // 00728A67 push edx
    W8(c.esp + 0x54u, uint8_t(0x2u));  // 00728A68 mov byte ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9222FCu), 0x00728A73);  // 00728A6D call [0x009222FC]
    c.ecx = R32(0x921FDCu);  // 00728A73 mov ecx, [0x00921FDC]
    W32(c.ecx + 0x988u, c.eax);  // 00728A79 mov [ecx+0x988], eax
    c.esp = c.esp + 0x18u;  // 00728A7F add esp, 0x18
    c.ecx = c.esp + 0x10u;  // 00728A82 lea ecx, [esp+0x10]
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00728A86 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00728A8F);  // 00728A8A call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00728A8F lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x0u));  // 00728A93 mov byte ptr [esp+0x3C], 0x00
    CallAt(c, 0x0011D640, 0x00728A9D);  // 00728A98 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 00728A9D lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 00728AA1 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728AAA);  // 00728AA5 call 0x0011D640
    Push(c, 0x81C9A4u);  // 00728AAA push 0x81C9A4
    c.ecx = c.esp + 0x14u;  // 00728AAF lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00728AB8);  // 00728AB3 call 0x0011EB50
    Push(c, 0x81D150u);  // 00728AB8 push 0x81D150
    c.ecx = c.esp + 0x18u;  // 00728ABD lea ecx, [esp+0x18]
    W32(c.esp + 0x40u, 0x3u);  // 00728AC1 mov dword ptr [esp+0x40], 0x03
    CallAt(c, 0x0011EB50, 0x00728ACE);  // 00728AC9 call 0x0011EB50
    SetLow8(c.ebx, 0x4u);  // 00728ACE mov bl, 0x04
    Push(c, 0x81C98Cu);  // 00728AD0 push 0x81C98C
    c.ecx = c.esp + 0x1Cu;  // 00728AD5 lea ecx, [esp+0x1C]
    W8(c.esp + 0x40u, uint8_t((c.ebx & 0xFF)));  // 00728AD9 mov byte ptr [esp+0x40], bl
    CallAt(c, 0x0011EB50, 0x00728AE2);  // 00728ADD call 0x0011EB50
    c.xmm[0] = X86Xmm{};  // 00728AE2 xorps xmm0, xmm0
    W8(c.esp + 0x3Cu, uint8_t(0x5u));  // 00728AE5 mov byte ptr [esp+0x3C], 0x05
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 00728AEA movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00728AF0 movss [esp+0x2C], xmm0
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00728AF6 movss [esp+0x30], xmm0
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 00728AFC movss [esp+0x1C], xmm0
    W32(c.esp + 0x20u, c.xmm[0].u[0]);  // 00728B02 movss [esp+0x20], xmm0
    c.edx = R32(0x921FDCu);  // 00728B08 mov edx, [0x00921FDC]
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 00728B0E movss [esp+0x24], xmm0
    c.eax = R32(c.edx + 0xA40u);  // 00728B14 mov eax, [edx+0xA40]
    Push(c, c.eax);  // 00728B1A push eax
    c.eax = c.esp + 0x2Cu;  // 00728B1B lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00728B1F push eax
    c.ecx = c.esp + 0x24u;  // 00728B20 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00728B24 push ecx
    c.edx = c.esp + 0x1Cu;  // 00728B25 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00728B29 push edx
    c.eax = c.esp + 0x24u;  // 00728B2A lea eax, [esp+0x24]
    Push(c, c.eax);  // 00728B2E push eax
    c.ecx = c.esp + 0x2Cu;  // 00728B2F lea ecx, [esp+0x2C]
    Push(c, c.ecx);  // 00728B33 push ecx
    CallAt(c, R32(0x9222FCu), 0x00728B3A);  // 00728B34 call [0x009222FC]
    c.edx = R32(0x921FDCu);  // 00728B3A mov edx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00728B40 add esp, 0x18
    c.ecx = c.esp + 0x18u;  // 00728B43 lea ecx, [esp+0x18]
    W32(c.edx + 0x9A0u, c.eax);  // 00728B47 mov [edx+0x9A0], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00728B4D mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00728B56);  // 00728B51 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00728B56 lea ecx, [esp+0x14]
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 00728B5A mov byte ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011D640, 0x00728B64);  // 00728B5F call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 00728B64 lea ecx, [esp+0x10]
    W32(c.esp + 0x3Cu, c.edi);  // 00728B68 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728B71);  // 00728B6C call 0x0011D640
    Push(c, 0x800968u);  // 00728B71 push 0x800968
    c.ecx = c.esp + 0x1Cu;  // 00728B76 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00728B7F);  // 00728B7A call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 00728B7F mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 00728B85 push ecx
    c.eax = c.esp + 0x1Cu;  // 00728B86 lea eax, [esp+0x1C]
    c.ecx = c.esp;  // 00728B8A mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00728B8C mov [esp+0x18], esp
    Push(c, c.eax);  // 00728B90 push eax
    W32(c.esp + 0x44u, 0x6u);  // 00728B91 mov dword ptr [esp+0x44], 0x06
    c.esi = c.esi + 0x988u;  // 00728B99 add esi, 0x988
    CallAt(c, 0x0011D5E0, 0x00728BA4);  // 00728B9F call 0x0011D5E0
    c.ecx = R32(c.esi);  // 00728BA4 mov ecx, [esi]
    Push(c, c.ecx);  // 00728BA6 push ecx
    CallAt(c, R32(0x922C44u), 0x00728BAD);  // 00728BA7 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00728BAD add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00728BB0 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 00728BB4 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728BBD);  // 00728BB8 call 0x0011D640
    Push(c, 0x800968u);  // 00728BBD push 0x800968
    c.ecx = c.esp + 0x1Cu;  // 00728BC2 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x00728BCB);  // 00728BC6 call 0x0011EB50
    c.esi = R32(0x921FDCu);  // 00728BCB mov esi, [0x00921FDC]
    Push(c, c.ecx);  // 00728BD1 push ecx
    c.edx = c.esp + 0x1Cu;  // 00728BD2 lea edx, [esp+0x1C]
    c.ecx = c.esp;  // 00728BD6 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 00728BD8 mov [esp+0x18], esp
    Push(c, c.edx);  // 00728BDC push edx
    W32(c.esp + 0x44u, 0x7u);  // 00728BDD mov dword ptr [esp+0x44], 0x07
    c.esi = c.esi + 0x9A0u;  // 00728BE5 add esi, 0x9A0
    CallAt(c, 0x0011D5E0, 0x00728BF0);  // 00728BEB call 0x0011D5E0
    c.eax = R32(c.esi);  // 00728BF0 mov eax, [esi]
    Push(c, c.eax);  // 00728BF2 push eax
    CallAt(c, R32(0x922C44u), 0x00728BF9);  // 00728BF3 call [0x00922C44]
    c.esp = c.esp + 0x8u;  // 00728BF9 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00728BFC lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 00728C00 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728C09);  // 00728C04 call 0x0011D640
    Push(c, 0x82DDA8u);  // 00728C09 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00728C0E lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00728C17);  // 00728C12 call 0x0011EB50
    c.ebx = 0x8u;  // 00728C17 mov ebx, 0x08
    Push(c, 0x81D148u);  // 00728C1C push 0x81D148
    c.ecx = c.esp + 0x1Cu;  // 00728C21 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 00728C25 mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00728C2E);  // 00728C29 call 0x0011EB50
    Push(c, 0x0u);  // 00728C2E push 0x00
    W8(c.esp + 0x40u, uint8_t(0x9u));  // 00728C30 mov byte ptr [esp+0x40], 0x09
    Push(c, 0x0u);  // 00728C35 push 0x00
    c.ecx = c.esp + 0x1Cu;  // 00728C37 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 00728C3B push ecx
    c.edx = c.esp + 0x24u;  // 00728C3C lea edx, [esp+0x24]
    Push(c, c.edx);  // 00728C40 push edx
    CallAt(c, R32(0x9221D0u), 0x00728C47);  // 00728C41 call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00728C47 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00728C4A lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 00728C4E mov [esp+0x0C], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00728C52 mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00728C5B);  // 00728C56 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00728C5B lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 00728C5F mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728C68);  // 00728C63 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 00728C68 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x988u);  // 00728C6D mov eax, [eax+0x988]
    Push(c, c.eax);  // 00728C73 push eax
    CallAt(c, 0x0011DB20, 0x00728C79);  // 00728C74 call 0x0011DB20
    c.esi = c.eax;  // 00728C79 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00728C7B add esp, 0x04
    if (c.esi == 0) {  // 00728C80 jnz 0x00728C87
        c.esi = 0x922E94u;  // 00728C82 mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00728C87 push 0xFD2768EA
    c.ecx = c.esi;  // 00728C8C mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00728C93);  // 00728C8E call 0x0011DB70
    if (c.eax == 0) {  // 00728C95 jnz 0x00728CA4
        Push(c, c.edi);  // 00728C97 push edi
        Push(c, 0xFD2768EAu);  // 00728C98 push 0xFD2768EA
        c.ecx = c.esi;  // 00728C9D mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00728CA4);  // 00728C9F call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xCu);  // 00728CA4 mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 00728CA8 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00728CAA mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x988u);  // 00728CB0 mov eax, [edx+0x988]
    c.ecx = c.esp + 0xCu;  // 00728CB6 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00728CBA push ecx
    Push(c, c.eax);  // 00728CBB push eax
    CallAt(c, R32(0x92287Cu), 0x00728CC2);  // 00728CBC call [0x0092287C]
    c.edx = R32(0x921FDCu);  // 00728CC2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x988u);  // 00728CC8 mov eax, [edx+0x988]
    Push(c, c.eax);  // 00728CCE push eax
    CallAt(c, R32(0x922880u), 0x00728CD5);  // 00728CCF call [0x00922880]
    c.eax = R32(0x921FDCu);  // 00728CD5 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x988u);  // 00728CDA mov esi, [eax+0x988]
    Push(c, 0x10u);  // 00728CE0 push 0x10
    CallAt(c, R32(0x922928u), 0x00728CE8);  // 00728CE2 call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00728CE8 add esp, 0x10
    if (c.eax != 0) {  // 00728CED jz 0x00728D08
        W32(c.eax, 0x7F4A1Cu);  // 00728CEF mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 00728CF5 mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 00728CFC mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x2EE0u);  // 00728CFF mov dword ptr [eax+0x0C], 0x2EE0
        goto loc_00728D0A;  // 00728D06 jmp 0x00728D0A
    }
    c.eax = 0u;  // 00728D08 xor eax, eax
loc_00728D0A:
    Push(c, 0x0u);  // 00728D0A push 0x00
    Push(c, c.eax);  // 00728D0C push eax
    Push(c, c.esi);  // 00728D0D push esi
    Push(c, 0x0u);  // 00728D0E push 0x00
    Push(c, 0x0u);  // 00728D10 push 0x00
    Push(c, 0x0u);  // 00728D12 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728D1A);  // 00728D14 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00728D1A mov ecx, [0x00921FDC]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 00728D20 mov bl, byte ptr [0x00922ED0]
    c.esi = R32(c.ecx + 0x988u);  // 00728D26 mov esi, [ecx+0x988]
    Push(c, 0x10u);  // 00728D2C push 0x10
    CallAt(c, R32(0x922928u), 0x00728D34);  // 00728D2E call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00728D34 add esp, 0x1C
    if (c.eax != 0) {  // 00728D39 jz 0x00728D50
        W32(c.eax, 0x7F4ADCu);  // 00728D3B mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 00728D41 mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.esi);  // 00728D48 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00728D4B mov byte ptr [eax+0x0C], bl
        goto loc_00728D52;  // 00728D4E jmp 0x00728D52
    }
    c.eax = 0u;  // 00728D50 xor eax, eax
loc_00728D52:
    Push(c, 0x0u);  // 00728D52 push 0x00
    Push(c, c.eax);  // 00728D54 push eax
    Push(c, c.esi);  // 00728D55 push esi
    Push(c, 0x0u);  // 00728D56 push 0x00
    Push(c, 0x0u);  // 00728D58 push 0x00
    Push(c, 0x0u);  // 00728D5A push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728D62);  // 00728D5C call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 00728D62 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x988u);  // 00728D68 mov eax, [edx+0x988]
    Push(c, c.eax);  // 00728D6E push eax
    CallAt(c, 0x0011DB20, 0x00728D74);  // 00728D6F call 0x0011DB20
    c.esi = c.eax;  // 00728D74 mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00728D76 add esp, 0x1C
    if (c.esi == 0) {  // 00728D7B jnz 0x00728D82
        c.esi = 0x922E94u;  // 00728D7D mov esi, 0x922E94
    }
    Push(c, 0xD5039844u);  // 00728D82 push 0xD5039844
    c.ecx = c.esi;  // 00728D87 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00728D8E);  // 00728D89 call 0x0011DB70
    if (c.eax == 0) {  // 00728D90 jnz 0x00728DAC
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00728D92 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 00728D97 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 00728D9B mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 00728D9F push ecx
        Push(c, 0xD5039844u);  // 00728DA0 push 0xD5039844
        c.ecx = c.esi;  // 00728DA5 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00728DAC);  // 00728DA7 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00728DAC mov byte ptr [eax], 0x00
    c.ecx = R32(0x921FDCu);  // 00728DAF mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00728DB5 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00728DB9 push edx
    c.ecx = c.ecx + 0x988u;  // 00728DBA add ecx, 0x988
    CallAt(c, 0x0011A170, 0x00728DC5);  // 00728DC0 call 0x0011A170
    Push(c, c.eax);  // 00728DC5 push eax
    c.eax = c.esp + 0x18u;  // 00728DC6 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00728DCA push eax
    W32(c.esp + 0x44u, 0xAu);  // 00728DCB mov dword ptr [esp+0x44], 0x0A
    CallAt(c, 0x0011D8B0, 0x00728DD8);  // 00728DD3 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00728DD8 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00728DDE add esp, 0x08
    Push(c, c.eax);  // 00728DE1 push eax
    c.ecx = c.ecx + 0x238u;  // 00728DE2 add ecx, 0x238
    CallAt(c, 0x00461120, 0x00728DED);  // 00728DE8 call 0x00461120
    c.ecx = R32(0x921FDCu);  // 00728DED mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0x988u);  // 00728DF3 mov ecx, [ecx+0x988]
    Push(c, c.eax);  // 00728DF9 push eax
    Push(c, c.ecx);  // 00728DFA push ecx
    CallAt(c, R32(0x9225F0u), 0x00728E01);  // 00728DFB call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 00728E01 add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 00728E04 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 00728E08 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728E11);  // 00728E0C call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00728E11 mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x988u);  // 00728E17 mov esi, [edx+0x988]
    Push(c, 0xCu);  // 00728E1D push 0x0C
    CallAt(c, R32(0x922928u), 0x00728E25);  // 00728E1F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00728E25 add esp, 0x04
    if (c.eax != 0) {  // 00728E2A jz 0x00728E3E
        W32(c.eax, 0x7F5BA0u);  // 00728E2C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x719FF0u);  // 00728E32 mov dword ptr [eax+0x04], 0x719FF0
        W32(c.eax + 0x8u, c.esi);  // 00728E39 mov [eax+0x08], esi
        goto loc_00728E40;  // 00728E3C jmp 0x00728E40
    }
    c.eax = 0u;  // 00728E3E xor eax, eax
loc_00728E40:
    Push(c, 0x0u);  // 00728E40 push 0x00
    Push(c, c.eax);  // 00728E42 push eax
    Push(c, c.esi);  // 00728E43 push esi
    Push(c, 0x0u);  // 00728E44 push 0x00
    Push(c, 0x0u);  // 00728E46 push 0x00
    Push(c, 0x0u);  // 00728E48 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728E50);  // 00728E4A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00728E50 add esp, 0x18
    Push(c, 0x82DDA8u);  // 00728E53 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 00728E58 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x00728E61);  // 00728E5C call 0x0011EB50
    c.ebx = 0xBu;  // 00728E61 mov ebx, 0x0B
    Push(c, 0x81D140u);  // 00728E66 push 0x81D140
    c.ecx = c.esp + 0x1Cu;  // 00728E6B lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebx);  // 00728E6F mov [esp+0x40], ebx
    CallAt(c, 0x0011EB50, 0x00728E78);  // 00728E73 call 0x0011EB50
    Push(c, 0x0u);  // 00728E78 push 0x00
    Push(c, 0x0u);  // 00728E7A push 0x00
    c.eax = c.esp + 0x1Cu;  // 00728E7C lea eax, [esp+0x1C]
    Push(c, c.eax);  // 00728E80 push eax
    c.ecx = c.esp + 0x24u;  // 00728E81 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 00728E85 push ecx
    W8(c.esp + 0x4Cu, uint8_t(0xCu));  // 00728E86 mov byte ptr [esp+0x4C], 0x0C
    CallAt(c, R32(0x9221D0u), 0x00728E91);  // 00728E8B call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 00728E91 add esp, 0x10
    c.ecx = c.esp + 0x18u;  // 00728E94 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, c.eax);  // 00728E98 mov [esp+0x0C], eax
    W8(c.esp + 0x3Cu, uint8_t((c.ebx & 0xFF)));  // 00728E9C mov byte ptr [esp+0x3C], bl
    CallAt(c, 0x0011D640, 0x00728EA5);  // 00728EA0 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 00728EA5 lea ecx, [esp+0x14]
    W32(c.esp + 0x3Cu, c.edi);  // 00728EA9 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x00728EB2);  // 00728EAD call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00728EB2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9A0u);  // 00728EB8 mov eax, [edx+0x9A0]
    Push(c, c.eax);  // 00728EBE push eax
    CallAt(c, 0x0011DB20, 0x00728EC4);  // 00728EBF call 0x0011DB20
    c.esi = c.eax;  // 00728EC4 mov esi, eax
    c.esp = c.esp + 0x4u;  // 00728EC6 add esp, 0x04
    if (c.esi == 0) {  // 00728ECB jnz 0x00728ED2
        c.esi = 0x922E94u;  // 00728ECD mov esi, 0x922E94
    }
    Push(c, 0xFD2768EAu);  // 00728ED2 push 0xFD2768EA
    c.ecx = c.esi;  // 00728ED7 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00728EDE);  // 00728ED9 call 0x0011DB70
    if (c.eax == 0) {  // 00728EE0 jnz 0x00728EEF
        Push(c, c.edi);  // 00728EE2 push edi
        Push(c, 0xFD2768EAu);  // 00728EE3 push 0xFD2768EA
        c.ecx = c.esi;  // 00728EE8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00728EEF);  // 00728EEA call 0x0011EA10
    }
    c.ecx = R32(c.esp + 0xCu);  // 00728EEF mov ecx, [esp+0x0C]
    W32(c.eax, c.ecx);  // 00728EF3 mov [eax], ecx
    c.edx = R32(0x921FDCu);  // 00728EF5 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9A0u);  // 00728EFB mov eax, [edx+0x9A0]
    c.ecx = c.esp + 0xCu;  // 00728F01 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00728F05 push ecx
    Push(c, c.eax);  // 00728F06 push eax
    CallAt(c, R32(0x92287Cu), 0x00728F0D);  // 00728F07 call [0x0092287C]
    c.edx = R32(0x921FDCu);  // 00728F0D mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9A0u);  // 00728F13 mov eax, [edx+0x9A0]
    Push(c, c.eax);  // 00728F19 push eax
    CallAt(c, R32(0x922880u), 0x00728F20);  // 00728F1A call [0x00922880]
    c.eax = R32(0x921FDCu);  // 00728F20 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x9A0u);  // 00728F25 mov esi, [eax+0x9A0]
    Push(c, 0x10u);  // 00728F2B push 0x10
    CallAt(c, R32(0x922928u), 0x00728F33);  // 00728F2D call [0x00922928]
    c.esp = c.esp + 0x10u;  // 00728F33 add esp, 0x10
    if (c.eax != 0) {  // 00728F38 jz 0x00728F53
        W32(c.eax, 0x7F4A1Cu);  // 00728F3A mov dword ptr [eax], 0x7F4A1C
        W32(c.eax + 0x4u, 0x167340u);  // 00728F40 mov dword ptr [eax+0x04], 0x167340
        W32(c.eax + 0x8u, c.esi);  // 00728F47 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x1F40u);  // 00728F4A mov dword ptr [eax+0x0C], 0x1F40
        goto loc_00728F55;  // 00728F51 jmp 0x00728F55
    }
    c.eax = 0u;  // 00728F53 xor eax, eax
loc_00728F55:
    Push(c, 0x0u);  // 00728F55 push 0x00
    Push(c, c.eax);  // 00728F57 push eax
    Push(c, c.esi);  // 00728F58 push esi
    Push(c, 0x0u);  // 00728F59 push 0x00
    Push(c, 0x0u);  // 00728F5B push 0x00
    Push(c, 0x0u);  // 00728F5D push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728F65);  // 00728F5F call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 00728F65 mov ecx, [0x00921FDC]
    SetLow8(c.ebx, uint32_t(R8(0x922ED0u)));  // 00728F6B mov bl, byte ptr [0x00922ED0]
    c.esi = R32(c.ecx + 0x9A0u);  // 00728F71 mov esi, [ecx+0x9A0]
    Push(c, 0x10u);  // 00728F77 push 0x10
    CallAt(c, R32(0x922928u), 0x00728F7F);  // 00728F79 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 00728F7F add esp, 0x1C
    if (c.eax != 0) {  // 00728F84 jz 0x00728F9B
        W32(c.eax, 0x7F4ADCu);  // 00728F86 mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x732A80u);  // 00728F8C mov dword ptr [eax+0x04], 0x732A80
        W32(c.eax + 0x8u, c.esi);  // 00728F93 mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 00728F96 mov byte ptr [eax+0x0C], bl
        goto loc_00728F9D;  // 00728F99 jmp 0x00728F9D
    }
    c.eax = 0u;  // 00728F9B xor eax, eax
loc_00728F9D:
    Push(c, 0x0u);  // 00728F9D push 0x00
    Push(c, c.eax);  // 00728F9F push eax
    Push(c, c.esi);  // 00728FA0 push esi
    Push(c, 0x0u);  // 00728FA1 push 0x00
    Push(c, 0x0u);  // 00728FA3 push 0x00
    Push(c, 0x0u);  // 00728FA5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x00728FAD);  // 00728FA7 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 00728FAD mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9A0u);  // 00728FB3 mov eax, [edx+0x9A0]
    Push(c, c.eax);  // 00728FB9 push eax
    CallAt(c, 0x0011DB20, 0x00728FBF);  // 00728FBA call 0x0011DB20
    c.esi = c.eax;  // 00728FBF mov esi, eax
    c.esp = c.esp + 0x1Cu;  // 00728FC1 add esp, 0x1C
    if (c.esi == 0) {  // 00728FC6 jnz 0x00728FCD
        c.esi = 0x922E94u;  // 00728FC8 mov esi, 0x922E94
    }
    Push(c, 0xD5039844u);  // 00728FCD push 0xD5039844
    c.ecx = c.esi;  // 00728FD2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x00728FD9);  // 00728FD4 call 0x0011DB70
    if (c.eax == 0) {  // 00728FDB jnz 0x00728FF7
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 00728FDD mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x18u, uint8_t((c.eax & 0xFF)));  // 00728FE2 mov byte ptr [esp+0x18], al
        c.ecx = R32(c.esp + 0x18u);  // 00728FE6 mov ecx, [esp+0x18]
        Push(c, c.ecx);  // 00728FEA push ecx
        Push(c, 0xD5039844u);  // 00728FEB push 0xD5039844
        c.ecx = c.esi;  // 00728FF0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x00728FF7);  // 00728FF2 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 00728FF7 mov byte ptr [eax], 0x00
    c.ecx = R32(0x921FDCu);  // 00728FFA mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x18u;  // 00729000 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00729004 push edx
    c.ecx = c.ecx + 0x9A0u;  // 00729005 add ecx, 0x9A0
    CallAt(c, 0x0011A170, 0x00729010);  // 0072900B call 0x0011A170
    Push(c, c.eax);  // 00729010 push eax
    c.eax = c.esp + 0x18u;  // 00729011 lea eax, [esp+0x18]
    Push(c, c.eax);  // 00729015 push eax
    W32(c.esp + 0x44u, 0xDu);  // 00729016 mov dword ptr [esp+0x44], 0x0D
    CallAt(c, 0x0011D8B0, 0x00729023);  // 0072901E call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00729023 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00729029 add esp, 0x08
    Push(c, c.eax);  // 0072902C push eax
    c.ecx = c.ecx + 0x238u;  // 0072902D add ecx, 0x238
    CallAt(c, 0x00461120, 0x00729038);  // 00729033 call 0x00461120
    c.ecx = R32(0x921FDCu);  // 00729038 mov ecx, [0x00921FDC]
    c.ecx = R32(c.ecx + 0x9A0u);  // 0072903E mov ecx, [ecx+0x9A0]
    Push(c, c.eax);  // 00729044 push eax
    Push(c, c.ecx);  // 00729045 push ecx
    CallAt(c, R32(0x9225F0u), 0x0072904C);  // 00729046 call [0x009225F0]
    c.esp = c.esp + 0x8u;  // 0072904C add esp, 0x08
    c.ecx = c.esp + 0x18u;  // 0072904F lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.edi);  // 00729053 mov [esp+0x3C], edi
    CallAt(c, 0x0011D640, 0x0072905C);  // 00729057 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072905C mov edx, [0x00921FDC]
    c.esi = R32(c.edx + 0x9A0u);  // 00729062 mov esi, [edx+0x9A0]
    Push(c, 0xCu);  // 00729068 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729070);  // 0072906A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729070 add esp, 0x04
    if (c.eax != 0) {  // 00729075 jz 0x00729089
        W32(c.eax, 0x7F5BA0u);  // 00729077 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x719FF0u);  // 0072907D mov dword ptr [eax+0x04], 0x719FF0
        W32(c.eax + 0x8u, c.esi);  // 00729084 mov [eax+0x08], esi
        goto loc_0072908B;  // 00729087 jmp 0x0072908B
    }
    c.eax = 0u;  // 00729089 xor eax, eax
loc_0072908B:
    Push(c, 0x0u);  // 0072908B push 0x00
    Push(c, c.eax);  // 0072908D push eax
    Push(c, c.esi);  // 0072908E push esi
    Push(c, 0x0u);  // 0072908F push 0x00
    Push(c, 0x0u);  // 00729091 push 0x00
    Push(c, 0x0u);  // 00729093 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072909B);  // 00729095 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072909B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007290A0 add esp, 0x18
    if (c.eax != 0) {  // 007290A5 jz 0x007290AC
        c.eax = c.eax + 0x4u;  // 007290A7 add eax, 0x04
        goto loc_007290AE;  // 007290AA jmp 0x007290AE
    }
    c.eax = 0u;  // 007290AC xor eax, eax
loc_007290AE:
    c.esi = R32(c.eax);  // 007290AE mov esi, [eax]
    Push(c, 0xCu);  // 007290B0 push 0x0C
    CallAt(c, R32(0x922928u), 0x007290B8);  // 007290B2 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007290B8 add esp, 0x04
    if (c.eax != 0) {  // 007290BD jz 0x007290D1
        W32(c.eax, 0x7F5BA0u);  // 007290BF mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3600u);  // 007290C5 mov dword ptr [eax+0x04], 0x6D3600
        W32(c.eax + 0x8u, c.esi);  // 007290CC mov [eax+0x08], esi
        goto loc_007290D3;  // 007290CF jmp 0x007290D3
    }
    c.eax = 0u;  // 007290D1 xor eax, eax
loc_007290D3:
    Push(c, 0x0u);  // 007290D3 push 0x00
    Push(c, c.eax);  // 007290D5 push eax
    Push(c, c.esi);  // 007290D6 push esi
    Push(c, 0x0u);  // 007290D7 push 0x00
    Push(c, 0x0u);  // 007290D9 push 0x00
    Push(c, 0x0u);  // 007290DB push 0x00
    CallAt(c, R32(0x92216Cu), 0x007290E3);  // 007290DD call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 007290E3 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007290E8 add esp, 0x18
    if (c.eax != 0) {  // 007290ED jz 0x007290F4
        c.eax = c.eax + 0x4u;  // 007290EF add eax, 0x04
        goto loc_007290F6;  // 007290F2 jmp 0x007290F6
    }
    c.eax = 0u;  // 007290F4 xor eax, eax
loc_007290F6:
    c.esi = R32(c.eax);  // 007290F6 mov esi, [eax]
    Push(c, 0xCu);  // 007290F8 push 0x0C
    CallAt(c, R32(0x922928u), 0x00729100);  // 007290FA call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00729100 add esp, 0x04
    if (c.eax != 0) {  // 00729105 jz 0x00729119
        W32(c.eax, 0x7F5BA0u);  // 00729107 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D3680u);  // 0072910D mov dword ptr [eax+0x04], 0x6D3680
        W32(c.eax + 0x8u, c.esi);  // 00729114 mov [eax+0x08], esi
        goto loc_0072911B;  // 00729117 jmp 0x0072911B
    }
    c.eax = 0u;  // 00729119 xor eax, eax
loc_0072911B:
    Push(c, 0x0u);  // 0072911B push 0x00
    Push(c, c.eax);  // 0072911D push eax
    Push(c, c.esi);  // 0072911E push esi
    Push(c, 0x0u);  // 0072911F push 0x00
    Push(c, 0x0u);  // 00729121 push 0x00
    Push(c, 0x0u);  // 00729123 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072912B);  // 00729125 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072912B mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x988u);  // 00729130 mov esi, [eax+0x988]
    Push(c, 0x14u);  // 00729136 push 0x14
    c.edi = c.eax + 0x7F8u;  // 00729138 lea edi, [eax+0x7F8]
    c.ebx = c.eax + 0xA3Cu;  // 0072913E lea ebx, [eax+0xA3C]
    CallAt(c, R32(0x922928u), 0x0072914A);  // 00729144 call [0x00922928]
    c.esp = c.esp + 0x1Cu;  // 0072914A add esp, 0x1C
    if (c.eax != 0) {  // 0072914F jz 0x0072916D
        W32(c.eax, 0x7F4A10u);  // 00729151 mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6DED20u);  // 00729157 mov dword ptr [eax+0x04], 0x6DED20
        W32(c.eax + 0x8u, c.esi);  // 0072915E mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 00729161 mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 00729163 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 00729166 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 00729168 mov [eax+0x10], edx
        goto loc_0072916F;  // 0072916B jmp 0x0072916F
    }
    c.eax = 0u;  // 0072916D xor eax, eax
loc_0072916F:
    Push(c, 0x0u);  // 0072916F push 0x00
    Push(c, c.eax);  // 00729171 push eax
    Push(c, c.esi);  // 00729172 push esi
    Push(c, 0x0u);  // 00729173 push 0x00
    Push(c, 0x0u);  // 00729175 push 0x00
    Push(c, 0x0u);  // 00729177 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072917F);  // 00729179 call [0x0092216C]
    Push(c, 0x41200000u);  // 0072917F push 0x41200000
    CallAt(c, 0x0011E4F0, 0x00729189);  // 00729184 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00729189 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0x9A0u);  // 0072918E mov esi, [eax+0x9A0]
    Push(c, 0x14u);  // 00729194 push 0x14
    c.edi = c.eax + 0x9CCu;  // 00729196 lea edi, [eax+0x9CC]
    c.ebx = c.eax + 0xA3Cu;  // 0072919C lea ebx, [eax+0xA3C]
    CallAt(c, R32(0x922928u), 0x007291A8);  // 007291A2 call [0x00922928]
    c.esp = c.esp + 0x20u;  // 007291A8 add esp, 0x20
    if (c.eax != 0) {  // 007291AD jz 0x007291CB
        W32(c.eax, 0x7F4A10u);  // 007291AF mov dword ptr [eax], 0x7F4A10
        W32(c.eax + 0x4u, 0x6DED20u);  // 007291B5 mov dword ptr [eax+0x04], 0x6DED20
        W32(c.eax + 0x8u, c.esi);  // 007291BC mov [eax+0x08], esi
        c.ecx = R32(c.ebx);  // 007291BF mov ecx, [ebx]
        W32(c.eax + 0xCu, c.ecx);  // 007291C1 mov [eax+0x0C], ecx
        c.edx = R32(c.edi);  // 007291C4 mov edx, [edi]
        W32(c.eax + 0x10u, c.edx);  // 007291C6 mov [eax+0x10], edx
        goto loc_007291CD;  // 007291C9 jmp 0x007291CD
    }
    c.eax = 0u;  // 007291CB xor eax, eax
loc_007291CD:
    Push(c, 0x0u);  // 007291CD push 0x00
    Push(c, c.eax);  // 007291CF push eax
    Push(c, c.esi);  // 007291D0 push esi
    Push(c, 0x0u);  // 007291D1 push 0x00
    Push(c, 0x0u);  // 007291D3 push 0x00
    Push(c, 0x0u);  // 007291D5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007291DD);  // 007291D7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x4Cu);  // 007291DD mov ecx, [esp+0x4C]
    c.esp = c.esp + 0x18u;  // 007291E1 add esp, 0x18
    c.edi = Pop(c);  // 007291E4 pop edi
    c.esi = Pop(c);  // 007291E5 pop esi
    W32(c.fs_base, c.ecx);  // 007291E6 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 007291ED pop ebx
    c.esp = c.esp + 0x34u;  // 007291EE add esp, 0x34
    return Ret(c);  // 007291F1 ret
}

// BroLvl_mons1_Event5MillSpots_RunOnLoop_72D270 (0072D270): the texts targetname, delaney_spot11, mclaughlin, event5_mill_spot5, event6_in_position, event5_mill_spot, event5_mill_mgDeferNode; calls ScriptString_FromText, ScriptString_Release, BroLvl_mons1_DelaneySpot, ScriptString_Copy, BroLvl_mons1_DynArray_Resize_PtrVector_Assign_PROLOGUE_45C270_6F2D50, Scr_StartThread_ent_str_f_f_ORAN, DynArray_Resize, ScrHandle_GetString2B50, ScriptString_Equals, BroLvl_mons1_SnyderTargetnameLoop, Scr_StartThread_ent_str_f_f_MONS1_73AD80, ScrString_AppendInt, ScrHandle_GetString2AA0, Scr_WaitTillTimeout, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_AliveLoopA; the script interface's 0x9221CC, 0x922C8C, 0x922D4C, 0x9221C4, 0x922928, 0x92216C, 0x9221A4, 0x9223A0; a loop; an SEH frame
void BroLvl_mons1_Event5MillSpots_RunOnLoop_72D270(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0072D270 push 0xFFFFFFFF
    Push(c, 0x364692u);  // 0072D272 push 0x364692
    c.eax = R32(c.fs_base);  // 0072D277 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072D27D push eax
    W32(c.fs_base, c.esp);  // 0072D27E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x3Cu;  // 0072D285 sub esp, 0x3C
    Push(c, c.ebx);  // 0072D288 push ebx
    Push(c, c.ebp);  // 0072D289 push ebp
    Push(c, c.esi);  // 0072D28A push esi
    Push(c, c.edi);  // 0072D28B push edi
    Push(c, 0x82DDA8u);  // 0072D28C push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0072D291 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0072D29A);  // 0072D295 call 0x0011EB50
    c.edi = 0u;  // 0072D29A xor edi, edi
    Push(c, 0x81D384u);  // 0072D29C push 0x81D384
    c.ecx = c.esp + 0x1Cu;  // 0072D2A1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x58u, c.edi);  // 0072D2A5 mov [esp+0x58], edi
    CallAt(c, 0x0011EB50, 0x0072D2AE);  // 0072D2A9 call 0x0011EB50
    Push(c, c.edi);  // 0072D2AE push edi
    Push(c, c.edi);  // 0072D2AF push edi
    c.eax = c.esp + 0x24u;  // 0072D2B0 lea eax, [esp+0x24]
    Push(c, c.eax);  // 0072D2B4 push eax
    c.ecx = c.esp + 0x24u;  // 0072D2B5 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072D2B9 push ecx
    W8(c.esp + 0x64u, uint8_t(0x1u));  // 0072D2BA mov byte ptr [esp+0x64], 0x01
    CallAt(c, R32(0x9221CCu), 0x0072D2C5);  // 0072D2BF call [0x009221CC]
    c.esi = c.eax;  // 0072D2C5 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0072D2C7 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0072D2CA add esp, 0x10
    ua = c.esi; ub = c.ebp;
    W32(c.esp + 0x14u, c.esi);  // 0072D2CF mov [esp+0x14], esi
    if (ua == ub) {  // 0072D2D3 jnz 0x0072D2DB
        c.esi = 0u;  // 0072D2D5 xor esi, esi
        W32(c.esp + 0x14u, c.esi);  // 0072D2D7 mov [esp+0x14], esi
    }
    c.ecx = c.esp + 0x18u;  // 0072D2DB lea ecx, [esp+0x18]
    W8(c.esp + 0x54u, uint8_t(0x0u));  // 0072D2DF mov byte ptr [esp+0x54], 0x00
    CallAt(c, 0x0011D640, 0x0072D2E9);  // 0072D2E4 call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0072D2E9 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebp);  // 0072D2ED mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0072D2F6);  // 0072D2F1 call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072D2F6 mov ecx, [0x00921FDC]
    if (c.ecx != c.edi) {  // 0072D2FE jz 0x0072D305
        c.ecx = c.ecx + 0x4u;  // 0072D300 add ecx, 0x04
        goto loc_0072D307;  // 0072D303 jmp 0x0072D307
    }
    c.ecx = 0u;  // 0072D305 xor ecx, ecx
loc_0072D307:
    Push(c, c.ecx);  // 0072D307 push ecx
    c.eax = c.esp;  // 0072D308 mov eax, esp
    W8(c.eax, uint8_t(0x1u));  // 0072D30A mov byte ptr [eax], 0x01
    W32(c.esp + 0x48u, c.esp);  // 0072D30D mov [esp+0x48], esp
    Push(c, c.ecx);  // 0072D311 push ecx
    c.eax = c.esp;  // 0072D312 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0072D314 mov [esp+0x4C], esp
    W32(c.eax, 0xBu);  // 0072D318 mov dword ptr [eax], 0x0B
    c.edx = R32(c.ecx);  // 0072D31E mov edx, [ecx]
    Push(c, c.ecx);  // 0072D320 push ecx
    c.eax = c.esp;  // 0072D321 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0072D323 mov [esp+0x50], esp
    W32(c.eax, c.edx);  // 0072D327 mov [eax], edx
    CallAt(c, 0x006F5910, 0x0072D32E);  // 0072D329 call 0x006F5910
    c.esp = c.esp + 0xCu;  // 0072D32E add esp, 0x0C
    Push(c, c.esi);  // 0072D331 push esi
    Push(c, c.ecx);  // 0072D332 push ecx
    c.ecx = c.esp;  // 0072D333 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0072D335 mov [esp+0x4C], esp
    Push(c, 0x922E90u);  // 0072D339 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0072D343);  // 0072D33E call 0x0011D5E0
    c.eax = 0xEAD40C38u;  // 0072D343 mov eax, 0xEAD40C38
    Push(c, c.eax);  // 0072D348 push eax
    Push(c, c.ecx);  // 0072D349 push ecx
    c.ecx = R32(0x921FDCu);  // 0072D34A mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 0072D350 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 0072D356 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0072D358 mov [esp+0x54], esp
    W32(c.eax, c.edx);  // 0072D35C mov [eax], edx
    CallAt(c, 0x006F2D50, 0x0072D363);  // 0072D35E call 0x006F2D50
    c.edx = R32(0x921FDCu);  // 0072D363 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 0072D369 add esp, 0x10
    c.eax = c.esp + 0x14u;  // 0072D36C lea eax, [esp+0x14]
    Push(c, c.eax);  // 0072D370 push eax
    Push(c, 0x922E90u);  // 0072D371 push 0x922E90
    c.ecx = c.esp + 0x38u;  // 0072D376 lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0072D37A push ecx
    Push(c, c.ecx);  // 0072D37B push ecx
    c.ecx = R32(c.edx + 0xA78u);  // 0072D37C mov ecx, [edx+0xA78]
    c.eax = c.esp;  // 0072D382 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 0072D384 mov [esp+0x54], esp
    Push(c, 0x6EE880u);  // 0072D388 push 0x6EE880
    Push(c, c.edi);  // 0072D38D push edi
    Push(c, c.edi);  // 0072D38E push edi
    Push(c, c.edi);  // 0072D38F push edi
    Push(c, c.edi);  // 0072D390 push edi
    W32(c.esp + 0x54u, 0xEAD40C38u);  // 0072D391 mov dword ptr [esp+0x54], 0xEAD40C38
    W32(c.eax, c.ecx);  // 0072D399 mov [eax], ecx
    CallAt(c, 0x004B05C0, 0x0072D3A0);  // 0072D39B call 0x004B05C0
    c.esi = R32(0x921FDCu);  // 0072D3A0 mov esi, [0x00921FDC]
    c.eax = R32(c.esi + 0xA6Cu);  // 0072D3A6 mov eax, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D3AC add esi, 0xA64
    c.esp = c.esp + 0x24u;  // 0072D3B2 add esp, 0x24
    if (c.eax <= c.edi) {  // 0072D3B7 jnbe 0x0072D3C4
        Push(c, 0x4u);  // 0072D3B9 push 0x04
        Push(c, 0x1u);  // 0072D3BB push 0x01
        c.ecx = c.esi;  // 0072D3BD mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D3C4);  // 0072D3BF call 0x00015A90
    }
    c.esi = R32(c.esi);  // 0072D3C4 mov esi, [esi]
    c.edx = c.esp + 0x30u;  // 0072D3C6 lea edx, [esp+0x30]
    Push(c, c.edx);  // 0072D3CA push edx
    c.ecx = c.esi;  // 0072D3CB mov ecx, esi
    CallAt(c, 0x00119EF0, 0x0072D3D2);  // 0072D3CD call 0x00119EF0
    Push(c, 0x81AA0Cu);  // 0072D3D2 push 0x81AA0C
    Push(c, c.eax);  // 0072D3D7 push eax
    W32(c.esp + 0x5Cu, 0x2u);  // 0072D3D8 mov dword ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011D7C0, 0x0072D3E5);  // 0072D3E0 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 0072D3E5 add esp, 0x08
    c.ecx = c.esp + 0x30u;  // 0072D3E8 lea ecx, [esp+0x30]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 0072D3EC mov bl, al
    W32(c.esp + 0x54u, c.ebp);  // 0072D3EE mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0072D3F7);  // 0072D3F2 call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_0072D41E;  // 0072D3F9 jz 0x0072D41E
    c.eax = R32(0x921FDCu);  // 0072D3FB mov eax, [0x00921FDC]
    if (c.eax != c.edi) {  // 0072D402 jz 0x0072D409
        c.eax = c.eax + 0x4u;  // 0072D404 add eax, 0x04
        goto loc_0072D40B;  // 0072D407 jmp 0x0072D40B
    }
    c.eax = 0u;  // 0072D409 xor eax, eax
loc_0072D40B:
    c.eax = R32(c.eax);  // 0072D40B mov eax, [eax]
    Push(c, c.ecx);  // 0072D40D push ecx
    c.ecx = c.esp;  // 0072D40E mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 0072D410 mov [esp+0x48], esp
    W32(c.ecx, c.eax);  // 0072D414 mov [ecx], eax
    CallAt(c, 0x006E9140, 0x0072D41B);  // 0072D416 call 0x006E9140
    c.esp = c.esp + 0x4u;  // 0072D41B add esp, 0x04
loc_0072D41E:
    c.ecx = R32(0x921FDCu);  // 0072D41E mov ecx, [0x00921FDC]
    W8(c.ecx + 0x260u, uint8_t(0x0u));  // 0072D424 mov byte ptr [ecx+0x260], 0x00
    c.edx = R32(0x921FDCu);  // 0072D42B mov edx, [0x00921FDC]
    W32(c.edx + 0xA18u, c.edi);  // 0072D431 mov [edx+0xA18], edi
    c.eax = R32(0x921FDCu);  // 0072D437 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0xA6Cu);  // 0072D43C mov ecx, [eax+0xA6C]
    c.edx = 0u;  // 0072D442 xor edx, edx
    SetLow8(c.edx, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 0072D446 setnle dl
    c.ecx = c.edx;  // 0072D449 mov ecx, edx
    if (c.ecx == c.edi) goto loc_0072D891;  // 0072D44D jz 0x0072D891
    c.ebx = 0u;  // 0072D453 xor ebx, ebx
    W32(c.esp + 0x30u, c.ebx);  // 0072D455 mov [esp+0x30], ebx
    c.edi = 0x1u;  // 0072D459 mov edi, 0x01
    c.edi = c.edi;  // 0072D45E mov edi, edi
loc_0072D460:
    W32(c.eax + 0xA18u, R32(c.eax + 0xA18u) + 1u);  // 0072D460 inc [eax+0xA18]
    c.esi = R32(0x921FDCu);  // 0072D466 mov esi, [0x00921FDC]
    c.eax = R32(c.esi + 0xA6Cu);  // 0072D46C mov eax, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D472 add esi, 0xA64
    c.ebp = c.edi - 0x1u;  // 0072D478 lea ebp, [edi-0x01]
    if (c.ebp >= c.eax) {  // 0072D47D jb 0x0072D48B
        c.eax = c.edi + 0x3u;  // 0072D47F lea eax, [edi+0x03]
        Push(c, c.eax);  // 0072D482 push eax
        Push(c, c.edi);  // 0072D483 push edi
        c.ecx = c.esi;  // 0072D484 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D48B);  // 0072D486 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072D48B mov eax, [esi]
    c.ecx = R32(c.eax + c.ebx * 1);  // 0072D48D mov ecx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0072D490 add eax, ebx
    Push(c, 0x4A45C100u);  // 0072D492 push 0x4A45C100
    Push(c, c.ecx);  // 0072D497 push ecx
    CallAt(c, R32(0x922C8Cu), 0x0072D49E);  // 0072D498 call [0x00922C8C]
    c.esi = R32(0x921FDCu);  // 0072D49E mov esi, [0x00921FDC]
    c.eax = R32(c.esi + 0xA6Cu);  // 0072D4A4 mov eax, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D4AA add esi, 0xA64
    c.esp = c.esp + 0x8u;  // 0072D4B0 add esp, 0x08
    if (c.ebp >= c.eax) {  // 0072D4B5 jb 0x0072D4C3
        c.edx = c.edi + 0x3u;  // 0072D4B7 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0072D4BA push edx
        Push(c, c.edi);  // 0072D4BB push edi
        c.ecx = c.esi;  // 0072D4BC mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D4C3);  // 0072D4BE call 0x00015A90
    }
    c.ecx = R32(c.esi);  // 0072D4C3 mov ecx, [esi]
    c.eax = c.esp + 0x34u;  // 0072D4C5 lea eax, [esp+0x34]
    c.ecx = c.ecx + c.ebx;  // 0072D4C9 add ecx, ebx
    Push(c, c.eax);  // 0072D4CB push eax
    CallAt(c, 0x00119EF0, 0x0072D4D1);  // 0072D4CC call 0x00119EF0
    Push(c, 0x81AA0Cu);  // 0072D4D1 push 0x81AA0C
    Push(c, c.eax);  // 0072D4D6 push eax
    W32(c.esp + 0x5Cu, 0x3u);  // 0072D4D7 mov dword ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011D7C0, 0x0072D4E4);  // 0072D4DF call 0x0011D7C0
    c.esi = c.esi | 0xFFFFFFFFu;  // 0072D4E4 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x8u;  // 0072D4E7 add esp, 0x08
    c.ecx = c.esp + 0x34u;  // 0072D4EA lea ecx, [esp+0x34]
    W8(c.esp + 0x13u, uint8_t((c.eax & 0xFF)));  // 0072D4EE mov byte ptr [esp+0x13], al
    W32(c.esp + 0x54u, c.esi);  // 0072D4F2 mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0072D4FB);  // 0072D4F6 call 0x0011D640
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x13u)));  // 0072D4FB mov al, byte ptr [esp+0x13]
    if ((c.eax & 0xFF) == 0) goto loc_0072D642;  // 0072D501 jz 0x0072D642
    c.esi = R32(0x921FDCu);  // 0072D507 mov esi, [0x00921FDC]
    c.eax = R32(c.esi + 0xA6Cu);  // 0072D50D mov eax, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D513 add esi, 0xA64
    if (c.ebp >= c.eax) {  // 0072D51B jb 0x0072D529
        c.ecx = c.edi + 0x3u;  // 0072D51D lea ecx, [edi+0x03]
        Push(c, c.ecx);  // 0072D520 push ecx
        Push(c, c.edi);  // 0072D521 push edi
        c.ecx = c.esi;  // 0072D522 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D529);  // 0072D524 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072D529 mov eax, [esi]
    c.edx = R32(c.eax + c.ebx * 1);  // 0072D52B mov edx, [eax+ebx*1]
    c.eax = c.eax + c.ebx;  // 0072D52E add eax, ebx
    Push(c, 0x1u);  // 0072D530 push 0x01
    Push(c, c.edx);  // 0072D532 push edx
    CallAt(c, R32(0x922D4Cu), 0x0072D539);  // 0072D533 call [0x00922D4C]
    c.esp = c.esp + 0x8u;  // 0072D539 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0072D53C push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0072D541 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072D54A);  // 0072D545 call 0x0011EB50
    Push(c, 0x81A724u);  // 0072D54A push 0x81A724
    c.ecx = c.esp + 0x20u;  // 0072D54F lea ecx, [esp+0x20]
    W32(c.esp + 0x58u, 0x4u);  // 0072D553 mov dword ptr [esp+0x58], 0x04
    CallAt(c, 0x0011EB50, 0x0072D560);  // 0072D55B call 0x0011EB50
    Push(c, 0x0u);  // 0072D560 push 0x00
    Push(c, 0x0u);  // 0072D562 push 0x00
    c.eax = c.esp + 0x20u;  // 0072D564 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0072D568 push eax
    c.ecx = c.esp + 0x28u;  // 0072D569 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 0072D56D push ecx
    W8(c.esp + 0x64u, uint8_t(0x5u));  // 0072D56E mov byte ptr [esp+0x64], 0x05
    CallAt(c, R32(0x9221CCu), 0x0072D579);  // 0072D573 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072D579 add esp, 0x10
    if (c.eax == 0xFFFFFFFFu) {  // 0072D57F jnz 0x0072D583
        c.eax = 0u;  // 0072D581 xor eax, eax
    }
    c.ecx = c.esp + 0x1Cu;  // 0072D583 lea ecx, [esp+0x1C]
    W32(c.esp + 0x14u, c.eax);  // 0072D587 mov [esp+0x14], eax
    W8(c.esp + 0x54u, uint8_t(0x4u));  // 0072D58B mov byte ptr [esp+0x54], 0x04
    CallAt(c, 0x0011D640, 0x0072D595);  // 0072D590 call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0072D595 lea ecx, [esp+0x18]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0072D599 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072D5A6);  // 0072D5A1 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072D5A6 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072D5AD jz 0x0072D5B8
        c.eax = c.eax + 0x4u;  // 0072D5AF add eax, 0x04
        W32(c.esp + 0x20u, c.eax);  // 0072D5B2 mov [esp+0x20], eax
        goto loc_0072D5C0;  // 0072D5B6 jmp 0x0072D5C0
    }
    W32(c.esp + 0x20u, 0x0u);  // 0072D5B8 mov dword ptr [esp+0x20], 0x00
loc_0072D5C0:
    Push(c, 0x81D52Cu);  // 0072D5C0 push 0x81D52C
    c.ecx = c.esp + 0x3Cu;  // 0072D5C5 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0072D5CE);  // 0072D5C9 call 0x0011EB50
    c.ebp = c.eax;  // 0072D5CE mov ebp, eax
    c.esi = R32(0x921FDCu);  // 0072D5D0 mov esi, [0x00921FDC]
    c.ecx = R32(c.esi + 0xA6Cu);  // 0072D5D6 mov ecx, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D5DC add esi, 0xA64
    c.eax = c.edi - 0x1u;  // 0072D5E2 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x54u, 0x6u);  // 0072D5E7 mov dword ptr [esp+0x54], 0x06
    if (ua >= ub) {  // 0072D5EF jb 0x0072D5FD
        c.edx = c.edi + 0x3u;  // 0072D5F1 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0072D5F4 push edx
        Push(c, c.edi);  // 0072D5F5 push edi
        c.ecx = c.esi;  // 0072D5F6 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D5FD);  // 0072D5F8 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072D5FD mov eax, [esi]
    c.edx = R32(c.esp + 0x20u);  // 0072D5FF mov edx, [esp+0x20]
    Push(c, c.ebp);  // 0072D603 push ebp
    c.ecx = c.esp + 0x18u;  // 0072D604 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072D608 push ecx
    c.eax = c.eax + c.ebx;  // 0072D609 add eax, ebx
    Push(c, c.eax);  // 0072D60B push eax
    Push(c, c.ecx);  // 0072D60C push ecx
    c.ecx = R32(c.edx);  // 0072D60D mov ecx, [edx]
    c.eax = c.esp;  // 0072D60F mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072D611 mov [esp+0x40], esp
    Push(c, 0x6E4CA0u);  // 0072D615 push 0x6E4CA0
    Push(c, 0x0u);  // 0072D61A push 0x00
    Push(c, 0x0u);  // 0072D61C push 0x00
    Push(c, 0x0u);  // 0072D61E push 0x00
    Push(c, 0x0u);  // 0072D620 push 0x00
    W32(c.eax, c.ecx);  // 0072D622 mov [eax], ecx
    CallAt(c, 0x0073AD80, 0x0072D629);  // 0072D624 call 0x0073AD80
    c.esp = c.esp + 0x24u;  // 0072D629 add esp, 0x24
    c.ecx = c.esp + 0x38u;  // 0072D62C lea ecx, [esp+0x38]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0072D630 mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072D63D);  // 0072D638 call 0x0011D640
    goto loc_0072D868;  // 0072D63D jmp 0x0072D868
loc_0072D642:
    Push(c, 0x82DDA8u);  // 0072D642 push 0x82DDA8
    c.ecx = c.esp + 0x28u;  // 0072D647 lea ecx, [esp+0x28]
    CallAt(c, 0x0011EB50, 0x0072D650);  // 0072D64B call 0x0011EB50
    Push(c, c.edi);  // 0072D650 push edi
    c.edx = c.esp + 0x40u;  // 0072D651 lea edx, [esp+0x40]
    Push(c, 0x81D518u);  // 0072D655 push 0x81D518
    Push(c, c.edx);  // 0072D65A push edx
    W32(c.esp + 0x60u, 0x7u);  // 0072D65B mov dword ptr [esp+0x60], 0x07
    CallAt(c, 0x0011A7D0, 0x0072D668);  // 0072D663 call 0x0011A7D0
    Push(c, 0x0u);  // 0072D668 push 0x00
    Push(c, 0x0u);  // 0072D66A push 0x00
    c.ecx = c.esp + 0x38u;  // 0072D66C lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 0072D670 push ecx
    Push(c, c.eax);  // 0072D671 push eax
    W8(c.esp + 0x70u, uint8_t(0x8u));  // 0072D672 mov byte ptr [esp+0x70], 0x08
    CallAt(c, R32(0x9221CCu), 0x0072D67D);  // 0072D677 call [0x009221CC]
    c.esp = c.esp + 0x1Cu;  // 0072D67D add esp, 0x1C
    if (c.eax == c.esi) {  // 0072D682 jnz 0x0072D686
        c.eax = 0u;  // 0072D684 xor eax, eax
    }
    c.ecx = c.esp + 0x3Cu;  // 0072D686 lea ecx, [esp+0x3C]
    W32(c.esp + 0x14u, c.eax);  // 0072D68A mov [esp+0x14], eax
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0072D68E mov byte ptr [esp+0x54], 0x07
    CallAt(c, 0x0011D640, 0x0072D698);  // 0072D693 call 0x0011D640
    c.ecx = c.esp + 0x24u;  // 0072D698 lea ecx, [esp+0x24]
    W32(c.esp + 0x54u, c.esi);  // 0072D69C mov [esp+0x54], esi
    CallAt(c, 0x0011D640, 0x0072D6A5);  // 0072D6A0 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072D6A5 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072D6AC jz 0x0072D6B7
        c.eax = c.eax + 0x4u;  // 0072D6AE add eax, 0x04
        W32(c.esp + 0x20u, c.eax);  // 0072D6B1 mov [esp+0x20], eax
        goto loc_0072D6BF;  // 0072D6B5 jmp 0x0072D6BF
    }
    W32(c.esp + 0x20u, 0x0u);  // 0072D6B7 mov dword ptr [esp+0x20], 0x00
loc_0072D6BF:
    Push(c, 0x81D52Cu);  // 0072D6BF push 0x81D52C
    c.ecx = c.esp + 0x44u;  // 0072D6C4 lea ecx, [esp+0x44]
    CallAt(c, 0x0011EB50, 0x0072D6CD);  // 0072D6C8 call 0x0011EB50
    c.ebp = c.eax;  // 0072D6CD mov ebp, eax
    c.esi = R32(0x921FDCu);  // 0072D6CF mov esi, [0x00921FDC]
    c.ecx = R32(c.esi + 0xA6Cu);  // 0072D6D5 mov ecx, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D6DB add esi, 0xA64
    c.eax = c.edi - 0x1u;  // 0072D6E1 lea eax, [edi-0x01]
    ua = c.eax; ub = c.ecx;
    W32(c.esp + 0x54u, 0x9u);  // 0072D6E6 mov dword ptr [esp+0x54], 0x09
    if (ua >= ub) {  // 0072D6EE jb 0x0072D6FC
        c.edx = c.edi + 0x3u;  // 0072D6F0 lea edx, [edi+0x03]
        Push(c, c.edx);  // 0072D6F3 push edx
        Push(c, c.edi);  // 0072D6F4 push edi
        c.ecx = c.esi;  // 0072D6F5 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D6FC);  // 0072D6F7 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072D6FC mov eax, [esi]
    c.edx = R32(c.esp + 0x20u);  // 0072D6FE mov edx, [esp+0x20]
    Push(c, c.ebp);  // 0072D702 push ebp
    c.ecx = c.esp + 0x18u;  // 0072D703 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0072D707 push ecx
    c.eax = c.eax + c.ebx;  // 0072D708 add eax, ebx
    Push(c, c.eax);  // 0072D70A push eax
    Push(c, c.ecx);  // 0072D70B push ecx
    c.ecx = R32(c.edx);  // 0072D70C mov ecx, [edx]
    c.eax = c.esp;  // 0072D70E mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 0072D710 mov [esp+0x58], esp
    Push(c, 0x6E4CA0u);  // 0072D714 push 0x6E4CA0
    Push(c, 0x0u);  // 0072D719 push 0x00
    Push(c, 0x0u);  // 0072D71B push 0x00
    Push(c, 0x0u);  // 0072D71D push 0x00
    Push(c, 0x0u);  // 0072D71F push 0x00
    W32(c.eax, c.ecx);  // 0072D721 mov [eax], ecx
    CallAt(c, 0x0073AD80, 0x0072D728);  // 0072D723 call 0x0073AD80
    c.esp = c.esp + 0x24u;  // 0072D728 add esp, 0x24
    c.ecx = c.esp + 0x40u;  // 0072D72B lea ecx, [esp+0x40]
    W32(c.esp + 0x54u, 0xFFFFFFFFu);  // 0072D72F mov dword ptr [esp+0x54], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072D73C);  // 0072D737 call 0x0011D640
    if (c.edi != 0x1u) goto loc_0072D868;  // 0072D73F jnz 0x0072D868
    c.esi = R32(0x921FDCu);  // 0072D745 mov esi, [0x00921FDC]
    c.ecx = R32(c.esi + 0xA6Cu);  // 0072D74B mov ecx, [esi+0xA6C]
    c.esi = c.esi + 0xA64u;  // 0072D751 add esi, 0xA64
    c.eax = c.edi - 0x1u;  // 0072D757 lea eax, [edi-0x01]
    if (c.eax >= c.ecx) {  // 0072D75C jb 0x0072D76A
        c.edx = c.edi + 0x3u;  // 0072D75E lea edx, [edi+0x03]
        Push(c, c.edx);  // 0072D761 push edx
        Push(c, c.edi);  // 0072D762 push edi
        c.ecx = c.esi;  // 0072D763 mov ecx, esi
        CallAt(c, 0x00015A90, 0x0072D76A);  // 0072D765 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 0072D76A mov eax, [esi]
    c.ecx = R32(0x921FDCu);  // 0072D76C mov ecx, [0x00921FDC]
    c.eax = c.eax + c.ebx;  // 0072D772 add eax, ebx
    c.eax = R32(c.eax);  // 0072D774 mov eax, [eax]
    c.edx = c.esp + 0x44u;  // 0072D776 lea edx, [esp+0x44]
    W32(c.ecx + 0x878u, c.eax);  // 0072D77A mov [ecx+0x878], eax
    Push(c, c.edx);  // 0072D780 push edx
    c.ecx = c.esp + 0x18u;  // 0072D781 lea ecx, [esp+0x18]
    CallAt(c, 0x00119A80, 0x0072D78A);  // 0072D785 call 0x00119A80
    Push(c, 0x0u);  // 0072D78A push 0x00
    Push(c, 0x0u);  // 0072D78C push 0x00
    Push(c, 0x0u);  // 0072D78E push 0x00
    Push(c, 0xD786B4Cu);  // 0072D790 push 0xD786B4C
    Push(c, c.eax);  // 0072D795 push eax
    W32(c.esp + 0x68u, 0xAu);  // 0072D796 mov dword ptr [esp+0x68], 0x0A
    CallAt(c, R32(0x9221C4u), 0x0072D7A4);  // 0072D79E call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0072D7A4 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0072D7A7 add esp, 0x14
    c.ecx = c.esp + 0x44u;  // 0072D7AA lea ecx, [esp+0x44]
    c.ebx = c.eax;  // 0072D7AE mov ebx, eax
    W32(c.esp + 0x54u, c.ebp);  // 0072D7B0 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0072D7B9);  // 0072D7B4 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072D7B9 push 0x82DDA8
    c.ecx = c.esp + 0x30u;  // 0072D7BE lea ecx, [esp+0x30]
    CallAt(c, 0x0011EB50, 0x0072D7C7);  // 0072D7C2 call 0x0011EB50
    Push(c, 0x81D500u);  // 0072D7C7 push 0x81D500
    c.ecx = c.esp + 0x2Cu;  // 0072D7CC lea ecx, [esp+0x2C]
    W32(c.esp + 0x58u, 0xBu);  // 0072D7D0 mov dword ptr [esp+0x58], 0x0B
    CallAt(c, 0x0011EB50, 0x0072D7DD);  // 0072D7D8 call 0x0011EB50
    Push(c, 0x0u);  // 0072D7DD push 0x00
    Push(c, 0x0u);  // 0072D7DF push 0x00
    c.eax = c.esp + 0x34u;  // 0072D7E1 lea eax, [esp+0x34]
    Push(c, c.eax);  // 0072D7E5 push eax
    c.ecx = c.esp + 0x34u;  // 0072D7E6 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 0072D7EA push ecx
    W8(c.esp + 0x64u, uint8_t(0xCu));  // 0072D7EB mov byte ptr [esp+0x64], 0x0C
    CallAt(c, R32(0x9221CCu), 0x0072D7F6);  // 0072D7F0 call [0x009221CC]
    c.esi = c.eax;  // 0072D7F6 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0072D7F8 add esp, 0x10
    if (c.esi == c.ebp) {  // 0072D7FD jnz 0x0072D801
        c.esi = 0u;  // 0072D7FF xor esi, esi
    }
    c.ecx = c.esp + 0x28u;  // 0072D801 lea ecx, [esp+0x28]
    W8(c.esp + 0x54u, uint8_t(0xBu));  // 0072D805 mov byte ptr [esp+0x54], 0x0B
    CallAt(c, 0x0011D640, 0x0072D80F);  // 0072D80A call 0x0011D640
    c.ecx = c.esp + 0x2Cu;  // 0072D80F lea ecx, [esp+0x2C]
    W32(c.esp + 0x54u, c.ebp);  // 0072D813 mov [esp+0x54], ebp
    CallAt(c, 0x0011D640, 0x0072D81C);  // 0072D817 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 0072D81C mov edx, [0x00921FDC]
    c.ebp = R32(c.edx + 0x878u);  // 0072D822 mov ebp, [edx+0x878]
    Push(c, 0x14u);  // 0072D828 push 0x14
    CallAt(c, R32(0x922928u), 0x0072D830);  // 0072D82A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072D830 add esp, 0x04
    if (c.eax != 0) {  // 0072D835 jz 0x0072D84F
        W32(c.eax, 0x81A3A8u);  // 0072D837 mov dword ptr [eax], 0x81A3A8
        W32(c.eax + 0x4u, 0x6E5880u);  // 0072D83D mov dword ptr [eax+0x04], 0x6E5880
        W32(c.eax + 0x8u, c.ebp);  // 0072D844 mov [eax+0x08], ebp
        W32(c.eax + 0xCu, c.ebx);  // 0072D847 mov [eax+0x0C], ebx
        W32(c.eax + 0x10u, c.esi);  // 0072D84A mov [eax+0x10], esi
        goto loc_0072D851;  // 0072D84D jmp 0x0072D851
    }
    c.eax = 0u;  // 0072D84F xor eax, eax
loc_0072D851:
    Push(c, 0x0u);  // 0072D851 push 0x00
    Push(c, c.eax);  // 0072D853 push eax
    Push(c, c.ebp);  // 0072D854 push ebp
    Push(c, 0x0u);  // 0072D855 push 0x00
    Push(c, 0x0u);  // 0072D857 push 0x00
    Push(c, 0x0u);  // 0072D859 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072D861);  // 0072D85B call [0x0092216C]
    c.ebx = R32(c.esp + 0x48u);  // 0072D861 mov ebx, [esp+0x48]
    c.esp = c.esp + 0x18u;  // 0072D865 add esp, 0x18
loc_0072D868:
    c.eax = R32(0x921FDCu);  // 0072D868 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA6Cu);  // 0072D86D mov esi, [eax+0xA6C]
    c.edi = c.edi + 1u;  // 0072D873 inc edi
    c.edx = 0u;  // 0072D874 xor edx, edx
    c.ebx = c.ebx + 0x4u;  // 0072D876 add ebx, 0x04
    c.ecx = c.edi - 0x1u;  // 0072D879 lea ecx, [edi-0x01]
    SetLow8(c.edx, (int32_t(c.ecx) < int32_t(c.esi)) ? 1u : 0u);  // 0072D87E setl dl
    W32(c.esp + 0x30u, c.ebx);  // 0072D881 mov [esp+0x30], ebx
    c.ecx = c.edx;  // 0072D885 mov ecx, edx
    if (c.ecx != 0) goto loc_0072D460;  // 0072D889 jnz 0x0072D460
    c.edi = 0u;  // 0072D88F xor edi, edi
loc_0072D891:
    c.eax = R32(c.eax + 0x4u);  // 0072D891 mov eax, [eax+0x04]
    c.ecx = 0x6257067Eu;  // 0072D894 mov ecx, 0x6257067E
    Push(c, 0x41A00000u);  // 0072D899 push 0x41A00000
    Push(c, c.ecx);  // 0072D89E push ecx
    Push(c, c.ecx);  // 0072D89F push ecx
    c.ecx = c.esp;  // 0072D8A0 mov ecx, esp
    W32(c.esp + 0x54u, c.esp);  // 0072D8A2 mov [esp+0x54], esp
    W32(c.ecx, c.eax);  // 0072D8A6 mov [ecx], eax
    CallAt(c, 0x0011E5E0, 0x0072D8AD);  // 0072D8A8 call 0x0011E5E0
    c.eax = R32(0x921FDCu);  // 0072D8AD mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0072D8B2 add esp, 0x0C
    if (c.eax != c.edi) {  // 0072D8B7 jz 0x0072D8BE
        c.eax = c.eax + 0x4u;  // 0072D8B9 add eax, 0x04
        goto loc_0072D8C0;  // 0072D8BC jmp 0x0072D8C0
    }
    c.eax = 0u;  // 0072D8BE xor eax, eax
loc_0072D8C0:
    c.eax = R32(c.eax);  // 0072D8C0 mov eax, [eax]
    Push(c, 0xD0F30B1u);  // 0072D8C2 push 0xD0F30B1
    Push(c, c.eax);  // 0072D8C7 push eax
    CallAt(c, R32(0x9221A4u), 0x0072D8CE);  // 0072D8C8 call [0x009221A4]
    c.esi = R32(0x921FDCu);  // 0072D8CE mov esi, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072D8D4 add esp, 0x08
    if (c.esi != c.edi) {  // 0072D8D9 jz 0x0072D8E0
        c.esi = c.esi + 0x4u;  // 0072D8DB add esi, 0x04
        goto loc_0072D8E2;  // 0072D8DE jmp 0x0072D8E2
    }
    c.esi = 0u;  // 0072D8E0 xor esi, esi
loc_0072D8E2:
    Push(c, c.ecx);  // 0072D8E2 push ecx
    c.eax = c.esp;  // 0072D8E3 mov eax, esp
    W8(c.eax, uint8_t(0x0u));  // 0072D8E5 mov byte ptr [eax], 0x00
    c.eax = R32(0x921FDCu);  // 0072D8E8 mov eax, [0x00921FDC]
    W32(c.esp + 0x4Cu, c.esp);  // 0072D8ED mov [esp+0x4C], esp
    c.esp = c.esp - 0xCu;  // 0072D8F1 sub esp, 0x0C
    c.ecx = c.esp;  // 0072D8F4 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072D8F6 add eax, 0xA64
    W32(c.esp + 0x58u, c.esp);  // 0072D8FB mov [esp+0x58], esp
    Push(c, c.eax);  // 0072D8FF push eax
    W32(c.ecx, c.edi);  // 0072D900 mov [ecx], edi
    W32(c.ecx + 0x4u, c.edi);  // 0072D902 mov [ecx+0x04], edi
    W32(c.ecx + 0x8u, c.edi);  // 0072D905 mov [ecx+0x08], edi
    CallAt(c, 0x0045C270, 0x0072D90D);  // 0072D908 call 0x0045C270
    Push(c, c.ecx);  // 0072D90D push ecx
    c.ecx = R32(c.esi);  // 0072D90E mov ecx, [esi]
    c.eax = c.esp;  // 0072D910 mov eax, esp
    W32(c.esp + 0x5Cu, c.esp);  // 0072D912 mov [esp+0x5C], esp
    W32(c.eax, c.ecx);  // 0072D916 mov [eax], ecx
    CallAt(c, 0x006EE120, 0x0072D91D);  // 0072D918 call 0x006EE120
    c.edx = R32(0x921FDCu);  // 0072D91D mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072D923 mov eax, [edx+0xA78]
    Push(c, c.edi);  // 0072D929 push edi
    Push(c, c.edi);  // 0072D92A push edi
    Push(c, c.edi);  // 0072D92B push edi
    Push(c, c.eax);  // 0072D92C push eax
    CallAt(c, R32(0x9223A0u), 0x0072D933);  // 0072D92D call [0x009223A0]
    c.eax = R32(0x921FDCu);  // 0072D933 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0072D938 add esp, 0x24
    if (c.eax != c.edi) {  // 0072D93D jz 0x0072D944
        c.eax = c.eax + 0x4u;  // 0072D93F add eax, 0x04
        goto loc_0072D946;  // 0072D942 jmp 0x0072D946
    }
    c.eax = 0u;  // 0072D944 xor eax, eax
loc_0072D946:
    c.esi = R32(c.eax);  // 0072D946 mov esi, [eax]
    Push(c, 0xCu);  // 0072D948 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072D950);  // 0072D94A call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072D950 add esp, 0x04
    if (c.eax != c.edi) {  // 0072D955 jz 0x0072D969
        W32(c.eax, 0x7F5BA0u);  // 0072D957 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72CC20u);  // 0072D95D mov dword ptr [eax+0x04], 0x72CC20
        W32(c.eax + 0x8u, c.esi);  // 0072D964 mov [eax+0x08], esi
        goto loc_0072D96B;  // 0072D967 jmp 0x0072D96B
    }
    c.eax = 0u;  // 0072D969 xor eax, eax
loc_0072D96B:
    Push(c, c.edi);  // 0072D96B push edi
    Push(c, c.eax);  // 0072D96C push eax
    Push(c, c.esi);  // 0072D96D push esi
    Push(c, c.edi);  // 0072D96E push edi
    Push(c, c.edi);  // 0072D96F push edi
    Push(c, c.edi);  // 0072D970 push edi
    CallAt(c, R32(0x92216Cu), 0x0072D977);  // 0072D971 call [0x0092216C]
    c.ecx = R32(c.esp + 0x64u);  // 0072D977 mov ecx, [esp+0x64]
    c.esp = c.esp + 0x18u;  // 0072D97B add esp, 0x18
    c.edi = Pop(c);  // 0072D97E pop edi
    c.esi = Pop(c);  // 0072D97F pop esi
    c.ebp = Pop(c);  // 0072D980 pop ebp
    W32(c.fs_base, c.ecx);  // 0072D981 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072D988 pop ebx
    c.esp = c.esp + 0x48u;  // 0072D989 add esp, 0x48
    return Ret(c);  // 0072D98C ret
}

// BroLvl_mons1_WaitLoop_72DB60 (0072DB60): a piece of FUN_0072d990 (+0x1D0); the texts objective 3 complete, groupname, event5_axis_group3, event5_axis_behindMill, targetname, event5_millnodes1, event5_mill_assault, event5_inside_mill, objective 4 complete, chk_mill3; calls Scr_HashName, Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_ent_hash_str_ent_ent_b_MONS1, ScriptString_Release, Scr_WaitTill, ScriptString_Copy, BroLvl_mons1_Call, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F27B0, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, Scr_Free; the script interface's 0x9221A4, 0x922C5C, 0x922688, 0x922928, 0x92216C, 0x9221C4, 0x922320; a loop; an SEH frame
void BroLvl_mons1_WaitLoop_72DB60(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0072DB60 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0072DB66 push 0xFFFFFFFF
    Push(c, 0x3646ECu);  // 0072DB68 push 0x3646EC
    Push(c, c.eax);  // 0072DB6D push eax
    c.eax = R32(0x921FDCu);  // 0072DB6E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 0072DB73 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x20u;  // 0072DB7A sub esp, 0x20
    Push(c, c.ebx);  // 0072DB7D push ebx
    Push(c, c.ebp);  // 0072DB7E push ebp
    c.ebp = 0u;  // 0072DB7F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 0072DB83 push esi
    Push(c, c.edi);  // 0072DB84 push edi
    if (ua != ub) {  // 0072DB85 jz 0x0072DB8C
        c.esi = c.eax + 0x4u;  // 0072DB87 lea esi, [eax+0x04]
        goto loc_0072DB8E;  // 0072DB8A jmp 0x0072DB8E
    }
    c.esi = 0u;  // 0072DB8C xor esi, esi
loc_0072DB8E:
    c.eax = c.esp + 0x1Cu;  // 0072DB8E lea eax, [esp+0x1C]
    Push(c, 0x812160u);  // 0072DB92 push 0x812160
    Push(c, c.eax);  // 0072DB97 push eax
    CallAt(c, 0x0011D890, 0x0072DB9D);  // 0072DB98 call 0x0011D890
    c.eax = R32(c.eax);  // 0072DB9D mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072DB9F mov ecx, [esi]
    Push(c, c.eax);  // 0072DBA1 push eax
    Push(c, c.ecx);  // 0072DBA2 push ecx
    CallAt(c, R32(0x9221A4u), 0x0072DBA9);  // 0072DBA3 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072DBA9 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA94u)));  // 0072DBAE mov cl, byte ptr [eax+0xA94]
    c.esp = c.esp + 0x10u;  // 0072DBB4 add esp, 0x10
    if ((c.ecx & 0xFF) != 0) goto loc_0072DBDC;  // 0072DBB9 jnz 0x0072DBDC
    goto loc_0072DBC0;  // 0072DBBB jmp 0x0072DBC0
loc_0072DBC0:
    Push(c, 0x3E4CCCCDu);  // 0072DBC0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0072DBCA);  // 0072DBC5 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072DBCA mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA94u)));  // 0072DBCF mov cl, byte ptr [eax+0xA94]
    c.esp = c.esp + 0x4u;  // 0072DBD5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0072DBC0;  // 0072DBDA jz 0x0072DBC0
loc_0072DBDC:
    Push(c, 0x8335BCu);  // 0072DBDC push 0x8335BC
    c.ecx = c.esp + 0x20u;  // 0072DBE1 lea ecx, [esp+0x20]
    c.esi = c.eax + 0x4u;  // 0072DBE5 lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x0072DBED);  // 0072DBE8 call 0x0011EB50
    c.edi = c.eax;  // 0072DBED mov edi, eax
    Push(c, 0x81BDD4u);  // 0072DBEF push 0x81BDD4
    c.ecx = c.esp + 0x18u;  // 0072DBF4 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 0072DBF8 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x0072DC01);  // 0072DBFC call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 0072DC01 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0072DC05 push ecx
    Push(c, 0x922E84u);  // 0072DC06 push 0x922E84
    Push(c, 0x922EA4u);  // 0072DC0B push 0x922EA4
    c.edx = c.esp + 0x24u;  // 0072DC10 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0072DC14 push edx
    Push(c, c.edi);  // 0072DC15 push edi
    Push(c, c.eax);  // 0072DC16 push eax
    Push(c, c.ecx);  // 0072DC17 push ecx
    c.ecx = R32(c.esi);  // 0072DC18 mov ecx, [esi]
    c.eax = c.esp;  // 0072DC1A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0072DC1C mov [esp+0x3C], esp
    Push(c, 0x6F1620u);  // 0072DC20 push 0x6F1620
    Push(c, c.ebp);  // 0072DC25 push ebp
    Push(c, c.ebp);  // 0072DC26 push ebp
    c.ebx = 0x1u;  // 0072DC27 mov ebx, 0x01
    Push(c, c.ebp);  // 0072DC2C push ebp
    Push(c, c.ebp);  // 0072DC2D push ebp
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 0072DC2E mov byte ptr [esp+0x68], bl
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 0072DC32 mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x48u, c.ebx);  // 0072DC36 mov [esp+0x48], ebx
    W32(c.eax, c.ecx);  // 0072DC3A mov [eax], ecx
    CallAt(c, 0x0073ACE0, 0x0072DC41);  // 0072DC3C call 0x0073ACE0
    c.esp = c.esp + 0x30u;  // 0072DC41 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 0072DC44 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0072DC48 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0072DC52);  // 0072DC4D call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072DC52 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0072DC55 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.edi);  // 0072DC59 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0072DC62);  // 0072DC5D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072DC62 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072DC69 jz 0x0072DC70
        c.ecx = c.eax + 0x4u;  // 0072DC6B lea ecx, [eax+0x04]
        goto loc_0072DC72;  // 0072DC6E jmp 0x0072DC72
    }
    c.ecx = 0u;  // 0072DC70 xor ecx, ecx
loc_0072DC72:
    c.edx = R32(c.ecx);  // 0072DC72 mov edx, [ecx]
    c.eax = 0x698CC07Bu;  // 0072DC74 mov eax, 0x698CC07B
    Push(c, c.eax);  // 0072DC79 push eax
    Push(c, c.ecx);  // 0072DC7A push ecx
    c.eax = c.esp;  // 0072DC7B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072DC7D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0072DC81 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072DC88);  // 0072DC83 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072DC88 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072DC8D add esp, 0x08
    if (c.eax != c.ebp) {  // 0072DC92 jz 0x0072DC99
        c.esi = c.eax + 0x4u;  // 0072DC94 lea esi, [eax+0x04]
        goto loc_0072DC9B;  // 0072DC97 jmp 0x0072DC9B
    }
    c.esi = 0u;  // 0072DC99 xor esi, esi
loc_0072DC9B:
    Push(c, c.ecx);  // 0072DC9B push ecx
    c.eax = c.esp;  // 0072DC9C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072DC9E mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x0u));  // 0072DCA2 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 0072DCA5 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 0072DCAA push eax
    Push(c, c.ecx);  // 0072DCAB push ecx
    c.ecx = c.esp;  // 0072DCAC mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072DCAE mov [esp+0x2C], esp
    Push(c, 0x81D560u);  // 0072DCB2 push 0x81D560
    CallAt(c, 0x0011EB50, 0x0072DCBC);  // 0072DCB7 call 0x0011EB50
    Push(c, c.ecx);  // 0072DCBC push ecx
    c.ecx = c.esp;  // 0072DCBD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072DCBF mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072DCC3 push 0x922E90
    W32(c.esp + 0x4Cu, 0x2u);  // 0072DCC8 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D5E0, 0x0072DCD5);  // 0072DCD0 call 0x0011D5E0
    Push(c, c.ecx);  // 0072DCD5 push ecx
    c.ecx = R32(c.esi);  // 0072DCD6 mov ecx, [esi]
    c.eax = c.esp;  // 0072DCD8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072DCDA mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0072DCDE mov [eax], ecx
    W32(c.esp + 0x4Cu, c.edi);  // 0072DCE0 mov [esp+0x4C], edi
    CallAt(c, 0x006FA860, 0x0072DCE9);  // 0072DCE4 call 0x006FA860
    c.esi = R32(0x921FDCu);  // 0072DCE9 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072DCEF add esp, 0x14
    if (c.esi != c.ebp) {  // 0072DCF4 jz 0x0072DCFB
        c.esi = c.esi + 0x4u;  // 0072DCF6 add esi, 0x04
        goto loc_0072DCFD;  // 0072DCF9 jmp 0x0072DCFD
    }
    c.esi = 0u;  // 0072DCFB xor esi, esi
loc_0072DCFD:
    LoadSS(c, 0, R32(0x7C6490u));  // 0072DCFD movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 0072DD05 push ecx
    c.eax = c.esp;  // 0072DD06 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072DD08 movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072DD0C mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.esp);  // 0072DD11 mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 0072DD15 sub esp, 0x0C
    c.ecx = c.esp;  // 0072DD18 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072DD1A add eax, 0xA64
    W32(c.esp + 0x30u, c.esp);  // 0072DD1F mov [esp+0x30], esp
    Push(c, c.eax);  // 0072DD23 push eax
    W32(c.ecx, c.ebp);  // 0072DD24 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0072DD26 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072DD29 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072DD31);  // 0072DD2C call 0x0045C270
    c.edx = R32(c.esi);  // 0072DD31 mov edx, [esi]
    Push(c, c.ecx);  // 0072DD33 push ecx
    c.eax = c.esp;  // 0072DD34 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072DD36 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0072DD3A mov [eax], edx
    CallAt(c, 0x006F27B0, 0x0072DD41);  // 0072DD3C call 0x006F27B0
    LoadSS(c, 0, R32(0x7C6490u));  // 0072DD41 movss xmm0, dword ptr [0x007C6490]
    c.ecx = R32(0x922EA4u);  // 0072DD49 mov ecx, [0x00922EA4]
    c.eax = R32(0x921FDCu);  // 0072DD4F mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 0072DD54 mov esi, [eax+0xA78]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0072DD5A movss [esp+0x30], xmm0
    c.edi = R32(c.esp + 0x30u);  // 0072DD60 mov edi, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 0072DD64 add esp, 0x14
    W32(c.esp + 0x1Cu, c.ecx);  // 0072DD67 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0072DD6B movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0072DD78 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0072DD7C jnp 0x0072DD87
        Push(c, c.ecx);  // 0072DD7E push ecx
        CallAt(c, 0x0011E4F0, 0x0072DD84);  // 0072DD7F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0072DD84 add esp, 0x04
    }
    Push(c, c.edi);  // 0072DD87 push edi
    Push(c, c.esi);  // 0072DD88 push esi
    CallAt(c, R32(0x922C5Cu), 0x0072DD8F);  // 0072DD89 call [0x00922C5C]
    c.esp = c.esp + 0x8u;  // 0072DD8F add esp, 0x08
    W32(c.esp + 0x24u, c.ebp);  // 0072DD92 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0072DD96 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0072DD9A mov [esp+0x2C], ebp
    Push(c, 0x82DDA8u);  // 0072DD9E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0072DDA3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, 0x3u);  // 0072DDA7 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x0072DDB4);  // 0072DDAF call 0x0011EB50
    Push(c, 0x81D54Cu);  // 0072DDB4 push 0x81D54C
    c.ecx = c.esp + 0x18u;  // 0072DDB9 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0072DDBD mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x0072DDC7);  // 0072DDC2 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 0072DDC7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072DDCB push ecx
    c.edx = c.esp + 0x1Cu;  // 0072DDCC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072DDD0 push edx
    c.eax = c.esp + 0x1Cu;  // 0072DDD1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072DDD5 push eax
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0072DDD6 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011F1B0, 0x0072DDE0);  // 0072DDDB call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0072DDE0 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0072DDE3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0072DDE7 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x0072DDF1);  // 0072DDEC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0072DDF1 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072DDF5 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072DDFF);  // 0072DDFA call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072DDFF mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA6Cu);  // 0072DE05 mov eax, [ecx+0xA6C]
    c.edx = 0u;  // 0072DE0B xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0072DE0F setnle dl
    c.eax = c.edx;  // 0072DE12 mov eax, edx
    if (c.eax == c.ebp) goto loc_0072DF30;  // 0072DE16 jz 0x0072DF30
    c.edi = 0u;  // 0072DE1C xor edi, edi
    c.esi = c.ebx;  // 0072DE1E mov esi, ebx
loc_0072DE20:
    c.edx = R32(c.esp + 0x2Cu);  // 0072DE20 mov edx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0072DE24 lea eax, [esi-0x01]
    if (c.eax < c.edx) {  // 0072DE29 jnb 0x0072DE34
        c.eax = R32(c.esp + 0x24u);  // 0072DE2B mov eax, [esp+0x24]
        c.ebx = c.edi + c.eax * 1;  // 0072DE2F lea ebx, [edi+eax*1]
        goto loc_0072DE4F;  // 0072DE32 jmp 0x0072DE4F
    }
    c.ecx = c.esi + 0x3u;  // 0072DE34 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0072DE37 push ecx
    Push(c, c.esi);  // 0072DE38 push esi
    c.ecx = c.esp + 0x2Cu;  // 0072DE39 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x0072DE42);  // 0072DE3D call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 0072DE42 mov edx, [esp+0x24]
    c.ecx = R32(0x921FDCu);  // 0072DE46 mov ecx, [0x00921FDC]
    c.ebx = c.edi + c.edx * 1;  // 0072DE4C lea ebx, [edi+edx*1]
loc_0072DE4F:
    c.ebp = c.ecx + 0xA64u;  // 0072DE4F lea ebp, [ecx+0xA64]
    c.ecx = R32(c.ebp + 0x8u);  // 0072DE55 mov ecx, [ebp+0x08]
    c.eax = c.esi - 0x1u;  // 0072DE58 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0072DE5D jb 0x0072DE6B
        c.eax = c.esi + 0x3u;  // 0072DE5F lea eax, [esi+0x03]
        Push(c, c.eax);  // 0072DE62 push eax
        Push(c, c.esi);  // 0072DE63 push esi
        c.ecx = c.ebp;  // 0072DE64 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0072DE6B);  // 0072DE66 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0072DE6B mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0072DE6E add eax, edi
    c.eax = R32(c.eax);  // 0072DE70 mov eax, [eax]
    Push(c, c.ebx);  // 0072DE72 push ebx
    Push(c, c.eax);  // 0072DE73 push eax
    CallAt(c, R32(0x922688u), 0x0072DE7A);  // 0072DE74 call [0x00922688]
    c.eax = R32(c.esp + 0x34u);  // 0072DE7A mov eax, [esp+0x34]
    c.ebx = c.esi - 0x1u;  // 0072DE7E lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0072DE81 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0072DE86 jb 0x0072DE96
        c.eax = c.esi + 0x3u;  // 0072DE88 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0072DE8B push eax
        Push(c, c.esi);  // 0072DE8C push esi
        c.ecx = c.esp + 0x2Cu;  // 0072DE8D lea ecx, [esp+0x2C]
        CallAt(c, 0x0045D480, 0x0072DE96);  // 0072DE91 call 0x0045D480
    }
    c.ebp = R32(0x921FDCu);  // 0072DE96 mov ebp, [0x00921FDC]
    c.ecx = R32(c.esp + 0x24u);  // 0072DE9C mov ecx, [esp+0x24]
    c.eax = R32(c.ebp + 0xA6Cu);  // 0072DEA0 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 0072DEA6 add ebp, 0xA64
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 0072DEAE lea edx, [edi+ecx*1]
    W32(c.esp + 0x18u, c.edx);  // 0072DEB1 mov [esp+0x18], edx
    if (ua >= ub) {  // 0072DEB5 jb 0x0072DEC3
        c.eax = c.esi + 0x3u;  // 0072DEB7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0072DEBA push eax
        Push(c, c.esi);  // 0072DEBB push esi
        c.ecx = c.ebp;  // 0072DEBC mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0072DEC3);  // 0072DEBE call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0072DEC3 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 0072DEC6 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0072DEC9 add eax, edi
    Push(c, 0x10u);  // 0072DECB push 0x10
    CallAt(c, R32(0x922928u), 0x0072DED3);  // 0072DECD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072DED3 add esp, 0x04
    if (c.eax != 0) {  // 0072DED8 jz 0x0072DEF5
        c.ecx = R32(c.esp + 0x18u);  // 0072DEDA mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4AACu);  // 0072DEDE mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6FDA80u);  // 0072DEE4 mov dword ptr [eax+0x04], 0x6FDA80
        W32(c.eax + 0x8u, c.ebp);  // 0072DEEB mov [eax+0x08], ebp
        c.edx = R32(c.ecx);  // 0072DEEE mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 0072DEF0 mov [eax+0x0C], edx
        goto loc_0072DEF7;  // 0072DEF3 jmp 0x0072DEF7
    }
    c.eax = 0u;  // 0072DEF5 xor eax, eax
loc_0072DEF7:
    Push(c, 0x0u);  // 0072DEF7 push 0x00
    Push(c, c.eax);  // 0072DEF9 push eax
    Push(c, c.ebp);  // 0072DEFA push ebp
    Push(c, 0x0u);  // 0072DEFB push 0x00
    Push(c, 0x0u);  // 0072DEFD push 0x00
    Push(c, 0x0u);  // 0072DEFF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072DF07);  // 0072DF01 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 0072DF07 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA6Cu);  // 0072DF0D mov eax, [ecx+0xA6C]
    c.esp = c.esp + 0x18u;  // 0072DF13 add esp, 0x18
    c.esi = c.esi + 1u;  // 0072DF16 inc esi
    c.ebx = 0u;  // 0072DF17 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 0072DF19 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0072DF1C lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0072DF21 setl bl
    c.eax = c.ebx;  // 0072DF24 mov eax, ebx
    if (c.eax != 0) goto loc_0072DE20;  // 0072DF28 jnz 0x0072DE20
    c.ebp = 0u;  // 0072DF2E xor ebp, ebp
loc_0072DF30:
    c.esi = R32(c.ecx + 0x4u);  // 0072DF30 mov esi, [ecx+0x04]
    Push(c, 0x14u);  // 0072DF33 push 0x14
    CallAt(c, R32(0x922928u), 0x0072DF3B);  // 0072DF35 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072DF3B add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = 0x6F5910u;  // 0072DF40 mov edi, 0x6F5910
    if (ua != ub) {  // 0072DF45 jz 0x0072DF60
        W32(c.eax, 0x8023C8u);  // 0072DF47 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 0072DF4D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0072DF50 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xAu);  // 0072DF53 mov dword ptr [eax+0x0C], 0x0A
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072DF5A mov byte ptr [eax+0x10], 0x00
        goto loc_0072DF62;  // 0072DF5E jmp 0x0072DF62
    }
    c.eax = 0u;  // 0072DF60 xor eax, eax
loc_0072DF62:
    Push(c, c.ebp);  // 0072DF62 push ebp
    Push(c, c.eax);  // 0072DF63 push eax
    Push(c, c.esi);  // 0072DF64 push esi
    Push(c, c.ebp);  // 0072DF65 push ebp
    Push(c, c.ebp);  // 0072DF66 push ebp
    Push(c, c.ebp);  // 0072DF67 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072DF6E);  // 0072DF68 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072DF6E add esp, 0x18
    Push(c, 0x81AE38u);  // 0072DF71 push 0x81AE38
    c.ecx = c.esp + 0x1Cu;  // 0072DF76 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072DF7F);  // 0072DF7A call 0x0011EB50
    Push(c, c.ebp);  // 0072DF7F push ebp
    Push(c, c.ebp);  // 0072DF80 push ebp
    Push(c, c.ebp);  // 0072DF81 push ebp
    c.eax = c.esp + 0x24u;  // 0072DF82 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072DF86 push 0xD786B4C
    Push(c, c.eax);  // 0072DF8B push eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 0072DF8C mov byte ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0072DF97);  // 0072DF91 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072DF97 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072DF9A lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072DF9E mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072DFA0 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072DFAA);  // 0072DFA5 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072DFAA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0072DFAF push eax
    Push(c, c.ecx);  // 0072DFB0 push ecx
    c.eax = c.esp;  // 0072DFB1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072DFB3 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072DFB7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072DFBE);  // 0072DFB9 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072DFBE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072DFC3 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072DFC8 jz 0x0072DFCF
        c.eax = c.eax + 0x4u;  // 0072DFCA add eax, 0x04
        goto loc_0072DFD1;  // 0072DFCD jmp 0x0072DFD1
    }
    c.eax = 0u;  // 0072DFCF xor eax, eax
loc_0072DFD1:
    c.esi = R32(c.eax);  // 0072DFD1 mov esi, [eax]
    Push(c, 0xCu);  // 0072DFD3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072DFDB);  // 0072DFD5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072DFDB add esp, 0x04
    if (c.eax != c.ebp) {  // 0072DFE0 jz 0x0072DFF4
        W32(c.eax, 0x7F5BA0u);  // 0072DFE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FD4F0u);  // 0072DFE8 mov dword ptr [eax+0x04], 0x6FD4F0
        W32(c.eax + 0x8u, c.esi);  // 0072DFEF mov [eax+0x08], esi
        goto loc_0072DFF6;  // 0072DFF2 jmp 0x0072DFF6
    }
    c.eax = 0u;  // 0072DFF4 xor eax, eax
loc_0072DFF6:
    Push(c, c.ebp);  // 0072DFF6 push ebp
    Push(c, c.eax);  // 0072DFF7 push eax
    Push(c, c.esi);  // 0072DFF8 push esi
    Push(c, c.ebp);  // 0072DFF9 push ebp
    Push(c, c.ebp);  // 0072DFFA push ebp
    Push(c, c.ebp);  // 0072DFFB push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E002);  // 0072DFFC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072E002 add esp, 0x18
    Push(c, 0x81BDB8u);  // 0072E005 push 0x81BDB8
    c.ecx = c.esp + 0x1Cu;  // 0072E00A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072E013);  // 0072E00E call 0x0011EB50
    Push(c, c.ebp);  // 0072E013 push ebp
    Push(c, c.ebp);  // 0072E014 push ebp
    Push(c, c.ebp);  // 0072E015 push ebp
    c.ecx = c.esp + 0x24u;  // 0072E016 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072E01A push 0xD786B4C
    Push(c, c.ecx);  // 0072E01F push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 0072E020 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221C4u), 0x0072E02B);  // 0072E025 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072E02B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072E02E lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072E032 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072E034 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072E03E);  // 0072E039 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072E03E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0072E043 push eax
    Push(c, c.ecx);  // 0072E044 push ecx
    c.eax = c.esp;  // 0072E045 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072E047 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072E04B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072E052);  // 0072E04D call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072E052 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072E057 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072E05C jz 0x0072E063
        c.eax = c.eax + 0x4u;  // 0072E05E add eax, 0x04
        goto loc_0072E065;  // 0072E061 jmp 0x0072E065
    }
    c.eax = 0u;  // 0072E063 xor eax, eax
loc_0072E065:
    c.esi = R32(c.eax);  // 0072E065 mov esi, [eax]
    Push(c, 0x14u);  // 0072E067 push 0x14
    CallAt(c, R32(0x922928u), 0x0072E06F);  // 0072E069 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E06F add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E074 jz 0x0072E08F
        W32(c.eax, 0x8023C8u);  // 0072E076 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 0072E07C mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0072E07F mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC9u);  // 0072E082 mov dword ptr [eax+0x0C], 0xC9
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072E089 mov byte ptr [eax+0x10], 0x00
        goto loc_0072E091;  // 0072E08D jmp 0x0072E091
    }
    c.eax = 0u;  // 0072E08F xor eax, eax
loc_0072E091:
    Push(c, c.ebp);  // 0072E091 push ebp
    Push(c, c.eax);  // 0072E092 push eax
    Push(c, c.esi);  // 0072E093 push esi
    Push(c, c.ebp);  // 0072E094 push ebp
    Push(c, c.ebp);  // 0072E095 push ebp
    Push(c, c.ebp);  // 0072E096 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E09D);  // 0072E097 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E09D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E0A2 add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E0A7 jz 0x0072E0AE
        c.eax = c.eax + 0x4u;  // 0072E0A9 add eax, 0x04
        goto loc_0072E0B0;  // 0072E0AC jmp 0x0072E0B0
    }
    c.eax = 0u;  // 0072E0AE xor eax, eax
loc_0072E0B0:
    c.esi = R32(c.eax);  // 0072E0B0 mov esi, [eax]
    Push(c, 0xCu);  // 0072E0B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E0BA);  // 0072E0B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E0BA add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E0BF jz 0x0072E0D3
        W32(c.eax, 0x7F5BA0u);  // 0072E0C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F4040u);  // 0072E0C7 mov dword ptr [eax+0x04], 0x6F4040
        W32(c.eax + 0x8u, c.esi);  // 0072E0CE mov [eax+0x08], esi
        goto loc_0072E0D5;  // 0072E0D1 jmp 0x0072E0D5
    }
    c.eax = 0u;  // 0072E0D3 xor eax, eax
loc_0072E0D5:
    Push(c, c.ebp);  // 0072E0D5 push ebp
    Push(c, c.eax);  // 0072E0D6 push eax
    Push(c, c.esi);  // 0072E0D7 push esi
    Push(c, c.ebp);  // 0072E0D8 push ebp
    Push(c, c.ebp);  // 0072E0D9 push ebp
    Push(c, c.ebp);  // 0072E0DA push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E0E1);  // 0072E0DB call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E0E1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E0E6 add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E0EB jz 0x0072E0F2
        c.eax = c.eax + 0x4u;  // 0072E0ED add eax, 0x04
        goto loc_0072E0F4;  // 0072E0F0 jmp 0x0072E0F4
    }
    c.eax = 0u;  // 0072E0F2 xor eax, eax
loc_0072E0F4:
    c.esi = R32(c.eax);  // 0072E0F4 mov esi, [eax]
    Push(c, 0xCu);  // 0072E0F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E0FE);  // 0072E0F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E0FE add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E103 jz 0x0072E117
        W32(c.eax, 0x7F5BA0u);  // 0072E105 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 0072E10B mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 0072E112 mov [eax+0x08], esi
        goto loc_0072E119;  // 0072E115 jmp 0x0072E119
    }
    c.eax = 0u;  // 0072E117 xor eax, eax
loc_0072E119:
    Push(c, c.ebp);  // 0072E119 push ebp
    Push(c, c.eax);  // 0072E11A push eax
    Push(c, c.esi);  // 0072E11B push esi
    Push(c, c.ebp);  // 0072E11C push ebp
    Push(c, c.ebp);  // 0072E11D push ebp
    Push(c, c.ebp);  // 0072E11E push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E125);  // 0072E11F call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E125 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E12A add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E12F jz 0x0072E136
        c.esi = c.eax + 0x4u;  // 0072E131 lea esi, [eax+0x04]
        goto loc_0072E138;  // 0072E134 jmp 0x0072E138
    }
    c.esi = 0u;  // 0072E136 xor esi, esi
loc_0072E138:
    Push(c, c.ecx);  // 0072E138 push ecx
    c.eax = c.esp;  // 0072E139 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072E13B mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x0u));  // 0072E13F mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 0072E142 mov edx, [0x00922EBC]
    Push(c, c.edx);  // 0072E148 push edx
    Push(c, c.ecx);  // 0072E149 push ecx
    c.ecx = c.esp;  // 0072E14A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072E14C mov [esp+0x2C], esp
    Push(c, 0x81BDD4u);  // 0072E150 push 0x81BDD4
    CallAt(c, 0x0011EB50, 0x0072E15A);  // 0072E155 call 0x0011EB50
    Push(c, c.ecx);  // 0072E15A push ecx
    c.ecx = c.esp;  // 0072E15B mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072E15D mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072E161 push 0x922E90
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0072E166 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D5E0, 0x0072E170);  // 0072E16B call 0x0011D5E0
    Push(c, c.ecx);  // 0072E170 push ecx
    c.ecx = R32(c.esi);  // 0072E171 mov ecx, [esi]
    c.eax = c.esp;  // 0072E173 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072E175 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0072E179 mov [eax], ecx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0072E17B mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x006FA860, 0x0072E185);  // 0072E180 call 0x006FA860
    c.esi = R32(0x921FDCu);  // 0072E185 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072E18B add esp, 0x14
    if (c.esi != c.ebp) {  // 0072E190 jz 0x0072E197
        c.esi = c.esi + 0x4u;  // 0072E192 add esi, 0x04
        goto loc_0072E199;  // 0072E195 jmp 0x0072E199
    }
    c.esi = 0u;  // 0072E197 xor esi, esi
loc_0072E199:
    LoadSS(c, 0, R32(0x83EDC8u));  // 0072E199 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.ecx);  // 0072E1A1 push ecx
    c.eax = c.esp;  // 0072E1A2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072E1A4 movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072E1A8 mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.esp);  // 0072E1AD mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 0072E1B1 sub esp, 0x0C
    c.ecx = c.esp;  // 0072E1B4 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072E1B6 add eax, 0xA64
    W32(c.esp + 0x30u, c.esp);  // 0072E1BB mov [esp+0x30], esp
    Push(c, c.eax);  // 0072E1BF push eax
    W32(c.ecx, c.ebp);  // 0072E1C0 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0072E1C2 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072E1C5 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072E1CD);  // 0072E1C8 call 0x0045C270
    c.edx = R32(c.esi);  // 0072E1CD mov edx, [esi]
    Push(c, c.ecx);  // 0072E1CF push ecx
    c.eax = c.esp;  // 0072E1D0 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072E1D2 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0072E1D6 mov [eax], edx
    CallAt(c, 0x006F27B0, 0x0072E1DD);  // 0072E1D8 call 0x006F27B0
    LoadSS(c, 0, R32(0x83EDC8u));  // 0072E1DD movss xmm0, dword ptr [0x0083EDC8]
    c.ecx = R32(0x922EA4u);  // 0072E1E5 mov ecx, [0x00922EA4]
    c.eax = R32(0x921FDCu);  // 0072E1EB mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 0072E1F0 mov esi, [eax+0xA78]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0072E1F6 movss [esp+0x30], xmm0
    c.edi = R32(c.esp + 0x30u);  // 0072E1FC mov edi, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 0072E200 add esp, 0x14
    W32(c.esp + 0x1Cu, c.ecx);  // 0072E203 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0072E207 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0072E214 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0072E218 jnp 0x0072E223
        Push(c, c.ecx);  // 0072E21A push ecx
        CallAt(c, 0x0011E4F0, 0x0072E220);  // 0072E21B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0072E220 add esp, 0x04
    }
    Push(c, c.edi);  // 0072E223 push edi
    Push(c, c.esi);  // 0072E224 push esi
    CallAt(c, R32(0x922C5Cu), 0x0072E22B);  // 0072E225 call [0x00922C5C]
    Push(c, 0x3F800000u);  // 0072E22B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072E235);  // 0072E230 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072E235 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0072E23A add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072E23F jz 0x0072E246
        c.esi = c.eax + 0x4u;  // 0072E241 lea esi, [eax+0x04]
        goto loc_0072E248;  // 0072E244 jmp 0x0072E248
    }
    c.esi = 0u;  // 0072E246 xor esi, esi
loc_0072E248:
    c.ecx = c.esp + 0x20u;  // 0072E248 lea ecx, [esp+0x20]
    Push(c, 0x8137BCu);  // 0072E24C push 0x8137BC
    Push(c, c.ecx);  // 0072E251 push ecx
    CallAt(c, 0x0011D890, 0x0072E257);  // 0072E252 call 0x0011D890
    c.eax = R32(c.eax);  // 0072E257 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072E259 mov ecx, [esi]
    Push(c, c.eax);  // 0072E25B push eax
    Push(c, c.ecx);  // 0072E25C push ecx
    CallAt(c, R32(0x9221A4u), 0x0072E263);  // 0072E25D call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0072E263 add esp, 0x10
    Push(c, 0x81D540u);  // 0072E266 push 0x81D540
    c.ecx = c.esp + 0x1Cu;  // 0072E26B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072E274);  // 0072E26F call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 0072E274 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 0072E27A mov byte ptr [esp+0x38], 0x09
    if (ua != ub) {  // 0072E27F jz 0x0072E286
        c.eax = c.eax + 0x6u;  // 0072E281 add eax, 0x06
        goto loc_0072E288;  // 0072E284 jmp 0x0072E288
    }
    c.eax = 0u;  // 0072E286 xor eax, eax
loc_0072E288:
    Push(c, c.eax);  // 0072E288 push eax
    CallAt(c, R32(0x922320u), 0x0072E28F);  // 0072E289 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0072E28F add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0072E292 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072E296 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072E2A0);  // 0072E29B call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072E2A0 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072E2A7 jz 0x0072E2AE
        c.eax = c.eax + 0x4u;  // 0072E2A9 add eax, 0x04
        goto loc_0072E2B0;  // 0072E2AC jmp 0x0072E2B0
    }
    c.eax = 0u;  // 0072E2AE xor eax, eax
loc_0072E2B0:
    c.esi = R32(c.eax);  // 0072E2B0 mov esi, [eax]
    Push(c, 0xCu);  // 0072E2B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E2BA);  // 0072E2B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E2BA add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E2BF jz 0x0072E2D3
        W32(c.eax, 0x7F5BA0u);  // 0072E2C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72D270u);  // 0072E2C7 mov dword ptr [eax+0x04], 0x72D270
        W32(c.eax + 0x8u, c.esi);  // 0072E2CE mov [eax+0x08], esi
        goto loc_0072E2D5;  // 0072E2D1 jmp 0x0072E2D5
    }
    c.eax = 0u;  // 0072E2D3 xor eax, eax
loc_0072E2D5:
    Push(c, c.ebp);  // 0072E2D5 push ebp
    Push(c, c.eax);  // 0072E2D6 push eax
    Push(c, c.esi);  // 0072E2D7 push esi
    Push(c, c.ebp);  // 0072E2D8 push ebp
    Push(c, c.ebp);  // 0072E2D9 push ebp
    Push(c, c.ebp);  // 0072E2DA push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E2E1);  // 0072E2DB call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 0072E2E1 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0072E2E5 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0072E2EA mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 0072E2F2 jz 0x0072E2FD
        Push(c, c.eax);  // 0072E2F4 push eax
        CallAt(c, 0x002F5E10, 0x0072E2FA);  // 0072E2F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0072E2FA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0072E2FD mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0072E301 pop edi
    c.esi = Pop(c);  // 0072E302 pop esi
    c.ebp = Pop(c);  // 0072E303 pop ebp
    W32(c.fs_base, c.ecx);  // 0072E304 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072E30B pop ebx
    c.esp = c.esp + 0x2Cu;  // 0072E30C add esp, 0x2C
    return Ret(c);  // 0072E30F ret
}

// BroLvl_mons1_WaitLoop_72DBBD (0072DBBD): a piece of FUN_0072d990 (+0x22D); the texts groupname, event5_axis_group3, event5_axis_behindMill, targetname, event5_millnodes1, event5_mill_assault, event5_inside_mill, objective 4 complete, chk_mill3; calls Scr_Wait, ScriptString_FromText, Scr_StartThread_ent_ent_hash_str_ent_ent_b_MONS1, ScriptString_Release, Scr_WaitTill, ScriptString_Copy, BroLvl_mons1_Call, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_PtrVector_Assign_PROLOGUE_45C270_Free_6F27B0, ScrArray_AppendEntityList, DynArray_ReserveInt0_PROLOGUE, DynArray_Resize, Scr_HashName, Scr_Free; the script interface's 0x922C5C, 0x922688, 0x922928, 0x92216C, 0x9221C4, 0x9221A4, 0x922320; a loop
void BroLvl_mons1_WaitLoop_72DBBD(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = c.ecx;  // 0072DBBD lea ecx, [ecx]
loc_0072DBC0:
    Push(c, 0x3E4CCCCDu);  // 0072DBC0 push 0x3E4CCCCD
    CallAt(c, 0x0011E4F0, 0x0072DBCA);  // 0072DBC5 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072DBCA mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA94u)));  // 0072DBCF mov cl, byte ptr [eax+0xA94]
    c.esp = c.esp + 0x4u;  // 0072DBD5 add esp, 0x04
    if ((c.ecx & 0xFF) == 0) goto loc_0072DBC0;  // 0072DBDA jz 0x0072DBC0
    Push(c, 0x8335BCu);  // 0072DBDC push 0x8335BC
    c.ecx = c.esp + 0x20u;  // 0072DBE1 lea ecx, [esp+0x20]
    c.esi = c.eax + 0x4u;  // 0072DBE5 lea esi, [eax+0x04]
    CallAt(c, 0x0011EB50, 0x0072DBED);  // 0072DBE8 call 0x0011EB50
    c.edi = c.eax;  // 0072DBED mov edi, eax
    Push(c, 0x81BDD4u);  // 0072DBEF push 0x81BDD4
    c.ecx = c.esp + 0x18u;  // 0072DBF4 lea ecx, [esp+0x18]
    W32(c.esp + 0x3Cu, c.ebp);  // 0072DBF8 mov [esp+0x3C], ebp
    CallAt(c, 0x0011EB50, 0x0072DC01);  // 0072DBFC call 0x0011EB50
    c.ecx = c.esp + 0x13u;  // 0072DC01 lea ecx, [esp+0x13]
    Push(c, c.ecx);  // 0072DC05 push ecx
    Push(c, 0x922E84u);  // 0072DC06 push 0x922E84
    Push(c, 0x922EA4u);  // 0072DC0B push 0x922EA4
    c.edx = c.esp + 0x24u;  // 0072DC10 lea edx, [esp+0x24]
    Push(c, c.edx);  // 0072DC14 push edx
    Push(c, c.edi);  // 0072DC15 push edi
    Push(c, c.eax);  // 0072DC16 push eax
    Push(c, c.ecx);  // 0072DC17 push ecx
    c.ecx = R32(c.esi);  // 0072DC18 mov ecx, [esi]
    c.eax = c.esp;  // 0072DC1A mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0072DC1C mov [esp+0x3C], esp
    Push(c, 0x6F1620u);  // 0072DC20 push 0x6F1620
    Push(c, c.ebp);  // 0072DC25 push ebp
    Push(c, c.ebp);  // 0072DC26 push ebp
    c.ebx = 0x1u;  // 0072DC27 mov ebx, 0x01
    Push(c, c.ebp);  // 0072DC2C push ebp
    Push(c, c.ebp);  // 0072DC2D push ebp
    W8(c.esp + 0x68u, uint8_t((c.ebx & 0xFF)));  // 0072DC2E mov byte ptr [esp+0x68], bl
    W8(c.esp + 0x43u, uint8_t((c.ebx & 0xFF)));  // 0072DC32 mov byte ptr [esp+0x43], bl
    W32(c.esp + 0x48u, c.ebx);  // 0072DC36 mov [esp+0x48], ebx
    W32(c.eax, c.ecx);  // 0072DC3A mov [eax], ecx
    CallAt(c, 0x0073ACE0, 0x0072DC41);  // 0072DC3C call 0x0073ACE0
    c.esp = c.esp + 0x30u;  // 0072DC41 add esp, 0x30
    c.ecx = c.esp + 0x14u;  // 0072DC44 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x0u));  // 0072DC48 mov byte ptr [esp+0x38], 0x00
    CallAt(c, 0x0011D640, 0x0072DC52);  // 0072DC4D call 0x0011D640
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072DC52 or edi, 0xFFFFFFFF
    c.ecx = c.esp + 0x1Cu;  // 0072DC55 lea ecx, [esp+0x1C]
    W32(c.esp + 0x38u, c.edi);  // 0072DC59 mov [esp+0x38], edi
    CallAt(c, 0x0011D640, 0x0072DC62);  // 0072DC5D call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072DC62 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072DC69 jz 0x0072DC70
        c.ecx = c.eax + 0x4u;  // 0072DC6B lea ecx, [eax+0x04]
        goto loc_0072DC72;  // 0072DC6E jmp 0x0072DC72
    }
    c.ecx = 0u;  // 0072DC70 xor ecx, ecx
loc_0072DC72:
    c.edx = R32(c.ecx);  // 0072DC72 mov edx, [ecx]
    c.eax = 0x698CC07Bu;  // 0072DC74 mov eax, 0x698CC07B
    Push(c, c.eax);  // 0072DC79 push eax
    Push(c, c.ecx);  // 0072DC7A push ecx
    c.eax = c.esp;  // 0072DC7B mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072DC7D mov [esp+0x28], esp
    W32(c.eax, c.edx);  // 0072DC81 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072DC88);  // 0072DC83 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072DC88 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072DC8D add esp, 0x08
    if (c.eax != c.ebp) {  // 0072DC92 jz 0x0072DC99
        c.esi = c.eax + 0x4u;  // 0072DC94 lea esi, [eax+0x04]
        goto loc_0072DC9B;  // 0072DC97 jmp 0x0072DC9B
    }
    c.esi = 0u;  // 0072DC99 xor esi, esi
loc_0072DC9B:
    Push(c, c.ecx);  // 0072DC9B push ecx
    c.eax = c.esp;  // 0072DC9C mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072DC9E mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x0u));  // 0072DCA2 mov byte ptr [eax], 0x00
    c.eax = R32(0x922EBCu);  // 0072DCA5 mov eax, [0x00922EBC]
    Push(c, c.eax);  // 0072DCAA push eax
    Push(c, c.ecx);  // 0072DCAB push ecx
    c.ecx = c.esp;  // 0072DCAC mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072DCAE mov [esp+0x2C], esp
    Push(c, 0x81D560u);  // 0072DCB2 push 0x81D560
    CallAt(c, 0x0011EB50, 0x0072DCBC);  // 0072DCB7 call 0x0011EB50
    Push(c, c.ecx);  // 0072DCBC push ecx
    c.ecx = c.esp;  // 0072DCBD mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072DCBF mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072DCC3 push 0x922E90
    W32(c.esp + 0x4Cu, 0x2u);  // 0072DCC8 mov dword ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D5E0, 0x0072DCD5);  // 0072DCD0 call 0x0011D5E0
    Push(c, c.ecx);  // 0072DCD5 push ecx
    c.ecx = R32(c.esi);  // 0072DCD6 mov ecx, [esi]
    c.eax = c.esp;  // 0072DCD8 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072DCDA mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0072DCDE mov [eax], ecx
    W32(c.esp + 0x4Cu, c.edi);  // 0072DCE0 mov [esp+0x4C], edi
    CallAt(c, 0x006FA860, 0x0072DCE9);  // 0072DCE4 call 0x006FA860
    c.esi = R32(0x921FDCu);  // 0072DCE9 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072DCEF add esp, 0x14
    if (c.esi != c.ebp) {  // 0072DCF4 jz 0x0072DCFB
        c.esi = c.esi + 0x4u;  // 0072DCF6 add esi, 0x04
        goto loc_0072DCFD;  // 0072DCF9 jmp 0x0072DCFD
    }
    c.esi = 0u;  // 0072DCFB xor esi, esi
loc_0072DCFD:
    LoadSS(c, 0, R32(0x7C6490u));  // 0072DCFD movss xmm0, dword ptr [0x007C6490]
    Push(c, c.ecx);  // 0072DD05 push ecx
    c.eax = c.esp;  // 0072DD06 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072DD08 movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072DD0C mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.esp);  // 0072DD11 mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 0072DD15 sub esp, 0x0C
    c.ecx = c.esp;  // 0072DD18 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072DD1A add eax, 0xA64
    W32(c.esp + 0x30u, c.esp);  // 0072DD1F mov [esp+0x30], esp
    Push(c, c.eax);  // 0072DD23 push eax
    W32(c.ecx, c.ebp);  // 0072DD24 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0072DD26 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072DD29 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072DD31);  // 0072DD2C call 0x0045C270
    c.edx = R32(c.esi);  // 0072DD31 mov edx, [esi]
    Push(c, c.ecx);  // 0072DD33 push ecx
    c.eax = c.esp;  // 0072DD34 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072DD36 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0072DD3A mov [eax], edx
    CallAt(c, 0x006F27B0, 0x0072DD41);  // 0072DD3C call 0x006F27B0
    LoadSS(c, 0, R32(0x7C6490u));  // 0072DD41 movss xmm0, dword ptr [0x007C6490]
    c.ecx = R32(0x922EA4u);  // 0072DD49 mov ecx, [0x00922EA4]
    c.eax = R32(0x921FDCu);  // 0072DD4F mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 0072DD54 mov esi, [eax+0xA78]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0072DD5A movss [esp+0x30], xmm0
    c.edi = R32(c.esp + 0x30u);  // 0072DD60 mov edi, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 0072DD64 add esp, 0x14
    W32(c.esp + 0x1Cu, c.ecx);  // 0072DD67 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0072DD6B movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0072DD78 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0072DD7C jnp 0x0072DD87
        Push(c, c.ecx);  // 0072DD7E push ecx
        CallAt(c, 0x0011E4F0, 0x0072DD84);  // 0072DD7F call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0072DD84 add esp, 0x04
    }
    Push(c, c.edi);  // 0072DD87 push edi
    Push(c, c.esi);  // 0072DD88 push esi
    CallAt(c, R32(0x922C5Cu), 0x0072DD8F);  // 0072DD89 call [0x00922C5C]
    c.esp = c.esp + 0x8u;  // 0072DD8F add esp, 0x08
    W32(c.esp + 0x24u, c.ebp);  // 0072DD92 mov [esp+0x24], ebp
    W32(c.esp + 0x28u, c.ebp);  // 0072DD96 mov [esp+0x28], ebp
    W32(c.esp + 0x2Cu, c.ebp);  // 0072DD9A mov [esp+0x2C], ebp
    Push(c, 0x82DDA8u);  // 0072DD9E push 0x82DDA8
    c.ecx = c.esp + 0x1Cu;  // 0072DDA3 lea ecx, [esp+0x1C]
    W32(c.esp + 0x3Cu, 0x3u);  // 0072DDA7 mov dword ptr [esp+0x3C], 0x03
    CallAt(c, 0x0011EB50, 0x0072DDB4);  // 0072DDAF call 0x0011EB50
    Push(c, 0x81D54Cu);  // 0072DDB4 push 0x81D54C
    c.ecx = c.esp + 0x18u;  // 0072DDB9 lea ecx, [esp+0x18]
    W8(c.esp + 0x3Cu, uint8_t(0x4u));  // 0072DDBD mov byte ptr [esp+0x3C], 0x04
    CallAt(c, 0x0011EB50, 0x0072DDC7);  // 0072DDC2 call 0x0011EB50
    c.ecx = c.esp + 0x24u;  // 0072DDC7 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0072DDCB push ecx
    c.edx = c.esp + 0x1Cu;  // 0072DDCC lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072DDD0 push edx
    c.eax = c.esp + 0x1Cu;  // 0072DDD1 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072DDD5 push eax
    W8(c.esp + 0x44u, uint8_t(0x5u));  // 0072DDD6 mov byte ptr [esp+0x44], 0x05
    CallAt(c, 0x0011F1B0, 0x0072DDE0);  // 0072DDDB call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 0072DDE0 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 0072DDE3 lea ecx, [esp+0x14]
    W8(c.esp + 0x38u, uint8_t(0x4u));  // 0072DDE7 mov byte ptr [esp+0x38], 0x04
    CallAt(c, 0x0011D640, 0x0072DDF1);  // 0072DDEC call 0x0011D640
    c.ecx = c.esp + 0x18u;  // 0072DDF1 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072DDF5 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072DDFF);  // 0072DDFA call 0x0011D640
    c.ecx = R32(0x921FDCu);  // 0072DDFF mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA6Cu);  // 0072DE05 mov eax, [ecx+0xA6C]
    c.edx = 0u;  // 0072DE0B xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 0072DE0F setnle dl
    c.eax = c.edx;  // 0072DE12 mov eax, edx
    if (c.eax == c.ebp) goto loc_0072DF30;  // 0072DE16 jz 0x0072DF30
    c.edi = 0u;  // 0072DE1C xor edi, edi
    c.esi = c.ebx;  // 0072DE1E mov esi, ebx
loc_0072DE20:
    c.edx = R32(c.esp + 0x2Cu);  // 0072DE20 mov edx, [esp+0x2C]
    c.eax = c.esi - 0x1u;  // 0072DE24 lea eax, [esi-0x01]
    if (c.eax < c.edx) {  // 0072DE29 jnb 0x0072DE34
        c.eax = R32(c.esp + 0x24u);  // 0072DE2B mov eax, [esp+0x24]
        c.ebx = c.edi + c.eax * 1;  // 0072DE2F lea ebx, [edi+eax*1]
        goto loc_0072DE4F;  // 0072DE32 jmp 0x0072DE4F
    }
    c.ecx = c.esi + 0x3u;  // 0072DE34 lea ecx, [esi+0x03]
    Push(c, c.ecx);  // 0072DE37 push ecx
    Push(c, c.esi);  // 0072DE38 push esi
    c.ecx = c.esp + 0x2Cu;  // 0072DE39 lea ecx, [esp+0x2C]
    CallAt(c, 0x0045D480, 0x0072DE42);  // 0072DE3D call 0x0045D480
    c.edx = R32(c.esp + 0x24u);  // 0072DE42 mov edx, [esp+0x24]
    c.ecx = R32(0x921FDCu);  // 0072DE46 mov ecx, [0x00921FDC]
    c.ebx = c.edi + c.edx * 1;  // 0072DE4C lea ebx, [edi+edx*1]
loc_0072DE4F:
    c.ebp = c.ecx + 0xA64u;  // 0072DE4F lea ebp, [ecx+0xA64]
    c.ecx = R32(c.ebp + 0x8u);  // 0072DE55 mov ecx, [ebp+0x08]
    c.eax = c.esi - 0x1u;  // 0072DE58 lea eax, [esi-0x01]
    if (c.eax >= c.ecx) {  // 0072DE5D jb 0x0072DE6B
        c.eax = c.esi + 0x3u;  // 0072DE5F lea eax, [esi+0x03]
        Push(c, c.eax);  // 0072DE62 push eax
        Push(c, c.esi);  // 0072DE63 push esi
        c.ecx = c.ebp;  // 0072DE64 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0072DE6B);  // 0072DE66 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0072DE6B mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 0072DE6E add eax, edi
    c.eax = R32(c.eax);  // 0072DE70 mov eax, [eax]
    Push(c, c.ebx);  // 0072DE72 push ebx
    Push(c, c.eax);  // 0072DE73 push eax
    CallAt(c, R32(0x922688u), 0x0072DE7A);  // 0072DE74 call [0x00922688]
    c.eax = R32(c.esp + 0x34u);  // 0072DE7A mov eax, [esp+0x34]
    c.ebx = c.esi - 0x1u;  // 0072DE7E lea ebx, [esi-0x01]
    c.esp = c.esp + 0x8u;  // 0072DE81 add esp, 0x08
    if (c.ebx >= c.eax) {  // 0072DE86 jb 0x0072DE96
        c.eax = c.esi + 0x3u;  // 0072DE88 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0072DE8B push eax
        Push(c, c.esi);  // 0072DE8C push esi
        c.ecx = c.esp + 0x2Cu;  // 0072DE8D lea ecx, [esp+0x2C]
        CallAt(c, 0x0045D480, 0x0072DE96);  // 0072DE91 call 0x0045D480
    }
    c.ebp = R32(0x921FDCu);  // 0072DE96 mov ebp, [0x00921FDC]
    c.ecx = R32(c.esp + 0x24u);  // 0072DE9C mov ecx, [esp+0x24]
    c.eax = R32(c.ebp + 0xA6Cu);  // 0072DEA0 mov eax, [ebp+0xA6C]
    c.ebp = c.ebp + 0xA64u;  // 0072DEA6 add ebp, 0xA64
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 0072DEAE lea edx, [edi+ecx*1]
    W32(c.esp + 0x18u, c.edx);  // 0072DEB1 mov [esp+0x18], edx
    if (ua >= ub) {  // 0072DEB5 jb 0x0072DEC3
        c.eax = c.esi + 0x3u;  // 0072DEB7 lea eax, [esi+0x03]
        Push(c, c.eax);  // 0072DEBA push eax
        Push(c, c.esi);  // 0072DEBB push esi
        c.ecx = c.ebp;  // 0072DEBC mov ecx, ebp
        CallAt(c, 0x00015A90, 0x0072DEC3);  // 0072DEBE call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 0072DEC3 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 0072DEC6 mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 0072DEC9 add eax, edi
    Push(c, 0x10u);  // 0072DECB push 0x10
    CallAt(c, R32(0x922928u), 0x0072DED3);  // 0072DECD call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072DED3 add esp, 0x04
    if (c.eax != 0) {  // 0072DED8 jz 0x0072DEF5
        c.ecx = R32(c.esp + 0x18u);  // 0072DEDA mov ecx, [esp+0x18]
        W32(c.eax, 0x7F4AACu);  // 0072DEDE mov dword ptr [eax], 0x7F4AAC
        W32(c.eax + 0x4u, 0x6FDA80u);  // 0072DEE4 mov dword ptr [eax+0x04], 0x6FDA80
        W32(c.eax + 0x8u, c.ebp);  // 0072DEEB mov [eax+0x08], ebp
        c.edx = R32(c.ecx);  // 0072DEEE mov edx, [ecx]
        W32(c.eax + 0xCu, c.edx);  // 0072DEF0 mov [eax+0x0C], edx
        goto loc_0072DEF7;  // 0072DEF3 jmp 0x0072DEF7
    }
    c.eax = 0u;  // 0072DEF5 xor eax, eax
loc_0072DEF7:
    Push(c, 0x0u);  // 0072DEF7 push 0x00
    Push(c, c.eax);  // 0072DEF9 push eax
    Push(c, c.ebp);  // 0072DEFA push ebp
    Push(c, 0x0u);  // 0072DEFB push 0x00
    Push(c, 0x0u);  // 0072DEFD push 0x00
    Push(c, 0x0u);  // 0072DEFF push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072DF07);  // 0072DF01 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 0072DF07 mov ecx, [0x00921FDC]
    c.eax = R32(c.ecx + 0xA6Cu);  // 0072DF0D mov eax, [ecx+0xA6C]
    c.esp = c.esp + 0x18u;  // 0072DF13 add esp, 0x18
    c.esi = c.esi + 1u;  // 0072DF16 inc esi
    c.ebx = 0u;  // 0072DF17 xor ebx, ebx
    c.edi = c.edi + 0x4u;  // 0072DF19 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 0072DF1C lea edx, [esi-0x01]
    SetLow8(c.ebx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 0072DF21 setl bl
    c.eax = c.ebx;  // 0072DF24 mov eax, ebx
    if (c.eax != 0) goto loc_0072DE20;  // 0072DF28 jnz 0x0072DE20
    c.ebp = 0u;  // 0072DF2E xor ebp, ebp
loc_0072DF30:
    c.esi = R32(c.ecx + 0x4u);  // 0072DF30 mov esi, [ecx+0x04]
    Push(c, 0x14u);  // 0072DF33 push 0x14
    CallAt(c, R32(0x922928u), 0x0072DF3B);  // 0072DF35 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072DF3B add esp, 0x04
    ua = c.eax; ub = c.ebp;
    c.edi = 0x6F5910u;  // 0072DF40 mov edi, 0x6F5910
    if (ua != ub) {  // 0072DF45 jz 0x0072DF60
        W32(c.eax, 0x8023C8u);  // 0072DF47 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 0072DF4D mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0072DF50 mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xAu);  // 0072DF53 mov dword ptr [eax+0x0C], 0x0A
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072DF5A mov byte ptr [eax+0x10], 0x00
        goto loc_0072DF62;  // 0072DF5E jmp 0x0072DF62
    }
    c.eax = 0u;  // 0072DF60 xor eax, eax
loc_0072DF62:
    Push(c, c.ebp);  // 0072DF62 push ebp
    Push(c, c.eax);  // 0072DF63 push eax
    Push(c, c.esi);  // 0072DF64 push esi
    Push(c, c.ebp);  // 0072DF65 push ebp
    Push(c, c.ebp);  // 0072DF66 push ebp
    Push(c, c.ebp);  // 0072DF67 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072DF6E);  // 0072DF68 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072DF6E add esp, 0x18
    Push(c, 0x81AE38u);  // 0072DF71 push 0x81AE38
    c.ecx = c.esp + 0x1Cu;  // 0072DF76 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072DF7F);  // 0072DF7A call 0x0011EB50
    Push(c, c.ebp);  // 0072DF7F push ebp
    Push(c, c.ebp);  // 0072DF80 push ebp
    Push(c, c.ebp);  // 0072DF81 push ebp
    c.eax = c.esp + 0x24u;  // 0072DF82 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072DF86 push 0xD786B4C
    Push(c, c.eax);  // 0072DF8B push eax
    W8(c.esp + 0x4Cu, uint8_t(0x6u));  // 0072DF8C mov byte ptr [esp+0x4C], 0x06
    CallAt(c, R32(0x9221C4u), 0x0072DF97);  // 0072DF91 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072DF97 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072DF9A lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072DF9E mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072DFA0 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072DFAA);  // 0072DFA5 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072DFAA mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0072DFAF push eax
    Push(c, c.ecx);  // 0072DFB0 push ecx
    c.eax = c.esp;  // 0072DFB1 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072DFB3 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072DFB7 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072DFBE);  // 0072DFB9 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072DFBE mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072DFC3 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072DFC8 jz 0x0072DFCF
        c.eax = c.eax + 0x4u;  // 0072DFCA add eax, 0x04
        goto loc_0072DFD1;  // 0072DFCD jmp 0x0072DFD1
    }
    c.eax = 0u;  // 0072DFCF xor eax, eax
loc_0072DFD1:
    c.esi = R32(c.eax);  // 0072DFD1 mov esi, [eax]
    Push(c, 0xCu);  // 0072DFD3 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072DFDB);  // 0072DFD5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072DFDB add esp, 0x04
    if (c.eax != c.ebp) {  // 0072DFE0 jz 0x0072DFF4
        W32(c.eax, 0x7F5BA0u);  // 0072DFE2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FD4F0u);  // 0072DFE8 mov dword ptr [eax+0x04], 0x6FD4F0
        W32(c.eax + 0x8u, c.esi);  // 0072DFEF mov [eax+0x08], esi
        goto loc_0072DFF6;  // 0072DFF2 jmp 0x0072DFF6
    }
    c.eax = 0u;  // 0072DFF4 xor eax, eax
loc_0072DFF6:
    Push(c, c.ebp);  // 0072DFF6 push ebp
    Push(c, c.eax);  // 0072DFF7 push eax
    Push(c, c.esi);  // 0072DFF8 push esi
    Push(c, c.ebp);  // 0072DFF9 push ebp
    Push(c, c.ebp);  // 0072DFFA push ebp
    Push(c, c.ebp);  // 0072DFFB push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E002);  // 0072DFFC call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072E002 add esp, 0x18
    Push(c, 0x81BDB8u);  // 0072E005 push 0x81BDB8
    c.ecx = c.esp + 0x1Cu;  // 0072E00A lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072E013);  // 0072E00E call 0x0011EB50
    Push(c, c.ebp);  // 0072E013 push ebp
    Push(c, c.ebp);  // 0072E014 push ebp
    Push(c, c.ebp);  // 0072E015 push ebp
    c.ecx = c.esp + 0x24u;  // 0072E016 lea ecx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072E01A push 0xD786B4C
    Push(c, c.ecx);  // 0072E01F push ecx
    W8(c.esp + 0x4Cu, uint8_t(0x7u));  // 0072E020 mov byte ptr [esp+0x4C], 0x07
    CallAt(c, R32(0x9221C4u), 0x0072E02B);  // 0072E025 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072E02B add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072E02E lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072E032 mov esi, eax
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072E034 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072E03E);  // 0072E039 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072E03E mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0072E043 push eax
    Push(c, c.ecx);  // 0072E044 push ecx
    c.eax = c.esp;  // 0072E045 mov eax, esp
    W32(c.esp + 0x28u, c.esp);  // 0072E047 mov [esp+0x28], esp
    W32(c.eax, c.esi);  // 0072E04B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072E052);  // 0072E04D call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072E052 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072E057 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072E05C jz 0x0072E063
        c.eax = c.eax + 0x4u;  // 0072E05E add eax, 0x04
        goto loc_0072E065;  // 0072E061 jmp 0x0072E065
    }
    c.eax = 0u;  // 0072E063 xor eax, eax
loc_0072E065:
    c.esi = R32(c.eax);  // 0072E065 mov esi, [eax]
    Push(c, 0x14u);  // 0072E067 push 0x14
    CallAt(c, R32(0x922928u), 0x0072E06F);  // 0072E069 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E06F add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E074 jz 0x0072E08F
        W32(c.eax, 0x8023C8u);  // 0072E076 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, c.edi);  // 0072E07C mov [eax+0x04], edi
        W32(c.eax + 0x8u, c.esi);  // 0072E07F mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0xC9u);  // 0072E082 mov dword ptr [eax+0x0C], 0xC9
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072E089 mov byte ptr [eax+0x10], 0x00
        goto loc_0072E091;  // 0072E08D jmp 0x0072E091
    }
    c.eax = 0u;  // 0072E08F xor eax, eax
loc_0072E091:
    Push(c, c.ebp);  // 0072E091 push ebp
    Push(c, c.eax);  // 0072E092 push eax
    Push(c, c.esi);  // 0072E093 push esi
    Push(c, c.ebp);  // 0072E094 push ebp
    Push(c, c.ebp);  // 0072E095 push ebp
    Push(c, c.ebp);  // 0072E096 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E09D);  // 0072E097 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E09D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E0A2 add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E0A7 jz 0x0072E0AE
        c.eax = c.eax + 0x4u;  // 0072E0A9 add eax, 0x04
        goto loc_0072E0B0;  // 0072E0AC jmp 0x0072E0B0
    }
    c.eax = 0u;  // 0072E0AE xor eax, eax
loc_0072E0B0:
    c.esi = R32(c.eax);  // 0072E0B0 mov esi, [eax]
    Push(c, 0xCu);  // 0072E0B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E0BA);  // 0072E0B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E0BA add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E0BF jz 0x0072E0D3
        W32(c.eax, 0x7F5BA0u);  // 0072E0C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F4040u);  // 0072E0C7 mov dword ptr [eax+0x04], 0x6F4040
        W32(c.eax + 0x8u, c.esi);  // 0072E0CE mov [eax+0x08], esi
        goto loc_0072E0D5;  // 0072E0D1 jmp 0x0072E0D5
    }
    c.eax = 0u;  // 0072E0D3 xor eax, eax
loc_0072E0D5:
    Push(c, c.ebp);  // 0072E0D5 push ebp
    Push(c, c.eax);  // 0072E0D6 push eax
    Push(c, c.esi);  // 0072E0D7 push esi
    Push(c, c.ebp);  // 0072E0D8 push ebp
    Push(c, c.ebp);  // 0072E0D9 push ebp
    Push(c, c.ebp);  // 0072E0DA push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E0E1);  // 0072E0DB call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E0E1 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E0E6 add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E0EB jz 0x0072E0F2
        c.eax = c.eax + 0x4u;  // 0072E0ED add eax, 0x04
        goto loc_0072E0F4;  // 0072E0F0 jmp 0x0072E0F4
    }
    c.eax = 0u;  // 0072E0F2 xor eax, eax
loc_0072E0F4:
    c.esi = R32(c.eax);  // 0072E0F4 mov esi, [eax]
    Push(c, 0xCu);  // 0072E0F6 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E0FE);  // 0072E0F8 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E0FE add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E103 jz 0x0072E117
        W32(c.eax, 0x7F5BA0u);  // 0072E105 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EEE10u);  // 0072E10B mov dword ptr [eax+0x04], 0x6EEE10
        W32(c.eax + 0x8u, c.esi);  // 0072E112 mov [eax+0x08], esi
        goto loc_0072E119;  // 0072E115 jmp 0x0072E119
    }
    c.eax = 0u;  // 0072E117 xor eax, eax
loc_0072E119:
    Push(c, c.ebp);  // 0072E119 push ebp
    Push(c, c.eax);  // 0072E11A push eax
    Push(c, c.esi);  // 0072E11B push esi
    Push(c, c.ebp);  // 0072E11C push ebp
    Push(c, c.ebp);  // 0072E11D push ebp
    Push(c, c.ebp);  // 0072E11E push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E125);  // 0072E11F call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E125 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E12A add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E12F jz 0x0072E136
        c.esi = c.eax + 0x4u;  // 0072E131 lea esi, [eax+0x04]
        goto loc_0072E138;  // 0072E134 jmp 0x0072E138
    }
    c.esi = 0u;  // 0072E136 xor esi, esi
loc_0072E138:
    Push(c, c.ecx);  // 0072E138 push ecx
    c.eax = c.esp;  // 0072E139 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072E13B mov [esp+0x24], esp
    W8(c.eax, uint8_t(0x0u));  // 0072E13F mov byte ptr [eax], 0x00
    c.edx = R32(0x922EBCu);  // 0072E142 mov edx, [0x00922EBC]
    Push(c, c.edx);  // 0072E148 push edx
    Push(c, c.ecx);  // 0072E149 push ecx
    c.ecx = c.esp;  // 0072E14A mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072E14C mov [esp+0x2C], esp
    Push(c, 0x81BDD4u);  // 0072E150 push 0x81BDD4
    CallAt(c, 0x0011EB50, 0x0072E15A);  // 0072E155 call 0x0011EB50
    Push(c, c.ecx);  // 0072E15A push ecx
    c.ecx = c.esp;  // 0072E15B mov ecx, esp
    W32(c.esp + 0x2Cu, c.esp);  // 0072E15D mov [esp+0x2C], esp
    Push(c, 0x922E90u);  // 0072E161 push 0x922E90
    W8(c.esp + 0x4Cu, uint8_t(0x8u));  // 0072E166 mov byte ptr [esp+0x4C], 0x08
    CallAt(c, 0x0011D5E0, 0x0072E170);  // 0072E16B call 0x0011D5E0
    Push(c, c.ecx);  // 0072E170 push ecx
    c.ecx = R32(c.esi);  // 0072E171 mov ecx, [esi]
    c.eax = c.esp;  // 0072E173 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072E175 mov [esp+0x34], esp
    W32(c.eax, c.ecx);  // 0072E179 mov [eax], ecx
    W8(c.esp + 0x4Cu, uint8_t(0x3u));  // 0072E17B mov byte ptr [esp+0x4C], 0x03
    CallAt(c, 0x006FA860, 0x0072E185);  // 0072E180 call 0x006FA860
    c.esi = R32(0x921FDCu);  // 0072E185 mov esi, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 0072E18B add esp, 0x14
    if (c.esi != c.ebp) {  // 0072E190 jz 0x0072E197
        c.esi = c.esi + 0x4u;  // 0072E192 add esi, 0x04
        goto loc_0072E199;  // 0072E195 jmp 0x0072E199
    }
    c.esi = 0u;  // 0072E197 xor esi, esi
loc_0072E199:
    LoadSS(c, 0, R32(0x83EDC8u));  // 0072E199 movss xmm0, dword ptr [0x0083EDC8]
    Push(c, c.ecx);  // 0072E1A1 push ecx
    c.eax = c.esp;  // 0072E1A2 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072E1A4 movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072E1A8 mov eax, [0x00921FDC]
    W32(c.esp + 0x24u, c.esp);  // 0072E1AD mov [esp+0x24], esp
    c.esp = c.esp - 0xCu;  // 0072E1B1 sub esp, 0x0C
    c.ecx = c.esp;  // 0072E1B4 mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072E1B6 add eax, 0xA64
    W32(c.esp + 0x30u, c.esp);  // 0072E1BB mov [esp+0x30], esp
    Push(c, c.eax);  // 0072E1BF push eax
    W32(c.ecx, c.ebp);  // 0072E1C0 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0072E1C2 mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072E1C5 mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072E1CD);  // 0072E1C8 call 0x0045C270
    c.edx = R32(c.esi);  // 0072E1CD mov edx, [esi]
    Push(c, c.ecx);  // 0072E1CF push ecx
    c.eax = c.esp;  // 0072E1D0 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072E1D2 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0072E1D6 mov [eax], edx
    CallAt(c, 0x006F27B0, 0x0072E1DD);  // 0072E1D8 call 0x006F27B0
    LoadSS(c, 0, R32(0x83EDC8u));  // 0072E1DD movss xmm0, dword ptr [0x0083EDC8]
    c.ecx = R32(0x922EA4u);  // 0072E1E5 mov ecx, [0x00922EA4]
    c.eax = R32(0x921FDCu);  // 0072E1EB mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 0072E1F0 mov esi, [eax+0xA78]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 0072E1F6 movss [esp+0x30], xmm0
    c.edi = R32(c.esp + 0x30u);  // 0072E1FC mov edi, [esp+0x30]
    c.esp = c.esp + 0x14u;  // 0072E200 add esp, 0x14
    W32(c.esp + 0x1Cu, c.ecx);  // 0072E203 mov [esp+0x1C], ecx
    LoadSS(c, 0, R32(c.esp + 0x1Cu));  // 0072E207 movss xmm0, dword ptr [esp+0x1C]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 0072E214 lahf
    if (EvenParity(((c.eax >> 8) & 0xFF) & 0x44u)) {  // 0072E218 jnp 0x0072E223
        Push(c, c.ecx);  // 0072E21A push ecx
        CallAt(c, 0x0011E4F0, 0x0072E220);  // 0072E21B call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0072E220 add esp, 0x04
    }
    Push(c, c.edi);  // 0072E223 push edi
    Push(c, c.esi);  // 0072E224 push esi
    CallAt(c, R32(0x922C5Cu), 0x0072E22B);  // 0072E225 call [0x00922C5C]
    Push(c, 0x3F800000u);  // 0072E22B push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072E235);  // 0072E230 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072E235 mov eax, [0x00921FDC]
    c.esp = c.esp + 0xCu;  // 0072E23A add esp, 0x0C
    if (c.eax != c.ebp) {  // 0072E23F jz 0x0072E246
        c.esi = c.eax + 0x4u;  // 0072E241 lea esi, [eax+0x04]
        goto loc_0072E248;  // 0072E244 jmp 0x0072E248
    }
    c.esi = 0u;  // 0072E246 xor esi, esi
loc_0072E248:
    c.ecx = c.esp + 0x20u;  // 0072E248 lea ecx, [esp+0x20]
    Push(c, 0x8137BCu);  // 0072E24C push 0x8137BC
    Push(c, c.ecx);  // 0072E251 push ecx
    CallAt(c, 0x0011D890, 0x0072E257);  // 0072E252 call 0x0011D890
    c.eax = R32(c.eax);  // 0072E257 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0072E259 mov ecx, [esi]
    Push(c, c.eax);  // 0072E25B push eax
    Push(c, c.ecx);  // 0072E25C push ecx
    CallAt(c, R32(0x9221A4u), 0x0072E263);  // 0072E25D call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0072E263 add esp, 0x10
    Push(c, 0x81D540u);  // 0072E266 push 0x81D540
    c.ecx = c.esp + 0x1Cu;  // 0072E26B lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072E274);  // 0072E26F call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 0072E274 mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W8(c.esp + 0x38u, uint8_t(0x9u));  // 0072E27A mov byte ptr [esp+0x38], 0x09
    if (ua != ub) {  // 0072E27F jz 0x0072E286
        c.eax = c.eax + 0x6u;  // 0072E281 add eax, 0x06
        goto loc_0072E288;  // 0072E284 jmp 0x0072E288
    }
    c.eax = 0u;  // 0072E286 xor eax, eax
loc_0072E288:
    Push(c, c.eax);  // 0072E288 push eax
    CallAt(c, R32(0x922320u), 0x0072E28F);  // 0072E289 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0072E28F add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0072E292 lea ecx, [esp+0x18]
    W8(c.esp + 0x38u, uint8_t(0x3u));  // 0072E296 mov byte ptr [esp+0x38], 0x03
    CallAt(c, 0x0011D640, 0x0072E2A0);  // 0072E29B call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072E2A0 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072E2A7 jz 0x0072E2AE
        c.eax = c.eax + 0x4u;  // 0072E2A9 add eax, 0x04
        goto loc_0072E2B0;  // 0072E2AC jmp 0x0072E2B0
    }
    c.eax = 0u;  // 0072E2AE xor eax, eax
loc_0072E2B0:
    c.esi = R32(c.eax);  // 0072E2B0 mov esi, [eax]
    Push(c, 0xCu);  // 0072E2B2 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E2BA);  // 0072E2B4 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E2BA add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E2BF jz 0x0072E2D3
        W32(c.eax, 0x7F5BA0u);  // 0072E2C1 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72D270u);  // 0072E2C7 mov dword ptr [eax+0x04], 0x72D270
        W32(c.eax + 0x8u, c.esi);  // 0072E2CE mov [eax+0x08], esi
        goto loc_0072E2D5;  // 0072E2D1 jmp 0x0072E2D5
    }
    c.eax = 0u;  // 0072E2D3 xor eax, eax
loc_0072E2D5:
    Push(c, c.ebp);  // 0072E2D5 push ebp
    Push(c, c.eax);  // 0072E2D6 push eax
    Push(c, c.esi);  // 0072E2D7 push esi
    Push(c, c.ebp);  // 0072E2D8 push ebp
    Push(c, c.ebp);  // 0072E2D9 push ebp
    Push(c, c.ebp);  // 0072E2DA push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E2E1);  // 0072E2DB call [0x0092216C]
    c.eax = R32(c.esp + 0x3Cu);  // 0072E2E1 mov eax, [esp+0x3C]
    c.esp = c.esp + 0x18u;  // 0072E2E5 add esp, 0x18
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x38u, 0xFFFFFFFFu);  // 0072E2EA mov dword ptr [esp+0x38], 0xFFFFFFFF
    if (ua != ub) {  // 0072E2F2 jz 0x0072E2FD
        Push(c, c.eax);  // 0072E2F4 push eax
        CallAt(c, 0x002F5E10, 0x0072E2FA);  // 0072E2F5 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0072E2FA add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x30u);  // 0072E2FD mov ecx, [esp+0x30]
    c.edi = Pop(c);  // 0072E301 pop edi
    c.esi = Pop(c);  // 0072E302 pop esi
    c.ebp = Pop(c);  // 0072E303 pop ebp
    W32(c.fs_base, c.ecx);  // 0072E304 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072E30B pop ebx
    c.esp = c.esp + 0x2Cu;  // 0072E30C add esp, 0x2C
    return Ret(c);  // 0072E30F ret
}

// BroLvl_mons1_WaitNotifyLoop_72E310 (0072E310): a piece of FUN_0072d990 (+0x980); the texts event5_bridgeRunners_trigger, trigger, SQD_HAW_MVT_07_MoveUp, targetname, event5_chain4b, event5_deadCow_trigger, event5_mill_mg42_shooter1, event5_chain5, event5_kill_mill_guys, event5_mill_group1; calls Scr_StartThread_ent_vec_str_MONS1_73C130, ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait, Scr_StartThread_ent_vec_f_str_MONS1, Scr_StartThread_ent_ptrvec_ORAN, Scr_WaitTill, Scr_StartThread_ent_str_PROLOGUE, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_SetGoalNodeLoop, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x9221A4, 0x922D0C, 0x9221C4, 0x922928, 0x92216C, 0x92220C, 0x9221CC, 0x92252C; a loop; an SEH frame
void BroLvl_mons1_WaitNotifyLoop_72E310(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 0072E310 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 0072E316 push 0xFFFFFFFF
    Push(c, 0x36474Eu);  // 0072E318 push 0x36474E
    Push(c, c.eax);  // 0072E31D push eax
    c.eax = R32(0x921FDCu);  // 0072E31E mov eax, [0x00921FDC]
    W32(c.fs_base, c.esp);  // 0072E323 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 0072E32A sub esp, 0x14
    Push(c, c.ebx);  // 0072E32D push ebx
    Push(c, c.ebp);  // 0072E32E push ebp
    c.ebp = 0u;  // 0072E32F xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 0072E333 push esi
    Push(c, c.edi);  // 0072E334 push edi
    if (ua != ub) {  // 0072E335 jz 0x0072E33C
        c.eax = c.eax + 0x4u;  // 0072E337 add eax, 0x04
        goto loc_0072E33E;  // 0072E33A jmp 0x0072E33E
    }
    c.eax = 0u;  // 0072E33C xor eax, eax
loc_0072E33E:
    c.eax = R32(c.eax);  // 0072E33E mov eax, [eax]
    Push(c, 0x17F9775Bu);  // 0072E340 push 0x17F9775B
    Push(c, c.eax);  // 0072E345 push eax
    CallAt(c, R32(0x9221A4u), 0x0072E34C);  // 0072E346 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072E34C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072E351 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072E356 jz 0x0072E35D
        c.eax = c.eax + 0x4u;  // 0072E358 add eax, 0x04
        goto loc_0072E35F;  // 0072E35B jmp 0x0072E35F
    }
    c.eax = 0u;  // 0072E35D xor eax, eax
loc_0072E35F:
    c.eax = R32(c.eax);  // 0072E35F mov eax, [eax]
    Push(c, 0xDAD957F9u);  // 0072E361 push 0xDAD957F9
    Push(c, c.eax);  // 0072E366 push eax
    CallAt(c, R32(0x9221A4u), 0x0072E36D);  // 0072E367 call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072E36D mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072E372 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072E377 jz 0x0072E37E
        c.ecx = c.eax + 0x4u;  // 0072E379 lea ecx, [eax+0x04]
        goto loc_0072E380;  // 0072E37C jmp 0x0072E380
    }
    c.ecx = 0u;  // 0072E37E xor ecx, ecx
loc_0072E380:
    LoadSS(c, 0, R32(0x83F010u));  // 0072E380 movss xmm0, dword ptr [0x0083F010]
    c.edx = c.esp + 0x14u;  // 0072E388 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0072E38C push edx
    c.eax = c.eax + 0xA64u;  // 0072E38D add eax, 0xA64
    Push(c, c.eax);  // 0072E392 push eax
    Push(c, c.ecx);  // 0072E393 push ecx
    c.ecx = R32(c.ecx);  // 0072E394 mov ecx, [ecx]
    c.eax = c.esp;  // 0072E396 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072E398 mov [esp+0x1C], esp
    Push(c, 0x6F28D0u);  // 0072E39C push 0x6F28D0
    Push(c, c.ebp);  // 0072E3A1 push ebp
    Push(c, c.ebp);  // 0072E3A2 push ebp
    Push(c, c.ebp);  // 0072E3A3 push ebp
    Push(c, c.ebp);  // 0072E3A4 push ebp
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 0072E3A5 movss [esp+0x34], xmm0
    W32(c.eax, c.ecx);  // 0072E3AB mov [eax], ecx
    CallAt(c, 0x0073C130, 0x0072E3B2);  // 0072E3AD call 0x0073C130
    c.edx = R32(0x921FDCu);  // 0072E3B2 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072E3B8 mov eax, [edx+0xA78]
    Push(c, 0x461C4000u);  // 0072E3BE push 0x461C4000
    Push(c, c.eax);  // 0072E3C3 push eax
    CallAt(c, R32(0x922D0Cu), 0x0072E3CA);  // 0072E3C4 call [0x00922D0C]
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x60u)));  // 0072E3CA mov al, byte ptr [esp+0x60]
    c.esp = c.esp + 0x28u;  // 0072E3CE add esp, 0x28
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072E3D1 or edi, 0xFFFFFFFF
    if ((c.eax & 0xFF) != 0) {  // 0072E3D6 jz 0x0072E425
        Push(c, 0x81AE94u);  // 0072E3D8 push 0x81AE94
        c.ecx = c.esp + 0x3Cu;  // 0072E3DD lea ecx, [esp+0x3C]
        CallAt(c, 0x0011EB50, 0x0072E3E6);  // 0072E3E1 call 0x0011EB50
        Push(c, c.ebp);  // 0072E3E6 push ebp
        Push(c, c.ebp);  // 0072E3E7 push ebp
        Push(c, c.ebp);  // 0072E3E8 push ebp
        c.ecx = c.esp + 0x44u;  // 0072E3E9 lea ecx, [esp+0x44]
        Push(c, 0xD786B4Cu);  // 0072E3ED push 0xD786B4C
        Push(c, c.ecx);  // 0072E3F2 push ecx
        W32(c.esp + 0x40u, c.ebp);  // 0072E3F3 mov [esp+0x40], ebp
        CallAt(c, R32(0x9221C4u), 0x0072E3FD);  // 0072E3F7 call [0x009221C4]
        c.esp = c.esp + 0x14u;  // 0072E3FD add esp, 0x14
        c.ecx = c.esp + 0x38u;  // 0072E400 lea ecx, [esp+0x38]
        c.esi = c.eax;  // 0072E404 mov esi, eax
        W32(c.esp + 0x2Cu, c.edi);  // 0072E406 mov [esp+0x2C], edi
        CallAt(c, 0x0011D640, 0x0072E40F);  // 0072E40A call 0x0011D640
        Push(c, 0x83AA58u);  // 0072E40F push 0x83AA58
        Push(c, c.ecx);  // 0072E414 push ecx
        c.eax = c.esp;  // 0072E415 mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 0072E417 mov [esp+0x40], esp
        W32(c.eax, c.esi);  // 0072E41B mov [eax], esi
        CallAt(c, 0x0011E750, 0x0072E422);  // 0072E41D call 0x0011E750
        c.esp = c.esp + 0x8u;  // 0072E422 add esp, 0x08
    }
    c.eax = R32(0x921FDCu);  // 0072E425 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072E42C jz 0x0072E433
        c.eax = c.eax + 0x4u;  // 0072E42E add eax, 0x04
        goto loc_0072E435;  // 0072E431 jmp 0x0072E435
    }
    c.eax = 0u;  // 0072E433 xor eax, eax
loc_0072E435:
    c.esi = R32(c.eax);  // 0072E435 mov esi, [eax]
    Push(c, 0xCu);  // 0072E437 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E43F);  // 0072E439 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E43F add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E444 jz 0x0072E458
        W32(c.eax, 0x7F5BA0u);  // 0072E446 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DCF50u);  // 0072E44C mov dword ptr [eax+0x04], 0x6DCF50
        W32(c.eax + 0x8u, c.esi);  // 0072E453 mov [eax+0x08], esi
        goto loc_0072E45A;  // 0072E456 jmp 0x0072E45A
    }
    c.eax = 0u;  // 0072E458 xor eax, eax
loc_0072E45A:
    Push(c, c.ebp);  // 0072E45A push ebp
    Push(c, c.eax);  // 0072E45B push eax
    Push(c, c.esi);  // 0072E45C push esi
    Push(c, c.ebp);  // 0072E45D push ebp
    Push(c, c.ebp);  // 0072E45E push ebp
    Push(c, c.ebp);  // 0072E45F push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E466);  // 0072E460 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E466 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E46B add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E470 jz 0x0072E477
        c.eax = c.eax + 0x4u;  // 0072E472 add eax, 0x04
        goto loc_0072E479;  // 0072E475 jmp 0x0072E479
    }
    c.eax = 0u;  // 0072E477 xor eax, eax
loc_0072E479:
    c.esi = R32(c.eax);  // 0072E479 mov esi, [eax]
    Push(c, 0xCu);  // 0072E47B push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E483);  // 0072E47D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E483 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E488 jz 0x0072E49C
        W32(c.eax, 0x7F5BA0u);  // 0072E48A mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71E190u);  // 0072E490 mov dword ptr [eax+0x04], 0x71E190
        W32(c.eax + 0x8u, c.esi);  // 0072E497 mov [eax+0x08], esi
        goto loc_0072E49E;  // 0072E49A jmp 0x0072E49E
    }
    c.eax = 0u;  // 0072E49C xor eax, eax
loc_0072E49E:
    Push(c, c.ebp);  // 0072E49E push ebp
    Push(c, c.eax);  // 0072E49F push eax
    Push(c, c.esi);  // 0072E4A0 push esi
    Push(c, c.ebp);  // 0072E4A1 push ebp
    Push(c, c.ebp);  // 0072E4A2 push ebp
    Push(c, c.ebp);  // 0072E4A3 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E4AA);  // 0072E4A4 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0072E4AA mov edx, [0x00921FDC]
    W8(c.edx + 0x92Cu, uint8_t(0x0u));  // 0072E4B0 mov byte ptr [edx+0x92C], 0x00
    c.eax = R32(0x921FDCu);  // 0072E4B7 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E4BC add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E4C1 jz 0x0072E4C8
        c.eax = c.eax + 0x4u;  // 0072E4C3 add eax, 0x04
        goto loc_0072E4CA;  // 0072E4C6 jmp 0x0072E4CA
    }
    c.eax = 0u;  // 0072E4C8 xor eax, eax
loc_0072E4CA:
    c.esi = R32(c.eax);  // 0072E4CA mov esi, [eax]
    Push(c, 0xCu);  // 0072E4CC push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E4D4);  // 0072E4CE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E4D4 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E4D9 jz 0x0072E4ED
        W32(c.eax, 0x7F5BA0u);  // 0072E4DB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FCCF0u);  // 0072E4E1 mov dword ptr [eax+0x04], 0x6FCCF0
        W32(c.eax + 0x8u, c.esi);  // 0072E4E8 mov [eax+0x08], esi
        goto loc_0072E4EF;  // 0072E4EB jmp 0x0072E4EF
    }
    c.eax = 0u;  // 0072E4ED xor eax, eax
loc_0072E4EF:
    Push(c, c.ebp);  // 0072E4EF push ebp
    Push(c, c.eax);  // 0072E4F0 push eax
    Push(c, c.esi);  // 0072E4F1 push esi
    Push(c, c.ebp);  // 0072E4F2 push ebp
    Push(c, c.ebp);  // 0072E4F3 push ebp
    Push(c, c.ebp);  // 0072E4F4 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E4FB);  // 0072E4F5 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E4FB mov eax, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.eax + 0x93Cu)));  // 0072E500 mov al, byte ptr [eax+0x93C]
    c.esp = c.esp + 0x18u;  // 0072E506 add esp, 0x18
    if ((c.eax & 0xFF) != 0) goto loc_0072E52D;  // 0072E50B jnz 0x0072E52D
    c.ecx = c.ecx;  // 0072E50D lea ecx, [ecx]
loc_0072E510:
    Push(c, 0x3E800000u);  // 0072E510 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0072E51A);  // 0072E515 call 0x0011E4F0
    c.ecx = R32(0x921FDCu);  // 0072E51A mov ecx, [0x00921FDC]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x93Cu)));  // 0072E520 mov al, byte ptr [ecx+0x93C]
    c.esp = c.esp + 0x4u;  // 0072E526 add esp, 0x04
    if ((c.eax & 0xFF) == 0) goto loc_0072E510;  // 0072E52B jz 0x0072E510
loc_0072E52D:
    Push(c, 0x809448u);  // 0072E52D push 0x809448
    c.ecx = c.esp + 0x3Cu;  // 0072E532 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0072E53B);  // 0072E536 call 0x0011EB50
    c.edx = R32(0x921FDCu);  // 0072E53B mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA78u);  // 0072E541 mov eax, [edx+0xA78]
    Push(c, c.ebp);  // 0072E547 push ebp
    Push(c, c.ebp);  // 0072E548 push ebp
    c.ecx = c.esp + 0x40u;  // 0072E549 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 0072E54D push ecx
    Push(c, c.eax);  // 0072E54E push eax
    W32(c.esp + 0x3Cu, 0x1u);  // 0072E54F mov dword ptr [esp+0x3C], 0x01
    CallAt(c, R32(0x92220Cu), 0x0072E55D);  // 0072E557 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0072E55D add esp, 0x10
    c.ecx = c.esp + 0x38u;  // 0072E560 lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.edi);  // 0072E564 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0072E56D);  // 0072E568 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0072E56D push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 0072E572 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0072E57B);  // 0072E576 call 0x0011EB50
    c.ebx = 0x2u;  // 0072E57B mov ebx, 0x02
    Push(c, 0x81D5B8u);  // 0072E580 push 0x81D5B8
    c.ecx = c.esp + 0x3Cu;  // 0072E585 lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.ebx);  // 0072E589 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0072E592);  // 0072E58D call 0x0011EB50
    Push(c, c.ebp);  // 0072E592 push ebp
    Push(c, c.ebp);  // 0072E593 push ebp
    c.edx = c.esp + 0x18u;  // 0072E594 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072E598 push edx
    c.eax = c.esp + 0x44u;  // 0072E599 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0072E59D push eax
    W8(c.esp + 0x3Cu, uint8_t(0x3u));  // 0072E59E mov byte ptr [esp+0x3C], 0x03
    CallAt(c, R32(0x9221CCu), 0x0072E5A9);  // 0072E5A3 call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0072E5A9 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x14u, c.eax);  // 0072E5AE mov [esp+0x14], eax
    if (ua == ub) {  // 0072E5B2 jnz 0x0072E5B8
        W32(c.esp + 0x14u, c.ebp);  // 0072E5B4 mov [esp+0x14], ebp
    }
    c.ecx = c.esp + 0x38u;  // 0072E5B8 lea ecx, [esp+0x38]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0072E5BC mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0072E5C5);  // 0072E5C0 call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 0072E5C5 lea ecx, [esp+0x10]
    W32(c.esp + 0x2Cu, c.edi);  // 0072E5C9 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0072E5D2);  // 0072E5CD call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072E5D2 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072E5D9 jz 0x0072E5E0
        c.ecx = c.eax + 0x4u;  // 0072E5DB lea ecx, [eax+0x04]
        goto loc_0072E5E2;  // 0072E5DE jmp 0x0072E5E2
    }
    c.ecx = 0u;  // 0072E5E0 xor ecx, ecx
loc_0072E5E2:
    c.edx = c.esp + 0x14u;  // 0072E5E2 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0072E5E6 push edx
    Push(c, 0x921FFCu);  // 0072E5E7 push 0x921FFC
    c.eax = c.eax + 0xA64u;  // 0072E5EC add eax, 0xA64
    Push(c, c.eax);  // 0072E5F1 push eax
    Push(c, c.ecx);  // 0072E5F2 push ecx
    c.ecx = R32(c.ecx);  // 0072E5F3 mov ecx, [ecx]
    c.eax = c.esp;  // 0072E5F5 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 0072E5F7 mov [esp+0x48], esp
    Push(c, 0x6EB2C0u);  // 0072E5FB push 0x6EB2C0
    Push(c, c.ebp);  // 0072E600 push ebp
    Push(c, c.ebp);  // 0072E601 push ebp
    Push(c, c.ebp);  // 0072E602 push ebp
    Push(c, c.ebp);  // 0072E603 push ebp
    W32(c.eax, c.ecx);  // 0072E604 mov [eax], ecx
    CallAt(c, 0x0073BEF0, 0x0072E60B);  // 0072E606 call 0x0073BEF0
    c.eax = R32(0x921FDCu);  // 0072E60B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0072E610 add esp, 0x24
    if (c.eax != c.ebp) {  // 0072E615 jz 0x0072E61C
        c.eax = c.eax + 0x4u;  // 0072E617 add eax, 0x04
        goto loc_0072E61E;  // 0072E61A jmp 0x0072E61E
    }
    c.eax = 0u;  // 0072E61C xor eax, eax
loc_0072E61E:
    c.esi = R32(c.eax);  // 0072E61E mov esi, [eax]
    Push(c, 0x14u);  // 0072E620 push 0x14
    CallAt(c, R32(0x922928u), 0x0072E628);  // 0072E622 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E628 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E62D jz 0x0072E64E
        W32(c.eax, 0x8023C8u);  // 0072E62F mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 0072E635 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0072E63C mov [eax+0x08], esi
        c.edx = R32(0x922EBCu);  // 0072E63F mov edx, [0x00922EBC]
        W32(c.eax + 0xCu, c.edx);  // 0072E645 mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072E648 mov byte ptr [eax+0x10], 0x00
        goto loc_0072E650;  // 0072E64C jmp 0x0072E650
    }
    c.eax = 0u;  // 0072E64E xor eax, eax
loc_0072E650:
    Push(c, c.ebp);  // 0072E650 push ebp
    Push(c, c.eax);  // 0072E651 push eax
    Push(c, c.esi);  // 0072E652 push esi
    Push(c, c.ebp);  // 0072E653 push ebp
    Push(c, c.ebp);  // 0072E654 push ebp
    Push(c, c.ebp);  // 0072E655 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E65C);  // 0072E656 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E65C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E661 add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E666 jz 0x0072E66D
        c.ecx = c.eax + 0x4u;  // 0072E668 lea ecx, [eax+0x04]
        goto loc_0072E66F;  // 0072E66B jmp 0x0072E66F
    }
    c.ecx = 0u;  // 0072E66D xor ecx, ecx
loc_0072E66F:
    c.eax = c.eax + 0xA64u;  // 0072E66F add eax, 0xA64
    Push(c, c.eax);  // 0072E674 push eax
    Push(c, c.ecx);  // 0072E675 push ecx
    c.ecx = R32(c.ecx);  // 0072E676 mov ecx, [ecx]
    c.eax = c.esp;  // 0072E678 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072E67A mov [esp+0x40], esp
    Push(c, 0x6ECF70u);  // 0072E67E push 0x6ECF70
    Push(c, c.ebp);  // 0072E683 push ebp
    Push(c, c.ebp);  // 0072E684 push ebp
    Push(c, c.ebp);  // 0072E685 push ebp
    Push(c, c.ebp);  // 0072E686 push ebp
    W32(c.eax, c.ecx);  // 0072E687 mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0072E68E);  // 0072E689 call 0x004B1850
    c.esp = c.esp + 0x1Cu;  // 0072E68E add esp, 0x1C
    Push(c, 0x81AE20u);  // 0072E691 push 0x81AE20
    c.ecx = c.esp + 0x3Cu;  // 0072E696 lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0072E69F);  // 0072E69A call 0x0011EB50
    Push(c, c.ebp);  // 0072E69F push ebp
    Push(c, c.ebp);  // 0072E6A0 push ebp
    Push(c, c.ebp);  // 0072E6A1 push ebp
    c.edx = c.esp + 0x44u;  // 0072E6A2 lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 0072E6A6 push 0xD786B4C
    Push(c, c.edx);  // 0072E6AB push edx
    W32(c.esp + 0x40u, 0x4u);  // 0072E6AC mov dword ptr [esp+0x40], 0x04
    CallAt(c, R32(0x9221C4u), 0x0072E6BA);  // 0072E6B4 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072E6BA add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 0072E6BD lea ecx, [esp+0x38]
    c.esi = c.eax;  // 0072E6C1 mov esi, eax
    W32(c.esp + 0x2Cu, c.edi);  // 0072E6C3 mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0072E6CC);  // 0072E6C7 call 0x0011D640
    c.eax = 0xE2A210CFu;  // 0072E6CC mov eax, 0xE2A210CF
    Push(c, c.eax);  // 0072E6D1 push eax
    Push(c, c.ecx);  // 0072E6D2 push ecx
    c.eax = c.esp;  // 0072E6D3 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072E6D5 mov [esp+0x40], esp
    W32(c.eax, c.esi);  // 0072E6D9 mov [eax], esi
    CallAt(c, 0x0011E570, 0x0072E6E0);  // 0072E6DB call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072E6E0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072E6E5 add esp, 0x08
    if (c.eax != c.ebp) {  // 0072E6EA jz 0x0072E6F1
        c.eax = c.eax + 0x4u;  // 0072E6EC add eax, 0x04
        goto loc_0072E6F3;  // 0072E6EF jmp 0x0072E6F3
    }
    c.eax = 0u;  // 0072E6F1 xor eax, eax
loc_0072E6F3:
    c.esi = R32(c.eax);  // 0072E6F3 mov esi, [eax]
    Push(c, 0xCu);  // 0072E6F5 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E6FD);  // 0072E6F7 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E6FD add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E702 jz 0x0072E716
        W32(c.eax, 0x7F5BA0u);  // 0072E704 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DD310u);  // 0072E70A mov dword ptr [eax+0x04], 0x6DD310
        W32(c.eax + 0x8u, c.esi);  // 0072E711 mov [eax+0x08], esi
        goto loc_0072E718;  // 0072E714 jmp 0x0072E718
    }
    c.eax = 0u;  // 0072E716 xor eax, eax
loc_0072E718:
    Push(c, c.ebp);  // 0072E718 push ebp
    Push(c, c.eax);  // 0072E719 push eax
    Push(c, c.esi);  // 0072E71A push esi
    Push(c, c.ebp);  // 0072E71B push ebp
    Push(c, c.ebp);  // 0072E71C push ebp
    Push(c, c.ebp);  // 0072E71D push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E724);  // 0072E71E call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E724 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E729 add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E72E jz 0x0072E735
        c.esi = c.eax + 0x4u;  // 0072E730 lea esi, [eax+0x04]
        goto loc_0072E737;  // 0072E733 jmp 0x0072E737
    }
    c.esi = 0u;  // 0072E735 xor esi, esi
loc_0072E737:
    Push(c, 0x81D59Cu);  // 0072E737 push 0x81D59C
    c.ecx = c.esp + 0x3Cu;  // 0072E73C lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0072E745);  // 0072E740 call 0x0011EB50
    Push(c, c.eax);  // 0072E745 push eax
    Push(c, c.ecx);  // 0072E746 push ecx
    c.ecx = R32(c.esi);  // 0072E747 mov ecx, [esi]
    c.eax = c.esp;  // 0072E749 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072E74B mov [esp+0x1C], esp
    Push(c, 0x6E8710u);  // 0072E74F push 0x6E8710
    Push(c, c.ebp);  // 0072E754 push ebp
    Push(c, c.ebp);  // 0072E755 push ebp
    Push(c, c.ebp);  // 0072E756 push ebp
    Push(c, c.ebp);  // 0072E757 push ebp
    W32(c.esp + 0x48u, 0x5u);  // 0072E758 mov dword ptr [esp+0x48], 0x05
    W32(c.eax, c.ecx);  // 0072E760 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x0072E767);  // 0072E762 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 0072E767 add esp, 0x1C
    c.ecx = c.esp + 0x38u;  // 0072E76A lea ecx, [esp+0x38]
    W32(c.esp + 0x2Cu, c.edi);  // 0072E76E mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0072E777);  // 0072E772 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072E777 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072E77E jz 0x0072E785
        c.eax = c.eax + 0x4u;  // 0072E780 add eax, 0x04
        goto loc_0072E787;  // 0072E783 jmp 0x0072E787
    }
    c.eax = 0u;  // 0072E785 xor eax, eax
loc_0072E787:
    c.esi = R32(c.eax);  // 0072E787 mov esi, [eax]
    Push(c, 0xCu);  // 0072E789 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E791);  // 0072E78B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E791 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E796 jz 0x0072E7AA
        W32(c.eax, 0x7F5BA0u);  // 0072E798 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DD1A0u);  // 0072E79E mov dword ptr [eax+0x04], 0x6DD1A0
        W32(c.eax + 0x8u, c.esi);  // 0072E7A5 mov [eax+0x08], esi
        goto loc_0072E7AC;  // 0072E7A8 jmp 0x0072E7AC
    }
    c.eax = 0u;  // 0072E7AA xor eax, eax
loc_0072E7AC:
    Push(c, c.ebp);  // 0072E7AC push ebp
    Push(c, c.eax);  // 0072E7AD push eax
    Push(c, c.esi);  // 0072E7AE push esi
    Push(c, c.ebp);  // 0072E7AF push ebp
    Push(c, c.ebp);  // 0072E7B0 push ebp
    Push(c, c.ebp);  // 0072E7B1 push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E7B8);  // 0072E7B2 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072E7B8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E7BD add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E7C2 jz 0x0072E7C9
        c.ecx = c.eax + 0x4u;  // 0072E7C4 lea ecx, [eax+0x04]
        goto loc_0072E7CB;  // 0072E7C7 jmp 0x0072E7CB
    }
    c.ecx = 0u;  // 0072E7C9 xor ecx, ecx
loc_0072E7CB:
    c.edx = R32(c.ecx);  // 0072E7CB mov edx, [ecx]
    c.eax = 0xEA7F440Fu;  // 0072E7CD mov eax, 0xEA7F440F
    Push(c, c.eax);  // 0072E7D2 push eax
    Push(c, c.ecx);  // 0072E7D3 push ecx
    c.eax = c.esp;  // 0072E7D4 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072E7D6 mov [esp+0x40], esp
    W32(c.eax, c.edx);  // 0072E7DA mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072E7E1);  // 0072E7DC call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0072E7E1 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0072E7E4 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0072E7E9 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072E7F2);  // 0072E7ED call 0x0011EB50
    c.ebx = 0x6u;  // 0072E7F2 mov ebx, 0x06
    Push(c, 0x81D58Cu);  // 0072E7F7 push 0x81D58C
    c.ecx = c.esp + 0x3Cu;  // 0072E7FC lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.ebx);  // 0072E800 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0072E809);  // 0072E804 call 0x0011EB50
    Push(c, c.ebp);  // 0072E809 push ebp
    Push(c, c.ebp);  // 0072E80A push ebp
    c.eax = c.esp + 0x1Cu;  // 0072E80B lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072E80F push eax
    c.ecx = c.esp + 0x44u;  // 0072E810 lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0072E814 push ecx
    W8(c.esp + 0x3Cu, uint8_t(0x7u));  // 0072E815 mov byte ptr [esp+0x3C], 0x07
    CallAt(c, R32(0x9221CCu), 0x0072E820);  // 0072E81A call [0x009221CC]
    c.esi = c.eax;  // 0072E820 mov esi, eax
    c.esp = c.esp + 0x10u;  // 0072E822 add esp, 0x10
    c.ecx = c.esp + 0x38u;  // 0072E827 lea ecx, [esp+0x38]
    if (c.esi == c.edi) c.esi = c.ebp;  // 0072E82B cmovz esi, ebp (flags of 0072E825 cmp esi, edi)
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0072E82E mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0072E837);  // 0072E832 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072E837 lea ecx, [esp+0x14]
    W32(c.esp + 0x2Cu, c.edi);  // 0072E83B mov [esp+0x2C], edi
    CallAt(c, 0x0011D640, 0x0072E844);  // 0072E83F call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072E844 mov eax, [0x00921FDC]
    if (c.eax != c.ebp) {  // 0072E84B jz 0x0072E852
        c.edi = c.eax + 0x4u;  // 0072E84D lea edi, [eax+0x04]
        goto loc_0072E854;  // 0072E850 jmp 0x0072E854
    }
    c.edi = 0u;  // 0072E852 xor edi, edi
loc_0072E854:
    c.edx = R32(0x921FFCu);  // 0072E854 mov edx, [0x00921FFC]
    Push(c, c.esi);  // 0072E85A push esi
    Push(c, c.ecx);  // 0072E85B push ecx
    c.eax = c.esp;  // 0072E85C mov eax, esp
    W32(c.eax, c.edx);  // 0072E85E mov [eax], edx
    c.eax = R32(0x921FDCu);  // 0072E860 mov eax, [0x00921FDC]
    W32(c.esp + 0x40u, c.esp);  // 0072E865 mov [esp+0x40], esp
    c.esp = c.esp - 0xCu;  // 0072E869 sub esp, 0x0C
    c.ecx = c.esp;  // 0072E86C mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072E86E add eax, 0xA64
    W32(c.esp + 0x4Cu, c.esp);  // 0072E873 mov [esp+0x4C], esp
    Push(c, c.eax);  // 0072E877 push eax
    W32(c.ecx, c.ebp);  // 0072E878 mov [ecx], ebp
    W32(c.ecx + 0x4u, c.ebp);  // 0072E87A mov [ecx+0x04], ebp
    W32(c.ecx + 0x8u, c.ebp);  // 0072E87D mov [ecx+0x08], ebp
    CallAt(c, 0x0045C270, 0x0072E885);  // 0072E880 call 0x0045C270
    Push(c, c.ecx);  // 0072E885 push ecx
    c.ecx = R32(c.edi);  // 0072E886 mov ecx, [edi]
    c.eax = c.esp;  // 0072E888 mov eax, esp
    W32(c.esp + 0x50u, c.esp);  // 0072E88A mov [esp+0x50], esp
    W32(c.eax, c.ecx);  // 0072E88E mov [eax], ecx
    CallAt(c, 0x006EB2C0, 0x0072E895);  // 0072E890 call 0x006EB2C0
    c.eax = R32(0x921FDCu);  // 0072E895 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072E89A add esp, 0x18
    if (c.eax != c.ebp) {  // 0072E89F jz 0x0072E8A6
        c.eax = c.eax + 0x4u;  // 0072E8A1 add eax, 0x04
        goto loc_0072E8A8;  // 0072E8A4 jmp 0x0072E8A8
    }
    c.eax = 0u;  // 0072E8A6 xor eax, eax
loc_0072E8A8:
    c.esi = R32(c.eax);  // 0072E8A8 mov esi, [eax]
    Push(c, 0x14u);  // 0072E8AA push 0x14
    CallAt(c, R32(0x922928u), 0x0072E8B2);  // 0072E8AC call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E8B2 add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E8B7 jz 0x0072E8D8
        W32(c.eax, 0x8023C8u);  // 0072E8B9 mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 0072E8BF mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0072E8C6 mov [eax+0x08], esi
        c.edx = R32(0x922EBCu);  // 0072E8C9 mov edx, [0x00922EBC]
        W32(c.eax + 0xCu, c.edx);  // 0072E8CF mov [eax+0x0C], edx
        W8(c.eax + 0x10u, uint8_t(0x0u));  // 0072E8D2 mov byte ptr [eax+0x10], 0x00
        goto loc_0072E8DA;  // 0072E8D6 jmp 0x0072E8DA
    }
    c.eax = 0u;  // 0072E8D8 xor eax, eax
loc_0072E8DA:
    Push(c, c.ebp);  // 0072E8DA push ebp
    Push(c, c.eax);  // 0072E8DB push eax
    Push(c, c.esi);  // 0072E8DC push esi
    Push(c, c.ebp);  // 0072E8DD push ebp
    Push(c, c.ebp);  // 0072E8DE push ebp
    Push(c, c.ebp);  // 0072E8DF push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E8E6);  // 0072E8E0 call [0x0092216C]
    Push(c, 0x3F800000u);  // 0072E8E6 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0072E8F0);  // 0072E8EB call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072E8F0 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072E8F5 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0072E8FA jz 0x0072E901
        c.ecx = c.eax + 0x4u;  // 0072E8FC lea ecx, [eax+0x04]
        goto loc_0072E903;  // 0072E8FF jmp 0x0072E903
    }
    c.ecx = 0u;  // 0072E901 xor ecx, ecx
loc_0072E903:
    c.eax = c.eax + 0xA64u;  // 0072E903 add eax, 0xA64
    Push(c, c.eax);  // 0072E908 push eax
    Push(c, c.ecx);  // 0072E909 push ecx
    c.ecx = R32(c.ecx);  // 0072E90A mov ecx, [ecx]
    c.eax = c.esp;  // 0072E90C mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 0072E90E mov [esp+0x40], esp
    Push(c, 0x6ECF70u);  // 0072E912 push 0x6ECF70
    Push(c, c.ebp);  // 0072E917 push ebp
    Push(c, c.ebp);  // 0072E918 push ebp
    Push(c, c.ebp);  // 0072E919 push ebp
    Push(c, c.ebp);  // 0072E91A push ebp
    W32(c.eax, c.ecx);  // 0072E91B mov [eax], ecx
    CallAt(c, 0x004B1850, 0x0072E922);  // 0072E91D call 0x004B1850
    c.eax = R32(0x921FDCu);  // 0072E922 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072E927 add esp, 0x1C
    if (c.eax != c.ebp) {  // 0072E92C jz 0x0072E933
        c.eax = c.eax + 0x4u;  // 0072E92E add eax, 0x04
        goto loc_0072E935;  // 0072E931 jmp 0x0072E935
    }
    c.eax = 0u;  // 0072E933 xor eax, eax
loc_0072E935:
    c.esi = R32(c.eax);  // 0072E935 mov esi, [eax]
    Push(c, 0xCu);  // 0072E937 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072E93F);  // 0072E939 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072E93F add esp, 0x04
    if (c.eax != c.ebp) {  // 0072E944 jz 0x0072E958
        W32(c.eax, 0x7F5BA0u);  // 0072E946 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x72DB60u);  // 0072E94C mov dword ptr [eax+0x04], 0x72DB60
        W32(c.eax + 0x8u, c.esi);  // 0072E953 mov [eax+0x08], esi
        goto loc_0072E95A;  // 0072E956 jmp 0x0072E95A
    }
    c.eax = 0u;  // 0072E958 xor eax, eax
loc_0072E95A:
    Push(c, c.ebp);  // 0072E95A push ebp
    Push(c, c.eax);  // 0072E95B push eax
    Push(c, c.esi);  // 0072E95C push esi
    Push(c, c.ebp);  // 0072E95D push ebp
    Push(c, c.ebp);  // 0072E95E push ebp
    Push(c, c.ebp);  // 0072E95F push ebp
    CallAt(c, R32(0x92216Cu), 0x0072E966);  // 0072E960 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072E966 add esp, 0x18
    Push(c, 0x81AEB4u);  // 0072E969 push 0x81AEB4
    c.ecx = c.esp + 0x3Cu;  // 0072E96E lea ecx, [esp+0x3C]
    CallAt(c, 0x0011EB50, 0x0072E977);  // 0072E972 call 0x0011EB50
    Push(c, c.ebp);  // 0072E977 push ebp
    Push(c, c.ebp);  // 0072E978 push ebp
    Push(c, c.ebp);  // 0072E979 push ebp
    c.edx = c.esp + 0x44u;  // 0072E97A lea edx, [esp+0x44]
    Push(c, 0xD786B4Cu);  // 0072E97E push 0xD786B4C
    Push(c, c.edx);  // 0072E983 push edx
    W32(c.esp + 0x40u, 0x8u);  // 0072E984 mov dword ptr [esp+0x40], 0x08
    CallAt(c, R32(0x9221C4u), 0x0072E992);  // 0072E98C call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072E992 add esp, 0x14
    c.ecx = c.esp + 0x38u;  // 0072E995 lea ecx, [esp+0x38]
    c.esi = c.eax;  // 0072E999 mov esi, eax
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0072E99B mov dword ptr [esp+0x2C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x0072E9A8);  // 0072E9A3 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072E9A8 mov eax, [0x00921FDC]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA94u)));  // 0072E9AD mov cl, byte ptr [eax+0xA94]
    if ((c.ecx & 0xFF) == 0) {  // 0072E9B5 jnz 0x0072E9CC
        Push(c, 0x83AA58u);  // 0072E9B7 push 0x83AA58
        Push(c, c.ecx);  // 0072E9BC push ecx
        c.eax = c.esp;  // 0072E9BD mov eax, esp
        W32(c.esp + 0x40u, c.esp);  // 0072E9BF mov [esp+0x40], esp
        W32(c.eax, c.esi);  // 0072E9C3 mov [eax], esi
        CallAt(c, 0x0011E750, 0x0072E9CA);  // 0072E9C5 call 0x0011E750
        goto loc_0072E9DA;  // 0072E9CA jmp 0x0072E9DA
    }
    c.ecx = R32(0x921FFCu);  // 0072E9CC mov ecx, [0x00921FFC]
    Push(c, c.ecx);  // 0072E9D2 push ecx
    Push(c, c.esi);  // 0072E9D3 push esi
    CallAt(c, R32(0x92252Cu), 0x0072E9DA);  // 0072E9D4 call [0x0092252C]
loc_0072E9DA:
    c.esp = c.esp + 0x8u;  // 0072E9DA add esp, 0x08
    Push(c, 0x3E800000u);  // 0072E9DD push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x0072E9E7);  // 0072E9E2 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 0072E9E7 add esp, 0x04
    W32(c.esp + 0x18u, c.ebp);  // 0072E9EA mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 0072E9EE mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 0072E9F2 mov [esp+0x20], ebp
    c.ebx = 0x9u;  // 0072E9F6 mov ebx, 0x09
    Push(c, 0x81D578u);  // 0072E9FB push 0x81D578
    c.ecx = c.esp + 0x3Cu;  // 0072EA00 lea ecx, [esp+0x3C]
    W32(c.esp + 0x30u, c.ebx);  // 0072EA04 mov [esp+0x30], ebx
    CallAt(c, 0x0011EB50, 0x0072EA0D);  // 0072EA08 call 0x0011EB50
    Push(c, c.ebp);  // 0072EA0D push ebp
    c.edx = c.esp + 0x1Cu;  // 0072EA0E lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0072EA12 push edx
    c.eax = 0x2D36ED4Eu;  // 0072EA13 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 0072EA18 push eax
    c.eax = c.esp + 0x44u;  // 0072EA19 lea eax, [esp+0x44]
    Push(c, c.eax);  // 0072EA1D push eax
    W8(c.esp + 0x3Cu, uint8_t(0xAu));  // 0072EA1E mov byte ptr [esp+0x3C], 0x0A
    CallAt(c, 0x0011F5D0, 0x0072EA28);  // 0072EA23 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 0072EA28 add esp, 0x10
    c.ecx = c.esp + 0x38u;  // 0072EA2B lea ecx, [esp+0x38]
    W8(c.esp + 0x2Cu, uint8_t((c.ebx & 0xFF)));  // 0072EA2F mov byte ptr [esp+0x2C], bl
    CallAt(c, 0x0011D640, 0x0072EA38);  // 0072EA33 call 0x0011D640
    c.ecx = R32(c.esp + 0x20u);  // 0072EA38 mov ecx, [esp+0x20]
    if (int32_t(c.ecx) <= int32_t(c.ebp)) goto loc_0072EAE0;  // 0072EA3E jle 0x0072EAE0
    c.eax = 0u;  // 0072EA44 xor eax, eax
    c.esi = 0u;  // 0072EA46 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > 0) ? 1u : 0u);  // 0072EA4A setnle al
    if (c.eax == 0) goto loc_0072EAE0;  // 0072EA4F jz 0x0072EAE0
    LoadSS(c, 0, R32(0x83EBA8u));  // 0072EA55 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0072EA5D movss [esp+0x38], xmm0
    c.ebx = R32(c.esp + 0x38u);  // 0072EA63 mov ebx, [esp+0x38]
    c.ebp = 0x6ED1D0u;  // 0072EA67 mov ebp, 0x6ED1D0
    c.esp = c.esp;  // 0072EA6C lea esp, [esp]
loc_0072EA70:
    if (c.esi < c.ecx) {  // 0072EA72 jnb 0x0072EA7D
        c.ecx = R32(c.esp + 0x18u);  // 0072EA74 mov ecx, [esp+0x18]
        c.eax = c.ecx + c.esi * 4;  // 0072EA78 lea eax, [ecx+esi*4]
        goto loc_0072EA95;  // 0072EA7B jmp 0x0072EA95
    }
    c.eax = c.esi + 0x1u;  // 0072EA7D lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 0072EA80 lea edx, [eax+0x03]
    Push(c, c.edx);  // 0072EA83 push edx
    Push(c, c.eax);  // 0072EA84 push eax
    c.ecx = c.esp + 0x20u;  // 0072EA85 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x0072EA8E);  // 0072EA89 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 0072EA8E mov eax, [esp+0x18]
    c.eax = c.eax + c.esi * 4;  // 0072EA92 lea eax, [eax+esi*4]
loc_0072EA95:
    c.edi = R32(c.eax);  // 0072EA95 mov edi, [eax]
    Push(c, 0x14u);  // 0072EA97 push 0x14
    CallAt(c, R32(0x922928u), 0x0072EA9F);  // 0072EA99 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072EA9F add esp, 0x04
    if (c.eax != 0) {  // 0072EAA4 jz 0x0072EABB
        W32(c.eax, 0x7F8FA0u);  // 0072EAA6 mov dword ptr [eax], 0x7F8FA0
        W32(c.eax + 0x4u, c.ebp);  // 0072EAAC mov [eax+0x04], ebp
        W32(c.eax + 0x8u, c.edi);  // 0072EAAF mov [eax+0x08], edi
        W8(c.eax + 0xCu, uint8_t(0x1u));  // 0072EAB2 mov byte ptr [eax+0x0C], 0x01
        W32(c.eax + 0x10u, c.ebx);  // 0072EAB6 mov [eax+0x10], ebx
        goto loc_0072EABD;  // 0072EAB9 jmp 0x0072EABD
    }
    c.eax = 0u;  // 0072EABB xor eax, eax
loc_0072EABD:
    Push(c, 0x0u);  // 0072EABD push 0x00
    Push(c, c.eax);  // 0072EABF push eax
    Push(c, c.edi);  // 0072EAC0 push edi
    Push(c, 0x0u);  // 0072EAC1 push 0x00
    Push(c, 0x0u);  // 0072EAC3 push 0x00
    Push(c, 0x0u);  // 0072EAC5 push 0x00
    CallAt(c, R32(0x92216Cu), 0x0072EACD);  // 0072EAC7 call [0x0092216C]
    c.ecx = R32(c.esp + 0x38u);  // 0072EACD mov ecx, [esp+0x38]
    c.esp = c.esp + 0x18u;  // 0072EAD1 add esp, 0x18
    c.esi = c.esi + 1u;  // 0072EAD4 inc esi
    c.eax = 0u;  // 0072EAD5 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 0072EAD9 setl al
    if (c.eax != 0) goto loc_0072EA70;  // 0072EADE jnz 0x0072EA70
loc_0072EAE0:
    c.eax = R32(c.esp + 0x18u);  // 0072EAE0 mov eax, [esp+0x18]
    ua = c.eax;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 0072EAE6 mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != 0) {  // 0072EAEE jz 0x0072EAF9
        Push(c, c.eax);  // 0072EAF0 push eax
        CallAt(c, 0x002F5E10, 0x0072EAF6);  // 0072EAF1 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0072EAF6 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 0072EAF9 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 0072EAFD pop edi
    c.esi = Pop(c);  // 0072EAFE pop esi
    c.ebp = Pop(c);  // 0072EAFF pop ebp
    W32(c.fs_base, c.ecx);  // 0072EB00 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072EB07 pop ebx
    c.esp = c.esp + 0x20u;  // 0072EB08 add esp, 0x20
    return Ret(c);  // 0072EB0B ret
}

// BroLvl_mons1_Event5MortarRun_WaitTillLoop_72EED0 (0072EED0): the texts targetname, event5_chain4, event5_mortarRun_start, trigger, event5_mortarRun_end, event5_mortarRun_checkPlayerAdvance, chk_mill2; calls ScriptString_FromText, ScriptString_Release, Scr_StartThread_ent_vec_f_str_MONS1, Scr_WaitTill, Scr_StartThread_ent_vec_f_str_f_MONS1_73C010, Scr_Wait, PtrVector_Assign_PROLOGUE_45C270, BroLvl_mons1_CopyEntArrayLoop, ScrWait_NotifyName, ScriptString_Copy, Mission_StartThread13D650; the script interface's 0x9221CC, 0x922928, 0x92216C, 0x9221A4, 0x9221C4, 0x922320; a loop; an SEH frame
void BroLvl_mons1_Event5MortarRun_WaitTillLoop_72EED0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0072EED0 push 0xFFFFFFFF
    Push(c, 0x3647AAu);  // 0072EED2 push 0x3647AA
    c.eax = R32(c.fs_base);  // 0072EED7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072EEDD push eax
    W32(c.fs_base, c.esp);  // 0072EEDE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 0072EEE5 sub esp, 0x10
    Push(c, c.ebx);  // 0072EEE8 push ebx
    Push(c, c.esi);  // 0072EEE9 push esi
    Push(c, c.edi);  // 0072EEEA push edi
    Push(c, 0x82DDA8u);  // 0072EEEB push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0072EEF0 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0072EEF9);  // 0072EEF4 call 0x0011EB50
    c.ebx = 0u;  // 0072EEF9 xor ebx, ebx
    Push(c, 0x81D628u);  // 0072EEFB push 0x81D628
    c.ecx = c.esp + 0x14u;  // 0072EF00 lea ecx, [esp+0x14]
    W32(c.esp + 0x28u, c.ebx);  // 0072EF04 mov [esp+0x28], ebx
    CallAt(c, 0x0011EB50, 0x0072EF0D);  // 0072EF08 call 0x0011EB50
    Push(c, c.ebx);  // 0072EF0D push ebx
    Push(c, c.ebx);  // 0072EF0E push ebx
    c.eax = c.esp + 0x1Cu;  // 0072EF0F lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0072EF13 push eax
    c.ecx = c.esp + 0x1Cu;  // 0072EF14 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 0072EF18 push ecx
    W8(c.esp + 0x34u, uint8_t(0x1u));  // 0072EF19 mov byte ptr [esp+0x34], 0x01
    CallAt(c, R32(0x9221CCu), 0x0072EF24);  // 0072EF1E call [0x009221CC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0072EF24 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 0072EF27 add esp, 0x10
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x18u, c.eax);  // 0072EF2C mov [esp+0x18], eax
    if (ua == ub) {  // 0072EF30 jnz 0x0072EF36
        W32(c.esp + 0x18u, c.ebx);  // 0072EF32 mov [esp+0x18], ebx
    }
    c.ecx = c.esp + 0x10u;  // 0072EF36 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t((c.ebx & 0xFF)));  // 0072EF3A mov byte ptr [esp+0x24], bl
    CallAt(c, 0x0011D640, 0x0072EF43);  // 0072EF3E call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0072EF43 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 0072EF47 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072EF50);  // 0072EF4B call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072EF50 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0072EF57 jz 0x0072EF5E
        c.ecx = c.eax + 0x4u;  // 0072EF59 lea ecx, [eax+0x04]
        goto loc_0072EF60;  // 0072EF5C jmp 0x0072EF60
    }
    c.ecx = 0u;  // 0072EF5E xor ecx, ecx
loc_0072EF60:
    c.edx = c.esp + 0x18u;  // 0072EF60 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072EF64 push edx
    Push(c, 0x921FFCu);  // 0072EF65 push 0x921FFC
    c.eax = c.eax + 0xA64u;  // 0072EF6A add eax, 0xA64
    Push(c, c.eax);  // 0072EF6F push eax
    Push(c, c.ecx);  // 0072EF70 push ecx
    c.ecx = R32(c.ecx);  // 0072EF71 mov ecx, [ecx]
    c.eax = c.esp;  // 0072EF73 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072EF75 mov [esp+0x24], esp
    Push(c, 0x6EB2C0u);  // 0072EF79 push 0x6EB2C0
    Push(c, c.ebx);  // 0072EF7E push ebx
    Push(c, c.ebx);  // 0072EF7F push ebx
    Push(c, c.ebx);  // 0072EF80 push ebx
    Push(c, c.ebx);  // 0072EF81 push ebx
    W32(c.eax, c.ecx);  // 0072EF82 mov [eax], ecx
    CallAt(c, 0x0073BEF0, 0x0072EF89);  // 0072EF84 call 0x0073BEF0
    c.eax = R32(0x921FDCu);  // 0072EF89 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0072EF8E add esp, 0x24
    if (c.eax != c.ebx) {  // 0072EF93 jz 0x0072EF9A
        c.eax = c.eax + 0x4u;  // 0072EF95 add eax, 0x04
        goto loc_0072EF9C;  // 0072EF98 jmp 0x0072EF9C
    }
    c.eax = 0u;  // 0072EF9A xor eax, eax
loc_0072EF9C:
    c.esi = R32(c.eax);  // 0072EF9C mov esi, [eax]
    Push(c, 0x14u);  // 0072EF9E push 0x14
    CallAt(c, R32(0x922928u), 0x0072EFA6);  // 0072EFA0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072EFA6 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072EFAB jz 0x0072EFCA
        W32(c.eax, 0x8023C8u);  // 0072EFAD mov dword ptr [eax], 0x8023C8
        W32(c.eax + 0x4u, 0x6F5910u);  // 0072EFB3 mov dword ptr [eax+0x04], 0x6F5910
        W32(c.eax + 0x8u, c.esi);  // 0072EFBA mov [eax+0x08], esi
        W32(c.eax + 0xCu, 0x29u);  // 0072EFBD mov dword ptr [eax+0x0C], 0x29
        W8(c.eax + 0x10u, uint8_t(0x1u));  // 0072EFC4 mov byte ptr [eax+0x10], 0x01
        goto loc_0072EFCC;  // 0072EFC8 jmp 0x0072EFCC
    }
    c.eax = 0u;  // 0072EFCA xor eax, eax
loc_0072EFCC:
    Push(c, c.ebx);  // 0072EFCC push ebx
    Push(c, c.eax);  // 0072EFCD push eax
    Push(c, c.esi);  // 0072EFCE push esi
    Push(c, c.ebx);  // 0072EFCF push ebx
    Push(c, c.ebx);  // 0072EFD0 push ebx
    Push(c, c.ebx);  // 0072EFD1 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072EFD8);  // 0072EFD2 call [0x0092216C]
    c.edx = R32(0x921FDCu);  // 0072EFD8 mov edx, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072EFDE add esp, 0x18
    c.eax = 0x32304Cu;  // 0072EFE1 mov eax, 0x32304C
    Push(c, c.eax);  // 0072EFE6 push eax
    W8(c.edx + 0x260u, uint8_t((c.ebx & 0xFF)));  // 0072EFE7 mov byte ptr [edx+0x260], bl
    Push(c, c.ecx);  // 0072EFED push ecx
    c.ecx = R32(0x921FDCu);  // 0072EFEE mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA60u);  // 0072EFF4 mov edx, [ecx+0xA60]
    c.eax = c.esp;  // 0072EFFA mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072EFFC mov [esp+0x20], esp
    W32(c.eax, c.edx);  // 0072F000 mov [eax], edx
    CallAt(c, 0x0011E570, 0x0072F007);  // 0072F002 call 0x0011E570
    c.eax = R32(0x921FDCu);  // 0072F007 mov eax, [0x00921FDC]
    c.esi = R32(c.eax + 0xA78u);  // 0072F00C mov esi, [eax+0xA78]
    Push(c, 0xCu);  // 0072F012 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F01A);  // 0072F014 call [0x00922928]
    c.esp = c.esp + 0xCu;  // 0072F01A add esp, 0x0C
    if (c.eax != c.ebx) {  // 0072F01F jz 0x0072F033
        W32(c.eax, 0x7F5BA0u);  // 0072F021 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5A70u);  // 0072F027 mov dword ptr [eax+0x04], 0x6E5A70
        W32(c.eax + 0x8u, c.esi);  // 0072F02E mov [eax+0x08], esi
        goto loc_0072F035;  // 0072F031 jmp 0x0072F035
    }
    c.eax = 0u;  // 0072F033 xor eax, eax
loc_0072F035:
    Push(c, c.ebx);  // 0072F035 push ebx
    Push(c, c.eax);  // 0072F036 push eax
    Push(c, c.esi);  // 0072F037 push esi
    Push(c, c.ebx);  // 0072F038 push ebx
    Push(c, c.ebx);  // 0072F039 push ebx
    Push(c, c.ebx);  // 0072F03A push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F041);  // 0072F03B call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F041 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F046 add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F04B jz 0x0072F052
        c.ecx = c.eax + 0x4u;  // 0072F04D lea ecx, [eax+0x04]
        goto loc_0072F054;  // 0072F050 jmp 0x0072F054
    }
    c.ecx = 0u;  // 0072F052 xor ecx, ecx
loc_0072F054:
    LoadSS(c, 0, R32(0x83EAF8u));  // 0072F054 movss xmm0, dword ptr [0x0083EAF8]
    c.edx = c.esp + 0x18u;  // 0072F05C lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072F060 push edx
    c.edx = c.esp + 0x18u;  // 0072F061 lea edx, [esp+0x18]
    Push(c, c.edx);  // 0072F065 push edx
    c.edx = c.esp + 0x17u;  // 0072F066 lea edx, [esp+0x17]
    Push(c, c.edx);  // 0072F06A push edx
    c.eax = c.eax + 0xA64u;  // 0072F06B add eax, 0xA64
    Push(c, c.eax);  // 0072F070 push eax
    Push(c, c.ecx);  // 0072F071 push ecx
    c.ecx = R32(c.ecx);  // 0072F072 mov ecx, [ecx]
    c.eax = c.esp;  // 0072F074 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0072F076 mov [esp+0x24], esp
    Push(c, 0x6ED8D0u);  // 0072F07A push 0x6ED8D0
    Push(c, c.ebx);  // 0072F07F push ebx
    Push(c, c.ebx);  // 0072F080 push ebx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 0072F081 movss [esp+0x38], xmm0
    LoadSS(c, 0, R32(0x83EB20u));  // 0072F087 movss xmm0, dword ptr [0x0083EB20]
    Push(c, c.ebx);  // 0072F08F push ebx
    Push(c, c.ebx);  // 0072F090 push ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 0072F091 movss [esp+0x3C], xmm0
    W8(c.esp + 0x37u, uint8_t(0x1u));  // 0072F097 mov byte ptr [esp+0x37], 0x01
    W32(c.eax, c.ecx);  // 0072F09C mov [eax], ecx
    CallAt(c, 0x0073C010, 0x0072F0A3);  // 0072F09E call 0x0073C010
    Push(c, 0x3FC00000u);  // 0072F0A3 push 0x3FC00000
    CallAt(c, 0x0011E4F0, 0x0072F0AD);  // 0072F0A8 call 0x0011E4F0
    c.esp = c.esp + 0x2Cu;  // 0072F0AD add esp, 0x2C
loc_0072F0B0:
    LoadSS(c, 0, R32(0x83ECF4u));  // 0072F0B0 movss xmm0, dword ptr [0x0083ECF4]
    Push(c, c.ecx);  // 0072F0B8 push ecx
    c.eax = c.esp;  // 0072F0B9 mov eax, esp
    W32(c.eax, c.xmm[0].u[0]);  // 0072F0BB movss [eax], xmm0
    c.eax = R32(0x921FDCu);  // 0072F0BF mov eax, [0x00921FDC]
    W32(c.esp + 0x1Cu, c.esp);  // 0072F0C4 mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 0072F0C8 sub esp, 0x0C
    c.ecx = c.esp;  // 0072F0CB mov ecx, esp
    c.eax = c.eax + 0xA64u;  // 0072F0CD add eax, 0xA64
    W32(c.esp + 0x28u, c.esp);  // 0072F0D2 mov [esp+0x28], esp
    Push(c, c.eax);  // 0072F0D6 push eax
    W32(c.ecx, c.ebx);  // 0072F0D7 mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 0072F0D9 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 0072F0DC mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x0072F0E4);  // 0072F0DF call 0x0045C270
    c.edx = c.esp + 0x1Fu;  // 0072F0E4 lea edx, [esp+0x1F]
    Push(c, c.edx);  // 0072F0E8 push edx
    CallAt(c, 0x006EB0D0, 0x0072F0EE);  // 0072F0E9 call 0x006EB0D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 0072F0EE mov cl, byte ptr [eax]
    c.esp = c.esp + 0x14u;  // 0072F0F0 add esp, 0x14
    if ((c.ecx & 0xFF) == (c.ebx & 0xFF)) {  // 0072F0F5 jnz 0x0072F106
        Push(c, 0x3E800000u);  // 0072F0F7 push 0x3E800000
        CallAt(c, 0x0011E4F0, 0x0072F101);  // 0072F0FC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 0072F101 add esp, 0x04
        goto loc_0072F0B0;  // 0072F104 jmp 0x0072F0B0
    }
    c.eax = R32(0x921FDCu);  // 0072F106 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0072F10D jz 0x0072F114
        c.eax = c.eax + 0x4u;  // 0072F10F add eax, 0x04
        goto loc_0072F116;  // 0072F112 jmp 0x0072F116
    }
    c.eax = 0u;  // 0072F114 xor eax, eax
loc_0072F116:
    c.eax = R32(c.eax);  // 0072F116 mov eax, [eax]
    Push(c, 0x4B203259u);  // 0072F118 push 0x4B203259
    Push(c, c.eax);  // 0072F11D push eax
    CallAt(c, R32(0x9221A4u), 0x0072F124);  // 0072F11E call [0x009221A4]
    c.eax = R32(0x921FDCu);  // 0072F124 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072F129 add esp, 0x08
    if (c.eax != c.ebx) {  // 0072F12E jz 0x0072F135
        c.eax = c.eax + 0x4u;  // 0072F130 add eax, 0x04
        goto loc_0072F137;  // 0072F133 jmp 0x0072F137
    }
    c.eax = 0u;  // 0072F135 xor eax, eax
loc_0072F137:
    c.esi = R32(c.eax);  // 0072F137 mov esi, [eax]
    Push(c, 0xCu);  // 0072F139 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F141);  // 0072F13B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F141 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F146 jz 0x0072F15A
        W32(c.eax, 0x7F5BA0u);  // 0072F148 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FBD90u);  // 0072F14E mov dword ptr [eax+0x04], 0x6FBD90
        W32(c.eax + 0x8u, c.esi);  // 0072F155 mov [eax+0x08], esi
        goto loc_0072F15C;  // 0072F158 jmp 0x0072F15C
    }
    c.eax = 0u;  // 0072F15A xor eax, eax
loc_0072F15C:
    Push(c, c.ebx);  // 0072F15C push ebx
    Push(c, c.eax);  // 0072F15D push eax
    Push(c, c.esi);  // 0072F15E push esi
    Push(c, c.ebx);  // 0072F15F push ebx
    Push(c, c.ebx);  // 0072F160 push ebx
    Push(c, c.ebx);  // 0072F161 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F168);  // 0072F162 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F168 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F16D add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F172 jz 0x0072F179
        c.eax = c.eax + 0x4u;  // 0072F174 add eax, 0x04
        goto loc_0072F17B;  // 0072F177 jmp 0x0072F17B
    }
    c.eax = 0u;  // 0072F179 xor eax, eax
loc_0072F17B:
    c.esi = R32(c.eax);  // 0072F17B mov esi, [eax]
    Push(c, 0xCu);  // 0072F17D push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F185);  // 0072F17F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F185 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F18A jz 0x0072F19E
        W32(c.eax, 0x7F5BA0u);  // 0072F18C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x71DF70u);  // 0072F192 mov dword ptr [eax+0x04], 0x71DF70
        W32(c.eax + 0x8u, c.esi);  // 0072F199 mov [eax+0x08], esi
        goto loc_0072F1A0;  // 0072F19C jmp 0x0072F1A0
    }
    c.eax = 0u;  // 0072F19E xor eax, eax
loc_0072F1A0:
    Push(c, c.ebx);  // 0072F1A0 push ebx
    Push(c, c.eax);  // 0072F1A1 push eax
    Push(c, c.esi);  // 0072F1A2 push esi
    Push(c, c.ebx);  // 0072F1A3 push ebx
    Push(c, c.ebx);  // 0072F1A4 push ebx
    Push(c, c.ebx);  // 0072F1A5 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F1AC);  // 0072F1A6 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F1AC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F1B1 add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F1B6 jz 0x0072F1BD
        c.eax = c.eax + 0x4u;  // 0072F1B8 add eax, 0x04
        goto loc_0072F1BF;  // 0072F1BB jmp 0x0072F1BF
    }
    c.eax = 0u;  // 0072F1BD xor eax, eax
loc_0072F1BF:
    c.esi = R32(c.eax);  // 0072F1BF mov esi, [eax]
    Push(c, 0xCu);  // 0072F1C1 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F1C9);  // 0072F1C3 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F1C9 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F1CE jz 0x0072F1E2
        W32(c.eax, 0x7F5BA0u);  // 0072F1D0 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DC760u);  // 0072F1D6 mov dword ptr [eax+0x04], 0x6DC760
        W32(c.eax + 0x8u, c.esi);  // 0072F1DD mov [eax+0x08], esi
        goto loc_0072F1E4;  // 0072F1E0 jmp 0x0072F1E4
    }
    c.eax = 0u;  // 0072F1E2 xor eax, eax
loc_0072F1E4:
    Push(c, c.ebx);  // 0072F1E4 push ebx
    Push(c, c.eax);  // 0072F1E5 push eax
    Push(c, c.esi);  // 0072F1E6 push esi
    Push(c, c.ebx);  // 0072F1E7 push ebx
    Push(c, c.ebx);  // 0072F1E8 push ebx
    Push(c, c.ebx);  // 0072F1E9 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F1F0);  // 0072F1EA call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072F1F0 add esp, 0x18
    Push(c, 0x81D610u);  // 0072F1F3 push 0x81D610
    c.ecx = c.esp + 0x1Cu;  // 0072F1F8 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F201);  // 0072F1FC call 0x0011EB50
    Push(c, c.ebx);  // 0072F201 push ebx
    Push(c, c.ebx);  // 0072F202 push ebx
    Push(c, c.ebx);  // 0072F203 push ebx
    c.eax = c.esp + 0x24u;  // 0072F204 lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072F208 push 0xD786B4C
    Push(c, c.eax);  // 0072F20D push eax
    W32(c.esp + 0x38u, 0x2u);  // 0072F20E mov dword ptr [esp+0x38], 0x02
    CallAt(c, R32(0x9221C4u), 0x0072F21C);  // 0072F216 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072F21C add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072F21F lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072F223 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 0072F225 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072F22E);  // 0072F229 call 0x0011D640
    Push(c, 0x83AA58u);  // 0072F22E push 0x83AA58
    Push(c, c.ecx);  // 0072F233 push ecx
    c.eax = c.esp;  // 0072F234 mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072F236 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0072F23A mov [eax], esi
    CallAt(c, 0x0011E750, 0x0072F241);  // 0072F23C call 0x0011E750
    c.ecx = R32(0x921FDCu);  // 0072F241 mov ecx, [0x00921FDC]
    W8(c.ecx + 0x99Cu, uint8_t(0x1u));  // 0072F247 mov byte ptr [ecx+0x99C], 0x01
    c.eax = R32(0x921FDCu);  // 0072F24E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072F253 add esp, 0x08
    if (c.eax != c.ebx) {  // 0072F258 jz 0x0072F25F
        c.eax = c.eax + 0x4u;  // 0072F25A add eax, 0x04
        goto loc_0072F261;  // 0072F25D jmp 0x0072F261
    }
    c.eax = 0u;  // 0072F25F xor eax, eax
loc_0072F261:
    c.esi = R32(c.eax);  // 0072F261 mov esi, [eax]
    Push(c, 0xCu);  // 0072F263 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F26B);  // 0072F265 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F26B add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F270 jz 0x0072F284
        W32(c.eax, 0x7F5BA0u);  // 0072F272 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6F3ED0u);  // 0072F278 mov dword ptr [eax+0x04], 0x6F3ED0
        W32(c.eax + 0x8u, c.esi);  // 0072F27F mov [eax+0x08], esi
        goto loc_0072F286;  // 0072F282 jmp 0x0072F286
    }
    c.eax = 0u;  // 0072F284 xor eax, eax
loc_0072F286:
    Push(c, c.ebx);  // 0072F286 push ebx
    Push(c, c.eax);  // 0072F287 push eax
    Push(c, c.esi);  // 0072F288 push esi
    Push(c, c.ebx);  // 0072F289 push ebx
    Push(c, c.ebx);  // 0072F28A push ebx
    Push(c, c.ebx);  // 0072F28B push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F292);  // 0072F28C call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F292 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F297 add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F29C jz 0x0072F2A3
        c.eax = c.eax + 0x4u;  // 0072F29E add eax, 0x04
        goto loc_0072F2A5;  // 0072F2A1 jmp 0x0072F2A5
    }
    c.eax = 0u;  // 0072F2A3 xor eax, eax
loc_0072F2A5:
    c.esi = R32(c.eax);  // 0072F2A5 mov esi, [eax]
    Push(c, 0xCu);  // 0072F2A7 push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F2AF);  // 0072F2A9 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F2AF add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F2B4 jz 0x0072F2C8
        W32(c.eax, 0x7F5BA0u);  // 0072F2B6 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FC100u);  // 0072F2BC mov dword ptr [eax+0x04], 0x6FC100
        W32(c.eax + 0x8u, c.esi);  // 0072F2C3 mov [eax+0x08], esi
        goto loc_0072F2CA;  // 0072F2C6 jmp 0x0072F2CA
    }
    c.eax = 0u;  // 0072F2C8 xor eax, eax
loc_0072F2CA:
    Push(c, c.ebx);  // 0072F2CA push ebx
    Push(c, c.eax);  // 0072F2CB push eax
    Push(c, c.esi);  // 0072F2CC push esi
    Push(c, c.ebx);  // 0072F2CD push ebx
    Push(c, c.ebx);  // 0072F2CE push ebx
    Push(c, c.ebx);  // 0072F2CF push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F2D6);  // 0072F2D0 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F2D6 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F2DB add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F2E0 jz 0x0072F2E7
        c.eax = c.eax + 0x4u;  // 0072F2E2 add eax, 0x04
        goto loc_0072F2E9;  // 0072F2E5 jmp 0x0072F2E9
    }
    c.eax = 0u;  // 0072F2E7 xor eax, eax
loc_0072F2E9:
    c.esi = R32(c.eax);  // 0072F2E9 mov esi, [eax]
    Push(c, 0xCu);  // 0072F2EB push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F2F3);  // 0072F2ED call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F2F3 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F2F8 jz 0x0072F30C
        W32(c.eax, 0x7F5BA0u);  // 0072F2FA mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DC830u);  // 0072F300 mov dword ptr [eax+0x04], 0x6DC830
        W32(c.eax + 0x8u, c.esi);  // 0072F307 mov [eax+0x08], esi
        goto loc_0072F30E;  // 0072F30A jmp 0x0072F30E
    }
    c.eax = 0u;  // 0072F30C xor eax, eax
loc_0072F30E:
    Push(c, c.ebx);  // 0072F30E push ebx
    Push(c, c.eax);  // 0072F30F push eax
    Push(c, c.esi);  // 0072F310 push esi
    Push(c, c.ebx);  // 0072F311 push ebx
    Push(c, c.ebx);  // 0072F312 push ebx
    Push(c, c.ebx);  // 0072F313 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F31A);  // 0072F314 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F31A mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F31F add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F324 jz 0x0072F32B
        c.eax = c.eax + 0x4u;  // 0072F326 add eax, 0x04
        goto loc_0072F32D;  // 0072F329 jmp 0x0072F32D
    }
    c.eax = 0u;  // 0072F32B xor eax, eax
loc_0072F32D:
    c.esi = R32(c.eax);  // 0072F32D mov esi, [eax]
    Push(c, 0xCu);  // 0072F32F push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F337);  // 0072F331 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F337 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F33C jz 0x0072F350
        W32(c.eax, 0x7F5BA0u);  // 0072F33E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6FCA90u);  // 0072F344 mov dword ptr [eax+0x04], 0x6FCA90
        W32(c.eax + 0x8u, c.esi);  // 0072F34B mov [eax+0x08], esi
        goto loc_0072F352;  // 0072F34E jmp 0x0072F352
    }
    c.eax = 0u;  // 0072F350 xor eax, eax
loc_0072F352:
    Push(c, c.ebx);  // 0072F352 push ebx
    Push(c, c.eax);  // 0072F353 push eax
    Push(c, c.esi);  // 0072F354 push esi
    Push(c, c.ebx);  // 0072F355 push ebx
    Push(c, c.ebx);  // 0072F356 push ebx
    Push(c, c.ebx);  // 0072F357 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F35E);  // 0072F358 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0072F35E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F363 add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F368 jz 0x0072F36F
        c.eax = c.eax + 0x4u;  // 0072F36A add eax, 0x04
        goto loc_0072F371;  // 0072F36D jmp 0x0072F371
    }
    c.eax = 0u;  // 0072F36F xor eax, eax
loc_0072F371:
    c.eax = R32(c.eax);  // 0072F371 mov eax, [eax]
    Push(c, 0xA45B4AC7u);  // 0072F373 push 0xA45B4AC7
    Push(c, c.eax);  // 0072F378 push eax
    CallAt(c, R32(0x9221A4u), 0x0072F37F);  // 0072F379 call [0x009221A4]
    c.esp = c.esp + 0x4u;  // 0072F37F add esp, 0x04
    c.ecx = c.esp;  // 0072F382 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0072F384 mov [esp+0x1C], esp
    Push(c, 0x922E90u);  // 0072F388 push 0x922E90
    CallAt(c, 0x0011D5E0, 0x0072F392);  // 0072F38D call 0x0011D5E0
    Push(c, c.ecx);  // 0072F392 push ecx
    c.eax = c.esp;  // 0072F393 mov eax, esp
    W32(c.eax, c.ebx);  // 0072F395 mov [eax], ebx
    W32(c.esp + 0x20u, c.esp);  // 0072F397 mov [esp+0x20], esp
    Push(c, c.ecx);  // 0072F39B push ecx
    c.eax = c.esp;  // 0072F39C mov eax, esp
    W32(c.eax, c.ebx);  // 0072F39E mov [eax], ebx
    W32(c.esp + 0x24u, c.esp);  // 0072F3A0 mov [esp+0x24], esp
    Push(c, c.ecx);  // 0072F3A4 push ecx
    c.eax = c.esp;  // 0072F3A5 mov eax, esp
    W32(c.eax, 0x2u);  // 0072F3A7 mov dword ptr [eax], 0x02
    W32(c.esp + 0x28u, c.esp);  // 0072F3AD mov [esp+0x28], esp
    Push(c, c.ecx);  // 0072F3B1 push ecx
    c.eax = c.esp;  // 0072F3B2 mov eax, esp
    W32(c.eax, 0xAu);  // 0072F3B4 mov dword ptr [eax], 0x0A
    W32(c.esp + 0x2Cu, c.esp);  // 0072F3BA mov [esp+0x2C], esp
    Push(c, c.ecx);  // 0072F3BE push ecx
    c.eax = c.esp;  // 0072F3BF mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 0072F3C1 mov [esp+0x30], esp
    W32(c.eax, 0x4u);  // 0072F3C5 mov dword ptr [eax], 0x04
    c.edx = R32(0x921FFCu);  // 0072F3CB mov edx, [0x00921FFC]
    Push(c, c.ecx);  // 0072F3D1 push ecx
    c.eax = c.esp;  // 0072F3D2 mov eax, esp
    W32(c.esp + 0x34u, c.esp);  // 0072F3D4 mov [esp+0x34], esp
    W32(c.eax, c.edx);  // 0072F3D8 mov [eax], edx
    CallAt(c, 0x00145000, 0x0072F3DF);  // 0072F3DA call 0x00145000
    c.eax = R32(0x921FDCu);  // 0072F3DF mov eax, [0x00921FDC]
    W8(c.eax + 0xA38u, uint8_t((c.ebx & 0xFF)));  // 0072F3E4 mov byte ptr [eax+0xA38], bl
    c.eax = R32(0x921FDCu);  // 0072F3EA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 0072F3EF add esp, 0x1C
    if (c.eax != c.ebx) {  // 0072F3F4 jz 0x0072F3FB
        c.eax = c.eax + 0x4u;  // 0072F3F6 add eax, 0x04
        goto loc_0072F3FD;  // 0072F3F9 jmp 0x0072F3FD
    }
    c.eax = 0u;  // 0072F3FB xor eax, eax
loc_0072F3FD:
    LoadSS(c, 0, R32(0x83EBA4u));  // 0072F3FD movss xmm0, dword ptr [0x0083EBA4]
    c.esi = R32(c.eax);  // 0072F405 mov esi, [eax]
    W32(c.esp + 0x14u, c.xmm[0].u[0]);  // 0072F407 movss [esp+0x14], xmm0
    LoadSS(c, 0, R32(0x83EC18u));  // 0072F40D movss xmm0, dword ptr [0x0083EC18]
    Push(c, 0x14u);  // 0072F415 push 0x14
    W32(c.esp + 0x1Cu, c.xmm[0].u[0]);  // 0072F417 movss [esp+0x1C], xmm0
    CallAt(c, R32(0x922928u), 0x0072F423);  // 0072F41D call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F423 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F428 jz 0x0072F44A
        c.ecx = R32(c.esp + 0x18u);  // 0072F42A mov ecx, [esp+0x18]
        c.edx = R32(c.esp + 0x14u);  // 0072F42E mov edx, [esp+0x14]
        W32(c.eax, 0x7F4A64u);  // 0072F432 mov dword ptr [eax], 0x7F4A64
        W32(c.eax + 0x4u, 0x6DBD30u);  // 0072F438 mov dword ptr [eax+0x04], 0x6DBD30
        W32(c.eax + 0x8u, c.esi);  // 0072F43F mov [eax+0x08], esi
        W32(c.eax + 0xCu, c.ecx);  // 0072F442 mov [eax+0x0C], ecx
        W32(c.eax + 0x10u, c.edx);  // 0072F445 mov [eax+0x10], edx
        goto loc_0072F44C;  // 0072F448 jmp 0x0072F44C
    }
    c.eax = 0u;  // 0072F44A xor eax, eax
loc_0072F44C:
    Push(c, c.ebx);  // 0072F44C push ebx
    Push(c, c.eax);  // 0072F44D push eax
    Push(c, c.esi);  // 0072F44E push esi
    Push(c, c.ebx);  // 0072F44F push ebx
    Push(c, c.ebx);  // 0072F450 push ebx
    Push(c, c.ebx);  // 0072F451 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F458);  // 0072F452 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0072F458 add esp, 0x18
    Push(c, 0x81D5F8u);  // 0072F45B push 0x81D5F8
    c.ecx = c.esp + 0x1Cu;  // 0072F460 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F469);  // 0072F464 call 0x0011EB50
    Push(c, c.ebx);  // 0072F469 push ebx
    Push(c, c.ebx);  // 0072F46A push ebx
    Push(c, c.ebx);  // 0072F46B push ebx
    c.eax = c.esp + 0x24u;  // 0072F46C lea eax, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072F470 push 0xD786B4C
    Push(c, c.eax);  // 0072F475 push eax
    W32(c.esp + 0x38u, 0x3u);  // 0072F476 mov dword ptr [esp+0x38], 0x03
    CallAt(c, R32(0x9221C4u), 0x0072F484);  // 0072F47E call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072F484 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072F487 lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072F48B mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 0072F48D mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072F496);  // 0072F491 call 0x0011D640
    Push(c, 0x83AA58u);  // 0072F496 push 0x83AA58
    Push(c, c.ecx);  // 0072F49B push ecx
    c.eax = c.esp;  // 0072F49C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072F49E mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0072F4A2 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0072F4A9);  // 0072F4A4 call 0x0011E750
    c.eax = R32(0x921FDCu);  // 0072F4A9 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072F4AE add esp, 0x08
    if (c.eax != c.ebx) {  // 0072F4B3 jz 0x0072F4BA
        c.eax = c.eax + 0x4u;  // 0072F4B5 add eax, 0x04
        goto loc_0072F4BC;  // 0072F4B8 jmp 0x0072F4BC
    }
    c.eax = 0u;  // 0072F4BA xor eax, eax
loc_0072F4BC:
    c.esi = R32(c.eax);  // 0072F4BC mov esi, [eax]
    Push(c, 0xCu);  // 0072F4BE push 0x0C
    CallAt(c, R32(0x922928u), 0x0072F4C6);  // 0072F4C0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F4C6 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F4CB jz 0x0072F4DF
        W32(c.eax, 0x7F5BA0u);  // 0072F4CD mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6DCC90u);  // 0072F4D3 mov dword ptr [eax+0x04], 0x6DCC90
        W32(c.eax + 0x8u, c.esi);  // 0072F4DA mov [eax+0x08], esi
        goto loc_0072F4E1;  // 0072F4DD jmp 0x0072F4E1
    }
    c.eax = 0u;  // 0072F4DF xor eax, eax
loc_0072F4E1:
    Push(c, c.ebx);  // 0072F4E1 push ebx
    Push(c, c.eax);  // 0072F4E2 push eax
    Push(c, c.esi);  // 0072F4E3 push esi
    Push(c, c.ebx);  // 0072F4E4 push ebx
    Push(c, c.ebx);  // 0072F4E5 push ebx
    Push(c, c.ebx);  // 0072F4E6 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F4ED);  // 0072F4E7 call [0x0092216C]
    c.ecx = R32(0x921FDCu);  // 0072F4ED mov ecx, [0x00921FDC]
    W8(c.ecx + 0xA38u, uint8_t(0x1u));  // 0072F4F3 mov byte ptr [ecx+0xA38], 0x01
    c.eax = R32(0x921FDCu);  // 0072F4FA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0072F4FF add esp, 0x18
    if (c.eax != c.ebx) {  // 0072F504 jz 0x0072F50B
        c.eax = c.eax + 0x4u;  // 0072F506 add eax, 0x04
        goto loc_0072F50D;  // 0072F509 jmp 0x0072F50D
    }
    c.eax = 0u;  // 0072F50B xor eax, eax
loc_0072F50D:
    c.eax = R32(c.eax);  // 0072F50D mov eax, [eax]
    Push(c, 0x19FB3AFBu);  // 0072F50F push 0x19FB3AFB
    Push(c, c.eax);  // 0072F514 push eax
    CallAt(c, R32(0x9221A4u), 0x0072F51B);  // 0072F515 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0072F51B add esp, 0x08
    Push(c, 0x81A640u);  // 0072F51E push 0x81A640
    c.ecx = c.esp + 0x1Cu;  // 0072F523 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F52C);  // 0072F527 call 0x0011EB50
    Push(c, c.ebx);  // 0072F52C push ebx
    Push(c, c.ebx);  // 0072F52D push ebx
    Push(c, c.ebx);  // 0072F52E push ebx
    c.edx = c.esp + 0x24u;  // 0072F52F lea edx, [esp+0x24]
    Push(c, 0xD786B4Cu);  // 0072F533 push 0xD786B4C
    Push(c, c.edx);  // 0072F538 push edx
    W32(c.esp + 0x38u, 0x4u);  // 0072F539 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x0072F547);  // 0072F541 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 0072F547 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 0072F54A lea ecx, [esp+0x18]
    c.esi = c.eax;  // 0072F54E mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 0072F550 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072F559);  // 0072F554 call 0x0011D640
    Push(c, 0x83AA58u);  // 0072F559 push 0x83AA58
    Push(c, c.ecx);  // 0072F55E push ecx
    c.eax = c.esp;  // 0072F55F mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 0072F561 mov [esp+0x20], esp
    W32(c.eax, c.esi);  // 0072F565 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0072F56C);  // 0072F567 call 0x0011E750
    c.eax = R32(0x921FDCu);  // 0072F56C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 0072F571 add esp, 0x08
    if (c.eax != c.ebx) {  // 0072F576 jz 0x0072F57D
        c.eax = c.eax + 0x4u;  // 0072F578 add eax, 0x04
        goto loc_0072F57F;  // 0072F57B jmp 0x0072F57F
    }
    c.eax = 0u;  // 0072F57D xor eax, eax
loc_0072F57F:
    c.eax = R32(c.eax);  // 0072F57F mov eax, [eax]
    Push(c, 0x6EC0656Du);  // 0072F581 push 0x6EC0656D
    Push(c, c.eax);  // 0072F586 push eax
    CallAt(c, R32(0x9221A4u), 0x0072F58D);  // 0072F587 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 0072F58D add esp, 0x08
    Push(c, 0x81D5ECu);  // 0072F590 push 0x81D5EC
    c.ecx = c.esp + 0x1Cu;  // 0072F595 lea ecx, [esp+0x1C]
    CallAt(c, 0x0011EB50, 0x0072F59E);  // 0072F599 call 0x0011EB50
    c.eax = R32(c.esp + 0x18u);  // 0072F59E mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x24u, 0x5u);  // 0072F5A4 mov dword ptr [esp+0x24], 0x05
    if (ua != ub) {  // 0072F5AC jz 0x0072F5B3
        c.eax = c.eax + 0x6u;  // 0072F5AE add eax, 0x06
        goto loc_0072F5B5;  // 0072F5B1 jmp 0x0072F5B5
    }
    c.eax = 0u;  // 0072F5B3 xor eax, eax
loc_0072F5B5:
    Push(c, c.eax);  // 0072F5B5 push eax
    CallAt(c, R32(0x922320u), 0x0072F5BC);  // 0072F5B6 call [0x00922320]
    c.esp = c.esp + 0x4u;  // 0072F5BC add esp, 0x04
    c.ecx = c.esp + 0x18u;  // 0072F5BF lea ecx, [esp+0x18]
    W32(c.esp + 0x24u, c.edi);  // 0072F5C3 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x0072F5CC);  // 0072F5C7 call 0x0011D640
    c.eax = R32(0x921FDCu);  // 0072F5CC mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 0072F5D3 jz 0x0072F5DA
        c.eax = c.eax + 0x4u;  // 0072F5D5 add eax, 0x04
        goto loc_0072F5DC;  // 0072F5D8 jmp 0x0072F5DC
    }
    c.eax = 0u;  // 0072F5DA xor eax, eax
loc_0072F5DC:
    c.esi = R32(c.eax);  // 0072F5DC mov esi, [eax]
    Push(c, 0x10u);  // 0072F5DE push 0x10
    CallAt(c, R32(0x922928u), 0x0072F5E6);  // 0072F5E0 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 0072F5E6 add esp, 0x04
    if (c.eax != c.ebx) {  // 0072F5EB jz 0x0072F602
        W32(c.eax, 0x7F4ADCu);  // 0072F5ED mov dword ptr [eax], 0x7F4ADC
        W32(c.eax + 0x4u, 0x72E310u);  // 0072F5F3 mov dword ptr [eax+0x04], 0x72E310
        W32(c.eax + 0x8u, c.esi);  // 0072F5FA mov [eax+0x08], esi
        W8(c.eax + 0xCu, uint8_t((c.ebx & 0xFF)));  // 0072F5FD mov byte ptr [eax+0x0C], bl
        goto loc_0072F604;  // 0072F600 jmp 0x0072F604
    }
    c.eax = 0u;  // 0072F602 xor eax, eax
loc_0072F604:
    Push(c, c.ebx);  // 0072F604 push ebx
    Push(c, c.eax);  // 0072F605 push eax
    Push(c, c.esi);  // 0072F606 push esi
    Push(c, c.ebx);  // 0072F607 push ebx
    Push(c, c.ebx);  // 0072F608 push ebx
    Push(c, c.ebx);  // 0072F609 push ebx
    CallAt(c, R32(0x92216Cu), 0x0072F610);  // 0072F60A call [0x0092216C]
    c.ecx = R32(c.esp + 0x34u);  // 0072F610 mov ecx, [esp+0x34]
    c.esp = c.esp + 0x18u;  // 0072F614 add esp, 0x18
    c.edi = Pop(c);  // 0072F617 pop edi
    c.esi = Pop(c);  // 0072F618 pop esi
    W32(c.fs_base, c.ecx);  // 0072F619 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0072F620 pop ebx
    c.esp = c.esp + 0x1Cu;  // 0072F621 add esp, 0x1C
    return Ret(c);  // 0072F624 ret
}

// BroLvl_mons1_LevelScript_mons1_InternalMain_WaitLoop_738BF0 (00738BF0): the texts r_zfar, artist, MONS1_river, garbage, script_origin; calls BroLvl_mons1_InitDebugCvars, Scr_Wait, BroLvl_mons1_InitDronesAndIntro, BroLvl_mons1_FindZones, StringMap_Index_PROLOGUE_461120, ScriptString_SetText, Bro__load_gmi__main, Nop_0011FF70, DynArray_Reserve12_PROLOGUE, ScrParams_InitDefaults, Scr_StartThread_ent_arrvec_TracerSweepAttributes_hash_MONS1, BroLvl_mons1_DebugDronesCvar, BroLvl_mons1_HashMapFindOrInsert, BroLvl_mons1_SetupSquad, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, BroLvl_mons1_StartFromCheckpointCvar, BroLvl_mons1_HandleSkipto, Scr_StartThread_ent_i_PROLOGUE, Scr_AddThreadImport, Scr_WaitOnObject, ScrVec_Call22B20, BroLvl_mons1_PlayBg2, Scr_Free; the script interface's 0x922A08, 0x922A10, 0x9222EC, 0x922928, 0x92216C, 0x922208, 0x922A14, 0x922A18, 0x922A1C, 0x922A20, 0x9222DC, 0x922540, 0x9222F0, 0x9224FC, 0x92281C; a loop; an SEH frame
void BroLvl_mons1_LevelScript_mons1_InternalMain_WaitLoop_738BF0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 00738BF0 push 0xFFFFFFFF
    Push(c, 0x365161u);  // 00738BF2 push 0x365161
    c.eax = R32(c.fs_base);  // 00738BF7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00738BFD push eax
    W32(c.fs_base, c.esp);  // 00738BFE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 00738C05 sub esp, 0x38
    c.eax = R32(0x921FDCu);  // 00738C08 mov eax, [0x00921FDC]
    LoadSS(c, 0, R32(0x7D17B4u));  // 00738C0D movss xmm0, dword ptr [0x007D17B4]
    W32(c.eax + 0x9B0u, c.xmm[0].u[0]);  // 00738C15 movss [eax+0x9B0], xmm0
    c.eax = R32(0x921FDCu);  // 00738C1D mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9B0u);  // 00738C22 mov ecx, [eax+0x9B0]
    W32(c.esp + 0x4u, c.ecx);  // 00738C28 mov [esp+0x04], ecx
    LoadSS(c, 0, R32(c.esp + 0x4u));  // 00738C2C movss xmm0, dword ptr [esp+0x04]
    c.xmm[0].f[0] = AddSS(c.xmm[0].f[0], F(0x83EC28u));  // 00738C32 addss xmm0, [0x0083EC28]
    W32(c.esp + 0x4u, c.xmm[0].u[0]);  // 00738C3A movss [esp+0x04], xmm0
    c.edx = R32(c.esp + 0x4u);  // 00738C40 mov edx, [esp+0x04]
    W32(c.eax + 0x8ACu, c.edx);  // 00738C44 mov [eax+0x8AC], edx
    c.eax = R32(0x921FDCu);  // 00738C4A mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9B0u);  // 00738C4F mov ecx, [eax+0x9B0]
    Push(c, c.ebx);  // 00738C55 push ebx
    Push(c, c.esi);  // 00738C56 push esi
    Push(c, c.edi);  // 00738C57 push edi
    c.edx = c.ecx;  // 00738C58 mov edx, ecx
    Push(c, c.edx);  // 00738C5A push edx
    Push(c, 0x44160000u);  // 00738C5B push 0x44160000
    W32(c.esp + 0x18u, c.ecx);  // 00738C60 mov [esp+0x18], ecx
    CallAt(c, R32(0x922A08u), 0x00738C6A);  // 00738C64 call [0x00922A08]
    Push(c, 0x3E6872B0u);  // 00738C6A push 0x3E6872B0
    Push(c, 0x3E90624Eu);  // 00738C6F push 0x3E90624E
    Push(c, 0x3EBEF9DBu);  // 00738C74 push 0x3EBEF9DB
    CallAt(c, R32(0x922A10u), 0x00738C7F);  // 00738C79 call [0x00922A10]
    c.eax = R32(0x921FDCu);  // 00738C7F mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9B0u);  // 00738C84 mov ecx, [eax+0x9B0]
    c.edx = c.ecx;  // 00738C8A mov edx, ecx
    Push(c, c.edx);  // 00738C8C push edx
    Push(c, 0x83C34Cu);  // 00738C8D push 0x83C34C
    W32(c.esp + 0x2Cu, c.ecx);  // 00738C92 mov [esp+0x2C], ecx
    CallAt(c, R32(0x9222ECu), 0x00738C9C);  // 00738C96 call [0x009222EC]
    c.eax = R32(0x921FDCu);  // 00738C9C mov eax, [0x00921FDC]
    c.ebx = 0u;  // 00738CA1 xor ebx, ebx
    c.esp = c.esp + 0x1Cu;  // 00738CA3 add esp, 0x1C
    if (c.eax != c.ebx) {  // 00738CA8 jz 0x00738CAF
        c.eax = c.eax + 0x4u;  // 00738CAA add eax, 0x04
        goto loc_00738CB1;  // 00738CAD jmp 0x00738CB1
    }
    c.eax = 0u;  // 00738CAF xor eax, eax
loc_00738CB1:
    c.esi = R32(c.eax);  // 00738CB1 mov esi, [eax]
    Push(c, 0xCu);  // 00738CB3 push 0x0C
    CallAt(c, R32(0x922928u), 0x00738CBB);  // 00738CB5 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00738CBB add esp, 0x04
    if (c.eax != c.ebx) {  // 00738CC0 jz 0x00738CD4
        W32(c.eax, 0x7F5BA0u);  // 00738CC2 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6D6BF0u);  // 00738CC8 mov dword ptr [eax+0x04], 0x6D6BF0
        W32(c.eax + 0x8u, c.esi);  // 00738CCF mov [eax+0x08], esi
        goto loc_00738CD6;  // 00738CD2 jmp 0x00738CD6
    }
    c.eax = 0u;  // 00738CD4 xor eax, eax
loc_00738CD6:
    Push(c, c.ebx);  // 00738CD6 push ebx
    Push(c, c.eax);  // 00738CD7 push eax
    Push(c, c.esi);  // 00738CD8 push esi
    Push(c, c.ebx);  // 00738CD9 push ebx
    Push(c, c.ebx);  // 00738CDA push ebx
    Push(c, c.ebx);  // 00738CDB push ebx
    CallAt(c, R32(0x92216Cu), 0x00738CE2);  // 00738CDC call [0x0092216C]
    c.esi = 0x1u;  // 00738CE2 mov esi, 0x01
    Push(c, c.esi);  // 00738CE7 push esi
    CallAt(c, R32(0x922208u), 0x00738CEE);  // 00738CE8 call [0x00922208]
    CallAt(c, 0x006F3330, 0x00738CF3);  // 00738CEE call 0x006F3330
    Push(c, 0x3FD9999Au);  // 00738CF3 push 0x3FD9999A
    CallAt(c, R32(0x922A14u), 0x00738CFE);  // 00738CF8 call [0x00922A14]
    Push(c, 0x3F666666u);  // 00738CFE push 0x3F666666
    CallAt(c, R32(0x922A18u), 0x00738D09);  // 00738D03 call [0x00922A18]
    Push(c, 0x3F666666u);  // 00738D09 push 0x3F666666
    CallAt(c, R32(0x922A1Cu), 0x00738D14);  // 00738D0E call [0x00922A1C]
    Push(c, 0x6u);  // 00738D14 push 0x06
    CallAt(c, R32(0x922A20u), 0x00738D1C);  // 00738D16 call [0x00922A20]
    c.eax = R32(0x921FDCu);  // 00738D1C mov eax, [0x00921FDC]
    Push(c, 0x7F4CC4u);  // 00738D21 push 0x7F4CC4
    W8(c.eax + 0x76Cu, uint8_t((c.ebx & 0xFF)));  // 00738D26 mov byte ptr [eax+0x76C], bl
    CallAt(c, R32(0x9222DCu), 0x00738D32);  // 00738D2C call [0x009222DC]
    c.esp = c.esp + 0x30u;  // 00738D32 add esp, 0x30
    if (c.eax == c.esi) goto loc_007393FD;  // 00738D37 jz 0x007393FD
    Push(c, 0x7F4CC4u);  // 00738D3D push 0x7F4CC4
    CallAt(c, R32(0x9222DCu), 0x00738D48);  // 00738D42 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 00738D48 add esp, 0x04
    if (c.eax != 0x2u) goto loc_00738E0A;  // 00738D4E jnz 0x00738E0A
    Push(c, 0x3F800000u);  // 00738D54 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x00738D5E);  // 00738D59 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 00738D5E mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 00738D63 add esp, 0x04
    if (c.eax != c.ebx) {  // 00738D68 jz 0x00738D6F
        c.eax = c.eax + 0x4u;  // 00738D6A add eax, 0x04
        goto loc_00738D71;  // 00738D6D jmp 0x00738D71
    }
    c.eax = 0u;  // 00738D6F xor eax, eax
loc_00738D71:
    c.esi = R32(c.eax);  // 00738D71 mov esi, [eax]
    Push(c, 0xCu);  // 00738D73 push 0x0C
    CallAt(c, R32(0x922928u), 0x00738D7B);  // 00738D75 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00738D7B add esp, 0x04
    if (c.eax != c.ebx) {  // 00738D80 jz 0x00738D94
        W32(c.eax, 0x7F5BA0u);  // 00738D82 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6EB8A0u);  // 00738D88 mov dword ptr [eax+0x04], 0x6EB8A0
        W32(c.eax + 0x8u, c.esi);  // 00738D8F mov [eax+0x08], esi
        goto loc_00738D96;  // 00738D92 jmp 0x00738D96
    }
    c.eax = 0u;  // 00738D94 xor eax, eax
loc_00738D96:
    Push(c, c.ebx);  // 00738D96 push ebx
    Push(c, c.eax);  // 00738D97 push eax
    Push(c, c.esi);  // 00738D98 push esi
    Push(c, c.ebx);  // 00738D99 push ebx
    Push(c, c.ebx);  // 00738D9A push ebx
    Push(c, c.ebx);  // 00738D9B push ebx
    CallAt(c, R32(0x92216Cu), 0x00738DA2);  // 00738D9C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 00738DA2 add esp, 0x18
    CallAt(c, 0x0071D7D0, 0x00738DAA);  // 00738DA5 call 0x0071D7D0
    c.eax = R32(0x921FDCu);  // 00738DAA mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 00738DB1 jz 0x00738DB8
        c.eax = c.eax + 0x4u;  // 00738DB3 add eax, 0x04
        goto loc_00738DBA;  // 00738DB6 jmp 0x00738DBA
    }
    c.eax = 0u;  // 00738DB8 xor eax, eax
loc_00738DBA:
    c.esi = R32(c.eax);  // 00738DBA mov esi, [eax]
    Push(c, 0xCu);  // 00738DBC push 0x0C
    CallAt(c, R32(0x922928u), 0x00738DC4);  // 00738DBE call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00738DC4 add esp, 0x04
    if (c.eax != c.ebx) {  // 00738DC9 jz 0x00738DDD
        W32(c.eax, 0x7F5BA0u);  // 00738DCB mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6E5E40u);  // 00738DD1 mov dword ptr [eax+0x04], 0x6E5E40
        W32(c.eax + 0x8u, c.esi);  // 00738DD8 mov [eax+0x08], esi
        goto loc_00738DDF;  // 00738DDB jmp 0x00738DDF
    }
    c.eax = 0u;  // 00738DDD xor eax, eax
loc_00738DDF:
    Push(c, c.ebx);  // 00738DDF push ebx
    Push(c, c.eax);  // 00738DE0 push eax
    Push(c, c.esi);  // 00738DE1 push esi
    Push(c, c.ebx);  // 00738DE2 push ebx
    Push(c, c.ebx);  // 00738DE3 push ebx
    Push(c, c.ebx);  // 00738DE4 push ebx
    CallAt(c, R32(0x92216Cu), 0x00738DEB);  // 00738DE5 call [0x0092216C]
    Push(c, 0x3F000000u);  // 00738DEB push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x00738DF5);  // 00738DF0 call 0x0011E4F0
    c.esp = c.esp + 0x1Cu;  // 00738DF5 add esp, 0x1C
    c.ecx = R32(c.esp + 0x44u);  // 00738DF8 mov ecx, [esp+0x44]
    W32(c.fs_base, c.ecx);  // 00738DFC mov fs:[0x00000000], ecx
    c.edi = Pop(c);  // 00738E03 pop edi
    c.esi = Pop(c);  // 00738E04 pop esi
    c.ebx = Pop(c);  // 00738E05 pop ebx
    c.esp = c.esp + 0x44u;  // 00738E06 add esp, 0x44
    return Ret(c);  // 00738E09 ret
loc_00738E0A:
    CallAt(c, 0x006D72A0, 0x00738E0F);  // 00738E0A call 0x006D72A0
    c.ecx = R32(0x921FDCu);  // 00738E0F mov ecx, [0x00921FDC]
    W8(c.ecx + 0x94Du, uint8_t((c.ebx & 0xFF)));  // 00738E15 mov byte ptr [ecx+0x94D], bl
    c.edx = R32(0x921FDCu);  // 00738E1B mov edx, [0x00921FDC]
    W32(c.edx + 0x188u, c.esi);  // 00738E21 mov [edx+0x188], esi
    c.ecx = R32(0x921FDCu);  // 00738E27 mov ecx, [0x00921FDC]
    Push(c, 0x81C7E4u);  // 00738E2D push 0x81C7E4
    c.eax = c.esp + 0x14u;  // 00738E32 lea eax, [esp+0x14]
    Push(c, c.eax);  // 00738E36 push eax
    c.ecx = c.ecx + 0x8B4u;  // 00738E37 add ecx, 0x8B4
    W32(c.esp + 0x18u, 0xA1C99B39u);  // 00738E3D mov dword ptr [esp+0x18], 0xA1C99B39
    CallAt(c, 0x00461120, 0x00738E4A);  // 00738E45 call 0x00461120
    c.ecx = c.eax;  // 00738E4A mov ecx, eax
    CallAt(c, 0x0011DD20, 0x00738E51);  // 00738E4C call 0x0011DD20
    c.ecx = R32(0x921FDCu);  // 00738E51 mov ecx, [0x00921FDC]
    LoadSS(c, 0, R32(0x83EBA8u));  // 00738E57 movss xmm0, dword ptr [0x0083EBA8]
    W32(c.ecx + 0x5ACu, c.xmm[0].u[0]);  // 00738E5F movss [ecx+0x5AC], xmm0
    CallAt(c, 0x00148D10, 0x00738E6C);  // 00738E67 call 0x00148D10
    CallAt(c, 0x0011FF70, 0x00738E71);  // 00738E6C call 0x0011FF70
    W32(c.esp + 0x14u, c.ebx);  // 00738E71 mov [esp+0x14], ebx
    W32(c.esp + 0x18u, c.ebx);  // 00738E75 mov [esp+0x18], ebx
    W32(c.esp + 0x1Cu, c.ebx);  // 00738E79 mov [esp+0x1C], ebx
    LoadSS(c, 0, R32(0x81DDE4u));  // 00738E7D movss xmm0, dword ptr [0x0081DDE4]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00738E85 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81DDE0u));  // 00738E8B movss xmm0, dword ptr [0x0081DDE0]
    Push(c, 0x4u);  // 00738E93 push 0x04
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00738E95 movss [esp+0x34], xmm0
    LoadSS(c, 0, R32(0x81DDDCu));  // 00738E9B movss xmm0, dword ptr [0x0081DDDC]
    Push(c, c.esi);  // 00738EA3 push esi
    c.ecx = c.esp + 0x1Cu;  // 00738EA4 lea ecx, [esp+0x1C]
    W32(c.esp + 0x54u, c.ebx);  // 00738EA8 mov [esp+0x54], ebx
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 00738EAC movss [esp+0x3C], xmm0
    CallAt(c, 0x0045CDE0, 0x00738EB7);  // 00738EB2 call 0x0045CDE0
    c.edi = R32(c.esp + 0x14u);  // 00738EB7 mov edi, [esp+0x14]
    c.eax = R32(c.esp + 0x2Cu);  // 00738EBB mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x30u);  // 00738EBF mov ecx, [esp+0x30]
    LoadSS(c, 0, R32(0x81DDD8u));  // 00738EC3 movss xmm0, dword ptr [0x0081DDD8]
    c.edx = c.edi;  // 00738ECB mov edx, edi
    W32(c.edx, c.eax);  // 00738ECD mov [edx], eax
    c.eax = R32(c.esp + 0x34u);  // 00738ECF mov eax, [esp+0x34]
    W32(c.edx + 0x4u, c.ecx);  // 00738ED3 mov [edx+0x04], ecx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00738ED6 movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81DDD4u));  // 00738EDC movss xmm0, dword ptr [0x0081DDD4]
    W32(c.edx + 0x8u, c.eax);  // 00738EE4 mov [edx+0x08], eax
    ua = R32(c.esp + 0x1Cu); ub = c.esi;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00738EEB movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x81DDD0u));  // 00738EF1 movss xmm0, dword ptr [0x0081DDD0]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00738EF9 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00738EFF jnbe 0x00738F12
        Push(c, 0x5u);  // 00738F01 push 0x05
        Push(c, 0x2u);  // 00738F03 push 0x02
        c.ecx = c.esp + 0x1Cu;  // 00738F05 lea ecx, [esp+0x1C]
        CallAt(c, 0x0045CDE0, 0x00738F0E);  // 00738F09 call 0x0045CDE0
        c.edi = R32(c.esp + 0x14u);  // 00738F0E mov edi, [esp+0x14]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00738F12 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00738F16 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00738F1A mov eax, [esp+0x34]
    LoadSS(c, 0, R32(0x81DDCCu));  // 00738F1E movss xmm0, dword ptr [0x0081DDCC]
    W32(c.edi + 0xCu, c.ecx);  // 00738F26 mov [edi+0x0C], ecx
    W32(c.edi + 0x10u, c.edx);  // 00738F29 mov [edi+0x10], edx
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 00738F2C movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(0x81DDC8u));  // 00738F32 movss xmm0, dword ptr [0x0081DDC8]
    W32(c.edi + 0x14u, c.eax);  // 00738F3A mov [edi+0x14], eax
    ua = R32(c.esp + 0x1Cu); ub = 0x2u;
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 00738F42 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(0x81DDC4u));  // 00738F48 movss xmm0, dword ptr [0x0081DDC4]
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00738F50 movss [esp+0x34], xmm0
    if (ua <= ub) {  // 00738F56 jnbe 0x00738F69
        Push(c, 0x6u);  // 00738F58 push 0x06
        Push(c, 0x3u);  // 00738F5A push 0x03
        c.ecx = c.esp + 0x1Cu;  // 00738F5C lea ecx, [esp+0x1C]
        CallAt(c, 0x0045CDE0, 0x00738F65);  // 00738F60 call 0x0045CDE0
        c.edi = R32(c.esp + 0x14u);  // 00738F65 mov edi, [esp+0x14]
    }
    c.ecx = R32(c.esp + 0x2Cu);  // 00738F69 mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00738F6D mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x34u);  // 00738F71 mov eax, [esp+0x34]
    W32(c.edi + 0x18u, c.ecx);  // 00738F75 mov [edi+0x18], ecx
    W32(c.edi + 0x1Cu, c.edx);  // 00738F78 mov [edi+0x1C], edx
    c.ecx = c.esp + 0x2Cu;  // 00738F7B lea ecx, [esp+0x2C]
    W32(c.edi + 0x20u, c.eax);  // 00738F7F mov [edi+0x20], eax
    CallAt(c, 0x0011D040, 0x00738F87);  // 00738F82 call 0x0011D040
    LoadSS(c, 1, R32(0x83ECE8u));  // 00738F87 movss xmm1, dword ptr [0x0083ECE8]
    c.eax = R32(0x921FDCu);  // 00738F8F mov eax, [0x00921FDC]
    ua = c.eax; ub = c.ebx;
    LoadSS(c, 0, R32(0x83EB24u));  // 00738F96 movss xmm0, dword ptr [0x0083EB24]
    W32(c.esp + 0x38u, c.xmm[1].u[0]);  // 00738F9E movss [esp+0x38], xmm1
    LoadSS(c, 1, R32(0x83EBF8u));  // 00738FA4 movss xmm1, dword ptr [0x0083EBF8]
    W32(c.esp + 0x2Cu, 0x3u);  // 00738FAC mov dword ptr [esp+0x2C], 0x03
    W32(c.esp + 0x30u, 0xDu);  // 00738FB4 mov dword ptr [esp+0x30], 0x0D
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 00738FBC movss [esp+0x34], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 00738FC2 movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 00738FC8 movss [esp+0x40], xmm0
    if (ua != ub) {  // 00738FCE jz 0x00738FD5
        c.ecx = c.eax + 0x4u;  // 00738FD0 lea ecx, [eax+0x04]
        goto loc_00738FD7;  // 00738FD3 jmp 0x00738FD7
    }
    c.ecx = 0u;  // 00738FD5 xor ecx, ecx
loc_00738FD7:
    c.edx = c.esp + 0x10u;  // 00738FD7 lea edx, [esp+0x10]
    Push(c, c.edx);  // 00738FDB push edx
    c.eax = c.esp + 0x30u;  // 00738FDC lea eax, [esp+0x30]
    Push(c, c.eax);  // 00738FE0 push eax
    c.edx = c.esp + 0x1Cu;  // 00738FE1 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 00738FE5 push edx
    Push(c, c.ecx);  // 00738FE6 push ecx
    c.ecx = R32(c.ecx);  // 00738FE7 mov ecx, [ecx]
    c.eax = c.esp;  // 00738FE9 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 00738FEB mov [esp+0x1C], esp
    Push(c, 0x6FFCC0u);  // 00738FEF push 0x6FFCC0
    Push(c, c.ebx);  // 00738FF4 push ebx
    Push(c, c.ebx);  // 00738FF5 push ebx
    Push(c, c.ebx);  // 00738FF6 push ebx
    Push(c, c.ebx);  // 00738FF7 push ebx
    W32(c.esp + 0x34u, 0x723D1BB7u);  // 00738FF8 mov dword ptr [esp+0x34], 0x723D1BB7
    W32(c.eax, c.ecx);  // 00739000 mov [eax], ecx
    CallAt(c, 0x0073B8D0, 0x00739007);  // 00739002 call 0x0073B8D0
    c.eax = R32(0x921FDCu);  // 00739007 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0073900C add esp, 0x24
    if (c.eax != c.ebx) {  // 00739011 jz 0x00739018
        c.eax = c.eax + 0x4u;  // 00739013 add eax, 0x04
        goto loc_0073901A;  // 00739016 jmp 0x0073901A
    }
    c.eax = 0u;  // 00739018 xor eax, eax
loc_0073901A:
    c.esi = R32(c.eax);  // 0073901A mov esi, [eax]
    Push(c, 0xCu);  // 0073901C push 0x0C
    CallAt(c, R32(0x922928u), 0x00739024);  // 0073901E call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00739024 add esp, 0x04
    if (c.eax != c.ebx) {  // 00739029 jz 0x0073903D
        W32(c.eax, 0x7F5BA0u);  // 0073902B mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x722A30u);  // 00739031 mov dword ptr [eax+0x04], 0x722A30
        W32(c.eax + 0x8u, c.esi);  // 00739038 mov [eax+0x08], esi
        goto loc_0073903F;  // 0073903B jmp 0x0073903F
    }
    c.eax = 0u;  // 0073903D xor eax, eax
loc_0073903F:
    Push(c, c.ebx);  // 0073903F push ebx
    Push(c, c.eax);  // 00739040 push eax
    Push(c, c.esi);  // 00739041 push esi
    Push(c, c.ebx);  // 00739042 push ebx
    Push(c, c.ebx);  // 00739043 push ebx
    Push(c, c.ebx);  // 00739044 push ebx
    CallAt(c, R32(0x92216Cu), 0x0073904B);  // 00739045 call [0x0092216C]
    c.eax = R32(0x921FDCu);  // 0073904B mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00739050 add esp, 0x18
    if (c.eax != c.ebx) {  // 00739055 jz 0x0073905C
        c.eax = c.eax + 0x4u;  // 00739057 add eax, 0x04
        goto loc_0073905E;  // 0073905A jmp 0x0073905E
    }
    c.eax = 0u;  // 0073905C xor eax, eax
loc_0073905E:
    c.esi = R32(c.eax);  // 0073905E mov esi, [eax]
    Push(c, 0xCu);  // 00739060 push 0x0C
    CallAt(c, R32(0x922928u), 0x00739068);  // 00739062 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 00739068 add esp, 0x04
    if (c.eax != c.ebx) {  // 0073906D jz 0x00739081
        W32(c.eax, 0x7F5BA0u);  // 0073906F mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x7082C0u);  // 00739075 mov dword ptr [eax+0x04], 0x7082C0
        W32(c.eax + 0x8u, c.esi);  // 0073907C mov [eax+0x08], esi
        goto loc_00739083;  // 0073907F jmp 0x00739083
    }
    c.eax = 0u;  // 00739081 xor eax, eax
loc_00739083:
    Push(c, c.ebx);  // 00739083 push ebx
    Push(c, c.eax);  // 00739084 push eax
    Push(c, c.esi);  // 00739085 push esi
    Push(c, c.ebx);  // 00739086 push ebx
    Push(c, c.ebx);  // 00739087 push ebx
    Push(c, c.ebx);  // 00739088 push ebx
    CallAt(c, R32(0x92216Cu), 0x0073908F);  // 00739089 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 0073908F add esp, 0x18
    CallAt(c, 0x0071D7D0, 0x00739097);  // 00739092 call 0x0071D7D0
    CallAt(c, 0x00705FF0, 0x0073909C);  // 00739097 call 0x00705FF0
    CallAt(c, 0x006FFFD0, 0x007390A1);  // 0073909C call 0x006FFFD0
    c.eax = R32(0x921FDCu);  // 007390A1 mov eax, [0x00921FDC]
    if (c.eax != c.ebx) {  // 007390A8 jz 0x007390AF
        c.ecx = c.eax + 0x4u;  // 007390AA lea ecx, [eax+0x04]
        goto loc_007390B1;  // 007390AD jmp 0x007390B1
    }
    c.ecx = 0u;  // 007390AF xor ecx, ecx
loc_007390B1:
    c.edx = R32(c.ecx);  // 007390B1 mov edx, [ecx]
    Push(c, c.ecx);  // 007390B3 push ecx
    c.eax = c.esp;  // 007390B4 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007390B6 mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 007390BA mov [eax], edx
    CallAt(c, 0x006E0960, 0x007390C1);  // 007390BC call 0x006E0960
    c.esp = c.esp + 0x4u;  // 007390C1 add esp, 0x04
    W32(c.esp + 0x20u, c.ebx);  // 007390C4 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 007390C8 mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 007390CC mov [esp+0x28], ebx
    Push(c, 0x7F8AD4u);  // 007390D0 push 0x7F8AD4
    c.ecx = c.esp + 0x10u;  // 007390D5 lea ecx, [esp+0x10]
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 007390D9 mov byte ptr [esp+0x50], 0x01
    CallAt(c, 0x0011EB50, 0x007390E3);  // 007390DE call 0x0011EB50
    Push(c, c.ebx);  // 007390E3 push ebx
    c.ecx = c.esp + 0x24u;  // 007390E4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 007390E8 push ecx
    c.eax = 0xD786B4Cu;  // 007390E9 mov eax, 0xD786B4C
    Push(c, c.eax);  // 007390EE push eax
    c.edx = c.esp + 0x18u;  // 007390EF lea edx, [esp+0x18]
    Push(c, c.edx);  // 007390F3 push edx
    W8(c.esp + 0x5Cu, uint8_t(0x2u));  // 007390F4 mov byte ptr [esp+0x5C], 0x02
    CallAt(c, 0x0011F5D0, 0x007390FE);  // 007390F9 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 007390FE add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 00739101 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 00739105 mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x0073910F);  // 0073910A call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 0073910F mov eax, [esp+0x28]
    if (int32_t(c.eax) <= int32_t(c.ebx)) goto loc_00739165;  // 00739115 jle 0x00739165
    c.ecx = 0u;  // 00739117 xor ecx, ecx
    c.esi = 0u;  // 00739119 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 0073911D setnle cl
    if (c.ecx == c.ebx) goto loc_00739165;  // 00739122 jz 0x00739165
loc_00739124:
    if (c.esi < c.eax) {  // 00739126 jnb 0x00739131
        c.eax = R32(c.esp + 0x20u);  // 00739128 mov eax, [esp+0x20]
        c.eax = c.eax + c.esi * 4;  // 0073912C lea eax, [eax+esi*4]
        goto loc_00739149;  // 0073912F jmp 0x00739149
    }
    c.eax = c.esi + 0x1u;  // 00739131 lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 00739134 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 00739137 push ecx
    Push(c, c.eax);  // 00739138 push eax
    c.ecx = c.esp + 0x28u;  // 00739139 lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x00739142);  // 0073913D call 0x00015A90
    c.edx = R32(c.esp + 0x20u);  // 00739142 mov edx, [esp+0x20]
    c.eax = c.edx + c.esi * 4;  // 00739146 lea eax, [edx+esi*4]
loc_00739149:
    c.eax = R32(c.eax);  // 00739149 mov eax, [eax]
    Push(c, c.eax);  // 0073914B push eax
    CallAt(c, R32(0x922540u), 0x00739152);  // 0073914C call [0x00922540]
    c.eax = R32(c.esp + 0x2Cu);  // 00739152 mov eax, [esp+0x2C]
    c.esp = c.esp + 0x4u;  // 00739156 add esp, 0x04
    c.esi = c.esi + 1u;  // 00739159 inc esi
    c.ecx = 0u;  // 0073915A xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 0073915E setl cl
    if (c.ecx != c.ebx) goto loc_00739124;  // 00739163 jnz 0x00739124
loc_00739165:
    CallAt(c, 0x00738250, 0x0073916A);  // 00739165 call 0x00738250
    c.eax = R32(0x921FDCu);  // 0073916A mov eax, [0x00921FDC]
    if (uint32_t(R8(c.eax + 0x848u)) == (c.ebx & 0xFF)) {  // 00739175 jnz 0x00739181
        CallAt(c, 0x007385B0, 0x0073917C);  // 00739177 call 0x007385B0
        c.eax = R32(0x921FDCu);  // 0073917C mov eax, [0x00921FDC]
    }
    if (uint32_t(R8(c.eax + 0xA9Cu)) != (c.ebx & 0xFF)) goto loc_007393D3;  // 00739187 jnz 0x007393D3
    if (uint32_t(R8(c.eax + 0x848u)) != (c.ebx & 0xFF)) goto loc_007393D3;  // 00739193 jnz 0x007393D3
    c.edx = R32(c.eax + 0x4u);  // 00739199 mov edx, [eax+0x04]
    c.ecx = c.esp + 0x10u;  // 0073919C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 007391A0 push ecx
    Push(c, c.ecx);  // 007391A1 push ecx
    c.ecx = c.esp;  // 007391A2 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 007391A4 mov [esp+0x14], esp
    Push(c, 0x6FA2B0u);  // 007391A8 push 0x6FA2B0
    Push(c, c.ebx);  // 007391AD push ebx
    Push(c, c.ebx);  // 007391AE push ebx
    Push(c, c.ebx);  // 007391AF push ebx
    Push(c, c.ebx);  // 007391B0 push ebx
    W32(c.esp + 0x2Cu, c.ebx);  // 007391B1 mov [esp+0x2C], ebx
    W32(c.ecx, c.edx);  // 007391B5 mov [ecx], edx
    CallAt(c, 0x0045A680, 0x007391BC);  // 007391B7 call 0x0045A680
    c.eax = R32(0x921FDCu);  // 007391BC mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 007391C1 add esp, 0x1C
    if (c.eax != c.ebx) {  // 007391C6 jz 0x007391CD
        c.ecx = c.eax + 0x4u;  // 007391C8 lea ecx, [eax+0x04]
        goto loc_007391CF;  // 007391CB jmp 0x007391CF
    }
    c.ecx = 0u;  // 007391CD xor ecx, ecx
loc_007391CF:
    Push(c, c.ecx);  // 007391CF push ecx
    c.ecx = R32(c.ecx);  // 007391D0 mov ecx, [ecx]
    c.eax = c.esp;  // 007391D2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007391D4 mov [esp+0x14], esp
    Push(c, 0x6DA210u);  // 007391D8 push 0x6DA210
    Push(c, c.ebx);  // 007391DD push ebx
    Push(c, c.ebx);  // 007391DE push ebx
    Push(c, c.ebx);  // 007391DF push ebx
    Push(c, c.ebx);  // 007391E0 push ebx
    W32(c.eax, c.ecx);  // 007391E1 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007391E8);  // 007391E3 call 0x0011A910
    c.edx = R32(0x921FDCu);  // 007391E8 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x844u);  // 007391EE mov eax, [edx+0x844]
    Push(c, c.eax);  // 007391F4 push eax
    CallAt(c, 0x0011E780, 0x007391FA);  // 007391F5 call 0x0011E780
    c.eax = R32(0x921FDCu);  // 007391FA mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 007391FF add esp, 0x1C
    if (c.eax != c.ebx) {  // 00739204 jz 0x0073920B
        c.ecx = c.eax + 0x4u;  // 00739206 lea ecx, [eax+0x04]
        goto loc_0073920D;  // 00739209 jmp 0x0073920D
    }
    c.ecx = 0u;  // 0073920B xor ecx, ecx
loc_0073920D:
    Push(c, c.ecx);  // 0073920D push ecx
    c.ecx = R32(c.ecx);  // 0073920E mov ecx, [ecx]
    c.eax = c.esp;  // 00739210 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00739212 mov [esp+0x14], esp
    Push(c, 0x6E5E40u);  // 00739216 push 0x6E5E40
    Push(c, c.ebx);  // 0073921B push ebx
    Push(c, c.ebx);  // 0073921C push ebx
    Push(c, c.ebx);  // 0073921D push ebx
    Push(c, c.ebx);  // 0073921E push ebx
    W32(c.eax, c.ecx);  // 0073921F mov [eax], ecx
    CallAt(c, 0x0011A910, 0x00739226);  // 00739221 call 0x0011A910
    c.esp = c.esp + 0x18u;  // 00739226 add esp, 0x18
    Push(c, 0x83AB88u);  // 00739229 push 0x83AB88
    c.ecx = c.esp + 0x10u;  // 0073922E lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x00739237);  // 00739232 call 0x0011EB50
    c.edx = c.esp + 0x2Cu;  // 00739237 lea edx, [esp+0x2C]
    Push(c, c.edx);  // 0073923B push edx
    c.ecx = 0x921FFCu;  // 0073923C mov ecx, 0x921FFC
    W8(c.esp + 0x50u, uint8_t(0x3u));  // 00739241 mov byte ptr [esp+0x50], 0x03
    CallAt(c, 0x00119DA0, 0x0073924B);  // 00739246 call 0x00119DA0
    Push(c, c.ebx);  // 0073924B push ebx
    Push(c, c.eax);  // 0073924C push eax
    c.eax = c.esp + 0x14u;  // 0073924D lea eax, [esp+0x14]
    Push(c, c.eax);  // 00739251 push eax
    CallAt(c, R32(0x9222F0u), 0x00739258);  // 00739252 call [0x009222F0]
    c.ecx = R32(0x921FDCu);  // 00739258 mov ecx, [0x00921FDC]
    W32(c.ecx + 0xA84u, c.eax);  // 0073925E mov [ecx+0xA84], eax
    c.esp = c.esp + 0xCu;  // 00739264 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 00739267 lea ecx, [esp+0x0C]
    W8(c.esp + 0x4Cu, uint8_t(0x1u));  // 0073926B mov byte ptr [esp+0x4C], 0x01
    CallAt(c, 0x0011D640, 0x00739275);  // 00739270 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 00739275 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA84u);  // 0073927B mov eax, [edx+0xA84]
    Push(c, c.eax);  // 00739281 push eax
    c.eax = R32(0x921FFCu);  // 00739282 mov eax, [0x00921FFC]
    Push(c, c.eax);  // 00739287 push eax
    CallAt(c, R32(0x9224FCu), 0x0073928E);  // 00739288 call [0x009224FC]
    c.ecx = R32(0x921FFCu);  // 0073928E mov ecx, [0x00921FFC]
    Push(c, c.ebx);  // 00739294 push ebx
    Push(c, c.ecx);  // 00739295 push ecx
    CallAt(c, R32(0x92281Cu), 0x0073929C);  // 00739296 call [0x0092281C]
    c.eax = R32(0x921FDCu);  // 0073929C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x10u;  // 007392A1 add esp, 0x10
    if (c.eax != c.ebx) {  // 007392A6 jz 0x007392AD
        c.ecx = c.eax + 0x4u;  // 007392A8 lea ecx, [eax+0x04]
        goto loc_007392AF;  // 007392AB jmp 0x007392AF
    }
    c.ecx = 0u;  // 007392AD xor ecx, ecx
loc_007392AF:
    c.edx = R32(c.ecx);  // 007392AF mov edx, [ecx]
    Push(c, c.ecx);  // 007392B1 push ecx
    c.eax = c.esp;  // 007392B2 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007392B4 mov [esp+0x14], esp
    Push(c, 0x71B960u);  // 007392B8 push 0x71B960
    Push(c, c.ebx);  // 007392BD push ebx
    Push(c, c.ebx);  // 007392BE push ebx
    Push(c, c.ebx);  // 007392BF push ebx
    Push(c, c.ebx);  // 007392C0 push ebx
    W32(c.eax, c.edx);  // 007392C1 mov [eax], edx
    CallAt(c, 0x0011A910, 0x007392C8);  // 007392C3 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 007392C8 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007392CD add esp, 0x18
    if (c.eax != c.ebx) {  // 007392D2 jz 0x007392D9
        c.ecx = c.eax + 0x4u;  // 007392D4 lea ecx, [eax+0x04]
        goto loc_007392DB;  // 007392D7 jmp 0x007392DB
    }
    c.ecx = 0u;  // 007392D9 xor ecx, ecx
loc_007392DB:
    Push(c, c.ecx);  // 007392DB push ecx
    c.ecx = R32(c.ecx);  // 007392DC mov ecx, [ecx]
    c.eax = c.esp;  // 007392DE mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007392E0 mov [esp+0x14], esp
    Push(c, 0x71BDD0u);  // 007392E4 push 0x71BDD0
    Push(c, c.ebx);  // 007392E9 push ebx
    Push(c, c.ebx);  // 007392EA push ebx
    Push(c, c.ebx);  // 007392EB push ebx
    Push(c, c.ebx);  // 007392EC push ebx
    W32(c.eax, c.ecx);  // 007392ED mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007392F4);  // 007392EF call 0x0011A910
    c.eax = R32(0x921FDCu);  // 007392F4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007392F9 add esp, 0x18
    if (c.eax != c.ebx) {  // 007392FE jz 0x00739305
        c.ecx = c.eax + 0x4u;  // 00739300 lea ecx, [eax+0x04]
        goto loc_00739307;  // 00739303 jmp 0x00739307
    }
    c.ecx = 0u;  // 00739305 xor ecx, ecx
loc_00739307:
    c.edx = R32(c.ecx);  // 00739307 mov edx, [ecx]
    Push(c, c.ecx);  // 00739309 push ecx
    c.eax = c.esp;  // 0073930A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 0073930C mov [esp+0x14], esp
    Push(c, 0x71C300u);  // 00739310 push 0x71C300
    Push(c, c.ebx);  // 00739315 push ebx
    Push(c, c.ebx);  // 00739316 push ebx
    Push(c, c.ebx);  // 00739317 push ebx
    Push(c, c.ebx);  // 00739318 push ebx
    W32(c.eax, c.edx);  // 00739319 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00739320);  // 0073931B call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00739320 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00739325 add esp, 0x18
    if (c.eax != c.ebx) {  // 0073932A jz 0x00739331
        c.ecx = c.eax + 0x4u;  // 0073932C lea ecx, [eax+0x04]
        goto loc_00739333;  // 0073932F jmp 0x00739333
    }
    c.ecx = 0u;  // 00739331 xor ecx, ecx
loc_00739333:
    Push(c, c.ecx);  // 00739333 push ecx
    c.ecx = R32(c.ecx);  // 00739334 mov ecx, [ecx]
    c.eax = c.esp;  // 00739336 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00739338 mov [esp+0x14], esp
    Push(c, 0x71C830u);  // 0073933C push 0x71C830
    Push(c, c.ebx);  // 00739341 push ebx
    Push(c, c.ebx);  // 00739342 push ebx
    Push(c, c.ebx);  // 00739343 push ebx
    Push(c, c.ebx);  // 00739344 push ebx
    W32(c.eax, c.ecx);  // 00739345 mov [eax], ecx
    CallAt(c, 0x0011A910, 0x0073934C);  // 00739347 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 0073934C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 00739351 add esp, 0x18
    if (c.eax != c.ebx) {  // 00739356 jz 0x0073935D
        c.ecx = c.eax + 0x4u;  // 00739358 lea ecx, [eax+0x04]
        goto loc_0073935F;  // 0073935B jmp 0x0073935F
    }
    c.ecx = 0u;  // 0073935D xor ecx, ecx
loc_0073935F:
    c.edx = R32(c.ecx);  // 0073935F mov edx, [ecx]
    Push(c, c.ecx);  // 00739361 push ecx
    c.eax = c.esp;  // 00739362 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00739364 mov [esp+0x14], esp
    Push(c, 0x71B390u);  // 00739368 push 0x71B390
    Push(c, c.ebx);  // 0073936D push ebx
    Push(c, c.ebx);  // 0073936E push ebx
    Push(c, c.ebx);  // 0073936F push ebx
    Push(c, c.ebx);  // 00739370 push ebx
    W32(c.eax, c.edx);  // 00739371 mov [eax], edx
    CallAt(c, 0x0011A910, 0x00739378);  // 00739373 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 00739378 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 0073937D add esp, 0x18
    if (c.eax != c.ebx) {  // 00739382 jz 0x00739389
        c.ecx = c.eax + 0x4u;  // 00739384 lea ecx, [eax+0x04]
        goto loc_0073938B;  // 00739387 jmp 0x0073938B
    }
    c.ecx = 0u;  // 00739389 xor ecx, ecx
loc_0073938B:
    Push(c, c.ecx);  // 0073938B push ecx
    c.ecx = R32(c.ecx);  // 0073938C mov ecx, [ecx]
    c.eax = c.esp;  // 0073938E mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 00739390 mov [esp+0x14], esp
    Push(c, 0x6E5B70u);  // 00739394 push 0x6E5B70
    Push(c, c.ebx);  // 00739399 push ebx
    Push(c, c.ebx);  // 0073939A push ebx
    Push(c, c.ebx);  // 0073939B push ebx
    Push(c, c.ebx);  // 0073939C push ebx
    W32(c.eax, c.ecx);  // 0073939D mov [eax], ecx
    CallAt(c, 0x0011A910, 0x007393A4);  // 0073939F call 0x0011A910
    c.eax = R32(0x921FDCu);  // 007393A4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x18u;  // 007393A9 add esp, 0x18
    if (c.eax != c.ebx) {  // 007393AE jz 0x007393B5
        c.ecx = c.eax + 0x4u;  // 007393B0 lea ecx, [eax+0x04]
        goto loc_007393B7;  // 007393B3 jmp 0x007393B7
    }
    c.ecx = 0u;  // 007393B5 xor ecx, ecx
loc_007393B7:
    Push(c, c.ecx);  // 007393B7 push ecx
    c.eax = c.esp;  // 007393B8 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 007393BA mov [esp+0x14], esp
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 007393BE mov byte ptr [eax], bl
    c.edx = R32(c.ecx);  // 007393C0 mov edx, [ecx]
    Push(c, c.ecx);  // 007393C2 push ecx
    c.eax = c.esp;  // 007393C3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 007393C5 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 007393C9 mov [eax], edx
    CallAt(c, 0x00737DC0, 0x007393D0);  // 007393CB call 0x00737DC0
    c.esp = c.esp + 0x8u;  // 007393D0 add esp, 0x08
loc_007393D3:
    c.eax = R32(c.esp + 0x20u);  // 007393D3 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 007393D9 mov byte ptr [esp+0x4C], bl
    if (ua != ub) {  // 007393DD jz 0x007393E8
        Push(c, c.eax);  // 007393DF push eax
        CallAt(c, 0x002F5E10, 0x007393E5);  // 007393E0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007393E5 add esp, 0x04
    }
    ua = c.edi; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 007393EA mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua == ub) goto loc_007393FD;  // 007393F2 jz 0x007393FD
    Push(c, c.edi);  // 007393F4 push edi
    CallAt(c, 0x002F5E10, 0x007393FA);  // 007393F5 call 0x002F5E10
    c.esp = c.esp + 0x4u;  // 007393FA add esp, 0x04
loc_007393FD:
    c.ecx = R32(c.esp + 0x44u);  // 007393FD mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 00739401 pop edi
    c.esi = Pop(c);  // 00739402 pop esi
    W32(c.fs_base, c.ecx);  // 00739403 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0073940A pop ebx
    c.esp = c.esp + 0x44u;  // 0073940B add esp, 0x44
    return Ret(c);  // 0073940E ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006E0960) { decomp::BroLvl_mons1_SetupSquad_WaitNotify_6E0960(ctx); }
DECOMP_FUNC(006EB8A0) { decomp::BroLvl_mons1_PlayFxIds_WaitNotifyLoop_6EB8A0(ctx); }
DECOMP_FUNC(006F4CED) { decomp::BroLvl_mons1_Event6MillDrones_WaitTillLoop_6F4CED(ctx); }
DECOMP_FUNC(006FDA80) { decomp::BroLvl_mons1_KickDoorSetup_WaitNotifyLoop_6FDA80(ctx); }
DECOMP_FUNC(00703420) { decomp::BroLvl_mons1_Wait_703420(ctx); }
DECOMP_FUNC(007182A0) { decomp::BroLvl_mons1_JeepsCrash_Wait_7182A0(ctx); }
DECOMP_FUNC(0071E190) { decomp::BroLvl_mons1_Event5AxisMortarTeam_2_WaitTillLoop_71E190(ctx); }
DECOMP_FUNC(00723E8A) { decomp::BroLvl_mons1_PanzerTrigger_WaitLoop_723E8A(ctx); }
DECOMP_FUNC(00726040) { decomp::BroLvl_mons1_Event11Alley1_WaitNotifyLoop_726040(ctx); }
DECOMP_FUNC(00728970) { decomp::BroLvl_mons1_Sdkfz222NoDamage_Wait_728970(ctx); }
DECOMP_FUNC(0072D270) { decomp::BroLvl_mons1_Event5MillSpots_RunOnLoop_72D270(ctx); }
DECOMP_FUNC(0072DB60) { decomp::BroLvl_mons1_WaitLoop_72DB60(ctx); }
DECOMP_FUNC(0072DBBD) { decomp::BroLvl_mons1_WaitLoop_72DBBD(ctx); }
DECOMP_FUNC(0072E310) { decomp::BroLvl_mons1_WaitNotifyLoop_72E310(ctx); }
DECOMP_FUNC(0072EED0) { decomp::BroLvl_mons1_Event5MortarRun_WaitTillLoop_72EED0(ctx); }
DECOMP_FUNC(00738BF0) { decomp::BroLvl_mons1_LevelScript_mons1_InternalMain_WaitLoop_738BF0(ctx); }
