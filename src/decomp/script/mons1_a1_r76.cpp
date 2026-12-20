// script / MONS1 mission section, agent 1 round 76: mons1 level script functions (one per code shape; the functions of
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
inline double& ST(X86Context& c, int i) { return c.st[(c.top + i) & 7]; }

// BroLvl_mons1_WaitTill_6DA5B0 (006DA5B0): the texts TAG_WEAPON_LEFT, p_mil_handset2; calls ScriptString_FromText, ScriptString_Release, Scr_WaitTill; the script interface's 0x9224D0, 0x9224D8; an SEH frame
void BroLvl_mons1_WaitTill_6DA5B0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006DA5B0 push 0xFFFFFFFF
    Push(c, 0x35FDD0u);  // 006DA5B2 push 0x35FDD0
    c.eax = R32(c.fs_base);  // 006DA5B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DA5BD push eax
    W32(c.fs_base, c.esp);  // 006DA5BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006DA5C5 sub esp, 0x10
    Push(c, 0x7F644Cu);  // 006DA5C8 push 0x7F644C
    c.ecx = c.esp + 0x8u;  // 006DA5CD lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006DA5D6);  // 006DA5D1 call 0x0011EB50
    Push(c, 0x80EAF8u);  // 006DA5D6 push 0x80EAF8
    c.ecx = c.esp + 0x4u;  // 006DA5DB lea ecx, [esp+0x04]
    W32(c.esp + 0x1Cu, 0x0u);  // 006DA5DF mov dword ptr [esp+0x1C], 0x00
    CallAt(c, 0x0011EB50, 0x006DA5EC);  // 006DA5E7 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DA5EC mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9F0u);  // 006DA5F1 mov ecx, [eax+0x9F0]
    c.eax = R32(c.eax + 0xA78u);  // 006DA5F7 mov eax, [eax+0xA78]
    Push(c, c.ecx);  // 006DA5FD push ecx
    c.ecx = c.esp + 0x8u;  // 006DA5FE lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006DA602 push ecx
    c.edx = c.esp + 0x8u;  // 006DA603 lea edx, [esp+0x08]
    Push(c, c.edx);  // 006DA607 push edx
    Push(c, c.eax);  // 006DA608 push eax
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006DA609 mov byte ptr [esp+0x28], 0x01
    CallAt(c, R32(0x9224D0u), 0x006DA614);  // 006DA60E call [0x009224D0]
    c.esp = c.esp + 0x10u;  // 006DA614 add esp, 0x10
    c.ecx = c.esp;  // 006DA617 lea ecx, [esp]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006DA61A mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006DA624);  // 006DA61F call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 006DA624 lea ecx, [esp+0x04]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006DA628 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DA635);  // 006DA630 call 0x0011D640
    c.eax = 0xCE6B8808u;  // 006DA635 mov eax, 0xCE6B8808
    Push(c, c.eax);  // 006DA63A push eax
    Push(c, c.ecx);  // 006DA63B push ecx
    c.ecx = R32(0x921FDCu);  // 006DA63C mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA78u);  // 006DA642 mov edx, [ecx+0xA78]
    c.eax = c.esp;  // 006DA648 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 006DA64A mov [esp+0x0C], esp
    W32(c.eax, c.edx);  // 006DA64E mov [eax], edx
    CallAt(c, 0x0011E570, 0x006DA655);  // 006DA650 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 006DA655 add esp, 0x08
    Push(c, 0x7F644Cu);  // 006DA658 push 0x7F644C
    c.ecx = c.esp + 0x10u;  // 006DA65D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006DA666);  // 006DA661 call 0x0011EB50
    Push(c, 0x80EAF8u);  // 006DA666 push 0x80EAF8
    c.ecx = c.esp + 0xCu;  // 006DA66B lea ecx, [esp+0x0C]
    W32(c.esp + 0x1Cu, 0x2u);  // 006DA66F mov dword ptr [esp+0x1C], 0x02
    CallAt(c, 0x0011EB50, 0x006DA67C);  // 006DA677 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006DA67C mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0xA78u);  // 006DA681 mov eax, [eax+0xA78]
    c.ecx = c.esp + 0xCu;  // 006DA687 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006DA68B push ecx
    c.edx = c.esp + 0xCu;  // 006DA68C lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006DA690 push edx
    Push(c, c.eax);  // 006DA691 push eax
    W8(c.esp + 0x24u, uint8_t(0x3u));  // 006DA692 mov byte ptr [esp+0x24], 0x03
    CallAt(c, R32(0x9224D8u), 0x006DA69D);  // 006DA697 call [0x009224D8]
    c.esp = c.esp + 0xCu;  // 006DA69D add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006DA6A0 lea ecx, [esp+0x08]
    W8(c.esp + 0x18u, uint8_t(0x2u));  // 006DA6A4 mov byte ptr [esp+0x18], 0x02
    CallAt(c, 0x0011D640, 0x006DA6AE);  // 006DA6A9 call 0x0011D640
    c.ecx = c.esp + 0xCu;  // 006DA6AE lea ecx, [esp+0x0C]
    W32(c.esp + 0x18u, 0xFFFFFFFFu);  // 006DA6B2 mov dword ptr [esp+0x18], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DA6BF);  // 006DA6BA call 0x0011D640
    c.ecx = R32(c.esp + 0x10u);  // 006DA6BF mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006DA6C3 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006DA6CA add esp, 0x1C
    return Ret(c);  // 006DA6CD ret
}

// BroLvl_mons1_HmgBulletImpacts_Wait_6DE5C0 (006DE5C0): the texts script_origin, wood, imp_bullet_wood_hmg, rock, imp_bullet_rock_hmg, imp_bullet_dirt_hmg; calls Scr_Wait, ScriptString_FromText, ScriptString_Release, ScriptString_FromRep, ScriptString_Equals, ScriptString_SetText; the script interface's 0x9222F0, 0x9221E0, 0x922540; an SEH frame
void BroLvl_mons1_HmgBulletImpacts_Wait_6DE5C0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006DE5C0 push 0xFFFFFFFF
    Push(c, 0x360255u);  // 006DE5C2 push 0x360255
    c.eax = R32(c.fs_base);  // 006DE5C7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006DE5CD push eax
    W32(c.fs_base, c.esp);  // 006DE5CE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006DE5D5 sub esp, 0x14
    Push(c, c.esi);  // 006DE5D8 push esi
    Push(c, 0x3DCCCCCDu);  // 006DE5D9 push 0x3DCCCCCD
    W32(c.esp + 0x24u, 0x0u);  // 006DE5DE mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011E4F0, 0x006DE5EB);  // 006DE5E6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DE5EB add esp, 0x04
    Push(c, 0x83AB88u);  // 006DE5EE push 0x83AB88
    c.ecx = c.esp + 0xCu;  // 006DE5F3 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011EB50, 0x006DE5FC);  // 006DE5F7 call 0x0011EB50
    Push(c, 0x0u);  // 006DE5FC push 0x00
    c.eax = c.esp + 0x30u;  // 006DE5FE lea eax, [esp+0x30]
    Push(c, c.eax);  // 006DE602 push eax
    c.ecx = c.esp + 0x10u;  // 006DE603 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006DE607 push ecx
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006DE608 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9222F0u), 0x006DE613);  // 006DE60D call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 006DE613 add esp, 0x0C
    c.ecx = c.esp + 0x8u;  // 006DE616 lea ecx, [esp+0x08]
    c.esi = c.eax;  // 006DE61A mov esi, eax
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006DE61C mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006DE626);  // 006DE621 call 0x0011D640
    Push(c, 0x0u);  // 006DE626 push 0x00
    c.ecx = c.esp + 0x8u;  // 006DE628 lea ecx, [esp+0x08]
    CallAt(c, 0x0011D5D0, 0x006DE631);  // 006DE62C call 0x0011D5D0
    c.edx = c.esp + 0x38u;  // 006DE631 lea edx, [esp+0x38]
    Push(c, 0x83316Cu);  // 006DE635 push 0x83316C
    Push(c, c.edx);  // 006DE63A push edx
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006DE63B mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011D7C0, 0x006DE645);  // 006DE640 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006DE645 add esp, 0x08
    if ((c.eax & 0xFF) != 0) {  // 006DE64A jz 0x006DE65A
        Push(c, 0x81A908u);  // 006DE64C push 0x81A908
        c.ecx = c.esp + 0x8u;  // 006DE651 lea ecx, [esp+0x08]
        CallAt(c, 0x0011DD20, 0x006DE65A);  // 006DE655 call 0x0011DD20
    }
    c.eax = c.esp + 0x38u;  // 006DE65A lea eax, [esp+0x38]
    Push(c, 0x833184u);  // 006DE65E push 0x833184
    Push(c, c.eax);  // 006DE663 push eax
    CallAt(c, 0x0011D7C0, 0x006DE669);  // 006DE664 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006DE669 add esp, 0x08
    ua = (c.eax & 0xFF);
    c.ecx = c.esp + 0x4u;  // 006DE66E lea ecx, [esp+0x04]
    if (ua != 0) {  // 006DE672 jz 0x006DE67B
        Push(c, 0x81A8F4u);  // 006DE674 push 0x81A8F4
        goto loc_006DE680;  // 006DE679 jmp 0x006DE680
    }
    Push(c, 0x81A8E0u);  // 006DE67B push 0x81A8E0
loc_006DE680:
    CallAt(c, 0x0011DD20, 0x006DE685);  // 006DE680 call 0x0011DD20
    c.ecx = R32(c.esp + 0x3Cu);  // 006DE685 mov ecx, [esp+0x3C]
    c.edx = R32(c.esp + 0x40u);  // 006DE689 mov edx, [esp+0x40]
    c.eax = R32(c.esp + 0x44u);  // 006DE68D mov eax, [esp+0x44]
    Push(c, 0x0u);  // 006DE691 push 0x00
    W32(c.esp + 0x10u, c.ecx);  // 006DE693 mov [esp+0x10], ecx
    Push(c, 0x0u);  // 006DE697 push 0x00
    c.ecx = c.esp + 0x14u;  // 006DE699 lea ecx, [esp+0x14]
    W32(c.esp + 0x18u, c.edx);  // 006DE69D mov [esp+0x18], edx
    Push(c, c.ecx);  // 006DE6A1 push ecx
    c.edx = c.esp + 0x10u;  // 006DE6A2 lea edx, [esp+0x10]
    Push(c, c.edx);  // 006DE6A6 push edx
    Push(c, c.esi);  // 006DE6A7 push esi
    W32(c.esp + 0x28u, c.eax);  // 006DE6A8 mov [esp+0x28], eax
    CallAt(c, R32(0x9221E0u), 0x006DE6B2);  // 006DE6AC call [0x009221E0]
    Push(c, 0x40A00000u);  // 006DE6B2 push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x006DE6BC);  // 006DE6B7 call 0x0011E4F0
    Push(c, c.esi);  // 006DE6BC push esi
    CallAt(c, R32(0x922540u), 0x006DE6C3);  // 006DE6BD call [0x00922540]
    c.esp = c.esp + 0x1Cu;  // 006DE6C3 add esp, 0x1C
    c.ecx = c.esp + 0x4u;  // 006DE6C6 lea ecx, [esp+0x04]
    W8(c.esp + 0x20u, uint8_t(0x0u));  // 006DE6CA mov byte ptr [esp+0x20], 0x00
    CallAt(c, 0x0011D640, 0x006DE6D4);  // 006DE6CF call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 006DE6D4 lea ecx, [esp+0x38]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006DE6D8 mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006DE6E5);  // 006DE6E0 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006DE6E5 mov ecx, [esp+0x18]
    c.esi = Pop(c);  // 006DE6E9 pop esi
    W32(c.fs_base, c.ecx);  // 006DE6EA mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x20u;  // 006DE6F1 add esp, 0x20
    return Ret(c);  // 006DE6F4 ret
}

// BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEAED (006DEAED): a piece of BroLvl_mons1_CheckGarandBazooka (+0x3ED); calls Scr_Wait; the script interface's 0x922220, 0x922210, 0x922B20, 0x922268; a loop
void BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEAED(X86Context& c) {
    double da = 0, db = 0;
    c.ecx = c.ecx;  // 006DEAED lea ecx, [ecx]
loc_006DEAF0:
    Push(c, c.esi);  // 006DEAF0 push esi
    CallAt(c, R32(0x922220u), 0x006DEAF7);  // 006DEAF1 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006DEAF7 add esp, 0x04
    if (c.eax != 0) {  // 006DEAFC jz 0x006DEB10
        Push(c, c.esi);  // 006DEAFE push esi
        CallAt(c, R32(0x922210u), 0x006DEB05);  // 006DEAFF call [0x00922210]
        c.esp = c.esp + 0x4u;  // 006DEB05 add esp, 0x04
        if (c.eax == 0) goto loc_006DEC12;  // 006DEB0A jz 0x006DEC12
    }
    c.eax = c.esp + 0x50u;  // 006DEB10 lea eax, [esp+0x50]
    Push(c, c.esi);  // 006DEB14 push esi
    Push(c, c.eax);  // 006DEB15 push eax
    CallAt(c, R32(0x922B20u), 0x006DEB1C);  // 006DEB16 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DEB1C mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DEB1E mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DEB21 mov eax, [eax+0x08]
    W32(c.esp + 0x40u, c.ecx);  // 006DEB24 mov [esp+0x40], ecx
    c.ecx = R32(0x921FFCu);  // 006DEB28 mov ecx, [0x00921FFC]
    W32(c.esp + 0x44u, c.edx);  // 006DEB2E mov [esp+0x44], edx
    Push(c, c.ecx);  // 006DEB32 push ecx
    c.edx = c.esp + 0x68u;  // 006DEB33 lea edx, [esp+0x68]
    Push(c, c.edx);  // 006DEB37 push edx
    W32(c.esp + 0x50u, c.eax);  // 006DEB38 mov [esp+0x50], eax
    CallAt(c, R32(0x922B20u), 0x006DEB42);  // 006DEB3C call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DEB42 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DEB44 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DEB47 mov eax, [eax+0x08]
    W32(c.esp + 0x3Cu, c.ecx);  // 006DEB4A mov [esp+0x3C], ecx
    c.ecx = R32(0x921FFCu);  // 006DEB4E mov ecx, [0x00921FFC]
    W32(c.esp + 0x40u, c.edx);  // 006DEB54 mov [esp+0x40], edx
    Push(c, c.ecx);  // 006DEB58 push ecx
    c.edx = c.esp + 0x7Cu;  // 006DEB59 lea edx, [esp+0x7C]
    Push(c, c.edx);  // 006DEB5D push edx
    W32(c.esp + 0x4Cu, c.eax);  // 006DEB5E mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x006DEB68);  // 006DEB62 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006DEB68 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006DEB6A mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006DEB6D mov eax, [eax+0x08]
    W32(c.esp + 0x38u, c.ecx);  // 006DEB70 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006DEB74 movss xmm0, dword ptr [esp+0x38]
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006DEB7A movss [esp+0x2C], xmm0
    LoadSS(c, 0, R32(c.esp + 0x48u));  // 006DEB80 movss xmm0, dword ptr [esp+0x48]
    c.ecx = R32(c.esp + 0x2Cu);  // 006DEB86 mov ecx, [esp+0x2C]
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006DEB8A movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.esp + 0x58u));  // 006DEB90 movss xmm0, dword ptr [esp+0x58]
    W32(c.esp + 0x20u, c.ecx);  // 006DEB96 mov [esp+0x20], ecx
    W32(c.esp + 0x3Cu, c.edx);  // 006DEB9A mov [esp+0x3C], edx
    c.edx = R32(c.esp + 0x30u);  // 006DEB9E mov edx, [esp+0x30]
    W32(c.esp + 0x40u, c.eax);  // 006DEBA2 mov [esp+0x40], eax
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006DEBA6 movss [esp+0x34], xmm0
    c.eax = R32(c.esp + 0x34u);  // 006DEBAC mov eax, [esp+0x34]
    c.ecx = c.esp + 0x8Cu;  // 006DEBB0 lea ecx, [esp+0x8C]
    Push(c, c.esi);  // 006DEBB7 push esi
    Push(c, c.ecx);  // 006DEBB8 push ecx
    W32(c.esp + 0x2Cu, c.edx);  // 006DEBB9 mov [esp+0x2C], edx
    W32(c.esp + 0x30u, c.eax);  // 006DEBBD mov [esp+0x30], eax
    CallAt(c, R32(0x922B20u), 0x006DEBC7);  // 006DEBC1 call [0x00922B20]
    c.edx = R32(c.eax);  // 006DEBC7 mov edx, [eax]
    W32(c.esp + 0x64u, c.edx);  // 006DEBC9 mov [esp+0x64], edx
    c.ecx = R32(c.eax + 0x4u);  // 006DEBCD mov ecx, [eax+0x04]
    W32(c.esp + 0x68u, c.ecx);  // 006DEBD0 mov [esp+0x68], ecx
    c.edx = R32(c.eax + 0x8u);  // 006DEBD4 mov edx, [eax+0x08]
    c.eax = c.esp + 0x28u;  // 006DEBD7 lea eax, [esp+0x28]
    Push(c, c.eax);  // 006DEBDB push eax
    c.ecx = c.esp + 0x68u;  // 006DEBDC lea ecx, [esp+0x68]
    Push(c, c.ecx);  // 006DEBE0 push ecx
    W32(c.esp + 0x74u, c.edx);  // 006DEBE1 mov [esp+0x74], edx
    CallAt(c, R32(0x922268u), 0x006DEBEB);  // 006DEBE5 call [0x00922268]
    { uint32_t ea = (uint32_t)(c.esp + 0xB0u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006DEBEB fild [esp+0xB0]
    c.esp = c.esp + 0x28u;  // 006DEBF2 add esp, 0x28
    da = ST(c, 0); db = ST(c, 1); x87_pop(c);  // 006DEBF5 fcomip st0, st1
    { ST(c, 0) = ST(c, 0); x87_pop(c); }  // 006DEBF7 fstp st0
    if (da >= db) goto loc_006DEC12;  // 006DEBF9 jnb 0x006DEC12
    Push(c, c.ecx);  // 006DEBFB push ecx
    c.xmm[0].f[0] = float(int32_t(c.edi));  // 006DEBFC cvtsi2ss xmm0, edi
    W32(c.esp, c.xmm[0].u[0]);  // 006DEC00 movss [esp], xmm0
    CallAt(c, 0x0011E4F0, 0x006DEC0A);  // 006DEC05 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006DEC0A add esp, 0x04
    goto loc_006DEAF0;  // 006DEC0D jmp 0x006DEAF0
loc_006DEC12:
    c.edi = Pop(c);  // 006DEC12 pop edi
    c.esi = Pop(c);  // 006DEC13 pop esi
    c.esp = c.esp + 0x78u;  // 006DEC14 add esp, 0x78
    return Ret(c);  // 006DEC17 ret
}

// BroLvl_mons1_WaitLoop_6E57C0 (006E57C0): calls Scr_Wait, Scr_WaitTill, Scr_StartThread_ent_pathnode_PROLOGUE; the script interface's 0x922188, 0x922588, 0x922730; a loop
void BroLvl_mons1_WaitLoop_6E57C0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.ecx = R32(c.esp + 0x10u);  // 006E57C0 mov ecx, [esp+0x10]
    ua = c.ecx; ub = R32(0x922EB4u);
    Push(c, c.esi);  // 006E57CA push esi
    Push(c, c.edi);  // 006E57CB push edi
    if (ua == ub) goto loc_006E57EB;  // 006E57CC jz 0x006E57EB
    c.eax = R32(0x921FDCu);  // 006E57CE mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 006E57D5 jz 0x006E57DC
        c.eax = c.eax + 0x4u;  // 006E57D7 add eax, 0x04
        goto loc_006E57DE;  // 006E57DA jmp 0x006E57DE
    }
    c.eax = 0u;  // 006E57DC xor eax, eax
loc_006E57DE:
    c.eax = R32(c.eax);  // 006E57DE mov eax, [eax]
    Push(c, c.ecx);  // 006E57E0 push ecx
    Push(c, c.eax);  // 006E57E1 push eax
    CallAt(c, R32(0x922188u), 0x006E57E8);  // 006E57E2 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 006E57E8 add esp, 0x08
loc_006E57EB:
    c.esi = R32(c.esp + 0xCu);  // 006E57EB mov esi, [esp+0x0C]
    Push(c, 0x6730AE8u);  // 006E57EF push 0x6730AE8
    Push(c, c.esi);  // 006E57F4 push esi
    CallAt(c, R32(0x922188u), 0x006E57FB);  // 006E57F5 call [0x00922188]
    c.edi = R32(c.esp + 0x18u);  // 006E57FB mov edi, [esp+0x18]
    Push(c, c.edi);  // 006E57FF push edi
    CallAt(c, R32(0x922588u), 0x006E5806);  // 006E5800 call [0x00922588]
    c.esp = c.esp + 0xCu;  // 006E5806 add esp, 0x0C
    if (c.eax == c.esi) goto loc_006E583C;  // 006E580B jz 0x006E583C
    c.ecx = c.ecx;  // 006E580D lea ecx, [ecx]
loc_006E5810:
    Push(c, c.edi);  // 006E5810 push edi
    CallAt(c, R32(0x922588u), 0x006E5817);  // 006E5811 call [0x00922588]
    c.ecx = R32(0x921FFCu);  // 006E5817 mov ecx, [0x00921FFC]
    c.esp = c.esp + 0x4u;  // 006E581D add esp, 0x04
    if (c.eax == c.ecx) goto loc_006E5878;  // 006E5822 jz 0x006E5878
    Push(c, 0x3E800000u);  // 006E5824 push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006E582E);  // 006E5829 call 0x0011E4F0
    Push(c, c.edi);  // 006E582E push edi
    CallAt(c, R32(0x922588u), 0x006E5835);  // 006E582F call [0x00922588]
    c.esp = c.esp + 0x8u;  // 006E5835 add esp, 0x08
    if (c.eax != c.esi) goto loc_006E5810;  // 006E583A jnz 0x006E5810
loc_006E583C:
    c.eax = 0xE2A210CFu;  // 006E583C mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006E5841 push eax
    Push(c, c.ecx);  // 006E5842 push ecx
    c.eax = c.esp;  // 006E5843 mov eax, esp
    W32(c.eax, c.esi);  // 006E5845 mov [eax], esi
    CallAt(c, 0x0011E570, 0x006E584C);  // 006E5847 call 0x0011E570
    Push(c, c.esi);  // 006E584C push esi
    CallAt(c, R32(0x922730u), 0x006E5853);  // 006E584D call [0x00922730]
    c.esp = c.esp + 0xCu;  // 006E5853 add esp, 0x0C
    c.ecx = c.esp + 0x14u;  // 006E5856 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006E585A push ecx
loc_006E585B:
    Push(c, c.ecx);  // 006E585B push ecx
    c.eax = c.esp;  // 006E585C mov eax, esp
    Push(c, 0x6DF3E0u);  // 006E585E push 0x6DF3E0
    Push(c, 0x0u);  // 006E5863 push 0x00
    Push(c, 0x0u);  // 006E5865 push 0x00
    Push(c, 0x0u);  // 006E5867 push 0x00
    Push(c, 0x0u);  // 006E5869 push 0x00
    W32(c.eax, c.esi);  // 006E586B mov [eax], esi
    CallAt(c, 0x0045AAD0, 0x006E5872);  // 006E586D call 0x0045AAD0
    c.esp = c.esp + 0x1Cu;  // 006E5872 add esp, 0x1C
    c.edi = Pop(c);  // 006E5875 pop edi
    c.esi = Pop(c);  // 006E5876 pop esi
    return Ret(c);  // 006E5877 ret
loc_006E5878:
    c.eax = c.esp + 0x14u;  // 006E5878 lea eax, [esp+0x14]
    Push(c, c.eax);  // 006E587C push eax
    goto loc_006E585B;  // 006E587D jmp 0x006E585B
}

// BroLvl_mons1_WaitOnObjectLoop_6E8990 (006E8990): the texts event6_bridgePieces; calls Scr_WaitOnObject, ScriptString_FromText, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, Scr_Free; the script interface's 0x922568; a loop; an SEH frame
void BroLvl_mons1_WaitOnObjectLoop_6E8990(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006E8990 push 0xFFFFFFFF
    Push(c, 0x360C88u);  // 006E8992 push 0x360C88
    c.eax = R32(c.fs_base);  // 006E8997 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006E899D push eax
    W32(c.fs_base, c.esp);  // 006E899E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006E89A5 sub esp, 0x10
    c.eax = R32(0x921FDCu);  // 006E89A8 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x9F8u);  // 006E89AD mov ecx, [eax+0x9F8]
    Push(c, c.ebx);  // 006E89B3 push ebx
    Push(c, c.esi);  // 006E89B4 push esi
    Push(c, c.ecx);  // 006E89B5 push ecx
    CallAt(c, 0x0011E780, 0x006E89BB);  // 006E89B6 call 0x0011E780
    c.edx = R32(0x921FDCu);  // 006E89BB mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0xA50u);  // 006E89C1 mov eax, [edx+0xA50]
    Push(c, c.eax);  // 006E89C7 push eax
    CallAt(c, 0x0011E780, 0x006E89CD);  // 006E89C8 call 0x0011E780
    c.ebx = 0u;  // 006E89CD xor ebx, ebx
    c.esp = c.esp + 0x8u;  // 006E89CF add esp, 0x08
    W32(c.esp + 0xCu, c.ebx);  // 006E89D2 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006E89D6 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006E89DA mov [esp+0x14], ebx
    Push(c, 0x81AE0Cu);  // 006E89DE push 0x81AE0C
    c.ecx = c.esp + 0xCu;  // 006E89E3 lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.ebx);  // 006E89E7 mov [esp+0x24], ebx
    CallAt(c, 0x0011EB50, 0x006E89F0);  // 006E89EB call 0x0011EB50
    Push(c, c.ebx);  // 006E89F0 push ebx
    c.ecx = c.esp + 0x10u;  // 006E89F1 lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 006E89F5 push ecx
    c.eax = 0x2D36ED4Eu;  // 006E89F6 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006E89FB push eax
    c.edx = c.esp + 0x14u;  // 006E89FC lea edx, [esp+0x14]
    Push(c, c.edx);  // 006E8A00 push edx
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006E8A01 mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011F5D0, 0x006E8A0B);  // 006E8A06 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006E8A0B add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006E8A0E lea ecx, [esp+0x08]
    W8(c.esp + 0x20u, uint8_t((c.ebx & 0xFF)));  // 006E8A12 mov byte ptr [esp+0x20], bl
    CallAt(c, 0x0011D640, 0x006E8A1B);  // 006E8A16 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006E8A1B mov ecx, [esp+0x14]
    c.eax = 0u;  // 006E8A1F xor eax, eax
    c.esi = 0u;  // 006E8A21 xor esi, esi
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.ebx)) ? 1u : 0u);  // 006E8A25 setnle al
    if (c.eax == c.ebx) goto loc_006E8A71;  // 006E8A2A jz 0x006E8A71
    c.esp = c.esp;  // 006E8A2C lea esp, [esp]
loc_006E8A30:
    if (c.esi < c.ecx) {  // 006E8A32 jnb 0x006E8A3D
        c.eax = R32(c.esp + 0xCu);  // 006E8A34 mov eax, [esp+0x0C]
        c.eax = c.eax + c.esi * 4;  // 006E8A38 lea eax, [eax+esi*4]
        goto loc_006E8A55;  // 006E8A3B jmp 0x006E8A55
    }
    c.eax = c.esi + 0x1u;  // 006E8A3D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006E8A40 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006E8A43 push ecx
    Push(c, c.eax);  // 006E8A44 push eax
    c.ecx = c.esp + 0x14u;  // 006E8A45 lea ecx, [esp+0x14]
    CallAt(c, 0x00015A90, 0x006E8A4E);  // 006E8A49 call 0x00015A90
    c.edx = R32(c.esp + 0xCu);  // 006E8A4E mov edx, [esp+0x0C]
    c.eax = c.edx + c.esi * 4;  // 006E8A52 lea eax, [edx+esi*4]
loc_006E8A55:
    c.eax = R32(c.eax);  // 006E8A55 mov eax, [eax]
    Push(c, c.eax);  // 006E8A57 push eax
    CallAt(c, R32(0x922568u), 0x006E8A5E);  // 006E8A58 call [0x00922568]
    c.ecx = R32(c.esp + 0x18u);  // 006E8A5E mov ecx, [esp+0x18]
    c.esp = c.esp + 0x4u;  // 006E8A62 add esp, 0x04
    c.esi = c.esi + 1u;  // 006E8A65 inc esi
    c.eax = 0u;  // 006E8A66 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(c.ecx)) ? 1u : 0u);  // 006E8A6A setl al
    if (c.eax != c.ebx) goto loc_006E8A30;  // 006E8A6F jnz 0x006E8A30
loc_006E8A71:
    c.eax = R32(c.esp + 0xCu);  // 006E8A71 mov eax, [esp+0x0C]
    c.esi = Pop(c);  // 006E8A75 pop esi
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006E8A78 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    c.ebx = Pop(c);  // 006E8A80 pop ebx
    if (ua != ub) {  // 006E8A81 jz 0x006E8A8C
        Push(c, c.eax);  // 006E8A83 push eax
        CallAt(c, 0x002F5E10, 0x006E8A89);  // 006E8A84 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006E8A89 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x10u);  // 006E8A8C mov ecx, [esp+0x10]
    W32(c.fs_base, c.ecx);  // 006E8A90 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x1Cu;  // 006E8A97 add esp, 0x1C
    return Ret(c);  // 006E8A9A ret
}

// BroLvl_mons1_JeepCrashFlash_RunOnLoop_6EB7B0 (006EB7B0): the texts jeep crash, fire, m1_fire_world_flash; calls ScriptString_FromRep, Scr_EndOnString, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_FromText, ScriptString_Release; the script interface's 0x922220, 0x92269C, 0x9221DC; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_mons1_JeepCrashFlash_RunOnLoop_6EB7B0(X86Context& c) {
    uint32_t ua = 0;
    Push(c, 0xFFFFFFFFu);  // 006EB7B0 push 0xFFFFFFFF
    Push(c, 0x360ECDu);  // 006EB7B2 push 0x360ECD
    c.eax = R32(c.fs_base);  // 006EB7B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EB7BD push eax
    W32(c.fs_base, c.esp);  // 006EB7BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 006EB7C5 sub esp, 0x08
    Push(c, c.esi);  // 006EB7C8 push esi
    Push(c, c.edi);  // 006EB7C9 push edi
    Push(c, 0x0u);  // 006EB7CA push 0x00
    c.ecx = c.esp + 0xCu;  // 006EB7CC lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D5D0, 0x006EB7D5);  // 006EB7D0 call 0x0011D5D0
    c.eax = R32(0x921FDCu);  // 006EB7D5 mov eax, [0x00921FDC]
    ua = c.eax;
    W32(c.esp + 0x18u, 0x0u);  // 006EB7DC mov dword ptr [esp+0x18], 0x00
    if (ua != 0) {  // 006EB7E4 jz 0x006EB7EB
        c.eax = c.eax + 0x4u;  // 006EB7E6 add eax, 0x04
        goto loc_006EB7ED;  // 006EB7E9 jmp 0x006EB7ED
    }
    c.eax = 0u;  // 006EB7EB xor eax, eax
loc_006EB7ED:
    c.eax = R32(c.eax);  // 006EB7ED mov eax, [eax]
    Push(c, 0x812CA0u);  // 006EB7EF push 0x812CA0
    Push(c, c.ecx);  // 006EB7F4 push ecx
    c.ecx = c.esp;  // 006EB7F5 mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006EB7F7 mov [esp+0x14], esp
    W32(c.ecx, c.eax);  // 006EB7FB mov [ecx], eax
    CallAt(c, 0x0011D930, 0x006EB802);  // 006EB7FD call 0x0011D930
    c.esi = R32(c.esp + 0x28u);  // 006EB802 mov esi, [esp+0x28]
    c.edi = 0x54E3B2B6u;  // 006EB806 mov edi, 0x54E3B2B6
loc_006EB80B:
    c.esp = c.esp + 0x8u;  // 006EB80B add esp, 0x08
    c.edi = c.edi;  // 006EB80E mov edi, edi
loc_006EB810:
    c.ecx = c.esp + 0x8u;  // 006EB810 lea ecx, [esp+0x08]
    Push(c, c.ecx);  // 006EB814 push ecx
    Push(c, c.edi);  // 006EB815 push edi
    Push(c, c.ecx);  // 006EB816 push ecx
    c.eax = c.esp;  // 006EB817 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006EB819 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006EB81D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006EB824);  // 006EB81F call 0x004B14F0
    c.eax = R32(c.esp + 0x14u);  // 006EB824 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 006EB828 add esp, 0x0C
    if (c.eax == 0) goto loc_006EB810;  // 006EB82D jz 0x006EB810
    c.edx = c.esp + 0x8u;  // 006EB82F lea edx, [esp+0x08]
    Push(c, 0x82C09Cu);  // 006EB833 push 0x82C09C
    Push(c, c.edx);  // 006EB838 push edx
    CallAt(c, 0x0011D7C0, 0x006EB83E);  // 006EB839 call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006EB83E add esp, 0x08
    if ((c.eax & 0xFF) == 0) goto loc_006EB810;  // 006EB843 jz 0x006EB810
    Push(c, c.esi);  // 006EB845 push esi
    CallAt(c, R32(0x922220u), 0x006EB84C);  // 006EB846 call [0x00922220]
    c.esp = c.esp + 0x4u;  // 006EB84C add esp, 0x04
    if (c.eax != 0) {  // 006EB851 jz 0x006EB861
        Push(c, 0x3F800000u);  // 006EB853 push 0x3F800000
        Push(c, c.esi);  // 006EB858 push esi
        CallAt(c, R32(0x92269Cu), 0x006EB85F);  // 006EB859 call [0x0092269C]
        goto loc_006EB80B;  // 006EB85F jmp 0x006EB80B
    }
    Push(c, 0x80E364u);  // 006EB861 push 0x80E364
    c.ecx = c.esp + 0x24u;  // 006EB866 lea ecx, [esp+0x24]
    CallAt(c, 0x0011EB50, 0x006EB86F);  // 006EB86A call 0x0011EB50
    Push(c, 0x0u);  // 006EB86F push 0x00
    Push(c, 0x0u);  // 006EB871 push 0x00
    Push(c, 0x0u);  // 006EB873 push 0x00
    c.eax = c.esp + 0x2Cu;  // 006EB875 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006EB879 push eax
    Push(c, c.esi);  // 006EB87A push esi
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006EB87B mov byte ptr [esp+0x2C], 0x01
    CallAt(c, R32(0x9221DCu), 0x006EB886);  // 006EB880 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006EB886 add esp, 0x14
    c.ecx = c.esp + 0x20u;  // 006EB889 lea ecx, [esp+0x20]
    W8(c.esp + 0x18u, uint8_t(0x0u));  // 006EB88D mov byte ptr [esp+0x18], 0x00
    CallAt(c, 0x0011D640, 0x006EB897);  // 006EB892 call 0x0011D640
    goto loc_006EB810;  // 006EB897 jmp 0x006EB810
}

// BroLvl_mons1_WaitTill_6F73A0 (006F73A0): the texts MON_E03L02_HAW_LookOut; calls ScriptString_FromText, ScrIface_Jump9E8, ScriptKeyTable_GetArray, DynArray_Resize, ScriptString_Release, Scr_WaitTill; the script interface's 0x92220C; an SEH frame
void BroLvl_mons1_WaitTill_6F73A0(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F73A0 push 0xFFFFFFFF
    Push(c, 0x361BABu);  // 006F73A2 push 0x361BAB
    c.eax = R32(c.fs_base);  // 006F73A7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F73AD push eax
    W32(c.fs_base, c.esp);  // 006F73AE mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006F73B5 push ecx
    Push(c, c.esi);  // 006F73B6 push esi
    Push(c, 0x81B6B8u);  // 006F73B7 push 0x81B6B8
    c.ecx = c.esp + 0x8u;  // 006F73BC lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006F73C5);  // 006F73C0 call 0x0011EB50
    c.eax = R32(0x921FDCu);  // 006F73C5 mov eax, [0x00921FDC]
    c.eax = R32(c.eax + 0x9CCu);  // 006F73CA mov eax, [eax+0x9CC]
    Push(c, c.eax);  // 006F73D0 push eax
    W32(c.esp + 0x14u, 0x0u);  // 006F73D1 mov dword ptr [esp+0x14], 0x00
    CallAt(c, 0x0011DB20, 0x006F73DE);  // 006F73D9 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F73DE add esp, 0x04
    if (c.eax == 0) {  // 006F73E3 jnz 0x006F73EA
        c.eax = 0x922E94u;  // 006F73E5 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F73EA push 0x2D315AF3
    c.ecx = c.eax;  // 006F73EF mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F73F6);  // 006F73F1 call 0x0045CD50
    c.esi = c.eax;  // 006F73F6 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006F73FC jnbe 0x006F7409
        Push(c, 0x5u);  // 006F73FE push 0x05
        Push(c, 0x2u);  // 006F7400 push 0x02
        c.ecx = c.esi;  // 006F7402 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F7409);  // 006F7404 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F7409 mov eax, [esi]
    Push(c, 0x0u);  // 006F740B push 0x00
    c.eax = c.eax + 0x4u;  // 006F740D add eax, 0x04
    c.eax = R32(c.eax);  // 006F7410 mov eax, [eax]
    Push(c, 0xF7458E42u);  // 006F7412 push 0xF7458E42
    c.ecx = c.esp + 0xCu;  // 006F7417 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006F741B push ecx
    Push(c, c.eax);  // 006F741C push eax
    CallAt(c, R32(0x92220Cu), 0x006F7423);  // 006F741D call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006F7423 add esp, 0x10
    c.ecx = c.esp + 0x4u;  // 006F7426 lea ecx, [esp+0x04]
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 006F742A mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F7437);  // 006F7432 call 0x0011D640
    c.edx = R32(0x921FDCu);  // 006F7437 mov edx, [0x00921FDC]
    c.eax = 0xF7458E42u;  // 006F743D mov eax, 0xF7458E42
    Push(c, c.eax);  // 006F7442 push eax
    c.eax = R32(c.edx + 0x9CCu);  // 006F7443 mov eax, [edx+0x9CC]
    Push(c, c.eax);  // 006F7449 push eax
    CallAt(c, 0x0011DB20, 0x006F744F);  // 006F744A call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006F744F add esp, 0x04
    if (c.eax == 0) {  // 006F7454 jnz 0x006F745B
        c.eax = 0x922E94u;  // 006F7456 mov eax, 0x922E94
    }
    Push(c, 0x2D315AF3u);  // 006F745B push 0x2D315AF3
    c.ecx = c.eax;  // 006F7460 mov ecx, eax
    CallAt(c, 0x0045CD50, 0x006F7467);  // 006F7462 call 0x0045CD50
    c.esi = c.eax;  // 006F7467 mov esi, eax
    if (R32(c.esi + 0x8u) <= 0x1u) {  // 006F746D jnbe 0x006F747A
        Push(c, 0x5u);  // 006F746F push 0x05
        Push(c, 0x2u);  // 006F7471 push 0x02
        c.ecx = c.esi;  // 006F7473 mov ecx, esi
        CallAt(c, 0x00015A90, 0x006F747A);  // 006F7475 call 0x00015A90
    }
    c.eax = R32(c.esi);  // 006F747A mov eax, [esi]
    Push(c, c.ecx);  // 006F747C push ecx
    c.eax = c.eax + 0x4u;  // 006F747D add eax, 0x04
    c.eax = R32(c.eax);  // 006F7480 mov eax, [eax]
    c.ecx = c.esp;  // 006F7482 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 006F7484 mov [esp+0x0C], esp
    W32(c.ecx, c.eax);  // 006F7488 mov [ecx], eax
    CallAt(c, 0x0011E570, 0x006F748F);  // 006F748A call 0x0011E570
    c.ecx = R32(c.esp + 0x10u);  // 006F748F mov ecx, [esp+0x10]
    c.esp = c.esp + 0x8u;  // 006F7493 add esp, 0x08
    W32(c.fs_base, c.ecx);  // 006F7496 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 006F749D pop esi
    c.esp = c.esp + 0x10u;  // 006F749E add esp, 0x10
    return Ret(c);  // 006F74A1 ret
}

// BroLvl_mons1_WaitTillLoop_70F379 (0070F379): a piece of FUN_0070f2c0 (+0xB9); calls HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, Scr_WaitTill; the script interface's 0x922AC0, 0x922AB8, 0x9224C0; a loop; no return of its own (runs on or jumps on)
void BroLvl_mons1_WaitTillLoop_70F379(X86Context& c) {
    c.esp = c.esp;  // 0070F379 lea esp, [esp]
loc_0070F380:
    c.ecx = R32(0x921FDCu);  // 0070F380 mov ecx, [0x00921FDC]
    c.edx = c.esp + 0x14u;  // 0070F386 lea edx, [esp+0x14]
    Push(c, c.edx);  // 0070F38A push edx
    c.ecx = c.ecx + 0x19Cu;  // 0070F38B add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x0070F396);  // 0070F391 call 0x004641E0
    c.edi = c.eax;  // 0070F396 mov edi, eax
    c.eax = c.esp + 0x18u;  // 0070F398 lea eax, [esp+0x18]
    Push(c, c.eax);  // 0070F39C push eax
    c.ecx = c.esp + 0x14u;  // 0070F39D lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0070F3A1 push ecx
    c.ecx = c.edi;  // 0070F3A2 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x0070F3A9);  // 0070F3A4 call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 0070F3A9 mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 0070F3AC mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 0070F3B2 jnz 0x0070F3DB
        c.edx = c.esp + 0x20u;  // 0070F3B4 lea edx, [esp+0x20]
        Push(c, c.edx);  // 0070F3B8 push edx
        c.eax = c.esp + 0x2Cu;  // 0070F3B9 lea eax, [esp+0x2C]
        Push(c, c.eax);  // 0070F3BD push eax
        c.ecx = c.edi;  // 0070F3BE mov ecx, edi
        W32(c.esp + 0x28u, 0x5E5A79B1u);  // 0070F3C0 mov dword ptr [esp+0x28], 0x5E5A79B1
        W32(c.esp + 0x2Cu, 0x0u);  // 0070F3C8 mov dword ptr [esp+0x2C], 0x00
        CallAt(c, 0x004608A0, 0x0070F3D5);  // 0070F3D0 call 0x004608A0
        c.eax = R32(c.eax);  // 0070F3D5 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 0070F3D7 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 0070F3DB mov edi, [eax+0x0C]
    c.ecx = c.esp + 0x48u;  // 0070F3DE lea ecx, [esp+0x48]
    Push(c, c.esi);  // 0070F3E2 push esi
    Push(c, c.ecx);  // 0070F3E3 push ecx
    CallAt(c, R32(0x922AC0u), 0x0070F3EA);  // 0070F3E4 call [0x00922AC0]
    c.edx = R32(c.eax);  // 0070F3EA mov edx, [eax]
    W32(c.esp + 0x38u, c.edx);  // 0070F3EC mov [esp+0x38], edx
    c.ecx = R32(c.eax + 0x4u);  // 0070F3F0 mov ecx, [eax+0x04]
    W32(c.esp + 0x3Cu, c.ecx);  // 0070F3F3 mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x8u);  // 0070F3F7 mov edx, [eax+0x08]
    c.eax = c.esp + 0x5Cu;  // 0070F3FA lea eax, [esp+0x5C]
    Push(c, c.esi);  // 0070F3FE push esi
    Push(c, c.eax);  // 0070F3FF push eax
    W32(c.esp + 0x48u, c.edx);  // 0070F400 mov [esp+0x48], edx
    CallAt(c, R32(0x922AB8u), 0x0070F40A);  // 0070F404 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 0070F40A mov ecx, [eax]
    W32(c.esp + 0x4Cu, c.ecx);  // 0070F40C mov [esp+0x4C], ecx
    c.edx = R32(c.eax + 0x4u);  // 0070F410 mov edx, [eax+0x04]
    Push(c, c.edi);  // 0070F413 push edi
    W32(c.esp + 0x54u, c.edx);  // 0070F414 mov [esp+0x54], edx
    c.eax = R32(c.eax + 0x8u);  // 0070F418 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x44u;  // 0070F41B lea ecx, [esp+0x44]
    Push(c, c.ecx);  // 0070F41F push ecx
    c.edx = c.esp + 0x54u;  // 0070F420 lea edx, [esp+0x54]
    Push(c, c.edx);  // 0070F424 push edx
    Push(c, 0x54E3B2B6u);  // 0070F425 push 0x54E3B2B6
    Push(c, c.ebx);  // 0070F42A push ebx
    W32(c.esp + 0x68u, c.eax);  // 0070F42B mov [esp+0x68], eax
    CallAt(c, R32(0x9224C0u), 0x0070F435);  // 0070F42F call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 0070F435 add esp, 0x24
    c.eax = 0x54E3B2B6u;  // 0070F438 mov eax, 0x54E3B2B6
    Push(c, c.eax);  // 0070F43D push eax
    Push(c, c.ecx);  // 0070F43E push ecx
    c.eax = c.esp;  // 0070F43F mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 0070F441 mov [esp+0x24], esp
    W32(c.eax, c.ebx);  // 0070F445 mov [eax], ebx
    CallAt(c, 0x0011E570, 0x0070F44C);  // 0070F447 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 0070F44C add esp, 0x08
    goto loc_0070F380;  // 0070F44F jmp 0x0070F380
}

// BroLvl_mons1_StukaBombDrops_Wait_723170 (00723170): the texts bomb drop1, bomb drop2; calls Scr_Wait, Scr_HashName, Scr_StartThread_ent_i_PROLOGUE; the script interface's 0x9221A4
void BroLvl_mons1_StukaBombDrops_Wait_723170(X86Context& c) {
    Push(c, c.ecx);  // 00723170 push ecx
    Push(c, c.esi);  // 00723171 push esi
    Push(c, 0x41080000u);  // 00723172 push 0x41080000
    CallAt(c, 0x0011E4F0, 0x0072317C);  // 00723177 call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 0072317C mov eax, [0x00921FDC]
    c.esp = c.esp + 0x4u;  // 00723181 add esp, 0x04
    if (c.eax != 0) {  // 00723186 jz 0x0072318D
        c.esi = c.eax + 0x4u;  // 00723188 lea esi, [eax+0x04]
        goto loc_0072318F;  // 0072318B jmp 0x0072318F
    }
    c.esi = 0u;  // 0072318D xor esi, esi
loc_0072318F:
    c.eax = c.esp + 0x4u;  // 0072318F lea eax, [esp+0x04]
    Push(c, 0x819A98u);  // 00723193 push 0x819A98
    Push(c, c.eax);  // 00723198 push eax
    CallAt(c, 0x0011D890, 0x0072319E);  // 00723199 call 0x0011D890
    c.eax = R32(c.eax);  // 0072319E mov eax, [eax]
    c.ecx = R32(c.esi);  // 007231A0 mov ecx, [esi]
    Push(c, c.eax);  // 007231A2 push eax
    Push(c, c.ecx);  // 007231A3 push ecx
    CallAt(c, R32(0x9221A4u), 0x007231AA);  // 007231A4 call [0x009221A4]
    Push(c, 0x3F800000u);  // 007231AA push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x007231B4);  // 007231AF call 0x0011E4F0
    c.eax = R32(0x921FDCu);  // 007231B4 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x14u;  // 007231B9 add esp, 0x14
    if (c.eax != 0) {  // 007231BE jz 0x007231C5
        c.esi = c.eax + 0x4u;  // 007231C0 lea esi, [eax+0x04]
        goto loc_007231C7;  // 007231C3 jmp 0x007231C7
    }
    c.esi = 0u;  // 007231C5 xor esi, esi
loc_007231C7:
    c.ecx = c.esp + 0x4u;  // 007231C7 lea ecx, [esp+0x04]
    Push(c, 0x81B6ACu);  // 007231CB push 0x81B6AC
    Push(c, c.ecx);  // 007231D0 push ecx
    CallAt(c, 0x0011D890, 0x007231D6);  // 007231D1 call 0x0011D890
    c.eax = R32(c.eax);  // 007231D6 mov eax, [eax]
    c.ecx = R32(c.esi);  // 007231D8 mov ecx, [esi]
    Push(c, c.eax);  // 007231DA push eax
    Push(c, c.ecx);  // 007231DB push ecx
    CallAt(c, R32(0x9221A4u), 0x007231E2);  // 007231DC call [0x009221A4]
    Push(c, 0x3F400000u);  // 007231E2 push 0x3F400000
    CallAt(c, 0x0011E4F0, 0x007231EC);  // 007231E7 call 0x0011E4F0
    c.esp = c.esp + 0x14u;  // 007231EC add esp, 0x14
    c.edx = c.esp + 0x4u;  // 007231EF lea edx, [esp+0x04]
    Push(c, c.edx);  // 007231F3 push edx
    Push(c, c.ecx);  // 007231F4 push ecx
    c.ecx = R32(0x921FDCu);  // 007231F5 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 007231FB mov edx, [ecx+0x9CC]
    c.eax = c.esp;  // 00723201 mov eax, esp
    Push(c, 0x720B00u);  // 00723203 push 0x720B00
    Push(c, 0x0u);  // 00723208 push 0x00
    Push(c, 0x0u);  // 0072320A push 0x00
    Push(c, 0x0u);  // 0072320C push 0x00
    Push(c, 0x0u);  // 0072320E push 0x00
    W32(c.esp + 0x20u, 0x5u);  // 00723210 mov dword ptr [esp+0x20], 0x05
    W32(c.eax, c.edx);  // 00723218 mov [eax], edx
    CallAt(c, 0x0045A680, 0x0072321F);  // 0072321A call 0x0045A680
    Push(c, 0x40000000u);  // 0072321F push 0x40000000
    CallAt(c, 0x0011E4F0, 0x00723229);  // 00723224 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00723229 add esp, 0x20
    c.eax = c.esp + 0x4u;  // 0072322C lea eax, [esp+0x04]
    Push(c, c.eax);  // 00723230 push eax
    Push(c, c.ecx);  // 00723231 push ecx
    c.ecx = R32(0x921FDCu);  // 00723232 mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0x9CCu);  // 00723238 mov edx, [ecx+0x9CC]
    c.eax = c.esp;  // 0072323E mov eax, esp
    Push(c, 0x720B00u);  // 00723240 push 0x720B00
    Push(c, 0x0u);  // 00723245 push 0x00
    Push(c, 0x0u);  // 00723247 push 0x00
    Push(c, 0x0u);  // 00723249 push 0x00
    Push(c, 0x0u);  // 0072324B push 0x00
    W32(c.esp + 0x20u, 0x4u);  // 0072324D mov dword ptr [esp+0x20], 0x04
    W32(c.eax, c.edx);  // 00723255 mov [eax], edx
    CallAt(c, 0x0045A680, 0x0072325C);  // 00723257 call 0x0045A680
    Push(c, 0x40A00000u);  // 0072325C push 0x40A00000
    CallAt(c, 0x0011E4F0, 0x00723266);  // 00723261 call 0x0011E4F0
    c.esp = c.esp + 0x20u;  // 00723266 add esp, 0x20
    c.esi = Pop(c);  // 00723269 pop esi
    c.ecx = Pop(c);  // 0072326A pop ecx
    return Ret(c);  // 0072326B ret
}

// BroLvl_mons1_WaitNotify_729200 (00729200): the texts event9_setup, trigger; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, BroLvl_mons1_RemoveAndStartThread; the script interface's 0x9221C4, 0x9224A8, 0x922928, 0x92216C; an SEH frame
void BroLvl_mons1_WaitNotify_729200(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00729200 push 0xFFFFFFFF
    Push(c, 0x364275u);  // 00729202 push 0x364275
    c.eax = R32(c.fs_base);  // 00729207 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0072920D push eax
    W32(c.fs_base, c.esp);  // 0072920E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00729215 push ecx
    Push(c, c.esi);  // 00729216 push esi
    Push(c, 0x81D160u);  // 00729217 push 0x81D160
    c.ecx = c.esp + 0x8u;  // 0072921C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00729225);  // 00729220 call 0x0011EB50
    Push(c, 0x0u);  // 00729225 push 0x00
    Push(c, 0x0u);  // 00729227 push 0x00
    Push(c, 0x0u);  // 00729229 push 0x00
    c.eax = c.esp + 0x10u;  // 0072922B lea eax, [esp+0x10]
    Push(c, 0xD786B4Cu);  // 0072922F push 0xD786B4C
    Push(c, c.eax);  // 00729234 push eax
    W32(c.esp + 0x24u, 0x0u);  // 00729235 mov dword ptr [esp+0x24], 0x00
    CallAt(c, R32(0x9221C4u), 0x00729243);  // 0072923D call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 00729243 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 00729246 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 0072924A mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 0072924C mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00729259);  // 00729254 call 0x0011D640
    Push(c, 0x83AA58u);  // 00729259 push 0x83AA58
    Push(c, c.ecx);  // 0072925E push ecx
    c.eax = c.esp;  // 0072925F mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00729261 mov [esp+0x0C], esp
    W32(c.eax, c.esi);  // 00729265 mov [eax], esi
    CallAt(c, 0x0011E750, 0x0072926C);  // 00729267 call 0x0011E750
    c.ecx = R32(0x921FDCu);  // 0072926C mov ecx, [0x00921FDC]
    c.edx = R32(c.ecx + 0xA54u);  // 00729272 mov edx, [ecx+0xA54]
    Push(c, c.edx);  // 00729278 push edx
    CallAt(c, R32(0x9224A8u), 0x0072927F);  // 00729279 call [0x009224A8]
    c.esp = c.esp + 0xCu;  // 0072927F add esp, 0x0C
    CallAt(c, 0x006F9200, 0x00729287);  // 00729282 call 0x006F9200
    c.eax = R32(0x921FDCu);  // 00729287 mov eax, [0x00921FDC]
    if (c.eax != 0) {  // 0072928E jz 0x00729295
        c.eax = c.eax + 0x4u;  // 00729290 add eax, 0x04
        goto loc_00729297;  // 00729293 jmp 0x00729297
    }
    c.eax = 0u;  // 00729295 xor eax, eax
loc_00729297:
    c.esi = R32(c.eax);  // 00729297 mov esi, [eax]
    Push(c, 0xCu);  // 00729299 push 0x0C
    CallAt(c, R32(0x922928u), 0x007292A1);  // 0072929B call [0x00922928]
    c.esp = c.esp + 0x4u;  // 007292A1 add esp, 0x04
    if (c.eax != 0) {  // 007292A6 jz 0x007292BA
        W32(c.eax, 0x7F5BA0u);  // 007292A8 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x728820u);  // 007292AE mov dword ptr [eax+0x04], 0x728820
        W32(c.eax + 0x8u, c.esi);  // 007292B5 mov [eax+0x08], esi
        goto loc_007292BC;  // 007292B8 jmp 0x007292BC
    }
    c.eax = 0u;  // 007292BA xor eax, eax
loc_007292BC:
    Push(c, 0x0u);  // 007292BC push 0x00
    Push(c, c.eax);  // 007292BE push eax
    Push(c, c.esi);  // 007292BF push esi
    Push(c, 0x0u);  // 007292C0 push 0x00
    Push(c, 0x0u);  // 007292C2 push 0x00
    Push(c, 0x0u);  // 007292C4 push 0x00
    CallAt(c, R32(0x92216Cu), 0x007292CC);  // 007292C6 call [0x0092216C]
    c.ecx = R32(c.esp + 0x20u);  // 007292CC mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 007292D0 add esp, 0x18
    W32(c.fs_base, c.ecx);  // 007292D3 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007292DA pop esi
    c.esp = c.esp + 0x10u;  // 007292DB add esp, 0x10
    return Ret(c);  // 007292DE ret
}

// BroLvl_mons1_RunOn_736A00 (00736A00): calls ScriptString_Copy, BroLvl_mons1_SpawnVehicleByType, ScriptString_Release; an SEH frame
void BroLvl_mons1_RunOn_736A00(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00736A00 push 0xFFFFFFFF
    Push(c, 0x364F41u);  // 00736A02 push 0x364F41
    c.eax = R32(c.fs_base);  // 00736A07 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 00736A0D push eax
    W32(c.fs_base, c.esp);  // 00736A0E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00736A15 push ecx
    Push(c, 0x0u);  // 00736A16 push 0x00
    Push(c, c.ecx);  // 00736A18 push ecx
    c.eax = c.esp + 0x3Cu;  // 00736A19 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00736A1D mov ecx, esp
    W32(c.esp + 0x8u, c.esp);  // 00736A1F mov [esp+0x08], esp
    Push(c, c.eax);  // 00736A23 push eax
    W32(c.esp + 0x18u, 0x3u);  // 00736A24 mov dword ptr [esp+0x18], 0x03
    CallAt(c, 0x0011D5E0, 0x00736A31);  // 00736A2C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00736A31 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00736A35 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00736A39 push ecx
    Push(c, c.edx);  // 00736A3A push edx
    Push(c, c.ecx);  // 00736A3B push ecx
    c.eax = c.esp + 0x3Cu;  // 00736A3C lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00736A40 mov ecx, esp
    W32(c.esp + 0x44u, c.esp);  // 00736A42 mov [esp+0x44], esp
    Push(c, c.eax);  // 00736A46 push eax
    W8(c.esp + 0x24u, uint8_t(0x4u));  // 00736A47 mov byte ptr [esp+0x24], 0x04
    CallAt(c, 0x0011D5E0, 0x00736A51);  // 00736A4C call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 00736A51 mov ecx, [esp+0x38]
    c.edx = R32(c.esp + 0x34u);  // 00736A55 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00736A59 push ecx
    Push(c, c.edx);  // 00736A5A push edx
    Push(c, c.ecx);  // 00736A5B push ecx
    c.eax = c.esp + 0x3Cu;  // 00736A5C lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 00736A60 mov ecx, esp
    W32(c.esp + 0x4Cu, c.esp);  // 00736A62 mov [esp+0x4C], esp
    Push(c, c.eax);  // 00736A66 push eax
    W8(c.esp + 0x30u, uint8_t(0x5u));  // 00736A67 mov byte ptr [esp+0x30], 0x05
    CallAt(c, 0x0011D5E0, 0x00736A71);  // 00736A6C call 0x0011D5E0
    Push(c, c.ecx);  // 00736A71 push ecx
    c.edx = c.esp + 0x3Cu;  // 00736A72 lea edx, [esp+0x3C]
    c.ecx = c.esp;  // 00736A76 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 00736A78 mov [esp+0x48], esp
    Push(c, c.edx);  // 00736A7C push edx
    W8(c.esp + 0x34u, uint8_t(0x6u));  // 00736A7D mov byte ptr [esp+0x34], 0x06
    CallAt(c, 0x0011D5E0, 0x00736A87);  // 00736A82 call 0x0011D5E0
    Push(c, c.ecx);  // 00736A87 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 00736A88 mov ecx, [esp+0x3C]
    c.eax = c.esp;  // 00736A8C mov eax, esp
    W32(c.esp + 0x58u, c.esp);  // 00736A8E mov [esp+0x58], esp
    W32(c.eax, c.ecx);  // 00736A92 mov [eax], ecx
    W8(c.esp + 0x34u, uint8_t(0x3u));  // 00736A94 mov byte ptr [esp+0x34], 0x03
    CallAt(c, 0x00735920, 0x00736A9E);  // 00736A99 call 0x00735920
    c.esp = c.esp + 0x28u;  // 00736A9E add esp, 0x28
    c.ecx = c.esp + 0x18u;  // 00736AA1 lea ecx, [esp+0x18]
    W8(c.esp + 0xCu, uint8_t(0x2u));  // 00736AA5 mov byte ptr [esp+0x0C], 0x02
    CallAt(c, 0x0011D640, 0x00736AAF);  // 00736AAA call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 00736AAF lea ecx, [esp+0x1C]
    W8(c.esp + 0xCu, uint8_t(0x1u));  // 00736AB3 mov byte ptr [esp+0x0C], 0x01
    CallAt(c, 0x0011D640, 0x00736ABD);  // 00736AB8 call 0x0011D640
    c.ecx = c.esp + 0x28u;  // 00736ABD lea ecx, [esp+0x28]
    W8(c.esp + 0xCu, uint8_t(0x0u));  // 00736AC1 mov byte ptr [esp+0x0C], 0x00
    CallAt(c, 0x0011D640, 0x00736ACB);  // 00736AC6 call 0x0011D640
    c.ecx = c.esp + 0x34u;  // 00736ACB lea ecx, [esp+0x34]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 00736ACF mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00736ADC);  // 00736AD7 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00736ADC mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 00736AE0 mov fs:[0x00000000], ecx
    c.esp = c.esp + 0x10u;  // 00736AE7 add esp, 0x10
    return Ret(c);  // 00736AEA ret
}

// BroLvl_mons1_PlayBg2_WaitOnObject_738170 (00738170): a piece of BroLvl_mons1_PlayBg2 (+0x3B0); calls Scr_StartThread_ent_i_PROLOGUE, Scr_AddThreadImport, Scr_WaitOnObject, Scr_StartThread_ent_b_PROLOGUE; the script interface's 0x9224A4
void BroLvl_mons1_PlayBg2_WaitOnObject_738170(X86Context& c) {
    c.eax = R32(0x921FDCu);  // 00738170 mov eax, [0x00921FDC]
    c.esp = c.esp - 0x8u;  // 00738175 sub esp, 0x08
    if (c.eax != 0) {  // 0073817A jz 0x00738181
        c.ecx = c.eax + 0x4u;  // 0073817C lea ecx, [eax+0x04]
        goto loc_00738183;  // 0073817F jmp 0x00738183
    }
    c.ecx = 0u;  // 00738181 xor ecx, ecx
loc_00738183:
    c.eax = c.esp + 0x4u;  // 00738183 lea eax, [esp+0x04]
    Push(c, c.eax);  // 00738187 push eax
    Push(c, c.ecx);  // 00738188 push ecx
    c.ecx = R32(c.ecx);  // 00738189 mov ecx, [ecx]
    c.eax = c.esp;  // 0073818B mov eax, esp
    Push(c, 0x6FA2B0u);  // 0073818D push 0x6FA2B0
    Push(c, 0x0u);  // 00738192 push 0x00
    Push(c, 0x0u);  // 00738194 push 0x00
    Push(c, 0x0u);  // 00738196 push 0x00
    Push(c, 0x0u);  // 00738198 push 0x00
    W32(c.esp + 0x20u, 0x1u);  // 0073819A mov dword ptr [esp+0x20], 0x01
    W32(c.eax, c.ecx);  // 007381A2 mov [eax], ecx
    CallAt(c, 0x0045A680, 0x007381A9);  // 007381A4 call 0x0045A680
    c.eax = R32(0x921FDCu);  // 007381A9 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x1Cu;  // 007381AE add esp, 0x1C
    if (c.eax != 0) {  // 007381B3 jz 0x007381BA
        c.ecx = c.eax + 0x4u;  // 007381B5 lea ecx, [eax+0x04]
        goto loc_007381BC;  // 007381B8 jmp 0x007381BC
    }
    c.ecx = 0u;  // 007381BA xor ecx, ecx
loc_007381BC:
    c.edx = R32(c.ecx);  // 007381BC mov edx, [ecx]
    Push(c, c.ecx);  // 007381BE push ecx
    c.eax = c.esp;  // 007381BF mov eax, esp
    Push(c, 0x6DA210u);  // 007381C1 push 0x6DA210
    Push(c, 0x0u);  // 007381C6 push 0x00
    Push(c, 0x0u);  // 007381C8 push 0x00
    Push(c, 0x0u);  // 007381CA push 0x00
    Push(c, 0x0u);  // 007381CC push 0x00
    W32(c.eax, c.edx);  // 007381CE mov [eax], edx
    CallAt(c, 0x0011A910, 0x007381D5);  // 007381D0 call 0x0011A910
    c.eax = R32(0x921FDCu);  // 007381D5 mov eax, [0x00921FDC]
    c.ecx = R32(c.eax + 0x844u);  // 007381DA mov ecx, [eax+0x844]
    Push(c, c.ecx);  // 007381E0 push ecx
    CallAt(c, 0x0011E780, 0x007381E6);  // 007381E1 call 0x0011E780
    c.edx = R32(0x921FDCu);  // 007381E6 mov edx, [0x00921FDC]
    c.eax = R32(c.edx + 0x9E4u);  // 007381EC mov eax, [edx+0x9E4]
    Push(c, 0x0u);  // 007381F2 push 0x00
    Push(c, c.eax);  // 007381F4 push eax
    CallAt(c, R32(0x9224A4u), 0x007381FB);  // 007381F5 call [0x009224A4]
    c.eax = R32(0x921FDCu);  // 007381FB mov eax, [0x00921FDC]
    W8(c.eax + 0x260u, uint8_t(0x0u));  // 00738200 mov byte ptr [eax+0x260], 0x00
    c.eax = R32(0x921FDCu);  // 00738207 mov eax, [0x00921FDC]
    c.esp = c.esp + 0x24u;  // 0073820C add esp, 0x24
    if (c.eax != 0) {  // 00738211 jz 0x00738218
        c.ecx = c.eax + 0x4u;  // 00738213 lea ecx, [eax+0x04]
        goto loc_0073821A;  // 00738216 jmp 0x0073821A
    }
    c.ecx = 0u;  // 00738218 xor ecx, ecx
loc_0073821A:
    c.edx = c.esp + 0x3u;  // 0073821A lea edx, [esp+0x03]
    Push(c, c.edx);  // 0073821E push edx
    Push(c, c.ecx);  // 0073821F push ecx
    c.ecx = R32(c.ecx);  // 00738220 mov ecx, [ecx]
    c.eax = c.esp;  // 00738222 mov eax, esp
    Push(c, 0x737DC0u);  // 00738224 push 0x737DC0
    Push(c, 0x0u);  // 00738229 push 0x00
    Push(c, 0x0u);  // 0073822B push 0x00
    Push(c, 0x0u);  // 0073822D push 0x00
    Push(c, 0x0u);  // 0073822F push 0x00
    W8(c.esp + 0x1Fu, uint8_t(0x1u));  // 00738231 mov byte ptr [esp+0x1F], 0x01
    W32(c.eax, c.ecx);  // 00738236 mov [eax], ecx
    CallAt(c, 0x0045B810, 0x0073823D);  // 00738238 call 0x0045B810
    c.esp = c.esp + 0x24u;  // 0073823D add esp, 0x24
    return Ret(c);  // 00738240 ret
}

// BroLvl_mons1_RunOn_6F2F10 (006F2F10): calls DynArray_Resize, ScriptString_Copy, PtrVector_Assign_PROLOGUE_45C270, BroScr_AnimReachEnt, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_oran_RunOn_473790, 0x00473790, of ORAN)
void BroLvl_mons1_RunOn_6F2F10(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006F2F10 push 0xFFFFFFFF
    Push(c, 0x3616D0u);  // 006F2F12 push 0x3616D0
    c.eax = R32(c.fs_base);  // 006F2F17 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006F2F1D push eax
    W32(c.fs_base, c.esp);  // 006F2F1E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006F2F25 sub esp, 0x0C
    Push(c, c.ebx);  // 006F2F28 push ebx
    Push(c, c.esi);  // 006F2F29 push esi
    Push(c, c.edi);  // 006F2F2A push edi
    c.ebx = 0u;  // 006F2F2B xor ebx, ebx
    W32(c.esp + 0x20u, c.ebx);  // 006F2F2D mov [esp+0x20], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006F2F31 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006F2F35 mov [esp+0x10], ebx
    W32(c.esp + 0x14u, c.ebx);  // 006F2F39 mov [esp+0x14], ebx
    Push(c, 0x4u);  // 006F2F3D push 0x04
    Push(c, 0x1u);  // 006F2F3F push 0x01
    c.ecx = c.esp + 0x14u;  // 006F2F41 lea ecx, [esp+0x14]
    W8(c.esp + 0x28u, uint8_t(0x1u));  // 006F2F45 mov byte ptr [esp+0x28], 0x01
    CallAt(c, 0x00015A90, 0x006F2F4F);  // 006F2F4A call 0x00015A90
    c.esi = R32(c.esp + 0x28u);  // 006F2F4F mov esi, [esp+0x28]
    c.edi = R32(c.esp + 0xCu);  // 006F2F53 mov edi, [esp+0x0C]
    c.edx = R32(c.esp + 0x34u);  // 006F2F57 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 006F2F5B push ecx
    W32(c.edi, c.esi);  // 006F2F5C mov [edi], esi
    c.ecx = R32(0x922E84u);  // 006F2F5E mov ecx, [0x00922E84]
    c.eax = c.esp;  // 006F2F64 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006F2F66 mov [esp+0x2C], esp
    Push(c, c.ecx);  // 006F2F6A push ecx
    W32(c.eax, c.ecx);  // 006F2F6B mov [eax], ecx
    c.eax = c.esp;  // 006F2F6D mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006F2F6F mov [esp+0x30], esp
    Push(c, c.ecx);  // 006F2F73 push ecx
    W32(c.eax, c.edx);  // 006F2F74 mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 006F2F76 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006F2F7A mov ecx, esp
    W32(c.esp + 0x34u, c.esp);  // 006F2F7C mov [esp+0x34], esp
    Push(c, c.eax);  // 006F2F80 push eax
    CallAt(c, 0x0011D5E0, 0x006F2F86);  // 006F2F81 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006F2F86 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006F2F8A push ecx
    c.esp = c.esp - 0xCu;  // 006F2F8B sub esp, 0x0C
    c.ecx = c.esp;  // 006F2F8E mov ecx, esp
    c.edx = c.esp + 0x28u;  // 006F2F90 lea edx, [esp+0x28]
    W32(c.esp + 0x50u, c.esp);  // 006F2F94 mov [esp+0x50], esp
    Push(c, c.edx);  // 006F2F98 push edx
    W8(c.esp + 0x40u, uint8_t(0x2u));  // 006F2F99 mov byte ptr [esp+0x40], 0x02
    W32(c.ecx, c.ebx);  // 006F2F9E mov [ecx], ebx
    W32(c.ecx + 0x4u, c.ebx);  // 006F2FA0 mov [ecx+0x04], ebx
    W32(c.ecx + 0x8u, c.ebx);  // 006F2FA3 mov [ecx+0x08], ebx
    CallAt(c, 0x0045C270, 0x006F2FAB);  // 006F2FA6 call 0x0045C270
    Push(c, c.ecx);  // 006F2FAB push ecx
    c.eax = c.esp;  // 006F2FAC mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 006F2FAE mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 006F2FB2 mov [eax], esi
    W8(c.esp + 0x40u, uint8_t(0x1u));  // 006F2FB4 mov byte ptr [esp+0x40], 0x01
    CallAt(c, 0x0016CF80, 0x006F2FBE);  // 006F2FB9 call 0x0016CF80
    Push(c, c.edi);  // 006F2FBE push edi
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006F2FBF mov byte ptr [esp+0x44], bl
    CallAt(c, 0x002F5E10, 0x006F2FC8);  // 006F2FC3 call 0x002F5E10
    c.esp = c.esp + 0x24u;  // 006F2FC8 add esp, 0x24
    c.ecx = c.esp + 0x30u;  // 006F2FCB lea ecx, [esp+0x30]
    W32(c.esp + 0x20u, 0xFFFFFFFFu);  // 006F2FCF mov dword ptr [esp+0x20], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006F2FDC);  // 006F2FD7 call 0x0011D640
    c.ecx = R32(c.esp + 0x18u);  // 006F2FDC mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 006F2FE0 pop edi
    c.esi = Pop(c);  // 006F2FE1 pop esi
    W32(c.fs_base, c.ecx);  // 006F2FE2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006F2FE9 pop ebx
    c.esp = c.esp + 0x18u;  // 006F2FEA add esp, 0x18
    return Ret(c);  // 006F2FED ret
}

// BroLvl_piano_lupo_Wait_6EE700_MONS1 (006EE700): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_Wait_626DD0, 0x00626DD0, of PIANLUPO)
void BroLvl_piano_lupo_Wait_6EE700_MONS1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EE700 push 0xFFFFFFFF
    Push(c, 0x361183u);  // 006EE702 push 0x361183
    c.eax = R32(c.fs_base);  // 006EE707 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EE70D push eax
    W32(c.fs_base, c.esp);  // 006EE70E mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006EE715 sub esp, 0x0C
    Push(c, c.ebx);  // 006EE718 push ebx
    Push(c, c.esi);  // 006EE719 push esi
    c.ecx = R32(c.esp + 0x38u);  // 006EE71A mov ecx, [esp+0x38]
    c.ebx = 0u;  // 006EE71E xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 006EE720 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EE724 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EE731 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.ebx);  // 006EE735 mov [esp+0x1C], ebx
    if (EvenParity(ua & ub)) {  // 006EE739 jnp 0x006EE744
        Push(c, c.ecx);  // 006EE73B push ecx
        CallAt(c, 0x0011E4F0, 0x006EE741);  // 006EE73C call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EE741 add esp, 0x04
    }
    W32(c.esp + 0x8u, c.ebx);  // 006EE744 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006EE748 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EE74C mov [esp+0x10], ebx
    Push(c, 0x4u);  // 006EE750 push 0x04
    Push(c, 0x1u);  // 006EE752 push 0x01
    c.ecx = c.esp + 0x10u;  // 006EE754 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006EE758 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x006EE762);  // 006EE75D call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 006EE762 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 006EE766 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 006EE76A mov edx, [esp+0x30]
    Push(c, c.ecx);  // 006EE76E push ecx
    W32(c.eax, c.esi);  // 006EE76F mov [eax], esi
    c.eax = c.esp;  // 006EE771 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006EE773 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006EE777 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006EE778 mov ecx, [esp+0x3C]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006EE77C mov byte ptr [eax], bl
    c.eax = c.esp;  // 006EE77E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EE780 mov [esp+0x40], esp
    Push(c, c.edx);  // 006EE784 push edx
    Push(c, c.ecx);  // 006EE785 push ecx
    W32(c.eax, c.ecx);  // 006EE786 mov [eax], ecx
    c.eax = c.esp + 0x3Cu;  // 006EE788 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006EE78C mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006EE78E mov [esp+0x48], esp
    Push(c, c.eax);  // 006EE792 push eax
    CallAt(c, 0x0011D5E0, 0x006EE798);  // 006EE793 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006EE798 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006EE79C push ecx
    c.edx = c.esp + 0x1Cu;  // 006EE79D lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EE7A1 push edx
    Push(c, c.ecx);  // 006EE7A2 push ecx
    c.eax = c.esp;  // 006EE7A3 mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006EE7A5 mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006EE7A9 mov [eax], esi
    CallAt(c, 0x001784C0, 0x006EE7B0);  // 006EE7AB call 0x001784C0
    c.eax = R32(c.esp + 0x24u);  // 006EE7B0 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 006EE7B4 add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006EE7B9 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 006EE7BD jz 0x006EE7C8
        Push(c, c.eax);  // 006EE7BF push eax
        CallAt(c, 0x002F5E10, 0x006EE7C5);  // 006EE7C0 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EE7C5 add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006EE7C8 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EE7CC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EE7D9);  // 006EE7D4 call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006EE7D9 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006EE7DD pop esi
    W32(c.fs_base, c.ecx);  // 006EE7DE mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EE7E5 pop ebx
    c.esp = c.esp + 0x18u;  // 006EE7E6 add esp, 0x18
    return Ret(c);  // 006EE7E9 ret
}

// BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_708CEA_MONS1 (00708CEA): a piece of BroLvl_kasserine_pass_SetupEvent9Drones (+0x9CA); calls ScrHandle_GetString2C40, Scr_HashScriptString, HashMap_Index_PROLOGUE_4641E0, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptString_Release, Scr_WaitTill; the script interface's 0x922BA0, 0x922B20, 0x9224C0; a loop; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_51C17A, 0x0051C17A, of KASSPASS)
void BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_708CEA_MONS1(X86Context& c) {
    c.ebx = c.ebx;  // 00708CEA lea ebx, [ebx]
loc_00708CF0:
    c.edx = c.esp + 0x18u;  // 00708CF0 lea edx, [esp+0x18]
    Push(c, c.edx);  // 00708CF4 push edx
    c.ecx = c.esp + 0xA8u;  // 00708CF5 lea ecx, [esp+0xA8]
    CallAt(c, 0x0011A170, 0x00708D01);  // 00708CFC call 0x0011A170
    Push(c, c.eax);  // 00708D01 push eax
    c.eax = c.esp + 0x34u;  // 00708D02 lea eax, [esp+0x34]
    Push(c, c.eax);  // 00708D06 push eax
    W32(c.esp + 0xA4u, 0x2u);  // 00708D07 mov dword ptr [esp+0xA4], 0x02
    CallAt(c, 0x0011D8B0, 0x00708D17);  // 00708D12 call 0x0011D8B0
    c.ecx = R32(0x921FDCu);  // 00708D17 mov ecx, [0x00921FDC]
    c.esp = c.esp + 0x8u;  // 00708D1D add esp, 0x08
    Push(c, c.eax);  // 00708D20 push eax
    c.ecx = c.ecx + 0x19Cu;  // 00708D21 add ecx, 0x19C
    CallAt(c, 0x004641E0, 0x00708D2C);  // 00708D27 call 0x004641E0
    c.ecx = c.esp + 0x14u;  // 00708D2C lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 00708D30 push ecx
    c.edi = c.eax;  // 00708D31 mov edi, eax
    c.edx = c.esp + 0x14u;  // 00708D33 lea edx, [esp+0x14]
    Push(c, c.edx);  // 00708D37 push edx
    c.ecx = c.edi;  // 00708D38 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x00708D3F);  // 00708D3A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 00708D3F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x10u);  // 00708D42 mov eax, [esp+0x10]
    if (c.eax == c.ecx) {  // 00708D48 jnz 0x00708D6D
        c.eax = c.esp + 0x1Cu;  // 00708D4A lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00708D4E push eax
        c.ecx = c.esp + 0x48u;  // 00708D4F lea ecx, [esp+0x48]
        Push(c, c.ecx);  // 00708D53 push ecx
        c.ecx = c.edi;  // 00708D54 mov ecx, edi
        W32(c.esp + 0x24u, c.ebx);  // 00708D56 mov [esp+0x24], ebx
        W32(c.esp + 0x28u, 0x0u);  // 00708D5A mov dword ptr [esp+0x28], 0x00
        CallAt(c, 0x004608A0, 0x00708D67);  // 00708D62 call 0x004608A0
        c.eax = R32(c.eax);  // 00708D67 mov eax, [eax]
        W32(c.esp + 0x10u, c.eax);  // 00708D69 mov [esp+0x10], eax
    }
    c.edi = R32(c.eax + 0xCu);  // 00708D6D mov edi, [eax+0x0C]
    c.edx = c.esp + 0x64u;  // 00708D70 lea edx, [esp+0x64]
    Push(c, c.esi);  // 00708D74 push esi
    Push(c, c.edx);  // 00708D75 push edx
    CallAt(c, R32(0x922BA0u), 0x00708D7C);  // 00708D76 call [0x00922BA0]
    c.ecx = R32(c.eax);  // 00708D7C mov ecx, [eax]
    W32(c.esp + 0x3Cu, c.ecx);  // 00708D7E mov [esp+0x3C], ecx
    c.edx = R32(c.eax + 0x4u);  // 00708D82 mov edx, [eax+0x04]
    W32(c.esp + 0x40u, c.edx);  // 00708D85 mov [esp+0x40], edx
    c.eax = R32(c.eax + 0x8u);  // 00708D89 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x78u;  // 00708D8C lea ecx, [esp+0x78]
    Push(c, c.esi);  // 00708D90 push esi
    Push(c, c.ecx);  // 00708D91 push ecx
    W32(c.esp + 0x4Cu, c.eax);  // 00708D92 mov [esp+0x4C], eax
    CallAt(c, R32(0x922B20u), 0x00708D9C);  // 00708D96 call [0x00922B20]
    c.edx = R32(c.eax);  // 00708D9C mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 00708D9E mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 00708DA2 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 00708DA5 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 00708DA9 mov edx, [eax+0x08]
    Push(c, c.edi);  // 00708DAC push edi
    c.eax = c.esp + 0x48u;  // 00708DAD lea eax, [esp+0x48]
    Push(c, c.eax);  // 00708DB1 push eax
    c.ecx = c.esp + 0x3Cu;  // 00708DB2 lea ecx, [esp+0x3C]
    Push(c, c.ecx);  // 00708DB6 push ecx
    Push(c, 0x54E3B2B6u);  // 00708DB7 push 0x54E3B2B6
    Push(c, c.esi);  // 00708DBC push esi
    W32(c.esp + 0x50u, c.edx);  // 00708DBD mov [esp+0x50], edx
    CallAt(c, R32(0x9224C0u), 0x00708DC7);  // 00708DC1 call [0x009224C0]
    c.esp = c.esp + 0x24u;  // 00708DC7 add esp, 0x24
    c.ecx = c.esp + 0x18u;  // 00708DCA lea ecx, [esp+0x18]
    W32(c.esp + 0x9Cu, 0xFFFFFFFFu);  // 00708DCE mov dword ptr [esp+0x9C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00708DDE);  // 00708DD9 call 0x0011D640
    Push(c, c.ebp);  // 00708DDE push ebp
    Push(c, c.ecx);  // 00708DDF push ecx
    c.eax = c.esp;  // 00708DE0 mov eax, esp
    W32(c.esp + 0x48u, c.esp);  // 00708DE2 mov [esp+0x48], esp
    W32(c.eax, c.esi);  // 00708DE6 mov [eax], esi
    CallAt(c, 0x0011E570, 0x00708DED);  // 00708DE8 call 0x0011E570
    c.esp = c.esp + 0x8u;  // 00708DED add esp, 0x08
    goto loc_00708CF0;  // 00708DF0 jmp 0x00708CF0
}

// BroLvl_piano_lupo_Wait_6EE9B0_MONS1 (006EE9B0): calls Scr_Wait, DynArray_Resize, ScriptString_Copy, BroScr_AnimSingleAtEnt, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_piano_lupo_Wait_627030, 0x00627030, of PIANLUPO)
void BroLvl_piano_lupo_Wait_6EE9B0_MONS1(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006EE9B0 push 0xFFFFFFFF
    Push(c, 0x3611C1u);  // 006EE9B2 push 0x3611C1
    c.eax = R32(c.fs_base);  // 006EE9B7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006EE9BD push eax
    W32(c.fs_base, c.esp);  // 006EE9BE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 006EE9C5 sub esp, 0x0C
    Push(c, c.ebx);  // 006EE9C8 push ebx
    Push(c, c.esi);  // 006EE9C9 push esi
    c.ecx = R32(c.esp + 0x38u);  // 006EE9CA mov ecx, [esp+0x38]
    c.ebx = 0u;  // 006EE9CE xor ebx, ebx
    W32(c.esp + 0x38u, c.ecx);  // 006EE9D0 mov [esp+0x38], ecx
    LoadSS(c, 0, R32(c.esp + 0x38u));  // 006EE9D4 movss xmm0, dword ptr [esp+0x38]
    SetHigh8(c.eax, LahfOf(c.xmm[0].f[0], F(0x922EACu)));  // 006EE9E1 lahf
    ua = ((c.eax >> 8) & 0xFF); ub = 0x44u;
    W32(c.esp + 0x1Cu, c.ebx);  // 006EE9E5 mov [esp+0x1C], ebx
    if (EvenParity(ua & ub)) {  // 006EE9E9 jnp 0x006EE9F4
        Push(c, c.ecx);  // 006EE9EB push ecx
        CallAt(c, 0x0011E4F0, 0x006EE9F1);  // 006EE9EC call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 006EE9F1 add esp, 0x04
    }
    W32(c.esp + 0x8u, c.ebx);  // 006EE9F4 mov [esp+0x08], ebx
    W32(c.esp + 0xCu, c.ebx);  // 006EE9F8 mov [esp+0x0C], ebx
    W32(c.esp + 0x10u, c.ebx);  // 006EE9FC mov [esp+0x10], ebx
    Push(c, 0x4u);  // 006EEA00 push 0x04
    Push(c, 0x1u);  // 006EEA02 push 0x01
    c.ecx = c.esp + 0x10u;  // 006EEA04 lea ecx, [esp+0x10]
    W8(c.esp + 0x24u, uint8_t(0x1u));  // 006EEA08 mov byte ptr [esp+0x24], 0x01
    CallAt(c, 0x00015A90, 0x006EEA12);  // 006EEA0D call 0x00015A90
    c.eax = R32(c.esp + 0x8u);  // 006EEA12 mov eax, [esp+0x08]
    c.esi = R32(c.esp + 0x24u);  // 006EEA16 mov esi, [esp+0x24]
    c.edx = R32(c.esp + 0x30u);  // 006EEA1A mov edx, [esp+0x30]
    Push(c, c.ecx);  // 006EEA1E push ecx
    W32(c.eax, c.esi);  // 006EEA1F mov [eax], esi
    c.eax = c.esp;  // 006EEA21 mov eax, esp
    W32(c.esp + 0x3Cu, c.esp);  // 006EEA23 mov [esp+0x3C], esp
    Push(c, c.ecx);  // 006EEA27 push ecx
    c.ecx = R32(c.esp + 0x3Cu);  // 006EEA28 mov ecx, [esp+0x3C]
    W8(c.eax, uint8_t((c.ebx & 0xFF)));  // 006EEA2C mov byte ptr [eax], bl
    c.eax = c.esp;  // 006EEA2E mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 006EEA30 mov [esp+0x40], esp
    Push(c, c.ecx);  // 006EEA34 push ecx
    W32(c.eax, c.ecx);  // 006EEA35 mov [eax], ecx
    c.eax = c.esp;  // 006EEA37 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 006EEA39 mov [esp+0x44], esp
    Push(c, c.ecx);  // 006EEA3D push ecx
    W32(c.eax, c.edx);  // 006EEA3E mov [eax], edx
    c.eax = c.esp + 0x3Cu;  // 006EEA40 lea eax, [esp+0x3C]
    c.ecx = c.esp;  // 006EEA44 mov ecx, esp
    W32(c.esp + 0x48u, c.esp);  // 006EEA46 mov [esp+0x48], esp
    Push(c, c.eax);  // 006EEA4A push eax
    CallAt(c, 0x0011D5E0, 0x006EEA50);  // 006EEA4B call 0x0011D5E0
    c.ecx = R32(c.esp + 0x38u);  // 006EEA50 mov ecx, [esp+0x38]
    Push(c, c.ecx);  // 006EEA54 push ecx
    c.edx = c.esp + 0x1Cu;  // 006EEA55 lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006EEA59 push edx
    Push(c, c.ecx);  // 006EEA5A push ecx
    c.eax = c.esp;  // 006EEA5B mov eax, esp
    W32(c.esp + 0x54u, c.esp);  // 006EEA5D mov [esp+0x54], esp
    W32(c.eax, c.esi);  // 006EEA61 mov [eax], esi
    CallAt(c, 0x00178710, 0x006EEA68);  // 006EEA63 call 0x00178710
    c.eax = R32(c.esp + 0x24u);  // 006EEA68 mov eax, [esp+0x24]
    c.esp = c.esp + 0x1Cu;  // 006EEA6C add esp, 0x1C
    ua = c.eax; ub = c.ebx;
    W8(c.esp + 0x1Cu, uint8_t((c.ebx & 0xFF)));  // 006EEA71 mov byte ptr [esp+0x1C], bl
    if (ua != ub) {  // 006EEA75 jz 0x006EEA80
        Push(c, c.eax);  // 006EEA77 push eax
        CallAt(c, 0x002F5E10, 0x006EEA7D);  // 006EEA78 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006EEA7D add esp, 0x04
    }
    c.ecx = c.esp + 0x2Cu;  // 006EEA80 lea ecx, [esp+0x2C]
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006EEA84 mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006EEA91);  // 006EEA8C call 0x0011D640
    c.ecx = R32(c.esp + 0x14u);  // 006EEA91 mov ecx, [esp+0x14]
    c.esi = Pop(c);  // 006EEA95 pop esi
    W32(c.fs_base, c.ecx);  // 006EEA96 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006EEA9D pop ebx
    c.esp = c.esp + 0x18u;  // 006EEA9E add esp, 0x18
    return Ret(c);  // 006EEAA1 ret
}

// BroLvl_kasserine_pass_WaitFramesLoop_6D5BB0_MONS1 (006D5BB0): the texts debug_mg_targets; calls ScrHandle_GetString2B48, ScriptString_Release, ScriptString_FromText, ScrHandle_GetString2B50, ScriptString_Concat, ScrValue_GetString22D8, ScriptString_Equals, Scr_WaitFrames, Scr_Wait; the script interface's 0x9221C4, 0x9222E4, 0x9222DC; a loop; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_kasserine_pass_WaitFramesLoop_4EE1A0, 0x004EE1A0, of KASSPASS)
void BroLvl_kasserine_pass_WaitFramesLoop_6D5BB0_MONS1(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006D5BB0 push 0xFFFFFFFF
    Push(c, 0x35FB1Fu);  // 006D5BB2 push 0x35FB1F
    c.eax = R32(c.fs_base);  // 006D5BB7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006D5BBD push eax
    W32(c.fs_base, c.esp);  // 006D5BBE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006D5BC5 sub esp, 0x10
    Push(c, c.ebx);  // 006D5BC8 push ebx
    c.eax = c.esp + 0x4u;  // 006D5BC9 lea eax, [esp+0x04]
    Push(c, c.eax);  // 006D5BCD push eax
    c.ecx = c.esp + 0x28u;  // 006D5BCE lea ecx, [esp+0x28]
    CallAt(c, 0x00119E50, 0x006D5BD7);  // 006D5BD2 call 0x00119E50
    Push(c, 0x0u);  // 006D5BD7 push 0x00
    Push(c, 0x0u);  // 006D5BD9 push 0x00
    Push(c, 0x0u);  // 006D5BDB push 0x00
    Push(c, 0xD786B4Cu);  // 006D5BDD push 0xD786B4C
    Push(c, c.eax);  // 006D5BE2 push eax
    W32(c.esp + 0x30u, 0x0u);  // 006D5BE3 mov dword ptr [esp+0x30], 0x00
    CallAt(c, R32(0x9221C4u), 0x006D5BF1);  // 006D5BEB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006D5BF1 add esp, 0x14
    c.ecx = c.esp + 0x4u;  // 006D5BF4 lea ecx, [esp+0x04]
    W32(c.esp + 0x8u, c.eax);  // 006D5BF8 mov [esp+0x08], eax
    W32(c.esp + 0x1Cu, 0xFFFFFFFFu);  // 006D5BFC mov dword ptr [esp+0x1C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006D5C09);  // 006D5C04 call 0x0011D640
    Push(c, 0x7FFC40u);  // 006D5C09 push 0x7FFC40
    c.ecx = c.esp + 0x8u;  // 006D5C0E lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x006D5C17);  // 006D5C12 call 0x0011EB50
    c.ecx = c.esp + 0xCu;  // 006D5C17 lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 006D5C1B push ecx
    c.ecx = c.esp + 0xCu;  // 006D5C1C lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, 0x1u);  // 006D5C20 mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x00119EF0, 0x006D5C2D);  // 006D5C28 call 0x00119EF0
    Push(c, c.eax);  // 006D5C2D push eax
    c.edx = c.esp + 0x8u;  // 006D5C2E lea edx, [esp+0x08]
    Push(c, c.edx);  // 006D5C32 push edx
    c.eax = c.esp + 0x18u;  // 006D5C33 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006D5C37 push eax
    W8(c.esp + 0x28u, uint8_t(0x2u));  // 006D5C38 mov byte ptr [esp+0x28], 0x02
    CallAt(c, 0x0011E340, 0x006D5C42);  // 006D5C3D call 0x0011E340
    c.esp = c.esp + 0xCu;  // 006D5C42 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006D5C45 lea ecx, [esp+0x0C]
    W8(c.esp + 0x1Cu, uint8_t(0x5u));  // 006D5C49 mov byte ptr [esp+0x1C], 0x05
    CallAt(c, 0x0011D640, 0x006D5C53);  // 006D5C4E call 0x0011D640
    c.ecx = c.esp + 0x4u;  // 006D5C53 lea ecx, [esp+0x04]
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 006D5C57 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D640, 0x006D5C61);  // 006D5C5C call 0x0011D640
    c.ecx = c.esp + 0x8u;  // 006D5C61 lea ecx, [esp+0x08]
    Push(c, 0x7FFC2Cu);  // 006D5C65 push 0x7FFC2C
    Push(c, c.ecx);  // 006D5C6A push ecx
    CallAt(c, 0x0011A6B0, 0x006D5C70);  // 006D5C6B call 0x0011A6B0
    Push(c, 0x82DFEBu);  // 006D5C70 push 0x82DFEB
    Push(c, c.eax);  // 006D5C75 push eax
    W8(c.esp + 0x2Cu, uint8_t(0x6u));  // 006D5C76 mov byte ptr [esp+0x2C], 0x06
    CallAt(c, 0x0011D7C0, 0x006D5C80);  // 006D5C7B call 0x0011D7C0
    c.esp = c.esp + 0x10u;  // 006D5C80 add esp, 0x10
    c.ecx = c.esp + 0x8u;  // 006D5C83 lea ecx, [esp+0x08]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006D5C87 mov bl, al
    W8(c.esp + 0x1Cu, uint8_t(0x4u));  // 006D5C89 mov byte ptr [esp+0x1C], 0x04
    CallAt(c, 0x0011D640, 0x006D5C93);  // 006D5C8E call 0x0011D640
    if ((c.ebx & 0xFF) == 0) goto loc_006D5CB0;  // 006D5C95 jz 0x006D5CB0
    Push(c, 0x82E098u);  // 006D5C97 push 0x82E098
    Push(c, 0x7FFC2Cu);  // 006D5C9C push 0x7FFC2C
    CallAt(c, R32(0x9222E4u), 0x006D5CA7);  // 006D5CA1 call [0x009222E4]
    c.esp = c.esp + 0x8u;  // 006D5CA7 add esp, 0x08
    c.ebx = c.ebx;  // 006D5CAA lea ebx, [ebx]
loc_006D5CB0:
    Push(c, 0x7FFC2Cu);  // 006D5CB0 push 0x7FFC2C
    CallAt(c, R32(0x9222DCu), 0x006D5CBB);  // 006D5CB5 call [0x009222DC]
    c.esp = c.esp + 0x4u;  // 006D5CBB add esp, 0x04
    if (int32_t(c.eax) <= 0) goto loc_006D5CDB;  // 006D5CC0 jle 0x006D5CDB
loc_006D5CC2:
    Push(c, 0x0u);  // 006D5CC2 push 0x00
    CallAt(c, 0x0011E540, 0x006D5CC9);  // 006D5CC4 call 0x0011E540
    Push(c, 0x7FFC2Cu);  // 006D5CC9 push 0x7FFC2C
    CallAt(c, R32(0x9222DCu), 0x006D5CD4);  // 006D5CCE call [0x009222DC]
    c.esp = c.esp + 0x8u;  // 006D5CD4 add esp, 0x08
    if (int32_t(c.eax) > 0) goto loc_006D5CC2;  // 006D5CD9 jnle 0x006D5CC2
loc_006D5CDB:
    Push(c, 0x3F800000u);  // 006D5CDB push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006D5CE5);  // 006D5CE0 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006D5CE5 add esp, 0x04
    goto loc_006D5CB0;  // 006D5CE8 jmp 0x006D5CB0
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(006DA5B0) { decomp::BroLvl_mons1_WaitTill_6DA5B0(ctx); }
DECOMP_FUNC(006DE5C0) { decomp::BroLvl_mons1_HmgBulletImpacts_Wait_6DE5C0(ctx); }
DECOMP_FUNC(006DEAED) { decomp::BroLvl_mons1_CheckGarandBazooka_WaitLoop_6DEAED(ctx); }
DECOMP_FUNC(006E57C0) { decomp::BroLvl_mons1_WaitLoop_6E57C0(ctx); }
DECOMP_FUNC(006E8990) { decomp::BroLvl_mons1_WaitOnObjectLoop_6E8990(ctx); }
DECOMP_FUNC(006EB7B0) { decomp::BroLvl_mons1_JeepCrashFlash_RunOnLoop_6EB7B0(ctx); }
DECOMP_FUNC(006F73A0) { decomp::BroLvl_mons1_WaitTill_6F73A0(ctx); }
DECOMP_FUNC(0070F379) { decomp::BroLvl_mons1_WaitTillLoop_70F379(ctx); }
DECOMP_FUNC(00723170) { decomp::BroLvl_mons1_StukaBombDrops_Wait_723170(ctx); }
DECOMP_FUNC(00729200) { decomp::BroLvl_mons1_WaitNotify_729200(ctx); }
DECOMP_FUNC(00736A00) { decomp::BroLvl_mons1_RunOn_736A00(ctx); }
DECOMP_FUNC(00738170) { decomp::BroLvl_mons1_PlayBg2_WaitOnObject_738170(ctx); }
DECOMP_FUNC(006F2F10) { decomp::BroLvl_mons1_RunOn_6F2F10(ctx); }
DECOMP_FUNC(006EE700) { decomp::BroLvl_piano_lupo_Wait_6EE700_MONS1(ctx); }
DECOMP_FUNC(00708CEA) { decomp::BroLvl_kasserine_pass_SetupEvent9Drones_WaitTillLoop_708CEA_MONS1(ctx); }
DECOMP_FUNC(006EE9B0) { decomp::BroLvl_piano_lupo_Wait_6EE9B0_MONS1(ctx); }
DECOMP_FUNC(006D5BB0) { decomp::BroLvl_kasserine_pass_WaitFramesLoop_6D5BB0_MONS1(ctx); }
