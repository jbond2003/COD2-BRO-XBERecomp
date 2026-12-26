// anim/anim_script: functions written register for register, with the calls, the stack and the registers as the game leaves them.
// Names and addresses follow SmokeDoggy044's CoD2 BRO custom engine (GPL-2.0-or-later, used here under GPL-3.0); the
// code is rebuilt from the game's own code.
#include <cmath>

#include "decomp/regs.h"
#include "decomp/decomp.h"

namespace decomp::exact {
namespace {

using namespace decomp::regs;

// AnimScript_BuildEvent (00200450)
// the animscript event (+8 the entity's handle, +0xc the anim, +0x10 failed, +0x14 the parameter definition, +0x18 the
// event's name, +0x1c the choice index) built: a parameter set (0x8376b8) on the stack gets the entity's anim script
// name (entity +0x264, past its 6-byte header) as parameter 0, the event name as 1 and the anim (when set) as 2, and
// is resolved into two choice lists. With no choice, or none past +0x1c (which is advanced), the event fails.
// Otherwise the choice's parameters are applied: 2 the anim (when the event has none), 4 an anim hashed and announced
// (import +0x854) with 3 (the tree, default 0x83a894); 7 and 8 an entity found by name (import +0x84, field
// 0x98a4d4) and a tag whose origin and angles (+0x4dc, +0x4e0) replace the entity's (+0x140, +0x150); with 4 the anim
// played there (+0x380); 5 a sound (+0xcc); 6 an anim of the default tree blended in (+0x4a0: 1, 0.1, 1, 1). The
// frame is the game's own (0x710 bytes, ebx, esi, ebp, edi saved): the set, the lists and the name buffer are passed
// by address, and every call is made at the game's esp with its return address
void AnimScript_BuildEvent(X86Context& c) {
    uint32_t ua = 0, ub = 0;
    c.esp = c.esp - 0x710u;  // 00200450 sub esp, 0x710
    Push(c, c.ebx);  // 00200456 push ebx
    Push(c, c.esi);  // 00200457 push esi
    c.esi = R32(c.esp + 0x71Cu);  // 00200458 mov esi, [esp+0x71C]
    c.eax = R32(c.esi + 0x14u);  // 0020045F mov eax, [esi+0x14]
    c.ebx = 0u;  // 00200462 xor ebx, ebx
    W32(c.esp + 0x2BCu, c.eax);  // 00200464 mov [esp+0x2BC], eax
    c.eax = c.esp + 0x2C0u;  // 0020046B lea eax, [esp+0x2C0]
    W8(c.esi + 0x10u, uint8_t((c.ebx & 0xFF)));  // 00200472 mov byte ptr [esi+0x10], bl
    W32(c.esp + 0xACu, c.ebx);  // 00200475 mov [esp+0xAC], ebx
    W32(c.esp + 0x1B0u, c.ebx);  // 0020047C mov [esp+0x1B0], ebx
    W32(c.esp + 0x2B4u, c.ebx);  // 00200483 mov [esp+0x2B4], ebx
    W32(c.esp + 0x2B8u, 0x8376B8u);  // 0020048A mov dword ptr [esp+0x2B8], 0x8376B8
    CallAt(c, 0x00023690, 0x0020049A);  // 00200495 call 0x00023690
    c.ecx = R32(c.esi + 0x8u);  // 0020049A mov ecx, [esi+0x08]
    c.eax = c.ecx;  // 0020049D mov eax, ecx
    c.eax = c.eax & 0xFFFu;  // 0020049F and eax, 0xFFF
    ua = c.eax; ub = 0x540u;
    W8(c.esp + 0x510u, uint8_t((c.ebx & 0xFF)));  // 002004A9 mov byte ptr [esp+0x510], bl
    W32(c.esp + 0x714u, c.ebx);  // 002004B0 mov [esp+0x714], ebx
    W32(c.esp + 0x8u, c.ebx);  // 002004B7 mov [esp+0x08], ebx
    if (int32_t(ua) >= int32_t(ub)) goto loc_002004D6;  // 002004BB jnl 0x002004D6
    c.edx = R32(c.eax * 8 + 0x97A96Cu);  // 002004BD mov edx, [eax*8+0x97A96C]
    c.ecx = c.ecx >> 12u;  // 002004C4 shr ecx, 0x0C
    if (c.ecx != c.edx) goto loc_002004D6;  // 002004C9 jnz 0x002004D6
    c.ecx = R32(c.eax * 8 + 0x97A968u);  // 002004CB mov ecx, [eax*8+0x97A968]
    W32(c.esp + 0x8u, c.ecx);  // 002004D2 mov [esp+0x08], ecx
loc_002004D6:
    c.edx = R32(c.esp + 0x8u);  // 002004D6 mov edx, [esp+0x08]
    c.eax = R32(c.edx + 0x264u);  // 002004DA mov eax, [edx+0x264]
    if (c.eax != c.ebx) {  // 002004E2 jz 0x002004E9
        c.eax = c.eax + 0x6u;  // 002004E4 add eax, 0x06
        goto loc_002004EB;  // 002004E7 jmp 0x002004EB
    }
    c.eax = 0u;  // 002004E9 xor eax, eax
loc_002004EB:
    Push(c, 0x7Fu);  // 002004EB push 0x7F
    Push(c, c.eax);  // 002004ED push eax
    c.eax = c.esp + 0x34u;  // 002004EE lea eax, [esp+0x34]
    Push(c, c.eax);  // 002004F2 push eax
    CallAt(c, 0x001EED80, 0x002004F8);  // 002004F3 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 002004F8 add esp, 0x0C
    Push(c, 0x1u);  // 002004FB push 0x01
    c.ecx = c.esp + 0x30u;  // 002004FD lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00200501 push ecx
    Push(c, c.ebx);  // 00200502 push ebx
    c.edx = c.esp + 0x2C4u;  // 00200503 lea edx, [esp+0x2C4]
    W8(c.esp + 0xB7u, uint8_t((c.ebx & 0xFF)));  // 0020050A mov byte ptr [esp+0xB7], bl
    CallAt(c, 0x00024630, 0x00200516);  // 00200511 call 0x00024630
    c.edx = R32(c.esi + 0x18u);  // 00200516 mov edx, [esi+0x18]
    Push(c, 0x7Fu);  // 00200519 push 0x7F
    Push(c, c.edx);  // 0020051B push edx
    c.eax = c.esp + 0x34u;  // 0020051C lea eax, [esp+0x34]
    Push(c, c.eax);  // 00200520 push eax
    CallAt(c, 0x001EED80, 0x00200526);  // 00200521 call 0x001EED80
    c.esp = c.esp + 0xCu;  // 00200526 add esp, 0x0C
    Push(c, 0x1u);  // 00200529 push 0x01
    c.ecx = c.esp + 0x30u;  // 0020052B lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 0020052F push ecx
    Push(c, 0x1u);  // 00200530 push 0x01
    c.edx = c.esp + 0x2C4u;  // 00200532 lea edx, [esp+0x2C4]
    W8(c.esp + 0xB7u, uint8_t((c.ebx & 0xFF)));  // 00200539 mov byte ptr [esp+0xB7], bl
    CallAt(c, 0x00024630, 0x00200545);  // 00200540 call 0x00024630
    c.eax = R32(c.esi + 0xCu);  // 00200545 mov eax, [esi+0x0C]
    if (c.eax != c.ebx) {  // 0020054A jz 0x00200578
        Push(c, 0x7Fu);  // 0020054C push 0x7F
        Push(c, c.eax);  // 0020054E push eax
        c.edx = c.esp + 0x34u;  // 0020054F lea edx, [esp+0x34]
        Push(c, c.edx);  // 00200553 push edx
        CallAt(c, 0x001EED80, 0x00200559);  // 00200554 call 0x001EED80
        c.esp = c.esp + 0xCu;  // 00200559 add esp, 0x0C
        Push(c, 0x1u);  // 0020055C push 0x01
        c.eax = c.esp + 0x30u;  // 0020055E lea eax, [esp+0x30]
        Push(c, c.eax);  // 00200562 push eax
        Push(c, 0x2u);  // 00200563 push 0x02
        c.edx = c.esp + 0x2C4u;  // 00200565 lea edx, [esp+0x2C4]
        W8(c.esp + 0xB7u, uint8_t((c.ebx & 0xFF)));  // 0020056C mov byte ptr [esp+0xB7], bl
        CallAt(c, 0x00024630, 0x00200578);  // 00200573 call 0x00024630
    }
    c.edx = R32(c.esp + 0x2B8u);  // 00200578 mov edx, [esp+0x2B8]
    c.ecx = c.esp + 0xACu;  // 0020057F lea ecx, [esp+0xAC]
    Push(c, c.ecx);  // 00200586 push ecx
    c.ecx = c.esp + 0x2BCu;  // 00200587 lea ecx, [esp+0x2BC]
    CallAt(c, R32(c.edx + 0x4u), 0x00200591);  // 0020058E call [edx+0x04]
    c.ecx = R32(c.esp + 0xACu);  // 00200591 mov ecx, [esp+0xAC]
    if (c.ecx == c.ebx) {  // 0020059A jnz 0x002005AB
        W8(c.esi + 0x10u, uint8_t(0x1u));  // 0020059C mov byte ptr [esi+0x10], 0x01
        c.esi = Pop(c);  // 002005A0 pop esi
        c.ebx = Pop(c);  // 002005A1 pop ebx
        c.esp = c.esp + 0x710u;  // 002005A2 add esp, 0x710
        return Ret(c, 0x4);  // 002005A8 ret 0x04
    }
    Push(c, c.ebp);  // 002005AB push ebp
    c.ebp = R32(c.esi + 0x1Cu);  // 002005AC mov ebp, [esi+0x1C]
    c.ebp = c.ebp + 1u;  // 002005AF inc ebp
    c.eax = c.ebp;  // 002005B0 mov eax, ebp
    c.edx = c.eax + 0x1u;  // 002005B2 lea edx, [eax+0x01]
    ua = c.ecx; ub = c.edx;
    W32(c.esi + 0x1Cu, c.ebp);  // 002005B7 mov [esi+0x1C], ebp
    if (ua < ub) {  // 002005BA jnb 0x002005CC
        c.ebp = Pop(c);  // 002005BC pop ebp
        W8(c.esi + 0x10u, uint8_t(0x1u));  // 002005BD mov byte ptr [esi+0x10], 0x01
        c.esi = Pop(c);  // 002005C1 pop esi
        c.ebx = Pop(c);  // 002005C2 pop ebx
        c.esp = c.esp + 0x710u;  // 002005C3 add esp, 0x710
        return Ret(c, 0x4);  // 002005C9 ret 0x04
    }
    Push(c, c.edi);  // 002005CC push edi
    c.edi = R32(c.esp + c.eax * 4 + 0x1BCu);  // 002005CD mov edi, [esp+eax*4+0x1BC]
    if (R32(c.esi + 0xCu) != c.ebx) goto loc_002005F0;  // 002005D7 jnz 0x002005F0
    c.ebx = 0x2u;  // 002005D9 mov ebx, 0x02
    CallAt(c, 0x00024940, 0x002005E3);  // 002005DE call 0x00024940
    if (c.eax != 0) {  // 002005E5 jz 0x002005EB
        c.eax = R32(c.eax);  // 002005E7 mov eax, [eax]
        goto loc_002005ED;  // 002005E9 jmp 0x002005ED
    }
    c.eax = 0u;  // 002005EB xor eax, eax
loc_002005ED:
    W32(c.esi + 0xCu, c.eax);  // 002005ED mov [esi+0x0C], eax
loc_002005F0:
    c.ebx = 0x4u;  // 002005F0 mov ebx, 0x04
    CallAt(c, 0x00024940, 0x002005FA);  // 002005F5 call 0x00024940
    if (c.eax != 0) {  // 002005FC jz 0x00200602
        c.edx = R32(c.eax);  // 002005FE mov edx, [eax]
        goto loc_00200604;  // 00200600 jmp 0x00200604
    }
    c.edx = 0u;  // 00200602 xor edx, edx
loc_00200604:
    CallAt(c, 0x00292FE0, 0x00200609);  // 00200604 call 0x00292FE0
    c.ebx = 0x3u;  // 00200609 mov ebx, 0x03
    c.ebp = c.eax;  // 0020060E mov ebp, eax
    CallAt(c, 0x00024940, 0x00200615);  // 00200610 call 0x00024940
    if (c.eax != 0) {  // 00200617 jz 0x0020061D
        c.eax = R32(c.eax);  // 00200619 mov eax, [eax]
        goto loc_00200622;  // 0020061B jmp 0x00200622
    }
    c.eax = 0x83A894u;  // 0020061D mov eax, 0x83A894
loc_00200622:
    Push(c, c.ebp);  // 00200622 push ebp
    c.edx = c.eax;  // 00200623 mov edx, eax
    CallAt(c, 0x00292FE0, 0x0020062A);  // 00200625 call 0x00292FE0
    Push(c, c.eax);  // 0020062A push eax
    c.eax = R32(0x95F49Cu);  // 0020062B mov eax, [0x0095F49C]
    CallAt(c, R32(c.eax + 0x854u), 0x00200636);  // 00200630 call [eax+0x854]
    c.esp = c.esp + 0x8u;  // 00200636 add esp, 0x08
    c.ebx = 0x5u;  // 00200639 mov ebx, 0x05
    CallAt(c, 0x00024940, 0x00200643);  // 0020063E call 0x00024940
    if (c.eax != 0) {  // 00200645 jz 0x0020064F
        c.ecx = R32(c.eax);  // 00200647 mov ecx, [eax]
        W32(c.esp + 0x14u, c.ecx);  // 00200649 mov [esp+0x14], ecx
        goto loc_00200657;  // 0020064D jmp 0x00200657
    }
    W32(c.esp + 0x14u, 0x0u);  // 0020064F mov dword ptr [esp+0x14], 0x00
loc_00200657:
    c.ebx = 0x6u;  // 00200657 mov ebx, 0x06
    CallAt(c, 0x00024940, 0x00200661);  // 0020065C call 0x00024940
    if (c.eax != 0) {  // 00200663 jz 0x00200669
        c.edx = R32(c.eax);  // 00200665 mov edx, [eax]
        goto loc_0020066B;  // 00200667 jmp 0x0020066B
    }
    c.edx = 0u;  // 00200669 xor edx, edx
loc_0020066B:
    CallAt(c, 0x00292FE0, 0x00200670);  // 0020066B call 0x00292FE0
    c.ebx = 0x7u;  // 00200670 mov ebx, 0x07
    W32(c.esp + 0x18u, c.eax);  // 00200675 mov [esp+0x18], eax
    CallAt(c, 0x00024940, 0x0020067E);  // 00200679 call 0x00024940
    if (c.eax != 0) {  // 00200680 jz 0x00200686
        c.esi = R32(c.eax);  // 00200682 mov esi, [eax]
        goto loc_00200688;  // 00200684 jmp 0x00200688
    }
    c.esi = 0u;  // 00200686 xor esi, esi
loc_00200688:
    c.ebx = 0x8u;  // 00200688 mov ebx, 0x08
    CallAt(c, 0x00024940, 0x00200692);  // 0020068D call 0x00024940
    if (c.eax != 0) {  // 00200694 jz 0x0020069A
        c.ebx = R32(c.eax);  // 00200696 mov ebx, [eax]
        goto loc_0020069C;  // 00200698 jmp 0x0020069C
    }
    c.ebx = 0u;  // 0020069A xor ebx, ebx
loc_0020069C:
    ua = c.esi;
    c.eax = R32(c.esp + 0x10u);  // 0020069E mov eax, [esp+0x10]
    LoadSS(c, 0, R32(c.eax + 0x148u));  // 002006A2 movss xmm0, dword ptr [eax+0x148]
    LoadSS(c, 1, R32(c.eax + 0x144u));  // 002006AA movss xmm1, dword ptr [eax+0x144]
    LoadSS(c, 2, R32(c.eax + 0x140u));  // 002006B2 movss xmm2, dword ptr [eax+0x140]
    W32(c.esp + 0x28u, c.xmm[2].u[0]);  // 002006BA movss [esp+0x28], xmm2
    W32(c.esp + 0x2Cu, c.xmm[1].u[0]);  // 002006C0 movss [esp+0x2C], xmm1
    W32(c.esp + 0x30u, c.xmm[0].u[0]);  // 002006C6 movss [esp+0x30], xmm0
    LoadSS(c, 0, R32(c.eax + 0x158u));  // 002006CC movss xmm0, dword ptr [eax+0x158]
    LoadSS(c, 1, R32(c.eax + 0x154u));  // 002006D4 movss xmm1, dword ptr [eax+0x154]
    LoadSS(c, 2, R32(c.eax + 0x150u));  // 002006DC movss xmm2, dword ptr [eax+0x150]
    W32(c.esp + 0x1Cu, c.xmm[2].u[0]);  // 002006E4 movss [esp+0x1C], xmm2
    W32(c.esp + 0x20u, c.xmm[1].u[0]);  // 002006EA movss [esp+0x20], xmm1
    W32(c.esp + 0x24u, c.xmm[0].u[0]);  // 002006F0 movss [esp+0x24], xmm0
    if (ua == 0) goto loc_00200794;  // 002006F6 jz 0x00200794
    Push(c, c.esi);  // 002006FC push esi
    c.ecx = c.esp + 0x14u;  // 002006FD lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00200706);  // 00200701 call 0x0011EB50
    c.edx = R32(0x98A4D4u);  // 00200706 mov edx, [0x0098A4D4]
    c.ecx = R32(0x95F49Cu);  // 0020070C mov ecx, [0x0095F49C]
    Push(c, 0x0u);  // 00200712 push 0x00
    Push(c, 0x0u);  // 00200714 push 0x00
    Push(c, 0x0u);  // 00200716 push 0x00
    Push(c, c.edx);  // 00200718 push edx
    c.eax = c.esp + 0x20u;  // 00200719 lea eax, [esp+0x20]
    Push(c, c.eax);  // 0020071D push eax
    CallAt(c, R32(c.ecx + 0x84u), 0x00200724);  // 0020071E call [ecx+0x84]
    c.esp = c.esp + 0x14u;  // 00200724 add esp, 0x14
    c.ecx = c.esp + 0x10u;  // 00200727 lea ecx, [esp+0x10]
    c.esi = c.eax;  // 0020072B mov esi, eax
    CallAt(c, 0x0011D640, 0x00200732);  // 0020072D call 0x0011D640
    if (c.esi == 0) goto loc_00200794;  // 00200734 jz 0x00200794
    if (c.ebx == 0) goto loc_00200794;  // 00200738 jz 0x00200794
    Push(c, c.ebx);  // 0020073A push ebx
    c.ecx = c.esp + 0x14u;  // 0020073B lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00200744);  // 0020073F call 0x0011EB50
    c.ecx = R32(0x95F49Cu);  // 00200744 mov ecx, [0x0095F49C]
    c.edx = c.esp + 0x10u;  // 0020074A lea edx, [esp+0x10]
    Push(c, c.edx);  // 0020074E push edx
    c.eax = c.esp + 0x2Cu;  // 0020074F lea eax, [esp+0x2C]
    Push(c, c.eax);  // 00200753 push eax
    Push(c, c.esi);  // 00200754 push esi
    CallAt(c, R32(c.ecx + 0x4DCu), 0x0020075B);  // 00200755 call [ecx+0x4DC]
    c.esp = c.esp + 0xCu;  // 0020075B add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0020075E lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00200767);  // 00200762 call 0x0011D640
    Push(c, c.ebx);  // 00200767 push ebx
    c.ecx = c.esp + 0x14u;  // 00200768 lea ecx, [esp+0x14]
    CallAt(c, 0x0011EB50, 0x00200771);  // 0020076C call 0x0011EB50
    c.ecx = R32(0x95F49Cu);  // 00200771 mov ecx, [0x0095F49C]
    c.edx = c.esp + 0x10u;  // 00200777 lea edx, [esp+0x10]
    Push(c, c.edx);  // 0020077B push edx
    c.eax = c.esp + 0x20u;  // 0020077C lea eax, [esp+0x20]
    Push(c, c.eax);  // 00200780 push eax
    Push(c, c.esi);  // 00200781 push esi
    CallAt(c, R32(c.ecx + 0x4E0u), 0x00200788);  // 00200782 call [ecx+0x4E0]
    c.esp = c.esp + 0xCu;  // 00200788 add esp, 0x0C
    c.ecx = c.esp + 0x10u;  // 0020078B lea ecx, [esp+0x10]
    CallAt(c, 0x0011D640, 0x00200794);  // 0020078F call 0x0011D640
loc_00200794:
    if (c.ebp == 0) goto loc_00200825;  // 00200796 jz 0x00200825
    c.ebx = 0x3u;  // 0020079C mov ebx, 0x03
    CallAt(c, 0x00024940, 0x002007A6);  // 002007A1 call 0x00024940
    if (c.eax != 0) {  // 002007A8 jz 0x002007AE
        c.edx = R32(c.eax);  // 002007AA mov edx, [eax]
        goto loc_002007B3;  // 002007AC jmp 0x002007B3
    }
    c.edx = 0x83A894u;  // 002007AE mov edx, 0x83A894
loc_002007B3:
    CallAt(c, 0x00292FE0, 0x002007B8);  // 002007B3 call 0x00292FE0
    c.edx = R32(0x95F49Cu);  // 002007B8 mov edx, [0x0095F49C]
    Push(c, c.ebp);  // 002007BE push ebp
    Push(c, c.eax);  // 002007BF push eax
    CallAt(c, R32(c.edx + 0x854u), 0x002007C6);  // 002007C0 call [edx+0x854]
    SetLow8(c.ecx, uint32_t(R8(0x98BC0Cu)));  // 002007C6 mov cl, byte ptr [0x0098BC0C]
    c.esi = c.eax;  // 002007CC mov esi, eax
    c.eax = 0x1u;  // 002007CE mov eax, 0x01
    c.esp = c.esp + 0x8u;  // 002007D3 add esp, 0x08
    if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 002007D8 jnz 0x002007F7
        c.ecx = R32(0x98BC0Cu);  // 002007DA mov ecx, [0x0098BC0C]
        c.ecx = c.ecx | c.eax;  // 002007E0 or ecx, eax
        c.edx = 0x83CE88u;  // 002007E2 mov edx, 0x83CE88
        W32(0x98BC0Cu, c.ecx);  // 002007E7 mov [0x0098BC0C], ecx
        CallAt(c, 0x00292FE0, 0x002007F2);  // 002007ED call 0x00292FE0
        W32(0x98BC08u, c.eax);  // 002007F2 mov [0x0098BC08], eax
    }
    c.edx = R32(0x98BC08u);  // 002007F7 mov edx, [0x0098BC08]
    c.ebp = R32(c.esp + 0x724u);  // 002007FD mov ebp, [esp+0x724]
    Push(c, c.esi);  // 00200804 push esi
    c.eax = c.esp + 0x20u;  // 00200805 lea eax, [esp+0x20]
    Push(c, c.eax);  // 00200809 push eax
    c.eax = R32(c.ebp + 0x8u);  // 0020080A mov eax, [ebp+0x08]
    c.ecx = c.esp + 0x30u;  // 0020080D lea ecx, [esp+0x30]
    Push(c, c.ecx);  // 00200811 push ecx
    c.ecx = R32(0x95F49Cu);  // 00200812 mov ecx, [0x0095F49C]
    Push(c, c.edx);  // 00200818 push edx
    Push(c, c.eax);  // 00200819 push eax
    CallAt(c, R32(c.ecx + 0x380u), 0x00200820);  // 0020081A call [ecx+0x380]
    c.esp = c.esp + 0x14u;  // 00200820 add esp, 0x14
    goto loc_0020082C;  // 00200823 jmp 0x0020082C
loc_00200825:
    c.ebp = R32(c.esp + 0x724u);  // 00200825 mov ebp, [esp+0x724]
loc_0020082C:
    c.esi = R32(c.esp + 0x14u);  // 0020082C mov esi, [esp+0x14]
    if (c.esi != 0) {  // 00200832 jz 0x00200894
        SetLow8(c.ecx, uint32_t(R8(0x98BC0Cu)));  // 00200834 mov cl, byte ptr [0x0098BC0C]
        c.eax = 0x2u;  // 0020083A mov eax, 0x02
        if (((c.eax & 0xFF) & (c.ecx & 0xFF)) == 0) {  // 00200841 jnz 0x00200860
            c.ecx = R32(0x98BC0Cu);  // 00200843 mov ecx, [0x0098BC0C]
            c.ecx = c.ecx | c.eax;  // 00200849 or ecx, eax
            c.edx = 0x83CE70u;  // 0020084B mov edx, 0x83CE70
            W32(0x98BC0Cu, c.ecx);  // 00200850 mov [0x0098BC0C], ecx
            CallAt(c, 0x00292FE0, 0x0020085B);  // 00200856 call 0x00292FE0
            W32(0x98BC04u, c.eax);  // 0020085B mov [0x0098BC04], eax
        }
        Push(c, c.esi);  // 00200860 push esi
        c.ecx = c.esp + 0x18u;  // 00200861 lea ecx, [esp+0x18]
        CallAt(c, 0x0011EB50, 0x0020086A);  // 00200865 call 0x0011EB50
        c.edx = R32(0x98BC04u);  // 0020086A mov edx, [0x0098BC04]
        c.ecx = R32(c.ebp + 0x8u);  // 00200870 mov ecx, [ebp+0x08]
        Push(c, 0x0u);  // 00200873 push 0x00
        Push(c, c.edx);  // 00200875 push edx
        c.edx = R32(0x95F49Cu);  // 00200876 mov edx, [0x0095F49C]
        c.eax = c.esp + 0x1Cu;  // 0020087C lea eax, [esp+0x1C]
        Push(c, c.eax);  // 00200880 push eax
        Push(c, c.ecx);  // 00200881 push ecx
        CallAt(c, R32(c.edx + 0xCCu), 0x00200888);  // 00200882 call [edx+0xCC]
        c.esp = c.esp + 0x10u;  // 00200888 add esp, 0x10
        c.ecx = c.esp + 0x14u;  // 0020088B lea ecx, [esp+0x14]
        CallAt(c, 0x0011D640, 0x00200894);  // 0020088F call 0x0011D640
    }
    c.eax = R32(c.esp + 0x18u);  // 00200894 mov eax, [esp+0x18]
    if (c.eax == 0) goto loc_00200946;  // 0020089A jz 0x00200946
    c.ebx = 0x3u;  // 002008A0 mov ebx, 0x03
    CallAt(c, 0x00024940, 0x002008AA);  // 002008A5 call 0x00024940
    if (c.eax != 0) {  // 002008AC jz 0x002008B2
        c.eax = R32(c.eax);  // 002008AE mov eax, [eax]
        goto loc_002008B7;  // 002008B0 jmp 0x002008B7
    }
    c.eax = 0x83A894u;  // 002008B2 mov eax, 0x83A894
loc_002008B7:
    c.edx = c.eax;  // 002008B7 mov edx, eax
    CallAt(c, 0x00292FE0, 0x002008BE);  // 002008B9 call 0x00292FE0
    c.ebx = R32(0x98BC0Cu);  // 002008BE mov ebx, [0x0098BC0C]
    ua = (c.ebx & 0xFF); ub = 0x4u;
    c.esi = c.eax;  // 002008C7 mov esi, eax
    if ((ua & ub) == 0) {  // 002008C9 jnz 0x002008E3
        c.ebx = c.ebx | 0x4u;  // 002008CB or ebx, 0x04
        c.edx = 0x83A894u;  // 002008CE mov edx, 0x83A894
        W32(0x98BC0Cu, c.ebx);  // 002008D3 mov [0x0098BC0C], ebx
        CallAt(c, 0x00292FE0, 0x002008DE);  // 002008D9 call 0x00292FE0
        W32(0x98BC00u, c.eax);  // 002008DE mov [0x0098BC00], eax
    }
    if (((c.ebx & 0xFF) & 0x8u) == 0) {  // 002008E6 jnz 0x00200900
        c.ebx = c.ebx | 0x8u;  // 002008E8 or ebx, 0x08
        c.edx = 0x83CE5Cu;  // 002008EB mov edx, 0x83CE5C
        W32(0x98BC0Cu, c.ebx);  // 002008F0 mov [0x0098BC0C], ebx
        CallAt(c, 0x00292FE0, 0x002008FB);  // 002008F6 call 0x00292FE0
        W32(0x98BBFCu, c.eax);  // 002008FB mov [0x0098BBFC], eax
    }
    if (c.esi != R32(0x98BC00u)) goto loc_00200946;  // 00200906 jnz 0x00200946
    c.eax = R32(c.esp + 0x18u);  // 00200908 mov eax, [esp+0x18]
    c.ecx = R32(0x95F49Cu);  // 0020090C mov ecx, [0x0095F49C]
    Push(c, c.eax);  // 00200912 push eax
    Push(c, c.esi);  // 00200913 push esi
    CallAt(c, R32(c.ecx + 0x854u), 0x0020091A);  // 00200914 call [ecx+0x854]
    c.edx = R32(0x98BBFCu);  // 0020091A mov edx, [0x0098BBFC]
    c.ecx = R32(0x95F49Cu);  // 00200920 mov ecx, [0x0095F49C]
    Push(c, 0x1u);  // 00200926 push 0x01
    Push(c, 0x3F800000u);  // 00200928 push 0x3F800000
    Push(c, 0x3DCCCCCDu);  // 0020092D push 0x3DCCCCCD
    Push(c, 0x3F800000u);  // 00200932 push 0x3F800000
    Push(c, c.eax);  // 00200937 push eax
    c.eax = R32(c.ebp + 0x8u);  // 00200938 mov eax, [ebp+0x08]
    Push(c, c.edx);  // 0020093B push edx
    Push(c, c.eax);  // 0020093C push eax
    CallAt(c, R32(c.ecx + 0x4A0u), 0x00200943);  // 0020093D call [ecx+0x4A0]
    c.esp = c.esp + 0x24u;  // 00200943 add esp, 0x24
loc_00200946:
    c.edi = Pop(c);  // 00200946 pop edi
    c.ebp = Pop(c);  // 00200947 pop ebp
    c.esi = Pop(c);  // 00200948 pop esi
    c.ebx = Pop(c);  // 00200949 pop ebx
    c.esp = c.esp + 0x710u;  // 0020094A add esp, 0x710
    return Ret(c, 0x4);  // 00200950 ret 0x04
}

}  // namespace
}  // namespace decomp::exact

DECOMP_FUNC(00200450) { decomp::exact::AnimScript_BuildEvent(ctx); }
