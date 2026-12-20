// script / BUCHHOLZ mission section, agent 1 round 74: buchholz level script functions (one per code shape; the functions of
// the same shape elsewhere are generated from these), drafted by tools/decomp/draft.py and reviewed line by line
// against the game's listing (each line keeps the instruction it comes from): the same registers, pushes, SEH frames
// and return addresses as the game.
#include "decomp/decomp.h"
#include "decomp/regs.h"

namespace decomp {
namespace {
using namespace regs;

// BroLvl_buchholz_Wait_760790 (00760790): a piece of FUN_00760770 (+0x20); calls Scr_Wait, ScriptString_Release; the script interface's 0x922188, 0x9221DC; an SEH frame
void BroLvl_buchholz_Wait_760790(X86Context& c) {
    c.eax = R32(c.fs_base);  // 00760790 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00760796 push 0xFFFFFFFF
    Push(c, 0x367A44u);  // 00760798 push 0x367A44
    Push(c, c.eax);  // 0076079D push eax
    W32(c.fs_base, c.esp);  // 0076079E mov fs:[0x00000000], esp
    Push(c, c.esi);  // 007607A5 push esi
    c.esi = R32(c.esp + 0x14u);  // 007607A6 mov esi, [esp+0x14]
    Push(c, 0x6730AE8u);  // 007607AA push 0x6730AE8
    Push(c, c.esi);  // 007607AF push esi
    W32(c.esp + 0x14u, 0x0u);  // 007607B0 mov dword ptr [esp+0x14], 0x00
    CallAt(c, R32(0x922188u), 0x007607BE);  // 007607B8 call [0x00922188]
    c.eax = R32(c.esp + 0x24u);  // 007607BE mov eax, [esp+0x24]
    c.ecx = R32(0x922EC0u);  // 007607C2 mov ecx, [0x00922EC0]
    c.esp = c.esp + 0x8u;  // 007607C8 add esp, 0x08
    if (c.eax != c.ecx) {  // 007607CD jz 0x007607E1
        Push(c, c.ecx);  // 007607CF push ecx
        c.xmm[0].f[0] = float(int32_t(c.eax));  // 007607D0 cvtsi2ss xmm0, eax
        W32(c.esp, c.xmm[0].u[0]);  // 007607D4 movss [esp], xmm0
        CallAt(c, 0x0011E4F0, 0x007607DE);  // 007607D9 call 0x0011E4F0
        c.esp = c.esp + 0x4u;  // 007607DE add esp, 0x04
    }
    Push(c, 0x0u);  // 007607E1 push 0x00
    Push(c, 0x0u);  // 007607E3 push 0x00
    Push(c, 0x0u);  // 007607E5 push 0x00
    c.eax = c.esp + 0x24u;  // 007607E7 lea eax, [esp+0x24]
    Push(c, c.eax);  // 007607EB push eax
    Push(c, c.esi);  // 007607EC push esi
    CallAt(c, R32(0x9221DCu), 0x007607F3);  // 007607ED call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 007607F3 add esp, 0x14
    c.ecx = c.esp + 0x18u;  // 007607F6 lea ecx, [esp+0x18]
    W32(c.esp + 0xCu, 0xFFFFFFFFu);  // 007607FA mov dword ptr [esp+0x0C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x00760807);  // 00760802 call 0x0011D640
    c.ecx = R32(c.esp + 0x4u);  // 00760807 mov ecx, [esp+0x04]
    W32(c.fs_base, c.ecx);  // 0076080B mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 00760812 pop esi
    c.esp = c.esp + 0xCu;  // 00760813 add esp, 0x0C
    return Ret(c);  // 00760816 ret
}

// BroLvl_buchholz_RunOn_762950 (00762950): the texts script_origin; calls ScriptString_FromText, ScriptString_Release, BroLvl_buchholz_ShermanFireAtTarget; the script interface's 0x9222F0, 0x922540; an SEH frame
void BroLvl_buchholz_RunOn_762950(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00762950 push 0xFFFFFFFF
    Push(c, 0x367BE0u);  // 00762952 push 0x367BE0
    c.eax = R32(c.fs_base);  // 00762957 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0076295D push eax
    W32(c.fs_base, c.esp);  // 0076295E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 00762965 push ecx
    Push(c, c.esi);  // 00762966 push esi
    Push(c, 0x83AB88u);  // 00762967 push 0x83AB88
    c.ecx = c.esp + 0x8u;  // 0076296C lea ecx, [esp+0x08]
    CallAt(c, 0x0011EB50, 0x00762975);  // 00762970 call 0x0011EB50
    Push(c, 0x0u);  // 00762975 push 0x00
    c.eax = c.esp + 0x20u;  // 00762977 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0076297B push eax
    c.ecx = c.esp + 0xCu;  // 0076297C lea ecx, [esp+0x0C]
    Push(c, c.ecx);  // 00762980 push ecx
    W32(c.esp + 0x1Cu, 0x0u);  // 00762981 mov dword ptr [esp+0x1C], 0x00
    CallAt(c, R32(0x9222F0u), 0x0076298F);  // 00762989 call [0x009222F0]
    c.esp = c.esp + 0xCu;  // 0076298F add esp, 0x0C
    c.ecx = c.esp + 0x4u;  // 00762992 lea ecx, [esp+0x04]
    c.esi = c.eax;  // 00762996 mov esi, eax
    W32(c.esp + 0x10u, 0xFFFFFFFFu);  // 00762998 mov dword ptr [esp+0x10], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007629A5);  // 007629A0 call 0x0011D640
    c.edx = R32(c.esp + 0x30u);  // 007629A5 mov edx, [esp+0x30]
    c.eax = R32(c.esp + 0x2Cu);  // 007629A9 mov eax, [esp+0x2C]
    c.ecx = R32(c.esp + 0x28u);  // 007629AD mov ecx, [esp+0x28]
    Push(c, c.edx);  // 007629B1 push edx
    c.edx = R32(c.esp + 0x1Cu);  // 007629B2 mov edx, [esp+0x1C]
    Push(c, c.eax);  // 007629B6 push eax
    Push(c, c.ecx);  // 007629B7 push ecx
    Push(c, c.ecx);  // 007629B8 push ecx
    c.eax = c.esp;  // 007629B9 mov eax, esp
    W32(c.esp + 0x40u, c.esp);  // 007629BB mov [esp+0x40], esp
    Push(c, c.ecx);  // 007629BF push ecx
    W32(c.eax, c.esi);  // 007629C0 mov [eax], esi
    c.eax = c.esp;  // 007629C2 mov eax, esp
    W32(c.esp + 0x44u, c.esp);  // 007629C4 mov [esp+0x44], esp
    W32(c.eax, c.edx);  // 007629C8 mov [eax], edx
    CallAt(c, 0x00762230, 0x007629CF);  // 007629CA call 0x00762230
    Push(c, c.esi);  // 007629CF push esi
    CallAt(c, R32(0x922540u), 0x007629D6);  // 007629D0 call [0x00922540]
    c.ecx = R32(c.esp + 0x20u);  // 007629D6 mov ecx, [esp+0x20]
    c.esp = c.esp + 0x18u;  // 007629DA add esp, 0x18
    W32(c.fs_base, c.ecx);  // 007629DD mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007629E4 pop esi
    c.esp = c.esp + 0x10u;  // 007629E5 add esp, 0x10
    return Ret(c);  // 007629E8 ret
}

// BroLvl_buchholz_WaitTill_76CF40 (0076CF40): a piece of FUN_0076cdd0 (+0x170); calls Scr_WaitTill, Scr_AddThreadImport; the script interface's 0x922188
void BroLvl_buchholz_WaitTill_76CF40(X86Context& c) {
    c.eax = R32(0x922078u);  // 0076CF40 mov eax, [0x00922078]
    if (c.eax != 0) {  // 0076CF47 jz 0x0076CF4E
        c.eax = c.eax + 0x4u;  // 0076CF49 add eax, 0x04
        goto loc_0076CF50;  // 0076CF4C jmp 0x0076CF50
    }
    c.eax = 0u;  // 0076CF4E xor eax, eax
loc_0076CF50:
    c.eax = R32(c.eax);  // 0076CF50 mov eax, [eax]
    Push(c, 0x57535F7Du);  // 0076CF52 push 0x57535F7D
    Push(c, c.eax);  // 0076CF57 push eax
    CallAt(c, R32(0x922188u), 0x0076CF5E);  // 0076CF58 call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0076CF5E add esp, 0x08
    c.eax = 0xCE270885u;  // 0076CF61 mov eax, 0xCE270885
    Push(c, c.eax);  // 0076CF66 push eax
    Push(c, c.ecx);  // 0076CF67 push ecx
    c.ecx = R32(c.esp + 0xCu);  // 0076CF68 mov ecx, [esp+0x0C]
    c.eax = c.esp;  // 0076CF6C mov eax, esp
    W32(c.eax, c.ecx);  // 0076CF6E mov [eax], ecx
    CallAt(c, 0x0011E570, 0x0076CF75);  // 0076CF70 call 0x0011E570
    c.eax = R32(0x922078u);  // 0076CF75 mov eax, [0x00922078]
    c.esp = c.esp + 0x8u;  // 0076CF7A add esp, 0x08
    if (c.eax != 0) {  // 0076CF7F jz 0x0076CF86
        c.eax = c.eax + 0x4u;  // 0076CF81 add eax, 0x04
        goto loc_0076CF88;  // 0076CF84 jmp 0x0076CF88
    }
    c.eax = 0u;  // 0076CF86 xor eax, eax
loc_0076CF88:
    c.edx = R32(c.eax);  // 0076CF88 mov edx, [eax]
    Push(c, c.ecx);  // 0076CF8A push ecx
    c.ecx = c.esp;  // 0076CF8B mov ecx, esp
    Push(c, 0x76CDD0u);  // 0076CF8D push 0x76CDD0
    Push(c, 0x0u);  // 0076CF92 push 0x00
    Push(c, 0x0u);  // 0076CF94 push 0x00
    Push(c, 0x0u);  // 0076CF96 push 0x00
    Push(c, 0x0u);  // 0076CF98 push 0x00
    W32(c.ecx, c.edx);  // 0076CF9A mov [ecx], edx
    CallAt(c, 0x0011A910, 0x0076CFA1);  // 0076CF9C call 0x0011A910
    c.esp = c.esp + 0x18u;  // 0076CFA1 add esp, 0x18
    return Ret(c);  // 0076CFA4 ret
}

// BroLvl_buchholz_WaitNotify_772350 (00772350): the texts novistarget, turret_on_vistarget; calls Scr_EndOnString, ScrWait_NotifyName, BroLvl_buchholz_TurretTagRandom, Scr_HashName, ScrField_Default_4D917BA7; the script interface's 0x9221A4
void BroLvl_buchholz_WaitNotify_772350(X86Context& c) {
    Push(c, c.esi);  // 00772350 push esi
    c.esi = R32(c.esp + 0x8u);  // 00772351 mov esi, [esp+0x08]
    Push(c, 0x7FCEC8u);  // 00772355 push 0x7FCEC8
    Push(c, c.ecx);  // 0077235A push ecx
    c.eax = c.esp;  // 0077235B mov eax, esp
    W32(c.eax, c.esi);  // 0077235D mov [eax], esi
    CallAt(c, 0x0011D930, 0x00772364);  // 0077235F call 0x0011D930
    c.esp = c.esp + 0x8u;  // 00772364 add esp, 0x08
    Push(c, 0x83A9B4u);  // 00772367 push 0x83A9B4
    Push(c, c.ecx);  // 0077236C push ecx
    c.eax = c.esp;  // 0077236D mov eax, esp
    W32(c.eax, c.esi);  // 0077236F mov [eax], esi
    CallAt(c, 0x0011E750, 0x00772376);  // 00772371 call 0x0011E750
    c.esp = c.esp + 0x4u;  // 00772376 add esp, 0x04
    c.eax = c.esp;  // 00772379 mov eax, esp
    W32(c.eax, c.esi);  // 0077237B mov [eax], esi
    c.eax = c.esp + 0xCu;  // 0077237D lea eax, [esp+0x0C]
    Push(c, c.eax);  // 00772381 push eax
    CallAt(c, 0x0076F100, 0x00772387);  // 00772382 call 0x0076F100
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 00772387 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 00772389 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) {  // 0077238E jnz 0x007723AC
        c.ecx = c.esp + 0x8u;  // 00772390 lea ecx, [esp+0x08]
        Push(c, 0x7FCEC8u);  // 00772394 push 0x7FCEC8
        Push(c, c.ecx);  // 00772399 push ecx
        CallAt(c, 0x0011D890, 0x0077239F);  // 0077239A call 0x0011D890
        c.edx = R32(c.eax);  // 0077239F mov edx, [eax]
        Push(c, c.edx);  // 007723A1 push edx
        Push(c, c.esi);  // 007723A2 push esi
        CallAt(c, R32(0x9221A4u), 0x007723A9);  // 007723A3 call [0x009221A4]
        c.esp = c.esp + 0x10u;  // 007723A9 add esp, 0x10
    }
    Push(c, c.ecx);  // 007723AC push ecx
    c.eax = c.esp;  // 007723AD mov eax, esp
    W32(c.eax, c.esi);  // 007723AF mov [eax], esi
    CallAt(c, 0x0012DAB0, 0x007723B6);  // 007723B1 call 0x0012DAB0
    c.esp = c.esp + 0x4u;  // 007723B6 add esp, 0x04
    W32(c.eax, 0x1u);  // 007723B9 mov dword ptr [eax], 0x01
    c.esi = Pop(c);  // 007723BF pop esi
    return Ret(c);  // 007723C0 ret
}

// BroLvl_buchholz_Wait_7786B0 (007786B0): calls ScrField_hce29c482_IsDefined, ScrField_hce29c482, Scr_Wait, BroLvl_buchholz_OriginsLoop, BroLvl_buchholz_AssignStringArray
void BroLvl_buchholz_Wait_7786B0(X86Context& c) {
    Push(c, c.esi);  // 007786B0 push esi
    c.esi = R32(c.esp + 0x8u);  // 007786B1 mov esi, [esp+0x08]
    Push(c, c.ecx);  // 007786B5 push ecx
    c.eax = c.esp;  // 007786B6 mov eax, esp
    W32(c.eax, c.esi);  // 007786B8 mov [eax], esi
    c.eax = c.esp + 0xCu;  // 007786BA lea eax, [esp+0x0C]
    Push(c, c.eax);  // 007786BE push eax
    CallAt(c, 0x0018F8D0, 0x007786C4);  // 007786BF call 0x0018F8D0
    SetLow8(c.ecx, uint32_t(R8(c.eax)));  // 007786C4 mov cl, byte ptr [eax]
    c.esp = c.esp + 0x8u;  // 007786C6 add esp, 0x08
    if ((c.ecx & 0xFF) == 0) goto loc_00778706;  // 007786CB jz 0x00778706
    Push(c, c.ecx);  // 007786CD push ecx
    c.eax = c.esp;  // 007786CE mov eax, esp
    W32(c.eax, c.esi);  // 007786D0 mov [eax], esi
    CallAt(c, 0x0018F890, 0x007786D7);  // 007786D2 call 0x0018F890
    c.ecx = R32(c.eax);  // 007786D7 mov ecx, [eax]
    c.esp = c.esp + 0x4u;  // 007786D9 add esp, 0x04
    if (c.ecx != 0x1u) goto loc_00778706;  // 007786DF jnz 0x00778706
    Push(c, 0x40000000u);  // 007786E1 push 0x40000000
    CallAt(c, 0x0011E4F0, 0x007786EB);  // 007786E6 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 007786EB add esp, 0x04
    c.eax = 0x7ECD05EEu;  // 007786EE mov eax, 0x7ECD05EE
    Push(c, c.eax);  // 007786F3 push eax
    Push(c, c.ecx);  // 007786F4 push ecx
    Push(c, c.esp);  // 007786F5 push esp
    CallAt(c, 0x0076B4D0, 0x007786FB);  // 007786F6 call 0x0076B4D0
    c.esp = c.esp + 0x4u;  // 007786FB add esp, 0x04
    CallAt(c, 0x00775110, 0x00778703);  // 007786FE call 0x00775110
    c.esp = c.esp + 0x8u;  // 00778703 add esp, 0x08
loc_00778706:
    c.esi = Pop(c);  // 00778706 pop esi
    return Ret(c);  // 00778707 ret
}

// BroLvl_buchholz_Ev3BarnAttackers_WaitTill_77E720 (0077E720): a piece of BroLvl_buchholz_Ev3BarnAttackers (+0x4C0); the texts ev4_chain3; calls ScriptString_FromText, BroLvl_buchholz_SetSightFlagsLoop, BroLvl_buchholz_OriginsLoop, BroLvl_buchholz_AssignStringArray, Scr_WaitTill, BroLvl_buchholz_HashMapAssignString; the script interface's 0x9221A4
void BroLvl_buchholz_Ev3BarnAttackers_WaitTill_77E720(X86Context& c) {
    Push(c, c.ecx);  // 0077E720 push ecx
    Push(c, c.ecx);  // 0077E721 push ecx
    c.ecx = c.esp;  // 0077E722 mov ecx, esp
    W32(c.esp + 0x4u, c.esp);  // 0077E724 mov [esp+0x04], esp
    Push(c, 0x8216DCu);  // 0077E728 push 0x8216DC
    CallAt(c, 0x0011EB50, 0x0077E732);  // 0077E72D call 0x0011EB50
    CallAt(c, 0x007669E0, 0x0077E737);  // 0077E732 call 0x007669E0
    c.esp = c.esp + 0x4u;  // 0077E737 add esp, 0x04
    c.eax = 0x7ECD05EEu;  // 0077E73A mov eax, 0x7ECD05EE
    Push(c, c.eax);  // 0077E73F push eax
    Push(c, c.ecx);  // 0077E740 push ecx
    Push(c, c.esp);  // 0077E741 push esp
    CallAt(c, 0x0076B4D0, 0x0077E747);  // 0077E742 call 0x0076B4D0
    c.esp = c.esp + 0x4u;  // 0077E747 add esp, 0x04
    CallAt(c, 0x00775110, 0x0077E74F);  // 0077E74A call 0x00775110
    c.ecx = R32(0x922078u);  // 0077E74F mov ecx, [0x00922078]
    SetLow8(c.eax, uint32_t(R8(c.ecx + 0x8A5u)));  // 0077E755 mov al, byte ptr [ecx+0x8A5]
    c.esp = c.esp + 0x8u;  // 0077E75B add esp, 0x08
    if ((c.eax & 0xFF) == 0) {  // 0077E760 jnz 0x0077E77C
        c.eax = 0x6051B4F0u;  // 0077E762 mov eax, 0x6051B4F0
        Push(c, c.eax);  // 0077E767 push eax
        Push(c, c.ecx);  // 0077E768 push ecx
        c.ecx = R32(c.ecx + 0x4u);  // 0077E769 mov ecx, [ecx+0x04]
        c.eax = c.esp;  // 0077E76C mov eax, esp
        W32(c.esp + 0x8u, c.esp);  // 0077E76E mov [esp+0x08], esp
        W32(c.eax, c.ecx);  // 0077E772 mov [eax], ecx
        CallAt(c, 0x0011E570, 0x0077E779);  // 0077E774 call 0x0011E570
        c.esp = c.esp + 0x8u;  // 0077E779 add esp, 0x08
    }
    c.eax = 0xE3C75D90u;  // 0077E77C mov eax, 0xE3C75D90
    c.ecx = 0x1C593687u;  // 0077E781 mov ecx, 0x1C593687
    Push(c, c.eax);  // 0077E786 push eax
    Push(c, c.ecx);  // 0077E787 push ecx
    CallAt(c, 0x0077CB10, 0x0077E78D);  // 0077E788 call 0x0077CB10
    c.edx = R32(0x922078u);  // 0077E78D mov edx, [0x00922078]
    c.eax = R32(c.edx + 0x878u);  // 0077E793 mov eax, [edx+0x878]
    Push(c, 0x80FD56D5u);  // 0077E799 push 0x80FD56D5
    Push(c, c.eax);  // 0077E79E push eax
    CallAt(c, R32(0x9221A4u), 0x0077E7A5);  // 0077E79F call [0x009221A4]
    c.esp = c.esp + 0x14u;  // 0077E7A5 add esp, 0x14
    return Ret(c);  // 0077E7A8 ret
}

// BroLvl_buchholz_RunOn_77EBB0 (0077EBB0): the texts ev2_fence_jumpers; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowers, Scr_Free
void BroLvl_buchholz_RunOn_77EBB0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0077EBB0 sub esp, 0x10
    Push(c, 0x760ED0u);  // 0077EBB3 push 0x760ED0
    c.eax = 0xB9E1265Cu;  // 0077EBB8 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0077EBBD push eax
    Push(c, c.ecx);  // 0077EBBE push ecx
    c.ecx = c.esp;  // 0077EBBF mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077EBC1 mov [esp+0x0C], esp
    Push(c, 0x8216E8u);  // 0077EBC5 push 0x8216E8
    CallAt(c, 0x0011EB50, 0x0077EBCF);  // 0077EBCA call 0x0011EB50
    CallAt(c, 0x0077D260, 0x0077EBD4);  // 0077EBCF call 0x0077D260
    LoadSS(c, 0, R32(0x83EB3Cu));  // 0077EBD4 movss xmm0, dword ptr [0x0083EB3C]
    c.esp = c.esp + 0x8u;  // 0077EBDC add esp, 0x08
    c.eax = c.esp;  // 0077EBDF mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 0077EBE1 mov [esp+0x04], esp
    Push(c, c.ecx);  // 0077EBE5 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 0077EBE6 movss [eax], xmm0
    W32(c.esp + 0x8u, c.esp);  // 0077EBEA mov [esp+0x08], esp
    c.eax = c.esp;  // 0077EBEE mov eax, esp
    Push(c, c.ecx);  // 0077EBF0 push ecx
    c.ecx = c.esp;  // 0077EBF1 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077EBF3 mov [esp+0x0C], esp
    Push(c, 0x8216E8u);  // 0077EBF7 push 0x8216E8
    W32(c.eax, 0x38u);  // 0077EBFC mov dword ptr [eax], 0x38
    CallAt(c, 0x0011EB50, 0x0077EC07);  // 0077EC02 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 0077EC07 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0077EC0B push eax
    CallAt(c, 0x0077E8F0, 0x0077EC11);  // 0077EC0C call 0x0077E8F0
    c.eax = R32(c.esp + 0x14u);  // 0077EC11 mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 0077EC15 add esp, 0x10
    if (c.eax != 0) {  // 0077EC1A jz 0x0077EC25
        Push(c, c.eax);  // 0077EC1C push eax
        CallAt(c, 0x002F5E10, 0x0077EC22);  // 0077EC1D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077EC22 add esp, 0x04
    }
    c.esp = c.esp + 0x10u;  // 0077EC25 add esp, 0x10
    return Ret(c);  // 0077EC28 ret
}

// BroLvl_buchholz_event11_SpawnFinalPanzerGuys_RunOn_77FAB0 (0077FAB0): the texts buchholz_event11::SpawnFinalPanzerGuys, ev11_final_panzer_guys; calls Scr_HashName, BroLvl_buchholz_HashMapFindOrInsertB, ScriptString_FromText, BroLvl_buchholz_SpawnPathFollowersCall_1, Scr_Free; the script interface's 0x9221C0, 0x922540
void BroLvl_buchholz_event11_SpawnFinalPanzerGuys_RunOn_77FAB0(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 0077FAB0 sub esp, 0x10
    Push(c, c.esi);  // 0077FAB3 push esi
    c.eax = c.esp + 0x4u;  // 0077FAB4 lea eax, [esp+0x04]
    Push(c, 0x821804u);  // 0077FAB8 push 0x821804
    Push(c, c.eax);  // 0077FABD push eax
    CallAt(c, 0x0011D890, 0x0077FAC3);  // 0077FABE call 0x0011D890
    c.eax = R32(c.eax);  // 0077FAC3 mov eax, [eax]
    c.esi = R32(c.esp + 0x20u);  // 0077FAC5 mov esi, [esp+0x20]
    Push(c, c.eax);  // 0077FAC9 push eax
    Push(c, 0xE2A210CFu);  // 0077FACA push 0xE2A210CF
    Push(c, c.esi);  // 0077FACF push esi
    CallAt(c, R32(0x9221C0u), 0x0077FAD6);  // 0077FAD0 call [0x009221C0]
    c.eax = 0xA5CEA129u;  // 0077FAD6 mov eax, 0xA5CEA129
    Push(c, 0x760A90u);  // 0077FADB push 0x760A90
    c.ecx = 0xB88A6u;  // 0077FAE0 mov ecx, 0xB88A6
    Push(c, c.eax);  // 0077FAE5 push eax
    Push(c, c.ecx);  // 0077FAE6 push ecx
    CallAt(c, 0x0077ADA0, 0x0077FAEC);  // 0077FAE7 call 0x0077ADA0
    c.esp = c.esp + 0x1Cu;  // 0077FAEC add esp, 0x1C
    W32(c.esp + 0x8u, c.esp);  // 0077FAEF mov [esp+0x08], esp
    c.eax = c.esp;  // 0077FAF3 mov eax, esp
    Push(c, c.ecx);  // 0077FAF5 push ecx
    c.ecx = c.esp;  // 0077FAF6 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 0077FAF8 mov [esp+0x0C], esp
    Push(c, 0x820BFCu);  // 0077FAFC push 0x820BFC
    W32(c.eax, 0x28u);  // 0077FB01 mov dword ptr [eax], 0x28
    CallAt(c, 0x0011EB50, 0x0077FB0C);  // 0077FB07 call 0x0011EB50
    c.ecx = c.esp + 0x10u;  // 0077FB0C lea ecx, [esp+0x10]
    Push(c, c.ecx);  // 0077FB10 push ecx
    CallAt(c, 0x0077F700, 0x0077FB16);  // 0077FB11 call 0x0077F700
    c.eax = R32(c.esp + 0x14u);  // 0077FB16 mov eax, [esp+0x14]
    c.esp = c.esp + 0xCu;  // 0077FB1A add esp, 0x0C
    if (c.eax != 0) {  // 0077FB1F jz 0x0077FB2A
        Push(c, c.eax);  // 0077FB21 push eax
        CallAt(c, 0x002F5E10, 0x0077FB27);  // 0077FB22 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 0077FB27 add esp, 0x04
    }
    Push(c, c.esi);  // 0077FB2A push esi
    CallAt(c, R32(0x922540u), 0x0077FB31);  // 0077FB2B call [0x00922540]
    c.esp = c.esp + 0x4u;  // 0077FB31 add esp, 0x04
    c.esi = Pop(c);  // 0077FB34 pop esi
    c.esp = c.esp + 0x10u;  // 0077FB35 add esp, 0x10
    return Ret(c);  // 0077FB38 ret
}

// BroLvl_buchholz_RunOn_781440 (00781440): calls ScriptString_Copy, BroLvl_buchholz_SpawnPathFollowersCall_1, ScriptString_Release; an SEH frame
void BroLvl_buchholz_RunOn_781440(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 00781440 push 0xFFFFFFFF
    Push(c, 0x3690CDu);  // 00781442 push 0x3690CD
    c.eax = R32(c.fs_base);  // 00781447 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0078144D push eax
    W32(c.fs_base, c.esp);  // 0078144E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x8u;  // 00781455 sub esp, 0x08
    Push(c, c.esi);  // 00781458 push esi
    W32(c.esp + 0x4u, 0x0u);  // 00781459 mov dword ptr [esp+0x04], 0x00
    Push(c, c.ecx);  // 00781461 push ecx
    c.eax = c.esp;  // 00781462 mov eax, esp
    W32(c.esp + 0xCu, c.esp);  // 00781464 mov [esp+0x0C], esp
    Push(c, c.ecx);  // 00781468 push ecx
    W32(c.eax, 0x28u);  // 00781469 mov dword ptr [eax], 0x28
    c.eax = c.esp + 0x28u;  // 0078146F lea eax, [esp+0x28]
    c.ecx = c.esp;  // 00781473 mov ecx, esp
    W32(c.esp + 0x10u, c.esp);  // 00781475 mov [esp+0x10], esp
    Push(c, c.eax);  // 00781479 push eax
    W32(c.esp + 0x20u, 0x1u);  // 0078147A mov dword ptr [esp+0x20], 0x01
    CallAt(c, 0x0011D5E0, 0x00781487);  // 00781482 call 0x0011D5E0
    c.esi = R32(c.esp + 0x24u);  // 00781487 mov esi, [esp+0x24]
    Push(c, c.esi);  // 0078148B push esi
    CallAt(c, 0x0077F700, 0x00781491);  // 0078148C call 0x0077F700
    c.esp = c.esp + 0xCu;  // 00781491 add esp, 0x0C
    c.ecx = c.esp + 0x20u;  // 00781494 lea ecx, [esp+0x20]
    W32(c.esp + 0x4u, 0x1u);  // 00781498 mov dword ptr [esp+0x04], 0x01
    W8(c.esp + 0x14u, uint8_t(0x0u));  // 007814A0 mov byte ptr [esp+0x14], 0x00
    CallAt(c, 0x0011D640, 0x007814AA);  // 007814A5 call 0x0011D640
    c.ecx = R32(c.esp + 0xCu);  // 007814AA mov ecx, [esp+0x0C]
    c.eax = c.esi;  // 007814AE mov eax, esi
    W32(c.fs_base, c.ecx);  // 007814B0 mov fs:[0x00000000], ecx
    c.esi = Pop(c);  // 007814B7 pop esi
    c.esp = c.esp + 0x14u;  // 007814B8 add esp, 0x14
    return Ret(c);  // 007814BB ret
}

// BroLvl_buchholz_RunOn_784000 (00784000): the texts ev2_group7; calls ScriptString_FromText, BroLvl_buchholz_HashString, BroLvl_buchholz_SpawnPathFollowers, Scr_Free
void BroLvl_buchholz_RunOn_784000(X86Context& c) {
    c.esp = c.esp - 0x10u;  // 00784000 sub esp, 0x10
    Push(c, 0x7835B0u);  // 00784003 push 0x7835B0
    c.eax = 0xB9E1265Cu;  // 00784008 mov eax, 0xB9E1265C
    Push(c, c.eax);  // 0078400D push eax
    Push(c, c.ecx);  // 0078400E push ecx
    c.ecx = c.esp;  // 0078400F mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00784011 mov [esp+0x0C], esp
    Push(c, 0x821D5Cu);  // 00784015 push 0x821D5C
    CallAt(c, 0x0011EB50, 0x0078401F);  // 0078401A call 0x0011EB50
    CallAt(c, 0x0077D260, 0x00784024);  // 0078401F call 0x0077D260
    LoadSS(c, 0, R32(0x83EE38u));  // 00784024 movss xmm0, dword ptr [0x0083EE38]
    c.esp = c.esp + 0x8u;  // 0078402C add esp, 0x08
    c.eax = c.esp;  // 0078402F mov eax, esp
    W32(c.esp + 0x4u, c.esp);  // 00784031 mov [esp+0x04], esp
    Push(c, c.ecx);  // 00784035 push ecx
    W32(c.eax, c.xmm[0].u[0]);  // 00784036 movss [eax], xmm0
    W32(c.esp + 0x8u, c.esp);  // 0078403A mov [esp+0x08], esp
    c.eax = c.esp;  // 0078403E mov eax, esp
    Push(c, c.ecx);  // 00784040 push ecx
    c.ecx = c.esp;  // 00784041 mov ecx, esp
    W32(c.esp + 0xCu, c.esp);  // 00784043 mov [esp+0x0C], esp
    Push(c, 0x821D5Cu);  // 00784047 push 0x821D5C
    W32(c.eax, 0x20u);  // 0078404C mov dword ptr [eax], 0x20
    CallAt(c, 0x0011EB50, 0x00784057);  // 00784052 call 0x0011EB50
    c.eax = c.esp + 0x10u;  // 00784057 lea eax, [esp+0x10]
    Push(c, c.eax);  // 0078405B push eax
    CallAt(c, 0x0077E8F0, 0x00784061);  // 0078405C call 0x0077E8F0
    c.eax = R32(c.esp + 0x14u);  // 00784061 mov eax, [esp+0x14]
    c.esp = c.esp + 0x10u;  // 00784065 add esp, 0x10
    if (c.eax != 0) {  // 0078406A jz 0x00784075
        Push(c, c.eax);  // 0078406C push eax
        CallAt(c, 0x002F5E10, 0x00784072);  // 0078406D call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 00784072 add esp, 0x04
    }
    c.esp = c.esp + 0x10u;  // 00784075 add esp, 0x10
    return Ret(c);  // 00784078 ret
}

// BroLvl_buchholz_RunOn_765690 (00765690): a piece of FUN_0066dce0 (+0x90); calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_RunOn_66DD70, 0x0066DD70, of TROINA)
void BroLvl_buchholz_RunOn_765690(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 00765690 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00765696 push 0xFFFFFFFF
    Push(c, 0x367D24u);  // 00765698 push 0x367D24
    Push(c, c.eax);  // 0076569D push eax
    W32(c.fs_base, c.esp);  // 0076569E mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 007656A5 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x24u);  // 007656AA mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 007656AE mov edx, [esp+0x28]
    Push(c, c.eax);  // 007656B2 push eax
    Push(c, c.eax);  // 007656B3 push eax
    c.esp = c.esp - 0xCu;  // 007656B4 sub esp, 0x0C
    c.eax = c.esp;  // 007656B7 mov eax, esp
    W32(c.eax, c.ecx);  // 007656B9 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 007656BB mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 007656BF mov [eax+0x04], edx
    Push(c, c.ecx);  // 007656C2 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 007656C3 mov [eax+0x08], ecx
    c.edx = c.esp + 0x38u;  // 007656C6 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 007656CA mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 007656CC mov [esp+0x3C], esp
    Push(c, c.edx);  // 007656D0 push edx
    W32(c.esp + 0x24u, 0x0u);  // 007656D1 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x007656DE);  // 007656D9 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 007656DE mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 007656E2 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 007656E6 sub esp, 0x0C
    c.eax = c.esp;  // 007656E9 mov eax, esp
    W32(c.eax, c.ecx);  // 007656EB mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 007656ED mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 007656F1 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 007656F4 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 007656F8 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 007656F9 mov [eax+0x08], ecx
    c.eax = c.esp;  // 007656FC mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007656FE mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 00765702 mov [eax], edx
    CallAt(c, 0x00762B70, 0x00765709);  // 00765704 call 0x00762B70
    x86_trap(c, 0x765709, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 00765709 int3
}

// BroLvl_buchholz_RunOn_765710 (00765710): a piece of FUN_0066dce0 (+0x90); calls ScriptString_Copy, FUN_00668e60; an SEH frame; no return of its own (runs on or jumps on) (the same code as BroLvl_troina_RunOn_66DD70, 0x0066DD70, of TROINA)
void BroLvl_buchholz_RunOn_765710(X86Context& c) {
    const uint32_t x86_frame = c.esp;
    try {
    c.eax = R32(c.fs_base);  // 00765710 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00765716 push 0xFFFFFFFF
    Push(c, 0x367D36u);  // 00765718 push 0x367D36
    Push(c, c.eax);  // 0076571D push eax
    W32(c.fs_base, c.esp);  // 0076571E mov fs:[0x00000000], esp
    c.eax = R32(0x922EB4u);  // 00765725 mov eax, [0x00922EB4]
    c.ecx = R32(c.esp + 0x24u);  // 0076572A mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 0076572E mov edx, [esp+0x28]
    Push(c, c.eax);  // 00765732 push eax
    Push(c, c.eax);  // 00765733 push eax
    c.esp = c.esp - 0xCu;  // 00765734 sub esp, 0x0C
    c.eax = c.esp;  // 00765737 mov eax, esp
    W32(c.eax, c.ecx);  // 00765739 mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0076573B mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 0076573F mov [eax+0x04], edx
    Push(c, c.ecx);  // 00765742 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00765743 mov [eax+0x08], ecx
    c.edx = c.esp + 0x38u;  // 00765746 lea edx, [esp+0x38]
    c.ecx = c.esp;  // 0076574A mov ecx, esp
    W32(c.esp + 0x3Cu, c.esp);  // 0076574C mov [esp+0x3C], esp
    Push(c, c.edx);  // 00765750 push edx
    W32(c.esp + 0x24u, 0x0u);  // 00765751 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5E0, 0x0076575E);  // 00765759 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x2Cu);  // 0076575E mov ecx, [esp+0x2C]
    c.edx = R32(c.esp + 0x30u);  // 00765762 mov edx, [esp+0x30]
    c.esp = c.esp - 0xCu;  // 00765766 sub esp, 0x0C
    c.eax = c.esp;  // 00765769 mov eax, esp
    W32(c.eax, c.ecx);  // 0076576B mov [eax], ecx
    c.ecx = R32(c.esp + 0x40u);  // 0076576D mov ecx, [esp+0x40]
    W32(c.eax + 0x4u, c.edx);  // 00765771 mov [eax+0x04], edx
    c.edx = R32(c.esp + 0x34u);  // 00765774 mov edx, [esp+0x34]
    Push(c, c.ecx);  // 00765778 push ecx
    W32(c.eax + 0x8u, c.ecx);  // 00765779 mov [eax+0x08], ecx
    c.eax = c.esp;  // 0076577C mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 0076577E mov [esp+0x4C], esp
    W32(c.eax, c.edx);  // 00765782 mov [eax], edx
    CallAt(c, 0x00762B70, 0x00765789);  // 00765784 call 0x00762B70
    x86_trap(c, 0x765789, "int3"); } catch (const X86Resume& r) { if (r.esp >= x86_frame) throw; x86_resume(c, kernel::g_base, r); }  // 00765789 int3
}

// BroLvl_buchholz_RunOn_767770 (00767770): a piece of FUN_00430b00 (+0xA0); calls ScriptString_Copy, BroScr_AnimSingleAtNode, Scr_Free, ScriptString_Release; an SEH frame (the same code as BroLvl_prologue_RunOn_430BA0, 0x00430BA0, of PROLOGUE)
void BroLvl_buchholz_RunOn_767770(X86Context& c) {
    uint32_t ua = 0;
    c.eax = R32(c.fs_base);  // 00767770 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 00767776 push 0xFFFFFFFF
    Push(c, 0x367F74u);  // 00767778 push 0x367F74
    Push(c, c.eax);  // 0076777D push eax
    W32(c.fs_base, c.esp);  // 0076777E mov fs:[0x00000000], esp
    c.eax = R32(c.esp + 0x30u);  // 00767785 mov eax, [esp+0x30]
    c.edx = R32(c.esp + 0x28u);  // 00767789 mov edx, [esp+0x28]
    Push(c, c.eax);  // 0076778D push eax
    Push(c, c.ecx);  // 0076778E push ecx
    c.ecx = R32(c.esp + 0x34u);  // 0076778F mov ecx, [esp+0x34]
    c.eax = c.esp;  // 00767793 mov eax, esp
    W32(c.esp + 0x38u, c.esp);  // 00767795 mov [esp+0x38], esp
    Push(c, c.edx);  // 00767799 push edx
    Push(c, c.ecx);  // 0076779A push ecx
    W32(c.eax, c.ecx);  // 0076779B mov [eax], ecx
    c.eax = c.esp + 0x34u;  // 0076779D lea eax, [esp+0x34]
    c.ecx = c.esp;  // 007677A1 mov ecx, esp
    W32(c.esp + 0x40u, c.esp);  // 007677A3 mov [esp+0x40], esp
    Push(c, c.eax);  // 007677A7 push eax
    W32(c.esp + 0x1Cu, 0x1u);  // 007677A8 mov dword ptr [esp+0x1C], 0x01
    CallAt(c, 0x0011D5E0, 0x007677B5);  // 007677B0 call 0x0011D5E0
    c.ecx = R32(c.esp + 0x30u);  // 007677B5 mov ecx, [esp+0x30]
    Push(c, c.ecx);  // 007677B9 push ecx
    c.edx = c.esp + 0x28u;  // 007677BA lea edx, [esp+0x28]
    Push(c, c.edx);  // 007677BE push edx
    Push(c, c.ecx);  // 007677BF push ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 007677C0 mov ecx, [esp+0x2C]
    c.eax = c.esp;  // 007677C4 mov eax, esp
    W32(c.esp + 0x4Cu, c.esp);  // 007677C6 mov [esp+0x4C], esp
    W32(c.eax, c.ecx);  // 007677CA mov [eax], ecx
    CallAt(c, 0x001784C0, 0x007677D1);  // 007677CC call 0x001784C0
    c.eax = R32(c.esp + 0x30u);  // 007677D1 mov eax, [esp+0x30]
    c.esp = c.esp + 0x1Cu;  // 007677D5 add esp, 0x1C
    ua = c.eax;
    W8(c.esp + 0x8u, uint8_t(0x0u));  // 007677DA mov byte ptr [esp+0x08], 0x00
    if (ua != 0) {  // 007677DF jz 0x007677EA
        Push(c, c.eax);  // 007677E1 push eax
        CallAt(c, 0x002F5E10, 0x007677E7);  // 007677E2 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 007677E7 add esp, 0x04
    }
    c.ecx = c.esp + 0x24u;  // 007677EA lea ecx, [esp+0x24]
    W32(c.esp + 0x8u, 0xFFFFFFFFu);  // 007677EE mov dword ptr [esp+0x08], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x007677FB);  // 007677F6 call 0x0011D640
    c.ecx = R32(c.esp);  // 007677FB mov ecx, [esp]
    W32(c.fs_base, c.ecx);  // 007677FE mov fs:[0x00000000], ecx
    c.esp = c.esp + 0xCu;  // 00767805 add esp, 0x0C
    return Ret(c);  // 00767808 ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(00760790) { decomp::BroLvl_buchholz_Wait_760790(ctx); }
DECOMP_FUNC(00762950) { decomp::BroLvl_buchholz_RunOn_762950(ctx); }
DECOMP_FUNC(0076CF40) { decomp::BroLvl_buchholz_WaitTill_76CF40(ctx); }
DECOMP_FUNC(00772350) { decomp::BroLvl_buchholz_WaitNotify_772350(ctx); }
DECOMP_FUNC(007786B0) { decomp::BroLvl_buchholz_Wait_7786B0(ctx); }
DECOMP_FUNC(0077E720) { decomp::BroLvl_buchholz_Ev3BarnAttackers_WaitTill_77E720(ctx); }
DECOMP_FUNC(0077EBB0) { decomp::BroLvl_buchholz_RunOn_77EBB0(ctx); }
DECOMP_FUNC(0077FAB0) { decomp::BroLvl_buchholz_event11_SpawnFinalPanzerGuys_RunOn_77FAB0(ctx); }
DECOMP_FUNC(00781440) { decomp::BroLvl_buchholz_RunOn_781440(ctx); }
DECOMP_FUNC(00784000) { decomp::BroLvl_buchholz_RunOn_784000(ctx); }
DECOMP_FUNC(00765690) { decomp::BroLvl_buchholz_RunOn_765690(ctx); }
DECOMP_FUNC(00765710) { decomp::BroLvl_buchholz_RunOn_765710(ctx); }
DECOMP_FUNC(00767770) { decomp::BroLvl_buchholz_RunOn_767770(ctx); }
