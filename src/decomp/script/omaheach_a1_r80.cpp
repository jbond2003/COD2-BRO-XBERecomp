// script / OMAHEACH mission section, agent 1 round 80: omaheach level script functions (one per code shape; the functions of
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

// BroLvl_omaha_beach_TankKiller_WaitNotifyLoop_69A430 (0069A430): the texts tank_killer, script_origin, targetname, dozer_die, smk_trail_rocket, finished spawning, MONS1_Event4_PFaust_FIRE, tk_safe; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_Wait, Scr_WaitTill; the script interface's 0x9221C4, 0x922B20, 0x9222F0, 0x9221D0, 0x922AF0, 0x922794, 0x9221DC, 0x922520, 0x922214, 0x922D0C, 0x922DF4, 0x922B94, 0x922D14, 0x922540, 0x9221CC, 0x922688, 0x922D24; a loop; an SEH frame
void BroLvl_omaha_beach_TankKiller_WaitNotifyLoop_69A430(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069A430 push 0xFFFFFFFF
    Push(c, 0x35BF46u);  // 0069A432 push 0x35BF46
    c.eax = R32(c.fs_base);  // 0069A437 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069A43D push eax
    W32(c.fs_base, c.esp);  // 0069A43E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 0069A445 sub esp, 0x2C
    Push(c, c.ebx);  // 0069A448 push ebx
    Push(c, c.ebp);  // 0069A449 push ebp
    Push(c, c.esi);  // 0069A44A push esi
    Push(c, c.edi);  // 0069A44B push edi
    Push(c, 0x81638Cu);  // 0069A44C push 0x81638C
    c.ecx = c.esp + 0x14u;  // 0069A451 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069A45A);  // 0069A455 call 0x0011EB50
    Push(c, 0x0u);  // 0069A45A push 0x00
    Push(c, 0x0u);  // 0069A45C push 0x00
    Push(c, 0x0u);  // 0069A45E push 0x00
    c.eax = c.esp + 0x1Cu;  // 0069A460 lea eax, [esp+0x1C]
    Push(c, 0xD786B4Cu);  // 0069A464 push 0xD786B4C
    Push(c, c.eax);  // 0069A469 push eax
    W32(c.esp + 0x58u, 0x0u);  // 0069A46A mov dword ptr [esp+0x58], 0x00
    CallAt(c, R32(0x9221C4u), 0x0069A478);  // 0069A472 call [0x009221C4]
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 0069A478 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069A47B add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069A47E lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0069A482 mov esi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0069A484 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A48D);  // 0069A488 call 0x0011D640
    Push(c, 0x83AB88u);  // 0069A48D push 0x83AB88
    c.ecx = c.esp + 0x14u;  // 0069A492 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x0069A49B);  // 0069A496 call 0x0011EB50
    c.ecx = c.esp + 0x30u;  // 0069A49B lea ecx, [esp+0x30]
    Push(c, c.esi);  // 0069A49F push esi
    Push(c, c.ecx);  // 0069A4A0 push ecx
    W32(c.esp + 0x4Cu, 0x1u);  // 0069A4A1 mov dword ptr [esp+0x4C], 0x01
    CallAt(c, R32(0x922B20u), 0x0069A4AF);  // 0069A4A9 call [0x00922B20]
    c.edx = R32(c.eax);  // 0069A4AF mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0069A4B1 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069A4B5 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0069A4B8 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069A4BC mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0069A4BF push 0x00
    c.eax = c.esp + 0x30u;  // 0069A4C1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 0069A4C5 push eax
    c.ecx = c.esp + 0x20u;  // 0069A4C6 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069A4CA push ecx
    W32(c.esp + 0x40u, c.edx);  // 0069A4CB mov [esp+0x40], edx
    CallAt(c, R32(0x9222F0u), 0x0069A4D5);  // 0069A4CF call [0x009222F0]
    c.esp = c.esp + 0x14u;  // 0069A4D5 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 0069A4D8 lea ecx, [esp+0x10]
    c.edi = c.eax;  // 0069A4DC mov edi, eax
    W32(c.esp + 0x44u, c.ebp);  // 0069A4DE mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A4E7);  // 0069A4E2 call 0x0011D640
    Push(c, 0x82DDA8u);  // 0069A4E7 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 0069A4EC lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069A4F5);  // 0069A4F0 call 0x0011EB50
    Push(c, 0x816380u);  // 0069A4F5 push 0x816380
    c.ecx = c.esp + 0x14u;  // 0069A4FA lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, 0x2u);  // 0069A4FE mov dword ptr [esp+0x48], 0x02
    CallAt(c, 0x0011EB50, 0x0069A50B);  // 0069A506 call 0x0011EB50
    Push(c, 0x0u);  // 0069A50B push 0x00
    Push(c, 0x0u);  // 0069A50D push 0x00
    c.edx = c.esp + 0x1Cu;  // 0069A50F lea edx, [esp+0x1C]
    Push(c, c.edx);  // 0069A513 push edx
    c.eax = c.esp + 0x1Cu;  // 0069A514 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 0069A518 push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 0069A519 mov byte ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221D0u), 0x0069A524);  // 0069A51E call [0x009221D0]
    c.esp = c.esp + 0x10u;  // 0069A524 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 0069A527 lea ecx, [esp+0x10]
    c.ebx = c.eax;  // 0069A52B mov ebx, eax
    W8(c.esp + 0x44u, uint8_t(0x2u));  // 0069A52D mov byte ptr [esp+0x44], 0x02
    CallAt(c, 0x0011D640, 0x0069A537);  // 0069A532 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 0069A537 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0069A53B mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A544);  // 0069A53F call 0x0011D640
    c.ecx = c.esp + 0x30u;  // 0069A544 lea ecx, [esp+0x30]
    Push(c, c.ebx);  // 0069A548 push ebx
    Push(c, c.ecx);  // 0069A549 push ecx
    CallAt(c, R32(0x922AF0u), 0x0069A550);  // 0069A54A call [0x00922AF0]
    c.edx = R32(c.eax);  // 0069A550 mov edx, [eax]
    W32(c.esp + 0x2Cu, c.edx);  // 0069A552 mov [esp+0x2C], edx
    c.ecx = R32(c.eax + 0x4u);  // 0069A556 mov ecx, [eax+0x04]
    W32(c.esp + 0x30u, c.ecx);  // 0069A559 mov [esp+0x30], ecx
    c.edx = R32(c.eax + 0x8u);  // 0069A55D mov edx, [eax+0x08]
    Push(c, 0x0u);  // 0069A560 push 0x00
    Push(c, 0x0u);  // 0069A562 push 0x00
    Push(c, 0x40000000u);  // 0069A564 push 0x40000000
    c.eax = c.esp + 0x38u;  // 0069A569 lea eax, [esp+0x38]
    Push(c, c.eax);  // 0069A56D push eax
    Push(c, c.edi);  // 0069A56E push edi
    W32(c.esp + 0x48u, c.edx);  // 0069A56F mov [esp+0x48], edx
    CallAt(c, R32(0x922794u), 0x0069A579);  // 0069A573 call [0x00922794]
    c.esp = c.esp + 0x1Cu;  // 0069A579 add esp, 0x1C
    Push(c, 0x81636Cu);  // 0069A57C push 0x81636C
    c.ecx = c.esp + 0x18u;  // 0069A581 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069A58A);  // 0069A585 call 0x0011EB50
    Push(c, 0x0u);  // 0069A58A push 0x00
    Push(c, 0x0u);  // 0069A58C push 0x00
    Push(c, 0x0u);  // 0069A58E push 0x00
    c.ecx = c.esp + 0x20u;  // 0069A590 lea ecx, [esp+0x20]
    Push(c, c.ecx);  // 0069A594 push ecx
    Push(c, c.edi);  // 0069A595 push edi
    W32(c.esp + 0x58u, 0x4u);  // 0069A596 mov dword ptr [esp+0x58], 0x04
    CallAt(c, R32(0x9221DCu), 0x0069A5A4);  // 0069A59E call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069A5A4 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0069A5A7 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0069A5AB mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A5B4);  // 0069A5AF call 0x0011D640
    Push(c, 0x0u);  // 0069A5B4 push 0x00
    Push(c, c.esi);  // 0069A5B6 push esi
    CallAt(c, R32(0x922520u), 0x0069A5BD);  // 0069A5B7 call [0x00922520]
    c.esp = c.esp + 0x8u;  // 0069A5BD add esp, 0x08
    Push(c, 0x7F6000u);  // 0069A5C0 push 0x7F6000
    Push(c, c.ecx);  // 0069A5C5 push ecx
    c.esi = c.eax;  // 0069A5C6 mov esi, eax
    c.eax = c.esp;  // 0069A5C8 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069A5CA mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0069A5CE mov [eax], esi
    CallAt(c, 0x0011E750, 0x0069A5D5);  // 0069A5D0 call 0x0011E750
    Push(c, c.esi);  // 0069A5D5 push esi
    CallAt(c, R32(0x922214u), 0x0069A5DC);  // 0069A5D6 call [0x00922214]
    c.esp = c.esp + 0xCu;  // 0069A5DC add esp, 0x0C
    if (c.eax != 0) {  // 0069A5E1 jz 0x0069A613
        Push(c, 0x459C4000u);  // 0069A5E3 push 0x459C4000
        Push(c, c.esi);  // 0069A5E8 push esi
        CallAt(c, R32(0x922D0Cu), 0x0069A5EF);  // 0069A5E9 call [0x00922D0C]
        Push(c, 0x41800000u);  // 0069A5EF push 0x41800000
        Push(c, c.esi);  // 0069A5F4 push esi
        CallAt(c, R32(0x922DF4u), 0x0069A5FB);  // 0069A5F5 call [0x00922DF4]
        Push(c, 0x1F4u);  // 0069A5FB push 0x1F4
        Push(c, c.esi);  // 0069A600 push esi
        CallAt(c, R32(0x922B94u), 0x0069A607);  // 0069A601 call [0x00922B94]
        Push(c, 0x1u);  // 0069A607 push 0x01
        Push(c, c.esi);  // 0069A609 push esi
        CallAt(c, R32(0x922D14u), 0x0069A610);  // 0069A60A call [0x00922D14]
        c.esp = c.esp + 0x20u;  // 0069A610 add esp, 0x20
    }
    c.ebx = 0x2u;  // 0069A613 mov ebx, 0x02
    goto loc_0069A620;  // 0069A618 jmp 0x0069A620
loc_0069A620:
    Push(c, 0x816350u);  // 0069A620 push 0x816350
    c.ecx = c.esp + 0x18u;  // 0069A625 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x0069A62E);  // 0069A629 call 0x0011EB50
    Push(c, 0x0u);  // 0069A62E push 0x00
    Push(c, 0x0u);  // 0069A630 push 0x00
    Push(c, 0x0u);  // 0069A632 push 0x00
    c.edx = c.esp + 0x20u;  // 0069A634 lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069A638 push edx
    Push(c, c.edi);  // 0069A639 push edi
    W32(c.esp + 0x58u, 0x5u);  // 0069A63A mov dword ptr [esp+0x58], 0x05
    CallAt(c, R32(0x9221DCu), 0x0069A648);  // 0069A642 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 0069A648 add esp, 0x14
    c.ecx = c.esp + 0x14u;  // 0069A64B lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, c.ebp);  // 0069A64F mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A658);  // 0069A653 call 0x0011D640
    Push(c, 0x3F000000u);  // 0069A658 push 0x3F000000
    CallAt(c, 0x0011E4F0, 0x0069A662);  // 0069A65D call 0x0011E4F0
    c.xmm[0].f[0] = float(int32_t(c.ebx));  // 0069A662 cvtsi2ss xmm0, ebx
    c.xmm[0].f[0] = c.xmm[0].f[0] - F(0x83EB24u);  // 0069A666 subss xmm0, [0x0083EB24]
    c.eax = 0u;  // 0069A66E xor eax, eax
    c.esp = c.esp + 0x4u;  // 0069A670 add esp, 0x04
    c.ebx = uint32_t(sse_cvtt(c.xmm[0].f[0]));  // 0069A673 cvttss2si ebx, xmm0
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 0069A679 setnle al
    if (c.eax != 0) goto loc_0069A620;  // 0069A67E jnz 0x0069A620
    Push(c, c.edi);  // 0069A680 push edi
    CallAt(c, R32(0x922540u), 0x0069A687);  // 0069A681 call [0x00922540]
    Push(c, 0x3F800000u);  // 0069A687 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069A691);  // 0069A68C call 0x0011E4F0
    c.esp = c.esp + 0x8u;  // 0069A691 add esp, 0x08
    Push(c, 0x82DDA8u);  // 0069A694 push 0x82DDA8
    c.ecx = c.esp + 0x20u;  // 0069A699 lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x0069A6A2);  // 0069A69D call 0x0011EB50
    c.ebx = 0x6u;  // 0069A6A2 mov ebx, 0x06
    Push(c, 0x816348u);  // 0069A6A7 push 0x816348
    c.ecx = c.esp + 0x1Cu;  // 0069A6AC lea ecx, [esp+0x1C]
    W32(c.esp + 0x48u, c.ebx);  // 0069A6B0 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x0069A6B9);  // 0069A6B4 call 0x0011EB50
    Push(c, 0x0u);  // 0069A6B9 push 0x00
    Push(c, 0x0u);  // 0069A6BB push 0x00
    c.eax = c.esp + 0x24u;  // 0069A6BD lea eax, [esp+0x24]
    Push(c, c.eax);  // 0069A6C1 push eax
    c.ecx = c.esp + 0x24u;  // 0069A6C2 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 0069A6C6 push ecx
    W8(c.esp + 0x54u, uint8_t(0x7u));  // 0069A6C7 mov byte ptr [esp+0x54], 0x07
    CallAt(c, R32(0x9221CCu), 0x0069A6D2);  // 0069A6CC call [0x009221CC]
    c.esp = c.esp + 0x10u;  // 0069A6D2 add esp, 0x10
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x20u, c.eax);  // 0069A6D7 mov [esp+0x20], eax
    if (ua == ub) {  // 0069A6DB jnz 0x0069A6E5
        W32(c.esp + 0x20u, 0x0u);  // 0069A6DD mov dword ptr [esp+0x20], 0x00
    }
    c.ecx = c.esp + 0x18u;  // 0069A6E5 lea ecx, [esp+0x18]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 0069A6E9 mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x0069A6F2);  // 0069A6ED call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 0069A6F2 lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, c.ebp);  // 0069A6F6 mov [esp+0x44], ebp
    CallAt(c, 0x0011D640, 0x0069A6FF);  // 0069A6FA call 0x0011D640
    c.edx = c.esp + 0x20u;  // 0069A6FF lea edx, [esp+0x20]
    Push(c, c.edx);  // 0069A703 push edx
    Push(c, c.esi);  // 0069A704 push esi
    CallAt(c, R32(0x922688u), 0x0069A70B);  // 0069A705 call [0x00922688]
    c.esp = c.esp + 0x8u;  // 0069A70B add esp, 0x08
    c.eax = 0x32304Cu;  // 0069A70E mov eax, 0x32304C
    Push(c, c.eax);  // 0069A713 push eax
    Push(c, c.ecx);  // 0069A714 push ecx
    c.eax = c.esp;  // 0069A715 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069A717 mov [esp+0x1C], esp
    W32(c.eax, c.esi);  // 0069A71B mov [eax], esi
    CallAt(c, 0x0011E570, 0x0069A722);  // 0069A71D call 0x0011E570
    Push(c, 0x96u);  // 0069A722 push 0x96
    Push(c, c.esi);  // 0069A727 push esi
    CallAt(c, R32(0x922B94u), 0x0069A72E);  // 0069A728 call [0x00922B94]
    Push(c, 0x0u);  // 0069A72E push 0x00
    Push(c, c.esi);  // 0069A730 push esi
    CallAt(c, R32(0x922D14u), 0x0069A737);  // 0069A731 call [0x00922D14]
    Push(c, 0x0u);  // 0069A737 push 0x00
    Push(c, c.esi);  // 0069A739 push esi
    CallAt(c, R32(0x922D24u), 0x0069A740);  // 0069A73A call [0x00922D24]
    c.ecx = R32(c.esp + 0x5Cu);  // 0069A740 mov ecx, [esp+0x5C]
    c.esp = c.esp + 0x20u;  // 0069A744 add esp, 0x20
    c.edi = Pop(c);  // 0069A747 pop edi
    c.esi = Pop(c);  // 0069A748 pop esi
    c.ebp = Pop(c);  // 0069A749 pop ebp
    W32(c.fs_base, c.ecx);  // 0069A74A mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069A751 pop ebx
    c.esp = c.esp + 0x38u;  // 0069A752 add esp, 0x38
    return Ret(c);  // 0069A755 ret
}

// BroLvl_omaha_beach_CheckBunkerKills_WaitNotify_69CAA0 (0069CAA0): the texts trigger, ^1 CHECKING BUNKER KILLS!!!, OMA_Big_Water_explo, higgins_blow, OMA_E01L12_HAW_WeLostABoa, double, ^1 double KILLS!!!, OMA_E01L13_HAW_WeLostAnot; calls ScrWait_NotifyName, ScrCall_SendGameMessageBoldCStr_LIBEATOR, ScriptString_FromText, ScriptString_Release, Scr_Wait, Scr_HashName, ScrHandle_GetString2C28, ScriptString_Equals, ScrCall_SendGameMessageBoldCStr_GELA; the script interface's 0x922188, 0x9221DC, 0x9221A4, 0x92220C, 0x922230; an SEH frame
void BroLvl_omaha_beach_CheckBunkerKills_WaitNotify_69CAA0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 0069CAA0 push 0xFFFFFFFF
    Push(c, 0x35C25Eu);  // 0069CAA2 push 0x35C25E
    c.eax = R32(c.fs_base);  // 0069CAA7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 0069CAAD push eax
    W32(c.fs_base, c.esp);  // 0069CAAE mov fs:[0x00000000], esp
    c.esp = c.esp - 0xCu;  // 0069CAB5 sub esp, 0x0C
    Push(c, c.ebx);  // 0069CAB8 push ebx
    W32(c.esp + 0x4u, 0x0u);  // 0069CAB9 mov dword ptr [esp+0x04], 0x00
    c.eax = R32(0x921F94u);  // 0069CAC1 mov eax, [0x00921F94]
    ua = c.eax;
    Push(c, c.esi);  // 0069CAC8 push esi
    Push(c, c.edi);  // 0069CAC9 push edi
    if (ua != 0) {  // 0069CACA jz 0x0069CAD1
        c.eax = c.eax + 0x4u;  // 0069CACC add eax, 0x04
        goto loc_0069CAD3;  // 0069CACF jmp 0x0069CAD3
    }
    c.eax = 0u;  // 0069CAD1 xor eax, eax
loc_0069CAD3:
    c.eax = R32(c.eax);  // 0069CAD3 mov eax, [eax]
    Push(c, 0x47B05CA0u);  // 0069CAD5 push 0x47B05CA0
    Push(c, c.eax);  // 0069CADA push eax
    CallAt(c, R32(0x922188u), 0x0069CAE1);  // 0069CADB call [0x00922188]
    c.esp = c.esp + 0x8u;  // 0069CAE1 add esp, 0x08
    Push(c, 0x83AA58u);  // 0069CAE4 push 0x83AA58
    Push(c, c.ecx);  // 0069CAE9 push ecx
    c.ecx = R32(c.esp + 0x30u);  // 0069CAEA mov ecx, [esp+0x30]
    c.eax = c.esp;  // 0069CAEE mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 0069CAF0 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 0069CAF4 mov [eax], ecx
    CallAt(c, 0x0011E750, 0x0069CAFB);  // 0069CAF6 call 0x0011E750
    Push(c, 0x8169D0u);  // 0069CAFB push 0x8169D0
    CallAt(c, 0x005B45B0, 0x0069CB05);  // 0069CB00 call 0x005B45B0
    c.eax = R32(0x921F94u);  // 0069CB05 mov eax, [0x00921F94]
    c.esi = R32(c.eax + 0xA54u);  // 0069CB0A mov esi, [eax+0xA54]
    c.esp = c.esp + 0xCu;  // 0069CB10 add esp, 0x0C
    c.esi = c.esi + 1u;  // 0069CB13 inc esi
    W32(c.eax + 0xA54u, c.esi);  // 0069CB14 mov [eax+0xA54], esi
    c.edx = R32(0x921F94u);  // 0069CB1A mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0xA54u);  // 0069CB20 mov eax, [edx+0xA54]
    c.ecx = 0u;  // 0069CB26 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(0x4u)) ? 1u : 0u);  // 0069CB2B setl cl
    c.eax = c.ecx;  // 0069CB2E mov eax, ecx
    if (c.eax == 0) goto loc_0069CD29;  // 0069CB32 jz 0x0069CD29
    Push(c, 0x8169BCu);  // 0069CB38 push 0x8169BC
    c.ecx = c.esp + 0x10u;  // 0069CB3D lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069CB46);  // 0069CB41 call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069CB46 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8BCu);  // 0069CB4C mov eax, [edx+0x8BC]
    Push(c, 0x0u);  // 0069CB52 push 0x00
    Push(c, 0x0u);  // 0069CB54 push 0x00
    Push(c, 0x0u);  // 0069CB56 push 0x00
    c.ecx = c.esp + 0x18u;  // 0069CB58 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 0069CB5C push ecx
    Push(c, c.eax);  // 0069CB5D push eax
    W32(c.esp + 0x34u, 0x0u);  // 0069CB5E mov dword ptr [esp+0x34], 0x00
    CallAt(c, R32(0x9221DCu), 0x0069CB6C);  // 0069CB66 call [0x009221DC]
    c.edi = c.edi | 0xFFFFFFFFu;  // 0069CB6C or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 0069CB6F add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 0069CB72 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 0069CB76 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0069CB7F);  // 0069CB7A call 0x0011D640
    Push(c, 0x3F800000u);  // 0069CB7F push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x0069CB89);  // 0069CB84 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 0069CB89 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 0069CB8E add esp, 0x04
    if (c.eax != 0) {  // 0069CB93 jz 0x0069CB9A
        c.esi = c.eax + 0x4u;  // 0069CB95 lea esi, [eax+0x04]
        goto loc_0069CB9C;  // 0069CB98 jmp 0x0069CB9C
    }
    c.esi = 0u;  // 0069CB9A xor esi, esi
loc_0069CB9C:
    c.edx = c.esp + 0x14u;  // 0069CB9C lea edx, [esp+0x14]
    Push(c, 0x8169ACu);  // 0069CBA0 push 0x8169AC
    Push(c, c.edx);  // 0069CBA5 push edx
    CallAt(c, 0x0011D890, 0x0069CBAB);  // 0069CBA6 call 0x0011D890
    c.eax = R32(c.eax);  // 0069CBAB mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069CBAD mov ecx, [esi]
    Push(c, c.eax);  // 0069CBAF push eax
    Push(c, c.ecx);  // 0069CBB0 push ecx
    CallAt(c, R32(0x9221A4u), 0x0069CBB7);  // 0069CBB1 call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0069CBB7 add esp, 0x10
    Push(c, 0x816990u);  // 0069CBBA push 0x816990
    c.ecx = c.esp + 0x10u;  // 0069CBBF lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x0069CBC8);  // 0069CBC3 call 0x0011EB50
    c.eax = R32(0x921F94u);  // 0069CBC8 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x840u);  // 0069CBCD mov eax, [eax+0x840]
    Push(c, 0x0u);  // 0069CBD3 push 0x00
    Push(c, 0x4DC7AA96u);  // 0069CBD5 push 0x4DC7AA96
    c.ecx = c.esp + 0x14u;  // 0069CBDA lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 0069CBDE push ecx
    c.ebx = 0x1u;  // 0069CBDF mov ebx, 0x01
    Push(c, c.eax);  // 0069CBE4 push eax
    W32(c.esp + 0x30u, c.ebx);  // 0069CBE5 mov [esp+0x30], ebx
    CallAt(c, R32(0x92220Cu), 0x0069CBEF);  // 0069CBE9 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069CBEF add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 0069CBF2 lea ecx, [esp+0x0C]
    W32(c.esp + 0x20u, c.edi);  // 0069CBF6 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0069CBFF);  // 0069CBFA call 0x0011D640
    c.edx = c.esp + 0x14u;  // 0069CBFF lea edx, [esp+0x14]
    Push(c, c.edx);  // 0069CC03 push edx
    c.ecx = c.esp + 0x2Cu;  // 0069CC04 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011A0D0, 0x0069CC0D);  // 0069CC08 call 0x0011A0D0
    ua = R32(c.eax); ub = 0x0u;
    c.esi = 0x2u;  // 0069CC10 mov esi, 0x02
    W32(c.esp + 0x20u, c.esi);  // 0069CC15 mov [esp+0x20], esi
    W32(c.esp + 0xCu, c.ebx);  // 0069CC19 mov [esp+0x0C], ebx
    if (ua != ub) {  // 0069CC1D jz 0x0069CC51
        c.eax = c.esp + 0x10u;  // 0069CC1F lea eax, [esp+0x10]
        Push(c, c.eax);  // 0069CC23 push eax
        c.ecx = c.esp + 0x2Cu;  // 0069CC24 lea ecx, [esp+0x2C]
        CallAt(c, 0x0011A0D0, 0x0069CC2D);  // 0069CC28 call 0x0011A0D0
        c.ebx = 0x3u;  // 0069CC2D mov ebx, 0x03
        Push(c, 0x816988u);  // 0069CC32 push 0x816988
        Push(c, c.eax);  // 0069CC37 push eax
        W32(c.esp + 0x28u, c.ebx);  // 0069CC38 mov [esp+0x28], ebx
        W32(c.esp + 0x14u, c.ebx);  // 0069CC3C mov [esp+0x14], ebx
        CallAt(c, 0x0011D7C0, 0x0069CC45);  // 0069CC40 call 0x0011D7C0
        c.esp = c.esp + 0x8u;  // 0069CC45 add esp, 0x08
        ua = (c.eax & 0xFF);
        W8(c.esp + 0x28u, uint8_t(0x1u));  // 0069CC4A mov byte ptr [esp+0x28], 0x01
        if (ua != 0) goto loc_0069CC56;  // 0069CC4F jnz 0x0069CC56
    }
    W8(c.esp + 0x28u, uint8_t(0x0u));  // 0069CC51 mov byte ptr [esp+0x28], 0x00
loc_0069CC56:
    ua = (c.ebx & 0xFF); ub = 0x2u;
    W32(c.esp + 0x20u, c.esi);  // 0069CC59 mov [esp+0x20], esi
    if ((ua & ub) != 0) {  // 0069CC5D jz 0x0069CC6F
        c.ebx = c.ebx & 0xFFFFFFFDu;  // 0069CC5F and ebx, 0xFFFFFFFD
        c.ecx = c.esp + 0x10u;  // 0069CC62 lea ecx, [esp+0x10]
        W32(c.esp + 0xCu, c.ebx);  // 0069CC66 mov [esp+0x0C], ebx
        CallAt(c, 0x0011D640, 0x0069CC6F);  // 0069CC6A call 0x0011D640
    }
    ua = (c.ebx & 0xFF); ub = 0x1u;
    W32(c.esp + 0x20u, c.edi);  // 0069CC72 mov [esp+0x20], edi
    if ((ua & ub) != 0) {  // 0069CC76 jz 0x0069CC81
        c.ecx = c.esp + 0x14u;  // 0069CC78 lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x0069CC81);  // 0069CC7C call 0x0011D640
    }
    SetLow8(c.eax, uint32_t(R8(c.esp + 0x28u)));  // 0069CC81 mov al, byte ptr [esp+0x28]
    if ((c.eax & 0xFF) == 0) goto loc_0069CD29;  // 0069CC87 jz 0x0069CD29
    Push(c, 0x816974u);  // 0069CC8D push 0x816974
    CallAt(c, 0x006025B0, 0x0069CC97);  // 0069CC92 call 0x006025B0
    Push(c, 0x3F800000u);  // 0069CC97 push 0x3F800000
    CallAt(c, R32(0x922230u), 0x0069CCA2);  // 0069CC9C call [0x00922230]
    { uint32_t ea = (uint32_t)(0x83EB20u); double s = (double)kernel::G<float>(ea); double d = ST(c, 0); ST(c, 0) = x87_prec(c, X87Add(d, s, IsSNaN(kernel::G<uint32_t>(ea)))); }  // 0069CCA2 fadd [0x0083EB20]
    c.esp = c.esp + 0x4u;  // 0069CCA8 add esp, 0x04
    FstpF(c, c.esp);  // 0069CCAB fstp [esp]
    CallAt(c, 0x0011E4F0, 0x0069CCB3);  // 0069CCAE call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 0069CCB3 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 0069CCB8 add esp, 0x04
    if (c.eax != 0) {  // 0069CCBD jz 0x0069CCC4
        c.esi = c.eax + 0x4u;  // 0069CCBF lea esi, [eax+0x04]
        goto loc_0069CCC6;  // 0069CCC2 jmp 0x0069CCC6
    }
    c.esi = 0u;  // 0069CCC4 xor esi, esi
loc_0069CCC6:
    c.ecx = c.esp + 0x14u;  // 0069CCC6 lea ecx, [esp+0x14]
    Push(c, 0x8169ACu);  // 0069CCCA push 0x8169AC
    Push(c, c.ecx);  // 0069CCCF push ecx
    CallAt(c, 0x0011D890, 0x0069CCD5);  // 0069CCD0 call 0x0011D890
    c.eax = R32(c.eax);  // 0069CCD5 mov eax, [eax]
    c.ecx = R32(c.esi);  // 0069CCD7 mov ecx, [esi]
    Push(c, c.eax);  // 0069CCD9 push eax
    Push(c, c.ecx);  // 0069CCDA push ecx
    CallAt(c, R32(0x9221A4u), 0x0069CCE1);  // 0069CCDB call [0x009221A4]
    c.esp = c.esp + 0x10u;  // 0069CCE1 add esp, 0x10
    Push(c, 0x816958u);  // 0069CCE4 push 0x816958
    c.ecx = c.esp + 0x2Cu;  // 0069CCE9 lea ecx, [esp+0x2C]
    CallAt(c, 0x0011EB50, 0x0069CCF2);  // 0069CCED call 0x0011EB50
    c.edx = R32(0x921F94u);  // 0069CCF2 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 0069CCF8 mov eax, [edx+0x968]
    Push(c, 0x0u);  // 0069CCFE push 0x00
    Push(c, 0x4DC7AA96u);  // 0069CD00 push 0x4DC7AA96
    c.ecx = c.esp + 0x30u;  // 0069CD05 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0069CD09 push ecx
    Push(c, c.eax);  // 0069CD0A push eax
    W32(c.esp + 0x30u, 0x4u);  // 0069CD0B mov dword ptr [esp+0x30], 0x04
    CallAt(c, R32(0x92220Cu), 0x0069CD19);  // 0069CD13 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 0069CD19 add esp, 0x10
    c.ecx = c.esp + 0x28u;  // 0069CD1C lea ecx, [esp+0x28]
    W32(c.esp + 0x20u, c.edi);  // 0069CD20 mov [esp+0x20], edi
    CallAt(c, 0x0011D640, 0x0069CD29);  // 0069CD24 call 0x0011D640
loc_0069CD29:
    c.ecx = R32(c.esp + 0x18u);  // 0069CD29 mov ecx, [esp+0x18]
    c.edi = Pop(c);  // 0069CD2D pop edi
    c.esi = Pop(c);  // 0069CD2E pop esi
    W32(c.fs_base, c.ecx);  // 0069CD2F mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 0069CD36 pop ebx
    c.esp = c.esp + 0x18u;  // 0069CD37 add esp, 0x18
    return Ret(c);  // 0069CD3A ret
}

// BroLvl_omaha_beach_RidgePanzerfaustLines_WaitNotifyLoop_6A0AB0 (006A0AB0): a piece of BroLvl_omaha_beach_RidgePanzerfaustLines (+0xB00); the texts barricade_guy, barricade_explode; calls ScriptString_FromText, Scr_StartThread_ent_str_str_i_str_str_PROLOGUE, ScriptString_Release, ScrWait_NotifyName, Scr_StartThread_ent_str_PROLOGUE, Scr_GetArgStrings, DynArray_Resize, Scr_Free; the script interface's 0x922210, 0x922B20, 0x922B90, 0x922558; a loop; an SEH frame
void BroLvl_omaha_beach_RidgePanzerfaustLines_WaitNotifyLoop_6A0AB0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006A0AB0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006A0AB6 push 0xFFFFFFFF
    Push(c, 0x35C70Au);  // 006A0AB8 push 0x35C70A
    Push(c, c.eax);  // 006A0ABD push eax
    c.eax = R32(0x921F94u);  // 006A0ABE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006A0AC3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006A0ACA sub esp, 0x2C
    Push(c, c.ebx);  // 006A0ACD push ebx
    Push(c, c.ebp);  // 006A0ACE push ebp
    c.ebp = 0u;  // 006A0ACF xor ebp, ebp
    ua = c.eax; ub = c.ebp;
    Push(c, c.esi);  // 006A0AD3 push esi
    Push(c, c.edi);  // 006A0AD4 push edi
    if (ua != ub) {  // 006A0AD5 jz 0x006A0ADC
        c.esi = c.eax + 0x4u;  // 006A0AD7 lea esi, [eax+0x04]
        goto loc_006A0ADE;  // 006A0ADA jmp 0x006A0ADE
    }
    c.esi = 0u;  // 006A0ADC xor esi, esi
loc_006A0ADE:
    Push(c, 0x816EE0u);  // 006A0ADE push 0x816EE0
    c.ecx = c.esp + 0x14u;  // 006A0AE3 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A0AEC);  // 006A0AE7 call 0x0011EB50
    Push(c, 0x922E90u);  // 006A0AEC push 0x922E90
    Push(c, 0x922E90u);  // 006A0AF1 push 0x922E90
    Push(c, 0x922EBCu);  // 006A0AF6 push 0x922EBC
    Push(c, 0x922E90u);  // 006A0AFB push 0x922E90
    Push(c, c.eax);  // 006A0B00 push eax
    Push(c, c.ecx);  // 006A0B01 push ecx
    c.ecx = R32(c.esi);  // 006A0B02 mov ecx, [esi]
    c.eax = c.esp;  // 006A0B04 mov eax, esp
    W32(c.esp + 0x2Cu, c.esp);  // 006A0B06 mov [esp+0x2C], esp
    Push(c, 0x159530u);  // 006A0B0A push 0x159530
    Push(c, c.ebp);  // 006A0B0F push ebp
    Push(c, c.ebp);  // 006A0B10 push ebp
    Push(c, c.ebp);  // 006A0B11 push ebp
    Push(c, c.ebp);  // 006A0B12 push ebp
    W32(c.esp + 0x70u, c.ebp);  // 006A0B13 mov [esp+0x70], ebp
    W32(c.eax, c.ecx);  // 006A0B17 mov [eax], ecx
    CallAt(c, 0x0045AF50, 0x006A0B1E);  // 006A0B19 call 0x0045AF50
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A0B1E or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x2Cu;  // 006A0B21 add esp, 0x2C
    c.ecx = c.esp + 0x10u;  // 006A0B24 lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006A0B28 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006A0B31);  // 006A0B2C call 0x0011D640
    c.eax = R32(0x921F94u);  // 006A0B31 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006A0B38 jz 0x006A0B3F
        c.ecx = c.eax + 0x4u;  // 006A0B3A lea ecx, [eax+0x04]
        goto loc_006A0B41;  // 006A0B3D jmp 0x006A0B41
    }
    c.ecx = 0u;  // 006A0B3F xor ecx, ecx
loc_006A0B41:
    c.edx = R32(c.ecx);  // 006A0B41 mov edx, [ecx]
    Push(c, 0x815DA0u);  // 006A0B43 push 0x815DA0
    Push(c, c.ecx);  // 006A0B48 push ecx
    c.eax = c.esp;  // 006A0B49 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A0B4B mov [esp+0x1C], esp
    W32(c.eax, c.edx);  // 006A0B4F mov [eax], edx
    CallAt(c, 0x0011E750, 0x006A0B56);  // 006A0B51 call 0x0011E750
    c.eax = R32(0x921F94u);  // 006A0B56 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006A0B5B add esp, 0x08
    if (c.eax != c.ebp) {  // 006A0B60 jz 0x006A0B67
        c.esi = c.eax + 0x4u;  // 006A0B62 lea esi, [eax+0x04]
        goto loc_006A0B69;  // 006A0B65 jmp 0x006A0B69
    }
    c.esi = 0u;  // 006A0B67 xor esi, esi
loc_006A0B69:
    Push(c, 0x816EE0u);  // 006A0B69 push 0x816EE0
    c.ecx = c.esp + 0x14u;  // 006A0B6E lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006A0B77);  // 006A0B72 call 0x0011EB50
    Push(c, c.eax);  // 006A0B77 push eax
    Push(c, c.ecx);  // 006A0B78 push ecx
    c.ecx = R32(c.esi);  // 006A0B79 mov ecx, [esi]
    c.eax = c.esp;  // 006A0B7B mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006A0B7D mov [esp+0x1C], esp
    Push(c, 0x13C0D0u);  // 006A0B81 push 0x13C0D0
    Push(c, c.ebp);  // 006A0B86 push ebp
    Push(c, c.ebp);  // 006A0B87 push ebp
    Push(c, c.ebp);  // 006A0B88 push ebp
    Push(c, c.ebp);  // 006A0B89 push ebp
    W32(c.esp + 0x60u, 0x1u);  // 006A0B8A mov dword ptr [esp+0x60], 0x01
    W32(c.eax, c.ecx);  // 006A0B92 mov [eax], ecx
    CallAt(c, 0x0045A7C0, 0x006A0B99);  // 006A0B94 call 0x0045A7C0
    c.esp = c.esp + 0x1Cu;  // 006A0B99 add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006A0B9C lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, c.edi);  // 006A0BA0 mov [esp+0x44], edi
    CallAt(c, 0x0011D640, 0x006A0BA9);  // 006A0BA4 call 0x0011D640
    W32(c.esp + 0x18u, c.ebp);  // 006A0BA9 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A0BAD mov [esp+0x1C], ebp
    W32(c.esp + 0x20u, c.ebp);  // 006A0BB1 mov [esp+0x20], ebp
    c.ebx = 0x2u;  // 006A0BB5 mov ebx, 0x02
    Push(c, 0x816EE0u);  // 006A0BBA push 0x816EE0
    c.ecx = c.esp + 0x14u;  // 006A0BBF lea ecx, [esp+0x14]
    W32(c.esp + 0x48u, c.ebx);  // 006A0BC3 mov [esp+0x48], ebx
    CallAt(c, 0x0011EB50, 0x006A0BCC);  // 006A0BC7 call 0x0011EB50
    Push(c, c.ebp);  // 006A0BCC push ebp
    c.edx = c.esp + 0x1Cu;  // 006A0BCD lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006A0BD1 push edx
    c.eax = 0x2D36ED4Eu;  // 006A0BD2 mov eax, 0x2D36ED4E
    Push(c, c.eax);  // 006A0BD7 push eax
    c.eax = c.esp + 0x1Cu;  // 006A0BD8 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A0BDC push eax
    W8(c.esp + 0x54u, uint8_t(0x3u));  // 006A0BDD mov byte ptr [esp+0x54], 0x03
    CallAt(c, 0x0011F5D0, 0x006A0BE7);  // 006A0BE2 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A0BE7 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A0BEA lea ecx, [esp+0x10]
    W8(c.esp + 0x44u, uint8_t((c.ebx & 0xFF)));  // 006A0BEE mov byte ptr [esp+0x44], bl
    CallAt(c, 0x0011D640, 0x006A0BF7);  // 006A0BF2 call 0x0011D640
    c.eax = R32(c.esp + 0x20u);  // 006A0BF7 mov eax, [esp+0x20]
    c.ecx = 0u;  // 006A0BFB xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006A0BFF setnle cl
    if (c.ecx == c.ebp) goto loc_006A0D2A;  // 006A0C04 jz 0x006A0D2A
    c.edi = 0u;  // 006A0C0A xor edi, edi
    c.esi = 0x1u;  // 006A0C0C mov esi, 0x01
loc_006A0C11:
    c.ebx = c.esi - 0x1u;  // 006A0C11 lea ebx, [esi-0x01]
    if (c.ebx < c.eax) {  // 006A0C16 jnb 0x006A0C21
        c.ecx = R32(c.esp + 0x18u);  // 006A0C18 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A0C1C lea eax, [edi+ecx*1]
        goto loc_006A0C35;  // 006A0C1F jmp 0x006A0C35
    }
    c.edx = c.esi + 0x3u;  // 006A0C21 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A0C24 push edx
    Push(c, c.esi);  // 006A0C25 push esi
    c.ecx = c.esp + 0x20u;  // 006A0C26 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0C2F);  // 006A0C2A call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0C2F mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A0C33 add eax, edi
loc_006A0C35:
    c.eax = R32(c.eax);  // 006A0C35 mov eax, [eax]
    Push(c, c.eax);  // 006A0C37 push eax
    CallAt(c, R32(0x922210u), 0x006A0C3E);  // 006A0C38 call [0x00922210]
    c.esp = c.esp + 0x4u;  // 006A0C3E add esp, 0x04
    if (c.eax == 0) goto loc_006A0D0D;  // 006A0C43 jz 0x006A0D0D
    if (c.ebx < R32(c.esp + 0x20u)) {  // 006A0C4D jnb 0x006A0C58
        c.ecx = R32(c.esp + 0x18u);  // 006A0C4F mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A0C53 lea eax, [edi+ecx*1]
        goto loc_006A0C6C;  // 006A0C56 jmp 0x006A0C6C
    }
    c.edx = c.esi + 0x3u;  // 006A0C58 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A0C5B push edx
    Push(c, c.esi);  // 006A0C5C push esi
    c.ecx = c.esp + 0x20u;  // 006A0C5D lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0C66);  // 006A0C61 call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0C66 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A0C6A add eax, edi
loc_006A0C6C:
    c.ecx = R32(c.eax);  // 006A0C6C mov ecx, [eax]
    Push(c, c.ecx);  // 006A0C6E push ecx
    c.edx = c.esp + 0x34u;  // 006A0C6F lea edx, [esp+0x34]
    Push(c, c.edx);  // 006A0C73 push edx
    CallAt(c, R32(0x922B20u), 0x006A0C7A);  // 006A0C74 call [0x00922B20]
    c.ecx = R32(c.eax);  // 006A0C7A mov ecx, [eax]
    W32(c.esp + 0x2Cu, c.ecx);  // 006A0C7C mov [esp+0x2C], ecx
    c.edx = R32(c.eax + 0x4u);  // 006A0C80 mov edx, [eax+0x04]
    W32(c.esp + 0x30u, c.edx);  // 006A0C83 mov [esp+0x30], edx
    c.eax = R32(c.eax + 0x8u);  // 006A0C87 mov eax, [eax+0x08]
    W32(c.esp + 0x34u, c.eax);  // 006A0C8A mov [esp+0x34], eax
    c.eax = R32(c.esp + 0x28u);  // 006A0C8E mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006A0C92 add esp, 0x08
    if (c.ebx < c.eax) {  // 006A0C97 jnb 0x006A0CA2
        c.ecx = R32(c.esp + 0x18u);  // 006A0C99 mov ecx, [esp+0x18]
        c.eax = c.edi + c.ecx * 1;  // 006A0C9D lea eax, [edi+ecx*1]
        goto loc_006A0CB6;  // 006A0CA0 jmp 0x006A0CB6
    }
    c.edx = c.esi + 0x3u;  // 006A0CA2 lea edx, [esi+0x03]
    Push(c, c.edx);  // 006A0CA5 push edx
    Push(c, c.esi);  // 006A0CA6 push esi
    c.ecx = c.esp + 0x20u;  // 006A0CA7 lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0CB0);  // 006A0CAB call 0x00015A90
    c.eax = R32(c.esp + 0x18u);  // 006A0CB0 mov eax, [esp+0x18]
    c.eax = c.eax + c.edi;  // 006A0CB4 add eax, edi
loc_006A0CB6:
    c.ecx = R32(c.eax);  // 006A0CB6 mov ecx, [eax]
    Push(c, c.ecx);  // 006A0CB8 push ecx
    CallAt(c, R32(0x922B90u), 0x006A0CBF);  // 006A0CB9 call [0x00922B90]
    c.eax = c.eax + 0xAu;  // 006A0CBF add eax, 0x0A
    W32(c.esp + 0x14u, c.eax);  // 006A0CC2 mov [esp+0x14], eax
    c.eax = R32(c.esp + 0x24u);  // 006A0CC6 mov eax, [esp+0x24]
    c.esp = c.esp + 0x4u;  // 006A0CCA add esp, 0x04
    if (c.ebx < c.eax) {  // 006A0CCF jnb 0x006A0CDA
        c.edx = R32(c.esp + 0x18u);  // 006A0CD1 mov edx, [esp+0x18]
        c.eax = c.edi + c.edx * 1;  // 006A0CD5 lea eax, [edi+edx*1]
        goto loc_006A0CEF;  // 006A0CD8 jmp 0x006A0CEF
    }
    c.eax = c.esi + 0x3u;  // 006A0CDA lea eax, [esi+0x03]
    Push(c, c.eax);  // 006A0CDD push eax
    Push(c, c.esi);  // 006A0CDE push esi
    c.ecx = c.esp + 0x20u;  // 006A0CDF lea ecx, [esp+0x20]
    CallAt(c, 0x00015A90, 0x006A0CE8);  // 006A0CE3 call 0x00015A90
    c.ecx = R32(c.esp + 0x18u);  // 006A0CE8 mov ecx, [esp+0x18]
    c.eax = c.edi + c.ecx * 1;  // 006A0CEC lea eax, [edi+ecx*1]
loc_006A0CEF:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006A0CEF fild [esp+0x10]
    c.eax = R32(c.eax);  // 006A0CF3 mov eax, [eax]
    c.edx = c.esp + 0x24u;  // 006A0CF5 lea edx, [esp+0x24]
    Push(c, c.edx);  // 006A0CF9 push edx
    FstpF(c, c.esp + 0x14u);  // 006A0CFA fstp [esp+0x14]
    c.ecx = R32(c.esp + 0x14u);  // 006A0CFE mov ecx, [esp+0x14]
    Push(c, c.ecx);  // 006A0D02 push ecx
    Push(c, c.eax);  // 006A0D03 push eax
    CallAt(c, R32(0x922558u), 0x006A0D0A);  // 006A0D04 call [0x00922558]
    c.esp = c.esp + 0xCu;  // 006A0D0A add esp, 0x0C
loc_006A0D0D:
    c.eax = R32(c.esp + 0x20u);  // 006A0D0D mov eax, [esp+0x20]
    c.esi = c.esi + 1u;  // 006A0D11 inc esi
    c.ecx = 0u;  // 006A0D12 xor ecx, ecx
    c.edi = c.edi + 0x4u;  // 006A0D14 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006A0D17 lea edx, [esi-0x01]
    SetLow8(c.ecx, (int32_t(c.edx) < int32_t(c.eax)) ? 1u : 0u);  // 006A0D1C setl cl
    if (c.ecx != c.ebp) goto loc_006A0C11;  // 006A0D21 jnz 0x006A0C11
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A0D27 or edi, 0xFFFFFFFF
loc_006A0D2A:
    c.eax = R32(c.esp + 0x18u);  // 006A0D2A mov eax, [esp+0x18]
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x44u, c.edi);  // 006A0D30 mov [esp+0x44], edi
    if (ua != ub) {  // 006A0D34 jz 0x006A0D3F
        Push(c, c.eax);  // 006A0D36 push eax
        CallAt(c, 0x002F5E10, 0x006A0D3C);  // 006A0D37 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A0D3C add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x3Cu);  // 006A0D3F mov ecx, [esp+0x3C]
    c.edi = Pop(c);  // 006A0D43 pop edi
    c.esi = Pop(c);  // 006A0D44 pop esi
    c.ebp = Pop(c);  // 006A0D45 pop ebp
    W32(c.fs_base, c.ecx);  // 006A0D46 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006A0D4D pop ebx
    c.esp = c.esp + 0x38u;  // 006A0D4E add esp, 0x38
    return Ret(c);  // 006A0D51 ret
}

// BroLvl_omaha_beach_WarehouseDoorBlow_WaitNotifyLoop_6A25D0 (006A25D0): the texts explosion_start, OMA_88_Warehouse_door, explosion, OMA_Warehouse_door_explo, door_blow, default, warehouse_door; calls ScriptString_FromText, ScriptString_Release, ScrWait_NotifyName, Scr_GetArgStrings, DynArray_Resize, BroScr_Exploder, Scr_Free; the script interface's 0x9221C4, 0x9221DC, 0x922B20, 0x922444, 0x922624, 0x922574; a loop; an SEH frame
void BroLvl_omaha_beach_WarehouseDoorBlow_WaitNotifyLoop_6A25D0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006A25D0 push 0xFFFFFFFF
    Push(c, 0x35C8A4u);  // 006A25D2 push 0x35C8A4
    c.eax = R32(c.fs_base);  // 006A25D7 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006A25DD push eax
    W32(c.fs_base, c.esp);  // 006A25DE mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006A25E5 sub esp, 0x2C
    Push(c, c.ebp);  // 006A25E8 push ebp
    Push(c, c.esi);  // 006A25E9 push esi
    Push(c, c.edi);  // 006A25EA push edi
    Push(c, 0x81701Cu);  // 006A25EB push 0x81701C
    c.ecx = c.esp + 0x10u;  // 006A25F0 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A25F9);  // 006A25F4 call 0x0011EB50
    c.ebp = 0u;  // 006A25F9 xor ebp, ebp
    Push(c, c.ebp);  // 006A25FB push ebp
    Push(c, c.ebp);  // 006A25FC push ebp
    Push(c, c.ebp);  // 006A25FD push ebp
    c.eax = c.esp + 0x18u;  // 006A25FE lea eax, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006A2602 push 0xD786B4C
    Push(c, c.eax);  // 006A2607 push eax
    W32(c.esp + 0x54u, c.ebp);  // 006A2608 mov [esp+0x54], ebp
    CallAt(c, R32(0x9221C4u), 0x006A2612);  // 006A260C call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006A2612 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006A2615 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A2618 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006A261C mov esi, eax
    W32(c.esp + 0x40u, c.edi);  // 006A261E mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006A2627);  // 006A2622 call 0x0011D640
    Push(c, 0x817004u);  // 006A2627 push 0x817004
    c.ecx = c.esp + 0x10u;  // 006A262C lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A2635);  // 006A2630 call 0x0011EB50
    c.ecx = R32(0x921F94u);  // 006A2635 mov ecx, [0x00921F94]
    c.eax = R32(c.ecx + 0x8A0u);  // 006A263B mov eax, [ecx+0x8A0]
    Push(c, c.ebp);  // 006A2641 push ebp
    Push(c, c.ebp);  // 006A2642 push ebp
    Push(c, c.ebp);  // 006A2643 push ebp
    c.edx = c.esp + 0x18u;  // 006A2644 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A2648 push edx
    Push(c, c.eax);  // 006A2649 push eax
    W32(c.esp + 0x54u, 0x1u);  // 006A264A mov dword ptr [esp+0x54], 0x01
    CallAt(c, R32(0x9221DCu), 0x006A2658);  // 006A2652 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A2658 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A265B lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.edi);  // 006A265F mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006A2668);  // 006A2663 call 0x0011D640
    Push(c, 0x83D2ACu);  // 006A2668 push 0x83D2AC
    Push(c, c.ecx);  // 006A266D push ecx
    c.ecx = R32(0x921F94u);  // 006A266E mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x8A0u);  // 006A2674 mov edx, [ecx+0x8A0]
    c.eax = c.esp;  // 006A267A mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A267C mov [esp+0x14], esp
    W32(c.eax, c.edx);  // 006A2680 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006A2687);  // 006A2682 call 0x0011E750
    c.eax = R32(0x921FA8u);  // 006A2687 mov eax, [0x00921FA8]
    Push(c, c.eax);  // 006A268C push eax
    c.ecx = c.esp + 0x38u;  // 006A268D lea ecx, [esp+0x38]
    Push(c, c.ecx);  // 006A2691 push ecx
    CallAt(c, R32(0x922B20u), 0x006A2698);  // 006A2692 call [0x00922B20]
    c.edx = R32(c.eax);  // 006A2698 mov edx, [eax]
    W32(c.esp + 0x30u, c.edx);  // 006A269A mov [esp+0x30], edx
    c.ecx = R32(c.eax + 0x4u);  // 006A269E mov ecx, [eax+0x04]
    W32(c.esp + 0x34u, c.ecx);  // 006A26A1 mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x8u);  // 006A26A5 mov edx, [eax+0x08]
    Push(c, 0x450CA000u);  // 006A26A8 push 0x450CA000
    c.eax = c.esp + 0x34u;  // 006A26AD lea eax, [esp+0x34]
    Push(c, c.eax);  // 006A26B1 push eax
    Push(c, 0x40000000u);  // 006A26B2 push 0x40000000
    Push(c, 0x3E851EB8u);  // 006A26B7 push 0x3E851EB8
    W32(c.esp + 0x48u, c.edx);  // 006A26BC mov [esp+0x48], edx
    CallAt(c, R32(0x922444u), 0x006A26C6);  // 006A26C0 call [0x00922444]
    c.esp = c.esp + 0x20u;  // 006A26C6 add esp, 0x20
    Push(c, 0x816FE8u);  // 006A26C9 push 0x816FE8
    c.ecx = c.esp + 0x10u;  // 006A26CE lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A26D7);  // 006A26D2 call 0x0011EB50
    Push(c, c.ebp);  // 006A26D7 push ebp
    Push(c, c.ebp);  // 006A26D8 push ebp
    Push(c, c.ebp);  // 006A26D9 push ebp
    c.ecx = c.esp + 0x18u;  // 006A26DA lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006A26DE push ecx
    Push(c, c.esi);  // 006A26DF push esi
    W32(c.esp + 0x54u, 0x2u);  // 006A26E0 mov dword ptr [esp+0x54], 0x02
    CallAt(c, R32(0x9221DCu), 0x006A26EE);  // 006A26E8 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A26EE add esp, 0x14
    W32(c.esp + 0x40u, c.edi);  // 006A26F1 mov [esp+0x40], edi
    c.ecx = c.esp + 0xCu;  // 006A26F5 lea ecx, [esp+0x0C]
    CallAt(c, 0x0011D640, 0x006A26FE);  // 006A26F9 call 0x0011D640
    Push(c, 0x816FDCu);  // 006A26FE push 0x816FDC
    c.ecx = c.esp + 0x10u;  // 006A2703 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A270C);  // 006A2707 call 0x0011EB50
    Push(c, c.ebp);  // 006A270C push ebp
    Push(c, c.ebp);  // 006A270D push ebp
    Push(c, c.ebp);  // 006A270E push ebp
    c.edx = c.esp + 0x18u;  // 006A270F lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A2713 push edx
    Push(c, c.esi);  // 006A2714 push esi
    W32(c.esp + 0x54u, 0x3u);  // 006A2715 mov dword ptr [esp+0x54], 0x03
    CallAt(c, R32(0x9221DCu), 0x006A2723);  // 006A271D call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006A2723 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006A2726 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.edi);  // 006A272A mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006A2733);  // 006A272E call 0x0011D640
    Push(c, 0x831F70u);  // 006A2733 push 0x831F70
    c.ecx = c.esp + 0x10u;  // 006A2738 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006A2741);  // 006A273C call 0x0011EB50
    c.ecx = R32(0x921FA8u);  // 006A2741 mov ecx, [0x00921FA8]
    Push(c, 0x40000000u);  // 006A2747 push 0x40000000
    c.eax = c.esp + 0x10u;  // 006A274C lea eax, [esp+0x10]
    Push(c, c.eax);  // 006A2750 push eax
    Push(c, c.ecx);  // 006A2751 push ecx
    W32(c.esp + 0x4Cu, 0x4u);  // 006A2752 mov dword ptr [esp+0x4C], 0x04
    CallAt(c, R32(0x922624u), 0x006A2760);  // 006A275A call [0x00922624]
    c.esp = c.esp + 0xCu;  // 006A2760 add esp, 0x0C
    c.ecx = c.esp + 0xCu;  // 006A2763 lea ecx, [esp+0x0C]
    W32(c.esp + 0x40u, c.edi);  // 006A2767 mov [esp+0x40], edi
    CallAt(c, 0x0011D640, 0x006A2770);  // 006A276B call 0x0011D640
    W32(c.esp + 0x14u, c.ebp);  // 006A2770 mov [esp+0x14], ebp
    W32(c.esp + 0x18u, c.ebp);  // 006A2774 mov [esp+0x18], ebp
    W32(c.esp + 0x1Cu, c.ebp);  // 006A2778 mov [esp+0x1C], ebp
    Push(c, 0x816FCCu);  // 006A277C push 0x816FCC
    c.ecx = c.esp + 0x14u;  // 006A2781 lea ecx, [esp+0x14]
    W32(c.esp + 0x44u, 0x5u);  // 006A2785 mov dword ptr [esp+0x44], 0x05
    CallAt(c, 0x0011EB50, 0x006A2792);  // 006A278D call 0x0011EB50
    Push(c, c.ebp);  // 006A2792 push ebp
    c.edx = c.esp + 0x18u;  // 006A2793 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006A2797 push edx
    c.eax = 0xD786B4Cu;  // 006A2798 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006A279D push eax
    c.eax = c.esp + 0x1Cu;  // 006A279E lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006A27A2 push eax
    W8(c.esp + 0x50u, uint8_t(0x6u));  // 006A27A3 mov byte ptr [esp+0x50], 0x06
    CallAt(c, 0x0011F5D0, 0x006A27AD);  // 006A27A8 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006A27AD add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006A27B0 lea ecx, [esp+0x10]
    W8(c.esp + 0x40u, uint8_t(0x5u));  // 006A27B4 mov byte ptr [esp+0x40], 0x05
    CallAt(c, 0x0011D640, 0x006A27BE);  // 006A27B9 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006A27BE mov eax, [esp+0x1C]
    c.ecx = 0u;  // 006A27C2 xor ecx, ecx
    c.esi = 0u;  // 006A27C4 xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebp)) ? 1u : 0u);  // 006A27C8 setnle cl
    if (c.ecx == c.ebp) goto loc_006A2811;  // 006A27CD jz 0x006A2811
loc_006A27D0:
    if (c.esi < c.eax) {  // 006A27D2 jnb 0x006A27DD
        c.ecx = R32(c.esp + 0x14u);  // 006A27D4 mov ecx, [esp+0x14]
        c.eax = c.ecx + c.esi * 4;  // 006A27D8 lea eax, [ecx+esi*4]
        goto loc_006A27F5;  // 006A27DB jmp 0x006A27F5
    }
    c.eax = c.esi + 0x1u;  // 006A27DD lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006A27E0 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006A27E3 push edx
    Push(c, c.eax);  // 006A27E4 push eax
    c.ecx = c.esp + 0x1Cu;  // 006A27E5 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006A27EE);  // 006A27E9 call 0x00015A90
    c.eax = R32(c.esp + 0x14u);  // 006A27EE mov eax, [esp+0x14]
    c.eax = c.eax + c.esi * 4;  // 006A27F2 lea eax, [eax+esi*4]
loc_006A27F5:
    c.eax = R32(c.eax);  // 006A27F5 mov eax, [eax]
    Push(c, c.eax);  // 006A27F7 push eax
    CallAt(c, R32(0x922574u), 0x006A27FE);  // 006A27F8 call [0x00922574]
    c.eax = R32(c.esp + 0x20u);  // 006A27FE mov eax, [esp+0x20]
    c.esp = c.esp + 0x4u;  // 006A2802 add esp, 0x04
    c.esi = c.esi + 1u;  // 006A2805 inc esi
    c.ecx = 0u;  // 006A2806 xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006A280A setl cl
    if (c.ecx != c.ebp) goto loc_006A27D0;  // 006A280F jnz 0x006A27D0
loc_006A2811:
    c.eax = R32(0x921F94u);  // 006A2811 mov eax, [0x00921F94]
    if (c.eax != c.ebp) {  // 006A2818 jz 0x006A281F
        c.ecx = c.eax + 0x4u;  // 006A281A lea ecx, [eax+0x04]
        goto loc_006A2821;  // 006A281D jmp 0x006A2821
    }
    c.ecx = 0u;  // 006A281F xor ecx, ecx
loc_006A2821:
    Push(c, c.ecx);  // 006A2821 push ecx
    c.eax = c.esp;  // 006A2822 mov eax, esp
    W32(c.esp + 0x10u, c.esp);  // 006A2824 mov [esp+0x10], esp
    Push(c, c.ecx);  // 006A2828 push ecx
    W32(c.eax, 0x258u);  // 006A2829 mov dword ptr [eax], 0x258
    c.ecx = R32(c.ecx);  // 006A282F mov ecx, [ecx]
    c.eax = c.esp;  // 006A2831 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006A2833 mov [esp+0x14], esp
    W32(c.eax, c.ecx);  // 006A2837 mov [eax], ecx
    CallAt(c, 0x001A9BF0, 0x006A283E);  // 006A2839 call 0x001A9BF0
    c.eax = R32(c.esp + 0x1Cu);  // 006A283E mov eax, [esp+0x1C]
    c.esp = c.esp + 0x8u;  // 006A2842 add esp, 0x08
    ua = c.eax; ub = c.ebp;
    W32(c.esp + 0x40u, c.edi);  // 006A2847 mov [esp+0x40], edi
    if (ua != ub) {  // 006A284B jz 0x006A2856
        Push(c, c.eax);  // 006A284D push eax
        CallAt(c, 0x002F5E10, 0x006A2853);  // 006A284E call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006A2853 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x38u);  // 006A2856 mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006A285A pop edi
    c.esi = Pop(c);  // 006A285B pop esi
    W32(c.fs_base, c.ecx);  // 006A285C mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006A2863 pop ebp
    c.esp = c.esp + 0x38u;  // 006A2864 add esp, 0x38
    return Ret(c);  // 006A2867 ret
}

// BroLvl_omaha_beach_WaitTillLoop_6AD160 (006AD160): the texts dom_script; calls Scr_WaitTill, ScrValue_GetString267C, ScriptString_Release, ScrValue_GetString22D8, ScrString_EqualsInt, Scr_Wait, BroScr_PutGunInHand; the script interface's 0x92248C, 0x922A58, 0x922A60, 0x922A48, 0x922A50, 0x922A70, 0x922928, 0x92216C, 0x9228E8, 0x9228F0, 0x9221A4, 0x922710, 0x9221F4, 0x92291C; a loop; an SEH frame
void BroLvl_omaha_beach_WaitTillLoop_6AD160(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006AD160 push 0xFFFFFFFF
    Push(c, 0x35D5E4u);  // 006AD162 push 0x35D5E4
    c.eax = R32(c.fs_base);  // 006AD167 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006AD16D push eax
    W32(c.fs_base, c.esp);  // 006AD16E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x10u;  // 006AD175 sub esp, 0x10
    Push(c, c.ebx);  // 006AD178 push ebx
    c.eax = c.esp + 0xCu;  // 006AD179 lea eax, [esp+0x0C]
    Push(c, c.esi);  // 006AD17D push esi
    Push(c, c.eax);  // 006AD17E push eax
    CallAt(c, R32(0x92248Cu), 0x006AD185);  // 006AD17F call [0x0092248C]
    c.eax = R32(c.eax);  // 006AD185 mov eax, [eax]
    Push(c, 0x2u);  // 006AD187 push 0x02
    Push(c, c.eax);  // 006AD189 push eax
    W32(c.esp + 0x18u, c.eax);  // 006AD18A mov [esp+0x18], eax
    CallAt(c, R32(0x922A58u), 0x006AD194);  // 006AD18E call [0x00922A58]
    c.ecx = R32(c.esp + 0x18u);  // 006AD194 mov ecx, [esp+0x18]
    Push(c, 0x1u);  // 006AD198 push 0x01
    Push(c, c.ecx);  // 006AD19A push ecx
    CallAt(c, R32(0x922A60u), 0x006AD1A1);  // 006AD19B call [0x00922A60]
    c.edx = R32(c.esp + 0x20u);  // 006AD1A1 mov edx, [esp+0x20]
    Push(c, 0x23Au);  // 006AD1A5 push 0x23A
    Push(c, c.edx);  // 006AD1AA push edx
    CallAt(c, R32(0x922A48u), 0x006AD1B1);  // 006AD1AB call [0x00922A48]
    c.eax = R32(c.esp + 0x28u);  // 006AD1B1 mov eax, [esp+0x28]
    Push(c, 0x64u);  // 006AD1B5 push 0x64
    Push(c, c.eax);  // 006AD1B7 push eax
    CallAt(c, R32(0x922A50u), 0x006AD1BE);  // 006AD1B8 call [0x00922A50]
    c.ecx = R32(c.esp + 0x30u);  // 006AD1BE mov ecx, [esp+0x30]
    Push(c, 0x3FA66666u);  // 006AD1C2 push 0x3FA66666
    Push(c, c.ecx);  // 006AD1C7 push ecx
    CallAt(c, R32(0x922A70u), 0x006AD1CE);  // 006AD1C8 call [0x00922A70]
    c.edx = c.esp + 0x3Cu;  // 006AD1CE lea edx, [esp+0x3C]
    Push(c, c.edx);  // 006AD1D2 push edx
    CallAt(c, R32(0x92248Cu), 0x006AD1D9);  // 006AD1D3 call [0x0092248C]
    c.eax = R32(c.eax);  // 006AD1D9 mov eax, [eax]
    Push(c, 0x0u);  // 006AD1DB push 0x00
    Push(c, c.eax);  // 006AD1DD push eax
    W32(c.esp + 0x40u, c.eax);  // 006AD1DE mov [esp+0x40], eax
    CallAt(c, R32(0x922A58u), 0x006AD1E8);  // 006AD1E2 call [0x00922A58]
    c.eax = R32(c.esp + 0x40u);  // 006AD1E8 mov eax, [esp+0x40]
    Push(c, 0x1u);  // 006AD1EC push 0x01
    Push(c, c.eax);  // 006AD1EE push eax
    CallAt(c, R32(0x922A60u), 0x006AD1F5);  // 006AD1EF call [0x00922A60]
    c.ecx = R32(c.esp + 0x48u);  // 006AD1F5 mov ecx, [esp+0x48]
    c.esp = c.esp + 0x40u;  // 006AD1F9 add esp, 0x40
    Push(c, 0x23Au);  // 006AD1FC push 0x23A
    Push(c, c.ecx);  // 006AD201 push ecx
    CallAt(c, R32(0x922A48u), 0x006AD208);  // 006AD202 call [0x00922A48]
    c.edx = R32(c.esp + 0x10u);  // 006AD208 mov edx, [esp+0x10]
    Push(c, 0x64u);  // 006AD20C push 0x64
    Push(c, c.edx);  // 006AD20E push edx
    CallAt(c, R32(0x922A50u), 0x006AD215);  // 006AD20F call [0x00922A50]
    c.eax = R32(c.esp + 0x18u);  // 006AD215 mov eax, [esp+0x18]
    Push(c, 0x3FA66666u);  // 006AD219 push 0x3FA66666
    Push(c, c.eax);  // 006AD21E push eax
    CallAt(c, R32(0x922A70u), 0x006AD225);  // 006AD21F call [0x00922A70]
    c.esp = c.esp + 0x18u;  // 006AD225 add esp, 0x18
    c.eax = 0x32304Cu;  // 006AD228 mov eax, 0x32304C
    Push(c, c.eax);  // 006AD22D push eax
    Push(c, c.ecx);  // 006AD22E push ecx
    c.ecx = R32(0x921F94u);  // 006AD22F mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006AD235 mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006AD23B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006AD23D mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006AD241 mov [eax], edx
    CallAt(c, 0x0011E570, 0x006AD248);  // 006AD243 call 0x0011E570
    c.eax = R32(0x921F94u);  // 006AD248 mov eax, [0x00921F94]
    c.esp = c.esp + 0x8u;  // 006AD24D add esp, 0x08
    if (c.eax != 0) {  // 006AD252 jz 0x006AD259
        c.eax = c.eax + 0x4u;  // 006AD254 add eax, 0x04
        goto loc_006AD25B;  // 006AD257 jmp 0x006AD25B
    }
    c.eax = 0u;  // 006AD259 xor eax, eax
loc_006AD25B:
    c.esi = R32(c.eax);  // 006AD25B mov esi, [eax]
    Push(c, 0xCu);  // 006AD25D push 0x0C
    CallAt(c, R32(0x922928u), 0x006AD265);  // 006AD25F call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006AD265 add esp, 0x04
    if (c.eax != 0) {  // 006AD26A jz 0x006AD27E
        W32(c.eax, 0x7F5BA0u);  // 006AD26C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x697D00u);  // 006AD272 mov dword ptr [eax+0x04], 0x697D00
        W32(c.eax + 0x8u, c.esi);  // 006AD279 mov [eax+0x08], esi
        goto loc_006AD280;  // 006AD27C jmp 0x006AD280
    }
    c.eax = 0u;  // 006AD27E xor eax, eax
loc_006AD280:
    Push(c, 0x0u);  // 006AD280 push 0x00
    Push(c, c.eax);  // 006AD282 push eax
    Push(c, c.esi);  // 006AD283 push esi
    Push(c, 0x0u);  // 006AD284 push 0x00
    Push(c, 0x0u);  // 006AD286 push 0x00
    Push(c, 0x0u);  // 006AD288 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006AD290);  // 006AD28A call [0x0092216C]
    c.eax = c.esp + 0x28u;  // 006AD290 lea eax, [esp+0x28]
    Push(c, 0x6F0D0DC8u);  // 006AD294 push 0x6F0D0DC8
    Push(c, c.eax);  // 006AD299 push eax
    CallAt(c, 0x0011A560, 0x006AD29F);  // 006AD29A call 0x0011A560
    Push(c, c.eax);  // 006AD29F push eax
    c.ecx = c.esp + 0x30u;  // 006AD2A0 lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 006AD2A4 push ecx
    W32(c.esp + 0x48u, 0x0u);  // 006AD2A5 mov dword ptr [esp+0x48], 0x00
    CallAt(c, R32(0x9228E8u), 0x006AD2B3);  // 006AD2AD call [0x009228E8]
    c.esi = c.esi | 0xFFFFFFFFu;  // 006AD2B3 or esi, 0xFFFFFFFF
    c.esp = c.esp + 0x28u;  // 006AD2B6 add esp, 0x28
    c.ecx = c.esp + 0x10u;  // 006AD2B9 lea ecx, [esp+0x10]
    W32(c.esp + 0x20u, c.esi);  // 006AD2BD mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006AD2C6);  // 006AD2C1 call 0x0011D640
    c.edx = c.esp + 0x14u;  // 006AD2C6 lea edx, [esp+0x14]
    Push(c, 0x817A38u);  // 006AD2CA push 0x817A38
    Push(c, c.edx);  // 006AD2CF push edx
    CallAt(c, 0x0011A6B0, 0x006AD2D5);  // 006AD2D0 call 0x0011A6B0
    Push(c, 0x1u);  // 006AD2D5 push 0x01
    Push(c, c.eax);  // 006AD2D7 push eax
    W32(c.esp + 0x30u, 0x1u);  // 006AD2D8 mov dword ptr [esp+0x30], 0x01
    CallAt(c, 0x00119A20, 0x006AD2E5);  // 006AD2E0 call 0x00119A20
    c.esp = c.esp + 0x10u;  // 006AD2E5 add esp, 0x10
    c.ecx = c.esp + 0x14u;  // 006AD2E8 lea ecx, [esp+0x14]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006AD2EC mov bl, al
    W32(c.esp + 0x20u, c.esi);  // 006AD2EE mov [esp+0x20], esi
    CallAt(c, 0x0011D640, 0x006AD2F7);  // 006AD2F2 call 0x0011D640
    {
        const uint32_t cf = (c.ebx & 0xFFu) != 0 ? 1u : 0u;  // neg sets cf when bl was not 0
        SetLow8(c.ebx, 0u - (c.ebx & 0xFF));  // 006AD2F7 neg bl
        c.ebx = cf ? 0xFFFFFFFFu : 0u;  // 006AD2F9 sbb ebx, ebx
    }
    c.ebx = c.ebx & 0xFFFFFFCEu;  // 006AD2FB and ebx, 0xFFFFFFCE
    c.ebx = c.ebx + 0x3Cu;  // 006AD2FE add ebx, 0x3C
    c.eax = 0u;  // 006AD301 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 006AD305 setnle al
    W32(c.esp + 0x10u, c.ebx);  // 006AD308 mov [esp+0x10], ebx
    if (c.eax == 0) goto loc_006AD345;  // 006AD30E jz 0x006AD345
loc_006AD310:
    { uint32_t ea = (uint32_t)(c.esp + 0x10u); x87_push(c, (double)(int32_t)kernel::G<uint32_t>(ea)); }  // 006AD310 fild [esp+0x10]
    c.ecx = c.esp + 0x8u;  // 006AD314 lea ecx, [esp+0x08]
    FstpF(c, c.esp + 0x10u);  // 006AD318 fstp [esp+0x10]
    c.eax = R32(c.esp + 0x10u);  // 006AD31C mov eax, [esp+0x10]
    Push(c, c.eax);  // 006AD320 push eax
    Push(c, c.ecx);  // 006AD321 push ecx
    CallAt(c, R32(0x9228F0u), 0x006AD328);  // 006AD322 call [0x009228F0]
    Push(c, 0x3F800000u);  // 006AD328 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006AD332);  // 006AD32D call 0x0011E4F0
    c.esp = c.esp + 0xCu;  // 006AD332 add esp, 0x0C
    c.ebx = c.ebx - 1u;  // 006AD335 dec ebx
    c.eax = 0u;  // 006AD336 xor eax, eax
    SetLow8(c.eax, (int32_t(c.ebx) > 0) ? 1u : 0u);  // 006AD33A setnle al
    W32(c.esp + 0x10u, c.ebx);  // 006AD33D mov [esp+0x10], ebx
    if (c.eax != 0) goto loc_006AD310;  // 006AD343 jnz 0x006AD310
loc_006AD345:
    c.edx = R32(0x921F94u);  // 006AD345 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x968u);  // 006AD34B mov eax, [edx+0x968]
    Push(c, 0x124D7EA0u);  // 006AD351 push 0x124D7EA0
    Push(c, c.eax);  // 006AD356 push eax
    CallAt(c, R32(0x9221A4u), 0x006AD35D);  // 006AD357 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006AD35D add esp, 0x08
    c.eax = 0x7151174u;  // 006AD360 mov eax, 0x7151174
    Push(c, c.eax);  // 006AD365 push eax
    Push(c, c.ecx);  // 006AD366 push ecx
    c.ecx = R32(0x921F94u);  // 006AD367 mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x968u);  // 006AD36D mov edx, [ecx+0x968]
    c.eax = c.esp;  // 006AD373 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006AD375 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006AD379 mov [eax], edx
    CallAt(c, 0x001AD3F0, 0x006AD380);  // 006AD37B call 0x001AD3F0
    c.eax = R32(0x921F94u);  // 006AD380 mov eax, [0x00921F94]
    c.ecx = R32(c.eax + 0x968u);  // 006AD385 mov ecx, [eax+0x968]
    Push(c, 0x738B1A5u);  // 006AD38B push 0x738B1A5
    Push(c, 0xC1165808u);  // 006AD390 push 0xC1165808
    Push(c, 0x70B89A4u);  // 006AD395 push 0x70B89A4
    Push(c, c.ecx);  // 006AD39A push ecx
    CallAt(c, R32(0x922710u), 0x006AD3A1);  // 006AD39B call [0x00922710]
    c.edx = R32(0x921F94u);  // 006AD3A1 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x9BCu);  // 006AD3A7 mov eax, [edx+0x9BC]
    Push(c, c.eax);  // 006AD3AD push eax
    CallAt(c, R32(0x9221F4u), 0x006AD3B4);  // 006AD3AE call [0x009221F4]
    c.ecx = c.esp + 0x24u;  // 006AD3B4 lea ecx, [esp+0x24]
    Push(c, c.ecx);  // 006AD3B8 push ecx
    CallAt(c, R32(0x92291Cu), 0x006AD3BF);  // 006AD3B9 call [0x0092291C]
    c.edx = c.esp + 0x2Cu;  // 006AD3BF lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006AD3C3 push edx
    CallAt(c, R32(0x92291Cu), 0x006AD3CA);  // 006AD3C4 call [0x0092291C]
    c.ecx = R32(c.esp + 0x3Cu);  // 006AD3CA mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x24u;  // 006AD3CE add esp, 0x24
    c.esi = Pop(c);  // 006AD3D1 pop esi
    W32(c.fs_base, c.ecx);  // 006AD3D2 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006AD3D9 pop ebx
    c.esp = c.esp + 0x1Cu;  // 006AD3DA add esp, 0x1C
    return Ret(c);  // 006AD3DD ret
}

// BroLvl_omaha_beach_FinalBunkerExplode_WaitNotifyLoop_6B0940 (006B0940): a piece of BroLvl_omaha_beach_FinalBunkerExplode (+0x350); the texts player_boat_done, death, lci_sinking, flak, mf_85_armour_w, OMA_SHORE_GUNS; calls Scr_EndOnString, ScrWait_NotifyName, ScrHandle_GetString2B48, Scr_GetArgStrings, ScriptString_Release, DynArray_Resize, ScrHandle_GetString2C28, ScriptString_Equals, Scr_Free, Scr_Wait, ScriptString_FromText; the script interface's 0x922188, 0x922BA0, 0x922290, 0x922230, 0x9221E0, 0x9221DC; a loop; an SEH frame
void BroLvl_omaha_beach_FinalBunkerExplode_WaitNotifyLoop_6B0940(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006B0940 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006B0946 push 0xFFFFFFFF
    Push(c, 0x35DA3Du);  // 006B0948 push 0x35DA3D
    Push(c, c.eax);  // 006B094D push eax
    c.eax = R32(0x921F94u);  // 006B094E mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006B0953 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x44u;  // 006B095A sub esp, 0x44
    Push(c, c.ebx);  // 006B095D push ebx
    Push(c, c.esi);  // 006B095E push esi
    Push(c, c.edi);  // 006B095F push edi
    c.edi = 0u;  // 006B0960 xor edi, edi
    if (c.eax != c.edi) {  // 006B0964 jz 0x006B096B
        c.ecx = c.eax + 0x4u;  // 006B0966 lea ecx, [eax+0x04]
        goto loc_006B096D;  // 006B0969 jmp 0x006B096D
    }
    c.ecx = 0u;  // 006B096B xor ecx, ecx
loc_006B096D:
    Push(c, 0x815F04u);  // 006B096D push 0x815F04
    Push(c, c.ecx);  // 006B0972 push ecx
    c.ecx = R32(c.ecx);  // 006B0973 mov ecx, [ecx]
    c.eax = c.esp;  // 006B0975 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B0977 mov [esp+0x18], esp
    W32(c.eax, c.ecx);  // 006B097B mov [eax], ecx
    CallAt(c, 0x0011D930, 0x006B0982);  // 006B097D call 0x0011D930
    c.esi = R32(c.esp + 0x68u);  // 006B0982 mov esi, [esp+0x68]
    c.esp = c.esp + 0x8u;  // 006B0986 add esp, 0x08
    Push(c, 0x831F60u);  // 006B0989 push 0x831F60
    Push(c, c.ecx);  // 006B098E push ecx
    c.eax = c.esp;  // 006B098F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B0991 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006B0995 mov [eax], esi
    CallAt(c, 0x0011D930, 0x006B099C);  // 006B0997 call 0x0011D930
    Push(c, 0x8FC7F4D3u);  // 006B099C push 0x8FC7F4D3
    Push(c, c.esi);  // 006B09A1 push esi
    CallAt(c, R32(0x922188u), 0x006B09A8);  // 006B09A2 call [0x00922188]
    c.eax = R32(0x921F94u);  // 006B09A8 mov eax, [0x00921F94]
    c.esp = c.esp + 0x10u;  // 006B09AD add esp, 0x10
    if (c.eax != c.edi) {  // 006B09B2 jz 0x006B09B9
        c.ecx = c.eax + 0x4u;  // 006B09B4 lea ecx, [eax+0x04]
        goto loc_006B09BB;  // 006B09B7 jmp 0x006B09BB
    }
    c.ecx = 0u;  // 006B09B9 xor ecx, ecx
loc_006B09BB:
    c.edx = R32(c.ecx);  // 006B09BB mov edx, [ecx]
    Push(c, 0x815FB0u);  // 006B09BD push 0x815FB0
    Push(c, c.ecx);  // 006B09C2 push ecx
    c.eax = c.esp;  // 006B09C3 mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006B09C5 mov [esp+0x18], esp
    W32(c.eax, c.edx);  // 006B09C9 mov [eax], edx
    CallAt(c, 0x0011E750, 0x006B09D0);  // 006B09CB call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006B09D0 add esp, 0x08
    W32(c.esp + 0x14u, c.edi);  // 006B09D3 mov [esp+0x14], edi
    W32(c.esp + 0x18u, c.edi);  // 006B09D7 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006B09DB mov [esp+0x1C], edi
    c.eax = c.esp + 0xCu;  // 006B09DF lea eax, [esp+0x0C]
    Push(c, c.eax);  // 006B09E3 push eax
    c.ecx = c.esp + 0x64u;  // 006B09E4 lea ecx, [esp+0x64]
    W32(c.esp + 0x5Cu, c.edi);  // 006B09E8 mov [esp+0x5C], edi
    CallAt(c, 0x00119E50, 0x006B09F1);  // 006B09EC call 0x00119E50
    Push(c, c.edi);  // 006B09F1 push edi
    c.edx = c.esp + 0x18u;  // 006B09F2 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B09F6 push edx
    c.ecx = 0xD786B4Cu;  // 006B09F7 mov ecx, 0xD786B4C
    Push(c, c.ecx);  // 006B09FC push ecx
    Push(c, c.eax);  // 006B09FD push eax
    W8(c.esp + 0x68u, uint8_t(0x1u));  // 006B09FE mov byte ptr [esp+0x68], 0x01
    CallAt(c, 0x0011F5D0, 0x006B0A08);  // 006B0A03 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B0A08 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B0A0B lea ecx, [esp+0x0C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006B0A0F mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006B0A19);  // 006B0A14 call 0x0011D640
    c.eax = R32(c.esp + 0x1Cu);  // 006B0A19 mov eax, [esp+0x1C]
    c.ecx = 0u;  // 006B0A1D xor ecx, ecx
    c.esi = 0u;  // 006B0A1F xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.edi)) ? 1u : 0u);  // 006B0A23 setnle cl
    if (c.ecx == c.edi) goto loc_006B0A96;  // 006B0A28 jz 0x006B0A96
    c.ebx = c.ebx;  // 006B0A2A lea ebx, [ebx]
loc_006B0A30:
    if (c.esi < c.eax) {  // 006B0A32 jnb 0x006B0A3D
        c.eax = R32(c.esp + 0x14u);  // 006B0A34 mov eax, [esp+0x14]
        c.ecx = c.eax + c.esi * 4;  // 006B0A38 lea ecx, [eax+esi*4]
        goto loc_006B0A55;  // 006B0A3B jmp 0x006B0A55
    }
    c.eax = c.esi + 0x1u;  // 006B0A3D lea eax, [esi+0x01]
    c.ecx = c.eax + 0x3u;  // 006B0A40 lea ecx, [eax+0x03]
    Push(c, c.ecx);  // 006B0A43 push ecx
    Push(c, c.eax);  // 006B0A44 push eax
    c.ecx = c.esp + 0x1Cu;  // 006B0A45 lea ecx, [esp+0x1C]
    CallAt(c, 0x00015A90, 0x006B0A4E);  // 006B0A49 call 0x00015A90
    c.edx = R32(c.esp + 0x14u);  // 006B0A4E mov edx, [esp+0x14]
    c.ecx = c.edx + c.esi * 4;  // 006B0A52 lea ecx, [edx+esi*4]
loc_006B0A55:
    c.eax = c.esp + 0x60u;  // 006B0A55 lea eax, [esp+0x60]
    Push(c, c.eax);  // 006B0A59 push eax
    CallAt(c, 0x0011A0D0, 0x006B0A5F);  // 006B0A5A call 0x0011A0D0
    Push(c, 0x817E68u);  // 006B0A5F push 0x817E68
    Push(c, c.eax);  // 006B0A64 push eax
    W8(c.esp + 0x60u, uint8_t(0x2u));  // 006B0A65 mov byte ptr [esp+0x60], 0x02
    CallAt(c, 0x0011D7C0, 0x006B0A6F);  // 006B0A6A call 0x0011D7C0
    c.esp = c.esp + 0x8u;  // 006B0A6F add esp, 0x08
    c.ecx = c.esp + 0x60u;  // 006B0A72 lea ecx, [esp+0x60]
    SetLow8(c.ebx, (c.eax & 0xFF));  // 006B0A76 mov bl, al
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006B0A78 mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006B0A82);  // 006B0A7D call 0x0011D640
    if ((c.ebx & 0xFF) != 0) goto loc_006B0AC1;  // 006B0A84 jnz 0x006B0AC1
    c.eax = R32(c.esp + 0x1Cu);  // 006B0A86 mov eax, [esp+0x1C]
    c.esi = c.esi + 1u;  // 006B0A8A inc esi
    c.ecx = 0u;  // 006B0A8B xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B0A8F setl cl
    if (c.ecx != c.edi) goto loc_006B0A30;  // 006B0A94 jnz 0x006B0A30
loc_006B0A96:
    c.eax = R32(c.esp + 0x14u);  // 006B0A96 mov eax, [esp+0x14]
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x58u, 0xFFFFFFFFu);  // 006B0A9C mov dword ptr [esp+0x58], 0xFFFFFFFF
    if (ua != ub) {  // 006B0AA4 jz 0x006B0AAF
        Push(c, c.eax);  // 006B0AA6 push eax
        CallAt(c, 0x002F5E10, 0x006B0AAC);  // 006B0AA7 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B0AAC add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x50u);  // 006B0AAF mov ecx, [esp+0x50]
    c.edi = Pop(c);  // 006B0AB3 pop edi
    c.esi = Pop(c);  // 006B0AB4 pop esi
    W32(c.fs_base, c.ecx);  // 006B0AB5 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B0ABC pop ebx
    c.esp = c.esp + 0x50u;  // 006B0ABD add esp, 0x50
    return Ret(c);  // 006B0AC0 ret
loc_006B0AC1:
    SetLow8(c.ebx, 0x4u);  // 006B0AC1 mov bl, 0x04
loc_006B0AC3:
    if (c.esi >= R32(c.esp + 0x1Cu)) {  // 006B0AC7 jb 0x006B0ADA
        c.edx = c.esi + 0x4u;  // 006B0AC9 lea edx, [esi+0x04]
        Push(c, c.edx);  // 006B0ACC push edx
        c.eax = c.esi + 0x1u;  // 006B0ACD lea eax, [esi+0x01]
        Push(c, c.eax);  // 006B0AD0 push eax
        c.ecx = c.esp + 0x1Cu;  // 006B0AD1 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006B0ADA);  // 006B0AD5 call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x14u);  // 006B0ADA mov ecx, [esp+0x14]
    c.edx = R32(c.ecx + c.esi * 4);  // 006B0ADE mov edx, [ecx+esi*4]
    c.eax = c.ecx + c.esi * 4;  // 006B0AE1 lea eax, [ecx+esi*4]
    Push(c, c.edx);  // 006B0AE4 push edx
    c.eax = c.esp + 0x48u;  // 006B0AE5 lea eax, [esp+0x48]
    Push(c, c.eax);  // 006B0AE9 push eax
    CallAt(c, R32(0x922BA0u), 0x006B0AF0);  // 006B0AEA call [0x00922BA0]
    c.ecx = R32(c.eax);  // 006B0AF0 mov ecx, [eax]
    LoadSS(c, 0, R32(0x922EB8u));  // 006B0AF2 movss xmm0, dword ptr [0x00922EB8]
    W32(c.esp + 0x34u, c.ecx);  // 006B0AFA mov [esp+0x34], ecx
    c.edx = R32(c.eax + 0x4u);  // 006B0AFE mov edx, [eax+0x04]
    W32(c.esp + 0x38u, c.edx);  // 006B0B01 mov [esp+0x38], edx
    c.eax = R32(c.eax + 0x8u);  // 006B0B05 mov eax, [eax+0x08]
    c.ecx = c.esp + 0x34u;  // 006B0B08 lea ecx, [esp+0x34]
    Push(c, c.ecx);  // 006B0B0C push ecx
    c.edx = c.esp + 0x2Cu;  // 006B0B0D lea edx, [esp+0x2C]
    Push(c, c.edx);  // 006B0B11 push edx
    W32(c.esp + 0x44u, c.eax);  // 006B0B12 mov [esp+0x44], eax
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006B0B16 movss [esp+0x30], xmm0
    W32(c.esp + 0x34u, c.xmm[0].u[0]);  // 006B0B1C movss [esp+0x34], xmm0
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006B0B22 movss [esp+0x38], xmm0
    CallAt(c, R32(0x922290u), 0x006B0B2E);  // 006B0B28 call [0x00922290]
    Push(c, 0x40000000u);  // 006B0B2E push 0x40000000
    CallAt(c, R32(0x922230u), 0x006B0B39);  // 006B0B33 call [0x00922230]
    FstpF(c, c.esp + 0x10u);  // 006B0B39 fstp [esp+0x10]
    c.esp = c.esp + 0x10u;  // 006B0B3D add esp, 0x10
    CallAt(c, 0x0011E4F0, 0x006B0B45);  // 006B0B40 call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B0B45 add esp, 0x04
    Push(c, 0x817E58u);  // 006B0B48 push 0x817E58
    c.ecx = c.esp + 0x64u;  // 006B0B4D lea ecx, [esp+0x64]
    CallAt(c, 0x0011EB50, 0x006B0B56);  // 006B0B51 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x58u, uint8_t(0x3u));  // 006B0B5A mov byte ptr [esp+0x58], 0x03
    if (ua >= ub) {  // 006B0B5F jb 0x006B0B72
        c.ecx = c.esi + 0x4u;  // 006B0B61 lea ecx, [esi+0x04]
        Push(c, c.ecx);  // 006B0B64 push ecx
        c.edx = c.esi + 0x1u;  // 006B0B65 lea edx, [esi+0x01]
        Push(c, c.edx);  // 006B0B68 push edx
        c.ecx = c.esp + 0x1Cu;  // 006B0B69 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006B0B72);  // 006B0B6D call 0x00015A90
    }
    c.ecx = R32(c.esp + 0x20u);  // 006B0B72 mov ecx, [esp+0x20]
    c.edx = R32(c.esp + 0x24u);  // 006B0B76 mov edx, [esp+0x24]
    c.eax = R32(c.esp + 0x14u);  // 006B0B7A mov eax, [esp+0x14]
    Push(c, c.edi);  // 006B0B7E push edi
    W32(c.esp + 0x3Cu, c.ecx);  // 006B0B7F mov [esp+0x3C], ecx
    c.ecx = R32(c.esp + 0x2Cu);  // 006B0B83 mov ecx, [esp+0x2C]
    W32(c.esp + 0x40u, c.edx);  // 006B0B87 mov [esp+0x40], edx
    Push(c, c.edi);  // 006B0B8B push edi
    c.edx = c.esp + 0x40u;  // 006B0B8C lea edx, [esp+0x40]
    W32(c.esp + 0x48u, c.ecx);  // 006B0B90 mov [esp+0x48], ecx
    Push(c, c.edx);  // 006B0B94 push edx
    c.eax = c.eax + c.esi * 4;  // 006B0B95 lea eax, [eax+esi*4]
    c.eax = R32(c.eax);  // 006B0B98 mov eax, [eax]
    c.ecx = c.esp + 0x6Cu;  // 006B0B9A lea ecx, [esp+0x6C]
    Push(c, c.ecx);  // 006B0B9E push ecx
    Push(c, c.eax);  // 006B0B9F push eax
    CallAt(c, R32(0x9221E0u), 0x006B0BA6);  // 006B0BA0 call [0x009221E0]
    c.esp = c.esp + 0x14u;  // 006B0BA6 add esp, 0x14
    c.ecx = c.esp + 0x60u;  // 006B0BA9 lea ecx, [esp+0x60]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006B0BAD mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006B0BB7);  // 006B0BB2 call 0x0011D640
    Push(c, 0x817E48u);  // 006B0BB7 push 0x817E48
    c.ecx = c.esp + 0x10u;  // 006B0BBC lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006B0BC5);  // 006B0BC0 call 0x0011EB50
    ua = c.esi; ub = R32(c.esp + 0x1Cu);
    W8(c.esp + 0x58u, uint8_t((c.ebx & 0xFF)));  // 006B0BC9 mov byte ptr [esp+0x58], bl
    if (ua >= ub) {  // 006B0BCD jb 0x006B0BE0
        c.eax = c.esi + 0x4u;  // 006B0BCF lea eax, [esi+0x04]
        Push(c, c.eax);  // 006B0BD2 push eax
        c.ecx = c.esi + 0x1u;  // 006B0BD3 lea ecx, [esi+0x01]
        Push(c, c.ecx);  // 006B0BD6 push ecx
        c.ecx = c.esp + 0x1Cu;  // 006B0BD7 lea ecx, [esp+0x1C]
        CallAt(c, 0x00015A90, 0x006B0BE0);  // 006B0BDB call 0x00015A90
    }
    c.edx = R32(c.esp + 0x14u);  // 006B0BE0 mov edx, [esp+0x14]
    Push(c, c.edi);  // 006B0BE4 push edi
    Push(c, c.edi);  // 006B0BE5 push edi
    c.eax = c.edx + c.esi * 4;  // 006B0BE6 lea eax, [edx+esi*4]
    c.eax = R32(c.eax);  // 006B0BE9 mov eax, [eax]
    Push(c, c.edi);  // 006B0BEB push edi
    c.ecx = c.esp + 0x18u;  // 006B0BEC lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006B0BF0 push ecx
    Push(c, c.eax);  // 006B0BF1 push eax
    CallAt(c, R32(0x9221DCu), 0x006B0BF8);  // 006B0BF2 call [0x009221DC]
    c.esp = c.esp + 0x14u;  // 006B0BF8 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006B0BFB lea ecx, [esp+0x0C]
    W8(c.esp + 0x58u, uint8_t(0x0u));  // 006B0BFF mov byte ptr [esp+0x58], 0x00
    CallAt(c, 0x0011D640, 0x006B0C09);  // 006B0C04 call 0x0011D640
    Push(c, 0x40400000u);  // 006B0C09 push 0x40400000
    CallAt(c, 0x0011E4F0, 0x006B0C13);  // 006B0C0E call 0x0011E4F0
    c.esp = c.esp + 0x4u;  // 006B0C13 add esp, 0x04
    goto loc_006B0AC3;  // 006B0C16 jmp 0x006B0AC3
}

// BroLvl_omaha_beach_SkipToBunker_WaitOnObjectLoop_6B5140 (006B5140): the texts targetname, bunker_skip, jcauto9496, bunker, objective_complete_; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, Scr_GetArgStrings, DynArray_Resize, BroLvl_omaheach_EntVecThreads, BroScr_GetFriendlyChainNode, ScrString_AppendInt, Scr_HashScriptString, Scr_WaitFrames, Scr_Free; the script interface's 0x922540, 0x9221CC, 0x922AB8, 0x9227F4, 0x92249C, 0x9227FC, 0x922520, 0x922618, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_SkipToBunker_WaitOnObjectLoop_6B5140(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    Push(c, 0xFFFFFFFFu);  // 006B5140 push 0xFFFFFFFF
    Push(c, 0x35DED7u);  // 006B5142 push 0x35DED7
    c.eax = R32(c.fs_base);  // 006B5147 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006B514D push eax
    W32(c.fs_base, c.esp);  // 006B514E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006B5155 sub esp, 0x38
    c.eax = R32(0x921F94u);  // 006B5158 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x840u);  // 006B515D mov eax, [eax+0x840]
    Push(c, c.ebx);  // 006B5163 push ebx
    Push(c, c.esi);  // 006B5164 push esi
    Push(c, c.edi);  // 006B5165 push edi
    Push(c, c.eax);  // 006B5166 push eax
    CallAt(c, R32(0x922540u), 0x006B516D);  // 006B5167 call [0x00922540]
    c.ecx = R32(0x921F94u);  // 006B516D mov ecx, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006B5173 add esp, 0x04
    W32(c.ecx + 0x844u, 0x5u);  // 006B5176 mov dword ptr [ecx+0x844], 0x05
    Push(c, 0x82DDA8u);  // 006B5180 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006B5185 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006B518E);  // 006B5189 call 0x0011EB50
    c.ebx = 0u;  // 006B518E xor ebx, ebx
    Push(c, 0x818000u);  // 006B5190 push 0x818000
    c.ecx = c.esp + 0x10u;  // 006B5195 lea ecx, [esp+0x10]
    W32(c.esp + 0x50u, c.ebx);  // 006B5199 mov [esp+0x50], ebx
    CallAt(c, 0x0011EB50, 0x006B51A2);  // 006B519D call 0x0011EB50
    Push(c, c.ebx);  // 006B51A2 push ebx
    Push(c, c.ebx);  // 006B51A3 push ebx
    c.edx = c.esp + 0x18u;  // 006B51A4 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B51A8 push edx
    c.eax = c.esp + 0x18u;  // 006B51A9 lea eax, [esp+0x18]
    Push(c, c.eax);  // 006B51AD push eax
    W8(c.esp + 0x5Cu, uint8_t(0x1u));  // 006B51AE mov byte ptr [esp+0x5C], 0x01
    CallAt(c, R32(0x9221CCu), 0x006B51B9);  // 006B51B3 call [0x009221CC]
    c.edi = c.eax;  // 006B51B9 mov edi, eax
    c.esp = c.esp + 0x10u;  // 006B51BB add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006B51C1 lea ecx, [esp+0x0C]
    if (c.edi == 0xFFFFFFFFu) c.edi = c.ebx;  // 006B51C5 cmovz edi, ebx (flags of 006B51BE cmp edi, 0xFFFFFFFF)
    W8(c.esp + 0x4Cu, uint8_t((c.ebx & 0xFF)));  // 006B51C8 mov byte ptr [esp+0x4C], bl
    CallAt(c, 0x0011D640, 0x006B51D1);  // 006B51CC call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006B51D1 lea ecx, [esp+0x10]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006B51D5 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006B51E2);  // 006B51DD call 0x0011D640
    c.ecx = c.esp + 0x38u;  // 006B51E2 lea ecx, [esp+0x38]
    Push(c, c.edi);  // 006B51E6 push edi
    Push(c, c.ecx);  // 006B51E7 push ecx
    CallAt(c, R32(0x922AB8u), 0x006B51EE);  // 006B51E8 call [0x00922AB8]
    c.edx = R32(c.eax);  // 006B51EE mov edx, [eax]
    W32(c.esp + 0x34u, c.edx);  // 006B51F0 mov [esp+0x34], edx
    c.ecx = R32(c.eax + 0x4u);  // 006B51F4 mov ecx, [eax+0x04]
    W32(c.esp + 0x38u, c.ecx);  // 006B51F7 mov [esp+0x38], ecx
    c.edx = R32(c.eax + 0x8u);  // 006B51FB mov edx, [eax+0x08]
    c.ecx = R32(0x921FA8u);  // 006B51FE mov ecx, [0x00921FA8]
    c.eax = c.esp + 0x34u;  // 006B5204 lea eax, [esp+0x34]
    Push(c, c.eax);  // 006B5208 push eax
    Push(c, c.ecx);  // 006B5209 push ecx
    W32(c.esp + 0x44u, c.edx);  // 006B520A mov [esp+0x44], edx
    CallAt(c, R32(0x9227F4u), 0x006B5214);  // 006B520E call [0x009227F4]
    c.edx = c.esp + 0x48u;  // 006B5214 lea edx, [esp+0x48]
    Push(c, c.edi);  // 006B5218 push edi
    Push(c, c.edx);  // 006B5219 push edx
    CallAt(c, R32(0x922AB8u), 0x006B5220);  // 006B521A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006B5220 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B5222 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B5225 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006B5228 push eax
    Push(c, c.edx);  // 006B5229 push edx
    Push(c, c.ecx);  // 006B522A push ecx
    CallAt(c, R32(0x92249Cu), 0x006B5231);  // 006B522B call [0x0092249C]
    Push(c, c.eax);  // 006B5231 push eax
    CallAt(c, 0x0011E780, 0x006B5237);  // 006B5232 call 0x0011E780
    c.ecx = R32(0x921FA8u);  // 006B5237 mov ecx, [0x00921FA8]
    c.xmm[0] = X86Xmm{};  // 006B523D xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83EB60u));  // 006B5240 movss xmm1, dword ptr [0x0083EB60]
    c.eax = c.esp + 0x54u;  // 006B5248 lea eax, [esp+0x54]
    Push(c, c.eax);  // 006B524C push eax
    Push(c, c.ecx);  // 006B524D push ecx
    W32(c.esp + 0x5Cu, c.xmm[0].u[0]);  // 006B524E movss [esp+0x5C], xmm0
    W32(c.esp + 0x60u, c.xmm[1].u[0]);  // 006B5254 movss [esp+0x60], xmm1
    W32(c.esp + 0x64u, c.xmm[0].u[0]);  // 006B525A movss [esp+0x64], xmm0
    CallAt(c, R32(0x9227FCu), 0x006B5266);  // 006B5260 call [0x009227FC]
    c.esp = c.esp + 0x30u;  // 006B5266 add esp, 0x30
    W32(c.esp + 0x20u, c.ebx);  // 006B5269 mov [esp+0x20], ebx
    W32(c.esp + 0x24u, c.ebx);  // 006B526D mov [esp+0x24], ebx
    W32(c.esp + 0x28u, c.ebx);  // 006B5271 mov [esp+0x28], ebx
    Push(c, 0x818078u);  // 006B5275 push 0x818078
    c.ecx = c.esp + 0x14u;  // 006B527A lea ecx, [esp+0x14]
    W32(c.esp + 0x50u, 0x2u);  // 006B527E mov dword ptr [esp+0x50], 0x02
    CallAt(c, 0x0011EB50, 0x006B528B);  // 006B5286 call 0x0011EB50
    Push(c, c.ebx);  // 006B528B push ebx
    c.edx = c.esp + 0x24u;  // 006B528C lea edx, [esp+0x24]
    Push(c, c.edx);  // 006B5290 push edx
    c.eax = 0xD786B4Cu;  // 006B5291 mov eax, 0xD786B4C
    Push(c, c.eax);  // 006B5296 push eax
    c.eax = c.esp + 0x1Cu;  // 006B5297 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006B529B push eax
    W8(c.esp + 0x5Cu, uint8_t(0x3u));  // 006B529C mov byte ptr [esp+0x5C], 0x03
    CallAt(c, 0x0011F5D0, 0x006B52A6);  // 006B52A1 call 0x0011F5D0
    c.esp = c.esp + 0x10u;  // 006B52A6 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006B52A9 lea ecx, [esp+0x10]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006B52AD mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006B52B7);  // 006B52B2 call 0x0011D640
    c.eax = R32(c.esp + 0x28u);  // 006B52B7 mov eax, [esp+0x28]
    c.ecx = 0u;  // 006B52BB xor ecx, ecx
    c.esi = 0u;  // 006B52BD xor esi, esi
    SetLow8(c.ecx, (int32_t(c.eax) > int32_t(c.ebx)) ? 1u : 0u);  // 006B52C1 setnle cl
    if (c.ecx == c.ebx) goto loc_006B530A;  // 006B52C6 jz 0x006B530A
loc_006B52C8:
    if (c.esi < c.eax) {  // 006B52CA jnb 0x006B52D5
        c.ecx = R32(c.esp + 0x20u);  // 006B52CC mov ecx, [esp+0x20]
        c.eax = c.ecx + c.esi * 4;  // 006B52D0 lea eax, [ecx+esi*4]
        goto loc_006B52ED;  // 006B52D3 jmp 0x006B52ED
    }
    c.eax = c.esi + 0x1u;  // 006B52D5 lea eax, [esi+0x01]
    c.edx = c.eax + 0x3u;  // 006B52D8 lea edx, [eax+0x03]
    Push(c, c.edx);  // 006B52DB push edx
    Push(c, c.eax);  // 006B52DC push eax
    c.ecx = c.esp + 0x28u;  // 006B52DD lea ecx, [esp+0x28]
    CallAt(c, 0x00015A90, 0x006B52E6);  // 006B52E1 call 0x00015A90
    c.eax = R32(c.esp + 0x20u);  // 006B52E6 mov eax, [esp+0x20]
    c.eax = c.eax + c.esi * 4;  // 006B52EA lea eax, [eax+esi*4]
loc_006B52ED:
    c.eax = R32(c.eax);  // 006B52ED mov eax, [eax]
    Push(c, c.ebx);  // 006B52EF push ebx
    Push(c, c.eax);  // 006B52F0 push eax
    CallAt(c, R32(0x922520u), 0x006B52F7);  // 006B52F1 call [0x00922520]
    c.eax = R32(c.esp + 0x30u);  // 006B52F7 mov eax, [esp+0x30]
    c.esp = c.esp + 0x8u;  // 006B52FB add esp, 0x08
    c.esi = c.esi + 1u;  // 006B52FE inc esi
    c.ecx = 0u;  // 006B52FF xor ecx, ecx
    SetLow8(c.ecx, (int32_t(c.esi) < int32_t(c.eax)) ? 1u : 0u);  // 006B5303 setl cl
    if (c.ecx != c.ebx) goto loc_006B52C8;  // 006B5308 jnz 0x006B52C8
loc_006B530A:
    c.ecx = c.esp + 0x38u;  // 006B530A lea ecx, [esp+0x38]
    Push(c, c.edi);  // 006B530E push edi
    Push(c, c.ecx);  // 006B530F push ecx
    CallAt(c, R32(0x922AB8u), 0x006B5316);  // 006B5310 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006B5316 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006B5318 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006B531B mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006B531E xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F01Cu));  // 006B5321 movss xmm1, dword ptr [0x0083F01C]
    c.esp = c.esp + 0x4u;  // 006B5329 add esp, 0x04
    c.esi = c.esp;  // 006B532C mov esi, esp
    W8(c.esi, uint8_t((c.ebx & 0xFF)));  // 006B532E mov byte ptr [esi], bl
    W32(c.esp + 0x1Cu, c.esp);  // 006B5330 mov [esp+0x1C], esp
    c.esp = c.esp - 0xCu;  // 006B5334 sub esp, 0x0C
    W32(c.esp + 0x3Cu, c.xmm[0].u[0]);  // 006B5337 movss [esp+0x3C], xmm0
    c.edi = R32(c.esp + 0x3Cu);  // 006B533D mov edi, [esp+0x3C]
    c.esi = c.esp;  // 006B5341 mov esi, esp
    W32(c.esi, c.edi);  // 006B5343 mov [esi], edi
    W32(c.esp + 0x40u, c.xmm[1].u[0]);  // 006B5345 movss [esp+0x40], xmm1
    c.edi = R32(c.esp + 0x40u);  // 006B534B mov edi, [esp+0x40]
    W32(c.esi + 0x4u, c.edi);  // 006B534F mov [esi+0x04], edi
    W32(c.esp + 0x44u, c.xmm[0].u[0]);  // 006B5352 movss [esp+0x44], xmm0
    c.edi = R32(c.esp + 0x44u);  // 006B5358 mov edi, [esp+0x44]
    W32(c.esi + 0x8u, c.edi);  // 006B535C mov [esi+0x08], edi
    c.esp = c.esp - 0xCu;  // 006B535F sub esp, 0x0C
    c.esi = c.esp;  // 006B5362 mov esi, esp
    W32(c.esi, c.ecx);  // 006B5364 mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 006B5366 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 006B5369 mov [esi+0x08], eax
    CallAt(c, 0x006B0C20, 0x006B5371);  // 006B536C call 0x006B0C20
    c.esp = c.esp + 0x18u;  // 006B5371 add esp, 0x18
    c.ecx = c.esp;  // 006B5374 mov ecx, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006B5376 mov [esp+0x1C], esp
    Push(c, 0x8184C0u);  // 006B537A push 0x8184C0
    CallAt(c, 0x0011EB50, 0x006B5384);  // 006B537F call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006B5384 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006B5388 push edx
    CallAt(c, 0x001AA3B0, 0x006B538E);  // 006B5389 call 0x001AA3B0
    c.eax = R32(0x921F94u);  // 006B538E mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006B5393 mov eax, [eax+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 006B5399 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006B539D push ecx
    Push(c, c.eax);  // 006B539E push eax
    CallAt(c, R32(0x922618u), 0x006B53A5);  // 006B539F call [0x00922618]
    c.esp = c.esp + 0x10u;  // 006B53A5 add esp, 0x10
    c.esi = 0x1u;  // 006B53A8 mov esi, 0x01
    c.ecx = c.ecx;  // 006B53AD lea ecx, [ecx]
loc_006B53B0:
    c.eax = R32(0x921F94u);  // 006B53B0 mov eax, [0x00921F94]
    if (c.eax != c.ebx) {  // 006B53B7 jz 0x006B53BE
        c.edi = c.eax + 0x4u;  // 006B53B9 lea edi, [eax+0x04]
        goto loc_006B53C0;  // 006B53BC jmp 0x006B53C0
    }
    c.edi = 0u;  // 006B53BE xor edi, edi
loc_006B53C0:
    Push(c, c.esi);  // 006B53C0 push esi
    c.edx = c.esp + 0x1Cu;  // 006B53C1 lea edx, [esp+0x1C]
    Push(c, 0x8184ACu);  // 006B53C5 push 0x8184AC
    Push(c, c.edx);  // 006B53CA push edx
    CallAt(c, 0x0011A7D0, 0x006B53D0);  // 006B53CB call 0x0011A7D0
    Push(c, c.eax);  // 006B53D0 push eax
    c.eax = c.esp + 0x2Cu;  // 006B53D1 lea eax, [esp+0x2C]
    Push(c, c.eax);  // 006B53D5 push eax
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 006B53D6 mov byte ptr [esp+0x60], 0x04
    CallAt(c, 0x0011D8B0, 0x006B53E0);  // 006B53DB call 0x0011D8B0
    c.eax = R32(c.eax);  // 006B53E0 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006B53E2 mov ecx, [edi]
    Push(c, c.eax);  // 006B53E4 push eax
    Push(c, c.ecx);  // 006B53E5 push ecx
    CallAt(c, R32(0x9221A4u), 0x006B53EC);  // 006B53E6 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006B53EC add esp, 0x1C
    c.ecx = c.esp + 0x18u;  // 006B53EF lea ecx, [esp+0x18]
    W8(c.esp + 0x4Cu, uint8_t(0x2u));  // 006B53F3 mov byte ptr [esp+0x4C], 0x02
    CallAt(c, 0x0011D640, 0x006B53FD);  // 006B53F8 call 0x0011D640
    Push(c, c.ebx);  // 006B53FD push ebx
    CallAt(c, 0x0011E540, 0x006B5403);  // 006B53FE call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006B5403 add esp, 0x04
    c.esi = c.esi + 1u;  // 006B5406 inc esi
    c.eax = 0u;  // 006B5407 xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x6u)) ? 1u : 0u);  // 006B540C setl al
    if (c.eax != c.ebx) goto loc_006B53B0;  // 006B5411 jnz 0x006B53B0
    c.eax = R32(c.esp + 0x20u);  // 006B5413 mov eax, [esp+0x20]
    ua = c.eax; ub = c.ebx;
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006B5419 mov dword ptr [esp+0x4C], 0xFFFFFFFF
    if (ua != ub) {  // 006B5421 jz 0x006B542C
        Push(c, c.eax);  // 006B5423 push eax
        CallAt(c, 0x002F5E10, 0x006B5429);  // 006B5424 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006B5429 add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x44u);  // 006B542C mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006B5430 pop edi
    c.esi = Pop(c);  // 006B5431 pop esi
    W32(c.fs_base, c.ecx);  // 006B5432 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006B5439 pop ebx
    c.esp = c.esp + 0x44u;  // 006B543A add esp, 0x44
    return Ret(c);  // 006B543D ret
}

// BroLvl_omaha_beach_SkipToBarricade_WaitOnObjectLoop_6C4F60 (006C4F60): the texts targetname, barricade_skip, barricade, objective_complete_, barricade_explode, mortar_beach; calls ScriptString_FromText, ScriptString_Release, Scr_WaitOnObject, BroLvl_omaheach_EntVecThreads, BroScr_GetFriendlyChainNode, BroLvl_omaha_beach_TankDozer, ScrString_AppendInt, Scr_HashScriptString, Scr_WaitFrames, Scr_StartThread_ent_str_str_PROLOGUE; the script interface's 0x9221CC, 0x922AB8, 0x9227F4, 0x9227FC, 0x92249C, 0x922618, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_SkipToBarricade_WaitOnObjectLoop_6C4F60(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C4F60 push 0xFFFFFFFF
    Push(c, 0x35EB24u);  // 006C4F62 push 0x35EB24
    c.eax = R32(c.fs_base);  // 006C4F67 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C4F6D push eax
    W32(c.fs_base, c.esp);  // 006C4F6E mov fs:[0x00000000], esp
    c.esp = c.esp - 0x2Cu;  // 006C4F75 sub esp, 0x2C
    c.eax = R32(0x921F94u);  // 006C4F78 mov eax, [0x00921F94]
    Push(c, c.ebp);  // 006C4F7D push ebp
    Push(c, c.esi);  // 006C4F7E push esi
    Push(c, c.edi);  // 006C4F7F push edi
    Push(c, 0x82DDA8u);  // 006C4F80 push 0x82DDA8
    c.ecx = c.esp + 0x14u;  // 006C4F85 lea ecx, [esp+0x14]
    W32(c.eax + 0x844u, 0x4u);  // 006C4F89 mov dword ptr [eax+0x844], 0x04
    CallAt(c, 0x0011EB50, 0x006C4F98);  // 006C4F93 call 0x0011EB50
    Push(c, 0x818DE8u);  // 006C4F98 push 0x818DE8
    c.ecx = c.esp + 0x10u;  // 006C4F9D lea ecx, [esp+0x10]
    W32(c.esp + 0x44u, 0x0u);  // 006C4FA1 mov dword ptr [esp+0x44], 0x00
    CallAt(c, 0x0011EB50, 0x006C4FAE);  // 006C4FA9 call 0x0011EB50
    Push(c, 0x0u);  // 006C4FAE push 0x00
    Push(c, 0x0u);  // 006C4FB0 push 0x00
    c.ecx = c.esp + 0x18u;  // 006C4FB2 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C4FB6 push ecx
    c.edx = c.esp + 0x18u;  // 006C4FB7 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C4FBB push edx
    W8(c.esp + 0x50u, uint8_t(0x1u));  // 006C4FBC mov byte ptr [esp+0x50], 0x01
    CallAt(c, R32(0x9221CCu), 0x006C4FC7);  // 006C4FC1 call [0x009221CC]
    c.esi = c.eax;  // 006C4FC7 mov esi, eax
    c.ebp = c.ebp | 0xFFFFFFFFu;  // 006C4FC9 or ebp, 0xFFFFFFFF
    c.esp = c.esp + 0x10u;  // 006C4FCC add esp, 0x10
    if (c.esi == c.ebp) {  // 006C4FD1 jnz 0x006C4FD5
        c.esi = 0u;  // 006C4FD3 xor esi, esi
    }
    c.ecx = c.esp + 0xCu;  // 006C4FD5 lea ecx, [esp+0x0C]
    W8(c.esp + 0x40u, uint8_t(0x0u));  // 006C4FD9 mov byte ptr [esp+0x40], 0x00
    CallAt(c, 0x0011D640, 0x006C4FE3);  // 006C4FDE call 0x0011D640
    c.ecx = c.esp + 0x10u;  // 006C4FE3 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 006C4FE7 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x006C4FF0);  // 006C4FEB call 0x0011D640
    c.eax = c.esp + 0x2Cu;  // 006C4FF0 lea eax, [esp+0x2C]
    Push(c, c.esi);  // 006C4FF4 push esi
    Push(c, c.eax);  // 006C4FF5 push eax
    CallAt(c, R32(0x922AB8u), 0x006C4FFC);  // 006C4FF6 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006C4FFC mov ecx, [eax]
    W32(c.esp + 0x28u, c.ecx);  // 006C4FFE mov [esp+0x28], ecx
    c.edx = R32(c.eax + 0x4u);  // 006C5002 mov edx, [eax+0x04]
    W32(c.esp + 0x2Cu, c.edx);  // 006C5005 mov [esp+0x2C], edx
    c.edx = R32(0x921FA8u);  // 006C5009 mov edx, [0x00921FA8]
    c.eax = R32(c.eax + 0x8u);  // 006C500F mov eax, [eax+0x08]
    c.ecx = c.esp + 0x28u;  // 006C5012 lea ecx, [esp+0x28]
    Push(c, c.ecx);  // 006C5016 push ecx
    Push(c, c.edx);  // 006C5017 push edx
    W32(c.esp + 0x38u, c.eax);  // 006C5018 mov [esp+0x38], eax
    CallAt(c, R32(0x9227F4u), 0x006C5022);  // 006C501C call [0x009227F4]
    c.ecx = R32(0x921FA8u);  // 006C5022 mov ecx, [0x00921FA8]
    c.xmm[0] = X86Xmm{};  // 006C5028 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x7F8948u));  // 006C502B movss xmm1, dword ptr [0x007F8948]
    c.eax = c.esp + 0x30u;  // 006C5033 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006C5037 push eax
    Push(c, c.ecx);  // 006C5038 push ecx
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006C5039 movss [esp+0x38], xmm0
    W32(c.esp + 0x3Cu, c.xmm[1].u[0]);  // 006C503F movss [esp+0x3C], xmm1
    W32(c.esp + 0x40u, c.xmm[0].u[0]);  // 006C5045 movss [esp+0x40], xmm0
    CallAt(c, R32(0x9227FCu), 0x006C5051);  // 006C504B call [0x009227FC]
    c.edx = c.esp + 0x44u;  // 006C5051 lea edx, [esp+0x44]
    Push(c, c.esi);  // 006C5055 push esi
    Push(c, c.edx);  // 006C5056 push edx
    CallAt(c, R32(0x922AB8u), 0x006C505D);  // 006C5057 call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006C505D mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006C505F mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C5062 mov eax, [eax+0x08]
    Push(c, c.eax);  // 006C5065 push eax
    Push(c, c.edx);  // 006C5066 push edx
    Push(c, c.ecx);  // 006C5067 push ecx
    CallAt(c, R32(0x92249Cu), 0x006C506E);  // 006C5068 call [0x0092249C]
    Push(c, c.eax);  // 006C506E push eax
    CallAt(c, 0x0011E780, 0x006C5074);  // 006C506F call 0x0011E780
    c.eax = c.esp + 0x5Cu;  // 006C5074 lea eax, [esp+0x5C]
    Push(c, c.esi);  // 006C5078 push esi
    Push(c, c.eax);  // 006C5079 push eax
    CallAt(c, R32(0x922AB8u), 0x006C5080);  // 006C507A call [0x00922AB8]
    c.ecx = R32(c.eax);  // 006C5080 mov ecx, [eax]
    c.edx = R32(c.eax + 0x4u);  // 006C5082 mov edx, [eax+0x04]
    c.eax = R32(c.eax + 0x8u);  // 006C5085 mov eax, [eax+0x08]
    c.xmm[0] = X86Xmm{};  // 006C5088 xorps xmm0, xmm0
    LoadSS(c, 1, R32(0x83F01Cu));  // 006C508B movss xmm1, dword ptr [0x0083F01C]
    c.esp = c.esp + 0x34u;  // 006C5093 add esp, 0x34
    c.esi = c.esp;  // 006C5096 mov esi, esp
    W8(c.esi, uint8_t(0x0u));  // 006C5098 mov byte ptr [esi], 0x00
    W32(c.esp + 0x14u, c.esp);  // 006C509B mov [esp+0x14], esp
    c.esp = c.esp - 0xCu;  // 006C509F sub esp, 0x0C
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 006C50A2 movss [esp+0x30], xmm0
    c.edi = R32(c.esp + 0x30u);  // 006C50A8 mov edi, [esp+0x30]
    c.esi = c.esp;  // 006C50AC mov esi, esp
    W32(c.esi, c.edi);  // 006C50AE mov [esi], edi
    W32(c.esp + 0x34u, c.xmm[1].u[0]);  // 006C50B0 movss [esp+0x34], xmm1
    c.edi = R32(c.esp + 0x34u);  // 006C50B6 mov edi, [esp+0x34]
    W32(c.esi + 0x4u, c.edi);  // 006C50BA mov [esi+0x04], edi
    W32(c.esp + 0x38u, c.xmm[0].u[0]);  // 006C50BD movss [esp+0x38], xmm0
    c.edi = R32(c.esp + 0x38u);  // 006C50C3 mov edi, [esp+0x38]
    W32(c.esi + 0x8u, c.edi);  // 006C50C7 mov [esi+0x08], edi
    c.esp = c.esp - 0xCu;  // 006C50CA sub esp, 0x0C
    c.esi = c.esp;  // 006C50CD mov esi, esp
    W32(c.esi, c.ecx);  // 006C50CF mov [esi], ecx
    W32(c.esi + 0x4u, c.edx);  // 006C50D1 mov [esi+0x04], edx
    W32(c.esi + 0x8u, c.eax);  // 006C50D4 mov [esi+0x08], eax
    CallAt(c, 0x006B0C20, 0x006C50DC);  // 006C50D7 call 0x006B0C20
    c.esp = c.esp + 0x18u;  // 006C50DC add esp, 0x18
    c.ecx = c.esp;  // 006C50DF mov ecx, esp
    W32(c.esp + 0x14u, c.esp);  // 006C50E1 mov [esp+0x14], esp
    Push(c, 0x816C58u);  // 006C50E5 push 0x816C58
    CallAt(c, 0x0011EB50, 0x006C50EF);  // 006C50EA call 0x0011EB50
    c.ecx = c.esp + 0x18u;  // 006C50EF lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C50F3 push ecx
    CallAt(c, 0x001AA3B0, 0x006C50F9);  // 006C50F4 call 0x001AA3B0
    c.edx = R32(0x921F94u);  // 006C50F9 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x7F8u);  // 006C50FF mov eax, [edx+0x7F8]
    c.ecx = c.esp + 0x1Cu;  // 006C5105 lea ecx, [esp+0x1C]
    Push(c, c.ecx);  // 006C5109 push ecx
    Push(c, c.eax);  // 006C510A push eax
    CallAt(c, R32(0x922618u), 0x006C5111);  // 006C510B call [0x00922618]
    c.esp = c.esp + 0x10u;  // 006C5111 add esp, 0x10
    CallAt(c, 0x0069DC70, 0x006C5119);  // 006C5114 call 0x0069DC70
    c.esi = 0x1u;  // 006C5119 mov esi, 0x01
    c.edi = c.edi;  // 006C511E mov edi, edi
loc_006C5120:
    c.eax = R32(0x921F94u);  // 006C5120 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C5127 jz 0x006C512E
        c.edi = c.eax + 0x4u;  // 006C5129 lea edi, [eax+0x04]
        goto loc_006C5130;  // 006C512C jmp 0x006C5130
    }
    c.edi = 0u;  // 006C512E xor edi, edi
loc_006C5130:
    Push(c, c.esi);  // 006C5130 push esi
    c.edx = c.esp + 0x14u;  // 006C5131 lea edx, [esp+0x14]
    Push(c, 0x8184ACu);  // 006C5135 push 0x8184AC
    Push(c, c.edx);  // 006C513A push edx
    CallAt(c, 0x0011A7D0, 0x006C5140);  // 006C513B call 0x0011A7D0
    Push(c, c.eax);  // 006C5140 push eax
    c.eax = c.esp + 0x1Cu;  // 006C5141 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C5145 push eax
    W32(c.esp + 0x54u, 0x2u);  // 006C5146 mov dword ptr [esp+0x54], 0x02
    CallAt(c, 0x0011D8B0, 0x006C5153);  // 006C514E call 0x0011D8B0
    c.eax = R32(c.eax);  // 006C5153 mov eax, [eax]
    c.ecx = R32(c.edi);  // 006C5155 mov ecx, [edi]
    Push(c, c.eax);  // 006C5157 push eax
    Push(c, c.ecx);  // 006C5158 push ecx
    CallAt(c, R32(0x9221A4u), 0x006C515F);  // 006C5159 call [0x009221A4]
    c.esp = c.esp + 0x1Cu;  // 006C515F add esp, 0x1C
    c.ecx = c.esp + 0x10u;  // 006C5162 lea ecx, [esp+0x10]
    W32(c.esp + 0x40u, c.ebp);  // 006C5166 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x006C516F);  // 006C516A call 0x0011D640
    Push(c, 0x0u);  // 006C516F push 0x00
    CallAt(c, 0x0011E540, 0x006C5176);  // 006C5171 call 0x0011E540
    c.esp = c.esp + 0x4u;  // 006C5176 add esp, 0x04
    c.esi = c.esi + 1u;  // 006C5179 inc esi
    c.eax = 0u;  // 006C517A xor eax, eax
    SetLow8(c.eax, (int32_t(c.esi) < int32_t(0x3u)) ? 1u : 0u);  // 006C517F setl al
    if (c.eax != 0) goto loc_006C5120;  // 006C5184 jnz 0x006C5120
    c.eax = R32(0x921F94u);  // 006C5186 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006C518D jz 0x006C5194
        c.edi = c.eax + 0x4u;  // 006C518F lea edi, [eax+0x04]
        goto loc_006C5196;  // 006C5192 jmp 0x006C5196
    }
    c.edi = 0u;  // 006C5194 xor edi, edi
loc_006C5196:
    Push(c, 0x815DA0u);  // 006C5196 push 0x815DA0
    c.ecx = c.esp + 0x20u;  // 006C519B lea ecx, [esp+0x20]
    CallAt(c, 0x0011EB50, 0x006C51A4);  // 006C519F call 0x0011EB50
    c.esi = c.eax;  // 006C51A4 mov esi, eax
    Push(c, 0x818068u);  // 006C51A6 push 0x818068
    c.ecx = c.esp + 0x1Cu;  // 006C51AB lea ecx, [esp+0x1C]
    W32(c.esp + 0x44u, 0x3u);  // 006C51AF mov dword ptr [esp+0x44], 0x03
    CallAt(c, 0x0011EB50, 0x006C51BC);  // 006C51B7 call 0x0011EB50
    Push(c, c.esi);  // 006C51BC push esi
    Push(c, c.eax);  // 006C51BD push eax
    Push(c, c.ecx);  // 006C51BE push ecx
    c.ecx = R32(c.edi);  // 006C51BF mov ecx, [edi]
    c.eax = c.esp;  // 006C51C1 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C51C3 mov [esp+0x1C], esp
    Push(c, 0x6C3E70u);  // 006C51C7 push 0x6C3E70
    Push(c, 0x0u);  // 006C51CC push 0x00
    Push(c, 0x0u);  // 006C51CE push 0x00
    Push(c, 0x0u);  // 006C51D0 push 0x00
    Push(c, 0x0u);  // 006C51D2 push 0x00
    W8(c.esp + 0x60u, uint8_t(0x4u));  // 006C51D4 mov byte ptr [esp+0x60], 0x04
    W32(c.eax, c.ecx);  // 006C51D9 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x006C51E0);  // 006C51DB call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 006C51E0 add esp, 0x20
    c.ecx = c.esp + 0x18u;  // 006C51E3 lea ecx, [esp+0x18]
    W8(c.esp + 0x40u, uint8_t(0x3u));  // 006C51E7 mov byte ptr [esp+0x40], 0x03
    CallAt(c, 0x0011D640, 0x006C51F1);  // 006C51EC call 0x0011D640
    c.ecx = c.esp + 0x1Cu;  // 006C51F1 lea ecx, [esp+0x1C]
    W32(c.esp + 0x40u, c.ebp);  // 006C51F5 mov [esp+0x40], ebp
    CallAt(c, 0x0011D640, 0x006C51FE);  // 006C51F9 call 0x0011D640
    c.ecx = R32(c.esp + 0x38u);  // 006C51FE mov ecx, [esp+0x38]
    c.edi = Pop(c);  // 006C5202 pop edi
    c.esi = Pop(c);  // 006C5203 pop esi
    W32(c.fs_base, c.ecx);  // 006C5204 mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006C520B pop ebp
    c.esp = c.esp + 0x38u;  // 006C520C add esp, 0x38
    return Ret(c);  // 006C520F ret
}

// BroLvl_omaha_beach_WaitTillLoop_6C5410 (006C5410): the texts artillery_fired; calls Scr_EndOnString, ScrIface_Jump9E8, ScriptKeyTable_Find, KeyTable_Set, ScriptString_FromRep, Scr_WaitTillOutputEnt_ORAN, Scr_WaitTill, Scr_Wait; the script interface's 0x9223C4, 0x922928, 0x92216C, 0x922214, 0x922530, 0x922810; a loop; an SEH frame; no return of its own (runs on or jumps on)
void BroLvl_omaha_beach_WaitTillLoop_6C5410(X86Context& c) {
    Push(c, 0xFFFFFFFFu);  // 006C5410 push 0xFFFFFFFF
    Push(c, 0x35EB36u);  // 006C5412 push 0x35EB36
    c.eax = R32(c.fs_base);  // 006C5417 mov eax, fs:[0x00000000]
    Push(c, c.eax);  // 006C541D push eax
    W32(c.fs_base, c.esp);  // 006C541E mov fs:[0x00000000], esp
    Push(c, c.ecx);  // 006C5425 push ecx
    Push(c, c.ebp);  // 006C5426 push ebp
    Push(c, c.esi);  // 006C5427 push esi
    Push(c, c.edi);  // 006C5428 push edi
    c.edi = R32(c.esp + 0x20u);  // 006C5429 mov edi, [esp+0x20]
    Push(c, 0x811748u);  // 006C542D push 0x811748
    Push(c, c.ecx);  // 006C5432 push ecx
    c.eax = c.esp;  // 006C5433 mov eax, esp
    W32(c.esp + 0x14u, c.esp);  // 006C5435 mov [esp+0x14], esp
    W32(c.eax, c.edi);  // 006C5439 mov [eax], edi
    CallAt(c, 0x0011D930, 0x006C5440);  // 006C543B call 0x0011D930
    Push(c, c.edi);  // 006C5440 push edi
    CallAt(c, 0x0011DB20, 0x006C5446);  // 006C5441 call 0x0011DB20
    c.esi = c.eax;  // 006C5446 mov esi, eax
    c.esp = c.esp + 0xCu;  // 006C5448 add esp, 0x0C
    if (c.esi == 0) {  // 006C544D jnz 0x006C5454
        c.esi = 0x922E94u;  // 006C544F mov esi, 0x922E94
    }
    Push(c, 0x11452C7u);  // 006C5454 push 0x11452C7
    c.ecx = c.esi;  // 006C5459 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006C5460);  // 006C545B call 0x0011DB70
    if (c.eax == 0) {  // 006C5462 jnz 0x006C547E
        SetLow8(c.eax, uint32_t(R8(0x922ED0u)));  // 006C5464 mov al, byte ptr [0x00922ED0]
        W8(c.esp + 0x20u, uint8_t((c.eax & 0xFF)));  // 006C5469 mov byte ptr [esp+0x20], al
        c.ecx = R32(c.esp + 0x20u);  // 006C546D mov ecx, [esp+0x20]
        Push(c, c.ecx);  // 006C5471 push ecx
        Push(c, 0x11452C7u);  // 006C5472 push 0x11452C7
        c.ecx = c.esi;  // 006C5477 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006C547E);  // 006C5479 call 0x0011EA10
    }
    W8(c.eax, uint8_t(0x0u));  // 006C547E mov byte ptr [eax], 0x00
    CallAt(c, R32(0x9223C4u), 0x006C5487);  // 006C5481 call [0x009223C4]
    Push(c, c.edi);  // 006C5487 push edi
    c.ebp = c.eax;  // 006C5488 mov ebp, eax
    CallAt(c, 0x0011DB20, 0x006C548F);  // 006C548A call 0x0011DB20
    c.esi = c.eax;  // 006C548F mov esi, eax
    c.esp = c.esp + 0x4u;  // 006C5491 add esp, 0x04
    if (c.esi == 0) {  // 006C5496 jnz 0x006C549D
        c.esi = 0x922E94u;  // 006C5498 mov esi, 0x922E94
    }
    Push(c, 0x662486E7u);  // 006C549D push 0x662486E7
    c.ecx = c.esi;  // 006C54A2 mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006C54A9);  // 006C54A4 call 0x0011DB70
    if (c.eax == 0) {  // 006C54AB jnz 0x006C54BF
        c.eax = R32(0x922EC0u);  // 006C54AD mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006C54B2 push eax
        Push(c, 0x662486E7u);  // 006C54B3 push 0x662486E7
        c.ecx = c.esi;  // 006C54B8 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006C54BF);  // 006C54BA call 0x0011EA10
    }
    Push(c, c.edi);  // 006C54BF push edi
    W32(c.eax, c.ebp);  // 006C54C0 mov [eax], ebp
    CallAt(c, 0x0011DB20, 0x006C54C7);  // 006C54C2 call 0x0011DB20
    c.esi = c.eax;  // 006C54C7 mov esi, eax
    c.esp = c.esp + 0x4u;  // 006C54C9 add esp, 0x04
    if (c.esi == 0) {  // 006C54CE jnz 0x006C54D5
        c.esi = 0x922E94u;  // 006C54D0 mov esi, 0x922E94
    }
    Push(c, 0xC4EE6EA9u);  // 006C54D5 push 0xC4EE6EA9
    c.ecx = c.esi;  // 006C54DA mov ecx, esi
    CallAt(c, 0x0011DB70, 0x006C54E1);  // 006C54DC call 0x0011DB70
    if (c.eax == 0) {  // 006C54E3 jnz 0x006C54F7
        c.eax = R32(0x922EC0u);  // 006C54E5 mov eax, [0x00922EC0]
        Push(c, c.eax);  // 006C54EA push eax
        Push(c, 0xC4EE6EA9u);  // 006C54EB push 0xC4EE6EA9
        c.ecx = c.esi;  // 006C54F0 mov ecx, esi
        CallAt(c, 0x0011EA10, 0x006C54F7);  // 006C54F2 call 0x0011EA10
    }
    Push(c, 0xCu);  // 006C54F7 push 0x0C
    W32(c.eax, 0x1u);  // 006C54F9 mov dword ptr [eax], 0x01
    CallAt(c, R32(0x922928u), 0x006C5505);  // 006C54FF call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C5505 add esp, 0x04
    if (c.eax != 0) {  // 006C550A jz 0x006C551E
        W32(c.eax, 0x7F5BA0u);  // 006C550C mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6B0940u);  // 006C5512 mov dword ptr [eax+0x04], 0x6B0940
        W32(c.eax + 0x8u, c.edi);  // 006C5519 mov [eax+0x08], edi
        goto loc_006C5520;  // 006C551C jmp 0x006C5520
    }
    c.eax = 0u;  // 006C551E xor eax, eax
loc_006C5520:
    Push(c, 0x0u);  // 006C5520 push 0x00
    Push(c, c.eax);  // 006C5522 push eax
    Push(c, c.edi);  // 006C5523 push edi
    Push(c, 0x0u);  // 006C5524 push 0x00
    Push(c, 0x0u);  // 006C5526 push 0x00
    Push(c, 0x0u);  // 006C5528 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C5530);  // 006C552A call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C5530 add esp, 0x18
    Push(c, 0x0u);  // 006C5533 push 0x00
    c.ecx = c.esp + 0x10u;  // 006C5535 lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, 0x0u);  // 006C5539 mov dword ptr [esp+0x24], 0x00
    CallAt(c, 0x0011D5D0, 0x006C5546);  // 006C5541 call 0x0011D5D0
    c.ebp = R32(c.esp + 0x24u);  // 006C5546 mov ebp, [esp+0x24]
    W32(c.esp + 0x18u, 0x0u);  // 006C554A mov dword ptr [esp+0x18], 0x00
loc_006C5552:
    c.edx = c.esp + 0x20u;  // 006C5552 lea edx, [esp+0x20]
    Push(c, c.edx);  // 006C5556 push edx
    c.eax = 0xE2A210CFu;  // 006C5557 mov eax, 0xE2A210CF
    Push(c, c.eax);  // 006C555C push eax
    Push(c, c.ecx);  // 006C555D push ecx
    c.eax = c.esp;  // 006C555E mov eax, esp
    W32(c.esp + 0x30u, c.esp);  // 006C5560 mov [esp+0x30], esp
    W32(c.eax, c.edi);  // 006C5564 mov [eax], edi
    CallAt(c, 0x004B1590, 0x006C556B);  // 006C5566 call 0x004B1590
    c.eax = R32(0x921F94u);  // 006C556B mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0xA38u)));  // 006C5570 mov cl, byte ptr [eax+0xA38]
    c.esp = c.esp + 0xCu;  // 006C5576 add esp, 0x0C
    if ((c.ecx & 0xFF) != 0) {  // 006C557B jz 0x006C55A3
        c.eax = R32(c.eax + 0x4u);  // 006C557D mov eax, [eax+0x04]
        c.ecx = 0xC5C651A4u;  // 006C5580 mov ecx, 0xC5C651A4
        Push(c, c.ecx);  // 006C5585 push ecx
        Push(c, c.ecx);  // 006C5586 push ecx
        c.ecx = c.esp;  // 006C5587 mov ecx, esp
        W32(c.esp + 0x2Cu, c.esp);  // 006C5589 mov [esp+0x2C], esp
        W32(c.ecx, c.eax);  // 006C558D mov [ecx], eax
        CallAt(c, 0x0011E570, 0x006C5594);  // 006C558F call 0x0011E570
        Push(c, 0x40000000u);  // 006C5594 push 0x40000000
        CallAt(c, 0x0011E4F0, 0x006C559E);  // 006C5599 call 0x0011E4F0
        c.esp = c.esp + 0xCu;  // 006C559E add esp, 0x0C
        goto loc_006C5552;  // 006C55A1 jmp 0x006C5552
    }
    c.ecx = R32(c.esp + 0x20u);  // 006C55A3 mov ecx, [esp+0x20]
    if (c.ecx != R32(c.eax + 0x7F8u)) goto loc_006C5552;  // 006C55AD jnz 0x006C5552
    Push(c, c.ebp);  // 006C55AF push ebp
    CallAt(c, R32(0x922214u), 0x006C55B6);  // 006C55B0 call [0x00922214]
    c.esp = c.esp + 0x4u;  // 006C55B6 add esp, 0x04
    if (c.eax != 0) {  // 006C55BB jz 0x006C55DC
        c.edx = R32(0x921F94u);  // 006C55BD mov edx, [0x00921F94]
        c.eax = R32(c.edx + 0x7F8u);  // 006C55C3 mov eax, [edx+0x7F8]
        Push(c, c.ebp);  // 006C55C9 push ebp
        Push(c, c.eax);  // 006C55CA push eax
        CallAt(c, R32(0x922530u), 0x006C55D1);  // 006C55CB call [0x00922530]
        c.esp = c.esp + 0x8u;  // 006C55D1 add esp, 0x08
        if ((c.eax & 0xFF) == 0) goto loc_006C5552;  // 006C55D6 jz 0x006C5552
    }
    c.eax = R32(0x921F94u);  // 006C55DC mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x7F8u);  // 006C55E1 mov eax, [eax+0x7F8]
    Push(c, c.eax);  // 006C55E7 push eax
    CallAt(c, R32(0x922810u), 0x006C55EE);  // 006C55E8 call [0x00922810]
    c.esp = c.esp + 0x4u;  // 006C55EE add esp, 0x04
    if (c.eax == 0) goto loc_006C5552;  // 006C55F3 jz 0x006C5552
    CallAt(c, R32(0x9223C4u), 0x006C55FF);  // 006C55F9 call [0x009223C4]
    c.ecx = R32(0x921F94u);  // 006C55FF mov ecx, [0x00921F94]
    c.edx = R32(c.ecx + 0x4u);  // 006C5605 mov edx, [ecx+0x04]
    Push(c, c.edx);  // 006C5608 push edx
    c.esi = c.eax;  // 006C5609 mov esi, eax
    CallAt(c, 0x0011DB20, 0x006C5610);  // 006C560B call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C5610 add esp, 0x04
    if (c.eax == 0) {  // 006C5615 jnz 0x006C561C
        c.eax = 0x922E94u;  // 006C5617 mov eax, 0x922E94
    }
    Push(c, c.esi);  // 006C561C push esi
    Push(c, 0x662486E7u);  // 006C561D push 0x662486E7
    c.ecx = c.eax;  // 006C5622 mov ecx, eax
    CallAt(c, 0x0011EA10, 0x006C5629);  // 006C5624 call 0x0011EA10
    c.eax = R32(0x921F94u);  // 006C5629 mov eax, [0x00921F94]
    SetLow8(c.ecx, uint32_t(R8(c.eax + 0x8B0u)));  // 006C562E mov cl, byte ptr [eax+0x8B0]
    if ((c.ecx & 0xFF) != 0) goto loc_006C5675;  // 006C5636 jnz 0x006C5675
    Push(c, 0xCu);  // 006C5638 push 0x0C
    W8(c.eax + 0x8B0u, uint8_t(0x1u));  // 006C563A mov byte ptr [eax+0x8B0], 0x01
    CallAt(c, R32(0x922928u), 0x006C5647);  // 006C5641 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C5647 add esp, 0x04
    if (c.eax != 0) {  // 006C564C jz 0x006C5660
        W32(c.eax, 0x7F5BA0u);  // 006C564E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6C1370u);  // 006C5654 mov dword ptr [eax+0x04], 0x6C1370
        W32(c.eax + 0x8u, c.edi);  // 006C565B mov [eax+0x08], edi
        goto loc_006C5662;  // 006C565E jmp 0x006C5662
    }
    c.eax = 0u;  // 006C5660 xor eax, eax
loc_006C5662:
    Push(c, 0x0u);  // 006C5662 push 0x00
    Push(c, c.eax);  // 006C5664 push eax
    Push(c, c.edi);  // 006C5665 push edi
    Push(c, 0x0u);  // 006C5666 push 0x00
    Push(c, 0x0u);  // 006C5668 push 0x00
    Push(c, 0x0u);  // 006C566A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C5672);  // 006C566C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C5672 add esp, 0x18
loc_006C5675:
    Push(c, 0x10u);  // 006C5675 push 0x10
    CallAt(c, R32(0x922928u), 0x006C567D);  // 006C5677 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C567D add esp, 0x04
    if (c.eax != 0) {  // 006C5682 jz 0x006C5699
        W32(c.eax, 0x7F4A28u);  // 006C5684 mov dword ptr [eax], 0x7F4A28
        W32(c.eax + 0x4u, 0x6C4C50u);  // 006C568A mov dword ptr [eax+0x04], 0x6C4C50
        W32(c.eax + 0x8u, c.edi);  // 006C5691 mov [eax+0x08], edi
        W32(c.eax + 0xCu, c.ebp);  // 006C5694 mov [eax+0x0C], ebp
        goto loc_006C569B;  // 006C5697 jmp 0x006C569B
    }
    c.eax = 0u;  // 006C5699 xor eax, eax
loc_006C569B:
    Push(c, 0x0u);  // 006C569B push 0x00
    Push(c, c.eax);  // 006C569D push eax
    Push(c, c.edi);  // 006C569E push edi
    Push(c, 0x0u);  // 006C569F push 0x00
    Push(c, 0x0u);  // 006C56A1 push 0x00
    Push(c, 0x0u);  // 006C56A3 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C56AB);  // 006C56A5 call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006C56AB add esp, 0x18
    goto loc_006C5552;  // 006C56AE jmp 0x006C5552
}

// BroLvl_omaha_beach_WaitNotifyLoop_6C68A0 (006C68A0): a piece of FUN_006c6780 (+0x120); the texts mine1_start, targetname, safe_node1; calls ScrWait_NotifyName, ScriptString_FromText, ScrArray_AppendEntityList, ScriptString_Release, DynArray_Resize, DynArray_ReserveInt0_PROLOGUE, Scr_Wait, Scr_Free; the script interface's 0x922DF4, 0x922D0C, 0x922688, 0x922790, 0x922928, 0x92216C, 0x9221A4; a loop; an SEH frame
void BroLvl_omaha_beach_WaitNotifyLoop_6C68A0(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.eax = R32(c.fs_base);  // 006C68A0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C68A6 push 0xFFFFFFFF
    Push(c, 0x35EBCCu);  // 006C68A8 push 0x35EBCC
    Push(c, c.eax);  // 006C68AD push eax
    c.eax = R32(0x921F94u);  // 006C68AE mov eax, [0x00921F94]
    W32(c.fs_base, c.esp);  // 006C68B3 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x14u;  // 006C68BA sub esp, 0x14
    Push(c, c.ebx);  // 006C68BD push ebx
    Push(c, c.ebp);  // 006C68BE push ebp
    Push(c, c.esi);  // 006C68BF push esi
    Push(c, c.edi);  // 006C68C0 push edi
    c.edi = 0u;  // 006C68C1 xor edi, edi
    if (c.eax != c.edi) {  // 006C68C5 jz 0x006C68CC
        c.ecx = c.eax + 0x4u;  // 006C68C7 lea ecx, [eax+0x04]
        goto loc_006C68CE;  // 006C68CA jmp 0x006C68CE
    }
    c.ecx = 0u;  // 006C68CC xor ecx, ecx
loc_006C68CE:
    Push(c, 0x815D6Cu);  // 006C68CE push 0x815D6C
    Push(c, c.ecx);  // 006C68D3 push ecx
    c.ecx = R32(c.ecx);  // 006C68D4 mov ecx, [ecx]
    c.eax = c.esp;  // 006C68D6 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006C68D8 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006C68DC mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006C68E3);  // 006C68DE call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006C68E3 add esp, 0x08
    W32(c.esp + 0x18u, c.edi);  // 006C68E6 mov [esp+0x18], edi
    W32(c.esp + 0x1Cu, c.edi);  // 006C68EA mov [esp+0x1C], edi
    W32(c.esp + 0x20u, c.edi);  // 006C68EE mov [esp+0x20], edi
    Push(c, 0x82DDA8u);  // 006C68F2 push 0x82DDA8
    c.ecx = c.esp + 0x18u;  // 006C68F7 lea ecx, [esp+0x18]
    W32(c.esp + 0x30u, c.edi);  // 006C68FB mov [esp+0x30], edi
    CallAt(c, 0x0011EB50, 0x006C6904);  // 006C68FF call 0x0011EB50
    Push(c, 0x81907Cu);  // 006C6904 push 0x81907C
    c.ecx = c.esp + 0x14u;  // 006C6909 lea ecx, [esp+0x14]
    W8(c.esp + 0x30u, uint8_t(0x1u));  // 006C690D mov byte ptr [esp+0x30], 0x01
    CallAt(c, 0x0011EB50, 0x006C6917);  // 006C6912 call 0x0011EB50
    c.edx = c.esp + 0x18u;  // 006C6917 lea edx, [esp+0x18]
    Push(c, c.edx);  // 006C691B push edx
    c.eax = c.esp + 0x18u;  // 006C691C lea eax, [esp+0x18]
    Push(c, c.eax);  // 006C6920 push eax
    c.ecx = c.esp + 0x18u;  // 006C6921 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006C6925 push ecx
    W8(c.esp + 0x38u, uint8_t(0x2u));  // 006C6926 mov byte ptr [esp+0x38], 0x02
    CallAt(c, 0x0011F1B0, 0x006C6930);  // 006C692B call 0x0011F1B0
    c.esp = c.esp + 0xCu;  // 006C6930 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 006C6933 lea ecx, [esp+0x10]
    W8(c.esp + 0x2Cu, uint8_t(0x1u));  // 006C6937 mov byte ptr [esp+0x2C], 0x01
    CallAt(c, 0x0011D640, 0x006C6941);  // 006C693C call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006C6941 lea ecx, [esp+0x14]
    W8(c.esp + 0x2Cu, uint8_t(0x0u));  // 006C6945 mov byte ptr [esp+0x2C], 0x00
    CallAt(c, 0x0011D640, 0x006C694F);  // 006C694A call 0x0011D640
    c.edx = R32(0x921F94u);  // 006C694F mov edx, [0x00921F94]
    W32(c.edx + 0x96Cu, c.edi);  // 006C6955 mov [edx+0x96C], edi
    c.ecx = R32(c.esp + 0x20u);  // 006C695B mov ecx, [esp+0x20]
    c.eax = 0u;  // 006C695F xor eax, eax
    SetLow8(c.eax, (int32_t(c.ecx) > int32_t(c.edi)) ? 1u : 0u);  // 006C6963 setnle al
    if (c.eax == c.edi) goto loc_006C6B08;  // 006C6968 jz 0x006C6B08
    c.esi = 0x1u;  // 006C696E mov esi, 0x01
loc_006C6973:
    c.ebp = R32(0x921F94u);  // 006C6973 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6979 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C697F add ebp, 0x884
    c.ebx = c.esi - 0x1u;  // 006C6985 lea ebx, [esi-0x01]
    if (c.ebx >= c.eax) {  // 006C698A jb 0x006C6998
        c.eax = c.esi + 0x3u;  // 006C698C lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C698F push eax
        Push(c, c.esi);  // 006C6990 push esi
        c.ecx = c.ebp;  // 006C6991 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6998);  // 006C6993 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6998 mov eax, [ebp]
    c.ecx = R32(c.eax + c.edi * 1);  // 006C699B mov ecx, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C699E add eax, edi
    Push(c, 0x42000000u);  // 006C69A0 push 0x42000000
    Push(c, c.ecx);  // 006C69A5 push ecx
    CallAt(c, R32(0x922DF4u), 0x006C69AC);  // 006C69A6 call [0x00922DF4]
    c.ebp = R32(0x921F94u);  // 006C69AC mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C69B2 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C69B8 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C69BE add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C69C3 jb 0x006C69D1
        c.edx = c.esi + 0x3u;  // 006C69C5 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C69C8 push edx
        Push(c, c.esi);  // 006C69C9 push esi
        c.ecx = c.ebp;  // 006C69CA mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C69D1);  // 006C69CC call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C69D1 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C69D4 add eax, edi
    c.eax = R32(c.eax);  // 006C69D6 mov eax, [eax]
    Push(c, 0x459C4000u);  // 006C69D8 push 0x459C4000
    Push(c, c.eax);  // 006C69DD push eax
    CallAt(c, R32(0x922D0Cu), 0x006C69E4);  // 006C69DE call [0x00922D0C]
    c.eax = R32(c.esp + 0x28u);  // 006C69E4 mov eax, [esp+0x28]
    c.esp = c.esp + 0x8u;  // 006C69E8 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C69ED jb 0x006C69FD
        c.eax = c.esi + 0x3u;  // 006C69EF lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C69F2 push eax
        Push(c, c.esi);  // 006C69F3 push esi
        c.ecx = c.esp + 0x20u;  // 006C69F4 lea ecx, [esp+0x20]
        CallAt(c, 0x0045D480, 0x006C69FD);  // 006C69F8 call 0x0045D480
    }
    c.ebp = R32(0x921F94u);  // 006C69FD mov ebp, [0x00921F94]
    c.ecx = R32(c.esp + 0x18u);  // 006C6A03 mov ecx, [esp+0x18]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6A07 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6A0D add ebp, 0x884
    ua = c.ebx; ub = c.eax;
    c.edx = c.edi + c.ecx * 1;  // 006C6A15 lea edx, [edi+ecx*1]
    W32(c.esp + 0x14u, c.edx);  // 006C6A18 mov [esp+0x14], edx
    if (ua >= ub) {  // 006C6A1C jb 0x006C6A2A
        c.eax = c.esi + 0x3u;  // 006C6A1E lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C6A21 push eax
        Push(c, c.esi);  // 006C6A22 push esi
        c.ecx = c.ebp;  // 006C6A23 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6A2A);  // 006C6A25 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6A2A mov eax, [ebp]
    c.ecx = R32(c.esp + 0x14u);  // 006C6A2D mov ecx, [esp+0x14]
    c.eax = c.eax + c.edi;  // 006C6A31 add eax, edi
    c.eax = R32(c.eax);  // 006C6A33 mov eax, [eax]
    Push(c, c.ecx);  // 006C6A35 push ecx
    Push(c, c.eax);  // 006C6A36 push eax
    CallAt(c, R32(0x922688u), 0x006C6A3D);  // 006C6A37 call [0x00922688]
    c.ebp = R32(0x921F94u);  // 006C6A3D mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6A43 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6A49 add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C6A4F add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6A54 jb 0x006C6A62
        c.edx = c.esi + 0x3u;  // 006C6A56 lea edx, [esi+0x03]
        Push(c, c.edx);  // 006C6A59 push edx
        Push(c, c.esi);  // 006C6A5A push esi
        c.ecx = c.ebp;  // 006C6A5B mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6A62);  // 006C6A5D call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6A62 mov eax, [ebp]
    c.eax = c.eax + c.edi;  // 006C6A65 add eax, edi
    c.eax = R32(c.eax);  // 006C6A67 mov eax, [eax]
    Push(c, 0x1u);  // 006C6A69 push 0x01
    Push(c, c.eax);  // 006C6A6B push eax
    CallAt(c, R32(0x922790u), 0x006C6A72);  // 006C6A6C call [0x00922790]
    c.ebp = R32(0x921F94u);  // 006C6A72 mov ebp, [0x00921F94]
    c.eax = R32(c.ebp + 0x88Cu);  // 006C6A78 mov eax, [ebp+0x88C]
    c.ebp = c.ebp + 0x884u;  // 006C6A7E add ebp, 0x884
    c.esp = c.esp + 0x8u;  // 006C6A84 add esp, 0x08
    if (c.ebx >= c.eax) {  // 006C6A89 jb 0x006C6A97
        c.eax = c.esi + 0x3u;  // 006C6A8B lea eax, [esi+0x03]
        Push(c, c.eax);  // 006C6A8E push eax
        Push(c, c.esi);  // 006C6A8F push esi
        c.ecx = c.ebp;  // 006C6A90 mov ecx, ebp
        CallAt(c, 0x00015A90, 0x006C6A97);  // 006C6A92 call 0x00015A90
    }
    c.eax = R32(c.ebp);  // 006C6A97 mov eax, [ebp]
    c.ebp = R32(c.eax + c.edi * 1);  // 006C6A9A mov ebp, [eax+edi*1]
    c.eax = c.eax + c.edi;  // 006C6A9D add eax, edi
    Push(c, 0x14u);  // 006C6A9F push 0x14
    CallAt(c, R32(0x922928u), 0x006C6AA7);  // 006C6AA1 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006C6AA7 add esp, 0x04
    if (c.eax != 0) {  // 006C6AAC jz 0x006C6ACD
        W32(c.eax, 0x815BA4u);  // 006C6AAE mov dword ptr [eax], 0x815BA4
        W32(c.eax + 0x4u, 0x6C6780u);  // 006C6AB4 mov dword ptr [eax+0x04], 0x6C6780
        W32(c.eax + 0x8u, c.ebp);  // 006C6ABB mov [eax+0x08], ebp
        W8(c.eax + 0xCu, uint8_t(0x0u));  // 006C6ABE mov byte ptr [eax+0x0C], 0x00
        c.ecx = R32(0x922EA0u);  // 006C6AC2 mov ecx, [0x00922EA0]
        W32(c.eax + 0x10u, c.ecx);  // 006C6AC8 mov [eax+0x10], ecx
        goto loc_006C6ACF;  // 006C6ACB jmp 0x006C6ACF
    }
    c.eax = 0u;  // 006C6ACD xor eax, eax
loc_006C6ACF:
    Push(c, 0x0u);  // 006C6ACF push 0x00
    Push(c, c.eax);  // 006C6AD1 push eax
    Push(c, c.ebp);  // 006C6AD2 push ebp
    Push(c, 0x0u);  // 006C6AD3 push 0x00
    Push(c, 0x0u);  // 006C6AD5 push 0x00
    Push(c, 0x0u);  // 006C6AD7 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006C6ADF);  // 006C6AD9 call [0x0092216C]
    Push(c, 0x3E800000u);  // 006C6ADF push 0x3E800000
    CallAt(c, 0x0011E4F0, 0x006C6AE9);  // 006C6AE4 call 0x0011E4F0
    c.ecx = R32(c.esp + 0x3Cu);  // 006C6AE9 mov ecx, [esp+0x3C]
    c.esp = c.esp + 0x1Cu;  // 006C6AED add esp, 0x1C
    c.esi = c.esi + 1u;  // 006C6AF0 inc esi
    c.eax = 0u;  // 006C6AF1 xor eax, eax
    c.edi = c.edi + 0x4u;  // 006C6AF3 add edi, 0x04
    c.edx = c.esi - 0x1u;  // 006C6AF6 lea edx, [esi-0x01]
    SetLow8(c.eax, (int32_t(c.edx) < int32_t(c.ecx)) ? 1u : 0u);  // 006C6AFB setl al
    if (c.eax != 0) goto loc_006C6973;  // 006C6B00 jnz 0x006C6973
    c.edi = 0u;  // 006C6B06 xor edi, edi
loc_006C6B08:
    c.eax = R32(0x921F94u);  // 006C6B08 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C6B0D mov eax, [eax+0x96C]
    c.edx = 0u;  // 006C6B13 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) < int32_t(c.ecx)) ? 1u : 0u);  // 006C6B17 setl dl
    c.eax = c.edx;  // 006C6B1A mov eax, edx
    if (c.eax == c.edi) goto loc_006C6B49;  // 006C6B1E jz 0x006C6B49
loc_006C6B20:
    Push(c, 0x3F800000u);  // 006C6B20 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C6B2A);  // 006C6B25 call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C6B2A mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x96Cu);  // 006C6B2F mov eax, [eax+0x96C]
    c.edx = R32(c.esp + 0x24u);  // 006C6B35 mov edx, [esp+0x24]
    c.ecx = 0u;  // 006C6B39 xor ecx, ecx
    c.esp = c.esp + 0x4u;  // 006C6B3B add esp, 0x04
    SetLow8(c.ecx, (int32_t(c.eax) < int32_t(c.edx)) ? 1u : 0u);  // 006C6B40 setl cl
    c.eax = c.ecx;  // 006C6B43 mov eax, ecx
    if (c.eax != c.edi) goto loc_006C6B20;  // 006C6B47 jnz 0x006C6B20
loc_006C6B49:
    Push(c, 0x3F800000u);  // 006C6B49 push 0x3F800000
    CallAt(c, 0x0011E4F0, 0x006C6B53);  // 006C6B4E call 0x0011E4F0
    c.eax = R32(0x921F94u);  // 006C6B53 mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006C6B58 add esp, 0x04
    if (c.eax != c.edi) {  // 006C6B5D jz 0x006C6B64
        c.eax = c.eax + 0x4u;  // 006C6B5F add eax, 0x04
        goto loc_006C6B66;  // 006C6B62 jmp 0x006C6B66
    }
    c.eax = 0u;  // 006C6B64 xor eax, eax
loc_006C6B66:
    c.eax = R32(c.eax);  // 006C6B66 mov eax, [eax]
    Push(c, 0x3C3A5032u);  // 006C6B68 push 0x3C3A5032
    Push(c, c.eax);  // 006C6B6D push eax
    CallAt(c, R32(0x9221A4u), 0x006C6B74);  // 006C6B6E call [0x009221A4]
    c.eax = R32(c.esp + 0x20u);  // 006C6B74 mov eax, [esp+0x20]
    c.esp = c.esp + 0x8u;  // 006C6B78 add esp, 0x08
    ua = c.eax; ub = c.edi;
    W32(c.esp + 0x2Cu, 0xFFFFFFFFu);  // 006C6B7D mov dword ptr [esp+0x2C], 0xFFFFFFFF
    if (ua != ub) {  // 006C6B85 jz 0x006C6B90
        Push(c, c.eax);  // 006C6B87 push eax
        CallAt(c, 0x002F5E10, 0x006C6B8D);  // 006C6B88 call 0x002F5E10
        c.esp = c.esp + 0x4u;  // 006C6B8D add esp, 0x04
    }
    c.ecx = R32(c.esp + 0x24u);  // 006C6B90 mov ecx, [esp+0x24]
    c.edi = Pop(c);  // 006C6B94 pop edi
    c.esi = Pop(c);  // 006C6B95 pop esi
    c.ebp = Pop(c);  // 006C6B96 pop ebp
    W32(c.fs_base, c.ecx);  // 006C6B97 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C6B9E pop ebx
    c.esp = c.esp + 0x20u;  // 006C6B9F add esp, 0x20
    return Ret(c);  // 006C6BA2 ret
}

// BroLvl_omaha_beach_TrenchBegin_WaitNotify_6CD290 (006CD290): a piece of BroLvl_omaha_beach_TrenchBegin (+0x8B0); the texts objective_complete_5, bunker_end_fight, entering_warehouse, pre_warehouse, bridge_blown, mortar_bunker, blocker, Find those damn mortar pits..., OMA_E07LAA_HAW_Findthosed, Suppresss..., OMA_E06LAB_HAW_Suppressth; calls ScrWait_NotifyName, ScriptString_FromText, ScriptString_Release, BroScr_TriggerOff, BroScr_GetFriendlyChainTriggers, Scr_StartThread_ent_str_str_PROLOGUE, ScrCall_SendGameMessageBoldCStr_GELA, Scr_WaitTill, ScrCall_SendGameMessageBoldCStr_LIBEATOR; the script interface's 0x9221C4, 0x922928, 0x92216C, 0x922568, 0x9227C0, 0x922574, 0x92220C; an SEH frame
void BroLvl_omaha_beach_TrenchBegin_WaitNotify_6CD290(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006CD290 mov eax, fs:[0x00000000]
    c.ecx = R32(0x921F94u);  // 006CD296 mov ecx, [0x00921F94]
    Push(c, 0xFFFFFFFFu);  // 006CD29C push 0xFFFFFFFF
    Push(c, 0x35F102u);  // 006CD29E push 0x35F102
    Push(c, c.eax);  // 006CD2A3 push eax
    W32(c.fs_base, c.esp);  // 006CD2A4 mov fs:[0x00000000], esp
    c.eax = R32(c.ecx + 0x844u);  // 006CD2AB mov eax, [ecx+0x844]
    c.esp = c.esp - 0x10u;  // 006CD2B1 sub esp, 0x10
    c.edx = 0u;  // 006CD2B4 xor edx, edx
    SetLow8(c.edx, (int32_t(c.eax) > int32_t(0x5u)) ? 1u : 0u);  // 006CD2B9 setnle dl
    Push(c, c.ebp);  // 006CD2BC push ebp
    c.ebp = 0u;  // 006CD2BD xor ebp, ebp
    Push(c, c.esi);  // 006CD2BF push esi
    Push(c, c.edi);  // 006CD2C0 push edi
    c.eax = c.edx;  // 006CD2C1 mov eax, edx
    if (c.eax != c.ebp) goto loc_006CD5A8;  // 006CD2C5 jnz 0x006CD5A8
    Push(c, 0x815CC4u);  // 006CD2CB push 0x815CC4
    Push(c, c.ecx);  // 006CD2D0 push ecx
    c.ecx = R32(c.ecx + 0x4u);  // 006CD2D1 mov ecx, [ecx+0x04]
    c.eax = c.esp;  // 006CD2D4 mov eax, esp
    W32(c.esp + 0x1Cu, c.esp);  // 006CD2D6 mov [esp+0x1C], esp
    W32(c.eax, c.ecx);  // 006CD2DA mov [eax], ecx
    CallAt(c, 0x0011E750, 0x006CD2E1);  // 006CD2DC call 0x0011E750
    c.esp = c.esp + 0x8u;  // 006CD2E1 add esp, 0x08
    Push(c, 0x8180FCu);  // 006CD2E4 push 0x8180FC
    c.ecx = c.esp + 0x10u;  // 006CD2E9 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006CD2F2);  // 006CD2ED call 0x0011EB50
    Push(c, c.ebp);  // 006CD2F2 push ebp
    Push(c, c.ebp);  // 006CD2F3 push ebp
    Push(c, c.ebp);  // 006CD2F4 push ebp
    c.edx = c.esp + 0x18u;  // 006CD2F5 lea edx, [esp+0x18]
    Push(c, 0x93C97595u);  // 006CD2F9 push 0x93C97595
    Push(c, c.edx);  // 006CD2FE push edx
    W32(c.esp + 0x38u, c.ebp);  // 006CD2FF mov [esp+0x38], ebp
    CallAt(c, R32(0x9221C4u), 0x006CD309);  // 006CD303 call [0x009221C4]
    c.edi = c.edi | 0xFFFFFFFFu;  // 006CD309 or edi, 0xFFFFFFFF
    c.esp = c.esp + 0x14u;  // 006CD30C add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006CD30F lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006CD313 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 006CD315 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006CD31E);  // 006CD319 call 0x0011D640
    Push(c, c.ecx);  // 006CD31E push ecx
    c.eax = c.esp;  // 006CD31F mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CD321 mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006CD325 mov [eax], esi
    CallAt(c, 0x0019B830, 0x006CD32C);  // 006CD327 call 0x0019B830
    c.esp = c.esp + 0x4u;  // 006CD32C add esp, 0x04
    Push(c, 0x819364u);  // 006CD32F push 0x819364
    c.ecx = c.esp + 0x10u;  // 006CD334 lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006CD33D);  // 006CD338 call 0x0011EB50
    Push(c, c.ebp);  // 006CD33D push ebp
    Push(c, c.ebp);  // 006CD33E push ebp
    Push(c, c.ebp);  // 006CD33F push ebp
    c.eax = c.esp + 0x18u;  // 006CD340 lea eax, [esp+0x18]
    Push(c, 0x93C97595u);  // 006CD344 push 0x93C97595
    Push(c, c.eax);  // 006CD349 push eax
    W32(c.esp + 0x38u, 0x1u);  // 006CD34A mov dword ptr [esp+0x38], 0x01
    CallAt(c, R32(0x9221C4u), 0x006CD358);  // 006CD352 call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CD358 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006CD35B lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006CD35F mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 006CD361 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006CD36A);  // 006CD365 call 0x0011D640
    Push(c, c.ecx);  // 006CD36A push ecx
    c.eax = c.esp;  // 006CD36B mov eax, esp
    W32(c.esp + 0x18u, c.esp);  // 006CD36D mov [esp+0x18], esp
    W32(c.eax, c.esi);  // 006CD371 mov [eax], esi
    CallAt(c, 0x0019B830, 0x006CD378);  // 006CD373 call 0x0019B830
    c.ecx = c.esp;  // 006CD378 mov ecx, esp
    W32(c.esp + 0x18u, c.esp);  // 006CD37A mov [esp+0x18], esp
    Push(c, 0x81812Cu);  // 006CD37E push 0x81812C
    CallAt(c, 0x0011EB50, 0x006CD388);  // 006CD383 call 0x0011EB50
    CallAt(c, 0x001A7A00, 0x006CD38D);  // 006CD388 call 0x001A7A00
    c.eax = R32(0x921F94u);  // 006CD38D mov eax, [0x00921F94]
    c.esp = c.esp + 0x4u;  // 006CD392 add esp, 0x04
    if (c.eax != c.ebp) {  // 006CD397 jz 0x006CD39C
        c.ebp = c.eax + 0x4u;  // 006CD399 lea ebp, [eax+0x04]
    }
    Push(c, 0x816480u);  // 006CD39C push 0x816480
    c.ecx = c.esp + 0x18u;  // 006CD3A1 lea ecx, [esp+0x18]
    CallAt(c, 0x0011EB50, 0x006CD3AA);  // 006CD3A5 call 0x0011EB50
    c.esi = c.eax;  // 006CD3AA mov esi, eax
    Push(c, 0x819850u);  // 006CD3AC push 0x819850
    c.ecx = c.esp + 0x10u;  // 006CD3B1 lea ecx, [esp+0x10]
    W32(c.esp + 0x28u, 0x2u);  // 006CD3B5 mov dword ptr [esp+0x28], 0x02
    CallAt(c, 0x0011EB50, 0x006CD3C2);  // 006CD3BD call 0x0011EB50
    Push(c, c.esi);  // 006CD3C2 push esi
    Push(c, c.eax);  // 006CD3C3 push eax
    Push(c, c.ecx);  // 006CD3C4 push ecx
    c.ecx = R32(c.ebp);  // 006CD3C5 mov ecx, [ebp]
    c.eax = c.esp;  // 006CD3C8 mov eax, esp
    W32(c.esp + 0x24u, c.esp);  // 006CD3CA mov [esp+0x24], esp
    Push(c, 0x6C3E70u);  // 006CD3CE push 0x6C3E70
    Push(c, 0x0u);  // 006CD3D3 push 0x00
    Push(c, 0x0u);  // 006CD3D5 push 0x00
    Push(c, 0x0u);  // 006CD3D7 push 0x00
    Push(c, 0x0u);  // 006CD3D9 push 0x00
    W8(c.esp + 0x44u, uint8_t(0x3u));  // 006CD3DB mov byte ptr [esp+0x44], 0x03
    W32(c.eax, c.ecx);  // 006CD3E0 mov [eax], ecx
    CallAt(c, 0x0045AFF0, 0x006CD3E7);  // 006CD3E2 call 0x0045AFF0
    c.esp = c.esp + 0x20u;  // 006CD3E7 add esp, 0x20
    c.ecx = c.esp + 0xCu;  // 006CD3EA lea ecx, [esp+0x0C]
    W8(c.esp + 0x24u, uint8_t(0x2u));  // 006CD3EE mov byte ptr [esp+0x24], 0x02
    CallAt(c, 0x0011D640, 0x006CD3F8);  // 006CD3F3 call 0x0011D640
    c.ecx = c.esp + 0x14u;  // 006CD3F8 lea ecx, [esp+0x14]
    W32(c.esp + 0x24u, c.edi);  // 006CD3FC mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006CD405);  // 006CD400 call 0x0011D640
    c.eax = R32(0x921F94u);  // 006CD405 mov eax, [0x00921F94]
    if (c.eax != 0) {  // 006CD40C jz 0x006CD413
        c.eax = c.eax + 0x4u;  // 006CD40E add eax, 0x04
        goto loc_006CD415;  // 006CD411 jmp 0x006CD415
    }
    c.eax = 0u;  // 006CD413 xor eax, eax
loc_006CD415:
    c.esi = R32(c.eax);  // 006CD415 mov esi, [eax]
    Push(c, 0xCu);  // 006CD417 push 0x0C
    CallAt(c, R32(0x922928u), 0x006CD41F);  // 006CD419 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CD41F add esp, 0x04
    if (c.eax != 0) {  // 006CD424 jz 0x006CD438
        W32(c.eax, 0x7F5BA0u);  // 006CD426 mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x6CC3E0u);  // 006CD42C mov dword ptr [eax+0x04], 0x6CC3E0
        W32(c.eax + 0x8u, c.esi);  // 006CD433 mov [eax+0x08], esi
        goto loc_006CD43A;  // 006CD436 jmp 0x006CD43A
    }
    c.eax = 0u;  // 006CD438 xor eax, eax
loc_006CD43A:
    Push(c, 0x0u);  // 006CD43A push 0x00
    Push(c, c.eax);  // 006CD43C push eax
    Push(c, c.esi);  // 006CD43D push esi
    Push(c, 0x0u);  // 006CD43E push 0x00
    Push(c, 0x0u);  // 006CD440 push 0x00
    Push(c, 0x0u);  // 006CD442 push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CD44A);  // 006CD444 call [0x0092216C]
    c.eax = R32(0x921F94u);  // 006CD44A mov eax, [0x00921F94]
    c.esp = c.esp + 0x18u;  // 006CD44F add esp, 0x18
    if (c.eax != 0) {  // 006CD454 jz 0x006CD45B
        c.eax = c.eax + 0x4u;  // 006CD456 add eax, 0x04
        goto loc_006CD45D;  // 006CD459 jmp 0x006CD45D
    }
    c.eax = 0u;  // 006CD45B xor eax, eax
loc_006CD45D:
    c.esi = R32(c.eax);  // 006CD45D mov esi, [eax]
    Push(c, 0xCu);  // 006CD45F push 0x0C
    CallAt(c, R32(0x922928u), 0x006CD467);  // 006CD461 call [0x00922928]
    c.esp = c.esp + 0x4u;  // 006CD467 add esp, 0x04
    if (c.eax != 0) {  // 006CD46C jz 0x006CD480
        W32(c.eax, 0x7F5BA0u);  // 006CD46E mov dword ptr [eax], 0x7F5BA0
        W32(c.eax + 0x4u, 0x69AA90u);  // 006CD474 mov dword ptr [eax+0x04], 0x69AA90
        W32(c.eax + 0x8u, c.esi);  // 006CD47B mov [eax+0x08], esi
        goto loc_006CD482;  // 006CD47E jmp 0x006CD482
    }
    c.eax = 0u;  // 006CD480 xor eax, eax
loc_006CD482:
    Push(c, 0x0u);  // 006CD482 push 0x00
    Push(c, c.eax);  // 006CD484 push eax
    Push(c, c.esi);  // 006CD485 push esi
    Push(c, 0x0u);  // 006CD486 push 0x00
    Push(c, 0x0u);  // 006CD488 push 0x00
    Push(c, 0x0u);  // 006CD48A push 0x00
    CallAt(c, R32(0x92216Cu), 0x006CD492);  // 006CD48C call [0x0092216C]
    c.esp = c.esp + 0x18u;  // 006CD492 add esp, 0x18
    Push(c, 0x816514u);  // 006CD495 push 0x816514
    c.ecx = c.esp + 0x10u;  // 006CD49A lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006CD4A3);  // 006CD49E call 0x0011EB50
    Push(c, 0x0u);  // 006CD4A3 push 0x00
    Push(c, 0x0u);  // 006CD4A5 push 0x00
    Push(c, 0x0u);  // 006CD4A7 push 0x00
    c.edx = c.esp + 0x18u;  // 006CD4A9 lea edx, [esp+0x18]
    Push(c, 0xD786B4Cu);  // 006CD4AD push 0xD786B4C
    Push(c, c.edx);  // 006CD4B2 push edx
    W32(c.esp + 0x38u, 0x4u);  // 006CD4B3 mov dword ptr [esp+0x38], 0x04
    CallAt(c, R32(0x9221C4u), 0x006CD4C1);  // 006CD4BB call [0x009221C4]
    c.esp = c.esp + 0x14u;  // 006CD4C1 add esp, 0x14
    c.ecx = c.esp + 0xCu;  // 006CD4C4 lea ecx, [esp+0x0C]
    c.esi = c.eax;  // 006CD4C8 mov esi, eax
    W32(c.esp + 0x24u, c.edi);  // 006CD4CA mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006CD4D3);  // 006CD4CE call 0x0011D640
    Push(c, c.esi);  // 006CD4D3 push esi
    CallAt(c, R32(0x922568u), 0x006CD4DA);  // 006CD4D4 call [0x00922568]
    Push(c, c.esi);  // 006CD4DA push esi
    CallAt(c, R32(0x9227C0u), 0x006CD4E1);  // 006CD4DB call [0x009227C0]
    Push(c, c.esi);  // 006CD4E1 push esi
    CallAt(c, R32(0x922574u), 0x006CD4E8);  // 006CD4E2 call [0x00922574]
    Push(c, 0x819830u);  // 006CD4E8 push 0x819830
    CallAt(c, 0x006025B0, 0x006CD4F2);  // 006CD4ED call 0x006025B0
    c.esp = c.esp + 0x10u;  // 006CD4F2 add esp, 0x10
    Push(c, 0x819814u);  // 006CD4F5 push 0x819814
    c.ecx = c.esp + 0x10u;  // 006CD4FA lea ecx, [esp+0x10]
    CallAt(c, 0x0011EB50, 0x006CD503);  // 006CD4FE call 0x0011EB50
    c.eax = R32(0x921F94u);  // 006CD503 mov eax, [0x00921F94]
    c.eax = R32(c.eax + 0x8A0u);  // 006CD508 mov eax, [eax+0x8A0]
    Push(c, 0x0u);  // 006CD50E push 0x00
    Push(c, 0x4DC7AA96u);  // 006CD510 push 0x4DC7AA96
    c.ecx = c.esp + 0x14u;  // 006CD515 lea ecx, [esp+0x14]
    Push(c, c.ecx);  // 006CD519 push ecx
    Push(c, c.eax);  // 006CD51A push eax
    W32(c.esp + 0x34u, 0x5u);  // 006CD51B mov dword ptr [esp+0x34], 0x05
    CallAt(c, R32(0x92220Cu), 0x006CD529);  // 006CD523 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CD529 add esp, 0x10
    c.ecx = c.esp + 0xCu;  // 006CD52C lea ecx, [esp+0x0C]
    W32(c.esp + 0x24u, c.edi);  // 006CD530 mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006CD539);  // 006CD534 call 0x0011D640
    c.edx = R32(0x921F94u);  // 006CD539 mov edx, [0x00921F94]
    c.eax = 0x4DC7AA96u;  // 006CD53F mov eax, 0x4DC7AA96
    Push(c, c.eax);  // 006CD544 push eax
    Push(c, c.ecx);  // 006CD545 push ecx
    c.ecx = R32(c.edx + 0x8A0u);  // 006CD546 mov ecx, [edx+0x8A0]
    c.eax = c.esp;  // 006CD54C mov eax, esp
    W32(c.esp + 0x20u, c.esp);  // 006CD54E mov [esp+0x20], esp
    W32(c.eax, c.ecx);  // 006CD552 mov [eax], ecx
    CallAt(c, 0x0011E570, 0x006CD559);  // 006CD554 call 0x0011E570
    Push(c, 0x819704u);  // 006CD559 push 0x819704
    CallAt(c, 0x005B45B0, 0x006CD563);  // 006CD55E call 0x005B45B0
    c.esp = c.esp + 0xCu;  // 006CD563 add esp, 0x0C
    Push(c, 0x8196E8u);  // 006CD566 push 0x8196E8
    c.ecx = c.esp + 0x14u;  // 006CD56B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x006CD574);  // 006CD56F call 0x0011EB50
    c.edx = R32(0x921F94u);  // 006CD574 mov edx, [0x00921F94]
    c.eax = R32(c.edx + 0x8A0u);  // 006CD57A mov eax, [edx+0x8A0]
    Push(c, 0x0u);  // 006CD580 push 0x00
    Push(c, 0x0u);  // 006CD582 push 0x00
    c.ecx = c.esp + 0x18u;  // 006CD584 lea ecx, [esp+0x18]
    Push(c, c.ecx);  // 006CD588 push ecx
    Push(c, c.eax);  // 006CD589 push eax
    W32(c.esp + 0x34u, 0x6u);  // 006CD58A mov dword ptr [esp+0x34], 0x06
    CallAt(c, R32(0x92220Cu), 0x006CD598);  // 006CD592 call [0x0092220C]
    c.esp = c.esp + 0x10u;  // 006CD598 add esp, 0x10
    c.ecx = c.esp + 0x10u;  // 006CD59B lea ecx, [esp+0x10]
    W32(c.esp + 0x24u, c.edi);  // 006CD59F mov [esp+0x24], edi
    CallAt(c, 0x0011D640, 0x006CD5A8);  // 006CD5A3 call 0x0011D640
loc_006CD5A8:
    c.ecx = R32(c.esp + 0x1Cu);  // 006CD5A8 mov ecx, [esp+0x1C]
    c.edi = Pop(c);  // 006CD5AC pop edi
    c.esi = Pop(c);  // 006CD5AD pop esi
    W32(c.fs_base, c.ecx);  // 006CD5AE mov fs:[0x00000000], ecx
    c.ebp = Pop(c);  // 006CD5B5 pop ebp
    c.esp = c.esp + 0x1Cu;  // 006CD5B6 add esp, 0x1C
    return Ret(c);  // 006CD5B9 ret
}

// BroLvl_omaheach_BroScr_SetWheelSmokeFxCall_OMAHEACH_2_RunOnLoop_6C02D0 (006C02D0): a piece of BroScr_SetWheelSmokeFxCall_TUNISIA_2 (+0x2190); the texts end; calls ScrIface_Jump9E8, BroLvl_tunisia_GetHashMapKeyField, HashMap_Find_PROLOGUE, HashMap_Insert_PROLOGUE, ScriptKeyTable_Find, KeyTable_Set, ScriptKeyTable_GetString, ScriptString_FromRep, BroLvl_oran_Scr_WaitTillOutputStr_ORAN_WaitTill_4B14F0, ScriptString_Equals, ScriptString_Release; the script interface's 0x922188, 0x922620, 0x92261C, 0x9224C0, 0x922D7C, 0x9221A4; a loop; an SEH frame (the same code as BroLvl_tunisia_BroScr_SetWheelSmokeFxCall_TUNISIA_2_RunOnLoop_4DBBD0, 0x004DBBD0, of TUNISIA)
void BroLvl_omaheach_BroScr_SetWheelSmokeFxCall_OMAHEACH_2_RunOnLoop_6C02D0(X86Context& c) {
    c.eax = R32(c.fs_base);  // 006C02D0 mov eax, fs:[0x00000000]
    Push(c, 0xFFFFFFFFu);  // 006C02D6 push 0xFFFFFFFF
    Push(c, 0x35E803u);  // 006C02D8 push 0x35E803
    Push(c, c.eax);  // 006C02DD push eax
    c.eax = R32(c.esp + 0x14u);  // 006C02DE mov eax, [esp+0x14]
    W32(c.fs_base, c.esp);  // 006C02E2 mov fs:[0x00000000], esp
    c.esp = c.esp - 0x38u;  // 006C02E9 sub esp, 0x38
    Push(c, c.ebx);  // 006C02EC push ebx
    Push(c, c.esi);  // 006C02ED push esi
    Push(c, c.edi);  // 006C02EE push edi
    Push(c, 0xA79D83C5u);  // 006C02EF push 0xA79D83C5
    Push(c, c.eax);  // 006C02F4 push eax
    CallAt(c, R32(0x922188u), 0x006C02FB);  // 006C02F5 call [0x00922188]
    c.esi = R32(c.esp + 0x5Cu);  // 006C02FB mov esi, [esp+0x5C]
    Push(c, 0x6730AE8u);  // 006C02FF push 0x6730AE8
    Push(c, c.esi);  // 006C0304 push esi
    CallAt(c, R32(0x922188u), 0x006C030B);  // 006C0305 call [0x00922188]
    Push(c, c.esi);  // 006C030B push esi
    CallAt(c, 0x0011DB20, 0x006C0311);  // 006C030C call 0x0011DB20
    c.esp = c.esp + 0x14u;  // 006C0311 add esp, 0x14
    if (c.eax == 0) {  // 006C0316 jnz 0x006C031D
        c.eax = 0x922E94u;  // 006C0318 mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C031D push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0322 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C0329);  // 006C0324 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 006C0329 lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006C032D push ecx
    c.edi = c.eax;  // 006C032E mov edi, eax
    c.edx = c.esp + 0x58u;  // 006C0330 lea edx, [esp+0x58]
    Push(c, c.edx);  // 006C0334 push edx
    c.ecx = c.edi;  // 006C0335 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x006C033C);  // 006C0337 call 0x0045E6D0
    c.eax = R32(c.edi + 0x8u);  // 006C033C mov eax, [edi+0x08]
    c.ebx = R32(c.esp + 0x54u);  // 006C033F mov ebx, [esp+0x54]
    if (c.ebx == c.eax) {  // 006C0345 jnz 0x006C036A
        c.eax = R32(c.esp + 0x5Cu);  // 006C0347 mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 006C034B lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C034F push ecx
        c.edx = c.esp + 0x1Cu;  // 006C0350 lea edx, [esp+0x1C]
        Push(c, c.edx);  // 006C0354 push edx
        c.ecx = c.edi;  // 006C0355 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 006C0357 mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 006C035B mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x006C0368);  // 006C0363 call 0x004608A0
        c.ebx = R32(c.eax);  // 006C0368 mov ebx, [eax]
    }
    Push(c, c.esi);  // 006C036A push esi
    CallAt(c, 0x0011DB20, 0x006C0370);  // 006C036B call 0x0011DB20
    c.edi = c.eax;  // 006C0370 mov edi, eax
    c.esp = c.esp + 0x4u;  // 006C0372 add esp, 0x04
    if (c.edi == 0) {  // 006C0377 jnz 0x006C037E
        c.edi = 0x922E94u;  // 006C0379 mov edi, 0x922E94
    }
    Push(c, 0x9AF3E4C4u);  // 006C037E push 0x9AF3E4C4
    c.ecx = c.edi;  // 006C0383 mov ecx, edi
    CallAt(c, 0x0011DB70, 0x006C038A);  // 006C0385 call 0x0011DB70
    if (c.eax == 0) {  // 006C038C jnz 0x006C039B
        Push(c, c.eax);  // 006C038E push eax
        Push(c, 0x9AF3E4C4u);  // 006C038F push 0x9AF3E4C4
        c.ecx = c.edi;  // 006C0394 mov ecx, edi
        CallAt(c, 0x0011EA10, 0x006C039B);  // 006C0396 call 0x0011EA10
    }
    c.ecx = R32(c.ebx + 0xCu);  // 006C039B mov ecx, [ebx+0x0C]
    Push(c, c.esi);  // 006C039E push esi
    W32(c.eax, c.ecx);  // 006C039F mov [eax], ecx
    CallAt(c, 0x0011DB20, 0x006C03A6);  // 006C03A1 call 0x0011DB20
    c.esp = c.esp + 0x4u;  // 006C03A6 add esp, 0x04
    if (c.eax == 0) {  // 006C03AB jnz 0x006C03B2
        c.eax = 0x922E94u;  // 006C03AD mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C03B2 push 0x1B231515
    c.ecx = c.eax;  // 006C03B7 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C03BE);  // 006C03B9 call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 006C03BE movss xmm0, dword ptr [0x00922EB8]
    c.ebx = R32(c.esp + 0x58u);  // 006C03C6 mov ebx, [esp+0x58]
    Push(c, c.eax);  // 006C03CA push eax
    c.edx = c.esp + 0x1Cu;  // 006C03CB lea edx, [esp+0x1C]
    Push(c, c.edx);  // 006C03CF push edx
    Push(c, c.ebx);  // 006C03D0 push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006C03D1 movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006C03D7 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006C03DD movss [esp+0x2C], xmm0
    CallAt(c, R32(0x922620u), 0x006C03E9);  // 006C03E3 call [0x00922620]
    c.eax = R32(c.esp + 0x24u);  // 006C03E9 mov eax, [esp+0x24]
    c.ecx = R32(c.esp + 0x28u);  // 006C03ED mov ecx, [esp+0x28]
    c.edx = R32(c.esp + 0x2Cu);  // 006C03F1 mov edx, [esp+0x2C]
    Push(c, c.esi);  // 006C03F5 push esi
    W32(c.esp + 0x3Cu, c.eax);  // 006C03F6 mov [esp+0x3C], eax
    W32(c.esp + 0x40u, c.ecx);  // 006C03FA mov [esp+0x40], ecx
    W32(c.esp + 0x44u, c.edx);  // 006C03FE mov [esp+0x44], edx
    CallAt(c, 0x0011DB20, 0x006C0407);  // 006C0402 call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 006C0407 add esp, 0x10
    if (c.eax == 0) {  // 006C040C jnz 0x006C0413
        c.eax = 0x922E94u;  // 006C040E mov eax, 0x922E94
    }
    Push(c, 0x1B231515u);  // 006C0413 push 0x1B231515
    c.ecx = c.eax;  // 006C0418 mov ecx, eax
    CallAt(c, 0x00458DA0, 0x006C041F);  // 006C041A call 0x00458DA0
    LoadSS(c, 0, R32(0x922EB8u));  // 006C041F movss xmm0, dword ptr [0x00922EB8]
    Push(c, c.eax);  // 006C0427 push eax
    c.eax = c.esp + 0x1Cu;  // 006C0428 lea eax, [esp+0x1C]
    Push(c, c.eax);  // 006C042C push eax
    Push(c, c.ebx);  // 006C042D push ebx
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 006C042E movss [esp+0x24], xmm0
    W32(c.esp + 0x28u, c.xmm[0].u[0]);  // 006C0434 movss [esp+0x28], xmm0
    W32(c.esp + 0x2Cu, c.xmm[0].u[0]);  // 006C043A movss [esp+0x2C], xmm0
    CallAt(c, R32(0x92261Cu), 0x006C0446);  // 006C0440 call [0x0092261C]
    c.ecx = R32(c.esp + 0x24u);  // 006C0446 mov ecx, [esp+0x24]
    c.edx = R32(c.esp + 0x28u);  // 006C044A mov edx, [esp+0x28]
    c.eax = R32(c.esp + 0x2Cu);  // 006C044E mov eax, [esp+0x2C]
    Push(c, c.esi);  // 006C0452 push esi
    W32(c.esp + 0x48u, c.ecx);  // 006C0453 mov [esp+0x48], ecx
    W32(c.esp + 0x4Cu, c.edx);  // 006C0457 mov [esp+0x4C], edx
    W32(c.esp + 0x50u, c.eax);  // 006C045B mov [esp+0x50], eax
    CallAt(c, 0x0011DB20, 0x006C0464);  // 006C045F call 0x0011DB20
    c.esp = c.esp + 0x10u;  // 006C0464 add esp, 0x10
    if (c.eax == 0) {  // 006C0469 jnz 0x006C0470
        c.eax = 0x922E94u;  // 006C046B mov eax, 0x922E94
    }
    Push(c, 0xCBA2ABE2u);  // 006C0470 push 0xCBA2ABE2
    c.ecx = c.eax;  // 006C0475 mov ecx, eax
    CallAt(c, 0x004E9B30, 0x006C047C);  // 006C0477 call 0x004E9B30
    c.ecx = c.esp + 0x5Cu;  // 006C047C lea ecx, [esp+0x5C]
    Push(c, c.ecx);  // 006C0480 push ecx
    c.edi = c.eax;  // 006C0481 mov edi, eax
    c.edx = c.esp + 0x5Cu;  // 006C0483 lea edx, [esp+0x5C]
    Push(c, c.edx);  // 006C0487 push edx
    c.ecx = c.edi;  // 006C0488 mov ecx, edi
    CallAt(c, 0x0045E6D0, 0x006C048F);  // 006C048A call 0x0045E6D0
    c.ecx = R32(c.edi + 0x8u);  // 006C048F mov ecx, [edi+0x08]
    c.eax = R32(c.esp + 0x58u);  // 006C0492 mov eax, [esp+0x58]
    if (c.eax == c.ecx) {  // 006C0498 jnz 0x006C04BD
        c.eax = R32(c.esp + 0x5Cu);  // 006C049A mov eax, [esp+0x5C]
        c.ecx = c.esp + 0x10u;  // 006C049E lea ecx, [esp+0x10]
        Push(c, c.ecx);  // 006C04A2 push ecx
        c.edx = c.esp + 0x28u;  // 006C04A3 lea edx, [esp+0x28]
        Push(c, c.edx);  // 006C04A7 push edx
        c.ecx = c.edi;  // 006C04A8 mov ecx, edi
        W32(c.esp + 0x18u, c.eax);  // 006C04AA mov [esp+0x18], eax
        W32(c.esp + 0x1Cu, 0x0u);  // 006C04AE mov dword ptr [esp+0x1C], 0x00
        CallAt(c, 0x004608A0, 0x006C04BB);  // 006C04B6 call 0x004608A0
        c.eax = R32(c.eax);  // 006C04BB mov eax, [eax]
    }
    c.eax = R32(c.eax + 0xCu);  // 006C04BD mov eax, [eax+0x0C]
    Push(c, c.eax);  // 006C04C0 push eax
    c.eax = c.esp + 0x30u;  // 006C04C1 lea eax, [esp+0x30]
    Push(c, c.eax);  // 006C04C5 push eax
    c.ecx = c.esp + 0x40u;  // 006C04C6 lea ecx, [esp+0x40]
    Push(c, c.ecx);  // 006C04CA push ecx
    Push(c, 0x54E3B2B6u);  // 006C04CB push 0x54E3B2B6
    Push(c, c.esi);  // 006C04D0 push esi
    CallAt(c, R32(0x9224C0u), 0x006C04D7);  // 006C04D1 call [0x009224C0]
    Push(c, 0x1u);  // 006C04D7 push 0x01
    Push(c, c.esi);  // 006C04D9 push esi
    CallAt(c, R32(0x922D7Cu), 0x006C04E0);  // 006C04DA call [0x00922D7C]
    c.esp = c.esp + 0x1Cu;  // 006C04E0 add esp, 0x1C
    Push(c, 0x0u);  // 006C04E3 push 0x00
    c.ecx = c.esp + 0x10u;  // 006C04E5 lea ecx, [esp+0x10]
    CallAt(c, 0x0011D5D0, 0x006C04EE);  // 006C04E9 call 0x0011D5D0
    W32(c.esp + 0x4Cu, 0x0u);  // 006C04EE mov dword ptr [esp+0x4C], 0x00
    c.edi = 0x54E3B2B6u;  // 006C04F6 mov edi, 0x54E3B2B6
    goto loc_006C0500;  // 006C04FB jmp 0x006C0500
loc_006C0500:
    c.edx = c.esp + 0xCu;  // 006C0500 lea edx, [esp+0x0C]
    Push(c, c.edx);  // 006C0504 push edx
    Push(c, c.edi);  // 006C0505 push edi
    Push(c, c.ecx);  // 006C0506 push ecx
    c.eax = c.esp;  // 006C0507 mov eax, esp
    W32(c.esp + 0x64u, c.esp);  // 006C0509 mov [esp+0x64], esp
    W32(c.eax, c.esi);  // 006C050D mov [eax], esi
    CallAt(c, 0x004B14F0, 0x006C0514);  // 006C050F call 0x004B14F0
    c.eax = c.esp + 0x18u;  // 006C0514 lea eax, [esp+0x18]
    Push(c, 0x832B28u);  // 006C0518 push 0x832B28
    Push(c, c.eax);  // 006C051D push eax
    CallAt(c, 0x0011D7C0, 0x006C0523);  // 006C051E call 0x0011D7C0
    c.esp = c.esp + 0x14u;  // 006C0523 add esp, 0x14
    if ((c.eax & 0xFF) == 0) goto loc_006C0500;  // 006C0528 jz 0x006C0500
    Push(c, 0x6EE43305u);  // 006C052A push 0x6EE43305
    Push(c, c.ebx);  // 006C052F push ebx
    CallAt(c, R32(0x9221A4u), 0x006C0536);  // 006C0530 call [0x009221A4]
    c.esp = c.esp + 0x8u;  // 006C0536 add esp, 0x08
    c.ecx = c.esp + 0xCu;  // 006C0539 lea ecx, [esp+0x0C]
    W32(c.esp + 0x4Cu, 0xFFFFFFFFu);  // 006C053D mov dword ptr [esp+0x4C], 0xFFFFFFFF
    CallAt(c, 0x0011D640, 0x006C054A);  // 006C0545 call 0x0011D640
    c.ecx = R32(c.esp + 0x44u);  // 006C054A mov ecx, [esp+0x44]
    c.edi = Pop(c);  // 006C054E pop edi
    c.esi = Pop(c);  // 006C054F pop esi
    W32(c.fs_base, c.ecx);  // 006C0550 mov fs:[0x00000000], ecx
    c.ebx = Pop(c);  // 006C0557 pop ebx
    c.esp = c.esp + 0x44u;  // 006C0558 add esp, 0x44
    return Ret(c);  // 006C055B ret
}

}  // namespace
}  // namespace decomp

DECOMP_FUNC(0069A430) { decomp::BroLvl_omaha_beach_TankKiller_WaitNotifyLoop_69A430(ctx); }
DECOMP_FUNC(0069CAA0) { decomp::BroLvl_omaha_beach_CheckBunkerKills_WaitNotify_69CAA0(ctx); }
DECOMP_FUNC(006A0AB0) { decomp::BroLvl_omaha_beach_RidgePanzerfaustLines_WaitNotifyLoop_6A0AB0(ctx); }
DECOMP_FUNC(006A25D0) { decomp::BroLvl_omaha_beach_WarehouseDoorBlow_WaitNotifyLoop_6A25D0(ctx); }
DECOMP_FUNC(006AD160) { decomp::BroLvl_omaha_beach_WaitTillLoop_6AD160(ctx); }
DECOMP_FUNC(006B0940) { decomp::BroLvl_omaha_beach_FinalBunkerExplode_WaitNotifyLoop_6B0940(ctx); }
DECOMP_FUNC(006B5140) { decomp::BroLvl_omaha_beach_SkipToBunker_WaitOnObjectLoop_6B5140(ctx); }
DECOMP_FUNC(006C4F60) { decomp::BroLvl_omaha_beach_SkipToBarricade_WaitOnObjectLoop_6C4F60(ctx); }
DECOMP_FUNC(006C5410) { decomp::BroLvl_omaha_beach_WaitTillLoop_6C5410(ctx); }
DECOMP_FUNC(006C68A0) { decomp::BroLvl_omaha_beach_WaitNotifyLoop_6C68A0(ctx); }
DECOMP_FUNC(006CD290) { decomp::BroLvl_omaha_beach_TrenchBegin_WaitNotify_6CD290(ctx); }
DECOMP_FUNC(006C02D0) { decomp::BroLvl_omaheach_BroScr_SetWheelSmokeFxCall_OMAHEACH_2_RunOnLoop_6C02D0(ctx); }
